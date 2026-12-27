/**
 * app_hmi.c — STM32 端 OLED 中文多页仪表盘（只读显示，编码器切页）
 *
 * 硬件：0.96" SSD1306 OLED(128x64, I2C) + EC11 旋转编码器（TIM3 计数 + 按键）
 * 交互：旋转编码器上一页/下一页（循环）；短按下一页；长按回首页。
 *       不再提供参数配置菜单（配置统一由板端 6ULL / 0x363 完成），只做数据展示。
 *
 * 6 个页面（顶部反白标题栏 + 右侧页码）：
 *   P1 行车仪表  大号车速 + km/h + 档位 + 转速
 *   P2 车辆状态  安全带 / 车门 / 手刹 / 刹车 / 左转灯 / 故障灯（异常反白）
 *   P3 场景进度  场景中文名 + 阶段 n/m + 当前阶段(中文) + 运行状态 + 30s 进度条/剩余秒
 *   P4 通信诊断  ISO-TP 诊断请求帧 / 多帧接收 / 0x362.D4 违规位图
 *   P5 编码器    计数 / 转速 / 角度
 *   P6 操作说明
 *
 * 字库：app_hmi_font.h（由 gen_hmi_font.py 生成）：
 *      中文 16x16 黑体、ASCII 8x16 Consolas Bold、大号数字 16x32。
 *      所有文案以 Unicode 码点数组保存，不依赖源文件编码。
 */
#include "app_hmi.h"
#include "app_hmi_font.h"
#include "app_obd2.h"
#include "obd2_protocol.h"
#include "svc_interface.h"
#include "svc_oled.h"
#include <stdio.h>
#include <string.h>

#define HMI_PAGE_COUNT  6

/* 显存画布：HMI 是 OLED 唯一使用者（App_Encoder_Task 未创建），
 * 渲染阶段直接写 framebuffer，最后统一 Svc_Oled_Refresh 上屏。 */
static svc_oled_t hmi_oled;
static uint8_t    oled_inited = 0;

/* ==================== 显存绘制原语 ==================== */
static void fb_clear(void)
{
    memset(hmi_oled.framebuffer, 0x00, sizeof(hmi_oled.framebuffer));
}

static void fb_set(int x, int y, uint8_t on)
{
    uint16_t idx;
    if ((unsigned)x >= OLED_WIDTH || (unsigned)y >= OLED_HEIGHT) return;
    idx = (uint16_t)((uint16_t)x + (uint16_t)((uint16_t)y >> 3) * OLED_WIDTH);
    if (on) hmi_oled.framebuffer[idx] |=  (uint8_t)(1U << (y & 7));
    else    hmi_oled.framebuffer[idx] &= (uint8_t)~(1U << (y & 7));
}

static void fb_fill(int x, int y, int w, int h, uint8_t on)
{
    int xx, yy;
    for (yy = 0; yy < h; yy++)
        for (xx = 0; xx < w; xx++)
            fb_set(x + xx, y + yy, on);
}

/* 1bpp 位图绘制（行优先，MSB 在左）；bg < 0 表示透明背景，否则先铺底色再画字 */
static void fb_blit(int x, int y, const uint8_t *bmp, int w, int h, uint8_t fg, int8_t bg)
{
    int row, col, bytes = w >> 3;
    for (row = 0; row < h; row++) {
        for (col = 0; col < w; col++) {
            uint8_t on = (uint8_t)((bmp[row * bytes + (col >> 3)] >> (7 - (col & 7))) & 1U);
            if (on)           fb_set(x + col, y + row, fg);
            else if (bg >= 0) fb_set(x + col, y + row, (uint8_t)(bg ? 1 : 0));
        }
    }
}

/* ==================== 字库绘制 ==================== */
static const uint8_t *cn_glyph(uint16_t cp)
{
    int lo = 0, hi = HMI_FONT_CN_COUNT - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        uint16_t v = hmi_font_cn_cp[mid];
        if (v == cp) return hmi_font_cn_bmp[mid];
        if (v < cp) lo = mid + 1; else hi = mid - 1;
    }
    return NULL;
}

static void draw_ascii(int x, int y, const char *s, uint8_t fg)
{
    while (*s) {
        uint8_t c = (uint8_t)*s++;
        if (c < HMI_FONT_ASCII_FIRST || c > HMI_FONT_ASCII_LAST) c = ' ';
        fb_blit(x, y, hmi_font_ascii[c - HMI_FONT_ASCII_FIRST], 8, 16, fg, -1);
        x += 8;
    }
}

/* 中英混排：ASCII 8x16（8px 宽），中文 16x16（16px 宽） */
static void draw_str(int x, int y, const uint16_t *s, uint8_t fg)
{
    while (*s) {
        uint16_t cp = *s++;
        if (cp < 0x80U) {
            uint8_t c = (uint8_t)cp;
            if (c < HMI_FONT_ASCII_FIRST || c > HMI_FONT_ASCII_LAST) c = ' ';
            fb_blit(x, y, hmi_font_ascii[c - HMI_FONT_ASCII_FIRST], 8, 16, fg, -1);
            x += 8;
        } else {
            const uint8_t *g = cn_glyph(cp);
            if (g) fb_blit(x, y, g, 16, 16, fg, -1);
            x += 16;
        }
    }
}

static int str_width(const uint16_t *s)
{
    int w = 0;
    while (*s) { w += (*s < 0x80U) ? 8 : 16; s++; }
    return w;
}

static void draw_str_right(int xr, int y, const uint16_t *s, uint8_t fg)
{
    draw_str(xr - str_width(s), y, s, fg);
}

/* 反白小色块 + 黑字（用于状态异常/强调） */
static void draw_str_inv(int x, int y, const uint16_t *s)
{
    fb_fill(x, y, 16, 16, 1);
    draw_str(x, y, s, 0);
}

/* ==================== 通用控件 ==================== */
static void draw_header(int page)
{
    static const uint16_t *const titles[HMI_PAGE_COUNT] = {
        HMI_S_T_DRIVE, HMI_S_T_STATUS, HMI_S_T_SCENE,
        HMI_S_T_COMM,  HMI_S_T_ENCODER, HMI_S_T_HELP
    };
    char pg[8];
    fb_fill(0, 0, OLED_WIDTH, 16, 1);
    draw_str(2, 0, titles[page], 0);
    snprintf(pg, sizeof(pg), "%d/%d", page + 1, HMI_PAGE_COUNT);
    draw_ascii(OLED_WIDTH - 2 - (int)strlen(pg) * 8, 0, pg, 0);
}

static const char *gear_name(uint8_t g)
{
    switch (g) {
    case OBD2_GEAR_P:  return "P";
    case OBD2_GEAR_R:  return "R";
    case OBD2_GEAR_N:  return "N";
    case OBD2_GEAR_D1: return "D1";
    case OBD2_GEAR_D:  return "D";
    default:           return "P";
    }
}

/* 0x362.D0 场景号 1..7 → 中文短名 */
static const uint16_t *scene_label(uint8_t scene_id)
{
    switch (scene_id) {
    case 1:  return HMI_S_SCN_1;
    case 2:  return HMI_S_SCN_2;
    case 3:  return HMI_S_SCN_3;
    case 4:  return HMI_S_SCN_4;
    case 5:  return HMI_S_SCN_5;
    case 6:  return HMI_S_SCN_6;
    case 7:  return HMI_S_SCN_7;
    default: return HMI_S_SCN_1;
    }
}

/* 阶段英文名（如 "A1_CREEP" / "B2_BAD_STOP"）→ 中文名 */
static const uint16_t *phase_label(const char *name)
{
    if (name == NULL) return HMI_S_PH_UPHILL;
    if (strstr(name, "STALL_HOLD")) return HMI_S_PH_STALLHOLD;
    if (strstr(name, "STALL"))      return HMI_S_PH_STALL;
    if (strstr(name, "BAD_STOP"))   return HMI_S_PH_BADSTOP;
    if (strstr(name, "BAD_START"))  return HMI_S_PH_BADSTART;
    if (strstr(name, "RESTART"))    return HMI_S_PH_RESTART;
    if (strstr(name, "UPHILL"))     return HMI_S_PH_UPHILL;
    if (strstr(name, "CREEP"))      return HMI_S_PH_CREEP;
    if (strstr(name, "STOP"))       return HMI_S_PH_STOP;
    if (strstr(name, "READY"))      return HMI_S_PH_READY;
    if (strstr(name, "START"))      return HMI_S_PH_START;
    return HMI_S_PH_UPHILL;
}

/* ==================== 六个页面 ==================== */

/* P1 行车仪表：大号车速(16x32) + km/h + 档位 + 转速 */
static void page_drive(const obd2_vehicle_t *v)
{
    char buf[16];
    unsigned spd = v->speed;
    unsigned rpm = v->rpm;
    int i;

    if (spd > 999U) spd = 999U;
    snprintf(buf, sizeof(buf), "%3u", spd);
    for (i = 0; i < 3; i++) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            fb_blit(i * 16, 16, hmi_font_big_digit[buf[i] - '0'], 16, 32, 1, -1);
        }
    }

    draw_ascii(52, 16, "km/h", 1);
    draw_str(52, 32, HMI_S_L_GEAR, 1);
    draw_ascii(88, 32, gear_name(v->gear), 1);

    if (rpm > 9999U) rpm = 9999U;
    draw_str(0, 48, HMI_S_L_RPM, 1);
    snprintf(buf, sizeof(buf), "%4u", rpm);
    draw_ascii(52, 48, buf, 1);
    draw_ascii(88, 48, "rpm", 1);
}

/* P2 车辆状态：两列三行，异常状态反白 */
static void page_status(const obd2_vehicle_t *v)
{
    int y;

    /* 两列之间的点状分隔线 */
    for (y = 16; y < 64; y += 2) fb_set(63, y, 1);

    /* 第 1 行：安全带 | 车门 */
    draw_str(0, 16, HMI_S_L_SEATBELT, 1);
    if (v->seatbelt) draw_str(48, 16, HMI_S_S_BUCKLED, 1);
    else             draw_str_inv(48, 16, HMI_S_S_UNBUCKLED);

    draw_str(64, 16, HMI_S_L_DOOR, 1);
    if (v->door_closed) draw_str(112, 16, HMI_S_S_CLOSED, 1);
    else                draw_str_inv(112, 16, HMI_S_S_OPEN);

    /* 第 2 行：手刹 | 刹车 */
    draw_str(0, 32, HMI_S_L_HANDBRAKE, 1);
    draw_str(48, 32, v->handbrake ? HMI_S_S_HB_ON : HMI_S_S_HB_OFF, 1);

    draw_str(64, 32, HMI_S_L_BRAKE, 1);
    draw_str(112, 32, v->brake ? HMI_S_S_BRK_ON : HMI_S_S_BRK_OFF, 1);

    /* 第 3 行：左转灯 | 故障灯 */
    draw_str(0, 48, HMI_S_L_TURN, 1);
    draw_str(48, 48, v->left_turn ? HMI_S_S_OPEN : HMI_S_S_CLOSED, 1);

    draw_str(64, 48, HMI_S_L_DTC, 1);
    if (v->dtc_present) draw_str_inv(112, 48, HMI_S_S_YES);
    else                draw_str(112, 48, HMI_S_S_NONE, 1);
}

/* P3 场景进度：场景中文名 + 阶段 n/m + 阶段中文名 + 状态 + 进度条 + 剩余秒 */
static void page_scene(void)
{
    char buf[16];
    uint8_t ph  = Obd2_GetPhase();
    uint8_t cnt = Obd2_GetPhaseCount();
    uint32_t total, elapsed, remain_s;
    const uint16_t *status;

    if (cnt == 0U) cnt = 1U;
    if (ph >= cnt) ph = (uint8_t)(cnt - 1U);

    draw_str(0, 16, scene_label(Obd2_GetScenario()), 1);
    draw_str(70, 16, HMI_S_L_PHASE, 1);
    snprintf(buf, sizeof(buf), "%u/%u", (unsigned)(ph + 1U), (unsigned)cnt);
    draw_ascii(102, 16, buf, 1);

    draw_str(0, 32, phase_label(Obd2_GetPhaseName()), 1);
    if (Obd2_IsPaused())               status = HMI_S_ST_PAUSE;
    else if (Obd2_IsScenarioDone())    status = HMI_S_ST_DONE;
    else                               status = HMI_S_ST_RUN;
    draw_str_right(126, 32, status, 1);

    /* 30s 进度条：外框 88x10，内条 86x8 */
    total   = Obd2_GetSceneTotalMs();
    elapsed = Obd2_GetSceneElapsedMs();
    fb_fill(0, 51, 88, 10, 1);
    fb_fill(1, 52, 86, 8, 0);
    if (total > 0U) {
        uint32_t fill = (uint32_t)((86UL * (elapsed > total ? total : elapsed)) / total);
        if (fill > 0U) fb_fill(1, 52, (int)fill, 8, 1);
    }
    remain_s = (total > elapsed) ? ((total - elapsed + 999UL) / 1000UL) : 0UL;
    snprintf(buf, sizeof(buf), "%2lu", (unsigned long)remain_s);
    draw_ascii(92, 48, buf, 1);
    draw_str(108, 48, HMI_S_L_SEC, 1);
}

/* P4 通信诊断：ISO-TP 接收统计 + 当前场景违规位图 */
static void page_comm(void)
{
    char buf[16];

    draw_str(0, 16, HMI_S_L_RX, 1);
    snprintf(buf, sizeof(buf), "%5lu", (unsigned long)Obd2_GetIsotpRxFrames());
    draw_ascii(126 - 5 * 8, 16, buf, 1);

    draw_str(0, 32, HMI_S_L_MULTI, 1);
    snprintf(buf, sizeof(buf), "%5lu", (unsigned long)Obd2_GetIsotpMultiFrames());
    draw_ascii(126 - 5 * 8, 32, buf, 1);

    draw_str(0, 48, HMI_S_L_VMASK, 1);
    snprintf(buf, sizeof(buf), "0x%02X", (unsigned)Obd2_GetViolationMask());
    draw_ascii(126 - 4 * 8, 48, buf, 1);
}

/* P5 编码器：计数 / 转速 / 角度 */
static void page_encoder(const Encoder_Data_t *e)
{
    char buf[24];
    int w;

    draw_str(0, 16, HMI_S_L_COUNT, 1);
    snprintf(buf, sizeof(buf), "%6d", (int)e->count);
    draw_ascii(126 - 6 * 8, 16, buf, 1);

    draw_str(0, 32, HMI_S_L_RPM, 1);
    snprintf(buf, sizeof(buf), "%.1f rpm", (double)e->speed_rpm);
    w = (int)strlen(buf);
    if (w > 9) w = 9;
    draw_ascii(126 - w * 8, 32, buf, 1);

    draw_str(0, 48, HMI_S_L_ANGLE, 1);
    snprintf(buf, sizeof(buf), "%.1f", (double)e->angle);
    w = (int)strlen(buf);
    if (w > 7) w = 7;
    draw_ascii(110 - w * 8, 48, buf, 1);
    draw_str(112, 48, HMI_S_L_DEG, 1);
}

/* P6 操作说明 */
static void page_help(void)
{
    draw_str(0, 16, HMI_S_OP_ROT_L, 1);
    draw_str(40, 16, HMI_S_OP_ROT_R, 1);
    draw_str(0, 32, HMI_S_OP_SHORT_L, 1);
    draw_str(40, 32, HMI_S_OP_SHORT_R, 1);
    draw_str(0, 48, HMI_S_OP_LONG_L, 1);
    draw_str(40, 48, HMI_S_OP_LONG_R, 1);
}

/* ==================== 渲染入口 ==================== */
static void Hmi_Render(int page, const Encoder_Data_t *enc)
{
    obd2_vehicle_t v;

    Obd2_GetVehicleState(&v);
    fb_clear();

    switch (page) {
    case 0: page_drive(&v);      break;
    case 1: page_status(&v);     break;
    case 2: page_scene();        break;
    case 3: page_comm();         break;
    case 4: page_encoder(enc);   break;
    default: page_help();        break;
    }
    draw_header(page);

    Svc_Oled_Refresh(&hmi_oled);
}

/* ==================== HMI 任务 ==================== */
void App_Hmi_Task(void *argument)
{
    Encoder_Data_t enc;
    int16_t last_cnt;
    int page = 0;
    key_event_t key;

    (void)argument;
    if (!oled_inited) {
        Svc_Oled_Init(&hmi_oled);
        oled_inited = 1;
    }

    enc      = svc_interface.encoder.GetData();
    last_cnt = enc.count;

    Svc_Uart_Printf(&svc_interface.uart,
        "[HMI] multi-page dashboard started, encoder switches %d pages\r\n", HMI_PAGE_COUNT);

    while (1) {
        int16_t delta;

        enc = svc_interface.encoder.GetData();
        delta    = (int16_t)(enc.count - last_cnt);
        last_cnt = enc.count;
        key = svc_interface.key.Scan();

        if (delta != 0 || key == KEY_EVENT_SW_SHORT || key == KEY_EVENT_SW_LONG) {
            int old = page;
            if (delta > 0) page++;
            else if (delta < 0) page--;
            if (key == KEY_EVENT_SW_SHORT) page++;
            else if (key == KEY_EVENT_SW_LONG) page = 0;

            page %= HMI_PAGE_COUNT;
            if (page < 0) page += HMI_PAGE_COUNT;
            if (page != old) {
                Svc_Uart_Printf(&svc_interface.uart, "[HMI] page -> %d/%d\r\n",
                                page + 1, HMI_PAGE_COUNT);
            }
        }

        Hmi_Render(page, &enc);
        osDelay(100);
    }
}
