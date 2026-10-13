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



void setup_scr_screen_carTrain_score(lv_ui *ui)
{
    //Write codes screen_carTrain_score
    ui->screen_carTrain_score = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_carTrain_score, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_score, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_score, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_cont_1
    ui->screen_carTrain_score_cont_1 = lv_obj_create(ui->screen_carTrain_score);
    lv_obj_set_pos(ui->screen_carTrain_score_cont_1, 0, 0);
    lv_obj_set_size(ui->screen_carTrain_score_cont_1, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_score_cont_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_score_cont_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_score_cont_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_score_cont_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_score_cont_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_cont_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_score_cont_1, lv_color_hex(0x0E192B), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_score_cont_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_img_line
    ui->screen_carTrain_score_img_line = lv_img_create(ui->screen_carTrain_score);
    lv_obj_add_flag(ui->screen_carTrain_score_img_line, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_score_img_line, &_title_alpha_790x5);
    lv_img_set_pivot(ui->screen_carTrain_score_img_line, 50,50);
    lv_img_set_angle(ui->screen_carTrain_score_img_line, 0);
    lv_obj_set_pos(ui->screen_carTrain_score_img_line, 5, 35);
    lv_obj_set_size(ui->screen_carTrain_score_img_line, 790, 5);

    //Write style for screen_carTrain_score_img_line, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_score_img_line, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_score_img_line, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_img_line, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_score_img_line, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_img_title02BGD
    ui->screen_carTrain_score_img_title02BGD = lv_img_create(ui->screen_carTrain_score);
    lv_obj_add_flag(ui->screen_carTrain_score_img_title02BGD, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_score_img_title02BGD, &_title_alpha_240x35);
    lv_img_set_pivot(ui->screen_carTrain_score_img_title02BGD, 50,50);
    lv_img_set_angle(ui->screen_carTrain_score_img_title02BGD, 0);
    lv_obj_set_pos(ui->screen_carTrain_score_img_title02BGD, 280, 10);
    lv_obj_set_size(ui->screen_carTrain_score_img_title02BGD, 240, 35);

    //Write style for screen_carTrain_score_img_title02BGD, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_score_img_title02BGD, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_score_img_title02BGD, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_img_title02BGD, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_score_img_title02BGD, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_title02
    ui->screen_carTrain_score_label_title02 = lv_label_create(ui->screen_carTrain_score);
    lv_label_set_text(ui->screen_carTrain_score_label_title02, "坡道定点停车与起步");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_title02, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_title02, 300, 12);
    lv_obj_set_size(ui->screen_carTrain_score_label_title02, 200, 30);

    //Write style for screen_carTrain_score_label_title02, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_title02, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_title02, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_title02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_title02, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_ttitle01
    ui->screen_carTrain_score_label_ttitle01 = lv_label_create(ui->screen_carTrain_score);
    lv_label_set_text(ui->screen_carTrain_score_label_ttitle01, "学员编号");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_ttitle01, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_ttitle01, 40, 12);
    lv_obj_set_size(ui->screen_carTrain_score_label_ttitle01, 100, 32);

    //Write style for screen_carTrain_score_label_ttitle01, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_ttitle01, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_ttitle01, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_ttitle01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_ttitle01, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_ttitle01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_num
    ui->screen_carTrain_score_label_num = lv_label_create(ui->screen_carTrain_score);
    lv_label_set_text(ui->screen_carTrain_score_label_num, "2026001");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_num, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_num, 120, 12);
    lv_obj_set_size(ui->screen_carTrain_score_label_num, 100, 32);

    //Write style for screen_carTrain_score_label_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_num, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_num, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_cont_2
    ui->screen_carTrain_score_cont_2 = lv_obj_create(ui->screen_carTrain_score);
    lv_obj_set_pos(ui->screen_carTrain_score_cont_2, 30, 140);
    lv_obj_set_size(ui->screen_carTrain_score_cont_2, 240, 240);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_score_cont_2, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_score_cont_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_score_cont_2, &_carTrain_bg_240x240, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_score_cont_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_1
    ui->screen_carTrain_score_label_1 = lv_label_create(ui->screen_carTrain_score_cont_2);
    lv_label_set_text(ui->screen_carTrain_score_label_1, "合格项");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_1, 70, 10);
    lv_obj_set_size(ui->screen_carTrain_score_label_1, 100, 32);

    //Write style for screen_carTrain_score_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_1, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_8
    ui->screen_carTrain_score_label_8 = lv_label_create(ui->screen_carTrain_score_cont_2);
    lv_label_set_text(ui->screen_carTrain_score_label_8, "无");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_8, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_8, 50, 50);
    lv_obj_set_size(ui->screen_carTrain_score_label_8, 150, 160);

    //Write style for screen_carTrain_score_label_8, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_8, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_8, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_8, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_8, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_cont_3
    ui->screen_carTrain_score_cont_3 = lv_obj_create(ui->screen_carTrain_score);
    lv_obj_set_pos(ui->screen_carTrain_score_cont_3, 530, 140);
    lv_obj_set_size(ui->screen_carTrain_score_cont_3, 240, 240);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_score_cont_3, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_score_cont_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_score_cont_3, &_carTrain_bg_240x240, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_score_cont_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_2
    ui->screen_carTrain_score_label_2 = lv_label_create(ui->screen_carTrain_score_cont_3);
    lv_label_set_text(ui->screen_carTrain_score_label_2, "扣分项");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_2, 70, 10);
    lv_obj_set_size(ui->screen_carTrain_score_label_2, 100, 32);

    //Write style for screen_carTrain_score_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_2, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_7
    ui->screen_carTrain_score_label_7 = lv_label_create(ui->screen_carTrain_score_cont_3);
    lv_label_set_text(ui->screen_carTrain_score_label_7, "无");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_7, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_7, 50, 50);
    lv_obj_set_size(ui->screen_carTrain_score_label_7, 150, 160);

    //Write style for screen_carTrain_score_label_7, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_7, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_7, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_7, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_cont_4
    ui->screen_carTrain_score_cont_4 = lv_obj_create(ui->screen_carTrain_score);
    lv_obj_set_pos(ui->screen_carTrain_score_cont_4, 290, 140);
    lv_obj_set_size(ui->screen_carTrain_score_cont_4, 220, 240);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_score_cont_4, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_score_cont_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_score_cont_4, &_carTrain_bg_220x240, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_score_cont_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_score
    ui->screen_carTrain_score_label_score = lv_label_create(ui->screen_carTrain_score_cont_4);
    lv_label_set_text(ui->screen_carTrain_score_label_score, "90");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_score, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_score, 40, 30);
    lv_obj_set_size(ui->screen_carTrain_score_label_score, 140, 100);

    //Write style for screen_carTrain_score_label_score, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_score, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_score, &lv_font_SourceHanSerifSC_Regular_75, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_score, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_score, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_img_line1
    ui->screen_carTrain_score_img_line1 = lv_img_create(ui->screen_carTrain_score_cont_4);
    lv_obj_add_flag(ui->screen_carTrain_score_img_line1, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_score_img_line1, &_title_alpha_200x5);
    lv_img_set_pivot(ui->screen_carTrain_score_img_line1, 50,50);
    lv_img_set_angle(ui->screen_carTrain_score_img_line1, 0);
    lv_obj_set_pos(ui->screen_carTrain_score_img_line1, 10, 150);
    lv_obj_set_size(ui->screen_carTrain_score_img_line1, 200, 5);

    //Write style for screen_carTrain_score_img_line1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_score_img_line1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_score_img_line1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_img_line1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_score_img_line1, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_5
    ui->screen_carTrain_score_label_5 = lv_label_create(ui->screen_carTrain_score_cont_4);
    lv_label_set_text(ui->screen_carTrain_score_label_5, "成绩合格");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_5, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_5, 50, 175);
    lv_obj_set_size(ui->screen_carTrain_score_label_5, 120, 40);

    //Write style for screen_carTrain_score_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_5, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_5, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_5, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_score_label_5, lv_color_hex(0x098945), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_score_label_5, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_5, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_4
    ui->screen_carTrain_score_label_4 = lv_label_create(ui->screen_carTrain_score_cont_4);
    lv_label_set_text(ui->screen_carTrain_score_label_4, "得分");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_4, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_4, 60, 120);
    lv_obj_set_size(ui->screen_carTrain_score_label_4, 100, 32);

    //Write style for screen_carTrain_score_label_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_4, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_4, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_title03
    ui->screen_carTrain_score_label_title03 = lv_label_create(ui->screen_carTrain_score);
    lv_label_set_text(ui->screen_carTrain_score_label_title03, "训练结束");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_title03, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_title03, 330, 60);
    lv_obj_set_size(ui->screen_carTrain_score_label_title03, 140, 32);

    //Write style for screen_carTrain_score_label_title03, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_title03, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_title03, &lv_font_SourceHanSerifSC_Regular_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_title03, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_title03, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_title03, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_btn_restart
    ui->screen_carTrain_score_btn_restart = lv_btn_create(ui->screen_carTrain_score);
    ui->screen_carTrain_score_btn_restart_label = lv_label_create(ui->screen_carTrain_score_btn_restart);
    lv_label_set_text(ui->screen_carTrain_score_btn_restart_label, "重训一次");
    lv_label_set_long_mode(ui->screen_carTrain_score_btn_restart_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_score_btn_restart_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_score_btn_restart, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_score_btn_restart_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_score_btn_restart, 350, 410);
    lv_obj_set_size(ui->screen_carTrain_score_btn_restart, 100, 40);

    //Write style for screen_carTrain_score_btn_restart, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_btn_restart, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_score_btn_restart, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_score_btn_restart, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_score_btn_restart, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_btn_restart, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_btn_restart, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_btn_restart, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_btn_restart, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_btn_restart, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_btn_restart, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_btn_back
    ui->screen_carTrain_score_btn_back = lv_btn_create(ui->screen_carTrain_score);
    ui->screen_carTrain_score_btn_back_label = lv_label_create(ui->screen_carTrain_score_btn_back);
    lv_label_set_text(ui->screen_carTrain_score_btn_back_label, "返回菜单");
    lv_label_set_long_mode(ui->screen_carTrain_score_btn_back_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_score_btn_back_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_score_btn_back, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_score_btn_back_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_score_btn_back, 500, 410);
    lv_obj_set_size(ui->screen_carTrain_score_btn_back, 100, 40);

    //Write style for screen_carTrain_score_btn_back, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_btn_back, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_score_btn_back, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_score_btn_back, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_score_btn_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_btn_back, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_btn_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_btn_back, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_btn_back, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_btn_back, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_btn_back, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_btn_save
    ui->screen_carTrain_score_btn_save = lv_btn_create(ui->screen_carTrain_score);
    ui->screen_carTrain_score_btn_save_label = lv_label_create(ui->screen_carTrain_score_btn_save);
    lv_label_set_text(ui->screen_carTrain_score_btn_save_label, "保存记录");
    lv_label_set_long_mode(ui->screen_carTrain_score_btn_save_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_score_btn_save_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_score_btn_save, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_score_btn_save_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_score_btn_save, 200, 410);
    lv_obj_set_size(ui->screen_carTrain_score_btn_save, 100, 40);

    //Write style for screen_carTrain_score_btn_save, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_btn_save, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_score_btn_save, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_score_btn_save, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_score_btn_save, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_btn_save, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_btn_save, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_btn_save, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_btn_save, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_btn_save, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_btn_save, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_score_label_version
    ui->screen_carTrain_score_label_version = lv_label_create(ui->screen_carTrain_score);
    lv_label_set_text(ui->screen_carTrain_score_label_version, "系统版本 1.0");
    lv_label_set_long_mode(ui->screen_carTrain_score_label_version, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_score_label_version, 620, 10);
    lv_obj_set_size(ui->screen_carTrain_score_label_version, 100, 32);

    //Write style for screen_carTrain_score_label_version, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_score_label_version, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_score_label_version, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_score_label_version, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_score_label_version, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_score_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_carTrain_score.

    events_init_screen_carTrain_score(ui);

    //Update current screen layout.
    lv_obj_update_layout(ui->screen_carTrain_score);

}