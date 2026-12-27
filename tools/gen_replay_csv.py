#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_replay_csv.py — 从现场激励脚本生成离线回放激励 CSV

激励源唯一：scripts/scenario_replay.sh 的 STEPS 段（与 STM32 C 阶段表由
tests/protocol_check.py 保证一致）。本脚本只做两件事：
  1. 把 STEPS 展开成 100ms 采样点；
  2. 叠加 UWB / MPU6050 同步激励列（前距、坡度、后溜速度），
     用于覆盖 CAN 演不出的 R03/R04/R05/R06/R07/R08/R14。

不修改 STEPS 本身，因此不影响 candump/cansend 现场回放与一致性校验。

输出列：
  t_ms, phase, gear, brake, handbrake, seatbelt, door_closed, turn_left,
  speed_kmh, rpm, throttle, uwb_distance_cm, pitch_deg, uwb_speed_kmh, done
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE) if os.path.basename(HERE) == "tools" else HERE
SCRIPT = os.path.join(ROOT, "scripts", "scenario_replay.sh")
OUTDIR = os.path.join(ROOT, "tests")

HEADER = ("t_ms,phase,gear,brake,handbrake,seatbelt,door_closed,turn_left,"
          "speed_kmh,rpm,throttle,uwb_distance_cm,pitch_deg,uwb_speed_kmh,done")


def parse_steps(scene):
    src = open(SCRIPT, encoding="utf-8").read()
    m = re.search(r"%s\|%s\)\s+SID=\w+;\s+MASK=\w+;\s+STEPS=\"(.*?)\"" %
                  (scene, scene.lower()), src, re.S)
    if not m:
        raise SystemExit("cannot parse STEPS for scene " + scene)
    steps = []
    for line in m.group(1).strip().splitlines():
        line = line.strip()
        if not line:
            continue
        dur, basic, status, spd, rpm, thr = line.split(":")
        g, b, h = [int(x) for x in basic.split(",")]
        s, d, t = [int(x) for x in status.split(",")]
        steps.append(dict(dur=int(dur), gear=g, brake=b, handbrake=h,
                          seatbelt=s, door_closed=d, turn_left=t,
                          speed=float(spd), rpm=int(rpm), throttle=float(thr)))
    return steps


def uwb_excitation(scene, t_ms, total_ms):
    """UWB/MPU 同步激励：前距收敛到停车点、坡度恒 8°、B 场景制造后溜。"""
    frac = t_ms / float(total_ms) if total_ms else 0.0
    target = 55.0 if scene == "B" else 8.0     # 仅 B 超出 50cm；A/C~G 都停在 8cm 合格点
    # 前 60% 时间从 150cm 线性收敛，之后保持
    dist = 150.0 + (target - 150.0) * min(frac / 0.35, 1.0)  # 停车前收敛到位
    pitch = 8.0                                  # > uphill_pitch_deg(5°)
    uwb_speed = 0.0
    # B：起步阶段给 -0.8km/h 持续 1s，积分约 22cm → R08 扣10分（<30cm 不触发 R07）
    if scene == "B" and 24.0 <= t_ms / 1000.0 < 25.0:
        uwb_speed = -0.8
    return dist, pitch, uwb_speed


def build(scene):
    steps = parse_steps(scene)
    total = sum(s["dur"] for s in steps) * 1000
    rows, t, phase = [], 0, 0
    # 与 STM32 Obd2_SimStep 一致：阶段内车速/转速/节气门从上一阶段目标值线性过渡到本阶段目标值
    from_speed, from_rpm, from_thr = 0.0, 800, 0.0
    for s in steps:
        n = s["dur"] * 10                     # 100ms 一个采样点（dur 单位为秒）
        dur_ms = s["dur"] * 1000
        for i in range(n):
            elapsed = (i + 1) * 100
            k = 1.0 if elapsed >= dur_ms else float(elapsed) / float(dur_ms)
            speed = from_speed + (s["speed"] - from_speed) * k
            # 与 STM32 一致：目标 rpm=0 视为熄火，瞬间掉 0（R13 判据需要 >500→<200 的跳变）
            rpm = 0 if s["rpm"] == 0 else int(round(from_rpm + (s["rpm"] - from_rpm) * k))
            thr = from_thr + (s["throttle"] - from_thr) * k
            dist, pitch, uwb_speed = uwb_excitation(scene, t, total)
            # 后溜激励叠加到 OBD 车速（引擎在 obd2_valid 时优先取该字段）
            if uwb_speed < 0:
                speed = uwb_speed
            rows.append("%d,%d,%d,%d,%d,%d,%d,%d,%.1f,%d,%.1f,%.1f,%.1f,%.1f,0" %
                        (t, phase, s["gear"], s["brake"], s["handbrake"],
                         s["seatbelt"], s["door_closed"], s["turn_left"],
                         speed, rpm, thr, dist, pitch, uwb_speed))
            t += 100
        from_speed, from_rpm, from_thr = float(s["speed"]), int(s["rpm"]), float(s["throttle"])
        phase += 1
    # 末尾 3 个完成帧（对应 0x362.D2=1）：只置 done=1，CAN 字段保持上一阶段，
    # 否则清零会伪造出「未系安全带 / 车门未关 / 熄火」等假违规。
    last = steps[-1]
    for _ in range(3):
        dist, pitch, uwb_speed = uwb_excitation(scene, t, total)
        rows.append("%d,%d,%d,%d,%d,%d,%d,%d,%.1f,%d,%.1f,%.1f,%.1f,%.1f,1" %
                    (t, phase - 1, last["gear"], last["brake"], last["handbrake"],
                     last["seatbelt"], last["door_closed"], last["turn_left"],
                     float(last["speed"]), int(last["rpm"]), float(last["throttle"]),
                     dist, pitch, uwb_speed))
        t += 100
    return rows


def main():
    os.makedirs(OUTDIR, exist_ok=True)
    for scene in ("A", "B", "C", "D", "E", "F", "G"):
        rows = build(scene)
        p = os.path.join(OUTDIR, "replay_%s.csv" % scene)
        with open(p, "w", encoding="utf-8", newline="\n") as f:
            f.write(HEADER + "\n")
            f.write("\n".join(rows) + "\n")
        print("generated %s: %d samples, %d phases" %
              (p, len(rows), len(parse_steps(scene))))


if __name__ == "__main__":
    main()
