# LVGL 智能车机 + 物联网驾校训练系统

> 基于野火 i.MX6ULL 开发板的嵌入式 Linux GUI 应用程序  
> 毕业设计项目：在智能车机系统基础上，扩展基于物联网的驾校训练功能

---

## 项目概述

本项目最初参考网上的智能车机系统（如正点原子方案）设计，实现了车载信息娱乐系统的基本功能。后续作为毕业设计课题，在此基础上新增了**基于物联网的驾校训练系统**，通过 UWB 精确定位、MPU6050 惯性传感器、OBD-II 车载诊断等多源传感器融合，实现了倒车入库训练的自动化评估与打分。

---

## 硬件平台

| 组件 | 型号/说明 |
|------|-----------|
| 主控板 | 野火 i.MX6ULL (ARM Cortex-A7) |
| 显示屏 | 800×480 LCD (framebuffer) |
| 触摸输入 | evdev 触摸屏 |
| 摄像头 | OV5640 (V4L2, YUYV/RGB565) |
| UWB 定位 | DW1000 / NodeMCU-BU01 (串口) |
| IMU 传感器 | MPU6050 六轴 (I2C/IIO) |
| CAN 总线 | SocketCAN (OBD-II 模拟) |

---

## 软件架构

项目采用**多进程 + D-Bus IPC + 共享内存**的架构设计，各硬件模块以独立服务进程运行，主 UI 进程通过 D-Bus 信号/方法调用与各服务通信。

```
┌──────────────────────────────────────────────────────────────────┐
│                        lvgl_demo (主 UI 进程)                      │
│  ┌─────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌────────┐  │
│  │ 智能车机 │ │ 仪表盘   │ │ 驾校训练 │ │ 传感器   │ │ 服务   │  │
│  │ 主页/   │ │ 车速/    │ │ 倒车入库 │ │ 融合     │ │ 管理器 │  │
│  │ 音乐/   │ │ 转速/    │ │ 评分/    │ │ UWB+    │ │ 引用   │  │
│  │ 视频/   │ │ 挡位/    │ │ 登录     │ │ MPU6050 │ │ 计数   │  │
│  │ 天气    │ │ 指示灯   │ │          │ │ +OBD2   │ │ 启停   │  │
│  └─────────┘ └──────────┘ └──────────┘ └──────────┘ └────────┘  │
├──────────────────────────────────────────────────────────────────┤
│                         D-Bus (unix:path=/tmp/lvgl-dbus-session)  │
│                     + 共享内存 (/dev/shm/lvgl_*)                   │
├──────────────────────────────────────────────────────────────────┤
│  ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐            │
│  │ camera   │ │ media    │ │ audio    │ │ obd2     │            │
│  │_service  │ │_service  │ │_service  │ │_service  │            │
│  │ V4L2     │ │ FFmpeg   │ │ ALSA     │ │SocketCAN │            │
│  │+shm      │ │+GStreamer│ │ Mixer    │ │ SAE J1979│            │
│  └──────────┘ └──────────┘ └──────────┘ └──────────┘            │
│  ┌──────────┐ ┌──────────┐                                       │
│  │ mpu6050  │ │ uwb      │                                       │
│  │_service  │ │_service  │                                       │
│  │ IIO/I2C  │ │ UART     │                                       │
│  │+互补滤波 │ │+滤波去抖 │                                       │
│  └──────────┘ └──────────┘                                       │
└──────────────────────────────────────────────────────────────────┘
```

---

## 功能模块详解

### 一、智能车机系统（原始功能）

#### 1. 主页 (Home Screen)
- 应用启动器（TileView 布局），包含视频、音乐、天气、计算器、设置、图库、日历、时钟、摄像头、备忘录、录音机、AI 助手、**驾校训练**等入口
- 底部 Dock 栏 + 顶部状态栏（蓝牙、WiFi、数字时钟）
- 控制中心（音量滑块、亮度滑块、设置入口），下滑动画弹出

#### 2. 汽车仪表盘 (Car Dashboard)
- 双表盘设计：左侧转速表 + 右侧速度表（lv_meter 控件 + 自定义弧形刻度）
- 转向灯（左/右）、远光灯、前/后雾灯、ABS、车门、安全带、手刹等指示灯
- 挡位显示（P/R/N/D/1-6），由 OBD-II 数据驱动
- 数据来源：SocketCAN → OBD-II 服务 → D-Bus → UI

#### 3. 音乐播放器 (Music Player)
- 媒体目录扫描（`/home/debian/music`），支持 MP3/FLAC 等格式
- 播放/暂停、上一曲/下一曲
- 播放列表（按键式切换），歌曲名/艺术家/专辑名显示
- LRC 歌词解析与滚动显示
- 进度条拖动 + 时间显示
- 底层：FFmpeg 解码 + ALSA 音频输出

#### 4. 视频播放器 (Video Player)
- 视频目录扫描（`/home/debian/video`），支持 AVI/MP4 等格式
- 播放/暂停、上一视频/下一视频、播放列表
- 进度条 + 时间显示
- 视频帧通过共享内存传输到 UI 进程渲染到 LVGL Image 控件
- 底层：FFmpeg 解码 + 双缓冲 + 共享内存

#### 5. 摄像头 (Camera)
- V4L2 框架采集 OV5640 摄像头数据
- 格式支持：YUYV、RGB565（扩展了野火原厂驱动）
- 30fps 实时预览到 LVGL Canvas 控件
- 设备选择下拉框（支持多摄像头切换）
- 数据流：V4L2 → camera_service → 共享内存 → 信号通知 → UI 渲染

#### 6. 天气 (Weather)
- 基于 libcurl 获取网络天气数据（设计中）
- UI 已完成：城市搜索、当日天气、未来 3 天预报、24 小时预报
- 多种天气图标

#### 7. 时钟 (Clock)
- 模拟时钟（`lv_analogclock` 组件）
- 数字时钟（`lv_dclock` 组件）
- 状态栏实时数字时钟

#### 8. 其他
- 计算器、图库、日历、备忘录、录音机、AI 助手等 UI 入口（预留）

---

### 二、物联网驾校训练系统（毕业设计新增）

#### 1. UWB 精确定位模块
- **硬件**：DW1000 / NodeMCU-BU01 超宽带模块，通过串口（`/dev/ttyACM*` 或 `/dev/ttyUSB*`）连接
- **驱动**：[dev/uwb_driver.c](dev/uwb_driver.c) — 串口解析 "mc" 数据帧，提取距离/RSSI/序列号
- **算法**：中值滤波（窗口 5）+ 滑动平均（窗口 10）去抖，计算距离变化率（速度）
- **特性**：自动检测 UWB 设备、支持热插拔重连
- **服务**：[services/uwb_service.c](services/uwb_service.c) — D-Bus 服务，广播 `UwbData` 信号（距离/滤波距离/变化率/RSSI）

#### 2. MPU6050 姿态传感器模块
- **硬件**：MPU6050 六轴传感器（加速度 3 轴 + 陀螺仪 3 轴）
- **驱动**：[dev/mpu6050_drv.c](dev/mpu6050_drv.c) — 支持 I2C 字符设备 和 IIO sysfs 两种读取模式，自动检测
- **算法**：互补滤波（α=0.98）计算俯仰角/翻滚角，实时检测驾驶行为
- **驾驶行为识别**：
  - 急刹：ax < -4.0 m/s²
  - 急加速：ax > 3.0 m/s²
  - 转向过猛：|gz| > 100 °/s
- **服务**：[services/mpu6050_service.c](services/mpu6050_service.c) — D-Bus 服务，广播 `Mpu6050Data` 信号

#### 3. OBD-II 车载诊断模块
- **接口**：SocketCAN（`can0`），SAE J1979 标准协议
- **驱动**：[dev/obd2_drv.c](dev/obd2_drv.c) — 双线程（TX 轮询 PID + RX 接收解析）
- **获取数据**：发动机转速 (PID 0x0C)、车速 (PID 0x0D)、冷却液温度 (PID 0x05)、节气门位置 (PID 0x11)、发动机负荷 (PID 0x04)、挡位/手刹（扩展）
- **服务**：[services/obd2_service.c](services/obd2_service.c) — D-Bus 服务，广播 `Obd2Data` 信号 + `GetState` 方法查询驱动状态

#### 4. 多源传感器融合
- **模块**：[dev/sensor_fusion.c](dev/sensor_fusion.c)
- **核心算法**：
  - 速度融合：`v_fused = 0.7 × v_uwb + 0.3 × v_imu`（加权融合 UWB 距离变化率 + IMU 加速度积分）
  - 碰撞风险：距离 < 50cm 且接近速度 > 50cm/s → 高风险
  - 加速度峰值跟踪
  - 传感器在线状态自动检测
- **数据流**：D-Bus 信号 → fusion 回调 → 更新内部状态 → UI 100ms 轮询

#### 5. 倒车入库训练状态机
- **模块**：[dev/reverse_training.c](dev/reverse_training.c)
- **状态转移**：
  ```
  IDLE → ACTIVE (检测到倒车+接近) → JUDGING (停车) → SCORING (打分) → FINISHED
  ```
- **6 级距离分级**（带颜色+文字提示）：

| 级别 | 颜色 | 距离范围 | 提示 |
|------|------|---------|------|
| 0 | 绿色 | >100cm | 安全 |
| 1 | 黄色 | 50-100cm | 请减速 |
| 2 | 橙色 | 30-50cm | 请准备停车 |
| 3 | 绿色高亮 | 20-30cm | **停车到位 ✓** |
| 4 | 红色 | 10-20cm | 距离过近！ |
| 5 | 红色闪烁 | <10cm | 立即停车！！ |

- **评分算法**（满分 100 分）：

| 扣分项 | 分值 | 触发条件 |
|--------|------|---------|
| 急刹 | -20/次 | 加速度 < -4.0 m/s² |
| 急加速 | -15/次 | 加速度 > 3.0 m/s² |
| 转向过猛 | -10/次 | 角速度 > 100 °/s |
| 停车不平顺 | -15 | 停车瞬间加速度 > 0.3g |
| 距离不达标 | -20 | 最终距离不在 20-30cm 范围 |

#### 6. 驾校训练 UI
- **模块**：[ui/custom/custom_carTrain.c](ui/custom/custom_carTrain.c)
- **学员登录**：学号 + 密码验证
- **训练项目选择**：倒车入库、侧方停车、曲线行驶等（TileView 布局）
- **实时仪表盘**：左侧拨盘（距离+速度融合显示）+ 右侧详情面板
- **成绩展示**：训练完成后显示详细评分明细

---

## 目录结构

```
lvgl_demo/
├── main.c                          # 程序入口：LVGL 初始化、服务注册、事件循环
├── CMakeLists.txt                  # CMake 构建配置（交叉编译 arm-linux-gnueabihf）
├── lv_conf.h                       # LVGL 全局配置
├── lv_drv_conf.h                   # LVGL 驱动配置
│
├── lvgl/                           # LVGL 图形库（v8.x，子目录）
├── lv_drivers/                     # LVGL 驱动（fbdev、evdev、SDL 等，子目录）
├── multimedia/                     # 多媒体播放核心库
│   ├── player_core.c/h            #    播放器核心（FFmpeg + ALSA）
│   ├── audio/
│   │   ├── audio_decoder.c/h      #    音频解码器（FFmpeg）
│   │   └── audio_output.c/h       #    音频输出（ALSA PCM + Mixer）
│   ├── video/
│   │   ├── video_decoder.c/h      #    视频解码器（FFmpeg + libyuv 色彩转换）
│   │   └── video_double_buf.c/h   #    视频双缓冲
│   └── media/
│       ├── playlist.c/h           #    播放列表管理
│       └── media_metadata.c/h     #    媒体元数据解析
│
├── dev/                            # 设备驱动层
│   ├── camera_hardware.c/h        #    V4L2 摄像头驱动（YUYV / RGB565）
│   ├── uwb_driver.c/h             #    UWB 串口驱动（中值滤波 + 滑动平均）
│   ├── mpu6050_drv.c/h            #    MPU6050 驱动（IIO/I2C + 互补滤波 + 行为检测）
│   ├── obd2_drv.c/h               #    OBD-II SocketCAN 驱动（SAE J1979）
│   ├── sensor_fusion.c/h          #    多源传感器融合（★ 核心算法）
│   ├── reverse_training.c/h       #    倒车入库训练状态机（★ 核心算法）
│   └── audio/
│       └── alsa_mixer.c/h         #    ALSA 混音器音量控制
│
├── ipc/                            # D-Bus 进程间通信客户端层
│   ├── lvgl_dbus_protocol.h       #    ★ 全局 D-Bus 协议定义（所有服务/信号/方法名）
│   ├── ipc_base.c/h               #    D-Bus 公共基础设施（连接/服务发现/调度/通用调用）
│   ├── ipc_camera.c/h             #    摄像头 IPC 客户端（共享内存帧读取）
│   ├── ipc_media.c/h              #    媒体 IPC 客户端（播放控制 + 视频帧）
│   ├── ipc_audio.c/h              #    音频 IPC 客户端（音量控制）
│   ├── ipc_uwb.c/h                #    UWB IPC 客户端（距离数据订阅）
│   ├── ipc_mpu6050.c/h            #    MPU6050 IPC 客户端（姿态数据订阅）
│   └── ipc_obd2.c/h               #    OBD2 IPC 客户端（诊断数据订阅）
│
├── services/                       # 独立服务进程
│   ├── service_manager.c/h        #    服务生命周期管理器（注册/引用计数/按需启停）
│   ├── camera_service.c           #    摄像头 D-Bus 服务（V4L2 + 共享内存 + 信号通知）
│   ├── media_service.c            #    媒体 D-Bus 服务（FFmpeg 播放 + 共享内存 + 信号）
│   ├── audio_service.c            #    音频 D-Bus 服务（ALSA 音量 set/get）
│   ├── obd2_service.c             #    OBD-II D-Bus 服务（诊断数据广播 + 状态查询）
│   ├── mpu6050_service.c          #    MPU6050 D-Bus 服务（姿态+行为数据广播）
│   └── uwb_service.c              #    UWB D-Bus 服务（距离数据广播 + 热插拔）
│
├── ui/                             # GUI Guider 生成的 UI 代码
│   ├── custom/                     #    用户自定义逻辑
│   │   ├── custom.c/h             #      核心 UI：状态栏、控制中心、时钟
│   │   ├── custom_carDashboard.c/h#      仪表盘逻辑
│   │   ├── custom_carTrain.c/h    #      ★ 驾校训练 UI
│   │   ├── custom_cam.c/h         #      摄像头 UI
│   │   ├── custom_media.c/h       #      媒体播放控制
│   │   ├── custom_music.c         #      音乐播放器
│   │   ├── custom_video.c         #      视频播放器
│   │   ├── custom_font.c/h        #      FreeType 字体加载
│   │   ├── custom_mem_trace.c/h   #      内存追踪调试
│   │   └── custom_netWeather.c/h  #      天气 UI（预留）
│   ├── generated/                  #    GUI Guider 自动生成的 UI 代码
│   │   ├── gui_guider.c/h         #      UI 主结构体 + 屏幕切换动画
│   │   ├── setup_scr_screen_*.c   #      各屏幕布局初始化（home/cam/weather/music/clock/video/carDashboard/carTrain）
│   │   ├── events_init_*.c        #      各屏幕事件回调
│   │   ├── images/                #      图片资源（C 数组形式嵌入）
│   │   └── guider_fonts/          #      字体资源
│   ├── Edclock/                    #    数字时钟组件
│   ├── Eanalogclock/               #    模拟时钟组件
│   └── Ekeyboard/                  #    键盘组件（含中文键盘）
│
├── net/                            # 网络模块
│   └── netWeather.c/h             #    libcurl 天气数据获取
│
├── build/                          # CMake 构建输出
│   └── bin/                        #    编译产物
│       ├── lvgl_demo               #      主 UI 进程
│       ├── camera_service
│       ├── media_service
│       ├── audio_service
│       ├── obd2_service
│       ├── mpu6050_service
│       └── uwb_service
│
├── img/                            # 文档用截图
│   ├── 001.jpg / 002.jpg / 003.jpg
│   └── image.png ~ image5.png
└── README.md                       # 本文件
```

---

## 编译与部署

### 软件环境
- **开发机**：Ubuntu 20.04（交叉编译环境）
- **目标板**：野火 i.MX6ULL 开发板（ARM Cortex-A7, Linux）
- **交叉编译器**：`arm-linux-gnueabihf-gcc` (Linaro GCC 7.5.0)
- **UI 设计**：NXP GUI Guider（生成 C 代码）

### 第三方库依赖
| 库 | 用途 | 路径 |
|----|------|------|
| LVGL v8.x | 图形库 | 项目子目录 `lvgl/` |
| LVGL Drivers | 显示/输入驱动 | 项目子目录 `lv_drivers/` |
| FreeType | TrueType 字体渲染 | `/home/coco/arm-freetype/_freetype_install` |
| libyuv | 色彩空间转换（视频） | `/home/coco/arm-libyuv/libyuv` |
| FFmpeg | 音视频编解码 | `/home/coco/arm-ffmpeg/_ffmpeg_install` |
| ALSA | 音频输出/混音器 | 交叉编译安装 |
| D-Bus | 进程间通信 | `/home/coco/arm-dbus/_dbus_install` |

### 编译步骤
```bash
cd lvgl_demo
mkdir -p build && cd build
cmake ..
make -j$(nproc)
```

### 部署
```bash
# 将 build/bin/ 下所有可执行文件拷贝到开发板
scp build/bin/* debian@192.168.x.x:~/app/

# 在开发板上运行
./lvgl_demo
```

---

## 设计亮点

1. **多进程服务化架构**：每个硬件模块独立进程，通过 D-Bus 通信，解耦彻底，便于调试和扩展
2. **服务按需启停**：Service Manager 基于引用计数管理服务生命周期，适合 i.MX6ULL 资源受限场景
3. **共享内存帧传输**：摄像头/视频帧通过 `shm_open` 零拷贝传输，避免 D-Bus 大块数据传输瓶颈
4. **多源传感器融合**：UWB 距离 + MPU6050 姿态 + OBD-II 车速三者融合，提升倒车训练评估精度
5. **完善的驾驶行为检测**：急刹/急加速/转向过猛实时识别，用作训练评分依据
6. **GUI Guider 可视化 UI 设计**：所见即所得地设计界面，自动生成 C 代码，开发效率高
7. **FreeType 字体支持**：动态加载中文字体，支持 SourceHanSerifSC 思源宋体

---

## 已知问题与后续计划

- [ ] 视频音画同步（目前 i.MX6ULL 算力有限，软解效果不佳，后续可能从线程优先级角度优化）
- [ ] 天气功能（UI 已完成，libcurl 网络获取待对接）
- [ ] 时钟调节接口（UI 显示已完成，设置接口待实现）
- [ ] 计算器、图库、日历等应用 UI（入口已预留，功能待实现）
- [ ] 更多驾校训练项目（侧方停车、曲线行驶等）

---

## 相关链接

- [UI 设计仓库](https://github.com/co-cold/imx6ull_demo)
- LVGL 官方文档：[https://docs.lvgl.io/](https://docs.lvgl.io/)
- NXP GUI Guider：[https://www.nxp.com/design/software/development-software/gui-guider](https://www.nxp.com/design/software/development-software/gui-guider)