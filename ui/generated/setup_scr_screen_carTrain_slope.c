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



void setup_scr_screen_carTrain_slope(lv_ui *ui)
{
    //Write codes screen_carTrain_slope
    ui->screen_carTrain_slope = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_carTrain_slope, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_cont_1
    ui->screen_carTrain_slope_cont_1 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_1, 0, 0);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_1, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_slope_cont_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_slope_cont_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_slope_cont_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_cont_1, lv_color_hex(0x0E192B), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_slope_cont_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_line
    ui->screen_carTrain_slope_img_line = lv_img_create(ui->screen_carTrain_slope);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_line, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_line, &_title_alpha_790x5);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_line, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_line, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_line, 5, 35);
    lv_obj_set_size(ui->screen_carTrain_slope_img_line, 790, 5);

    //Write style for screen_carTrain_slope_img_line, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_line, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_line, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_line, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_line, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_title02BGD
    ui->screen_carTrain_slope_img_title02BGD = lv_img_create(ui->screen_carTrain_slope);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_title02BGD, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_title02BGD, &_title_alpha_240x35);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_title02BGD, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_title02BGD, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_title02BGD, 280, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_img_title02BGD, 240, 35);

    //Write style for screen_carTrain_slope_img_title02BGD, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_title02BGD, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_title02BGD, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_title02BGD, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_title02BGD, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_title02
    ui->screen_carTrain_slope_label_title02 = lv_label_create(ui->screen_carTrain_slope);
    lv_label_set_text(ui->screen_carTrain_slope_label_title02, "坡道定点停车与起步");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_title02, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_title02, 300, 12);
    lv_obj_set_size(ui->screen_carTrain_slope_label_title02, 200, 30);

    //Write style for screen_carTrain_slope_label_title02, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_title02, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_title02, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_title02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_title02, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_title01
    ui->screen_carTrain_slope_label_title01 = lv_label_create(ui->screen_carTrain_slope);
    lv_label_set_text(ui->screen_carTrain_slope_label_title01, "学员编号");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_title01, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_title01, 40, 12);
    lv_obj_set_size(ui->screen_carTrain_slope_label_title01, 100, 32);

    //Write style for screen_carTrain_slope_label_title01, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_title01, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_title01, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_title01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_title01, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_num
    ui->screen_carTrain_slope_label_num = lv_label_create(ui->screen_carTrain_slope);
    lv_label_set_text(ui->screen_carTrain_slope_label_num, "2026001");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_num, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_num, 120, 12);
    lv_obj_set_size(ui->screen_carTrain_slope_label_num, 100, 32);

    //Write style for screen_carTrain_slope_label_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_num, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_num, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_version
    ui->screen_carTrain_slope_label_version = lv_label_create(ui->screen_carTrain_slope);
    lv_label_set_text(ui->screen_carTrain_slope_label_version, "系统版本 1.0");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_version, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_version, 620, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_label_version, 100, 32);

    //Write style for screen_carTrain_slope_label_version, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_version, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_version, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_version, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_version, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_cont_2
    ui->screen_carTrain_slope_cont_2 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_2, 600, 110);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_2, 176, 65);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_2, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_slope_cont_2, &_carTrain_bg_176x65, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_slope_cont_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_1
    ui->screen_carTrain_slope_label_1 = lv_label_create(ui->screen_carTrain_slope_cont_2);
    lv_label_set_text(ui->screen_carTrain_slope_label_1, "起步倒计时");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_1, 5, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_label_1, 100, 30);

    //Write style for screen_carTrain_slope_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_1, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_countDown
    ui->screen_carTrain_slope_label_countDown = lv_label_create(ui->screen_carTrain_slope_cont_2);
    lv_label_set_text(ui->screen_carTrain_slope_label_countDown, "29s");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_countDown, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_countDown, 80, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_label_countDown, 100, 32);

    //Write style for screen_carTrain_slope_label_countDown, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_countDown, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_countDown, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_countDown, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_countDown, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_bar_countDown
    ui->screen_carTrain_slope_bar_countDown = lv_bar_create(ui->screen_carTrain_slope_cont_2);
    lv_obj_set_style_anim_time(ui->screen_carTrain_slope_bar_countDown, 1000, 0);
    lv_bar_set_mode(ui->screen_carTrain_slope_bar_countDown, LV_BAR_MODE_NORMAL);
    lv_bar_set_range(ui->screen_carTrain_slope_bar_countDown, 0, 30);
    lv_bar_set_value(ui->screen_carTrain_slope_bar_countDown, 29, LV_ANIM_OFF);
    lv_obj_set_pos(ui->screen_carTrain_slope_bar_countDown, 10, 40);
    lv_obj_set_size(ui->screen_carTrain_slope_bar_countDown, 160, 12);

    //Write style for screen_carTrain_slope_bar_countDown, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_bar_countDown, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_bar_countDown, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_slope_bar_countDown, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_bar_countDown, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_bar_countDown, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_carTrain_slope_bar_countDown, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_bar_countDown, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_bar_countDown, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_slope_bar_countDown, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_bar_countDown, 10, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_cont_3
    ui->screen_carTrain_slope_cont_3 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_3, 600, 60);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_3, 176, 38);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_3, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_slope_cont_3, &_carTrain_bg_176x38, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_slope_cont_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_2
    ui->screen_carTrain_slope_label_2 = lv_label_create(ui->screen_carTrain_slope_cont_3);
    lv_label_set_text(ui->screen_carTrain_slope_label_2, "坡度");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_2, 5, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_label_2, 40, 30);

    //Write style for screen_carTrain_slope_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_2, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_slop
    ui->screen_carTrain_slope_label_slop = lv_label_create(ui->screen_carTrain_slope_cont_3);
    lv_label_set_text(ui->screen_carTrain_slope_label_slop, "10°");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_slop, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_slop, 50, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_label_slop, 50, 30);

    //Write style for screen_carTrain_slope_label_slop, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_slop, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_slop, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_slop, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_slop, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_slop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_canvas_cam
    ui->screen_carTrain_slope_canvas_cam = lv_canvas_create(ui->screen_carTrain_slope);
    static lv_color_t buf_screen_carTrain_slope_canvas_cam[LV_CANVAS_BUF_SIZE_TRUE_COLOR(176, 144)];
    lv_canvas_set_buffer(ui->screen_carTrain_slope_canvas_cam, buf_screen_carTrain_slope_canvas_cam, 176, 144, LV_IMG_CF_TRUE_COLOR);
    lv_canvas_fill_bg(ui->screen_carTrain_slope_canvas_cam, lv_color_hex(0x000000), 255);
    lv_obj_set_pos(ui->screen_carTrain_slope_canvas_cam, 600, 310);
    lv_obj_set_size(ui->screen_carTrain_slope_canvas_cam, 176, 144);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_canvas_cam, LV_SCROLLBAR_MODE_OFF);

    //Write codes screen_carTrain_slope_cont_4
    ui->screen_carTrain_slope_cont_4 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_4, 600, 190);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_4, 176, 100);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_4, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_slope_cont_4, &_carTrain_bg_176x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_slope_cont_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_5
    ui->screen_carTrain_slope_label_5 = lv_label_create(ui->screen_carTrain_slope_cont_4);
    lv_label_set_text(ui->screen_carTrain_slope_label_5, "实时扣分");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_5, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_5, 38, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_label_5, 100, 32);

    //Write style for screen_carTrain_slope_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_5, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_5, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_countScore
    ui->screen_carTrain_slope_label_countScore = lv_label_create(ui->screen_carTrain_slope_cont_4);
    lv_label_set_text(ui->screen_carTrain_slope_label_countScore, "0");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_countScore, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_countScore, 64, 35);
    lv_obj_set_size(ui->screen_carTrain_slope_label_countScore, 50, 50);

    //Write style for screen_carTrain_slope_label_countScore, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_countScore, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_countScore, &lv_font_SourceHanSerifSC_Regular_50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_countScore, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_countScore, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_countScore, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_btn_start
    ui->screen_carTrain_slope_btn_start = lv_btn_create(ui->screen_carTrain_slope);
    ui->screen_carTrain_slope_btn_start_label = lv_label_create(ui->screen_carTrain_slope_btn_start);
    lv_label_set_text(ui->screen_carTrain_slope_btn_start_label, "开始训练");
    lv_label_set_long_mode(ui->screen_carTrain_slope_btn_start_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_slope_btn_start_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_slope_btn_start, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_slope_btn_start_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_slope_btn_start, 30, 410);
    lv_obj_set_size(ui->screen_carTrain_slope_btn_start, 100, 40);

    //Write style for screen_carTrain_slope_btn_start, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_btn_start, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_btn_start, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_slope_btn_start, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_btn_start, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_btn_start, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_btn_start, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_btn_start, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_btn_start, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_btn_start, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_btn_start, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_btn_stop
    ui->screen_carTrain_slope_btn_stop = lv_btn_create(ui->screen_carTrain_slope);
    ui->screen_carTrain_slope_btn_stop_label = lv_label_create(ui->screen_carTrain_slope_btn_stop);
    lv_label_set_text(ui->screen_carTrain_slope_btn_stop_label, "暂停");
    lv_label_set_long_mode(ui->screen_carTrain_slope_btn_stop_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_slope_btn_stop_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_slope_btn_stop, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_slope_btn_stop_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_slope_btn_stop, 145, 410);
    lv_obj_set_size(ui->screen_carTrain_slope_btn_stop, 80, 40);

    //Write style for screen_carTrain_slope_btn_stop, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_btn_stop, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_btn_stop, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_slope_btn_stop, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_btn_stop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_btn_stop, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_btn_stop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_btn_stop, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_btn_stop, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_btn_stop, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_btn_stop, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_btn_end
    ui->screen_carTrain_slope_btn_end = lv_btn_create(ui->screen_carTrain_slope);
    ui->screen_carTrain_slope_btn_end_label = lv_label_create(ui->screen_carTrain_slope_btn_end);
    lv_label_set_text(ui->screen_carTrain_slope_btn_end_label, "结束训练");
    lv_label_set_long_mode(ui->screen_carTrain_slope_btn_end_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_slope_btn_end_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_slope_btn_end, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_slope_btn_end_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_slope_btn_end, 240, 410);
    lv_obj_set_size(ui->screen_carTrain_slope_btn_end, 100, 40);

    //Write style for screen_carTrain_slope_btn_end, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_btn_end, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_btn_end, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_slope_btn_end, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_btn_end, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_btn_end, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_btn_end, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_btn_end, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_btn_end, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_btn_end, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_btn_end, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_btn_restart
    ui->screen_carTrain_slope_btn_restart = lv_btn_create(ui->screen_carTrain_slope);
    ui->screen_carTrain_slope_btn_restart_label = lv_label_create(ui->screen_carTrain_slope_btn_restart);
    lv_label_set_text(ui->screen_carTrain_slope_btn_restart_label, "查看规则");
    lv_label_set_long_mode(ui->screen_carTrain_slope_btn_restart_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_slope_btn_restart_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_slope_btn_restart, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_slope_btn_restart_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_slope_btn_restart, 355, 410);
    lv_obj_set_size(ui->screen_carTrain_slope_btn_restart, 100, 40);

    //Write style for screen_carTrain_slope_btn_restart, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_btn_restart, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_btn_restart, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_slope_btn_restart, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_btn_restart, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_btn_restart, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_btn_restart, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_btn_restart, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_btn_restart, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_btn_restart, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_btn_restart, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_btn_back
    ui->screen_carTrain_slope_btn_back = lv_btn_create(ui->screen_carTrain_slope);
    ui->screen_carTrain_slope_btn_back_label = lv_label_create(ui->screen_carTrain_slope_btn_back);
    lv_label_set_text(ui->screen_carTrain_slope_btn_back_label, "返回菜单");
    lv_label_set_long_mode(ui->screen_carTrain_slope_btn_back_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_slope_btn_back_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_slope_btn_back, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_slope_btn_back_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_slope_btn_back, 470, 410);
    lv_obj_set_size(ui->screen_carTrain_slope_btn_back, 100, 40);

    //Write style for screen_carTrain_slope_btn_back, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_btn_back, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_slope_btn_back, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_slope_btn_back, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_btn_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_btn_back, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_btn_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_btn_back, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_btn_back, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_btn_back, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_btn_back, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_road
    ui->screen_carTrain_slope_img_road = lv_img_create(ui->screen_carTrain_slope);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_road, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_road, &_road_alpha_405x140);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_road, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_road, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_road, 190, 155);
    lv_obj_set_size(ui->screen_carTrain_slope_img_road, 405, 140);

    //Write style for screen_carTrain_slope_img_road, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_road, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_road, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_road, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_road, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_car
    ui->screen_carTrain_slope_img_car = lv_img_create(ui->screen_carTrain_slope);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_car, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_car, &_car_alpha_230x90);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_car, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_car, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_car, 270, 130);
    lv_obj_set_size(ui->screen_carTrain_slope_img_car, 230, 90);

    //Write style for screen_carTrain_slope_img_car, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_car, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_car, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_car, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_car, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_cont_5
    ui->screen_carTrain_slope_cont_5 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_5, 30, 60);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_5, 150, 100);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_5, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_slope_cont_5, &_carTrain_bg_150x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_slope_cont_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_7
    ui->screen_carTrain_slope_label_7 = lv_label_create(ui->screen_carTrain_slope_cont_5);
    lv_label_set_text(ui->screen_carTrain_slope_label_7, "速度");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_7, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_7, 25, 9);
    lv_obj_set_size(ui->screen_carTrain_slope_label_7, 100, 32);

    //Write style for screen_carTrain_slope_label_7, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_7, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_7, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_7, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_speedNum
    ui->screen_carTrain_slope_label_speedNum = lv_label_create(ui->screen_carTrain_slope_cont_5);
    lv_label_set_text(ui->screen_carTrain_slope_label_speedNum, "0");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_speedNum, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_speedNum, 50, 35);
    lv_obj_set_size(ui->screen_carTrain_slope_label_speedNum, 50, 50);

    //Write style for screen_carTrain_slope_label_speedNum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_speedNum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_speedNum, &lv_font_SourceHanSerifSC_Regular_50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_speedNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_speedNum, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_speedNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_cont_6
    ui->screen_carTrain_slope_cont_6 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_6, 210, 60);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_6, 100, 35);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_6, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_6, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_slope_cont_6, &_carTrain_bg_100x35, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_slope_cont_6, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_9
    ui->screen_carTrain_slope_label_9 = lv_label_create(ui->screen_carTrain_slope_cont_6);
    lv_label_set_text(ui->screen_carTrain_slope_label_9, "转速");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_9, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_9, 0, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_label_9, 50, 32);

    //Write style for screen_carTrain_slope_label_9, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_9, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_9, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_9, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_9, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_rotateNum
    ui->screen_carTrain_slope_label_rotateNum = lv_label_create(ui->screen_carTrain_slope_cont_6);
    lv_label_set_text(ui->screen_carTrain_slope_label_rotateNum, "0");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_rotateNum, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_rotateNum, 60, 8);
    lv_obj_set_size(ui->screen_carTrain_slope_label_rotateNum, 20, 20);

    //Write style for screen_carTrain_slope_label_rotateNum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_rotateNum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_rotateNum, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_rotateNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_rotateNum, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_rotateNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_1
    ui->screen_carTrain_slope_img_1 = lv_img_create(ui->screen_carTrain_slope);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_1, &_0001_alpha_360x45);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_1, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_1, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_1, 220, 300);
    lv_obj_set_size(ui->screen_carTrain_slope_img_1, 360, 45);

    //Write style for screen_carTrain_slope_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_1, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_2
    ui->screen_carTrain_slope_img_2 = lv_img_create(ui->screen_carTrain_slope);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_2, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_2, &_0002_alpha_360x45);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_2, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_2, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_2, 220, 352);
    lv_obj_set_size(ui->screen_carTrain_slope_img_2, 360, 45);

    //Write style for screen_carTrain_slope_img_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_2, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_cont_7
    ui->screen_carTrain_slope_cont_7 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_7, 30, 355);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_7, 170, 45);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_7, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_7, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_slope_cont_7, &_carTrain_bg_170x45, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_slope_cont_7, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_11
    ui->screen_carTrain_slope_label_11 = lv_label_create(ui->screen_carTrain_slope_cont_7);
    lv_label_set_text(ui->screen_carTrain_slope_label_11, "前保险杠距离");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_11, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_11, 0, 12);
    lv_obj_set_size(ui->screen_carTrain_slope_label_11, 100, 32);

    //Write style for screen_carTrain_slope_label_11, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_11, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_11, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_11, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_11, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_11, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_frontNum
    ui->screen_carTrain_slope_label_frontNum = lv_label_create(ui->screen_carTrain_slope_cont_7);
    lv_label_set_text(ui->screen_carTrain_slope_label_frontNum, "0");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_frontNum, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_frontNum, 130, 13);
    lv_obj_set_size(ui->screen_carTrain_slope_label_frontNum, 20, 20);

    //Write style for screen_carTrain_slope_label_frontNum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_frontNum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_frontNum, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_frontNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_frontNum, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_frontNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_cont_8
    ui->screen_carTrain_slope_cont_8 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_8, 30, 300);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_8, 170, 45);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_8, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_8, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_slope_cont_8, &_carTrain_bg_170x45, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_slope_cont_8, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_13
    ui->screen_carTrain_slope_label_13 = lv_label_create(ui->screen_carTrain_slope_cont_8);
    lv_label_set_text(ui->screen_carTrain_slope_label_13, "右轮距离");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_13, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_13, 0, 12);
    lv_obj_set_size(ui->screen_carTrain_slope_label_13, 70, 32);

    //Write style for screen_carTrain_slope_label_13, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_13, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_13, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_13, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_13, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_13, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_rightNum
    ui->screen_carTrain_slope_label_rightNum = lv_label_create(ui->screen_carTrain_slope_cont_8);
    lv_label_set_text(ui->screen_carTrain_slope_label_rightNum, "0");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_rightNum, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_rightNum, 130, 13);
    lv_obj_set_size(ui->screen_carTrain_slope_label_rightNum, 20, 20);

    //Write style for screen_carTrain_slope_label_rightNum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_rightNum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_rightNum, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_rightNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_rightNum, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_rightNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_cont_9
    ui->screen_carTrain_slope_cont_9 = lv_obj_create(ui->screen_carTrain_slope);
    lv_obj_set_pos(ui->screen_carTrain_slope_cont_9, 30, 180);
    lv_obj_set_size(ui->screen_carTrain_slope_cont_9, 150, 100);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_slope_cont_9, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_slope_cont_9, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_slope_cont_9, &_carTrain_bg_150x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_slope_cont_9, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_cont_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_carDoor
    ui->screen_carTrain_slope_img_carDoor = lv_img_create(ui->screen_carTrain_slope_cont_9);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_carDoor, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_carDoor, &_Door_alpha_45x45);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_carDoor, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_carDoor, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_carDoor, 0, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_img_carDoor, 45, 45);

    //Write style for screen_carTrain_slope_img_carDoor, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_carDoor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_carDoor, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_carDoor, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_carDoor, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_parkingBrake
    ui->screen_carTrain_slope_img_parkingBrake = lv_img_create(ui->screen_carTrain_slope_cont_9);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_parkingBrake, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_parkingBrake, &_handbrake_alpha_45x42);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_parkingBrake, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_parkingBrake, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_parkingBrake, 100, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_img_parkingBrake, 45, 42);

    //Write style for screen_carTrain_slope_img_parkingBrake, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_parkingBrake, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_parkingBrake, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_parkingBrake, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_parkingBrake, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_img_safetyBelt
    ui->screen_carTrain_slope_img_safetyBelt = lv_img_create(ui->screen_carTrain_slope_cont_9);
    lv_obj_add_flag(ui->screen_carTrain_slope_img_safetyBelt, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_slope_img_safetyBelt, &_Seatbelt_alpha_45x45);
    lv_img_set_pivot(ui->screen_carTrain_slope_img_safetyBelt, 50,50);
    lv_img_set_angle(ui->screen_carTrain_slope_img_safetyBelt, 0);
    lv_obj_set_pos(ui->screen_carTrain_slope_img_safetyBelt, 50, 10);
    lv_obj_set_size(ui->screen_carTrain_slope_img_safetyBelt, 45, 45);

    //Write style for screen_carTrain_slope_img_safetyBelt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_slope_img_safetyBelt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_slope_img_safetyBelt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_img_safetyBelt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_slope_img_safetyBelt, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_slope_label_state
    ui->screen_carTrain_slope_label_state = lv_label_create(ui->screen_carTrain_slope_cont_9);
    lv_label_set_text(ui->screen_carTrain_slope_label_state, "正常");
    lv_label_set_long_mode(ui->screen_carTrain_slope_label_state, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_slope_label_state, 10, 70);
    lv_obj_set_size(ui->screen_carTrain_slope_label_state, 130, 30);

    //Write style for screen_carTrain_slope_label_state, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_slope_label_state, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_slope_label_state, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_slope_label_state, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_slope_label_state, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_slope_label_state, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_carTrain_slope.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_carTrain_slope);

    //Init events for screen.
    events_init_screen_carTrain_slope(ui);
}