#!/bin/sh
# q.sh - score_query helper. Data dir matches the app: CARLVGL_DATA > ~/CarLvgl_data > NFS share > /root/db
DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$DIR"
if [ -n "$CARLVGL_DATA" ]; then
    SHARE="$CARLVGL_DATA"
elif [ -d "$HOME/CarLvgl_data" ] && [ -w "$HOME/CarLvgl_data" ]; then
    SHARE="$HOME/CarLvgl_data"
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
