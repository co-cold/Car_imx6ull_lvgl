#ifndef SERVICE_MANAGER_H
#define SERVICE_MANAGER_H

#include <sys/types.h>

/*
 * service_manager.h — 子进程按需启停管理器
 *
 * 为 i.MX6ULL 资源受限场景设计：每个服务进程只在对应 App 打开时启动，
 * 关闭时回收。支持引用计数，多个 App 可共享同一服务实例。
 *
 * 使用流程：
 *   1. main.c 中调用 svc_register() 注册所有可用的服务元信息
 *   2. App UI 打开时调用 svc_start("service_name")
 *   3. App UI 关闭时调用 svc_stop("service_name")
 *   4. 程序退出时调用 svc_shutdown_all()
 */

// 注册服务元信息（必须在 svc_start 之前调用）
// name:       服务标识名，如 "camera"、"audio"
// exec_path:  可执行文件路径，如 "./camera_service"
void svc_register(const char *name, const char *exec_path);

// 按需启动服务（已在运行则增加引用计数）
// 返回 0 成功，-1 失败
int svc_start(const char *name);

// 带命令行参数启动（arg1/arg2 可传 NULL）
int svc_start_args(const char *name, const char *arg1, const char *arg2);

// 关闭服务（引用计数减 1，归零时才 kill 进程）
void svc_stop(const char *name);

// 关闭所有已启动的服务（程序退出时调用）
void svc_shutdown_all(void);

#endif