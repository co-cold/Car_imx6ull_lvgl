/*
 * score_query.c — 板端只读 SQL 查询工具（i.MX6ULL 本地 SQLite，离线可用）
 *
 * 面向答辩：「板端不依赖云端，训练数据落在本地 SQLite，可直接用 SQL 查询/统计/导出」
 *
 * 用法（板端统一经 q.sh 调用，自动定位 training.db / rules.json / CSV 目录）：
 *   score_query list [N]                      最近训练记录（JSON，兼容旧脚本）
 *   score_query summary [学号]                学员统计（JSON）
 *   score_query unsynced                      待补传记录（JSON）
 *   score_query rules                         当前生效规则参数（JSON）
 *   score_query students [--status 在训] [--coach 李强] [--license C1] [--kw 张]
 *   score_query student <编号|姓名|手机号>     学员档案 + 训练统计 + 最近成绩
 *   score_query search [--student 编号] [--kw 张] [--coach 李强] [--license C1]
 *                      [--from 2026-12-01] [--to 2026-12-31] [--passed 1|0]
 *                      [--scenario 1|2] [--limit 20] [--json]
 *   score_query stats  [--by coach|license|student|day] [--from D] [--to D]
 *                      [--coach X] [--license C1] [--json]
 *   score_query top    [--from D] [--to D] [--limit 8]      违规项排行
 *   score_query export [out.csv] [与 search 相同的过滤参数]  导出 CSV（默认 CSV_DIR/sessions_export.csv）
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage_mgr.h"

#ifdef STORAGE_USE_SQLITE3
#include <sqlite3.h>
#endif

/* ===================== 旧接口（JSON，保持兼容） ===================== */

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

static void cmd_list(int argc, char *argv[])
{
    int max = 64;
    if (argc > 2) { max = atoi(argv[2]); if (max < 1) max = 1; if (max > 200) max = 200; }
    storage_session_t *list = (storage_session_t *)calloc((size_t)max, sizeof(*list));
    if (!list) return;
    int n = storage_list_sessions(list, max);
    print_sessions(list, n);
    free(list);
}

static void cmd_unsynced(void)
{
    storage_session_t list[64];
    int n = storage_get_unsynced(list, 64);
    print_sessions(list, n);
}

static void cmd_summary(const char *sid)
{
    storage_summary_t s;
    storage_get_summary(sid, &s);
    printf("{\"student_id\":\"%s\",\"total_sessions\":%d,\"passed_sessions\":%d,"
           "\"pass_rate\":%.3f,\"avg_d_long\":%.2f,\"last_training\":\"%s\"}\n",
           s.student_id, s.total_sessions, s.passed_sessions,
           s.pass_rate, s.avg_d_long, s.last_training);
}

static void cmd_rules(void)
{
    scoring_config_t cfg;
    scoring_engine_get_default_config(&cfg);
    storage_load_rules(&cfg);
    printf("{\"front_tolerance_cm\":%.1f,\"right_warn_cm\":%.1f,"
           "\"right_fail_cm\":%.1f,\"rollback_warn_cm\":%.1f,"
           "\"rollback_fail_cm\":%.1f}\n",
           cfg.front_tolerance_cm, cfg.right_warn_cm, cfg.right_fail_cm,
           cfg.rollback_warn_cm, cfg.rollback_fail_cm);
}

/* ===================== 人读表格（中文宽度对齐） ===================== */

#ifdef STORAGE_USE_SQLITE3

static int disp_w(const char *s)
{
    int w = 0;
    const unsigned char *p = (const unsigned char *)(s ? s : "");
    while (*p) {
        if (*p < 0x80) { w += 1; p += 1; }
        else if ((*p & 0xE0) == 0xC0) { w += 1; p += 2; }
        else if ((*p & 0xF0) == 0xE0) { w += 2; p += 3; }
        else { w += 2; p += 4; }
    }
    return w;
}

static void put_cell(const char *s, int width)
{
    if (!s) s = "";
    fputs(s, stdout);
    int pad = width - disp_w(s);
    while (pad-- > 0) putchar(' ');
}

typedef struct { const char *title; int width; } coldef_t;

static void table_head(const coldef_t *cols, int n)
{
    for (int i = 0; i < n; i++) { put_cell(cols[i].title, cols[i].width); putchar(' '); }
    putchar('\n');
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < cols[i].width; k++) putchar('-');
        putchar(' ');
    }
    putchar('\n');
}

static void row_cell(const char *s, int width)
{
    put_cell(s ? s : "", width);
    putchar(' ');
}

static void col_text(sqlite3_stmt *st, int idx, char *dst, size_t n)
{
    const unsigned char *t = sqlite3_column_text(st, idx);
    snprintf(dst, n, "%s", t ? (const char *)t : "");
}

static void json_print_str(const char *s)
{
    putchar('"');
    for (const unsigned char *p = (const unsigned char *)(s ? s : ""); *p; p++) {
        if (*p == '"' || *p == '\\') { putchar('\\'); putchar(*p); }
        else if (*p == '\n') fputs("\\n", stdout);
        else if (*p < 0x20) printf("\\u%04x", *p);
        else putchar(*p);
    }
    putchar('"');
}

/* 日期边界：--from 补 00:00:00，--to 补 23:59:59，便于与 end_time 字符串比较 */
static void date_bound(char *dst, size_t n, const char *src, int is_to)
{
    if (strlen(src) == 10)
        snprintf(dst, n, "%s %s", src, is_to ? "23:59:59" : "00:00:00");
    else
        snprintf(dst, n, "%s", src);
}

static int bind_text_or_null(sqlite3_stmt *st, int idx, const char *v)
{
    return sqlite3_bind_text(st, idx, v ? v : "", -1, SQLITE_TRANSIENT);
}

/* ---------- students：学员档案列表 ---------- */

typedef struct {
    const char *status, *coach, *license, *kw;
} student_filter_t;

static void print_students(student_filter_t *f)
{
    sqlite3 *db = (sqlite3 *)storage_sqlite_handle();
    sqlite3_stmt *st;
    static const char *SQL =
        "SELECT s.id, IFNULL(s.name,''), IFNULL(s.gender,''), IFNULL(s.phone,''),"
        " IFNULL(s.license_type,''), IFNULL(s.coach,''), IFNULL(s.enroll_date,''),"
        " IFNULL(s.subject_stage,''), IFNULL(s.status,''),"
        " IFNULL(m.total_sessions,0), IFNULL(m.passed_sessions,0)"
        " FROM students s LEFT JOIN summary m ON m.student_id = s.id"
        " WHERE (?1='' OR IFNULL(s.status,'')=?1)"
        "   AND (?2='' OR IFNULL(s.coach,'')=?2)"
        "   AND (?3='' OR IFNULL(s.license_type,'')=?3)"
        "   AND (?4='' OR IFNULL(s.name,'') LIKE '%'||?4||'%' OR s.id LIKE '%'||?4||'%')"
        " ORDER BY s.id";
    if (sqlite3_prepare_v2(db, SQL, -1, &st, NULL) != SQLITE_OK) {
        fprintf(stderr, "SQL 错误: %s\n", sqlite3_errmsg(db));
        return;
    }
    bind_text_or_null(st, 1, f->status);
    bind_text_or_null(st, 2, f->coach);
    bind_text_or_null(st, 3, f->license);
    bind_text_or_null(st, 4, f->kw);

    static const coldef_t cols[] = {
        {"学员编号", 10}, {"姓名", 8}, {"性别", 4}, {"手机", 12}, {"车型", 4},
        {"教练", 8}, {"报名日期", 10}, {"当前科目", 10}, {"状态", 4},
        {"训练", 4}, {"合格", 4}, {"合格率", 6},
    };
    const int NC = (int)(sizeof(cols) / sizeof(cols[0]));
    int n = 0;
    while (sqlite3_step(st) == SQLITE_ROW) {
        char b[12][32];
        for (int i = 0; i < 9; i++) col_text(st, i, b[i], sizeof(b[i]));
        int tot = sqlite3_column_int(st, 9), pass = sqlite3_column_int(st, 10);
        snprintf(b[9], sizeof(b[9]), "%d", tot);
        snprintf(b[10], sizeof(b[10]), "%d", pass);
        if (tot > 0) snprintf(b[11], sizeof(b[11]), "%.1f%%", 100.0 * pass / tot);
        else snprintf(b[11], sizeof(b[11]), "--");
        if (n++ == 0) table_head(cols, NC);
        for (int i = 0; i < 12; i++) row_cell(b[i], cols[i].width);
        putchar('\n');
    }
    sqlite3_finalize(st);
    if (n == 0) printf("（无符合条件的学员档案）\n");
    else printf("共 %d 名学员\n", n);
}

static void cmd_students(int argc, char *argv[])
{
    student_filter_t f = { "", "", "", "" };
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--status") && i + 1 < argc) f.status = argv[++i];
        else if (!strcmp(argv[i], "--coach") && i + 1 < argc) f.coach = argv[++i];
        else if (!strcmp(argv[i], "--license") && i + 1 < argc) f.license = argv[++i];
        else if ((!strcmp(argv[i], "--kw") || !strcmp(argv[i], "--name")) && i + 1 < argc) f.kw = argv[++i];
        else { fprintf(stderr, "未知参数: %s（用法见 q.sh help）\n", argv[i]); return; }
    }
    print_students(&f);
}

/* ---------- student：单个学员档案详情 ---------- */

static void cmd_student(const char *key)
{
    if (!key || !*key) { fprintf(stderr, "用法: q.sh student <学员编号|姓名|手机号>\n"); return; }
    sqlite3 *db = (sqlite3 *)storage_sqlite_handle();
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(db,
        "SELECT id FROM students WHERE id=?1 OR name LIKE '%'||?1||'%' OR phone=?1 ORDER BY id LIMIT 20",
        -1, &st, NULL) != SQLITE_OK) return;
    sqlite3_bind_text(st, 1, key, -1, SQLITE_TRANSIENT);
    char ids[20][16];
    int n = 0;
    while (sqlite3_step(st) == SQLITE_ROW && n < 20) col_text(st, 0, ids[n++], sizeof(ids[0]));
    sqlite3_finalize(st);
    if (n == 0) {
        printf("未找到学员：%s\n提示：先用 `./q.sh students` 查看全部档案；板端不建档，请在管理端/小程序新增。\n", key);
        return;
    }
    if (n > 1) {
        printf("匹配到 %d 名学员，请用完整学员编号查询：\n", n);
        for (int i = 0; i < n; i++) printf("  %s\n", ids[i]);
        return;
    }

    storage_student_t s;
    if (storage_student_find(ids[0], &s) != 1) { printf("读取档案失败\n"); return; }
    printf("══════════ 学员档案 ══════════\n");
    printf("  学员编号：%-10s  姓名：%s\n", s.id, s.name[0] ? s.name : "--");
    printf("  性别：%-10s      手机：%s\n", s.gender[0] ? s.gender : "--", s.phone[0] ? s.phone : "--");
    printf("  报考车型：%-8s    教练：%s\n", s.license_type[0] ? s.license_type : "--",
           s.coach[0] ? s.coach : "--");
    printf("  报名日期：%-10s    当前科目：%s\n", s.enroll_date[0] ? s.enroll_date : "--",
           s.subject_stage[0] ? s.subject_stage : "--");
    printf("  状态：%-10s      建档时间：%s\n", s.status[0] ? s.status : "--", s.created_at);
    if (s.remark[0]) printf("  备注：%s\n", s.remark);

    storage_summary_t sum;
    storage_get_summary(s.id, &sum);
    printf("────────── 训练统计 ──────────\n");
    printf("  训练 %d 次 · 合格 %d 次 · 合格率 %.1f%% · 最近训练 %s\n",
           sum.total_sessions, sum.passed_sessions, sum.pass_rate * 100.0f,
           sum.last_training[0] ? sum.last_training : "--");

    printf("────────── 最近成绩 ──────────\n");
    if (sqlite3_prepare_v2(db,
        "SELECT end_time, scenario, total_score, total_deduction, passed, duration_s"
        " FROM sessions WHERE student_id=? ORDER BY id DESC LIMIT 8", -1, &st, NULL) == SQLITE_OK) {
        sqlite3_bind_text(st, 1, s.id, -1, SQLITE_TRANSIENT);
        static const coldef_t cols[] = {{"结束时间", 19}, {"场景", 6}, {"分数", 4},
                                         {"扣分", 4}, {"结果", 6}, {"用时(s)", 7}};
        int r = 0;
        while (sqlite3_step(st) == SQLITE_ROW) {
            char b[6][32];
            col_text(st, 0, b[0], sizeof(b[0]));
            snprintf(b[1], sizeof(b[1]), "%s", sqlite3_column_int(st, 1) == 2 ? "B_VIOL" : "A_PASS");
            snprintf(b[2], sizeof(b[2]), "%d", sqlite3_column_int(st, 2));
            snprintf(b[3], sizeof(b[3]), "%d", sqlite3_column_int(st, 3));
            snprintf(b[4], sizeof(b[4]), "%s", sqlite3_column_int(st, 4) ? "合格" : "不合格");
            snprintf(b[5], sizeof(b[5]), "%d", sqlite3_column_int(st, 5));
            if (r++ == 0) table_head(cols, 6);
            for (int i = 0; i < 6; i++) row_cell(b[i], cols[i].width);
            putchar('\n');
        }
        sqlite3_finalize(st);
        if (r == 0) printf("  （暂无训练记录）\n");
    }
}

/* ---------- search / export 共用过滤条件 ---------- */

typedef struct {
    char student[24], kw[32], coach[32], lic[8], from[24], to[24];
    int  passed;      /* -1 不限，0 不合格，1 合格 */
    int  scenario;    /* -1 不限 */
    int  limit;
    int  json;
} search_filter_t;

static const char *SEARCH_SQL =
    "SELECT s.id, s.end_time, s.student_id, IFNULL(st.name,''), IFNULL(st.coach,''),"
    " IFNULL(st.license_type,''), s.scenario, s.total_score, s.total_deduction,"
    " s.deduction_count, s.passed, s.duration_s"
    " FROM sessions s LEFT JOIN students st ON st.id = s.student_id"
    " WHERE (?1='' OR s.student_id=?1)"
    "   AND (?2='' OR IFNULL(st.name,'') LIKE '%'||?2||'%' OR s.student_id LIKE '%'||?2||'%')"
    "   AND (?3='' OR IFNULL(st.coach,'')=?3)"
    "   AND (?4='' OR IFNULL(st.license_type,'')=?4)"
    "   AND (?5='' OR s.end_time>=?5)"
    "   AND (?6='' OR s.end_time<=?6)"
    "   AND (?7=-1 OR s.passed=?7)"
    "   AND (?8=-1 OR s.scenario=?8)"
    " ORDER BY s.id DESC LIMIT ?9";

static int parse_search_args(int argc, char *argv[], int start, search_filter_t *f,
                             const char **out_csv)
{
    memset(f, 0, sizeof(*f));
    f->passed = -1;
    f->scenario = -1;
    f->limit = 20;
    for (int i = start; i < argc; i++) {
        const char *a = argv[i];
        if (!strcmp(a, "--json")) f->json = 1;
        else if (!strcmp(a, "--student") && i + 1 < argc) snprintf(f->student, sizeof(f->student), "%s", argv[++i]);
        else if ((!strcmp(a, "--kw") || !strcmp(a, "--name")) && i + 1 < argc) snprintf(f->kw, sizeof(f->kw), "%s", argv[++i]);
        else if (!strcmp(a, "--coach") && i + 1 < argc) snprintf(f->coach, sizeof(f->coach), "%s", argv[++i]);
        else if (!strcmp(a, "--license") && i + 1 < argc) snprintf(f->lic, sizeof(f->lic), "%s", argv[++i]);
        else if (!strcmp(a, "--from") && i + 1 < argc) date_bound(f->from, sizeof(f->from), argv[++i], 0);
        else if (!strcmp(a, "--to") && i + 1 < argc) date_bound(f->to, sizeof(f->to), argv[++i], 1);
        else if (!strcmp(a, "--passed") && i + 1 < argc) {
            const char *v = argv[++i];
            f->passed = (!strcmp(v, "1") || !strcmp(v, "合格") || !strcmp(v, "true")) ? 1 : 0;
        }
        else if (!strcmp(a, "--scenario") && i + 1 < argc) f->scenario = atoi(argv[++i]);
        else if (!strcmp(a, "--limit") && i + 1 < argc) f->limit = atoi(argv[++i]);
        else if (out_csv && a[0] != '-') *out_csv = a;
        else { fprintf(stderr, "未知参数: %s（用法见 q.sh help）\n", a); return -1; }
    }
    if (f->limit < 1) f->limit = 20;
    if (f->limit > 1000) f->limit = 1000;
    return 0;
}

static sqlite3_stmt *search_prepare(sqlite3 *db, const search_filter_t *f)
{
    sqlite3_stmt *st = NULL;
    if (sqlite3_prepare_v2(db, SEARCH_SQL, -1, &st, NULL) != SQLITE_OK) {
        fprintf(stderr, "SQL 错误: %s\n", sqlite3_errmsg(db));
        return NULL;
    }
    bind_text_or_null(st, 1, f->student);
    bind_text_or_null(st, 2, f->kw);
    bind_text_or_null(st, 3, f->coach);
    bind_text_or_null(st, 4, f->lic);
    bind_text_or_null(st, 5, f->from);
    bind_text_or_null(st, 6, f->to);
    sqlite3_bind_int(st, 7, f->passed);
    sqlite3_bind_int(st, 8, f->scenario);
    sqlite3_bind_int(st, 9, f->limit);
    return st;
}

static void cmd_search(int argc, char *argv[])
{
    search_filter_t f;
    if (parse_search_args(argc, argv, 2, &f, NULL) != 0) return;
    sqlite3 *db = (sqlite3 *)storage_sqlite_handle();
    sqlite3_stmt *st = search_prepare(db, &f);
    if (!st) return;

    static const coldef_t cols[] = {
        {"编号", 4}, {"结束时间", 19}, {"学号", 8}, {"姓名", 6}, {"教练", 6},
        {"车型", 4}, {"场景", 6}, {"分数", 4}, {"扣分", 4}, {"结果", 6}, {"用时", 5},
    };
    const int NC = (int)(sizeof(cols) / sizeof(cols[0]));
    int n = 0;
    if (f.json) putchar('[');
    while (sqlite3_step(st) == SQLITE_ROW) {
        char b[11][40];
        int sid = sqlite3_column_int(st, 0);
        for (int i = 0; i < 5; i++) col_text(st, i + 1, b[i + 1], sizeof(b[i + 1]));
        int scenario = sqlite3_column_int(st, 6);
        int score = sqlite3_column_int(st, 7);
        int ded = sqlite3_column_int(st, 8);
        int dedn = sqlite3_column_int(st, 9);
        int passed = sqlite3_column_int(st, 10);
        int dur = sqlite3_column_int(st, 11);
        if (f.json) {
            if (n) putchar(',');
            printf("{\"id\":%d,\"end_time\":", sid); json_print_str(b[1]);
            printf(",\"student_id\":"); json_print_str(b[2]);
            printf(",\"student_name\":"); json_print_str(b[3]);
            printf(",\"coach\":"); json_print_str(b[4]);
            printf(",\"license_type\":"); json_print_str(b[5]);
            printf(",\"scenario\":%d,\"total_score\":%d,\"total_deduction\":%d,"
                   "\"deduction_count\":%d,\"passed\":%d,\"duration_s\":%d}",
                   scenario, score, ded, dedn, passed, dur);
        } else {
            if (n == 0) table_head(cols, NC);
            snprintf(b[0], sizeof(b[0]), "%d", sid);
            snprintf(b[6], sizeof(b[6]), "%s", scenario == 2 ? "B_VIOL" : "A_PASS");
            snprintf(b[7], sizeof(b[7]), "%d", score);
            snprintf(b[8], sizeof(b[8]), "%d", ded);
            snprintf(b[9], sizeof(b[9]), "%s", passed ? "合格" : "不合格");
            snprintf(b[10], sizeof(b[10]), "%d", dur);
            for (int i = 0; i < 11; i++) row_cell(b[i], cols[i].width);
            putchar('\n');
        }
        n++;
    }
    sqlite3_finalize(st);
    if (f.json) printf("]\n");
    else if (n == 0) printf("（无符合条件的成绩记录）\n");
    else printf("共 %d 条记录\n", n);
}

static void csv_field(FILE *fp, const char *s)
{
    fputc('"', fp);
    for (const char *p = s ? s : ""; *p; p++) {
        if (*p == '"') fputc('"', fp);
        fputc(*p, fp);
    }
    fputc('"', fp);
}

static void cmd_export(int argc, char *argv[])
{
    search_filter_t f;
    const char *out = NULL;
    if (parse_search_args(argc, argv, 2, &f, &out) != 0) return;
    f.limit = 1000;
    f.json = 0;
    char path[256];
    if (out && *out) snprintf(path, sizeof(path), "%s", out);
    else {
        const char *dir = getenv("CSV_DIR");
        snprintf(path, sizeof(path), "%s/sessions_export.csv", (dir && *dir) ? dir : ".");
    }
    FILE *fp = fopen(path, "w");
    if (!fp) { perror("导出失败，无法写入"); return; }
    fputs("\xEF\xBB\xBF", fp);   /* UTF-8 BOM，Excel 直接打开不乱码 */
    fputs("成绩编号,结束时间,学员编号,姓名,教练,报考车型,激励场景,分数,扣分,扣分项数,结果,用时(秒)\n", fp);
    sqlite3 *db = (sqlite3 *)storage_sqlite_handle();
    sqlite3_stmt *st = search_prepare(db, &f);
    if (!st) { fclose(fp); return; }
    int n = 0;
    while (sqlite3_step(st) == SQLITE_ROW) {
        char b[5][40];
        for (int i = 0; i < 5; i++) col_text(st, i + 1, b[i], sizeof(b[i]));
        fprintf(fp, "%d,", sqlite3_column_int(st, 0));
        csv_field(fp, b[0]); fputc(',', fp);
        csv_field(fp, b[1]); fputc(',', fp);
        csv_field(fp, b[2]); fputc(',', fp);
        csv_field(fp, b[3]); fputc(',', fp);
        csv_field(fp, b[4]); fputc(',', fp);
        fprintf(fp, "%s,%d,%d,%d,%s,%d\n",
                sqlite3_column_int(st, 6) == 2 ? "B_VIOL" : "A_PASS",
                sqlite3_column_int(st, 7), sqlite3_column_int(st, 8),
                sqlite3_column_int(st, 9), sqlite3_column_int(st, 10) ? "合格" : "不合格",
                sqlite3_column_int(st, 11));
        n++;
    }
    sqlite3_finalize(st);
    fclose(fp);
    printf("已导出 %d 条成绩 → %s\n", n, path);
}

/* ---------- stats：分组统计 ---------- */

static void cmd_stats(int argc, char *argv[])
{
    const char *by = "coach";
    char from[24] = "", to[24] = "", coach[32] = "", lic[8] = "";
    int json = 0;
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--by") && i + 1 < argc) by = argv[++i];
        else if (!strcmp(argv[i], "--from") && i + 1 < argc) date_bound(from, sizeof(from), argv[++i], 0);
        else if (!strcmp(argv[i], "--to") && i + 1 < argc) date_bound(to, sizeof(to), argv[++i], 1);
        else if (!strcmp(argv[i], "--coach") && i + 1 < argc) snprintf(coach, sizeof(coach), "%s", argv[++i]);
        else if (!strcmp(argv[i], "--license") && i + 1 < argc) snprintf(lic, sizeof(lic), "%s", argv[++i]);
        else if (!strcmp(argv[i], "--json")) json = 1;
        else { fprintf(stderr, "未知参数: %s（用法见 q.sh help）\n", argv[i]); return; }
    }
    if (strcmp(by, "coach") && strcmp(by, "license") && strcmp(by, "student") && strcmp(by, "day")) {
        fprintf(stderr, "--by 只支持 coach | license | student | day\n");
        return;
    }
    sqlite3 *db = (sqlite3 *)storage_sqlite_handle();
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(db,
        "SELECT CASE ?1 WHEN 'coach' THEN IFNULL(st.coach,'未分配')"
        "               WHEN 'license' THEN IFNULL(st.license_type,'未填')"
        "               WHEN 'student' THEN s.student_id"
        "               ELSE substr(s.end_time,1,10) END AS g,"
        " COUNT(*), IFNULL(SUM(s.passed),0), IFNULL(SUM(s.total_score),0),"
        " IFNULL(SUM(s.total_deduction),0), IFNULL(SUM(s.fatal_count),0)"
        " FROM sessions s LEFT JOIN students st ON st.id = s.student_id"
        " WHERE (?2='' OR s.end_time>=?2) AND (?3='' OR s.end_time<=?3)"
        "   AND (?4='' OR IFNULL(st.coach,'')=?4) AND (?5='' OR IFNULL(st.license_type,'')=?5)"
        " GROUP BY g ORDER BY g", -1, &st, NULL) != SQLITE_OK) {
        fprintf(stderr, "SQL 错误: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_text(st, 1, by, -1, SQLITE_STATIC);
    bind_text_or_null(st, 2, from);
    bind_text_or_null(st, 3, to);
    bind_text_or_null(st, 4, coach);
    bind_text_or_null(st, 5, lic);

    const char *col0 = !strcmp(by, "coach") ? "教练" :
                       (!strcmp(by, "license") ? "车型" :
                        (!strcmp(by, "student") ? "学员编号" : "日期"));
    const coldef_t cols[] = {
        {col0, 12}, {"训练人次", 8}, {"合格人次", 8}, {"合格率", 8},
        {"平均分", 8}, {"平均扣分", 8}, {"不合格项", 8},
    };
    int tot_n = 0, tot_p = 0, tot_s = 0, tot_d = 0, tot_f = 0, g = 0;
    if (json) { fputs("{\"by\":", stdout); json_print_str(by); fputs(",\"groups\":[", stdout); }
    while (sqlite3_step(st) == SQLITE_ROW) {
        char grp[40];
        col_text(st, 0, grp, sizeof(grp));
        int n = sqlite3_column_int(st, 1), p = sqlite3_column_int(st, 2);
        int ssum = sqlite3_column_int(st, 3), dsum = sqlite3_column_int(st, 4);
        int fatal = sqlite3_column_int(st, 5);
        tot_n += n; tot_p += p; tot_s += ssum; tot_d += dsum; tot_f += fatal;
        if (json) {
            if (g) putchar(',');
            fputs("{\"group\":", stdout); json_print_str(grp);
            printf(",\"sessions\":%d,\"passed\":%d,\"pass_rate\":%.1f,"
                   "\"avg_score\":%.1f,\"avg_deduction\":%.1f,\"fatal\":%d}",
                   n, p, n ? 100.0 * p / n : 0.0,
                   n ? (double)ssum / n : 0.0, n ? (double)dsum / n : 0.0, fatal);
        } else {
            if (g == 0) table_head(cols, 7);
            char b[7][40];
            snprintf(b[0], sizeof(b[0]), "%s", grp);
            snprintf(b[1], sizeof(b[1]), "%d", n);
            snprintf(b[2], sizeof(b[2]), "%d", p);
            snprintf(b[3], sizeof(b[3]), "%.1f%%", n ? 100.0 * p / n : 0.0);
            snprintf(b[4], sizeof(b[4]), "%.1f", n ? (double)ssum / n : 0.0);
            snprintf(b[5], sizeof(b[5]), "%.1f", n ? (double)dsum / n : 0.0);
            snprintf(b[6], sizeof(b[6]), "%d", fatal);
            for (int i = 0; i < 7; i++) row_cell(b[i], cols[i].width);
            putchar('\n');
        }
        g++;
    }
    sqlite3_finalize(st);
    if (json) {
        printf("],\"overall\":{\"sessions\":%d,\"passed\":%d,\"pass_rate\":%.1f,"
               "\"avg_score\":%.1f,\"avg_deduction\":%.1f,\"fatal\":%d}}\n",
               tot_n, tot_p, tot_n ? 100.0 * tot_p / tot_n : 0.0,
               tot_n ? (double)tot_s / tot_n : 0.0, tot_n ? (double)tot_d / tot_n : 0.0, tot_f);
        return;
    }
    if (g == 0) { printf("（该时间段内没有训练记录）\n"); return; }
    for (int i = 0; i < 7; i++) {
        for (int k = 0; k < cols[i].width; k++) putchar('-');
        putchar(' ');
    }
    putchar('\n');
    char tb[7][40];
    snprintf(tb[0], sizeof(tb[0]), "合计");
    snprintf(tb[1], sizeof(tb[1]), "%d", tot_n);
    snprintf(tb[2], sizeof(tb[2]), "%d", tot_p);
    snprintf(tb[3], sizeof(tb[3]), "%.1f%%", tot_n ? 100.0 * tot_p / tot_n : 0.0);
    snprintf(tb[4], sizeof(tb[4]), "%.1f", tot_n ? (double)tot_s / tot_n : 0.0);
    snprintf(tb[5], sizeof(tb[5]), "%.1f", tot_n ? (double)tot_d / tot_n : 0.0);
    snprintf(tb[6], sizeof(tb[6]), "%d", tot_f);
    for (int i = 0; i < 7; i++) row_cell(tb[i], cols[i].width);
    putchar('\n');
}

/* ---------- top：违规项排行 ---------- */

static void cmd_top(int argc, char *argv[])
{
    char from[24] = "", to[24] = "";
    int limit = 8;
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--from") && i + 1 < argc) date_bound(from, sizeof(from), argv[++i], 0);
        else if (!strcmp(argv[i], "--to") && i + 1 < argc) date_bound(to, sizeof(to), argv[++i], 1);
        else if (!strcmp(argv[i], "--limit") && i + 1 < argc) limit = atoi(argv[++i]);
        else { fprintf(stderr, "未知参数: %s（用法见 q.sh help）\n", argv[i]); return; }
    }
    if (limit < 1) limit = 8;
    sqlite3 *db = (sqlite3 *)storage_sqlite_handle();
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(db,
        "SELECT e.rule_id, e.description, COUNT(*) AS cnt, IFNULL(SUM(e.is_fatal),0),"
        " IFNULL(SUM(e.points),0)"
        " FROM events e JOIN sessions s ON s.id = e.session_id"
        " WHERE (?1='' OR s.end_time>=?1) AND (?2='' OR s.end_time<=?2)"
        " GROUP BY e.rule_id ORDER BY cnt DESC, e.rule_id LIMIT ?3",
        -1, &st, NULL) != SQLITE_OK) return;
    bind_text_or_null(st, 1, from);
    bind_text_or_null(st, 2, to);
    sqlite3_bind_int(st, 3, limit);
    const coldef_t cols[] = {{"排名", 4}, {"规则", 6}, {"扣分项描述", 24}, {"出现次数", 8},
                             {"其中不合格", 10}, {"扣分合计", 8}};
    int n = 0;
    while (sqlite3_step(st) == SQLITE_ROW) {
        if (n == 0) table_head(cols, 6);
        char b[6][40];
        snprintf(b[0], sizeof(b[0]), "%d", n + 1);
        snprintf(b[1], sizeof(b[1]), "R%02d", sqlite3_column_int(st, 0));
        col_text(st, 1, b[2], sizeof(b[2]));
        snprintf(b[3], sizeof(b[3]), "%d", sqlite3_column_int(st, 2));
        snprintf(b[4], sizeof(b[4]), "%d", sqlite3_column_int(st, 3));
        snprintf(b[5], sizeof(b[5]), "%d", sqlite3_column_int(st, 4));
        for (int i = 0; i < 6; i++) row_cell(b[i], cols[i].width);
        putchar('\n');
        n++;
    }
    sqlite3_finalize(st);
    if (n == 0) printf("（暂无扣分事件，或该时间段内没有训练记录）\n");
}

#endif /* STORAGE_USE_SQLITE3 */

static void usage(void)
{
    puts("板端本地 SQL 查询工具（score_query，一般经 q.sh 调用）");
    puts("");
    puts("  list [N]                      最近 N 条训练成绩（默认 64 条，JSON）");
    puts("  summary [学号]                学员汇总：训练/合格次数、合格率、最近训练（JSON）");
    puts("  unsynced                      待补传记录（synced=0，JSON）");
    puts("  rules                         当前生效的评分规则参数（JSON）");
    puts("  students [--status 在训] [--coach 李强] [--license C1] [--kw 张]");
    puts("                                学员档案列表（可按状态/教练/车型/关键字筛选）");
    puts("  student <编号|姓名|手机号>     学员档案 + 训练统计 + 最近成绩");
    puts("  search [--student 学号] [--kw 张] [--coach 李强] [--license C1]");
    puts("         [--from 2026-12-01] [--to 2026-12-31] [--passed 1|0]");
    puts("         [--scenario 1|2] [--limit 20] [--json]");
    puts("                                成绩查询（关联学员档案，可按时间/教练/车型/是否合格）");
    puts("  stats [--by coach|license|student|day] [--from D] [--to D]");
    puts("        [--coach 李强] [--license C1] [--json]");
    puts("                                分组统计：训练人次、合格率、平均分、平均扣分、不合格项");
    puts("  top [--from D] [--to D] [--limit 8]");
    puts("                                扣分项排行（哪个规则触发最多）");
    puts("  export [out.csv] [同 search 的过滤参数]");
    puts("                                导出成绩 CSV（默认写到 CSV_DIR/sessions_export.csv）");
    puts("  help                          显示本帮助");
    puts("");
    puts("示例：");
    puts("  ./q.sh student 2026001");
    puts("  ./q.sh search --coach 李强 --from 2026-12-01 --to 2026-12-31");
    puts("  ./q.sh stats --by license");
    puts("  ./q.sh top --limit 5");
    puts("  ./q.sh export /tmp/scores.csv --passed 0");
}

int main(int argc, char *argv[])
{
    const char *cmd = (argc > 1) ? argv[1] : "list";
    if (!strcmp(cmd, "help") || !strcmp(cmd, "--help") || !strcmp(cmd, "-h")) {
        usage();
        return 0;
    }
    const char *path = getenv("TRAINING_DB");
    if (storage_init(path ? path : STORAGE_DB_PATH) != 0) return 1;

    if (!strcmp(cmd, "list")) cmd_list(argc, argv);
    else if (!strcmp(cmd, "unsynced")) cmd_unsynced();
    else if (!strcmp(cmd, "summary")) cmd_summary((argc > 2) ? argv[2] : "");
    else if (!strcmp(cmd, "rules")) cmd_rules();
#ifdef STORAGE_USE_SQLITE3
    else if (!strcmp(cmd, "students")) cmd_students(argc, argv);
    else if (!strcmp(cmd, "student")) cmd_student((argc > 2) ? argv[2] : "");
    else if (!strcmp(cmd, "search")) cmd_search(argc, argv);
    else if (!strcmp(cmd, "stats")) cmd_stats(argc, argv);
    else if (!strcmp(cmd, "top")) cmd_top(argc, argv);
    else if (!strcmp(cmd, "export")) cmd_export(argc, argv);
#endif
    else {
        fprintf(stderr, "未知或不可用的子命令：%s\n（SQL 查询需要 SQLite 后端；运行 `q.sh help` 查看用法）\n", cmd);
        storage_close();
        return 1;
    }

    storage_close();
    return 0;
}
