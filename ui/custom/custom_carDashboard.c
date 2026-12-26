/*
 * custom_carDashboard.c — 车载仪表盘（动画 + OBD2 数据驱动）
 *
 * 数据流：
 *   obd2 service (D-Bus) → sensor_fusion (融合) → 100ms LVGL timer → 目标值
 *   目标值 → lv_anim 平滑过渡 → 仪表指针/数值
 *
 * 仪表映射：
 *   转速表 (rSpeed): scale 0-120，表盘值8→0rpm，每格100rpm → (rpm/100)+8
 *   车速表 (cSpeed): scale 0-120，表盘值8→0km/h，每格2km/h → (kmh/2)+8
 */

#include "custom_carDashboard.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "dev/sensor_fusion.h"
#include "services/service_manager.h"
#include "ipc/lvgl_dbus_protocol.h"

static lv_ui *g_ui = NULL;

static lv_anim_t rpm_anim, spd_anim;
static lv_timer_t *blink_timer = NULL;
static lv_timer_t *data_timer  = NULL;
static bool blink_phase = false;

/* ---------- 异步初始化（避免阻塞 LVGL 渲染线程） ----------
 * 进入仪表盘页面时，svc_start("obd2") 的 fork + 服务注册会阻塞几十~几百 ms，
 * 若在 SCREEN_LOADED 事件里同步执行，页面切换会卡顿。故放入后台线程。
 * 用 mutation + 完成标志防止 deinit 与未完成的初始化并发访问冲突。 */
static pthread_t    g_init_thread = 0;
static pthread_mutex_t g_init_mutex = PTHREAD_MUTEX_INITIALIZER;
static int          g_init_done = 1;      /* 1=空闲，0=正在初始化 */
static int          g_init_session = 0;   /* 递增，识别本次初始化会话 */

/* 当前指针目标值 */
static int32_t cur_rpm = 8, cur_spd = 8;
/* 当前指针实际显示位置（由动画驱动，用于平滑连续跟随目标） */
static int32_t disp_rpm = 8, disp_spd = 8;

/* ---------- 指示灯 ---------- */
typedef enum {
    IND_TURN_L = 1<<0, IND_TURN_R = 1<<1, IND_FRONT_FOG = 1<<2,
    IND_REAR_FOG = 1<<3, IND_HIGH_BEAM = 1<<4, IND_ABS = 1<<5,
    IND_HANDBRAKE = 1<<6, IND_SEATBELT = 1<<7
} ind_bit_t;
static uint8_t ind_state = 0;

/* 公共工具函数 */
static int32_t clamp_arc(int32_t v) {
    return v < 8 ? 8 : (v > 108 ? 108 : v);
}

static void set_ind(ind_bit_t bit, bool active) {
    active ? (ind_state |= bit) : (ind_state &= ~bit);
}

/* 指示灯映射表 */
typedef struct { lv_obj_t **obj; ind_bit_t bit; } ind_map_t;
#define IND_MAP(obj, bit) {&(ui->screen_carDashboard_img_##obj), bit}

static void blink_cb(lv_timer_t *t) {
    lv_ui *ui = g_ui;
    if (!ui) return;
    blink_phase = !blink_phase;

    /* 闪烁组：转向灯、雾灯、远光灯 */
    ind_map_t blink_maps[] = {
        IND_MAP(turnL, IND_TURN_L), IND_MAP(turnR, IND_TURN_R),
        IND_MAP(FrontFog, IND_FRONT_FOG), IND_MAP(RearFog, IND_REAR_FOG),
        IND_MAP(HighBeam, IND_HIGH_BEAM)
    };
    for (size_t i = 0; i < sizeof(blink_maps)/sizeof(blink_maps[0]); i++) {
        if (*blink_maps[i].obj && (ind_state & blink_maps[i].bit)) {
            blink_phase ?
                lv_obj_clear_flag(*blink_maps[i].obj, LV_OBJ_FLAG_HIDDEN) :
                lv_obj_add_flag(*blink_maps[i].obj, LV_OBJ_FLAG_HIDDEN);
        }
    }

    /* 常亮组：安全带、驻车制动(手刹) */
    ind_map_t non_blink_maps[] = {
        IND_MAP(Seatbelt, IND_SEATBELT), IND_MAP(handbrake, IND_HANDBRAKE)
    };
    for (size_t i = 0; i < sizeof(non_blink_maps)/sizeof(non_blink_maps[0]); i++) {
        if (*non_blink_maps[i].obj) {
            (ind_state & non_blink_maps[i].bit) ?
                lv_obj_clear_flag(*non_blink_maps[i].obj, LV_OBJ_FLAG_HIDDEN) :
                lv_obj_add_flag(*non_blink_maps[i].obj, LV_OBJ_FLAG_HIDDEN);
        }
    }

    /* ABS：故障时常亮 */
    if (ui->screen_carDashboard_img_AbsOn && ui->screen_carDashboard_img_AbsOff) {
        if (ind_state & IND_ABS) {
            lv_obj_clear_flag(ui->screen_carDashboard_img_AbsOff, LV_OBJ_FLAG_HIDDEN);
            lv_obj_add_flag(ui->screen_carDashboard_img_AbsOn, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(ui->screen_carDashboard_img_AbsOff, LV_OBJ_FLAG_HIDDEN);
            lv_obj_clear_flag(ui->screen_carDashboard_img_AbsOn, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

static void hide_all_indicators(lv_ui *ui) {
    ind_map_t all_maps[] = {
        IND_MAP(turnL, 0), IND_MAP(turnR, 0), IND_MAP(FrontFog, 0),
        IND_MAP(RearFog, 0), IND_MAP(HighBeam, 0), IND_MAP(handbrake, 0),
        IND_MAP(Seatbelt, 0), IND_MAP(AbsOn, 0), IND_MAP(AbsOff, 0)
    };
    for (size_t i = 0; i < sizeof(all_maps)/sizeof(all_maps[0]); i++) {
        if (*all_maps[i].obj) lv_obj_add_flag(*all_maps[i].obj, LV_OBJ_FLAG_HIDDEN);
    }
    ind_state = 0;
}

/* 仪表盘值驱动共用：写入指针 + 弧度 + 数字 */
static void set_rpm_value(lv_ui *ui, int32_t v) {
    if (ui->screen_carDashboard_meter_rSpeed_scale_0_ndline_0)
        lv_meter_set_indicator_value(ui->screen_carDashboard_meter_rSpeed,
            ui->screen_carDashboard_meter_rSpeed_scale_0_ndline_0, v);
    if (ui->screen_carDashboard_meter_rSpeed_scale_0_arc_0)
        lv_meter_set_indicator_end_value(ui->screen_carDashboard_meter_rSpeed,
            ui->screen_carDashboard_meter_rSpeed_scale_0_arc_0, clamp_arc(v));
    if (ui->screen_carDashboard_label_speedNum1) {
        char buf[8];
        snprintf(buf, sizeof(buf), "%d", (v - 8) * 100);
        lv_label_set_text(ui->screen_carDashboard_label_speedNum1, buf);
    }
}

static void set_spd_value(lv_ui *ui, int32_t v) {
    if (ui->screen_carDashboard_meter_cSpeed_scale_0_ndline_0)
        lv_meter_set_indicator_value(ui->screen_carDashboard_meter_cSpeed,
            ui->screen_carDashboard_meter_cSpeed_scale_0_ndline_0, v);
    if (ui->screen_carDashboard_meter_cSpeed_scale_0_arc_0)
        lv_meter_set_indicator_end_value(ui->screen_carDashboard_meter_cSpeed,
            ui->screen_carDashboard_meter_cSpeed_scale_0_arc_0, clamp_arc(v));
    if (ui->screen_carDashboard_label_speedNum4) {
        char buf[8];
        int32_t val = (v - 8) * 2;
        val = val > 240 ? 240 : (val < 0 ? 0 : val);
        snprintf(buf, sizeof(buf), "%d", val);
        lv_label_set_text(ui->screen_carDashboard_label_speedNum4, buf);
        if (ui->screen_carDashboard_label_largeNum)
            lv_label_set_text(ui->screen_carDashboard_label_largeNum, buf);
    }
}

/* 动画回调：转速 */
static void anim_exec_rpm(void *var, int32_t v) {
    (void)var;
    if (g_ui) { set_rpm_value(g_ui, v); disp_rpm = v; }
}

/* 动画回调：车速 */
static void anim_exec_spd(void *var, int32_t v) {
    (void)var;
    if (g_ui) { set_spd_value(g_ui, v); disp_spd = v; }
}

/* 发起转速动画：从当前显示位置平滑过渡到目标值 */
static void animate_rpm_to(int32_t target) {
    lv_ui *ui = g_ui; if (!ui) return;
    target = clamp_arc(target);
    if (target == cur_rpm) return;
    lv_anim_del(&rpm_anim, NULL);           /* 停掉上一次未完成的动画 */
    lv_anim_init(&rpm_anim);
    lv_anim_set_var(&rpm_anim, ui);
    lv_anim_set_exec_cb(&rpm_anim, anim_exec_rpm);
    lv_anim_set_values(&rpm_anim, disp_rpm, target);   /* 从当前显示位置起步 */
    int32_t dist = abs(target - disp_rpm);
    lv_anim_set_time(&rpm_anim, 120 + dist * 2);      /* 基础 120ms，随距离微增 */
    lv_anim_set_path_cb(&rpm_anim, lv_anim_path_ease_out);
    lv_anim_start(&rpm_anim);
    disp_rpm = target;                       /* 若动画被打断，下一帧从此收敛 */
    cur_rpm = target;
}

/* 发起车速动画 */
static void animate_spd_to(int32_t target) {
    lv_ui *ui = g_ui; if (!ui) return;
    target = clamp_arc(target);
    if (target == cur_spd) return;
    lv_anim_del(&spd_anim, NULL);
    lv_anim_init(&spd_anim);
    lv_anim_set_var(&spd_anim, ui);
    lv_anim_set_exec_cb(&spd_anim, anim_exec_spd);
    lv_anim_set_values(&spd_anim, disp_spd, target);
    int32_t dist = abs(target - disp_spd);
    lv_anim_set_time(&spd_anim, 120 + dist * 2);
    lv_anim_set_path_cb(&spd_anim, lv_anim_path_ease_out);
    lv_anim_start(&spd_anim);
    disp_spd = target;
    cur_spd = target;
}

/* 挡位值 → 文本：模拟器编码 0=P 1=R 2=N 3=1挡(坡道起步) 4=D */
static void set_gear_text(lv_ui *ui, int gear) {
    if (!ui || !ui->screen_carDashboard_label_gear) return;
    const char *s = "N";
    switch (gear) {
        case 0: s = "P"; break;
        case 1: s = "R"; break;
        case 2: s = "N"; break;
        case 3: s = "1"; break;
        case 4: s = "D"; break;
        default: s = "N"; break;
    }
    lv_label_set_text(ui->screen_carDashboard_label_gear, s);
}

/* 100ms 数据刷新定时器：OBD2 数据 → 目标值 → 动画 */
static void data_timer_cb(lv_timer_t *timer) {
    (void)timer;
    lv_ui *ui = g_ui;
    if (!ui) return;

    Fusion_Data_t fu;
    if (sensor_fusion_get_data(&fu) != 0) return;

    if (fu.obd2_valid) {
        animate_rpm_to((int32_t)(fu.engine_rpm / 100.0f) + 8);
        animate_spd_to((int32_t)(fu.vehicle_speed_kmh / 2.0f) + 8);
        set_gear_text(ui, fu.gear);
        set_ind(IND_HANDBRAKE, fu.handbrake == 1);
    }
}

/* meter arc 图片注入 */
static void meter_arc_img_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_DRAW_PART_BEGIN) {
        lv_obj_draw_part_dsc_t *dsc = lv_event_get_draw_part_dsc(e);
        if (dsc->type == LV_METER_DRAW_PART_ARC && dsc->arc_dsc) {
            dsc->arc_dsc->img_src = &_gauge_indicator_alpha_220x220;
        }
    }
}

void setup_meter_arc_image(lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_carDashboard_meter_cSpeed, meter_arc_img_event_cb, LV_EVENT_DRAW_PART_BEGIN, NULL);
    lv_obj_add_event_cb(ui->screen_carDashboard_meter_rSpeed, meter_arc_img_event_cb, LV_EVENT_DRAW_PART_BEGIN, NULL);
}

/* ========== 手动注入接口（无 OBD2 数据时可演示用） ========== */
void car_dashboard_set_gear(int gear) {
    if (g_ui) set_gear_text(g_ui, gear);
}

void car_dashboard_set_handbrake(bool on) {
    set_ind(IND_HANDBRAKE, on);
}

/* ========== 公开 API ========== */

/* 进入动画：转速/车速指针各自扫上去，然后归零 */
static void boot_exec_rpm(void *var, int32_t v) { (void)var; if (g_ui) set_rpm_value(g_ui, v); }
static void boot_exec_spd(void *var, int32_t v) { (void)var; if (g_ui) set_spd_value(g_ui, v); }

/* 扫到中间后触发归零 */
static void boot_anim_ready(struct _lv_anim_t *a)
{
    lv_ui *ui = a->var;
    lv_anim_exec_xcb_t exec = a->user_data;
    if (!ui || !exec) return;
    lv_anim_t a2;
    lv_anim_init(&a2);
    lv_anim_set_var(&a2, ui);
    lv_anim_set_exec_cb(&a2, exec);
    lv_anim_set_values(&a2, 8 + 56, 8);    /* 从中间回到 0 */
    lv_anim_set_time(&a2, 500);
    lv_anim_set_path_cb(&a2, lv_anim_path_ease_out);
    lv_anim_start(&a2);
}

/* 简单单次扫表：扫上去，结束后归零（不转圈） */
static void boot_anim_set(lv_ui *ui, lv_anim_exec_xcb_t exec) {
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, ui);
    lv_anim_set_exec_cb(&a, exec);
    lv_anim_set_values(&a, 8, 8 + 56);          /* 从 0 扫到中间 */
    lv_anim_set_time(&a, 500);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_set_ready_cb(&a, boot_anim_ready);
    lv_anim_set_user_data(&a, exec);
    lv_anim_start(&a);
}

static void boot_selftest(lv_ui *ui) {
    if (!ui) return;
    boot_anim_set(ui, boot_exec_rpm);
    boot_anim_set(ui, boot_exec_spd);
}

/* 后台线程：执行耗时的 OBD2 初始化和服务启动，不阻塞 LVGL 渲染线程 */
static void *dashboard_init_thread(void *arg)
{
    int session = (int)(intptr_t)arg;

    pthread_mutex_lock(&g_init_mutex);
    if (g_init_done == 0 && g_init_session == session) {
        if (sensor_fusion_init_obd2(PROTO_BUS_ADDRESS) != 0)
            printf("[carDashboard] sensor_fusion_init_obd2 failed\n");
        svc_start("obd2");
        printf("[carDashboard] OBD2 init done (session=%d)\n", session);
    }
    g_init_done = 1;
    pthread_mutex_unlock(&g_init_mutex);
    return NULL;
}

int car_dashboard_init(lv_ui *ui)
{
    if (!ui) return -1;
    g_ui = ui;

    /* 隐藏所有指示灯 */
    hide_all_indicators(ui);

    /* 创建闪烁定时器（500ms） */
    if (!blink_timer) blink_timer = lv_timer_create(blink_cb, 500, ui);

    /* 创建数据刷新定时器（100ms）驱动动画目标值 */
    if (!data_timer) data_timer = lv_timer_create(data_timer_cb, 100, ui);

    /* 进入时指针轻轻扫到中间，抵消数据空窗期的"静止感" */
    boot_selftest(ui);

    /* 异步启动 OBD2 初始化，避免阻塞本线程（SCREEN_LOADED 事件） */
    pthread_mutex_lock(&g_init_mutex);
    int session = ++g_init_session;
    g_init_done = 0;
    pthread_mutex_unlock(&g_init_mutex);
    pthread_create(&g_init_thread, NULL, dashboard_init_thread, (void *)(intptr_t)session);

    printf("[carDashboard] OBD2-driven animated dashboard\n");
    return 0;
}

void car_dashboard_deinit(void)
{
    if (blink_timer) { lv_timer_del(blink_timer); blink_timer = NULL; }
    if (data_timer)  { lv_timer_del(data_timer);  data_timer  = NULL; }

    lv_anim_del(&rpm_anim, NULL);
    lv_anim_del(&spd_anim, NULL);

    /* 等待异步初始化线程完成（若仍在执行），避免其访问已释放资源 */
    if (g_init_thread != 0) {
        pthread_join(g_init_thread, NULL);
        g_init_thread = 0;
    }

    sensor_fusion_deinit();
    svc_stop("obd2");

    ind_state = 0;
    cur_rpm = cur_spd = 8;
    disp_rpm = disp_spd = 8;
    g_ui = NULL;
}