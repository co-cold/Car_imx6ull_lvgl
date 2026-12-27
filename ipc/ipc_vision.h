#ifndef IPC_VISION_H
#define IPC_VISION_H

#include "dev/vision_result.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 读取 CAM 车边距识别结果（mmap 共享内存 /lvgl_vision_result）
 * 返回 0 成功（out->age_ms 已填好数据年龄）；-1 共享内存不可用/无有效数据 */
int  ipc_vision_get(vision_result_t *out);

/* 释放 mmap（离开训练页时调用） */
void ipc_vision_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* IPC_VISION_H */
