#!/bin/sh
# supervisor.sh — lvgl_demo 的常驻父进程
#
# 用途：解决"lvg_demo 直接 & 后台导致父进程变 init(1)"引起的僵尸。
# 本脚本作为 lvgl_demo 的父进程，始终存活并 `wait` 它：
#   - lvgl_demo 优雅退出（SIGTERM 走 svc_shutdown_all 回收全部子服务）后，
#     本脚本随即 wait 回收 lvgl_demo 自身 → 不产生僵尸。
#   - stop.sh 只需 kill 掉本 supervisor（或 lvgl_demo），回收链自动完成。

DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$DIR"

export LD_LIBRARY_PATH="$DIR:$LD_LIBRARY_PATH"

echo "[supervisor] launching lvgl_demo..."
./lvgl_demo > /tmp/lvgl_demo.log 2>&1 &
child=$!
echo $child > /tmp/lvgl_demo.pid
echo "[supervisor] lvgl_demo pid=$child, waiting..."

# 保持存活并等待子进程；wait 会清理已退出的 lvgl_demo（回收僵尸）
wait $child
rc=$?
echo "[supervisor] lvgl_demo exited rc=$rc, reaping done"
rm -f /tmp/lvgl_demo.pid
exit $rc