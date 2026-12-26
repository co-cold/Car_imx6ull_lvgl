#!/bin/sh
# offline_e2e.sh — 无 STM32 / 无 vcan / 无烧录的端到端闭环自测
#
# 链路：激励脚本 → 板端原生评分引擎 → SQLite 落库 → 局域网 CRUD 查询
#       → 规则下发 → 重跑同一场景 → 分数变化 → 板端只读查询确认
#
# 用法：./tests/offline_e2e.sh
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"

export TRAINING_DB=/tmp/obd2_test/e2e.db
export RULES_JSON=/tmp/obd2_test/e2e_rules.json
export CSV_DIR=/tmp/obd2_test/data
mkdir -p "$CSV_DIR"
PORT=18081
BIN=/tmp/obd2_build/offline_replay
QUERY=/tmp/obd2_build/score_query

echo "===== 0. 准备 ====="
python3 tools/gen_replay_csv.py
gcc -std=gnu99 -DSTORAGE_USE_SQLITE3 -I. -Idev \
    tools/offline_replay.c dev/scoring_engine.c dev/storage_mgr.c \
    -o "$BIN" -lsqlite3 -lpthread -lm
gcc -std=gnu99 -DSTORAGE_USE_SQLITE3 -I. -Idev \
    tools/score_query.c dev/storage_mgr.c dev/scoring_engine.c \
    -o "$QUERY" -lsqlite3 -lpthread -lm
rm -f "$TRAINING_DB" "$RULES_JSON"

python3 net/lan_server.py --port "$PORT" > /tmp/obd2_test/lan.log 2>&1 &
SRV=$!
trap 'kill $SRV 2>/dev/null' EXIT INT TERM
python3 - <<'PY'
import socket, time
for _ in range(40):
    try:
        s = socket.create_connection(("127.0.0.1", 18081), 0.2); s.close(); break
    except OSError:
        time.sleep(0.1)
PY

api() {
    python3 - "$1" "$2" "$3" <<'PY'
import sys, json, urllib.request
m, p, body = sys.argv[1], sys.argv[2], sys.argv[3]
d = json.dumps(json.loads(body)).encode() if body else None
r = urllib.request.Request("http://127.0.0.1:18081" + p, data=d, method=m,
                           headers={"Content-Type": "application/json"} if d else {})
with urllib.request.urlopen(r, timeout=3) as f:
    print(json.dumps(json.loads(f.read()), ensure_ascii=False))
PY
}

echo "===== 1. 学员增 / 查 ====="
api POST /api/students '{"id":"231036065","name":"刘子杰"}'
api GET  /api/students ''

echo "===== 2. 场景 A（默认规则） ====="
"$BIN" A tests/replay_A.csv | grep -E "^==|总分|采样点|落库|扣分明细|    R"
echo "===== 3. 场景 B（默认规则） ====="
"$BIN" B tests/replay_B.csv | grep -E "^==|总分|采样点|落库|扣分明细|    R"

echo "===== 4. 局域网查询成绩 / 明细 / 合格率 ====="
api GET /api/sessions ''
api GET /api/sessions/2 ''
api GET /api/summary ''

echo "===== 5. 板端只读查询（与局域网同一份库） ====="
"$QUERY" list
"$QUERY" rules

echo "===== 6. 规则下发：front_tolerance_cm 50 → 5（A 由合格变不合格） ====="
api PUT /api/rules '{"front_tolerance_cm":5.0}'
api GET  /api/rules ''

echo "===== 7. 重跑场景 A，验证『改规则 → 分数变』 ====="
"$BIN" A tests/replay_A.csv | grep -E "^==|总分|采样点|落库|扣分明细|    R"

echo "===== 8. 板端读到新规则与三条成绩 ====="
"$QUERY" rules
"$QUERY" list
