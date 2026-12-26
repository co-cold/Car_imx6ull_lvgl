#!/bin/sh
# check_env.sh — 开发板真机联调环境体检（串口终端里跑）
# 用法： sh /mnt/CarLvgl_new/check_env.sh
# 只读，不改任何东西；最后给出结论与下一步建议。

DIR="$(cd "$(dirname "$0")" && pwd)"
NFS_ROOT=/mnt

echo "=========================================================="
echo " 真机联调环境体检   $(date)"
echo "=========================================================="

echo ""
echo "--- 1) 系统 / glibc -------------------------------------------"
uname -a
ldd --version 2>/dev/null | head -1

echo ""
echo "--- 2) NFS 挂载 ----------------------------------------------"
mount | grep nfs || echo "[FAIL] 没看到 nfs 挂载，先 sudo mount -t nfs 192.168.7.1:/home/coco/imx6ull /mnt"
ls -ld "$NFS_ROOT/CarLvgl_new" "$NFS_ROOT/CarLvgl_data" 2>/dev/null || echo "[WARN] 部署包或共享数据目录不存在"

echo ""
echo "--- 3) can0 / can-utils ---------------------------------------"
ip -br link 2>/dev/null | grep -i can || echo "[FAIL] 没有 can 接口（检查设备树/内核模块）"
ip -details link show can0 2>/dev/null | grep -E "state|bitrate|clock" | head -4
printf "candump: "; command -v candump || echo "[FAIL] 未安装 can-utils（sudo apt install can-utils）"
printf "cansend: "; command -v cansend || echo "[FAIL] 未安装 can-utils"

echo ""
echo "--- 4) 动态库（新 lvgl_demo 需要 libsqlite3.so.0） -------------"
SQLITE=$(find /lib /usr/lib -name "libsqlite3.so*" 2>/dev/null | head -5)
if [ -n "$SQLITE" ]; then
    echo "$SQLITE"
    for f in $SQLITE; do
        [ -L "$f" ] && continue
        readelf --version-info "$f" 2>/dev/null | grep -o "GLIBC_[0-9.]*" | sort -u | tr '\n' ' '
        echo "   <- $f 需要的 GLIBC 版本"
    done
else
    echo "[FAIL] 系统没有 libsqlite3.so.0，新 lvgl_demo / score_query 起不来"
fi
printf "libdbus-1.so.3: "; find /lib /usr/lib -name "libdbus-1.so.3" 2>/dev/null | head -2 || echo 缺失

echo ""
echo "--- 5) 新二进制能否加载 ---------------------------------------"
export LD_LIBRARY_PATH="$DIR:$LD_LIBRARY_PATH"
SHARE="${CARLVGL_DATA:-$HOME/CarLvgl_data}"
mkdir -p "$SHARE"
export TRAINING_DB="$SHARE/training.db"
export RULES_JSON="$SHARE/rules.json"
export CSV_DIR="$SHARE"
echo "数据目录: $SHARE"
if [ -x "$DIR/score_query" ]; then
    if "$DIR/score_query" rules >/tmp/ce_score.out 2>/tmp/ce_score.err; then
        echo "[OK] score_query 可运行，规则："
        cat /tmp/ce_score.out
    else
        echo "[FAIL] score_query 运行失败："
        cat /tmp/ce_score.err
    fi
else
    echo "[FAIL] 找不到 $DIR/score_query"
fi

echo ""
echo "--- 6) 旧部署目录 ---------------------------------------------"
if [ -d ~/CarLvgl ]; then
    ls -l ~/CarLvgl | head -20
    printf "旧 lvgl_demo 时间: "; ls -l --time-style=long-iso ~/CarLvgl/lvgl_demo 2>/dev/null | awk '{print $6, $7, $8}'
else
    echo "[WARN] ~/CarLvgl 不存在"
fi

echo ""
echo "--- 7) 局域网服务连通性 ---------------------------------------"
if command -v curl >/dev/null 2>&1; then
    curl -s --max-time 3 http://192.168.7.1:18080/api/summary || echo "[FAIL] 连不上 192.168.7.1:18080（虚拟机侧 lan_server 未启动？）"
    echo ""
else
    echo "[WARN] 无 curl，跳过（可在虚拟机上验证）"
fi

echo ""
echo "=========================================================="
echo " 结论：以上 [OK]/[FAIL] 决定下一步；把本输出贴回来即可定位"
echo "=========================================================="
