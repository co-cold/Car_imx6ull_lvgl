#!/bin/sh
# isotp_test.sh — ISO 15765-4 协议探测 + ISO-TP 多帧/流控 自检
#
# 用法： ./isotp_test.sh [iface]      默认 can0
# 前提： can-utils（cansend/candump）、STM32 已上电并跑新固件
#
# 验证点：
#   1) 01 0C 得到 0x41 0x0C 单帧响应（协议探测依据）
#   2) 09 02 (VIN, 20字节) 触发 FF(0x10) + FC(0x30) + CF(0x21/0x22)
#   3) 打印 N_PCI 统计，可直接进论文第 8 章
IFACE=${1:-can0}
SECS=4

die() { echo "[ERR] $*" >&2; exit 1; }
command -v cansend >/dev/null 2>&1 || die "未找到 cansend（apt install can-utils）"
command -v candump >/dev/null 2>&1 || die "未找到 candump（apt install can-utils）"

echo "==> 1) 标准单帧请求 01 0C（协议探测帧）"
cansend "$IFACE" 7DF#02010C0000000000 || die "发送失败，先 ./can_test.sh up"

echo "==> 2) Mode 09 PID 02 VIN 请求（触发 ISO-TP 多帧）"
cansend "$IFACE" 7DF#0209020000000000 || die "发送失败"

echo "==> 3) 监听 ${SECS}s，统计 0x7E8 上的 N_PCI 类型"
timeout "$SECS" candump "$IFACE" 2>/dev/null | awk '
  /7E8/ {
    d = $0
    sub(/.*\[8\][ \t]*/, "", d)
    gsub(/[ \t]/, "", d)
    if (d == "") next
    pci = substr(d,1,1)
    if (pci=="0") sf++
    else if (pci=="1") ff++
    else if (pci=="2") cf++
    else if (pci=="3") fc++
    if (index(d,"410C") > 0) pid0c++
    if (index(d,"4902") > 0) vin++
    print "    " $0
  }
  END {
    printf "\n--- N_PCI 统计: SF(0x)=%d FF(1x)=%d CF(2x)=%d FC(3x)=%d | 41 0C=%d 49 02(含VIN首帧)=%d ---\n",
           sf,ff,cf,fc,pid0c,vin
    if (ff>0 && fc>0 && cf>0)
      print "PASS: ISO-TP 首帧 -> 流控 -> 连续帧 链路完整"
    else if (sf>0 && pid0c>0)
      print "PARTIAL: 单帧响应正常，但未捕获多帧（检查 STM32 是否收到 FC / 板端是否在跑）"
    else
      print "FAIL: 未收到 ECU 响应，检查 can0 波特率/接线/固件"
  }'

echo "==> 4) 0x360/0x361/0x362 车身与场景帧"
timeout 1 candump "$IFACE" 2>/dev/null | grep -E " 360 | 361 | 362 " | head -12
