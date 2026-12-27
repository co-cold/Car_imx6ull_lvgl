/*
 * storage_mgr.c — SQLite + CSV 成绩存储实现
 * 详见 storage_mgr.h：定义 STORAGE_USE_SQLITE3 时走 sqlite3，否则走 JSONL 降级。
 */
#include "storage_mgr.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#ifdef STORAGE_USE_SQLITE3
#include <sqlite3.h>
static sqlite3 *g_db = NULL;
#else
static char g_jsonl[256] = "/root/db/sessions.jsonl";
#endif

static char   g_db_path[256];

/* 默认数据目录：CARLVGL_DATA > /home/debian/CarLvgl_data(板端) > /root/db */
const char *storage_get_data_dir(void)
{
    static char dir[192];
    if (dir[0]) return dir;
    const char *e = getenv("CARLVGL_DATA");
    if (e && *e) {
        mkdir(e, 0777);
        snprintf(dir, sizeof(dir), "%s", e);
        return dir;
    }
    const char *cands[] = { "/home/debian/CarLvgl_data", "/root/db" };
    for (unsigned i = 0; i < sizeof(cands) / sizeof(cands[0]); i++) {
        mkdir(cands[i], 0777);
        if (access(cands[i], W_OK) == 0) {
            snprintf(dir, sizeof(dir), "%s", cands[i]);
            return dir;
        }
    }
    snprintf(dir, sizeof(dir), "%s", STORAGE_CSV_DIR);
    return dir;
}

/* CSV 曲线目录：可用 CSV_DIR 覆盖，默认跟随默认数据目录 */
const char *storage_get_csv_dir(void)
{
    const char *p = getenv("CSV_DIR");
    return (p && *p) ? p : storage_get_data_dir();
}

static FILE  *g_csv_fp = NULL;
static char   g_csv_path[256];
static int    g_csv_session = -1;

static void now_str(char *buf, size_t n)
{
    time_t t = time(NULL);
    struct tm tm;
    localtime_r(&t, &tm);
    strftime(buf, n, "%Y-%m-%d %H:%M:%S", &tm);
}

static void ensure_dir(const char *p)
{
    char tmp[256];
    char *s;
    snprintf(tmp, sizeof(tmp), "%s", p);
    s = strrchr(tmp, '/');
    if (s) { *s = '\0'; mkdir(tmp, 0755); }
}

#ifdef STORAGE_USE_SQLITE3
static int exec_sql(const char *sql)
{
    char *err = NULL;
    if (sqlite3_exec(g_db, sql, NULL, NULL, &err) != SQLITE_OK) {
        fprintf(stderr, "[storage] SQL error: %s (%s)\n", err ? err : "?", sql);
        sqlite3_free(err);
        return -1;
    }
    return 0;
}

static void col_copy(sqlite3_stmt *st, int idx, char *dst, size_t n)
{
    const unsigned char *t = sqlite3_column_text(st, idx);
    snprintf(dst, n, "%s", t ? (const char *)t : "");
}

static int table_has_column(const char *tbl, const char *col)
{
    char sql[64];
    snprintf(sql, sizeof(sql), "PRAGMA table_info(%s)", tbl);
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db, sql, -1, &st, NULL) != SQLITE_OK) return 0;
    int found = 0;
    while (sqlite3_step(st) == SQLITE_ROW) {
        const unsigned char *nm = sqlite3_column_text(st, 1);
        if (nm && strcmp((const char *)nm, col) == 0) { found = 1; break; }
    }
    sqlite3_finalize(st);
    return found;
}

/* 旧库升级：为早期只有 id/name/student_no/created_at 的 students 表补列 */
static void students_migrate(void)
{
    static const struct { const char *col; const char *decl; } adds[] = {
        {"gender", "TEXT"}, {"phone", "TEXT"}, {"license_type", "TEXT"},
        {"coach", "TEXT"}, {"enroll_date", "TEXT"}, {"subject_stage", "TEXT"},
        {"status", "TEXT"}, {"remark", "TEXT"}, {"updated_at", "TEXT"},
    };
    int added = 0;
    for (unsigned i = 0; i < sizeof(adds) / sizeof(adds[0]); i++) {
        if (table_has_column("students", adds[i].col)) continue;
        char sql[96];
        snprintf(sql, sizeof(sql), "ALTER TABLE students ADD COLUMN %s %s",
                 adds[i].col, adds[i].decl);
        if (exec_sql(sql) == 0) added++;
    }
    if (added) printf("[storage] students migrated: +%d columns\n", added);
}
#endif

int storage_init(const char *db_path)
{
    /* 环境变量 TRAINING_DB 可让板端与局域网服务指向同一份库（等效验证环境） */
    const char *env_db = getenv("TRAINING_DB");
    static char default_db[256];
    if (!db_path && !(env_db && *env_db)) {
        snprintf(default_db, sizeof(default_db), "%s/training.db", storage_get_data_dir());
    }
    const char *use = db_path ? db_path : ((env_db && *env_db) ? env_db : default_db);
    ensure_dir(use);
    mkdir(storage_get_csv_dir(), 0755);
    snprintf(g_db_path, sizeof(g_db_path), "%s", use);

#ifdef STORAGE_USE_SQLITE3
    if (g_db) return 0;   /* 幂等：登录校验与训练模块可能各调一次 */
    if (sqlite3_open(g_db_path, &g_db) != SQLITE_OK) {
        fprintf(stderr, "[storage] open failed: %s\n", sqlite3_errmsg(g_db));
        return -1;
    }
    if (exec_sql(
        "CREATE TABLE IF NOT EXISTS students("
        " id TEXT PRIMARY KEY, name TEXT, student_no TEXT, created_at TEXT);"
        "CREATE TABLE IF NOT EXISTS sessions("
        " id INTEGER PRIMARY KEY AUTOINCREMENT, student_id TEXT, subject TEXT,"
        " start_time TEXT, end_time TEXT, duration_s INT, scenario INT,"
        " total_score INT, total_deduction INT, deduction_count INT, fatal_count INT,"
        " passed INT, final_rollback_cm REAL, final_front_deviation REAL,"
        " final_right_margin REAL, csv_path TEXT, synced INT DEFAULT 0, weather TEXT);"
        "CREATE TABLE IF NOT EXISTS events("
        " id INTEGER PRIMARY KEY AUTOINCREMENT, session_id INT, ts_ms INTEGER,"
        " rule_id INT, description TEXT, points INT, is_fatal INT, distance_cm REAL);"
        "CREATE TABLE IF NOT EXISTS summary("
        " student_id TEXT PRIMARY KEY, total_sessions INT, passed_sessions INT,"
        " pass_rate REAL, avg_d_long REAL, last_training TEXT);"
        ) != 0) return -1;
    printf("[storage] sqlite ready: %s\n", g_db_path);
    students_migrate();
#else
    snprintf(g_jsonl, sizeof(g_jsonl), "%s.jsonl", g_db_path);
    FILE *f = fopen(g_jsonl, "a");
    if (!f) { perror("[storage] jsonl"); return -1; }
    fclose(f);
    printf("[storage] JSONL fallback ready: %s\n", g_jsonl);
#endif
    return 0;
}

void storage_close(void)
{
    storage_csv_close(g_csv_session);
#ifdef STORAGE_USE_SQLITE3
    if (g_db) { sqlite3_close(g_db); g_db = NULL; }
#endif
}

void *storage_sqlite_handle(void)
{
#ifdef STORAGE_USE_SQLITE3
    return g_db;
#else
    return NULL;
#endif
}

int storage_student_find(const char *student_id, storage_student_t *out)
{
    if (!student_id || !*student_id) return -1;
    if (out) memset(out, 0, sizeof(*out));
#ifdef STORAGE_USE_SQLITE3
    if (!g_db) return -1;
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db,
        "SELECT id,name,gender,phone,license_type,coach,enroll_date,subject_stage,"
        "status,remark,created_at FROM students WHERE id=?",
        -1, &st, NULL) != SQLITE_OK) return -1;
    sqlite3_bind_text(st, 1, student_id, -1, SQLITE_TRANSIENT);
    int rc = sqlite3_step(st);
    if (rc == SQLITE_ROW) {
        if (out) {
            col_copy(st, 0, out->id, sizeof(out->id));
            col_copy(st, 1, out->name, sizeof(out->name));
            col_copy(st, 2, out->gender, sizeof(out->gender));
            col_copy(st, 3, out->phone, sizeof(out->phone));
            col_copy(st, 4, out->license_type, sizeof(out->license_type));
            col_copy(st, 5, out->coach, sizeof(out->coach));
            col_copy(st, 6, out->enroll_date, sizeof(out->enroll_date));
            col_copy(st, 7, out->subject_stage, sizeof(out->subject_stage));
            col_copy(st, 8, out->status, sizeof(out->status));
            col_copy(st, 9, out->remark, sizeof(out->remark));
            col_copy(st, 10, out->created_at, sizeof(out->created_at));
        }
        sqlite3_finalize(st);
        return 1;
    }
    sqlite3_finalize(st);
    return 0;
#else
    (void)out;
    return 0;
#endif
}

int storage_student_ensure(const char *student_id, const char *name,
                           const char *license_type, const char *coach)
{
    if (!student_id || !*student_id) return -1;
#ifdef STORAGE_USE_SQLITE3
    if (!g_db) return -1;
    int r = storage_student_find(student_id, NULL);
    if (r == 1) return 0;
    if (r < 0) return -1;
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db,
        "INSERT OR IGNORE INTO students(id,name,student_no,gender,phone,license_type,"
        "coach,enroll_date,subject_stage,status,remark,created_at,updated_at)"
        " VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?)", -1, &st, NULL) != SQLITE_OK) return -1;
    char ts[32], day[16];
    now_str(ts, sizeof(ts));
    snprintf(day, sizeof(day), "%.10s", ts);
    sqlite3_bind_text(st, 1, student_id, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 2, (name && *name) ? name : "体验学员", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 3, student_id, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 4, "", -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 5, "", -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 6, (license_type && *license_type) ? license_type : "C1",
                      -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 7, (coach && *coach) ? coach : "未分配", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 8, day, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 9, "科目二", -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 10, "在训", -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 11, "", -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 12, ts, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 13, ts, -1, SQLITE_TRANSIENT);
    int ok = (sqlite3_step(st) == SQLITE_DONE);
    sqlite3_finalize(st);
    if (ok) printf("[storage] student created: %s %s\n", student_id, name ? name : "");
    return ok ? 0 : -1;
#else
    (void)name; (void)license_type; (void)coach;
    return 0;
#endif
}

int storage_list_students(storage_student_t *out, int max)
{
    if (!out || max <= 0) return 0;
    int n = 0;
#ifdef STORAGE_USE_SQLITE3
    if (!g_db) return 0;
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db,
        "SELECT id,name,gender,phone,license_type,coach,enroll_date,subject_stage,"
        "status,remark,created_at FROM students ORDER BY id LIMIT ?",
        -1, &st, NULL) != SQLITE_OK) return 0;
    sqlite3_bind_int(st, 1, max);
    while (sqlite3_step(st) == SQLITE_ROW && n < max) {
        storage_student_t *s = &out[n++];
        memset(s, 0, sizeof(*s));
        col_copy(st, 0, s->id, sizeof(s->id));
        col_copy(st, 1, s->name, sizeof(s->name));
        col_copy(st, 2, s->gender, sizeof(s->gender));
        col_copy(st, 3, s->phone, sizeof(s->phone));
        col_copy(st, 4, s->license_type, sizeof(s->license_type));
        col_copy(st, 5, s->coach, sizeof(s->coach));
        col_copy(st, 6, s->enroll_date, sizeof(s->enroll_date));
        col_copy(st, 7, s->subject_stage, sizeof(s->subject_stage));
        col_copy(st, 8, s->status, sizeof(s->status));
        col_copy(st, 9, s->remark, sizeof(s->remark));
        col_copy(st, 10, s->created_at, sizeof(s->created_at));
    }
    sqlite3_finalize(st);
#else
    (void)out; (void)max;
#endif
    return n;
}

int storage_student_auth(const char *student_id, const char *name)
{
    if (!student_id || !*student_id) return -1;
#ifdef STORAGE_USE_SQLITE3
    int r = storage_student_find(student_id, NULL);
    if (r == 1) return 1;
    if (r < 0) return -1;
    return storage_student_ensure(student_id, name, NULL, NULL) == 0 ? 0 : -1;
#else
    (void)name;
    return 0;   /* 降级模式不校验学员，局域网服务侧负责 */
#endif
}

#ifdef STORAGE_USE_SQLITE3
static int save_events_sqlite(int sid, const score_result_t *r)
{
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db,
        "INSERT INTO events(session_id,ts_ms,rule_id,description,points,is_fatal,distance_cm)"
        " VALUES(?,?,?,?,?,?,?)", -1, &st, NULL) != SQLITE_OK) return -1;
    for (int i = 0; i < r->event_count; i++) {
        const score_event_t *e = &r->events[i];
        sqlite3_bind_int  (st, 1, sid);
        sqlite3_bind_int64(st, 2, (sqlite3_int64)e->timestamp_ms);
        sqlite3_bind_int  (st, 3, (int)e->rule_id);
        sqlite3_bind_text (st, 4, e->description, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int  (st, 5, e->points);
        sqlite3_bind_int  (st, 6, e->is_fatal ? 1 : 0);
        sqlite3_bind_double(st, 7, r->final_front_deviation);
        sqlite3_step(st);
        sqlite3_reset(st);
    }
    sqlite3_finalize(st);
    return 0;
}
#endif

int storage_save_session(const score_result_t *result, int scenario,
                         const char *csv_path)
{
    if (!result) return -1;
    char ts[32], ts_start[32], csv[128];
    int sid;

    /* 结束时间=当前时间；开始时间=结束时间-训练用时，避免两者写成同一时刻 */
    {
        time_t t_end = time(NULL);
        time_t t_start = t_end - (time_t)result->elapsed_time_s;
        struct tm tmv;
        localtime_r(&t_end, &tmv);
        strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", &tmv);
        localtime_r(&t_start, &tmv);
        strftime(ts_start, sizeof(ts_start), "%Y-%m-%d %H:%M:%S", &tmv);
    }
    snprintf(csv, sizeof(csv), "%s", csv_path ? csv_path : "");

#ifdef STORAGE_USE_SQLITE3
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db,
        "INSERT INTO sessions(student_id,subject,start_time,end_time,duration_s,scenario,"
        "total_score,total_deduction,deduction_count,fatal_count,passed,"
        "final_rollback_cm,final_front_deviation,final_right_margin,csv_path,synced)"
        " VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,0)", -1, &st, NULL) != SQLITE_OK) return -1;
    sqlite3_bind_text(st, 1, result->student_id, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 2, result->subject, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 3, ts_start, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 4, ts, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int  (st, 5, (int)result->elapsed_time_s);
    sqlite3_bind_int  (st, 6, scenario);
    sqlite3_bind_int  (st, 7, result->total_score);
    sqlite3_bind_int  (st, 8, result->total_deduction);
    sqlite3_bind_int  (st, 9, result->deduction_count);
    sqlite3_bind_int  (st, 10, result->fatal_count);
    sqlite3_bind_int  (st, 11, result->passed ? 1 : 0);
    sqlite3_bind_double(st, 12, result->final_rollback_cm);
    sqlite3_bind_double(st, 13, result->final_front_deviation);
    sqlite3_bind_double(st, 14, result->final_right_margin);
    sqlite3_bind_text (st, 15, csv, -1, SQLITE_TRANSIENT);
    if (sqlite3_step(st) != SQLITE_DONE) { sqlite3_finalize(st); return -1; }
    sqlite3_finalize(st);
    sid = (int)sqlite3_last_insert_rowid(g_db);
    save_events_sqlite(sid, result);

    /* 增量维护 summary */
    char sql[512];
    snprintf(sql, sizeof(sql),
        "INSERT INTO summary(student_id,total_sessions,passed_sessions,pass_rate,avg_d_long,last_training)"
        " VALUES('%s',1,%d,%d,%.2f,'%s') ON CONFLICT(student_id) DO UPDATE SET"
        " total_sessions=total_sessions+1, passed_sessions=passed_sessions+%d,"
        " pass_rate=CAST(passed_sessions+%d AS REAL)/(total_sessions+1),"
        " avg_d_long=(avg_d_long*total_sessions+%.2f)/(total_sessions+1),"
        " last_training='%s'",
        result->student_id, result->passed ? 1 : 0, result->passed ? 1 : 0,
        result->final_front_deviation, ts,
        result->passed ? 1 : 0, result->passed ? 1 : 0,
        result->final_front_deviation, ts);
    exec_sql(sql);
#else
    FILE *f = fopen(g_jsonl, "a");
    if (!f) return -1;
    sid = (int)(time(NULL) & 0x7FFFFFFF);
    fprintf(f, "{\"id\":%d,\"student_id\":\"%s\",\"subject\":\"%s\",\"end_time\":\"%s\","
               "\"duration_s\":%u,\"scenario\":%d,\"total_score\":%d,"
               "\"total_deduction\":%d,\"deduction_count\":%d,\"fatal_count\":%d,"
               "\"passed\":%d,\"csv_path\":\"%s\",\"synced\":0,\"events\":[",
            sid, result->student_id, result->subject, ts,
            result->elapsed_time_s, scenario, result->total_score,
            result->total_deduction, result->deduction_count, result->fatal_count,
            result->passed ? 1 : 0, csv);
    for (int i = 0; i < result->event_count; i++) {
        const score_event_t *e = &result->events[i];
        fprintf(f, "%s{\"rule\":%u,\"desc\":\"%s\",\"points\":%d,\"fatal\":%d}",
                i ? "," : "", e->rule_id, e->description, e->points,
                e->is_fatal ? 1 : 0);
    }
    fprintf(f, "]}\n");
    fclose(f);
#endif
    printf("[storage] saved session id=%d student=%s score=%d passed=%d events=%d\n",
           sid, result->student_id, result->total_score, result->passed,
           result->deduction_count);
    return sid;
}

/* ========== CSV 高频曲线 ========== */
int storage_csv_open(int session_id)
{
    char ts[32];
    now_str(ts, sizeof(ts));
    (void)ts;
    mkdir(storage_get_csv_dir(), 0755);
    snprintf(g_csv_path, sizeof(g_csv_path),
             "%s/session_%d.csv", storage_get_csv_dir(), session_id);
    g_csv_fp = fopen(g_csv_path, "w");
    if (!g_csv_fp) { perror("[storage] csv open"); return -1; }
    fprintf(g_csv_fp,
        "timestamp,d_uwb,d_long,d_lat,d_roll,t_start,obd_speed,obd_rpm,engine_stall\n");
    g_csv_session = session_id;
    return 0;
}

int storage_csv_append(int session_id, uint64_t ts_ms, float d_long,
                       float d_lat, float d_roll, float speed_kmh,
                       float rpm, int engine_stall)
{
    if (!g_csv_fp || session_id != g_csv_session) return -1;
    fprintf(g_csv_fp, "%llu,%.2f,%.2f,%.2f,%.2f,%.3f,%.1f,%.0f,%d\n",
            (unsigned long long)ts_ms, d_long, d_long, d_lat, d_roll,
            (double)ts_ms / 1000.0, speed_kmh, rpm, engine_stall);
    return 0;
}

void storage_csv_close(int session_id)
{
    (void)session_id;
    if (g_csv_fp) { fflush(g_csv_fp); fclose(g_csv_fp); g_csv_fp = NULL; }
    g_csv_session = -1;
}

/* ========== 查询 ========== */
int storage_list_sessions(storage_session_t *out, int max)
{
    if (!out || max <= 0) return 0;
    int n = 0;
#ifdef STORAGE_USE_SQLITE3
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db,
        "SELECT id,student_id,subject,end_time,duration_s,scenario,total_score,"
        "total_deduction,deduction_count,fatal_count,passed,csv_path,synced"
        " FROM sessions ORDER BY id DESC LIMIT ?", -1, &st, NULL) != SQLITE_OK) return 0;
    sqlite3_bind_int(st, 1, max);
    while (sqlite3_step(st) == SQLITE_ROW && n < max) {
        storage_session_t *s = &out[n++];
        memset(s, 0, sizeof(*s));
        s->id = sqlite3_column_int(st, 0);
        snprintf(s->student_id, sizeof(s->student_id), "%s", (const char *)sqlite3_column_text(st, 1));
        snprintf(s->subject, sizeof(s->subject), "%s", (const char *)sqlite3_column_text(st, 2));
        snprintf(s->end_time, sizeof(s->end_time), "%s", (const char *)sqlite3_column_text(st, 3));
        s->duration_s = sqlite3_column_int(st, 4);
        s->scenario = sqlite3_column_int(st, 5);
        s->total_score = sqlite3_column_int(st, 6);
        s->total_deduction = sqlite3_column_int(st, 7);
        s->deduction_count = sqlite3_column_int(st, 8);
        s->fatal_count = sqlite3_column_int(st, 9);
        s->passed = sqlite3_column_int(st, 10);
        snprintf(s->csv_path, sizeof(s->csv_path), "%s", (const char *)sqlite3_column_text(st, 11));
        s->synced = sqlite3_column_int(st, 12);
    }
    sqlite3_finalize(st);
#else
    FILE *f = fopen(g_jsonl, "r");
    if (!f) return 0;
    char line[4096];
    while (fgets(line, sizeof(line), f) && n < max) {
        storage_session_t *s = &out[n++];
        memset(s, 0, sizeof(*s));
        char *p;
        p = strstr(line, "\"id\":");       if (p) sscanf(p, "\"id\":%d", &s->id);
        p = strstr(line, "\"scenario\":"); if (p) sscanf(p, "\"scenario\":%d", &s->scenario);
        p = strstr(line, "\"total_score\":"); if (p) sscanf(p, "\"total_score\":%d", &s->total_score);
        p = strstr(line, "\"total_deduction\":"); if (p) sscanf(p, "\"total_deduction\":%d", &s->total_deduction);
        p = strstr(line, "\"deduction_count\":"); if (p) sscanf(p, "\"deduction_count\":%d", &s->deduction_count);
        p = strstr(line, "\"passed\":");   if (p) sscanf(p, "\"passed\":%d", &s->passed);
        p = strstr(line, "\"student_id\":\""); if (p) sscanf(p, "\"student_id\":\"%15[^\"]", s->student_id);
        p = strstr(line, "\"end_time\":\"");   if (p) sscanf(p, "\"end_time\":\"%31[^\"]", s->end_time);
        s->synced = 0;
    }
    fclose(f);
#endif
    return n;
}

int storage_list_student_sessions(const char *student_id, storage_session_t *out, int max)
{
    if (!out || max <= 0 || !student_id || !*student_id) return 0;
    int n = 0;
#ifdef STORAGE_USE_SQLITE3
    if (!g_db) return 0;
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db,
        "SELECT id,student_id,subject,end_time,duration_s,scenario,total_score,"
        "total_deduction,deduction_count,fatal_count,passed,csv_path,synced"
        " FROM sessions WHERE student_id=? ORDER BY id DESC LIMIT ?",
        -1, &st, NULL) != SQLITE_OK) return 0;
    sqlite3_bind_text(st, 1, student_id, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(st, 2, max);
    while (sqlite3_step(st) == SQLITE_ROW && n < max) {
        storage_session_t *s = &out[n++];
        memset(s, 0, sizeof(*s));
        s->id = sqlite3_column_int(st, 0);
        snprintf(s->student_id, sizeof(s->student_id), "%s", (const char *)sqlite3_column_text(st, 1));
        snprintf(s->subject, sizeof(s->subject), "%s", (const char *)sqlite3_column_text(st, 2));
        snprintf(s->end_time, sizeof(s->end_time), "%s", (const char *)sqlite3_column_text(st, 3));
        s->duration_s = sqlite3_column_int(st, 4);
        s->scenario = sqlite3_column_int(st, 5);
        s->total_score = sqlite3_column_int(st, 6);
        s->total_deduction = sqlite3_column_int(st, 7);
        s->deduction_count = sqlite3_column_int(st, 8);
        s->fatal_count = sqlite3_column_int(st, 9);
        s->passed = sqlite3_column_int(st, 10);
        snprintf(s->csv_path, sizeof(s->csv_path), "%s", (const char *)sqlite3_column_text(st, 11));
        s->synced = sqlite3_column_int(st, 12);
    }
    sqlite3_finalize(st);
#else
    storage_session_t all[128];
    int total = storage_list_sessions(all, 128);
    for (int i = 0; i < total && n < max; i++)
        if (strcmp(all[i].student_id, student_id) == 0) out[n++] = all[i];
#endif
    return n;
}

int storage_get_summary(const char *student_id, storage_summary_t *out)
{
    if (!out) return -1;
    memset(out, 0, sizeof(*out));
    snprintf(out->student_id, sizeof(out->student_id), "%s", student_id ? student_id : "");
#ifdef STORAGE_USE_SQLITE3
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(g_db,
        "SELECT total_sessions,passed_sessions,pass_rate,avg_d_long,last_training"
        " FROM summary WHERE student_id=?", -1, &st, NULL) != SQLITE_OK) return -1;
    sqlite3_bind_text(st, 1, out->student_id, -1, SQLITE_TRANSIENT);
    if (sqlite3_step(st) == SQLITE_ROW) {
        out->total_sessions  = sqlite3_column_int(st, 0);
        out->passed_sessions = sqlite3_column_int(st, 1);
        out->pass_rate       = (float)sqlite3_column_double(st, 2);
        out->avg_d_long      = (float)sqlite3_column_double(st, 3);
        snprintf(out->last_training, sizeof(out->last_training), "%s",
                 (const char *)sqlite3_column_text(st, 4));
    }
    sqlite3_finalize(st);
#else
    storage_session_t list[128];
    int n = storage_list_sessions(list, 128);
    for (int i = 0; i < n; i++) {
        if (student_id && strcmp(list[i].student_id, student_id) != 0) continue;
        out->total_sessions++;
        if (list[i].passed) out->passed_sessions++;
        snprintf(out->last_training, sizeof(out->last_training), "%s", list[i].end_time);
    }
    if (out->total_sessions)
        out->pass_rate = (float)out->passed_sessions / out->total_sessions;
#endif
    return 0;
}

int storage_get_unsynced(storage_session_t *out, int max)
{
    storage_session_t all[128];
    int n = storage_list_sessions(all, 128), k = 0;
    for (int i = 0; i < n && k < max; i++)
        if (all[i].synced == 0) out[k++] = all[i];
    return k;
}

int storage_mark_synced(int session_id)
{
#ifdef STORAGE_USE_SQLITE3
    char sql[128];
    snprintf(sql, sizeof(sql), "UPDATE sessions SET synced=1 WHERE id=%d", session_id);
    return exec_sql(sql);
#else
    (void)session_id;
    return 0;
#endif
}

/* 规则参数下发：局域网服务写 rules.json，板端读取覆盖默认配置 */
int storage_load_rules(scoring_config_t *cfg)
{
    if (!cfg) return -1;
    const char *rp = getenv("RULES_JSON");
    static char default_rules[256];
    if (!(rp && *rp)) {
        snprintf(default_rules, sizeof(default_rules), "%s/rules.json", storage_get_data_dir());
        rp = default_rules;
    }
    FILE *f = fopen(rp, "r");
    if (!f) return -1;   /* 无规则文件 = 用默认配置 */
    char buf[2048];
    size_t n = fread(buf, 1, sizeof(buf) - 1, f);
    buf[n] = '\0';
    fclose(f);

    struct { const char *key; float *dst; } map[] = {
        {"front_tolerance_cm",  &cfg->front_tolerance_cm},
        {"right_warn_cm",       &cfg->right_warn_cm},
        {"right_fail_cm",       &cfg->right_fail_cm},
        {"rollback_warn_cm",    &cfg->rollback_warn_cm},
        {"rollback_fail_cm",    &cfg->rollback_fail_cm},
    };
    for (unsigned i = 0; i < sizeof(map)/sizeof(map[0]); i++) {
        char pat[64], *p;
        snprintf(pat, sizeof(pat), "\"%s\"", map[i].key);
        p = strstr(buf, pat);
        if (p && (p = strchr(p, ':'))) {
            float v;
            if (sscanf(p + 1, "%f", &v) == 1) *map[i].dst = v;
        }
    }
    printf("[storage] rules loaded: front=%.1f warn=%.1f fail=%.1f\n",
           cfg->front_tolerance_cm, cfg->right_warn_cm, cfg->right_fail_cm);
    return 0;
}
