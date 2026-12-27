/*
 * carTrain_ui.c — 驾校培训系统 CarTrain 纯代码 UI（v2：插画 + 动效 + 摄像头）
 *
 * 设计目标：
 *   1. 页面全部由 LVGL 原生控件 + 本地 RGB565 插画资源（assets/*.bin）绘制；
 *   2. 所有页面/事件/状态刷新集中在本文件，代码可读、可回退（git）；
 *   3. 深色车机 + 教练青配色，大号数字、语义色、入场动效，适合驾校培训演示；
 *   4. 与现有 custom_carTrain.c 评分/落库/摄像头预览链路完全兼容，桌面与其他 app 零改动。
 *
 * 回退：git checkout <上一提交> 即可恢复原 GUI Guider 页面。
 */

#include "carTrain_ui.h"
#include "custom.h"
#include "custom_font.h"
#include "custom_carTrain.h"
#include "events_init_common.h"
#include "dev/sensor_fusion.h"
#include "dev/sim_sensor.h"
#include "dev/storage_mgr.h"
#include "ipc/ipc_obd2.h"
#include "ipc/ipc_camera.h"
#include "ipc/ipc_vision.h"
#include "dev/vision_result.h"
#include "services/service_manager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <strings.h>
#include <unistd.h>
#include <dirent.h>

/* ================= 配色（驾校培训系统 · 深色车机 + 教练青） ================= */
#define C_BG        lv_color_hex(0x0B1220)
#define C_CARD      lv_color_hex(0x142238)
#define C_CARD2     lv_color_hex(0x1B2E4A)
#define C_BORDER    lv_color_hex(0x27405E)
#define C_PRIMARY   lv_color_hex(0x0EC8D8)
#define C_BLUE      lv_color_hex(0x2E7CF6)
#define C_TEXT      lv_color_hex(0xF1F5F9)
#define C_MUTED     lv_color_hex(0x94A3B8)
#define C_OK        lv_color_hex(0x22C55E)
#define C_WARN      lv_color_hex(0xF59E0B)
#define C_FATAL     lv_color_hex(0xEF4444)
#define C_DIM       lv_color_hex(0x64748B)
#define C_DISABLED  lv_color_hex(0x263449)
#define C_LIVE      lv_color_hex(0xFF5252)

/* 中文统一使用 FreeType 动态字库（完整汉字，避免 Guider 子集字体缺字）；
 * 大号数字仍用静态 Acme/montserrat 字体。 */
static const lv_font_t *ui_cn_font_n(uint32_t size);
#define F_CN12  ui_cn_font_n(12)
#define F_CN14  ui_cn_font_n(14)
#define F_CN16  ui_cn_font_n(16)
#define F_CN18  ui_cn_font_n(18)
#define F_CN20  ui_cn_font_n(20)
#define F_CN24  ui_cn_font_n(24)
#define F_CN30  ui_cn_font_n(30)
#define F_NUM25 (&lv_font_Acme_Regular_25)
#define F_NUM35 (&lv_font_Acme_Regular_35)
#define F_NUM50 (&lv_font_Acme_Regular_50)
#define F_NUM58 (&lv_font_montserratMedium_58)

/* ================= 控件缓存 ================= */
static struct {
    lv_obj_t *tip;
    lv_timer_t *tip_timer;
    int       buttons_mode;

    /* 当前登录学员档案（登录页查库校验后缓存，供顶部栏/档案弹窗/学员卡使用） */
    storage_student_t stu;
    int       stu_ok;
    lv_obj_t *student_popup;

    /* 登录页 */
    lv_obj_t *login_input;
    lv_obj_t *login_hint;

    /* 科目页 */
    lv_obj_t *subject_cards[5];
    lv_obj_t *subject_badges[5];

    /* 训练页 */
    lv_obj_t *slope_top_badge;
    lv_obj_t *slope_phase_bar[5];
    lv_obj_t *slope_phase_label;
    lv_obj_t *slope_deduct;
    lv_obj_t *slope_last_event;      /* 主界面「最近事件」大号标签 */
    lv_obj_t *slope_body[4];
    lv_obj_t *slope_proto;           /* 诊断面板内 CAN/ISO-TP 帧计数 */
    lv_obj_t *slope_scene;           /* 诊断面板内 场景/相位 */
    lv_obj_t *scene_btn_label;       /* 训练页底部「场景」按钮文字（0x363.D1 选组） */
    lv_obj_t *diag_event;            /* 诊断面板内 最近事件 */
    lv_obj_t *slope_rules_popup;
    int       selected_subject;

    /* 训练页 · 开关/折叠控件 */
    lv_obj_t *cam_card;
    lv_obj_t *cam_canvas;
    lv_obj_t *cam_live;
    lv_obj_t *cam_chip;
    lv_obj_t *cam_chip_lbl;
    lv_obj_t *cam_hint;
    lv_obj_t *stu_card;              /* 摄像头折叠后露出的学员信息卡 */
    int       cam_hidden;
    lv_obj_t *diag_main[2];          /* 默认视图：阶段卡 + 最近事件卡 */
    lv_obj_t *diag_panel;            /* 诊断抽屉：车身状态 + CAN/ISO-TP + 最近事件 */
    lv_obj_t *diag_chip;
    lv_obj_t *diag_chip_lbl;
    int       diag_open;
} g_ui;

/* 登录缓冲区（与 custom_carTrain.c 共享） */
char login_buf[8] = {0};
static int login_len = 0;
/* 最近一次成功登录的学员编号：返回登录页后 login_buf 会清空，查询页据此默认定位到该学员 */
static char s_last_login[16] = {0};

static bool ui_load_student(void);
static void student_popup_show(void);
static void header_num_cb(lv_event_t *e);
static const char *nn(const char *s);

/* 学员查询页（独立页面：左侧学员列表 + 右侧历次训练记录），登录页/科目页均可进入 */
static void query_page_open(void);
static lv_obj_t *s_query_scr = NULL;
static bool      s_query_scr_del = false;
static int       s_query_from_subject = 0;   /* 0=从登录页进入 1=从科目页进入（返回按钮回到对应页） */

/* 摄像头 canvas 占位缓冲（176x144 RGB565），camera_ui_init 会替换为真实帧缓冲 */
static lv_color_t g_cam_dummy[176 * 144];

/* ================= 插画资源加载（RGB565 裸数据） ================= */

typedef struct {
    lv_img_dsc_t dsc;
    uint8_t     *data;
    char         name[24];
    int          used;
} asset_slot_t;

#define ASSET_MAX 8
static asset_slot_t g_assets[ASSET_MAX];

static const lv_img_dsc_t *asset_img(const char *name, int w, int h)
{
    if (!name) return NULL;
    for (int i = 0; i < ASSET_MAX; i++) {
        if (g_assets[i].used && strcmp(g_assets[i].name, name) == 0)
            return &g_assets[i].dsc;
    }
    for (int i = 0; i < ASSET_MAX; i++) {
        if (g_assets[i].used) continue;

        size_t n = (size_t)w * (size_t)h * 2;
        char path[160];
        const char *dirs[] = {"assets", "./assets", "/mnt/LVGL/CarLvgl/assets", NULL};
        FILE *fp = NULL;
        for (int d = 0; dirs[d]; d++) {
            snprintf(path, sizeof(path), "%s/%s.bin", dirs[d], name);
            fp = fopen(path, "rb");
            if (fp) break;
        }
        if (!fp) {
            printf("[carTrain_ui] asset missing: %s\n", name);
            return NULL;
        }
        uint8_t *buf = (uint8_t *)malloc(n);
        if (!buf) { fclose(fp); return NULL; }
        if (fread(buf, 1, n, fp) != n) { fclose(fp); free(buf); return NULL; }
        fclose(fp);

        asset_slot_t *s = &g_assets[i];
        memset(s, 0, sizeof(*s));
        s->data = buf;
        s->used = 1;
        strncpy(s->name, name, sizeof(s->name) - 1);
        s->name[sizeof(s->name) - 1] = '\0';
        s->dsc.header.always_zero = 0;
        s->dsc.header.cf = LV_IMG_CF_TRUE_COLOR;
        s->dsc.header.w = (uint32_t)w;
        s->dsc.header.h = (uint32_t)h;
        s->dsc.data_size = (uint32_t)n;
        s->dsc.data = buf;
        return &s->dsc;
    }
    return NULL;
}

static lv_obj_t *mk_img(lv_obj_t *parent, const char *name, int w, int h,
                        int x, int y)
{
    const lv_img_dsc_t *dsc = asset_img(name, w, h);
    if (!dsc) return NULL;
    lv_obj_t *img = lv_img_create(parent);
    lv_img_set_src(img, dsc);
    lv_obj_set_pos(img, x, y);
    return img;
}

/* ================= 入场动效 ================= */

#define ANIM_MAX 20
static lv_obj_t *g_anim_objs[ANIM_MAX];
static int       g_anim_n = 0;

static void anim_reset(void) { g_anim_n = 0; }

static void anim_reg(lv_obj_t *o)
{
    if (o && g_anim_n < ANIM_MAX) g_anim_objs[g_anim_n++] = o;
}

static void anim_in_exec(void *p, int32_t v)
{
    lv_obj_t *o = (lv_obj_t *)p;
    lv_obj_set_style_translate_y(o, v, 0);
    lv_obj_set_style_opa(o, (lv_opa_t)lv_map(v, 0, 18, 255, 0), 0);
}

static void anim_play_in(void)
{
    for (int i = 0; i < g_anim_n; i++) {
        lv_obj_t *o = g_anim_objs[i];
        if (!o || !lv_obj_is_valid(o)) continue;
        lv_obj_set_style_opa(o, 0, 0);
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, o);
        lv_anim_set_exec_cb(&a, anim_in_exec);
        lv_anim_set_values(&a, 18, 0);
        lv_anim_set_time(&a, 260);
        lv_anim_set_delay(&a, (uint32_t)i * 30);
        lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
        lv_anim_start(&a);
    }
    anim_reset();
}

static void blink_exec(void *p, int32_t v)
{
    lv_obj_set_style_opa((lv_obj_t *)p, (lv_opa_t)v, 0);
}

static void blink_start(lv_obj_t *o)
{
    if (!o) return;
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, o);
    lv_anim_set_exec_cb(&a, blink_exec);
    lv_anim_set_values(&a, 255, 70);
    lv_anim_set_time(&a, 600);
    lv_anim_set_playback_time(&a, 600);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_path_cb(&a, lv_anim_path_linear);
    lv_anim_start(&a);
}

static void slide_fade_exec(void *p, int32_t v)
{
    lv_obj_t *o = (lv_obj_t *)p;
    lv_obj_set_style_translate_y(o, v, 0);
    lv_obj_set_style_opa(o, (lv_opa_t)lv_map(v, -20, 0, 0, 255), 0);
}

static void slide_fade_in(lv_obj_t *o)
{
    if (!o) return;
    lv_obj_set_style_opa(o, 0, 0);
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, o);
    lv_anim_set_exec_cb(&a, slide_fade_exec);
    lv_anim_set_values(&a, -20, 0);
    lv_anim_set_time(&a, 260);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_start(&a);
}

static void count_exec(void *p, int32_t v)
{
    lv_label_set_text_fmt((lv_obj_t *)p, "%d", (int)v);
}

static void count_up(lv_obj_t *label, int target)
{
    if (!label) return;
    if (target <= 0) { lv_label_set_text_fmt(label, "%d", target); return; }
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, label);
    lv_anim_set_exec_cb(&a, count_exec);
    lv_anim_set_values(&a, 0, target);
    lv_anim_set_time(&a, 700);
    lv_anim_set_delay(&a, 150);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_start(&a);
}

/* ================= 基础控件工厂 ================= */

/* 动态中文字体：按字号获取完整字库，未初始化时退回 Guider 内置字体避免 NULL 崩溃 */
static const lv_font_t *ui_cn_font(void)
{
    const lv_font_t *f = custom_font_get();
    return f ? f : (&lv_font_SourceHanSerifSC_Regular_14);
}

static const lv_font_t *ui_cn_font_n(uint32_t size)
{
    const lv_font_t *f = custom_font_get_size(size);
    return f ? f : ui_cn_font();
}

static void style_label(lv_obj_t *lbl, const lv_font_t *font, lv_color_t color,
                        lv_text_align_t align)
{
    lv_obj_set_style_text_font(lbl, font, LV_PART_MAIN);
    lv_obj_set_style_text_color(lbl, color, LV_PART_MAIN);
    lv_obj_set_style_text_align(lbl, align, LV_PART_MAIN);
    lv_obj_set_style_pad_all(lbl, 0, LV_PART_MAIN);
}

static lv_obj_t *mk_label(lv_obj_t *parent, const char *txt,
                          const lv_font_t *font, lv_color_t color,
                          int32_t x, int32_t y, int32_t w, lv_text_align_t align)
{
    lv_obj_t *lbl = lv_label_create(parent);
    lv_label_set_text(lbl, txt ? txt : "");
    lv_obj_set_pos(lbl, x, y);
    if (w > 0) lv_obj_set_width(lbl, w);
    style_label(lbl, font, color, align);
    return lbl;
}

static lv_obj_t *mk_card_ex(lv_obj_t *parent, int32_t x, int32_t y, int32_t w,
                            int32_t h, lv_color_t bg, lv_opa_t opa)
{
    lv_obj_t *c = lv_obj_create(parent);
    lv_obj_set_pos(c, x, y);
    lv_obj_set_size(c, w, h);
    lv_obj_set_style_bg_color(c, bg, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(c, opa, LV_PART_MAIN);
    lv_obj_set_style_border_color(c, C_BORDER, LV_PART_MAIN);
    lv_obj_set_style_border_width(c, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(c, 12, LV_PART_MAIN);
    lv_obj_set_style_pad_all(c, 8, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(c, 0, LV_PART_MAIN);
    lv_obj_clear_flag(c, LV_OBJ_FLAG_SCROLLABLE);
    return c;
}

static lv_obj_t *mk_card(lv_obj_t *parent, int32_t x, int32_t y, int32_t w, int32_t h)
{
    return mk_card_ex(parent, x, y, w, h, C_CARD, 255);
}

static lv_obj_t *mk_btn(lv_obj_t *parent, const char *txt,
                        int32_t x, int32_t y, int32_t w, int32_t h,
                        lv_color_t bg, const lv_font_t *font)
{
    lv_obj_t *btn = lv_btn_create(parent);
    lv_obj_set_pos(btn, x, y);
    lv_obj_set_size(btn, w, h);
    lv_obj_set_style_bg_color(btn, bg, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(btn, 255, LV_PART_MAIN);
    lv_obj_set_style_border_width(btn, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(btn, 9, LV_PART_MAIN);
    lv_obj_set_style_pad_all(btn, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(btn, 0, LV_PART_MAIN);

    lv_obj_t *lbl = lv_label_create(btn);
    lv_label_set_text(lbl, txt);
    lv_obj_center(lbl);
    style_label(lbl, font ? font : F_CN16, C_TEXT, LV_TEXT_ALIGN_CENTER);
    return btn;
}

static void set_btn_label(lv_obj_t *btn, const char *txt)
{
    if (!btn) return;
    lv_obj_t *lbl = lv_obj_get_child(btn, 0);
    if (lbl) {
        lv_label_set_text(lbl, txt);
        style_label(lbl, F_CN16, C_TEXT, LV_TEXT_ALIGN_CENTER);
    }
}

static void set_btn_enabled(lv_obj_t *btn, bool en, lv_color_t base)
{
    if (!btn) return;
    /* 不用 LV_STATE_DISABLED：默认主题会给禁用态叠一层颜色滤镜，把按钮变成浅灰，
       和深色界面格格不入。这里改用「不可点击 + 显式深色底/灰字」表达禁用。 */
    if (en) lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
    else    lv_obj_clear_flag(btn, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(btn, en ? base : C_DISABLED, LV_PART_MAIN);
    lv_obj_set_style_bg_color(btn, en ? lv_color_hex(0x0A8F9C) : C_DISABLED,
                              LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_t *lbl = lv_obj_get_child(btn, 0);
    if (lbl) lv_obj_set_style_text_color(lbl, en ? C_TEXT : C_DIM, LV_PART_MAIN);
}

static lv_obj_t *mk_screen(lv_ui *ui, lv_obj_t **slot, bool *del_flag)
{
    /* *del_flag==true 表示该槽位的旧屏已被 lv_scr_load_anim(auto_del) 删除，
       *slot 里指针已悬空（同一内存块可能已被别的新屏复用）。此时绝不能再拿
       lv_obj_is_valid()/lv_obj_del() 去判断、删除——会误判为有效并把正在显示的屏
       删掉，表现为「返回菜单/切页后画面不刷新、此后触摸全无响应」。直接置空重建。 */
    if (del_flag && *del_flag) {
        *slot = NULL;
    } else if (*slot && lv_obj_is_valid(*slot)) {
        lv_obj_del(*slot);
    }
    /* CarTrain 页面为沉浸式布局，进入即隐藏系统状态栏；回桌面时由
       events_init_home.c 的 LV_EVENT_SCREEN_LOAD_START 重新显示 */
    set_status_bar(0);

    *slot = lv_obj_create(NULL);
    lv_obj_set_size(*slot, 800, 480);
    lv_obj_set_style_bg_color(*slot, C_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(*slot, 255, LV_PART_MAIN);
    lv_obj_clear_flag(*slot, LV_OBJ_FLAG_SCROLLABLE);
    *del_flag = true;
    anim_reset();
    /* 弹窗/提示条挂在旧屏幕上，切页后随旧屏一起销毁：同步清空缓存与定时器，避免悬空指针 */
    g_ui.slope_rules_popup = NULL;
    g_ui.student_popup = NULL;
    if (g_ui.tip_timer) { lv_timer_del(g_ui.tip_timer); g_ui.tip_timer = NULL; }
    g_ui.tip = NULL;
    /* 页眉徽标属于具体页面，切页后旧屏销毁：先置空，避免 set_state/set_buttons
       拿悬空标签指针写文字（进入训练页时 mk_header 会重新赋新值） */
    g_ui.slope_top_badge = NULL;
    g_ui.slope_phase_label = NULL;
    memset(g_ui.slope_phase_bar, 0, sizeof(g_ui.slope_phase_bar));
    return *slot;
}

/* 懒加载当前登录学员档案（登录时已校验缓存；从其他路径进入时兜底查一次库） */
static bool ui_load_student(void)
{
    if (g_ui.stu_ok) return true;
    if (!login_buf[0]) return false;
    if (storage_init(NULL) != 0) return false;
    memset(&g_ui.stu, 0, sizeof(g_ui.stu));
    if (storage_student_find(login_buf, &g_ui.stu) == 1) {
        g_ui.stu_ok = 1;
        return true;
    }
    return false;
}

/* 点击顶部栏左侧「姓名 · 学号」→ 弹出学员档案卡 */
static void header_num_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    carTrain_ui_clear_tip();
    student_popup_show();
}

/* 统一顶部栏：学员姓名·编号（可点开档案）+ 页面标题 + 右侧状态徽标 */
static lv_obj_t *mk_header(lv_obj_t *scr, const char *title,
                           const char *badge, lv_obj_t **num_slot,
                           lv_obj_t **badge_slot)
{
    lv_obj_t *bar = lv_obj_create(scr);
    lv_obj_set_pos(bar, 0, 0);
    lv_obj_set_size(bar, 800, 46);
    lv_obj_set_style_bg_color(bar, C_CARD, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, 255, LV_PART_MAIN);
    lv_obj_set_style_border_width(bar, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bar, 0, LV_PART_MAIN);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *strip = lv_obj_create(bar);
    lv_obj_set_pos(strip, 0, 44);
    lv_obj_set_size(strip, 800, 2);
    lv_obj_set_style_bg_color(strip, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(strip, 180, LV_PART_MAIN);
    lv_obj_set_style_border_width(strip, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(strip, 0, LV_PART_MAIN);

    lv_obj_t *num = mk_label(bar, "学员 2026001", F_CN16, C_PRIMARY, 20, 11, 210,
                             LV_TEXT_ALIGN_LEFT);
    lv_obj_add_flag(num, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(num, C_CARD2, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(num, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(num, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_left(num, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_right(num, 6, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(num, 150, LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_add_event_cb(num, header_num_cb, LV_EVENT_CLICKED, NULL);
    if (num_slot) *num_slot = num;

    mk_label(bar, title, F_CN20, C_TEXT, 230, 9, 340, LV_TEXT_ALIGN_CENTER);

    lv_obj_t *bd = mk_label(bar, badge ? badge : "CAN 在线", F_CN14, C_OK,
                            630, 13, 150, LV_TEXT_ALIGN_RIGHT);
    if (badge_slot) *badge_slot = bd;
    /* 返回学员编号标签：调用点统一写 header_set_num(mk_header(...)) */
    return num;
}

static void header_set_num(lv_obj_t *num)
{
    if (!num) return;
    if (login_buf[0]) {
        if (ui_load_student() && g_ui.stu.name[0])
            lv_label_set_text_fmt(num, " %s · %s ", g_ui.stu.name, login_buf);
        else
            lv_label_set_text_fmt(num, " 学员 %s ", login_buf);
    } else {
        lv_label_set_text(num, " 学员 -- ");
    }
}

/* ================= 轻量提示条（Toast，带滑入动效） ================= */

static void tip_timer_cb(lv_timer_t *t)
{
    (void)t;
    carTrain_ui_clear_tip();
}

void carTrain_ui_clear_tip(void)
{
    if (g_ui.tip_timer) {
        lv_timer_del(g_ui.tip_timer);
        g_ui.tip_timer = NULL;
    }
    if (g_ui.tip && lv_obj_is_valid(g_ui.tip)) {
        lv_obj_del(g_ui.tip);
    }
    g_ui.tip = NULL;
}

void carTrain_ui_show_tip(const char *text, bool warn)
{
    carTrain_ui_clear_tip();
    lv_obj_t *scr = lv_scr_act();
    if (!scr) return;

    lv_obj_t *box = lv_obj_create(scr);
    /* 训练页 / 成绩页顶部就是数据卡，提示条改放底部空白处（不遮挡车速/转速等数字卡）；
       其余页面（登录/科目/查询）顶部空间充足，仍贴顶部显示 */
    lv_ui *tui = carTrain_get_ui();
    bool bottom = (tui && (scr == tui->screen_carTrain_slope ||
                           scr == tui->screen_carTrain_score));
    lv_obj_set_pos(box, 140, bottom ? 428 : 54);
    lv_obj_set_size(box, 520, 44);
    lv_obj_set_style_bg_color(box, warn ? lv_color_hex(0x3B1A1A) : lv_color_hex(0x10312F),
                              LV_PART_MAIN);
    lv_obj_set_style_bg_opa(box, 245, LV_PART_MAIN);
    lv_obj_set_style_border_color(box, warn ? C_FATAL : C_OK, LV_PART_MAIN);
    lv_obj_set_style_border_width(box, 2, LV_PART_MAIN);
    lv_obj_set_style_radius(box, 10, LV_PART_MAIN);
    lv_obj_set_style_pad_all(box, 4, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(box, 0, LV_PART_MAIN);
    lv_obj_clear_flag(box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_move_foreground(box);

    lv_obj_t *lbl = mk_label(box, text, ui_cn_font_n(16),
                             warn ? lv_color_hex(0xFFD5D5) : lv_color_hex(0xD1FAE5),
                             0, 0, 504, LV_TEXT_ALIGN_CENTER);
    lv_obj_center(lbl);

    g_ui.tip = box;
    slide_fade_in(box);
    g_ui.tip_timer = lv_timer_create(tip_timer_cb, warn ? 2600 : 1800, NULL);
    lv_timer_set_repeat_count(g_ui.tip_timer, 1);
}

/* ================= 登录页 ================= */

static void login_update_input(lv_ui *ui)
{
    if (g_ui.login_input) {
        if (login_len) {
            lv_label_set_text(g_ui.login_input, login_buf);
            style_label(g_ui.login_input, F_NUM35, C_PRIMARY, LV_TEXT_ALIGN_CENTER);
        } else {
            lv_label_set_text(g_ui.login_input, "请输入学员编号");
            style_label(g_ui.login_input, ui_cn_font_n(20), C_DIM, LV_TEXT_ALIGN_CENTER);
        }
        lv_obj_center(g_ui.login_input);
    }
    if (ui && ui->screen_carTrain_login_label_taNum &&
        ui->screen_carTrain_login_label_taNum != g_ui.login_input) {
        lv_label_set_text(ui->screen_carTrain_login_label_taNum, login_buf);
    }
}

static void login_go_subject(void)
{
    char msg[128];
    if (g_ui.stu_ok && g_ui.stu.name[0]) {
        snprintf(msg, sizeof(msg), "欢迎 %s · %s · 教练 %s",
                 g_ui.stu.name,
                 g_ui.stu.license_type[0] ? g_ui.stu.license_type : "车型未填",
                 g_ui.stu.coach[0] ? g_ui.stu.coach : "未分配");
    } else {
        snprintf(msg, sizeof(msg), "登录成功，请选择训练科目");
    }
    carTrain_ui_show_tip(msg, false);
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_subject,
                          guider_ui.screen_carTrain_subject_del,
                          &guider_ui.screen_carTrain_login_del,
                          setup_scr_screen_carTrain_subject,
                          LV_SCR_LOAD_ANIM_OVER_LEFT, 200, 0, false, true);
}

static void login_digit_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    if (login_len >= 7) return;
    lv_obj_t *btn = lv_event_get_target(e);
    lv_obj_t *lbl = lv_obj_get_child(btn, 0);
    if (!lbl) return;
    const char *d = lv_label_get_text(lbl);
    if (!d || !d[0]) return;
    login_buf[login_len++] = d[0];
    login_buf[login_len] = '\0';
    login_update_input(carTrain_get_ui());
}

static void login_del_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    if (login_len > 0) login_buf[--login_len] = '\0';
    login_update_input(carTrain_get_ui());
}

static void login_clear_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    login_len = 0;
    login_buf[0] = '\0';
    login_update_input(carTrain_get_ui());
}

static void login_confirm_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    if (login_len < 6) {
        carTrain_ui_show_tip("请输入 6~7 位学员编号", true);
        return;
    }
    /* 登录校验：学员编号必须在档案库中（由管理端/小程序建档），板端不主动建档 */
    g_ui.stu_ok = 0;
    memset(&g_ui.stu, 0, sizeof(g_ui.stu));
    if (storage_init(NULL) != 0) {
        carTrain_ui_show_tip("学员档案库不可用，请检查数据目录", true);
        return;
    }
    int r = storage_student_find(login_buf, &g_ui.stu);
    if (r == 1) {
        g_ui.stu_ok = 1;
        if (g_ui.stu.status[0] && strcmp(g_ui.stu.status, "在训") != 0) {
            char msg[96];
            snprintf(msg, sizeof(msg), "学员状态为「%s」，暂不能上机训练，请联系教练", g_ui.stu.status);
            carTrain_ui_show_tip(msg, true);
            g_ui.stu_ok = 0;
            return;
        }
        snprintf(s_last_login, sizeof(s_last_login), "%s", login_buf);
        login_go_subject();
    } else if (r == 0) {
        carTrain_ui_show_tip("未查到该学员档案，请先建档或点「一键体验」", true);
    } else {
        carTrain_ui_show_tip("读取学员档案失败，请检查数据目录权限", true);
    }
}

static void login_onekey_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    /* 一键体验：确保示例学员 2026001（张伟 / C1 / 李强）已建档，再直接登录 */
    storage_init(NULL);
    storage_student_ensure("2026001", "张伟", "C1", "李强");
    snprintf(login_buf, sizeof(login_buf), "2026001");
    snprintf(s_last_login, sizeof(s_last_login), "%s", login_buf);
    login_len = 7;
    g_ui.stu_ok = 0;
    memset(&g_ui.stu, 0, sizeof(g_ui.stu));
    if (storage_student_find(login_buf, &g_ui.stu) == 1) g_ui.stu_ok = 1;
    login_update_input(carTrain_get_ui());
    login_go_subject();
}

static void login_query_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    s_query_from_subject = 0;
    query_page_open();
}

static void login_back_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_home,
                          guider_ui.screen_home_del,
                          &guider_ui.screen_carTrain_login_del,
                          setup_scr_screen_home,
                          LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false, true);
}

void setup_scr_screen_carTrain_login(lv_ui *ui)
{
    lv_obj_t *scr = mk_screen(ui, &ui->screen_carTrain_login,
                              &ui->screen_carTrain_login_del);

    /* 每次回到登录页都清空输入与档案缓存，避免沿用上一位学员 */
    login_len = 0;
    login_buf[0] = '\0';
    g_ui.stu_ok = 0;
    memset(&g_ui.stu, 0, sizeof(g_ui.stu));

    /* 全屏插画背景 */
    if (!mk_img(scr, "hero_login", 800, 480, 0, 0)) {
        /* 无资源时退化为深色渐变底 */
        lv_obj_set_style_bg_color(scr, lv_color_hex(0x071226), LV_PART_MAIN);
    }

    /* —— 左侧：标题与特性 —— */
    lv_obj_t *title = mk_label(scr, "驾 培 训 练 系 统", F_CN30, C_PRIMARY,
                               44, 92, 340, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *sub = mk_label(scr, "科目二 · 坡道定点停车与起步", F_CN16, C_TEXT,
                             44, 144, 340, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *line = lv_obj_create(scr);
    lv_obj_set_pos(line, 44, 184);
    lv_obj_set_size(line, 290, 2);
    lv_obj_set_style_bg_color(line, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(line, 170, LV_PART_MAIN);
    lv_obj_set_style_border_width(line, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(line, 0, LV_PART_MAIN);

    lv_obj_t *bullets = mk_label(scr,
        "• 学员登录后选择训练科目\n"
        "• STM32 经 CAN/ISO-TP 上传车辆数据\n"
        "• 实时采集车速·转速·坡度·车身状态\n"
        "• 训练结束自动评分并写入 SQLite\n"
        "• 局域网小程序查询成绩与学员档案",
        F_CN14, C_MUTED, 44, 204, 348, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_line_space(bullets, 7, LV_PART_MAIN);
    lv_obj_t *foot = mk_label(scr, "i.MX6ULL · LVGL · SocketCAN · ISO 15765-4",
                              F_CN12, C_DIM, 44, 386, 348, LV_TEXT_ALIGN_LEFT);
    (void)foot;

    anim_reg(title); anim_reg(sub); anim_reg(bullets);

    /* —— 右侧：登录卡片（半透明） —— */
    lv_obj_t *right = mk_card_ex(scr, 408, 46, 352, 378, C_CARD, 232);
    lv_obj_set_style_border_color(right, lv_color_hex(0x2B4A6E), LV_PART_MAIN);
    mk_label(right, "学员登录", F_CN24, C_TEXT, 20, 12, 312, LV_TEXT_ALIGN_CENTER);
    mk_label(right, "请输入 6~7 位学员编号", F_CN14, C_MUTED, 20, 48, 312,
             LV_TEXT_ALIGN_CENTER);

    lv_obj_t *input = lv_obj_create(right);
    lv_obj_set_pos(input, 20, 72);
    lv_obj_set_size(input, 312, 46);
    lv_obj_set_style_bg_color(input, C_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(input, 255, LV_PART_MAIN);
    lv_obj_set_style_border_color(input, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_border_width(input, 2, LV_PART_MAIN);
    lv_obj_set_style_radius(input, 9, LV_PART_MAIN);
    lv_obj_set_style_pad_all(input, 0, LV_PART_MAIN);
    lv_obj_clear_flag(input, LV_OBJ_FLAG_SCROLLABLE);
    g_ui.login_input = mk_label(input, "______", F_NUM35, C_PRIMARY,
                                0, 0, 312, LV_TEXT_ALIGN_CENTER);
    lv_obj_center(g_ui.login_input);
    ui->screen_carTrain_login_label_taNum = g_ui.login_input;

    /* 数字键盘 3x4 */
    const char *keys[12] = {"1", "2", "3", "4", "5", "6",
                            "7", "8", "9", "清空", "0", "退格"};
    lv_obj_t *key_btns[12];
    for (int i = 0; i < 12; i++) {
        int col = i % 3, row = i / 3;
        bool is_num = (i != 9 && i != 11);
        key_btns[i] = mk_btn(right, keys[i],
                             20 + col * 106, 130 + row * 41, 100, 35,
                             is_num ? C_CARD2 : C_DISABLED,
                             is_num ? F_NUM25 : ui_cn_font_n(16));
        if (is_num) lv_obj_add_event_cb(key_btns[i], login_digit_cb, LV_EVENT_CLICKED, ui);
    }
    lv_obj_add_event_cb(key_btns[9], login_clear_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(key_btns[11], login_del_cb, LV_EVENT_CLICKED, ui);

    ui->screen_carTrain_login_btn_login01 =
        mk_btn(right, "一键体验", 20, 304, 150, 40, C_BLUE, ui_cn_font_n(16));
    ui->screen_carTrain_login_btn_login02 =
        mk_btn(right, "确认登录", 182, 304, 150, 40, C_PRIMARY, ui_cn_font_n(16));
    lv_obj_add_event_cb(ui->screen_carTrain_login_btn_login01,
                        login_onekey_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_login_btn_login02,
                        login_confirm_cb, LV_EVENT_CLICKED, ui);

    /* 演示引导：示例学员提示按库里当前档案生成，管理员改名/改车型后这里同步 */
    char demo_hint[96];
    storage_student_t demo_stu;
    if (storage_init(NULL) == 0 && storage_student_find("2026001", &demo_stu) == 1) {
        snprintf(demo_hint, sizeof(demo_hint), "示例学员 %s %s · %s · 可点「一键体验」",
                 demo_stu.id, nn(demo_stu.name),
                 demo_stu.license_type[0] ? demo_stu.license_type : "--");
    } else {
        snprintf(demo_hint, sizeof(demo_hint), "点「一键体验」自动创建示例学员 2026001");
    }
    mk_label(right, demo_hint, F_CN12, C_DIM, 20, 352, 312, LV_TEXT_ALIGN_CENTER);

    anim_reg(right);

    /* 返回桌面 */
    lv_obj_t *back = mk_label(scr, "‹ 返回桌面", F_CN14, C_MUTED, 44, 410, 140,
                              LV_TEXT_ALIGN_LEFT);
    lv_obj_add_flag(back, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(back, login_back_cb, LV_EVENT_CLICKED, ui);

    /* 学员档案 / 训练记录查询入口（无需登录也可查看） */
    lv_obj_t *qbtn = mk_btn(scr, "学员档案 · 训练记录查询", 484, 432, 200, 34,
                            C_CARD2, ui_cn_font_n(14));
    lv_obj_add_event_cb(qbtn, login_query_cb, LV_EVENT_CLICKED, ui);

    login_update_input(ui);
    anim_play_in();
}

/* ================= 学员查询页（独立页：学员列表 + 历次训练记录） ================= */

#define QUERY_MAX_STU  24
#define QUERY_MAX_REC  40

static lv_obj_t *s_q_list = NULL;       /* 左侧：学员列表容器 */
static lv_obj_t *s_q_recs = NULL;       /* 右侧：训练记录容器 */
static lv_obj_t *s_q_info = NULL;       /* 右侧：所选学员摘要 */
static lv_obj_t *s_q_sum  = NULL;       /* 右侧：记录统计行 */
static lv_obj_t *s_q_badge = NULL;      /* 页眉：共 N 人 */
static lv_obj_t *s_q_rows[QUERY_MAX_STU];
static storage_student_t s_q_stu[QUERY_MAX_STU];
static int s_q_stu_n = 0;
static int s_q_sel = -1;
static char s_q_sel_id[16] = {0};       /* 当前选中/右侧正在展示的学员编号（刷新后保持） */

static void query_page_open(void)
{
    ui_load_scr_animation(&guider_ui, &s_query_scr, true,
                          &guider_ui.screen_carTrain_login_del,
                          setup_scr_screen_carTrain_query,
                          LV_SCR_LOAD_ANIM_MOVE_LEFT, 200, 0, false, true);
}

static const char *q_nn(const char *s)
{
    return (s && s[0]) ? s : "--";
}

/* 列表行：可点击的卡片式条目 */
static lv_obj_t *q_row_new(lv_obj_t *cont, int w, int h)
{
    lv_obj_t *r = lv_obj_create(cont);
    lv_obj_set_size(r, w, h);
    lv_obj_set_style_bg_color(r, C_CARD, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(r, 255, LV_PART_MAIN);
    lv_obj_set_style_border_color(r, C_BORDER, LV_PART_MAIN);
    lv_obj_set_style_border_width(r, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(r, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(r, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(r, 0, LV_PART_MAIN);
    lv_obj_clear_flag(r, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(r, LV_OBJ_FLAG_CLICKABLE);
    return r;
}

static void query_style_rows(void)
{
    for (int i = 0; i < s_q_stu_n && i < QUERY_MAX_STU; i++) {
        lv_obj_t *r = s_q_rows[i];
        if (!r || !lv_obj_is_valid(r)) continue;
        bool sel = (i == s_q_sel);
        lv_obj_set_style_bg_color(r, sel ? C_CARD2 : C_CARD, LV_PART_MAIN);
        lv_obj_set_style_border_color(r, sel ? C_PRIMARY : C_BORDER, LV_PART_MAIN);
        lv_obj_set_style_border_width(r, sel ? 2 : 1, LV_PART_MAIN);
    }
}

/* 右侧：显示某位学员的档案摘要 + 历次训练记录（最新在前） */
static void query_show_student(int idx)
{
    if (!s_q_recs || idx < 0 || idx >= s_q_stu_n) return;
    const storage_student_t *s = &s_q_stu[idx];
    char buf[192];
    snprintf(buf, sizeof(buf), "%s · %s · %s · %s · 教练 %s\n当前科目 %s · 报名 %s · 手机 %s",
             q_nn(s->name), q_nn(s->id), q_nn(s->license_type), q_nn(s->status),
             q_nn(s->coach), q_nn(s->subject_stage), q_nn(s->enroll_date), q_nn(s->phone));
    lv_label_set_text(s_q_info, buf);

    lv_obj_clean(s_q_recs);
    storage_session_t recs[QUERY_MAX_REC];
    int n = storage_list_student_sessions(s->id, recs, QUERY_MAX_REC);
    int passed = 0;
    for (int i = 0; i < n; i++) if (recs[i].passed) passed++;
    if (n > 0) {
        snprintf(buf, sizeof(buf), "共 %d 次训练 · 合格 %d 次 · 合格率 %.0f%% · 最近 %s",
                 n, passed, passed * 100.0f / n, q_nn(recs[0].end_time));
    } else {
        snprintf(buf, sizeof(buf), "暂无训练记录");
    }
    lv_label_set_text(s_q_sum, buf);

    if (n <= 0) {
        mk_label(s_q_recs, "该学员还没有训练记录\n完成一次坡道训练并保存成绩后会自动出现在这里",
                 F_CN16, C_MUTED, 0, 70, 470, LV_TEXT_ALIGN_CENTER);
        return;
    }
    for (int i = 0; i < n; i++) {
        const storage_session_t *r = &recs[i];
        lv_obj_t *row = q_row_new(s_q_recs, 470, 62);
        char sc[12];
        snprintf(sc, sizeof(sc), "%d", r->total_score);
        mk_label(row, sc, F_NUM25, r->passed ? C_OK : C_FATAL, 8, 4, 64, LV_TEXT_ALIGN_CENTER);
        mk_label(row, r->passed ? "合格" : "不合格", F_CN12, r->passed ? C_OK : C_FATAL,
                 6, 38, 68, LV_TEXT_ALIGN_CENTER);
        snprintf(buf, sizeof(buf), "#%d · %s · %s", r->id, q_nn(r->subject),
                 carTrain_scene_label(r->scenario));
        mk_label(row, buf, F_CN14, C_TEXT, 84, 8, 286, LV_TEXT_ALIGN_LEFT);
        snprintf(buf, sizeof(buf), "%s · 用时 %ds · 扣 %d 分（%d 项）",
                 q_nn(r->end_time), r->duration_s, r->total_deduction, r->deduction_count);
        lv_obj_t *l2 = mk_label(row, buf, F_CN12, C_MUTED, 84, 34, 286, LV_TEXT_ALIGN_LEFT);
        lv_label_set_long_mode(l2, LV_LABEL_LONG_DOT);
        if (r->fatal_count > 0) {
            snprintf(buf, sizeof(buf), "致命 %d 项", r->fatal_count);
            mk_label(row, buf, F_CN12, C_FATAL, 374, 22, 86, LV_TEXT_ALIGN_RIGHT);
        } else {
            mk_label(row, "无致命项", F_CN12, C_DIM, 374, 22, 86, LV_TEXT_ALIGN_RIGHT);
        }
    }
}

static void query_student_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    if (idx < 0 || idx >= s_q_stu_n) return;
    s_q_sel = idx;
    snprintf(s_q_sel_id, sizeof(s_q_sel_id), "%s", s_q_stu[idx].id);
    query_style_rows();
    query_show_student(idx);
}

static void query_reload(void)
{
    if (!s_q_list) return;
    lv_obj_clean(s_q_list);
    for (int i = 0; i < QUERY_MAX_STU; i++) s_q_rows[i] = NULL;
    s_q_stu_n = 0;
    if (storage_init(NULL) == 0) s_q_stu_n = storage_list_students(s_q_stu, QUERY_MAX_STU);

    char buf[96];
    if (s_q_badge) {
        snprintf(buf, sizeof(buf), "共 %d 人", s_q_stu_n);
        lv_label_set_text(s_q_badge, buf);
    }
    if (s_q_stu_n <= 0) {
        mk_label(s_q_list, "暂无学员档案\n请先在局域网管理页建档，\n或在登录页点「一键体验」",
                 F_CN14, C_MUTED, 4, 46, 200, LV_TEXT_ALIGN_CENTER);
        if (s_q_info) lv_label_set_text(s_q_info, "暂无学员档案");
        if (s_q_sum)  lv_label_set_text(s_q_sum, "");
        if (s_q_recs) lv_obj_clean(s_q_recs);
        return;
    }
    const char *cur_id = login_buf[0] ? login_buf : NULL;
    for (int i = 0; i < s_q_stu_n; i++) {
        storage_student_t *s = &s_q_stu[i];
        bool is_cur = (cur_id && strcmp(s->id, cur_id) == 0);
        lv_obj_t *row = q_row_new(s_q_list, 212, 56);
        mk_label(row, q_nn(s->name), F_CN16, C_TEXT, 10, 5, 124, LV_TEXT_ALIGN_LEFT);
        mk_label(row, q_nn(s->id), F_CN12, C_MUTED, 126, 10, 76, LV_TEXT_ALIGN_RIGHT);
        snprintf(buf, sizeof(buf), "%s%s · %s · %s",
                 is_cur ? "当前 · " : "",
                 q_nn(s->license_type), q_nn(s->status), q_nn(s->coach));
        lv_obj_t *l2 = mk_label(row, buf, F_CN12, is_cur ? C_OK : C_PRIMARY,
                                10, 30, 192, LV_TEXT_ALIGN_LEFT);
        lv_label_set_long_mode(l2, LV_LABEL_LONG_DOT);
        lv_obj_add_event_cb(row, query_student_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        s_q_rows[i] = row;
    }
    /* 默认定位：保持当前选中 → 跟随已登录/最近登录学员 → 第一位学员 */
    int sel = -1;
    if (s_q_sel_id[0]) {
        for (int i = 0; i < s_q_stu_n; i++)
            if (strcmp(s_q_stu[i].id, s_q_sel_id) == 0) { sel = i; break; }
    }
    if (sel < 0) {
        const char *pref = cur_id ? cur_id : s_last_login;
        if (pref[0]) {
            for (int i = 0; i < s_q_stu_n; i++)
                if (strcmp(s_q_stu[i].id, pref) == 0) { sel = i; break; }
        }
    }
    if (sel < 0) sel = 0;
    s_q_sel = sel;
    snprintf(s_q_sel_id, sizeof(s_q_sel_id), "%s", s_q_stu[sel].id);
    query_style_rows();
    query_show_student(s_q_sel);
}

static void query_refresh_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    query_reload();
}

static void query_back_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    if (s_query_from_subject) {
        /* 从科目页进来的，返回科目页（保持登录态） */
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_subject,
                              guider_ui.screen_carTrain_subject_del,
                              &s_query_scr_del,
                              setup_scr_screen_carTrain_subject,
                              LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, false, true);
        return;
    }
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_login,
                          true,
                          &s_query_scr_del,
                          setup_scr_screen_carTrain_login,
                          LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, false, true);
}

void setup_scr_screen_carTrain_query(lv_ui *ui)
{
    lv_obj_t *scr = mk_screen(ui, &s_query_scr, &s_query_scr_del);
    s_q_list = s_q_recs = s_q_info = s_q_sum = s_q_badge = NULL;
    s_q_sel = -1;
    s_q_sel_id[0] = '\0';   /* 每次进入按当前登录学员重新定位 */

    lv_obj_t *badge = NULL;
    lv_obj_t *hnum = mk_header(scr, "学员查询 · 档案与训练记录", "共 0 人", NULL, &badge);
    header_set_num(hnum);
    if (!login_buf[0]) lv_label_set_text(hnum, " 学员档案查询 ");
    s_q_badge = badge;

    /* —— 左卡：学员列表 —— */
    lv_obj_t *left = mk_card(scr, 20, 54, 244, 344);
    mk_label(left, "学员档案", F_CN16, C_PRIMARY, 10, 8, 110, LV_TEXT_ALIGN_LEFT);
    mk_label(left, "点选查看训练记录", F_CN12, C_DIM, 92, 12, 126, LV_TEXT_ALIGN_RIGHT);
    s_q_list = lv_obj_create(left);
    lv_obj_set_pos(s_q_list, 0, 38);
    lv_obj_set_size(s_q_list, 226, 294);
    lv_obj_set_style_bg_opa(s_q_list, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_q_list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(s_q_list, 4, LV_PART_MAIN);
    lv_obj_set_style_pad_row(s_q_list, 6, LV_PART_MAIN);
    lv_obj_set_flex_flow(s_q_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scrollbar_mode(s_q_list, LV_SCROLLBAR_MODE_AUTO);
    anim_reg(left);

    /* —— 右卡：档案摘要 + 历次训练记录 —— */
    lv_obj_t *right = mk_card(scr, 276, 54, 504, 344);
    s_q_info = mk_label(right, "--", F_CN14, C_TEXT, 10, 6, 470, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_line_space(s_q_info, 4, LV_PART_MAIN);
    s_q_sum = mk_label(right, "", F_CN12, C_PRIMARY, 10, 62, 470, LV_TEXT_ALIGN_LEFT);
    s_q_recs = lv_obj_create(right);
    lv_obj_set_pos(s_q_recs, 0, 86);
    lv_obj_set_size(s_q_recs, 486, 246);
    lv_obj_set_style_bg_opa(s_q_recs, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_q_recs, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(s_q_recs, 4, LV_PART_MAIN);
    lv_obj_set_style_pad_row(s_q_recs, 6, LV_PART_MAIN);
    lv_obj_set_flex_flow(s_q_recs, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scrollbar_mode(s_q_recs, LV_SCROLLBAR_MODE_AUTO);
    anim_reg(right);

    /* —— 底部操作 —— */
    lv_obj_t *back = mk_btn(scr, s_query_from_subject ? "返回科目" : "返回登录",
                            20, 404, 120, 42, C_DISABLED, ui_cn_font_n(16));
    lv_obj_add_event_cb(back, query_back_cb, LV_EVENT_CLICKED, ui);
    lv_obj_t *ref = mk_btn(scr, "刷新", 152, 404, 96, 42, C_BLUE, ui_cn_font_n(16));
    lv_obj_add_event_cb(ref, query_refresh_cb, LV_EVENT_CLICKED, ui);
    mk_label(scr, "训练记录按最新在前排列 · 可上下滑动查看全部", F_CN12, C_DIM,
             270, 418, 510, LV_TEXT_ALIGN_RIGHT);
    anim_reg(back);
    anim_reg(ref);

    query_reload();
    anim_play_in();
}

/* ================= 科目选择页 ================= */

static void subject_refresh_selection(void)
{
    for (int i = 0; i < 5; i++) {
        bool sel = (g_ui.selected_subject == i + 1);
        bool open = (i == 4);
        lv_obj_t *c = g_ui.subject_cards[i];
        if (!c) continue;
        lv_obj_set_style_bg_color(c, sel ? C_CARD2 : C_CARD, LV_PART_MAIN);
        lv_obj_set_style_border_color(c, sel ? C_PRIMARY : C_BORDER, LV_PART_MAIN);
        lv_obj_set_style_border_width(c, sel ? 3 : 1, LV_PART_MAIN);
        if (g_ui.subject_badges[i]) {
            lv_obj_set_style_text_color(g_ui.subject_badges[i],
                                        open ? (sel ? C_OK : C_PRIMARY) : C_DIM,
                                        LV_PART_MAIN);
        }
    }
}

static void subject_card_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    g_ui.selected_subject = idx + 1;
    subject_refresh_selection();
    if (idx != 4) {
        carTrain_ui_show_tip("该科目暂未开放，请选择「坡道定点停车与起步」", true);
    }
}

static void subject_enter_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    if (g_ui.selected_subject != 5) {
        carTrain_ui_show_tip("请先选择「坡道定点停车与起步」", true);
        return;
    }
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_slope,
                          guider_ui.screen_carTrain_slope_del,
                          &guider_ui.screen_carTrain_subject_del,
                          setup_scr_screen_carTrain_slope,
                          LV_SCR_LOAD_ANIM_OVER_LEFT, 200, 0, false, true);
}

static void subject_back_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_login,
                          guider_ui.screen_carTrain_login_del,
                          &guider_ui.screen_carTrain_subject_del,
                          setup_scr_screen_carTrain_login,
                          LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, false, true);
}

static void subject_query_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    s_query_from_subject = 1;
    query_page_open();
}

void setup_scr_screen_carTrain_subject(lv_ui *ui)
{
    lv_obj_t *scr = mk_screen(ui, &ui->screen_carTrain_subject,
                              &ui->screen_carTrain_subject_del);
    header_set_num(mk_header(scr, "选择训练科目", "科目二",
                             &ui->screen_carTrain_subject_label_num, NULL));

    const char *names[5] = {"倒车入库", "侧方停车", "直角转弯",
                            "曲线行驶", "坡道定点停车与起步"};
    const char *imgs[5]  = {"sub_reverse", "sub_parallel", "sub_angle",
                            "sub_curve", "sub_hill"};
    static const int pos[5][2] = {
        { 20,  60}, {282,  60}, {544,  60},
        {146, 226}, {418, 226}
    };
    for (int i = 0; i < 5; i++) {
        lv_obj_t *c = mk_card(scr, pos[i][0], pos[i][1], 236, 156);
        g_ui.subject_cards[i] = c;
        lv_obj_set_style_pad_all(c, 0, LV_PART_MAIN);
        mk_img(c, imgs[i], 216, 96, 10, 6);
        mk_label(c, names[i], (i == 4) ? F_CN18 : F_CN16,
                 (i == 4) ? C_TEXT : C_MUTED, 8, 104, 220, LV_TEXT_ALIGN_CENTER);
        g_ui.subject_badges[i] =
            mk_label(c, (i == 4) ? "● 当前开放" : "○ 暂未开放",
                     F_CN12, C_DIM, 8, 127, 220, LV_TEXT_ALIGN_CENTER);
        lv_obj_add_flag(c, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(c, subject_card_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        anim_reg(c);
    }

    lv_obj_t *hint = mk_label(scr, "点卡片选科目 · 仅「坡道」接入 CAN 数据",
                              F_CN12, C_MUTED, 318, 404, 320, LV_TEXT_ALIGN_CENTER);
    anim_reg(hint);

    ui->screen_carTrain_subject_btn_back =
        mk_btn(scr, "返回登录", 20, 392, 130, 40, C_DISABLED, ui_cn_font_n(16));
    /* 登录后也能直接看档案与历次记录：默认定位到当前登录学员 */
    lv_obj_t *qbtn = mk_btn(scr, "档案 · 记录", 176, 392, 132, 40, C_BLUE, ui_cn_font_n(16));
    lv_obj_add_event_cb(qbtn, subject_query_cb, LV_EVENT_CLICKED, ui);
    anim_reg(qbtn);
    ui->screen_carTrain_subject_btn_start =
        mk_btn(scr, "进入训练", 650, 392, 130, 40, C_PRIMARY, ui_cn_font_n(16));
    lv_obj_add_event_cb(ui->screen_carTrain_subject_btn_back,
                        subject_back_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_subject_btn_start,
                        subject_enter_cb, LV_EVENT_CLICKED, ui);
    anim_reg(ui->screen_carTrain_subject_btn_back);
    anim_reg(ui->screen_carTrain_subject_btn_start);

    g_ui.selected_subject = 5;
    subject_refresh_selection();
    anim_play_in();
}

/* ================= 学员档案弹窗（点顶部栏「姓名 · 学号」打开） ================= */

static const char *nn(const char *s)
{
    return (s && s[0]) ? s : "--";
}

static void student_popup_close_cb(lv_event_t *e)
{
    (void)e;
    if (g_ui.student_popup && lv_obj_is_valid(g_ui.student_popup)) {
        lv_obj_del(g_ui.student_popup);
    }
    g_ui.student_popup = NULL;
}

static void student_popup_show(void)
{
    if (g_ui.student_popup && lv_obj_is_valid(g_ui.student_popup)) {
        student_popup_close_cb(NULL);   /* 再点一次即收起 */
        return;
    }
    if (!login_buf[0]) return;
    lv_obj_t *scr = lv_scr_act();
    if (!scr) return;

    lv_obj_t *mask = lv_obj_create(scr);
    lv_obj_set_size(mask, 800, 480);
    lv_obj_set_style_bg_color(mask, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(mask, 160, LV_PART_MAIN);
    lv_obj_set_style_border_width(mask, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(mask, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(mask, 0, LV_PART_MAIN);
    lv_obj_clear_flag(mask, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(mask, student_popup_close_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *card = mk_card(mask, 190, 44, 420, 392);
    lv_obj_set_style_border_color(card, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 2, LV_PART_MAIN);
    mk_label(card, "学员档案", F_CN20, C_PRIMARY, 20, 10, 380, LV_TEXT_ALIGN_CENTER);

    char txt[1024];
    if (ui_load_student()) {
        storage_summary_t sum;
        storage_get_summary(g_ui.stu.id, &sum);
        char rate[16];
        if (sum.total_sessions > 0) snprintf(rate, sizeof(rate), "%.1f%%", sum.pass_rate * 100.0f);
        else snprintf(rate, sizeof(rate), "--");
        snprintf(txt, sizeof(txt),
                 "学员编号：%s\n"
                 "姓    名：%s        性别：%s\n"
                 "学员状态：%s\n"
                 "手机号码：%s\n"
                 "报考车型：%s        带教教练：%s\n"
                 "报名日期：%s        当前科目：%s\n"
                 "备    注：%s\n"
                 "【训练统计】\n"
                 "训练 %d 次 · 合格 %d 次 · 合格率 %s\n"
                 "最近训练：%s",
                 nn(g_ui.stu.id), nn(g_ui.stu.name), nn(g_ui.stu.gender),
                 nn(g_ui.stu.status), nn(g_ui.stu.phone),
                 nn(g_ui.stu.license_type), nn(g_ui.stu.coach),
                 nn(g_ui.stu.enroll_date), nn(g_ui.stu.subject_stage),
                 nn(g_ui.stu.remark),
                 sum.total_sessions, sum.passed_sessions, rate,
                 nn(sum.last_training));
    } else {
        snprintf(txt, sizeof(txt),
                 "未查询到学员档案（学号 %s）\n请先在管理端为学员建档，\n或点登录页「一键体验」使用示例学员。",
                 login_buf);
    }
    lv_obj_t *body = mk_label(card, txt, F_CN14, C_TEXT, 20, 46, 380, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_line_space(body, 6, LV_PART_MAIN);

    lv_obj_t *btn = mk_btn(card, "关闭", 160, 342, 100, 36, C_PRIMARY, ui_cn_font_n(16));
    lv_obj_add_event_cb(btn, student_popup_close_cb, LV_EVENT_CLICKED, NULL);

    g_ui.student_popup = mask;
    lv_obj_move_foreground(mask);
    slide_fade_in(card);
}

/* ================= 规则弹窗（训练页） ================= */

static void rules_popup_close_cb(lv_event_t *e)
{
    (void)e;
    if (g_ui.slope_rules_popup && lv_obj_is_valid(g_ui.slope_rules_popup)) {
        lv_obj_del(g_ui.slope_rules_popup);
    }
    g_ui.slope_rules_popup = NULL;
}

static void slope_show_rules(lv_ui *ui)
{
    if (g_ui.slope_rules_popup && lv_obj_is_valid(g_ui.slope_rules_popup)) {
        rules_popup_close_cb(NULL);
        return;
    }
    (void)ui;
    lv_obj_t *scr = lv_scr_act();
    lv_obj_t *mask = lv_obj_create(scr);
    lv_obj_set_size(mask, 800, 480);
    lv_obj_set_style_bg_color(mask, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(mask, 160, LV_PART_MAIN);
    lv_obj_set_style_border_width(mask, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(mask, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(mask, rules_popup_close_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *card = mk_card(mask, 160, 45, 480, 390);
    mk_label(card, "坡道定点停车与起步 · 扣分细则", F_CN20, C_PRIMARY,
             0, 4, 460, LV_TEXT_ALIGN_CENTER);

    lv_obj_t *list = lv_obj_create(card);
    lv_obj_set_pos(list, 10, 44);
    lv_obj_set_size(list, 440, 280);
    lv_obj_set_style_bg_color(list, C_BG, LV_PART_MAIN);
    lv_obj_set_style_border_width(list, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(list, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(list, 6, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);

    mk_label(list,
             "R01  未系安全带 → 不合格\n"
             "R02  车门未关好 → 不合格\n"
             "R03  前保险杠超出 50cm → 不合格\n"
             "R04  前保险杠偏差 ≤50cm → 扣10分\n"
             "R05  右边距 >50cm → 不合格\n"
             "R06  右边距 30~50cm → 扣10分\n"
             "R07  后溜 >30cm → 不合格\n"
             "R08  后溜 ≤30cm → 扣10分\n"
             "R09  起步超时 30秒 → 不合格\n"
             "R10  停车未拉手刹 → 扣10分\n"
             "R11  起步未开左转向灯 → 扣10分\n"
             "R12  转向灯不足 3秒 → 扣10分\n"
             "R13  熄火 → 扣10分\n"
             "R14  压道路边缘实线 → 不合格\n"
             "R15  停车未挂空挡 → 扣10分\n"
             "R16  起步档位不正确 → 扣10分",
             ui_cn_font_n(14), C_TEXT, 4, 4, 420, LV_TEXT_ALIGN_LEFT);

    lv_obj_t *btn = mk_btn(card, "关闭", 190, 336, 100, 38, C_PRIMARY, ui_cn_font_n(16));
    lv_obj_add_event_cb(btn, rules_popup_close_cb, LV_EVENT_CLICKED, NULL);
    g_ui.slope_rules_popup = mask;
    lv_obj_move_foreground(mask);
    slide_fade_in(card);
}

/* ================= 传感器演示弹窗（UWB / MPU6050 / CAM，每通道独立选择 模拟 / 实时） ================= */

static lv_obj_t *s_demo_mask = NULL;
static lv_obj_t *s_demo_page[3] = {NULL, NULL, NULL};
static lv_obj_t *s_demo_tab[3] = {NULL, NULL, NULL};
static lv_obj_t *s_demo_ch_btn[3] = {NULL, NULL, NULL};   /* 每页自己的「数据源：模拟/实时」切换按钮 */
static lv_obj_t *s_demo_lbl_uwb = NULL;
static lv_obj_t *s_demo_lbl_pitch = NULL;
static lv_obj_t *s_demo_lbl_roll = NULL;
static lv_obj_t *s_demo_lbl_right = NULL;
static lv_obj_t *s_demo_lbl_phase = NULL;
static lv_obj_t *s_demo_lbl_camstate = NULL;
static lv_obj_t *s_demo_lbl_vision = NULL;
static lv_obj_t *s_demo_lbl_alt[3] = {NULL, NULL, NULL};  /* 另一数据源读数（模拟↔实时 对照） */
static lv_obj_t *s_demo_bar_uwb = NULL;
static lv_obj_t *s_demo_bar_pitch = NULL;
static lv_obj_t *s_demo_cam_canvas = NULL;
static lv_timer_t *s_demo_timer = NULL;
static int s_demo_cur = 0;
static int s_demo_tick = 0;
static bool s_demo_cam_owned = false;   /* 摄像头预览是否由演示弹窗临时点亮 */
/* 弹窗 CAM 页预览缓冲：320x240 RGB565（从 640x480 采集帧下采样） */
static lv_color_t s_demo_cam_buf[320 * 240];

/* —— 板载图片测试（绕过摄像头：选板载原图 → vision_service --image 现场识别） —— */
#define DEMO_IMG_MAX 24
#define DEMO_IMG_DIR1 "/home/debian/CarLvgl/cam_images"
#define DEMO_IMG_DIR2 "/mnt/LVGL/CarLvgl/cam_vertical/images"
static lv_obj_t *s_demo_btn_imgsrc = NULL;
static lv_obj_t *s_demo_lbl_imgname = NULL;
static lv_obj_t *s_demo_lbl_imghint = NULL;
static bool s_demo_img_mode = false;
static int  s_demo_img_idx = 0;
static int  s_demo_img_count = 0;
static char s_demo_img_files[DEMO_IMG_MAX][128];
static bool s_demo_img_res_valid = false;
static float s_demo_img_margin = 0.0f;
static int  s_demo_img_x1 = 0, s_demo_img_y1 = 0, s_demo_img_x2 = 0, s_demo_img_y2 = 0;
static int  s_demo_img_xr = 320, s_demo_img_yr = 240, s_demo_img_proc = 0;
static char s_demo_img_shown[160] = "";   /* 当前 canvas 上显示的是哪张图 */

/* 刷新某通道切换按钮的外观：模拟=绿色高亮，实时=深色 */
static void demo_refresh_ch_btn(int ch)
{
    lv_obj_t *b = s_demo_ch_btn[ch];
    if (!b) return;
    bool sim = sim_sensor_ch_sim((sim_ch_t)ch);
    lv_obj_set_style_bg_color(b, sim ? C_OK : C_CARD2, LV_PART_MAIN);
    lv_obj_t *lbl = lv_obj_get_child(b, 0);
    if (lbl) {
        lv_label_set_text(lbl, sim ? "数据源：模拟" : "数据源：实时传感器");
        lv_obj_set_style_text_color(lbl, sim ? lv_color_hex(0x06202A) : C_TEXT, LV_PART_MAIN);
    }
}

static void demo_ch_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    int ch = (int)(intptr_t)lv_event_get_user_data(e);
    sim_sensor_set_ch_sim((sim_ch_t)ch, !sim_sensor_ch_sim((sim_ch_t)ch));
    demo_refresh_ch_btn(ch);
}

static void demo_select_tab(int idx)
{
    if (idx < 0 || idx > 2) return;

    /* 离开 CAM 页签：若摄像头是演示弹窗临时点亮的，释放掉（训练中则保留） */
    if (s_demo_cur == 2 && idx != 2 && s_demo_cam_owned) {
        carTrain_camera_preview_stop();
        s_demo_cam_owned = false;
    }

    s_demo_cur = idx;
    for (int i = 0; i < 3; i++) {
        if (s_demo_page[i]) {
            if (i == idx) lv_obj_clear_flag(s_demo_page[i], LV_OBJ_FLAG_HIDDEN);
            else          lv_obj_add_flag(s_demo_page[i], LV_OBJ_FLAG_HIDDEN);
        }
        lv_obj_t *b = s_demo_tab[i];
        if (b) {
            int sel = (i == idx);
            lv_obj_set_style_bg_color(b, sel ? C_PRIMARY : C_CARD2, LV_PART_MAIN);
            lv_obj_t *lbl = lv_obj_get_child(b, 0);
            if (lbl)
                lv_obj_set_style_text_color(lbl, sel ? lv_color_hex(0x06202A) : C_TEXT,
                                            LV_PART_MAIN);
        }
    }

    /* 进入 CAM 页签：未开始训练时也能照亮摄像头（camera_service 进入本页时已拉起）；
     * 板载图片模式下不点亮摄像头（绕过 camera 直接对图片文件识别） */
    if (idx == 2 && !s_demo_cam_owned && !s_demo_img_mode) {
        s_demo_cam_owned = true;
        carTrain_camera_preview_start();
    }
}

static void demo_tab_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    demo_select_tab((int)(intptr_t)lv_event_get_user_data(e));
}

static void demo_close_cb(lv_event_t *e)
{
    (void)e;
    if (s_demo_mask && lv_obj_is_valid(s_demo_mask)) lv_obj_del(s_demo_mask);
}

/* mask 被删除（点关闭 or 页面整体销毁）时清理定时器、摄像头预览与全部悬空指针 */
static void demo_mask_delete_cb(lv_event_t *e)
{
    (void)e;
    if (s_demo_cam_owned) {
        carTrain_camera_preview_stop();
        s_demo_cam_owned = false;
    }
    if (s_demo_timer) { lv_timer_del(s_demo_timer); s_demo_timer = NULL; }
    s_demo_mask = NULL;
    s_demo_cam_canvas = NULL;
    for (int i = 0; i < 3; i++) {
        s_demo_page[i] = NULL; s_demo_tab[i] = NULL; s_demo_ch_btn[i] = NULL;
        s_demo_lbl_alt[i] = NULL;
    }
    s_demo_lbl_uwb = s_demo_lbl_pitch = s_demo_lbl_roll = NULL;
    s_demo_lbl_right = s_demo_lbl_phase = s_demo_lbl_camstate = NULL;
    s_demo_lbl_vision = NULL;
    s_demo_bar_uwb = s_demo_bar_pitch = NULL;
    s_demo_btn_imgsrc = NULL;
    s_demo_lbl_imgname = NULL;
    s_demo_lbl_imghint = NULL;
    s_demo_img_mode = false;
    s_demo_img_shown[0] = 0;
}

/* LVGL v8 自带 sprintf 默认不开浮点格式化(LV_SPRINTF_USE_FLOAT=0)，
 * 演示弹窗所有含 %.0f/%.1f 的文本先用标准 vsnprintf 再 lv_label_set_text */
static void demo_setf(lv_obj_t *lbl, const char *fmt, ...)
{
    if (!lbl) return;
    char buf[96];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    lv_label_set_text(lbl, buf);
}

/* ================= 演示弹窗 CAM 页：板载图片测试（绕过摄像头） ================= */

static void demo_cam_overlay(int x1, int y1, int x2, int y2, int xr, int yr, int x0)
{
    /* 老版叠加风格：绿=识别边线；黄=车身参考列（对齐车的固定竖线）；红=参考行上的车边距（横线） */
    if (!s_demo_cam_canvas) return;
    lv_draw_line_dsc_t ld;
    lv_draw_line_dsc_init(&ld);
    ld.width = 2;
    ld.color = lv_color_hex(0x22E36B);
    lv_point_t pl[2] = {{ (lv_coord_t)(x1 / 2), (lv_coord_t)(y1 / 2) },
                        { (lv_coord_t)(x2 / 2), (lv_coord_t)(y2 / 2) }};
    lv_canvas_draw_line(s_demo_cam_canvas, pl, 2, &ld);

    ld.width = 1;
    ld.color = lv_color_hex(0xFFD43B);
    lv_point_t p0[2] = {{ (lv_coord_t)(x0 / 2), 0 },
                        { (lv_coord_t)(x0 / 2), 239 }};
    lv_canvas_draw_line(s_demo_cam_canvas, p0, 2, &ld);

    ld.width = 2;
    ld.color = lv_color_hex(0xFF5252);
    lv_point_t pr[2] = {{ (lv_coord_t)(x0 / 2), (lv_coord_t)(yr / 2) },
                        { (lv_coord_t)(xr / 2), (lv_coord_t)(yr / 2) }};
    lv_canvas_draw_line(s_demo_cam_canvas, pr, 2, &ld);
    lv_obj_invalidate(s_demo_cam_canvas);
}

static bool demo_img_ext_ok(const char *n)
{
    const char *dot = strrchr(n, '.');
    if (!dot) return false;
    return !strcasecmp(dot, ".jpg") || !strcasecmp(dot, ".jpeg") || !strcasecmp(dot, ".png");
}

static int demo_scan_images(void)
{
    s_demo_img_count = 0;
    const char *dirs[2] = { DEMO_IMG_DIR1, DEMO_IMG_DIR2 };
    for (int d = 0; d < 2 && s_demo_img_count == 0; d++) {
        DIR *dp = opendir(dirs[d]);
        if (!dp) continue;
        struct dirent *de;
        while ((de = readdir(dp)) != NULL && s_demo_img_count < DEMO_IMG_MAX) {
            if (de->d_name[0] == '.') continue;
            if (!demo_img_ext_ok(de->d_name)) continue;
            snprintf(s_demo_img_files[s_demo_img_count], sizeof(s_demo_img_files[0]),
                     "%s/%s", dirs[d], de->d_name);
            s_demo_img_count++;
        }
        closedir(dp);
    }
    /* 按路径(文件名)升序插入排序 */
    for (int i = 1; i < s_demo_img_count; i++) {
        char key[128];
        snprintf(key, sizeof(key), "%s", s_demo_img_files[i]);
        int j = i - 1;
        while (j >= 0 && strcmp(s_demo_img_files[j], key) > 0) {
            snprintf(s_demo_img_files[j + 1], sizeof(s_demo_img_files[0]), "%s", s_demo_img_files[j]);
            j--;
        }
        snprintf(s_demo_img_files[j + 1], sizeof(s_demo_img_files[0]), "%s", key);
    }
    return s_demo_img_count;
}

static void demo_parse_report(const char *path)
{
    s_demo_img_res_valid = false;
    s_demo_img_margin = 0.0f;
    s_demo_img_x1 = s_demo_img_y1 = s_demo_img_x2 = s_demo_img_y2 = 0;
    s_demo_img_xr = 320; s_demo_img_yr = 240; s_demo_img_proc = 0;
    FILE *fp = fopen(path, "r");
    if (!fp) return;
    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        char k[32];
        double v = 0;
        if (sscanf(line, "%31[^=]=%lf", k, &v) == 2) {
            if (!strcmp(k, "valid")) s_demo_img_res_valid = (v != 0);
            else if (!strcmp(k, "margin_cm")) s_demo_img_margin = (float)v;
            else if (!strcmp(k, "x1")) s_demo_img_x1 = (int)v;
            else if (!strcmp(k, "y1")) s_demo_img_y1 = (int)v;
            else if (!strcmp(k, "x2")) s_demo_img_x2 = (int)v;
            else if (!strcmp(k, "y2")) s_demo_img_y2 = (int)v;
            else if (!strcmp(k, "xr")) s_demo_img_xr = (int)v;
            else if (!strcmp(k, "yr")) s_demo_img_yr = (int)v;
            else if (!strcmp(k, "proc_ms")) s_demo_img_proc = (int)v;
        }
    }
    fclose(fp);
}

static const char *demo_img_basename(int idx)
{
    if (idx < 0 || idx >= s_demo_img_count) return "";
    const char *p = strrchr(s_demo_img_files[idx], '/');
    return p ? p + 1 : s_demo_img_files[idx];
}

static void demo_img_refresh_name(void)
{
    if (!s_demo_lbl_imgname) return;
    if (s_demo_img_count <= 0) {
        lv_label_set_text(s_demo_lbl_imgname, "未找到板载图片（/home/debian/CarLvgl/cam_images）");
        return;
    }
    char buf[128];
    snprintf(buf, sizeof(buf), "板载原图 %d/%d：%s", s_demo_img_idx + 1, s_demo_img_count,
             demo_img_basename(s_demo_img_idx));
    lv_label_set_text(s_demo_lbl_imgname, buf);
}

/* 对选中的板载原图跑一次 vision_service --image：返回 320x240 RGB565 原图 + 结果文件 */
static void demo_run_image(int idx)
{
    if (s_demo_img_count <= 0) return;
    if (idx < 0) idx = s_demo_img_count - 1;
    if (idx >= s_demo_img_count) idx = 0;
    s_demo_img_idx = idx;
    const char *path = s_demo_img_files[idx];
    const char *bn = demo_img_basename(idx);

    if (s_demo_lbl_camstate) lv_label_set_text(s_demo_lbl_camstate, "板载图片识别中…");
    if (s_demo_lbl_vision) lv_label_set_text(s_demo_lbl_vision, "正在运行 vision_service --image ...");
    demo_img_refresh_name();
    lv_refr_now(NULL);

    char cmd[512];
    snprintf(cmd, sizeof(cmd),
             "/home/debian/CarLvgl/vision_service --image '%s' --raw565 /tmp/ct_img.raw "
             "--report /tmp/ct_img.rep > /tmp/ct_img.log 2>&1",
             path);
    int rc = system(cmd);
    (void)rc;
    demo_parse_report("/tmp/ct_img.rep");

    bool loaded = false;
    FILE *fr = fopen("/tmp/ct_img.raw", "rb");
    if (fr) {
        size_t got = fread(s_demo_cam_buf, 1, sizeof(s_demo_cam_buf), fr);
        fclose(fr);
        if (got == sizeof(s_demo_cam_buf)) loaded = true;
    }
    if (loaded) {
        snprintf(s_demo_img_shown, sizeof(s_demo_img_shown), "%s", bn);
        if (s_demo_img_res_valid)
            demo_cam_overlay(s_demo_img_x1, s_demo_img_y1, s_demo_img_x2, s_demo_img_y2,
                             s_demo_img_xr, s_demo_img_yr, 320);
        else if (s_demo_cam_canvas)
            lv_obj_invalidate(s_demo_cam_canvas);
    } else {
        s_demo_img_shown[0] = 0;
    }
    if (s_demo_lbl_camstate) {
        char buf[200];
        snprintf(buf, sizeof(buf), "板载图片 %d/%d：%s（绕过摄像头）",
                 s_demo_img_idx + 1, s_demo_img_count, bn);
        lv_label_set_text(s_demo_lbl_camstate, buf);
    }
    if (s_demo_lbl_imgname) {
        char buf[160];
        if (!loaded)
            snprintf(buf, sizeof(buf), "图片处理失败（检查 vision_service 与图片路径）");
        else
            snprintf(buf, sizeof(buf), "已识别：%s（%s）", bn,
                     s_demo_img_res_valid ? "检到边线" : "未检到边线");
        lv_label_set_text(s_demo_lbl_imgname, buf);
    }
}

static void demo_set_img_mode(bool on)
{
    if (on && s_demo_img_count <= 0) demo_scan_images();
    if (on && s_demo_img_count <= 0) {
        s_demo_img_mode = false;
        if (s_demo_lbl_imgname)
            lv_label_set_text(s_demo_lbl_imgname, "未找到板载图片（/home/debian/CarLvgl/cam_images）");
        return;
    }
    s_demo_img_mode = on;
    if (s_demo_btn_imgsrc) {
        lv_obj_t *lbl = lv_obj_get_child(s_demo_btn_imgsrc, 0);
        if (lbl) lv_label_set_text(lbl, on ? "图片来源：板载图片" : "图片来源：摄像头");
        lv_obj_set_style_bg_color(s_demo_btn_imgsrc, on ? C_PRIMARY : C_CARD2, LV_PART_MAIN);
        if (lbl) lv_obj_set_style_text_color(lbl, on ? lv_color_hex(0x06202A) : C_TEXT, LV_PART_MAIN);
    }
    if (s_demo_lbl_imghint) {
        if (on)
            lv_label_set_text(s_demo_lbl_imghint,
                "绕过摄像头：对板载原图运行 vision_service --image 现场识别\n适合答辩演示 / 无相机时验证识别与测距链路");
        else
            lv_label_set_text(s_demo_lbl_imghint,
                "实时模式：摄像头 640×480 → 亮脊检测 → 地面投影测距\n点「图片来源」切板载原图，可绕过摄像头测试");
    }
    if (on) {
        /* 绕过摄像头：停掉演示弹窗临时点亮的预览；图片测试固定走“实时识别结果”通道 */
        if (s_demo_cam_owned) {
            carTrain_camera_preview_stop();
            s_demo_cam_owned = false;
        }
        if (sim_sensor_ch_sim(SIM_CH_CAM)) {
            sim_sensor_set_ch_sim(SIM_CH_CAM, false);
            demo_refresh_ch_btn(SIM_CH_CAM);
        }
        if (s_demo_img_idx >= s_demo_img_count) s_demo_img_idx = 0;
        demo_run_image(s_demo_img_idx);
    } else {
        /* 切回摄像头实时画面 */
        memset(s_demo_cam_buf, 0, sizeof(s_demo_cam_buf));
        s_demo_img_shown[0] = 0;
        if (s_demo_cam_canvas) lv_obj_invalidate(s_demo_cam_canvas);
        if (s_demo_lbl_imgname)
            lv_label_set_text(s_demo_lbl_imgname, "当前：摄像头实时画面（点「图片来源」可切板载原图）");
        if (s_demo_lbl_camstate) lv_label_set_text(s_demo_lbl_camstate, "摄像头启动中…（首次初始化约 2 秒）");
        if (!carTrain_camera_is_running()) {
            s_demo_cam_owned = true;
            carTrain_camera_preview_start();
        }
    }
}

static void demo_imgsrc_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    demo_set_img_mode(!s_demo_img_mode);
}

static void demo_img_step_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    int d = (int)(intptr_t)lv_event_get_user_data(e);
    if (!s_demo_img_mode) demo_set_img_mode(true);
    if (!s_demo_img_mode) return;
    if (s_demo_img_count <= 0) demo_scan_images();
    if (s_demo_img_count <= 0) return;
    demo_run_image(s_demo_img_idx + d);
}

static void demo_timer_cb(lv_timer_t *t)
{
    (void)t;

    /* 实时传感器数据：uwb/mpu6050/obd2 服务随程序启动常驻采集，随时可读（无需先开始训练） */
    Fusion_Data_t d;
    memset(&d, 0, sizeof(d));
    sensor_fusion_get_data(&d);

    /* 模拟数据（30 秒周期演示曲线，三个通道同一条时间轴） */
    float s_front = 0, s_pitch = 0, s_roll = 0, s_right = 0;
    sim_sensor_sample(&s_front, &s_pitch, &s_roll, &s_right);

    /* —— 页 1：UWB 测距 —— */
    {
        bool sim = sim_sensor_ch_sim(SIM_CH_UWB);
        bool ok  = sim || d.uwb_valid;
        float v  = sim ? s_front : d.distance_cm;
        if (s_demo_lbl_uwb) {
            if (ok) demo_setf(s_demo_lbl_uwb, "%.0f", v);
            else    lv_label_set_text(s_demo_lbl_uwb, "--");
        }
        if (s_demo_bar_uwb)
            lv_bar_set_value(s_demo_bar_uwb, ok ? (int32_t)(v + 0.5f) : 0, LV_ANIM_OFF);
        if (s_demo_lbl_phase) {
            if (sim)                 lv_label_set_text_fmt(s_demo_lbl_phase, "模拟阶段：%s", sim_sensor_phase_name());
            else if (d.uwb_valid)    lv_label_set_text(s_demo_lbl_phase, "实时 UWB 读数（传感器在线）");
            else                     lv_label_set_text(s_demo_lbl_phase, "UWB 未上线：检查模块/串口");
        }
        if (s_demo_lbl_alt[0]) {
            if (sim) {
                if (d.uwb_valid) demo_setf(s_demo_lbl_alt[0], "实时传感器读数：%.0f cm", d.distance_cm);
                else             lv_label_set_text(s_demo_lbl_alt[0], "实时传感器读数：--（UWB 未上线）");
            } else {
                demo_setf(s_demo_lbl_alt[0], "模拟演示值：%.0f cm（%s）", s_front, sim_sensor_phase_name());
            }
        }
    }

    /* —— 页 2：MPU6050 姿态 —— */
    {
        bool sim = sim_sensor_ch_sim(SIM_CH_MPU);
        bool ok  = sim || d.mpu6050_valid;
        float p  = sim ? s_pitch : d.pitch_deg;
        float r  = sim ? s_roll  : d.roll_deg;
        if (s_demo_lbl_pitch) {
            if (ok) demo_setf(s_demo_lbl_pitch, "%.0f", p);
            else    lv_label_set_text(s_demo_lbl_pitch, "--");
        }
        if (s_demo_bar_pitch) {
            int32_t bv = ok ? (int32_t)(p * 10.0f + (p >= 0 ? 0.5f : -0.5f)) : 0;
            lv_bar_set_value(s_demo_bar_pitch, bv, LV_ANIM_OFF);
        }
        if (s_demo_lbl_roll) {
            if (ok) demo_setf(s_demo_lbl_roll, "横滚 roll：%.1f°", r);
            else    lv_label_set_text(s_demo_lbl_roll, "横滚 roll：--（MPU6050 离线）");
        }
        if (s_demo_lbl_alt[1]) {
            if (sim) {
                if (d.mpu6050_valid) demo_setf(s_demo_lbl_alt[1], "实时传感器读数：pitch %.1f° / roll %.1f°", d.pitch_deg, d.roll_deg);
                else                 lv_label_set_text(s_demo_lbl_alt[1], "实时传感器读数：--（MPU6050 离线）");
            } else {
                demo_setf(s_demo_lbl_alt[1], "模拟演示值：pitch %.1f° / roll %.1f°", s_pitch, s_roll);
            }
        }
    }

    /* —— 页 3：CAM 车边距 —— */
    {
        bool sim = sim_sensor_ch_sim(SIM_CH_CAM);
        bool img = s_demo_img_mode;
        vision_result_t vr;
        memset(&vr, 0, sizeof(vr));
        bool vok_live = (!img && ipc_vision_get(&vr) == 0 && vr.valid && vr.age_ms >= 0 && vr.age_ms < 2000);
        bool vok = img ? s_demo_img_res_valid : vok_live;
        bool ok  = sim || vok;
        float v  = sim ? s_right : (vok ? (img ? s_demo_img_margin : vr.margin_cm) : 0.0f);
        if (s_demo_lbl_right) {
            if (ok) demo_setf(s_demo_lbl_right, "%.0f", v);
            else    lv_label_set_text(s_demo_lbl_right, "--");
        }
        if (s_demo_lbl_vision) {
            if (sim) {
                lv_label_set_text(s_demo_lbl_vision, "模拟演示值（切「实时」看 OpenCV 识别）");
            } else if (img) {
                if (vok) demo_setf(s_demo_lbl_vision, "图片检测：边线 xr=%d@y%d（%dms）",
                                   s_demo_img_xr, s_demo_img_yr, s_demo_img_proc);
                else     lv_label_set_text(s_demo_lbl_vision, "图片检测：未识别到边线");
            } else if (vok_live) {
                demo_setf(s_demo_lbl_vision, "OpenCV：边线 xr=%d@y%d（%.0fms）", vr.xr, vr.yr, (double)vr.proc_ms);
            } else {
                lv_label_set_text(s_demo_lbl_vision, "未识别到边线（把边线照片对准镜头）");
            }
        }
        if (s_demo_lbl_alt[2]) {
            if (img) {
                if (sim) {
                    if (vok) demo_setf(s_demo_lbl_alt[2], "板载图片识别：%.0f cm", (double)s_demo_img_margin);
                    else     lv_label_set_text(s_demo_lbl_alt[2], "板载图片识别：未识别到边线");
                } else {
                    demo_setf(s_demo_lbl_alt[2], "模拟演示值：%.0f cm", s_right);
                }
            } else if (sim) {
                if (vok_live) demo_setf(s_demo_lbl_alt[2], "实时识别车边距：%.0f cm", (double)vr.margin_cm);
                else          lv_label_set_text(s_demo_lbl_alt[2], "实时识别：未识别到边线");
            } else {
                demo_setf(s_demo_lbl_alt[2], "模拟演示值：%.0f cm", s_right);
            }
        }

        s_demo_tick++;
        if (s_demo_cur == 2) {
            if (img) {
                /* 板载图片：画面已在 demo_run_image 写入 canvas 并叠加，无需每帧刷新 */
                if (s_demo_lbl_camstate && (s_demo_tick % 10) == 0) {
                    char buf[200];
                    snprintf(buf, sizeof(buf), "板载图片 %d/%d：%s（绕过摄像头）",
                             s_demo_img_idx + 1, s_demo_img_count, demo_img_basename(s_demo_img_idx));
                    lv_label_set_text(s_demo_lbl_camstate, buf);
                }
            } else if (!carTrain_camera_is_running()) {
                /* 摄像头服务首次 V4L2 初始化需 2s+：每秒重试点亮 */
                if (s_demo_cam_owned && (s_demo_tick % 20) == 0)
                    carTrain_camera_preview_start();
                if (s_demo_lbl_camstate && (s_demo_tick % 20) == 0)
                    lv_label_set_text(s_demo_lbl_camstate, "摄像头启动中…（首次初始化约 2 秒）");
            } else if (s_demo_cam_canvas && (s_demo_tick % 4) == 0) {
                if (ipc_camera_get_frame_downscaled((uint8_t *)s_demo_cam_buf, 320, 240) == 0) {
                    /* 画面叠加识别结果：绿=识别到的边线；红点=参考行上的交点（车边距由单目地面投影算） */
                    if (vok_live) {
                        demo_cam_overlay(vr.x1, vr.y1, vr.x2, vr.y2, vr.xr, vr.yr, vr.x0);
                    } else {
                        lv_obj_invalidate(s_demo_cam_canvas);
                    }
                }
                if (s_demo_lbl_camstate)
                    lv_label_set_text(s_demo_lbl_camstate, "实时画面 640×480 → 320×240");
            }
        }
    }
}

static void demo_popup_show(void)
{
    if (s_demo_mask && lv_obj_is_valid(s_demo_mask)) { lv_obj_del(s_demo_mask); return; }
    lv_obj_t *scr = lv_scr_act();
    if (!scr) return;

    lv_obj_t *mask = lv_obj_create(scr);
    lv_obj_set_size(mask, 800, 480);
    lv_obj_set_pos(mask, 0, 0);
    lv_obj_set_style_bg_color(mask, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(mask, 160, LV_PART_MAIN);
    lv_obj_set_style_border_width(mask, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(mask, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(mask, 0, LV_PART_MAIN);
    lv_obj_clear_flag(mask, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(mask, demo_mask_delete_cb, LV_EVENT_DELETE, NULL);
    s_demo_mask = mask;
    s_demo_tick = 0;
    s_demo_cur  = 0;

    lv_obj_t *card = mk_card(mask, 30, 16, 740, 448);
    lv_obj_set_style_border_color(card, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 2, LV_PART_MAIN);
    mk_label(card, "传感器演示", F_CN20, C_PRIMARY, 24, 10, 160, LV_TEXT_ALIGN_LEFT);

    lv_obj_t *cl = mk_btn(card, "关闭", 632, 10, 84, 32, C_DISABLED, ui_cn_font_n(14));
    lv_obj_add_event_cb(cl, demo_close_cb, LV_EVENT_CLICKED, NULL);

    /* 三个页签 */
    const char *tab_txt[3] = {"UWB 测距", "MPU6050 姿态", "CAM 车边距"};
    for (int i = 0; i < 3; i++) {
        s_demo_tab[i] = mk_btn(card, tab_txt[i], 24 + i * 158, 52, 150, 34,
                               i == 0 ? C_PRIMARY : C_CARD2, ui_cn_font_n(14));
        lv_obj_add_event_cb(s_demo_tab[i], demo_tab_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    mk_label(card, "各通道独立切换：模拟 / 实时", F_CN12, C_DIM,
             512, 60, 206, LV_TEXT_ALIGN_LEFT);

    /* 页面容器工厂 */
    lv_obj_t *pg[3];
    for (int i = 0; i < 3; i++) {
        pg[i] = lv_obj_create(card);
        lv_obj_set_pos(pg[i], 14, 94);
        lv_obj_set_size(pg[i], 712, 342);
        lv_obj_set_style_bg_opa(pg[i], 0, LV_PART_MAIN);
        lv_obj_set_style_border_width(pg[i], 0, LV_PART_MAIN);
        lv_obj_set_style_pad_all(pg[i], 0, LV_PART_MAIN);
        lv_obj_clear_flag(pg[i], LV_OBJ_FLAG_SCROLLABLE);
        s_demo_page[i] = pg[i];
        if (i != 0) lv_obj_add_flag(pg[i], LV_OBJ_FLAG_HIDDEN);
    }

    /* —— 页 1：UWB 测距 —— */
    mk_label(pg[0], "前保险杠距离 · UWB 测距模块", F_CN14, C_MUTED, 12, 4, 420, LV_TEXT_ALIGN_LEFT);
    s_demo_ch_btn[0] = mk_btn(pg[0], "数据源：模拟", 540, 2, 160, 32, C_OK, ui_cn_font_n(14));
    lv_obj_add_event_cb(s_demo_ch_btn[0], demo_ch_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SIM_CH_UWB);
    s_demo_lbl_uwb = mk_label(pg[0], "--", F_NUM58, C_PRIMARY, 12, 26, 220, LV_TEXT_ALIGN_LEFT);
    mk_label(pg[0], "cm", F_CN20, C_MUTED, 160, 66, 60, LV_TEXT_ALIGN_LEFT);
    s_demo_lbl_phase = mk_label(pg[0], "当前阶段：—", F_CN14, C_WARN, 12, 98, 500, LV_TEXT_ALIGN_LEFT);
    s_demo_bar_uwb = lv_bar_create(pg[0]);
    lv_obj_set_pos(s_demo_bar_uwb, 12, 130);
    lv_obj_set_size(s_demo_bar_uwb, 460, 16);
    lv_bar_set_range(s_demo_bar_uwb, 0, 150);
    lv_obj_set_style_bg_color(s_demo_bar_uwb, C_DISABLED, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s_demo_bar_uwb, C_PRIMARY, LV_PART_INDICATOR);
    lv_obj_set_style_radius(s_demo_bar_uwb, 8, LV_PART_MAIN);
    lv_obj_set_style_radius(s_demo_bar_uwb, 8, LV_PART_INDICATOR);
    lv_bar_set_value(s_demo_bar_uwb, 0, LV_ANIM_OFF);
    s_demo_lbl_alt[0] = mk_label(pg[0], "", F_CN14, C_TEXT, 12, 154, 660, LV_TEXT_ALIGN_LEFT);
    mk_label(pg[0],
             "模拟：30 秒一轮 140cm → 20cm 渐近停车 → 起步驶离到 140cm\n"
             "实时：真实 UWB 读数，移动 UWB 模块/标签，数值随之变化",
             F_CN12, C_DIM, 12, 192, 500, LV_TEXT_ALIGN_LEFT);
    mk_label(pg[0], "UWB 测距\n┈┈┈┈┈→\n保险杠前距", F_CN14, C_MUTED, 520, 130, 170, LV_TEXT_ALIGN_CENTER);

    /* —— 页 2：MPU6050 姿态 —— */
    mk_label(pg[1], "坡度角 pitch · MPU6050 六轴姿态", F_CN14, C_MUTED, 12, 4, 420, LV_TEXT_ALIGN_LEFT);
    s_demo_ch_btn[1] = mk_btn(pg[1], "数据源：模拟", 540, 2, 160, 32, C_OK, ui_cn_font_n(14));
    lv_obj_add_event_cb(s_demo_ch_btn[1], demo_ch_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SIM_CH_MPU);
    s_demo_lbl_pitch = mk_label(pg[1], "--", F_NUM58, C_PRIMARY, 12, 26, 200, LV_TEXT_ALIGN_LEFT);
    mk_label(pg[1], "°", F_CN20, C_MUTED, 120, 62, 40, LV_TEXT_ALIGN_LEFT);
    s_demo_lbl_roll = mk_label(pg[1], "横滚 roll：--", F_CN14, C_WARN, 12, 98, 400, LV_TEXT_ALIGN_LEFT);
    s_demo_bar_pitch = lv_bar_create(pg[1]);
    lv_obj_set_pos(s_demo_bar_pitch, 12, 130);
    lv_obj_set_size(s_demo_bar_pitch, 460, 16);
    lv_bar_set_range(s_demo_bar_pitch, -30, 70);      /* 0.1° 步进，-3° ~ 7° */
    lv_obj_set_style_bg_color(s_demo_bar_pitch, C_DISABLED, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s_demo_bar_pitch, C_PRIMARY, LV_PART_INDICATOR);
    lv_obj_set_style_radius(s_demo_bar_pitch, 8, LV_PART_MAIN);
    lv_obj_set_style_radius(s_demo_bar_pitch, 8, LV_PART_INDICATOR);
    lv_bar_set_value(s_demo_bar_pitch, 0, LV_ANIM_OFF);
    s_demo_lbl_alt[1] = mk_label(pg[1], "", F_CN14, C_TEXT, 12, 154, 660, LV_TEXT_ALIGN_LEFT);
    mk_label(pg[1],
             "模拟：30 秒一轮 0°→上坡 7°→半坡停车保持 7°→驶离回 0°\n"
             "实时：真实 MPU6050（已做零偏标定，上电静止姿态=0°），倾斜板子数值实时变化",
             F_CN12, C_DIM, 12, 192, 500, LV_TEXT_ALIGN_LEFT);
    mk_label(pg[1], "0°平路\n7°上坡\n半坡保持7°", F_CN14, C_MUTED, 520, 130, 170, LV_TEXT_ALIGN_CENTER);

    /* —— 页 3：CAM 车边距 —— */
    s_demo_cam_canvas = lv_canvas_create(pg[2]);
    lv_obj_set_pos(s_demo_cam_canvas, 8, 8);
    memset(s_demo_cam_buf, 0, sizeof(s_demo_cam_buf));
    lv_canvas_set_buffer(s_demo_cam_canvas, s_demo_cam_buf, 320, 240, LV_IMG_CF_TRUE_COLOR);
    lv_obj_set_style_bg_color(s_demo_cam_canvas, lv_color_hex(0x0B1220), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_demo_cam_canvas, 255, LV_PART_MAIN);

    mk_label(pg[2], "车边距 · CAM 图像识别", F_CN14, C_MUTED, 344, 8, 220, LV_TEXT_ALIGN_LEFT);
    s_demo_ch_btn[2] = mk_btn(pg[2], "数据源：实时传感器", 556, 2, 150, 30, C_CARD2, ui_cn_font_n(12));
    lv_obj_add_event_cb(s_demo_ch_btn[2], demo_ch_cb, LV_EVENT_CLICKED, (void *)(intptr_t)SIM_CH_CAM);
    s_demo_lbl_right = mk_label(pg[2], "--", F_NUM58, C_WARN, 344, 36, 170, LV_TEXT_ALIGN_LEFT);
    mk_label(pg[2], "cm", F_CN20, C_MUTED, 490, 76, 50, LV_TEXT_ALIGN_LEFT);
    s_demo_lbl_camstate = mk_label(pg[2], "摄像头启动中…", F_CN12, C_DIM,
                                   344, 122, 352, LV_TEXT_ALIGN_LEFT);
    s_demo_lbl_vision = mk_label(pg[2], "", F_CN12, C_TEXT,
                                 344, 142, 352, LV_TEXT_ALIGN_LEFT);
    s_demo_lbl_alt[2] = mk_label(pg[2], "", F_CN12, C_WARN,
                                 344, 164, 352, LV_TEXT_ALIGN_LEFT);
    mk_label(pg[2],
             "亮脊掩码→连通域拟合→单目地面投影测距\n"
             "绿=识别边线 黄=车侧参考列(对齐车) 红=车边距",
             F_CN12, C_DIM, 344, 200, 352, LV_TEXT_ALIGN_LEFT);

    /* 板载图片测试（绕过摄像头）：图片来源切换 + 上一张/下一张 */
    s_demo_btn_imgsrc = mk_btn(pg[2], "图片来源：摄像头", 8, 258, 162, 36, C_CARD2, ui_cn_font_n(14));
    lv_obj_add_event_cb(s_demo_btn_imgsrc, demo_imgsrc_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *bp = mk_btn(pg[2], "上一张", 176, 258, 72, 36, C_CARD2, ui_cn_font_n(12));
    lv_obj_add_event_cb(bp, demo_img_step_cb, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
    lv_obj_t *bn = mk_btn(pg[2], "下一张", 252, 258, 72, 36, C_PRIMARY, ui_cn_font_n(12));
    lv_obj_add_event_cb(bn, demo_img_step_cb, LV_EVENT_CLICKED, (void *)(intptr_t)1);
    s_demo_lbl_imgname = mk_label(pg[2], "当前：摄像头实时画面（点「图片来源」可切板载原图）",
                                  F_CN12, C_TEXT, 336, 256, 372, LV_TEXT_ALIGN_LEFT);
    s_demo_lbl_imghint = mk_label(pg[2],
             "实时模式：摄像头 640×480 → 亮脊检测 → 地面投影测距\n点「图片来源」切板载原图，可绕过摄像头测试",
             F_CN12, C_DIM, 336, 282, 372, LV_TEXT_ALIGN_LEFT);

    s_demo_img_mode = false;
    s_demo_img_shown[0] = 0;
    demo_select_tab(0);
    for (int i = 0; i < 3; i++) demo_refresh_ch_btn(i);
    s_demo_timer = lv_timer_create(demo_timer_cb, 50, NULL);
    demo_timer_cb(NULL);

    lv_obj_move_foreground(mask);
    slide_fade_in(card);
}

static void demo_btn_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    demo_popup_show();
}

/* ================= 训练实时页 ================= */

static void slope_start_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    carTrain_start_training();
    carTrain_ui_set_buttons(1);
}

static void slope_pause_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    carTrain_pause_training();
}

static void slope_end_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    carTrain_end_training();
}

static void slope_rules_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    slope_show_rules(carTrain_get_ui());
}

static void slope_back_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    /* 交互保护：训练进行中误触「返回菜单」会直接丢弃本次成绩，先要求结束训练 */
    if (carTrain_is_running()) {
        carTrain_ui_show_tip("训练进行中，请先点「结束训练」再返回菜单", true);
        return;
    }
    carTrain_slope_deinit();
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_subject,
                          guider_ui.screen_carTrain_subject_del,
                          &guider_ui.screen_carTrain_slope_del,
                          setup_scr_screen_carTrain_subject,
                          LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, false, true);
}

/* 场景按钮：循环切换 自动轮换→随机选组→A..G 手动锁定；结果持久化，下次开始训练随
 * 0x363.D1 下发给 STM32（训练进行中点击只提示，不改当前这次已下发的场景） */
static void slope_scene_cb(lv_event_t *e)
{
    (void)e;
    if (carTrain_is_running()) {
        carTrain_ui_show_tip("训练进行中：场景选择在下次「开始训练」生效", false);
        return;
    }
    const char *t = carTrain_cycle_scene_sel();
    if (g_ui.scene_btn_label) lv_label_set_text(g_ui.scene_btn_label, t);
    char msg[96];
    snprintf(msg, sizeof(msg), "激励场景：%s（下次开始训练随 0x363.D1 下发）", t);
    carTrain_ui_show_tip(msg, false);
}

/* 仪表小卡：标题 + 大号数值 + 单位，返回数值标签 */
static lv_obj_t *mk_meter(lv_obj_t *scr, int32_t x, int32_t y, int32_t w, int32_t h,
                          const char *name, const char *unit, const char *val,
                          const lv_font_t *valfont, lv_color_t valcolor,
                          int32_t unit_x)
{
    lv_obj_t *c = mk_card(scr, x, y, w, h);
    mk_label(c, name, F_CN12, C_MUTED, 10, 6, w - 20, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *v = mk_label(c, val ? val : "0", valfont, valcolor, 8, 26, 96,
                           LV_TEXT_ALIGN_CENTER);
    if (unit && unit[0]) {
        mk_label(c, unit, F_CN12, C_DIM, unit_x, h - 30, 44, LV_TEXT_ALIGN_RIGHT);
    }
    anim_reg(c);
    return v;
}

/* 摄像头卡折叠/展开：隐藏画面时卡片收缩为 44px 标题条，并露出学员信息卡 */
static void set_h_exec(void *p, int32_t v)
{
    lv_obj_set_height((lv_obj_t *)p, (lv_coord_t)v);
}

static void cam_toggle_apply(int hidden, bool animate)
{
    if (!g_ui.cam_card) return;
    g_ui.cam_hidden = hidden;
    if (g_ui.cam_canvas) {
        if (hidden) lv_obj_add_flag(g_ui.cam_canvas, LV_OBJ_FLAG_HIDDEN);
        else lv_obj_clear_flag(g_ui.cam_canvas, LV_OBJ_FLAG_HIDDEN);
    }
    if (g_ui.cam_live) {
        if (hidden) lv_obj_add_flag(g_ui.cam_live, LV_OBJ_FLAG_HIDDEN);
        else lv_obj_clear_flag(g_ui.cam_live, LV_OBJ_FLAG_HIDDEN);
    }
    if (g_ui.cam_hint) {
        if (hidden) lv_obj_clear_flag(g_ui.cam_hint, LV_OBJ_FLAG_HIDDEN);
        else lv_obj_add_flag(g_ui.cam_hint, LV_OBJ_FLAG_HIDDEN);
    }
    if (g_ui.stu_card) {
        if (hidden) {
            lv_obj_clear_flag(g_ui.stu_card, LV_OBJ_FLAG_HIDDEN);
            slide_fade_in(g_ui.stu_card);
        } else {
            lv_obj_add_flag(g_ui.stu_card, LV_OBJ_FLAG_HIDDEN);
        }
    }
    if (g_ui.cam_chip) {
        lv_obj_set_style_bg_color(g_ui.cam_chip, hidden ? C_PRIMARY : lv_color_hex(0x0B1220),
                                  LV_PART_MAIN);
        lv_obj_set_style_bg_opa(g_ui.cam_chip, hidden ? 255 : 200, LV_PART_MAIN);
        lv_obj_set_pos(g_ui.cam_chip, 144, hidden ? 10 : 14);
    }
    if (g_ui.cam_chip_lbl) {
        lv_label_set_text(g_ui.cam_chip_lbl, hidden ? "展开" : "隐藏");
        lv_obj_set_style_text_color(g_ui.cam_chip_lbl, hidden ? lv_color_hex(0x06202A) : C_TEXT,
                                    LV_PART_MAIN);
    }
    int to_h = hidden ? 44 : 160;
    if (animate) {
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, g_ui.cam_card);
        lv_anim_set_exec_cb(&a, set_h_exec);
        lv_anim_set_values(&a, lv_obj_get_height(g_ui.cam_card), to_h);
        lv_anim_set_time(&a, 180);
        lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
        lv_anim_start(&a);
    } else {
        lv_obj_set_height(g_ui.cam_card, to_h);
    }
}

static void cam_card_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    cam_toggle_apply(!g_ui.cam_hidden, true);
}

/* 诊断抽屉开关：关闭时显示「阶段卡 + 最近事件卡」，打开时切换为「车身状态 + CAN/ISO-TP 链路」面板 */
static void diag_toggle_apply(int open, bool animate)
{
    g_ui.diag_open = open;
    for (int i = 0; i < 2; i++) {
        if (!g_ui.diag_main[i]) continue;
        if (open) lv_obj_add_flag(g_ui.diag_main[i], LV_OBJ_FLAG_HIDDEN);
        else lv_obj_clear_flag(g_ui.diag_main[i], LV_OBJ_FLAG_HIDDEN);
    }
    if (g_ui.diag_panel) {
        if (open) {
            lv_obj_clear_flag(g_ui.diag_panel, LV_OBJ_FLAG_HIDDEN);
            if (animate) slide_fade_in(g_ui.diag_panel);
            else lv_obj_set_style_opa(g_ui.diag_panel, 255, 0);
        } else {
            lv_obj_add_flag(g_ui.diag_panel, LV_OBJ_FLAG_HIDDEN);
        }
    }
    if (g_ui.diag_chip) {
        lv_obj_set_style_bg_color(g_ui.diag_chip, open ? C_PRIMARY : C_CARD2, LV_PART_MAIN);
        lv_obj_set_style_border_color(g_ui.diag_chip, open ? C_PRIMARY : C_BORDER, LV_PART_MAIN);
    }
    if (g_ui.diag_chip_lbl) {
        lv_label_set_text(g_ui.diag_chip_lbl, open ? "收起" : "诊断");
        lv_obj_set_style_text_color(g_ui.diag_chip_lbl, open ? lv_color_hex(0x06202A) : C_PRIMARY,
                                    LV_PART_MAIN);
    }
}

static void diag_chip_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    diag_toggle_apply(!g_ui.diag_open, true);
}

void setup_scr_screen_carTrain_slope(lv_ui *ui)
{
    lv_obj_t *scr = mk_screen(ui, &ui->screen_carTrain_slope,
                              &ui->screen_carTrain_slope_del);
    header_set_num(mk_header(scr, "坡道定点停车与起步 · 实时训练", "待机",
                             &ui->screen_carTrain_slope_label_num,
                             &g_ui.slope_top_badge));

    /* 复位训练页控件缓存与开关状态（再练一次/再次进入时为全新页面） */
    g_ui.cam_card = g_ui.cam_canvas = g_ui.cam_live = g_ui.cam_chip = NULL;
    g_ui.cam_chip_lbl = g_ui.cam_hint = g_ui.stu_card = NULL;
    g_ui.diag_main[0] = g_ui.diag_main[1] = g_ui.diag_panel = NULL;
    g_ui.diag_chip = g_ui.diag_chip_lbl = g_ui.diag_event = NULL;
    g_ui.slope_last_event = g_ui.slope_proto = g_ui.slope_scene = NULL;
    g_ui.scene_btn_label = NULL;
    for (int i = 0; i < 4; i++) g_ui.slope_body[i] = NULL;
    g_ui.cam_hidden = 0;
    g_ui.diag_open = 0;
    g_ui.slope_phase_label = NULL;
    for (int i = 0; i < 5; i++) g_ui.slope_phase_bar[i] = NULL;

    /* —— 页眉右侧：诊断抽屉开关（常驻，不被抽屉遮挡） —— */
    g_ui.diag_chip = mk_btn(scr, "诊断", 556, 8, 64, 30, C_CARD2, ui_cn_font_n(14));
    lv_obj_set_style_border_color(g_ui.diag_chip, C_BORDER, LV_PART_MAIN);
    lv_obj_set_style_border_width(g_ui.diag_chip, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(g_ui.diag_chip, 15, LV_PART_MAIN);
    g_ui.diag_chip_lbl = lv_obj_get_child(g_ui.diag_chip, 0);
    if (g_ui.diag_chip_lbl)
        lv_obj_set_style_text_color(g_ui.diag_chip_lbl, C_PRIMARY, LV_PART_MAIN);
    lv_obj_add_event_cb(g_ui.diag_chip, diag_chip_cb, LV_EVENT_CLICKED, ui);

    /* —— 左列：摄像头预览卡（176x144，点击卡片可折叠/展开） —— */
    lv_obj_t *cam_card = mk_card(scr, 20, 54, 208, 160);
    g_ui.cam_card = cam_card;
    lv_obj_add_flag(cam_card, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(cam_card, cam_card_cb, LV_EVENT_CLICKED, ui);

    lv_obj_t *canvas = lv_canvas_create(cam_card);
    memset(g_cam_dummy, 0, sizeof(g_cam_dummy));
    lv_canvas_set_buffer(canvas, g_cam_dummy, 176, 144, LV_IMG_CF_TRUE_COLOR);
    lv_obj_set_pos(canvas, 16, 8);
    ui->screen_carTrain_slope_canvas_cam = canvas;
    g_ui.cam_canvas = canvas;
    anim_reg(cam_card);

    g_ui.cam_live = mk_label(cam_card, "● LIVE", F_CN12, C_LIVE, 26, 14, 80, LV_TEXT_ALIGN_LEFT);
    blink_start(g_ui.cam_live);

    /* 折叠后显示的提示（展开时隐藏） */
    g_ui.cam_hint = mk_label(cam_card, "摄像头已收起", F_CN14, C_MUTED, 14, 12, 110,
                             LV_TEXT_ALIGN_LEFT);
    lv_obj_add_flag(g_ui.cam_hint, LV_OBJ_FLAG_HIDDEN);

    /* 右上角「隐藏/展开」小胶囊（视觉提示；点击由卡片统一处理） */
    lv_obj_t *chip = lv_obj_create(cam_card);
    lv_obj_set_pos(chip, 144, 14);
    lv_obj_set_size(chip, 48, 24);
    lv_obj_set_style_bg_color(chip, lv_color_hex(0x0B1220), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(chip, 200, LV_PART_MAIN);
    lv_obj_set_style_border_color(chip, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_border_width(chip, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(chip, 12, LV_PART_MAIN);
    lv_obj_set_style_pad_all(chip, 0, LV_PART_MAIN);
    lv_obj_clear_flag(chip, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(chip, LV_OBJ_FLAG_CLICKABLE);
    g_ui.cam_chip = chip;
    g_ui.cam_chip_lbl = mk_label(chip, "隐藏", F_CN12, C_TEXT, 0, 0, 48, LV_TEXT_ALIGN_CENTER);
    lv_obj_center(g_ui.cam_chip_lbl);

    /* —— 左列中部：学员信息卡（摄像头收起后露出） —— */
    lv_obj_t *sc = mk_card(scr, 20, 106, 208, 108);
    g_ui.stu_card = sc;
    lv_obj_add_flag(sc, LV_OBJ_FLAG_HIDDEN);
    char ini[8] = {0};
    if (ui_load_student() && g_ui.stu.name[0]) {
        const unsigned char *p = (const unsigned char *)g_ui.stu.name;
        int len = (*p < 0x80) ? 1 : (((*p & 0xE0) == 0xC0) ? 2 : (((*p & 0xF0) == 0xE0) ? 3 : 4));
        memcpy(ini, p, (size_t)len);
    } else {
        strcpy(ini, "学");
    }
    lv_obj_t *ava = lv_obj_create(sc);
    lv_obj_set_pos(ava, 12, 10);
    lv_obj_set_size(ava, 36, 36);
    lv_obj_set_style_bg_color(ava, C_CARD2, LV_PART_MAIN);
    lv_obj_set_style_border_color(ava, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_border_width(ava, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(ava, 18, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ava, 0, LV_PART_MAIN);
    lv_obj_clear_flag(ava, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *ava_l = mk_label(ava, ini, F_CN18, C_PRIMARY, 0, 0, 36, LV_TEXT_ALIGN_CENTER);
    lv_obj_center(ava_l);
    char s1[48], s2[48], s3[64];
    if (g_ui.stu_ok) {
        storage_summary_t sum;
        storage_get_summary(g_ui.stu.id, &sum);
        snprintf(s1, sizeof(s1), "%s", nn(g_ui.stu.name));
        snprintf(s2, sizeof(s2), "%s · %s", g_ui.stu.id,
                 g_ui.stu.license_type[0] ? g_ui.stu.license_type : "--");
        if (sum.total_sessions > 0) {
            snprintf(s3, sizeof(s3), "教练 %s · 训练 %d 次\n历史合格率 %.0f%%",
                     g_ui.stu.coach[0] ? g_ui.stu.coach : "未分配",
                     sum.total_sessions, sum.pass_rate * 100.0f);
        } else {
            snprintf(s3, sizeof(s3), "教练 %s · 训练 0 次\n历史合格率 --",
                     g_ui.stu.coach[0] ? g_ui.stu.coach : "未分配");
        }
    } else {
        snprintf(s1, sizeof(s1), "%s", login_buf[0] ? login_buf : "未登录");
        snprintf(s2, sizeof(s2), "暂无档案");
        snprintf(s3, sizeof(s3), "教练 -- · 训练 -- 次\n历史合格率 --");
    }
    mk_label(sc, s1, F_CN16, C_TEXT, 56, 8, 144, LV_TEXT_ALIGN_LEFT);
    mk_label(sc, s2, F_CN12, C_MUTED, 56, 31, 144, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *l3 = mk_label(sc, s3, F_CN12, C_PRIMARY, 12, 58, 186, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_line_space(l3, 4, LV_PART_MAIN);

    /* —— 第一排仪表：车速 / 转速 / 实时扣分 —— */
    ui->screen_carTrain_slope_label_speedNum =
        mk_meter(scr, 236, 54, 168, 76, "车速", "km/h", "0", F_NUM35, C_PRIMARY, 108);
    ui->screen_carTrain_slope_label_rotateNum =
        mk_meter(scr, 412, 54, 168, 76, "转速", "RPM", "0", F_NUM35, C_PRIMARY, 108);
    g_ui.slope_deduct =
        mk_meter(scr, 588, 54, 192, 76, "实时扣分", "", "0", F_NUM35, C_OK, 0);
    ui->screen_carTrain_slope_label_countScore = g_ui.slope_deduct;
    ui->screen_carTrain_slope_label_slop =
        mk_meter(scr, 236, 136, 168, 78, "坡度", "°", "0", F_NUM35, C_PRIMARY, 108);
    ui->screen_carTrain_slope_label_frontNum =
        mk_meter(scr, 412, 136, 168, 78, "前保险杠距离", "cm", "--", F_NUM35, C_WARN, 108);
    ui->screen_carTrain_slope_label_rightNum =
        mk_meter(scr, 588, 136, 192, 78, "右边距", "cm", "--", F_NUM35, C_WARN, 132);

    /* —— 默认视图 ①：训练阶段卡（诊断抽屉关闭时显示） —— */
    lv_obj_t *ph = mk_card(scr, 236, 222, 544, 64);
    g_ui.diag_main[0] = ph;
    mk_label(ph, "训练阶段", F_CN12, C_MUTED, 14, 8, 80, LV_TEXT_ALIGN_LEFT);
    g_ui.slope_phase_label = mk_label(ph, "准备", F_CN20, C_PRIMARY, 14, 28, 140,
                                      LV_TEXT_ALIGN_LEFT);
    const char *ph_names[5] = {"准备", "上坡", "停车", "起步", "完成"};
    for (int i = 0; i < 5; i++) {
        lv_obj_t *seg = lv_obj_create(ph);
        lv_obj_set_pos(seg, 154 + i * 62, 16);
        lv_obj_set_size(seg, 56, 32);
        lv_obj_set_style_bg_color(seg, C_DISABLED, LV_PART_MAIN);
        lv_obj_set_style_border_width(seg, 0, LV_PART_MAIN);
        lv_obj_set_style_radius(seg, 8, LV_PART_MAIN);
        lv_obj_set_style_pad_all(seg, 0, LV_PART_MAIN);
        lv_obj_clear_flag(seg, LV_OBJ_FLAG_SCROLLABLE);
        g_ui.slope_phase_bar[i] = seg;
        lv_obj_t *t = mk_label(seg, ph_names[i], F_CN12, C_MUTED, 0, 0, 56,
                               LV_TEXT_ALIGN_CENTER);
        lv_obj_center(t);
    }
    anim_reg(ph);

    /* —— 默认视图 ②：最近事件卡（大号单行，超出省略） —— */
    lv_obj_t *evc = mk_card(scr, 236, 294, 544, 78);
    g_ui.diag_main[1] = evc;
    mk_label(evc, "最近事件", F_CN12, C_MUTED, 14, 8, 120, LV_TEXT_ALIGN_LEFT);
    g_ui.slope_last_event = mk_label(evc, "待机 · 点击「开始训练」采集 CAN 数据",
                                     F_CN16, C_MUTED, 14, 32, 514, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(g_ui.slope_last_event, LV_LABEL_LONG_DOT);
    anim_reg(evc);

    /* —— 诊断抽屉（默认隐藏，点页眉「诊断」展开）：车身状态 + CAN/ISO-TP 链路 + 最近事件 —— */
    lv_obj_t *dp = mk_card(scr, 236, 222, 544, 150);
    g_ui.diag_panel = dp;
    lv_obj_set_style_border_color(dp, C_PRIMARY, LV_PART_MAIN);
    lv_obj_add_flag(dp, LV_OBJ_FLAG_HIDDEN);
    mk_label(dp, "诊断面板 · 车身状态 / CAN-ISO-TP 链路", F_CN12, C_PRIMARY, 14, 8, 320,
             LV_TEXT_ALIGN_LEFT);
    const char *bnames[4] = {"安全带 --", "手刹 --", "车门 --", "转向灯 --"};
    for (int i = 0; i < 4; i++) {
        g_ui.slope_body[i] = mk_label(dp, bnames[i], F_CN14, C_MUTED,
                                      (i % 2) ? 138 : 14, (i / 2) ? 82 : 48, 118,
                                      LV_TEXT_ALIGN_LEFT);
    }
    lv_obj_t *vline = lv_obj_create(dp);
    lv_obj_set_pos(vline, 262, 42);
    lv_obj_set_size(vline, 2, 92);
    lv_obj_set_style_bg_color(vline, C_BORDER, LV_PART_MAIN);
    lv_obj_set_style_border_width(vline, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(vline, 0, LV_PART_MAIN);
    g_ui.slope_proto = mk_label(dp, "CAN 未连接 · 等待 ECU 响应", F_CN14, C_FATAL,
                                276, 46, 254, LV_TEXT_ALIGN_LEFT);
    g_ui.slope_scene = mk_label(dp, "场景 -- · 相位 --", F_CN14, C_WARN,
                                276, 76, 254, LV_TEXT_ALIGN_LEFT);
    g_ui.diag_event = mk_label(dp, "最近事件：--", F_CN12, C_MUTED,
                               276, 102, 254, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(g_ui.diag_event, LV_LABEL_LONG_DOT);

    /* —— 左列下部：起步倒计时卡（30 秒） —— */
    lv_obj_t *cd = mk_card(scr, 20, 222, 208, 150);
    mk_label(cd, "起步倒计时", F_CN14, C_MUTED, 14, 10, 120, LV_TEXT_ALIGN_LEFT);
    ui->screen_carTrain_slope_label_countDown =
        mk_label(cd, "--", F_NUM50, C_TEXT, 14, 34, 140, LV_TEXT_ALIGN_LEFT);
    mk_label(cd, "定点停车后 30 秒内完成起步", F_CN12, C_DIM, 14, 100, 184,
             LV_TEXT_ALIGN_LEFT);
    ui->screen_carTrain_slope_bar_countDown = lv_bar_create(cd);
    lv_obj_set_pos(ui->screen_carTrain_slope_bar_countDown, 14, 126);
    lv_obj_set_size(ui->screen_carTrain_slope_bar_countDown, 180, 10);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_bar_countDown, C_DISABLED,
                              LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_bar_countDown, C_PRIMARY,
                              LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_bar_countDown, 5, LV_PART_MAIN);
    lv_bar_set_value(ui->screen_carTrain_slope_bar_countDown, 0, LV_ANIM_OFF);
    anim_reg(cd);

    /* —— 操作按钮 —— */
    ui->screen_carTrain_slope_btn_start =
        mk_btn(scr, "开始训练", 20, 382, 104, 40, C_PRIMARY, ui_cn_font_n(16));
    ui->screen_carTrain_slope_btn_stop =
        mk_btn(scr, "暂停", 132, 382, 76, 40, C_WARN, ui_cn_font_n(16));
    ui->screen_carTrain_slope_btn_end =
        mk_btn(scr, "结束训练", 216, 382, 104, 40, C_FATAL, ui_cn_font_n(16));
    ui->screen_carTrain_slope_btn_restart =
        mk_btn(scr, "查看规则", 328, 382, 104, 40, C_BLUE, ui_cn_font_n(16));
    ui->screen_carTrain_slope_btn_back =
        mk_btn(scr, "返回菜单", 440, 382, 120, 40, C_DISABLED, ui_cn_font_n(16));
    /* 兼容字段 */
    ui->screen_carTrain_slope_btn_start_label =
        lv_obj_get_child(ui->screen_carTrain_slope_btn_start, 0);
    ui->screen_carTrain_slope_btn_stop_label =
        lv_obj_get_child(ui->screen_carTrain_slope_btn_stop, 0);
    ui->screen_carTrain_slope_btn_end_label =
        lv_obj_get_child(ui->screen_carTrain_slope_btn_end, 0);
    ui->screen_carTrain_slope_btn_restart_label =
        lv_obj_get_child(ui->screen_carTrain_slope_btn_restart, 0);
    ui->screen_carTrain_slope_btn_back_label =
        lv_obj_get_child(ui->screen_carTrain_slope_btn_back, 0);

    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_start,
                        slope_start_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_stop,
                        slope_pause_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_end,
                        slope_end_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_restart,
                        slope_rules_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_back,
                        slope_back_cb, LV_EVENT_CLICKED, ui);
    /* 按钮显式登记入场动效（页面末尾还有提示文字，不能再按 children 倒序取） */
    anim_reg(ui->screen_carTrain_slope_btn_start);
    anim_reg(ui->screen_carTrain_slope_btn_stop);
    anim_reg(ui->screen_carTrain_slope_btn_end);
    anim_reg(ui->screen_carTrain_slope_btn_restart);
    anim_reg(ui->screen_carTrain_slope_btn_back);

    /* 底部右侧：传感器演示入口（UWB / MPU6050 / CAM，可切换模拟/实时数据源） */
    {
        lv_obj_t *dbtn = mk_btn(scr, "演示", 584, 382, 96, 40, C_BLUE, ui_cn_font_n(16));
        lv_obj_add_event_cb(dbtn, demo_btn_cb, LV_EVENT_CLICKED, ui);
        anim_reg(dbtn);
    }

    /* 底部右侧：激励场景选择（0x363.D1 选组：自动轮换 / 随机 / A~G 手动锁定） */
    {
        lv_obj_t *sbtn = mk_btn(scr, carTrain_scene_sel_text(), 684, 382, 104, 40,
                                C_CARD2, ui_cn_font_n(14));
        lv_obj_add_event_cb(sbtn, slope_scene_cb, LV_EVENT_CLICKED, ui);
        g_ui.scene_btn_label = lv_obj_get_child(sbtn, 0);
        anim_reg(sbtn);
    }

    /* 底部操作提示条（已关闭 LVGL 自带性能/内存监视器，底栏整条可用） */
    lv_obj_t *foot = mk_label(scr, "点摄像头画面可收起/展开 · 点右上「诊断」展开车身状态与 CAN/ISO-TP 链路",
                              F_CN12, C_DIM, 20, 440, 760, LV_TEXT_ALIGN_CENTER);
    ui->screen_carTrain_slope_label_state = NULL;   /* 状态统一显示在页眉徽标 + 阶段卡 */
    /* 旧图片字段置空，避免 custom_carTrain.c 旧逻辑误隐藏新标签 */
    ui->screen_carTrain_slope_img_safetyBelt = NULL;
    ui->screen_carTrain_slope_img_parkingBrake = NULL;
    ui->screen_carTrain_slope_img_carDoor = NULL;

    g_ui.slope_rules_popup = NULL;
    anim_play_in();
    carTrain_ui_set_buttons(0);
    carTrain_ui_set_phase(TRAIN_IDLE);
    carTrain_slope_init(ui);
}

/* ================= 评分结果页 ================= */

static void score_save_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    const score_result_t *r = carTrain_get_result();
    char buf[128];
    if (r) {
        snprintf(buf, sizeof(buf), "成绩已自动保存 · 扣分 %d · 事件 %d 条",
                 r->total_deduction, r->event_count);
    } else {
        snprintf(buf, sizeof(buf), "成绩已自动保存至 SQLite");
    }
    carTrain_ui_show_tip(buf, false);
}

static void score_restart_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    carTrain_mark_reinit();
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_slope,
                          guider_ui.screen_carTrain_slope_del,
                          &guider_ui.screen_carTrain_score_del,
                          setup_scr_screen_carTrain_slope,
                          LV_SCR_LOAD_ANIM_MOVE_LEFT, 200, 0, false, true);
}

static void score_back_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    carTrain_slope_deinit();
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_subject,
                          guider_ui.screen_carTrain_subject_del,
                          &guider_ui.screen_carTrain_score_del,
                          setup_scr_screen_carTrain_subject,
                          LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, false, true);
}

void setup_scr_screen_carTrain_score(lv_ui *ui)
{
    lv_obj_t *scr = mk_screen(ui, &ui->screen_carTrain_score,
                              &ui->screen_carTrain_score_del);
    const score_result_t *r = carTrain_get_result();
    header_set_num(mk_header(scr, "训练成绩评定", r ? "已落库" : "暂无记录",
                             &ui->screen_carTrain_score_label_num, NULL));

    if (!r) {
        lv_obj_t *ec = mk_card(scr, 250, 150, 300, 170);
        mk_label(ec, "暂无成绩数据", F_CN24, C_MUTED, 0, 44, 284, LV_TEXT_ALIGN_CENTER);
        mk_label(ec, "完成一次坡道训练后自动生成成绩单", F_CN14, C_DIM, 0, 96, 284,
                 LV_TEXT_ALIGN_CENTER);
        anim_reg(ec);
        anim_play_in();
        return;
    }

    /* —— 中央大分数卡 —— */
    lv_obj_t *mid = mk_card(scr, 284, 58, 232, 304);
    lv_color_t score_color = r->passed ? C_OK : C_FATAL;
    lv_obj_set_style_border_color(mid, score_color, LV_PART_MAIN);
    lv_obj_set_style_border_width(mid, 2, LV_PART_MAIN);
    lv_obj_t *medal = mk_img(mid, "medal_pass", 96, 96, 68, 12);
    (void)medal;
    ui->screen_carTrain_score_label_score =
        mk_label(mid, "0", F_NUM58, score_color, 10, 112, 212, LV_TEXT_ALIGN_CENTER);
    ui->screen_carTrain_score_label_5 =
        mk_label(mid, r->passed ? "成绩合格" : "成绩不合格", F_CN24, score_color,
                 10, 190, 212, LV_TEXT_ALIGN_CENTER);
    const char *grade = !r->passed ? "不合格" :
                        (r->total_score >= 90 ? "优秀" :
                         (r->total_score >= 80 ? "良好" : "合格"));
    ui->screen_carTrain_score_label_title03 =
        mk_label(mid, grade, F_CN20, C_PRIMARY, 10, 232, 212, LV_TEXT_ALIGN_CENTER);
    ui->screen_carTrain_score_label_4 =
        mk_label(mid, "百分制 · 自动评分", F_CN12, C_DIM, 10, 268, 212,
                 LV_TEXT_ALIGN_CENTER);
    anim_reg(mid);

    /* —— 左卡：训练概览 —— */
    lv_obj_t *left = mk_card(scr, 30, 58, 238, 304);
    mk_label(left, "训练概览", F_CN16, C_PRIMARY, 12, 10, 214, LV_TEXT_ALIGN_LEFT);
    char overview[256];
    storage_summary_t sum;
    int have_sum = (storage_get_summary(r->student_id, &sum) == 0);
    Obd2_Data_t obd;
    int scene_id = carTrain_get_scenario();
    if (scene_id <= 0 && ipc_obd2_get_data(&obd) == 0) scene_id = obd.scenario;
    const char *scene_name = carTrain_scene_label(scene_id);
    if (have_sum) {
        snprintf(overview, sizeof(overview),
                 "用时：%u 秒\n"
                 "扣分：%d 分\n"
                 "扣分项：%d 条\n"
                 "不合格项：%d 条\n"
                 "激励场景：%s\n"
                 "历史合格率：%.0f%%",
                 r->elapsed_time_s, r->total_deduction,
                 r->deduction_count, r->fatal_count,
                 scene_name, sum.pass_rate * 100.0f);
    } else {
        snprintf(overview, sizeof(overview),
                 "用时：%u 秒\n"
                 "扣分：%d 分\n"
                 "扣分项：%d 条\n"
                 "不合格项：%d 条\n"
                 "激励场景：%s\n"
                 "历史合格率：--",
                 r->elapsed_time_s, r->total_deduction,
                 r->deduction_count, r->fatal_count, scene_name);
    }
    lv_obj_t *ov = mk_label(left, overview, ui_cn_font_n(16), C_TEXT, 12, 52, 214,
                            LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_line_space(ov, 6, LV_PART_MAIN);
    ui->screen_carTrain_score_label_8 = ov;
    anim_reg(left);

    /* —— 右卡：扣分明细（可滚动） —— */
    lv_obj_t *right = mk_card(scr, 532, 58, 238, 304);
    mk_label(right, "扣分明细", F_CN16, C_WARN, 12, 10, 214, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *list = lv_obj_create(right);
    lv_obj_set_pos(list, 8, 44);
    lv_obj_set_size(list, 222, 244);
    lv_obj_set_style_bg_color(list, C_BG, LV_PART_MAIN);
    lv_obj_set_style_border_width(list, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(list, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(list, 6, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);

    char detail[1024] = {0};
    int off = 0;
    for (int i = 0; i < r->event_count && i < 64; i++) {
        const score_event_t *ev = &r->events[i];
        int n = snprintf(detail + off, sizeof(detail) - (size_t)off,
                         "%s R%02d %s\n",
                         ev->is_fatal ? "[不合格]" : "[扣10分]",
                         (unsigned)ev->rule_id, ev->description);
        if (n <= 0) break;
        off += n;
        if (off >= (int)sizeof(detail) - 32) break;
    }
    if (off == 0) strcpy(detail, "无扣分项\n全部检查通过");
    ui->screen_carTrain_score_label_7 =
        mk_label(list, detail, ui_cn_font_n(14), C_TEXT, 4, 4, 206,
                 LV_TEXT_ALIGN_LEFT);
    anim_reg(right);

    /* —— 底部按钮 —— */
    ui->screen_carTrain_score_btn_save =
        mk_btn(scr, "保存状态", 190, 384, 130, 40, C_BLUE, ui_cn_font_n(16));
    ui->screen_carTrain_score_btn_restart =
        mk_btn(scr, "再练一次", 330, 384, 140, 40, C_PRIMARY, ui_cn_font_n(16));
    ui->screen_carTrain_score_btn_back =
        mk_btn(scr, "返回菜单", 480, 384, 130, 40, C_DISABLED, ui_cn_font_n(16));
    lv_obj_add_event_cb(ui->screen_carTrain_score_btn_save,
                        score_save_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_score_btn_restart,
                        score_restart_cb, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_score_btn_back,
                        score_back_cb, LV_EVENT_CLICKED, ui);
    anim_reg(ui->screen_carTrain_score_btn_save);
    anim_reg(ui->screen_carTrain_score_btn_restart);
    anim_reg(ui->screen_carTrain_score_btn_back);

    anim_play_in();
    count_up(ui->screen_carTrain_score_label_score, r->total_score);
}

/* ================= 供 custom_carTrain.c 调用的状态刷新 ================= */

void carTrain_ui_set_buttons(int mode)
{
    if (!g_ui.slope_top_badge) return;
    g_ui.buttons_mode = mode;
    /* 注意：不能用 carTrain_get_ui() —— 它要等 carTrain_slope_init() 执行后才被赋值，
       而本函数在 setup_scr_screen_carTrain_slope 末尾（init 之前）就要调用一次。
       guider_ui 与那边是同一个 UI 对象，直接取全局即可，任何时候都有效。 */
    lv_ui *ui = &guider_ui;

    /* 0=待机 1=训练中 2=暂停 3=已结束 */
    set_btn_enabled(ui->screen_carTrain_slope_btn_start, mode == 0, C_PRIMARY);
    set_btn_enabled(ui->screen_carTrain_slope_btn_stop, mode == 1 || mode == 2, C_WARN);
    set_btn_enabled(ui->screen_carTrain_slope_btn_end, mode == 1 || mode == 2, C_FATAL);
    set_btn_label(ui->screen_carTrain_slope_btn_stop, mode == 2 ? "继续" : "暂停");
    lv_label_set_text(ui->screen_carTrain_slope_btn_start_label,
                      mode == 1 ? "训练中" : (mode == 2 ? "已暂停" :
                                              (mode == 3 ? "已结束" : "开始训练")));
}

void carTrain_ui_set_state(const char *text, lv_color_t color)
{
    if (g_ui.slope_top_badge) {
        lv_label_set_text(g_ui.slope_top_badge, text ? text : "待机");
        lv_obj_set_style_text_color(g_ui.slope_top_badge, color, LV_PART_MAIN);
    }
    lv_ui *ui = carTrain_get_ui();
    if (ui && ui->screen_carTrain_slope_label_state && text) {
        lv_label_set_text(ui->screen_carTrain_slope_label_state, text);
        lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_state, color,
                                    LV_PART_MAIN);
    }
}

void carTrain_ui_set_phase(train_state_t st)
{
    int active = 0;
    const char *name = "准备";
    lv_color_t col = C_MUTED;
    switch (st) {
    case TRAIN_IDLE:    active = -1; name = "待机";     col = C_MUTED;   break;
    case TRAIN_PREPARE: active = 0;  name = "准备";     col = C_PRIMARY; break;
    case TRAIN_UPHILL:  active = 1;  name = "上坡中";   col = C_PRIMARY; break;
    case TRAIN_STOP:    active = 2;  name = "定点停车"; col = C_WARN;    break;
    case TRAIN_START:   active = 3;  name = "坡道起步"; col = C_OK;      break;
    case TRAIN_FINISH:  active = 4;  name = "已完成";   col = C_OK;      break;
    }
    if (g_ui.slope_phase_label) {
        lv_label_set_text(g_ui.slope_phase_label, name);
        lv_obj_set_style_text_color(g_ui.slope_phase_label, col, LV_PART_MAIN);
    }
    for (int i = 0; i < 5; i++) {
        if (!g_ui.slope_phase_bar[i]) continue;
        bool on = (active >= 0 && i <= active);
        lv_obj_set_style_bg_color(g_ui.slope_phase_bar[i],
                                  on ? (i == active ? col : C_BLUE) : C_DISABLED,
                                  LV_PART_MAIN);
        lv_obj_t *t = lv_obj_get_child(g_ui.slope_phase_bar[i], 0);
        if (t) lv_obj_set_style_text_color(t, on ? C_TEXT : C_DIM, LV_PART_MAIN);
    }
    carTrain_ui_set_state(name, col);
}

void carTrain_ui_set_body_status(int seatbelt, int handbrake, int door_closed, int turn_left)
{
    const char *txt[4];
    lv_color_t col[4];
    bool has_can = (seatbelt >= 0);

    txt[0] = !has_can ? "安全带 --" : (seatbelt ? "安全带 已系" : "安全带 未系");
    txt[1] = !has_can ? "手刹 --"   : (handbrake ? "手刹 已拉" : "手刹 未拉");
    txt[2] = !has_can ? "车门 --"   : (door_closed ? "车门 已关" : "车门 未关");
    txt[3] = !has_can ? "转向灯 --" : (turn_left ? "转向灯 左" : "转向灯 关");
    col[0] = !has_can ? C_MUTED : (seatbelt ? C_OK : C_FATAL);
    col[1] = !has_can ? C_MUTED : (handbrake ? C_OK : C_WARN);
    col[2] = !has_can ? C_MUTED : (door_closed ? C_OK : C_FATAL);
    col[3] = !has_can ? C_MUTED : (turn_left ? C_OK : C_MUTED);

    for (int i = 0; i < 4; i++) {
        if (!g_ui.slope_body[i]) continue;
        lv_label_set_text(g_ui.slope_body[i], txt[i]);
        lv_obj_set_style_text_color(g_ui.slope_body[i], col[i], LV_PART_MAIN);
    }
}

void carTrain_ui_set_protocol(const Obd2_Data_t *obd)
{
    if (!g_ui.slope_proto) return;
    if (!obd || !obd->connected) {
        lv_label_set_text(g_ui.slope_proto, "CAN 未连接 · 等待 ECU 响应");
        lv_obj_set_style_text_color(g_ui.slope_proto, C_FATAL, LV_PART_MAIN);
        if (g_ui.slope_scene) {
            lv_label_set_text(g_ui.slope_scene, "场景 -- · 相位 --");
            lv_obj_set_style_text_color(g_ui.slope_scene, C_MUTED, LV_PART_MAIN);
        }
        return;
    }
    lv_label_set_text_fmt(g_ui.slope_proto, "SF %u FF %u CF %u FC %u 多帧 %u",
                          (unsigned)obd->isotp_sf, (unsigned)obd->isotp_ff,
                          (unsigned)obd->isotp_cf, (unsigned)obd->isotp_fc,
                          (unsigned)obd->isotp_multiframe_ok);
    lv_obj_set_style_text_color(g_ui.slope_proto, C_TEXT, LV_PART_MAIN);
    if (g_ui.slope_scene) {
        lv_label_set_text_fmt(g_ui.slope_scene, "场景 %s · 相位 P%02d",
                              carTrain_scene_label(obd->scenario), obd->phase);
        lv_obj_set_style_text_color(g_ui.slope_scene,
                                    obd->scenario == 1 ? C_OK : C_WARN,
                                    LV_PART_MAIN);
    }
}

void carTrain_ui_set_last_event(const char *text, bool warn)
{
    if (!text) return;
    if (g_ui.slope_last_event) {
        lv_label_set_text(g_ui.slope_last_event, text);
        lv_obj_set_style_text_color(g_ui.slope_last_event,
                                    warn ? C_FATAL : C_WARN, LV_PART_MAIN);
    }
    if (g_ui.diag_event) {
        char line[128];
        snprintf(line, sizeof(line), "最近：%s", text);
        lv_label_set_text(g_ui.diag_event, line);
        lv_obj_set_style_text_color(g_ui.diag_event,
                                    warn ? C_FATAL : C_WARN, LV_PART_MAIN);
    }
}
