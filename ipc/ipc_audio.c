/*
 * ipc_audio.c — 音频 IPC 实现
 *
 * 通过 D-Bus 远程方法调用 audio_service，
 * 实现 set_volume / get_volume 指令。
 */
#include "ipc_audio.h"
#include "lvgl_dbus_protocol.h"
#include "ipc_base.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dbus/dbus.h>

static DBusConnection *g_conn = NULL;
static int g_service_connected = 0;

static DBusHandlerResult filter_cb(DBusConnection *conn, DBusMessage *msg, void *data)
{
    (void)conn;
    (void)data;

    if (dbus_message_is_signal(msg, "org.freedesktop.DBus", "NameOwnerChanged")) {
        const char *nm = NULL, *old_owner = NULL, *new_owner = NULL;
        if (dbus_message_get_args(msg, NULL,
                DBUS_TYPE_STRING, &nm,
                DBUS_TYPE_STRING, &old_owner,
                DBUS_TYPE_STRING, &new_owner,
                DBUS_TYPE_INVALID)) {
            if (nm && strcmp(nm, AUDIO_SERVICE_NAME) == 0) {
                g_service_connected = (new_owner && new_owner[0] != '\0') ? 1 : 0;
                printf("[ipc_audio] service %s\n",
                       g_service_connected ? "appeared" : "disappeared");
            }
        }
        return DBUS_HANDLER_RESULT_HANDLED;
    }

    return DBUS_HANDLER_RESULT_NOT_YET_HANDLED;
}

static void ipc_audio_dispatch(int timeout_ms)
{
    if (g_conn) {
        dbus_connection_read_write_dispatch(g_conn, timeout_ms);
    }
}

int ipc_audio_init(const char *bus_address)
{
    g_conn = ipc_base_connect(bus_address);
    if (!g_conn) return -1;

    ipc_base_watch_service(g_conn, AUDIO_SERVICE_NAME);

    if (!dbus_connection_add_filter(g_conn, filter_cb, NULL, NULL)) {
        fprintf(stderr, "[ipc_audio] add_filter failed\n");
        ipc_base_disconnect(&g_conn, filter_cb);
        return -1;
    }

    if (ipc_base_wait_for_service(g_conn, AUDIO_SERVICE_NAME, 25) == 0)
        g_service_connected = 1;
    else
        fprintf(stderr, "[ipc_audio] WARNING: audio_service not found after 500ms\n");

    ipc_base_register_dispatch(ipc_audio_dispatch);

    return 0;
}

void ipc_audio_deinit(void)
{
    ipc_base_unregister_dispatch(ipc_audio_dispatch);

    if (g_conn) {
        dbus_connection_close(g_conn);
    }
    ipc_base_disconnect(&g_conn, filter_cb);
}

int ipc_audio_set_volume(float volume)
{
    int result = ipc_base_send_double(g_conn,
        AUDIO_SERVICE_NAME, AUDIO_OBJECT_PATH, AUDIO_IFACE_NAME,
        AUDIO_METHOD_SET_VOLUME, (double)volume);
    if (result != 0) {
        fprintf(stderr, "[ipc_audio] Failed to set volume: %.2f\n", volume);
    }
    return result;
}

float ipc_audio_get_volume(void)
{
    double v = 0.5;
    if (ipc_base_call_double(g_conn,
            AUDIO_SERVICE_NAME, AUDIO_OBJECT_PATH, AUDIO_IFACE_NAME,
            AUDIO_METHOD_GET_VOLUME, &v) != 0) {
        fprintf(stderr, "[ipc_audio] Failed to get volume\n");
        v = 0.5;
    }
    return (float)v;
}