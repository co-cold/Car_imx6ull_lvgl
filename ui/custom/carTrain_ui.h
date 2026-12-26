#ifndef __CARTRAIN_UI_H__
#define __CARTRAIN_UI_H__

/*
 * carTrain_ui.h — CarTrain 驾培系统纯代码 UI（可选替换 GUI Guider 生成页）
 *
 * 回退方式：使用 git 回到上一提交即可恢复原 GUI Guider 页面。
 */

#include "gui_guider.h"
#include "dev/obd2_drv.h"
#include "dev/scoring_engine.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 与 GUI Guider 生成页同名的 setup 入口（桌面/其他 app 无需改动） */
void setup_scr_screen_carTrain_login(lv_ui *ui);
void setup_scr_screen_carTrain_subject(lv_ui *ui);
void setup_scr_screen_carTrain_slope(lv_ui *ui);
void setup_scr_screen_carTrain_score(lv_ui *ui);
/* 学员查询页（独立页：左侧学员档案列表 + 右侧历次训练记录），由登录页入口进入 */
void setup_scr_screen_carTrain_query(lv_ui *ui);

/* 供 custom_carTrain.c 调用的 UI 状态刷新接口 */
void carTrain_ui_set_buttons(int mode);      /* 0=待机 1=训练中 2=暂停 3=已结束 */
void carTrain_ui_set_state(const char *text, lv_color_t color);
void carTrain_ui_set_phase(train_state_t st);
void carTrain_ui_set_body_status(int seatbelt, int handbrake, int door_closed, int turn_left);
void carTrain_ui_set_protocol(const Obd2_Data_t *obd);
void carTrain_ui_set_last_event(const char *text, bool warn);
void carTrain_ui_show_tip(const char *text, bool warn);
void carTrain_ui_clear_tip(void);

#ifdef __cplusplus
}
#endif

#endif /* __CARTRAIN_UI_H__ */
