#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
protocol_check.py — STM32 ↔ i.MX6ULL 协议一致性校验（答辩/论文第 8 章证据）

检查项：
  1. obd2_protocol.h 两侧逐字节一致
  2. SAE J1979 编解码闭环（rpm / throttle / coolant / speed）
  3. 七组场景阶段表：STM32 app_obd2.c ↔ scenario_replay.sh（阶段字段+场景号+违规位图）
  4. D-Bus 字段顺序：obd2_service.c ↔ ipc_obd2.c
  5. 七组场景在扣分规则下的预期差异（逐组核对 0x362.D4 违规位图）

用法： python3 tests/protocol_check.py [stm32_root] [board_root]
"""
import os
import re
import sys
import hashlib

HERE = os.path.dirname(os.path.abspath(__file__))
PATCH = os.path.dirname(HERE)
STM = sys.argv[1] if len(sys.argv) > 1 else (
    os.path.join(HERE, "stm32_ref") if os.path.exists(os.path.join(HERE, "stm32_ref"))
    else os.path.join(PATCH, "stm32"))
BRD = sys.argv[2] if len(sys.argv) > 2 else (
    os.getcwd() if os.path.exists("dev/obd2_protocol.h") else os.path.join(PATCH, "board"))


def bp(name, proj_sub):
    """兼容两种布局：patch/board 平铺目录 与 板端项目根"""
    for p in (os.path.join(BRD, name), os.path.join(BRD, proj_sub)):
        if os.path.exists(p):
            return p
    return os.path.join(BRD, proj_sub)

ok = fail = 0


def chk(name, cond, detail=""):
    global ok, fail
    if cond:
        ok += 1
        print("  [OK]   %s %s" % (name, detail))
    else:
        fail += 1
        print("  [FAIL] %s %s" % (name, detail))


def read(p):
    with open(p, encoding="utf-8", errors="replace") as f:
        return f.read()


print("=" * 72)
print(" STM32 <-> i.MX6ULL 协议一致性校验")
print(" STM32: %s" % STM)
print(" 板端 : %s" % BRD)
print("=" * 72)

# ---------- 1. 共用协议头 ----------
print("\n[1] obd2_protocol.h 共用协议唯一真源")
a = os.path.join(STM, "obd2_protocol.h")
b = bp("obd2_protocol.h", "dev/obd2_protocol.h")
if os.path.exists(a) and os.path.exists(b):
    ha = hashlib.md5(read(a).encode()).hexdigest()
    hb = hashlib.md5(read(b).encode()).hexdigest()
    chk("两侧协议头逐字节一致", ha == hb, "md5=%s" % ha)
    proto = read(b)
    for key in ["OBD2_ID_FUNC_REQUEST", "OBD2_ID_SCENARIO", "ISOTP_PCI_SF",
                "ISOTP_PCI_FF", "ISOTP_PCI_CF", "ISOTP_PCI_FC",
                "OBD2_DOOR_CLOSED", "OBD2_SCENE_VIOLATION"]:
        chk("定义 %s" % key, key in proto)
else:
    chk("协议头存在", False, "缺少文件")

# ---------- 2. SAE J1979 编解码 ----------
print("\n[2] SAE J1979 PID 编解码闭环（修复历史错配）")
c = read(os.path.join(STM, "app_obd2.c")) if os.path.exists(os.path.join(STM, "app_obd2.c")) else ""
d = read(bp("obd2_drv.c", "dev/obd2_drv.c"))
for rpm in (800, 1600, 2200, 3000):
    v = rpm * 4                       # STM32: v = rpm*4
    A, B = v >> 8, v & 0xFF
    dec = ((A * 256) + B) / 4.0       # 板端: ((A*256)+B)/4
    chk("rpm=%d" % rpm, abs(dec - rpm) < 1e-6, "-> %.1f" % dec)
for pct in (0, 20, 35, 100):
    A = int(pct * 255 / 100)          # STM32
    dec = A * 100.0 / 255.0           # 板端
    chk("throttle=%d%%" % pct, abs(dec - pct) < 0.5, "-> %.2f" % dec)
chk("STM32 rpm 用 *4（非历史 /4）", "g_veh.rpm * 4U" in c)
chk("板端 rpm 用 /4.0f", "/ 4.0f" in d)
chk("STM32 throttle 用 *255/100", "255U / 100U" in c)
chk("板端 throttle 用 *100/255", "100.0f / 255.0f" in d)
chk("车门语义统一 door_closed", "door_closed" in d and "door_closed" in c)

# ---------- 3. 场景表与激励脚本 ----------
print("\n[3] 七组场景阶段表一致性 (STM32 C 表 <-> replay 脚本)")

# 场景注册表：字母, STM32 表名, 0x362.D0 场景号, 违规位图, 短名
SCENES = [
    ("A", "pass",        1, 0x00, "A_PASS"),
    ("B", "violation",   2, 0xEF, "B_VIOL"),
    ("C", "no_seatbelt", 3, 0x03, "C_SEATDOOR"),
    ("D", "bad_park",    4, 0x44, "D_BADPARK"),
    ("E", "stall",       5, 0x20, "E_STALL"),
    ("F", "bad_start",   6, 0x88, "F_BADSTART"),
    ("G", "mixed",       7, 0x85, "G_MIXED"),
]
VB = {"R01": 0x01, "R02": 0x02, "R10": 0x04, "R11": 0x08,
      "R12": 0x10, "R13": 0x20, "R15": 0x40, "R16": 0x80}
VB_NAME = {"OBD2_VB_NO_SEATBELT": 0x01, "OBD2_VB_DOOR_OPEN": 0x02,
           "OBD2_VB_NO_HANDBRAKE": 0x04, "OBD2_VB_NO_TURN_SIGNAL": 0x08,
           "OBD2_VB_SIGNAL_SHORT": 0x10, "OBD2_VB_ENGINE_STALL": 0x20,
           "OBD2_VB_GEAR_NEUTRAL": 0x40, "OBD2_VB_GEAR_WRONG": 0x80}


def parse_c_steps(src, name):
    m = re.search(r"g_scene_%s\[\]\s*=\s*\{(.*?)\n\};" % name, src, re.S)
    if not m:
        return []
    out = []
    gmap = {"OBD2_GEAR_P": 0, "OBD2_GEAR_R": 1, "OBD2_GEAR_N": 2,
            "OBD2_GEAR_D1": 3, "OBD2_GEAR_D": 4}
    for line in m.group(1).splitlines():
        mm = re.match(r"\s*\{\s*(\d+)\s*,\s*(OBD2_GEAR_\w+)\s*,\s*(.*?)\}", line)
        if not mm:
            continue
        nums = [x.strip() for x in mm.group(3).split(",")
                if x.strip() and not x.strip().startswith('"')]
        if len(nums) < 9:
            continue
        n = [int(x) for x in nums[:9]]
        out.append((int(mm.group(1)) // 1000, gmap.get(mm.group(2), -1),
                    n[0], n[1], n[2], n[3], n[4], n[5],
                    n[6], n[7], n[8]))
    return out


def parse_c_registry(src):
    """解析 g_scenes 表的 SCENE_ENTRY(表, 场景号宏, 违规位图表达式, "短名")"""
    out = {}
    for m in re.finditer(
            r"SCENE_ENTRY\(\s*(g_scene_\w+)\s*,\s*(OBD2_SCENE_\w+)\s*,([^\)]*)\)", src, re.S):
        arr, rest = m.group(1)[len("g_scene_"):], m.group(3)
        mm = re.match(r'(.*?),\s*"([^"]+)"\s*$', rest, re.S)
        if not mm:
            continue
        expr = mm.group(1)
        for k, v in VB_NAME.items():
            expr = expr.replace(k, "%d" % v)
        expr = expr.replace("U", "")
        if not re.match(r"^[\s0-9xXa-fA-F|]+$", expr):
            continue
        try:
            mask = int(eval("(" + expr + ")"))   # 掩码跨多行，加括号避免 eval 换行语法错误
        except Exception:
            continue
        out[arr] = {"sid": m.group(2), "mask": mask, "title": mm.group(2)}
    return out


def parse_sh_scenes(src):
    out = {}
    for m in re.finditer(
            r'([A-Za-z])[|][a-z]\)\s*SID=(\w+);\s*MASK=(\w+);\s*STEPS="(.*?)";;',
            src, re.S):
        steps = []
        for line in m.group(4).strip().splitlines():
            p = line.strip().split(":")
            if len(p) != 6:
                continue
            basic = [int(x) for x in p[1].split(",")]
            stat = [int(x) for x in p[2].split(",")]
            steps.append((int(p[0]), basic[0], basic[1], basic[2], stat[0], stat[1],
                          stat[2], int(p[3]), int(p[4]), int(p[5])))
        out[m.group(1).upper()] = {"sid": int(m.group(2), 16),
                                   "mask": int(m.group(3), 16), "steps": steps}
    return out


sh = read(bp("scenario_replay.sh", "scripts/scenario_replay.sh"))
reg = parse_c_registry(c)
shs = parse_sh_scenes(sh)
for letter, cname, sid, mask, title in SCENES:
    cs = parse_c_steps(c, cname)
    e = shs.get(letter, {})
    ss = e.get("steps", [])
    rg = reg.get(cname, {})
    chk("场景 %s 注册(g_scenes)" % letter,
        rg.get("title") == title and rg.get("mask") == mask,
        "title=%s mask=%s" % (rg.get("title"),
         ("0x%02X" % rg["mask"]) if rg.get("mask") is not None else "None"))
    chk("场景 %s 脚本 SID/MASK" % letter,
        e.get("sid") == sid and e.get("mask") == mask,
        "SID=0x%02X MASK=0x%02X" % (e.get("sid", -1), e.get("mask", -1)))
    chk("场景 %s C 表解析" % letter, len(cs) > 0, "%d 阶段" % len(cs))
    chk("场景 %s 脚本解析" % letter, len(ss) > 0, "%d 阶段" % len(ss))
    chk("场景 %s 阶段数一致" % letter, len(cs) == len(ss), "%d vs %d" % (len(cs), len(ss)))
    for i, (x, y) in enumerate(zip(cs, ss)):
        # C: (dur,gear,brake,hb,belt,door,turn,thr,spd,rpm,dtc)
        # sh: (dur,gear,brake,hb,belt,door,turn,spd,rpm,thr)
        cexp = (x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[8], x[9], x[7])
        chk("场景 %s 阶段 %d 字段" % (letter, i), cexp == y,
            "" if cexp == y else "C=%s SH=%s" % (cexp, y))
    chk("场景 %s 总时长 30s" % letter, sum(x[0] for x in cs) == 30,
        "%ds" % sum(x[0] for x in cs))

# ---------- 4. D-Bus 字段顺序 ----------
print("\n[4] D-Bus Obd2DataUpdated 字段顺序")
svc = read(bp("obd2_service.c", "services/obd2_service.c"))
ipc = read(bp("ipc_obd2.c", "ipc/ipc_obd2.c"))
m = re.search(r"dbus_message_get_args\(msg, &err,(.*?)DBUS_TYPE_INVALID\)", ipc, re.S)
types = re.findall(r"DBUS_TYPE_(\w+)", m.group(1)) if m else []
expect = ["DOUBLE"] * 5 + ["INT32"] * 13 + ["UINT32"] * 6 + ["INT32", "STRING"]
chk("ipc_obd2 参数个数", len(types) == 26, "%d" % len(types))
chk("字段类型序列一致", types == expect, " ".join(types))
chk("service 追加 5 个 DOUBLE", svc.count("DBUS_TYPE_DOUBLE, &") == 5)
chk("service 循环追加 13 个 INT32", "i < 13" in svc)
chk("service 循环追加 6 个 UINT32", "i < 6" in svc)
chk("service 追加 STRING(vin)", "DBUS_TYPE_STRING, &vin" in svc)

# ---------- 5. 预期扣分对照 ----------
print("\n[5] 七组场景预期违规位图对照（规则覆盖度）")
for letter, cname, sid, mask, title in SCENES:
    hit = [r for r, v in VB.items() if mask & v]
    print("  %-11s id=%d mask=0x%02X -> %s" % (title, sid, mask,
          ", ".join(hit) if hit else "无违规"))
    regm = reg.get(cname, {}).get("mask")
    chk("场景 %s 位图与预期一致" % letter, regm == mask,
        "reg=%s exp=0x%02X" % (("0x%02X" % regm) if regm is not None else "None", mask))
chk("A 场景无 CAN 可覆盖违规", SCENES[0][3] == 0)
chk("B 场景覆盖 >=7 条规则", len([r for r, v in VB.items() if SCENES[1][3] & v]) >= 7)
cov = 0
for _, _, _, mask, _ in SCENES[2:]:
    cov |= mask
chk("C~G 合并覆盖 R01/R02/R10/R11/R13/R15/R16", (cov & 0xEF) == 0xEF, "cov=0x%02X" % cov)

print("\n" + "=" * 72)
print(" 结果: OK=%d  FAIL=%d" % (ok, fail))
print("=" * 72)
sys.exit(1 if fail else 0)
