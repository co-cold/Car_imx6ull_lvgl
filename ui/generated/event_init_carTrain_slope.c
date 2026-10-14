#include "events_init_common.h"
#include "custom_carTrain.h"

/* 规则弹窗控件 */
static lv_obj_t *g_rules_popup = NULL;

/* 关闭规则弹窗 */
static void rules_popup_close(lv_event_t *e)
{
    (void)e;
    if (g_rules_popup && lv_obj_is_valid(g_rules_popup)) {
        lv_obj_del(g_rules_popup);
        g_rules_popup = NULL;
    }
}

/* 查看规则 → 弹出扣分细则 */
static void screen_carTrain_slope_btn_restart_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;

    /* 已打开则关掉 */
    if (g_rules_popup && lv_obj_is_valid(g_rules_popup)) {
        lv_obj_del(g_rules_popup);
        g_rules_popup = NULL;
        return;
    }

    lv_obj_t *screen = lv_scr_act();

    /* 半透明遮罩 */
    lv_obj_t *overlay = lv_obj_create(screen);
    lv_obj_set_size(overlay, 800, 480);
    lv_obj_set_pos(overlay, 0, 0);
    lv_obj_set_style_bg_opa(overlay, 128, LV_PART_MAIN);
    lv_obj_set_style_bg_color(overlay, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_border_width(overlay, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(overlay, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(overlay, rules_popup_close, LV_EVENT_CLICKED, NULL);

    /* 弹窗卡片 */
    lv_obj_t *card = lv_obj_create(overlay);
    lv_obj_set_size(card, 440, 380);
    lv_obj_center(card);
    lv_obj_set_style_bg_opa(card, 255, LV_PART_MAIN);
    lv_obj_set_style_bg_color(card, lv_color_hex(0x1A1A2E), LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(card, lv_color_hex(0x0E9CB4), LV_PART_MAIN);
    lv_obj_set_style_radius(card, 10, LV_PART_MAIN);
    lv_obj_set_style_pad_all(card, 15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);

    /* 标题 */
    lv_obj_t *title = lv_label_create(card);
    lv_label_set_text(title, "扣 分 规 则");
    lv_obj_set_style_text_font(title, custom_font_get(), LV_PART_MAIN);
    lv_obj_set_style_text_color(title, lv_color_hex(0x0E9CB4), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 5);

    /* 分割线 */
    lv_obj_t *line = lv_obj_create(card);
    lv_obj_set_size(line, 400, 1);
    lv_obj_align(line, LV_ALIGN_TOP_MID, 0, 40);
    lv_obj_set_style_border_width(line, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(line, 128, LV_PART_MAIN);
    lv_obj_set_style_bg_color(line, lv_color_hex(0x0E9CB4), LV_PART_MAIN);

    /* 规则文本 */
    const char *rules =
        "R03  前保险杠超出 50cm → 不合格\n"
        "R04  前保险杠偏差 ≤50cm → 扣10分\n"
        "R05  右边距 >50cm → 不合格\n"
        "R06  右边距 30~50cm → 扣10分\n"
        "R07  后溜 >30cm → 不合格\n"
        "R08  后溜 ≤30cm → 扣10分\n"
        "R09  起步超时 30秒 → 不合格\n"
        "R10  停车未拉手刹 → 扣10分\n"
        "R11  未开左转向灯 → 扣10分\n"
        "R12  转向灯不足 3秒 → 扣10分\n"
        "R13  熄火 → 扣10分\n"
        "R14  压道路边缘实线 → 不合格\n"
        "R15  停车未挂空挡 → 扣10分\n"
        "R16  起步档位不正确 → 扣10分";

    /* 可滚动规则区域 */
    lv_obj_t *scroll = lv_obj_create(card);
    lv_obj_set_size(scroll, 400, 240);
    lv_obj_align(scroll, LV_ALIGN_TOP_MID, 0, 50);
    lv_obj_set_style_bg_opa(scroll, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(scroll, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(scroll, 0, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(scroll, LV_SCROLLBAR_MODE_ON);
    lv_obj_set_scroll_dir(scroll, LV_DIR_VER);

    lv_obj_t *text = lv_label_create(scroll);
    lv_label_set_text(text, rules);
    lv_obj_set_style_text_font(text, custom_font_get(), LV_PART_MAIN);
    lv_obj_set_style_text_color(text, lv_color_hex(0xCCCCCC), LV_PART_MAIN);
    lv_obj_set_style_text_line_space(text, 6, LV_PART_MAIN);
    lv_obj_set_width(text, 390);

    /* 关闭按钮 */
    lv_obj_t *btn = lv_btn_create(card);
    lv_obj_set_size(btn, 100, 36);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x0E9CB4), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(btn, 255, LV_PART_MAIN);
    lv_obj_set_style_radius(btn, 5, LV_PART_MAIN);
    lv_obj_set_style_border_width(btn, 0, LV_PART_MAIN);
    lv_obj_add_event_cb(btn, rules_popup_close, LV_EVENT_CLICKED, NULL);

    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "关闭");
    lv_obj_set_style_text_font(btn_label, custom_font_get(), LV_PART_MAIN);
    lv_obj_set_style_text_color(btn_label, lv_color_white(), LV_PART_MAIN);
    lv_obj_center(btn_label);

    g_rules_popup = overlay;
}

/* slope 页面加载 → 初始化/重初始化模块 */
static void screen_carTrain_slope_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_SCREEN_LOAD_START) {
        carTrain_slope_init(&guider_ui);
    }
}

/* 返回按钮 → 科目选择 */
static void screen_carTrain_slope_btn_back_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        carTrain_slope_deinit();
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_subject,
                              guider_ui.screen_carTrain_subject_del,
                              &guider_ui.screen_carTrain_slope_del,
                              setup_scr_screen_carTrain_subject,
                              LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

/* 开始训练按钮 */
static void screen_carTrain_slope_btn_start_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        carTrain_start_training();
        break;
    }
    default:
        break;
    }
}

/* 暂停/继续按钮 */
static void screen_carTrain_slope_btn_stop_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        carTrain_pause_training();
        break;
    }
    default:
        break;
    }
}

/* 结束训练按钮 */
static void screen_carTrain_slope_btn_end_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        carTrain_end_training();
        break;
    }
    default:
        break;
    }
}

void events_init_screen_carTrain_slope (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_carTrain_slope,
                        screen_carTrain_slope_event_handler,
                        LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_back,
                        screen_carTrain_slope_btn_back_event_handler,
                        LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_start,
                        screen_carTrain_slope_btn_start_event_handler,
                        LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_stop,
                        screen_carTrain_slope_btn_stop_event_handler,
                        LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_end,
                        screen_carTrain_slope_btn_end_event_handler,
                        LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_slope_btn_restart,
                        screen_carTrain_slope_btn_restart_event_handler,
                        LV_EVENT_ALL, ui);
}