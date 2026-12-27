/*
 * mpu6050_drv.c — MPU6050 六轴传感器驱动实现
 *
 * 读取模式（自动选择）：
 *   1. I2C 直读（首选）：/dev/i2c-0 上 I2C_RDWR 一次突发读 0x3B 起 14 字节，约 3ms/帧
 *      （内核 inv-mpu6050-i2c 驱动已绑定 0x68，初始化时先 unbind 再自行配置寄存器；
 *       它的 IIO sysfs 单属性读实测 100~200ms，6 个属性一帧要 1 秒多，根本没法做姿态滤波）
 *   2. IIO sysfs（兜底）：/sys/bus/iio/.../in_*_raw，量程按 in_accel_scale/in_anglvel_scale
 * 启动静止零偏标定 + 互补滤波（真实物理单位 m/s²、°/s）+ 驾驶行为检测（急刹/急加速/转向）
 */
#include "mpu6050_drv.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <math.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#define MPU6050_I2C_ADDR  0x68


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ========== 时间工具 ==========

static uint64_t mpu6050_get_time_us(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000000ULL + (uint64_t)tv.tv_usec;
}

static uint32_t mpu6050_get_time_ms(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint32_t)(tv.tv_sec * 1000ULL + tv.tv_usec / 1000);
}

// ========== I2C 直读（i2c-dev I2C_RDWR） ==========

static int mpu_i2c_read(int fd, uint8_t reg, uint8_t *buf, int n)
{
    struct i2c_msg msgs[2];
    memset(msgs, 0, sizeof(msgs));
    msgs[0].addr  = MPU6050_I2C_ADDR;
    msgs[0].flags = 0;
    msgs[0].len   = 1;
    msgs[0].buf   = &reg;
    msgs[1].addr  = MPU6050_I2C_ADDR;
    msgs[1].flags = I2C_M_RD;
    msgs[1].len   = (uint16_t)n;
    msgs[1].buf   = buf;
    struct i2c_rdwr_ioctl_data d;
    d.msgs  = msgs;
    d.nmsgs = 2;
    return ioctl(fd, I2C_RDWR, &d) == 2 ? 0 : -1;
}

static int mpu_i2c_write(int fd, uint8_t reg, uint8_t val)
{
    uint8_t b[2] = { reg, val };
    struct i2c_msg m;
    memset(&m, 0, sizeof(m));
    m.addr  = MPU6050_I2C_ADDR;
    m.flags = 0;
    m.len   = 2;
    m.buf   = b;
    struct i2c_rdwr_ioctl_data d;
    d.msgs  = &m;
    d.nmsgs = 1;
    return ioctl(fd, I2C_RDWR, &d) == 1 ? 0 : -1;
}

/* 解除内核 inv-mpu6050-i2c 驱动绑定：内核驱动会按自己的电源管理回写 PWR_MGMT_1/2
 * （实测把陀螺仪置为 standby，读出来全是 0），用户态直读前必须先让它放手。 */
static void mpu_unbind_kernel_driver(void)
{
    static const char *names[] = { "inv-mpu6050-i2c", "inv-mpu6050", "mpu6050" };
    for (int i = 0; i < 3; i++) {
        char path[128];
        snprintf(path, sizeof(path), "/sys/bus/i2c/drivers/%s/unbind", names[i]);
        int f = open(path, O_WRONLY);
        if (f < 0) continue;
        ssize_t w = write(f, "0-0068", 6);
        close(f);
        if (w == 6) {
            printf("[mpu6050_drv] unbound kernel driver %s from 0-0068\n", names[i]);
            return;
        }
    }
}

/* I2C 模式芯片初始化：复位 → 唤醒六轴 → 100Hz 采样 / DLPF → 量程 → 回读换算系数 */
static int mpu6050_chip_init_i2c(mpu6050_drv_t *drv)
{
    int fd = drv->fd;
    uint8_t who = 0;
    if (mpu_i2c_read(fd, 0x75, &who, 1) != 0) {
        fprintf(stderr, "[mpu6050_drv] WHO_AM_I read failed at %s\n", drv->device);
        return -1;
    }

    mpu_unbind_kernel_driver();
    usleep(20000);

    mpu_i2c_write(fd, 0x6B, 0x80);      /* PWR_MGMT_1: DEVICE_RESET */
    usleep(50000);
    mpu_i2c_write(fd, 0x6B, 0x01);      /* 唤醒，CLKSEL=PLL(X gyro) */
    mpu_i2c_write(fd, 0x6C, 0x00);      /* PWR_MGMT_2: 六轴全部工作（不待机） */
    mpu_i2c_write(fd, 0x19, 0x09);      /* SMPLRT_DIV: 1kHz/(1+9) = 100Hz */
    mpu_i2c_write(fd, 0x1A, 0x03);      /* CONFIG: DLPF ~44Hz */
    mpu_i2c_write(fd, 0x1B, 0x18);      /* GYRO_CONFIG: ±2000°/s (16.4 LSB/(°/s)) */
    mpu_i2c_write(fd, 0x1C, 0x00);      /* ACCEL_CONFIG: ±2g (16384 LSB/g) */
    usleep(30000);

    /* 回读量程配置 → 换算系数（寄存器是什么档就按什么档算） */
    uint8_t gc = 0x18, ac = 0x00, pwr = 0, pwr2 = 0xff;
    mpu_i2c_read(fd, 0x1B, &gc, 1);
    mpu_i2c_read(fd, 0x1C, &ac, 1);
    mpu_i2c_read(fd, 0x6B, &pwr, 1);
    mpu_i2c_read(fd, 0x6C, &pwr2, 1);
    static const float g_lsb[4] = { 131.0f, 65.5f, 32.8f, 16.4f };        /* LSB/(°/s) */
    static const float a_lsb[4] = { 16384.0f, 8192.0f, 4096.0f, 2048.0f }; /* LSB/g */
    int gi = (gc >> 3) & 0x03, ai = (ac >> 3) & 0x03;
    drv->gyro_lsb_to_dps  = 1.0f / g_lsb[gi];
    drv->accel_lsb_to_mss = 9.80665f / a_lsb[ai];
    printf("[mpu6050_drv] direct I2C at %s: WHO_AM_I=0x%02X GYRO_CONFIG=0x%02X ACCEL_CONFIG=0x%02X "
           "PWR1=0x%02X PWR2=0x%02X\n",
           drv->device, who, gc, ac, pwr, pwr2);
    return 0;
}

// ========== 原始数据读取 ==========

static int mpu6050_read_raw(mpu6050_drv_t *drv, mpu6050_raw_t *raw)
{
    if (drv->dev_num >= 0) {
        static const char *attrs[6] = {
            "in_accel_x_raw",  "in_accel_y_raw",  "in_accel_z_raw",
            "in_anglvel_x_raw","in_anglvel_y_raw","in_anglvel_z_raw"
        };
        int16_t *dst[6] = { &raw->ax, &raw->ay, &raw->az,
                            &raw->gx, &raw->gy, &raw->gz };
        char path[256], val[32];

        for (int i = 0; i < 6; i++) {
            snprintf(path, sizeof(path),
                "/sys/bus/iio/devices/iio:device%d/%s",
                drv->dev_num, attrs[i]);
            int fd = open(path, O_RDONLY);
            if (fd < 0) { drv->err_count++; return -1; }
            int n = read(fd, val, sizeof(val) - 1);
            close(fd);
            if (n <= 0) { drv->err_count++; return -1; }
            val[n] = '\0';
            *dst[i] = (int16_t)atoi(val);
        }
        return 0;
    }

    /* I2C 直读：一次突发读 0x3B 起 14 字节（AX..AZ, TEMP, GX..GZ），大端有符号 */
    uint8_t b[14];
    if (mpu_i2c_read(drv->fd, 0x3B, b, 14) != 0) {
        drv->err_count++;
        return -1;
    }
    raw->ax = (int16_t)((b[0] << 8) | b[1]);
    raw->ay = (int16_t)((b[2] << 8) | b[3]);
    raw->az = (int16_t)((b[4] << 8) | b[5]);
    raw->gx = (int16_t)((b[8] << 8) | b[9]);
    raw->gy = (int16_t)((b[10] << 8) | b[11]);
    raw->gz = (int16_t)((b[12] << 8) | b[13]);
    return 0;
}

// ========== 标定和单位换算 ==========

/* 读 sysfs 浮点属性（不存在/非法返回默认值） */
static float mpu6050_read_sysfs_float(int dev_num, const char *attr, float def)
{
    char path[256], buf[64];
    snprintf(path, sizeof(path), "/sys/bus/iio/devices/iio:device%d/%s", dev_num, attr);
    FILE *f = fopen(path, "r");
    if (!f) return def;
    float v = def;
    if (!fgets(buf, sizeof(buf), f) || sscanf(buf, "%f", &v) != 1)
        v = def;
    fclose(f);
    return v;
}

static void mpu6050_convert_units(mpu6050_drv_t *drv, mpu6050_raw_t *raw, Mpu6050_Data_t *data)
{
    /* 真实物理单位：m/s² 与 °/s（由 init 时的量程系数决定，不再假定 ±2g/±250dps） */
    float ax = (float)(raw->ax - drv->ax_offset) * drv->accel_lsb_to_mss;
    float ay = (float)(raw->ay - drv->ay_offset) * drv->accel_lsb_to_mss;
    float az = (float)(raw->az - drv->az_offset) * drv->accel_lsb_to_mss;
    data->ax_mss = ax;
    data->ay_mss = ay;
    data->az_mss = az;

    /* 陀螺仪先扣零偏（浮点，避免 1 LSB 取整误差）再换算 */
    data->gx_dps = ((float)raw->gx - drv->gx_bias) * drv->gyro_lsb_to_dps;
    data->gy_dps = ((float)raw->gy - drv->gy_bias) * drv->gyro_lsb_to_dps;
    data->gz_dps = ((float)raw->gz - drv->gz_bias) * drv->gyro_lsb_to_dps;

    data->acc_mag  = sqrtf(data->ax_mss * data->ax_mss +
                           data->ay_mss * data->ay_mss +
                           data->az_mss * data->az_mss);
    data->gyro_mag = sqrtf(data->gx_dps * data->gx_dps +
                           data->gy_dps * data->gy_dps +
                           data->gz_dps * data->gz_dps);
}

// ========== 互补滤波（俯仰/翻滚角） ==========

static void mpu6050_complementary_filter(mpu6050_drv_t *drv, Mpu6050_Data_t *data, double dt_s)
{
    /* 标准姿态定义：
     *   roll  (横滚，绕 X 轴)  = atan2(ay, az)                   陀螺仪用 gx
     *   pitch (俯仰/坡度，绕 Y 轴) = atan2(-ax, sqrt(ay² + az²))  陀螺仪用 gy
     * 上电静止姿态作为 0° 基准（车放平 = 0°） */
    float pitch_acc = atan2f(-data->ax_mss,
                             sqrtf(data->ay_mss * data->ay_mss + data->az_mss * data->az_mss))
                      * 57.29578f - drv->pitch_zero;
    float roll_acc  = atan2f(data->ay_mss, data->az_mss) * 57.29578f - drv->roll_zero;

    if (drv->last_update_us == 0) {
        drv->smooth_pitch = pitch_acc;
        drv->smooth_roll  = roll_acc;
    } else {
        /* 采样间隔异常（首帧/卡顿）时限幅，避免陀螺积分一步跳飞 */
        if (dt_s <= 0.0 || dt_s > 0.25) dt_s = 0.02;
        /* 一阶互补滤波：时间常数 tau=0.30s → alpha = tau/(tau+dt)，采样率变化时特性一致 */
        const float tau = 0.30f;
        float alpha = tau / (tau + (float)dt_s);
        drv->smooth_pitch = alpha * (drv->smooth_pitch + data->gy_dps * (float)dt_s)
                          + (1.0f - alpha) * pitch_acc;
        drv->smooth_roll  = alpha * (drv->smooth_roll + data->gx_dps * (float)dt_s)
                          + (1.0f - alpha) * roll_acc;
    }

    if (drv->smooth_pitch >  89.0f) drv->smooth_pitch =  89.0f;
    if (drv->smooth_pitch < -89.0f) drv->smooth_pitch = -89.0f;
    if (drv->smooth_roll  >  89.0f) drv->smooth_roll  =  89.0f;
    if (drv->smooth_roll  < -89.0f) drv->smooth_roll  = -89.0f;

    data->pitch_deg = drv->smooth_pitch;
    data->roll_deg  = drv->smooth_roll;
}

// ========== 驾驶行为检测（急刹/急加速/转向） ==========

static mpu6050_behavior_t mpu6050_detect_behavior(mpu6050_drv_t *drv, Mpu6050_Data_t *data)
{
    uint32_t now_ms = mpu6050_get_time_ms();

    if (data->ax_mss < -3.0f) {
        if (drv->last_behavior != MPU6050_BEHAVIOR_EMERGENCY_BRAKE) {
            drv->last_behavior    = MPU6050_BEHAVIOR_EMERGENCY_BRAKE;
            drv->behavior_start_ms = now_ms;
        } else if (now_ms - drv->behavior_start_ms >= 200) {
            return MPU6050_BEHAVIOR_EMERGENCY_BRAKE;
        }
    } else if (data->ax_mss > 2.5f) {
        if (drv->last_behavior != MPU6050_BEHAVIOR_RAPID_ACCEL) {
            drv->last_behavior    = MPU6050_BEHAVIOR_RAPID_ACCEL;
            drv->behavior_start_ms = now_ms;
        } else if (now_ms - drv->behavior_start_ms >= 200) {
            return MPU6050_BEHAVIOR_RAPID_ACCEL;
        }
    } else if (fabsf(data->gz_dps) > 30.0f) {
        if (drv->last_behavior != MPU6050_BEHAVIOR_SHARP_TURN) {
            drv->last_behavior    = MPU6050_BEHAVIOR_SHARP_TURN;
            drv->behavior_start_ms = now_ms;
        } else if (now_ms - drv->behavior_start_ms >= 300) {
            return MPU6050_BEHAVIOR_SHARP_TURN;
        }
    } else {
        drv->last_behavior = MPU6050_BEHAVIOR_NONE;
    }

    return MPU6050_BEHAVIOR_NONE;
}

// ========== 传感器采集线程 ==========

static void *mpu6050_rx_thread(void *arg)
{
    mpu6050_drv_t *drv = (mpu6050_drv_t *)arg;

    /* 启动静止标定：MPU6050 陀螺仪零偏可达 ±20°/s（克隆片更大），不标定姿态会一直漂。
     * 取 CAL_SAMPLES 帧平均作为零偏，并把此时静止姿态记为 0° 基准。 */
    enum { CAL_SAMPLES = 100 };
    double sgx = 0, sgy = 0, sgz = 0, sax = 0, say = 0, saz = 0;
    int cal_n = 0;

    while (drv->running) {
        mpu6050_raw_t raw;
        if (mpu6050_read_raw(drv, &raw) != 0) {
            usleep(5000);
            continue;
        }

        if (!drv->calibrated) {
            sgx += raw.gx; sgy += raw.gy; sgz += raw.gz;
            sax += raw.ax; say += raw.ay; saz += raw.az;
            if (++cal_n >= CAL_SAMPLES) {
                drv->gx_bias = (float)(sgx / cal_n);
                drv->gy_bias = (float)(sgy / cal_n);
                drv->gz_bias = (float)(sgz / cal_n);
                float axm = (float)(sax / cal_n) * drv->accel_lsb_to_mss;
                float aym = (float)(say / cal_n) * drv->accel_lsb_to_mss;
                float azm = (float)(saz / cal_n) * drv->accel_lsb_to_mss;
                drv->pitch_zero = atan2f(-axm, sqrtf(aym * aym + azm * azm)) * 57.29578f;
                drv->roll_zero  = atan2f(aym, azm) * 57.29578f;
                drv->calibrated = true;
                printf("[mpu6050_drv] calibrated: gyro bias=(%.1f, %.1f, %.1f) LSB = (%.2f, %.2f, %.2f) deg/s, "
                       "zero pitch=%.2f roll=%.2f deg, scale acc=%.6f m/s2/LSB gyro=%.5f deg/s/LSB\n",
                       drv->gx_bias, drv->gy_bias, drv->gz_bias,
                       drv->gx_bias * drv->gyro_lsb_to_dps, drv->gy_bias * drv->gyro_lsb_to_dps,
                       drv->gz_bias * drv->gyro_lsb_to_dps,
                       drv->pitch_zero, drv->roll_zero,
                       drv->accel_lsb_to_mss, drv->gyro_lsb_to_dps);
            }
            usleep(10000);
            continue;
        }

        uint64_t now_us = mpu6050_get_time_us();

        Mpu6050_Data_t data;
        memset(&data, 0, sizeof(data));

        data.ax_raw = raw.ax;
        data.ay_raw = raw.ay;
        data.az_raw = raw.az;
        data.gx_raw = raw.gx;
        data.gy_raw = raw.gy;
        data.gz_raw = raw.gz;

        mpu6050_convert_units(drv, &raw, &data);

        double dt_s = 0.0;
        if (drv->last_update_us > 0)
            dt_s = (double)(now_us - drv->last_update_us) / 1000000.0;

        mpu6050_complementary_filter(drv, &data, dt_s);
        data.behavior = mpu6050_detect_behavior(drv, &data);

        pthread_mutex_lock(&drv->data_mutex);
        drv->data = data;
        drv->last_update_us = now_us;
        drv->data_ready = true;
        pthread_mutex_unlock(&drv->data_mutex);

        drv->rx_count++;

        usleep(10000);
    }
    return NULL;
}

// ========== 公共 API（初始化、数据读取、反初始化、自动检测） ==========

int mpu6050_drv_init(mpu6050_drv_t *drv, const char *device)
{
    if (!drv || !device) return -1;

    memset(drv, 0, sizeof(*drv));
    strncpy(drv->device, device, sizeof(drv->device) - 1);
    drv->dev_num = -1;
    drv->fd      = -1;

    if (strncmp(device, "/dev/iio:device", 15) == 0) {
        sscanf(device, "/dev/iio:device%d", &drv->dev_num);
        printf("[mpu6050_drv] IIO sysfs mode, iio:device%d\n", drv->dev_num);
    } else {
        drv->fd = open(device, O_RDWR);
        if (drv->fd < 0) {
            fprintf(stderr, "[mpu6050_drv] open %s failed: %s\n",
                    device, strerror(errno));
            return -1;
        }
    }

    drv->ax_offset = 0;
    drv->ay_offset = 0;
    drv->az_offset = 0;
    drv->gx_offset = 0;
    drv->gy_offset = 0;
    drv->gz_offset = 0;

    drv->accel_sensitivity = 16384;
    drv->gyro_sensitivity  = 131.0f;

    /* 量程换算：
     *   - IIO sysfs 模式：从 sysfs scale 属性读取（内核驱动按实际配置量程给出），
     *     实测板子 in_anglvel_scale=0.001064724 rad/s/LSB 即 16.4 LSB/(°/s)（±2000dps 档），
     *     按 131 算会把角速度放大 8 倍、姿态狂漂。
     *   - I2C 直读模式：mpu6050_chip_init_i2c() 配好寄存器后回读量程算出系数。 */
    if (drv->dev_num >= 0) {
        float a_scale = mpu6050_read_sysfs_float(drv->dev_num, "in_accel_scale", 0.0f);
        float g_scale = mpu6050_read_sysfs_float(drv->dev_num, "in_anglvel_scale", 0.0f);
        if (a_scale <= 0.0f) a_scale = 9.80665f / 16384.0f;   /* 兜底：±2g → m/s² */
        if (g_scale <= 0.0f) g_scale = 0.001064724f;          /* 兜底：±2000dps rad/s → °/s */
        drv->accel_lsb_to_mss = a_scale;                       /* m/s² per LSB */
        drv->gyro_lsb_to_dps  = g_scale * 57.29578f;           /* °/s per LSB */
    } else {
        if (mpu6050_chip_init_i2c(drv) != 0) {
            close(drv->fd);
            drv->fd = -1;
            return -1;
        }
    }
    printf("[mpu6050_drv] unit scale: accel %.6f m/s2/LSB, gyro %.5f deg/s/LSB (%s mode)\n",
           drv->accel_lsb_to_mss, drv->gyro_lsb_to_dps,
           drv->dev_num >= 0 ? "IIO" : "I2C");

    pthread_mutex_init(&drv->data_mutex, NULL);
    drv->running = true;
    drv->state   = MPU6050_STATE_RUNNING;

    if (pthread_create(&drv->rx_tid, NULL, mpu6050_rx_thread, drv) != 0) {
        fprintf(stderr, "[mpu6050_drv] pthread_create rx failed\n");
        drv->running = false;
        close(drv->fd);
        return -1;
    }

    printf("[mpu6050_drv] initialized, device=%s\n", device);
    return 0;
}

int mpu6050_drv_get_data(mpu6050_drv_t *drv, Mpu6050_Data_t *data)
{
    if (!drv || !data) return -1;
    pthread_mutex_lock(&drv->data_mutex);
    if (!drv->data_ready) { pthread_mutex_unlock(&drv->data_mutex); return -1; }
    *data = drv->data;
    pthread_mutex_unlock(&drv->data_mutex);
    return 0;
}

void mpu6050_drv_deinit(mpu6050_drv_t *drv)
{
    if (!drv) return;
    drv->running = false;
    if (drv->rx_tid) {
        pthread_join(drv->rx_tid, NULL);
        drv->rx_tid = 0;
    }
    if (drv->fd >= 0) {
        close(drv->fd);
        drv->fd = -1;
    }
    pthread_mutex_destroy(&drv->data_mutex);
    printf("[mpu6050_drv] deinitialized, rx=%u err=%u\n", drv->rx_count, drv->err_count);
}

int mpu6050_drv_autodetect(char *device_out, size_t size)
{
    if (!device_out || size == 0) return -1;

    /* 1. 首选 /dev/i2c-0 直读：I2C_RDWR 突发读 14 字节约 3ms/帧（~50Hz）；
     *    IIO sysfs 逐属性读实测每帧要 1 秒多（6 个属性 × 100~200ms），只能做兜底。 */
    if (access("/dev/i2c-0", R_OK | W_OK) == 0) {
        int fd = open("/dev/i2c-0", O_RDWR);
        if (fd >= 0) {
            uint8_t who = 0;
            int ok = (mpu_i2c_read(fd, 0x75, &who, 1) == 0);
            close(fd);
            if (ok) {
                snprintf(device_out, size, "/dev/i2c-0");
                printf("[mpu6050_drv] autodetect: MPU6050 at /dev/i2c-0 (direct I2C, WHO_AM_I=0x%02X)\n", who);
                return 0;
            }
        }
        printf("[mpu6050_drv] autodetect: /dev/i2c-0 probe failed, fallback to IIO\n");
    }

    /* 2. 兜底：IIO sysfs 子系统 */
    for (int i = 0; i < 10; i++) {
        char path[128];
        snprintf(path, sizeof(path),
                 "/sys/bus/iio/devices/iio:device%d/name", i);
        FILE *f = fopen(path, "r");
        if (!f) continue;
        char buf[64];
        if (!fgets(buf, sizeof(buf), f)) { fclose(f); continue; }
        fclose(f);
        if (strstr(buf, "mpu") || strstr(buf, "MPU")) {
            snprintf(device_out, size, "/dev/iio:device%d", i);
            printf("[mpu6050_drv] autodetect: found MPU6050 at iio:device%d (slow sysfs fallback)\n", i);
            return 0;
        }
    }

    /* 3. 兜底：野火 I2C 字符设备（旧版内核） */
    if (access("/dev/I2C1_mpu6050", F_OK) == 0) {
        snprintf(device_out, size, "/dev/I2C1_mpu6050");
        printf("[mpu6050_drv] autodetect: using /dev/I2C1_mpu6050\n");
        return 0;
    }

    fprintf(stderr, "[mpu6050_drv] autodetect: no MPU6050 found\n");
    return -1;
}