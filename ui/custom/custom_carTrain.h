#ifndef __CUSTOM_CARTRAIN_H__
#define __CUSTOM_CARTRAIN_H__

/*
 * custom_carTrain.h — 坡道训练数据桥接模块
 *
 * 职责：
 *   1. 初始化 sensor_fusion（IPC 数据采集）
 *   2. 初始化 scoring_engine（评分引擎）
 *   3. 50ms 定时器：读传感器 → 喂引擎 → 刷新 UI
 *   4. 训练流程控制（开始/暂停/结束/重来）
 *   5. 评分事件 → UI 弹窗/报警
 */

#include "gui_guider.h"
#include "lvgl.h"
#include "dev/scoring_engine.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 初始化坡道训练模块（在 custom_init() 中调用） */
void carTrain_slope_init(lv_ui *ui);

/* 训练流程控制（由 slope 页面按钮事件调用） */
void carTrain_start_training(void);
void carTrain_pause_training(void);
void carTrain_end_training(void);
void carTrain_restart_training(void);

/* 反初始化坡道训练模块（退出 slope 页面时调用，停止所有服务进程） */
void carTrain_slope_deinit(void);

/* 标记需要重新初始化（score 重训时调用） */
void carTrain_mark_reinit(void);

/* 获取全局 ui 指针（供定时器回调使用） */
lv_ui *carTrain_get_ui(void);

/* 获取当前评分结果（供 score 页面使用） */
const score_result_t *carTrain_get_result(void);

/* 是否正在训练（非 0 表示训练中；用于「返回菜单」等交互拦截，避免误触丢成绩） */
int carTrain_is_running(void);

/* 摄像头预览是否在跑（演示弹窗 CAM 页用） */
int carTrain_camera_is_running(void);

/* 演示弹窗 CAM 页：未训练时临时点亮/释放摄像头预览（训练中调用无效） */
int  carTrain_camera_preview_start(void);
void carTrain_camera_preview_stop(void);

#ifdef __cplusplus
}
#endif

#endif /* __CUSTOM_CARTRAIN_H__ */