#include "FrameDecoder.h"
#include "Logger.h"

extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswscale/swscale.h>
}

namespace hs {

FrameDecoder::FrameDecoder(const std::string& filePath) : m_filePath(filePath) {
    open();
}

FrameDecoder::~FrameDecoder() { close(); }

void FrameDecoder::open() {
    if (avformat_open_input(&m_formatCtx, m_filePath.c_str(), nullptr, nullptr) != 0) {
        Log::error("FrameDecoder: failed to open {}", m_filePath);
        return;
    }
    avformat_find_stream_info(m_formatCtx, nullptr);

    for (unsigned i = 0; i < m_formatCtx->nb_streams; ++i) {
        if (m_formatCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            m_videoStreamIndex = static_cast<int>(i);
            break;
        }
    }
    if (m_videoStreamIndex < 0) { close(); return; }

    AVCodecParameters* params = m_formatCtx->streams[m_videoStreamIndex]->codecpar;
    const AVCodec* decoder = avcodec_find_decoder(params->codec_id);
    m_codecCtx = avcodec_alloc_context3(decoder);
    avcodec_parameters_to_context(m_codecCtx, params);
    avcodec_open2(m_codecCtx, decoder, nullptr);
}

void FrameDecoder::close() {
    if (m_swsCtx) { sws_freeContext(m_swsCtx); m_swsCtx = nullptr; }
    if (m_codecCtx) { avcodec_free_context(&m_codecCtx); }
    if (m_formatCtx) { avformat_close_input(&m_formatCtx); }
}

bool FrameDecoder::seekTo(int64_t timeMicros) {
    if (!isOpen()) return false;
    AVRational timeBase = m_formatCtx->streams[m_videoStreamIndex]->time_base;
    int64_t targetPts = static_cast<int64_t>((timeMicros / 1'000'000.0) / av_q2d(timeBase));
    int ret = av_seek_frame(m_formatCtx, m_videoStreamIndex, targetPts, AVSEEK_FLAG_BACKWARD);
    if (ret >= 0) avcodec_flush_buffers(m_codecCtx);
    return ret >= 0;
}

std::unique_ptr<DecodedFrame> FrameDecoder::nextFrame() {
    if (!isOpen()) return nullptr;

    AVPacket* packet = av_packet_alloc();
    AVFrame* frame = av_frame_alloc();
    std::unique_ptr<DecodedFrame> result;

    while (av_read_frame(m_formatCtx, packet) >= 0) {
        if (packet->stream_index != m_videoStreamIndex) { av_packet_unref(packet); continue; }

        if (avcodec_send_packet(m_codecCtx, packet) == 0 &&
            avcodec_receive_frame(m_codecCtx, frame) == 0) {

            if (!m_swsCtx) {
                m_swsCtx = sws_getContext(
                    frame->width, frame->height, static_cast<AVPixelFormat>(frame->format),
                    frame->width, frame->height, AV_PIX_FMT_RGB24,
                    SWS_BILINEAR, nullptr, nullptr, nullptr);
            }

            result = std::make_unique<DecodedFrame>();
            result->width = frame->width;
            result->height = frame->height;
            AVRational timeBase = m_formatCtx->streams[m_videoStreamIndex]->time_base;
            result->ptsMicros = static_cast<int64_t>(frame->pts * av_q2d(timeBase) * 1'000'000);
            result->rgb24.resize(frame->width * frame->height * 3);

            uint8_t* dstData[1] = {result->rgb24.data()};
            int dstLinesize[1] = {frame->width * 3};
            sws_scale(m_swsCtx, frame->data, frame->linesize, 0, frame->height, dstData, dstLinesize);

            av_packet_unref(packet);
            break;
        }
        av_packet_unref(packet);
    }

    av_frame_free(&frame);
    av_packet_free(&packet);
    return result;
}

} // namespace hs
