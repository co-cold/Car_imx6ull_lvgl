/*
 * ipc_base.c — D-Bus 客户端公共基础设施
 */
#include "ipc_base.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ─── 连接管理 ─── */

DBusConnection *ipc_base_connect(const char *bus_address)
{
    DBusError err;
    dbus_error_init(&err);

    fprintf(stderr, "[ipc_base] connecting to: %s\n",
            bus_address ? bus_address : "(null)");

    if (!bus_address) {
        fprintf(stderr, "[ipc_base] ERROR: bus_address is NULL, aborting connection\n");
        return NULL;
    }

    DBusConnection *conn = dbus_connection_open(bus_address, &err);
    if (!conn || dbus_error_is_set(&err)) {
        fprintf(stderr, "[ipc_base] connection failed: %s\n", err.message);
        dbus_error_free(&err);
        return NULL;
    }

    dbus_bus_register(conn, &err);
    if (dbus_error_is_set(&err)) {
        fprintf(stderr, "[ipc_base] register failed: %s\n", err.message);
        dbus_error_free(&err);
        dbus_connection_unref(conn);
        return NULL;
    }

    dbus_connection_set_exit_on_disconnect(conn, FALSE);
    return conn;
}

int ipc_base_wait_for_service(DBusConnection *conn,
                              const char *svc_name, int max_retries)
{
    for (int i = 0; i < max_retries; i++) {
        DBusMessage *m = dbus_message_new_method_call(
            "org.freedesktop.DBus", "/org/freedesktop/DBus",
            "org.freedesktop.DBus", "NameHasOwner");
        if (!m) return -1;

        const char *name = svc_name;
        dbus_message_append_args(m, DBUS_TYPE_STRING, &name, DBUS_TYPE_INVALID);

        DBusError e;
        dbus_error_init(&e);
        DBusMessage *r = dbus_connection_send_with_reply_and_block(conn, m, 50, &e);
        if (r) {
            dbus_bool_t has_owner = FALSE;
            dbus_message_get_args(r, &e, DBUS_TYPE_BOOLEAN, &has_owner, DBUS_TYPE_INVALID);
            dbus_message_unref(r);
            dbus_error_free(&e);
            dbus_message_unref(m);
            if (has_owner) return 0;
        } else {
            dbus_error_free(&e);
            dbus_message_unref(m);
        }
        usleep(20000);
    }
    return -1;
}

int ipc_base_watch_service(DBusConnection *conn, const char *svc_name)
{
    char rule[256];
    snprintf(rule, sizeof(rule),
             "type='signal',interface='org.freedesktop.DBus',"
             "member='NameOwnerChanged',arg0='%s'", svc_name);

    DBusError err;
    dbus_error_init(&err);
    dbus_bus_add_match(conn, rule, &err);
    if (dbus_error_is_set(&err)) {
        fprintf(stderr, "[ipc_base] add_match NameOwnerChanged(%s) failed: %s\n",
                svc_name, err.message);
        dbus_error_free(&err);
        return -1;
    }
    return 0;
}

void ipc_base_disconnect(DBusConnection **conn,
                         DBusHandleMessageFunction filter)
{
    if (!conn || !*conn) return;

    if (filter)
        dbus_connection_remove_filter(*conn, filter, NULL);

    dbus_connection_unref(*conn);
    *conn = NULL;
}

/* ─── 事件调度注册表 ─── */

#define MAX_DISPATCH 8

static ipc_dispatch_fn g_dispatch_table[MAX_DISPATCH];
static int g_dispatch_count = 0;

void ipc_base_register_dispatch(ipc_dispatch_fn fn)
{
    if (!fn) return;
    for (int i = 0; i < g_dispatch_count; i++) {
        if (g_dispatch_table[i] == fn) return;
    }
    if (g_dispatch_count < MAX_DISPATCH) {
        g_dispatch_table[g_dispatch_count++] = fn;
    }
}

void ipc_base_unregister_dispatch(ipc_dispatch_fn fn)
{
    for (int i = 0; i < g_dispatch_count; i++) {
        if (g_dispatch_table[i] == fn) {
            g_dispatch_table[i] = g_dispatch_table[--g_dispatch_count];
            return;
        }
    }
}

void ipc_base_dispatch_all(int timeout_ms)
{
    for (int i = 0; i < g_dispatch_count; i++) {
        g_dispatch_table[i](timeout_ms);
    }
}

/* ─── 通用 D-Bus 方法调用辅助 ─── */

int ipc_base_send_simple(DBusConnection *conn,
                         const char *service, const char *path,
                         const char *iface, const char *method)
{
    if (!conn) return -1;

    DBusMessage *msg = dbus_message_new_method_call(service, path, iface, method);
    if (!msg) return -1;

    DBusError err;
    dbus_error_init(&err);
    DBusMessage *reply = dbus_connection_send_with_reply_and_block(conn, msg, 5000, &err);
    dbus_message_unref(msg);

    if (!reply) {
        fprintf(stderr, "[ipc_base] %s failed: %s\n", method, err.message);
        dbus_error_free(&err);
        return -1;
    }

    dbus_int32_t ret = -1;
    dbus_message_get_args(reply, NULL, DBUS_TYPE_INT32, &ret, DBUS_TYPE_INVALID);
    dbus_message_unref(reply);
    return (ret == 0) ? 0 : -1;
}

int ipc_base_send_double(DBusConnection *conn,
                         const char *service, const char *path,
                         const char *iface, const char *method,
                         double value)
{
    if (!conn) return -1;

    DBusMessage *msg = dbus_message_new_method_call(service, path, iface, method);
    if (!msg) return -1;

    dbus_message_append_args(msg, DBUS_TYPE_DOUBLE, &value, DBUS_TYPE_INVALID);

    DBusError err;
    dbus_error_init(&err);
    DBusMessage *reply = dbus_connection_send_with_reply_and_block(conn, msg, 5000, &err);
    dbus_message_unref(msg);

    if (!reply) {
        fprintf(stderr, "[ipc_base] %s failed: %s\n", method, err.message);
        dbus_error_free(&err);
        return -1;
    }

    dbus_int32_t ret = -1;
    dbus_message_get_args(reply, NULL, DBUS_TYPE_INT32, &ret, DBUS_TYPE_INVALID);
    dbus_message_unref(reply);
    return (ret == 0) ? 0 : -1;
}

int ipc_base_send_string(DBusConnection *conn,
                         const char *service, const char *path,
                         const char *iface, const char *method,
                         const char *arg)
{
    if (!conn) return -1;

    DBusMessage *msg = dbus_message_new_method_call(service, path, iface, method);
    if (!msg) return -1;

    dbus_message_append_args(msg, DBUS_TYPE_STRING, &arg, DBUS_TYPE_INVALID);

    DBusError err;
    dbus_error_init(&err);
    DBusMessage *reply = dbus_connection_send_with_reply_and_block(conn, msg, 5000, &err);
    dbus_message_unref(msg);

    if (!reply) {
        fprintf(stderr, "[ipc_base] %s failed: %s\n", method, err.message);
        dbus_error_free(&err);
        return -1;
    }

    dbus_int32_t ret = -1;
    dbus_message_get_args(reply, NULL, DBUS_TYPE_INT32, &ret, DBUS_TYPE_INVALID);
    dbus_message_unref(reply);
    return (ret == 0) ? 0 : -1;
}

int ipc_base_send_string_uint_uint(DBusConnection *conn,
                                   const char *service, const char *path,
                                   const char *iface, const char *method,
                                   const char *s, unsigned int u1, unsigned int u2)
{
    if (!conn) return -1;

    DBusMessage *msg = dbus_message_new_method_call(service, path, iface, method);
    if (!msg) return -1;

    dbus_uint32_t du1 = (dbus_uint32_t)u1;
    dbus_uint32_t du2 = (dbus_uint32_t)u2;
    dbus_message_append_args(msg,
        DBUS_TYPE_STRING, &s,
        DBUS_TYPE_UINT32, &du1,
        DBUS_TYPE_UINT32, &du2,
        DBUS_TYPE_INVALID);

    DBusError err;
    dbus_error_init(&err);
    DBusMessage *reply = dbus_connection_send_with_reply_and_block(conn, msg, 5000, &err);
    dbus_message_unref(msg);

    if (!reply) {
        fprintf(stderr, "[ipc_base] %s failed: %s\n", method, err.message);
        dbus_error_free(&err);
        return -1;
    }

    dbus_int32_t ret = -1;
    dbus_message_get_args(reply, NULL, DBUS_TYPE_INT32, &ret, DBUS_TYPE_INVALID);
    dbus_message_unref(reply);
    return (ret == 0) ? 0 : -1;
}

int ipc_base_call_int(DBusConnection *conn,
                      const char *service, const char *path,
                      const char *iface, const char *method,
                      int *out)
{
    if (!conn) return -1;

    DBusMessage *msg = dbus_message_new_method_call(service, path, iface, method);
    if (!msg) return -1;

    DBusError err;
    dbus_error_init(&err);
    DBusMessage *reply = dbus_connection_send_with_reply_and_block(conn, msg, 100, &err);
    dbus_message_unref(msg);

    if (!reply || dbus_error_is_set(&err)) {
        dbus_error_free(&err);
        return -1;
    }

    dbus_int32_t val = 0;
    if (dbus_message_get_args(reply, &err, DBUS_TYPE_INT32, &val, DBUS_TYPE_INVALID)) {
        if (out) *out = (int)val;
    }
    dbus_message_unref(reply);
    return 0;
}

int ipc_base_call_double(DBusConnection *conn,
                         const char *service, const char *path,
                         const char *iface, const char *method,
                         double *out)
{
    if (!conn) return -1;

    DBusMessage *msg = dbus_message_new_method_call(service, path, iface, method);
    if (!msg) return -1;

    DBusError err;
    dbus_error_init(&err);
    DBusMessage *reply = dbus_connection_send_with_reply_and_block(conn, msg, 100, &err);
    dbus_message_unref(msg);

    if (!reply || dbus_error_is_set(&err)) {
        dbus_error_free(&err);
        return -1;
    }

    double val = 0.0;
    if (dbus_message_get_args(reply, &err, DBUS_TYPE_DOUBLE, &val, DBUS_TYPE_INVALID)) {
        if (out) *out = val;
    }
    dbus_message_unref(reply);
    return 0;
}