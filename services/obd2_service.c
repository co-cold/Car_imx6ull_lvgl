/*
 * obd2_service.c — OBD-II 诊断 D-Bus 服务
 *
 * 通过 SocketCAN（ISO 15765-4 / ISO-TP）轮询 ECU，广播完整 Obd2_Data_t。
 * D-Bus 信号 Obd2DataUpdated 的字段顺序（两侧必须一致）：
 *   double  rpm, speed_kmh, coolant_temp, throttle_pct, engine_load
 *   int32   gear, handbrake, brake, seatbelt, door_closed, turn_left, connected
 *   int32   scenario, phase, scenario_done, phase_count, violation_mask
 *   int32   protocol
 *   uint32  isotp_sf, isotp_ff, isotp_cf, isotp_fc, isotp_multiframe_ok, tx_timeout
 *   int32   vin_valid
 *   string  vin
 * 另在 0x362.D2 由 0→1 时发 ScenarioDone 信号，供主进程结束训练并落库。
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

static void sig_handler(int sig) { (void)sig; g_running = 0; }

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
    int32_t vals[13] = {
        d->gear, d->handbrake, d->brake, d->seatbelt, d->door_closed,
        d->turn_left, d->connected,
        d->scenario, d->phase, d->scenario_done, d->phase_count,
        d->violation_mask, d->protocol
    };
    uint32_t stat[6] = {
        d->isotp_sf, d->isotp_ff, d->isotp_cf, d->isotp_fc,
        d->isotp_multiframe_ok, d->tx_timeout
    };
    int32_t vin_valid = d->vin_valid;
    const char *vin   = d->vin[0] ? d->vin : "";

    DBusMessageIter iter;
    dbus_message_iter_init_append(msg, &iter);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &engine_rpm);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &vehicle_kmh);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &coolant);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &throttle);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_DOUBLE, &load);
    for (int i = 0; i < 13; i++)
        dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32, &vals[i]);
    for (int i = 0; i < 6; i++)
        dbus_message_iter_append_basic(&iter, DBUS_TYPE_UINT32, &stat[i]);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32, &vin_valid);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_STRING, &vin);

    dbus_connection_send(conn, msg, NULL);
    dbus_connection_flush(conn);
    dbus_message_unref(msg);
}

/* 剧本单次跑完信号：int32 scenario, int32 phase_count, int32 violation_mask */
static void emit_scene_done_signal(DBusConnection *conn, const Obd2_Data_t *d)
{
    DBusMessage *msg = dbus_message_new_signal(
        OBD2_OBJECT_PATH, OBD2_IFACE_NAME, OBD2_SIGNAL_SCENE_DONE);
    if (!msg) return;
    int32_t s = d->scenario, n = d->phase_count, v = d->violation_mask;
    DBusMessageIter it;
    dbus_message_iter_init_append(msg, &it);
    dbus_message_iter_append_basic(&it, DBUS_TYPE_INT32, &s);
    dbus_message_iter_append_basic(&it, DBUS_TYPE_INT32, &n);
    dbus_message_iter_append_basic(&it, DBUS_TYPE_INT32, &v);
    dbus_connection_send(conn, msg, NULL);
    dbus_connection_flush(conn);
    dbus_message_unref(msg);
}

/* GetState / GetProtocol 方法 */
static DBusHandlerResult method_handler(DBusConnection *conn,
    DBusMessage *msg, void *data)
{
    (void)data;
    dbus_int32_t ret = 0;
    DBusMessage *reply = NULL;

    if (dbus_message_is_method_call(msg, OBD2_IFACE_NAME, OBD2_METHOD_GET_STATE)) {
        reply = dbus_message_new_method_return(msg);
        if (reply) {
            dbus_int32_t state  = (dbus_int32_t)obd2_drv_get_state(&g_obd2_drv);
            dbus_int32_t rx     = (dbus_int32_t)g_obd2_drv.rx_count;
            dbus_int32_t tx     = (dbus_int32_t)g_obd2_drv.tx_count;
            dbus_int32_t errors = (dbus_int32_t)g_obd2_drv.err_count;
            dbus_int32_t conned = (dbus_int32_t)g_obd2_drv.obd2.connected;
            dbus_message_append_args(reply,
                DBUS_TYPE_INT32, &ret,
                DBUS_TYPE_INT32, &state,
                DBUS_TYPE_INT32, &rx,
                DBUS_TYPE_INT32, &tx,
                DBUS_TYPE_INT32, &errors,
                DBUS_TYPE_INT32, &conned,
                DBUS_TYPE_INVALID);
        }
    } else if (dbus_message_is_method_call(msg, OBD2_IFACE_NAME, OBD2_METHOD_GET_PROTOCOL)) {
        reply = dbus_message_new_method_return(msg);
        if (reply) {
            Obd2_Data_t d;
            obd2_drv_get_data(&g_obd2_drv, &d);
            dbus_int32_t proto = (dbus_int32_t)d.protocol;
            dbus_uint32_t sf = d.isotp_sf, ff = d.isotp_ff, cf = d.isotp_cf;
            dbus_uint32_t fc = d.isotp_fc, mf = d.isotp_multiframe_ok;
            dbus_uint32_t to = d.tx_timeout;
            int n = 0;
            obd2_drv_get_pid_table(&n);
            dbus_int32_t pidcnt = (dbus_int32_t)n;
            dbus_message_append_args(reply,
                DBUS_TYPE_INT32,  &ret,
                DBUS_TYPE_INT32,  &proto,
                DBUS_TYPE_UINT32, &sf,
                DBUS_TYPE_UINT32, &ff,
                DBUS_TYPE_UINT32, &cf,
                DBUS_TYPE_UINT32, &fc,
                DBUS_TYPE_UINT32, &mf,
                DBUS_TYPE_UINT32, &to,
                DBUS_TYPE_INT32,  &pidcnt,
                DBUS_TYPE_INVALID);
        }
    } else {
        ret = -1;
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

static DBusObjectPathVTable g_vtable = { .message_function = method_handler };

int main(int argc, char *argv[])
{
    (void)argc; (void)argv;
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
        if (g_conn) dbus_connection_unref(g_conn);
        return 1;
    }
    dbus_bus_register(g_conn, &err);
    if (dbus_error_is_set(&err)) {
        fprintf(stderr, "[obd2_service] register failed: %s\n", err.message);
        dbus_error_free(&err); return 1;
    }
    int r = dbus_bus_request_name(g_conn, OBD2_SERVICE_NAME,
        DBUS_NAME_FLAG_DO_NOT_QUEUE, &err);
    if (dbus_error_is_set(&err)) {
        fprintf(stderr, "[obd2_service] request_name failed: %s\n", err.message);
        dbus_error_free(&err); return 1;
    }
    if (r != DBUS_REQUEST_NAME_REPLY_PRIMARY_OWNER) {
        fprintf(stderr, "[obd2_service] name already taken\n"); return 1;
    }
    if (!dbus_connection_register_object_path(g_conn, OBD2_OBJECT_PATH,
            &g_vtable, NULL)) {
        fprintf(stderr, "[obd2_service] register object failed\n"); return 1;
    }

    printf("[obd2_service] D-Bus service registered: %s\n", OBD2_SERVICE_NAME);

    Obd2_Data_t last_data;
    int last_valid = 0, last_done = 0;

    while (g_running) {
        dbus_connection_read_write_dispatch(g_conn, 0);

        Obd2_Data_t d;
        if (obd2_drv_get_data(&g_obd2_drv, &d) == 0) {
            /* 结构体整体比较：0x362 场景/阶段/完成标志变化也能触发广播 */
            if (!last_valid || memcmp(&d, &last_data, sizeof(Obd2_Data_t)) != 0) {
                static int log_skip = 0;
                if (!last_valid || (log_skip++ % 10) == 0)
                printf("[obd2_service] EMIT st=%d con=%d sc=%d ph=%d/%d done=%d "
                       "gear=%d spd=%.1f rpm=%.0f thr=%.1f isotp[sf=%u ff=%u cf=%u fc=%u mf=%u]\n",
                       (int)obd2_drv_get_state(&g_obd2_drv),
                       d.connected, d.scenario, d.phase, d.phase_count,
                       d.scenario_done, d.gear, d.speed_kmh, d.rpm, d.throttle_pct,
                       d.isotp_sf, d.isotp_ff, d.isotp_cf, d.isotp_fc,
                       d.isotp_multiframe_ok);
                emit_obd2_signal(g_conn, &d);

                /* done 上升沿：剧本跑完，通知主进程结束训练并落库 */
                if (d.scenario_done && !last_done) {
                    printf("[obd2_service] ScenarioDone -> scenario=%d mask=0x%02X\n",
                           d.scenario, (unsigned)d.violation_mask);
                    emit_scene_done_signal(g_conn, &d);
                }
                last_done  = d.scenario_done;
                last_data  = d;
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
