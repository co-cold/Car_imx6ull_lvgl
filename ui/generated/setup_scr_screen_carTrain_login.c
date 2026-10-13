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



void setup_scr_screen_carTrain_login(lv_ui *ui)
{
    //Write codes screen_carTrain_login
    ui->screen_carTrain_login = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_carTrain_login, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_login, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_login, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_cont_bk_login
    ui->screen_carTrain_login_cont_bk_login = lv_obj_create(ui->screen_carTrain_login);
    lv_obj_set_pos(ui->screen_carTrain_login_cont_bk_login, 0, 0);
    lv_obj_set_size(ui->screen_carTrain_login_cont_bk_login, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_login_cont_bk_login, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_login_cont_bk_login, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_cont_bk_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_login_cont_bk_login, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_login_cont_bk_login, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_login_cont_bk_login, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_cont_bk_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_cont_bk_login, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_cont_bk_login, lv_color_hex(0x0E192B), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_cont_bk_login, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_cont_bk_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_cont_bk_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_cont_bk_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_cont_bk_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_cont_bk_login, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_cont_left
    ui->screen_carTrain_login_cont_left = lv_obj_create(ui->screen_carTrain_login);
    lv_obj_set_pos(ui->screen_carTrain_login_cont_left, 45, 80);
    lv_obj_set_size(ui->screen_carTrain_login_cont_left, 330, 330);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_login_cont_left, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_login_cont_left, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_cont_left, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_cont_left, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_cont_left, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_cont_left, lv_color_hex(0x0D182A), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_cont_left, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_cont_left, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_cont_left, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_cont_left, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_cont_left, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_login_cont_left, &_carTrain_bg_330x330, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_login_cont_left, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_login_cont_left, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_cont_left, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_img_loginIMG
    ui->screen_carTrain_login_img_loginIMG = lv_img_create(ui->screen_carTrain_login_cont_left);
    lv_obj_add_flag(ui->screen_carTrain_login_img_loginIMG, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_login_img_loginIMG, &_login_alpha_100x100);
    lv_img_set_pivot(ui->screen_carTrain_login_img_loginIMG, 50,50);
    lv_img_set_angle(ui->screen_carTrain_login_img_loginIMG, 0);
    lv_obj_set_pos(ui->screen_carTrain_login_img_loginIMG, 115, 15);
    lv_obj_set_size(ui->screen_carTrain_login_img_loginIMG, 100, 100);

    //Write style for screen_carTrain_login_img_loginIMG, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_login_img_loginIMG, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_login_img_loginIMG, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_img_loginIMG, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_login_img_loginIMG, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_login02
    ui->screen_carTrain_login_btn_login02 = lv_btn_create(ui->screen_carTrain_login_cont_left);
    ui->screen_carTrain_login_btn_login02_label = lv_label_create(ui->screen_carTrain_login_btn_login02);
    lv_label_set_text(ui->screen_carTrain_login_btn_login02_label, "演示账号一键登录");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_login02_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_login02_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_login02, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_login02_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_login02, 45, 280);
    lv_obj_set_size(ui->screen_carTrain_login_btn_login02, 240, 35);

    //Write style for screen_carTrain_login_btn_login02, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_login02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_login02, lv_color_hex(0x0D4A72), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_login02, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_login02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_login02, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_login02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_login02, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_login02, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_login02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_login02, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_login01
    ui->screen_carTrain_login_btn_login01 = lv_btn_create(ui->screen_carTrain_login_cont_left);
    ui->screen_carTrain_login_btn_login01_label = lv_label_create(ui->screen_carTrain_login_btn_login01);
    lv_label_set_text(ui->screen_carTrain_login_btn_login01_label, "登录");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_login01_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_login01_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_login01, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_login01_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_login01, 45, 225);
    lv_obj_set_size(ui->screen_carTrain_login_btn_login01, 240, 40);

    //Write style for screen_carTrain_login_btn_login01, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_login01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_login01, lv_color_hex(0x0E9CB4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_login01, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_login01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_login01, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_login01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_login01, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_login01, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_login01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_login01, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_label_taNum
    ui->screen_carTrain_login_label_taNum = lv_label_create(ui->screen_carTrain_login_cont_left);
    lv_label_set_text(ui->screen_carTrain_login_label_taNum, "2026001");
    lv_label_set_long_mode(ui->screen_carTrain_login_label_taNum, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_login_label_taNum, 45, 160);
    lv_obj_set_size(ui->screen_carTrain_login_label_taNum, 240, 40);

    //Write style for screen_carTrain_login_label_taNum, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_label_taNum, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_carTrain_login_label_taNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_carTrain_login_label_taNum, lv_color_hex(0x34A6B0), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_carTrain_login_label_taNum, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_label_taNum, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_label_taNum, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_label_taNum, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_label_taNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_login_label_taNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_login_label_taNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_label_taNum, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_label_taNum, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_label_taNum, lv_color_hex(0x152238), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_label_taNum, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_label_taNum, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_label_taNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_label_taNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_label_taNum, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_label_taNum, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_label_num
    ui->screen_carTrain_login_label_num = lv_label_create(ui->screen_carTrain_login_cont_left);
    lv_label_set_text(ui->screen_carTrain_login_label_num, "学员编号");
    lv_label_set_long_mode(ui->screen_carTrain_login_label_num, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_login_label_num, 115, 119);
    lv_obj_set_size(ui->screen_carTrain_login_label_num, 100, 30);

    //Write style for screen_carTrain_login_label_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_label_num, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_label_num, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_label_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_label_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_label_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_cont_right
    ui->screen_carTrain_login_cont_right = lv_obj_create(ui->screen_carTrain_login);
    lv_obj_set_pos(ui->screen_carTrain_login_cont_right, 425, 80);
    lv_obj_set_size(ui->screen_carTrain_login_cont_right, 330, 330);
    lv_obj_set_scrollbar_mode(ui->screen_carTrain_login_cont_right, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_carTrain_login_cont_right, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_cont_right, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_cont_right, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_cont_right, lv_color_hex(0x0D182A), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_cont_right, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui->screen_carTrain_login_cont_right, &_carTrain_bg_330x330, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_opa(ui->screen_carTrain_login_cont_right, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_recolor_opa(ui->screen_carTrain_login_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_cont_right, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_label_numName
    ui->screen_carTrain_login_label_numName = lv_label_create(ui->screen_carTrain_login_cont_right);
    lv_label_set_text(ui->screen_carTrain_login_label_numName, "数字键盘");
    lv_label_set_long_mode(ui->screen_carTrain_login_label_numName, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_login_label_numName, 15, 10);
    lv_obj_set_size(ui->screen_carTrain_login_label_numName, 100, 30);

    //Write style for screen_carTrain_login_label_numName, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_label_numName, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_label_numName, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_label_numName, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_label_numName, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_label_numName, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_1
    ui->screen_carTrain_login_btn_1 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_1_label = lv_label_create(ui->screen_carTrain_login_btn_1);
    lv_label_set_text(ui->screen_carTrain_login_btn_1_label, "1");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_1_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_1, 29, 50);
    lv_obj_set_size(ui->screen_carTrain_login_btn_1, 80, 50);

    //Write style for screen_carTrain_login_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_1, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_1, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_1, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_2
    ui->screen_carTrain_login_btn_2 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_2_label = lv_label_create(ui->screen_carTrain_login_btn_2);
    lv_label_set_text(ui->screen_carTrain_login_btn_2_label, "2");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_2_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_2_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_2, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_2_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_2, 125, 50);
    lv_obj_set_size(ui->screen_carTrain_login_btn_2, 80, 50);

    //Write style for screen_carTrain_login_btn_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_2, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_2, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_2, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_2, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_3
    ui->screen_carTrain_login_btn_3 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_3_label = lv_label_create(ui->screen_carTrain_login_btn_3);
    lv_label_set_text(ui->screen_carTrain_login_btn_3_label, "3");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_3_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_3_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_3, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_3_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_3, 220, 50);
    lv_obj_set_size(ui->screen_carTrain_login_btn_3, 80, 50);

    //Write style for screen_carTrain_login_btn_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_3, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_3, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_3, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_3, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_3, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_4
    ui->screen_carTrain_login_btn_4 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_4_label = lv_label_create(ui->screen_carTrain_login_btn_4);
    lv_label_set_text(ui->screen_carTrain_login_btn_4_label, "4");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_4_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_4_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_4, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_4_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_4, 30, 120);
    lv_obj_set_size(ui->screen_carTrain_login_btn_4, 80, 50);

    //Write style for screen_carTrain_login_btn_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_4, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_4, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_4, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_4, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_4, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_5
    ui->screen_carTrain_login_btn_5 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_5_label = lv_label_create(ui->screen_carTrain_login_btn_5);
    lv_label_set_text(ui->screen_carTrain_login_btn_5_label, "5");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_5_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_5_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_5, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_5_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_5, 125, 120);
    lv_obj_set_size(ui->screen_carTrain_login_btn_5, 80, 50);

    //Write style for screen_carTrain_login_btn_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_5, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_5, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_5, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_5, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_5, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_6
    ui->screen_carTrain_login_btn_6 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_6_label = lv_label_create(ui->screen_carTrain_login_btn_6);
    lv_label_set_text(ui->screen_carTrain_login_btn_6_label, "6");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_6_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_6_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_6, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_6_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_6, 220, 120);
    lv_obj_set_size(ui->screen_carTrain_login_btn_6, 80, 50);

    //Write style for screen_carTrain_login_btn_6, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_6, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_6, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_6, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_6, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_6, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_6, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_6, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_7
    ui->screen_carTrain_login_btn_7 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_7_label = lv_label_create(ui->screen_carTrain_login_btn_7);
    lv_label_set_text(ui->screen_carTrain_login_btn_7_label, "7");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_7_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_7_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_7, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_7_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_7, 29, 190);
    lv_obj_set_size(ui->screen_carTrain_login_btn_7, 80, 50);

    //Write style for screen_carTrain_login_btn_7, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_7, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_7, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_7, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_7, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_7, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_7, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_7, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_7, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_7, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_8
    ui->screen_carTrain_login_btn_8 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_8_label = lv_label_create(ui->screen_carTrain_login_btn_8);
    lv_label_set_text(ui->screen_carTrain_login_btn_8_label, "8");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_8_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_8_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_8, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_8_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_8, 125, 190);
    lv_obj_set_size(ui->screen_carTrain_login_btn_8, 80, 50);

    //Write style for screen_carTrain_login_btn_8, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_8, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_8, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_8, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_8, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_8, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_8, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_8, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_8, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_8, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_9
    ui->screen_carTrain_login_btn_9 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_9_label = lv_label_create(ui->screen_carTrain_login_btn_9);
    lv_label_set_text(ui->screen_carTrain_login_btn_9_label, "9");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_9_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_9_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_9, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_9_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_9, 220, 190);
    lv_obj_set_size(ui->screen_carTrain_login_btn_9, 80, 50);

    //Write style for screen_carTrain_login_btn_9, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_9, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_9, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_9, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_9, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_9, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_9, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_9, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_9, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_9, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_empty
    ui->screen_carTrain_login_btn_empty = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_empty_label = lv_label_create(ui->screen_carTrain_login_btn_empty);
    lv_label_set_text(ui->screen_carTrain_login_btn_empty_label, "清空");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_empty_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_empty_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_empty, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_empty_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_empty, 30, 260);
    lv_obj_set_size(ui->screen_carTrain_login_btn_empty, 80, 50);

    //Write style for screen_carTrain_login_btn_empty, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_empty, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_empty, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_empty, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_empty, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_empty, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_empty, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_empty, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_empty, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_empty, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_empty, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_0
    ui->screen_carTrain_login_btn_0 = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_0_label = lv_label_create(ui->screen_carTrain_login_btn_0);
    lv_label_set_text(ui->screen_carTrain_login_btn_0_label, "0");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_0_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_0_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_0, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_0_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_0, 125, 260);
    lv_obj_set_size(ui->screen_carTrain_login_btn_0, 80, 50);

    //Write style for screen_carTrain_login_btn_0, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_0, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_0, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_0, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_0, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_0, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_0, &lv_font_SourceHanSerifSC_Regular_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_0, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_0, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_btn_delete
    ui->screen_carTrain_login_btn_delete = lv_btn_create(ui->screen_carTrain_login_cont_right);
    ui->screen_carTrain_login_btn_delete_label = lv_label_create(ui->screen_carTrain_login_btn_delete);
    lv_label_set_text(ui->screen_carTrain_login_btn_delete_label, "删除");
    lv_label_set_long_mode(ui->screen_carTrain_login_btn_delete_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_carTrain_login_btn_delete_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_carTrain_login_btn_delete, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_carTrain_login_btn_delete_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_carTrain_login_btn_delete, 220, 260);
    lv_obj_set_size(ui->screen_carTrain_login_btn_delete, 80, 50);

    //Write style for screen_carTrain_login_btn_delete, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_btn_delete, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_carTrain_login_btn_delete, lv_color_hex(0x293855), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_carTrain_login_btn_delete, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_carTrain_login_btn_delete, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_btn_delete, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_btn_delete, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_btn_delete, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_btn_delete, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_btn_delete, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_btn_delete, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_img_line
    ui->screen_carTrain_login_img_line = lv_img_create(ui->screen_carTrain_login);
    lv_obj_add_flag(ui->screen_carTrain_login_img_line, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_login_img_line, &_title_alpha_790x5);
    lv_img_set_pivot(ui->screen_carTrain_login_img_line, 50,50);
    lv_img_set_angle(ui->screen_carTrain_login_img_line, 0);
    lv_obj_set_pos(ui->screen_carTrain_login_img_line, 5, 35);
    lv_obj_set_size(ui->screen_carTrain_login_img_line, 790, 5);

    //Write style for screen_carTrain_login_img_line, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_login_img_line, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_login_img_line, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_img_line, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_login_img_line, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_img_title02BGD
    ui->screen_carTrain_login_img_title02BGD = lv_img_create(ui->screen_carTrain_login);
    lv_obj_add_flag(ui->screen_carTrain_login_img_title02BGD, LV_OBJ_FLAG_CLICKABLE);
    lv_img_set_src(ui->screen_carTrain_login_img_title02BGD, &_title_alpha_240x35);
    lv_img_set_pivot(ui->screen_carTrain_login_img_title02BGD, 50,50);
    lv_img_set_angle(ui->screen_carTrain_login_img_title02BGD, 0);
    lv_obj_set_pos(ui->screen_carTrain_login_img_title02BGD, 280, 10);
    lv_obj_set_size(ui->screen_carTrain_login_img_title02BGD, 240, 35);

    //Write style for screen_carTrain_login_img_title02BGD, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_img_recolor_opa(ui->screen_carTrain_login_img_title02BGD, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_img_opa(ui->screen_carTrain_login_img_title02BGD, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_img_title02BGD, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_clip_corner(ui->screen_carTrain_login_img_title02BGD, true, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_label_title02
    ui->screen_carTrain_login_label_title02 = lv_label_create(ui->screen_carTrain_login);
    lv_label_set_text(ui->screen_carTrain_login_label_title02, "学员登录");
    lv_label_set_long_mode(ui->screen_carTrain_login_label_title02, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_login_label_title02, 350, 12);
    lv_obj_set_size(ui->screen_carTrain_login_label_title02, 100, 30);

    //Write style for screen_carTrain_login_label_title02, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_label_title02, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_label_title02, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_label_title02, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_label_title02, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_label_title02, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_label_title01
    ui->screen_carTrain_login_label_title01 = lv_label_create(ui->screen_carTrain_login);
    lv_label_set_text(ui->screen_carTrain_login_label_title01, "训练系统");
    lv_label_set_long_mode(ui->screen_carTrain_login_label_title01, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_login_label_title01, 80, 12);
    lv_obj_set_size(ui->screen_carTrain_login_label_title01, 100, 32);

    //Write style for screen_carTrain_login_label_title01, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_label_title01, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_label_title01, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_label_title01, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_label_title01, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_label_title01, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_label_comment
    ui->screen_carTrain_login_label_comment = lv_label_create(ui->screen_carTrain_login);
    lv_label_set_text(ui->screen_carTrain_login_label_comment, "训练记录将保存至本地数据库");
    lv_label_set_long_mode(ui->screen_carTrain_login_label_comment, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_login_label_comment, 285, 440);
    lv_obj_set_size(ui->screen_carTrain_login_label_comment, 230, 30);

    //Write style for screen_carTrain_login_label_comment, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_label_comment, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_label_comment, &lv_font_SourceHanSerifSC_Regular_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_label_comment, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_label_comment, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_label_comment, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_carTrain_login_label_version
    ui->screen_carTrain_login_label_version = lv_label_create(ui->screen_carTrain_login);
    lv_label_set_text(ui->screen_carTrain_login_label_version, "系统版本 1.0");
    lv_label_set_long_mode(ui->screen_carTrain_login_label_version, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_carTrain_login_label_version, 620, 10);
    lv_obj_set_size(ui->screen_carTrain_login_label_version, 100, 32);

    //Write style for screen_carTrain_login_label_version, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_carTrain_login_label_version, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_carTrain_login_label_version, &lv_font_SourceHanSerifSC_Regular_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_carTrain_login_label_version, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_carTrain_login_label_version, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_carTrain_login_label_version, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_carTrain_login.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_carTrain_login);

    //Init events for screen.
    events_init_screen_carTrain_login(ui);
}