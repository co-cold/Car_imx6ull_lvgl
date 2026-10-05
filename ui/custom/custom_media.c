#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <errno.h>
#include <unistd.h>
#include "custom_media.h"
#include "ipc_media.h"
#include "playlist.h"
#include "media_metadata.h"
#include "custom_font.h"
#include "lvgl.h"
#include "gui_guider.h"
#include "ipc_audio.h"
#include "ipc/lvgl_dbus_protocol.h"
#include "services/service_manager.h"

static MediaContext g_media_ctx = {0};
static bool g_deinitialized = false;

// 前向声明
static void progress_update_callback(lv_timer_t *timer);

/**
 * @brief 获取全局媒体上下文
 */
MediaContext* custom_media_get_context(void) {
    return &g_media_ctx;
}

static void on_playback_complete(void *user_data)
{
    MediaContext *ctx = (MediaContext *)user_data;
    if (ctx && !ctx->is_deinitializing) {
        ctx->playback_just_finished = true;
        LOGD("on_playback_complete: 收到播放完成信号\n");
    }
}

/**
 * @brief 初始化媒体播放核心模块
 */
void custom_media_init(lv_ui *ui) {
    MediaContext *ctx = custom_media_get_context();
    if (!ui) return;
    ctx->ui = ui;
    g_deinitialized = false;
    LOGD("custom_media_init: ui=%p\n", ctx->ui);

    /* 通过 service_manager 按需启动 media_service */
    if (svc_start("media") != 0) {
        fprintf(stderr, "[custom_media] Failed to start media_service\n");
    }

    if (ipc_media_init(PROTO_BUS_ADDRESS,
            VIDEO_WIDTH, VIDEO_HEIGHT,
            on_playback_complete, ctx,
            NULL, NULL) == 0) {
        LOGD("custom_media_init: IPC Media init OK\n");
    } else {
        fprintf(stderr, "[custom_media] IPC Media init failed\n");
    }

    if (!ctx->audio_playlist) {
        ctx->audio_playlist = playlist_create(PLAYLIST_TYPE_AUDIO, MAX_SONGS);
        LOGD("custom_media_init: 创建音频播放列表\n");
    }

    if (!ctx->video_playlist) {
        ctx->video_playlist = playlist_create(PLAYLIST_TYPE_VIDEO, MAX_VIDEOS);
        LOGD("custom_media_init: 创建视频播放列表\n");
    }

    if (!ctx->progress_timer) {
        ctx->progress_timer = lv_timer_create(progress_update_callback, 500, NULL);
        lv_timer_pause(ctx->progress_timer);
        LOGD("custom_media_init: 创建进度更新定时器\n");
    }

    ctx->playback_just_finished = false;
    ctx->last_pos = 0.0;
    ctx->is_deinitializing = false;

    LOGD("custom_media_init: 初始化完成\n");
}

/**
 * @brief 进度更新定时器回调
 */
static void progress_update_callback(lv_timer_t *timer) {
    MediaContext *ctx = custom_media_get_context();

    if (!ctx->ui) return;
    if (ctx->is_deinitializing) return;

    int play_mode = custom_media_get_play_mode();
    if (play_mode == 1) return;

    int state = 0;
    double pos = 0.0, duration = 0.0;
    ipc_media_get_state(&state);
    ipc_media_get_position(&pos);
    ipc_media_get_duration(&duration);

    if (state != 1) return;

    char pos_str[16];
    custom_media_format_duration((int64_t)(pos * 1000), pos_str, sizeof(pos_str));
    if (ctx->ui->screen_music_label_progressTime) {
        lv_label_set_text(ctx->ui->screen_music_label_progressTime, pos_str);
    }

    char dur_str[16];
    custom_media_format_duration((int64_t)(duration * 1000), dur_str, sizeof(dur_str));
    if (ctx->ui->screen_music_label_endTime) {
        lv_label_set_text(ctx->ui->screen_music_label_endTime, dur_str);
    }

    if (duration > 0) {
        int progress = (int)((pos / duration) * 100);
        if (ctx->ui->screen_music_slider_progressTime) {
            lv_slider_set_value(ctx->ui->screen_music_slider_progressTime, progress, LV_ANIM_OFF);
        }
    }

    custom_media_update_lyric_index(pos);

    if (ctx->playback_just_finished && state == 0) {
        ctx->playback_just_finished = false;
        LOGD("progress_update_callback: 播放完成，播放下一首\n");
        custom_media_play_next();
        custom_media_update_ui_display();
    }

    ctx->last_pos = pos;
}

void custom_media_start_progress_update(void) {
    MediaContext *ctx = custom_media_get_context();
    if (ctx->progress_timer) {
        lv_timer_resume(ctx->progress_timer);
    }
}

void custom_media_stop_progress_update(void) {
    MediaContext *ctx = custom_media_get_context();
    if (ctx->progress_timer) {
        lv_timer_pause(ctx->progress_timer);
    }
}

/**
 * @brief 屏幕切换时的轻量清理：停止播放和定时器，但保留基础设施（IPC、playlist、media_service）
 */
void custom_media_cleanup_screen(void) {
    MediaContext *ctx = custom_media_get_context();
    LOGD("custom_media_cleanup_screen: 开始轻量清理\n");

    ctx->is_deinitializing = true;
    usleep(20000);

    if (ctx->video_frame_timer) {
        lv_timer_del(ctx->video_frame_timer);
        ctx->video_frame_timer = NULL;
        LOGD("custom_media_cleanup_screen: 视频帧定时器已停止\n");
    }

    if (ctx->progress_timer) {
        lv_timer_pause(ctx->progress_timer);
        LOGD("custom_media_cleanup_screen: 进度定时器已暂停\n");
    }

    if (ctx->play_mode == 1 && !guider_ui.screen_video_del && ctx->ui && ctx->ui->screen_video_img_video) {
        lv_img_set_src(ctx->ui->screen_video_img_video, &_noVideo_alpha_800x450);
    }

    /* 退出时重置音乐封面为默认，避免 cover_dsc 野指针导致乱码 */
    if (!guider_ui.screen_music_del && ctx->ui && ctx->ui->screen_music_img_music) {
        lv_img_set_src(ctx->ui->screen_music_img_music, &_musicack_alpha_250x250);
    }

    ipc_media_stop_music();

    ctx->playback_just_finished = false;
    ctx->last_pos = 0.0;
    ctx->is_deinitializing = false;

    LOGD("custom_media_cleanup_screen: 完成\n");
}

/**
 * @brief 反初始化媒体播放核心模块（仅 app 退出时调用）
 */
void custom_media_deinit(void) {
    if (g_deinitialized) {
        LOGD("custom_media_deinit: already deinitialized, skip\n");
        return;
    }
    g_deinitialized = true;

    MediaContext *ctx = custom_media_get_context();
    LOGD("custom_media_deinit: 开始反初始化\n");

    ctx->is_deinitializing = true;
    usleep(20000);

    LOGD("custom_media_deinit: 停止进度定时器\n");
    if (ctx->progress_timer) {
        lv_timer_del(ctx->progress_timer);
        ctx->progress_timer = NULL;
        LOGD("custom_media_deinit: 进度定时器已停止\n");
    }

    LOGD("custom_media_deinit: 停止视频帧定时器 timer=%p\n", ctx->video_frame_timer);
    if (ctx->video_frame_timer) {
        lv_timer_del(ctx->video_frame_timer);
        ctx->video_frame_timer = NULL;
        LOGD("custom_media_deinit: 视频帧定时器已停止\n");
    } else {
        LOGD("custom_media_deinit: 视频帧定时器为NULL\n");
    }

    if (ctx->play_mode == 1 && ctx->ui && ctx->ui->screen_video_img_video) {
        LOGD("custom_media_deinit: 清空视频图像控件\n");
        lv_img_set_src(ctx->ui->screen_video_img_video, NULL);
    }

    ctx->playback_just_finished = false;
    ctx->last_pos = 0.0;
    ctx->ui = NULL;
    usleep(20000);

    ipc_media_stop_music();

    for (int i = 0; i < ctx->lyrics_count; i++) {
        free(ctx->lyrics[i]);
        ctx->lyrics[i] = NULL;
    }
    ctx->lyrics_count = 0;
    ctx->current_lyric_idx = -1;

    if (ctx->audio_playlist) {
        playlist_destroy(ctx->audio_playlist);
        ctx->audio_playlist = NULL;
    }
    if (ctx->video_playlist) {
        playlist_destroy(ctx->video_playlist);
        ctx->video_playlist = NULL;
    }

    LOGD("custom_media_deinit: done\n");

    ipc_media_deinit();
    svc_stop("media");
}

void custom_media_format_duration(int64_t duration_ms, char *buf, size_t buf_size) {
    media_metadata_format_duration_short(duration_ms, buf, buf_size);
}

int custom_media_play_video(const char *file, int width, int height) {
    return ipc_media_play_video(file, width, height);
}

void custom_media_pause(void) {
    int play_mode = custom_media_get_play_mode();
    LOGD("custom_media_pause: 播放模式=%d\n", play_mode);
    ipc_media_pause_music();
}

void custom_media_resume(void) {
    int play_mode = custom_media_get_play_mode();
    int state = custom_media_get_state();
    LOGD("custom_media_resume: 状态=%d, 播放模式=%d\n", state, play_mode);

    if (state == 0 && play_mode == 1) {
        LOGD("custom_media_resume: 视频模式下空闲状态，忽略\n");
        return;
    }

    ipc_media_resume_music();
}

void custom_media_set_play_mode(int mode) {
    MediaContext *ctx = custom_media_get_context();
    ctx->play_mode = mode;
}

int custom_media_get_play_mode(void) {
    MediaContext *ctx = custom_media_get_context();
    return ctx->play_mode;
}

void custom_media_stop(void) {
    MediaContext *ctx = custom_media_get_context();

    if (ctx->video_frame_timer) {
        lv_timer_del(ctx->video_frame_timer);
        ctx->video_frame_timer = NULL;
    }

    ipc_media_stop_music();
}

void custom_media_seek(double sec) {
    ipc_media_seek(sec);
}

double custom_media_get_position(void) {
    double pos = 0.0;
    ipc_media_get_position(&pos);
    return pos;
}

double custom_media_get_duration(void) {
    double dur = 0.0;
    ipc_media_get_duration(&dur);
    return dur;
}

int custom_media_get_state(void) {
    int state = 0;
    ipc_media_get_state(&state);
    return state;
}

void custom_media_set_volume(float volume) {
    ipc_audio_set_volume(volume);
}

float custom_media_get_volume(void) {
    return ipc_audio_get_volume();
}