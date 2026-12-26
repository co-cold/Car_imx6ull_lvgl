#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_dataset.py —— 176x144 坡道右边线"可复现图像源"生成器

用途：在没有实车、没有实拍图片的情况下，为 OpenCV 视觉判定模块生成
      带真值(ground truth)的标准测试帧，用于算法验证、论文配图、答辩演示。

与项目对齐（见 课设设计.txt 2.4 / PROGRESS.txt 六）：
  - 分辨率 176x144（OV5640 降级设计）
  - 底部车轮 ROI 176x24
  - 二值化阈值 200 提取白色/黄色边线
  - 输出三档 visual_right_level (0绿/1黄/2红) + visual_line_crossed + visual_valid

输出：
  out/frames/<scene>_<idx>.png     可视化帧(BGR)
  out/frames/<scene>_<idx>.pgm     P5 灰度帧(给板端纯 C 实现读)
  out/ground_truth.csv            每帧真值：level / crossed / valid / line_x
  out/approach_*.png/pgm          连续"接近边线"序列(用于动态演示视频)
"""
import os
import csv
import argparse
import random
import cv2
import numpy as np

W, H = 176, 144
ROI_H = 24
THRESH = 200
X_GREEN = 55          # 绿/黄分界（标定得到，写入 slope_config.json）
X_YELLOW = 120        # 黄/红分界
CENTER_L, CENTER_R = 70, 106   # 底部中心车轮带（压线判定区）

# 四种答辩用例：正好对应 R05 / R06 / R14 / 合格
SCENES = [
    ("green",   35,  False, "绿区 0-30cm 合格",        0, 0),
    ("yellow",  62,  False, "黄区 30-50cm R06扣10分",  1, 0),
    ("red",    140,  False, "红区 >50cm R05不合格",     2, 0),
    ("crossed", 88,  True,  "压线 R14不合格",           1, 1),
]


def render_frame(x0, tilt, brightness, sigma, blur, drop=False):
    """渲染一帧 176x144 灰度坡道俯视图，边线重心 X ≈ x0。"""
    rng = np.random.default_rng()
    # 1. 沥青底色：上暗下亮的渐变（模拟坡道光照）
    yy = np.linspace(0, 1, H)[:, None]
    base = 96 + 22 * yy
    road = np.repeat(base, W, axis=1).astype(np.float32)
    # 2. 路面颗粒 + 传感器噪声
    road += rng.normal(0, sigma, (H, W)).astype(np.float32)
    # 3. 整体亮度起伏（阴天/树影/曝光变化）
    road *= brightness
    # 4. 一条淡的桩杆线（横向，y=96），不参与边线判定
    road[94:98, :] += 18
    road = np.clip(road, 0, 255).astype(np.uint8)
    # 5. 右边线：近似竖直、略带倾角的白色/黄色实线
    #    线宽/亮度独立于环境亮度，保证阈值 200 的稳定性
    ys = np.arange(H, dtype=np.float32)
    xs = x0 + tilt * (ys - (H - ROI_H))
    for k, thick in enumerate((2, 4)):
        for y in range(H):
            x = int(round(xs[y]))
            cv2.line(road, (x - thick, y), (x + thick, y),
                     238 if k == 0 else 225, 1)
    # 6. 轻微模糊（镜头/运动模糊）
    if blur:
        road = cv2.GaussianBlur(road, (3, 3), 0)
    # 7. 视觉丢失帧（对应 visual_valid=0 降级保护）
    if drop:
        road = np.clip(np.full((H, W), 12, np.float32)
                       + rng.normal(0, 3, (H, W)), 0, 255).astype(np.uint8)
    return road


def crossed_of(x0):
    """物理真值：边线(半宽4px)与车轮中心带重叠 >=3 列即视为压线。
    与判定端"中心带内边线像素 > 60 (≈3列×24行)"完全对应。"""
    ov = min(x0 + 4, CENTER_R) - max(x0 - 4, CENTER_L) + 1
    return ov >= 3


def truth_of(x0, crossed, valid):
    level = 0 if x0 <= X_GREEN else (1 if x0 <= X_YELLOW else 2)
    return level, (1 if (crossed and valid) else 0), (1 if valid else 0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="out")
    ap.add_argument("--per-scene", type=int, default=12)
    ap.add_argument("--approach-frames", type=int, default=60)
    ap.add_argument("--seed", type=int, default=20261224)
    args = ap.parse_args()
    random.seed(args.seed)

    fd = os.path.join(args.out, "frames")
    os.makedirs(fd, exist_ok=True)
    rows = []

    # A. 四场景 × N 帧（加噪声/亮度/倾角变化，含少量丢帧）
    for name, x0, crossed, desc, _, _ in SCENES:
        for i in range(args.per_scene):
            drop = (i == args.per_scene - 1)          # 最后一帧做"视觉丢失"用例
            g = render_frame(
                x0 + random.uniform(-3, 3),
                random.uniform(-0.10, 0.10),
                random.uniform(0.72, 1.28),
                random.uniform(4, 14),
                random.choice([0, 0, 1]),
                drop,
            )
            stem = "%s_%02d" % (name, i)
            cv2.imwrite(os.path.join(fd, stem + ".png"), cv2.cvtColor(g, cv2.COLOR_GRAY2BGR))
            cv2.imwrite(os.path.join(fd, stem + ".pgm"), g)
            lv, cr, va = truth_of(x0, crossed, not drop)
            rows.append([stem + ".pgm", stem + ".png", name, desc,
                         round(x0, 1), lv, cr, va])

    # B. 连续"车辆靠边/远离"序列：X 从 30 平滑扫到 150 再回到 88 触发压线
    for i in range(args.approach_frames):
        t = i / max(1, args.approach_frames - 1)
        x0 = 30 + 120 * t
        # 边线落入车轮中心带即视为压线（与 2.4 节"边线穿过 ROI 中心区域"一致）
        crossed = crossed_of(x0)
        g = render_frame(x0, 0.05 * np.sin(t * 6), 0.95 + 0.12 * np.sin(t * 8),
                         7, 0)
        stem = "approach_%03d" % i
        cv2.imwrite(os.path.join(fd, stem + ".png"), cv2.cvtColor(g, cv2.COLOR_GRAY2BGR))
        cv2.imwrite(os.path.join(fd, stem + ".pgm"), g)
        lv, cr, va = truth_of(x0, crossed, True)
        rows.append([stem + ".pgm", stem + ".png", "approach", "连续横向位移演示",
                     round(x0, 1), lv, cr, va])

    with open(os.path.join(args.out, "ground_truth.csv"), "w",
              newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["pgm", "png", "scene", "desc", "line_x_gt",
                    "level_gt", "crossed_gt", "valid_gt"])
        w.writerows(rows)

    print("[gen_dataset] 共生成 %d 帧 -> %s" % (len(rows), fd))
    print("[gen_dataset] X_GREEN=%d X_YELLOW=%d 中心带=[%d,%d] 阈值=%d"
          % (X_GREEN, X_YELLOW, CENTER_L, CENTER_R, THRESH))
    for n, x, c, d, _, _ in SCENES:
        lv, cr, _ = truth_of(x, c, True)
        print("  %-8s x=%3d -> level=%d crossed=%d  %s" % (n, x, lv, cr, d))


if __name__ == "__main__":
    main()
