#!/bin/sh
# start.sh — 启动所有服务（后台运行）

DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$DIR"

export LD_LIBRARY_PATH="$DIR:$LD_LIBRARY_PATH"

# 先清理残留
./stop.sh 2>/dev/null
sleep 1

echo "========== 启动 D-Bus 守护进程 =========="
dbus-daemon --session --address=unix:path=/tmp/lvgl-dbus-session &
echo $! > /tmp/lvgl_dbus.pid
sleep 1

echo "========== 启动 LVGL 主程序 =========="
# 用 supervisor 包住 lvgl_demo：supervisor 作为父进程常驻并 wait 回收 lvgl_demo，
# 避免 lvgl_demo 因父进程消失变孤儿(ppid=1)而无法回收 → 不产生僵尸
./supervisor.sh > /tmp/supervisor.log 2>&1 &
echo $! > /tmp/lvgl_demo.pid
echo "已启动，Supervisor PID=$(cat /tmp/lvgl_demo.pid)"

echo ""
echo "使用 ./stop.sh 关闭所有进程"