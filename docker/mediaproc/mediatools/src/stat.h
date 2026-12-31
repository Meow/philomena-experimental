#ifndef _STAT_H_DEFINED
#define _STAT_H_DEFINED

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct MediaStat {
    bool is_animated;
    uint64_t frames;
    int32_t width;
    int32_t height;
    int32_t duration_num;
    int32_t duration_den;
    const char* video_format;
    const char* audio_format;
    const char* subtitle_format;
} MediaStat;

static inline void print_stat(const MediaStat* stat)
{
    printf("%d %lu %d %d %d %d",
        stat->is_animated,
        stat->frames,
        stat->width,
        stat->height,
        stat->duration_num,
        stat->duration_den);
    printf(" %s", stat->video_format ? stat->video_format : "null");
    printf(" %s", stat->audio_format ? stat->audio_format : "null");
    printf(" %s\n", stat->subtitle_format ? stat->subtitle_format : "null");
}

#endif
