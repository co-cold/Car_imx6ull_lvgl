#ifndef IPC_MEDIA_H
#define IPC_MEDIA_H

/*
 * ipc_media.h — 媒体 IPC 通信接口（D-Bus 客户端）
 *
 * 功能：通过 D-Bus 向 media_service 发送播放/停止/暂停命令。
 *       支持音乐播放完成回调 + 视频帧就绪回调。
 */

#include <stdint.h>

typedef void (*ipc_media_complete_cb_t)(void *user_data);
typedef void (*ipc_media_frame_cb_t)(uint32_t seq, uint32_t size, uint64_t timestamp,
                                     uint32_t width, uint32_t height, void *user_data);

int ipc_media_init(const char *bus_address,
                   int video_width, int video_height,
                   ipc_media_complete_cb_t complete_cb, void *complete_data,
                   ipc_media_frame_cb_t frame_cb, void *frame_data);

void ipc_media_deinit(void);

int ipc_media_play_music(const char *file_path);
int ipc_media_stop_music(void);
int ipc_media_pause_music(void);
int ipc_media_resume_music(void);
int ipc_media_seek(double position);
int ipc_media_get_position(double *position);
int ipc_media_get_duration(double *duration);
int ipc_media_get_state(int *state);

/* 合并查询：一次 D-Bus 调用返回 state + position + duration，减少延迟 */
int ipc_media_get_playback_info(int *state, double *position, double *duration);

int ipc_media_play_video(const char *file_path, uint32_t width, uint32_t height);
int ipc_media_stop_video(void);
int ipc_media_get_video_frame(uint8_t *dst, int max_size);

#endif