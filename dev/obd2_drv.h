#ifndef _OBD2_DRV_H_
#define _OBD2_DRV_H_

/*
 * obd2_drv.h — OBD-II 诊断驱动接口（SocketCAN / ISO 15765-4 / ISO-TP）
 *
 * 数据链路：
 *   can0 (SocketCAN RAW)
 *     → 协议探测 detect_protocol()（01 0C，500ms 窗口，判定 11bit/29bit）
 *     → ISO-TP 重组（SF / FF / CF / FC + 流控应答）
 *     → 请求-响应事务匹配（service + PID + 超时重试）
 *     → 自定义车身帧 0x360/0x361/0x362
 *     → Obd2_Data_t（加锁保护）→ D-Bus 广播
 *
 * 规范：ISO 15765-4（传输）、ISO 15765-2（ISO-TP）、SAE J1979（PID）
 * 共用协议定义见 dev/obd2_protocol.h（与 STM32 侧逐字节一致）
 */

#include <stdint.h>
#include <pthread.h>
#include <stdbool.h>
#include "obd2_protocol.h"

/* OBD-II 完整诊断数据（SAE J1979 标准 PID + 自定义车身帧扩展） */
typedef struct {
    float   rpm;              /* 发动机转速 (RPM)        PID 0x0C */
    float   speed_kmh;        /* 车速 (km/h)             PID 0x0D */
    float   coolant_temp;     /* 冷却液温度 (°C)         PID 0x05 */
    float   throttle_pct;     /* 节气门位置 (%)          PID 0x11 */
    float   engine_load;      /* 发动机负荷 (%)          PID 0x04 */
    int     gear;             /* 挡位 (0=P 1=R 2=N 3=1挡 4=D) 由 0x360.D0 */
    int     handbrake;        /* 驻车制动 (0=未拉, 1=拉起) 0x360.D2 */
    int     brake;            /* 刹车踏板 (0=未踩, 1=踩下) 0x360.D1 */
    int     seatbelt;         /* 安全带 (0=未系, 1=系上)  0x361.D0 */
    int     door_closed;      /* 车门   (0=开, 1=关好)   0x361.D1  <-- 与 STM32 统一 */
    int     turn_left;        /* 左转向灯 (0=关, 1=开)   0x361.D2 */
    int     connected;        /* ECU 是否响应（1=连接，0=断连） */

    /* ---- 0x362 场景帧（两套激励数据的身份与完成标志） ---- */
    int     scenario;         /* OBD2_SCENE_PASS / OBD2_SCENE_VIOLATION */
    int     phase;            /* 当前阶段号 */
    int     scenario_done;    /* 1=剧本单次跑完，主进程据此结束训练并落库 */
    int     phase_count;      /* 总阶段数 */
    int     violation_mask;   /* 违规位图，见 obd2_protocol.h */

    /* ---- ISO 15765-4 探测 + ISO-TP 统计（答辩/论文第 8 章可取） ---- */
    int     protocol;         /* OBD2_PROTO_* */
    uint32_t isotp_sf;        /* 收到单帧数 */
    uint32_t isotp_ff;        /* 收到首帧数 */
    uint32_t isotp_cf;        /* 收到连续帧数 */
    uint32_t isotp_fc;        /* 收到/发出流控帧数 */
    uint32_t isotp_multiframe_ok; /* 成功重组的长消息数 */
    uint32_t tx_timeout;      /* 请求-响应超时次数 */

    /* ---- Mode 09 多帧 VIN ---- */
    char    vin[18];
    int     vin_valid;
} Obd2_Data_t;

/* 驱动状态 */
typedef enum {
    OBD2_STATE_IDLE,
    OBD2_STATE_CONNECTING,
    OBD2_STATE_RUNNING,
    OBD2_STATE_ERROR
} obd2_state_t;

/* ISO-TP 接收重组状态（板端作为请求方接收长响应） */
typedef struct {
    bool     active;
    uint16_t expected;
    uint16_t received;
    uint8_t  sn;
    uint64_t last_ms;
    uint8_t  buf[ISOTP_MSG_MAX];
} isotp_rx_t;

/* 请求-响应事务（避免只按索引顺序导致错位） */
typedef struct {
    bool     active;
    uint8_t  service;   /* 发出的服务号 0x01/0x03/0x09 */
    uint8_t  pid;       /* 发出的 PID；Mode 03 用 0 */
    uint8_t  retries;
    uint64_t sent_ms;
} obd2_pending_t;

/* OBD-II 驱动管理器 */
typedef struct {
    int sockfd;
    pthread_t rx_tid;
    pthread_t tx_tid;
    volatile bool running;

    Obd2_Data_t    obd2;
    pthread_mutex_t data_mutex;

    /* 事务与 ISO-TP 内部状态 */
    pthread_mutex_t pending_mutex;
    obd2_pending_t  pending;
    isotp_rx_t      isotp_rx;

    uint32_t rx_count;
    uint32_t tx_count;
    uint32_t err_count;
    obd2_state_t state;
} obd2_drv_t;

/* PID 表项（配置化，见 obd2_drv.c 的 pid_table） */
typedef struct {
    uint8_t     pid;
    const char *name;
    const char *unit;
} obd2_pid_def_t;

/* ========== 驱动接口 ========== */
int  obd2_drv_init(obd2_drv_t *drv);
int  obd2_drv_get_data(obd2_drv_t *drv, Obd2_Data_t *data);
obd2_state_t obd2_drv_get_state(obd2_drv_t *drv);
void obd2_drv_deinit(obd2_drv_t *drv);

/* 新增：查询协议探测结果与 PID 表（GetProtocol / 日志用） */
int  obd2_drv_get_protocol(obd2_drv_t *drv);
const obd2_pid_def_t *obd2_drv_get_pid_table(int *count);

/* 新增：主动请求一次 Mode 09 VIN（触发 ISO-TP 多帧 + 流控演示） */
int  obd2_drv_request_vin(obd2_drv_t *drv);

#endif
