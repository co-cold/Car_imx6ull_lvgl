#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <signal.h>

#include "gui_guider.h"
#include "events_init.h"
#include "custom.h"

#include "ipc/ipc_camera.h"
#include "ipc/ipc_media.h"
#include "ipc/ipc_audio.h"
#include "ipc/ipc_base.h"
#include "ipc/lvgl_dbus_protocol.h"
#include "services/service_manager.h"
#include "dev/can_if.h"
#include <stdlib.h>

#define CUSTOM_MEM_TRACE_ENABLE 1
#include "ui/custom/custom_mem_trace.h"

lv_ui guider_ui;

#define DISP_BUF_SIZE (800 * 480)

int lvgl_init()
{
    lv_init();

    fbdev_init();

    static lv_color_t buf[2][DISP_BUF_SIZE];

    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf[0], buf[1], DISP_BUF_SIZE);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf   = &disp_buf;
    disp_drv.flush_cb   = fbdev_flush;
    disp_drv.hor_res    = 800;
    disp_drv.ver_res    = 480;
    lv_disp_drv_register(&disp_drv);

    evdev_init();
    static lv_indev_drv_t indev_drv_1;
    lv_indev_drv_init(&indev_drv_1);
    indev_drv_1.type = LV_INDEV_TYPE_POINTER;
    indev_drv_1.read_cb = evdev_read;
    lv_indev_drv_register(&indev_drv_1);
}

static volatile sig_atomic_t g_running = 1;

/* SIGTERM/SIGINT：置退出标志，主循环退出后统一走 svc_shutdown_all 回收子进程 */
static void term_handler(int sig)
{
    (void)sig;
    g_running = 0;
}

int main(int argc, char *argv[])
{
    /* 0. 程序自举（开机只需启动本程序，无需任何外部脚本）：
     *    a) 会话 D-Bus 不存在则自行拉起；b) can0 未 UP 则按 500k 拉起 */
    if (access("/tmp/lvgl-dbus-session", F_OK) != 0) {
        if (system("dbus-daemon --session --address=unix:path=/tmp/lvgl-dbus-session "
                   "--fork >/dev/null 2>&1") != 0)
            fprintf(stderr, "[main] dbus-daemon launch failed\n");
        usleep(300000);
    }
    can_if_ensure_up("can0", 500000);

    lvgl_init();

    mem_trace_init();

    /* SIGCHLD 交由 service_manager 统一处理（svc_register 内安装 handler），
       由 reap_children() 严谨记录回收，避免与 svc_shutdown_all 的 waitpid 冲突。 */

    /* SIGTERM/SIGINT 优雅退出：先让 service_manager 回收全部服务，不留僵尸 */
    signal(SIGTERM, term_handler);
    signal(SIGINT,  term_handler);

    /* 注册所有可用的服务元信息（不实际启动，由各 App UI 按需调用 svc_start） */
    svc_register("camera",  "./camera_service");
    svc_register("audio",   "./audio_service");
    svc_register("media",   "./media_service");
    svc_register("obd2",    "./obd2_service");
    svc_register("uwb",     "./uwb_service");
    svc_register("mpu6050", "./mpu6050_service");
    svc_register("vision",  "./vision_service");

    /* audio IPC 由 home 屏音量控制需要，全局初始化 */
    svc_start("audio");
    ipc_audio_init(PROTO_BUS_ADDRESS);

    /* 传感器服务常驻：UWB / MPU6050 / OBD2 随程序启动即开始采集（主程序持有一份引用），
     * 这样不进训练流程（例如只打开训练页「演示」弹窗）也能看到真实传感器数据，
     * 进入训练页时不用再等服务和传感器预热。 */
    svc_start("obd2");
    svc_start("uwb");
    svc_start("mpu6050");

    /* Initialize extra libraries (PNG, JPEG, etc.) */
    // lv_extra_init();
    // printf("LVGL extra libraries initialized\n");

    setup_ui(&guider_ui);
    events_init(&guider_ui);
    custom_init(&guider_ui);

    /* 事件循环：统一调用 ipc_base_dispatch_all，不再硬编码各模块 dispatch */
    while(g_running) {
        lv_timer_handler();
        ipc_base_dispatch_all(0);
        usleep(5000);
    }

    printf("[main] shutdown...\n");
    svc_shutdown_all();
    ipc_audio_deinit();
    return 0;
}

uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    if(start_ms == 0) {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms;
    now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    uint32_t time_ms = now_ms - start_ms;
    return time_ms;
}