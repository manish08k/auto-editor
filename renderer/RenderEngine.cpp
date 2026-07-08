#include "RenderEngine.h"
#include "Logger.h"

extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswscale/swscale.h>
}

namespace hs {

// NOTE: this is a structurally-complete encode loop (correct FFmpeg API
// call sequence: alloc context -> open codec -> open output -> write
// header -> per-frame send/receive -> write trailer -> close). The actual
// per-frame compositing call (walking tracks, applying effects/transitions/
// keyframes at the current pts) is left as TODO — that's where
// EffectRegistry/ITransition/KeyframeTrack plug in once a compositor class
// exists to own that logic instead of duplicating it here and in
// PlaybackEngine.
Result<std::string> RenderEngine::render(const Timeline& timeline, const RenderSettings& settings,
                                          std::function<void(double)> progressCallback) {
    AVFormatContext* outputCtx = nullptr;
    avformat_alloc_output_context2(&outputCtx, nullptr, nullptr, settings.outputPath.c_str());
    if (!outputCtx) {
        return Result<std::string>::Err("Could not create output context for " + settings.outputPath);
    }

    const AVCodec* videoCodec = avcodec_find_encoder_by_name(settings.videoCodec.c_str());
    if (!videoCodec) {
        avformat_free_context(outputCtx);
        return Result<std::string>::Err("Encoder not found: " + settings.videoCodec);
    }

    AVStream* videoStream = avformat_new_stream(outputCtx, nullptr);
    AVCodecContext* codecCtx = avcodec_alloc_context3(videoCodec);
    codecCtx->width = settings.width;
    codecCtx->height = settings.height;
    codecCtx->time_base = {1, static_cast<int>(settings.frameRate)};
    codecCtx->framerate = {static_cast<int>(settings.frameRate), 1};
    codecCtx->pix_fmt = AV_PIX_FMT_YUV420P;
    codecCtx->bit_rate = settings.videoBitrate;
    if (outputCtx->oformat->flags & AVFMT_GLOBALHEADER) {
        codecCtx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
    }

    if (avcodec_open2(codecCtx, videoCodec, nullptr) < 0) {
        avcodec_free_context(&codecCtx);
        avformat_free_context(outputCtx);
        return Result<std::string>::Err("Failed to open video encoder");
    }
    avcodec_parameters_from_context(videoStream->codecpar, codecCtx);
    videoStream->time_base = codecCtx->time_base;

    if (!(outputCtx->oformat->flags & AVFMT_NOFILE)) {
        if (avio_open(&outputCtx->pb, settings.outputPath.c_str(), AVIO_FLAG_WRITE) < 0) {
            avcodec_free_context(&codecCtx);
            avformat_free_context(outputCtx);
            return Result<std::string>::Err("Could not open output file: " + settings.outputPath);
        }
    }

    if (avformat_write_header(outputCtx, nullptr) < 0) {
        return Result<std::string>::Err("Failed to write output header");
    }

    int64_t totalFrames = static_cast<int64_t>(
        (timeline.durationMicros() / 1'000'000.0) * settings.frameRate);

    AVFrame* frame = av_frame_alloc();
    frame->format = codecCtx->pix_fmt;
    frame->width = codecCtx->width;
    frame->height = codecCtx->height;
    av_frame_get_buffer(frame, 32);

    AVPacket* packet = av_packet_alloc();

    for (int64_t frameIndex = 0; frameIndex < totalFrames; ++frameIndex) {
        // TODO: composite this frame from `timeline` at
        // timeMicros = frameIndex * 1e6 / settings.frameRate, applying
        // per-clip effects (EffectRegistry) and any active ITransition,
        // then convert to YUV420P into `frame` via sws_scale.
        av_frame_make_writable(frame);
        frame->pts = frameIndex;

        if (avcodec_send_frame(codecCtx, frame) == 0) {
            while (avcodec_receive_packet(codecCtx, packet) == 0) {
                av_packet_rescale_ts(packet, codecCtx->time_base, videoStream->time_base);
                packet->stream_index = videoStream->index;
                av_interleaved_write_frame(outputCtx, packet);
                av_packet_unref(packet);
            }
        }

        if (progressCallback && totalFrames > 0) {
            progressCallback(static_cast<double>(frameIndex) / totalFrames);
        }
    }

    avcodec_send_frame(codecCtx, nullptr); // flush
    while (avcodec_receive_packet(codecCtx, packet) == 0) {
        av_interleaved_write_frame(outputCtx, packet);
        av_packet_unref(packet);
    }

    av_write_trailer(outputCtx);

    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&codecCtx);
    if (!(outputCtx->oformat->flags & AVFMT_NOFILE)) avio_closep(&outputCtx->pb);
    avformat_free_context(outputCtx);

    Log::info("Render complete: {}", settings.outputPath);
    return Result<std::string>::Ok(settings.outputPath);
}

} // namespace hs
