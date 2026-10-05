/*
 * ipc_media.c — 媒体 IPC 实现
 *
 * 通过 D-Bus 远程方法调用 media_service，
 * 实现音乐播放/停止/暂停 + 视频帧回调。
 */
#include "ipc_media.h"
#include "lvgl_dbus_protocol.h"
#include "ipc_base.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dbus/dbus.h>

static DBusConnection *g_conn = NULL;

static int   g_shm_fd = -1;
static void *g_shm_ptr = NULL;
static int   g_frame_size = 0;
static int   g_video_width = 800;
static int   g_video_height = 450;

static ipc_media_complete_cb_t g_complete_cb = NULL;
static void *g_complete_user_data = NULL;
static ipc_media_frame_cb_t g_frame_cb = NULL;
static void *g_frame_user_data = NULL;

static int open_shm(void);
static void ipc_media_dispatch(int timeout_ms);

/* ─── D-Bus 信号过滤器 ─── */
static DBusHandlerResult filter_cb(DBusConnection *conn, DBusMessage *msg, void *data)
{
    (void)conn;
    (void)data;

    if (dbus_message_is_signal(msg, MEDIA_IFACE_NAME, MEDIA_SIGNAL_COMPLETE)) {
        if (g_complete_cb)
            g_complete_cb(g_complete_user_data);
        return DBUS_HANDLER_RESULT_HANDLED;
    }

    if (dbus_message_is_signal(msg, MEDIA_IFACE_NAME, MEDIA_SIGNAL_FRAME)) {
        if (g_frame_cb) {
            dbus_uint32_t seq = 0, size = 0, width = 0, height = 0;
            dbus_uint64_t timestamp = 0;
            dbus_message_get_args(msg, NULL,
                DBUS_TYPE_UINT32, &seq,
                DBUS_TYPE_UINT32, &size,
                DBUS_TYPE_UINT64, &timestamp,
                DBUS_TYPE_UINT32, &width,
                DBUS_TYPE_UINT32, &height,
                DBUS_TYPE_INVALID);
            g_frame_cb(seq, size, timestamp, width, height, g_frame_user_data);
        }
        return DBUS_HANDLER_RESULT_HANDLED;
    }

    if (dbus_message_is_signal(msg, "org.freedesktop.DBus", "NameOwnerChanged")) {
        const char *nm = NULL, *old_owner = NULL, *new_owner = NULL;
        if (dbus_message_get_args(msg, NULL,
                DBUS_TYPE_STRING, &nm,
                DBUS_TYPE_STRING, &old_owner,
                DBUS_TYPE_STRING, &new_owner,
                DBUS_TYPE_INVALID)) {
            if (nm && strcmp(nm, MEDIA_SERVICE_NAME) == 0) {
                if (new_owner && new_owner[0] != '\0') {
                    printf("[ipc_media] service appeared, reopening shared memory\n");
                    open_shm();
                } else {
                    printf("[ipc_media] service disappeared\n");
                }
            }
        }
        return DBUS_HANDLER_RESULT_HANDLED;
    }

    return DBUS_HANDLER_RESULT_NOT_YET_HANDLED;
}

/* ─── 共享内存 ─── */
static int open_shm(void)
{
    int new_frame_size = g_video_width * g_video_height * 2;

    if (g_shm_ptr && g_shm_ptr != MAP_FAILED && g_frame_size == new_frame_size)
        return 0;

    if (g_shm_ptr && g_shm_ptr != MAP_FAILED) {
        munmap(g_shm_ptr, g_frame_size);
        g_shm_ptr = NULL;
    }
    if (g_shm_fd >= 0) { close(g_shm_fd); g_shm_fd = -1; }

    g_frame_size = new_frame_size;
    g_shm_fd = shm_open(MEDIA_SHM_NAME, O_RDONLY, 0666);
    if (g_shm_fd < 0) return -1;

    g_shm_ptr = mmap(NULL, g_frame_size, PROT_READ, MAP_SHARED, g_shm_fd, 0);
    if (g_shm_ptr == MAP_FAILED) {
        close(g_shm_fd);
        g_shm_fd = -1;
        return -1;
    }
    return 0;
}

/* ─── 公共接口 ─── */
int ipc_media_init(const char *bus_address,
                   int video_width, int video_height,
                   ipc_media_complete_cb_t complete_cb, void *complete_data,
                   ipc_media_frame_cb_t frame_cb, void *frame_data)
{
    g_video_width  = video_width;
    g_video_height = video_height;

    g_conn = ipc_base_connect(bus_address);
    if (!g_conn) return -1;

    const char *rule = "type='signal',interface='" MEDIA_IFACE_NAME "'";
    DBusError err;
    dbus_error_init(&err);
    dbus_bus_add_match(g_conn, rule, &err);
    if (dbus_error_is_set(&err)) {
        fprintf(stderr, "[ipc_media] add_match failed: %s\n", err.message);
        dbus_error_free(&err);
        ipc_base_disconnect(&g_conn, NULL);
        return -1;
    }

    ipc_base_watch_service(g_conn, MEDIA_SERVICE_NAME);

    if (!dbus_connection_add_filter(g_conn, filter_cb, NULL, NULL)) {
        fprintf(stderr, "[ipc_media] add_filter failed\n");
        ipc_base_disconnect(&g_conn, NULL);
        return -1;
    }

    ipc_base_wait_for_service(g_conn, MEDIA_SERVICE_NAME, 25);

    open_shm();

    g_complete_cb       = complete_cb;
    g_complete_user_data = complete_data;
    g_frame_cb          = frame_cb;
    g_frame_user_data   = frame_data;

    ipc_base_register_dispatch(ipc_media_dispatch);

    printf("[ipc_media] initialized, %dx%d\n", video_width, video_height);
    return 0;
}

void ipc_media_deinit(void)
{
    ipc_base_unregister_dispatch(ipc_media_dispatch);

    if (g_shm_ptr && g_shm_ptr != MAP_FAILED)
        munmap(g_shm_ptr, g_frame_size);
    if (g_shm_fd >= 0) close(g_shm_fd);
    ipc_base_disconnect(&g_conn, filter_cb);
    printf("[ipc_media] deinitialized\n");
}

void ipc_media_dispatch(int timeout_ms)
{
    if (g_conn)
        dbus_connection_read_write_dispatch(g_conn, timeout_ms);
}

int ipc_media_play_music(const char *file_path)
{
    return ipc_base_send_string(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_PLAY_AUDIO, file_path);
}

int ipc_media_stop_music(void)
{
    return ipc_base_send_simple(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_STOP);
}

int ipc_media_pause_music(void)
{
    return ipc_base_send_simple(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_PAUSE);
}

int ipc_media_resume_music(void)
{
    return ipc_base_send_simple(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_RESUME);
}

int ipc_media_seek(double position)
{
    return ipc_base_send_double(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_SEEK, position);
}

int ipc_media_get_position(double *position)
{
    return ipc_base_call_double(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_GET_POSITION, position);
}

int ipc_media_get_duration(double *duration)
{
    return ipc_base_call_double(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_GET_DURATION, duration);
}

int ipc_media_get_state(int *state)
{
    return ipc_base_call_int(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_GET_STATE, state);
}

int ipc_media_get_playback_info(int *state, double *position, double *duration)
{
    if (!g_conn) return -1;

    DBusMessage *msg = dbus_message_new_method_call(
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_GET_INFO);
    if (!msg) return -1;

    DBusError err;
    dbus_error_init(&err);
    DBusMessage *reply = dbus_connection_send_with_reply_and_block(g_conn, msg, 2000, &err);
    dbus_message_unref(msg);

    if (!reply || dbus_error_is_set(&err)) {
        if (dbus_error_is_set(&err)) dbus_error_free(&err);
        return -1;
    }

    dbus_int32_t s = 0;
    double pos = 0.0, dur = 0.0;
    if (dbus_message_get_args(reply, &err,
            DBUS_TYPE_INT32, &s,
            DBUS_TYPE_DOUBLE, &pos,
            DBUS_TYPE_DOUBLE, &dur,
            DBUS_TYPE_INVALID)) {
        if (state)    *state    = (int)s;
        if (position) *position = pos;
        if (duration) *duration = dur;
    }
    dbus_message_unref(reply);
    return 0;
}

int ipc_media_play_video(const char *file_path,
                         uint32_t width, uint32_t height)
{
    g_video_width  = (int)width;
    g_video_height = (int)height;

    return ipc_base_send_string_uint_uint(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_PLAY_VIDEO, file_path, width, height);
}

int ipc_media_stop_video(void)
{
    return ipc_base_send_simple(g_conn,
        MEDIA_SERVICE_NAME, MEDIA_OBJECT_PATH, MEDIA_IFACE_NAME,
        MEDIA_METHOD_STOP);
}

int ipc_media_get_video_frame(uint8_t *dst, int max_size)
{
    /* 懒加载：共享内存可能由 media_service 在处理 PLAY_VIDEO 时才创建 */
    if (!g_shm_ptr) {
        open_shm();
    }
    if (!g_shm_ptr || !dst) return -1;
    int copy_size = g_frame_size < max_size ? g_frame_size : max_size;
    memcpy(dst, g_shm_ptr, copy_size);
    return 0;
}