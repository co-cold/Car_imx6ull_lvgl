/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"



void setup_scr_screen_carTrain_Text(lv_ui *ui)
{
    //Write codes screen_carTrain
    ui->screen_carTrain_Text = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_carTrain_Text, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_cont_main
    ui->screen_carTrain_Text_cont_main = lv_obj_create(ui->screen_carTrain_Text);
    lv_obj_set_pos(ui->screen_carTrain_Text_cont_main, 0, 0);
    lv_obj_set_size(ui->screen_carTrain_Text_cont_main, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text_cont_main, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_cont_main, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_cont_main, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_cont_main, lv_color_hex(0xFBF6EE), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_cont_main, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_cont_login
    ui->screen_carTrain_Text_cont_login = lv_obj_create(ui->screen_carTrain_Text);
    lv_obj_set_pos(ui->screen_carTrain_Text_cont_login, 5, 5);
    lv_obj_set_size(ui->screen_carTrain_Text_cont_login, 360, 260);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text_cont_login, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_flag(ui->screen_carTrain_Text_cont_login, LV_OBJ_FLAG_HIDDEN);

    //Write style for screen_carTrain_cont_login, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->screen_carTrain_Text_cont_login, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_cont_login, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_cont_login, lv_color_hex(0xF66918), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_cont_login, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_cont_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_cont_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_cont_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_cont_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_cont_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_cont_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_label_stdPwd
    ui->screen_carTrain_Text_label_stdPwd = lv_label_create(ui->screen_carTrain_Text_cont_login);
    lv_label_set_text(ui->screen_carTrain_Text_label_stdPwd, "密码:\n");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_stdPwd, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_stdPwd, 20, 120);
    lv_obj_set_size(ui->screen_carTrain_Text_label_stdPwd, 80, 32);

    //Write style for screen_carTrain_label_stdPwd, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_stdPwd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_stdPwd, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_stdPwd, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_stdPwd, &lv_font_SourceHanSerifSC_Regular_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_stdPwd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_stdPwd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_stdPwd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_stdPwd, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_stdPwd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_label_stdPwd, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_label_stdPwd, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_stdPwd, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_stdPwd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_stdPwd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_stdPwd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_stdPwd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_label_stdNum
    ui->screen_carTrain_Text_label_stdNum = lv_label_create(ui->screen_carTrain_Text_cont_login);
    lv_label_set_text(ui->screen_carTrain_Text_label_stdNum, "学号:");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_stdNum, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_stdNum, 20, 70);
    lv_obj_set_size(ui->screen_carTrain_Text_label_stdNum, 80, 32);

    //Write style for screen_carTrain_label_stdNum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_stdNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_stdNum, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_stdNum, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_stdNum, &lv_font_SourceHanSerifSC_Regular_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_stdNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_stdNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_stdNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_stdNum, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_stdNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_label_stdNum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_label_stdNum, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_stdNum, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_stdNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_stdNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_stdNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_stdNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_ta_stdPwd
    ui->screen_carTrain_Text_ta_stdPwd = lv_textarea_create(ui->screen_carTrain_Text_cont_login);
    lv_textarea_set_text(ui->screen_carTrain_Text_ta_stdPwd, "");
    lv_textarea_set_placeholder_text(ui->screen_carTrain_Text_ta_stdPwd, "");
    lv_textarea_set_password_bullet(ui->screen_carTrain_Text_ta_stdPwd, "*");
    lv_textarea_set_password_mode(ui->screen_carTrain_Text_ta_stdPwd, true);
    lv_textarea_set_one_line(ui->screen_carTrain_Text_ta_stdPwd, true);
    lv_textarea_set_accepted_chars(ui->screen_carTrain_Text_ta_stdPwd, "");
    lv_textarea_set_max_length(ui->screen_carTrain_Text_ta_stdPwd, 32);
#if LV_USE_KEYBOARD != 0 || LV_USE_ZH_KEYBOARD != 0
    lv_obj_add_event_cb(ui->screen_carTrain_Text_ta_stdPwd, ta_event_cb, LV_EVENT_ALL, ui->g_kb_top_layer);
#endif
    lv_obj_set_pos(ui->screen_carTrain_Text_ta_stdPwd, 120, 119);
    lv_obj_set_size(ui->screen_carTrain_Text_ta_stdPwd, 220, 32);

    //Write style for screen_carTrain_ta_stdPwd, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_ta_stdPwd, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_ta_stdPwd, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_ta_stdPwd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_ta_stdPwd, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_ta_stdPwd, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_ta_stdPwd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_ta_stdPwd, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_ta_stdPwd, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_ta_stdPwd, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_Text_ta_stdPwd, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_Text_ta_stdPwd, lv_color_hex(0xe6e6e6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_Text_ta_stdPwd, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_ta_stdPwd, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_ta_stdPwd, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_ta_stdPwd, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_ta_stdPwd, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_ta_stdPwd, 5, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_carTrain_ta_stdPwd, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_ta_stdPwd, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_ta_stdPwd, lv_color_hex(0x2195f6), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_ta_stdPwd, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_ta_stdPwd, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_ta_stdNum
    ui->screen_carTrain_Text_ta_stdNum = lv_textarea_create(ui->screen_carTrain_Text_cont_login);
    lv_textarea_set_text(ui->screen_carTrain_Text_ta_stdNum, "");
    lv_textarea_set_placeholder_text(ui->screen_carTrain_Text_ta_stdNum, "");
    lv_textarea_set_password_bullet(ui->screen_carTrain_Text_ta_stdNum, "*");
    lv_textarea_set_password_mode(ui->screen_carTrain_Text_ta_stdNum, false);
    lv_textarea_set_one_line(ui->screen_carTrain_Text_ta_stdNum, true);
    lv_textarea_set_accepted_chars(ui->screen_carTrain_Text_ta_stdNum, "");
    lv_textarea_set_max_length(ui->screen_carTrain_Text_ta_stdNum, 32);
#if LV_USE_KEYBOARD != 0 || LV_USE_ZH_KEYBOARD != 0
    lv_obj_add_event_cb(ui->screen_carTrain_Text_ta_stdNum, ta_event_cb, LV_EVENT_ALL, ui->g_kb_top_layer);
#endif
    lv_obj_set_pos(ui->screen_carTrain_Text_ta_stdNum, 120, 70);
    lv_obj_set_size(ui->screen_carTrain_Text_ta_stdNum, 220, 32);

    //Write style for screen_carTrain_ta_stdNum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_ta_stdNum, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_ta_stdNum, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_ta_stdNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_ta_stdNum, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_ta_stdNum, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_ta_stdNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_ta_stdNum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_ta_stdNum, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_ta_stdNum, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_Text_ta_stdNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_Text_ta_stdNum, lv_color_hex(0xe6e6e6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_Text_ta_stdNum, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_ta_stdNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_ta_stdNum, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_ta_stdNum, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_ta_stdNum, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_ta_stdNum, 5, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_carTrain_ta_stdNum, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_ta_stdNum, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_ta_stdNum, lv_color_hex(0x2195f6), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_ta_stdNum, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_ta_stdNum, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_btn_login
    ui->screen_carTrain_Text_btn_login = lv_btn_create(ui->screen_carTrain_Text_cont_login);
    ui->screen_carTrain_Text_btn_login_label = lv_label_create(ui->screen_carTrain_Text_btn_login);
    lv_label_set_text(ui->screen_carTrain_Text_btn_login_label, "登录");
    lv_label_set_long_mode(ui->screen_carTrain_Text_btn_login_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_Text_btn_login_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_Text_btn_login, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_Text_btn_login_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_Text_btn_login, 20, 180);
    lv_obj_set_size(ui->screen_carTrain_Text_btn_login, 320, 50);

    //Write style for screen_carTrain_btn_login, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_btn_login, 129, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_btn_login, lv_color_hex(0xFFE2D5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_btn_login, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_btn_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_btn_login, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_btn_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_btn_login, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_btn_login, &lv_font_SourceHanSerifSC_Regular_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_btn_login, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_btn_login, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_btn_switch
    ui->screen_carTrain_Text_btn_switch = lv_btn_create(ui->screen_carTrain_Text_cont_login);
    ui->screen_carTrain_Text_btn_switch_label = lv_label_create(ui->screen_carTrain_Text_btn_switch);
    lv_label_set_text(ui->screen_carTrain_Text_btn_switch_label, "");
    lv_label_set_long_mode(ui->screen_carTrain_Text_btn_switch_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_Text_btn_switch_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_Text_btn_switch, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_Text_btn_switch_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_Text_btn_switch, 338, 237);
    lv_obj_set_size(ui->screen_carTrain_Text_btn_switch, 20, 20);

    //Write style for screen_carTrain_btn_switch, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_btn_switch, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_btn_switch, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_btn_switch, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_btn_switch, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_Text_btn_switch, &_btn_20x20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_Text_btn_switch, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_Text_btn_switch, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_btn_switch, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_btn_switch, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_btn_switch, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_btn_switch, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_label_title
    ui->screen_carTrain_Text_label_title = lv_label_create(ui->screen_carTrain_Text_cont_login);
    lv_label_set_text(ui->screen_carTrain_Text_label_title, "请登录系统");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_title, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_title, 55, 20);
    lv_obj_set_size(ui->screen_carTrain_Text_label_title, 250, 35);

    //Write style for screen_carTrain_label_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_title, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_title, &lv_font_SourceHanSerifSC_Regular_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_tileview_project
    ui->screen_carTrain_Text_tileview_project = lv_tileview_create(ui->screen_carTrain_Text);
    ui->screen_carTrain_Text_tileview_project_tile_01 = lv_tileview_add_tile(ui->screen_carTrain_Text_tileview_project, 0, 0, LV_DIR_BOTTOM);
    ui->screen_carTrain_Text_tileview_project_tile_02 = lv_tileview_add_tile(ui->screen_carTrain_Text_tileview_project, 0, 1, LV_DIR_TOP | LV_DIR_BOTTOM);
    ui->screen_carTrain_Text_tileview_project_tile_03 = lv_tileview_add_tile(ui->screen_carTrain_Text_tileview_project, 0, 2, LV_DIR_TOP | LV_DIR_BOTTOM);
    ui->screen_carTrain_Text_tileview_project_tile_04 = lv_tileview_add_tile(ui->screen_carTrain_Text_tileview_project, 0, 3, LV_DIR_TOP | LV_DIR_BOTTOM);
    ui->screen_carTrain_Text_tileview_project_tile_05 = lv_tileview_add_tile(ui->screen_carTrain_Text_tileview_project, 0, 4, LV_DIR_TOP);
    lv_obj_set_pos(ui->screen_carTrain_Text_tileview_project, 380, 90);
    lv_obj_set_size(ui->screen_carTrain_Text_tileview_project, 400, 300);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text_tileview_project, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_tileview_project, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->screen_carTrain_Text_tileview_project, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_tileview_project, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_tileview_project, lv_color_hex(0xFBF6EE), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_tileview_project, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_tileview_project, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_carTrain_tileview_project, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->screen_carTrain_Text_tileview_project, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_tileview_project, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_tileview_project, lv_color_hex(0xeaeff3), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_tileview_project, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);



    //Write codes screen_carTrain_label_proTitle01
    ui->screen_carTrain_Text_label_proTitle01 = lv_label_create(ui->screen_carTrain_Text_tileview_project_tile_01);
    lv_label_set_text(ui->screen_carTrain_Text_label_proTitle01, "倒车入库");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_proTitle01, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_proTitle01, 30, 20);
    lv_obj_set_size(ui->screen_carTrain_Text_label_proTitle01, 230, 40);

    //Write style for screen_carTrain_label_proTitle01, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_proTitle01, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_proTitle01, &lv_font_SourceHanSerifSC_Regular_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_proTitle01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_proTitle01, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_proTitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_cont_proMain01
    ui->screen_carTrain_Text_cont_proMain01 = lv_obj_create(ui->screen_carTrain_Text_tileview_project_tile_01);
    lv_obj_set_pos(ui->screen_carTrain_Text_cont_proMain01, 25, 80);
    lv_obj_set_size(ui->screen_carTrain_Text_cont_proMain01, 350, 150);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text_cont_proMain01, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_cont_proMain01, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_cont_proMain01, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_Text_cont_proMain01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_Text_cont_proMain01, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_Text_cont_proMain01, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_cont_proMain01, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_cont_proMain01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_cont_proMain01, lv_color_hex(0xFEE1D3), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_cont_proMain01, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_cont_proMain01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_cont_proMain01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_cont_proMain01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_cont_proMain01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_cont_proMain01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);



    //Write codes screen_carTrain_label_proTile02
    ui->screen_carTrain_Text_label_proTile02 = lv_label_create(ui->screen_carTrain_Text_tileview_project_tile_02);
    lv_label_set_text(ui->screen_carTrain_Text_label_proTile02, "侧方停车");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_proTile02, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_proTile02, 30, 20);
    lv_obj_set_size(ui->screen_carTrain_Text_label_proTile02, 230, 40);

    //Write style for screen_carTrain_label_proTile02, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_proTile02, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_proTile02, &lv_font_SourceHanSerifSC_Regular_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_proTile02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_proTile02, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_proTile02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_cont_proMain02
    ui->screen_carTrain_Text_cont_proMain02 = lv_obj_create(ui->screen_carTrain_Text_tileview_project_tile_02);
    lv_obj_set_pos(ui->screen_carTrain_Text_cont_proMain02, 25, 80);
    lv_obj_set_size(ui->screen_carTrain_Text_cont_proMain02, 350, 150);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text_cont_proMain02, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_cont_proMain02, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_cont_proMain02, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_Text_cont_proMain02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_Text_cont_proMain02, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_Text_cont_proMain02, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_cont_proMain02, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_cont_proMain02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_cont_proMain02, lv_color_hex(0xFEE1D3), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_cont_proMain02, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_cont_proMain02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_cont_proMain02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_cont_proMain02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_cont_proMain02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_cont_proMain02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);



    //Write codes screen_carTrain_label_proTile03
    ui->screen_carTrain_Text_label_proTile03 = lv_label_create(ui->screen_carTrain_Text_tileview_project_tile_03);
    lv_label_set_text(ui->screen_carTrain_Text_label_proTile03, "坡道定点停车和起步");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_proTile03, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_proTile03, 30, 20);
    lv_obj_set_size(ui->screen_carTrain_Text_label_proTile03, 230, 40);

    //Write style for screen_carTrain_label_proTile03, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_proTile03, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_proTile03, &lv_font_SourceHanSerifSC_Regular_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_proTile03, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_proTile03, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_proTile03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_cont_proMain03
    ui->screen_carTrain_Text_cont_proMain03 = lv_obj_create(ui->screen_carTrain_Text_tileview_project_tile_03);
    lv_obj_set_pos(ui->screen_carTrain_Text_cont_proMain03, 25, 80);
    lv_obj_set_size(ui->screen_carTrain_Text_cont_proMain03, 350, 150);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text_cont_proMain03, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_cont_proMain03, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_cont_proMain03, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_Text_cont_proMain03, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_Text_cont_proMain03, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_Text_cont_proMain03, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_cont_proMain03, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_cont_proMain03, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_cont_proMain03, lv_color_hex(0xFEE1D3), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_cont_proMain03, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_cont_proMain03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_cont_proMain03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_cont_proMain03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_cont_proMain03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_cont_proMain03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);



    //Write codes screen_carTrain_label_proTile04
    ui->screen_carTrain_Text_label_proTile04 = lv_label_create(ui->screen_carTrain_Text_tileview_project_tile_04);
    lv_label_set_text(ui->screen_carTrain_Text_label_proTile04, "直角转弯");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_proTile04, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_proTile04, 30, 20);
    lv_obj_set_size(ui->screen_carTrain_Text_label_proTile04, 230, 40);

    //Write style for screen_carTrain_label_proTile04, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_proTile04, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_proTile04, &lv_font_SourceHanSerifSC_Regular_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_proTile04, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_proTile04, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_proTile04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_cont_proMain04
    ui->screen_carTrain_Text_cont_proMain04 = lv_obj_create(ui->screen_carTrain_Text_tileview_project_tile_04);
    lv_obj_set_pos(ui->screen_carTrain_Text_cont_proMain04, 25, 80);
    lv_obj_set_size(ui->screen_carTrain_Text_cont_proMain04, 350, 150);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text_cont_proMain04, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_cont_proMain04, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_cont_proMain04, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_Text_cont_proMain04, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_Text_cont_proMain04, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_Text_cont_proMain04, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_cont_proMain04, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_cont_proMain04, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_cont_proMain04, lv_color_hex(0xFEE1D3), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_cont_proMain04, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_cont_proMain04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_cont_proMain04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_cont_proMain04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_cont_proMain04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_cont_proMain04, 0, LV_PART_MAIN|LV_STATE_DEFAULT);



    //Write codes screen_carTrain_label_proTile05
    ui->screen_carTrain_Text_label_proTile05 = lv_label_create(ui->screen_carTrain_Text_tileview_project_tile_05);
    lv_label_set_text(ui->screen_carTrain_Text_label_proTile05, "曲线行驶");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_proTile05, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_proTile05, 30, 20);
    lv_obj_set_size(ui->screen_carTrain_Text_label_proTile05, 230, 40);

    //Write style for screen_carTrain_label_proTile05, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_proTile05, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_proTile05, &lv_font_SourceHanSerifSC_Regular_24, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_proTile05, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_proTile05, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_cont_proTile05
    ui->screen_carTrain_Text_cont_proTile05 = lv_obj_create(ui->screen_carTrain_Text_tileview_project_tile_05);
    lv_obj_set_pos(ui->screen_carTrain_Text_cont_proTile05, 25, 80);
    lv_obj_set_size(ui->screen_carTrain_Text_cont_proTile05, 350, 150);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_Text_cont_proTile05, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_cont_proTile05, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_cont_proTile05, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_Text_cont_proTile05, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_Text_cont_proTile05, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_Text_cont_proTile05, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_cont_proTile05, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_cont_proTile05, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_cont_proTile05, lv_color_hex(0xFEE1D3), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_cont_proTile05, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_cont_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_cont_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_cont_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_cont_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_cont_proTile05, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_label_projectNum2
    ui->screen_carTrain_Text_label_projectNum2 = lv_label_create(ui->screen_carTrain_Text);
    lv_label_set_text(ui->screen_carTrain_Text_label_projectNum2, "/ 5");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_projectNum2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_projectNum2, 435, 48);
    lv_obj_set_size(ui->screen_carTrain_Text_label_projectNum2, 30, 30);

    //Write style for screen_carTrain_label_projectNum2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_projectNum2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_projectNum2, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_projectNum2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_projectNum2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_projectNum2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_label_projectNum1
    ui->screen_carTrain_Text_label_projectNum1 = lv_label_create(ui->screen_carTrain_Text);
    lv_label_set_text(ui->screen_carTrain_Text_label_projectNum1, "1");
    lv_label_set_long_mode(ui->screen_carTrain_Text_label_projectNum1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_Text_label_projectNum1, 400, 30);
    lv_obj_set_size(ui->screen_carTrain_Text_label_projectNum1, 50, 50);

    //Write style for screen_carTrain_label_projectNum1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_label_projectNum1, lv_color_hex(0xF66918), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_label_projectNum1, &lv_font_SourceHanSerifSC_Regular_40, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_label_projectNum1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_label_projectNum1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_Text_label_projectNum1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_btn_carTrainBK
    ui->screen_carTrain_Text_btn_carTrainBK = lv_btn_create(ui->screen_carTrain_Text);
    ui->screen_carTrain_Text_btn_carTrainBK_label = lv_label_create(ui->screen_carTrain_Text_btn_carTrainBK);
    lv_label_set_text(ui->screen_carTrain_Text_btn_carTrainBK_label, "退出");
    lv_label_set_long_mode(ui->screen_carTrain_Text_btn_carTrainBK_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_Text_btn_carTrainBK_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_Text_btn_carTrainBK, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_Text_btn_carTrainBK_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_Text_btn_carTrainBK, 700, 15);
    lv_obj_set_size(ui->screen_carTrain_Text_btn_carTrainBK, 90, 40);

    //Write style for screen_carTrain_btn_carTrainBK, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_Text_btn_carTrainBK, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_Text_btn_carTrainBK, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_Text_btn_carTrainBK, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_Text_btn_carTrainBK, lv_color_hex(0xFEE1D3), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_Text_btn_carTrainBK, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_Text_btn_carTrainBK, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_Text_btn_carTrainBK, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_Text_btn_carTrainBK, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_Text_btn_carTrainBK, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_Text_btn_carTrainBK, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_carTrain.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_carTrain_Text);

    //Init events for screen.
    events_init_screen_carTrain(ui);
}