/*
 * scoring_engine.c — 坡道定点停车与起步评分引擎实现
 *
 * 状态机推进逻辑：
 *   IDLE    → PREPARE  (点击开始)
 *   PREPARE → UPHILL   (安全带+车门+手刹 且 车速>0 坡度>5°)
 *   UPHILL  → STOP     (车速=0 持续>1s)
 *   STOP    → START    (后溜>0 或 车速>0 持续>2s)
 *   START   → FINISH   (手动结束 或 达到不合格条件)
 *
 * 后溜积分：STOP 状态后车速为负时，实时累积 rollback_cm
 * 起步超时：STOP 状态开始计时，超 30s 触发 R09
 */

#include "scoring_engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/time.h>

/* ========== 内部常量 ========== */
#define MAX_EVENTS          64
#define STOP_HOLD_MS        1000    /* 车速=0 持续 1 秒判定为停车 */
#define START_HOLD_MS       2000    /* 车速>0 持续 2 秒判定为起步 */
#define FEED_INTERVAL_S     0.05f   /* 喂数据周期 50ms = 0.05s */
#define PARK_VIOLATION_HOLD_MS 500U /* 停车违规(未拉手刹/未挂空挡)需持续 0.5s 才计：
                                     * 避免起步瞬间刚松手刹/挂挡、车速还没起来（<0.3km/h）
                                     * 的那几十毫秒被误判为“停车未拉/未挂” */

/* ========== 内部状态 ========== */
static struct {
    /* 配置 */
    scoring_config_t cfg;

    /* 回调 */
    score_event_cb_t  event_cb;
    state_change_cb_t state_cb;
    void             *user_data;

    /* 状态机 */
    train_state_t     state;

    /* 学员 */
    char              student_id[16];
    char              subject[32];

    /* 车辆状态快照（上一帧） */
    float             prev_speed_kmh;
    float             prev_engine_rpm;

    /* 停车计时 */
    uint64_t          stop_enter_ms;      /* 进入 STOP 的时刻 */
    uint64_t          speed_zero_start_ms;/* 车速首次=0 的时刻 */

    /* 起步计时 */
    uint64_t          speed_positive_start_ms; /* 车速首次>0 的时刻 */

    /* 停车违规持续计时（R10/R15 去抖） */
    uint64_t          r10_bad_since_ms;
    uint64_t          r15_bad_since_ms;

    /* 后溜积分 */
    float             rollback_cm;        /* 累计后溜距离 */
    bool              rollback_r07_fired; /* R07 是否已触发 */
    bool              rollback_r08_fired; /* R08 是否已触发 */

    /* 转向灯 */
    uint64_t          turn_signal_start_ms; /* 转向灯打开时刻 */
    bool              signal_r11_fired;

    /* 熄火计数 */
    int               stall_count;

    /* 事件队列 */
    score_event_t     events[MAX_EVENTS];
    int               event_count;
    uint32_t          fired_rules;        /* 每条规则只触发一次的位图（R13 熄火例外） */

    /* 转向灯沿变检测 */
    int               last_turn_left;

    /* 训练计时 */
    uint64_t          train_start_ms;
    uint64_t          train_end_ms;
    bool              started;
    bool              paused;

    /* 最后一次喂入的融合数据 */
    Fusion_Data_t     last_data;

    /* 线程安全 */
    pthread_mutex_t   mutex;
} g_engine;

/* ========== 工具函数 ========== */

static uint64_t get_time_ms(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)(tv.tv_sec * 1000ULL + tv.tv_usec / 1000);
}

static void push_event(uint32_t rule_id, const char *description,
                       int points, bool is_fatal)
{
    pthread_mutex_lock(&g_engine.mutex);

    /* 50ms 周期重复喂数据：同一规则只记一次，避免扣分被反复累加。
       R13（熄火）按 GA 1026 允许多次计数，故例外。 */
    if (rule_id != RULE_STALL) {
        uint32_t bit = (1u << (rule_id - 1u));
        if (g_engine.fired_rules & bit) {
            pthread_mutex_unlock(&g_engine.mutex);
            return;
        }
        g_engine.fired_rules |= bit;
    }

    if (g_engine.event_count >= MAX_EVENTS) {
        pthread_mutex_unlock(&g_engine.mutex);
        return;
    }

    score_event_t *ev = &g_engine.events[g_engine.event_count++];
    ev->rule_id      = rule_id;
    snprintf(ev->description, sizeof(ev->description), "%s", description);
    ev->points       = points;
    ev->is_fatal     = is_fatal;
    ev->timestamp_ms = get_time_ms();

    pthread_mutex_unlock(&g_engine.mutex);

    /* 触发回调 */
    if (g_engine.event_cb) {
        g_engine.event_cb(ev, g_engine.user_data);
    }
}

static void change_state(train_state_t new_state)
{
    train_state_t old = g_engine.state;
    g_engine.state = new_state;

    if (g_engine.state_cb) {
        g_engine.state_cb(old, new_state, g_engine.user_data);
    }
}

/* ========== 规则判定函数 ========== */

/* R01: 未系安全带 → 不合格（0x361.D0 → Fusion_Data_t.seatbelt） */
static void check_R01(const Fusion_Data_t *data)
{
    if (!data->obd2_valid) return;
    if (data->seatbelt == 0)
        push_event(RULE_SEATBELT, "未系安全带", 0, true);
}

/* R02: 未关车门 → 不合格（0x361.D1，1=关好，与 STM32 统一） */
static void check_R02(const Fusion_Data_t *data)
{
    if (!data->obd2_valid) return;
    if (data->door_closed == 0)
        push_event(RULE_DOOR, "车门未关闭", 0, true);
}

/* 车辆是否停稳（车速 < 0.3km/h）：停车类判定只在停稳时评估，
 * 起步驶离（STOP→START 的 2s 确认窗口内车已动）时前距随驶离变大不再算停车偏差 */
static bool vehicle_stationary(const Fusion_Data_t *data)
{
    float speed = data->obd2_valid ? data->vehicle_speed_kmh : data->speed_fused_kmh;
    return fabsf(speed) < 0.3f;
}

/* R03: 前保险杠超出 >50cm → 不合格 */
static void check_R03(const Fusion_Data_t *data)
{
    if (!data->uwb_valid) return;
    float dist = data->distance_cm;
    if (fabsf(dist) > g_engine.cfg.front_tolerance_cm && g_engine.state >= TRAIN_STOP
        && vehicle_stationary(data)) {
        char desc[64];
        snprintf(desc, sizeof(desc), "定点停车偏差 %.0f cm", dist);
        push_event(RULE_FRONT_OVER, desc, 0, true);
    }
}

/* R04: 前保险杠偏差 ≤50cm → 扣10分 */
static void check_R04(const Fusion_Data_t *data)
{
    if (!data->uwb_valid) return;
    float dist = data->distance_cm;
    if (fabsf(dist) > 0 && fabsf(dist) <= g_engine.cfg.front_tolerance_cm
        && g_engine.state >= TRAIN_STOP && vehicle_stationary(data)) {
        char desc[64];
        snprintf(desc, sizeof(desc), "定点停车偏差 %.0f cm", dist);
        push_event(RULE_FRONT_SHORT, desc, 10, false);
    }
}

/* R05: 右边距 >50cm → 不合格 */
static void check_R05(const Fusion_Data_t *data)
{
    if (!data->right_valid) return;
    if (data->right_distance_cm > g_engine.cfg.right_fail_cm && g_engine.state >= TRAIN_STOP
        && vehicle_stationary(data)) {
        char desc[64];
        snprintf(desc, sizeof(desc), "车身距边线 %.0f cm", data->right_distance_cm);
        push_event(RULE_RIGHT_OVER, desc, 0, true);
    }
}

/* R06: 右边距 30-50cm → 扣10分 */
static void check_R06(const Fusion_Data_t *data)
{
    if (!data->right_valid) return;
    float dist = data->right_distance_cm;
    if (dist > g_engine.cfg.right_warn_cm && dist <= g_engine.cfg.right_fail_cm
        && g_engine.state >= TRAIN_STOP && vehicle_stationary(data)) {
        char desc[64];
        snprintf(desc, sizeof(desc), "车身距边线 %.0f cm", dist);
        push_event(RULE_RIGHT_SHORT, desc, 10, false);
    }
}

/* R07: 后溜 >30cm → 不合格 */
static void check_R07(void)
{
    if (g_engine.rollback_r07_fired) return;
    if (g_engine.rollback_cm > g_engine.cfg.rollback_fail_cm) {
        char desc[64];
        snprintf(desc, sizeof(desc), "后溜 %.0f cm", g_engine.rollback_cm);
        push_event(RULE_ROLLBACK_OVER, desc, 0, true);
        g_engine.rollback_r07_fired = true;
    }
}

/* R08: 后溜 ≤30cm → 扣10分 */
static void check_R08(const Fusion_Data_t *data)
{
    if (g_engine.rollback_r08_fired) return;
    if (g_engine.rollback_cm <= 0 || g_engine.rollback_r07_fired) return;
    /* 等后溜结束（车速回正）再用累计值出分，避免描述成「后溜 1 cm」 */
    float speed = data->obd2_valid ? data->vehicle_speed_kmh : data->speed_fused_kmh;
    if (speed < -0.5f) return;
    if (g_engine.rollback_cm <= g_engine.cfg.rollback_warn_cm * 3) {
        char desc[64];
        snprintf(desc, sizeof(desc), "后溜 %.0f cm", g_engine.rollback_cm);
        push_event(RULE_ROLLBACK_SHORT, desc, 10, false);
        g_engine.rollback_r08_fired = true;
    }
}

/* R09: 起步超时 >30s → 不合格 */
static void check_R09(void)
{
    if (g_engine.state != TRAIN_STOP) return;
    if (g_engine.stop_enter_ms == 0) return;

    uint64_t now = get_time_ms();
    uint32_t elapsed = (uint32_t)((now - g_engine.stop_enter_ms) / 1000);
    if (elapsed >= g_engine.cfg.start_timeout_s) {
        push_event(RULE_TIMEOUT, "起步超时 30 秒", 0, true);
        /* 超时强制结束 */
        change_state(TRAIN_FINISH);
    }
}

/* R10: 停车未拉手刹 → 扣10分 */
static void check_R10(const Fusion_Data_t *data)
{
    if (!data->obd2_valid) return;
    /* 仅静止时判定：STOP 窗口内一旦开始起步，就不再判「停车未拉手刹」 */
    float speed = data->vehicle_speed_kmh;
    if (g_engine.state == TRAIN_STOP && fabsf(speed) < 0.3f
        && data->handbrake == 0) {
        uint64_t now = get_time_ms();
        if (g_engine.r10_bad_since_ms == 0) {
            g_engine.r10_bad_since_ms = now;
        } else if ((now - g_engine.r10_bad_since_ms) >= PARK_VIOLATION_HOLD_MS) {
            push_event(RULE_HANDBRAKE, "停车未拉手刹", 10, false);
        }
    } else {
        g_engine.r10_bad_since_ms = 0;
    }
}

/* R11: 起步未开左转向灯 → 扣10分（0x361.D2 → Fusion_Data_t.turn_left） */
static void check_R11(const Fusion_Data_t *data)
{
    if (!data->obd2_valid) return;
    if (g_engine.state == TRAIN_START && data->turn_left == 0)
        push_event(RULE_TURN_SIGNAL, "起步未开左转向灯", 10, false);
}

/* R12: 转向灯 <3秒 → 扣10分 */
static void check_R12(void)
{
    if (g_engine.turn_signal_start_ms == 0) return;
    uint64_t now = get_time_ms();
    uint32_t duration = (uint32_t)((now - g_engine.turn_signal_start_ms) / 1000);
    if (duration < g_engine.cfg.signal_min_duration_s
        && g_engine.state == TRAIN_START) {
        push_event(RULE_SIGNAL_SHORT, "转向灯不足 3 秒", 10, false);
        g_engine.turn_signal_start_ms = 0;
    }
}

/* R13: 熄火 → 扣10分 */
static void check_R13(const Fusion_Data_t *data)
{
    if (!data->obd2_valid) return;
    /* 熄火判定：转速从 >500 掉到 <200 */
    if (g_engine.prev_engine_rpm > (float)g_engine.cfg.engine_stall_rpm * 2.5f
        && data->engine_rpm < (float)g_engine.cfg.engine_stall_rpm) {
        char desc[64];
        snprintf(desc, sizeof(desc), "熄火第 %d 次", g_engine.stall_count + 1);
        push_event(RULE_STALL, desc, 10, false);
        g_engine.stall_count++;
    }
}

/* R14: 压道路边缘实线 → 不合格 */
static void check_R14(const Fusion_Data_t *data)
{
    if (!data->right_valid) return;
    /* 右边距 ≤ 0 视为压线 */
    if (data->right_distance_cm <= 0 && g_engine.state >= TRAIN_UPHILL) {
        push_event(RULE_LINE_TOUCH, "压道路边缘实线", 0, true);
    }
}

/* R15: 停车后未挂空挡/驻车挡 → 扣10分 */
static void check_R15(const Fusion_Data_t *data)
{
    if (!data->obd2_valid) return;
    /* 模拟器编码：0=P 1=R 2=N 3=1挡 4=D；停车应挂 N(2) 或 P(0)。
       同样只在静止时判定，避免起步瞬间误判。 */
    float speed = data->vehicle_speed_kmh;
    if (g_engine.state == TRAIN_STOP && fabsf(speed) < 0.3f
        && data->gear != 0 && data->gear != 2) {
        uint64_t now = get_time_ms();
        if (g_engine.r15_bad_since_ms == 0) {
            g_engine.r15_bad_since_ms = now;
        } else if ((now - g_engine.r15_bad_since_ms) >= PARK_VIOLATION_HOLD_MS) {
            push_event(RULE_GEAR_NEUTRAL, "停车未挂空挡", 10, false);
        }
    } else {
        g_engine.r15_bad_since_ms = 0;
    }
}

/* R16: 起步档位不正确 → 扣10分 */
static void check_R16(const Fusion_Data_t *data)
{
    if (!data->obd2_valid) return;
    /* 起步应挂 1挡，模拟器编码 3=1挡 */
    if (g_engine.state == TRAIN_START && data->gear != 3) {
        push_event(RULE_GEAR_WRONG, "起步档位不正确", 10, false);
    }
}

/* ========== 状态机推进 ========== */

static void advance_state_machine(const Fusion_Data_t *data)
{
    uint64_t now = get_time_ms();
    train_state_t s = g_engine.state;

    switch (s) {
    case TRAIN_IDLE:
        /* 等待 scoring_engine_start() 切换到 PREPARE */
        break;

    case TRAIN_PREPARE: {
        /* PREPARE → UPHILL: 车速>0 且 坡度>5° */
        bool speed_ok = (data->obd2_valid && data->vehicle_speed_kmh > 0.5f)
                        || (data->speed_fused_kmh > 0.5f);
        if (speed_ok && data->pitch_deg > g_engine.cfg.uphill_pitch_deg) {
            change_state(TRAIN_UPHILL);
        }
        break;
    }

    case TRAIN_UPHILL: {
        /* UPHILL → STOP: 车速=0 持续 >1秒 */
        float speed = data->obd2_valid ? data->vehicle_speed_kmh : data->speed_fused_kmh;
        if (fabsf(speed) < 0.3f) {
            if (g_engine.speed_zero_start_ms == 0) {
                g_engine.speed_zero_start_ms = now;
            } else if ((now - g_engine.speed_zero_start_ms) >= STOP_HOLD_MS) {
                g_engine.stop_enter_ms = now;
                g_engine.speed_zero_start_ms = 0;
                change_state(TRAIN_STOP);
            }
        } else {
            g_engine.speed_zero_start_ms = 0;
        }
        break;
    }

    case TRAIN_STOP: {
        /* STOP → START:
           条件1: 后溜 → 立即进入 START
           条件2: 车速>0 持续 >2秒 */
        float speed = data->obd2_valid ? data->vehicle_speed_kmh : data->speed_fused_kmh;

        /* 后溜检测：车速为负 */
        if (speed < -0.5f) {
            /* 进入 START 同时累积后溜距离（由下面的 rollback 积分处理） */
            change_state(TRAIN_START);
        }

        /* 正向起步检测 */
        if (speed > 0.3f) {
            if (g_engine.speed_positive_start_ms == 0) {
                g_engine.speed_positive_start_ms = now;
            } else if ((now - g_engine.speed_positive_start_ms) >= START_HOLD_MS) {
                g_engine.speed_positive_start_ms = 0;
                change_state(TRAIN_START);
            }
        } else {
            g_engine.speed_positive_start_ms = 0;
        }
        break;
    }

    case TRAIN_START:
        /* 训练进行中，等待手动结束 */
        break;

    case TRAIN_FINISH:
        break;
    }
}

/* ========== 后溜积分 ========== */

static void integrate_rollback(const Fusion_Data_t *data)
{
    /* 仅在 STOP 或 START 状态下检测后溜 */
    if (g_engine.state < TRAIN_STOP || g_engine.state > TRAIN_START) return;

    float speed_kmh = data->obd2_valid ? data->vehicle_speed_kmh : data->speed_fused_kmh;

    /* 速度为负（后溜），积分 */
    if (speed_kmh < -0.5f) {
        /* km/h → cm/s: km/h * 100000 / 3600 = km/h * 27.78
           积分 = 速度(cm/s) * 时间间隔(s) */
        float speed_cms = fabsf(speed_kmh) * 27.78f;
        g_engine.rollback_cm += speed_cms * FEED_INTERVAL_S;
    }
}

/* ========== 全量规则检查 ========== */

static void check_all_rules(const Fusion_Data_t *data)
{
    /* 仅在有效状态下检查 */
    if (g_engine.state == TRAIN_IDLE || g_engine.state == TRAIN_FINISH) return;

    /* R01-R02: 安全带/车门（PREPARE 开始就一直检查） */
    check_R01(data);
    check_R02(data);

    /* R03-R06: 定点停车判定（STOP 状态触发） */
    if (g_engine.state >= TRAIN_STOP) {
        check_R03(data);
        check_R04(data);
        check_R05(data);
        check_R06(data);
    }

    /* R07-R08: 后溜判定 */
    check_R07();
    check_R08(data);

    /* R09: 起步超时 */
    check_R09();

    /* R10: 停车未拉手刹 */
    if (g_engine.state >= TRAIN_STOP) {
        check_R10(data);
    }

    /* R11-R12: 转向灯 */
    check_R11(data);
    check_R12();

    /* R13: 熄火 */
    check_R13(data);

    /* R14: 压线 */
    check_R14(data);

    /* R15: 停车未挂空挡 */
    if (g_engine.state == TRAIN_STOP) {
        check_R15(data);
    }

    /* R16: 起步档位 */
    if (g_engine.state == TRAIN_START) {
        check_R16(data);
    }
}

/* ========== 公开 API ========== */

int scoring_engine_init(const scoring_config_t *cfg,
                         score_event_cb_t event_cb,
                         state_change_cb_t state_cb,
                         void *user_data)
{
    memset(&g_engine, 0, sizeof(g_engine));
    /* feed() 持锁调用 check_all_rules() → push_event() 会再次加同一把锁，
       必须用递归锁，否则 50ms 周期喂数据第一次触发规则就自死锁。 */
    {
        pthread_mutexattr_t attr;
        pthread_mutexattr_init(&attr);
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(&g_engine.mutex, &attr);
        pthread_mutexattr_destroy(&attr);
    }

    if (cfg) {
        memcpy(&g_engine.cfg, cfg, sizeof(scoring_config_t));
    } else {
        scoring_engine_get_default_config(&g_engine.cfg);
    }

    g_engine.event_cb  = event_cb;
    g_engine.state_cb  = state_cb;
    g_engine.user_data = user_data;
    g_engine.state     = TRAIN_IDLE;

    snprintf(g_engine.subject, sizeof(g_engine.subject), "坡道定点停车与起步");

    return 0;
}

void scoring_engine_deinit(void)
{
    pthread_mutex_destroy(&g_engine.mutex);
    memset(&g_engine, 0, sizeof(g_engine));
}

void scoring_engine_set_student(const char *student_id, const char *subject)
{
    pthread_mutex_lock(&g_engine.mutex);
    snprintf(g_engine.student_id, sizeof(g_engine.student_id), "%s",
             student_id ? student_id : "2026001");
    if (subject) {
        snprintf(g_engine.subject, sizeof(g_engine.subject), "%s", subject);
    }
    pthread_mutex_unlock(&g_engine.mutex);
}

int scoring_engine_start(void)
{
    if (g_engine.state != TRAIN_IDLE) return -1;

    /* 重置所有运行时状态 */
    g_engine.event_count            = 0;
    g_engine.fired_rules            = 0;
    g_engine.last_turn_left         = 0;
    g_engine.rollback_cm            = 0;
    g_engine.rollback_r07_fired     = false;
    g_engine.rollback_r08_fired     = false;
    g_engine.speed_zero_start_ms    = 0;
    g_engine.speed_positive_start_ms = 0;
    g_engine.stop_enter_ms          = 0;
    g_engine.turn_signal_start_ms   = 0;
    g_engine.signal_r11_fired       = false;
    g_engine.stall_count            = 0;
    g_engine.prev_speed_kmh         = 0;
    g_engine.prev_engine_rpm        = 0;
    g_engine.train_start_ms         = get_time_ms();
    g_engine.started                = true;
    g_engine.paused                 = false;

    change_state(TRAIN_PREPARE);
    return 0;
}

void scoring_engine_feed(const Fusion_Data_t *data)
{
    if (!g_engine.started || g_engine.paused) return;
    if (g_engine.state >= TRAIN_FINISH) return;

    pthread_mutex_lock(&g_engine.mutex);

    /* 保存数据副本 */
    memcpy(&g_engine.last_data, data, sizeof(Fusion_Data_t));

    /* 0. 左转向灯上升沿：记录开灯时刻，供 R12「转向灯不足 3 秒」判定 */
    if (data->obd2_valid) {
        if (data->turn_left && !g_engine.last_turn_left)
            g_engine.turn_signal_start_ms = get_time_ms();
        g_engine.last_turn_left = data->turn_left;
    }

    /* 1. 后溜积分 */
    integrate_rollback(data);

    /* 2. 状态机推进 */
    advance_state_machine(data);

    /* 3. 全部规则检查 */
    check_all_rules(data);

    /* 4. 保存上一帧数据（用于变化检测） */
    g_engine.prev_speed_kmh  = data->vehicle_speed_kmh;
    g_engine.prev_engine_rpm = data->engine_rpm;

    pthread_mutex_unlock(&g_engine.mutex);
}

int scoring_engine_stop(score_result_t *result)
{
    g_engine.train_end_ms = get_time_ms();
    g_engine.started = false;

    change_state(TRAIN_FINISH);

    if (!result) return 0;

    memset(result, 0, sizeof(score_result_t));

    /* 统计扣分 */
    int total = 0;
    int fatal = 0;
    for (int i = 0; i < g_engine.event_count; i++) {
        total += g_engine.events[i].points;
        if (g_engine.events[i].is_fatal) fatal++;
    }

    result->total_score           = (fatal > 0) ? 0 : (100 - total);
    if (result->total_score < 0) result->total_score = 0;
    result->total_deduction       = total;
    result->deduction_count       = g_engine.event_count;
    result->fatal_count           = fatal;
    result->passed                = (result->total_score >= 80) && (fatal == 0);
    result->final_rollback_cm     = g_engine.rollback_cm;
    result->final_front_deviation = g_engine.last_data.distance_cm;
    result->final_right_margin    = g_engine.last_data.right_valid
                                        ? g_engine.last_data.right_distance_cm
                                        : g_engine.last_data.distance_cm;
    result->elapsed_time_s        = (uint32_t)
        ((g_engine.train_end_ms - g_engine.train_start_ms) / 1000);
    snprintf(result->student_id, sizeof(result->student_id), "%s",
             g_engine.student_id);
    snprintf(result->subject, sizeof(result->subject), "%s",
             g_engine.subject);

    /* 复制事件列表 */
    result->event_count = g_engine.event_count;
    if (g_engine.event_count > 64) g_engine.event_count = 64;
    memcpy(result->events, g_engine.events,
           (size_t)g_engine.event_count * sizeof(score_event_t));

    return 0;
}

void scoring_engine_pause(bool pause)
{
    g_engine.paused = pause;
}

train_state_t scoring_engine_get_state(void)
{
    return g_engine.state;
}

int scoring_engine_get_current_deduction(void)
{
    int total = 0;
    pthread_mutex_lock(&g_engine.mutex);
    for (int i = 0; i < g_engine.event_count; i++) {
        total += g_engine.events[i].points;
    }
    pthread_mutex_unlock(&g_engine.mutex);
    return total;
}

float scoring_engine_get_rollback_distance(void)
{
    return g_engine.rollback_cm;
}

void scoring_engine_get_default_config(scoring_config_t *cfg)
{
    if (!cfg) return;
    memset(cfg, 0, sizeof(scoring_config_t));
    cfg->front_tolerance_cm   = 50.0f;
    cfg->right_warn_cm        = 30.0f;
    cfg->right_fail_cm        = 50.0f;
    cfg->rollback_warn_cm     = 10.0f;
    cfg->rollback_fail_cm     = 30.0f;
    cfg->start_timeout_s      = 30;
    cfg->signal_min_duration_s = 3;
    cfg->engine_stall_rpm     = 200;
    cfg->uphill_pitch_deg     = 5.0f;
}