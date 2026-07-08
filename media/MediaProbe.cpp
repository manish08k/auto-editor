#include "MediaProbe.h"
#include "Logger.h"

extern "C" {
#include <libavformat/avformat.h>
}

namespace hs {

MediaType MediaProbe::classify(const std::string& videoCodec,
                                const std::string& audioCodec,
                                bool isStillImageContainer) {
    if (isStillImageContainer) return MediaType::Image;
    if (!videoCodec.empty()) return MediaType::Video;
    if (!audioCodec.empty()) return MediaType::Audio;
    return MediaType::Unknown;
}

Result<MediaClip> MediaProbe::probe(const std::string& filePath) {
    AVFormatContext* fmtCtx = nullptr;

    if (avformat_open_input(&fmtCtx, filePath.c_str(), nullptr, nullptr) != 0) {
        return Result<MediaClip>::Err("Could not open media file: " + filePath);
    }

    if (avformat_find_stream_info(fmtCtx, nullptr) < 0) {
        avformat_close_input(&fmtCtx);
        return Result<MediaClip>::Err("Could not read stream info: " + filePath);
    }

    MediaClip clip;
    clip.filePath = filePath;

    bool isImage = fmtCtx->nb_streams == 1 &&
                   fmtCtx->streams[0]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO &&
                   fmtCtx->duration <= 0;

    for (unsigned i = 0; i < fmtCtx->nb_streams; ++i) {
        AVStream* stream = fmtCtx->streams[i];
        const AVCodecParameters* params = stream->codecpar;
        const AVCodec* codec = avcodec_find_decoder(params->codec_id);
        const char* codecName = codec ? codec->name : "unknown";

        if (params->codec_type == AVMEDIA_TYPE_VIDEO) {
            clip.videoCodec = codecName;
            clip.width = params->width;
            clip.height = params->height;
            if (stream->avg_frame_rate.den != 0) {
                clip.frameRate = av_q2d(stream->avg_frame_rate);
            }
        } else if (params->codec_type == AVMEDIA_TYPE_AUDIO) {
            clip.audioCodec = codecName;
            clip.audioSampleRate = params->sample_rate;
            clip.audioChannels = params->ch_layout.nb_channels;
        }
    }

    clip.durationMicros = (fmtCtx->duration > 0) ? fmtCtx->duration : 0;
    clip.type = classify(clip.videoCodec, clip.audioCodec, isImage);

    avformat_close_input(&fmtCtx);

    Log::info("Probed '{}' -> type={} {}x{} {:.2f}fps",
              filePath, static_cast<int>(clip.type), clip.width, clip.height, clip.frameRate);

    return Result<MediaClip>::Ok(clip);
}

} // namespace hs
