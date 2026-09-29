#ifndef __CUSTOM_CARDASHBOARD_H__
#define __CUSTOM_CARDASHBOARD_H__

#include "gui_guider.h"
#include "lvgl.h"

int car_dashboard_init(lv_ui *ui);
void car_dashboard_deinit(void);
void setup_meter_arc_image(lv_ui *ui);

/* 挡位/驻车制动：由 OBD2 真实数据驱动（无数据时可手动注入演示） */
void car_dashboard_set_gear(int gear);          /* 0=P -1=R 1~6=挡位 8=N */
void car_dashboard_set_handbrake(bool on);      /* true=拉起 */

#endif