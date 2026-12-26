#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
vision_lite.py —— PC 端 OpenCV 原型 / 答辩可视化

与板端 vision_lite.c 完全同构的算法（灰度 -> 底部ROI -> 二值化 -> 列统计
-> 边线重心X -> 三档判定 / 压线判定），并额外做 AR 叠加与四联图输出。

输出：
  out/panels/<stem>.png   四联图：原帧 | ROI二值化 | AR叠加 | 判定面板
  out/四场景对照.png       四个答辩用例的对照图（论文/PPT 直接用）
  out/demo.avi            连续位移演示视频（MJPG，答辩现场播放）
  out/report.txt          准确率 / 混淆矩阵 / 帧率 / 单帧耗时
"""
import os
import csv
import time
import argparse
import cv2
import numpy as np

W, H = 176, 144
ROI_H = 24
THRESH = 200
X_GREEN = 55
X_YELLOW = 120
CENTER_L, CENTER_R = 70, 106
CENTER_PIXELS = 60          # 中心带内边线像素超过此值 -> 压线
MIN_LINE_PIXELS = 40        # 全 ROI 边线像素低于此值 -> visual_valid=0

LEVEL_TXT = ["GREEN  OK", "YELLOW -10", "RED  FAIL", "VISION LOST"]
LEVEL_COLOR = [(0, 200, 0), (0, 215, 255), (0, 0, 240), (160, 160, 160)]
# OpenCV Hershey 字体不含中文字形，图上统一用英文标注（中文说明放报告/README）
DESC_EN = {
    "green":    "CASE A  GREEN / PASS",
    "yellow":   "CASE B  YELLOW / R06",
    "red":      "CASE C  RED / R05",
    "crossed":  "CASE D  LINE CROSSED / R14",
    "approach": "CONTINUOUS LATERAL MOTION",
}
SCALE = 3                  # 展示放大倍数（176x144 -> 528x432）


def detect(gray):
    """返回 (level, crossed, valid, line_x, bw, info)。与 vision_lite.c 一致。"""
    roi = gray[H - ROI_H:H, :]
    _, bw = cv2.threshold(roi, THRESH, 255, cv2.THRESH_BINARY)
    cols = (bw > 0).sum(axis=0).astype(np.float64)
    total = float(cols.sum())
    if total < MIN_LINE_PIXELS or cols.max() < 3:
        return 3, 0, 0, -1, bw, {"total": total, "center": 0.0}
    weight = np.where(cols >= cols.max() * 0.3, cols, 0.0)
    line_x = int(round(float((weight * np.arange(W)).sum() / weight.sum())))
    center = float((bw[:, CENTER_L:CENTER_R] > 0).sum())
    crossed = 1 if center > CENTER_PIXELS else 0
    level = 0 if line_x <= X_GREEN else (1 if line_x <= X_YELLOW else 2)
    return level, crossed, 1, line_x, bw, {"total": total, "center": center}


def draw_ar(gray, level, crossed, valid, line_x, front_cm=22):
    """AR 叠加：虚拟绿/黄阈值线 + 检测框 + 前距文本（课设设计.txt 5.2）"""
    img = cv2.cvtColor(gray, cv2.COLOR_GRAY2BGR)
    # ROI 边框
    cv2.rectangle(img, (0, H - ROI_H), (W - 1, H - 1), (90, 90, 90), 1)
    # 虚拟阈值线（虚线）
    for x, c in ((X_GREEN, (0, 200, 0)), (X_YELLOW, (0, 215, 255))):
        for y in range(H - ROI_H, H, 6):
            cv2.line(img, (x, y), (x, min(y + 3, H - 1)), c, 1)
    # 车轮中心带
    cv2.rectangle(img, (CENTER_L, H - ROI_H), (CENTER_R, H - 1), (70, 70, 160), 1)
    if valid:
        cv2.rectangle(img, (max(0, line_x - 6), H - ROI_H),
                      (min(W - 1, line_x + 6), H - 1), (255, 255, 255), 1)
        cv2.line(img, (line_x, H - ROI_H), (line_x, H - 1), (255, 255, 255), 1)
    cv2.putText(img, "FRONT %d cm" % front_cm, (4, 14),
                cv2.FONT_HERSHEY_SIMPLEX, 0.38, (255, 255, 255), 1)
    cv2.putText(img, "X=%d" % line_x, (4, 28),
                cv2.FONT_HERSHEY_SIMPLEX, 0.38, (255, 255, 255), 1)
    label = "LINE CROSSED" if crossed else (LEVEL_TXT[level] if valid else "VISION LOST")
    col = (0, 0, 240) if crossed else (LEVEL_COLOR[level] if valid else (160, 160, 160))
    cv2.putText(img, label, (4, 44), cv2.FONT_HERSHEY_SIMPLEX, 0.42, col, 1)
    return img


def panel(gray, bw, ar, level, crossed, valid, line_x, desc):
    """四联图：原帧 | 二值化ROI | AR叠加 | 判定面板"""
    s = SCALE
    a = cv2.resize(cv2.cvtColor(gray, cv2.COLOR_GRAY2BGR), (W * s, H * s),
                   interpolation=cv2.INTER_NEAREST)
    cv2.rectangle(a, (0, (H - ROI_H) * s), (W * s - 1, H * s - 1), (0, 200, 255), 2)
    cv2.putText(a, "1 INPUT 176x144", (6, 20),
                cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)

    b = cv2.resize(cv2.cvtColor(bw, cv2.COLOR_GRAY2BGR),
                   (W * s, ROI_H * s), interpolation=cv2.INTER_NEAREST)
    b = np.vstack([np.full((H * s - ROI_H * s, W * s, 3), 25, np.uint8), b])
    cv2.putText(b, "2 ROI BINARY (T=200)", (6, 20),
                cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)

    c = cv2.resize(ar, (W * s, H * s), interpolation=cv2.INTER_NEAREST)
    cv2.putText(c, "3 AR OVERLAY", (6, H * s - 8),
                cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)

    d = np.full((H * s, W * s, 3), 28, np.uint8)
    lines = [
        ("4 DECISION", (255, 255, 255)),
        (desc, (200, 200, 200)),
        ("line_x = %d" % line_x, (255, 255, 255)),
        ("X_green=%d X_yellow=%d" % (X_GREEN, X_YELLOW), (180, 180, 180)),
        ("level = %s" % (LEVEL_TXT[level] if valid else "INVALID"),
         LEVEL_COLOR[level] if valid else (160, 160, 160)),
        ("crossed= %d" % crossed, (0, 0, 240) if crossed else (180, 180, 180)),
        ("valid  = %d" % valid, (180, 180, 180)),
        ("", (180, 180, 180)),
        ("RULE:", (255, 255, 255)),
        ("green  -> no deduction", (0, 200, 0)),
        ("yellow -> R06  -10", (0, 215, 255)),
        ("red    -> R05  FAIL", (0, 0, 240)),
        ("cross  -> R14  FAIL", (0, 0, 240)),
    ]
    y = 28
    for txt, col in lines:
        cv2.putText(d, txt, (10, y), cv2.FONT_HERSHEY_SIMPLEX, 0.42, col, 1)
        y += 22
    return np.hstack([a, b, c, d])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="out")
    ap.add_argument("--no-video", action="store_true")
    args = ap.parse_args()

    fd = os.path.join(args.out, "frames")
    pd = os.path.join(args.out, "panels")
    os.makedirs(pd, exist_ok=True)
    with open(os.path.join(args.out, "ground_truth.csv"), encoding="utf-8") as f:
        rows = list(csv.DictReader(f))

    stat = {"n": 0, "level_ok": 0, "cross_ok": 0, "valid_ok": 0, "x_err": []}
    t0 = time.time()
    confusion = {}
    scene_first = {}
    video_frames = []

    for r in rows:
        gray = cv2.imread(os.path.join(fd, r["pgm"]), cv2.IMREAD_GRAYSCALE)
        if gray is None:
            continue
        lv, cr, va, lx, bw, info = detect(gray)
        gt_lv, gt_cr, gt_va = int(r["level_gt"]), int(r["crossed_gt"]), int(r["valid_gt"])
        stat["n"] += 1
        stat["level_ok"] += int(va == gt_va and (gt_va == 0 or lv == gt_lv))
        stat["cross_ok"] += int(cr == gt_cr)
        stat["valid_ok"] += int(va == gt_va)
        if va and gt_va and lx > 0:
            stat["x_err"].append(abs(lx - float(r["line_x_gt"])))
        key = (gt_lv if gt_va else 3, lv if va else 3)
        confusion[key] = confusion.get(key, 0) + 1

        ar = draw_ar(gray, lv, cr, va, lx)
        p = panel(gray, bw, ar, lv, cr, va, lx, DESC_EN.get(r["scene"], r["scene"]))
        cv2.imwrite(os.path.join(pd, r["pgm"].replace(".pgm", ".png")), p)

        # 四场景各取第一帧做对照图
        if r["scene"] in ("green", "yellow", "red", "crossed") and r["scene"] not in scene_first:
            scene_first[r["scene"]] = p
        if r["scene"] == "approach":
            video_frames.append(cv2.resize(p, (p.shape[1] // 2, p.shape[0] // 2)))

    elapsed = time.time() - t0
    fps = stat["n"] / elapsed if elapsed else 0
    mae = float(np.mean(stat["x_err"])) if stat["x_err"] else -1

    # 四场景对照图（2x2）
    order = ["green", "yellow", "red", "crossed"]
    if all(k in scene_first for k in order):
        half = [cv2.resize(scene_first[k], (scene_first[k].shape[1] // 2,
                                            scene_first[k].shape[0] // 2)) for k in order]
        sheet = np.vstack([np.hstack(half[:2]), np.hstack(half[2:])])
        cv2.imwrite(os.path.join(args.out, "四场景对照.png"), sheet)
        print("[vision_lite] 四场景对照图 -> %s" % os.path.join(args.out, "四场景对照.png"))

    # 动态演示视频（MJPG，通用播放器可放）
    if video_frames and not args.no_video:
        vp = os.path.join(args.out, "demo.avi")
        h, w = video_frames[0].shape[:2]
        vw = cv2.VideoWriter(vp, cv2.VideoWriter_fourcc(*"MJPG"), 10, (w, h))
        for fr in video_frames:
            vw.write(fr)
        vw.release()
        print("[vision_lite] 演示视频 -> %s (%d 帧)" % (vp, len(video_frames)))

    lines = [
        "视觉模块轻量判定 — 测试报告",
        "=" * 46,
        "帧数            : %d" % stat["n"],
        "三档判定准确率  : %.2f%%" % (100.0 * stat["level_ok"] / stat["n"]),
        "压线判定准确率  : %.2f%%" % (100.0 * stat["cross_ok"] / stat["n"]),
        "有效位判定准确率: %.2f%%" % (100.0 * stat["valid_ok"] / stat["n"]),
        "边线X平均绝对误差: %.2f px" % mae,
        "PC端处理帧率    : %.1f fps (含AR绘制/存图, 非纯算法)" % fps,
        "纯算法单帧耗时  : 见 vision_test 输出(板端 C 实现)",
        "",
        "混淆矩阵 (真值档位 -> 判定档位): 次数",
    ]
    for (a, b), n in sorted(confusion.items()):
        lines.append("  %d -> %d : %d" % (a, b, n))
    with open(os.path.join(args.out, "report.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print("\n".join(lines[:9]))


if __name__ == "__main__":
    main()
