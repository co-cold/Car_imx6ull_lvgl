/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

typedef struct
{
  
	lv_obj_t *screen_home;
	bool screen_home_del;
	lv_obj_t *screen_home_cont_control_center;
	lv_obj_t *screen_home_slider_volume;
	lv_obj_t *screen_home_slider_light;
	lv_obj_t *screen_home_label_volume;
	lv_obj_t *screen_home_label_light;
	lv_obj_t *screen_home_btn_settin;
	lv_obj_t *screen_home_btn_settin_label;
	lv_obj_t *screen_home_cont_touch;
	lv_obj_t *screen_home_cont_home;
	lv_obj_t *screen_home_img_background;
	lv_obj_t *screen_home_tileview_app;
	lv_obj_t *screen_home_tileview_app_tile1;
	lv_obj_t *screen_home_tileview_app_tile2;
	lv_obj_t *screen_home_btn_video;
	lv_obj_t *screen_home_btn_video_label;
	lv_obj_t *screen_home_btn_music;
	lv_obj_t *screen_home_btn_music_label;
	lv_obj_t *screen_home_btn_weather;
	lv_obj_t *screen_home_btn_weather_label;
	lv_obj_t *screen_home_btn_calculator;
	lv_obj_t *screen_home_btn_calculator_label;
	lv_obj_t *screen_home_btn_setting;
	lv_obj_t *screen_home_btn_setting_label;
	lv_obj_t *screen_home_btn_pictrue;
	lv_obj_t *screen_home_btn_pictrue_label;
	lv_obj_t *screen_home_btn_calendar;
	lv_obj_t *screen_home_btn_calendar_label;
	lv_obj_t *screen_home_btn_clock;
	lv_obj_t *screen_home_btn_clock_label;
	lv_obj_t *screen_home_btn_cam;
	lv_obj_t *screen_home_btn_cam_label;
	lv_obj_t *screen_home_btn_notes;
	lv_obj_t *screen_home_btn_notes_label;
	lv_obj_t *screen_home_btn_recoder;
	lv_obj_t *screen_home_btn_recoder_label;
	lv_obj_t *screen_home_btn_ai;
	lv_obj_t *screen_home_btn_ai_label;
	lv_obj_t *screen_home_cont_docker;
	lv_obj_t *screen_home_btn_carTrain;
	lv_obj_t *screen_home_btn_carTrain_label;
	lv_obj_t *screen_home_cont_status_bar;
	lv_obj_t *screen_home_label_status_bt;
	lv_obj_t *screen_home_label_status_eq;
	lv_obj_t *screen_home_label_status_wifi;
	lv_obj_t *screen_home_digital_clock_status;
	lv_obj_t *screen_cam;
	bool screen_cam_del;
	lv_obj_t *screen_cam_cont_cam;
	lv_obj_t *screen_cam_btn_close;
	lv_obj_t *screen_cam_btn_close_label;
	lv_obj_t *screen_cam_img_video;
	lv_obj_t *screen_cam_ddlist_device;
	lv_obj_t *screen_weather;
	bool screen_weather_del;
	lv_obj_t *screen_weather_cont_weather;
	lv_obj_t *screen_weather_ta_city;
	lv_obj_t *screen_weather_btn_find;
	lv_obj_t *screen_weather_btn_find_label;
	lv_obj_t *screen_weather_btn_back;
	lv_obj_t *screen_weather_btn_back_label;
	lv_obj_t *screen_weather_cont_part2;
	lv_obj_t *screen_weather_cont_part1;
	lv_obj_t *screen_weather_img_weather;
	lv_obj_t *screen_weather_label_cityName;
	lv_obj_t *screen_weather_label_temDateMin;
	lv_obj_t *screen_weather_label_temDateMax;
	lv_obj_t *screen_weather_label_temDate;
	lv_obj_t *screen_weather_label_weather;
	lv_obj_t *screen_weather_cont_day3;
	lv_obj_t *screen_weather_img_3day;
	lv_obj_t *screen_weather_label_3day;
	lv_obj_t *screen_weather_label_3tem;
	lv_obj_t *screen_weather_label_3weather;
	lv_obj_t *screen_weather_cont_day2;
	lv_obj_t *screen_weather_img_2day;
	lv_obj_t *screen_weather_label_2day;
	lv_obj_t *screen_weather_label_2tem;
	lv_obj_t *screen_weather_label_2weather;
	lv_obj_t *screen_weather_cont_day1;
	lv_obj_t *screen_weather_img_1day;
	lv_obj_t *screen_weather_label_1day;
	lv_obj_t *screen_weather_label_1tem;
	lv_obj_t *screen_weather_label_1weather;
	lv_obj_t *screen_weather_cont_Allweather;
	lv_obj_t *screen_weather_img_9;
	lv_obj_t *screen_weather_img_4;
	lv_obj_t *screen_weather_img_5;
	lv_obj_t *screen_weather_img_6;
	lv_obj_t *screen_weather_img_7;
	lv_obj_t *screen_weather_img_8;
	lv_obj_t *screen_weather_img_10;
	lv_obj_t *screen_weather_img_15;
	lv_obj_t *screen_weather_img_11;
	lv_obj_t *screen_weather_img_12;
	lv_obj_t *screen_weather_img_13;
	lv_obj_t *screen_weather_img_14;
	lv_obj_t *screen_weather_img_21;
	lv_obj_t *screen_weather_img_16;
	lv_obj_t *screen_weather_img_17;
	lv_obj_t *screen_weather_img_20;
	lv_obj_t *screen_weather_img_19;
	lv_obj_t *screen_weather_img_18;
	lv_obj_t *screen_music;
	bool screen_music_del;
	lv_obj_t *screen_music_cont_music;
	lv_obj_t *screen_music_img_music;
	lv_obj_t *screen_music_btn_next;
	lv_obj_t *screen_music_btn_next_label;
	lv_obj_t *screen_music_btn_prev;
	lv_obj_t *screen_music_btn_prev_label;
	lv_obj_t *screen_music_btn_playing;
	lv_obj_t *screen_music_btn_playing_label;
	lv_obj_t *screen_music_btn_list;
	lv_obj_t *screen_music_btn_list_label;
	lv_obj_t *screen_music_line_1;
	lv_obj_t *screen_music_slider_progressTime;
	lv_obj_t *screen_music_label_lyric;
	lv_obj_t *screen_music_label_progressTime;
	lv_obj_t *screen_music_label_endTime;
	lv_obj_t *screen_music_label_singer;
	lv_obj_t *screen_music_label_song;
	lv_obj_t *screen_music_label_fileName;
	lv_obj_t *screen_music_cont_list;
	lv_obj_t *screen_music_list_music;
	lv_obj_t *screen_music_list_music_item0;
	lv_obj_t *screen_music_list_music_item1;
	lv_obj_t *screen_music_list_music_item2;
	lv_obj_t *screen_music_btn_closeList;
	lv_obj_t *screen_music_btn_closeList_label;
	lv_obj_t *screen_clock;
	bool screen_clock_del;
	lv_obj_t *screen_clock_cont_clock;
	lv_obj_t *screen_clock_analog_clock_1;
	lv_obj_t *screen_clock_digital_clock_1;
	lv_obj_t *screen_video;
	bool screen_video_del;
	lv_obj_t *screen_video_cont_video;
	lv_obj_t *screen_video_img_video;
	lv_obj_t *screen_video_cont_videoCtrl;
	lv_obj_t *screen_video_bar_time;
	lv_obj_t *screen_video_btn_playing;
	lv_obj_t *screen_video_btn_playing_label;
	lv_obj_t *screen_video_btn_prev;
	lv_obj_t *screen_video_btn_prev_label;
	lv_obj_t *screen_video_btn_next;
	lv_obj_t *screen_video_btn_next_label;
	lv_obj_t *screen_video_btn_close;
	lv_obj_t *screen_video_btn_close_label;
	lv_obj_t *screen_video_btn_list;
	lv_obj_t *screen_video_btn_list_label;
	lv_obj_t *screen_video_label_fileName;
	lv_obj_t *screen_video_label_progressTime;
	lv_obj_t *screen_video_btn_back;
	lv_obj_t *screen_video_btn_back_label;
	lv_obj_t *screen_video_cont_list;
	lv_obj_t *screen_video_list_video;
	lv_obj_t *screen_video_list_video_item0;
	lv_obj_t *screen_video_list_video_item1;
	lv_obj_t *screen_video_btn_closeList;
	lv_obj_t *screen_video_btn_closeList_label;
	lv_obj_t *screen_carDashboard;
	bool screen_carDashboard_del;
	lv_obj_t *screen_carDashboard_img_carBack;
	lv_obj_t *screen_carDashboard_img_base;
	lv_obj_t *screen_carDashboard_cont_rSpeed;
	lv_obj_t *screen_carDashboard_img_rSpeed;
	lv_obj_t *screen_carDashboard_img_needle;
	lv_obj_t *screen_carDashboard_img_carLog;
	lv_obj_t *screen_carDashboard_label_speedNum1;
	lv_obj_t *screen_carDashboard_label_speedNum2;
	lv_obj_t *screen_carDashboard_label_speedRpm;
	lv_obj_t *screen_carDashboard_meter_rSpeed;
	lv_meter_scale_t *screen_carDashboard_meter_rSpeed_scale_0;
	lv_meter_indicator_t *screen_carDashboard_meter_rSpeed_scale_0_ndline_0;
	lv_meter_indicator_t *screen_carDashboard_meter_rSpeed_scale_0_arc_0;
	lv_obj_t *screen_carDashboard_cont_cSpeed;
	lv_obj_t *screen_carDashboard_img_cSpeed;
	lv_obj_t *screen_carDashboard_img_carLog1;
	lv_obj_t *screen_carDashboard_label_speedNum4;
	lv_obj_t *screen_carDashboard_label_speedNum3;
	lv_obj_t *screen_carDashboard_label_speedSpd;
	lv_obj_t *screen_carDashboard_meter_cSpeed;
	lv_meter_scale_t *screen_carDashboard_meter_cSpeed_scale_0;
	lv_meter_indicator_t *screen_carDashboard_meter_cSpeed_scale_0_ndline_0;
	lv_meter_indicator_t *screen_carDashboard_meter_cSpeed_scale_0_arc_0;
	lv_obj_t *screen_carDashboard_img_line1;
	lv_obj_t *screen_carDashboard_img_line2;
	lv_obj_t *screen_carDashboard_img_line3;
	lv_obj_t *screen_carDashboard_img_line4;
	lv_obj_t *screen_carDashboard_img_cen1;
	lv_obj_t *screen_carDashboard_label_largeNum;
	lv_obj_t *screen_carDashboard_label_largeU;
	lv_obj_t *screen_carDashboard_img_arc1;
	lv_obj_t *screen_carDashboard_img_arc2;
	lv_obj_t *screen_carDashboard_cont_bt;
	lv_obj_t *screen_carDashboard_cont_tpR;
	lv_obj_t *screen_carDashboard_img_AbsOff;
	lv_obj_t *screen_carDashboard_img_Door;
	lv_obj_t *screen_carDashboard_img_Seatbelt;
	lv_obj_t *screen_carDashboard_img_AbsOn;
	lv_obj_t *screen_carDashboard_cont_tpL;
	lv_obj_t *screen_carDashboard_img_RearFog;
	lv_obj_t *screen_carDashboard_img_FrontFog;
	lv_obj_t *screen_carDashboard_img_HighBeam;
	lv_obj_t *screen_carDashboard_img_car1;
	lv_obj_t *screen_carDashboard_img_BGarc;
	lv_obj_t *screen_carDashboard_img_turnR;
	lv_obj_t *screen_carDashboard_img_turnL;
	lv_obj_t *screen_carDashboard_img_handbrake;
	lv_obj_t *screen_carDashboard_label_gear;
	lv_obj_t *screen_map;
	bool screen_map_del;
	lv_obj_t *screen_map_imgbtn_map;
	lv_obj_t *screen_map_imgbtn_map_label;
	lv_obj_t *screen_ai;
	bool screen_ai_del;
	lv_obj_t *screen_carTrain_Text;
	bool screen_carTrain_Text_del;
	lv_obj_t *screen_carTrain_Text_cont_main;
	lv_obj_t *screen_carTrain_Text_cont_login;
	lv_obj_t *screen_carTrain_Text_label_stdPwd;
	lv_obj_t *screen_carTrain_Text_label_stdNum;
	lv_obj_t *screen_carTrain_Text_ta_stdPwd;
	lv_obj_t *screen_carTrain_Text_ta_stdNum;
	lv_obj_t *screen_carTrain_Text_btn_login;
	lv_obj_t *screen_carTrain_Text_btn_login_label;
	lv_obj_t *screen_carTrain_Text_btn_switch;
	lv_obj_t *screen_carTrain_Text_btn_switch_label;
	lv_obj_t *screen_carTrain_Text_label_title;
	lv_obj_t *screen_carTrain_Text_tileview_project;
	lv_obj_t *screen_carTrain_Text_tileview_project_tile_01;
	lv_obj_t *screen_carTrain_Text_tileview_project_tile_02;
	lv_obj_t *screen_carTrain_Text_tileview_project_tile_03;
	lv_obj_t *screen_carTrain_Text_tileview_project_tile_04;
	lv_obj_t *screen_carTrain_Text_tileview_project_tile_05;
	lv_obj_t *screen_carTrain_Text_label_proTitle01;
	lv_obj_t *screen_carTrain_Text_cont_proMain01;
	lv_obj_t *screen_carTrain_Text_label_proTile02;
	lv_obj_t *screen_carTrain_Text_cont_proMain02;
	lv_obj_t *screen_carTrain_Text_label_proTile03;
	lv_obj_t *screen_carTrain_Text_cont_proMain03;
	lv_obj_t *screen_carTrain_Text_label_proTile04;
	lv_obj_t *screen_carTrain_Text_cont_proMain04;
	lv_obj_t *screen_carTrain_Text_label_proTile05;
	lv_obj_t *screen_carTrain_Text_cont_proTile05;
	lv_obj_t *screen_carTrain_Text_label_projectNum2;
	lv_obj_t *screen_carTrain_Text_label_projectNum1;
	lv_obj_t *screen_carTrain_Text_btn_carTrainBK;
	lv_obj_t *screen_carTrain_Text_btn_carTrainBK_label;
	lv_obj_t *screen_carTrain_login;
	bool screen_carTrain_login_del;
	lv_obj_t *screen_carTrain_login_cont_bk_login;
	lv_obj_t *screen_carTrain_login_cont_left;
	lv_obj_t *screen_carTrain_login_img_loginIMG;
	lv_obj_t *screen_carTrain_login_btn_login02;
	lv_obj_t *screen_carTrain_login_btn_login02_label;
	lv_obj_t *screen_carTrain_login_btn_login01;
	lv_obj_t *screen_carTrain_login_btn_login01_label;
	lv_obj_t *screen_carTrain_login_label_taNum;
	lv_obj_t *screen_carTrain_login_label_num;
	lv_obj_t *screen_carTrain_login_cont_right;
	lv_obj_t *screen_carTrain_login_label_numName;
	lv_obj_t *screen_carTrain_login_btn_1;
	lv_obj_t *screen_carTrain_login_btn_1_label;
	lv_obj_t *screen_carTrain_login_btn_2;
	lv_obj_t *screen_carTrain_login_btn_2_label;
	lv_obj_t *screen_carTrain_login_btn_3;
	lv_obj_t *screen_carTrain_login_btn_3_label;
	lv_obj_t *screen_carTrain_login_btn_4;
	lv_obj_t *screen_carTrain_login_btn_4_label;
	lv_obj_t *screen_carTrain_login_btn_5;
	lv_obj_t *screen_carTrain_login_btn_5_label;
	lv_obj_t *screen_carTrain_login_btn_6;
	lv_obj_t *screen_carTrain_login_btn_6_label;
	lv_obj_t *screen_carTrain_login_btn_7;
	lv_obj_t *screen_carTrain_login_btn_7_label;
	lv_obj_t *screen_carTrain_login_btn_8;
	lv_obj_t *screen_carTrain_login_btn_8_label;
	lv_obj_t *screen_carTrain_login_btn_9;
	lv_obj_t *screen_carTrain_login_btn_9_label;
	lv_obj_t *screen_carTrain_login_btn_empty;
	lv_obj_t *screen_carTrain_login_btn_empty_label;
	lv_obj_t *screen_carTrain_login_btn_0;
	lv_obj_t *screen_carTrain_login_btn_0_label;
	lv_obj_t *screen_carTrain_login_btn_delete;
	lv_obj_t *screen_carTrain_login_btn_delete_label;
	lv_obj_t *screen_carTrain_login_img_line;
	lv_obj_t *screen_carTrain_login_img_title02BGD;
	lv_obj_t *screen_carTrain_login_label_title02;
	lv_obj_t *screen_carTrain_login_label_title01;
	lv_obj_t *screen_carTrain_login_label_comment;
	lv_obj_t *screen_carTrain_login_label_version;
	lv_obj_t *screen_carTrain_subject;
	bool screen_carTrain_subject_del;
	lv_obj_t *screen_carTrain_subject_cont_bk;
	lv_obj_t *screen_carTrain_subject_img_line;
	lv_obj_t *screen_carTrain_subject_img_title02BGD;
	lv_obj_t *screen_carTrain_subject_label_title02;
	lv_obj_t *screen_carTrain_subject_label_title01;
	lv_obj_t *screen_carTrain_subject_label_num;
	lv_obj_t *screen_carTrain_subject_btn_start;
	lv_obj_t *screen_carTrain_subject_btn_start_label;
	lv_obj_t *screen_carTrain_subject_cont_1;
	lv_obj_t *screen_carTrain_subject_img_1;
	lv_obj_t *screen_carTrain_subject_label_1;
	lv_obj_t *screen_carTrain_subject_cont_2;
	lv_obj_t *screen_carTrain_subject_img_2;
	lv_obj_t *screen_carTrain_subject_label_2;
	lv_obj_t *screen_carTrain_subject_cont_3;
	lv_obj_t *screen_carTrain_subject_img_3;
	lv_obj_t *screen_carTrain_subject_label_3;
	lv_obj_t *screen_carTrain_subject_cont_4;
	lv_obj_t *screen_carTrain_subject_img_4;
	lv_obj_t *screen_carTrain_subject_label_4;
	lv_obj_t *screen_carTrain_subject_cont_5;
	lv_obj_t *screen_carTrain_subject_img_5;
	lv_obj_t *screen_carTrain_subject_label_5;
	lv_obj_t *screen_carTrain_subject_btn_back;
	lv_obj_t *screen_carTrain_subject_btn_back_label;
	lv_obj_t *screen_carTrain_subject_label_version;
	lv_obj_t *screen_carTrain_slope;
	bool screen_carTrain_slope_del;
	lv_obj_t *screen_carTrain_slope_cont_1;
	lv_obj_t *screen_carTrain_slope_img_line;
	lv_obj_t *screen_carTrain_slope_img_title02BGD;
	lv_obj_t *screen_carTrain_slope_label_title02;
	lv_obj_t *screen_carTrain_slope_label_title01;
	lv_obj_t *screen_carTrain_slope_label_num;
	lv_obj_t *screen_carTrain_slope_label_version;
	lv_obj_t *screen_carTrain_slope_cont_2;
	lv_obj_t *screen_carTrain_slope_label_1;
	lv_obj_t *screen_carTrain_slope_label_countDown;
	lv_obj_t *screen_carTrain_slope_bar_countDown;
	lv_obj_t *screen_carTrain_slope_cont_3;
	lv_obj_t *screen_carTrain_slope_label_2;
	lv_obj_t *screen_carTrain_slope_label_slop;
	lv_obj_t *screen_carTrain_slope_canvas_cam;
	lv_obj_t *screen_carTrain_slope_cont_4;
	lv_obj_t *screen_carTrain_slope_label_5;
	lv_obj_t *screen_carTrain_slope_label_countScore;
	lv_obj_t *screen_carTrain_slope_btn_start;
	lv_obj_t *screen_carTrain_slope_btn_start_label;
	lv_obj_t *screen_carTrain_slope_btn_stop;
	lv_obj_t *screen_carTrain_slope_btn_stop_label;
	lv_obj_t *screen_carTrain_slope_btn_end;
	lv_obj_t *screen_carTrain_slope_btn_end_label;
	lv_obj_t *screen_carTrain_slope_btn_restart;
	lv_obj_t *screen_carTrain_slope_btn_restart_label;
	lv_obj_t *screen_carTrain_slope_btn_back;
	lv_obj_t *screen_carTrain_slope_btn_back_label;
	lv_obj_t *screen_carTrain_slope_img_road;
	lv_obj_t *screen_carTrain_slope_img_car;
	lv_obj_t *screen_carTrain_slope_cont_5;
	lv_obj_t *screen_carTrain_slope_label_7;
	lv_obj_t *screen_carTrain_slope_label_speedNum;
	lv_obj_t *screen_carTrain_slope_cont_6;
	lv_obj_t *screen_carTrain_slope_label_9;
	lv_obj_t *screen_carTrain_slope_label_rotateNum;
	lv_obj_t *screen_carTrain_slope_img_1;
	lv_obj_t *screen_carTrain_slope_img_2;
	lv_obj_t *screen_carTrain_slope_cont_7;
	lv_obj_t *screen_carTrain_slope_label_11;
	lv_obj_t *screen_carTrain_slope_label_frontNum;
	lv_obj_t *screen_carTrain_slope_cont_8;
	lv_obj_t *screen_carTrain_slope_label_13;
	lv_obj_t *screen_carTrain_slope_label_rightNum;
	lv_obj_t *screen_carTrain_slope_cont_9;
	lv_obj_t *screen_carTrain_slope_img_carDoor;
	lv_obj_t *screen_carTrain_slope_img_parkingBrake;
	lv_obj_t *screen_carTrain_slope_img_safetyBelt;
	lv_obj_t *screen_carTrain_slope_label_state;
	lv_obj_t *screen_carTrain_score;
	bool screen_carTrain_score_del;
	lv_obj_t *screen_carTrain_score_cont_1;
	lv_obj_t *screen_carTrain_score_img_line;
	lv_obj_t *screen_carTrain_score_img_title02BGD;
	lv_obj_t *screen_carTrain_score_label_title02;
	lv_obj_t *screen_carTrain_score_label_ttitle01;
	lv_obj_t *screen_carTrain_score_label_num;
	lv_obj_t *screen_carTrain_score_cont_2;
	lv_obj_t *screen_carTrain_score_label_1;
	lv_obj_t *screen_carTrain_score_label_8;
	lv_obj_t *screen_carTrain_score_cont_3;
	lv_obj_t *screen_carTrain_score_label_2;
	lv_obj_t *screen_carTrain_score_label_7;
	lv_obj_t *screen_carTrain_score_cont_4;
	lv_obj_t *screen_carTrain_score_label_score;
	lv_obj_t *screen_carTrain_score_img_line1;
	lv_obj_t *screen_carTrain_score_label_5;
	lv_obj_t *screen_carTrain_score_label_4;
	lv_obj_t *screen_carTrain_score_label_title03;
	lv_obj_t *screen_carTrain_score_btn_restart;
	lv_obj_t *screen_carTrain_score_btn_restart_label;
	lv_obj_t *screen_carTrain_score_btn_back;
	lv_obj_t *screen_carTrain_score_btn_back_label;
	lv_obj_t *screen_carTrain_score_btn_save;
	lv_obj_t *screen_carTrain_score_btn_save_label;
	lv_obj_t *screen_carTrain_score_label_version;
	lv_obj_t *g_kb_top_layer;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_scr_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void * var, int32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                       uint16_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                       lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_ready_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);


void init_scr_del_flag(lv_ui *ui);

void setup_ui(lv_ui *ui);

void init_keyboard(lv_ui *ui);

extern lv_ui guider_ui;


void setup_scr_screen_home(lv_ui *ui);
void setup_scr_screen_cam(lv_ui *ui);
void setup_scr_screen_weather(lv_ui *ui);
void setup_scr_screen_music(lv_ui *ui);
void setup_scr_screen_clock(lv_ui *ui);
void setup_scr_screen_video(lv_ui *ui);
void setup_scr_screen_carDashboard(lv_ui *ui);
void setup_scr_screen_map(lv_ui *ui);
void setup_scr_screen_ai(lv_ui *ui);
void setup_scr_screen_carTrain_Text(lv_ui *ui);
void setup_scr_screen_carTrain_login(lv_ui *ui);
void setup_scr_screen_carTrain_subject(lv_ui *ui);
void setup_scr_screen_carTrain_slope(lv_ui *ui);
void setup_scr_screen_carTrain_score(lv_ui *ui);
LV_IMG_DECLARE(_homeBack_alpha_800x480);

LV_IMG_DECLARE(_videoplayer_100x100);

LV_IMG_DECLARE(_music_100x100);

LV_IMG_DECLARE(_weather_100x100);

LV_IMG_DECLARE(_calculator2_100x100);

LV_IMG_DECLARE(_settings_100x100);

LV_IMG_DECLARE(_gallery3d_100x100);

LV_IMG_DECLARE(_calendar_100x100);

LV_IMG_DECLARE(_deskclock_100x100);

LV_IMG_DECLARE(_camera_100x100);

LV_IMG_DECLARE(_notes_100x100);

LV_IMG_DECLARE(_soundrecorder_100x100);

LV_IMG_DECLARE(_voicedialer_100x100);

LV_IMG_DECLARE(_carTrain_100x100);

LV_IMG_DECLARE(_musicBack2l1_800x480);

LV_IMG_DECLARE(_weatherBK_800x480);
LV_IMG_DECLARE(_weather_0_alpha_150x150);
LV_IMG_DECLARE(_weather_2_alpha_100x100);
LV_IMG_DECLARE(_weather_12_alpha_100x100);
LV_IMG_DECLARE(_weather_1_alpha_100x100);
LV_IMG_DECLARE(_weather_3_alpha_100x100);
LV_IMG_DECLARE(_weather_18_alpha_100x100);
LV_IMG_DECLARE(_weather_2_alpha_100x100);
LV_IMG_DECLARE(_weather_22_alpha_100x100);
LV_IMG_DECLARE(_weather_13_alpha_100x100);
LV_IMG_DECLARE(_weather_24_alpha_100x100);
LV_IMG_DECLARE(_weather_4_alpha_100x100);
LV_IMG_DECLARE(_weather_18_alpha_150x150);
LV_IMG_DECLARE(_weather_7_alpha_100x100);
LV_IMG_DECLARE(_weather_1_alpha_150x150);
LV_IMG_DECLARE(_weather_13_alpha_150x150);
LV_IMG_DECLARE(_weather_12_alpha_150x150);
LV_IMG_DECLARE(_weather_7_alpha_150x150);
LV_IMG_DECLARE(_weather_2_alpha_150x150);
LV_IMG_DECLARE(_weather_22_alpha_150x150);
LV_IMG_DECLARE(_weather_4_alpha_150x150);
LV_IMG_DECLARE(_weather_3_alpha_150x150);
LV_IMG_DECLARE(_weather_24_alpha_150x150);

LV_IMG_DECLARE(_musicBack2l1_800x480);
LV_IMG_DECLARE(_musicack_alpha_250x250);

LV_IMG_DECLARE(_musicBack2l1_800x300);
LV_IMG_DECLARE(_noVideo_alpha_800x450);
LV_IMG_DECLARE(_musicBack2l1_alpha_800x480);
LV_IMG_DECLARE(_Base_alpha_800x400);
LV_IMG_DECLARE(_gauge_bg_alpha_250x250);
LV_IMG_DECLARE(_gauge_needle_alpha_94x12);
LV_IMG_DECLARE(_car_icon_alpha_75x15);
LV_IMG_DECLARE(_gauge_needle_alpha_94x12);
LV_IMG_DECLARE(_gauge_bgL_alpha_250x250);
LV_IMG_DECLARE(_car_icon_alpha_75x15);
LV_IMG_DECLARE(_gauge_needle_alpha_94x12);
LV_IMG_DECLARE(_line1_alpha_141x266);
LV_IMG_DECLARE(_line2_alpha_141x266);
LV_IMG_DECLARE(_line3_alpha_183x340);
LV_IMG_DECLARE(_line4_alpha_183x340);
LV_IMG_DECLARE(_cen1_alpha_56x300);
LV_IMG_DECLARE(_arc1_alpha_362x17);
LV_IMG_DECLARE(_arc2_alpha_362x17);
LV_IMG_DECLARE(_ABS0_alpha_55x45);
LV_IMG_DECLARE(_Door_alpha_45x45);
LV_IMG_DECLARE(_Seatbelt_alpha_45x45);
LV_IMG_DECLARE(_ABS1_alpha_55x45);
LV_IMG_DECLARE(_RearFog_alpha_45x40);
LV_IMG_DECLARE(_FrontFog_alpha_45x40);
LV_IMG_DECLARE(_HighBeam_alpha_42x35);
LV_IMG_DECLARE(_car1_alpha_100x100);
LV_IMG_DECLARE(_gauge_indicator_alpha_220x220);
LV_IMG_DECLARE(_TurnSignalR_alpha_60x60);
LV_IMG_DECLARE(_TurnSignalL_alpha_60x60);
LV_IMG_DECLARE(_handbrake_alpha_54x45);
LV_IMG_DECLARE(_weatherBK_alpha_800x480);

LV_IMG_DECLARE(_btn_20x20);

LV_IMG_DECLARE(_carTrain_bg_330x330);
LV_IMG_DECLARE(_login_alpha_100x100);

LV_IMG_DECLARE(_carTrain_bg_330x330);
LV_IMG_DECLARE(_title_alpha_790x5);
LV_IMG_DECLARE(_title_alpha_240x35);
LV_IMG_DECLARE(_title_alpha_790x5);
LV_IMG_DECLARE(_title_alpha_240x35);

LV_IMG_DECLARE(_carTrain_bg_200x140);
LV_IMG_DECLARE(_p001_alpha_110x74);

LV_IMG_DECLARE(_carTrain_bg_200x140);
LV_IMG_DECLARE(_p002_alpha_110x75);

LV_IMG_DECLARE(_carTrain_bg_200x140);
LV_IMG_DECLARE(_p003_alpha_110x70);

LV_IMG_DECLARE(_carTrain_bg_200x140);
LV_IMG_DECLARE(_p004_alpha_110x70);

LV_IMG_DECLARE(_on_200x140);
LV_IMG_DECLARE(_p005_alpha_110x70);
LV_IMG_DECLARE(_title_alpha_790x5);
LV_IMG_DECLARE(_title_alpha_240x35);

LV_IMG_DECLARE(_carTrain_bg_176x65);

LV_IMG_DECLARE(_carTrain_bg_176x38);

LV_IMG_DECLARE(_carTrain_bg_176x100);
LV_IMG_DECLARE(_road_alpha_405x140);
LV_IMG_DECLARE(_car_alpha_230x90);

LV_IMG_DECLARE(_carTrain_bg_150x100);

LV_IMG_DECLARE(_carTrain_bg_100x35);
LV_IMG_DECLARE(_0001_alpha_360x45);
LV_IMG_DECLARE(_0002_alpha_360x45);

LV_IMG_DECLARE(_carTrain_bg_170x45);

LV_IMG_DECLARE(_carTrain_bg_170x45);

LV_IMG_DECLARE(_carTrain_bg_150x100);
LV_IMG_DECLARE(_Door_alpha_45x45);
LV_IMG_DECLARE(_handbrake_alpha_45x42);
LV_IMG_DECLARE(_Seatbelt_alpha_45x45);
LV_IMG_DECLARE(_title_alpha_790x5);
LV_IMG_DECLARE(_title_alpha_240x35);

LV_IMG_DECLARE(_carTrain_bg_240x240);

LV_IMG_DECLARE(_carTrain_bg_240x240);

LV_IMG_DECLARE(_carTrain_bg_220x240);
LV_IMG_DECLARE(_title_alpha_200x5);

LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_18)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_40)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_16)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_20)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_14)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_25)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_30)
LV_FONT_DECLARE(lv_font_montserratMedium_16)
LV_FONT_DECLARE(lv_font_montserratMedium_18)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_24)
LV_FONT_DECLARE(lv_font_montserratMedium_20)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_12)
LV_FONT_DECLARE(lv_font_Acme_Regular_25)
LV_FONT_DECLARE(lv_font_Acme_Regular_12)
LV_FONT_DECLARE(lv_font_Acme_Regular_145)
LV_FONT_DECLARE(lv_font_Acme_Regular_35)
LV_FONT_DECLARE(lv_font_Acme_Regular_50)
LV_FONT_DECLARE(lv_font_montserratMedium_58)
LV_FONT_DECLARE(lv_font_montserratMedium_12)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_15)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_50)
LV_FONT_DECLARE(lv_font_SourceHanSerifSC_Regular_75)


#ifdef __cplusplus
}
#endif
#endif
