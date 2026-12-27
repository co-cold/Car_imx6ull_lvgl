#ifndef __APP_OBD2_H__
#define __APP_OBD2_H__

#include "cmsis_os.h"
#include <stdint.h>
#include "obd2_protocol.h"

/* ==================== 车载状态结构体 ====================
 * 字段语义与 dev/obd2_protocol.h、板端 dev/obd2_drv.h 严格一致。
 * 特别注意 door_closed：1=车门关好，0=车门开（历史版本两侧相反，已统一）。
 */
typedef struct {
    uint8_t  gear;         /* 档位，见 OBD2_GEAR_* */
    uint8_t  brake;        /* 0=松开 1=踩下 */
    uint8_t  handbrake;    /* 0=放下 1=拉起 */
    uint8_t  seatbelt;     /* 0=未系 1=已系 */
    uint8_t  door_closed;  /* 0=开   1=关好  <-- 与板端统一 */
    uint8_t  left_turn;    /* 0=关   1=左转向灯开 */
    uint16_t rpm;          /* 发动机转速 rpm */
    uint8_t  speed;        /* 车速 km/h */
    uint8_t  throttle;     /* 节气门开度 % */
    uint8_t  coolant;      /* 冷却液温度 ℃ */
    uint8_t  dtc_present;  /* 0=无故障 1=存在故障码 */
} obd2_vehicle_t;

/* ==================== 工作模式 ==================== */
typedef enum {
    OBD2_MODE_AUTO = 0,   /* 自动：按选中场景剧本单次运行 */
    OBD2_MODE_MANUAL,     /* 手动：编码器/菜单设定参数 */
} obd2_mode_t;

/* ==================== 场景（7 套激励数据，0x363.D1 选组） ====================
 * 场景序号 idx 与 0x362.D0 场景编号 id 的对应：id = idx + 1
 *   0 A_PASS     合格对照组
 *   1 B_VIOL     综合违规（7 条 CAN 规则全触发）
 *   2 C_SEATDOOR 仅未系带+车门开（R01/R02）
 *   3 D_BADPARK  仅停车未挂空挡/未拉手刹（R10/R15）
 *   4 E_STALL    仅熄火（R13）
 *   5 F_BADSTART 仅起步错档+无转向灯（R11/R16）
 *   6 G_MIXED    组合：未系带+停车未拉手刹+错档起步（R01/R10/R16）
 */
typedef enum {
    OBD2_SCENE_PASS_IDX      = 0,
    OBD2_SCENE_VIOLATION_IDX = 1,
    OBD2_SCENE_NO_SEATBELT_IDX = 2,
    OBD2_SCENE_BAD_PARK_IDX  = 3,
    OBD2_SCENE_STALL_IDX     = 4,
    OBD2_SCENE_BAD_START_IDX = 5,
    OBD2_SCENE_MIXED_IDX     = 6
} obd2_scene_idx_t;

/* ==================== 对外接口 ==================== */
void App_Obd2_Task(void *argument);
void Obd2_GetVehicleState(obd2_vehicle_t *v);

/* 场景控制（HMI 菜单 / 快捷键调用） */
void        Obd2_SetScenario(uint8_t idx);    /* 切场景并从头单次运行 */
uint8_t     Obd2_GetScenario(void);           /* 返回 0x362.D0 场景编号 1..7（OBD2_SCENE_*） */
uint8_t     Obd2_GetScenarioIndex(void);      /* 返回场景序号 0..6（下标） */
const char *Obd2_GetScenarioTitle(void);      /* 当前场景短名：A_PASS/B_VIOL/... */
uint8_t     Obd2_GetPhase(void);              /* 当前阶段号 */
uint8_t     Obd2_GetPhaseCount(void);         /* 总阶段数 */
uint8_t     Obd2_IsScenarioDone(void);        /* 剧本是否单次跑完 */
uint8_t     Obd2_GetViolationMask(void);      /* 0x362.D4 违规位图 */
const char *Obd2_GetPhaseName(void);          /* 当前阶段英文名（OLED 显示） */
uint32_t    Obd2_GetSceneTotalMs(void);       /* 当前场景总时长 ms（恒 30000） */
uint32_t    Obd2_GetSceneElapsedMs(void);     /* 当前场景已播放时长 ms（OLED 进度条） */
void        Obd2_ResetScenario(void);         /* 复位当前场景到阶段 0 */

/* 无按键演示模式：A~G 场景自动循环（默认关闭=单次，板端 0x363 选组/复位） */
void        Obd2_SetAutoLoop(int on);
int         Obd2_IsAutoLoop(void);

/* 原有控制接口 */
void Obd2_SetMode(obd2_mode_t mode);
obd2_mode_t Obd2_GetMode(void);
void Obd2_Pause(int pause);
int  Obd2_IsPaused(void);
void Obd2_SetSpeed(uint8_t kmh);
void Obd2_SetThrottle(uint8_t pct);
void Obd2_SetGear(uint8_t gear);
void Obd2_SetHandbrake(uint8_t on);
void Obd2_SetBrake(uint8_t on);
void Obd2_SetLeftTurn(uint8_t on);
void Obd2_SetSeatbelt(uint8_t on);
void Obd2_SetDoorClosed(uint8_t on);
void Obd2_SetDtc(uint8_t present);
void Obd2_SetRpm(uint16_t rpm);

/* ISO-TP 统计（供串口日志 / 答辩展示） */
uint16_t Obd2_GetIsotpRxFrames(void);
uint16_t Obd2_GetIsotpMultiFrames(void);

#endif /* __APP_OBD2_H__ */
