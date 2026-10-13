#include "events_init_common.h"
#include <stdio.h>
#include <string.h>

/* 输入缓冲区: 6位学员编号 + 结尾 \0 */
char login_buf[8] = {0};
static int  login_len = 0;

/* 刷新输入框文本 */
static void login_update_label(lv_ui *ui)
{
    if (ui->screen_carTrain_login_label_taNum) {
        if (login_len == 0) {
            lv_label_set_text(ui->screen_carTrain_login_label_taNum, "");
        } else {
            lv_label_set_text(ui->screen_carTrain_login_label_taNum, login_buf);
        }
    }
}

/* 屏幕加载 */
static void screen_carTrain_login_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_SCREEN_LOAD_START:
    {
        set_status_bar(0);
        break;
    }
    case LV_EVENT_GESTURE:
    {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        switch (dir) {
        case LV_DIR_TOP:
        {
            lv_indev_wait_release(lv_indev_get_act());
            ui_load_scr_animation(&guider_ui, &guider_ui.screen_home,
                                  guider_ui.screen_home_del,
                                  &guider_ui.screen_carTrain_login_del,
                                  setup_scr_screen_home,
                                  LV_SCR_LOAD_ANIM_MOVE_LEFT, 200, 200, false, true);
            break;
        }
        default:
            break;
        }
        break;
    }
    default:
        break;
    }
}

/* 数字键通用回调: 0-9 */
static void login_digit_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;

    if (login_len >= 6) return; /* 最多6位 */

    lv_obj_t *btn = lv_event_get_target(e);
    const char *digit = lv_label_get_text(lv_obj_get_child(btn, 0));
    if (!digit) return;

    login_buf[login_len++] = digit[0];
    login_buf[login_len] = '\0';

    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    login_update_label(ui);
}

/* 删除键: 退一格 */
static void login_delete_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;
    if (login_len > 0) {
        login_len--;
        login_buf[login_len] = '\0';
    }
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    login_update_label(ui);
}

/* 清空键 */
static void login_empty_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;
    login_len = 0;
    memset(login_buf, 0, sizeof(login_buf));
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    login_update_label(ui);
}

/* 一键登录 → 填入 2026001 并跳转 */
static void login_onekey_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;

    snprintf(login_buf, sizeof(login_buf), "2026001");
    login_len = 7;
    login_buf[7] = '\0';

    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    login_update_label(ui);

    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_subject,
                          guider_ui.screen_carTrain_subject_del,
                          &guider_ui.screen_carTrain_login_del,
                          setup_scr_screen_carTrain_subject,
                          LV_SCR_LOAD_ANIM_OVER_LEFT, 200, 200, false, true);
}

/* 登录按钮 → 检查是否输入了6位编号 */
static void login_confirm_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;

    if (login_len < 6) {
        /* TODO: 提示"请输入6位学员编号"，后续接入语音/弹窗 */
        return;
    }

    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_subject,
                          guider_ui.screen_carTrain_subject_del,
                          &guider_ui.screen_carTrain_login_del,
                          setup_scr_screen_carTrain_subject,
                          LV_SCR_LOAD_ANIM_OVER_LEFT, 200, 200, false, true);
}

void events_init_screen_carTrain_login(lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_carTrain_login,
                        screen_carTrain_login_event_handler,
                        LV_EVENT_ALL, ui);

    /* 数字键 0-9 */
    lv_obj_t *digit_btns[] = {
        ui->screen_carTrain_login_btn_0,
        ui->screen_carTrain_login_btn_1,
        ui->screen_carTrain_login_btn_2,
        ui->screen_carTrain_login_btn_3,
        ui->screen_carTrain_login_btn_4,
        ui->screen_carTrain_login_btn_5,
        ui->screen_carTrain_login_btn_6,
        ui->screen_carTrain_login_btn_7,
        ui->screen_carTrain_login_btn_8,
        ui->screen_carTrain_login_btn_9
    };
    for (int i = 0; i < 10; i++) {
        lv_obj_add_event_cb(digit_btns[i], login_digit_handler,
                            LV_EVENT_ALL, ui);
    }

    /* 删除 / 清空 */
    lv_obj_add_event_cb(ui->screen_carTrain_login_btn_delete,
                        login_delete_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_login_btn_empty,
                        login_empty_handler, LV_EVENT_ALL, ui);

    /* 一键登录 / 登录 */
    lv_obj_add_event_cb(ui->screen_carTrain_login_btn_login01,
                        login_onekey_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_login_btn_login02,
                        login_confirm_handler, LV_EVENT_ALL, ui);
}