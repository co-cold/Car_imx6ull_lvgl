#include "events_init_common.h"
#include "custom_carTrain.h"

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

/* 重新开始按钮 */
static void screen_carTrain_slope_btn_restart_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        carTrain_restart_training();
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