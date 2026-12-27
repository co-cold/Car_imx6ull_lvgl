/*
 * offline_replay.c — 无硬件的板端端到端回放
 *
 * 用板端原生模块（scoring_engine + storage_mgr）把现场激励脚本展开的
 * CSV 按真实 50ms 周期喂入评分引擎，产出真实 score_result_t 并落库。
 * 不需要 SocketCAN / vcan / STM32 烧录，用于：
 *   - 答辩前离线验证「两套激励 → 两个不同分数」
 *   - 验证「局域网规则下发 → 板端重跑 → 分数变化」创新点
 *   - 为论文第 8 章提供实测扣分明细与耗时数据
 *
 * 激励 CSV 由 tools/gen_replay_csv.py 从 scripts/scenario_replay.sh 生成。
 *
 * 编译（x86 联调）：
 *   gcc -std=gnu99 -DSTORAGE_USE_SQLITE3 -I. -Idev \
 *       tools/offline_replay.c dev/scoring_engine.c dev/storage_mgr.c \
 *       -o /tmp/offline_replay -lsqlite3 -lpthread -lm
 * 用法：
 *   TRAINING_DB=/tmp/obd2_test/training.db RULES_JSON=/tmp/obd2_test/rules.json \
 *       /tmp/offline_replay A tests/replay_A.csv
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include "dev/scoring_engine.h"
#include "dev/storage_mgr.h"

#define FEED_PER_SAMPLE 2       /* 每个 100ms 采样点喂 2 次 → 50ms 周期 */
#define FEED_SLEEP_US   50000

static int    g_scene_id;
static int    g_csv_id;
static size_t g_samples;

static void on_event(const score_event_t *ev, void *ud)
{
    (void)ud;
    printf("    [EVENT] R%02d %-24s %s%d\n", ev->rule_id, ev->description,
           ev->is_fatal ? "不合格" : "扣", ev->points);
    fflush(stdout);
}

static void on_state(train_state_t old, train_state_t now, void *ud)
{
    static const char *n[] = {"IDLE", "PREPARE", "UPHILL", "STOP", "START", "FINISH"};
    (void)ud;
    printf("    [STATE] %s -> %s\n", n[old], n[now]);
    fflush(stdout);
}

/* CSV 行 → Fusion_Data_t */
static int parse_row(const char *line, Fusion_Data_t *d)
{
    int phase, gear, brake, hb, belt, door, turn, rpm, done;
    float speed, thr, dist, pitch, uwb_speed;
    unsigned long t_ms;
    int n = sscanf(line, "%lu,%d,%d,%d,%d,%d,%d,%d,%f,%d,%f,%f,%f,%f,%d",
                   &t_ms, &phase, &gear, &brake, &hb, &belt, &door, &turn,
                   &speed, &rpm, &thr, &dist, &pitch, &uwb_speed, &done);
    if (n != 15) return -1;

    memset(d, 0, sizeof(*d));
    d->last_update_ms      = (uint32_t)t_ms;
    d->obd2_valid          = true;
    d->uwb_valid           = true;
    d->mpu6050_valid       = true;
    d->gear                = gear;
    d->brake               = brake;
    d->handbrake           = hb;
    d->seatbelt            = belt;
    d->door_closed         = door;
    d->turn_left           = turn;
    d->vehicle_speed_kmh   = speed;
    d->speed_fused_kmh     = uwb_speed;
    d->engine_rpm          = (float)rpm;
    d->throttle_pct        = thr;
    d->distance_cm         = dist;
    d->distance_raw_mm     = dist * 10.0f;
    d->pitch_deg           = pitch;
    d->scenario            = g_scene_id;
    d->scenario_done       = done;
    /* 0x362.D4 违规位图（与 STM32 g_scenes 一致） */
    switch (g_scene_id) {
    case 1:  d->violation_mask = 0x00; break;  /* A 合格 */
    case 2:  d->violation_mask = 0xEF; break;  /* B 综合违规 */
    case 3:  d->violation_mask = 0x03; break;  /* C 未系带+车门 */
    case 4:  d->violation_mask = 0x44; break;  /* D 停车违规 */
    case 5:  d->violation_mask = 0x20; break;  /* E 熄火 */
    case 6:  d->violation_mask = 0x88; break;  /* F 起步违规 */
    case 7:  d->violation_mask = 0x85; break;  /* G 组合违规 */
    default: d->violation_mask = 0x00; break;
    }
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "usage: %s <A|B|C|D|E|F|G> <replay.csv>\n", argv[0]);
        return 1;
    }
    const char *scene = argv[1];
    const char *csv   = argv[2];
    /* 场景字母 A~G → 场景编号 1..7（与 0x362.D0 一致） */
    g_scene_id = (scene[0] >= 'a' && scene[0] <= 'g') ? (scene[0] - 'a' + 1)
                                                       : (scene[0] - 'A' + 1);
    if (g_scene_id < 1 || g_scene_id > 7) g_scene_id = 1;

    FILE *f = fopen(csv, "r");
    if (!f) { perror("open replay csv"); return 1; }

    const char *db = getenv("TRAINING_DB");
    if (storage_init(db) != 0) { fprintf(stderr, "storage_init failed\n"); return 1; }

    scoring_config_t cfg;
    scoring_engine_get_default_config(&cfg);
    storage_load_rules(&cfg);       /* 规则下发：改过 rules.json 后重跑分数会变 */
    printf("== 场景 %s | front_tolerance=%.1fcm right_warn=%.1fcm"
           " rollback_fail=%.1fcm ==\n",
           scene, cfg.front_tolerance_cm, cfg.right_warn_cm, cfg.rollback_fail_cm);

    scoring_engine_init(&cfg, on_event, on_state, NULL);
    scoring_engine_set_student("231036065", "坡道定点停车与起步");
    scoring_engine_start();

    g_csv_id = (int)(g_scene_id * 1000);
    storage_csv_open(g_csv_id);

    char line[512];
    int  lineno = 0, done = 0;
    while (fgets(line, sizeof(line), f)) {
        lineno++;
        if (lineno == 1) continue;                 /* 表头 */
        Fusion_Data_t d;
        if (parse_row(line, &d) != 0) continue;
        g_samples++;
        for (int k = 0; k < FEED_PER_SAMPLE; k++) {
            scoring_engine_feed(&d);
            storage_csv_append(g_csv_id, d.last_update_ms,
                               d.distance_cm, d.distance_cm,
                               scoring_engine_get_rollback_distance(),
                               d.vehicle_speed_kmh, d.engine_rpm,
                               (d.engine_rpm < 200) ? 1 : 0);
            usleep(FEED_SLEEP_US);
        }
        if (d.scenario_done) { done = 1; break; }  /* 0x362.D2 → 结束训练 */
    }
    fclose(f);

    score_result_t result;
    memset(&result, 0, sizeof(result));
    scoring_engine_stop(&result);
    storage_csv_close(g_csv_id);

    char csv_path[128];
    snprintf(csv_path, sizeof(csv_path), "%s/session_%d.csv",
             storage_get_csv_dir(), g_csv_id);
    int sid = storage_save_session(&result, g_scene_id, csv_path);

    printf("\n== 场景 %s 结果 ==\n", scene);
    printf("  采样点=%zu  完成帧=%s  用时=%us\n", g_samples, done ? "收到" : "未收到",
           result.elapsed_time_s);
    printf("  总分=%d  总扣分=%d  扣分次数=%d  不合格次数=%d  合格=%s\n",
           result.total_score, result.total_deduction, result.deduction_count,
           result.fatal_count, result.passed ? "是" : "否");
    printf("  扣分明细（%d 条）：\n", result.event_count);
    for (int i = 0; i < result.event_count; i++) {
        printf("    R%02d %-24s %s%d @%llums\n",
               result.events[i].rule_id, result.events[i].description,
               result.events[i].is_fatal ? "不合格" : "扣", result.events[i].points,
               (unsigned long long)result.events[i].timestamp_ms);
    }
    printf("  落库 session_id=%d  csv=%s\n", sid, csv_path);

    scoring_engine_deinit();
    storage_close();
    return 0;
}
