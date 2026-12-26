#ifndef _STORAGE_MGR_H_
#define _STORAGE_MGR_H_

/*
 * storage_mgr.h — SQLite + CSV 成绩存储（待完成工作.txt 第六节）
 *
 * 两种后端，编译期选择，API 完全一致：
 *   -DSTORAGE_USE_SQLITE3 : 走 sqlite3（板端交叉编译）
 *   未定义               : 走 JSONL 文本降级（PC/虚拟机联调可用）
 *
 * 板端只做「单次上报 + 本地只读查询」，学员/规则的管理由局域网服务负责，
 * 避免双写冲突；sessions.synced 供断网补传。
 */

#include <stdint.h>
#include "scoring_engine.h"

#define STORAGE_DB_PATH   "/root/db/training.db"
#define STORAGE_CSV_DIR   "/root/data"
#define STORAGE_RULES_PATH "/root/db/rules.json"

typedef struct {
    int    id;
    char   student_id[16];
    char   subject[32];
    char   end_time[32];
    int    duration_s;
    int    scenario;
    int    total_score;
    int    total_deduction;
    int    deduction_count;
    int    fatal_count;
    int    passed;
    char   csv_path[128];
    int    synced;
} storage_session_t;

typedef struct {
    char   student_id[16];
    int    total_sessions;
    int    passed_sessions;
    float  pass_rate;
    float  avg_d_long;
    char   last_training[32];
} storage_summary_t;

/* 初始化（建库/建表或建降级文件） */
int  storage_init(const char *db_path);
void storage_close(void);

/* 学员验证：存在返回 1，不存在则插入并返回 0，出错 -1 */
int  storage_student_auth(const char *student_id, const char *name);

/* 训练结束：写一条 session + 全部扣分事件，返回 session_id（>0 成功） */
int  storage_save_session(const score_result_t *result, int scenario,
                          const char *csv_path);

/* 当前 CSV 曲线目录（可用环境变量 CSV_DIR 覆盖，供 PC 联调） */
const char *storage_get_csv_dir(void);

/* 10Hz 高频曲线：追加一行 CSV */
int  storage_csv_open(int session_id);
int  storage_csv_append(int session_id, uint64_t ts_ms, float d_long,
                        float d_lat, float d_roll, float speed_kmh,
                        float rpm, int engine_stall);
void storage_csv_close(int session_id);

/* 查询（板端只读页 / score_query 命令行） */
int  storage_list_sessions(storage_session_t *out, int max);
int  storage_get_summary(const char *student_id, storage_summary_t *out);
int  storage_get_unsynced(storage_session_t *out, int max);
int  storage_mark_synced(int session_id);

/* 规则参数下发：局域网服务写 /root/db/rules.json，板端读取覆盖 scoring_config_t */
int  storage_load_rules(scoring_config_t *cfg);

#endif
