#ifndef SIM_SENSOR_H
#define SIM_SENSOR_H

/*
 * sim_sensor.h — 演示用模拟传感器数据源
 *
 * 背景：答辩演示时板子静止不动，UWB 距离 / MPU6050 坡度几乎恒定，
 * 评分状态机（需坡度 >5° 且车速>0 才进入上坡）也无法推进。
 * 模拟源按 30 秒周期给出平滑变化的虚拟值，供：
 *   1) 训练流程（custom_carTrain.c 在融合数据上覆盖，默认开启，可在演示弹窗关）
 *   2) 训练页「演示」弹窗的 UWB / MPU6050 演示页（与训练使用同一组数值）
 */
#include <stdbool.h>
#include "sensor_fusion.h"

void sim_sensor_set_enabled(bool on);
bool sim_sensor_enabled(void);

/* 取当前时刻的模拟值：前保险杠距离 cm / 坡度° / 横滚° / 车边距 cm */
void sim_sensor_sample(float *front_cm, float *pitch_deg, float *roll_deg, float *right_cm);

/* 把模拟值写入融合数据（覆盖 distance/pitch/roll/right 并置 valid） */
void sim_sensor_apply(Fusion_Data_t *d);

/* 当前模拟阶段名（"上坡" / "停车到位" 等），给演示页显示用 */
const char *sim_sensor_phase_name(void);

#endif /* SIM_SENSOR_H */
