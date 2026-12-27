/*
 * custom_settings.c — 设置 App（首页齿轮图标进入，手机风格）
 *
 * 结构：设置主页（WLAN / 设备信息） → 子页「无线网络」。
 * 无线网络：扫描附近 2.4G 网络 / 点选 SSID / 软键盘输入密码 / 连接 / 断开 / 状态轮询；
 * 后端调用 wpa_cli 配置 wpa_supplicant，由 /home/debian/CarLvgl/wifi_connect.sh 完成配置 + udhcpc 取 IP。
 * 与 CarTrain 完全独立。
 */

#include "custom_settings.h"
#include "custom_font.h"
#include "events_init_common.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/utsname.h>

/* ================= 配色（与 CarTrain 深色风格一致） ================= */
#define C_BG        lv_color_hex(0x0B1220)
#define C_CARD      lv_color_hex(0x142238)
#define C_CARD2     lv_color_hex(0x1B2E4A)
#define C_BORDER    lv_color_hex(0x27405E)
#define C_PRIMARY   lv_color_hex(0x0EC8D8)
#define C_BLUE      lv_color_hex(0x2E7CF6)
#define C_TEXT      lv_color_hex(0xF1F5F9)
#define C_MUTED     lv_color_hex(0x94A3B8)
#define C_OK        lv_color_hex(0x22C55E)
#define C_WARN      lv_color_hex(0xF59E0B)
#define C_FATAL     lv_color_hex(0xEF4444)
#define C_DIM       lv_color_hex(0x64748B)
#define C_DISABLED  lv_color_hex(0x263449)

#define WIFI_IF      "wlan0"
#define WIFI_MAX_AP  16
#define WIFI_ROW_W   258
#define WIFI_ROW_H   46
#define WIFI_CONNECT_SCRIPT "/home/debian/CarLvgl/wifi_connect.sh"

/* ================= 字库 / 控件辅助 ================= */
static const lv_font_t *wifi_cn_font_n(uint32_t size)
{
    const lv_font_t *f = custom_font_get_size(size);
    return f ? f : (&lv_font_SourceHanSerifSC_Regular_16);
}
#define F_CN12  wifi_cn_font_n(12)
#define F_CN14  wifi_cn_font_n(14)
#define F_CN16  wifi_cn_font_n(16)
#define F_CN20  wifi_cn_font_n(20)

static void style_label(lv_obj_t *lbl, const lv_font_t *font, lv_color_t color,
                        lv_text_align_t align)
{
    lv_obj_set_style_text_font(lbl, font, LV_PART_MAIN);
    lv_obj_set_style_text_color(lbl, color, LV_PART_MAIN);
    lv_obj_set_style_text_align(lbl, align, LV_PART_MAIN);
    lv_obj_set_style_pad_all(lbl, 0, LV_PART_MAIN);
}

static lv_obj_t *mk_label(lv_obj_t *parent, const char *txt,
                          const lv_font_t *font, lv_color_t color,
                          int32_t x, int32_t y, int32_t w, lv_text_align_t align)
{
    lv_obj_t *lbl = lv_label_create(parent);
    lv_label_set_text(lbl, txt ? txt : "");
    lv_obj_set_pos(lbl, x, y);
    if (w > 0) lv_obj_set_width(lbl, w);
    style_label(lbl, font, color, align);
    return lbl;
}

static lv_obj_t *mk_card(lv_obj_t *parent, int32_t x, int32_t y, int32_t w, int32_t h)
{
    lv_obj_t *c = lv_obj_create(parent);
    lv_obj_set_pos(c, x, y);
    lv_obj_set_size(c, w, h);
    lv_obj_set_style_bg_color(c, C_CARD, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(c, 255, LV_PART_MAIN);
    lv_obj_set_style_border_color(c, C_BORDER, LV_PART_MAIN);
    lv_obj_set_style_border_width(c, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(c, 12, LV_PART_MAIN);
    lv_obj_set_style_pad_all(c, 8, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(c, 0, LV_PART_MAIN);
    lv_obj_clear_flag(c, LV_OBJ_FLAG_SCROLLABLE);
    return c;
}

static lv_obj_t *mk_btn(lv_obj_t *parent, const char *txt,
                        int32_t x, int32_t y, int32_t w, int32_t h,
                        lv_color_t bg, const lv_font_t *font)
{
    lv_obj_t *btn = lv_btn_create(parent);
    lv_obj_set_pos(btn, x, y);
    lv_obj_set_size(btn, w, h);
    lv_obj_set_style_bg_color(btn, bg, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(btn, 255, LV_PART_MAIN);
    lv_obj_set_style_border_width(btn, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(btn, 9, LV_PART_MAIN);
    lv_obj_set_style_pad_all(btn, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(btn, 0, LV_PART_MAIN);

    lv_obj_t *lbl = lv_label_create(btn);
    lv_label_set_text(lbl, txt);
    lv_obj_center(lbl);
    style_label(lbl, font ? font : F_CN16, C_TEXT, LV_TEXT_ALIGN_CENTER);
    return btn;
}

static lv_obj_t *mk_row(lv_obj_t *parent, int32_t w, int32_t h)
{
    lv_obj_t *r = lv_obj_create(parent);
    lv_obj_set_size(r, w, h);
    lv_obj_set_style_bg_color(r, C_CARD, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(r, 255, LV_PART_MAIN);
    lv_obj_set_style_border_color(r, C_BORDER, LV_PART_MAIN);
    lv_obj_set_style_border_width(r, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(r, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(r, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(r, 0, LV_PART_MAIN);
    lv_obj_clear_flag(r, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(r, LV_OBJ_FLAG_CLICKABLE);
    return r;
}

/* ================= 状态 ================= */

typedef struct {
    char ssid[40];
    int  sig;
    int  enc;
} wifi_ap_t;

static lv_obj_t *s_set_scr = NULL;
static bool      s_set_scr_del = false;
static lv_obj_t *s_wifi_scr = NULL;
static bool      s_wifi_scr_del = false;
static lv_obj_t *s_wifi_list = NULL;
static lv_obj_t *s_wifi_sel_lbl = NULL;
static lv_obj_t *s_wifi_ta = NULL;
static lv_obj_t *s_wifi_kb = NULL;
static lv_obj_t *s_wifi_badge = NULL;
static lv_obj_t *s_wifi_state = NULL;
static lv_obj_t *s_wifi_ip = NULL;
static lv_obj_t *s_wifi_rows[WIFI_MAX_AP];
static char      s_wifi_ssid[WIFI_MAX_AP][40];
static int       s_wifi_ap_n = 0;
static int       s_wifi_sel = -1;
static lv_timer_t *s_wifi_poll_t = NULL;
static lv_timer_t *s_wifi_scan_t = NULL;
static int       s_wifi_busy_conn = 0;
static int       s_wifi_busy_polls = 0;

/* ================= 后端命令辅助 ================= */

static bool wifi_if_ready(void)
{
    return access("/sys/class/net/" WIFI_IF, F_OK) == 0;
}

static bool wifi_read_status(char *state, size_t nstate,
                             char *ssid, size_t nssid,
                             char *ip, size_t nip)
{
    if (state && nstate) state[0] = '\0';
    if (ssid && nssid) ssid[0] = '\0';
    if (ip && nip) ip[0] = '\0';
    if (!wifi_if_ready()) return false;

    FILE *fp = popen("wpa_cli -i " WIFI_IF " status 2>/dev/null", "r");
    if (fp) {
        char line[192];
        while (fgets(line, sizeof(line), fp)) {
            char *nl = strpbrk(line, "\r\n");
            if (nl) *nl = '\0';
            if (strncmp(line, "wpa_state=", 10) == 0) {
                if (state && nstate) snprintf(state, nstate, "%s", line + 10);
            } else if (strncmp(line, "ssid=", 5) == 0) {
                if (ssid && nssid) snprintf(ssid, nssid, "%s", line + 5);
            }
        }
        pclose(fp);
    }
    fp = popen("ip -4 -o addr show " WIFI_IF " 2>/dev/null", "r");
    if (fp) {
        char line[256];
        while (fgets(line, sizeof(line), fp)) {
            char *p = strstr(line, " inet ");
            if (p && ip && nip) {
                sscanf(p + 6, "%15[0-9.]", ip);
                break;
            }
        }
        pclose(fp);
    }
    return true;
}

static int wifi_ap_cmp(const void *a, const void *b)
{
    return ((const wifi_ap_t *)b)->sig - ((const wifi_ap_t *)a)->sig;
}

static int wifi_collect(wifi_ap_t *out, int max)
{
    int n = 0;
    FILE *fp = popen("wpa_cli -i " WIFI_IF " scan_result 2>/dev/null", "r");
    if (!fp) return 0;
    char line[320];
    while (fgets(line, sizeof(line), fp) && n < max) {
        if (strncmp(line, "bssid", 5) == 0) continue;
        char *nl = strpbrk(line, "\r\n");
        if (nl) *nl = '\0';
        char *cols[5] = {0};
        int c = 0;
        char *p = line;
        cols[c++] = p;
        while (*p && c < 5) {
            if (*p == '\t') { *p = '\0'; cols[c++] = p + 1; }
            p++;
        }
        if (c < 5 || !cols[4][0]) continue;
        const char *ssid = cols[4];
        if (ssid[0] == '\\' && ssid[1] == 'x') continue;  /* 非 ASCII 转义 SSID 不列出 */
        int sel = -1;
        for (int i = 0; i < n; i++) {
            if (strcmp(out[i].ssid, ssid) == 0) { sel = i; break; }
        }
        int sig = atoi(cols[2]);
        int enc = (strstr(cols[3], "WPA") || strstr(cols[3], "WEP") ||
                   strstr(cols[3], "SAE")) ? 1 : 0;
        if (sel >= 0) {
            if (sig > out[sel].sig) out[sel].sig = sig;
            continue;
        }
        snprintf(out[n].ssid, sizeof(out[n].ssid), "%s", ssid);
        out[n].sig = sig;
        out[n].enc = enc;
        n++;
    }
    pclose(fp);
    qsort(out, (size_t)n, sizeof(out[0]), wifi_ap_cmp);
    return n;
}

/* ================= UI 事件 ================= */

static void wifi_ap_cb(lv_event_t *e);

static void wifi_style_rows(void)
{
    for (int i = 0; i < s_wifi_ap_n && i < WIFI_MAX_AP; i++) {
        lv_obj_t *r = s_wifi_rows[i];
        if (!r || !lv_obj_is_valid(r)) continue;
        bool sel = (i == s_wifi_sel);
        lv_obj_set_style_bg_color(r, sel ? C_CARD2 : C_CARD, LV_PART_MAIN);
        lv_obj_set_style_border_color(r, sel ? C_PRIMARY : C_BORDER, LV_PART_MAIN);
        lv_obj_set_style_border_width(r, sel ? 2 : 1, LV_PART_MAIN);
    }
}

static void wifi_load_scan(void)
{
    if (!s_wifi_list || !lv_obj_is_valid(s_wifi_list)) return;
    lv_obj_clean(s_wifi_list);
    for (int i = 0; i < WIFI_MAX_AP; i++) s_wifi_rows[i] = NULL;
    s_wifi_ap_n = 0;

    char keep[40] = {0};
    if (s_wifi_sel >= 0 && s_wifi_sel < WIFI_MAX_AP && s_wifi_ssid[s_wifi_sel][0])
        snprintf(keep, sizeof(keep), "%s", s_wifi_ssid[s_wifi_sel]);
    s_wifi_sel = -1;

    if (!wifi_if_ready()) {
        mk_label(s_wifi_list, "未检测到无线网卡 wlan0\n请检查 WiFi 驱动/设备树",
                 F_CN14, C_WARN, 2, 60, 250, LV_TEXT_ALIGN_CENTER);
        return;
    }
    wifi_ap_t aps[WIFI_MAX_AP];
    int n = wifi_collect(aps, WIFI_MAX_AP);
    if (n <= 0) {
        mk_label(s_wifi_list, "未发现可用网络\n点右上角「扫描」重试",
                 F_CN14, C_MUTED, 2, 60, 250, LV_TEXT_ALIGN_CENTER);
        return;
    }
    for (int i = 0; i < n; i++) {
        snprintf(s_wifi_ssid[i], sizeof(s_wifi_ssid[i]), "%s", aps[i].ssid);
        lv_obj_t *row = mk_row(s_wifi_list, WIFI_ROW_W, WIFI_ROW_H);
        lv_obj_t *l1 = mk_label(row, aps[i].ssid, F_CN14, C_TEXT, 8, 4, 168,
                                LV_TEXT_ALIGN_LEFT);
        lv_label_set_long_mode(l1, LV_LABEL_LONG_DOT);
        char sbuf[32];
        snprintf(sbuf, sizeof(sbuf), "%s %d", aps[i].enc ? "加密" : "开放", aps[i].sig);
        mk_label(row, sbuf, F_CN12, aps[i].enc ? C_WARN : C_OK, 178, 13, 74,
                 LV_TEXT_ALIGN_RIGHT);
        lv_obj_add_event_cb(row, wifi_ap_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        s_wifi_rows[i] = row;
        if (keep[0] && strcmp(aps[i].ssid, keep) == 0) s_wifi_sel = i;
    }
    s_wifi_ap_n = n;
    wifi_style_rows();
}

static void wifi_ap_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    if (idx < 0 || idx >= s_wifi_ap_n) return;
    s_wifi_sel = idx;
    wifi_style_rows();
    if (s_wifi_sel_lbl) lv_label_set_text(s_wifi_sel_lbl, s_wifi_ssid[idx]);
    if (s_wifi_ta && s_wifi_kb) {
        lv_textarea_set_text(s_wifi_ta, "");
        lv_obj_clear_flag(s_wifi_kb, LV_OBJ_FLAG_HIDDEN);
        lv_keyboard_set_textarea(s_wifi_kb, s_wifi_ta);
        lv_obj_add_state(s_wifi_ta, LV_STATE_FOCUSED);
    }
}

static void wifi_ta_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    if (!s_wifi_kb) return;
    lv_obj_clear_flag(s_wifi_kb, LV_OBJ_FLAG_HIDDEN);
    lv_keyboard_set_textarea(s_wifi_kb, s_wifi_ta);
}

static void wifi_kb_cb(lv_event_t *e)
{
    lv_event_code_t c = lv_event_get_code(e);
    if (c == LV_EVENT_READY || c == LV_EVENT_CANCEL) {
        if (s_wifi_kb) lv_obj_add_flag(s_wifi_kb, LV_OBJ_FLAG_HIDDEN);
        if (s_wifi_ta) lv_obj_clear_state(s_wifi_ta, LV_STATE_FOCUSED);
    }
}

static void wifi_scan_done_cb(lv_timer_t *t)
{
    wifi_load_scan();
    if (s_wifi_state) lv_label_set_text(s_wifi_state, "扫描完成，点选左侧网络");
    s_wifi_scan_t = NULL;
    lv_timer_del(t);
}

static void wifi_scan_start(void)
{
    if (!wifi_if_ready()) {
        if (s_wifi_state) lv_label_set_text(s_wifi_state, "未检测到 wlan0（WiFi 未启用）");
        return;
    }
    int rc = system("wpa_cli -i " WIFI_IF " scan >/dev/null 2>&1");
    (void)rc;
    if (s_wifi_state) lv_label_set_text(s_wifi_state, "正在扫描附近网络…");
    if (s_wifi_scan_t) {
        lv_timer_del(s_wifi_scan_t);
        s_wifi_scan_t = NULL;
    }
    s_wifi_scan_t = lv_timer_create(wifi_scan_done_cb, 3500, NULL);
}

static void wifi_scan_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    wifi_scan_start();
}

static bool wifi_text_ok(const char *s)
{
    for (const unsigned char *p = (const unsigned char *)s; *p; p++) {
        if (*p < 0x20 || *p > 0x7e) return false;
        if (strchr("\"\\`$;|&<>'", (int)*p)) return false;
    }
    return true;
}

static void wifi_do_connect(void)
{
    if (s_wifi_sel < 0 || s_wifi_sel >= s_wifi_ap_n) {
        if (s_wifi_state) lv_label_set_text(s_wifi_state, "请先在左侧列表点选要连接的网络");
        return;
    }
    const char *ssid = s_wifi_ssid[s_wifi_sel];
    const char *pass = s_wifi_ta ? lv_textarea_get_text(s_wifi_ta) : "";
    if (!wifi_text_ok(ssid) || !wifi_text_ok(pass)) {
        if (s_wifi_state)
            lv_label_set_text(s_wifi_state, "SSID/密码含不支持字符（仅支持 ASCII）");
        return;
    }
    size_t pl = strlen(pass);
    if (pl > 0 && (pl < 8 || pl > 63)) {
        if (s_wifi_state)
            lv_label_set_text(s_wifi_state, "WPA 密码需 8~63 位，开放网络留空");
        return;
    }
    FILE *f = fopen("/tmp/cartrain_wifi_ssid", "w");
    if (f) { fputs(ssid, f); fclose(f); }
    f = fopen("/tmp/cartrain_wifi_pass", "w");
    if (f) { fputs(pass, f); fclose(f); }

    s_wifi_busy_conn = 1;
    s_wifi_busy_polls = 0;
    if (s_wifi_state) lv_label_set_text(s_wifi_state, "正在连接，请稍候…");
    if (s_wifi_kb) lv_obj_add_flag(s_wifi_kb, LV_OBJ_FLAG_HIDDEN);
    if (s_wifi_ta) lv_obj_clear_state(s_wifi_ta, LV_STATE_FOCUSED);
    int rc = system("sh " WIFI_CONNECT_SCRIPT " >/tmp/cartrain_wifi.log 2>&1 &");
    (void)rc;
}

static void wifi_conn_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    wifi_do_connect();
}

static void wifi_disc_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    int rc = system("wpa_cli -i " WIFI_IF " disconnect >/dev/null 2>&1; "
                    "pkill udhcpc >/dev/null 2>&1; ip addr flush dev " WIFI_IF " 2>/dev/null");
    (void)rc;
    s_wifi_busy_conn = 0;
    if (s_wifi_state) lv_label_set_text(s_wifi_state, "已断开连接");
    if (s_wifi_ip) lv_label_set_text(s_wifi_ip, "");
    if (s_wifi_badge) lv_label_set_text(s_wifi_badge, "未连接");
}

static void wifi_poll_cb(lv_timer_t *t)
{
    (void)t;
    if (!s_wifi_state || !lv_obj_is_valid(s_wifi_state)) return;
    char st[24], ss[40], ip[24];
    bool has = wifi_read_status(st, sizeof(st), ss, sizeof(ss), ip, sizeof(ip));
    if (!has) {
        lv_label_set_text(s_wifi_state, "未检测到无线网卡 wlan0");
        lv_obj_set_style_text_color(s_wifi_state, C_WARN, LV_PART_MAIN);
        if (s_wifi_ip) lv_label_set_text(s_wifi_ip, "");
        if (s_wifi_badge) lv_label_set_text(s_wifi_badge, "无网卡");
        return;
    }
    if (strcmp(st, "COMPLETED") == 0 && ip[0]) {
        char b[96];
        snprintf(b, sizeof(b), "已连接：%s", ss[0] ? ss : "(未命名)");
        lv_label_set_text(s_wifi_state, b);
        lv_obj_set_style_text_color(s_wifi_state, C_OK, LV_PART_MAIN);
        snprintf(b, sizeof(b), "IP 地址 %s", ip);
        if (s_wifi_ip) lv_label_set_text(s_wifi_ip, b);
        if (s_wifi_badge) lv_label_set_text(s_wifi_badge, "已连接");
        s_wifi_busy_conn = 0;
    } else if (strcmp(st, "COMPLETED") == 0) {
        lv_label_set_text(s_wifi_state, "已关联，等待自动获取 IP…");
        lv_obj_set_style_text_color(s_wifi_state, C_WARN, LV_PART_MAIN);
        if (s_wifi_badge) lv_label_set_text(s_wifi_badge, "获取IP");
    } else if (s_wifi_busy_conn) {
        s_wifi_busy_polls++;
        if (s_wifi_busy_polls > 24) {
            s_wifi_busy_conn = 0;
            lv_label_set_text(s_wifi_state, "连接超时：密码可能不对或信号太弱");
            lv_obj_set_style_text_color(s_wifi_state, C_FATAL, LV_PART_MAIN);
            if (s_wifi_badge) lv_label_set_text(s_wifi_badge, "未连接");
        } else if (strcmp(st, "ASSOCIATED") == 0 ||
                   strcmp(st, "4WAY_HANDSHAKE") == 0 ||
                   strcmp(st, "GROUP_HANDSHAKE") == 0) {
            lv_label_set_text(s_wifi_state, "已关联，正在认证/获取 IP…");
            lv_obj_set_style_text_color(s_wifi_state, C_WARN, LV_PART_MAIN);
            if (s_wifi_badge) lv_label_set_text(s_wifi_badge, "连接中");
        } else {
            lv_label_set_text(s_wifi_state, "正在搜索并连接目标网络…");
            lv_obj_set_style_text_color(s_wifi_state, C_WARN, LV_PART_MAIN);
            if (s_wifi_badge) lv_label_set_text(s_wifi_badge, "连接中");
        }
    } else if (strcmp(st, "DISCONNECTED") == 0) {
        lv_label_set_text(s_wifi_state, "未连接（点左侧网络后连接）");
        lv_obj_set_style_text_color(s_wifi_state, C_TEXT, LV_PART_MAIN);
        if (s_wifi_ip) lv_label_set_text(s_wifi_ip, "");
        if (s_wifi_badge) lv_label_set_text(s_wifi_badge, "未连接");
    }
}

static void wifi_cleanup(void)
{
    if (s_wifi_poll_t) { lv_timer_del(s_wifi_poll_t); s_wifi_poll_t = NULL; }
    if (s_wifi_scan_t) { lv_timer_del(s_wifi_scan_t); s_wifi_scan_t = NULL; }
}

static void wifi_scr_del_cb(lv_event_t *e)
{
    (void)e;
    wifi_cleanup();
    s_wifi_list = s_wifi_sel_lbl = s_wifi_ta = s_wifi_kb = NULL;
    s_wifi_badge = s_wifi_state = s_wifi_ip = NULL;
    s_wifi_ap_n = 0;
    s_wifi_sel = -1;
}

static void wifi_back_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    wifi_cleanup();
    ui_load_scr_animation(&guider_ui, &s_set_scr, true,
                          &s_wifi_scr_del,
                          setup_scr_custom_settings,
                          LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, false, true);
}

/* ================= 页面构建 ================= */

void setup_scr_custom_wifi(lv_ui *ui)
{
    (void)ui;
    if (s_wifi_scr && lv_obj_is_valid(s_wifi_scr)) lv_obj_del(s_wifi_scr);
    s_wifi_scr = lv_obj_create(NULL);
    lv_obj_set_size(s_wifi_scr, 800, 480);
    lv_obj_set_style_bg_color(s_wifi_scr, C_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_wifi_scr, 255, LV_PART_MAIN);
    lv_obj_clear_flag(s_wifi_scr, LV_OBJ_FLAG_SCROLLABLE);
    s_wifi_scr_del = true;
    set_status_bar(0);
    lv_obj_t *scr = s_wifi_scr;
    lv_obj_add_event_cb(scr, wifi_scr_del_cb, LV_EVENT_DELETE, NULL);

    s_wifi_list = s_wifi_sel_lbl = s_wifi_ta = s_wifi_kb = NULL;
    s_wifi_badge = s_wifi_state = s_wifi_ip = NULL;
    for (int i = 0; i < WIFI_MAX_AP; i++) s_wifi_rows[i] = NULL;
    s_wifi_ap_n = 0;
    s_wifi_sel = -1;
    s_wifi_busy_conn = 0;
    s_wifi_busy_polls = 0;

    /* —— 顶部栏 —— */
    lv_obj_t *bar = lv_obj_create(scr);
    lv_obj_set_pos(bar, 0, 0);
    lv_obj_set_size(bar, 800, 46);
    lv_obj_set_style_bg_color(bar, C_CARD, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, 255, LV_PART_MAIN);
    lv_obj_set_style_border_width(bar, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bar, 0, LV_PART_MAIN);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *strip = lv_obj_create(bar);
    lv_obj_set_pos(strip, 0, 44);
    lv_obj_set_size(strip, 800, 2);
    lv_obj_set_style_bg_color(strip, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(strip, 180, LV_PART_MAIN);
    lv_obj_set_style_border_width(strip, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(strip, 0, LV_PART_MAIN);
    mk_label(bar, "系统设置 · 无线网络", F_CN20, C_TEXT, 20, 9, 360, LV_TEXT_ALIGN_LEFT);
    s_wifi_badge = mk_label(bar, "检测中", F_CN14, C_OK, 630, 13, 150, LV_TEXT_ALIGN_RIGHT);

    /* —— 左卡：附近网络列表 —— */
    lv_obj_t *left = mk_card(scr, 20, 54, 300, 344);
    mk_label(left, "附近的网络", F_CN16, C_PRIMARY, 10, 8, 140, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *scanb = mk_btn(left, "扫描", 212, 4, 78, 32, C_BLUE, wifi_cn_font_n(14));
    lv_obj_add_event_cb(scanb, wifi_scan_cb, LV_EVENT_CLICKED, ui);
    s_wifi_list = lv_obj_create(left);
    lv_obj_set_pos(s_wifi_list, 0, 42);
    lv_obj_set_size(s_wifi_list, 284, 294);
    lv_obj_set_style_bg_opa(s_wifi_list, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_wifi_list, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(s_wifi_list, 4, LV_PART_MAIN);
    lv_obj_set_style_pad_row(s_wifi_list, 6, LV_PART_MAIN);
    lv_obj_set_flex_flow(s_wifi_list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scrollbar_mode(s_wifi_list, LV_SCROLLBAR_MODE_AUTO);

    /* —— 右卡：密码输入 + 连接状态 —— */
    lv_obj_t *right = mk_card(scr, 332, 54, 448, 344);
    mk_label(right, "密码", F_CN14, C_MUTED, 12, 14, 48, LV_TEXT_ALIGN_LEFT);
    s_wifi_sel_lbl = mk_label(right, "请在左侧选择网络", F_CN16, C_TEXT, 62, 11, 360,
                              LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(s_wifi_sel_lbl, LV_LABEL_LONG_DOT);

    s_wifi_ta = lv_textarea_create(right);
    lv_obj_set_pos(s_wifi_ta, 12, 46);
    lv_obj_set_size(s_wifi_ta, 420, 44);
    lv_textarea_set_one_line(s_wifi_ta, true);
    lv_textarea_set_password_mode(s_wifi_ta, true);
    lv_textarea_set_max_length(s_wifi_ta, 63);
    lv_textarea_set_placeholder_text(s_wifi_ta, "输入 WiFi 密码（开放网络留空）");
    lv_obj_set_style_text_font(s_wifi_ta, F_CN16, LV_PART_MAIN);
    lv_obj_set_style_text_color(s_wifi_ta, C_TEXT, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s_wifi_ta, C_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_wifi_ta, 255, LV_PART_MAIN);
    lv_obj_set_style_border_color(s_wifi_ta, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_wifi_ta, 2, LV_PART_MAIN);
    lv_obj_set_style_radius(s_wifi_ta, 9, LV_PART_MAIN);
    lv_obj_set_style_pad_left(s_wifi_ta, 10, LV_PART_MAIN);
    lv_obj_set_style_pad_top(s_wifi_ta, 8, LV_PART_MAIN);
    lv_obj_set_style_text_color(s_wifi_ta, C_DIM, LV_PART_TEXTAREA_PLACEHOLDER);
    lv_obj_add_event_cb(s_wifi_ta, wifi_ta_cb, LV_EVENT_CLICKED, NULL);

    mk_label(right, "加密网络需填 8~63 位密码，开放网络留空", F_CN12, C_DIM,
             12, 94, 420, LV_TEXT_ALIGN_LEFT);

    lv_obj_t *cbtn = mk_btn(right, "连接", 12, 120, 140, 40, C_PRIMARY, wifi_cn_font_n(16));
    lv_obj_add_event_cb(cbtn, wifi_conn_cb, LV_EVENT_CLICKED, ui);
    lv_obj_t *dbtn = mk_btn(right, "断开", 164, 120, 110, 40, C_DISABLED, wifi_cn_font_n(16));
    lv_obj_add_event_cb(dbtn, wifi_disc_cb, LV_EVENT_CLICKED, ui);

    lv_obj_t *sep = lv_obj_create(right);
    lv_obj_set_pos(sep, 12, 176);
    lv_obj_set_size(sep, 424, 1);
    lv_obj_set_style_bg_color(sep, C_BORDER, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(sep, 255, LV_PART_MAIN);
    lv_obj_set_style_border_width(sep, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(sep, 0, LV_PART_MAIN);

    mk_label(right, "连接状态", F_CN12, C_MUTED, 12, 186, 100, LV_TEXT_ALIGN_LEFT);
    s_wifi_state = mk_label(right, "检测中…", F_CN16, C_TEXT, 12, 208, 424,
                            LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(s_wifi_state, LV_LABEL_LONG_DOT);
    s_wifi_ip = mk_label(right, "", F_CN14, C_PRIMARY, 12, 238, 424, LV_TEXT_ALIGN_LEFT);
    mk_label(right,
             "连接信息自动保存到 /etc/wpa_supplicant/wpa_supplicant.conf，\n"
             "下次开机 autowifi 服务自动重连。",
             F_CN12, C_DIM, 12, 276, 420, LV_TEXT_ALIGN_LEFT);

    /* —— 底部 —— */
    lv_obj_t *back = mk_btn(scr, "返回设置", 20, 410, 120, 42, C_DISABLED, wifi_cn_font_n(16));
    lv_obj_add_event_cb(back, wifi_back_cb, LV_EVENT_CLICKED, ui);
    mk_label(scr, "点左侧网络 → 输入密码 → 连接 · 成功后自动获取 IP",
             F_CN12, C_DIM, 160, 424, 520, LV_TEXT_ALIGN_LEFT);

    /* —— 软键盘（点密码框/网络行时弹出，覆盖底部） —— */
    s_wifi_kb = lv_keyboard_create(scr);
    lv_obj_set_pos(s_wifi_kb, 0, 252);
    lv_obj_set_size(s_wifi_kb, 800, 224);
    lv_obj_add_flag(s_wifi_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_style_bg_color(s_wifi_kb, C_CARD, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_wifi_kb, 255, LV_PART_MAIN);
    lv_obj_set_style_border_color(s_wifi_kb, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_border_width(s_wifi_kb, 1, LV_PART_MAIN);
    lv_obj_set_style_bg_color(s_wifi_kb, C_CARD2, LV_PART_ITEMS);
    lv_obj_set_style_text_color(s_wifi_kb, C_TEXT, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(s_wifi_kb, C_PRIMARY, LV_PART_ITEMS | LV_STATE_PRESSED);
    lv_obj_add_event_cb(s_wifi_kb, wifi_kb_cb, LV_EVENT_ALL, NULL);

    wifi_load_scan();
    wifi_poll_cb(NULL);
    wifi_scan_start();
    s_wifi_poll_t = lv_timer_create(wifi_poll_cb, 1500, NULL);
}

static void wifi_page_open(void)
{
    ui_load_scr_animation(&guider_ui, &s_wifi_scr, true,
                          &s_set_scr_del,
                          setup_scr_custom_wifi,
                          LV_SCR_LOAD_ANIM_MOVE_LEFT, 200, 0, false, true);
}

/* ================= 设置 App 主页（手机风格：分组卡片列表） ================= */

static void settings_back_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    ui_load_scr_animation(&guider_ui, &guider_ui.screen_home,
                          guider_ui.screen_home_del,
                          &s_set_scr_del,
                          setup_scr_screen_home,
                          LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, false, true);
}

static void settings_wifi_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) return;
    wifi_page_open();
}

/* 纯信息行：标题 + 右侧值 */
static void settings_info_row(lv_obj_t *card, int y, const char *title,
                              const char *value)
{
    lv_obj_t *row = lv_obj_create(card);
    lv_obj_set_pos(row, 8, y);
    lv_obj_set_size(row, 742, 42);
    lv_obj_set_style_bg_opa(row, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(row, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(row, 0, LV_PART_MAIN);
    lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);
    mk_label(row, title, F_CN16, C_TEXT, 12, 10, 200, LV_TEXT_ALIGN_LEFT);
    lv_obj_t *v = mk_label(row, value ? value : "", F_CN14, C_MUTED,
                           220, 12, 500, LV_TEXT_ALIGN_RIGHT);
    lv_label_set_long_mode(v, LV_LABEL_LONG_DOT);
}

void setup_scr_custom_settings(lv_ui *ui)
{
    (void)ui;
    if (s_set_scr && lv_obj_is_valid(s_set_scr)) lv_obj_del(s_set_scr);
    s_set_scr = lv_obj_create(NULL);
    lv_obj_set_size(s_set_scr, 800, 480);
    lv_obj_set_style_bg_color(s_set_scr, C_BG, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(s_set_scr, 255, LV_PART_MAIN);
    lv_obj_clear_flag(s_set_scr, LV_OBJ_FLAG_SCROLLABLE);
    s_set_scr_del = true;
    set_status_bar(0);
    lv_obj_t *scr = s_set_scr;

    /* —— 顶栏：返回 + 标题 —— */
    lv_obj_t *bar = lv_obj_create(scr);
    lv_obj_set_pos(bar, 0, 0);
    lv_obj_set_size(bar, 800, 46);
    lv_obj_set_style_bg_color(bar, C_CARD, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, 255, LV_PART_MAIN);
    lv_obj_set_style_border_width(bar, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bar, 0, LV_PART_MAIN);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *strip = lv_obj_create(bar);
    lv_obj_set_pos(strip, 0, 44);
    lv_obj_set_size(strip, 800, 2);
    lv_obj_set_style_bg_color(strip, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(strip, 180, LV_PART_MAIN);
    lv_obj_set_style_border_width(strip, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(strip, 0, LV_PART_MAIN);
    lv_obj_t *back = mk_btn(bar, "‹ 桌面", 12, 8, 86, 30, C_CARD2, wifi_cn_font_n(14));
    lv_obj_add_event_cb(back, settings_back_cb, LV_EVENT_CLICKED, NULL);
    mk_label(bar, "设置", F_CN20, C_TEXT, 340, 9, 120, LV_TEXT_ALIGN_CENTER);

    /* —— 卡片 1：网络与连接 —— */
    lv_obj_t *c1 = mk_card(scr, 20, 58, 760, 112);
    mk_label(c1, "网络与连接", F_CN12, C_MUTED, 14, 8, 200, LV_TEXT_ALIGN_LEFT);

    lv_obj_t *wrow = lv_obj_create(c1);
    lv_obj_set_pos(wrow, 10, 32);
    lv_obj_set_size(wrow, 738, 64);
    lv_obj_set_style_bg_color(wrow, C_CARD2, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(wrow, 255, LV_PART_MAIN);
    lv_obj_set_style_border_color(wrow, C_BORDER, LV_PART_MAIN);
    lv_obj_set_style_border_width(wrow, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(wrow, 10, LV_PART_MAIN);
    lv_obj_set_style_pad_all(wrow, 0, LV_PART_MAIN);
    lv_obj_clear_flag(wrow, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(wrow, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(wrow, settings_wifi_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *ico = lv_obj_create(wrow);
    lv_obj_set_pos(ico, 12, 11);
    lv_obj_set_size(ico, 42, 42);
    lv_obj_set_style_bg_color(ico, C_PRIMARY, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ico, 255, LV_PART_MAIN);
    lv_obj_set_style_border_width(ico, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(ico, 10, LV_PART_MAIN);
    lv_obj_set_style_pad_all(ico, 0, LV_PART_MAIN);
    lv_obj_clear_flag(ico, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *il = mk_label(ico, "W", F_CN20, C_BG, 0, 0, 42, LV_TEXT_ALIGN_CENTER);
    lv_obj_center(il);

    mk_label(wrow, "WLAN", F_CN16, C_TEXT, 68, 8, 120, LV_TEXT_ALIGN_LEFT);
    char wsub[128];
    {
        char st[24], ss[40], ip[24];
        bool ok = wifi_read_status(st, sizeof(st), ss, sizeof(ss), ip, sizeof(ip));
        if (!ok) {
            snprintf(wsub, sizeof(wsub), "未检测到无线网卡 wlan0");
        } else if (strcmp(st, "COMPLETED") == 0 && ip[0]) {
            snprintf(wsub, sizeof(wsub), "已连接 %s · %s",
                     ss[0] ? ss : "(未命名)", ip);
        } else {
            snprintf(wsub, sizeof(wsub), "未连接 · 点此扫描并连接 2.4G 网络");
        }
    }
    lv_obj_t *wl = mk_label(wrow, wsub, F_CN12, C_MUTED, 68, 34, 580, LV_TEXT_ALIGN_LEFT);
    lv_label_set_long_mode(wl, LV_LABEL_LONG_DOT);
    mk_label(wrow, "›", F_CN20, C_DIM, 700, 14, 30, LV_TEXT_ALIGN_RIGHT);

    /* —— 卡片 2：设备信息 —— */
    lv_obj_t *c2 = mk_card(scr, 20, 184, 760, 210);
    mk_label(c2, "设备信息", F_CN12, C_MUTED, 14, 8, 200, LV_TEXT_ALIGN_LEFT);

    char host[64] = "npi";
    gethostname(host, sizeof(host) - 1);
    struct utsname un;
    char sysbuf[96] = "Linux";
    if (uname(&un) == 0) {
        snprintf(sysbuf, sizeof(sysbuf), "%s %s", un.sysname, un.release);
    }
    settings_info_row(c2, 30, "本机名称", host);
    settings_info_row(c2, 72, "系统内核", sysbuf);
    settings_info_row(c2, 114, "屏幕 / 触摸", "800 × 480 · GT911 电容触摸");
    settings_info_row(c2, 156, "无线网卡", "wlan0 · AP6212 (2.4GHz)");

    /* —— 底部 —— */
    mk_label(scr, "CarTrain 系统设置 · 选择 WLAN 进入无线网络配置",
             F_CN12, C_DIM, 170, 424, 600, LV_TEXT_ALIGN_CENTER);
}

void custom_settings_open(void)
{
    ui_load_scr_animation(&guider_ui, &s_set_scr, true,
                          &guider_ui.screen_home_del,
                          setup_scr_custom_settings,
                          LV_SCR_LOAD_ANIM_MOVE_LEFT, 200, 0, false, true);
}
