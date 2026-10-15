/*
 * service_manager.c — 子进程按需启停管理器
 *
 * 解决 i.MX6ULL 上"每个 App 各自 fork/kill"导致的代码重复问题。
 * 提供统一的进程生命周期管理 + 引用计数。
 */
#define _GNU_SOURCE
#include "service_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>

#define MAX_SERVICES 8

static volatile sig_atomic_t g_sigchld = 0;

/* SIGCHLD 处理：只置标志，真正的 waitpid 回收放到主线程安全执行 */
static void sigchld_handler(int sig)
{
    (void)sig;
    g_sigchld = 1;
}

typedef struct {
    const char *name;
    const char *exec_path;
    pid_t       pid;
    int         ref_count;
} svc_entry_t;

static svc_entry_t g_services[MAX_SERVICES];
static int g_svc_count = 0;

/* 回收所有已退出但未被 wait 的子进程，防止僵尸 */
static void reap_children(void)
{
    if (!g_sigchld) return;
    g_sigchld = 0;

    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (int i = 0; i < g_svc_count; i++) {
            if (g_services[i].pid == pid) {
                printf("[svc_mgr] reaped %s (pid=%d)\n", g_services[i].name, pid);
                g_services[i].pid = 0;
                g_services[i].ref_count = 0;
                break;
            }
        }
    }
}

static void install_sigchld(void)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGCHLD, &sa, NULL);
}

static svc_entry_t *find_entry(const char *name)
{
    for (int i = 0; i < g_svc_count; i++) {
        if (strcmp(g_services[i].name, name) == 0)
            return &g_services[i];
    }
    return NULL;
}

static svc_entry_t *find_or_create(const char *name)
{
    svc_entry_t *e = find_entry(name);
    if (e) return e;

    if (g_svc_count >= MAX_SERVICES) {
        fprintf(stderr, "[svc_mgr] too many services (max %d)\n", MAX_SERVICES);
        return NULL;
    }

    e = &g_services[g_svc_count++];
    memset(e, 0, sizeof(*e));
    e->name = name;
    return e;
}

void svc_register(const char *name, const char *exec_path)
{
    svc_entry_t *e = find_or_create(name);
    if (!e) return;
    e->exec_path = exec_path;
    printf("[svc_mgr] registered: %s -> %s\n", name, exec_path);

    static int handler_installed = 0;
    if (!handler_installed) {
        install_sigchld();
        handler_installed = 1;
    }
}

int svc_start(const char *name)
{
    reap_children();   /* 先回收历史僵尸，释放进程表 */

    svc_entry_t *e = find_entry(name);
    if (!e) {
        fprintf(stderr, "[svc_mgr] unknown service: %s (did you call svc_register?)\n", name);
        return -1;
    }

    if (e->pid > 0) {
        e->ref_count++;
        printf("[svc_mgr] %s already running (ref=%d)\n", name, e->ref_count);
        return 0;
    }

    pid_t pid = fork();
    if (pid == 0) {
        execl(e->exec_path, e->exec_path, NULL);
        perror("[svc_mgr] execl");
        _exit(1);
    } else if (pid > 0) {
        e->pid = pid;
        e->ref_count = 1;
        printf("[svc_mgr] %s started, pid=%d\n", name, pid);
        return 0;
    } else {
        perror("[svc_mgr] fork");
        return -1;
    }
}

int svc_start_args(const char *name, const char *arg1, const char *arg2)
{
    reap_children();   /* 先回收历史僵尸 */

    svc_entry_t *e = find_entry(name);
    if (!e) {
        fprintf(stderr, "[svc_mgr] unknown service: %s\n", name);
        return -1;
    }

    /* 已经在运行 → 先停掉再重启（分辨率等参数可能变了） */
    if (e->pid > 0) {
        printf("[svc_mgr] %s restarting with new args\n", name);
        svc_stop(name);
    }

    pid_t pid = fork();
    if (pid == 0) {
        execl(e->exec_path, e->exec_path, arg1, arg2, NULL);
        perror("[svc_mgr] execl");
        _exit(1);
    } else if (pid > 0) {
        e->pid = pid;
        e->ref_count = 1;
        printf("[svc_mgr] %s started (pid=%d) args: %s %s\n",
               name, pid, arg1 ? arg1 : "(none)", arg2 ? arg2 : "(none)");
        return 0;
    } else {
        perror("[svc_mgr] fork");
        return -1;
    }
}

void svc_stop(const char *name)
{
    reap_children();   /* 先回收历史僵尸，含可能的已死 entry */

    svc_entry_t *e = find_entry(name);
    if (!e || e->pid <= 0) return;

    e->ref_count--;
    if (e->ref_count > 0) {
        printf("[svc_mgr] %s ref=%d, keep alive\n", name, e->ref_count);
        return;
    }

    printf("[svc_mgr] stopping %s (pid=%d)...\n", name, e->pid);
    kill(e->pid, SIGTERM);

    int retries = 20;
    int wait_res;
    while (retries-- > 0) {
        /* SIGCHLD handler 可能已代为 wait；返回 ECHILD 说明已被回收 */
        errno = 0;
        wait_res = waitpid(e->pid, NULL, WNOHANG);
        if (wait_res == e->pid || (wait_res < 0 && errno == ECHILD))
            break;
        usleep(50000);
    }
    if (retries <= 0) {
        fprintf(stderr, "[svc_mgr] %s unresponsive, force kill\n", name);
        kill(e->pid, SIGKILL);
        waitpid(e->pid, NULL, 0);
    }

    printf("[svc_mgr] %s stopped\n", name);
    e->pid = 0;
}

void svc_shutdown_all(void)
{
    for (int i = 0; i < g_svc_count; i++) {
        svc_entry_t *e = &g_services[i];
        if (e->pid > 0) {
            /* 与 svc_stop 一致：SIGTERM 优雅退出，超时后 SIGKILL 兜底，
               避免无限 waitpid 阻塞主程序导致程序退不出、僵尸堆积 */
            printf("[svc_mgr] stopping %s (pid=%d)...\n", e->name, e->pid);
            kill(e->pid, SIGTERM);

            int retries = 20;
            int wait_res;
            while (retries-- > 0) {
                errno = 0;
                wait_res = waitpid(e->pid, NULL, WNOHANG);
                if (wait_res == e->pid || (wait_res < 0 && errno == ECHILD))
                    break;
                usleep(50000);
            }
            if (retries <= 0) {
                fprintf(stderr, "[svc_mgr] %s unresponsive, force kill\n", e->name);
                kill(e->pid, SIGKILL);
                waitpid(e->pid, NULL, 0);
            }
            e->pid = 0;
        }
    }
    printf("[svc_mgr] all services stopped\n");
}