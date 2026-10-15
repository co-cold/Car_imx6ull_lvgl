#!/bin/sh
# can_test.sh — CAN0 链路自测脚本（OBD2 驱动接入前先排查物理链路）
#
# 用法：
#   ./can_test.sh          进入交互菜单
#   ./can_test.sh up       仅拉起 can0 并打印状态
#   ./can_test.sh pid      发标准 PID 请求，等模拟器应答
#   ./can_test.sh listen   连续监听，分别提示收到哪种帧
#   ./can_test.sh all      一键跑完整自检(自动 up + 收发自检)
#
# 前提：can-utils（candump/cansend）已安装，波特率按模拟器改 BITRATE。

BITRATE=500000
IFACE=can0
BREAK_TIMEOUT=3          # 每步监听时长（秒）

die() { echo "[ERR] $*" >&2; exit 1; }

ensure_tools() {
    command -v candump >/dev/null 2>&1 || die "未找到 candump（apt install can-utils）"
    command -v cansend >/dev/null 2>&1 || die "未找到 cansend（apt install can-utils）"
}

can_up() {
    echo "==> 配置 $IFACE (bitrate=$BITRATE)"
    sudo ip link set "$IFACE" down 2>/dev/null
    sudo ip link set "$IFACE" type can bitrate "$BITRATE"
    sudo ip link set "$IFACE" up || die "can0 拉起失败"
    sleep 0.2
}

can_status() {
    echo "==> 接口状态"
    ip -details link show "$IFACE" || die "can0 不存在（是否加载了 can/mcp251x 内核模块？）"
    echo ""
}

# 监听一段时间，统计分别收到哪几类帧
wait_for_frames() {
    local secs="$1"; local hint="$2"
    echo "==> $hint（监听 $secs 秒，Ctrl-C 提前结束）"
    timeout "$secs" candump -t d "$IFACE" 2>/dev/null | awk '
        { id = toupper($0) }
        /7DF/ {req++; if(req<=3) print "    [请求] " $0}
        /7E8/ {rsp++; if(rsp<=3) print "    [应答] " $0; else rsp_note=1}
        /360/ {b360++; if(b360<=3) print "    [车身360] " $0}
        /361/ {b361++; if(b361<=3) print "    [车身361] " $0}
        /7EF/ {b7ef++}
        END {
            if(rsp_note) print "    [应答] ...(更多 7E8 帧省略)"
            printf "\n--- 统计: 7DF请求=%d 7E8应答=%d 7EF=%d 360帧=%d 361帧=%d ---\n",
                   req, rsp, b7ef, b360, b361
        }'
}

test_pid() {
    echo "==> 发标准 PID 请求（等模拟器回 7E8）"
    for pid in 0C 0D 05 11; do
        echo "    -> 7DF#0201${pid}0000000000"
        cansend "$IFACE" "7DF#0201${pid}0000000000" || die "发送失败（can0 未 up？先跑 ./can_test.sh up）"
    done
    echo ""
    wait_for_frames "$BREAK_TIMEOUT" "观察是否有 7E8 应答"
}

test_listen() {
    wait_for_frames "$BREAK_TIMEOUT" "持续监听（应看到周期广播 360/361）"
}

test_all() {
    ensure_tools
    can_up
    can_status
    echo ""
    echo "========= 第 1 步：物理收发自检 =========="
    echo "==> 用 cansend 自己发，同一接口监听，确认能收能发"
    cansend "$IFACE" 7DF#02010C0000000000
    wait_for_frames 2 "自发自收（能收到自己刚发的请求即链路 OK）"
    echo ""
    echo "========= 第 2 步：标准 PID 应答 =========="
    test_pid
    echo ""
    echo "========= 第 3 步：周期广播帧 =========="
    test_listen
    echo ""
    echo "===== 自检完成 ====="
    echo "判断标准："
    echo "  1. 第1步能收到自己发的 7DF -> 链路物理通"
    echo "  2. 第2步有 7E8 -> 模拟器在应答标准 PID（转速/车速来源）"
    echo "  3. 第3步有 360/361 -> 模拟器在广播车身状态"
}

menu() {
    echo "CAN0 自测工具 (bitrate=$BITRATE)"
    echo "  1) up     拉起并查看状态"
    echo "  2) pid    发标准 PID 请求等应答(7E8)"
    echo "  3) listen 监听 360/361 周期帧"
    echo "  4) all    一键完整自检"
    echo "  q) 退出"
    printf "选择: "; read -r c
    case "$c" in
        1) can_up; can_status;;
        2) ensure_tools; can_up; test_pid;;
        3) ensure_tools; can_up; test_listen;;
        4) test_all;;
        q|Q) exit 0;;
        *) echo "无效输入"; menu;;
    esac
}

case "$1" in
    up)     can_up; can_status;;
    pid)    ensure_tools; can_up; test_pid;;
    listen) ensure_tools; can_up; test_listen;;
    all)    test_all;;
    ""|menu) menu;;
    *) echo "用法: $0 [up|pid|listen|all]"; exit 1;;
esac