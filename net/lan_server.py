#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
lan_server.py — 局域网学员档案 / 成绩查询 / 统计分析 / 规则下发（HTTP，仅标准库）

职责分离（答辩口径）：
  * 管理端（小程序 / 本文件自带管理页）：学员档案增删改查、成绩报表与统计、规则下发
  * i.MX6ULL 板端：训练结束只做一次 POST /api/sessions 上报 + 本地只读 SQL 查询
                   （q.sh / score_query），不做管理，避免双写

数据全部落在本地 SQLite（离线可用，不依赖云端额度）；后续小程序上线可把这套接口
原样托管到任意能跑 Python 的主机 / 板端自带服务 / 云托管，前端代码不用改。

启动：
  python3 net/lan_server.py --port 8080
  TRAINING_DB=./lan_data/training.db RULES_JSON=./lan_data/rules.json python3 net/lan_server.py

接口：
  GET    /api/students          学员列表（?kw=&coach=&license=&status=）
  GET    /api/students/<id>     学员档案 + 最近成绩
  POST   /api/students          新增/覆盖学员档案（字段：id,name,gender,phone,license_type,coach,enroll_date,subject_stage,status,remark）
  PUT    /api/students/<id>     修改学员档案（只更新传入字段）
  DELETE /api/students/<id>     删除学员档案
  GET    /api/sessions          成绩列表（?student=&kw=&coach=&license=&from=&to=&passed=&scenario=&limit=）
  GET    /api/sessions/<id>     单条成绩 + 扣分明细
  POST   /api/sessions          板端上报一条成绩（只上报）
  POST   /api/sync              板端断网补传（批量）
  DELETE /api/sessions/<id>     删除成绩（管理端）
  GET    /api/stats             分组统计（?by=coach|license|student|day&from=&to=&coach=&license=）
  GET    /api/violations        扣分项排行（?from=&to=&limit=）
  GET    /api/export            导出成绩 CSV（过滤参数同 /api/sessions）
  GET    /api/summary           合格率统计（原接口保留）
  GET    /api/meta              筛选项字典（教练/车型/状态/日期范围，供小程序下拉框）
  GET    /api/rules             查看规则参数
  PUT    /api/rules             下发规则参数（写 rules.json，板端拉取后重跑分数变化）
  GET    /                      简易管理页（档案 / 成绩 / 统计）
"""
import io
import os
import csv
import json
import sqlite3
import argparse
import datetime
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlparse, parse_qs

DB = os.environ.get("TRAINING_DB", "./lan_data/training.db")
RULES = os.environ.get("RULES_JSON", "./lan_data/rules.json")
DEFAULT_RULES = {
    "front_tolerance_cm": 50.0,
    "right_warn_cm": 30.0,
    "right_fail_cm": 50.0,
    "rollback_warn_cm": 10.0,
    "rollback_fail_cm": 30.0,
}

# 学员档案字段（驾校实际口径）：除编号/姓名外都是可选项
STUDENT_FIELDS = ["name", "gender", "phone", "license_type", "coach",
                  "enroll_date", "subject_stage", "status", "remark"]
STUDENT_NEW_COLS = [
    ("gender", "TEXT"), ("phone", "TEXT"), ("license_type", "TEXT"), ("coach", "TEXT"),
    ("enroll_date", "TEXT"), ("subject_stage", "TEXT"), ("status", "TEXT"),
    ("remark", "TEXT"), ("updated_at", "TEXT"),
]


def now_str():
    return datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")


def today_str():
    return datetime.date.today().isoformat()


def ensure_cols(c, table, cols):
    """旧库升级：缺列则 ALTER TABLE 补列（板端 storage_mgr.c 的迁移逻辑与此一致）"""
    have = {r[1] for r in c.execute("PRAGMA table_info(%s)" % table)}
    for name, decl in cols:
        if name not in have:
            c.execute("ALTER TABLE %s ADD COLUMN %s %s" % (table, name, decl))


def db():
    os.makedirs(os.path.dirname(DB) or ".", exist_ok=True)
    c = sqlite3.connect(DB)
    c.row_factory = sqlite3.Row
    c.executescript("""
    CREATE TABLE IF NOT EXISTS students(
        id TEXT PRIMARY KEY, name TEXT, student_no TEXT, created_at TEXT,
        gender TEXT, phone TEXT, license_type TEXT, coach TEXT,
        enroll_date TEXT, subject_stage TEXT, status TEXT, remark TEXT, updated_at TEXT);
    CREATE TABLE IF NOT EXISTS sessions(
        id INTEGER PRIMARY KEY AUTOINCREMENT, student_id TEXT, subject TEXT,
        start_time TEXT, end_time TEXT, duration_s INT, scenario INT,
        total_score INT, total_deduction INT, deduction_count INT, fatal_count INT,
        passed INT, final_rollback_cm REAL, final_front_deviation REAL,
        final_right_margin REAL, csv_path TEXT, synced INT DEFAULT 0, weather TEXT);
    CREATE TABLE IF NOT EXISTS events(
        id INTEGER PRIMARY KEY AUTOINCREMENT, session_id INT, ts_ms INTEGER,
        rule_id INT, description TEXT, points INT, is_fatal INT, distance_cm REAL);
    CREATE TABLE IF NOT EXISTS summary(
        student_id TEXT PRIMARY KEY, total_sessions INT, passed_sessions INT,
        pass_rate REAL, avg_d_long REAL, last_training TEXT);
    """)
    ensure_cols(c, "students", STUDENT_NEW_COLS)
    c.commit()
    return c


def rows(c, sql, args=()):
    return [dict(r) for r in c.execute(sql, args).fetchall()]


def q1(q, key, default=""):
    return (q.get(key) or [default])[0].strip()


def date_bound(q, key, is_to):
    v = q1(q, key)
    if not v:
        return ""
    if len(v) == 10:
        return v + (" 23:59:59" if is_to else " 00:00:00")
    return v


def session_filters(q):
    """把查询参数翻译成 WHERE 子句与绑定参数（sessions s LEFT JOIN students st）"""
    where, args = [], []
    sid = q1(q, "student")
    if sid:
        where.append("s.student_id=?"); args.append(sid)
    kw = q1(q, "kw")
    if kw:
        where.append("(IFNULL(st.name,'') LIKE '%'||?||'%' OR s.student_id LIKE '%'||?||'%')")
        args += [kw, kw]
    coach = q1(q, "coach")
    if coach:
        where.append("IFNULL(st.coach,'')=?"); args.append(coach)
    lic = q1(q, "license")
    if lic:
        where.append("IFNULL(st.license_type,'')=?"); args.append(lic)
    f, t = date_bound(q, "from", False), date_bound(q, "to", True)
    if f:
        where.append("s.end_time>=?"); args.append(f)
    if t:
        where.append("s.end_time<=?"); args.append(t)
    passed = q1(q, "passed")
    if passed in ("0", "1"):
        where.append("s.passed=?"); args.append(int(passed))
    scenario = q1(q, "scenario")
    if scenario in ("1", "2"):
        where.append("s.scenario=?"); args.append(int(scenario))
    return (" WHERE " + " AND ".join(where)) if where else "", args


SESSION_SELECT = (
    "SELECT s.*, IFNULL(st.name,'') AS student_name, IFNULL(st.coach,'') AS coach,"
    " IFNULL(st.license_type,'') AS license_type"
    " FROM sessions s LEFT JOIN students st ON st.id = s.student_id")


def query_sessions(c, q, default_limit=20, max_limit=1000):
    where, args = session_filters(q)
    try:
        limit = int(q1(q, "limit", str(default_limit)) or default_limit)
    except ValueError:
        limit = default_limit
    limit = max(1, min(limit, max_limit))
    sql = SESSION_SELECT + where + " ORDER BY s.id DESC LIMIT ?"
    return rows(c, sql, tuple(args) + (limit,))


def upsert_student(c, sid, b):
    cur = c.execute("SELECT * FROM students WHERE id=?", (sid,)).fetchone()
    base = dict(cur) if cur else {}
    now = now_str()
    vals = {
        "id": sid,
        "name": b.get("name", base.get("name", "") or sid),
        "student_no": base.get("student_no", sid) or sid,
        "gender": b.get("gender", base.get("gender", "") or ""),
        "phone": b.get("phone", base.get("phone", "") or ""),
        "license_type": b.get("license_type", base.get("license_type", "") or ""),
        "coach": b.get("coach", base.get("coach", "") or ""),
        "enroll_date": b.get("enroll_date", base.get("enroll_date", "") or (today_str() if not cur else "")),
        "subject_stage": b.get("subject_stage", base.get("subject_stage", "") or "科目二"),
        "status": b.get("status", base.get("status", "") or "在训"),
        "remark": b.get("remark", base.get("remark", "") or ""),
        "created_at": base.get("created_at", "") or now,
        "updated_at": now,
    }
    c.execute(
        "INSERT INTO students(id,name,student_no,gender,phone,license_type,coach,enroll_date,"
        "subject_stage,status,remark,created_at,updated_at)"
        " VALUES(:id,:name,:student_no,:gender,:phone,:license_type,:coach,:enroll_date,"
        ":subject_stage,:status,:remark,:created_at,:updated_at)"
        " ON CONFLICT(id) DO UPDATE SET name=excluded.name, student_no=excluded.student_no,"
        " gender=excluded.gender, phone=excluded.phone, license_type=excluded.license_type,"
        " coach=excluded.coach, enroll_date=excluded.enroll_date,"
        " subject_stage=excluded.subject_stage, status=excluded.status,"
        " remark=excluded.remark, updated_at=excluded.updated_at", vals)
    return vals


def send(h, code, obj):
    body = json.dumps(obj, ensure_ascii=False).encode("utf-8")
    h.send_response(code)
    h.send_header("Content-Type", "application/json; charset=utf-8")
    h.send_header("Content-Length", str(len(body)))
    h.send_header("Access-Control-Allow-Origin", "*")
    h.end_headers()
    h.wfile.write(body)


class Handler(BaseHTTPRequestHandler):
    def log_message(self, fmt, *args):
        print("[lan] " + fmt % args)

    def body(self):
        n = int(self.headers.get("Content-Length", 0))
        if not n:
            return {}
        try:
            return json.loads(self.rfile.read(n).decode("utf-8"))
        except Exception:
            return {}

    def do_OPTIONS(self):
        self.send_response(204)
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET,POST,PUT,DELETE,OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")
        self.end_headers()

    # ---------- 查询 ----------
    def do_GET(self):
        u = urlparse(self.path)
        p, q = u.path, parse_qs(u.query)
        c = db()
        try:
            if p == "/":
                self.send_response(200)
                self.send_header("Content-Type", "text/html; charset=utf-8")
                self.send_header("Content-Length", str(len(INDEX_HTML.encode("utf-8"))))
                self.end_headers()
                self.wfile.write(INDEX_HTML.encode("utf-8"))
                return
            if p == "/api/sessions":
                return send(self, 200, query_sessions(c, q, default_limit=20, max_limit=1000))
            if p == "/api/sessions/":
                return send(self, 200, query_sessions(c, q, default_limit=20, max_limit=1000))
            if p.startswith("/api/sessions/"):
                sid = int(p.rsplit("/", 1)[1])
                s = rows(c, SESSION_SELECT + " WHERE s.id=?", (sid,))
                if not s:
                    return send(self, 404, {"error": "not found"})
                s[0]["events"] = rows(c, "SELECT * FROM events WHERE session_id=? ORDER BY ts_ms", (sid,))
                return send(self, 200, s[0])
            if p == "/api/export":
                return self.export_csv(c, q)
            if p == "/api/summary":
                sid = q1(q, "student")
                if sid:
                    return send(self, 200, rows(c, "SELECT * FROM summary WHERE student_id=?", (sid,)))
                return send(self, 200, rows(c, "SELECT * FROM summary ORDER BY student_id"))
            if p == "/api/students":
                where, args = [], []
                for key, col in (("status", "IFNULL(s.status,'')"), ("coach", "IFNULL(s.coach,'')"),
                                 ("license", "IFNULL(s.license_type,'')")):
                    v = q1(q, key)
                    if v:
                        where.append("%s=?" % col); args.append(v)
                kw = q1(q, "kw")
                if kw:
                    where.append("(IFNULL(s.name,'') LIKE '%'||?||'%' OR s.id LIKE '%'||?||'%'"
                                 " OR IFNULL(s.phone,'') LIKE '%'||?||'%')")
                    args += [kw, kw, kw]
                sql = ("SELECT s.*, IFNULL(m.total_sessions,0) AS total_sessions,"
                       " IFNULL(m.passed_sessions,0) AS passed_sessions,"
                       " IFNULL(m.pass_rate,0) AS pass_rate,"
                       " IFNULL(m.last_training,'') AS last_training"
                       " FROM students s LEFT JOIN summary m ON m.student_id=s.id")
                if where:
                    sql += " WHERE " + " AND ".join(where)
                sql += " ORDER BY s.id"
                return send(self, 200, rows(c, sql, tuple(args)))
            if p.startswith("/api/students/"):
                sid = p.rsplit("/", 1)[1]
                s = rows(c, "SELECT s.*, IFNULL(m.total_sessions,0) AS total_sessions,"
                            " IFNULL(m.passed_sessions,0) AS passed_sessions,"
                            " IFNULL(m.pass_rate,0) AS pass_rate,"
                            " IFNULL(m.last_training,'') AS last_training"
                            " FROM students s LEFT JOIN summary m ON m.student_id=s.id"
                            " WHERE s.id=?", (sid,))
                if not s:
                    return send(self, 404, {"error": "not found"})
                s[0]["recent"] = rows(c, SESSION_SELECT + " WHERE s.student_id=? ORDER BY s.id DESC LIMIT 10", (sid,))
                return send(self, 200, s[0])
            if p == "/api/stats":
                return send(self, 200, stats(c, q))
            if p == "/api/violations":
                return send(self, 200, violations(c, q))
            if p == "/api/meta":
                meta = {
                    "coaches": [r["coach"] for r in rows(
                        c, "SELECT DISTINCT coach FROM students WHERE IFNULL(coach,'')<>'' ORDER BY coach")],
                    "licenses": [r["license_type"] for r in rows(
                        c, "SELECT DISTINCT license_type FROM students WHERE IFNULL(license_type,'')<>'' ORDER BY license_type")],
                    "statuses": [r["status"] for r in rows(
                        c, "SELECT DISTINCT status FROM students WHERE IFNULL(status,'')<>'' ORDER BY status")],
                    "stages": [r["subject_stage"] for r in rows(
                        c, "SELECT DISTINCT subject_stage FROM students WHERE IFNULL(subject_stage,'')<>'' ORDER BY subject_stage")],
                    "first_day": (rows(c, "SELECT MIN(end_time) AS d FROM sessions")[0]["d"] or "")[:10],
                    "last_day": (rows(c, "SELECT MAX(end_time) AS d FROM sessions")[0]["d"] or "")[:10],
                    "server_time": now_str(),
                }
                return send(self, 200, meta)
            if p == "/api/rules":
                return send(self, 200, read_rules())
            return send(self, 404, {"error": "unknown path"})
        finally:
            c.close()

    def export_csv(self, c, q):
        items = query_sessions(c, q, default_limit=1000, max_limit=5000)
        buf = io.StringIO()
        w = csv.writer(buf, lineterminator="\n")
        w.writerow(["成绩编号", "结束时间", "学员编号", "姓名", "教练", "报考车型",
                    "激励场景", "分数", "扣分", "扣分项数", "结果", "用时(秒)"])
        for x in items:
            w.writerow([x["id"], x["end_time"], x["student_id"], x.get("student_name", ""),
                        x.get("coach", ""), x.get("license_type", ""),
                        "B_VIOL" if x.get("scenario") == 2 else "A_PASS",
                        x.get("total_score"), x.get("total_deduction"), x.get("deduction_count"),
                        "合格" if x.get("passed") else "不合格", x.get("duration_s")])
        data = ("\ufeff" + buf.getvalue()).encode("utf-8")
        self.send_response(200)
        self.send_header("Content-Type", "text/csv; charset=utf-8")
        self.send_header("Content-Disposition", "attachment; filename=sessions_export.csv")
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Access-Control-Allow-Origin", "*")
        self.end_headers()
        self.wfile.write(data)

    # ---------- 上报 / 新增 ----------
    def do_POST(self):
        u = urlparse(self.path)
        p, b = u.path, self.body()
        c = db()
        try:
            if p == "/api/sessions" or p == "/api/sync":
                items = b if isinstance(b, list) else [b]
                ids = []
                for it in items:
                    cur = c.execute(
                        "INSERT INTO sessions(student_id,subject,end_time,duration_s,scenario,"
                        "total_score,total_deduction,deduction_count,fatal_count,passed,"
                        "final_rollback_cm,final_front_deviation,final_right_margin,csv_path,synced)"
                        " VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,1)",
                        (it.get("student_id", ""), it.get("subject", "坡道定点停车与起步"),
                         it.get("end_time", now_str()), it.get("duration_s", 0), it.get("scenario", 0),
                         it.get("total_score", 0), it.get("total_deduction", 0),
                         it.get("deduction_count", 0), it.get("fatal_count", 0),
                         it.get("passed", 0), it.get("final_rollback_cm", 0),
                         it.get("final_front_deviation", 0), it.get("final_right_margin", 0),
                         it.get("csv_path", "")))
                    sid = cur.lastrowid
                    ids.append(sid)
                    for e in it.get("events", []):
                        c.execute("INSERT INTO events(session_id,ts_ms,rule_id,description,points,is_fatal,distance_cm)"
                                  " VALUES(?,?,?,?,?,?,?)",
                                  (sid, e.get("timestamp_ms", 0), e.get("rule_id", 0),
                                   e.get("description", ""), e.get("points", 0),
                                   e.get("is_fatal", 0), e.get("distance_cm", 0)))
                    s = it.get("student_id", "")
                    c.execute("INSERT INTO summary(student_id,total_sessions,passed_sessions,pass_rate,avg_d_long,last_training)"
                              " VALUES(?,1,?,?,?,?) ON CONFLICT(student_id) DO UPDATE SET"
                              " total_sessions=total_sessions+1,"
                              " passed_sessions=passed_sessions+excluded.passed_sessions,"
                              " pass_rate=CAST(passed_sessions+excluded.passed_sessions AS REAL)/(total_sessions+1),"
                              " last_training=excluded.last_training",
                              (s, it.get("passed", 0), float(it.get("passed", 0)),
                               it.get("final_front_deviation", 0), it.get("end_time", now_str())))
                c.commit()
                print("[lan] 上报/补传 %d 条, ids=%s" % (len(ids), ids))
                return send(self, 201, {"ok": True, "ids": ids})
            if p == "/api/students":
                sid = str(b.get("id", "")).strip()
                if not sid:
                    return send(self, 400, {"error": "缺少学员编号 id"})
                vals = upsert_student(c, sid, b)
                c.commit()
                print("[lan] 学员档案已保存: %s %s" % (sid, vals["name"]))
                return send(self, 201, {"ok": True, "student": vals})
            if p == "/api/rules":
                return send(self, 200, write_rules(b))
            return send(self, 404, {"error": "unknown path"})
        finally:
            c.close()

    # ---------- 修改（规则下发 / 学员） ----------
    def do_PUT(self):
        u = urlparse(self.path)
        p, b = u.path, self.body()
        c = db()
        try:
            if p == "/api/rules":
                cur = write_rules(b)
                return send(self, 200, {"ok": True, "rules": cur})
            if p.startswith("/api/students/"):
                sid = p.rsplit("/", 1)[1]
                old = c.execute("SELECT * FROM students WHERE id=?", (sid,)).fetchone()
                if not old:
                    return send(self, 404, {"error": "学员不存在，请先 POST /api/students 建档"})
                sets, args = [], []
                for k in STUDENT_FIELDS:
                    if k in b:
                        sets.append("%s=?" % k); args.append("" if b[k] is None else str(b[k]))
                if not sets:
                    return send(self, 400, {"error": "没有可更新的字段"})
                sets.append("updated_at=?")
                args.append(now_str())
                args.append(sid)
                c.execute("UPDATE students SET " + ", ".join(sets) + " WHERE id=?", tuple(args))
                c.commit()
                print("[lan] 学员档案已修改: %s %s" % (sid, sorted(k for k in b if k in STUDENT_FIELDS)))
                return send(self, 200, {"ok": True, "student": dict(c.execute(
                    "SELECT * FROM students WHERE id=?", (sid,)).fetchone())})
            return send(self, 404, {"error": "unknown path"})
        finally:
            c.close()

    def do_DELETE(self):
        u = urlparse(self.path)
        p = u.path
        c = db()
        try:
            if p.startswith("/api/students/"):
                sid = p.rsplit("/", 1)[1]
                c.execute("DELETE FROM students WHERE id=?", (sid,))
                c.commit()
                return send(self, 200, {"ok": True})
            if p.startswith("/api/sessions/"):
                sid = int(p.rsplit("/", 1)[1])
                c.execute("DELETE FROM events WHERE session_id=?", (sid,))
                c.execute("DELETE FROM sessions WHERE id=?", (sid,))
                c.execute("DELETE FROM summary WHERE student_id NOT IN (SELECT DISTINCT student_id FROM sessions)")
                c.commit()
                return send(self, 200, {"ok": True})
            return send(self, 404, {"error": "unknown path"})
        finally:
            c.close()


def read_rules():
    cur = dict(DEFAULT_RULES)
    try:
        with open(RULES, encoding="utf-8") as f:
            cur.update(json.load(f))
    except Exception:
        pass
    return cur


def write_rules(b):
    cur = read_rules()
    cur.update({k: v for k, v in b.items() if k in DEFAULT_RULES})
    os.makedirs(os.path.dirname(RULES) or ".", exist_ok=True)
    with open(RULES, "w", encoding="utf-8") as f:
        json.dump(cur, f, ensure_ascii=False, indent=2)
    print("[lan] 规则已下发 -> %s : %s" % (RULES, cur))
    return cur


def stats(c, q):
    by = q1(q, "by", "coach") or "coach"
    if by not in ("coach", "license", "student", "day"):
        by = "coach"
    where, args = [], []
    f, t = date_bound(q, "from", False), date_bound(q, "to", True)
    if f:
        where.append("s.end_time>=?"); args.append(f)
    if t:
        where.append("s.end_time<=?"); args.append(t)
    if q1(q, "coach"):
        where.append("IFNULL(st.coach,'')=?"); args.append(q1(q, "coach"))
    if q1(q, "license"):
        where.append("IFNULL(st.license_type,'')=?"); args.append(q1(q, "license"))
    w = (" WHERE " + " AND ".join(where)) if where else ""
    gexpr = {
        "coach": "IFNULL(st.coach,'未分配')",
        "license": "IFNULL(st.license_type,'未填')",
        "student": "s.student_id",
        "day": "substr(s.end_time,1,10)",
    }[by]
    base = (" FROM sessions s LEFT JOIN students st ON st.id = s.student_id" + w)
    gsql = ("SELECT " + gexpr + " AS grp, COUNT(*) AS sessions, IFNULL(SUM(s.passed),0) AS passed,"
            " IFNULL(SUM(s.total_score),0) AS score_sum, IFNULL(SUM(s.total_deduction),0) AS ded_sum,"
            " IFNULL(SUM(s.fatal_count),0) AS fatal" + base + " GROUP BY grp ORDER BY grp")
    groups, tot = [], {"sessions": 0, "passed": 0, "score_sum": 0, "ded_sum": 0, "fatal": 0}
    for r in c.execute(gsql, tuple(args)).fetchall():
        n = r["sessions"] or 0
        groups.append({
            "group": r["grp"], "sessions": n, "passed": r["passed"],
            "pass_rate": round(100.0 * r["passed"] / n, 1) if n else 0.0,
            "avg_score": round(float(r["score_sum"] or 0) / n, 1) if n else 0.0,
            "avg_deduction": round(float(r["ded_sum"] or 0) / n, 1) if n else 0.0,
            "fatal": r["fatal"],
        })
        for k in tot:
            tot[k] += (r[k] or 0)
    n = tot["sessions"]
    overall = {
        "sessions": n, "passed": tot["passed"],
        "pass_rate": round(100.0 * tot["passed"] / n, 1) if n else 0.0,
        "avg_score": round(float(tot["score_sum"]) / n, 1) if n else 0.0,
        "avg_deduction": round(float(tot["ded_sum"]) / n, 1) if n else 0.0,
        "fatal": tot["fatal"],
    }
    return {"by": by, "overall": overall, "groups": groups}


def violations(c, q):
    where, args = [], []
    f, t = date_bound(q, "from", False), date_bound(q, "to", True)
    if f:
        where.append("s.end_time>=?"); args.append(f)
    if t:
        where.append("s.end_time<=?"); args.append(t)
    try:
        limit = int(q1(q, "limit", "10") or 10)
    except ValueError:
        limit = 10
    limit = max(1, min(limit, 50))
    sql = ("SELECT e.rule_id AS rule_id, IFNULL(e.description,'') AS description, COUNT(*) AS count,"
           " IFNULL(SUM(e.is_fatal),0) AS fatal, IFNULL(SUM(e.points),0) AS points"
           " FROM events e JOIN sessions s ON s.id = e.session_id"
           + ((" WHERE " + " AND ".join(where)) if where else "")
           + " GROUP BY e.rule_id ORDER BY count DESC, e.rule_id LIMIT ?")
    return rows(c, sql, tuple(args) + (limit,))


INDEX_HTML = r"""<!doctype html><html lang="zh-CN"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>驾培训练 · 学员档案与成绩管理（局域网）</title>
<style>
:root{--bg:#0b1220;--card:#142238;--line:#27405e;--pri:#0ec8d8;--txt:#f1f5f9;--mut:#94a3b8;--ok:#22c55e;--warn:#f59e0b;--bad:#ef4444;--dim:#64748b}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--txt);font:14px/1.6 system-ui,"Microsoft YaHei",sans-serif}
.wrap{max-width:1120px;margin:0 auto;padding:20px 16px 48px}
h1{font-size:20px;margin:0 0 4px;color:var(--pri)}.sub{color:var(--mut);font-size:13px;margin-bottom:14px}
.cards{display:grid;grid-template-columns:repeat(4,1fr);gap:10px;margin-bottom:14px}
.stat{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:12px 14px}
.stat b{display:block;font-size:24px;color:var(--pri);font-weight:600}.stat span{color:var(--mut);font-size:12px}
.tabs{display:flex;gap:8px;margin-bottom:12px;flex-wrap:wrap}
.tab{padding:7px 16px;border-radius:9px;border:1px solid var(--line);background:var(--card);color:var(--mut);cursor:pointer}
.tab.on{background:var(--pri);border-color:var(--pri);color:#06202a;font-weight:600}
.panel{display:none}.panel.on{display:block}
.bar{display:flex;gap:8px;flex-wrap:wrap;align-items:center;margin-bottom:10px}
input,select{background:#0b1220;border:1px solid var(--line);color:var(--txt);border-radius:8px;padding:6px 10px;font:inherit;min-width:0}
input::placeholder{color:var(--dim)}button{background:var(--pri);border:0;color:#06202a;border-radius:8px;padding:7px 14px;font:inherit;font-weight:600;cursor:pointer}
button.ghost{background:#263449;color:var(--txt);font-weight:400}button.mini{padding:3px 9px;font-size:12px;font-weight:400}
button.danger{background:#3b1a1a;color:#fca5a5}
.box{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:10px;overflow:auto;margin-bottom:14px}
table{border-collapse:collapse;width:100%;font-size:13px}th,td{padding:6px 8px;border-bottom:1px solid #1e3350;text-align:left;white-space:nowrap}
th{color:var(--mut);font-weight:500;position:sticky;top:0;background:var(--card)}
.ok{color:var(--ok)}.bad{color:var(--bad)}.warn{color:var(--warn)}.dim{color:var(--dim)}
.form{display:grid;grid-template-columns:repeat(5,1fr);gap:8px;background:var(--card);border:1px solid var(--line);border-radius:12px;padding:12px;margin-bottom:10px}
.form input,.form select{width:100%}.form .full{grid-column:span 2}
.hint{color:var(--dim);font-size:12px;margin:6px 2px}.note{color:var(--mut);font-size:12px}
h3{margin:4px 0 8px;font-size:15px;color:var(--txt)}
@media(max-width:760px){.cards{grid-template-columns:repeat(2,1fr)}.form{grid-template-columns:1fr 1fr}.form .full{grid-column:span 2}}
</style>
<div class="wrap">
<h1>驾培训练 · 学员档案与成绩管理</h1>
<div class="sub">局域网管理端（仅 Python 标准库 + 本地 SQLite，离线可用）· 学员建档 / 成绩查询 / 统计分析 / 规则下发</div>
<div class="cards">
  <div class="stat"><b id="sStu">-</b><span>在册学员（人）</span></div>
  <div class="stat"><b id="sSes">-</b><span>累计训练（人次）</span></div>
  <div class="stat"><b id="sRate">-</b><span>总体合格率</span></div>
  <div class="stat"><b id="sScore">-</b><span>平均成绩（分）</span></div>
</div>
<div class="tabs">
  <div class="tab on" data-t="stu">学员档案</div>
  <div class="tab" data-t="ses">训练成绩</div>
  <div class="tab" data-t="stat">统计分析</div>
  <div class="tab" data-t="rules">评分规则</div>
</div>

<div class="panel on" id="p-stu">
  <div class="form">
    <input id="f_id" placeholder="学员编号 *（6~7位，登录用）">
    <input id="f_name" placeholder="姓名 *">
    <select id="f_gender"><option value="">性别</option><option>男</option><option>女</option></select>
    <input id="f_phone" placeholder="手机号">
    <select id="f_lic"><option value="">报考车型</option><option>C1</option><option>C2</option><option>B2</option><option>D</option></select>
    <input id="f_coach" placeholder="带教教练">
    <input id="f_enroll" type="date" title="报名日期">
    <select id="f_stage"><option value="">当前科目</option><option>科目一</option><option>科目二</option><option>科目三</option><option>科目四</option><option>已结业</option></select>
    <select id="f_status"><option value="">状态</option><option>在训</option><option>暂停</option><option>结业</option></select>
    <input id="f_remark" placeholder="备注">
    <button onclick="saveStu()" id="btnSave">新增学员档案</button>
    <button class="ghost" onclick="resetForm()">清空表单</button>
  </div>
  <div class="hint">点表格里的「编辑」可把档案填入上方表单，改完点「保存修改」。板端登录按学员编号校验档案，未建档的编号无法登录（「一键体验」除外）。</div>
  <div class="bar">
    <input id="q_kw" placeholder="搜编号 / 姓名 / 手机" onkeydown="if(event.key==='Enter')loadStu()">
    <input id="q_coach" placeholder="教练" style="width:90px">
    <input id="q_lic" placeholder="车型" style="width:70px">
    <select id="q_status"><option value="">全部状态</option><option>在训</option><option>暂停</option><option>结业</option></select>
    <button onclick="loadStu()">查询</button>
  </div>
  <div class="box"><table id="tStu"></table></div>
</div>

<div class="panel" id="p-ses">
  <div class="bar">
    <input id="s_kw" placeholder="学员编号 / 姓名" onkeydown="if(event.key==='Enter')loadSes()">
    <input id="s_coach" placeholder="教练" style="width:90px">
    <input id="s_lic" placeholder="车型" style="width:70px">
    <input id="s_from" type="date"><span class="dim">至</span><input id="s_to" type="date">
    <select id="s_passed"><option value="">全部结果</option><option value="1">合格</option><option value="0">不合格</option></select>
    <button onclick="loadSes()">查询</button>
    <button class="ghost" onclick="exportCsv()">导出 CSV</button>
  </div>
  <div class="box"><table id="tSes"></table></div>
</div>

<div class="panel" id="p-stat">
  <div class="bar">
    <span class="note">统计维度</span>
    <select id="st_by"><option value="coach">按教练</option><option value="license">按车型</option><option value="student">按学员</option><option value="day">按日期</option></select>
    <input id="st_from" type="date"><span class="dim">至</span><input id="st_to" type="date">
    <button onclick="loadStat()">统计</button>
  </div>
  <div class="box"><table id="tStat"></table></div>
  <h3>扣分项排行（规则触发次数）</h3>
  <div class="box"><table id="tViol"></table></div>
</div>

<div class="panel" id="p-rules">
  <div class="box" style="padding:16px">
    <h3>评分规则阈值（下发后板端重训即生效）</h3>
    <div class="form" id="ruleForm"></div>
    <div class="hint">对应规则：前保险杠定点偏差、右边距、后溜距离。修改后点「下发规则」写入 rules.json，板端 q.sh rules 可查看。</div>
  </div>
</div>
</div>
<script>
const $=id=>document.getElementById(id);
const esc=s=>String(s==null?'':s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const api=(p,o)=>fetch(p,o).then(r=>r.json());
const qs=o=>{const a=[];for(const k in o)if(o[k])a.push(encodeURIComponent(k)+'='+encodeURIComponent(o[k]));return a.length?'?'+a.join('&'):''};
document.querySelectorAll('.tab').forEach(t=>t.onclick=()=>{
  document.querySelectorAll('.tab').forEach(x=>x.classList.remove('on'));t.classList.add('on');
  document.querySelectorAll('.panel').forEach(p=>p.classList.remove('on'));$('p-'+t.dataset.t).classList.add('on');
});

/* ---------- 概览 ---------- */
async function loadHead(){
  const [st,stu]=await Promise.all([api('/api/stats?by=coach'),api('/api/students')]);
  const o=st.overall||{};
  $('sStu').textContent=stu.length;$('sSes').textContent=o.sessions||0;
  $('sRate').textContent=(o.sessions?(o.pass_rate||0).toFixed(1)+'%':'-');
  $('sScore').textContent=o.sessions?(o.avg_score||0).toFixed(1):'-';
}

/* ---------- 学员档案 ---------- */
let editId=null;
function resetForm(){editId=null;['f_id','f_name','f_phone','f_coach','f_remark','f_gender','f_lic','f_stage','f_status'].forEach(i=>$(i).value='');$('btnSave').textContent='新增学员档案';}
function editStu(id){
  const s=STU.find(x=>x.id===id);if(!s)return;editId=id;
  $('f_id').value=s.id;$('f_id').disabled=true;$('f_name').value=s.name||'';$('f_gender').value=s.gender||'';
  $('f_phone').value=s.phone||'';$('f_lic').value=s.license_type||'';$('f_coach').value=s.coach||'';
  $('f_enroll').value=s.enroll_date||'';$('f_stage').value=s.subject_stage||'';$('f_status').value=s.status||'';
  $('f_remark').value=s.remark||'';$('btnSave').textContent='保存修改';window.scrollTo({top:0,behavior:'smooth'});
}
async function saveStu(){
  const id=$('f_id').value.trim();if(!id)return alert('请填写学员编号');
  const b={id,name:$('f_name').value.trim(),gender:$('f_gender').value,phone:$('f_phone').value.trim(),
    license_type:$('f_lic').value,coach:$('f_coach').value.trim(),enroll_date:$('f_enroll').value,
    subject_stage:$('f_stage').value,status:$('f_status').value,remark:$('f_remark').value.trim()};
  if(editId){delete b.id;await api('/api/students/'+encodeURIComponent(editId),{method:'PUT',headers:{'Content-Type':'application/json'},body:JSON.stringify(b)});}
  else{await api('/api/students',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(b)});}
  resetForm();loadStu();loadHead();
}
async function delStu(id){if(!confirm('删除学员档案 '+id+' ？（历史成绩保留）'))return;await api('/api/students/'+encodeURIComponent(id),{method:'DELETE'});loadStu();loadHead();}
let STU=[];
async function loadStu(){
  STU=await api('/api/students'+qs({kw:$('q_kw').value.trim(),coach:$('q_coach').value.trim(),license:$('q_lic').value.trim(),status:$('q_status').value}));
  $('tStu').innerHTML='<tr><th>学员编号</th><th>姓名</th><th>性别</th><th>手机</th><th>车型</th><th>教练</th><th>报名日期</th><th>当前科目</th><th>状态</th><th>训练</th><th>合格率</th><th>备注</th><th>操作</th></tr>'+
   (STU.length?STU.map(s=>`<tr><td>${esc(s.id)}</td><td>${esc(s.name)}</td><td>${esc(s.gender)}</td><td>${esc(s.phone)}</td><td>${esc(s.license_type)}</td><td>${esc(s.coach)}</td><td>${esc(s.enroll_date)}</td><td>${esc(s.subject_stage)}</td><td>${s.status==='在训'?'<span class="ok">在训</span>':esc(s.status)}</td><td>${s.total_sessions||0}</td><td>${s.total_sessions?(100*(s.pass_rate||0)).toFixed(0)+'%':'--'}</td><td class="dim">${esc(s.remark)}</td><td><button class="mini ghost" onclick="editStu('${esc(s.id)}')">编辑</button> <button class="mini danger" onclick="delStu('${esc(s.id)}')">删除</button></td></tr>`).join(''):'<tr><td class="dim">暂无学员档案，请在上方表单新增</td></tr>');
}

/* ---------- 训练成绩 ---------- */
function sesFilter(){return {kw:$('s_kw').value.trim(),coach:$('s_coach').value.trim(),license:$('s_lic').value.trim(),from:$('s_from').value,to:$('s_to').value,passed:$('s_passed').value}}
function exportCsv(){location.href='/api/export'+qs(sesFilter());}
async function loadSes(){
  const s=await api('/api/sessions'+qs(Object.assign({limit:50},sesFilter())));
  $('tSes').innerHTML='<tr><th>#</th><th>结束时间</th><th>学员编号</th><th>姓名</th><th>教练</th><th>车型</th><th>场景</th><th>分数</th><th>扣分</th><th>结果</th><th>用时(s)</th></tr>'+
   (s.length?s.map(x=>`<tr><td>${x.id}</td><td>${esc(x.end_time)}</td><td>${esc(x.student_id)}</td><td>${esc(x.student_name)}</td><td>${esc(x.coach)}</td><td>${esc(x.license_type)}</td><td>${x.scenario==2?'<span class="warn">B_VIOL</span>':'<span class="ok">A_PASS</span>'}</td><td>${x.total_score}</td><td>${x.total_deduction}</td><td>${x.passed?'<span class="ok">合格</span>':'<span class="bad">不合格</span>'}</td><td>${x.duration_s}</td></tr>`).join(''):'<tr><td class="dim">暂无成绩记录</td></tr>');
}

/* ---------- 统计分析 ---------- */
async function loadStat(){
  const st=await api('/api/stats'+qs({by:$('st_by').value,from:$('st_from').value,to:$('st_to').value}));
  const rows=st.groups||[];
  const col={coach:'教练',license:'车型',student:'学员编号',day:'日期'}[st.by]||'分组';
  const tr=(name,n,p,rate,sc,dd,f)=>`<tr><td>${esc(name)}</td><td>${n}</td><td>${p}</td><td>${rate}</td><td>${sc}</td><td>${dd}</td><td>${f}</td></tr>`;
  $('tStat').innerHTML='<tr><th>'+col+'</th><th>训练人次</th><th>合格人次</th><th>合格率</th><th>平均分</th><th>平均扣分</th><th>不合格项</th></tr>'+
   rows.map(r=>tr(r.group,r.sessions,r.passed,r.pass_rate+'%',r.avg_score,r.avg_deduction,r.fatal)).join('')+
   (rows.length?tr('合计',st.overall.sessions,st.overall.passed,st.overall.pass_rate+'%',st.overall.avg_score,st.overall.avg_deduction,st.overall.fatal):'<tr><td class="dim">暂无数据</td></tr>');
  const vi=await api('/api/violations'+qs({from:$('st_from').value,to:$('st_to').value,limit:10}));
  $('tViol').innerHTML='<tr><th>排名</th><th>规则</th><th>描述</th><th>触发次数</th><th>其中不合格</th><th>扣分合计</th></tr>'+
   (vi.length?vi.map((v,i)=>`<tr><td>${i+1}</td><td>R${String(v.rule_id).padStart(2,'0')}</td><td>${esc(v.description)}</td><td>${v.count}</td><td>${v.fatal}</td><td>${v.points}</td></tr>`).join(''):'<tr><td class="dim">暂无扣分事件</td></tr>');
}

/* ---------- 规则 ---------- */
const R_FIELDS=[['front_tolerance_cm','前保险杠定点偏差上限(cm)'],['right_warn_cm','右边距警告线(cm)'],['right_fail_cm','右边距不合格线(cm)'],['rollback_warn_cm','后溜警告线(cm)'],['rollback_fail_cm','后溜不合格线(cm)']];
async function loadRules(){
  const r=await api('/api/rules');
  $('ruleForm').innerHTML=R_FIELDS.map(([k,t])=>`<div><div class="note">${t}</div><input id="r_${k}" type="number" step="0.5" value="${r[k]}"></div>`).join('')+
   '<div style="display:flex;align-items:end"><button onclick="saveRules()">下发规则</button></div>';
}
async function saveRules(){
  const b={};R_FIELDS.forEach(([k])=>b[k]=parseFloat($('r_'+k).value));
  const r=await api('/api/rules',{method:'PUT',headers:{'Content-Type':'application/json'},body:JSON.stringify(b)});
  alert('已下发规则：\n'+JSON.stringify(r.rules||r,null,2));
}

loadHead();loadStu();loadSes();loadStat();loadRules();
</script></html>"""


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", type=int, default=8080)
    ap.add_argument("--host", default="0.0.0.0")
    a = ap.parse_args()
    db().close()
    print("[lan] DB=%s RULES=%s  http://%s:%d/" % (DB, RULES, a.host, a.port))
    ThreadingHTTPServer((a.host, a.port), Handler).serve_forever()
