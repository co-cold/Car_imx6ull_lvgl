#ifndef _OBD2_DRV_H_
#define _OBD2_DRV_H_

/*
 * obd2_drv.h — OBD-II 诊断驱动接口（SocketCAN）
 *
 * 通过 CAN 总线（can0）按标准 SAE J1979 协议轮询 OBD-II ECU，
 * 解析并维护一组核心 PID 诊断数据（转速/车速/冷却液温度等）。
 * 驱动以双线程方式运行（TX 轮询 PID + RX 接收解析），对外提供
 * 线程安全的只读数据访问接口。
 *
 * 数据链路：
 *   can0 (SocketCAN RAW) → RX 线程解析 → Obd2_Data_t（加锁保护）
 */

#include <stdint.h>
#include <pthread.h>
#include <stdbool.h>

/* OBD-II 完整诊断数据（SAE J1979 标准 PID + 自定义车身帧扩展） */
typedef struct {
    float   rpm;              /* 发动机转速 (RPM)        PID 0x0C */
    float   speed_kmh;        /* 车速 (km/h)             PID 0x0D */
    float   coolant_temp;     /* 冷却液温度 (°C)         PID 0x05 */
    float   throttle_pct;     /* 节气门位置 (%)          PID 0x11 */
    float   engine_load;      /* 发动机负荷 (%)          PID 0x04 */
    int     gear;             /* 挡位 (0=P 1=R 2=N 3=1挡 4=D) 由 0x360 提供 */
    int     handbrake;        /* 驻车制动 (0=未拉, 1=拉起) 由 0x360.D2 提供 */
    int     brake;            /* 刹车踏板 (0=未踩, 1=踩下) 由 0x360.D1 提供 */
    int     seatbelt;         /* 安全带 (0=未系, 1=系上)  由 0x361.D0 提供 */
    int     door;             /* 车门   (0=关,   1=开)   由 0x361.D1 提供 */
    int     turn_left;        /* 左转向灯 (0=关, 1=闪)   由 0x361.D2 提供 */
    int     connected;        /* ECU 是否响应（1=连接，0=断连） */
} Obd2_Data_t;

/* 驱动状态 */
typedef enum {
    OBD2_STATE_IDLE,          /* 未初始化 */
    OBD2_STATE_CONNECTING,    /* SocketCAN 初始化中/等待 ECU 首次响应 */
    OBD2_STATE_RUNNING,       /* 运行中（已收到有效响应） */
    OBD2_STATE_ERROR          /* 错误（初始化失败/总线不可用） */
} obd2_state_t;

/* OBD-II 驱动管理器 */
typedef struct {
    int sockfd;                  /* SocketCAN 套接字 */

    pthread_t rx_tid;            /* 接收线程 */
    pthread_t tx_tid;            /* 发送线程（轮询 PID） */
    volatile bool running;       /* 运行标志 */

    Obd2_Data_t    obd2;         /* 完整 OBD-II 数据 */
    pthread_mutex_t data_mutex;  /* 数据互斥锁 */

    uint32_t rx_count;           /* 接收帧计数 */
    uint32_t tx_count;           /* 发送帧计数 */
    uint32_t err_count;          /* 错误计数 */
    obd2_state_t state;          /* 当前驱动状态 */
} obd2_drv_t;

/* ========== 驱动接口 ========== */
int  obd2_drv_init(obd2_drv_t *drv);                                /* 初始化 SocketCAN 并启动收发线程 */
int  obd2_drv_get_data(obd2_drv_t *drv, Obd2_Data_t *data);          /* 获取完整 OBD-II 数据（线程安全） */
obd2_state_t obd2_drv_get_state(obd2_drv_t *drv);                   /* 查询驱动状态 */
void obd2_drv_deinit(obd2_drv_t *drv);                              /* 停止线程并释放资源 */

#endif