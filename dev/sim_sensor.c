/*
 * sim_sensor.c — 演示用模拟传感器数据源（30 秒一轮坡道流程，按通道独立开关）
 *
 * 模拟曲线（周期 30s）：
 *   0-8s   上坡：pitch 0°→7°，前距 140→60cm
 *   8-16s  坡顶定点：pitch 7°，前距 60→20cm
 *   16-22s 半坡停车到位：pitch 保持 7°（车停在坡上，坡度不能归零），前距 20cm
 *   22-26s 半坡准备起步：pitch 保持 7°，前距 20cm
 *   26-30s 起步驶离坡道：pitch 7°→0°（驶离坡道回到平地），前距 20→140cm
 *   横滚 roll 小幅摆动；车边距 24~28cm（安全范围，不触发 R05/R06/R14）
 */
#include "sim_sensor.h"
#include <math.h>
#include <time.h>

#define SIM_PERIOD_S 30.0f

/* 通道模拟掩码：默认 UWB + MPU 模拟；CAM 默认实时识别（OpenCV） */
static unsigned int s_sim_mask = (1u << SIM_CH_UWB) | (1u << SIM_CH_MPU);

/* 曲线起点（CLOCK_MONOTONIC 秒；<0 表示尚未对齐，按当前时刻起算）。
 * 训练开始/复位时调用 sim_sensor_restart()，让模拟曲线从 0s 开始，
 * 与 STM32 场景（0x363 复位后也是从阶段 0 开始）时间轴严格对齐。 */
static float s_base_s = -1.0f;

static float now_s(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (float)ts.tv_sec + (float)ts.tv_nsec / 1e9f;
}

bool sim_sensor_ch_sim(sim_ch_t ch)
{
    if ((int)ch < 0 || (int)ch >= SIM_CH_COUNT) return false;
    return ((s_sim_mask >> (int)ch) & 1u) != 0;
}

void sim_sensor_set_ch_sim(sim_ch_t ch, bool on)
{
    if ((int)ch < 0 || (int)ch >= SIM_CH_COUNT) return;
    if (on) s_sim_mask |=  (1u << (int)ch);
    else    s_sim_mask &= ~(1u << (int)ch);
}

void sim_sensor_restart(void)
{
    s_base_s = now_s();
}

static float phase_s(void)
{
    float n = now_s();
    if (s_base_s < 0.0f) s_base_s = n;
    float t = fmodf(n - s_base_s, SIM_PERIOD_S);
    if (t < 0.0f) t += SIM_PERIOD_S;
    return t;
}

const char *sim_sensor_phase_name(void)
{
    float t = phase_s();
    if (t < 8.0f)  return "上坡（0°→7°）";
    if (t < 16.0f) return "坡顶定点（7°）";
    if (t < 22.0f) return "半坡停车（7°）";
    if (t < 26.0f) return "半坡准备起步（7°）";
    return "起步驶离";
}

void sim_sensor_sample(float *front, float *pitch, float *roll, float *right)
{
    float t = phase_s();
    float p, f;
    if (t < 8.0f)       { p = 7.0f * (t / 8.0f);                  f = 140.0f - 10.0f * t; }
    else if (t < 16.0f) { p = 7.0f;                                f = 60.0f - 5.0f * (t - 8.0f); }
    else if (t < 22.0f) { p = 7.0f;                                f = 20.0f; }
    else if (t < 26.0f) { p = 7.0f;                                f = 20.0f; }
    else                { p = 7.0f * (1.0f - (t - 26.0f) / 4.0f);  f = 20.0f + 30.0f * (t - 26.0f); }

    if (front) *front = f;
    if (pitch) *pitch = p;
    if (roll)  *roll  = 1.2f * sinf(t * 6.2831853f / 6.0f);
    if (right) *right = 26.0f + 2.0f * sinf(t * 6.2831853f / 8.0f);
}

void sim_sensor_apply(Fusion_Data_t *d)
{
    if (!d) return;
    float front = 0, pitch = 0, roll = 0, right = 0;
    sim_sensor_sample(&front, &pitch, &roll, &right);

    if (sim_sensor_ch_sim(SIM_CH_UWB)) {
        d->distance_cm = front;
        d->uwb_valid   = true;
    }
    if (sim_sensor_ch_sim(SIM_CH_MPU)) {
        d->pitch_deg     = pitch;
        d->roll_deg      = roll;
        d->mpu6050_valid = true;
    }
    if (sim_sensor_ch_sim(SIM_CH_CAM)) {
        d->right_distance_cm = right;
        d->right_valid       = true;
    }
}
