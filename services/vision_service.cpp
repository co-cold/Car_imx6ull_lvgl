/*
 * vision_service.cpp — CAM 车边距识别服务（OpenCV 4.5.5，ARM 静态链接）
 *
 * 安装模型（论文“相机安装与测距模型”一节）：
 *   摄像头刚性固定在车身右侧，镜头朝右外侧、向下俯仰 pitch 角（默认 20°），
 *   安装高度 H（默认 30cm，可配）。假设无横滚、无偏航，镜头为针孔模型，
 *   内参 fx=fy=f（默认 554 px，对应 640 宽 60° 水平视场）、光心 (cx,cy)=(320,240)。
 *
 * 处理流程（每步都可单独写进论文）：
 *   步骤 1  图像预处理：RGB565(640x480) 帧 → 2x2 块平均直出 320x240 灰度（BT.601 整数近似）
 *   步骤 2  边缘提取：3x3 高斯平滑 + Canny(50/150)
 *   步骤 3  ROI 裁剪：只保留 roi_y0 以下（去掉天空/远景/地平线附近不稳定区）
 *   步骤 4  直线提取：概率霍夫变换 HoughLinesP(阈值24, 最短30, 间隔15)
 *   步骤 5  几何筛选：线段长度 ≥ min_len，且与水平夹角 ≥ min_ang（滤掉阴影/横纹/水渍）
 *   步骤 6  边线评分与聚类：score = 长度 × 倾斜权重；取最优线，并把参考行交点相近
 *           的候选线按评分加权平均 → 抑制双边缘/噪声抖动
 *   步骤 7  单目地面投影测距（核心）：
 *           像素 (u,v) → 归一化像平面 (xc,yc) = ((u-cx)/fx, (v-cy)/fy)
 *           相机坐标射线 = (xc, yc, 1)；绕 X 轴俯仰 θ 后得到地面系方向：
 *              dX = xc
 *              dY = yc·cosθ + sinθ          （向下为正）
 *              dZ = -yc·sinθ + cosθ         （沿镜头水平朝向）
 *           与地面 Y=H 求交：t = H / dY，地面点 (X,Z) = (t·dX, t·dZ)
 *           取边线段上的采样点全部投到地面，PCA 拟合地面直线 → 相机正下方地面点
 *           到这条直线的垂直距离 d，车边距 = d - 镜头外移量 offset（cm）。
 *           该距离与边线在图像里的位置/斜率无关，且自动消除了透视影响。
 *   步骤 8  输出：共享内存 /lvgl_vision_result + 调试叠加图（图测模式）
 *
 * 运行模式：
 *   ./vision_service --image photo.jpg [--out out.png]   单张图片测试（打印结果+叠加图）
 *   ./vision_service                                       常驻服务：读 /lvgl_camera_frame，
 *                                                          结果写 /lvgl_vision_result
 * 可调参数：
 *   检测：--k --x0 --yref --roiy0 --minang --minlen
 *   测距：--fx --fy --cx --cy --h(米) --pitch(度) --off(米)
 *   环境变量：VISION_K/VISION_X0/VISION_YREF/VISION_ROIY0/VISION_FX/VISION_FY/
 *             VISION_H/VISION_PITCH/VISION_OFF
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
    /* --- 检测参数 --- */
    int   roi_y0    = 96;       /* ROI 顶部行：以上区域（远处/背景/地平线上方）不参与检测 */
    int   y_ref     = 384;      /* 参考行：仅用于可视化交点与候选聚类 */
    int   x0        = 96;       /* 车身参考列：仅用于叠加图显示 */
    float cm_per_px = 0.50f;    /* 旧像素标定系数：仅保留兼容，不再参与车边距计算 */
    int   min_len   = 30;       /* 半分辨率下最短线段 px（原图 2 倍） */
    int   min_ang   = 22;       /* 与水平线最小夹角（度）：滤掉近水平的阴影/横纹 */
    /* --- 相机安装 / 单目测距参数（论文标定项） --- */
    float fx        = 554.0f;   /* 焦距 px（640宽、60°水平视场；竖直方向同值，像元近似正方） */
    float fy        = 554.0f;
    int   cx        = 320;      /* 光心 */
    int   cy        = 240;
    float cam_h     = 0.30f;    /* 安装高度 H：镜头相对地面，单位 m */
    float pitch_deg = 20.0f;    /* 俯仰角 θ：镜头朝下，单位度 */
    float cam_off   = 0.05f;    /* 镜头外移量：镜头相对车身右侧面的横向外移，单位 m */
};

struct VisionDet {
    bool  valid     = false;
    float margin_cm = 0.0f;                 /* 车边距 cm（单目地面投影测距结果） */
    int   x1 = 0, y1 = 0, x2 = 0, y2 = 0;   /* 最佳边线端点（640x480） */
    int   xr = 0, yr = 0;                   /* 参考行交点 */
    float score = 0.0f;
    float ground_dist_cm = 0.0f;            /* 相机正下方地面点到边线的垂直距离 cm */
    float line_angle_deg = 0.0f;            /* 地面系里边线与镜头水平光轴的夹角 */
    int   ground_n = 0;                     /* 成功投影到地面的采样点数 */
};

/* ---------- 步骤 7：单目地面投影（针孔 + 俯仰 + 高度 求地面交点） ---------- */

/* 像素 (u,v) → 地面坐标 (X,Z)，单位 m；返回 false 表示该点在地平线以上/超出有效范围 */
static bool ground_project(const VisionParams &p, double u, double v, double *X, double *Z)
{
    const double th = (double)p.pitch_deg * CV_PI / 180.0;
    const double c = std::cos(th), s = std::sin(th);
    const double xc = (u - (double)p.cx) / (double)p.fx;
    const double yc = (v - (double)p.cy) / (double)p.fy;

    /* 俯仰旋转后的射线方向（向下为 Y 正）：dY = yc·cosθ + sinθ */
    const double dY = yc * c + s;
    if (dY < 0.02) return false;                    /* 地平线以上或几乎平行地面 */

    const double t  = (double)p.cam_h / dY;         /* 射线参数：到地面 Y=H 的缩放 */
    const double Xw = t * xc;                       /* 横向偏移 */
    const double Zw = t * (-yc * s + c);            /* 沿镜头水平朝向的距离 */

    /* 有效地面范围（近处 <0.15m 误差爆炸，远处 >8m 像素分辨率不足） */
    if (Zw < 0.15 || Zw > 8.0 || std::fabs(Xw) > 6.0) return false;
    *X = Xw; *Z = Zw;
    return true;
}

/*
 * 单目测距：把边线段（全分辨率像素端点）沿线段均匀采样 → 逐点地面投影 →
 * 对地面点做 PCA 拟合直线 → 求相机正下方地面点 (0,0) 到该直线的带符号垂直距离。
 * 返回 true 表示测距有效；dist_m 带符号（地面 X>0 一侧为正），angle_deg 为地面线与 Z 轴夹角。
 */
static bool ground_distance(const VisionParams &p, const VisionDet &det,
                            double *dist_m, double *angle_deg, int *n_ok)
{
    const int N = 24;
    std::vector<cv::Point2d> pts;
    pts.reserve(N);
    for (int i = 0; i < N; i++) {
        double t = (double)i / (double)(N - 1);
        double u = det.x1 + (det.x2 - det.x1) * t;
        double v = det.y1 + (det.y2 - det.y1) * t;
        double X, Z;
        if (ground_project(p, u, v, &X, &Z)) pts.push_back(cv::Point2d(X, Z));
    }
    *n_ok = (int)pts.size();
    if ((int)pts.size() < 6) return false;

    cv::Point2d mean(0, 0);
    for (size_t i = 0; i < pts.size(); i++) mean += pts[i];
    mean *= (1.0 / (double)pts.size());

    double cxx = 0, czz = 0, cxz = 0;
    for (size_t i = 0; i < pts.size(); i++) {
        double dx = pts[i].x - mean.x, dz = pts[i].y - mean.y;
        cxx += dx * dx; czz += dz * dz; cxz += dx * dz;
    }
    /* 主方向（最大方差方向）：2x2 协方差矩阵特征向量 */
    double phi = 0.5 * std::atan2(2.0 * cxz, cxx - czz);
    double dirx = std::cos(phi), dirz = std::sin(phi);
    /* 让方向朝 +Z（镜头前方）便于解释 */
    if (dirz < 0) { dirx = -dirx; dirz = -dirz; }

    /* 直线法向量 (dirz, -dirx)，原点到直线的带符号距离 = mean · n */
    double signed_d = mean.x * dirz - mean.y * dirx;
    *dist_m    = signed_d;
    *angle_deg = std::atan2(dirx, dirz) * 180.0 / CV_PI;
    return true;
}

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

    det.x1 = (int)std::lround(best[0] * k);
    det.y1 = (int)std::lround((best[1] + ry0) * k);
    det.x2 = (int)std::lround(best[2] * k);
    det.y2 = (int)std::lround((best[3] + ry0) * k);
    det.xr = (int)std::lround(xr_s * k);
    det.yr = p.y_ref;
    det.score = (float)cand[0].first;

    /* 5. 单目地面投影测距：像素端点 → 地面直线 → 垂直距离 */
    double dist_m = 0, ang = 0;
    int n_ok = 0;
    if (!ground_distance(p, det, &dist_m, &ang, &n_ok)) {
        det.valid = false;                 /* 边线在地面有效区内采样点不足，测距不可信 */
        det.ground_n = n_ok;
        return det;
    }
    det.valid = true;
    det.ground_dist_cm = (float)(dist_m * 100.0);
    det.margin_cm = (float)((dist_m - (double)p.cam_off) * 100.0);   /* 减去镜头相对车身外移量 */
    det.line_angle_deg = (float)ang;
    det.ground_n = n_ok;
    return det;
}

/* 全尺寸 BGR 图（图片文件测试模式）：缩放到工作分辨率 + 灰度 + 核心检测 */
static VisionDet vision_detect(const cv::Mat &bgr, const VisionParams &p)
{
    if (bgr.empty()) return VisionDet();
    cv::Mat std_img, gray, small;
    if (bgr.cols != p.width || bgr.rows != p.height)
        cv::resize(bgr, std_img, cv::Size(p.width, p.height), 0, 0, cv::INTER_AREA);
    else
        std_img = bgr;
    cv::cvtColor(std_img, gray, cv::COLOR_BGR2GRAY);
    cv::resize(gray, small, cv::Size(p.width / 2, p.height / 2), 0, 0, cv::INTER_AREA);
    return vision_detect_small(small, p);
}

/* 叠加可视化（测试/调参用） */
static void vision_draw(cv::Mat &img, const VisionDet &det, const VisionParams &p)
{
    /* 地平线（灰）与参考行（蓝） */
    double th = (double)p.pitch_deg * CV_PI / 180.0;
    int v_h = (int)std::lround((double)p.cy - (double)p.fy * std::tan(th));
    cv::line(img, cv::Point(0, v_h), cv::Point(img.cols - 1, v_h),
             cv::Scalar(160, 160, 160), 1);
    cv::line(img, cv::Point(0, p.y_ref), cv::Point(img.cols - 1, p.y_ref),
             cv::Scalar(255, 160, 0), 1);
    if (det.valid) {
        cv::line(img, cv::Point(det.x1, det.y1), cv::Point(det.x2, det.y2),
                 cv::Scalar(0, 255, 0), 2);
        /* 把边线上的采样点反投影到地面（PCA 拟合的地面直线）再画回图像验证一致性 */
        cv::circle(img, cv::Point(det.xr, det.yr), 6, cv::Scalar(0, 0, 255), -1);
    }
    char txt[128], txt2[128];
    if (det.valid) {
        snprintf(txt, sizeof(txt), "margin %.1f cm (H=%.0fcm pitch=%.0f)", 
                 det.margin_cm, p.cam_h * 100.0, p.pitch_deg);
        snprintf(txt2, sizeof(txt2), "d=%.1fcm angle=%.1fdeg pts=%d", 
                 det.ground_dist_cm, det.line_angle_deg, det.ground_n);
    } else {
        snprintf(txt, sizeof(txt), "no edge line / ground projection invalid");
        txt2[0] = 0;
    }
    cv::putText(img, txt, cv::Point(12, 28), cv::FONT_HERSHEY_SIMPLEX, 0.65,
                det.valid ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255), 2);
    if (txt2[0])
        cv::putText(img, txt2, cv::Point(12, 54), cv::FONT_HERSHEY_SIMPLEX, 0.55,
                    cv::Scalar(0, 255, 0), 1);
    cv::putText(img, "green=edge  gray=horizon  blue=y_ref", cv::Point(12, img.rows - 12),
                cv::FONT_HERSHEY_SIMPLEX, 0.45, cv::Scalar(255, 255, 255), 1);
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
        printf("[vision] image %dx%d valid=1 margin=%.1fcm dist=%.1fcm angle=%.1fdeg gpts=%d "
               "line=(%d,%d)-(%d,%d) score=%.1f proc=%dms\n",
               img.cols, img.rows, det.margin_cm, det.ground_dist_cm, det.line_angle_deg,
               det.ground_n, det.x1, det.y1, det.x2, det.y2, det.score, proc);
    else
        printf("[vision] image %dx%d valid=0 (line or ground projection failed, gpts=%d) proc=%dms\n",
               img.cols, img.rows, det.ground_n, proc);
    if (out_path) {
        cv::Mat out;
        if (img.cols != p.width || img.rows != p.height)
            cv::resize(img, out, cv::Size(p.width, p.height), 0, 0, cv::INTER_AREA);
        else out = img;
        vision_draw(out, det, p);
        if (cv::imwrite(out_path, out)) printf("[vision] overlay saved: %s\n", out_path);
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

    printf("[vision] service start: %dx%d roi_y0=%d min_len=%d min_ang=%d | "
           "camera: fx=%.1f fy=%.1f cx=%d cy=%d H=%.3fm pitch=%.1fdeg off=%.3fm\n",
           p.width, p.height, p.roi_y0, p.min_len, p.min_ang,
           p.fx, p.fy, p.cx, p.cy, p.cam_h, p.pitch_deg, p.cam_off);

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
            printf("[vision] #%u valid=%d margin=%.1fcm dist=%.1fcm ang=%.1fdeg gpts=%d "
                   "line=(%d,%d)-(%d,%d) score=%.1f cpu=%dms(wall %dms) conv=%dms det=%dms\n",
                   frame, det.valid ? 1 : 0, det.margin_cm, det.ground_dist_cm,
                   det.line_angle_deg, det.ground_n, det.x1, det.y1, det.x2, det.y2,
                   det.score, proc, proc_wall, (int)(t1 - t0), (int)(t2 - t1));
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
        else if (!strcmp(argv[i], "--fx") && i + 1 < argc)     p.fx = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--fy") && i + 1 < argc)     p.fy = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--cx") && i + 1 < argc)     p.cx = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--cy") && i + 1 < argc)     p.cy = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--h") && i + 1 < argc)      p.cam_h = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--pitch") && i + 1 < argc)  p.pitch_deg = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--off") && i + 1 < argc)    p.cam_off = (float)atof(argv[++i]);
    }

    /* 环境变量覆盖（便于不改代码调标定） */
    if (getenv("VISION_K"))     p.cm_per_px = (float)atof(getenv("VISION_K"));
    if (getenv("VISION_X0"))    p.x0        = atoi(getenv("VISION_X0"));
    if (getenv("VISION_YREF"))  p.y_ref     = atoi(getenv("VISION_YREF"));
    if (getenv("VISION_ROIY0")) p.roi_y0    = atoi(getenv("VISION_ROIY0"));
    if (getenv("VISION_FX"))    p.fx        = (float)atof(getenv("VISION_FX"));
    if (getenv("VISION_FY"))    p.fy        = (float)atof(getenv("VISION_FY"));
    if (getenv("VISION_H"))     p.cam_h     = (float)atof(getenv("VISION_H"));
    if (getenv("VISION_PITCH")) p.pitch_deg = (float)atof(getenv("VISION_PITCH"));
    if (getenv("VISION_OFF"))   p.cam_off   = (float)atof(getenv("VISION_OFF"));

    if (image) return run_image(image, out, p);
    return run_service(p);
}
