#ifndef IPC_BASE_H
#define IPC_BASE_H

#include <dbus/dbus.h>

/*
 * ipc_base.h — D-Bus 客户端公共基础设施
 *
 * 消除各 IPC 模块中重复的连接初始化、服务发现、资源清理、
 * D-Bus 方法调用和事件调度代码。
 */

/* ─── 连接管理 ─── */

// 打开 D-Bus 连接 → 注册 → 禁用退出时断开。
// 返回 NULL 表示失败，调用者持有返回的连接。
DBusConnection *ipc_base_connect(const char *bus_address);

// 轮询 NameHasOwner 等待服务名注册（每次 20ms）。
// max_retries 次后超时返回 -1，成功返回 0。
int ipc_base_wait_for_service(DBusConnection *conn,
                              const char *svc_name, int max_retries);

// 订阅指定服务名的 NameOwnerChanged 信号，用于重连检测。
// 成功返回 0，失败返回 -1（非致命，仅日志警告）。
int ipc_base_watch_service(DBusConnection *conn, const char *svc_name);

// 清理：移除 filter + unref 连接，指针置空。
void ipc_base_disconnect(DBusConnection **conn,
                         DBusHandleMessageFunction filter);

/* ─── 事件调度注册（消除 main.c 中的硬编码 dispatch 列表） ─── */

typedef void (*ipc_dispatch_fn)(int timeout_ms);

// 注册一个 dispatch 函数。各 IPC 模块在 _init() 时调用。
void ipc_base_register_dispatch(ipc_dispatch_fn fn);

// 注销一个 dispatch 函数。各 IPC 模块在 _deinit() 时调用。
void ipc_base_unregister_dispatch(ipc_dispatch_fn fn);

// 遍历所有已注册的 dispatch 函数，依次调用。
void ipc_base_dispatch_all(int timeout_ms);

/* ─── 通用 D-Bus 方法调用辅助（消除 ipc_audio/ipc_media 中的重复代码） ─── */

// 发送无参方法调用，返回 reply 中的 int32 结果（0=成功，-1=失败）
int ipc_base_send_simple(DBusConnection *conn,
                         const char *service, const char *path,
                         const char *iface, const char *method);

// 发送带一个 double 参数的方法调用，返回 reply 中的 int32
int ipc_base_send_double(DBusConnection *conn,
                         const char *service, const char *path,
                         const char *iface, const char *method,
                         double value);

// 发送带一个 string 参数的方法调用，返回 reply 中的 int32
int ipc_base_send_string(DBusConnection *conn,
                         const char *service, const char *path,
                         const char *iface, const char *method,
                         const char *arg);

// 发送带 string + uint32 + uint32 参数的方法调用，返回 reply 中的 int32
int ipc_base_send_string_uint_uint(DBusConnection *conn,
                                   const char *service, const char *path,
                                   const char *iface, const char *method,
                                   const char *s, unsigned int u1, unsigned int u2);

// 调用无参方法，从 reply 中读取 int32
int ipc_base_call_int(DBusConnection *conn,
                      const char *service, const char *path,
                      const char *iface, const char *method,
                      int *out);

// 调用无参方法，从 reply 中读取 double
int ipc_base_call_double(DBusConnection *conn,
                         const char *service, const char *path,
                         const char *iface, const char *method,
                         double *out);

#endif