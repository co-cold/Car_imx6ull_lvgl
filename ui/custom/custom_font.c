#include "custom_font.h"
#include <string.h>

#define FT_CACHE_MAX 8
static lv_ft_info_t ft_cache[FT_CACHE_MAX];
static uint32_t     ft_cache_size[FT_CACHE_MAX];
static char         ft_font_path[256];

static lv_ft_info_t ft_info_normal;  // 普通字体（16号，兼容旧接口）
static lv_ft_info_t ft_info_lyric;   // 歌词字体（18号）

const lv_font_t* custom_font_get_size(uint32_t size) {
    if (!ft_font_path[0]) return NULL;
    for (int i = 0; i < FT_CACHE_MAX; i++) {
        if (ft_cache_size[i] == size && ft_cache[i].font) return ft_cache[i].font;
    }
    for (int i = 0; i < FT_CACHE_MAX; i++) {
        if (!ft_cache[i].font) {
            ft_cache[i].name = ft_font_path;
            ft_cache[i].weight = size;
            ft_cache[i].style = FT_FONT_STYLE_NORMAL;
            ft_cache[i].mem = NULL;
            if (lv_ft_font_init(&ft_cache[i])) {
                ft_cache_size[i] = size;
                return ft_cache[i].font;
            }
            return NULL;
        }
    }
    return NULL;
}

const lv_font_t* custom_font_init(const char *font_path, uint32_t font_size) {
    if (font_path) {
        snprintf(ft_font_path, sizeof(ft_font_path), "%s", font_path);
    }
    // 初始化 FreeType（与示例代码一致）
    /* max_faces=24：CarTrain 按字号缓存最多 8 个 + 兼容接口 2 个，留足余量 */
    lv_freetype_init(24, 16, 256 * 1024);
    
    // 初始化普通字体（16号）
    ft_info_normal.name = font_path;
    ft_info_normal.weight = font_size;  // 字体大小作为 weight 参数
    ft_info_normal.style = FT_FONT_STYLE_NORMAL;
    ft_info_normal.mem = NULL;
    
    if (!lv_ft_font_init(&ft_info_normal)) {
        LOGE("custom_font: failed to open font %s\n", font_path);
        return NULL;
    }
    
    // 初始化歌词字体（18号，比普通字体大2）
    ft_info_lyric.name = font_path;
    ft_info_lyric.weight = font_size + 2;  // 歌词字体大2号
    ft_info_lyric.style = FT_FONT_STYLE_NORMAL;
    ft_info_lyric.mem = NULL;
    
    if (!lv_ft_font_init(&ft_info_lyric)) {
        LOGE("custom_font: failed to open lyric font %s\n", font_path);
    }
    
    LOGD("custom_font: loaded font %s, normal size %u, lyric size %u\n", 
         font_path, font_size, font_size + 2);
    return ft_info_normal.font;
}

const lv_font_t* custom_font_get(void) {
    // 如果字体未初始化，返回 NULL，LVGL 将使用默认字体
    if (!ft_info_normal.font) {
        LOGD("custom_font_get: font not initialized, returning NULL\n");
        return NULL;
    }
    return ft_info_normal.font;
}

const lv_font_t* custom_font_get_lyric(void) {
    // 如果歌词字体未初始化，返回普通字体
    if (!ft_info_lyric.font) {
        LOGD("custom_font_get_lyric: lyric font not initialized, returning normal font\n");
        return custom_font_get();
    }
    return ft_info_lyric.font;
}