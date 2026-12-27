#include "app_obd2.h"
#include "obd2_protocol.h"
#include "svc_interface.h"
#include <string.h>
#include <stdio.h>

/*
 * app_obd2.c — OBD-II 模拟器（ISO 15765-4 / ISO-TP + SAE J1979 + 7 组场景剧本）
 *
 * 本次补齐：
 *   1) ISO 15765-2 (ISO-TP) 完整四种 N_PCI：SF / FF / CF / FC，
 *      接收侧多帧重组 + 流控应答，发送侧长响应（Mode 09 VIN）分段发送；
 *   2) SAE J1979 编码严格对齐板端解析（修了 rpm 与 throttle 两处历史错配）；
 *   3) A~G 七套单次剧本 + 0x362 场景帧（完成标志给板端落库用）；
 *      0x363.D1 选组（0..6 指定场景，0xFF 随机）；
 *   4) 统一 door_closed 语义，剧本跑完停在 FINISH 不再无限循环；
 *   5) 场景数据与板端 sim_sensor.c 的 30s 模拟传感器曲线（前距/坡度）逐段时间对齐，
 *      默认单次运行（不自动循环），由板端 0x363(D0=0x01, D1=场景号) 选组并复位重跑。
 */

/* 单次运行：跑完停在 FINISH（done=1）等板端 0x363 复位，不再自动循环切换 A/B。
 * 需要无人循环演示时把 OBD2_AUTO_LOOP_DEFAULT 改回 1 即可。 */
#ifndef OBD2_AUTO_LOOP_DEFAULT
#define OBD2_AUTO_LOOP_DEFAULT   0
#endif
#define OBD2_LOOP_HOLD_MS        4000U   /* 自动循环模式下每套剧本跑完保持 4s（done=1） */

/* ==================== 场景阶段表 ====================
 * 每个阶段给出该阶段结束时的目标车速/转速/节气门，阶段内线性过渡，
 * 这样板端 scoring_engine 的状态机（PREPARE→UPHILL→STOP→START）能被真实驱动。
 */
typedef struct {
    uint16_t    dur_ms;
    uint8_t     gear;
    uint8_t     brake;
    uint8_t     handbrake;
    uint8_t     seatbelt;
    uint8_t     door_closed;
    uint8_t     turn_left;
    uint8_t     throttle;      /* 目标 % */
    uint8_t     speed;         /* 目标 km/h */
    uint16_t    rpm;           /* 目标 rpm */
    uint8_t     dtc;
    const char *name;
} scene_step_t;

/* ---- 场景 A：合格（30s 单次，与板端 sim_sensor.c 30s 模拟曲线时间轴对齐） ----
 * 板端模拟传感器曲线（周期 30s，见 dev/sim_sensor.c）：
 *   0-8s   上坡：   pitch 0→7°，前距 140→60cm   -> A0：D1 起步爬坡，车速 0→15
 *   8-16s  坡顶：   pitch 7°，  前距 60→20cm    -> A1：D1 减速贴线，车速 15→0
 *  16-22s  停车：   pitch 7→0°，前距 20cm       -> A2：定点停车，空挡+手刹，车速 0
 *  22-26s  准备：   pitch 0°，  前距 20cm       -> A3：准备起步，空挡+手刹，车速 0
 *  26-30s  驶离：   pitch 0°，  前距 20→140cm   -> A4：D1 起步驶离，车速 0→15
 * 合计 30000ms：车速为 0 的区间正好覆盖 16~26s（前距保持 20cm），
 * 26s 才开始加速（与视频曲线“前距开始变大”时刻一致），避免“UWB 不动车速还涨”。
 */
static const scene_step_t g_scene_pass[] = {
/* dur  gear brake hb belt door turn thr spd rpm  dtc name */
  { 8000, OBD2_GEAR_D1, 0,0,1,1,1, 35, 15, 2200,0, "A0_UPHILL"   }, /* 0-8s  上坡，左转灯常开 */
  { 8000, OBD2_GEAR_D1, 0,0,1,1,1, 15,  0, 1200,0, "A1_CREEP"    }, /* 8-16s 坡顶减速到 0 */
  { 6000, OBD2_GEAR_N,  1,1,1,1,1,  0,  0,  800,0, "A2_STOP"     }, /* 16-22s 停车：空挡+手刹，避免 R10/R15 */
  { 4000, OBD2_GEAR_N,  1,1,1,1,1,  0,  0,  800,0, "A3_READY"    }, /* 22-26s 准备起步，车速仍为 0 */
  { 4000, OBD2_GEAR_D1, 0,0,1,1,1, 35, 15, 2000,0, "A4_START"    }, /* 26-30s 起步驶离，转向灯常开避免 R11 */
};

/* ---- 场景 B：违规（30s 单次，同样对齐 sim_sensor 30s 曲线；反推 R01/R02/R10/R11/R13/R15/R16） ----
 *   0-8s   上坡：未系带+车门开（R01/R02），无转向灯，D1 车速 0→15
 *   8-16s  坡顶：D1 减速 15→0，其余违规保持
 *  16-20s  停车：D1 不挂空挡（R15）+不拉手刹（R10），车速 0（前距 20cm）
 *  20-22s  熄火：rpm 800→0（R13）
 *  22-26s  熄火保持：车速 0（仍对应前距 20cm）
 *  26-30s  起步：错挂 D 档（R16）+无转向灯（R11）+DTC，车速 0→15（前距 20→140cm）
 */
static const scene_step_t g_scene_violation[] = {
  { 8000, OBD2_GEAR_D1, 0,0,0,0,0, 35, 15, 2200,0, "B0_UPHILL"   }, /* 0-8s  未系带+车门开 */
  { 8000, OBD2_GEAR_D1, 0,0,0,0,0, 15,  0, 1200,0, "B1_CREEP"    }, /* 8-16s 坡顶减速到 0 */
  { 4000, OBD2_GEAR_D1, 1,0,0,0,0,  0,  0,  800,0, "B2_BAD_STOP" }, /* 16-20s 未挂空挡、未拉手刹 */
  { 2000, OBD2_GEAR_D1, 1,0,0,0,0,  0,  0,    0,1, "B3_STALL"    }, /* 20-22s 熄火：rpm→0 */
  { 4000, OBD2_GEAR_D1, 1,0,0,0,0,  0,  0,    0,1, "B4_STALL_HOLD" }, /* 22-26s 熄火保持（前距 20cm） */
  { 4000, OBD2_GEAR_D,  0,0,0,0,0, 35, 15, 2000,1, "B5_BAD_START"}, /* 26-30s 错档、无转向灯、DTC */
};

/* ---- 场景 C：仅未系带 + 车门开（R01/R02），其余流程全部规范（30s，对齐 sim 曲线） ---- */
static const scene_step_t g_scene_no_seatbelt[] = {
  { 8000, OBD2_GEAR_D1, 0,0,0,0,1, 35, 15, 2200,0, "C0_UPHILL"   }, /* 0-8s   未系带+车门开 */
  { 8000, OBD2_GEAR_D1, 0,0,0,0,1, 15,  0, 1200,0, "C1_CREEP"    }, /* 8-16s  坡顶减速 15→0 */
  { 6000, OBD2_GEAR_N,  1,1,0,0,1,  0,  0,  800,0, "C2_STOP"     }, /* 16-22s 规范停车：N 挡+手刹 */
  { 4000, OBD2_GEAR_N,  1,1,0,0,1,  0,  0,  800,0, "C3_READY"    }, /* 22-26s 准备起步 */
  { 4000, OBD2_GEAR_D1, 0,0,0,0,1, 35, 15, 2000,0, "C4_START"    }, /* 26-30s 规范起步：1 挡+左转灯 */
};
/* 预期：R01 未系安全带(不合格) + R02 车门未关(不合格) → 0 分；无其他扣分 */

/* ---- 场景 D：仅停车未挂空挡 / 未拉手刹（R10/R15），其余规范 ---- */
static const scene_step_t g_scene_bad_park[] = {
  { 8000, OBD2_GEAR_D1, 0,0,1,1,1, 35, 15, 2200,0, "D0_UPHILL"   }, /* 0-8s   上坡规范 */
  { 8000, OBD2_GEAR_D1, 0,0,1,1,1, 15,  0, 1200,0, "D1_CREEP"    }, /* 8-16s  减速到 0 */
  { 6000, OBD2_GEAR_D1, 1,0,1,1,1,  0,  0,  800,0, "D2_BAD_STOP" }, /* 16-22s 停稳但保持 D1 挡、不拉手刹 */
  { 4000, OBD2_GEAR_D1, 1,0,1,1,1,  0,  0,  800,0, "D3_READY"    }, /* 22-26s 仍 D1 挡、手刹未拉 */
  { 4000, OBD2_GEAR_D1, 0,0,1,1,1, 35, 15, 2000,0, "D4_START"    }, /* 26-30s 规范起步（1 挡+左转灯） */
};
/* 预期：R10 停车未拉手刹(-10) + R15 停车未挂空挡(-10) → 80 分仍合格（扣分不致命） */

/* ---- 场景 E：仅熄火（R13），其余规范 ---- */
static const scene_step_t g_scene_stall[] = {
  { 8000, OBD2_GEAR_D1, 0,0,1,1,1, 35, 15, 2200,0, "E0_UPHILL"   }, /* 0-8s   上坡规范 */
  { 8000, OBD2_GEAR_D1, 0,0,1,1,1, 15,  0, 1200,0, "E1_CREEP"    }, /* 8-16s  减速到 0 */
  { 4000, OBD2_GEAR_N,  1,1,1,1,1,  0,  0,  800,0, "E2_STOP"     }, /* 16-20s 规范停车 N+手刹 */
  { 2000, OBD2_GEAR_N,  1,1,1,1,1,  0,  0,    0,1, "E3_STALL"    }, /* 20-22s 熄火：rpm 瞬降 0 */
  { 4000, OBD2_GEAR_N,  1,1,1,1,1,  0,  0,    0,1, "E4_STALL_HOLD" }, /* 22-26s 熄火保持 */
  { 4000, OBD2_GEAR_D1, 0,0,1,1,1, 35, 15, 2000,0, "E5_RESTART"  }, /* 26-30s 重新起步（故障灯灭） */
};
/* 预期：R13 熄火(-10) → 90 分合格 */

/* ---- 场景 F：仅起步错档 + 未开左转向灯（R11/R16），其余规范 ---- */
static const scene_step_t g_scene_bad_start[] = {
  { 8000, OBD2_GEAR_D1, 0,0,1,1,0, 35, 15, 2200,0, "F0_UPHILL"   }, /* 0-8s   上坡（全程不开转向灯） */
  { 8000, OBD2_GEAR_D1, 0,0,1,1,0, 15,  0, 1200,0, "F1_CREEP"    }, /* 8-16s  减速到 0 */
  { 6000, OBD2_GEAR_N,  1,1,1,1,0,  0,  0,  800,0, "F2_STOP"     }, /* 16-22s 规范停车 */
  { 4000, OBD2_GEAR_N,  1,1,1,1,0,  0,  0,  800,0, "F3_READY"    }, /* 22-26s 准备起步 */
  { 4000, OBD2_GEAR_D,  0,0,1,1,0, 35, 15, 2000,0, "F4_BAD_START"}, /* 26-30s 错挂 D 挡起步、转向灯未开 */
};
/* 预期：R11 起步未开左转向灯(-10) + R16 起步档位不正确(-10) → 80 分合格 */

/* ---- 场景 G：组合违规（未系带 R01 + 停车未拉手刹 R10 + 错档起步 R16） ---- */
static const scene_step_t g_scene_mixed[] = {
  { 8000, OBD2_GEAR_D1, 0,0,0,1,1, 35, 15, 2200,0, "G0_UPHILL"   }, /* 0-8s   未系带（车门已关） */
  { 8000, OBD2_GEAR_D1, 0,0,0,1,1, 15,  0, 1200,0, "G1_CREEP"    }, /* 8-16s  减速到 0 */
  { 6000, OBD2_GEAR_N,  1,0,0,1,1,  0,  0,  800,0, "G2_BAD_STOP" }, /* 16-22s 空挡正确，但未拉手刹 */
  { 4000, OBD2_GEAR_N,  1,0,0,1,1,  0,  0,  800,0, "G3_READY"    }, /* 22-26s 仍不拉手刹 */
  { 4000, OBD2_GEAR_D,  0,0,0,1,1, 35, 15, 2000,0, "G4_BAD_START"}, /* 26-30s 错挂 D 挡起步（左转灯已开） */
};
/* 预期：R01 未系安全带(不合格) + R10(-10) + R16(-10) → 0 分不合格 */

typedef struct {
    const scene_step_t *steps;
    uint8_t  count;
    uint8_t  id;            /* 0x362.D0：OBD2_SCENE_PASS / VIOLATION */
    uint8_t  violation_mask;/* 0x362.D4 */
    const char *title;
} scene_t;

#define SCENE_ENTRY(arr, id, mask, title) \
    { arr, (uint8_t)(sizeof(arr)/sizeof(arr[0])), (id), (uint8_t)(mask), title }

static const scene_t g_scenes[OBD2_SCENE_COUNT] = {
    SCENE_ENTRY(g_scene_pass,         OBD2_SCENE_PASS,         0x00U, "A_PASS"),
    SCENE_ENTRY(g_scene_violation,    OBD2_SCENE_VIOLATION,
                OBD2_VB_NO_SEATBELT|OBD2_VB_DOOR_OPEN|
                OBD2_VB_NO_HANDBRAKE|OBD2_VB_NO_TURN_SIGNAL|
                OBD2_VB_ENGINE_STALL|OBD2_VB_GEAR_NEUTRAL|
                OBD2_VB_GEAR_WRONG,                               "B_VIOL"),
    SCENE_ENTRY(g_scene_no_seatbelt,  OBD2_SCENE_NO_SEATBELT,
                OBD2_VB_NO_SEATBELT|OBD2_VB_DOOR_OPEN,            "C_SEATDOOR"),
    SCENE_ENTRY(g_scene_bad_park,     OBD2_SCENE_BAD_PARK,
                OBD2_VB_NO_HANDBRAKE|OBD2_VB_GEAR_NEUTRAL,        "D_BADPARK"),
    SCENE_ENTRY(g_scene_stall,        OBD2_SCENE_STALL,
                OBD2_VB_ENGINE_STALL,                             "E_STALL"),
    SCENE_ENTRY(g_scene_bad_start,    OBD2_SCENE_BAD_START,
                OBD2_VB_NO_TURN_SIGNAL|OBD2_VB_GEAR_WRONG,        "F_BADSTART"),
    SCENE_ENTRY(g_scene_mixed,        OBD2_SCENE_MIXED,
                OBD2_VB_NO_SEATBELT|OBD2_VB_NO_HANDBRAKE|
                OBD2_VB_GEAR_WRONG,                               "G_MIXED"),
};
#undef SCENE_ENTRY

/* ==================== 全局状态 ==================== */
static obd2_vehicle_t g_veh;
static uint8_t      g_scene_idx = OBD2_SCENE_PASS_IDX;
static uint8_t      g_phase;
static uint32_t     g_phase_ms;
static obd2_mode_t  g_mode  = OBD2_MODE_AUTO;
static uint8_t      g_pause = 0;
static uint8_t      g_done  = 0;      /* 剧本单次完成标志 */
static uint8_t      g_auto_loop = OBD2_AUTO_LOOP_DEFAULT;
static uint32_t     g_done_hold_ms = 0;

/* 阶段内线性插值起点 */
static uint8_t      g_from_speed, g_from_throttle;
static uint16_t     g_from_rpm;

/* ISO-TP 接收（重组板端多帧请求） */
typedef struct {
    uint8_t  active;
    uint16_t expected;
    uint16_t received;
    uint8_t  sn;
    uint32_t last_ms;
    uint8_t  buf[ISOTP_MSG_MAX];
} isotp_rx_t;

/* ISO-TP 发送（长响应分段，等待板端 FC） */
typedef struct {
    uint8_t  active;
    uint8_t  fc_ok;
    uint16_t len;
    uint16_t sent;
    uint8_t  sn;
    uint8_t  buf[ISOTP_MSG_MAX];
} isotp_tx_t;

static isotp_rx_t g_rx;
static isotp_tx_t g_tx;
static uint16_t   g_isotp_rx_frames;
static uint16_t   g_isotp_multi_frames;

/* VIN（Mode 09 PID 02）：3 字节头 + 17 字节，必然走多帧 */
static const uint8_t g_vin_payload[] = {
    OBD2_RESP_VEHICLE_INFO, OBD2_PID_VIN, 0x01,
    'L','Z','2','3','1','0','3','6','0','6','5','B','Y','Z','J','0','1'
};

/* ==================== 底层发送 ==================== */
/* ISO 15765-4 要求诊断帧 DLC=8，不足补 0x00（与 can_test.sh 请求一致） */
static void CanSend8(uint32_t id, const uint8_t *payload, uint8_t n)
{
    uint8_t buf[8];
    if (n > 8) n = 8;
    memset(buf, 0, sizeof(buf));
    if (n) memcpy(buf, payload, n);
    svc_interface.can.Send(id, buf, 8, 20);
}

/* ==================== 场景推进 ==================== */
static uint8_t lerp_u8(uint8_t from, uint8_t to, uint32_t elapsed, uint16_t dur)
{
    int v;
    if (dur == 0) return to;
    if (elapsed >= dur) return to;
    v = (int)from + ((int)to - (int)from) * (int)elapsed / (int)dur;
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    return (uint8_t)v;
}

static uint16_t lerp_u16(uint16_t from, uint16_t to, uint32_t elapsed, uint16_t dur)
{
    int v;
    if (dur == 0) return to;
    if (elapsed >= dur) return to;
    v = (int)from + ((int)to - (int)from) * (int)elapsed / (int)dur;
    if (v < 0) v = 0;
    return (uint16_t)v;
}

static void Obd2_SimStep(uint32_t dt_ms)
{
    const scene_t *sc;
    const scene_step_t *st;

    if (g_pause) return;
    if (g_mode == OBD2_MODE_MANUAL) {
        g_veh.rpm = 800U + g_veh.throttle * 20U;
        if (g_veh.rpm > 3000U) g_veh.rpm = 3000U;
        return;
    }
    if (g_done) {
        if (!g_auto_loop) return;   /* 单次模式：跑完停在 FINISH */
        g_done_hold_ms += dt_ms;
        if (g_done_hold_ms >= OBD2_LOOP_HOLD_MS) {
            uint8_t next = (uint8_t)((g_scene_idx + 1U) % OBD2_SCENE_COUNT);
            Svc_Uart_Printf(&svc_interface.uart,
                "[OBD2] AUTO-LOOP -> %s\r\n", g_scenes[next].title);
            Obd2_SetScenario(next);
        }
        return;
    }

    sc = &g_scenes[g_scene_idx];
    if (g_phase >= sc->count) { g_done = 1; return; }
    st = &sc->steps[g_phase];

    g_phase_ms += dt_ms;

    /* 开关量：阶段内保持恒定 */
    g_veh.gear        = st->gear;
    g_veh.brake       = st->brake;
    g_veh.handbrake   = st->handbrake;
    g_veh.seatbelt    = st->seatbelt;
    g_veh.door_closed = st->door_closed;
    g_veh.left_turn   = st->turn_left;
    g_veh.dtc_present = st->dtc;

    /* 模拟量：阶段内线性过渡（目标 rpm=0 视为熄火：瞬间掉到 0，不做慢速斜坡，
     * 否则板端 R13「转速从 >500 掉到 <200」的熄火判据在斜坡中永远不满足） */
    g_veh.speed    = lerp_u8 (g_from_speed,    st->speed,    g_phase_ms, st->dur_ms);
    g_veh.throttle = lerp_u8 (g_from_throttle, st->throttle, g_phase_ms, st->dur_ms);
    g_veh.rpm      = (st->rpm == 0U) ? 0U : lerp_u16(g_from_rpm, st->rpm, g_phase_ms, st->dur_ms);
    g_veh.coolant  = (uint8_t)(85U + (HAL_GetTick() / 1000U) % 3U);

    if (g_phase_ms >= st->dur_ms) {
        g_from_speed    = st->speed;
        g_from_throttle = st->throttle;
        g_from_rpm      = st->rpm;
        g_phase_ms = 0;
        g_phase++;
        if (g_phase >= sc->count) {
            g_phase = (uint8_t)(sc->count - 1U);
            g_done  = 1;
            Svc_Uart_Printf(&svc_interface.uart,
                "[OBD2] scenario %s DONE, 0x362.D2=1\r\n", sc->title);
        }
    }
}

/* ==================== 自定义车身帧广播 ==================== */
static void Obd2_SendBody(void)
{
    uint8_t basic[8]   = {0};
    uint8_t status[8]  = {0};
    uint8_t scene[8]   = {0};
    const scene_t *sc  = &g_scenes[g_scene_idx];

    /* 0x360: D0=gear D1=brake D2=handbrake */
    basic[0] = g_veh.gear;
    basic[1] = g_veh.brake;
    basic[2] = g_veh.handbrake;
    svc_interface.can.Send(OBD2_ID_BODY_BASIC, basic, 3, 20);

    /* 0x361: D0=seatbelt D1=door_closed D2=turn_left */
    status[0] = g_veh.seatbelt;
    status[1] = g_veh.door_closed;
    status[2] = g_veh.left_turn;
    svc_interface.can.Send(OBD2_ID_BODY_STATUS, status, 3, 20);

    /* 0x362: D0=scenario D1=phase D2=done D3=phase_count D4=violation_mask D5=0 */
    scene[0] = sc->id;
    scene[1] = g_phase;
    scene[2] = g_done;
    scene[3] = sc->count;
    scene[4] = sc->violation_mask;
    scene[5] = 0;
    svc_interface.can.Send(OBD2_ID_SCENARIO, scene, 6, 20);
}

/* ==================== ISO-TP 发送（长响应） ==================== */
static void isotp_send(uint32_t resp_id, const uint8_t *payload, uint16_t len)
{
    uint8_t f[8];

    if (len == 0 || len > ISOTP_MSG_MAX) return;

    if (len <= ISOTP_SF_DL_MAX) {
        memset(f, 0, sizeof(f));
        f[0] = (uint8_t)(ISOTP_PCI_SF << 4) | (uint8_t)len;
        memcpy(&f[1], payload, len);
        CanSend8(resp_id, f, 8);
        return;
    }

    /* 首帧 FF：PCI=1, 12bit 长度, 6 字节数据 */
    memset(f, 0, sizeof(f));
    f[0] = (uint8_t)((ISOTP_PCI_FF << 4) | ((len >> 8) & 0x0FU));
    f[1] = (uint8_t)(len & 0xFFU);
    memcpy(&f[2], payload, ISOTP_FF_DL_MAX);
    CanSend8(resp_id, f, 8);

    memset(&g_tx, 0, sizeof(g_tx));
    memcpy(g_tx.buf, payload, len);
    g_tx.len    = len;
    g_tx.sent   = ISOTP_FF_DL_MAX;
    g_tx.sn     = 1;
    g_tx.active = 1;
    g_tx.fc_ok  = 0;      /* 等板端 Flow Control */
    g_isotp_multi_frames++;
}

/* 任务循环里 pump：收到 FC 后按 STmin 逐帧发 CF */
static void isotp_tx_pump(void)
{
    uint8_t f[8];
    uint16_t n;

    if (!g_tx.active || !g_tx.fc_ok) return;

    n = (uint16_t)(g_tx.len - g_tx.sent);
    if (n > ISOTP_CF_DL_MAX) n = ISOTP_CF_DL_MAX;

    memset(f, 0, sizeof(f));
    f[0] = (uint8_t)((ISOTP_PCI_CF << 4) | (g_tx.sn & ISOTP_CF_SN_MASK));
    memcpy(&f[1], &g_tx.buf[g_tx.sent], n);
    CanSend8(OBD2_ID_RESPONSE, f, 8);

    g_tx.sent = (uint16_t)(g_tx.sent + n);
    g_tx.sn   = (uint8_t)((g_tx.sn + 1U) & ISOTP_CF_SN_MASK);
    if (g_tx.sent >= g_tx.len) g_tx.active = 0;
}

/* ==================== SAE J1979 诊断分发 ==================== */
static void isotp_on_message(const uint8_t *m, uint16_t len)
{
    uint8_t resp[24];
    uint8_t svc, n = 0;

    if (len < 2) return;
    svc = m[0];

    switch (svc) {
    case OBD2_SVC_SHOW_DATA: {
        uint8_t pid = m[1];
        resp[0] = OBD2_RESP_SHOW_DATA;
        resp[1] = pid;
        n = 2;
        switch (pid) {
        case OBD2_PID_ENGINE_RPM: {
            /* SAE J1979: RPM = ((A*256)+B)/4  →  ECU 编码 v = rpm*4
               历史 bug：旧版写 v=rpm/4，板端再 /4 得到 rpm/16，已修正 */
            uint32_t v = (uint32_t)g_veh.rpm * 4U;
            if (v > 0xFFFFU) v = 0xFFFFU;
            resp[2] = (uint8_t)(v >> 8);
            resp[3] = (uint8_t)(v & 0xFFU);
            n = 4;
        } break;
        case OBD2_PID_VEHICLE_SPEED:
            resp[2] = g_veh.speed;                       /* A = km/h */
            n = 3;
            break;
        case OBD2_PID_COOLANT_TEMP:
            resp[2] = (uint8_t)(g_veh.coolant + 40U);   /* A = ℃ + 40 */
            n = 3;
            break;
        case OBD2_PID_THROTTLE_POS:
            /* SAE J1979: throttle% = A*100/255 → A = pct*255/100
               历史 bug：旧版直接发 pct，板端算成 pct*100/255，已修正 */
            resp[2] = (uint8_t)((uint16_t)g_veh.throttle * 255U / 100U);
            n = 3;
            break;
        case OBD2_PID_ENGINE_LOAD:
            /* 无独立负荷模型，用节气门近似（同样按 A*100/255 编码） */
            resp[2] = (uint8_t)((uint16_t)g_veh.throttle * 255U / 100U);
            n = 3;
            break;
        default:
            resp[0] = 0x03;
            resp[1] = OBD2_NRC_SERVICE;
            resp[2] = OBD2_SVC_SHOW_DATA;
            resp[3] = OBD2_NRC_SUBFUNC_NOTSUP;
            n = 4;
            break;
        }
        isotp_send(OBD2_ID_RESPONSE, resp, n);
        break;
    }

    case OBD2_SVC_SHOW_DTC:
        resp[0] = OBD2_RESP_SHOW_DTC;
        if (g_veh.dtc_present) { resp[1] = 0x01; resp[2] = 0x00; } /* P0100 */
        else                   { resp[1] = 0x00; resp[2] = 0x00; }
        isotp_send(OBD2_ID_RESPONSE, resp, 3);
        break;

    case OBD2_SVC_VEHICLE_INFO:
        if (m[1] == OBD2_PID_VIN) {
            /* 20 字节 → FF(6) + CF(7) + CF(7)，用来现场证明 ISO-TP 多帧+流控可用 */
            isotp_send(OBD2_ID_RESPONSE, g_vin_payload, (uint16_t)sizeof(g_vin_payload));
        } else {
            resp[0] = 0x03; resp[1] = OBD2_NRC_SERVICE;
            resp[2] = OBD2_SVC_VEHICLE_INFO; resp[3] = OBD2_NRC_SUBFUNC_NOTSUP;
            isotp_send(OBD2_ID_RESPONSE, resp, 4);
        }
        break;

    default:
        resp[0] = 0x03; resp[1] = OBD2_NRC_SERVICE;
        resp[2] = svc;  resp[3] = OBD2_NRC_SUBFUNC_NOTSUP;
        isotp_send(OBD2_ID_RESPONSE, resp, 4);
        break;
    }
}

/* ==================== ISO-TP 接收（重组 + 流控应答） ==================== */
static void isotp_rx_reset(void)
{
    memset(&g_rx, 0, sizeof(g_rx));
}

static void isotp_handle_frame(const CAN_RxMsg_t *rx)
{
    uint8_t pci, d0;
    uint16_t n;

    d0  = rx->data[0];
    pci = ISOTP_PCI_TYPE(d0);
    g_isotp_rx_frames++;

    switch (pci) {
    case ISOTP_PCI_SF: {
        n = ISOTP_SF_DL(d0);
        if (n == 0 || n > 7) return;
        isotp_rx_reset();
        isotp_on_message(&rx->data[1], n);
        break;
    }

    case ISOTP_PCI_FF: {
        uint8_t fc[8] = {0};
        n = ISOTP_FF_DL(d0, rx->data[1]);
        if (n < 8 || n > ISOTP_MSG_MAX) return;   /* 长度不合法，丢弃 */
        isotp_rx_reset();
        g_rx.active   = 1;
        g_rx.expected = n;
        g_rx.received = ISOTP_FF_DL_MAX;
        g_rx.sn       = 1;
        g_rx.last_ms  = HAL_GetTick();
        memcpy(g_rx.buf, &rx->data[2], ISOTP_FF_DL_MAX);

        /* Flow Control: CTS, BS=0, STmin=5ms */
        fc[0] = (uint8_t)((ISOTP_PCI_FC << 4) | ISOTP_FC_CTS);
        fc[1] = ISOTP_FC_BS;
        fc[2] = ISOTP_FC_STMIN_MS;
        CanSend8(OBD2_ID_RESPONSE, fc, 8);
        break;
    }

    case ISOTP_PCI_CF: {
        if (!g_rx.active) return;
        if ((d0 & ISOTP_CF_SN_MASK) != g_rx.sn) { isotp_rx_reset(); return; }
        n = (uint16_t)(g_rx.expected - g_rx.received);
        if (n > ISOTP_CF_DL_MAX) n = ISOTP_CF_DL_MAX;
        memcpy(&g_rx.buf[g_rx.received], &rx->data[1], n);
        g_rx.received = (uint16_t)(g_rx.received + n);
        g_rx.sn       = (uint8_t)((g_rx.sn + 1U) & ISOTP_CF_SN_MASK);
        g_rx.last_ms  = HAL_GetTick();
        if (g_rx.received >= g_rx.expected) {
            isotp_on_message(g_rx.buf, g_rx.expected);
            isotp_rx_reset();
        }
        break;
    }

    case ISOTP_PCI_FC:
        /* 板端回的流控帧：CTS 才允许继续发连续帧 */
        if (g_tx.active && (d0 & 0x0FU) == ISOTP_FC_CTS) g_tx.fc_ok = 1;
        else if (g_tx.active) g_tx.active = 0;
        break;

    default:
        break;
    }
}

static void Obd2_HandleCanFrame(CAN_RxMsg_t *rx)
{
    uint32_t id = rx->id;

    /* 板端训练控制帧 0x363：D0=0x01 → 复位到阶段 0 从头开始；
     * D1（可选）= 场景序号 0..6 指定本组剧本，0xFF=随机挑一组（不与当前重复），
     * 不带 D1 或 D1 越界 → 保持当前场景复位。板端点「开始训练/继续」发这一帧，
     * 板端随后看到 0x362 phase=0 && done=0 即开始计分。 */
    if (id == OBD2_ID_TRAIN_CTRL && rx->len >= 1 && rx->data[0] == 0x01U) {
        uint8_t sel = (rx->len >= 2U) ? rx->data[1] : 0xFFU;
        if (sel == 0xFFU) {
            /* 随机选组：HAL_GetTick 做 LCG 种子，避免选中与当前相同的场景 */
            uint32_t r = HAL_GetTick() * 1103515245U + 12345U;
            uint8_t idx = (uint8_t)((r >> 16) % OBD2_SCENE_COUNT);
            if (idx == g_scene_idx) idx = (uint8_t)((idx + 1U) % OBD2_SCENE_COUNT);
            Obd2_SetScenario(idx);
            Svc_Uart_Printf(&svc_interface.uart,
                "[TRAIN] START flag <- board, RANDOM pick idx=%u %s\r\n",
                (unsigned)idx, g_scenes[idx].title);
        } else {
            if (sel < OBD2_SCENE_COUNT) {
                Obd2_SetScenario(sel);
                Svc_Uart_Printf(&svc_interface.uart,
                    "[TRAIN] START flag <- board, select idx=%u %s\r\n",
                    (unsigned)sel, g_scenes[sel].title);
            } else {
                Obd2_ResetScenario();
                Svc_Uart_Printf(&svc_interface.uart,
                    "[TRAIN] START flag <- board, restart %s\r\n",
                    g_scenes[g_scene_idx].title);
            }
        }
        return;
    }

    /* 功能寻址 0x7DF 或物理寻址 0x7E0~0x7E7 */
    if (id == OBD2_ID_FUNC_REQUEST ||
        (id >= OBD2_ID_PHYS_REQ_MIN && id <= OBD2_ID_PHYS_REQ_MAX)) {
        isotp_handle_frame(rx);
    }
}

/* ==================== 对外接口 ==================== */
void Obd2_GetVehicleState(obd2_vehicle_t *v) { if (v) *v = g_veh; }

void Obd2_SetScenario(uint8_t idx)
{
    if (idx >= OBD2_SCENE_COUNT) idx = OBD2_SCENE_PASS_IDX;
    g_scene_idx = idx;
    g_phase     = 0;
    g_phase_ms  = 0;
    g_done      = 0;
    g_done_hold_ms = 0;
    g_pause     = 0;
    g_from_speed    = 0;
    g_from_throttle = 0;
    g_from_rpm      = 800;
    memset(&g_veh, 0, sizeof(g_veh));
    g_veh.rpm         = 800;
    g_veh.door_closed = OBD2_DOOR_CLOSED;
    g_veh.handbrake   = 1;
    g_veh.brake       = 1;
    isotp_rx_reset();
    memset(&g_tx, 0, sizeof(g_tx));
    Svc_Uart_Printf(&svc_interface.uart,
        "[OBD2] scenario -> %s (%d steps)\r\n",
        g_scenes[idx].title, (int)g_scenes[idx].count);
}

uint8_t Obd2_GetScenario(void)      { return g_scenes[g_scene_idx].id; }
uint8_t Obd2_GetScenarioIndex(void) { return g_scene_idx; }
const char *Obd2_GetScenarioTitle(void) { return g_scenes[g_scene_idx].title; }
uint8_t Obd2_GetPhase(void)         { return g_phase; }
uint8_t Obd2_GetPhaseCount(void)    { return g_scenes[g_scene_idx].count; }
uint8_t Obd2_IsScenarioDone(void)   { return g_done; }
uint8_t Obd2_GetViolationMask(void) { return g_scenes[g_scene_idx].violation_mask; }
const char *Obd2_GetPhaseName(void)
{
    const scene_t *sc = &g_scenes[g_scene_idx];
    uint8_t p = (g_phase < sc->count) ? g_phase : (uint8_t)(sc->count - 1U);
    return sc->steps[p].name;
}

/* 场景总时长 / 已播放时长（ms）：供 OLED 场景进度页画进度条与剩余秒 */
uint32_t Obd2_GetSceneTotalMs(void)
{
    const scene_t *sc = &g_scenes[g_scene_idx];
    uint32_t t = 0;
    uint8_t i;
    for (i = 0; i < sc->count; i++) t += sc->steps[i].dur_ms;
    return t;
}

uint32_t Obd2_GetSceneElapsedMs(void)
{
    const scene_t *sc = &g_scenes[g_scene_idx];
    uint32_t t = 0;
    uint8_t i;
    for (i = 0; i < g_phase && i < sc->count; i++) t += sc->steps[i].dur_ms;
    if (g_phase < sc->count) {
        t += g_done ? sc->steps[g_phase].dur_ms : g_phase_ms;
    }
    return t;
}

void Obd2_ResetScenario(void)
{
    Obd2_SetScenario(g_scene_idx);
}

void Obd2_SetAutoLoop(int on)
{
    g_auto_loop = (uint8_t)(on ? 1 : 0);
    g_done_hold_ms = 0;
    Svc_Uart_Printf(&svc_interface.uart, "[OBD2] auto-loop %s\r\n",
                    g_auto_loop ? "ON" : "OFF");
}
int Obd2_IsAutoLoop(void) { return (int)g_auto_loop; }

void Obd2_SetMode(obd2_mode_t mode)
{
    g_mode = mode;
    if (mode == OBD2_MODE_AUTO) Obd2_ResetScenario();
}
obd2_mode_t Obd2_GetMode(void) { return g_mode; }
void Obd2_Pause(int pause)     { g_pause = (uint8_t)(pause ? 1 : 0); }
int  Obd2_IsPaused(void)       { return (int)g_pause; }

void Obd2_SetSpeed(uint8_t kmh)        { g_veh.speed = kmh; }
void Obd2_SetThrottle(uint8_t pct)     { g_veh.throttle = pct; }
void Obd2_SetGear(uint8_t gear)        { g_veh.gear = gear; }
void Obd2_SetHandbrake(uint8_t on)     { g_veh.handbrake = (uint8_t)(on ? 1 : 0); }
void Obd2_SetBrake(uint8_t on)         { g_veh.brake = (uint8_t)(on ? 1 : 0); }
void Obd2_SetLeftTurn(uint8_t on)      { g_veh.left_turn = (uint8_t)(on ? 1 : 0); }
void Obd2_SetSeatbelt(uint8_t on)      { g_veh.seatbelt = (uint8_t)(on ? 1 : 0); }
void Obd2_SetDoorClosed(uint8_t on)    { g_veh.door_closed = (uint8_t)(on ? 1 : 0); }
void Obd2_SetDtc(uint8_t present)      { g_veh.dtc_present = (uint8_t)(present ? 1 : 0); }
void Obd2_SetRpm(uint16_t rpm)         { g_veh.rpm = rpm; }

uint16_t Obd2_GetIsotpRxFrames(void)     { return g_isotp_rx_frames; }
uint16_t Obd2_GetIsotpMultiFrames(void)  { return g_isotp_multi_frames; }

/* ==================== 模拟器主任务 ==================== */
void App_Obd2_Task(void *argument)
{
    CAN_RxMsg_t rx;

    (void)argument;
    Svc_Uart_Printf(&svc_interface.uart,
        "[OBD2] ISO15765-4/ISO-TP simulator start (11bit 500k, auto-loop=%s)\r\n",
        g_auto_loop ? "ON" : "OFF");

    Obd2_SetScenario(OBD2_SCENE_PASS_IDX);

    /* 场景时钟按真实毫秒推进：主循环里 osDelay + 收发耗时往往 >100ms，
     * 固定按 100ms 计数会让整套剧本被拉长到 32~34s，与板端 30s 模拟传感器
     * 曲线越跑越不同步；这里用 HAL_GetTick 的实测间隔做 dt，剧本 30000ms
     * 就严格对应 30s 墙钟。同时把轮询周期降到 20ms，0x363 复位响应更快。 */
    {
        uint32_t last_tick = HAL_GetTick();

        while (1)
        {
            while (svc_interface.can.RecvFrame(&rx, 0) > 0) {
                Obd2_HandleCanFrame(&rx);
            }

            /* ISO-TP 重组超时保护（1s 无后续 CF 则丢弃） */
            if (g_rx.active && (HAL_GetTick() - g_rx.last_ms) > 1000U) isotp_rx_reset();

            isotp_tx_pump();       /* 按 STmin 发连续帧 */

            {
                uint32_t now = HAL_GetTick();
                uint32_t dt  = now - last_tick;
                last_tick = now;
                if (dt > 250U) dt = 250U;   /* 异常阻塞后限制单步跨度 */
                if (dt > 0U) Obd2_SimStep(dt);
            }

            Obd2_SendBody();
            osDelay(20);
        }
    }
}
