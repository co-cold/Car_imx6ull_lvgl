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

/* 默认数据目录：CARLVGL_DATA 环境变量 > /home/debian/CarLvgl_data > /root/db。
 * NFS 仅开发期传文件用，不再作为运行依赖。 */
const char *storage_get_data_dir(void);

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

/* 学员档案（驾校实际字段：姓名/性别/手机/报考车型/教练/报名日期/当前科目/状态） */
typedef struct {
    char   id[16];            /* 学员编号（登录号） */
    char   name[32];
    char   gender[8];         /* 男 / 女 */
    char   phone[20];
    char   license_type[8];   /* 报考车型：C1 / C2 / B2 */
    char   coach[32];         /* 带教教练 */
    char   enroll_date[16];   /* 报名日期 YYYY-MM-DD */
    char   subject_stage[12]; /* 当前科目：科目一..科目四 / 已结业 */
    char   status[12];        /* 状态：在训 / 暂停 / 结业 */
    char   remark[64];
    char   created_at[32];
} storage_student_t;

/* 初始化（建库/建表或建降级文件）；重复调用直接返回 0（幂等） */
int  storage_init(const char *db_path);
void storage_close(void);

/* 学员验证：存在返回 1，不存在则插入并返回 0，出错 -1（兼容旧接口） */
int  storage_student_auth(const char *student_id, const char *name);

/* 查学员档案：找到返回 1 并填充 out；未建档返回 0；出错 -1 */
int  storage_student_find(const char *student_id, storage_student_t *out);

/* 确保示例/体验学员存在：不存在则按给定信息建档（缺省字段自动补全），返回 0 */
int  storage_student_ensure(const char *student_id, const char *name,
                            const char *license_type, const char *coach);

/* 学员列表（按编号升序取最多 max 条），返回条数；用于板端学员查询页 */
int  storage_list_students(storage_student_t *out, int max);

/* 指定学员的历次训练记录（最新在前，最多 max 条），返回条数 */
int  storage_list_student_sessions(const char *student_id, storage_session_t *out, int max);

/* 供查询工具（score_query）复用同一 SQLite 连接；未启用 SQLite 返回 NULL */
void *storage_sqlite_handle(void);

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
