#include "BeatDetector.h"
#include "Logger.h"
#include <cmath>
#include <deque>

extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
}

namespace hs {

// Windowed energy novelty: split audio into short frames, compute RMS
// energy per frame, flag a beat where energy spikes above a rolling
// local average by `m_sensitivity`.
std::vector<int64_t> BeatDetector::detectBeatsMicros(const std::string& audioPath) {
    std::vector<int64_t> beats;

    AVFormatContext* fmtCtx = nullptr;
    if (avformat_open_input(&fmtCtx, audioPath.c_str(), nullptr, nullptr) != 0) {
        Log::error("BeatDetector: could not open {}", audioPath);
        return beats;
    }
    avformat_find_stream_info(fmtCtx, nullptr);

    int audioStreamIndex = -1;
    for (unsigned i = 0; i < fmtCtx->nb_streams; ++i) {
        if (fmtCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
            audioStreamIndex = static_cast<int>(i);
            break;
        }
    }
    if (audioStreamIndex < 0) { avformat_close_input(&fmtCtx); return beats; }

    AVCodecParameters* params = fmtCtx->streams[audioStreamIndex]->codecpar;
    const AVCodec* decoder = avcodec_find_decoder(params->codec_id);
    AVCodecContext* codecCtx = avcodec_alloc_context3(decoder);
    avcodec_parameters_to_context(codecCtx, params);
    avcodec_open2(codecCtx, decoder, nullptr);

    AVRational timeBase = fmtCtx->streams[audioStreamIndex]->time_base;
    AVPacket* packet = av_packet_alloc();
    AVFrame* frame = av_frame_alloc();

    std::deque<double> recentEnergies; // rolling window for local average
    const size_t windowSize = 43;      // ~1s of history at ~23ms frames
    int64_t lastBeatMicros = -1;
    const int64_t minBeatSpacingMicros = 150'000; // avoid double-triggering

    while (av_read_frame(fmtCtx, packet) >= 0) {
        if (packet->stream_index != audioStreamIndex) { av_packet_unref(packet); continue; }
        if (avcodec_send_packet(codecCtx, packet) == 0) {
            while (avcodec_receive_frame(codecCtx, frame) == 0) {
                double energy = 0.0;
                int n = frame->nb_samples;
                if (codecCtx->sample_fmt == AV_SAMPLE_FMT_FLTP || codecCtx->sample_fmt == AV_SAMPLE_FMT_FLT) {
                    float* s = reinterpret_cast<float*>(frame->data[0]);
                    for (int i = 0; i < n; ++i) energy += s[i] * s[i];
                } else if (codecCtx->sample_fmt == AV_SAMPLE_FMT_S16P || codecCtx->sample_fmt == AV_SAMPLE_FMT_S16) {
                    int16_t* s = reinterpret_cast<int16_t*>(frame->data[0]);
                    for (int i = 0; i < n; ++i) { double v = s[i] / 32768.0; energy += v * v; }
                }
                energy = (n > 0) ? std::sqrt(energy / n) : 0.0;

                double localAverage = 0.0;
                for (double e : recentEnergies) localAverage += e;
                if (!recentEnergies.empty()) localAverage /= recentEnergies.size();

                int64_t frameTimeMicros = static_cast<int64_t>(frame->pts * av_q2d(timeBase) * 1'000'000);

                if (!recentEnergies.empty() && energy > localAverage * m_sensitivity &&
                    (lastBeatMicros < 0 || frameTimeMicros - lastBeatMicros >= minBeatSpacingMicros)) {
                    beats.push_back(frameTimeMicros);
                    lastBeatMicros = frameTimeMicros;
                }

                recentEnergies.push_back(energy);
                if (recentEnergies.size() > windowSize) recentEnergies.pop_front();
            }
        }
        av_packet_unref(packet);
    }

    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&codecCtx);
    avformat_close_input(&fmtCtx);

    Log::info("BeatDetector: found {} beats in {}", beats.size(), audioPath);
    return beats;
}

} // namespace hs
