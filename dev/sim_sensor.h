#ifndef SIM_SENSOR_H
#define SIM_SENSOR_H

/*
 * sim_sensor.h — 演示用模拟传感器数据源（按通道独立开关）
 *
 * 背景：答辩演示时板子静止不动，UWB 距离 / MPU6050 坡度几乎恒定，
 * 评分状态机（需坡度 >5° 且车速>0 才进入上坡）也无法推进。
 * 模拟源按 30 秒周期给出平滑变化的虚拟值。UWB / MPU / CAM 三个通道
 * 各自独立选择「模拟 or 实时」：
 *   1) 训练流程（custom_carTrain.c 在融合数据上按通道覆盖）
 *   2) 训练页「演示」弹窗（与训练使用同一组开关，每页签可独立切换）
 *
 * 默认：UWB + MPU 用模拟（板子不动时真实值不变，评分跑不动），
 *       CAM 车边距用真实识别结果（OpenCV）。
 */
#include <stdbool.h>
#include "sensor_fusion.h"

typedef enum {
    SIM_CH_UWB = 0,     /* 前保险杠距离（UWB） */
    SIM_CH_MPU = 1,     /* 坡度 pitch / 横滚 roll（MPU6050） */
    SIM_CH_CAM = 2,     /* 车边距（CAM 识别） */
    SIM_CH_COUNT = 3
} sim_ch_t;

/* 通道当前是否使用模拟数据（true=模拟，false=实时传感器） */
bool sim_sensor_ch_sim(sim_ch_t ch);
void sim_sensor_set_ch_sim(sim_ch_t ch, bool on);

/* 取当前时刻的模拟值：前保险杠距离 cm / 坡度° / 横滚° / 车边距 cm */
void sim_sensor_sample(float *front_cm, float *pitch_deg, float *roll_deg, float *right_cm);

/* 把「已开启模拟的通道」写入融合数据（未开启的通道保持原值/原始 valid） */
void sim_sensor_apply(Fusion_Data_t *d);

/* 把 30s 模拟曲线相位复位到 0s（训练开始/复位时调用，与 STM32 场景起点对齐） */
void sim_sensor_restart(void);

/* 当前模拟阶段名（"上坡" / "停车到位" 等），给演示页显示用 */
const char *sim_sensor_phase_name(void);

#endif /* SIM_SENSOR_H */
