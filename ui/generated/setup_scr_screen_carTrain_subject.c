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



void setup_scr_screen_carTrain_subject(lv_ui *ui)
{
    //Write codes screen_carTrain_subject
    ui->screen_carTrain_subject = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_carTrain_subject, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_subject, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_subject, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_cont_bk
    ui->screen_carTrain_subject_cont_bk = lv_obj_create(ui->screen_carTrain_subject);
    lv_obj_set_pos(ui->screen_carTrain_subject_cont_bk, 0, 0);
    lv_obj_set_size(ui->screen_carTrain_subject_cont_bk, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_subject_cont_bk, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_subject_cont_bk, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_cont_bk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_subject_cont_bk, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_subject_cont_bk, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_subject_cont_bk, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_cont_bk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_cont_bk, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_subject_cont_bk, lv_color_hex(0x0E192B), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_subject_cont_bk, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_cont_bk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_cont_bk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_cont_bk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_cont_bk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_cont_bk, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_img_line
    ui->screen_carTrain_subject_img_line = lv_img_create(ui->screen_carTrain_subject);
    lv_obj_add_flag(ui->screen_carTrain_subject_img_line, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_subject_img_line, &_title_alpha_790x5);
    lv_img_set_pivot(ui->screen_carTrain_subject_img_line, 50,50);
    lv_img_set_angle(ui->screen_carTrain_subject_img_line, 0);
    lv_obj_set_pos(ui->screen_carTrain_subject_img_line, 5, 35);
    lv_obj_set_size(ui->screen_carTrain_subject_img_line, 790, 5);

    //Write style for screen_carTrain_subject_img_line, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_subject_img_line, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_subject_img_line, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_img_line, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_subject_img_line, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_img_title02BGD
    ui->screen_carTrain_subject_img_title02BGD = lv_img_create(ui->screen_carTrain_subject);
    lv_obj_add_flag(ui->screen_carTrain_subject_img_title02BGD, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_subject_img_title02BGD, &_title_alpha_240x35);
    lv_img_set_pivot(ui->screen_carTrain_subject_img_title02BGD, 50,50);
    lv_img_set_angle(ui->screen_carTrain_subject_img_title02BGD, 0);
    lv_obj_set_pos(ui->screen_carTrain_subject_img_title02BGD, 280, 10);
    lv_obj_set_size(ui->screen_carTrain_subject_img_title02BGD, 240, 35);

    //Write style for screen_carTrain_subject_img_title02BGD, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_subject_img_title02BGD, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_subject_img_title02BGD, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_img_title02BGD, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_subject_img_title02BGD, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_title02
    ui->screen_carTrain_subject_label_title02 = lv_label_create(ui->screen_carTrain_subject);
    lv_label_set_text(ui->screen_carTrain_subject_label_title02, "科目选择");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_title02, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_title02, 350, 12);
    lv_obj_set_size(ui->screen_carTrain_subject_label_title02, 100, 30);

    //Write style for screen_carTrain_subject_label_title02, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_title02, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_title02, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_title02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_title02, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_title01
    ui->screen_carTrain_subject_label_title01 = lv_label_create(ui->screen_carTrain_subject);
    lv_label_set_text(ui->screen_carTrain_subject_label_title01, "学员编号");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_title01, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_title01, 40, 12);
    lv_obj_set_size(ui->screen_carTrain_subject_label_title01, 100, 32);

    //Write style for screen_carTrain_subject_label_title01, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_title01, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_title01, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_title01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_title01, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_num
    ui->screen_carTrain_subject_label_num = lv_label_create(ui->screen_carTrain_subject);
    lv_label_set_text(ui->screen_carTrain_subject_label_num, "2026001");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_num, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_num, 120, 12);
    lv_obj_set_size(ui->screen_carTrain_subject_label_num, 100, 32);

    //Write style for screen_carTrain_subject_label_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_num, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_num, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_btn_start
    ui->screen_carTrain_subject_btn_start = lv_btn_create(ui->screen_carTrain_subject);
    ui->screen_carTrain_subject_btn_start_label = lv_label_create(ui->screen_carTrain_subject_btn_start);
    lv_label_set_text(ui->screen_carTrain_subject_btn_start_label, "进入训练");
    lv_label_set_long_mode(ui->screen_carTrain_subject_btn_start_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_subject_btn_start_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_subject_btn_start, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_subject_btn_start_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_subject_btn_start, 300, 410);
    lv_obj_set_size(ui->screen_carTrain_subject_btn_start, 200, 40);

    //Write style for screen_carTrain_subject_btn_start, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_btn_start, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_subject_btn_start, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_subject_btn_start, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_btn_start, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_btn_start, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_btn_start, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_btn_start, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_btn_start, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_btn_start, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_btn_start, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_cont_1
    ui->screen_carTrain_subject_cont_1 = lv_obj_create(ui->screen_carTrain_subject);
    lv_obj_set_pos(ui->screen_carTrain_subject_cont_1, 60, 80);
    lv_obj_set_size(ui->screen_carTrain_subject_cont_1, 200, 140);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_subject_cont_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_subject_cont_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_subject_cont_1, &_carTrain_bg_200x140, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_subject_cont_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_img_1
    ui->screen_carTrain_subject_img_1 = lv_img_create(ui->screen_carTrain_subject_cont_1);
    lv_obj_add_flag(ui->screen_carTrain_subject_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_subject_img_1, &_p001_alpha_110x74);
    lv_img_set_pivot(ui->screen_carTrain_subject_img_1, 50,50);
    lv_img_set_angle(ui->screen_carTrain_subject_img_1, 0);
    lv_obj_set_pos(ui->screen_carTrain_subject_img_1, 45, 15);
    lv_obj_set_size(ui->screen_carTrain_subject_img_1, 110, 74);

    //Write style for screen_carTrain_subject_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_subject_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_subject_img_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_img_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_subject_img_1, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_1
    ui->screen_carTrain_subject_label_1 = lv_label_create(ui->screen_carTrain_subject_cont_1);
    lv_label_set_text(ui->screen_carTrain_subject_label_1, "倒车入库");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_1, 50, 100);
    lv_obj_set_size(ui->screen_carTrain_subject_label_1, 100, 32);

    //Write style for screen_carTrain_subject_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_1, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_cont_2
    ui->screen_carTrain_subject_cont_2 = lv_obj_create(ui->screen_carTrain_subject);
    lv_obj_set_pos(ui->screen_carTrain_subject_cont_2, 300, 80);
    lv_obj_set_size(ui->screen_carTrain_subject_cont_2, 200, 140);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_subject_cont_2, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_subject_cont_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_subject_cont_2, &_carTrain_bg_200x140, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_subject_cont_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_cont_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_img_2
    ui->screen_carTrain_subject_img_2 = lv_img_create(ui->screen_carTrain_subject_cont_2);
    lv_obj_add_flag(ui->screen_carTrain_subject_img_2, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_subject_img_2, &_p002_alpha_110x75);
    lv_img_set_pivot(ui->screen_carTrain_subject_img_2, 50,50);
    lv_img_set_angle(ui->screen_carTrain_subject_img_2, 0);
    lv_obj_set_pos(ui->screen_carTrain_subject_img_2, 45, 15);
    lv_obj_set_size(ui->screen_carTrain_subject_img_2, 110, 75);

    //Write style for screen_carTrain_subject_img_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_subject_img_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_subject_img_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_img_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_subject_img_2, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_2
    ui->screen_carTrain_subject_label_2 = lv_label_create(ui->screen_carTrain_subject_cont_2);
    lv_label_set_text(ui->screen_carTrain_subject_label_2, "侧方停车");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_2, 50, 100);
    lv_obj_set_size(ui->screen_carTrain_subject_label_2, 100, 32);

    //Write style for screen_carTrain_subject_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_2, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_cont_3
    ui->screen_carTrain_subject_cont_3 = lv_obj_create(ui->screen_carTrain_subject);
    lv_obj_set_pos(ui->screen_carTrain_subject_cont_3, 540, 80);
    lv_obj_set_size(ui->screen_carTrain_subject_cont_3, 200, 140);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_subject_cont_3, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_subject_cont_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_subject_cont_3, &_carTrain_bg_200x140, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_subject_cont_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_cont_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_img_3
    ui->screen_carTrain_subject_img_3 = lv_img_create(ui->screen_carTrain_subject_cont_3);
    lv_obj_add_flag(ui->screen_carTrain_subject_img_3, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_subject_img_3, &_p003_alpha_110x70);
    lv_img_set_pivot(ui->screen_carTrain_subject_img_3, 50,50);
    lv_img_set_angle(ui->screen_carTrain_subject_img_3, 0);
    lv_obj_set_pos(ui->screen_carTrain_subject_img_3, 45, 15);
    lv_obj_set_size(ui->screen_carTrain_subject_img_3, 110, 70);

    //Write style for screen_carTrain_subject_img_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_subject_img_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_subject_img_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_img_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_subject_img_3, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_3
    ui->screen_carTrain_subject_label_3 = lv_label_create(ui->screen_carTrain_subject_cont_3);
    lv_label_set_text(ui->screen_carTrain_subject_label_3, "直角转弯");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_3, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_3, 50, 100);
    lv_obj_set_size(ui->screen_carTrain_subject_label_3, 100, 32);

    //Write style for screen_carTrain_subject_label_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_3, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_3, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_cont_4
    ui->screen_carTrain_subject_cont_4 = lv_obj_create(ui->screen_carTrain_subject);
    lv_obj_set_pos(ui->screen_carTrain_subject_cont_4, 160, 240);
    lv_obj_set_size(ui->screen_carTrain_subject_cont_4, 200, 140);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_subject_cont_4, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_subject_cont_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_subject_cont_4, &_carTrain_bg_200x140, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_subject_cont_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_cont_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_img_4
    ui->screen_carTrain_subject_img_4 = lv_img_create(ui->screen_carTrain_subject_cont_4);
    lv_obj_add_flag(ui->screen_carTrain_subject_img_4, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_subject_img_4, &_p004_alpha_110x70);
    lv_img_set_pivot(ui->screen_carTrain_subject_img_4, 50,50);
    lv_img_set_angle(ui->screen_carTrain_subject_img_4, 0);
    lv_obj_set_pos(ui->screen_carTrain_subject_img_4, 45, 15);
    lv_obj_set_size(ui->screen_carTrain_subject_img_4, 110, 70);

    //Write style for screen_carTrain_subject_img_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_subject_img_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_subject_img_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_img_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_subject_img_4, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_4
    ui->screen_carTrain_subject_label_4 = lv_label_create(ui->screen_carTrain_subject_cont_4);
    lv_label_set_text(ui->screen_carTrain_subject_label_4, "曲线行驶");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_4, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_4, 50, 100);
    lv_obj_set_size(ui->screen_carTrain_subject_label_4, 100, 32);

    //Write style for screen_carTrain_subject_label_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_4, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_4, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_cont_5
    ui->screen_carTrain_subject_cont_5 = lv_obj_create(ui->screen_carTrain_subject);
    lv_obj_set_pos(ui->screen_carTrain_subject_cont_5, 440, 240);
    lv_obj_set_size(ui->screen_carTrain_subject_cont_5, 200, 140);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_subject_cont_5, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_subject_cont_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_subject_cont_5, &_on_200x140, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_subject_cont_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_cont_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_img_5
    ui->screen_carTrain_subject_img_5 = lv_img_create(ui->screen_carTrain_subject_cont_5);
    lv_obj_add_flag(ui->screen_carTrain_subject_img_5, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_subject_img_5, &_p005_alpha_110x70);
    lv_img_set_pivot(ui->screen_carTrain_subject_img_5, 50,50);
    lv_img_set_angle(ui->screen_carTrain_subject_img_5, 0);
    lv_obj_set_pos(ui->screen_carTrain_subject_img_5, 45, 15);
    lv_obj_set_size(ui->screen_carTrain_subject_img_5, 110, 70);

    //Write style for screen_carTrain_subject_img_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_subject_img_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_subject_img_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_img_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_subject_img_5, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_5
    ui->screen_carTrain_subject_label_5 = lv_label_create(ui->screen_carTrain_subject_cont_5);
    lv_label_set_text(ui->screen_carTrain_subject_label_5, "坡道定点停车与起步");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_5, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_5, 25, 100);
    lv_obj_set_size(ui->screen_carTrain_subject_label_5, 150, 32);

    //Write style for screen_carTrain_subject_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_5, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_5, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_btn_back
    ui->screen_carTrain_subject_btn_back = lv_btn_create(ui->screen_carTrain_subject);
    ui->screen_carTrain_subject_btn_back_label = lv_label_create(ui->screen_carTrain_subject_btn_back);
    lv_label_set_text(ui->screen_carTrain_subject_btn_back_label, "返回");
    lv_label_set_long_mode(ui->screen_carTrain_subject_btn_back_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_subject_btn_back_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_subject_btn_back, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_subject_btn_back_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_subject_btn_back, 700, 410);
    lv_obj_set_size(ui->screen_carTrain_subject_btn_back, 80, 40);

    //Write style for screen_carTrain_subject_btn_back, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_btn_back, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_subject_btn_back, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_subject_btn_back, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_btn_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_btn_back, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_btn_back, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_btn_back, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_btn_back, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_btn_back, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_btn_back, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_subject_label_version
    ui->screen_carTrain_subject_label_version = lv_label_create(ui->screen_carTrain_subject);
    lv_label_set_text(ui->screen_carTrain_subject_label_version, "系统版本 1.0");
    lv_label_set_long_mode(ui->screen_carTrain_subject_label_version, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_subject_label_version, 620, 10);
    lv_obj_set_size(ui->screen_carTrain_subject_label_version, 100, 32);

    //Write style for screen_carTrain_subject_label_version, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_subject_label_version, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_subject_label_version, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_subject_label_version, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_subject_label_version, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_subject_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_carTrain_subject.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_carTrain_subject);

    //Init events for screen.
    events_init_screen_carTrain_subject(ui);
}