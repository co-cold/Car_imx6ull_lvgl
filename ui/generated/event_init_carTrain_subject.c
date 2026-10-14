#include "events_init_common.h"
#include "custom_carTrain.h"

/* 当前选中的卡片: 0=无, 1-5=科目卡 */
static int selected_subject = 0;

/* 把单个 cont 设为选中/未选中背景 */
static void subject_set_selected(lv_obj_t *cont, bool sel)
{
    const lv_img_dsc_t *src = sel ? &_on_200x140 : &_carTrain_bg_200x140;
    lv_obj_set_style_bg_img_src(cont, src, LV_PART_MAIN | LV_STATE_DEFAULT);
}

/* 刷新所有卡片的选中状态 */
static void subject_update_selection(lv_ui *ui)
{
    lv_obj_t *conts[] = {
        ui->screen_carTrain_subject_cont_1,
        ui->screen_carTrain_subject_cont_2,
        ui->screen_carTrain_subject_cont_3,
        ui->screen_carTrain_subject_cont_4,
        ui->screen_carTrain_subject_cont_5
    };
    for (int i = 0; i < 5; i++) {
        subject_set_selected(conts[i], (selected_subject == i + 1));
    }
}

/* 卡片 1~5 的点击回调（cont 和 img 共用） */
static void subject_card_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;

    lv_obj_t *target = lv_event_get_target(e);
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    /* 如果点到了 img/label，找到它的父 cont */
    lv_obj_t *conts[] = {
        ui->screen_carTrain_subject_cont_1,
        ui->screen_carTrain_subject_cont_2,
        ui->screen_carTrain_subject_cont_3,
        ui->screen_carTrain_subject_cont_4,
        ui->screen_carTrain_subject_cont_5
    };
    /* 先直接匹配 cont */
    for (int i = 0; i < 5; i++) {
        if (target == conts[i]) { selected_subject = i + 1; goto done; }
    }
    /* 再匹配 parent（img 被点击时） */
    for (int i = 0; i < 5; i++) {
        if (lv_obj_get_parent(target) == conts[i]) { selected_subject = i + 1; goto done; }
    }
    return;

done:
    subject_update_selection(ui);
}

/* 进入训练 → 仅坡道定点停车(卡5)可跳转，其余暂未实现 */
static void screen_carTrain_subject_btn_start_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;

    if (selected_subject != 5) return; /* TODO: 其他科目后续实现 */

    /* 跳转 slope，模块由 screen load 事件自动初始化 */
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_slope,
                          guider_ui.screen_carTrain_slope_del,
                          &guider_ui.screen_carTrain_subject_del,
                          setup_scr_screen_carTrain_slope,
                          LV_SCR_LOAD_ANIM_OVER_LEFT, 200, 200, false, true);
}

/* 返回 → 登录页 */
static void screen_carTrain_subject_btn_back_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED) return;

    ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_login,
                          guider_ui.screen_carTrain_login_del,
                          &guider_ui.screen_carTrain_subject_del,
                          setup_scr_screen_carTrain_login,
                          LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 200, false, true);
}

/* 页面加载时同步学员编号，默认选中坡道定点停车 */
static void screen_carTrain_subject_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_SCREEN_LOAD_START) return;

    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    /* 同步学员编号 */
    extern char login_buf[8];
    if (ui->screen_carTrain_subject_label_num && login_buf[0] != '\0') {
        lv_label_set_text(ui->screen_carTrain_subject_label_num, login_buf);
    }

    /* 默认选中坡道定点停车(卡5) */
    selected_subject = 5;
    subject_update_selection(ui);
}

void events_init_screen_carTrain_subject(lv_ui *ui)
{
    /* 页面加载 */
    lv_obj_add_event_cb(ui->screen_carTrain_subject,
                        screen_carTrain_subject_event_handler,
                        LV_EVENT_ALL, ui);

    /* 5个科目卡片 → 点击切换背景 */
    lv_obj_t *conts[] = {
        ui->screen_carTrain_subject_cont_1,
        ui->screen_carTrain_subject_cont_2,
        ui->screen_carTrain_subject_cont_3,
        ui->screen_carTrain_subject_cont_4,
        ui->screen_carTrain_subject_cont_5
    };
    lv_obj_t *imgs[] = {
        ui->screen_carTrain_subject_img_1,
        ui->screen_carTrain_subject_img_2,
        ui->screen_carTrain_subject_img_3,
        ui->screen_carTrain_subject_img_4,
        ui->screen_carTrain_subject_img_5
    };
    for (int i = 0; i < 5; i++) {
        lv_obj_add_flag(conts[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(conts[i], subject_card_handler,
                            LV_EVENT_CLICKED, ui);
        /* img 已有 CLICKABLE 标志，直接用 parent 匹配 */
        lv_obj_add_event_cb(imgs[i], subject_card_handler,
                            LV_EVENT_CLICKED, ui);
    }

    /* 进入训练 / 返回 */
    lv_obj_add_event_cb(ui->screen_carTrain_subject_btn_start,
                        screen_carTrain_subject_btn_start_event_handler,
                        LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_subject_btn_back,
                        screen_carTrain_subject_btn_back_event_handler,
                        LV_EVENT_ALL, ui);
}