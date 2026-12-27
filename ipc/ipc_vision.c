/*
 * ipc_vision.c — CAM 车边距识别结果（vision_service 共享内存）读取端
 */
#include "ipc_vision.h"
#include "lvgl_dbus_protocol.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>

static int   g_fd  = -1;
static void *g_ptr = NULL;

static uint32_t mono_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000ULL + ts.tv_nsec / 1000000ULL);
}

int ipc_vision_get(vision_result_t *out)
{
    if (!out) return -1;

    if (!g_ptr) {
        if (g_fd < 0) {
            g_fd = shm_open(VISION_SHM_NAME, O_RDONLY, 0666);
            if (g_fd < 0) return -1;
        }
        void *p = mmap(NULL, sizeof(vision_result_t), PROT_READ, MAP_SHARED, g_fd, 0);
        if (p == MAP_FAILED) { close(g_fd); g_fd = -1; return -1; }
        g_ptr = p;
    }

    /* 无锁读取：seq 奇偶校验 + 前后一致 */
    const volatile vision_result_t *src = (const volatile vision_result_t *)g_ptr;
    for (int i = 0; i < 4; i++) {
        uint32_t s1 = src->seq;
        if (s1 & 1u) continue;                 /* 正在写入 */
        vision_result_t tmp;
        memcpy(&tmp, (const void *)g_ptr, sizeof(tmp));
        if (tmp.seq != s1) continue;           /* 写端已更新，重读 */
        if (tmp.magic != VISION_RESULT_MAGIC) return -1;
        uint32_t age = mono_ms() - tmp.uptime_ms;
        tmp.age_ms = (int32_t)age;
        *out = tmp;
        return 0;
    }
    return -1;
}

void ipc_vision_deinit(void)
{
    if (g_ptr) { munmap(g_ptr, sizeof(vision_result_t)); g_ptr = NULL; }
    if (g_fd >= 0) { close(g_fd); g_fd = -1; }
}
