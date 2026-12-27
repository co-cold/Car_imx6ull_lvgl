#ifndef __CUSTOM_SETTINGS_H__
#define __CUSTOM_SETTINGS_H__

/*
 * custom_settings.h — 设置 App（首页齿轮图标进入）：设置主页 + 子页「无线网络」
 */

#include "gui_guider.h"

#ifdef __cplusplus
extern "C" {
#endif

void custom_settings_open(void);
void setup_scr_custom_settings(lv_ui *ui);
void setup_scr_custom_wifi(lv_ui *ui);

#ifdef __cplusplus
}
#endif

#endif /* __CUSTOM_SETTINGS_H__ */
