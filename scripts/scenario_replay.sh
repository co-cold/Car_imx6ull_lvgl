#!/bin/sh
# scenario_replay.sh — 七组场景激励文件（现场不手敲 cansend）
#
# 用法：
#   ./scenario_replay.sh A        # A 合格（对照组）
#   ./scenario_replay.sh B        # B 综合违规（R01/R02/R10/R11/R13/R15/R16）
#   ./scenario_replay.sh C        # C 仅未系带+车门开（R01/R02）
#   ./scenario_replay.sh D        # D 仅停车未挂空挡/未拉手刹（R10/R15）
#   ./scenario_replay.sh E        # E 仅熄火（R13）
#   ./scenario_replay.sh F        # F 仅起步错档+无转向灯（R11/R16）
#   ./scenario_replay.sh G        # G 组合：未系带+停车未拉手刹+错档起步（R01/R10/R16）
#   ./scenario_replay.sh A --ecu  # 无 STM32 硬件时连诊断应答一起模拟
#
# 与 STM32 app_obd2.c 的 g_scene_* 阶段表一一对应（protocol_check.py 校验），
# 0x362 场景帧格式见 dev/obd2_protocol.h。
IFACE=${IFACE:-can0}
SCENE=${1:-A}
ECU_SIM=0
[ "$2" = "--ecu" ] && ECU_SIM=1
STATE=/tmp/obd2_replay_state

command -v cansend >/dev/null 2>&1 || { echo "[ERR] 需要 cansend（apt install can-utils）"; exit 1; }

case "$SCENE" in
  A|a) SID=01; MASK=00; STEPS="
8:3,0,0:1,1,1:15:2200:35
8:3,0,0:1,1,1:0:1200:15
6:2,1,1:1,1,1:0:800:0
4:2,1,1:1,1,1:0:800:0
4:3,0,0:1,1,1:15:2000:35";;
  B|b) SID=02; MASK=EF; STEPS="
8:3,0,0:0,0,0:15:2200:35
8:3,0,0:0,0,0:0:1200:15
4:3,1,0:0,0,0:0:800:0
2:3,1,0:0,0,0:0:0:0
4:3,1,0:0,0,0:0:0:0
4:4,0,0:0,0,0:15:2000:35";;
  C|c) SID=03; MASK=03; STEPS="
8:3,0,0:0,0,1:15:2200:35
8:3,0,0:0,0,1:0:1200:15
6:2,1,1:0,0,1:0:800:0
4:2,1,1:0,0,1:0:800:0
4:3,0,0:0,0,1:15:2000:35";;
  D|d) SID=04; MASK=44; STEPS="
8:3,0,0:1,1,1:15:2200:35
8:3,0,0:1,1,1:0:1200:15
6:3,1,0:1,1,1:0:800:0
4:3,1,0:1,1,1:0:800:0
4:3,0,0:1,1,1:15:2000:35";;
  E|e) SID=05; MASK=20; STEPS="
8:3,0,0:1,1,1:15:2200:35
8:3,0,0:1,1,1:0:1200:15
4:2,1,1:1,1,1:0:800:0
2:2,1,1:1,1,1:0:0:0
4:2,1,1:1,1,1:0:0:0
4:3,0,0:1,1,1:15:2000:35";;
  F|f) SID=06; MASK=88; STEPS="
8:3,0,0:1,1,0:15:2200:35
8:3,0,0:1,1,0:0:1200:15
6:2,1,1:1,1,0:0:800:0
4:2,1,1:1,1,0:0:800:0
4:4,0,0:1,1,0:15:2000:35";;
  G|g) SID=07; MASK=85; STEPS="
8:3,0,0:0,1,1:15:2200:35
8:3,0,0:0,1,1:0:1200:15
6:2,1,0:0,1,1:0:800:0
4:2,1,0:0,1,1:0:800:0
4:4,0,0:0,1,1:15:2000:35";;
  *) echo "用法: $0 [A|B|C|D|E|F|G] [--ecu]"; exit 1;;
esac

COUNT=0
for s in $STEPS; do COUNT=$((COUNT+1)); done

hex2() { printf "%02X" "$1"; }
emit() { cansend "$IFACE" "$1#$2" 2>/dev/null; }

# 无 STM32 时的链路级 ECU 应答模拟（动态值从状态文件读）
if [ "$ECU_SIM" = 1 ]; then
  command -v candump >/dev/null 2>&1 || { echo "[ERR] --ecu 需要 candump"; exit 1; }
  echo "800 0 0" > "$STATE"
  candump -L "$IFACE" 2>/dev/null | while IFS= read -r line; do
    case "$line" in *"7DF#"*) ;; *) continue;; esac
    req=${line##*7DF#}
    read -r RPM SPD THR < "$STATE"
    case "$req" in
      02010C*) emit 7E8 "03410C$(hex2 $(( RPM * 4 / 256 )))$(hex2 $(( (RPM * 4) % 256 )))000000" ;;
      02010D*) emit 7E8 "02410D$(hex2 "$SPD")0000000000" ;;
      020105*) emit 7E8 "024105550000000000" ;;
      020111*) emit 7E8 "024111$(hex2 $(( THR * 255 / 100 )))0000000000" ;;
      020104*) emit 7E8 "024104$(hex2 $(( THR * 255 / 100 )))0000000000" ;;
      020902*) # Mode 09 VIN 20 字节：FF(6) + CF(7) + CF(7)
        emit 7E8 "10144902014C5A32"
        sleep 0.2
        emit 7E8 "2133313033363036"
        emit 7E8 "223542595A4A3031" ;;
    esac
  done &
  ECU_PID=$!
  trap 'kill $ECU_PID 2>/dev/null' EXIT INT TERM
fi

echo "==> 场景 $SCENE (0x362.D0=$SID, 阶段数=$COUNT, 违规位图=0x$MASK)"
PHASE=0
for step in $STEPS; do
  dur=${step%%:*};       rest=${step#*:}
  basic=${rest%%:*};     rest=${rest#*:}
  status=${rest%%:*};    rest=${rest#*:}
  spd=${rest%%:*};       rest=${rest#*:}
  rpm=${rest%%:*};       thr=${rest##*:}
  echo "$rpm $spd $thr" > "$STATE"

  g=$(echo "$basic"  | cut -d, -f1); b=$(echo "$basic"  | cut -d, -f2); h=$(echo "$basic"  | cut -d, -f3)
  s=$(echo "$status" | cut -d, -f1); d=$(echo "$status" | cut -d, -f2); t=$(echo "$status" | cut -d, -f3)

  printf "  [%d/%d] %ss  gear=%s brake=%s hb=%s belt=%s door=%s turn=%s spd=%s rpm=%s thr=%s\n" \
    $((PHASE+1)) "$COUNT" "$dur" "$g" "$b" "$h" "$s" "$d" "$t" "$spd" "$rpm" "$thr"

  i=0
  while [ "$i" -lt "$((dur*10))" ]; do
    emit 360 "$(hex2 $g)$(hex2 $b)$(hex2 $h)"
    emit 361 "$(hex2 $s)$(hex2 $d)$(hex2 $t)"
    emit 362 "$(hex2 $SID)$(hex2 $PHASE)00$(hex2 $COUNT)$MASK"'00'
    sleep 0.1
    i=$((i+1))
  done
  PHASE=$((PHASE+1))
done

echo "==> 剧本完成：连发 3 帧 0x362.D2=1（板端据此结束训练并落库）"
i=0
while [ "$i" -lt 3 ]; do
  emit 362 "$(hex2 $SID)$(hex2 $((COUNT-1)))01$(hex2 $COUNT)$MASK"'00'
  sleep 0.1
  i=$((i+1))
done
echo "==> 场景 $SCENE 回放结束"
