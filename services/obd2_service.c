/*
 * obd2_service.c — OBD-II 诊断 D-Bus 服务
 *
 * 功能：通过 SocketCAN 轮询 OBD-II ECU 获取诊断数据（Obd2_Data_t），
 *       通过 D-Bus 信号 Obd2DataUpdated 对外广播完整诊断数据，
 *       并通过 GetState 方法对外提供驱动状态/错误计数查询。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <dbus/dbus.h>

#include "obd2_drv.h"
#include "ipc/lvgl_dbus_protocol.h"

static volatile int g_running = 1;
static DBusConnection *g_conn = NULL;
static obd2_drv_t g_obd2_drv;

static void sig_handler(int sig)
{
    (void)sig;
    g_running = 0;
}

/* 广播完整 OBD-II 诊断数据 */
static void emit_obd2_signal(DBusConnection *conn, const Obd2_Data_t *d)
{
    DBusMessage *msg = dbus_message_new_signal(
        OBD2_OBJECT_PATH, OBD2_IFACE_NAME, OBD2_SIGNAL_DATA);
    if (!msg) return;

    double engine_rpm  = d->rpm;
    double vehicle_kmh = d->speed_kmh;
    double coolant     = d->coolant_temp;
    double throttle    = d->throttle_pct;
    double load        = d->engine_load;
    int32_t gear       = d->gear;
    int32_t handbrake  = d->handbrake;
    int32_t brake      = d->brake;
    int32_t seatbelt   = d->seatbelt;
    int32_t door       = d->door;
    int32_t turn_left  = d->turn_left;
    int32_t connected  = d->connected;

    DBusMessageIter iter;
    dbus_message_iter_init_append(msg, &iter);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &engine_rpm);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &vehicle_kmh);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &coolant);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &throttle);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &load);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32,  &gear);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32,  &handbrake);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32,  &brake);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32,  &seatbelt);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32,  &door);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32,  &turn_left);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32,  &connected);

    dbus_connection_send(conn, msg, NULL);
    dbus_connection_flush(conn);
    dbus_message_unref(msg);
}

/* 处理 GetState 方法调用：返回驱动状态 + 接收/发送/错误计数 */
static DBusHandlerResult method_handler(DBusConnection *conn,
    DBusMessage *msg, void *data)
{
    (void)data;

    dbus_int32_t ret = -1;
    DBusMessage *reply = NULL;

    if (dbus_message_is_method_call(msg, OBD2_IFACE_NAME, OBD2_METHOD_GET_STATE)) {
        reply = dbus_message_new_method_return(msg);
        if (reply) {
            dbus_int32_t state   = (dbus_int32_t)obd2_drv_get_state(&g_obd2_drv);
            dbus_int32_t rx      = (dbus_int32_t)g_obd2_drv.rx_count;
            dbus_int32_t tx      = (dbus_int32_t)g_obd2_drv.tx_count;
            dbus_int32_t errors  = (dbus_int32_t)g_obd2_drv.err_count;
            dbus_int32_t conned  = (dbus_int32_t)g_obd2_drv.obd2.connected;

            dbus_message_append_args(reply,
                DBUS_TYPE_INT32, &ret,      /* 调用结果 */
                DBUS_TYPE_INT32, &state,    /* 驱动状态枚举 */
                DBUS_TYPE_INT32, &rx,       /* 接收帧计数 */
                DBUS_TYPE_INT32, &tx,       /* 发送帧计数 */
                DBUS_TYPE_INT32, &errors,   /* 错误计数 */
                DBUS_TYPE_INT32, &conned,   /* ECU 连接标志 */
                DBUS_TYPE_INVALID);
        }
    } else {
        /* 其他方法统一返回 -1 */
        reply = dbus_message_new_method_return(msg);
        if (reply)
            dbus_message_append_args(reply, DBUS_TYPE_INT32, &ret, DBUS_TYPE_INVALID);
    }

    if (reply) {
        dbus_connection_send(conn, reply, NULL);
        dbus_connection_flush(conn);
        dbus_message_unref(reply);
    }
    return DBUS_HANDLER_RESULT_HANDLED;
}

static DBusObjectPathVTable g_vtable = {
    .message_function = method_handler,
};

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    signal(SIGINT,  sig_handler);
    signal(SIGTERM, sig_handler);

    if (obd2_drv_init(&g_obd2_drv) != 0) {
        fprintf(stderr, "[obd2_service] OBD-II driver init failed\n");
        return 1;
    }

    DBusError err;
    dbus_error_init(&err);

    g_conn = dbus_connection_open(PROTO_BUS_ADDRESS, &err);
    if (!g_conn || dbus_error_is_set(&err)) {
        fprintf(stderr, "[obd2_service] D-Bus connect failed: %s\n", err.message);
        dbus_error_free(&err);
        dbus_connection_unref(g_conn);
        return 1;
    }

    dbus_bus_register(g_conn, &err);
    if (dbus_error_is_set(&err)) {
        fprintf(stderr, "[obd2_service] register failed: %s\n", err.message);
        dbus_error_free(&err);
        dbus_connection_unref(g_conn);
        return 1;
    }

    int ret = dbus_bus_request_name(g_conn, OBD2_SERVICE_NAME,
        DBUS_NAME_FLAG_DO_NOT_QUEUE, &err);
    if (dbus_error_is_set(&err)) {
        fprintf(stderr, "[obd2_service] request_name failed: %s\n", err.message);
        dbus_error_free(&err);
        dbus_connection_unref(g_conn);
        return 1;
    }
    if (ret != DBUS_REQUEST_NAME_REPLY_PRIMARY_OWNER) {
        fprintf(stderr, "[obd2_service] name already taken\n");
        dbus_connection_unref(g_conn);
        return 1;
    }

    if (!dbus_connection_register_object_path(g_conn, OBD2_OBJECT_PATH,
            &g_vtable, NULL)) {
        fprintf(stderr, "[obd2_service] register object failed\n");
        dbus_connection_unref(g_conn);
        return 1;
    }

    printf("[obd2_service] D-Bus service registered: %s\n", OBD2_SERVICE_NAME);

    Obd2_Data_t last_data;
    int         last_valid = 0;

    while (g_running) {
        dbus_connection_read_write_dispatch(g_conn, 0);

        Obd2_Data_t d;
        if (obd2_drv_get_data(&g_obd2_drv, &d) == 0) {
            /* 数据有变化时再广播，避免无谓的 D-Bus 流量 */
            if (!last_valid ||
                d.rpm       != last_data.rpm       ||
                d.speed_kmh != last_data.speed_kmh ||
                d.coolant_temp != last_data.coolant_temp ||
                d.throttle_pct != last_data.throttle_pct ||
                d.engine_load  != last_data.engine_load  ||
                d.gear      != last_data.gear      ||
                d.handbrake != last_data.handbrake ||
                d.connected != last_data.connected) {

                printf("[obd2_service] EMIT state=%d con=%d gear=%d spd=%.1f rpm=%.0f\n",
                       (int)obd2_drv_get_state(&g_obd2_drv),
                       d.connected, d.gear, d.speed_kmh, d.rpm);
                emit_obd2_signal(g_conn, &d);
                last_data = d;
                last_valid = 1;
            }
        }

        usleep(50000);
    }

    printf("[obd2_service] shutting down...\n");
    obd2_drv_deinit(&g_obd2_drv);
    dbus_connection_unref(g_conn);
    return 0;
}