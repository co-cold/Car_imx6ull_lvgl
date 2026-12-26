/*
 * score_query.c — 板端只读成绩查询（对应"imx6ull 只有查询"）
 *
 * 用法：
 *   score_query list                # 最近训练记录（JSON）
 *   score_query summary [学号]      # 学员统计（合格率、平均偏差）
 *   score_query unsynced            # 待增量同步的记录（synced=0）
 *   score_query rules               # 当前生效的规则参数（局域网下发后变化）
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage_mgr.h"

static void print_sessions(const storage_session_t *s, int n)
{
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%s{\"id\":%d,\"student_id\":\"%s\",\"subject\":\"%s\","
               "\"end_time\":\"%s\",\"duration_s\":%d,\"scenario\":%d,"
               "\"total_score\":%d,\"total_deduction\":%d,\"deduction_count\":%d,"
               "\"fatal_count\":%d,\"passed\":%d,\"synced\":%d,\"csv_path\":\"%s\"}",
               i ? "," : "", s[i].id, s[i].student_id, s[i].subject,
               s[i].end_time, s[i].duration_s, s[i].scenario,
               s[i].total_score, s[i].total_deduction, s[i].deduction_count,
               s[i].fatal_count, s[i].passed, s[i].synced, s[i].csv_path);
    }
    printf("]\n");
}

int main(int argc, char *argv[])
{
    const char *cmd = (argc > 1) ? argv[1] : "list";
    const char *path = getenv("TRAINING_DB");
    if (storage_init(path ? path : STORAGE_DB_PATH) != 0) return 1;

    if (strcmp(cmd, "list") == 0 || strcmp(cmd, "unsynced") == 0) {
        storage_session_t list[64];
        int n = (strcmp(cmd, "unsynced") == 0)
              ? storage_get_unsynced(list, 64)
              : storage_list_sessions(list, 64);
        print_sessions(list, n);
    } else if (strcmp(cmd, "summary") == 0) {
        storage_summary_t s;
        const char *sid = (argc > 2) ? argv[2] : "";
        storage_get_summary(sid, &s);
        printf("{\"student_id\":\"%s\",\"total_sessions\":%d,\"passed_sessions\":%d,"
               "\"pass_rate\":%.3f,\"avg_d_long\":%.2f,\"last_training\":\"%s\"}\n",
               s.student_id, s.total_sessions, s.passed_sessions,
               s.pass_rate, s.avg_d_long, s.last_training);
    } else if (strcmp(cmd, "rules") == 0) {
        scoring_config_t cfg;
        scoring_engine_get_default_config(&cfg);
        storage_load_rules(&cfg);
        printf("{\"front_tolerance_cm\":%.1f,\"right_warn_cm\":%.1f,"
               "\"right_fail_cm\":%.1f,\"rollback_warn_cm\":%.1f,"
               "\"rollback_fail_cm\":%.1f}\n",
               cfg.front_tolerance_cm, cfg.right_warn_cm, cfg.right_fail_cm,
               cfg.rollback_warn_cm, cfg.rollback_fail_cm);
    } else {
        fprintf(stderr, "usage: score_query [list|summary [id]|unsynced|rules]\n");
        storage_close();
        return 1;
    }

    storage_close();
    return 0;
}
