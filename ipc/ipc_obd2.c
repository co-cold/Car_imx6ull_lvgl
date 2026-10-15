/*
 * ipc_obd2.c — OBD-II IPC 实现（D-Bus 客户端）
 *
 * 通过 D-Bus 信号 Obd2DataUpdated 接收 obd2_service 广播的完整
 * OBD-II 诊断数据，缓存并回调通知上层（传感器融合/起步监测/仪表盘）。
 * 使用 ipc_base 公共客户端层实现连接、服务发现与自动重连。
 */
#include "ipc_obd2.h"
#include "lvgl_dbus_protocol.h"
#include "ipc_base.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static DBusConnection    *g_conn = NULL;
static Obd2_Data_t        g_data;
static pthread_mutex_t    g_data_mutex = PTHREAD_MUTEX_INITIALIZER;
static ipc_obd2_data_cb_t g_user_cb = NULL;
static void              *g_user_data = NULL;
static int                g_service_connected = 0;

static void ipc_obd2_dispatch(int timeout_ms);

/* 解析 D-Bus 消息中广播的 Obd2_Data_t 字段 */
static void parse_obd2_msg(DBusMessage *msg)
{
    DBusError err;
    dbus_error_init(&err);

    double rpm, speed, coolant, throttle, load;
    int32_t gear, handbrake, brake, seatbelt, door, turn_left, connected;

    if (!dbus_message_get_args(msg, &err,
            DBUS_TYPE_DOUBLE, &rpm,
            DBUS_TYPE_DOUBLE, &speed,
            DBUS_TYPE_DOUBLE, &coolant,
            DBUS_TYPE_DOUBLE, &throttle,
            DBUS_TYPE_DOUBLE, &load,
            DBUS_TYPE_INT32,  &gear,
            DBUS_TYPE_INT32,  &handbrake,
            DBUS_TYPE_INT32,  &brake,
            DBUS_TYPE_INT32,  &seatbelt,
            DBUS_TYPE_INT32,  &door,
            DBUS_TYPE_INT32,  &turn_left,
            DBUS_TYPE_INT32,  &connected,
            DBUS_TYPE_INVALID)) {
        fprintf(stderr, "[ipc_obd2] get_args failed: %s\n", err.message);
        dbus_error_free(&err);
        return;
    }

    Obd2_Data_t d;
    d.rpm           = (float)rpm;
    d.speed_kmh     = (float)speed;
    d.coolant_temp  = (float)coolant;
    d.throttle_pct  = (float)throttle;
    d.engine_load   = (float)load;
    d.gear          = gear;
    d.handbrake     = handbrake;
    d.brake         = brake;
    d.seatbelt      = seatbelt;
    d.door          = door;
    d.turn_left     = turn_left;
    d.connected     = connected;

    pthread_mutex_lock(&g_data_mutex);
    g_data = d;
    pthread_mutex_unlock(&g_data_mutex);
}

static DBusHandlerResult filter_cb(DBusConnection *conn, DBusMessage *msg, void *data)
{
    (void)conn;
    (void)data;

    /* 监听服务 NameOwnerChanged 实现服务发现与重连 */
    if (dbus_message_is_signal(msg, "org.freedesktop.DBus", "NameOwnerChanged")) {
        const char *nm = NULL, *old_owner = NULL, *new_owner = NULL;
        if (dbus_message_get_args(msg, NULL,
                DBUS_TYPE_STRING, &nm,
                DBUS_TYPE_STRING, &old_owner,
                DBUS_TYPE_STRING, &new_owner,
                DBUS_TYPE_INVALID)) {
            if (nm && strcmp(nm, OBD2_SERVICE_NAME) == 0) {
                g_service_connected = (new_owner && new_owner[0] != '\0') ? 1 : 0;
                printf("[ipc_obd2] service %s\n",
                       g_service_connected ? "appeared" : "disappeared");
            }
        }
        return DBUS_HANDLER_RESULT_HANDLED;
    }

    if (!dbus_message_is_signal(msg, OBD2_IFACE_NAME, OBD2_SIGNAL_DATA))
        return DBUS_HANDLER_RESULT_NOT_YET_HANDLED;

    parse_obd2_msg(msg);

    if (g_user_cb) {
        pthread_mutex_lock(&g_data_mutex);
        Obd2_Data_t d = g_data;
        pthread_mutex_unlock(&g_data_mutex);
        g_user_cb(&d, g_user_data);
    }

    return DBUS_HANDLER_RESULT_HANDLED;
}

int ipc_obd2_init(const char *bus_address,
                  ipc_obd2_data_cb_t cb, void *user_data)
{
    DBusError err;
    dbus_error_init(&err);

    g_conn = ipc_base_connect(bus_address);
    if (!g_conn) return -1;

    const char *rule = "type='signal',interface='" OBD2_IFACE_NAME "',member='" OBD2_SIGNAL_DATA "'";
    dbus_bus_add_match(g_conn, rule, &err);
    if (dbus_error_is_set(&err)) {
        fprintf(stderr, "[ipc_obd2] add_match failed: %s\n", err.message);
        dbus_error_free(&err);
    }

    if (!dbus_connection_add_filter(g_conn, filter_cb, NULL, NULL)) {
        fprintf(stderr, "[ipc_obd2] add_filter failed\n");
        dbus_connection_unref(g_conn);
        g_conn = NULL;
        return -1;
    }

    /* 监听 NameOwnerChanged 实现服务发现与重连 */
    ipc_base_watch_service(g_conn, OBD2_SERVICE_NAME);

    /* 等待 obd2_service 上线 */
    if (ipc_base_wait_for_service(g_conn, OBD2_SERVICE_NAME, 25) == 0)
        g_service_connected = 1;
    else
        fprintf(stderr, "[ipc_obd2] WARNING: obd2_service not found after 500ms\n");

    g_user_cb   = cb;
    g_user_data = user_data;

    printf("[ipc_obd2] initialized, connected to %s\n", bus_address);
    ipc_base_register_dispatch(ipc_obd2_dispatch);
    return 0;
}

int ipc_obd2_get_data(Obd2_Data_t *data)
{
    if (!data) return -1;
    pthread_mutex_lock(&g_data_mutex);
    *data = g_data;
    pthread_mutex_unlock(&g_data_mutex);
    return 0;
}

int ipc_obd2_is_connected(void)
{
    return g_service_connected;
}

void ipc_obd2_dispatch(int timeout_ms)
{
    if (g_conn)
        dbus_connection_read_write_dispatch(g_conn, timeout_ms);
}

void ipc_obd2_deinit(void)
{
    ipc_base_unregister_dispatch(ipc_obd2_dispatch);
    ipc_base_disconnect(&g_conn, filter_cb);
    pthread_mutex_destroy(&g_data_mutex);
    printf("[ipc_obd2] deinitialized\n");
}