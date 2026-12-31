#ifndef _VALIDATION_H_DEFINED
#define _VALIDATION_H_DEFINED

#include <libavformat/avformat.h>

int mediatools_validate_video(
    bool *out_format_is_animated,
    const char **out_video_format,
    const char **out_audio_format,
    const char **out_subtitle_format,
    AVFormatContext *format
);

int mediatools_validate_duration(AVRational dur);

#endif
