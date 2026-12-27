# -*- coding: utf-8 -*-
"""生成 STM32 OLED 中文仪表盘字库 (app_hmi_font.h) 及布局预览图。
用法: python gen_hmi_font.py
依赖: pip install pillow；Windows 字体 simhei.ttf / consolab.ttf。
"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

FONT_CN = "C:/Windows/Fonts/simhei.ttf"
FONT_ASCII = "C:/Windows/Fonts/consolab.ttf"

# 输出路径：命令行参数优先，缺省为 STM32 工程 Inc 目录（Windows 本机）
OUT_H = sys.argv[1] if len(sys.argv) > 1 else \
    r"D:\C-app\HAL_STM32\Can_STM32_Sensor\User\App\Inc\app_hmi_font.h"

# ---------------- UI 文案（全部走码表，不依赖源码中文编码） ----------------
STRINGS = {
    # 页标题
    "T_DRIVE":   "行车仪表",
    "T_STATUS":  "车辆状态",
    "T_SCENE":   "场景进度",
    "T_COMM":    "通信诊断",
    "T_ENCODER": "编码器",
    "T_HELP":    "操作说明",
    # 仪表页
    "L_RPM":     "转速",
    "L_GEAR":    "档位",
    # 车辆状态页
    "L_SEATBELT": "安全带",
    "L_DOOR":     "车门",
    "L_HANDBRAKE":"手刹",
    "L_BRAKE":    "刹车",
    "L_TURN":     "左转灯",
    "L_DTC":      "故障灯",
    "S_BUCKLED":  "系",
    "S_UNBUCKLED":"未",
    "S_CLOSED":   "关",
    "S_OPEN":     "开",
    "S_HB_ON":    "拉",
    "S_HB_OFF":   "放",
    "S_BRK_ON":   "踩",
    "S_BRK_OFF":  "松",
    "S_NONE":     "无",
    "S_YES":      "有",
    # 场景页
    "L_PHASE":   "阶段",
    "SCN_1":     "A 合格",
    "SCN_2":     "B 违规",
    "SCN_3":     "C 未系带",
    "SCN_4":     "D 停车",
    "SCN_5":     "E 熄火",
    "SCN_6":     "F 起步",
    "SCN_7":     "G 组合",
    "PH_UPHILL":    "上坡",
    "PH_CREEP":     "坡顶减速",
    "PH_STOP":      "半坡停车",
    "PH_READY":     "准备起步",
    "PH_START":     "起步驶离",
    "PH_BADSTOP":   "违规停车",
    "PH_STALL":     "发动机熄火",
    "PH_STALLHOLD": "熄火保持",
    "PH_BADSTART":  "违规起步",
    "PH_RESTART":   "重新起步",
    "ST_RUN":    "运行",
    "ST_DONE":   "完成",
    "ST_PAUSE":  "暂停",
    "L_SEC":     "秒",
    # 通信页
    "L_RX":      "诊断请求",
    "L_MULTI":   "多帧接收",
    "L_VMASK":   "违规位图",
    # 编码器页
    "L_COUNT":   "计数",
    "L_ANGLE":   "角度",
    "L_DEG":     "度",
    # 操作说明页
    "OP_ROT_L":  "旋转",
    "OP_ROT_R":  "切换页面",
    "OP_SHORT_L":"短按",
    "OP_SHORT_R":"下一页",
    "OP_LONG_L": "长按",
    "OP_LONG_R": "回首页",
}


def render_glyph(ch, font, w, h, yoff=0, thresh=100):
    im = Image.new("L", (w, h), 0)
    d = ImageDraw.Draw(im)
    d.text((0, yoff), ch, font=font, fill=255)
    px = im.load()
    rows = []
    for y in range(h):
        b = 0
        for x in range(w):
            b = (b << 1) | (1 if px[x, y] >= thresh else 0)
        rows.append(b)
    return rows, im


def rows_to_bytes(rows, w):
    out = []
    for bits in rows:
        nb = w // 8
        for i in range(nb):
            out.append((bits >> (8 * (nb - 1 - i))) & 0xFF)
    return out


def build_fonts():
    cn_font = ImageFont.truetype(FONT_CN, 16)
    ascii_font = ImageFont.truetype(FONT_ASCII, 15)
    big_font = ImageFont.truetype(FONT_ASCII, 29)

    # 中文 16x16：收集所有非 ASCII 字符
    cps = sorted({ord(c) for s in STRINGS.values() for c in s if ord(c) >= 128})
    cn_bmp = {}
    cn_imgs = {}
    for cp in cps:
        rows, im = render_glyph(chr(cp), cn_font, 16, 16, yoff=0, thresh=96)
        cn_bmp[cp] = rows_to_bytes(rows, 16)
        cn_imgs[cp] = im

    # ASCII 8x16 (0x20..0x7E)
    ascii_bmp = []
    ascii_imgs = {}
    for cp in range(0x20, 0x7F):
        rows, im = render_glyph(chr(cp), ascii_font, 8, 16, yoff=0, thresh=110)
        ascii_bmp.append(rows_to_bytes(rows, 8))
        ascii_imgs[cp] = im

    # 大号数字 16x32 (0..9)
    big_bmp = []
    big_imgs = {}
    for d in "0123456789":
        rows, im = render_glyph(d, big_font, 16, 32, yoff=4, thresh=110)
        big_bmp.append(rows_to_bytes(rows, 16))
        big_imgs[d] = im

    return cps, cn_bmp, cn_imgs, ascii_bmp, ascii_imgs, big_bmp, big_imgs


def write_header(cps, cn_bmp, ascii_bmp, big_bmp):
    def fmt_bytes(vals, per_line=16):
        lines = []
        for i in range(0, len(vals), per_line):
            lines.append("    " + ",".join("0x%02X" % v for v in vals[i:i + per_line]) + ",")
        return "\n".join(lines)

    out = []
    out.append("/* app_hmi_font.h — 自动生成，勿手改（工具: obd2_iso_patch/stm32/gen_hmi_font.py）")
    out.append(" * 中文 16x16(黑体) / ASCII 8x16(Consolas Bold) / 大号数字 16x32；")
    out.append(" * 字符串以 Unicode 码点数组保存，不依赖源文件编码。 */")
    out.append("#ifndef __APP_HMI_FONT_H__")
    out.append("#define __APP_HMI_FONT_H__")
    out.append("#include <stdint.h>")
    out.append("")
    out.append("#define HMI_FONT_ASCII_FIRST  0x20")
    out.append("#define HMI_FONT_ASCII_LAST   0x7E")
    out.append("#define HMI_FONT_CN_COUNT     %d" % len(cps))
    out.append("")
    out.append("/* ASCII 8x16：95 个可打印字符，每字符 16 字节（16 行，每行 8 位，MSB 在左） */")
    out.append("static const uint8_t hmi_font_ascii[95][16] = {")
    for b in ascii_bmp:
        out.append("    {" + ",".join("0x%02X" % v for v in b) + "},")
    out.append("};")
    out.append("")
    out.append("/* 中文 16x16：码点表（升序）与点阵（32 字节/字：16 行 × 2 字节） */")
    out.append("static const uint16_t hmi_font_cn_cp[HMI_FONT_CN_COUNT] = {")
    lines = []
    for i in range(0, len(cps), 10):
        lines.append("    " + ",".join("0x%04X" % c for c in cps[i:i + 10]) + ",")
    out.append("\n".join(lines))
    out.append("};")
    out.append("static const uint8_t hmi_font_cn_bmp[HMI_FONT_CN_COUNT][32] = {")
    for cp in cps:
        out.append("    {" + ",".join("0x%02X" % v for v in cn_bmp[cp]) + "},")
    out.append("};")
    out.append("")
    out.append("/* 大号数字 16x32：0..9，每字符 64 字节（32 行 × 2 字节） */")
    out.append("static const uint8_t hmi_font_big_digit[10][64] = {")
    for b in big_bmp:
        out.append("    {" + ",".join("0x%02X" % v for v in b) + "},")
    out.append("};")
    out.append("")
    out.append("/* UI 文案（Unicode 码点，0 结尾） */")
    for name, s in STRINGS.items():
        vals = [ord(c) for c in s] + [0]
        out.append("static const uint16_t HMI_S_%s[] = {%s};" % (
            name, ",".join("0x%04X" % v for v in vals)))
    out.append("")
    out.append("#endif /* __APP_HMI_FONT_H__ */")
    data = "\n".join(out) + "\n"
    os.makedirs(os.path.dirname(OUT_H), exist_ok=True)
    with open(OUT_H, "w", encoding="utf-8", newline="\n") as f:
        f.write(data)
    print("written", OUT_H, len(data), "bytes, CN chars =", len(cps))


# ---------------- 布局预览（与 app_hmi.c 坐标一一对应） ----------------
class Canvas:
    def __init__(self, cn_imgs, ascii_imgs, big_imgs):
        self.im = Image.new("L", (128, 64), 0)
        self.px = self.im.load()
        self.cn = cn_imgs
        self.asc = ascii_imgs
        self.big = big_imgs

    def rect(self, x, y, w, h, c):
        for yy in range(max(0, y), min(64, y + h)):
            for xx in range(max(0, x), min(128, x + w)):
                self.px[xx, yy] = 255 if c else 0

    def blit(self, img, x, y, fg, bg=None):
        w, h = img.size
        src = img.load()
        if bg is not None:
            self.rect(x, y, w, h, bg)
        for yy in range(h):
            for xx in range(w):
                v = src[xx, yy] >= 128
                if y + yy < 0 or y + yy >= 64 or x + xx < 0 or x + xx >= 128:
                    continue
                if bg is None:
                    if v:
                        self.px[x + xx, y + yy] = 255 if fg else 0
                else:
                    # 有底色时：字形像素 = fg，其余保持底色
                    self.px[x + xx, y + yy] = (255 if fg else 0) if v else (255 if bg else 0)

    def text(self, x, y, s, fg=1, bg=None):
        for ch in s:
            if ord(ch) < 128:
                self.blit(self.asc[ord(ch)], x, y, fg, bg)
                x += 8
            else:
                self.blit(self.cn[ord(ch)], x, y, fg, bg)
                x += 16
        return x

    def text_width(self, s):
        return sum(8 if ord(c) < 128 else 16 for c in s)

    def text_right(self, xr, y, s, fg=1):
        self.text(xr - self.text_width(s), y, s, fg)

    def header(self, title, page, total=6):
        self.rect(0, 0, 128, 16, 1)
        self.text(2, 0, title, fg=0)
        self.text_right(126, 0, "%d/%d" % (page, total), fg=0)


def draw_page(idx, c, cn_imgs, ascii_imgs, big_imgs):
    # 模拟数据（与 板上运行时一致）
    if idx == 0:
        c.header("行车仪表", 1)
        for i, ch in enumerate("%3d" % 15):
            if ch != " ":
                c.blit(big_imgs[ch], i * 16, 16, 1)
        c.text(52, 16, "km/h")
        c.text(52, 32, "档位")
        c.text(88, 32, "D1")
        c.text(0, 48, "转速")
        c.text(52, 48, "%4d" % 1865)
        c.text(88, 48, "rpm")
    elif idx == 1:
        c.header("车辆状态", 2)
        cells = [
            ((0, 16), "安全带", "未", True),
            ((64, 16), "车门", "关", False),
            ((0, 32), "手刹", "拉", False),
            ((64, 32), "刹车", "踩", False),
            ((0, 48), "左转灯", "开", False),
            ((64, 48), "故障灯", "无", False),
        ]
        for yy in range(16, 64, 2):
            c.rect(63, yy, 1, 1, 1)
        for (cx, cy), lab, st, inv in cells:
            c.text(cx, cy, lab)
            if inv:
                c.blit(cn_imgs[ord(st)], cx + 48, cy, 0, 1)
            else:
                c.text(cx + 48, cy, st)
    elif idx == 2:
        c.header("场景进度", 3)
        c.text(0, 16, "C 未系带")
        c.text(70, 16, "阶段")
        c.text(102, 16, "2/5")
        c.text(0, 32, "坡顶减速")
        c.text_right(126, 32, "运行")
        c.rect(0, 51, 88, 10, 1)
        c.rect(1, 52, 86, 8, 0)
        c.rect(1, 52, 86 * 13 // 30, 8, 1)
        c.text(92, 48, "13")
        c.text(108, 48, "秒")
    elif idx == 3:
        c.header("通信诊断", 4)
        c.text(0, 16, "诊断请求")
        c.text_right(126, 16, "%5d" % 42)
        c.text(0, 32, "多帧接收")
        c.text_right(126, 32, "%5d" % 6)
        c.text(0, 48, "违规位图")
        c.text_right(126, 48, "0x%02X" % 0xEF)
    elif idx == 4:
        c.header("编码器", 5)
        c.text(0, 16, "计数")
        c.text_right(126, 16, "%6d" % -128)
        c.text(0, 32, "转速")
        c.text_right(126, 32, "%.1f rpm" % 36.5)
        c.text(0, 48, "角度")
        c.text_right(110, 48, "%.1f" % 225.0)
        c.text(112, 48, "度")
    else:
        c.header("操作说明", 6)
        c.text(0, 16, "旋转")
        c.text(40, 16, "切换页面")
        c.text(0, 32, "短按")
        c.text(40, 32, "下一页")
        c.text(0, 48, "长按")
        c.text(40, 48, "回首页")


def make_preview(cn_imgs, ascii_imgs, big_imgs):
    pages = []
    for i in range(6):
        cv = Canvas(cn_imgs, ascii_imgs, big_imgs)
        draw_page(i, cv, cn_imgs, ascii_imgs, big_imgs)
        pages.append(cv.im)
    # 3x2 拼接 + 4 倍放大 + 分隔线
    scale = 4
    pad = 12
    W = 128 * 3 * scale + pad * 4
    H = 64 * 2 * scale + pad * 3
    sheet = Image.new("L", (W, H), 40)
    for i, im in enumerate(pages):
        big = im.resize((128 * scale, 64 * scale), Image.NEAREST)
        col, row = i % 3, i // 3
        x = pad + col * (128 * scale + pad)
        y = pad + row * (64 * scale + pad)
        sheet.paste(big, (x, y))
    out = "/tmp/hmi_preview.png" if os.name != "nt" else os.path.join(os.environ.get("TEMP", "."), "hmi_preview.png")
    sheet.save(out)
    print("preview", out)


if __name__ == "__main__":
    cps, cn_bmp, cn_imgs, ascii_bmp, ascii_imgs, big_bmp, big_imgs = build_fonts()
    write_header(cps, cn_bmp, ascii_bmp, big_bmp)
    make_preview(cn_imgs, ascii_imgs, big_imgs)
