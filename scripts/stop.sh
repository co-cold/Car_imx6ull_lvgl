#!/bin/sh
# stop.sh — 立即全部关闭（零等待，直接 kill -9 强杀）
#
# 说明：为追求"立马清场、不睡眠等待"，直接 kill -9 所有目标进程。
# 代价：优雅回收被跳过，进程死后可能遗留少量 defunct（僵尸），
#       busybox init 不回收 init(1) 认领的孤儿，僵尸只能靠 reboot 清。
#       如果介意僵尸，请换用带优雅退出的 stop 变体。

echo "========== 关闭中 =========="

# kill 顺序很关键：先杀子服务，lvgl_demo 最后杀。
# 这样强杀子服务时 lvgl_demo 仍存活，能走 SIGCHLD 回收逻辑 waitpid 掉它们，
# 子服务不留僵尸；最后才杀 lvgl_demo 自身。
# 注意：lvgl_demo 自己是 init(1) 认领的(父进程)，其僵尸只能靠 reboot 清。
CSI="obd2_service camera_service media_service audio_service uwb_service mpu6050_service gdb_server gdbserver supervisor.sh"
for proc in $CSI; do
    pids=$(pidof "$proc" 2>/dev/null)
    if [ -n "$pids" ]; then
        for pid in $pids; do
            kill -KILL "$pid" 2>/dev/null
        done
    fi
done

# lvgl_demo 最后杀
if pidof lvgl_demo >/dev/null 2>&1; then
    kill -KILL $(pidof lvgl_demo) 2>/dev/null
fi

# 清理自建 D-Bus 会话
if [ -f /tmp/lvgl_dbus.pid ]; then
    kill -KILL $(cat /tmp/lvgl_dbus.pid) 2>/dev/null
fi

rm -f /tmp/lvgl_demo.pid /tmp/lvgl_dbus.pid /tmp/lvgl-dbus-session
echo "已全部关闭"