#include "custom_cam.h"
#include "ipc/ipc_camera.h"
#include "ipc/lvgl_dbus_protocol.h"
#include "services/service_manager.h"
#include "gui_guider.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>



// 全局摄像头UI管理器
static camera_ui_t *cam_ui = NULL;

/* 采集分辨率：卡尺寸显示只用 176x144，但低分辨率下采集无法识别；
 * 改为 640x480 采集（camera_service 原生支持），显示时下采样到 canvas 尺寸 */
#define CAM_CAP_W 640
#define CAM_CAP_H 480

// 状态转字符串函数
const char* camera_ui_state_to_string(camera_ui_state_t state) {
    switch (state) {
        case CAMERA_UI_IDLE: return "IDLE";
        case CAMERA_UI_INITIALIZED: return "INITIALIZED";
        case CAMERA_UI_RUNNING: return "RUNNING";
        case CAMERA_UI_STOPPING: return "STOPPING";
        case CAMERA_UI_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

// LVGL显示更新定时器回调
static void camera_display_timer_cb(lv_timer_t *timer) {
    camera_ui_t *camera_ui = timer->user_data;
    
    if (!camera_ui) {
        return;
    }

    if (ipc_camera_get_frame_downscaled(camera_ui->display_buffer,
                                        camera_ui->width, camera_ui->height) == 0) {
        lv_obj_invalidate(camera_ui->display_canvas);
    }
}

// 初始化摄像头UI
camera_ui_t* camera_ui_init(lv_obj_t *display_canvas, const char *device, int width, int height, int fps) {
    printf("=== 初始化摄像头UI ===\n");
    
    if (!display_canvas) {
        printf("错误: Canvas 显示组件为空\n");
        return NULL;
    }
    
    // 如果已经有实例，先销毁
    if (cam_ui) {
        printf("警告: 摄像头UI已存在，先销毁旧的\n");
        camera_ui_deinit(cam_ui);
    }

    // 通过 service_manager 按需启动 camera_service（传分辨率）
    char w_str[8], h_str[8];
    snprintf(w_str, sizeof(w_str), "%d", CAM_CAP_W);
    snprintf(h_str, sizeof(h_str), "%d", CAM_CAP_H);
    if (svc_start_args("camera", w_str, h_str) != 0) {
        printf("错误: 无法启动 camera_service\n");
        return NULL;
    }

    // 初始化 IPC 连接
    if (ipc_camera_init(PROTO_BUS_ADDRESS, CAM_CAP_W, CAM_CAP_H, NULL, NULL) != 0) {
        printf("警告: IPC Camera 初始化失败，摄像头不可用\n");
    }
    
    // 创建摄像头UI结构
    camera_ui_t *camera_ui = malloc(sizeof(camera_ui_t));
    if (!camera_ui) {
        printf("错误: 分配摄像头UI结构失败\n");
        return NULL;
    }
    
    memset(camera_ui, 0, sizeof(camera_ui_t));
    camera_ui->state = CAMERA_UI_IDLE;
    
    // 计算缓冲区大小
    camera_ui->buffer_size = width * height * 2;
    camera_ui->width  = width;
    camera_ui->height = height;
    
    // 分配显示缓冲区
    camera_ui->display_buffer = malloc(camera_ui->buffer_size);
    if (!camera_ui->display_buffer) {
        printf("错误: 分配显示缓冲区失败\n");
        free(camera_ui);
        return NULL;
    }
    
    // 初始化为黑色
    memset(camera_ui->display_buffer, 0, camera_ui->buffer_size);
    
    // 初始显示黑色
    camera_ui->display_canvas = display_canvas;
    lv_obj_clear_flag(display_canvas, LV_OBJ_FLAG_HIDDEN);

    lv_canvas_set_buffer(display_canvas, camera_ui->display_buffer,
                         width, height, LV_IMG_CF_TRUE_COLOR);
    
    // 创建显示更新定时器
    camera_ui->update_timer = lv_timer_create(camera_display_timer_cb, 30, camera_ui); 
    
    camera_ui->state = CAMERA_UI_INITIALIZED;
    cam_ui = camera_ui;  // 保存全局实例
    
    printf("摄像头UI初始化完成，状态=%s\n", camera_ui_state_to_string(camera_ui->state));
    printf("Canvas 地址: %p, 缓冲区地址: %p\n", 
           (void*)display_canvas, (void*)camera_ui->display_buffer);
    
    return camera_ui;
}

// 反初始化摄像头UI
void camera_ui_deinit(camera_ui_t *camera_ui) {
    printf("=== 反初始化摄像头UI ===\n");
    
    // 如果传入NULL，使用全局实例
    if (camera_ui == NULL) {
        camera_ui = cam_ui;
        printf("使用全局实例: cam_ui=%p\n", (void*)camera_ui);
    }
    
    if (!camera_ui) {
        printf("警告: 摄像头UI为空，无需反初始化\n");
        return;
    }
    
    printf("当前状态: %s\n", camera_ui_state_to_string(camera_ui->state));
    
    // 1. 先删除定时器，避免回调使用已释放的内存
    if (camera_ui->update_timer) {
        lv_timer_del(camera_ui->update_timer);
        camera_ui->update_timer = NULL;
        printf("已删除LVGL定时器\n");
    }
    
    // 2. 停止摄像头（通过 IPC）
    if (camera_ui->state == CAMERA_UI_RUNNING) {
        printf("摄像头正在运行，先停止\n");
        camera_ui_stop(camera_ui);
    }
    
    // 3. 先隐藏canvas，避免后续LVGL刷新访问已释放的缓冲区
    if (camera_ui->display_canvas) {
        lv_obj_add_flag(camera_ui->display_canvas, LV_OBJ_FLAG_HIDDEN);
        printf("已隐藏canvas\n");
    }

    // 4. 释放缓冲区（必须在隐藏canvas之后）
    if (camera_ui->display_buffer) {
        free(camera_ui->display_buffer);
        camera_ui->display_buffer = NULL;
    }
    
    // 5. 清空canvas引用
    camera_ui->display_canvas = NULL;

    // 6. 记录状态（free前必须保存）
    camera_ui_state_t old_state = camera_ui->state;

    if (cam_ui == camera_ui) {
        cam_ui = NULL;
        printf("已清除全局变量cam_ui\n");
    }

    free(camera_ui);

    // 7. IPC 反初始化
    ipc_camera_deinit();

    // 8. 通过 service_manager 关闭 camera_service
    svc_stop("camera");

    printf("摄像头UI反初始化完成 (状态=%s)\n",
           camera_ui_state_to_string(old_state));
}

// 启动摄像头UI
int camera_ui_start(camera_ui_t *camera_ui) {
    printf("=== 启动摄像头UI ===\n");
    
    // 如果传入NULL，使用全局实例
    if (camera_ui == NULL) {
        camera_ui = cam_ui;
        printf("使用全局实例: cam_ui=%p\n", (void*)camera_ui);
    }
    
    if (!camera_ui) {
        printf("错误: 摄像头UI为空\n");
        return -1;
    }
    
    if (camera_ui->state != CAMERA_UI_INITIALIZED && camera_ui->state != CAMERA_UI_STOPPING) {
        printf("错误: 状态不正确，当前状态=%s，期望状态=INITIALIZED或STOPPING\n", 
               camera_ui_state_to_string(camera_ui->state));
        return -1;
    }
    
    // 启动摄像头（通过 IPC）
    if (ipc_camera_start() < 0) {
        printf("错误: 启动摄像头失败（camera_service 可能还在初始化），保持 INITIALIZED 以便重试\n");
        // 回到 INITIALIZED 而不是 ERROR：camera_service V4L2 初始化需 2s+，
        // 演示弹窗/训练可能先于其就绪调用 start，允许后续重试
        camera_ui->state = CAMERA_UI_INITIALIZED;
        return -1;
    }
    
    camera_ui->state = CAMERA_UI_RUNNING;
    /* 摄像头开始出帧 → 拉起 CAM 车边距识别服务（OpenCV）；停止时同步停 */
    svc_start("vision");
    printf("摄像头UI已启动，状态=%s\n", camera_ui_state_to_string(camera_ui->state));
    
    return 0;
}

// 停止摄像头UI
int camera_ui_stop(camera_ui_t *camera_ui) {
    printf("=== 停止摄像头UI ===\n");
    
    // 如果传入NULL，使用全局实例
    if (camera_ui == NULL) {
        camera_ui = cam_ui;
        printf("使用全局实例: cam_ui=%p\n", (void*)camera_ui);
    }
    
    if (!camera_ui) {
        printf("错误: 摄像头UI为空\n");
        return -1;
    }
    
    if (camera_ui->state != CAMERA_UI_RUNNING) {
        printf("警告: 摄像头未在运行，状态=%s\n", camera_ui_state_to_string(camera_ui->state));
        return 0;
    }
    
    // 停止摄像头（通过 IPC）
    if (ipc_camera_stop() < 0) {
        printf("错误: 停止摄像头失败\n");
        camera_ui->state = CAMERA_UI_ERROR;
        return -1;
    }
    
    camera_ui->state = CAMERA_UI_STOPPING;
    svc_stop("vision");     /* 停止识别服务（省 CPU） */
    printf("摄像头UI已停止，状态=%s\n", camera_ui_state_to_string(camera_ui->state));
    
    return 0;
}

// 获取摄像头状态
camera_ui_state_t camera_ui_get_state(camera_ui_t *camera_ui) {
    return camera_ui ? camera_ui->state : CAMERA_UI_IDLE;
}