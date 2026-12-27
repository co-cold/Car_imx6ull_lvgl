/*
 * custom_carTrain.c — 坡道训练数据桥接实现
 *
 * 数据流：
 *   obd2/uwb/mpu6050 services (IPC)
 *     → sensor_fusion (融合)
 *       → scoring_engine_feed() (评分)
 *         → 50ms LVGL timer
 *           → UI label 更新 + 状态图标 + 倒计时
 */

#include "custom_carTrain.h"
#include "carTrain_ui.h"
#include "custom_cam.h"
#include "custom_font.h"
#include "dev/sensor_fusion.h"
#include "dev/sim_sensor.h"
#include "dev/scoring_engine.h"
#include "dev/storage_mgr.h"
#include "dev/vision_result.h"
#include "ipc/ipc_obd2.h"
#include "ipc/ipc_vision.h"
#include "dev/can_if.h"
#include "ipc/lvgl_dbus_protocol.h"
#include "services/service_manager.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <unistd.h>

/* ========== 全局状态 ========== */
/* 定时器句柄独立保存：g_carTrain 会在 deinit 里整体 memset，若把 lv_timer_t* 放在
 * 结构体里会丢失句柄 → 每次进入训练页重复 create，导致多次训练时旧定时器仍在跑、
 * 50ms 内重复喂评分引擎。这里改为「只创建一次 + deinit 时真正删除」。 */
static lv_timer_t *g_train_timer = NULL;
static lv_timer_t *g_countdown_timer = NULL;

static struct {
    lv_ui          *ui;
    lv_timer_t     *timer;           /* 50ms 刷新定时器 */
    bool            training;        /* 是否训练中 */
    bool            paused;
    uint32_t        countdown_s;     /* STOP 状态倒计时（秒） */
    score_result_t  result;          /* 训练结果 */
    bool            result_ready;
    camera_ui_t    *cam;             /* V4L2 视频预览 */
    bool            initialized;     /* 是否已初始化（防重复） */
    bool            auto_start;      /* 初始化后自动开始训练（score 重训） */
    volatile int    scene_done;      /* 0x362.D2 完成标志（D-Bus 线程只置位，LVGL 定时器消费） */
    bool            syncing;         /* 已点开始，等待 STM32 新场景起点(done=0 且 phase=0)再正式计分 */
    int             csv_id;          /* 本次训练 CSV 曲线文件编号 */
    int             scenario;        /* 当前激励场景 0x362.D0：1=A..7=G（见 carTrain_scene_label） */
} g_carTrain;

/* ========== 剧本完成回调（来自 obd2_service 的 ScenarioDone 信号） ==========
 * D-Bus dispatch 线程中调用，只置标志，不在回调里操作 LVGL 对象。 */
static void on_scene_done(int scenario, int phase_count, int violation_mask, void *user_data)
{
    (void)phase_count; (void)user_data;
    g_carTrain.scenario   = scenario;
    g_carTrain.scene_done = 1;
    printf("[carTrain] ScenarioDone from STM32: scenario=%d mask=0x%02X -> 自动结束训练并落库\n",
           scenario, (unsigned)violation_mask);
}

/* ========== 激励场景选择（0x363.D1 选组） ==========
 * 七组场景 A~G（A 合格对照 / B 综合违规 / C 未系带+车门 / D 停车违规 /
 * E 熄火 / F 起步违规 / G 组合违规），与 STM32 g_scenes 及 30s 模拟曲线对齐。
 *   s_scene_sel = 0 自动轮换：每次开始训练按 A→B→C→D→E→F→G→A 顺序切下一组（默认）
 *               = 1 随机：下发 0xFF 让 STM32 随机挑一组（不与当前重复）
 *               = 2..8 手动锁定 A..G：答辩定向演示某条规则 / 复现问题
 * 选择持久化到数据目录 scene_sel.txt（第 0 字节为数字），重启后保留。 */
#define SCENE_AUTO      0
#define SCENE_RANDOM    1
#define SCENE_FIXED0    2
#define SCENE_NUM       7
#define SCENE_RAND_TAG  0xFFU

static int s_scene_sel      = -1;  /* -1=尚未从文件加载 */
static int s_scene_auto_next = 0;  /* 自动轮换游标 0..6 */

static const char *const k_scene_labels[SCENE_NUM] = {
    "A_PASS", "B_VIOL", "C_SEATDOOR", "D_BADPARK", "E_STALL", "F_BADSTART", "G_MIXED"
};
static const char *const k_scene_btn_text[SCENE_NUM] = {
    "A 合格", "B 违规", "C 安全门", "D 停车", "E 熄火", "F 起步", "G 组合"
};

static void scene_sel_path(char *buf, size_t n)
{
    const char *env = getenv("CARLVGL_DATA");
    if (env && env[0]) { snprintf(buf, n, "%s/scene_sel.txt", env); return; }
    if (access("/home/debian/CarLvgl_data", W_OK) == 0) {
        snprintf(buf, n, "/home/debian/CarLvgl_data/scene_sel.txt");
    } else {
        snprintf(buf, n, "/tmp/cartrain_scene_sel.txt");
    }
}

static void scene_sel_load(void)
{
    if (s_scene_sel >= 0) return;
    s_scene_sel = SCENE_AUTO;
    char path[256];
    scene_sel_path(path, sizeof(path));
    FILE *f = fopen(path, "r");
    if (!f) return;
    int v = -1;
    if (fscanf(f, "%d", &v) == 1 && v >= SCENE_AUTO && v <= SCENE_FIXED0 + SCENE_NUM - 1)
        s_scene_sel = v;
    fclose(f);
    printf("[carTrain] scene_sel loaded: %d\n", s_scene_sel);
}

static void scene_sel_save(void)
{
    char path[256];
    scene_sel_path(path, sizeof(path));
    FILE *f = fopen(path, "w");
    if (!f) return;
    fprintf(f, "%d\n", s_scene_sel);
    fclose(f);
}

const char *carTrain_scene_label(int scene_id)
{
    if (scene_id >= 1 && scene_id <= SCENE_NUM) return k_scene_labels[scene_id - 1];
    return "--";
}

int carTrain_get_scenario(void)
{
    return g_carTrain.scenario;
}

const char *carTrain_scene_sel_text(void)
{
    scene_sel_load();
    if (s_scene_sel == SCENE_AUTO)   return "自动轮换";
    if (s_scene_sel == SCENE_RANDOM) return "随机选组";
    return k_scene_btn_text[s_scene_sel - SCENE_FIXED0];
}

const char *carTrain_cycle_scene_sel(void)
{
    scene_sel_load();
    s_scene_sel++;
    if (s_scene_sel > SCENE_FIXED0 + SCENE_NUM - 1) s_scene_sel = SCENE_AUTO;
    scene_sel_save();
    printf("[carTrain] scene_sel -> %d (%s)\n", s_scene_sel, carTrain_scene_sel_text());
    return carTrain_scene_sel_text();
}

/* 本次训练下发给 STM32 的场景号（0x363.D1）：0..6 指定场景 / 0xFF 随机 */
static uint8_t pick_scene_for_start(void)
{
    scene_sel_load();
    if (s_scene_sel == SCENE_RANDOM) return SCENE_RAND_TAG;
    if (s_scene_sel >= SCENE_FIXED0) return (uint8_t)(s_scene_sel - SCENE_FIXED0);
    uint8_t idx = (uint8_t)(s_scene_auto_next % SCENE_NUM);
    s_scene_auto_next = (idx + 1) % SCENE_NUM;
    return idx;
}

/* ========== 工具函数 ========== */

static void set_label_text(lv_obj_t *label, const char *fmt, ...)
{
    if (!label) return;
    char buf[64];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    lv_label_set_text(label, buf);
}

/* 状态图标：显示/隐藏 + 颜色 */
static void update_status_icon(lv_obj_t *img, bool ok, const char *color)
{
    if (!img) return;
    if (ok) {
        lv_obj_add_flag(img, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_clear_flag(img, LV_OBJ_FLAG_HIDDEN);
    }
    (void)color;
}

/* 根据距离返回进度条值（0-100） */
static int32_t distance_to_bar(float cm, float max_cm)
{
    int32_t val = (int32_t)(fabsf(cm) / max_cm * 100.0f);
    if (val > 100) val = 100;
    return 100 - val;
}

/* ========== 评分事件回调 ========== */

static void on_score_event(const score_event_t *event, void *user_data)
{
    (void)user_data;

    printf("[SCORE] R%02d: %s | 扣%d分 | %s\n",
           event->rule_id, event->description,
           event->points, event->is_fatal ? "不合格" : "扣分");

    /* 更新 slope 页面实时扣分 */
    if (g_carTrain.ui && g_carTrain.ui->screen_carTrain_slope_label_countScore) {
        int total = scoring_engine_get_current_deduction();
        set_label_text(g_carTrain.ui->screen_carTrain_slope_label_countScore,
                       "%d", total);
        lv_color_t col = event->is_fatal ? lv_color_hex(0xEF4444) :
                         (total > 0 ? lv_color_hex(0xF59E0B) : lv_color_hex(0x22C55E));
        lv_obj_set_style_text_color(
            g_carTrain.ui->screen_carTrain_slope_label_countScore, col, LV_PART_MAIN);
        char msg[96];
        snprintf(msg, sizeof(msg), "%s R%02d %s",
                 event->is_fatal ? "[不合格]" : "[扣分]",
                 (unsigned)event->rule_id, event->description);
        carTrain_ui_set_last_event(msg, event->is_fatal);
        carTrain_ui_show_tip(msg, event->is_fatal);
    }
}

/* ========== 状态变更回调 ========== */

static void on_state_change(train_state_t old_state, train_state_t new_state,
                            void *user_data)
{
    (void)user_data;
    (void)old_state;

    printf("[ENGINE] state: %d → %d\n", old_state, new_state);

    if (new_state == TRAIN_UPHILL) g_carTrain.countdown_s = 0;
    else if (new_state == TRAIN_STOP) g_carTrain.countdown_s = 30;

    carTrain_ui_set_phase(new_state);
}

/* ========== 50ms LVGL 定时器 ========== */

static void carTrain_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    lv_ui *ui = g_carTrain.ui;
    if (!ui) return;
    if (!g_carTrain.training || g_carTrain.paused) return;

    /* 1. 读取融合数据 */
    Fusion_Data_t data;
    int ret = sensor_fusion_get_data(&data);
    if (ret != 0) return;

    /* 1.0 数据源策略（按通道）：
     *   - 车的数据（车速/转速/挡位/车身状态/场景阶段）始终来自 STM32（CAN/ISO-TP，真实）；
     *   - UWB 前距 / MPU 姿态 / CAM 车边距 三个通道各自可选「模拟 or 实时」：
     *       * 开启模拟的通道：用 30s 周期演示曲线覆盖（答辩时板子不动，评分状态机也能走完）
     *       * 未开启的通道：保留真实传感器值；CAM 通道取 OpenCV 识别出的车边距 cm
     *   真实传感器数据始终在后台采集，演示弹窗随时可看。 */
    sim_sensor_apply(&data);
    if (!sim_sensor_ch_sim(SIM_CH_CAM)) {
        vision_result_t vr;
        if (ipc_vision_get(&vr) == 0 && vr.valid &&
            vr.age_ms >= 0 && vr.age_ms < 2000) {
            data.right_distance_cm = vr.margin_cm;
            data.right_valid       = true;
        }
    }

    /* 1.1 场景同步：STM32 无按键自动循环，任何时刻点「开始训练」都可能落在场景中途
     *     或已完成态。先等它切到新场景起点（done=0 且 phase=0）才正式计分，
     *     保证每次训练都从场景开头完整跑到 0x362.D2=1。 */
    if (g_carTrain.syncing) {
        Obd2_Data_t obd;
        memset(&obd, 0, sizeof(obd));
        ipc_obd2_get_data(&obd);
        g_carTrain.scene_done = 0;      /* 丢弃同步期间旧场景的 done 上升沿 */
        if (obd.connected && !obd.scenario_done && obd.phase == 0) {
            extern char login_buf[8];
            const char *sid = (login_buf[0] != '\0') ? login_buf : "2026001";
            scoring_engine_set_student(sid, "坡道定点停车与起步");
            if (scoring_engine_start() != 0)
                printf("[carTrain] scoring_engine_start failed (state=%d)\n",
                       (int)scoring_engine_get_state());
            g_carTrain.csv_id   = (int)time(NULL);
            storage_csv_open(g_carTrain.csv_id);
            g_carTrain.syncing  = false;
            g_carTrain.scenario = obd.scenario;
            printf("[carTrain] scene synced: sc=%d ph=%d -> scoring started\n",
                   obd.scenario, obd.phase);
            carTrain_ui_set_last_event("训练中：已同步新场景，正在采集 CAN / ISO-TP 数据...", false);
        } else {
            return;     /* 同步等待期间不喂评分、不计分（UI 其他数值由后续帧刷新） */
        }
    }

    /* 1.5 剧本单次跑完（0x362.D2=1）→ 自动结束训练、评分、落库 */
    if (g_carTrain.scene_done) {
        g_carTrain.scene_done = 0;
        carTrain_end_training();
        return;
    }

    /* 2. 喂给评分引擎 */
    scoring_engine_feed(&data);

    /* 2.5 10Hz→20Hz 高频 CSV 曲线落盘（待完成工作.txt 第六节） */
    storage_csv_append(g_carTrain.csv_id,
                       (uint64_t)data.last_update_ms,
                       data.distance_cm,
                       data.right_valid ? data.right_distance_cm : data.distance_cm,
                       scoring_engine_get_rollback_distance(),
                       data.vehicle_speed_kmh, data.engine_rpm,
                       (data.engine_rpm < 200) ? 1 : 0);

    /* 3. 刷新 slope 页面 UI */
    lv_obj_t *slope = ui->screen_carTrain_slope;
    if (!slope || !lv_obj_is_valid(slope)) return;

    /* 车速 */
    float speed = data.obd2_valid ? data.vehicle_speed_kmh : data.speed_fused_kmh;
    set_label_text(ui->screen_carTrain_slope_label_speedNum, "%.0f", speed);

    /* 转速 */
    if (data.obd2_valid) {
        set_label_text(ui->screen_carTrain_slope_label_rotateNum, "%.0f", data.engine_rpm);
    }

    /* 坡度角 */
    set_label_text(ui->screen_carTrain_slope_label_slop, "%.0f", data.pitch_deg);

    /* 前保险杠距离 */
    if (data.uwb_valid) {
        set_label_text(ui->screen_carTrain_slope_label_frontNum, "%.0f", data.distance_cm);
    } else {
        set_label_text(ui->screen_carTrain_slope_label_frontNum, "--");
    }

    /* 右边距（CAM 识别 / 演示模拟） */
    if (data.right_valid) {
        set_label_text(ui->screen_carTrain_slope_label_rightNum, "%.0f", data.right_distance_cm);
    } else {
        set_label_text(ui->screen_carTrain_slope_label_rightNum, "--");
    }

    /* 扣分累计 */
    int deduction = scoring_engine_get_current_deduction();
    set_label_text(ui->screen_carTrain_slope_label_countScore, "%d", deduction);
    lv_obj_set_style_text_color(
        ui->screen_carTrain_slope_label_countScore,
        deduction >= 20 ? lv_color_hex(0xEF4444) :
        (deduction > 0 ? lv_color_hex(0xF59E0B) : lv_color_hex(0x22C55E)),
        LV_PART_MAIN);
    Obd2_Data_t obd;
    if (ipc_obd2_get_data(&obd) == 0) {
        carTrain_ui_set_protocol(&obd);
    }
    if (data.obd2_valid) {
        carTrain_ui_set_body_status(data.seatbelt, data.handbrake,
                                    data.door_closed, data.turn_left);
    } else {
        carTrain_ui_set_body_status(-1, -1, -1, -1);
    }

    /* 倒计时 + 进度条（仅在 STOP 状态） */
    train_state_t st = scoring_engine_get_state();
    if (st == TRAIN_STOP && g_carTrain.countdown_s > 0) {
        set_label_text(ui->screen_carTrain_slope_label_countDown,
                       "%d", g_carTrain.countdown_s);
        lv_bar_set_value(ui->screen_carTrain_slope_bar_countDown,
                         100 - g_carTrain.countdown_s * 100 / 30, LV_ANIM_OFF);
    } else if (st != TRAIN_STOP) {
        set_label_text(ui->screen_carTrain_slope_label_countDown, "--");
        lv_bar_set_value(ui->screen_carTrain_slope_bar_countDown, 0, LV_ANIM_OFF);
    }

    /* 状态图标 */
    if (data.obd2_valid) {
        /* 由 0x361 车身帧驱动：输入变化 → 图标变化（不再是写死的绿色） */
        update_status_icon(ui->screen_carTrain_slope_img_safetyBelt,
                           data.seatbelt == 1, "green");
        update_status_icon(ui->screen_carTrain_slope_img_parkingBrake,
                           data.handbrake == 1, "red");
        update_status_icon(ui->screen_carTrain_slope_img_carDoor,
                           data.door_closed == 1, "green");
    }
}

/* ========== 倒计时独立定时器（1Hz） ========== */

static void countdown_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    train_state_t st = scoring_engine_get_state();

    if (st == TRAIN_STOP && g_carTrain.countdown_s > 0) {
        g_carTrain.countdown_s--;
    }
}

/* ========== 公开 API ========== */

void carTrain_slope_init(lv_ui *ui)
{
    /* 防止重复初始化（从 subject 多次进入） */
    if (g_carTrain.initialized) {
        printf("[carTrain] already initialized, skipping\n");
        g_carTrain.ui = ui;
        return;
    }

    g_carTrain.ui = ui;

    /* 1.5 传感器服务（obd2/uwb/mpu6050）已由 main() 在程序启动时拉起并常驻
     *     （数据随时可取，不再等进入训练页才预热）。这里只做引用计数 +1，
     *     防止服务异常退出后没人重新拉起；不再先 svc_stop 再 svc_start，
     *     避免每次进训练页都出现一段"没有传感器数据"的空窗。 */
    svc_start("obd2");
    svc_start("uwb");
    svc_start("mpu6050");

    /* 2.5 服务注册后再初始化传感器融合（连接 D-Bus） */
    int ret = sensor_fusion_init(PROTO_BUS_ADDRESS);
    if (ret != 0) {
        printf("[carTrain] sensor_fusion_init failed: %d\n", ret);
    }

    /* 3. 初始化评分引擎：默认配置 + 局域网下发的规则参数（创新点：规则可远程更新） */
    scoring_config_t cfg;
    scoring_engine_get_default_config(&cfg);
    storage_init(NULL);
    storage_load_rules(&cfg);
    scoring_engine_init(&cfg, on_score_event, on_state_change, NULL);

    /* 3.5 订阅 0x362 剧本完成信号，跑完自动结束训练并落库 */
    ipc_obd2_set_scene_done_cb(on_scene_done, NULL);

    /* 4. 创建 50ms 刷新定时器（先暂停，训练开始后再启动；只创建一次） */
    if (!g_train_timer) g_train_timer = lv_timer_create(carTrain_timer_cb, 50, NULL);
    g_carTrain.timer = g_train_timer;
    lv_timer_pause(g_carTrain.timer);

    /* 5. 倒计时定时器（1Hz，独立于刷新；只创建一次） */
    if (!g_countdown_timer) g_countdown_timer = lv_timer_create(countdown_timer_cb, 1000, NULL);

    /* 6. 初始化 V4L2 摄像头（进入 slope 即启动 camera_service 进程） */
    if (ui->screen_carTrain_slope_canvas_cam) {
        g_carTrain.cam = camera_ui_init(ui->screen_carTrain_slope_canvas_cam,
                                        "/dev/video0", 176, 144, 30);
        printf("[carTrain] camera preview %s\n",
               g_carTrain.cam ? "initialized" : "failed");
    }

    g_carTrain.initialized = true;
    printf("[carTrain] slope module initialized\n");

    /* 清除上一次页面残留的提示条 */
    carTrain_ui_clear_tip();

    if (g_carTrain.auto_start) {
        g_carTrain.auto_start = false;
        carTrain_start_training();
    }
}

/* 给 STM32 发训练开始标志帧 0x363(D0=0x01)：ECU 收到立即把当前场景复位到阶段 0，
 * 板端随后的同步条件(done=0 && phase=0)立即满足；STM32 未更新固件时
 * 该帧被忽略，仍兼容旧方式（等下一个场景自然开始）。 */
static void send_start_flag(void)
{
    /* D0=0x01 复位到阶段 0；D1=场景序号（0..6 选组 / 0xFF 随机），STM32 收到即切场景并重启 */
    uint8_t ctrl[2];
    ctrl[0] = 0x01;
    ctrl[1] = pick_scene_for_start();
    if (can_if_send("can0", 0x363, ctrl, 2) == 0)
        printf("[carTrain] CAN start flag 0x363 sent to STM32 (D1=%u -> %s)\n",
               (unsigned)ctrl[1],
               ctrl[1] == SCENE_RAND_TAG ? "RANDOM" : k_scene_labels[ctrl[1]]);
    else
        printf("[carTrain] CAN start flag send failed (can0 down?)\n");
}

void carTrain_start_training(void)
{
    if (g_carTrain.training) return;

    /* 不立即计分：先进入 syncing 态，等 50ms 定时器检测到 STM32 新场景起点再 start */
    g_carTrain.training    = true;
    g_carTrain.paused      = false;
    g_carTrain.countdown_s = 0;
    g_carTrain.scene_done  = 0;
    g_carTrain.syncing     = true;

    /* 启动 50ms 刷新定时器 */
    if (g_carTrain.timer) {
        lv_timer_resume(g_carTrain.timer);
    }

    /* 启动 V4L2 视频预览 */
    if (g_carTrain.cam) {
        camera_ui_start(g_carTrain.cam);
    }

    /* 模拟传感器曲线与 STM32 场景同时起算：0x363 复位 STM32 阶段 0 的同时把
     * sim_sensor 相位基准归零，保证 UWB/坡度/车边距曲线与车速/挡位时间轴对齐 */
    sim_sensor_restart();
    send_start_flag();

    printf("[carTrain] armed, waiting for new STM32 scene...\n");
    carTrain_ui_set_buttons(1);
    carTrain_ui_set_phase(TRAIN_PREPARE);
    carTrain_ui_set_last_event("已就绪，等待 STM32 新场景开始（同步中）...", false);
}

void carTrain_pause_training(void)
{
    if (!g_carTrain.training) return;

    if (!g_carTrain.paused) {
        /* —— 暂停：只冻结板端计时与评分；STM32 场景（无按键自动循环）仍会自行推进 —— */
        g_carTrain.paused = true;
        scoring_engine_pause(true);
        if (g_carTrain.timer) lv_timer_pause(g_carTrain.timer);
        if (g_carTrain.cam) camera_ui_stop(g_carTrain.cam);
        printf("[carTrain] training paused\n");
        carTrain_ui_set_buttons(2);
        carTrain_ui_set_last_event("已暂停：显示与评分已冻结（点「继续」将复位场景重新计分）", false);
        return;
    }

    /* —— 继续：暂停期间 STM32 场景无法断点续播（可能已跑到后半段甚至结束），
     *    按「复位重来」处理：重建评分引擎 + 0x363 让 STM32 场景回到阶段 0，
     *    进入 syncing 等新场景起点再正式计分，避免“继续后直接跳成绩页/用时错乱”。 */
    g_carTrain.paused      = false;
    g_carTrain.syncing     = true;
    g_carTrain.scene_done  = 0;
    g_carTrain.countdown_s = 0;

    scoring_config_t cfg;
    scoring_engine_get_default_config(&cfg);
    storage_load_rules(&cfg);
    scoring_engine_init(&cfg, on_score_event, on_state_change, NULL);
    scoring_engine_pause(false);

    if (g_carTrain.timer) lv_timer_resume(g_carTrain.timer);
    if (g_carTrain.cam) camera_ui_start(g_carTrain.cam);

    sim_sensor_restart();
    send_start_flag();
    printf("[carTrain] resumed (scene re-armed, scoring restarted)\n");
    carTrain_ui_set_buttons(1);
    carTrain_ui_set_phase(TRAIN_PREPARE);
    carTrain_ui_set_last_event("继续训练：已复位 STM32 场景并重新同步，本次训练重新计分...", false);
}

int carTrain_is_running(void)
{
    return g_carTrain.training ? 1 : 0;
}

void carTrain_end_training(void)
{
    if (!g_carTrain.training) return;

    /* 还在等场景同步（未正式计分）：直接取消，不出成绩、不落库 */
    if (g_carTrain.syncing) {
        g_carTrain.syncing  = false;
        g_carTrain.training = false;
        if (g_carTrain.timer) lv_timer_pause(g_carTrain.timer);
        if (g_carTrain.cam) { camera_ui_deinit(g_carTrain.cam); g_carTrain.cam = NULL; }
        carTrain_ui_set_buttons(0);
        carTrain_ui_set_phase(TRAIN_IDLE);
        carTrain_ui_set_last_event("已取消：尚未同步到新场景（本次未计分）", false);
        printf("[carTrain] cancelled during scene sync\n");
        return;
    }

    g_carTrain.training = false;
    carTrain_ui_set_buttons(3);

    /* 停止定时器 */
    if (g_carTrain.timer) {
        lv_timer_pause(g_carTrain.timer);
    }

    /* 停止并销毁视频预览（旧 canvas 会被替换，需完全清理） */
    if (g_carTrain.cam) {
        camera_ui_deinit(g_carTrain.cam);
        g_carTrain.cam = NULL;
    }

    /* 获取结果 */
    memset(&g_carTrain.result, 0, sizeof(score_result_t));
    scoring_engine_stop(&g_carTrain.result);
    g_carTrain.result_ready = true;

    /* 落库：session + 扣分事件 + CSV 曲线（板端只写一次，不做管理） */
    storage_csv_close(g_carTrain.csv_id);
    char csv_path[160];
    snprintf(csv_path, sizeof(csv_path), "%s/session_%d.csv",
             storage_get_csv_dir(), g_carTrain.csv_id);
    int sid = storage_save_session(&g_carTrain.result, g_carTrain.scenario, csv_path);
    printf("[carTrain] training ended, score=%d, passed=%d, session_id=%d, scenario=%d\n",
           g_carTrain.result.total_score, g_carTrain.result.passed,
           sid, g_carTrain.scenario);

    /* 跳转到评分页面 */
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_score,
                          guider_ui.screen_carTrain_score_del,
                          &guider_ui.screen_carTrain_slope_del,
                          setup_scr_screen_carTrain_score,
                          LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, true);
}

void carTrain_restart_training(void)
{
    g_carTrain.training   = false;
    g_carTrain.paused     = false;
    g_carTrain.countdown_s = 0;
    memset(&g_carTrain.result, 0, sizeof(score_result_t));
    g_carTrain.result_ready = false;

    /* 停止当前预览流 */
    if (g_carTrain.cam) {
        camera_ui_stop(g_carTrain.cam);
    }

    /* 重新初始化引擎 */
    scoring_config_t cfg;
    scoring_engine_get_default_config(&cfg);
    storage_load_rules(&cfg);       /* 重训时重新拉取规则，验证"改规则→分数变" */
    scoring_engine_init(&cfg, on_score_event, on_state_change, NULL);

    if (g_carTrain.timer) {
        lv_timer_pause(g_carTrain.timer);
    }

    carTrain_start_training();
}

lv_ui *carTrain_get_ui(void)
{
    return g_carTrain.ui;
}

const score_result_t *carTrain_get_result(void)
{
    if (!g_carTrain.result_ready) return NULL;
    return &g_carTrain.result;
}

void carTrain_mark_reinit(void)
{
    g_carTrain.initialized = false;
    g_carTrain.auto_start  = true;   /* 成绩页「再练一次」→ 回训练页自动 armed，等新场景开始 */
    printf("[carTrain] marked for reinit (auto start)\n");
}

void carTrain_slope_deinit(void)
{
    printf("[carTrain] slope deinit\n");

    /* 停止训练定时器（句柄独立保存，这里真正删除，防止重复进入页面后残留） */
    if (g_train_timer) { lv_timer_del(g_train_timer); g_train_timer = NULL; }
    if (g_countdown_timer) { lv_timer_del(g_countdown_timer); g_countdown_timer = NULL; }
    g_carTrain.timer = NULL;

    /* 停止并销毁 V4L2 摄像头 → 内部会调用 svc_stop("camera") */
    if (g_carTrain.cam) {
        camera_ui_deinit(g_carTrain.cam);
        g_carTrain.cam = NULL;
    }

    /* 停止 obd2/uwb/mpu6050 传感器服务的"本页引用"（引用计数 -1；main() 持有常驻引用，
     * 服务继续运行，下次进页面/演示弹窗数据立即可用，无预热空窗） */
    svc_stop("obd2");
    svc_stop("uwb");
    svc_stop("mpu6050");

    /* 反初始化评分引擎和传感器融合 */
    scoring_engine_deinit();
    sensor_fusion_deinit();
    ipc_vision_deinit();

    g_carTrain.training      = false;
    g_carTrain.paused        = false;
    g_carTrain.result_ready  = false;
    memset(&g_carTrain, 0, sizeof(g_carTrain));
}
int carTrain_camera_is_running(void)
{
    return (g_carTrain.cam &&
            camera_ui_get_state(g_carTrain.cam) == CAMERA_UI_RUNNING) ? 1 : 0;
}

/* 演示弹窗 CAM 页：未开始训练时也能点亮摄像头预览（复用训练页的 camera_ui 实例，
 * camera_service 已在进入训练页时拉起）；返回 0 表示正在出帧 */
int carTrain_camera_preview_start(void)
{
    if (!g_carTrain.cam) return -1;
    camera_ui_state_t st = camera_ui_get_state(g_carTrain.cam);
    if (st == CAMERA_UI_INITIALIZED || st == CAMERA_UI_STOPPING) {
        camera_ui_start(g_carTrain.cam);      /* 失败时内部保持 INITIALIZED，可重试 */
    }
    return carTrain_camera_is_running() ? 0 : -1;
}

/* 关闭演示弹窗/离开 CAM 页签时释放预览；训练流程在用则不停 */
void carTrain_camera_preview_stop(void)
{
    if (carTrain_is_running()) return;
    if (g_carTrain.cam && camera_ui_get_state(g_carTrain.cam) == CAMERA_UI_RUNNING)
        camera_ui_stop(g_carTrain.cam);
}
