/*
 * vision_service.cpp — CAM 车边距识别服务（OpenCV 4.5.5，ARM 静态链接）
 *
 * 安装模型（论文“相机安装与测距模型”一节）：
 *   默认：摄像头固定在车右后视镜下方，镜头垂直向下看地面（pitch=90°，俯视/天底视角），
 *   安装高度 H 默认 1.10m；画面中心列对应车身右侧参考面（off=0），
 *   画面上方 = 车头方向，画面右侧 = 车身右侧（外侧），边线在画面中近似竖直。
 *   同时保留前倾侧视模型（pitch<88°，如 --pitch 20 --h 0.30 --off 0.05 --roiy0 96），
 *   用于旧侧视数据/论文对比。假设无横滚、无偏航，镜头为针孔模型，
 *   内参 fx=fy=f（默认 554 px，对应 640 宽 60° 水平视场）、光心 (cx,cy)=(320,240)。
 *
 * 处理流程（每步都可单独写进论文）：
 *   步骤 1  图像预处理：RGB565(640x480) 帧 → 2x2 块平均直出 320x240 灰度（BT.601 整数近似）
 *   步骤 2  亮脊掩码：320x240 灰度 → 5x5 高斯 → 与大核局部均值作差（俯视 81x81，侧视 41x41；
 *           每一步均值用图像全局均值做常数边界填充，避免宽标线贴边时被边界效应吞掉）
 *           → 差值 > 18 判为比周围亮的标线像素 → ROI 清零 → 3x3 闭运算
 *   步骤 3  连通域 + 主轴拟合：connectedComponentsWithStats → 每块像素 fitLine 得主方向/长度/带宽/倾角
 *           俯视模式存在横向停车线/虚线形成 T 形交叉：先做 0..180° 投影直方图方向搜索（1px 滑窗、
 *           带半宽 22 半像素）找到最长直带 → ±2° 精化 → 带内像素二次/三次重拟合剔除支线像素
 *   步骤 4  俯视定心：边线左侧可能被车轮/车身遮挡（压线场景），而右侧（路面侧）边界完整，
 *           故以 右边界位置 − 线宽/2 作为边线中心（线宽默认 15cm，--linew 可配）
 *   步骤 5  几何筛选：长度 ≥ min_len、带宽 ≥ min_w、与水平夹角 ≥ min_ang；评分 = 长度 × 倾斜权重 × 填充率
 *   步骤 6  回退路径：若亮脊掩码无有效连通域，则 Canny + 概率霍夫 + 标线亮度脊加权（侧视/旧数据对照）
 *   步骤 7  单目地面投影测距（核心）：
 *           【俯视 pitch≥88°】地面平面与像平面平行，直接线性换算：
 *              X = (u-cx)/fx · H    （垂直于车身方向的横向坐标，向右/车外侧为正）
 *              Z = (cy-v)/fy · H    （沿车头方向）
 *           像素→地面为等比缩放（H/f 米/像素），无透视畸变；对边线采样点 PCA 拟合，
 *           相机正下方地面点 (0,0) 到直线的带符号垂距 d 即车边距（+off 修正）。
 *           【前倾侧视 pitch<88°】原有针孔+俯仰模型：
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
 *   ./vision_service --image photo.jpg [--out out.png] [--raw565 raw.bin] [--report r.txt]
 *                                                      单张图片测试（打印结果+叠加图+可选导出）
 *   ./vision_service                                       常驻服务：读 /lvgl_camera_frame，
 *                                                          结果写 /lvgl_vision_result
 * 可调参数：
 *   检测：--k --x0 --yref --roiy0 --minang --minlen --minw
 *   测距：--fx --fy --cx --cy --h(米) --pitch(度) --off(米) --linew(米，默认0.15)
 *   环境变量：VISION_K/VISION_X0/VISION_YREF/VISION_ROIY0/VISION_FX/VISION_FY/
 *             VISION_H/VISION_PITCH/VISION_OFF/VISION_LINEW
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
    int   roi_y0    = 0;        /* ROI 顶部行：俯视安装时无用；前倾侧视模式默认 96 */
    int   y_ref     = 240;      /* 参考行：仅用于可视化交点与候选聚类（侧视模式默认 384） */
    int   x0        = 320;      /* 车身参考列：仅用于叠加图显示（俯视=画面中心列） */
    float cm_per_px = 0.50f;    /* 旧像素标定系数：仅保留兼容，不再参与车边距计算 */
    int   min_len   = 30;       /* 半分辨率下最短线段 px（原图 2 倍） */
    int   min_w     = 10;       /* 连通域最小带宽 px（半分辨率）：排除细高光/轮辐；侧视模式默认 16 */
    int   min_ang   = 22;       /* 与水平线最小夹角（度）：滤掉近水平的阴影/横纹 */
    /* --- 相机安装 / 单目测距参数（论文标定项，默认按右后视镜垂直向下安装） --- */
    float fx        = 554.0f;   /* 焦距 px（640宽、60°水平视场；竖直方向同值，像元近似正方） */
    float fy        = 554.0f;
    int   cx        = 320;      /* 光心 */
    int   cy        = 240;
    float cam_h     = 1.10f;    /* 安装高度 H：镜头相对地面，单位 m（右后视镜离地约 1.1m） */
    float pitch_deg = 90.0f;    /* 俯仰角 θ：90°=镜头垂直向下（俯视）；<88° 为前倾侧视 */
    float cam_off   = 0.0f;     /* 车身右侧参考面相对镜头正下方的横移：参考面在右为正、在左为负 */
    float line_w    = 0.15f;    /* 标线宽度 m（俯视定心：中心 = 右边界 - line_w/2；公路标线标准 15cm） */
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
    /* 俯视模式（镜头垂直向下，pitch≈90°）：像平面与地面平行，线性换算；
     * 注意此时 (0,0) 是镜头正下方，Z 不再是"镜头前方距离"，不能用旧的地平线判据 */
    if (p.pitch_deg >= 88.0) {
        const double Xw = ((u - (double)p.cx) / (double)p.fx) * (double)p.cam_h;
        const double Zw = (((double)p.cy - v) / (double)p.fy) * (double)p.cam_h;
        if (std::fabs(Xw) > 3.0 || std::fabs(Zw) > 3.0) return false;
        *X = Xw; *Z = Zw;
        return true;
    }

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

/*
 * 标线"亮脊"显著性：沿候选线段取 11 个采样点，在每点法线方向 ±14px 内按 2px 步长取灰度剖面，
 * 计算  脊高 = 剖面峰值 − max(左端,右端)  。
 *   真实白/黄标线：剖面呈"中间亮、两端暗"的脊 → 脊高 大且为正（即使候选线偏离标线中心也能测到）；
 *   阴影/车体边缘等阶跃边界：一端本来就亮 → 脊高 ≈ 0 或负；
 *   纹理噪点：峰值偶发但两端同高 → 脊高低。
 * 用脊高给 Hough 候选加权，抑制轮毂、车体、阴影等强边缘抢分（论文：亮度脊约束的直线验证）。
 */
static float seg_ridge(const cv::Mat &g, const cv::Vec4i &l, int ry0)
{
    const int W = g.cols, H = g.rows;
    const double dx = (double)l[2] - l[0], dy = (double)l[3] - l[1];
    const double len = std::sqrt(dx * dx + dy * dy);
    if (len < 1.0) return 0.0f;
    const double nx = -dy / len, ny = dx / len;
    auto samp = [&](double px, double py) -> int {
        int ix = (int)std::lround(px), iy = (int)std::lround(py);
        if (ix < 0 || iy < 0 || ix >= W || iy >= H) return -1;
        return (int)g.at<uint8_t>(iy, ix);
    };
    float acc = 0.0f;
    int cnt = 0;
    for (int i = 1; i <= 11; i++) {
        double t = (double)i / 12.0;
        double x = l[0] + t * dx, y = l[1] + t * dy + ry0;
        int peak = -1, eL = -1, eR = -1;
        for (int o = -14; o <= 14; o += 2) {
            int v = samp(x + nx * o, y + ny * o);
            if (v < 0) continue;
            if (v > peak) peak = v;
            if (o <= -10 && v > eL) eL = v;
            if (o >= 10 && v > eR) eR = v;
        }
        if (peak < 0 || eL < 0 || eR < 0) continue;
        int base = eL > eR ? eL : eR;
        acc += (float)(peak - base);
        cnt++;
    }
    return cnt ? acc / (float)cnt : 0.0f;
}

/*
 * 标线连通域检测（白/黄亮脊掩码 + 连通域主轴拟合）——优先路径：
 *   1) 灰度 320x240 → 5x5 高斯 → 与大核局部均值作差（俯视 81x81 / 侧视 41x41，常数边界填充）
 *      → 差值 > 18 判为"比周围亮"的候选像素（白/黄标线）；ROI 以上清零
 *   2) 3x3 闭运算连接断点 → 连通域统计（面积、外接框）
 *   3) 俯视模式（pitch>=88°）存在横向停车线/虚线 T 形相接：
 *        投影直方图方向搜索（0..180°，带半宽 22 半像素）→ ±2° 精化 → 带内像素迭代重拟合，
 *        剔除横向支线像素，得到边线的真实方向与长度/带宽；
 *        再用 右边界(路面侧) − 线宽/2 定心，消除车轮压线时左侧被遮挡造成的中心偏置。
 *      前倾侧视模式沿用一次 fitLine 主成分拟合。
 *   4) 过滤：带宽 W ≥ min_w、长度 L ≥ min_len、倾角 ≥ min_ang
 *   5) 评分 = L × 倾斜权重 × 填充率；取最高分连通域作为边线
 * 与 Hough 方案相比：不依赖梯度强弱，轮毂/车体/阴影等"亮-暗阶跃"不再抢分；掩码自带带宽约束。
 */
static bool detect_mark_comp(const cv::Mat &gray_small, const VisionParams &p, VisionDet *out)
{
    const int sw = gray_small.cols;
    const int sh = gray_small.rows;
    const double k = (double)p.width / sw;
    const bool nadir = (p.pitch_deg >= 88.0);

    cv::Mat blur, diff, mask;
    cv::GaussianBlur(gray_small, blur, cv::Size(5, 5), 0);

    /* 局部均值：大核 + 常数边界填充（边界外取全图均值，避免宽标线贴边时被镜像复制抬均值） */
    {
        const int ksz = nadir ? 81 : 41;
        const int pad = ksz / 2;
        const double gmean = cv::mean(blur)[0];
        cv::Mat padded, mean_p;
        cv::copyMakeBorder(blur, padded, pad, pad, pad, pad, cv::BORDER_CONSTANT, cv::Scalar(gmean));
        cv::blur(padded, mean_p, cv::Size(ksz, ksz));
        cv::Mat mean = mean_p(cv::Rect(pad, pad, sw, sh));
        cv::subtract(blur, mean, diff);             /* 有符号饱和相减：亮处为正 */
    }
    cv::threshold(diff, mask, 18, 255, cv::THRESH_BINARY);

    int ry0 = p.roi_y0 / 2;
    if (ry0 < 0) ry0 = 0;
    if (ry0 > mask.rows - 16) ry0 = mask.rows - 16;
    if (ry0 > 0) mask.rowRange(0, ry0).setTo(0);

    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, cv::Mat::ones(3, 3, CV_8U));

    cv::Mat labels, stats, cents;
    int n = cv::connectedComponentsWithStats(mask, labels, stats, cents, 8, CV_32S);

    double best_score = -1.0;
    double bvx = 0, bvy = 1, bx0 = 0, by0 = 0, blen = 0;

    /* 俯视：投影直方图方向搜索用缓冲 */
    const double HALF_WIN = 22.0;                   /* 半窗宽（半分辨率 px，约 8.7cm） */
    std::vector<int> hist;
    for (int i = 1; i < n; i++) {
        int area = stats.at<int>(i, cv::CC_STAT_AREA);
        if (area < 120) continue;
        int bx = stats.at<int>(i, cv::CC_STAT_LEFT);
        int by = stats.at<int>(i, cv::CC_STAT_TOP);
        int bw = stats.at<int>(i, cv::CC_STAT_WIDTH);
        int bh = stats.at<int>(i, cv::CC_STAT_HEIGHT);
        std::vector<cv::Point2f> pts;
        pts.reserve((size_t)area);
        for (int y = by; y < by + bh; y++) {
            const int32_t *row = labels.ptr<int32_t>(y);
            for (int x = bx; x < bx + bw; x++)
                if (row[x] == i) pts.push_back(cv::Point2f((float)x, (float)y));
        }
        if ((int)pts.size() < 60) continue;

        double vx = 0, vy = 0, x0 = 0, y0 = 0;
        double L = 0, W = 0, fill = 0, area_in = 0;

        if (nadir && area >= 1200) {
            /* —— 方向搜索：投影到法线方向做直方图，1px 滑窗点数最大者为最长直带 —— */
            auto eval_angle = [&](double a_deg, double *q0) -> int {
                double r = a_deg * CV_PI / 180.0;
                double nx = -std::sin(r), ny = std::cos(r);
                double qmin = 1e9, qmax = -1e9;
                for (size_t j = 0; j < pts.size(); j++) {
                    double q = pts[j].x * nx + pts[j].y * ny;
                    if (q < qmin) qmin = q;
                    if (q > qmax) qmax = q;
                }
                int b0 = (int)std::floor(qmin) - 1;
                int nb = (int)std::ceil(qmax) - b0 + 2;
                if (nb < 4) nb = 4;
                hist.assign((size_t)nb, 0);
                for (size_t j = 0; j < pts.size(); j++) {
                    double q = pts[j].x * nx + pts[j].y * ny;
                    int bi = (int)std::lround(q) - b0;
                    if (bi >= 0 && bi < nb) hist[(size_t)bi]++;
                }
                int cw = (int)std::lround(2.0 * HALF_WIN);
                int acc = 0, best = -1, bk = 0;
                for (int t = 0; t < nb; t++) {
                    acc += hist[(size_t)t];
                    if (t >= cw) acc -= hist[(size_t)(t - cw)];
                    if (t >= cw - 1 && acc > best) { best = acc; bk = t - cw + 1; }
                }
                if (q0) *q0 = (double)b0 + (double)bk + cw * 0.5;
                return best;
            };
            double best_cnt = -1, best_a = 90.0, best_q0 = 0;
            /* 俯视安装下边线在画面里近似竖直（允许车身偏航约 ±20°），粗搜 70..110° 步进 4°，再 ±4° 精化 */
            for (double a = 70.0; a <= 110.0; a += 4.0) {
                double q0 = 0;
                int c = eval_angle(a, &q0);
                if (c > best_cnt) { best_cnt = c; best_a = a; best_q0 = q0; }
            }
            double a0 = best_a;
            for (double a = a0 - 4.0; a <= a0 + 4.0001; a += 0.5) {
                double q0 = 0;
                int c = eval_angle(a, &q0);
                if (c > best_cnt) { best_cnt = c; best_a = a; best_q0 = q0; }
            }
            /* —— 带内重拟合（迭代 3 次）：剔除 T 形横向支线像素 —— */
            std::vector<cv::Point2f> inl;
            cv::Vec4f ln(0, 0, 0, 0);
            bool ok = false;
            for (int it = 0; it < 3; it++) {
                double r = best_a * CV_PI / 180.0;
                double nx = -std::sin(r), ny = std::cos(r);
                inl.clear();
                for (size_t j = 0; j < pts.size(); j++) {
                    double q = pts[j].x * nx + pts[j].y * ny;
                    if (std::fabs(q - best_q0) <= HALF_WIN + 0.5) inl.push_back(pts[j]);
                }
                if (inl.size() < 60) { ok = false; break; }
                cv::fitLine(inl, ln, cv::DIST_L2, 0, 0.01, 0.01);
                double nvx = ln[0], nvy = ln[1], npx = ln[2], npy = ln[3];
                /* 保持法向与上一轮同向（fitLine 方向符号任意，否则 q 轴翻转导致带选出空集） */
                if ((-nvy) * nx + nvx * ny < 0.0) { nvx = -nvx; nvy = -nvy; }
                double snx = -nvy, sny = nvx;
                double qm = 0;
                for (size_t j = 0; j < inl.size(); j++)
                    qm += (inl[j].x - npx) * snx + (inl[j].y - npy) * sny;
                qm /= (double)inl.size();
                best_q0 = (npx * snx + npy * sny) + qm;
                double na = std::atan2(nvy, nvx) * 180.0 / CV_PI;
                if (na < 0) na += 180.0;
                if (na >= 180.0) na -= 180.0;
                best_a = na;
                ok = true;
            }
            if (!ok || inl.size() < 60) continue;

            vx = ln[0]; vy = ln[1]; x0 = ln[2]; y0 = ln[3];
            /* 法向量统一指向 +x（路面/车外侧），用于取右边界 */
            double snx = -vy, sny = vx;
            if (snx < 0) { snx = -snx; sny = -sny; }

            double pmin = 1e9, pmax = -1e9, qsum = 0;
            std::vector<double> qv;
            qv.reserve(inl.size());
            for (size_t j = 0; j < inl.size(); j++) {
                double dx = inl[j].x - x0, dy = inl[j].y - y0;
                double pr = dx * vx + dy * vy;
                double qr = dx * snx + dy * sny;
                if (pr < pmin) pmin = pr;
                if (pr > pmax) pmax = pr;
                qsum += qr;
                qv.push_back(qr);
            }
            std::sort(qv.begin(), qv.end());
            double q02 = qv[(size_t)((qv.size() - 1) * 0.025)];
            double qR  = qv[(size_t)((qv.size() - 1) * 0.975)];
            double qm  = qsum / (double)inl.size();
            W = qR - q02;
            L = pmax - pmin;
            /* 俯视定心：中心 = 右边界 − 线宽/2（半分辨率 px） */
            double halfw_half = 0.25 * (double)p.line_w * (double)p.fx / (double)p.cam_h;
            double qc = qR - halfw_half;
            x0 += (qc - qm) * snx;
            y0 += (qc - qm) * sny;
            area_in = (double)inl.size();
            fill = area_in / std::max(L * W, 1.0);
            if (fill > 1.0) fill = 1.0;
        } else {
            cv::Vec4f ln;
            cv::fitLine(pts, ln, cv::DIST_L2, 0, 0.01, 0.01);
            vx = ln[0]; vy = ln[1]; x0 = ln[2]; y0 = ln[3];
            double pmin = 1e9, pmax = -1e9, qmin = 1e9, qmax = -1e9;
            for (size_t j = 0; j < pts.size(); j++) {
                double dx = pts[j].x - x0, dy = pts[j].y - y0;
                double pr = dx * vx + dy * vy;
                double qr = -dx * vy + dy * vx;
                if (pr < pmin) pmin = pr;
                if (pr > pmax) pmax = pr;
                if (qr < qmin) qmin = qr;
                if (qr > qmax) qmax = qr;
            }
            L = pmax - pmin;
            W = qmax - qmin;
            fill = (double)area / std::max(L * W, 1.0);
            if (fill > 1.0) fill = 1.0;
        }

        double ang = std::atan2(std::fabs(vy), std::fabs(vx)) * 180.0 / CV_PI;
        if (ang > 90.0) ang = 180.0 - ang;
        if (W < (double)p.min_w || L < (double)p.min_len || ang < (double)p.min_ang) continue;

        double score = L * (0.5 + std::sin(ang * CV_PI / 180.0)) * (0.4 + 0.6 * fill);
        if (score > best_score) {
            best_score = score;
            bvx = vx; bvy = vy; bx0 = x0; by0 = y0; blen = L;
        }
    }
    if (best_score < 0) return false;

    /* 主方向统一朝下（图像 y 增大方向），端点顺序无关紧要 */
    if (bvy < 0) { bvx = -bvx; bvy = -bvy; }
    double half = blen * 0.5;
    double ax = bx0 - bvx * half, ay = by0 - bvy * half;
    double bx = bx0 + bvx * half, by = by0 + bvy * half;

    out->x1 = (int)std::lround(ax * k); out->y1 = (int)std::lround(ay * k);
    out->x2 = (int)std::lround(bx * k); out->y2 = (int)std::lround(by * k);
    out->yr = p.y_ref;
    /* 参考行交点：用全分辨率端点（x1,y1)-(x2,y2）与全分辨率 y_ref 求交，
     * 不能把半分辨率端点坐标直接和全分辨率 y_ref 混用（否则叠加图/UI 十字标会偏） */
    {
        const double fx1 = out->x1, fy1 = out->y1, fx2 = out->x2, fy2 = out->y2;

        if (std::fabs(fy2 - fy1) > 1e-3) {
            double xr = fx1 + ((double)p.y_ref - fy1) * (fx2 - fx1) / (fy2 - fy1);
            if (xr < 0) xr = 0;
            if (xr > (double)p.width - 1) xr = (double)p.width - 1;
            out->xr = (int)std::lround(xr);
        } else {
            out->xr = (int)std::lround(0.5 * (fx1 + fx2));
        }
    }
    out->score = (float)best_score;
    (void)sh;
    return true;
}

static VisionDet vision_detect_small(const cv::Mat &gray_small, const VisionParams &p)
{
    VisionDet det;
    if (gray_small.empty()) return det;

    const int sh = gray_small.rows;
    const int sw = gray_small.cols;
    const double k = (double)p.width / sw;          /* 半分辨率 → 原图坐标系数，正常为 2 */

    /* 优先：亮脊掩码连通域（对标线颜色/亮度敏感，抗车体/轮毂/阴影误检） */
    if (detect_mark_comp(gray_small, p, &det)) {
        double dist_m = 0, ang = 0;
        int n_ok = 0;
        if (!ground_distance(p, det, &dist_m, &ang, &n_ok)) {
            det.valid = false; det.ground_n = n_ok;
            return det;
        }
        det.valid = true;
        det.ground_dist_cm = (float)(dist_m * 100.0);
        det.margin_cm = (float)((dist_m - (double)p.cam_off) * 100.0);
        det.line_angle_deg = (float)ang;
        det.ground_n = n_ok;
        return det;
    }

    /* 回退：Canny + Hough（掩码无有效连通域时使用） */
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

    /* 3b. 标线亮度对比度加权：基础分前 16 条候选按“线中心比两侧亮多少”重打分 */
    size_t nk = cand.size() < 16 ? cand.size() : 16;
    for (size_t i = 0; i < nk; i++) {
        float ct = seg_ridge(gray_small, cand[i].second, ry0);
        float w = 0.15f + std::min(std::max(ct, 0.0f), 80.0f) / 80.0f;
        cand[i].first *= (double)w;
    }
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
    const bool nadir = (p.pitch_deg >= 88.0);
    if (nadir) {
        /* 俯视：画车身右侧参考竖线（X = cam_off 的地面投影列）与参考行 */
        double x_side = (double)p.cx + (double)p.cam_off * (double)p.fx / std::max(1e-6, (double)p.cam_h);
        int u_side = (int)std::lround(x_side);
        if (u_side >= 0 && u_side < img.cols)
            cv::line(img, cv::Point(u_side, 0), cv::Point(u_side, img.rows - 1),
                     cv::Scalar(255, 160, 0), 1);
        cv::line(img, cv::Point(0, p.y_ref), cv::Point(img.cols - 1, p.y_ref),
                 cv::Scalar(255, 160, 0), 1);
    } else {
        /* 地平线（灰）与参考行（蓝） */
        double th = (double)p.pitch_deg * CV_PI / 180.0;
        int v_h = (int)std::lround((double)p.cy - (double)p.fy * std::tan(th));
        cv::line(img, cv::Point(0, v_h), cv::Point(img.cols - 1, v_h),
                 cv::Scalar(160, 160, 160), 1);
        cv::line(img, cv::Point(0, p.y_ref), cv::Point(img.cols - 1, p.y_ref),
                 cv::Scalar(255, 160, 0), 1);
    }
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
    cv::putText(img, nadir ? "green=edge  blue=side ref & y_ref" : "green=edge  gray=horizon  blue=y_ref",
                cv::Point(12, img.rows - 12),
                cv::FONT_HERSHEY_SIMPLEX, 0.45, cv::Scalar(255, 255, 255), 1);
}

/* ------------------------------ 图片测试模式 ------------------------------ */

static int run_image(const char *in_path, const char *out_path,
                     const char *raw_path, const char *rep_path, const VisionParams &p)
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

    /* 工作分辨率图（后续叠加/导出均基于它） */
    cv::Mat work;
    if (img.cols != p.width || img.rows != p.height)
        cv::resize(img, work, cv::Size(p.width, p.height), 0, 0, cv::INTER_AREA);
    else
        work = img;

    if (out_path) {
        cv::Mat out = work.clone();
        vision_draw(out, det, p);
        if (cv::imwrite(out_path, out)) printf("[vision] overlay saved: %s\n", out_path);
        else fprintf(stderr, "[vision] imwrite failed: %s\n", out_path);
    }

    /* 320x240 RGB565 原图（供板端弹窗“板载图片测试”直接画到 LVGL canvas，叠加线由 UI 画） */
    if (raw_path) {
        cv::Mat small;
        cv::resize(work, small, cv::Size(p.width / 2, p.height / 2), 0, 0, cv::INTER_AREA);
        std::vector<uint16_t> buf((size_t)small.cols * (size_t)small.rows);
        for (int y = 0; y < small.rows; y++) {
            const cv::Vec3b *row = small.ptr<cv::Vec3b>(y);
            uint16_t *o = &buf[(size_t)y * (size_t)small.cols];
            for (int x = 0; x < small.cols; x++) {
                uint16_t r = (uint16_t)(row[x][2] >> 3);
                uint16_t g = (uint16_t)(row[x][1] >> 2);
                uint16_t b = (uint16_t)(row[x][0] >> 3);
                o[x] = (uint16_t)((r << 11) | (g << 5) | b);
            }
        }
        FILE *fr = fopen(raw_path, "wb");
        if (fr) {
            fwrite(buf.data(), 2, buf.size(), fr);
            fclose(fr);
        } else {
            fprintf(stderr, "[vision] raw565 open failed: %s\n", raw_path);
        }
    }

    /* 结果 key=value 文件（供 UI 解析显示） */
    if (rep_path) {
        FILE *fp = fopen(rep_path, "w");
        if (fp) {
            fprintf(fp, "valid=%d\n", det.valid ? 1 : 0);
            fprintf(fp, "margin_cm=%.2f\n", (double)det.margin_cm);
            fprintf(fp, "dist_cm=%.2f\n", (double)det.ground_dist_cm);
            fprintf(fp, "x1=%d\ny1=%d\nx2=%d\ny2=%d\nxr=%d\nyr=%d\n",
                    det.x1, det.y1, det.x2, det.y2, det.xr, det.yr);
            fprintf(fp, "score=%.1f\nproc_ms=%d\n", (double)det.score, proc);
            fclose(fp);
        } else {
            fprintf(stderr, "[vision] report open failed: %s\n", rep_path);
        }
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
    const char *image = NULL, *out = NULL, *raw565 = NULL, *report = NULL;
    VisionParams p;
    bool x0_set = false, yref_set = false, roiy0_set = false, minw_set = false;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--image") && i + 1 < argc)       image = argv[++i];
        else if (!strcmp(argv[i], "--out") && i + 1 < argc)    out = argv[++i];
        else if (!strcmp(argv[i], "--raw565") && i + 1 < argc) raw565 = argv[++i];
        else if (!strcmp(argv[i], "--report") && i + 1 < argc) report = argv[++i];
        else if (!strcmp(argv[i], "--linew") && i + 1 < argc)  p.line_w = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--k") && i + 1 < argc)      p.cm_per_px = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--x0") && i + 1 < argc)     { p.x0 = atoi(argv[++i]); x0_set = true; }
        else if (!strcmp(argv[i], "--yref") && i + 1 < argc)   { p.y_ref = atoi(argv[++i]); yref_set = true; }
        else if (!strcmp(argv[i], "--roiy0") && i + 1 < argc)  { p.roi_y0 = atoi(argv[++i]); roiy0_set = true; }
        else if (!strcmp(argv[i], "--minang") && i + 1 < argc) p.min_ang = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--minlen") && i + 1 < argc) p.min_len = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--minw") && i + 1 < argc)   { p.min_w = atoi(argv[++i]); minw_set = true; }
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
    if (getenv("VISION_X0"))    { p.x0        = atoi(getenv("VISION_X0"));    x0_set = true; }
    if (getenv("VISION_YREF"))  { p.y_ref     = atoi(getenv("VISION_YREF"));  yref_set = true; }
    if (getenv("VISION_ROIY0")) { p.roi_y0    = atoi(getenv("VISION_ROIY0")); roiy0_set = true; }
    if (getenv("VISION_FX"))    p.fx        = (float)atof(getenv("VISION_FX"));
    if (getenv("VISION_FY"))    p.fy        = (float)atof(getenv("VISION_FY"));
    if (getenv("VISION_H"))     p.cam_h     = (float)atof(getenv("VISION_H"));
    if (getenv("VISION_PITCH")) p.pitch_deg = (float)atof(getenv("VISION_PITCH"));
    if (getenv("VISION_OFF"))   p.cam_off   = (float)atof(getenv("VISION_OFF"));
    if (getenv("VISION_LINEW")) p.line_w   = (float)atof(getenv("VISION_LINEW"));

    /* 前倾侧视模式（pitch<88°）沿用旧默认 ROI/参考行/参考列，保证旧数据回归结果不变 */
    if (p.pitch_deg < 88.0) {
        if (!roiy0_set) p.roi_y0 = 96;
        if (!yref_set)  p.y_ref  = 384;
        if (!x0_set)    p.x0     = 96;
        if (!minw_set)  p.min_w  = 16;
    }

    if (image) return run_image(image, out, raw565, report, p);
    return run_service(p);
}
