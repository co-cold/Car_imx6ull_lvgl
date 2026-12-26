/*
 * ipc_obd2.c — OBD-II IPC 实现（D-Bus 客户端）
 *
 * 解析 Obd2DataUpdated 的完整字段（字段顺序见 services/obd2_service.c 头部），
 * 缓存并回调上层（传感器融合 / 起步监测 / 仪表盘 / 落库触发）。
 * 同时订阅 ScenarioDone 信号，把 0x362.D2 完成事件交给主进程。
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
static ipc_obd2_scene_done_cb_t g_done_cb = NULL;
static void              *g_done_user = NULL;
static int                g_service_connected = 0;

static void ipc_obd2_dispatch(int timeout_ms);

/* 解析 D-Bus 消息中广播的 Obd2_Data_t 字段 */
static void parse_obd2_msg(DBusMessage *msg)
{
    DBusError err;
    dbus_error_init(&err);

    double rpm, speed, coolant, throttle, load;
    int32_t gear, handbrake, brake, seatbelt, door_closed, turn_left, connected;
    int32_t scenario, phase, scenario_done, phase_count, violation_mask, protocol;
    uint32_t sf, ff, cf, fc, mf, to;
    int32_t vin_valid;
    const char *vin = "";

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
            DBUS_TYPE_INT32,  &door_closed,
            DBUS_TYPE_INT32,  &turn_left,
            DBUS_TYPE_INT32,  &connected,
            DBUS_TYPE_INT32,  &scenario,
            DBUS_TYPE_INT32,  &phase,
            DBUS_TYPE_INT32,  &scenario_done,
            DBUS_TYPE_INT32,  &phase_count,
            DBUS_TYPE_INT32,  &violation_mask,
            DBUS_TYPE_INT32,  &protocol,
            DBUS_TYPE_UINT32, &sf,
            DBUS_TYPE_UINT32, &ff,
            DBUS_TYPE_UINT32, &cf,
            DBUS_TYPE_UINT32, &fc,
            DBUS_TYPE_UINT32, &mf,
            DBUS_TYPE_UINT32, &to,
            DBUS_TYPE_INT32,  &vin_valid,
            DBUS_TYPE_STRING, &vin,
            DBUS_TYPE_INVALID)) {
        fprintf(stderr, "[ipc_obd2] get_args failed: %s\n", err.message);
        dbus_error_free(&err);
        return;
    }

    Obd2_Data_t d;
    memset(&d, 0, sizeof(d));
    d.rpm           = (float)rpm;
    d.speed_kmh     = (float)speed;
    d.coolant_temp  = (float)coolant;
    d.throttle_pct  = (float)throttle;
    d.engine_load   = (float)load;
    d.gear          = gear;
    d.handbrake     = handbrake;
    d.brake         = brake;
    d.seatbelt      = seatbelt;
    d.door_closed   = door_closed;
    d.turn_left     = turn_left;
    d.connected     = connected;
    d.scenario      = scenario;
    d.phase         = phase;
    d.scenario_done = scenario_done;
    d.phase_count   = phase_count;
    d.violation_mask= violation_mask;
    d.protocol      = protocol;
    d.isotp_sf      = sf;
    d.isotp_ff      = ff;
    d.isotp_cf      = cf;
    d.isotp_fc      = fc;
    d.isotp_multiframe_ok = mf;
    d.tx_timeout    = to;
    d.vin_valid     = vin_valid;
    if (vin) snprintf(d.vin, sizeof(d.vin), "%s", vin);

    pthread_mutex_lock(&g_data_mutex);
    g_data = d;
    pthread_mutex_unlock(&g_data_mutex);
}

static DBusHandlerResult filter_cb(DBusConnection *conn, DBusMessage *msg, void *data)
{
    (void)conn; (void)data;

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

    /* 剧本完成：0x362.D2 0→1 */
    if (dbus_message_is_signal(msg, OBD2_IFACE_NAME, OBD2_SIGNAL_SCENE_DONE)) {
        DBusError e;
        dbus_error_init(&e);
        int32_t s = 0, n = 0, v = 0;
        if (dbus_message_get_args(msg, &e,
                DBUS_TYPE_INT32, &s,
                DBUS_TYPE_INT32, &n,
                DBUS_TYPE_INT32, &v,
                DBUS_TYPE_INVALID)) {
            printf("[ipc_obd2] ScenarioDone sc=%d phases=%d mask=0x%02X\n",
                   s, n, (unsigned)v);
            if (g_done_cb) g_done_cb(s, n, v, g_done_user);
        } else {
            dbus_error_free(&e);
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

void ipc_obd2_set_scene_done_cb(ipc_obd2_scene_done_cb_t cb, void *user_data)
{
    g_done_cb   = cb;
    g_done_user = user_data;
}

int ipc_obd2_init(const char *bus_address,
                  ipc_obd2_data_cb_t cb, void *user_data)
{
    DBusError err;
    dbus_error_init(&err);

    g_conn = ipc_base_connect(bus_address);
    if (!g_conn) return -1;

    const char *rule_data = "type='signal',interface='" OBD2_IFACE_NAME "',member='" OBD2_SIGNAL_DATA "'";
    const char *rule_done = "type='signal',interface='" OBD2_IFACE_NAME "',member='" OBD2_SIGNAL_SCENE_DONE "'";
    dbus_bus_add_match(g_conn, rule_data, &err);
    if (dbus_error_is_set(&err)) { dbus_error_free(&err); }
    dbus_bus_add_match(g_conn, rule_done, &err);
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
    ipc_base_watch_service(g_conn, OBD2_SERVICE_NAME);
    if (ipc_base_wait_for_service(g_conn, OBD2_SERVICE_NAME, 100) == 0)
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

int ipc_obd2_is_connected(void) { return g_service_connected; }

void ipc_obd2_dispatch(int timeout_ms)
{
    if (g_conn) dbus_connection_read_write_dispatch(g_conn, timeout_ms);
}

void ipc_obd2_deinit(void)
{
    ipc_base_unregister_dispatch(ipc_obd2_dispatch);
    ipc_base_disconnect(&g_conn, filter_cb);
    pthread_mutex_destroy(&g_data_mutex);
    printf("[ipc_obd2] deinitialized\n");
}
