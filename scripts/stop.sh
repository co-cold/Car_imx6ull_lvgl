#!/bin/sh
# stop.sh — 关闭所有进程
#
# 关闭契约：
#   唯一优雅入口是 SIGTERM lvgl_demo。lvgl_demo 收到后置 g_running=0，
#   主循环退出 → svc_shutdown_all() 对全部子服务逐个 SIGTERM + waitpid 回收。
#   因此这里【绝不对子服务抢先 SIGKILL】，否则会打断 lvgl_demo 的回收流程，
#   子进程变孤儿 → ppid=1 → busybox init 不回收 → 僵尸堆积。
#
# 流程：
#   1) SIGTERM lvgl_demo，等待它优雅退出（最多 3 秒）
#   2) lvgl_demo 退出后，若仍有残留服务（孤儿），才 SIGKILL 兜底
#   3) 清理我们创建的 D-Bus 会话

echo "========== 关闭中 =========="

SERVICES="lvgl_demo obd2_service camera_service media_service audio_service uwb_service mpu6050_service gdbserver"

# 1. 唯一优雅入口：SIGTERM 主程序，由它走 svc_shutdown_all 回收全部子服务
killall -TERM lvgl_demo 2>/dev/null

# 给足优雅关闭时间：子服务逐个 SIGTERM+waitpid。快速轮询短 sleep，
# 一旦 lvgl_demo 退出立即 break（最多 3 秒兜底）。
for i in 1 2 3 4 5 6; do
    if ! pidof lvgl_demo >/dev/null 2>&1; then
        break
    fi
    sleep 0.5
done

# 2. 仍存活 → 主程序卡死/未响应，最后才 SIGKILL 它（其回收逻辑已全力执行）
if pidof lvgl_demo >/dev/null 2>&1; then
    echo "[stop] lvgl_demo 未在 3s 内优雅退出，强制结束"
    kill -9 $(pidof lvgl_demo) 2>/dev/null
fi

# 3. lvgl_demo 已退出。此时无论如何都不能再回收孤儿（父进程已死，ppid=1）。
#    对这些残留服务 SIGKILL 已是唯一手段，不会与 lvgl_demo 回收流程冲突。
for proc in $SERVICES; do
    pidof "$proc" >/dev/null 2>&1 && kill -9 $(pidof "$proc") 2>/dev/null
done

sleep 0.2
echo "残留在运行 TIME=0:00 的僵尸若无 sel，可手动清理："
echo "    ps -A -o stat,ppid,pid,cmd | grep -i 'defunct'"

# 不要杀系统 dbus-daemon，只清理我们创建的 D-Bus 会话
if [ -f /tmp/lvgl_dbus.pid ]; then
    kill -9 $(cat /tmp/lvgl_dbus.pid) 2>/dev/null
fi

rm -f /tmp/lvgl_demo.pid /tmp/lvgl_dbus.pid /tmp/lvgl-dbus-session
echo "已全部关闭"