#!/bin/sh
# scenario_replay.sh — 两套场景激励文件（现场不手敲 cansend）
#
# 用法：
#   ./scenario_replay.sh A        # 场景 A：合格，扣分少
#   ./scenario_replay.sh B        # 场景 B：违规，触发 R01/R02/R10/R11/R13/R15/R16
#   ./scenario_replay.sh A --ecu  # 无 STM32 硬件时连诊断应答一起模拟
#
# 与 STM32 app_obd2.c 的 g_scene_pass / g_scene_violation 阶段表一一对应，
# 0x362 场景帧格式见 dev/obd2_protocol.h。
IFACE=${IFACE:-can0}
SCENE=${1:-A}
ECU_SIM=0
[ "$2" = "--ecu" ] && ECU_SIM=1
STATE=/tmp/obd2_replay_state

command -v cansend >/dev/null 2>&1 || { echo "[ERR] 需要 cansend（apt install can-utils）"; exit 1; }

case "$SCENE" in
  A|a) SID=01; MASK=00; STEPS="
3:0,1,1:1,1,0:0:800:0
4:2,1,1:1,1,1:0:1600:20
6:3,0,0:1,1,1:20:2200:35
3:2,1,1:1,1,1:0:900:0
4:2,0,1:1,1,1:0:800:0
5:3,0,0:1,1,1:15:2000:35
3:3,0,0:1,1,1:15:1800:30";;
  B|b) SID=02; MASK=EF; STEPS="
4:0,1,1:0,0,0:0:800:0
3:2,1,1:1,0,0:0:1600:20
5:3,0,0:1,0,0:20:2200:35
3:3,1,0:1,0,0:0:900:0
4:3,0,0:1,0,0:0:800:0
2:3,0,0:1,0,0:0:0:0
5:4,0,0:1,0,0:15:2000:35
2:4,0,0:1,0,0:15:1800:30";;
  *) echo "用法: $0 [A|B] [--ecu]"; exit 1;;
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
