/*
 * obd2_drv.c — OBD-II 诊断驱动（SocketCAN / ISO 15765-4 / ISO-TP / SAE J1979）
 *
 * 本次补齐（对应 obd2.txt 里 AI 只提建议、未落地的部分）：
 *   1) ISO 15765-2 四种 N_PCI：SF/FF/CF/FC，多帧重组 + 主动发流控帧；
 *   2) 协议自动探测 detect_protocol()：01 0C + 500ms 窗口，判定 11bit/29bit；
 *   3) 严格的请求-响应事务匹配（service + PID + 超时重试），避免响应错位；
 *   4) CAN_RAW 过滤器收敛 + 0x362 场景帧解析 + PID 表配置化；
 *   5) Mode 09 VIN 长响应，用来现场证明多帧/流控确实跑通。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <pthread.h>
#include <errno.h>
#include <stdbool.h>

#include "obd2_drv.h"
#include "can_if.h"

/* ========== CAN 总线配置 ========== */
#define CAN_IFNAME           "can0"
#define REQUEST_INTERVAL_MS  50
#define RESPONSE_TIMEOUT_MS  200
#define DETECT_WINDOW_MS     500
#define ISOTP_RX_TIMEOUT_MS  1000
#define MAX_RETRIES          2
#define VIN_PERIOD_CYCLES    100      /* 每 100 次轮询(约 5s) 主动验一次多帧 */

/* ========== PID 表（配置化，含名称/单位，供日志与 GetProtocol 输出） ========== */
static const obd2_pid_def_t pid_table[] = {
    { OBD2_PID_ENGINE_RPM,    "EngineRPM",   "rpm"  },
    { OBD2_PID_VEHICLE_SPEED, "VehicleSpeed","km/h" },
    { OBD2_PID_COOLANT_TEMP,  "CoolantTemp", "degC" },
    { OBD2_PID_THROTTLE_POS,  "ThrottlePos", "%"    },
    { OBD2_PID_ENGINE_LOAD,   "EngineLoad",  "%"    },
};
#define PID_COUNT ((int)(sizeof(pid_table)/sizeof(pid_table[0])))

static uint64_t now_ms(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000ULL + (uint64_t)tv.tv_usec / 1000ULL;
}

/* ========== SocketCAN 初始化 ========== */
static int socketcan_init(obd2_drv_t *drv)
{
    struct ifreq ifr;
    struct sockaddr_can addr;
    struct timeval tv;

    drv->sockfd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (drv->sockfd < 0) { perror("[obd2] socket"); return -1; }

    tv.tv_sec = 0;
    tv.tv_usec = RESPONSE_TIMEOUT_MS * 1000;
    setsockopt(drv->sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, CAN_IFNAME, IFNAMSIZ);
    if (ioctl(drv->sockfd, SIOCGIFINDEX, &ifr) < 0) {
        perror("[obd2] ioctl"); close(drv->sockfd); return -1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.can_family  = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;
    if (bind(drv->sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("[obd2] bind"); close(drv->sockfd); return -1;
    }

    /* 只收 OBD 响应/物理寻址段 (0x7E0~0x7EF) 与自定义车身帧 0x360/0x361/0x362 */
    struct can_filter filters[4] = {
        { .can_id = OBD2_ID_RESP_MIN,       .can_mask = 0x7F0 },
        { .can_id = OBD2_ID_BODY_BASIC,  .can_mask = CAN_SFF_MASK },
        { .can_id = OBD2_ID_BODY_STATUS, .can_mask = CAN_SFF_MASK },
        { .can_id = OBD2_ID_SCENARIO,    .can_mask = CAN_SFF_MASK },
    };
    if (setsockopt(drv->sockfd, SOL_CAN_RAW, CAN_RAW_FILTER,
                   filters, sizeof(filters)) < 0) {
        perror("[obd2] setsockopt filter"); close(drv->sockfd); return -1;
    }
    return 0;
}

/* ========== 请求发送（带事务登记） ========== */
static int send_service_request(obd2_drv_t *drv, uint8_t service, uint8_t pid)
{
    struct can_frame frame;
    memset(&frame, 0, sizeof(frame));

    frame.can_id  = OBD2_ID_FUNC_REQUEST;
    frame.can_dlc = 8;
    frame.data[0] = (uint8_t)((ISOTP_PCI_SF << 4) | 2U); /* SF, 2 字节数据 */
    frame.data[1] = service;
    frame.data[2] = pid;
    /* data[3..7] = 0x00 填充，符合 ISO 15765-4 诊断帧 DLC=8 */

    pthread_mutex_lock(&drv->pending_mutex);
    drv->pending.active  = true;
    drv->pending.service = service;
    drv->pending.pid     = (service == OBD2_SVC_SHOW_DTC) ? 0 : pid;
    drv->pending.sent_ms = now_ms();
    pthread_mutex_unlock(&drv->pending_mutex);

    if (write(drv->sockfd, &frame, sizeof(frame)) != sizeof(frame)) {
        drv->err_count++;
        return -1;
    }
    drv->tx_count++;
    return 0;
}

/* 主动发流控帧：收到 FF 后回 CTS(BS=0, STmin=5ms)，ID 用物理寻址 0x7E0 */
static void send_flow_control(obd2_drv_t *drv)
{
    struct can_frame f;
    memset(&f, 0, sizeof(f));
    f.can_id  = OBD2_ID_PHYS_REQ_MIN;
    f.can_dlc = 8;
    f.data[0] = (uint8_t)((ISOTP_PCI_FC << 4) | ISOTP_FC_CTS);
    f.data[1] = ISOTP_FC_BS;
    f.data[2] = ISOTP_FC_STMIN_MS;
    if (write(drv->sockfd, &f, sizeof(f)) == sizeof(f)) {
        pthread_mutex_lock(&drv->data_mutex);
        drv->obd2.isotp_fc++;
        pthread_mutex_unlock(&drv->data_mutex);
    }
}

/* ========== SAE J1979 消息解析（重组后的完整消息） ========== */
static int transaction_match(obd2_drv_t *drv, uint8_t resp_service, uint8_t pid)
{
    int ok = 0;
    pthread_mutex_lock(&drv->pending_mutex);
    if (drv->pending.active &&
        resp_service == (uint8_t)(drv->pending.service + 0x40U) &&
        (drv->pending.service == OBD2_SVC_SHOW_DTC || pid == drv->pending.pid)) {
        drv->pending.active  = false;
        drv->pending.retries = 0;
        ok = 1;
    }
    pthread_mutex_unlock(&drv->pending_mutex);
    if (!ok) drv->err_count++;   /* 错位/无关响应 */
    return ok;
}

static void parse_pid(obd2_drv_t *drv, const uint8_t *m, uint16_t len)
{
    uint8_t pid, A = 0, B = 0;
    Obd2_Data_t *o = &drv->obd2;

    if (len < 3) return;
    pid = m[1];
    A   = m[2];
    B   = (len > 3) ? m[3] : 0;

    switch (pid) {
    case OBD2_PID_ENGINE_RPM:    o->rpm          = ((A * 256) + B) / 4.0f;  break;
    case OBD2_PID_VEHICLE_SPEED: o->speed_kmh    = (float)A;                 break;
    case OBD2_PID_COOLANT_TEMP:  o->coolant_temp = (float)A - 40.0f;         break;
    case OBD2_PID_THROTTLE_POS:  o->throttle_pct = A * 100.0f / 255.0f;      break;
    case OBD2_PID_ENGINE_LOAD:   o->engine_load  = A * 100.0f / 255.0f;      break;
    default: break;
    }
}

/* 解析一条完整 ISO-TP 消息（SF 直接、FF/CF 重组后） */
static void parse_message(obd2_drv_t *drv, const uint8_t *m, uint16_t len)
{
    uint8_t svc, pid = 0;

    if (len < 2) return;
    svc = m[0];

    /* 否定响应不计入事务错位 */
    if (svc == OBD2_NRC_SERVICE) { drv->err_count++; return; }
    if (svc == OBD2_RESP_SHOW_DATA || svc == OBD2_RESP_VEHICLE_INFO) pid = m[1];

    if (!transaction_match(drv, svc, pid)) return;

    pthread_mutex_lock(&drv->data_mutex);
    switch (svc) {
    case OBD2_RESP_SHOW_DATA:
        parse_pid(drv, m, len);
        break;
    case OBD2_RESP_SHOW_DTC:
        /* 0x43 + DTC 列表，暂只记录到日志由服务层读取 connected 状态 */
        break;
    case OBD2_RESP_VEHICLE_INFO:
        if (pid == OBD2_PID_VIN && len >= 20) {
            memcpy(drv->obd2.vin, &m[3], 17);
            drv->obd2.vin[17] = '\0';
            drv->obd2.vin_valid = 1;
        }
        break;
    default:
        break;
    }
    drv->obd2.connected = 1;
    pthread_mutex_unlock(&drv->data_mutex);

    if (drv->state == OBD2_STATE_CONNECTING) drv->state = OBD2_STATE_RUNNING;
}

/* ========== ISO-TP 接收状态机 ========== */
static void isotp_rx_reset(obd2_drv_t *drv)
{
    memset(&drv->isotp_rx, 0, sizeof(drv->isotp_rx));
}

static void isotp_rx_frame(obd2_drv_t *drv, const struct can_frame *fr)
{
    uint8_t pci = ISOTP_PCI_TYPE(fr->data[0]);
    uint8_t d0  = fr->data[0];
    uint16_t n;

    pthread_mutex_lock(&drv->data_mutex);
    switch (pci) {
    case ISOTP_PCI_SF:  drv->obd2.isotp_sf++; break;
    case ISOTP_PCI_FF:  drv->obd2.isotp_ff++; break;
    case ISOTP_PCI_CF:  drv->obd2.isotp_cf++; break;
    case ISOTP_PCI_FC:  drv->obd2.isotp_fc++; break;
    default: break;
    }
    pthread_mutex_unlock(&drv->data_mutex);

    switch (pci) {
    case ISOTP_PCI_SF:
        n = ISOTP_SF_DL(d0);
        if (n == 0 || n > ISOTP_SF_DL_MAX) return;
        isotp_rx_reset(drv);
        parse_message(drv, &fr->data[1], n);
        break;

    case ISOTP_PCI_FF:
        n = ISOTP_FF_DL(d0, fr->data[1]);
        if (n < 8 || n > ISOTP_MSG_MAX) return;
        isotp_rx_reset(drv);
        drv->isotp_rx.active   = true;
        drv->isotp_rx.expected = n;
        drv->isotp_rx.received = ISOTP_FF_DL_MAX;
        drv->isotp_rx.sn       = 1;
        drv->isotp_rx.last_ms  = now_ms();
        memcpy(drv->isotp_rx.buf, &fr->data[2], ISOTP_FF_DL_MAX);
        send_flow_control(drv);       /* 回 FC: CTS, BS=0, STmin=5ms */
        break;

    case ISOTP_PCI_CF: {
        isotp_rx_t *r = &drv->isotp_rx;
        if (!r->active) return;
        if ((d0 & ISOTP_CF_SN_MASK) != r->sn) { isotp_rx_reset(drv); return; }
        n = (uint16_t)(r->expected - r->received);
        if (n > ISOTP_CF_DL_MAX) n = ISOTP_CF_DL_MAX;
        memcpy(&r->buf[r->received], &fr->data[1], n);
        r->received = (uint16_t)(r->received + n);
        r->sn       = (uint8_t)((r->sn + 1U) & ISOTP_CF_SN_MASK);
        r->last_ms  = now_ms();
        if (r->received >= r->expected) {
            uint8_t msg[ISOTP_MSG_MAX];
            uint16_t l = r->expected;
            memcpy(msg, r->buf, l);
            isotp_rx_reset(drv);
            pthread_mutex_lock(&drv->data_mutex);
            drv->obd2.isotp_multiframe_ok++;
            pthread_mutex_unlock(&drv->data_mutex);
            parse_message(drv, msg, l);
        }
        break;
    }

    case ISOTP_PCI_FC:
        /* 板端目前不发多帧请求，收到 FC 仅记录 */
        break;

    default:
        break;
    }
}

/* ========== 自定义车身帧解析 ========== */
static int parse_custom_frame(const struct can_frame *frame, Obd2_Data_t *o)
{
    if (frame->can_dlc < 3) return -1;

    if (frame->can_id == OBD2_ID_BODY_BASIC) {
        o->gear      = frame->data[0];
        o->brake     = frame->data[1] ? 1 : 0;
        o->handbrake = frame->data[2] ? 1 : 0;
        return 0;
    }
    if (frame->can_id == OBD2_ID_BODY_STATUS) {
        o->seatbelt    = frame->data[0] ? 1 : 0;
        o->door_closed = frame->data[1] ? 1 : 0;  /* 1=关好，与 STM32 统一 */
        o->turn_left   = frame->data[2] ? 1 : 0;
        return 0;
    }
    if (frame->can_id == OBD2_ID_SCENARIO && frame->can_dlc >= 5) {
        o->scenario       = frame->data[0];
        o->phase          = frame->data[1];
        o->scenario_done  = frame->data[2] ? 1 : 0;
        o->phase_count    = frame->data[3];
        o->violation_mask = frame->data[4];
        return 0;
    }
    return -1;
}

/* ========== 协议自动探测（ISO 15765-4） ========== */
static int detect_protocol(obd2_drv_t *drv)
{
    struct can_frame fr, req;
    uint64_t start, t;
    int proto = OBD2_PROTO_UNKNOWN;
    int rc;

    memset(&req, 0, sizeof(req));
    req.can_id  = OBD2_ID_FUNC_REQUEST;
    req.can_dlc = 8;
    req.data[0] = (uint8_t)((ISOTP_PCI_SF << 4) | 2U);
    req.data[1] = OBD2_SVC_SHOW_DATA;
    req.data[2] = OBD2_PID_ENGINE_RPM;

    rc = write(drv->sockfd, &req, sizeof(req));
    if (rc != sizeof(req)) {
        printf("[obd2] detect: request send failed\n");
        return OBD2_PROTO_UNKNOWN;
    }

    start = now_ms();
    while ((t = now_ms()) - start < DETECT_WINDOW_MS) {
        ssize_t n = read(drv->sockfd, &fr, sizeof(fr));
        if (n != (ssize_t)sizeof(fr)) continue;

        if (fr.can_id & CAN_EFF_FLAG) {
            if ((fr.can_id & 0x1FFFFF00U) == OBD2_ID_EXT_RESP_BASE)
                proto = OBD2_PROTO_ISO15765_29B_500K;
        } else if (fr.can_id >= OBD2_ID_RESP_MIN && fr.can_id <= OBD2_ID_RESP_MAX) {
            if (fr.data[1] == OBD2_RESP_SHOW_DATA && fr.data[2] == OBD2_PID_ENGINE_RPM)
                proto = OBD2_PROTO_ISO15765_11B_500K;  /* 本工程 500k */
            else
                proto = OBD2_PROTO_ISO15765_11B_500K;
        }
        if (proto != OBD2_PROTO_UNKNOWN) break;
    }

    pthread_mutex_lock(&drv->data_mutex);
    drv->obd2.protocol = proto;
    pthread_mutex_unlock(&drv->data_mutex);

    printf("[obd2] detect_protocol: %s (window %ums)\n",
           proto == OBD2_PROTO_ISO15765_11B_500K ? "ISO15765-4 11bit/500k" :
           proto == OBD2_PROTO_ISO15765_29B_500K ? "ISO15765-4 29bit/500k" :
           "UNKNOWN (no ECU response)", DETECT_WINDOW_MS);
    return proto;
}

/* ========== TX / RX 线程 ========== */
static void *tx_thread(void *arg)
{
    obd2_drv_t *drv = (obd2_drv_t *)arg;
    int idx = 0, cycles = 0;

    while (drv->running) {
        bool timed_out = false;
        bool retry_sent = false;
        uint8_t svc, pid;
        uint8_t retries;

        /* 1. 检查上一事务是否超时 → 重发同一请求（本轮不推进 PID） */
        pthread_mutex_lock(&drv->pending_mutex);
        if (drv->pending.active &&
            (now_ms() - drv->pending.sent_ms) > RESPONSE_TIMEOUT_MS) {
            retries = drv->pending.retries;
            svc = drv->pending.service;
            pid = drv->pending.pid;
            if (retries < MAX_RETRIES) {
                struct can_frame f;
                memset(&f, 0, sizeof(f));
                drv->pending.retries = (uint8_t)(retries + 1U);
                drv->pending.sent_ms = now_ms();
                f.can_id = OBD2_ID_FUNC_REQUEST; f.can_dlc = 8;
                f.data[0] = (uint8_t)((ISOTP_PCI_SF << 4) | 2U);
                f.data[1] = svc; f.data[2] = pid;
                if (write(drv->sockfd, &f, sizeof(f)) == sizeof(f)) {
                    drv->tx_count++;
                    retry_sent = true;
                }
            } else {
                drv->pending.active = false;
                timed_out = true;
            }
        }
        pthread_mutex_unlock(&drv->pending_mutex);

        if (timed_out) {
            drv->err_count++;
            pthread_mutex_lock(&drv->data_mutex);
            drv->obd2.tx_timeout++;
            pthread_mutex_unlock(&drv->data_mutex);
        }

        /* 2. 正常轮次：周期性验证 ISO-TP 多帧（Mode 09 VIN → FF+2CF），其余轮询 PID */
        if (!retry_sent) {
            if (cycles > 0 && (cycles % VIN_PERIOD_CYCLES) == 0) {
                send_service_request(drv, OBD2_SVC_VEHICLE_INFO, OBD2_PID_VIN);
            } else {
                send_service_request(drv, OBD2_SVC_SHOW_DATA, pid_table[idx].pid);
                idx = (idx + 1) % PID_COUNT;
            }
            cycles++;
        }
        usleep(REQUEST_INTERVAL_MS * 1000);
    }
    return NULL;
}

static void *rx_thread(void *arg)
{
    obd2_drv_t *drv = (obd2_drv_t *)arg;
    struct can_frame frame;
    int timeout_count = 0;

    while (drv->running) {
        ssize_t nbytes = read(drv->sockfd, &frame, sizeof(frame));
        if (nbytes < 0) {
            if (errno == EINTR) continue;
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                if (++timeout_count > 3) {
                    pthread_mutex_lock(&drv->data_mutex);
                    drv->obd2.connected = 0;
                    pthread_mutex_unlock(&drv->data_mutex);
                    drv->state = OBD2_STATE_CONNECTING;
                    timeout_count = 0;
                }
                continue;
            }
            break;
        }
        if (nbytes != (ssize_t)sizeof(frame)) continue;
        timeout_count = 0;

        /* ISO-TP 重组超时保护 */
        if (drv->isotp_rx.active &&
            (now_ms() - drv->isotp_rx.last_ms) > ISOTP_RX_TIMEOUT_MS) {
            isotp_rx_reset(drv);
        }

        if (frame.can_id >= OBD2_ID_RESP_MIN && frame.can_id <= OBD2_ID_RESP_MAX) {
            drv->rx_count++;
            isotp_rx_frame(drv, &frame);
        } else if (frame.can_id == OBD2_ID_BODY_BASIC ||
                   frame.can_id == OBD2_ID_BODY_STATUS ||
                   frame.can_id == OBD2_ID_SCENARIO) {
            pthread_mutex_lock(&drv->data_mutex);
            parse_custom_frame(&frame, &drv->obd2);
            pthread_mutex_unlock(&drv->data_mutex);
        }
    }
    return NULL;
}

/* ========== 公共 API ========== */
int obd2_drv_init(obd2_drv_t *drv)
{
    if (!drv) return -1;

    memset(drv, 0, sizeof(*drv));
    drv->sockfd = -1;
    pthread_mutex_init(&drv->data_mutex, NULL);
    pthread_mutex_init(&drv->pending_mutex, NULL);

    /* 接口若处于 DOWN（上电默认）自动配置 500k 并拉起，不依赖外部脚本 */
    can_if_ensure_up(CAN_IFNAME, 500000);

    if (socketcan_init(drv) != 0) {
        drv->state = OBD2_STATE_ERROR;
        return -1;
    }

    /* 协议探测：先锁定 ID 类型，再启动双线程 */
    detect_protocol(drv);

    drv->running = true;
    drv->state   = OBD2_STATE_CONNECTING;

    if (pthread_create(&drv->tx_tid, NULL, tx_thread, drv) != 0) {
        perror("[obd2] tx_thread"); close(drv->sockfd);
        drv->state = OBD2_STATE_ERROR; return -1;
    }
    if (pthread_create(&drv->rx_tid, NULL, rx_thread, drv) != 0) {
        perror("[obd2] rx_thread");
        drv->running = false;
        pthread_join(drv->tx_tid, NULL);
        close(drv->sockfd);
        drv->state = OBD2_STATE_ERROR; return -1;
    }

    printf("[obd2] driver initialized on %s, PIDs=%d, ISO-TP enabled\n",
           CAN_IFNAME, PID_COUNT);
    return 0;
}

int obd2_drv_get_data(obd2_drv_t *drv, Obd2_Data_t *data)
{
    if (!drv || !data) return -1;
    pthread_mutex_lock(&drv->data_mutex);
    *data = drv->obd2;
    pthread_mutex_unlock(&drv->data_mutex);
    return 0;
}

obd2_state_t obd2_drv_get_state(obd2_drv_t *drv)
{
    return drv ? drv->state : OBD2_STATE_ERROR;
}

int obd2_drv_get_protocol(obd2_drv_t *drv)
{
    int p;
    if (!drv) return OBD2_PROTO_UNKNOWN;
    pthread_mutex_lock(&drv->data_mutex);
    p = drv->obd2.protocol;
    pthread_mutex_unlock(&drv->data_mutex);
    return p;
}

const obd2_pid_def_t *obd2_drv_get_pid_table(int *count)
{
    if (count) *count = PID_COUNT;
    return pid_table;
}

int obd2_drv_request_vin(obd2_drv_t *drv)
{
    if (!drv || drv->sockfd < 0) return -1;
    return send_service_request(drv, OBD2_SVC_VEHICLE_INFO, OBD2_PID_VIN);
}

void obd2_drv_deinit(obd2_drv_t *drv)
{
    if (!drv) return;
    drv->running = false;
    pthread_join(drv->tx_tid, NULL);
    pthread_join(drv->rx_tid, NULL);
    if (drv->sockfd >= 0) { close(drv->sockfd); drv->sockfd = -1; }
    pthread_mutex_destroy(&drv->data_mutex);
    pthread_mutex_destroy(&drv->pending_mutex);
    drv->state = OBD2_STATE_IDLE;
    printf("[obd2] driver deinitialized\n");
}
