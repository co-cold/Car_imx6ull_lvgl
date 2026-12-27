/*
 * sim_sensor.c — 演示用模拟传感器数据源（30 秒一轮坡道流程）
 *
 * 模拟曲线（周期 30s）：
 *   0-8s   上坡：pitch 0°→7°，前距 140→60cm
 *   8-16s  坡顶定点：pitch 7°，前距 60→20cm
 *   16-22s 停车到位：pitch 7°→0°，前距 20cm
 *   22-26s 准备起步：pitch 0°，前距 20cm
 *   26-30s 起步驶离：pitch 0°，前距 20→140cm
 *   横滚 roll 小幅摆动；车边距 24~28cm（安全范围，不触发 R05/R06/R14）
 */
#include "sim_sensor.h"
#include <math.h>
#include <time.h>

#define SIM_PERIOD_S 30.0f

static bool s_enabled = true;   /* 默认开启：训练仪表使用模拟数据 */

static float now_s(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (float)ts.tv_sec + (float)ts.tv_nsec / 1e9f;
}

void sim_sensor_set_enabled(bool on) { s_enabled = on; }
bool sim_sensor_enabled(void) { return s_enabled; }

static float phase_s(void)
{
    float t = fmodf(now_s(), SIM_PERIOD_S);
    if (t < 0.0f) t += SIM_PERIOD_S;
    return t;
}

const char *sim_sensor_phase_name(void)
{
    float t = phase_s();
    if (t < 8.0f)  return "上坡（0°→7°）";
    if (t < 16.0f) return "坡顶定点（7°）";
    if (t < 22.0f) return "停车到位";
    if (t < 26.0f) return "准备起步";
    return "起步驶离";
}

void sim_sensor_sample(float *front, float *pitch, float *roll, float *right)
{
    float t = phase_s();
    float p, f;
    if (t < 8.0f)       { p = 7.0f * (t / 8.0f);                  f = 140.0f - 10.0f * t; }
    else if (t < 16.0f) { p = 7.0f;                                f = 60.0f - 5.0f * (t - 8.0f); }
    else if (t < 22.0f) { p = 7.0f * (1.0f - (t - 16.0f) / 6.0f);  f = 20.0f; }
    else if (t < 26.0f) { p = 0.0f;                                f = 20.0f; }
    else                { p = 0.0f;                                f = 20.0f + 30.0f * (t - 26.0f); }

    if (front) *front = f;
    if (pitch) *pitch = p;
    if (roll)  *roll  = 1.2f * sinf(t * 6.2831853f / 6.0f);
    if (right) *right = 26.0f + 2.0f * sinf(t * 6.2831853f / 8.0f);
}

void sim_sensor_apply(Fusion_Data_t *d)
{
    if (!d) return;
    sim_sensor_sample(&d->distance_cm, &d->pitch_deg, &d->roll_deg, &d->right_distance_cm);
    d->uwb_valid     = true;
    d->mpu6050_valid = true;
    d->right_valid   = true;
}
