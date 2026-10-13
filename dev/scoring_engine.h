#ifndef _SCORING_ENGINE_H_
#define _SCORING_ENGINE_H_

/*
 * scoring_engine.h — 坡道定点停车与起步评分引擎
 *
 * 核心功能：
 *   1. 5 状态状态机（IDLE → PREPARE → UPHILL → STOP → START → FINISH）
 *   2. 16 条扣分规则逐条判定
 *   3. 后溜距离通过 CAN 车速积分实时计算
 *   4. 起步超时计时器
 *   5. 评分事件通过回调推送到 HMI 层
 *
 * 使用方式：
 *   scoring_engine_init(callback, user_data);
 *   scoring_engine_start();
 *   while (训练中) {
 *       scoring_engine_feed(&fusion_data);   // 50ms 周期
 *   }
 *   scoring_engine_stop(&result);
 */

#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>
#include "sensor_fusion.h"

/* ========== 状态机 ========== */
typedef enum {
    TRAIN_IDLE,       /* 待机（初始状态） */
    TRAIN_PREPARE,    /* 上车准备（检查安全带/车门/手刹） */
    TRAIN_UPHILL,     /* 上坡中（车速>0 且 坡度>5°） */
    TRAIN_STOP,       /* 定点停车（车速=0 持续>1s） */
    TRAIN_START,      /* 坡道起步（车速>0 持续>2s 或 后溜>0） */
    TRAIN_FINISH      /* 训练结束 */
} train_state_t;

/* ========== 扣分规则编号 ========== */
typedef enum {
    RULE_SEATBELT       = 1,   /* R01: 未系安全带（不合格） */
    RULE_DOOR           = 2,   /* R02: 未关车门（不合格） */
    RULE_FRONT_OVER     = 3,   /* R03: 前保险杠超出 >50cm（不合格） */
    RULE_FRONT_SHORT    = 4,   /* R04: 前保险杠偏差 ≤50cm（扣10分） */
    RULE_RIGHT_OVER     = 5,   /* R05: 右边距 >50cm（不合格） */
    RULE_RIGHT_SHORT    = 6,   /* R06: 右边距 30-50cm（扣10分） */
    RULE_ROLLBACK_OVER  = 7,   /* R07: 后溜 >30cm（不合格） */
    RULE_ROLLBACK_SHORT = 8,   /* R08: 后溜 ≤30cm（扣10分） */
    RULE_TIMEOUT        = 9,   /* R09: 起步超时 >30s（不合格） */
    RULE_HANDBRAKE      = 10,  /* R10: 停车未拉手刹（扣10分） */
    RULE_TURN_SIGNAL    = 11,  /* R11: 起步未开左转向灯（扣10分） */
    RULE_SIGNAL_SHORT   = 12,  /* R12: 转向灯 <3秒（扣10分） */
    RULE_STALL          = 13,  /* R13: 熄火（扣10分） */
    RULE_LINE_TOUCH     = 14,  /* R14: 压道路边缘实线（不合格） */
    RULE_GEAR_NEUTRAL   = 15,  /* R15: 停车未挂空挡（扣10分） */
    RULE_GEAR_WRONG     = 16,  /* R16: 起步档位不正确（扣10分） */
    RULE_COUNT          = 16
} score_rule_t;

/* ========== 评分事件（推送到 HMI） ========== */
typedef struct {
    uint32_t    rule_id;            /* 规则编号 R01-R16 */
    char        description[64];    /* 描述："后溜 20cm" */
    int         points;             /* 扣分分值 */
    bool        is_fatal;           /* true=不合格, false=扣分 */
    uint64_t    timestamp_ms;       /* 时间戳 */
} score_event_t;

/* 评分事件回调 */
typedef void (*score_event_cb_t)(const score_event_t *event, void *user_data);

/* 状态变更回调 */
typedef void (*state_change_cb_t)(train_state_t old_state, train_state_t new_state, void *user_data);

/* ========== 训练结果 ========== */
typedef struct {
    int         total_score;        /* 最终得分（100 - 总扣分） */
    int         total_deduction;    /* 总扣分 */
    int         deduction_count;    /* 扣分次数 */
    int         fatal_count;        /* 不合格次数 */
    bool        passed;             /* 是否合格（>= 80 分） */
    float       final_rollback_cm;  /* 最终后溜距离 */
    float       final_front_deviation; /* 最终前保险杠偏差 */
    float       final_right_margin; /* 最终右边距 */
    uint32_t    elapsed_time_s;     /* 训练总用时（秒） */
    char        student_id[16];     /* 学员编号 */
    char        subject[32];        /* 科目名称 */
    /* 扣分事件列表（最多 64 条） */
    score_event_t events[64];
    int         event_count;
} score_result_t;

/* ========== 引擎配置 ========== */
typedef struct {
    /* 距离阈值 */
    float front_tolerance_cm;       /* 前保险杠容差（默认 50cm） */
    float right_warn_cm;            /* 右边距警告（默认 30cm） */
    float right_fail_cm;            /* 右边距不合格（默认 50cm） */
    float rollback_warn_cm;         /* 后溜警告（默认 10cm） */
    float rollback_fail_cm;         /* 后溜不合格（默认 30cm） */
    /* 时间阈值 */
    uint32_t start_timeout_s;       /* 起步超时（默认 30s） */
    uint32_t signal_min_duration_s; /* 转向灯最小持续时间（默认 3s） */
    /* 其他 */
    uint32_t engine_stall_rpm;      /* 熄火判定转速（默认 200） */
    float    uphill_pitch_deg;      /* 上坡判定坡度（默认 5°） */
} scoring_config_t;

/* ========== API ========== */

/* 初始化引擎，注册回调 */
int  scoring_engine_init(const scoring_config_t *cfg,
                          score_event_cb_t event_cb,
                          state_change_cb_t state_cb,
                          void *user_data);

/* 反初始化 */
void scoring_engine_deinit(void);

/* 设置学员信息 */
void scoring_engine_set_student(const char *student_id, const char *subject);

/* 开始训练（IDLE → PREPARE） */
int  scoring_engine_start(void);

/* 喂入融合数据（50ms 周期，由外部定时器调用） */
void scoring_engine_feed(const Fusion_Data_t *data);

/* 停止训练并获取结果（进入 FINISH，返回成绩） */
int  scoring_engine_stop(score_result_t *result);

/* 暂停/恢复训练 */
void scoring_engine_pause(bool pause);

/* 获取当前状态 */
train_state_t scoring_engine_get_state(void);

/* 获取实时扣分 */
int  scoring_engine_get_current_deduction(void);

/* 获取后溜距离 */
float scoring_engine_get_rollback_distance(void);

/* 获取默认配置 */
void scoring_engine_get_default_config(scoring_config_t *cfg);

#endif /* _SCORING_ENGINE_H_ */