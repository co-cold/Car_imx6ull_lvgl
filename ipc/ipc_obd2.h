#ifndef IPC_OBD2_H
#define IPC_OBD2_H

/*
 * ipc_obd2.h — OBD-II IPC 通信接口（D-Bus 客户端）
 *
 * 订阅 obd2_service 的 Obd2DataUpdated（含 ISO-TP 统计与 0x362 场景字段），
 * 并在 ScenarioDone 信号到达时回调，供主进程结束训练、评分并落库。
 */

#include <pthread.h>
#include <dbus/dbus.h>
#include "obd2_drv.h"

typedef void (*ipc_obd2_data_cb_t)(const Obd2_Data_t *data, void *user_data);
/* 剧本单次跑完回调：scenario / phase_count / violation_mask */
typedef void (*ipc_obd2_scene_done_cb_t)(int scenario, int phase_count,
                                        int violation_mask, void *user_data);

int  ipc_obd2_init(const char *bus_address,
                   ipc_obd2_data_cb_t cb, void *user_data);
int  ipc_obd2_get_data(Obd2_Data_t *data);
int  ipc_obd2_is_connected(void);

/* 注册"剧本完成"回调（可在 init 之前或之后调用） */
void ipc_obd2_set_scene_done_cb(ipc_obd2_scene_done_cb_t cb, void *user_data);

void ipc_obd2_deinit(void);

#endif
