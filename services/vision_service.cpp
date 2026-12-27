/*
 * vision_service.cpp — CAM 车边距识别服务（OpenCV 4.5.5，ARM 静态链接）
 *
 * 真实场景：摄像头装在车身右侧（朝右下方看右侧车道边线/路缘线），
 * 画面里主要是：灰色路面 + 一条白色/黄色边线（透视下呈斜线贯穿画面），
 * 可能还有路缘石、阴影、线外草地/泥土、标线磨损。目标是找到这条边线，
 * 并算出它在参考行（车身旁最近的地面位置）距车身的横向距离（cm）。
 *
 * 处理流程（步骤一：Canny + Hough 直线检测）：
 *   1. RGB565(640x480) 直接 2x2 采样成 320x240 灰度（省掉全分辨率 BGR/灰度/缩放）
 *   2. 3x3 高斯模糊（去噪）
 *   3. Canny 边缘（50/150）
 *   4. ROI：只处理 roi_y0 以下区域（屏蔽远处/背景）
 *   5. HoughLinesP 提线段 → 过滤：长度够、与水平夹角 ≥ min_ang（滤掉阴影/横纹）
 *   6. 选评分最高的一条为主边线；合并参考行交点相近的候选线求加权平均（抑抖动）
 *   7. 求边线在参考行 y_ref 的交点 xr → 车边距 = (xr - x0) * cm_per_px
 *      x0 = 车身参考列（车边距 0 的像素位置）；cm_per_px = 参考行处像素→厘米（标定系数）
 *
 * 运行模式：
 *   ./vision_service --image photo.jpg [--out out.png]   单张图片测试（打印结果+叠加图）
 *   ./vision_service                                       常驻服务：读 /lvgl_camera_frame，
 *                                                          结果写 /lvgl_vision_result
 * 可调参数（标定/调参用）：--k cm_per_px  --x0 列  --yref 行  --roiy0 行  --minang 度  --minlen px
 */
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <csignal>
#include <ctime>
#include <utility>
#include <vector>

#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include "dev/vision_result.h"
#include "ipc/lvgl_dbus_protocol.h"

static volatile sig_atomic_t g_running = 1;
static void on_sig(int) { g_running = 0; }

static int64_t mono_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

/* 本进程 CPU 时间：单核板子上 wall time 会被 camera/lvgl 抢占拉长，用 CPU 时间衡量算法成本更可比 */
static int64_t cpu_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

/* ------------------------------ 参数 ------------------------------ */

struct VisionParams {
    int   width     = 640;
    int   height    = 480;
    int   roi_y0    = 96;       /* ROI 顶部行：以上区域（远处/背景）不参与检测 */
    int   y_ref     = 384;      /* 参考行：靠下的近处行，换算车边距的基准 */
    int   x0        = 96;       /* 车身参考列：车边距=0 时边线应落在的列（标定） */
    float cm_per_px = 0.50f;    /* 参考行处 1 像素对应的厘米数（标定） */
    int   min_len   = 30;       /* 半分辨率下最短线段 px（原图 2 倍） */
    int   min_ang   = 22;       /* 与水平线最小夹角（度）：滤掉近水平的阴影/横纹 */
};

struct VisionDet {
    bool  valid     = false;
    float margin_cm = 0.0f;
    int   x1 = 0, y1 = 0, x2 = 0, y2 = 0;   /* 最佳边线端点（640x480） */
    int   xr = 0, yr = 0;                   /* 参考行交点 */
    float score = 0.0f;
};

/* ------------------------------ 识别核心（输入 320x240 灰度） ------------------------------ */

static VisionDet vision_detect_small(const cv::Mat &gray_small, const VisionParams &p)
{
    VisionDet det;
    if (gray_small.empty()) return det;

    const int sh = gray_small.rows;
    const int sw = gray_small.cols;
    const double k = (double)p.width / sw;          /* 半分辨率 → 原图坐标系数，正常为 2 */

    /* 1. 模糊 + ROI 裁剪（只保留 roi_y0 以下） */
    cv::Mat blurred;
    cv::GaussianBlur(gray_small, blurred, cv::Size(3, 3), 0);

    int ry0 = p.roi_y0 / 2;
    if (ry0 < 0) ry0 = 0;
    if (ry0 > sh - 16) ry0 = sh - 16;
    cv::Mat roi = blurred.rowRange(ry0, sh);        /* 不复制，仅视图 */
    const int rh = roi.rows;

    /* 2. Canny + 概率霍夫直线 */
    cv::Mat edges;
    cv::Canny(roi, edges, 50, 150);

    std::vector<cv::Vec4i> lines;
    cv::HoughLinesP(edges, lines, 1, CV_PI / 180.0, 24, p.min_len,
                    std::max(8, p.min_len / 2));

    /* 3. 候选筛选：长度 + 与水平夹角；评分 = 长度 × 倾斜权重 */
    std::vector<std::pair<double, cv::Vec4i>> cand;
    cand.reserve(lines.size());
    for (size_t i = 0; i < lines.size(); i++) {
        const cv::Vec4i &l = lines[i];
        double dx = (double)l[2] - l[0], dy = (double)l[3] - l[1];
        double len = std::sqrt(dx * dx + dy * dy);
        if (len < p.min_len) continue;
        double ang = std::atan2(std::fabs(dy), std::fabs(dx)) * 180.0 / CV_PI;
        if (ang < (double)p.min_ang) continue;
        double score = len * (0.5 + std::sin(ang * CV_PI / 180.0));
        cand.push_back(std::make_pair(score, l));
    }
    if (cand.empty()) return det;

    std::sort(cand.begin(), cand.end(),
              [](const std::pair<double, cv::Vec4i> &a, const std::pair<double, cv::Vec4i> &b) {
                  return a.first > b.first;
              });

    /* 线段在参考行（ROI 局部 y）处的 x 交点（限制外推不超过端点 ±20%） */
    const double yref_s = (double)p.y_ref / k - ry0;
    auto x_at_y = [&](const cv::Vec4i &l, double y) -> double {
        double dy = (double)l[3] - l[1];
        if (std::fabs(dy) < 1e-6) return 0.5 * (l[0] + l[2]);
        double t = (y - l[1]) / dy;
        if (t < -0.2) t = -0.2;
        else if (t > 1.2) t = 1.2;
        return l[0] + t * ((double)l[2] - l[0]);
    };

    const cv::Vec4i best = cand[0].second;
    const double xr_best = x_at_y(best, yref_s);

    /* 4. 合并参考行交点相近的候选线：加权平均（抑制双边缘/噪声抖动） */
    double sum_w = 0.0, sum_x = 0.0;
    size_t kn = cand.size() < 8 ? cand.size() : 8;
    for (size_t i = 0; i < kn; i++) {
        double x = x_at_y(cand[i].second, yref_s);
        if (std::fabs(x - xr_best) > 18.0) continue;   /* 半分辨率 18px = 原图 36px */
        double w = cand[i].first;
        sum_w += w;
        sum_x += w * x;
    }
    double xr_s = (sum_w > 0.0) ? sum_x / sum_w : xr_best;

    det.valid = true;
    det.x1 = (int)std::lround(best[0] * k);
    det.y1 = (int)std::lround((best[1] + ry0) * k);
    det.x2 = (int)std::lround(best[2] * k);
    det.y2 = (int)std::lround((best[3] + ry0) * k);
    det.xr = (int)std::lround(xr_s * k);
    det.yr = p.y_ref;
    det.margin_cm = (float)((xr_s * k - p.x0) * p.cm_per_px);
    det.score = (float)cand[0].first;
    return det;
}

/* 全尺寸 BGR 图（图片文件测试模式）：灰度 + 半分辨率 + 核心检测 */
static VisionDet vision_detect(const cv::Mat &bgr, const VisionParams &p)
{
    if (bgr.empty()) return VisionDet();
    cv::Mat gray, small;
    cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);
    cv::resize(gray, small, cv::Size(p.width / 2, p.height / 2), 0, 0, cv::INTER_AREA);
    return vision_detect_small(small, p);
}

/* 叠加可视化（测试/调参用） */
static void vision_draw(cv::Mat &img, const VisionDet &det, const VisionParams &p)
{
    /* 参考行（蓝）与车身参考列 x0（黄） */
    cv::line(img, cv::Point(0, p.y_ref), cv::Point(img.cols - 1, p.y_ref),
             cv::Scalar(255, 160, 0), 1);
    cv::line(img, cv::Point(p.x0, 0), cv::Point(p.x0, img.rows - 1),
             cv::Scalar(0, 215, 255), 1);
    if (det.valid) {
        cv::line(img, cv::Point(det.x1, det.y1), cv::Point(det.x2, det.y2),
                 cv::Scalar(0, 255, 0), 2);
        cv::circle(img, cv::Point(det.xr, det.yr), 6, cv::Scalar(0, 0, 255), -1);
        cv::circle(img, cv::Point(p.x0, p.y_ref), 4, cv::Scalar(0, 215, 255), -1);
        cv::line(img, cv::Point(p.x0, p.y_ref), cv::Point(det.xr, det.yr),
                 cv::Scalar(0, 0, 255), 2);
    }
    char txt[128];
    if (det.valid)
        snprintf(txt, sizeof(txt), "margin %.1f cm  xr=%d x0=%d", det.margin_cm, det.xr, p.x0);
    else
        snprintf(txt, sizeof(txt), "no edge line");
    cv::putText(img, txt, cv::Point(12, 28), cv::FONT_HERSHEY_SIMPLEX, 0.8,
                det.valid ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255), 2);
    cv::putText(img, "green=edge  yellow=x0  blue=y_ref", cv::Point(12, img.rows - 12),
                cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 1);
}

/* ------------------------------ 图片测试模式 ------------------------------ */

static int run_image(const char *in_path, const char *out_path, const VisionParams &p)
{
    cv::Mat img = cv::imread(in_path, cv::IMREAD_COLOR);
    if (img.empty()) {
        fprintf(stderr, "[vision] imread failed: %s\n", in_path);
        return 2;
    }
    int64_t t0 = mono_ms();
    VisionDet det = vision_detect(img, p);
    int proc = (int)(mono_ms() - t0);
    if (det.valid)
        printf("[vision] image %dx%d valid=1 margin=%.1fcm xr=%d yr=%d line=(%d,%d)-(%d,%d) score=%.1f proc=%dms\n",
               img.cols, img.rows, det.margin_cm, det.xr, det.yr,
               det.x1, det.y1, det.x2, det.y2, det.score, proc);
    else
        printf("[vision] image %dx%d valid=0 (no edge line) proc=%dms\n",
               img.cols, img.rows, proc);
    if (out_path) {
        vision_draw(img, det, p);
        if (cv::imwrite(out_path, img)) printf("[vision] overlay saved: %s\n", out_path);
        else fprintf(stderr, "[vision] imwrite failed: %s\n", out_path);
    }
    return det.valid ? 0 : 1;
}

/* ------------------------------ 常驻服务模式 ------------------------------ */

/* RGB565(640x480, 小端 R高5 G中6 B低5) → 2x2 平均下采样成 320x240 灰度（BT.601 整数近似） */
static void rgb565_to_gray_half(const uint16_t *src, int w, int h, uint8_t *dst, int dw, int dh)
{
    for (int y = 0; y < dh; y++) {
        const uint16_t *r0 = src + (size_t)(y * 2) * w;
        const uint16_t *r1 = r0 + w;
        uint8_t *o = dst + (size_t)y * dw;
        for (int x = 0; x < dw; x++) {
            int x2 = x * 2;
            int sum = 0;
            for (int j = 0; j < 2; j++) {
                const uint16_t *row = j ? r1 : r0;
                for (int i = 0; i < 2; i++) {
                    uint16_t v = row[x2 + i];
                    int r = (v >> 11) & 0x1F;
                    int g = (v >> 5) & 0x3F;
                    int b = v & 0x1F;
                    int R = (r << 3) | (r >> 2);     /* 5bit → 8bit */
                    int G = (g << 2) | (g >> 4);     /* 6bit → 8bit */
                    int B = (b << 3) | (b >> 2);
                    sum += (77 * R + 150 * G + 29 * B) >> 8;
                }
            }
            o[x] = (uint8_t)(sum >> 2);
        }
    }
}

static int run_service(const VisionParams &p)
{
    signal(SIGTERM, on_sig);
    signal(SIGINT,  on_sig);
    setvbuf(stdout, NULL, _IOLBF, 0);   /* 日志重定向到文件时也按行刷新，便于串口实时观察 */

    printf("[vision] service start: %dx%d roi_y0=%d y_ref=%d x0=%d cm_per_px=%.3f min_len=%d min_ang=%d\n",
           p.width, p.height, p.roi_y0, p.y_ref, p.x0, p.cm_per_px, p.min_len, p.min_ang);

    /* 结果共享内存 */
    int fd = shm_open(VISION_SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd < 0) { perror("[vision] shm_open result"); return 1; }
    ftruncate(fd, sizeof(vision_result_t));
    vision_result_t *res = (vision_result_t *)mmap(NULL, sizeof(vision_result_t),
                                                   PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (res == MAP_FAILED) { perror("[vision] mmap result"); return 1; }
    memset(res, 0, sizeof(*res));
    res->magic = VISION_RESULT_MAGIC;
    res->x0 = p.x0;
    res->cm_per_px = p.cm_per_px;

    /* 摄像头帧共享内存（camera_service 创建） */
    int cfd = -1;
    const uint16_t *cptr = NULL;
    const int npix = p.width * p.height;

    const int dw = p.width / 2, dh = p.height / 2;
    cv::Mat small(dh, dw, CV_8UC1);

    uint32_t frame = 0;
    int64_t last_log = 0;
    while (g_running) {
        if (!cptr) {
            if (cfd < 0) cfd = shm_open(CAMERA_SHM_NAME, O_RDONLY, 0666);
            if (cfd >= 0) {
                struct stat st;
                if (fstat(cfd, &st) == 0 && st.st_size >= (off_t)(npix * 2)) {
                    void *q = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_SHARED, cfd, 0);
                    if (q != MAP_FAILED) cptr = (const uint16_t *)q;
                } else {
                    close(cfd); cfd = -1;
                }
            }
        }

        if (!cptr) { usleep(150000); continue; }

        int64_t tw0 = mono_ms();
        int64_t t0 = cpu_ms();
        rgb565_to_gray_half(cptr, p.width, p.height, small.ptr<uint8_t>(0), dw, dh);
        int64_t t1 = cpu_ms();
        VisionDet det = vision_detect_small(small, p);
        int64_t t2 = cpu_ms();
        int64_t tw1 = mono_ms();
        int proc = (int)(t2 - t0);           /* 算法自身 CPU 耗时 */
        int proc_wall = (int)(tw1 - tw0);    /* 含被其他进程抢占的墙钟时间 */

        /* 无锁发布：seq 奇=写入中，偶=稳定 */
        __sync_synchronize();
        res->seq++;
        __sync_synchronize();
        res->valid     = det.valid ? 1 : 0;
        res->margin_cm = det.margin_cm;
        res->x1 = det.x1; res->y1 = det.y1; res->x2 = det.x2; res->y2 = det.y2;
        res->xr = det.xr; res->yr = det.yr;
        res->x0 = p.x0;
        res->cm_per_px = p.cm_per_px;
        res->score = det.score;
        res->proc_ms = proc;
        res->frame_seq = ++frame;
        res->uptime_ms = (uint32_t)mono_ms();
        res->age_ms = 0;
        __sync_synchronize();
        res->seq++;
        __sync_synchronize();

        int64_t now = mono_ms();
        if (now - last_log >= 2000) {
            printf("[vision] #%u valid=%d margin=%.1fcm xr=%d line=(%d,%d)-(%d,%d) score=%.1f "
                   "cpu=%dms(wall %dms) conv=%dms det=%dms\n",
                   frame, det.valid ? 1 : 0, det.margin_cm, det.xr,
                   det.x1, det.y1, det.x2, det.y2, det.score,
                   proc, proc_wall, (int)(t1 - t0), (int)(t2 - t1));
            last_log = now;
        }

        /* 目标约 6fps：处理耗时 + 间隔 ≈ 160ms，给单核 A7 留余量 */
        int sleep_ms = 160 - proc_wall;
        if (sleep_ms < 40) sleep_ms = 40;
        usleep((useconds_t)sleep_ms * 1000);
    }
    return 0;
}

/* ------------------------------ main ------------------------------ */

int main(int argc, char **argv)
{
    const char *image = NULL, *out = NULL;
    VisionParams p;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--image") && i + 1 < argc)       image = argv[++i];
        else if (!strcmp(argv[i], "--out") && i + 1 < argc)    out = argv[++i];
        else if (!strcmp(argv[i], "--k") && i + 1 < argc)      p.cm_per_px = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--x0") && i + 1 < argc)     p.x0 = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--yref") && i + 1 < argc)   p.y_ref = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--roiy0") && i + 1 < argc)  p.roi_y0 = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--minang") && i + 1 < argc) p.min_ang = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--minlen") && i + 1 < argc) p.min_len = atoi(argv[++i]);
    }

    /* 环境变量覆盖（便于不改代码调标定） */
    if (getenv("VISION_K"))     p.cm_per_px = (float)atof(getenv("VISION_K"));
    if (getenv("VISION_X0"))    p.x0        = atoi(getenv("VISION_X0"));
    if (getenv("VISION_YREF"))  p.y_ref     = atoi(getenv("VISION_YREF"));
    if (getenv("VISION_ROIY0")) p.roi_y0    = atoi(getenv("VISION_ROIY0"));

    if (image) return run_image(image, out, p);
    return run_service(p);
}
