#include "events_init_common.h"

#define CONT_LOGIN_SHOW_X   5
#define CONT_LOGIN_SHOW_Y   5
#define CONT_LOGIN_HIDE_X   (-335)
#define CONT_LOGIN_HIDE_Y   (-237)

static bool g_login_shown = true;

static void anim_cont_login_x(void *obj, int32_t v)
{
    lv_obj_set_x((lv_obj_t *)obj, v);
}

static void anim_cont_login_y(void *obj, int32_t v)
{
    lv_obj_set_y((lv_obj_t *)obj, v);
}

static void login_panel_set(bool show)
{
    lv_obj_t *panel = guider_ui.screen_carTrain_Text_cont_login;
    if (!panel) return;

    int32_t tx = show ? CONT_LOGIN_SHOW_X : CONT_LOGIN_HIDE_X;
    int32_t ty = show ? CONT_LOGIN_SHOW_Y : CONT_LOGIN_HIDE_Y;

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, panel);
    lv_anim_set_exec_cb(&a, anim_cont_login_x);
    lv_anim_set_values(&a, lv_obj_get_x(panel), tx);
    lv_anim_set_time(&a, 300);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_start(&a);

    lv_anim_set_exec_cb(&a, anim_cont_login_y);
    lv_anim_set_values(&a, lv_obj_get_y(panel), ty);
    lv_anim_start(&a);

    g_login_shown = show;
}

static void screen_carTrain_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_SCREEN_LOAD_START:
    {
        set_status_bar(0);
        lv_obj_clear_flag(guider_ui.screen_carTrain_Text_cont_login, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_pos(guider_ui.screen_carTrain_Text_cont_login, CONT_LOGIN_SHOW_X, CONT_LOGIN_SHOW_Y);
        g_login_shown = true;
        break;
    }
    default:
        break;
    }
}

static void screen_carTrain_Text_btn_switch_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        login_panel_set(!g_login_shown);
        break;
    }
    default:
        break;
    }
}

static void screen_carTrain_Text_btn_login_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        login_panel_set(false);
        break;
    }
    default:
        break;
    }
}

static void screen_carTrain_Text_btn_carTrainBK_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_carTrain_Text_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_carTrain (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_carTrain_Text, screen_carTrain_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_Text_btn_switch, screen_carTrain_Text_btn_switch_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_Text_btn_login, screen_carTrain_Text_btn_login_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_Text_btn_carTrainBK, screen_carTrain_Text_btn_carTrainBK_event_handler, LV_EVENT_ALL, ui);
}