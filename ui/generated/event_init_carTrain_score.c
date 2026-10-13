#include "events_init_common.h"
#include "custom_carTrain.h"
#include <stdio.h>
#include <string.h>

/* 页面加载时填充成绩数据 */
static void screen_carTrain_score_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_SCREEN_LOAD_START:
    {
        const score_result_t *result = carTrain_get_result();
        if (!result) break;

        lv_ui *ui = carTrain_get_ui();
        if (!ui) break;

        /* 学员编号 */
        if (ui->screen_carTrain_score_label_num) {
            lv_label_set_text(ui->screen_carTrain_score_label_num, result->student_id);
        }

        /* 总分 */
        if (ui->screen_carTrain_score_label_score) {
            char buf[16];
            snprintf(buf, sizeof(buf), "%d", result->total_score);
            lv_label_set_text(ui->screen_carTrain_score_label_score, buf);
        }

        /* 合格/不合格 */
        if (ui->screen_carTrain_score_label_4) {
            lv_obj_set_style_text_font(ui->screen_carTrain_score_label_4,
                                       custom_font_get(), LV_PART_MAIN);
            lv_label_set_text(ui->screen_carTrain_score_label_4,
                              result->passed ? "成绩合格" : "成绩不合格");
        }

        /* 评级 */
        if (ui->screen_carTrain_score_label_title03) {
            lv_obj_set_style_text_font(ui->screen_carTrain_score_label_title03,
                                       custom_font_get(), LV_PART_MAIN);
            const char *grade = "不合格";
            if (result->total_score >= 90) grade = "优秀";
            else if (result->total_score >= 80) grade = "良好";
            lv_label_set_text(ui->screen_carTrain_score_label_title03, grade);
        }

        /* 扣分明细（拼接事件列表） */
        if (ui->screen_carTrain_score_label_7) {
            lv_obj_set_style_text_font(ui->screen_carTrain_score_label_7,
                                       custom_font_get(), LV_PART_MAIN);
            char list_buf[256] = {0};
            int offset = 0;
            for (int i = 0; i < result->event_count && offset < 240; i++) {
                const score_event_t *ev = &result->events[i];
                int written = snprintf(list_buf + offset,
                                       sizeof(list_buf) - (size_t)offset,
                                       "%s %s\n",
                                       ev->is_fatal ? "[不合格]" : "[扣分]",
                                       ev->description);
                if (written > 0) offset += written;
            }
            if (offset == 0) {
                snprintf(list_buf, sizeof(list_buf), "无扣分项");
            }
            lv_label_set_text(ui->screen_carTrain_score_label_7, list_buf);
        }

        /* 训练时长 */
        if (ui->screen_carTrain_score_label_8) {
            lv_obj_set_style_text_font(ui->screen_carTrain_score_label_8,
                                       custom_font_get(), LV_PART_MAIN);
            char buf[32];
            snprintf(buf, sizeof(buf), "用时 %u 秒", result->elapsed_time_s);
            lv_label_set_text(ui->screen_carTrain_score_label_8, buf);
        }
        break;
    }
    default:
        break;
    }
}

/* 重训按钮 → 回到 slope 页面（screen load 事件会触发重新初始化） */
static void screen_carTrain_score_btn_restart_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        /* 标记重初始化，slope 页面加载时会重建 camera + 复位引擎 */
        carTrain_mark_reinit();

        ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_slope,
                              guider_ui.screen_carTrain_slope_del,
                              &guider_ui.screen_carTrain_score_del,
                              setup_scr_screen_carTrain_slope,
                              LV_SCR_LOAD_ANIM_MOVE_LEFT, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

/* 返回菜单 → 科目选择（清理所有服务进程） */
static void screen_carTrain_score_btn_back_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        carTrain_slope_deinit();

        ui_load_scr_animation(&guider_ui, &guider_ui.screen_carTrain_subject,
                              guider_ui.screen_carTrain_subject_del,
                              &guider_ui.screen_carTrain_score_del,
                              setup_scr_screen_carTrain_subject,
                              LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_carTrain_score (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_carTrain_score,
                        screen_carTrain_score_event_handler,
                        LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_score_btn_restart,
                        screen_carTrain_score_btn_restart_event_handler,
                        LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_carTrain_score_btn_back,
                        screen_carTrain_score_btn_back_event_handler,
                        LV_EVENT_ALL, ui);
}