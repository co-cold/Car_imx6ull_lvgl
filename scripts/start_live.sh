#!/bin/sh
# start_live.sh — 真机联调专用启动（代替 ./start.sh）
#
# 数据目录默认落在板端本地 ~/CarLvgl_data（不依赖 NFS 网线）；
# NFS 在线时可用 CARLVGL_DATA=/mnt/CarLvgl_data ./start_live.sh 指回共享目录。
# 用法： cd ~/CarLvgl && ./start_live.sh

DIR="$(cd "$(dirname "$0")" && pwd)"
if [ -n "$CARLVGL_DATA" ]; then
    SHARE="$CARLVGL_DATA"
elif grep -q "192.168.7.1:" /proc/mounts && [ -d /mnt/CarLvgl_data ]; then
    SHARE=/mnt/CarLvgl_data
else
    SHARE="$HOME/CarLvgl_data"
fi
mkdir -p "$SHARE"

[ -w "$SHARE" ] || { echo "[ERR] 数据目录不可写 $SHARE"; exit 1; }

export TRAINING_DB="$SHARE/training.db"
export RULES_JSON="$SHARE/rules.json"
export CSV_DIR="$SHARE"

echo "[live] TRAINING_DB=$TRAINING_DB"
echo "[live] RULES_JSON=$RULES_JSON"
echo "[live] CSV_DIR=$CSV_DIR"

cd "$DIR" || exit 1
./stop.sh 2>/dev/null
sleep 1
exec ./start.sh
