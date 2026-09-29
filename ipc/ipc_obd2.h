#ifndef IPC_OBD2_H
#define IPC_OBD2_H

/*
 * ipc_obd2.h — OBD-II IPC 通信接口（D-Bus 客户端）
 *
 * 功能：通过 D-Bus 从 obd2_service 订阅完整 OBD-II 诊断数据
 *       （Obd2_Data_t：转速/车速/冷却液温度/节气门/负荷/挡位/驻车制动），
 *       供主进程传感器融合、起步监测、仪表盘显示使用。
 */

#include <pthread.h>
#include <dbus/dbus.h>

#include "obd2_drv.h"

typedef void (*ipc_obd2_data_cb_t)(const Obd2_Data_t *data, void *user_data);

/* 初始化并订阅 obd2_service（等待服务上线，必要时自动重连） */
int  ipc_obd2_init(const char *bus_address,
                   ipc_obd2_data_cb_t cb, void *user_data);

/* 获取最新 OBD-II 诊断数据（线程安全） */
int  ipc_obd2_get_data(Obd2_Data_t *data);

/* 查询 OBD-II 服务是否已连接 */
int  ipc_obd2_is_connected(void);

/* 处理 D-Bus 事件（在 LVGL 主循环中周期调用） */
void ipc_obd2_dispatch(int timeout_ms);

/* 释放资源 */
void ipc_obd2_deinit(void);

#endif