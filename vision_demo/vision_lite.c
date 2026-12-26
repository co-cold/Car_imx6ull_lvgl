/*
 * vision_lite.c —— 板端轻量视觉判定（纯 C，无 OpenCV 依赖）
 *
 * 与 vision_lite.py / gen_dataset.py 完全同构，用于证明：
 *   "PC 端 OpenCV 原型" 与 "i.MX6ULL 板端纯 C 实现" 判定结果一致。
 *
 * 算力约束（课设设计.txt 六）：单核 Cortex-A7 @800MHz，只做
 *   灰度 -> 底部 ROI 裁剪 -> 阈值 200 二值化 -> 列统计 -> 重心 X -> 三档比较
 * 严禁霍夫变换/特征匹配，禁止循环内 malloc。编译加 -O3。
 *
 * 板端接入：camera_service 的共享内存是 RGB565（dev/camera_hardware.c），
 *   可直接用 vision_process_rgb565() 得到结果，再用 D-Bus 信号发给 UI/评分引擎。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define VISION_W        176
#define VISION_H        144
#define ROI_H           24
#define THRESH          200
#define X_GREEN         55
#define X_YELLOW        120
#define CENTER_L        70
#define CENTER_R        106
#define CENTER_PIXELS   60
#define MIN_LINE_PIXELS 40

typedef struct {
    int level;      /* 0=绿区 1=黄区 2=红区, 仅 valid=1 时有效 */
    int crossed;    /* 1=压线 (R14) */
    int valid;      /* 0=视觉丢失 */
    int line_x;     /* 边线重心 X, -1 表示无效 */
    int total_px;   /* ROI 内边线像素总数（调试/标定用） */
    int center_px;  /* 车轮中心带内边线像素数（调试/标定用） */
} vision_result_t;

/* 核心算法：输入 176x144 灰度图（w*h 字节） */
int vision_process_gray(const uint8_t *gray, int w, int h, vision_result_t *out)
{
    if (!gray || !out || w != VISION_W || h != VISION_H) return -1;
    memset(out, 0, sizeof(*out));
    out->line_x = -1;

    int cols[VISION_W];
    memset(cols, 0, sizeof(cols));
    const uint8_t *roi = gray + (h - ROI_H) * w;

    /* 单遍扫描：阈值 + 列直方图 + 中心带统计，一次内存遍历 */
    for (int y = 0; y < ROI_H; ++y) {
        const uint8_t *row = roi + y * w;
        for (int x = 0; x < w; ++x) {
            if (row[x] > THRESH) {
                cols[x]++;
                out->total_px++;
                if (x >= CENTER_L && x <= CENTER_R) out->center_px++;
            }
        }
    }
    if (out->total_px < MIN_LINE_PIXELS) return 0;   /* visual_valid = 0 */

    int cmax = 0;
    for (int x = 0; x < w; ++x) if (cols[x] > cmax) cmax = cols[x];
    if (cmax < 3) return 0;

    /* 只取列高 >= 峰值 30% 的列做加权重心，抑制孤立噪点 */
    double num = 0.0, den = 0.0;
    for (int x = 0; x < w; ++x) {
        if (cols[x] >= cmax * 0.3) { num += (double)cols[x] * x; den += cols[x]; }
    }
    if (den <= 0.0) return 0;
    out->line_x = (int)(num / den + 0.5);
    out->valid  = 1;
    out->crossed = (out->center_px > CENTER_PIXELS) ? 1 : 0;
    out->level  = (out->line_x <= X_GREEN) ? 0 :
                  ((out->line_x <= X_YELLOW) ? 1 : 2);
    return 0;
}

/* 便捷入口：直接吃 camera_service 共享内存里的 RGB565 帧 */
int vision_process_rgb565(const uint16_t *rgb565, vision_result_t *out)
{
    if (!rgb565 || !out) return -1;
    static uint8_t gray[VISION_W * VISION_H];   /* 静态，避免循环内分配 */
    for (int i = 0; i < VISION_W * VISION_H; ++i) {
        uint16_t p = rgb565[i];
        int r = (p >> 11) & 0x1F, g = (p >> 5) & 0x3F, b = p & 0x1F;
        gray[i] = (uint8_t)((r * 77 + g * 150 + b * 29) >> 9);
    }
    return vision_process_gray(gray, VISION_W, VISION_H, out);
}

/* ---------------- 以下为 PC 验证用测试台 ---------------- */
static uint8_t *read_pgm(const char *path, int *w, int *h)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    char tag[8] = {0};
    if (!fgets(tag, sizeof(tag), f) || tag[0] != 'P' || tag[1] != '5') { fclose(f); return NULL; }
    char line[256];
    do { if (!fgets(line, sizeof(line), f)) { fclose(f); return NULL; } } while (line[0] == '#');
    if (sscanf(line, "%d %d", w, h) != 2) { fclose(f); return NULL; }
    do { if (!fgets(line, sizeof(line), f)) { fclose(f); return NULL; } } while (line[0] == '#');
    uint8_t *buf = (uint8_t *)malloc((size_t)(*w) * (*h));
    if (!buf || fread(buf, 1, (size_t)(*w) * (*h), f) != (size_t)(*w) * (*h)) {
        free(buf); fclose(f); return NULL;
    }
    fclose(f);
    return buf;
}

int main(int argc, char **argv)
{
    const char *out_dir = (argc > 1) ? argv[1] : "out";
    char csv_path[512], frame_path[512], rep_path[512];
    snprintf(csv_path, sizeof(csv_path), "%s/ground_truth.csv", out_dir);
    snprintf(rep_path, sizeof(rep_path), "%s/report_c.txt", out_dir);
    FILE *csv = fopen(csv_path, "r");
    if (!csv) { fprintf(stderr, "cannot open %s\n", csv_path); return 1; }

    int n = 0, level_ok = 0, cross_ok = 0, valid_ok = 0;
    double x_err_sum = 0; int x_err_n = 0;
    long long total_ns = 0; long long calls = 0;
    char line[512];
    if (!fgets(line, sizeof(line), csv)) { fclose(csv); return 1; }   /* 表头 */

    while (fgets(line, sizeof(line), csv)) {
        char pgm[128], png[128], scene[64], desc[128];
        float xgt; int lgt, cgt, vgt;
        if (sscanf(line, "%127[^,],%127[^,],%63[^,],%127[^,],%f,%d,%d,%d",
                   pgm, png, scene, desc, &xgt, &lgt, &cgt, &vgt) != 8) continue;
        snprintf(frame_path, sizeof(frame_path), "%s/frames/%s", out_dir, pgm);
        int w = 0, h = 0;
        uint8_t *gray = read_pgm(frame_path, &w, &h);
        if (!gray) continue;
        vision_result_t r;
        struct timespec a, b;
        clock_gettime(CLOCK_MONOTONIC, &a);
        for (int k = 0; k < 200; ++k) vision_process_gray(gray, w, h, &r);  /* 计时：重复 200 次 */
        clock_gettime(CLOCK_MONOTONIC, &b);
        total_ns += (long long)(b.tv_sec - a.tv_sec) * 1000000000LL + (b.tv_nsec - a.tv_nsec);
        calls += 200;
        n++;
        level_ok += (r.valid == vgt && (vgt == 0 || r.level == lgt));
        cross_ok += (r.crossed == cgt);
        valid_ok += (r.valid == vgt);
        if (r.valid && vgt && r.line_x >= 0) { x_err_sum += abs(r.line_x - (int)(xgt + 0.5)); x_err_n++; }
        free(gray);
    }
    fclose(csv);
    if (!n) { fprintf(stderr, "no frames\n"); return 1; }

    double per_us = (double)total_ns / (double)calls / 1000.0;
    FILE *rep = fopen(rep_path, "w");
    FILE *dst = rep ? rep : stdout;
    fprintf(dst,
        "板端纯 C 视觉判定 — 测试报告 (gcc -O3, 无 OpenCV)\n"
        "==============================================\n"
        "帧数              : %d\n"
        "三档判定准确率    : %.2f%%\n"
        "压线判定准确率    : %.2f%%\n"
        "有效位判定准确率  : %.2f%%\n"
        "边线X平均绝对误差 : %.2f px\n"
        "纯算法单帧耗时    : %.2f us (PC x86 参考值)\n"
        "理论上限帧率      : %.0f fps\n"
        "板端预算          : 66ms/帧 (15fps), 单核 A7 需实测\n",
        n, 100.0 * level_ok / n, 100.0 * cross_ok / n, 100.0 * valid_ok / n,
        x_err_n ? x_err_sum / x_err_n : -1.0, per_us, 1000000.0 / per_us);
    if (rep) fclose(rep);
    printf("[vision_test] 报告 -> %s\n", rep_path);
    printf("  准确率 %.2f%% / 压线 %.2f%% / 单帧 %.2f us (%.0f fps)\n",
           100.0 * level_ok / n, 100.0 * cross_ok / n, per_us, 1000000.0 / per_us);
    return 0;
}
