#include <libavformat/avformat.h>
#include <libavutil/pixdesc.h>
#include <libavutil/pixfmt.h>
#include <stdbool.h>
#include <string.h>

#include "validation.h"

const AVRational t_1h = { 3600, 1 };
const AVRational t_0h  = { 0, 1 };

static int validate_image_pixel_format(enum AVPixelFormat format)
{
    switch (format) {
    // Still image formats
    case AV_PIX_FMT_GBRAP:
    case AV_PIX_FMT_MONOBLACK:
    case AV_PIX_FMT_MONOWHITE:
    case AV_PIX_FMT_YA16LE:
    case AV_PIX_FMT_YA16BE:
    case AV_PIX_FMT_GRAY8:
    case AV_PIX_FMT_GRAY8A:
    case AV_PIX_FMT_GRAY10LE:
    case AV_PIX_FMT_GRAY10BE:
    case AV_PIX_FMT_GRAY12LE:
    case AV_PIX_FMT_GRAY12BE:
    case AV_PIX_FMT_GRAY16LE:
    case AV_PIX_FMT_GRAY16BE:
    case AV_PIX_FMT_PAL8:
    case AV_PIX_FMT_RGB8:
    case AV_PIX_FMT_RGB24:
    case AV_PIX_FMT_RGB32:
    case AV_PIX_FMT_RGBA:
    case AV_PIX_FMT_RGB48LE:
    case AV_PIX_FMT_RGB48BE:
    case AV_PIX_FMT_RGBA64LE:
    case AV_PIX_FMT_RGBA64BE:
    case AV_PIX_FMT_YUVJ420P:
    case AV_PIX_FMT_YUVJ422P:
    case AV_PIX_FMT_YUVJ444P:
    case AV_PIX_FMT_YUVJ440P:
    case AV_PIX_FMT_YUVA420P:
    case AV_PIX_FMT_YUVA422P:
    case AV_PIX_FMT_YUVA444P:
        return true;

    default:
        return false;
    }
}

static int validate_video_pixel_format(enum AVPixelFormat format)
{
    switch (format) {
    // Video frame formats
    case AV_PIX_FMT_YUV420P:
    case AV_PIX_FMT_YUV420P10LE:
    case AV_PIX_FMT_YUV422P:
    case AV_PIX_FMT_YUV422P10LE:
    case AV_PIX_FMT_YUV444P:
    case AV_PIX_FMT_YUV440P:
    case AV_PIX_FMT_YUV444P10LE:
    case AV_PIX_FMT_YUV420P12LE:
    case AV_PIX_FMT_YUV422P12LE:
    case AV_PIX_FMT_YUV444P12LE:
        return true;

    default:
        return false;
    }
}

static int validate_audio_sample_format(enum AVSampleFormat format)
{
    switch (format) {
    case AV_SAMPLE_FMT_FLT:
    case AV_SAMPLE_FMT_FLTP:
    case AV_SAMPLE_FMT_S16:
    case AV_SAMPLE_FMT_S16P:
    case AV_SAMPLE_FMT_S32:
    case AV_SAMPLE_FMT_S32P:
        return true;

    default:
        return false;
    }
}

int mediatools_validate_video(
    bool *out_format_is_animated,
    const char **out_video_format,
    const char **out_audio_format,
    const char **out_subtitle_format,
    AVFormatContext *format
)
{
    uint64_t num_vstreams = 0;
    uint64_t num_astreams = 0;
    int64_t vstream_idx = -1;
    int64_t astream_idx = -1;

    *out_format_is_animated = false;
    *out_video_format = NULL;
    *out_audio_format = NULL;
    *out_subtitle_format = NULL;

    for (size_t i = 0; i < format->nb_streams; ++i) {
        AVCodecParameters *codecpar = format->streams[i]->codecpar;

        if (codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            num_vstreams++;
            vstream_idx = i;
        } else if (codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
            num_astreams++;
            astream_idx = i;
        } else if (codecpar->codec_type == AVMEDIA_TYPE_SUBTITLE) {
            // Allow subtitles
        } else {
            printf("Unknown codec type %s\n", av_get_media_type_string(codecpar->codec_type));
            return false;
        }
    }

    if (num_vstreams != 1) {
        printf("Found %lu video streams (must be 1)\n", num_vstreams);
        return false;
    }

    if (num_astreams > 1) {
        printf("Found %lu audio streams (must be 0 or 1)\n", num_astreams);
        return false;
    }

    const AVInputFormat *iformat = format->iformat;
    AVCodecParameters *vpar = format->streams[vstream_idx]->codecpar;
    AVCodecParameters *apar = NULL;

    if (astream_idx != -1)
        apar = format->streams[astream_idx]->codecpar;

    if (strstr(iformat->name, "matroska")) {
        *out_format_is_animated = true;

        switch (vpar->codec_id) {
        default:
            printf("Bad video codec for WebM container (must be VP8, VP9 or AV1)\n");
            return false;
        case AV_CODEC_ID_VP8:
            *out_video_format = "vp8";
            break;
        case AV_CODEC_ID_VP9:
            *out_video_format = "vp9";
            break;
        case AV_CODEC_ID_AV1:
            *out_video_format = "av1";
            break;
        }

        if (!validate_video_pixel_format(vpar->format)) {
            printf("Found unsupported pixel format %s\n", av_get_pix_fmt_name(vpar->format));
            return false;
        }

        if (apar) {
            switch (apar->codec_id) {
            default:
                printf("Bad audio codec for WebM container (must be Opus or Vorbis)\n");
                return false;
            case AV_CODEC_ID_VORBIS:
                *out_audio_format = "vorbis";
                break;
            case AV_CODEC_ID_OPUS:
                *out_audio_format = "opus";
                break;
            }

            if (!validate_audio_sample_format(apar->format)) {
                printf("Found unsupported audio sample format %s\n", av_get_sample_fmt_name(apar->format));
                return false;
            }
        }

        for (size_t i = 0; i < format->nb_streams; ++i) {
            AVCodecParameters *spar = format->streams[i]->codecpar;
            if (spar->codec_type != AVMEDIA_TYPE_SUBTITLE)
                continue;

            switch (spar->codec_id) {
            default:
                printf("Bad subtitle codec for WebM container (must be WebVTT)\n");
                return false;
            case AV_CODEC_ID_WEBVTT:
                *out_subtitle_format = "webvtt";
                break;
            }
        }
    } else if (strstr(iformat->name, "mov")) {
        // If AVIF, can't be anything else
    } else if (strcmp(iformat->name, "gif") == 0) {
        *out_format_is_animated = true;
        *out_video_format = "gif";

        switch (vpar->codec_id) {
        default:
            printf("Bad video codec for GIF container (must be GIF)\n");
            return false;
        case AV_CODEC_ID_GIF:
            break;
        }

        if (!validate_image_pixel_format(vpar->format)) {
            printf("Found unsupported pixel format %s\n", av_get_pix_fmt_name(vpar->format));
            return false;
        }
    } else if (strcmp(iformat->name, "image2") == 0 || strcmp(iformat->name, "jpeg_pipe") == 0) {
        *out_video_format = "jpeg";

        switch (vpar->codec_id) {
        default:
            printf("Bad video codec for JPEG container (must be JPEG)\n");
            return false;
        case AV_CODEC_ID_MJPEG:
            // FFmpeg uses AV_CODEC_ID_MJPEG for both still JPEGs and MJPEG
            // Seeing this codec ID does not imply animation
            break;
        }

        if (!validate_image_pixel_format(vpar->format)) {
            printf("Found unsupported pixel format %s\n", av_get_pix_fmt_name(vpar->format));
            return false;
        }
    } else if (strcmp(iformat->name, "png_pipe") == 0 || strcmp(iformat->name, "apng") == 0) {
        *out_video_format = "png";

        switch (vpar->codec_id) {
        default:
            printf("Bad video codec for PNG container (must be PNG)\n");
            return false;
        case AV_CODEC_ID_PNG:
            break;
        case AV_CODEC_ID_APNG:
            *out_format_is_animated = true;
            break;
        }

        if (!validate_image_pixel_format(vpar->format)) {
            printf("Found unsupported pixel format %s\n", av_get_pix_fmt_name(vpar->format));
            return false;
        }
    } else if (strcmp(iformat->name, "svg_pipe") == 0) {
        switch (vpar->codec_id) {
        default:
            printf("Bad video codec for SVG container (must be SVG)\n");
            return false;
        case AV_CODEC_ID_SVG:
            *out_video_format = "svg";
            // SVG can be animated, but it's beyond the scope of this parser to check that
            break;
        }
    } else {
        printf("Unknown input format\n");
        return false;
    }

    if (vpar->width < 1 || vpar->width > 32767) {
        printf("Invalid width %d\n", vpar->width);
        return false;
    }

    if (vpar->height < 1 || vpar->height > 32767) {
        printf("Invalid height %d\n", vpar->height);
        return false;
    }

    return true;
}

int mediatools_validate_duration(AVRational dur)
{
    if (av_cmp_q(dur, t_0h) < 0 || av_cmp_q(dur, t_1h) > 0) {
        printf("Invalid duration (must be 0..1 hour)\n");
        return false;
    }

    return true;
}
