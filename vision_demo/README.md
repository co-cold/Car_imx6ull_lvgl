# 视觉（OpenCV）模块演示方案 —— 没有实车、没有实拍图也能讲清楚

> 适用项目：基于物联网的驾驶培训系统设计（坡道定点停车与起步）
> 需求来源：任务书「利用 OBD-II、MPU6050、UWB 及 OV 摄像头」、开题报告「摄像头图像使用轻量级 OpenCV 算法进行边缘检测与压线识别」、`课设设计.txt` 2.4 / 5.2、`PROGRESS.txt` 七

---

## 一、先明确：你要展示的到底是什么

开题报告写的是「**轻量级 OpenCV 算法进行边缘检测与压线识别**」，不是「用真实车辆采集数据集做深度学习」。
`课设设计.txt` 2.4 已经把功能收敛成 3 个整数：

| 字段 | 值域 | 对应扣分规则 |
|---|---|---|
| `visual_right_level` | 0=绿区(0~30cm 合格) / 1=黄区(30~50cm) / 2=红区(>50cm) | R06 扣10分、R05 不合格 |
| `visual_line_crossed` | 0/1 | R14 压线不合格 |
| `visual_valid` | 0/1 | 视觉丢失时评分不受影响 |

所以**不需要车、不需要网上找图、不需要数据集**。需要的是一个「**可复现、可定量、能切换场景的图像源**」+「输入变化 → 判定变化 → 扣分变化」的闭环。这比贴几张实拍图更像毕设，也更能写进论文第 8 章「系统测试」。

同时顺带解决一个真实的架构问题：目前 `CMakeLists.txt` 里没有 OpenCV，`Fusion_Data_t` 没有视觉字段，`scoring_engine.c` 的 `check_R05/R06/R14` 还在读 UWB 的 `distance_cm`。**卡住的其实不是图片，是数据通路**（见第四节）。

---

## 二、四层展示方案（从省事到最像样，可叠加）

### 第 1 层：可插拔图像源 + 合成基准帧（本工具包，主线）

把帧来源抽象成三种模式，算法只有一份：

```
frame_source = v4l2(真实 OV5640) | replay(图片/视频序列) | synth(程序化生成)
```

`gen_dataset.py` 按 `课设设计.txt` 的规格生成 176×144 帧：沥青渐变底、白色边线、桩杆线、亮度 0.72~1.28 变化、高斯噪声 σ=4~14、倾角 ±0.10、运动模糊，还故意留了「视觉丢失」帧。
**边线 X 是已知真值**，于是你能算出准确率、混淆矩阵、边线定位误差、单帧耗时——这些正是论文测试章节需要的数据，也是答辩时最硬的回答：「为什么不用实车图？因为需要可控真值做定量验证」。

四种用例一键覆盖全部规则分支：`green` / `yellow`(R06) / `red`(R05) / `crossed`(R14)。

### 第 2 层：缩微沙盘补「真实摄像头输入」（成本 ≈ 十几元）

`待完成工作.txt` 第十一节本来就规划了沙盘，直接复用：

1. A3/A4 打印一张俯视坡道图：白色右边线 + 桩杆线 + 虚线车道，贴到 15°~20° 泡沫板/木板上；
2. 玩具车（或一块贴了 UWB 标签的小木块）放在板上；
3. OV5640 固定在「右侧后视镜」位置俯拍，输出仍是 176×144；
4. **左右平移打印纸或小车**即可连续改变边线在画面中的 X，得到真实 176×144 帧；
5. 把车摆在 30cm / 50cm 两处，记录边线 X，就完成了 2.4 节写的「标定方法」，把阈值写进 `slope_config.json`。

沙盘给「真实图像」，合成帧给「可复现真值」，两者共用同一套算法和 AR 叠加，互不冲突。

### 第 3 层：AR 叠加 + 四联图（展示效果 / 论文配图）

`vision_lite.py` 按 `课设设计.txt` 5.2 画出：虚拟绿线(X_green)、虚拟黄线(X_yellow)、车轮中心带、检测框、`FRONT xx cm`(来自 UWB)、档位文本；`visual_valid=0` 时显示 `VISION LOST` 占位符。

输出四联图 **原帧 | ROI 二值化 | AR 叠加 | 判定结果**，直接当论文插图 / PPT 图，一眼看懂 OpenCV 做了什么。另有 `demo.avi`（边线从 30 扫到 150 再触发压线）用于答辩现场播放。

### 第 4 层：端到端闭环演示脚本（答辩 2 分钟）

| 步骤 | 操作 | 屏幕上应看到 |
|---|---|---|
| 1 | 进入 `carTrain_slope`，点「开始训练」 | 176×144 视频小窗出图，绿/黄虚线叠加 |
| 2 | 切 `green` 场景 | `GREEN OK`，不扣分，距离条绿 |
| 3 | 切 `yellow` 场景 | `YELLOW -10`，弹窗 + R06 扣 10 分 |
| 4 | 切 `red` 场景 | `RED FAIL`，R05 不合格 |
| 5 | 切 `crossed` 场景 | `LINE CROSSED`，R14 不合格 |
| 6 | 制造一帧丢帧 | `VISION LOST`，评分不误判（降级保护） |
| 7 | 点「结束训练」 | score 页显示分数/扣分明细/评级 |

关键是「**输入变了，结果跟着变**」，比静态截图有说服力。切换用 `--source replay` 指向不同帧目录，或沙盘上平移纸张。

---

## 三、跑起来

```bash
cd ~/linux/linux_ui/workspace/lvgl_demo/vision_demo
sh demo.sh
```

虚拟机上 Python 有 `cv2 4.2.0`，`gcc` 也有，可直接跑。产物：

- `out/四场景对照.png` — 论文/PPT 主图
- `out/demo.avi` — 答辩播放
- `out/panels/*.png` — 每帧四联图
- `out/report.txt` / `out/report_c.txt` — PC OpenCV 原型 与 板端纯 C 实现的一致性验证
- `out/ground_truth.csv` — 全部帧真值，实验可复现

`vision_lite.c` 是 **不依赖 OpenCV 的纯 C 实现**（`-O3`，单遍扫描、静态缓冲、无循环内 malloc），与 Python 原型同构。这正好呼应 `课设设计.txt` 六「严禁霍夫变换等重型算法」的算力约束：
OpenCV 用在 PC 端做原型验证与可视化，板端跑等价的轻量 C 算法。论文里这么写是加分项，不是取巧。

---

## 四、接进现有项目的具体改动点（照着改即可）

1. `dev/sensor_fusion.h` → `Fusion_Data_t` 增加
   `int visual_right_level; int visual_line_crossed; int visual_valid;`
2. `dev/scoring_engine.c` → `check_R05`(约 173 行)、`check_R06`(约 184 行)、`check_R14`(约 281 行)
   改为读 `data->visual_right_level` / `data->visual_line_crossed`，并先判断 `data->visual_valid`；
   R05 `level==2` 不合格、R06 `level==1` 扣 10 分、R14 `crossed==1` 不合格。目前这三处读的是 `data->distance_cm`（UWB 前距），语义上不对——UWB 管纵向、视觉管横向。
3. `services/camera_service.c` → 已有共享内存 RGB565 帧（`/dev/shm/lvgl_*`），在取帧回调里调
   `vision_process_rgb565(frame, &r)`，再用一条 D-Bus 信号把 3 个整数发给 UI/融合层；
   增加 `--source=v4l2|replay|synth` 开关，演示时切 `replay` 指向 `out/frames/`。
4. `ui/custom/custom_cam.c` → 在 `camera_display_timer_cb` 拿到帧后，用 LVGL canvas 画绿/黄阈值线与检测框（或让 `camera_service` 直接输出叠加后的 RGB565），对应 5.2 节 AR 小窗。
5. `dev/scoring_engine.c` 的 `check_R14` 触发时联动已有的 `on_score_event` 弹窗/蜂鸣器。

**不要把合成帧冒充实拍图**。论文里写清楚：「采用缩微沙盘 + 带真值的合成基准帧相结合的方式完成功能验证与定量测试，实车场地验证作为后续工作」。这句话既诚实，又把「没有车」从缺陷变成了「测试方法论 + 展望」。

---

## 五、论文里可以放的内容（第 4/5/8 章）

- 算法流程图：V4L2 → 灰度 → 底部 ROI(176×24) → 阈值 200 → 列直方图 → 加权重心 X → 三档/压线判定
- 四联图与四场景对照图（本工具包直出）
- 阈值标定表：30cm / 50cm 对应的 X_green / X_yellow（沙盘上量出来）
- 测试表：三档判定准确率、压线判定准确率、边线定位 MAE、单帧耗时/帧率、`visual_valid=0` 降级行为
- 算力约束说明：为何板端不用重型 OpenCV，PC 原型与板端 C 实现的一致性结论
