#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
lan_server.py — 局域网成绩/学员 CRUD + 规则参数下发（HTTP，仅标准库）

职责分离（答辩口径）：
  * 局域网服务/小程序端：学员增删改查、成绩明细与报表、规则参数下发
  * i.MX6ULL 板端      ：训练结束只做一次 POST /api/sessions 上报 + 本地只读查询
                          （score_query list / summary / rules），不做管理，避免双写

启动：
  python3 net/lan_server.py --port 8080
  TRAINING_DB=./lan_data/training.db RULES_JSON=./lan_data/rules.json python3 net/lan_server.py

接口：
  GET    /api/sessions          成绩列表（?student=xxx&limit=20）
  GET    /api/sessions/<id>     单条成绩 + 扣分明细
  POST   /api/sessions          板端上报一条成绩（只上报）
  DELETE /api/sessions/<id>     删除成绩（管理端）
  POST   /api/sync              板端断网补传（批量）
  GET    /api/summary           合格率统计
  GET    /api/students          学员列表
  POST   /api/students          新增学员
  PUT    /api/students/<id>     修改学员
  DELETE /api/students/<id>     删除学员
  GET    /api/rules             查看规则参数
  PUT    /api/rules             下发规则参数（写 rules.json，板端拉取后重跑分数变化）
  GET    /                      简易管理页
"""
import os
import json
import sqlite3
import argparse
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


def db():
    os.makedirs(os.path.dirname(DB) or ".", exist_ok=True)
    c = sqlite3.connect(DB)
    c.row_factory = sqlite3.Row
    c.executescript("""
    CREATE TABLE IF NOT EXISTS students(
        id TEXT PRIMARY KEY, name TEXT, student_no TEXT, created_at TEXT);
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
    c.commit()
    return c


def rows(c, sql, args=()):
    return [dict(r) for r in c.execute(sql, args).fetchall()]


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
                self.end_headers()
                self.wfile.write(INDEX_HTML.encode("utf-8"))
                return
            if p == "/api/sessions":
                limit = int(q.get("limit", [20])[0])
                sid = q.get("student", [None])[0]
                sql = "SELECT * FROM sessions"
                args = []
                if sid:
                    sql += " WHERE student_id=?"
                    args.append(sid)
                sql += " ORDER BY id DESC LIMIT ?"
                args.append(limit)
                return send(self, 200, rows(c, sql, args))
            if p.startswith("/api/sessions/"):
                sid = int(p.rsplit("/", 1)[1])
                s = rows(c, "SELECT * FROM sessions WHERE id=?", (sid,))
                if not s:
                    return send(self, 404, {"error": "not found"})
                s[0]["events"] = rows(c, "SELECT * FROM events WHERE session_id=? ORDER BY ts_ms", (sid,))
                return send(self, 200, s[0])
            if p == "/api/summary":
                sid = q.get("student", [None])[0]
                sql = "SELECT * FROM summary"
                args = []
                if sid:
                    sql += " WHERE student_id=?"
                    args.append(sid)
                return send(self, 200, rows(c, sql, args))
            if p == "/api/students":
                return send(self, 200, rows(c, "SELECT * FROM students ORDER BY id"))
            if p == "/api/rules":
                try:
                    with open(RULES, encoding="utf-8") as f:
                        cur = json.load(f)
                except Exception:
                    cur = dict(DEFAULT_RULES)
                return send(self, 200, cur)
            return send(self, 404, {"error": "unknown path"})
        finally:
            c.close()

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
                         it.get("end_time", ""), it.get("duration_s", 0), it.get("scenario", 0),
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
                               it.get("final_front_deviation", 0), it.get("end_time", "")))
                c.commit()
                print("[lan] 上报/补传 %d 条, ids=%s" % (len(ids), ids))
                return send(self, 201, {"ok": True, "ids": ids})
            if p == "/api/students":
                c.execute("INSERT OR REPLACE INTO students(id,name,student_no,created_at) VALUES(?,?,?,datetime('now'))",
                          (b.get("id", ""), b.get("name", ""), b.get("student_no", b.get("id", ""))))
                c.commit()
                return send(self, 201, {"ok": True})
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
                cur = dict(DEFAULT_RULES)
                try:
                    with open(RULES, encoding="utf-8") as f:
                        cur.update(json.load(f))
                except Exception:
                    pass
                cur.update({k: v for k, v in b.items() if k in DEFAULT_RULES})
                os.makedirs(os.path.dirname(RULES) or ".", exist_ok=True)
                with open(RULES, "w", encoding="utf-8") as f:
                    json.dump(cur, f, ensure_ascii=False, indent=2)
                print("[lan] 规则已下发 -> %s : %s" % (RULES, cur))
                return send(self, 200, {"ok": True, "rules": cur})
            if p.startswith("/api/students/"):
                sid = p.rsplit("/", 1)[1]
                c.execute("UPDATE students SET name=?,student_no=? WHERE id=?",
                          (b.get("name", ""), b.get("student_no", sid), sid))
                c.commit()
                return send(self, 200, {"ok": True})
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
                c.commit()
                return send(self, 200, {"ok": True})
            return send(self, 404, {"error": "unknown path"})
        finally:
            c.close()


INDEX_HTML = """<!doctype html><html lang="zh-CN"><meta charset="utf-8">
<title>坡道训练成绩管理（局域网验证环境）</title>
<style>body{font:14px/1.6 system-ui;margin:24px;max-width:960px;color:#222}
h1{font-size:20px}table{border-collapse:collapse;width:100%;margin:12px 0}
th,td{border:1px solid #ddd;padding:6px 10px;text-align:left}th{background:#f5f5f5}
code{background:#f5f5f5;padding:2px 5px}button{padding:5px 12px;cursor:pointer}
.pass{color:#c00}.fail{color:#080}</style>
<h1>坡道定点停车与起步 · 成绩管理</h1>
<p>局域网等效验证环境：管理端负责增删改查与规则下发，板端只上报一次并保留只读查询。</p>
<div><button onclick="load()">刷新成绩</button>
<button onclick="loadRules()">查看规则</button></div>
<div id="out">加载中...</div>
<script>
const api=p=>fetch(p).then(r=>r.json());
async function load(){
  const s=await api('/api/sessions?limit=30');
  document.getElementById('out').innerHTML='<table><tr><th>ID</th><th>学员</th><th>场景</th><th>分数</th><th>扣分次数</th><th>合格</th><th>时间</th></tr>'+
   s.map(x=>`<tr><td><a href="/api/sessions/${x.id}">${x.id}</a></td><td>${x.student_id}</td><td>${x.scenario==1?'A 合格':'B 违规'}</td><td class="${x.passed?'fail':'pass'}">${x.total_score}</td><td>${x.deduction_count}</td><td>${x.passed?'合格':'不合格'}</td><td>${x.end_time}</td></tr>`).join('')+'</table>';
}
async function loadRules(){const r=await api('/api/rules');alert('当前规则:\\n'+JSON.stringify(r,null,2));}
load();
</script></html>"""


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", type=int, default=8080)
    ap.add_argument("--host", default="0.0.0.0")
    a = ap.parse_args()
    db().close()
    print("[lan] DB=%s RULES=%s  http://%s:%d/" % (DB, RULES, a.host, a.port))
    ThreadingHTTPServer((a.host, a.port), Handler).serve_forever()
