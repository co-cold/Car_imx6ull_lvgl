#!/bin/sh
# q.sh — 板端只读成绩查询（默认指向板端本地数据目录，避免落到 /root/db）
# NFS 在线时： CARLVGL_DATA=/mnt/CarLvgl_data ./q.sh rules
DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$DIR"
if [ -n "$CARLVGL_DATA" ]; then
    SHARE="$CARLVGL_DATA"
elif grep -q "192.168.7.1:" /proc/mounts && [ -d /mnt/CarLvgl_data ]; then
    SHARE=/mnt/CarLvgl_data
else
    SHARE="$HOME/CarLvgl_data"
fi
mkdir -p "$SHARE"
export LD_LIBRARY_PATH=".:$LD_LIBRARY_PATH"
export TRAINING_DB="$SHARE/training.db"
export RULES_JSON="$SHARE/rules.json"
export CSV_DIR="$SHARE"
exec ./score_query "$@"
