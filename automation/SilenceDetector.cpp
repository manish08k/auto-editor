#include "SilenceDetector.h"
#include "Logger.h"
#include <cmath>

extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswresample/swresample.h>
}

namespace hs {

std::vector<SilenceDetector::SilentRegion> SilenceDetector::detect(const std::string& path) {
    std::vector<SilentRegion> regions;

    AVFormatContext* fmtCtx = nullptr;
    if (avformat_open_input(&fmtCtx, path.c_str(), nullptr, nullptr) != 0) {
        Log::error("SilenceDetector: could not open {}", path);
        return regions;
    }
    if (avformat_find_stream_info(fmtCtx, nullptr) < 0) {
        avformat_close_input(&fmtCtx);
        return regions;
    }

    int audioStreamIndex = -1;
    for (unsigned i = 0; i < fmtCtx->nb_streams; ++i) {
        if (fmtCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
            audioStreamIndex = static_cast<int>(i);
            break;
        }
    }
    if (audioStreamIndex < 0) {
        avformat_close_input(&fmtCtx);
        return regions; // no audio stream, nothing to analyze
    }

    AVCodecParameters* params = fmtCtx->streams[audioStreamIndex]->codecpar;
    const AVCodec* decoder = avcodec_find_decoder(params->codec_id);
    AVCodecContext* codecCtx = avcodec_alloc_context3(decoder);
    avcodec_parameters_to_context(codecCtx, params);
    avcodec_open2(codecCtx, decoder, nullptr);

    AVRational timeBase = fmtCtx->streams[audioStreamIndex]->time_base;
    double linearThreshold = std::pow(10.0, m_thresholdDb / 20.0); // dBFS -> linear amplitude

    AVPacket* packet = av_packet_alloc();
    AVFrame* frame = av_frame_alloc();

    bool inSilence = false;
    int64_t silenceStartMicros = 0;
    int64_t lastSampleMicros = 0;

    while (av_read_frame(fmtCtx, packet) >= 0) {
        if (packet->stream_index != audioStreamIndex) { av_packet_unref(packet); continue; }
        if (avcodec_send_packet(codecCtx, packet) == 0) {
            while (avcodec_receive_frame(codecCtx, frame) == 0) {
                double peak = 0.0;
                int sampleCount = frame->nb_samples * codecCtx->ch_layout.nb_channels;
                if (codecCtx->sample_fmt == AV_SAMPLE_FMT_FLTP || codecCtx->sample_fmt == AV_SAMPLE_FMT_FLT) {
                    float* samples = reinterpret_cast<float*>(frame->data[0]);
                    for (int i = 0; i < frame->nb_samples; ++i) peak = std::max(peak, (double)std::fabs(samples[i]));
                } else if (codecCtx->sample_fmt == AV_SAMPLE_FMT_S16P || codecCtx->sample_fmt == AV_SAMPLE_FMT_S16) {
                    int16_t* samples = reinterpret_cast<int16_t*>(frame->data[0]);
                    for (int i = 0; i < frame->nb_samples; ++i) peak = std::max(peak, std::fabs(samples[i] / 32768.0));
                }
                (void)sampleCount;

                int64_t frameTimeMicros = static_cast<int64_t>(
                    frame->pts * av_q2d(timeBase) * 1'000'000);
                lastSampleMicros = frameTimeMicros;

                bool silentNow = peak < linearThreshold;
                if (silentNow && !inSilence) {
                    inSilence = true;
                    silenceStartMicros = frameTimeMicros;
                } else if (!silentNow && inSilence) {
                    inSilence = false;
                    int64_t duration = frameTimeMicros - silenceStartMicros;
                    if (duration >= m_minDurationMicros) {
                        regions.push_back({silenceStartMicros, frameTimeMicros});
                    }
                }
            }
        }
        av_packet_unref(packet);
    }
    if (inSilence && (lastSampleMicros - silenceStartMicros) >= m_minDurationMicros) {
        regions.push_back({silenceStartMicros, lastSampleMicros});
    }

    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&codecCtx);
    avformat_close_input(&fmtCtx);

    Log::info("SilenceDetector: found {} silent regions in {}", regions.size(), path);
    return regions;
}

} // namespace hs
