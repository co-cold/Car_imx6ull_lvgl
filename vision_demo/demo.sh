#!/bin/sh
# demo.sh —— 一键生成 + 验证 + 出图（在虚拟机或任意装了 python3-opencv 的 PC 上跑）
set -e
cd "$(dirname "$0")"
echo "========== 1/4 生成带真值的 176x144 合成帧 =========="
python3 gen_dataset.py --out out
echo "========== 2/4 OpenCV 原型：判定 + AR 叠加 + 四联图 =========="
python3 vision_lite.py --out out
echo "========== 3/4 编译板端纯 C 实现并做一致性验证 =========="
gcc -O3 -Wall -o out/vision_test vision_lite.c
./out/vision_test out
echo "========== 4/4 产物 =========="
echo "  out/四场景对照.png   论文/PPT 四用例对照图"
echo "  out/demo.avi         答辩现场连续演示视频"
echo "  out/panels/*.png     每帧四联图(原帧|二值化|AR叠加|判定)"
echo "  out/report.txt       PC OpenCV 原型测试报告"
echo "  out/report_c.txt     板端纯 C 实现测试报告"
echo "  out/ground_truth.csv 全部帧的真值(可复现实验)"
