#ifndef VISION_RESULT_H
#define VISION_RESULT_H

#include <stdint.h>

/* ---------------------------------------------------------------------------
 * CAM 车边距识别（vision_service，OpenCV）结果共享内存布局
 *
 *   - vision_service 处理 640x480 摄像头帧（RGB565 共享内存 /lvgl_camera_frame），
 *     输出到 /lvgl_vision_result（本结构体）。
 *   - 所有坐标均为 640x480 像素坐标。
 *   - 写端用 seq 奇偶做"无锁"发布：seq 置奇 → 写字段 → seq 置偶；
 *     读端（ipc_vision_get）校验前后 seq 一致。
 *   - age_ms 由读端填充：当前单调时钟 - 写端写入时刻。
 * ------------------------------------------------------------------------- */
#define VISION_SHM_NAME       "/lvgl_vision_result"
#define VISION_RESULT_MAGIC   0x56495331u   /* 'VIS1' */

typedef struct {
    uint32_t magic;         /* VISION_RESULT_MAGIC */
    uint32_t seq;           /* 写序号（奇=写入中，偶=稳定） */
    int32_t  valid;         /* 1 = 识别到边线 */
    float    margin_cm;     /* 车边距 = (边线 xr - 车身参考列 x0) * cm_per_px */
    int32_t  x1, y1, x2, y2;/* 识别到的边线（最佳线段端点） */
    int32_t  xr, yr;        /* 参考行 y=yr 与边线的交点 x=xr */
    int32_t  x0;            /* 车身参考列（车边距=0 的像素位置，标定参数） */
    float    cm_per_px;     /* 标定：参考行处 1 像素对应的厘米数 */
    float    score;         /* 边线置信度（长度加权评分） */
    int32_t  proc_ms;       /* 单帧处理耗时 ms */
    uint32_t frame_seq;     /* 已处理帧计数 */
    uint32_t uptime_ms;     /* 写入时刻 CLOCK_MONOTONIC ms */
    int32_t  age_ms;        /* 读端填充：数据年龄 ms（写端置 0） */
} vision_result_t;

#endif /* VISION_RESULT_H */
