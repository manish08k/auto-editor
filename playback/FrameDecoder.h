#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <memory>

struct AVFormatContext;
struct AVCodecContext;
struct SwsContext;

namespace hs {

// Decoded RGB24 frame ready for GPU upload / QML display.
struct DecodedFrame {
    int width = 0;
    int height = 0;
    int64_t ptsMicros = 0;
    std::vector<uint8_t> rgb24; // width*height*3 bytes
};

// Wraps a single-file libavcodec decode session. PlaybackEngine owns one
// FrameDecoder per active source clip and seeks/decodes on demand.
class FrameDecoder {
public:
    explicit FrameDecoder(const std::string& filePath);
    ~FrameDecoder();

    FrameDecoder(const FrameDecoder&) = delete;
    FrameDecoder& operator=(const FrameDecoder&) = delete;

    bool isOpen() const { return m_formatCtx != nullptr; }
    bool seekTo(int64_t timeMicros);
    std::unique_ptr<DecodedFrame> nextFrame();

private:
    std::string m_filePath;
    AVFormatContext* m_formatCtx = nullptr;
    AVCodecContext* m_codecCtx = nullptr;
    SwsContext* m_swsCtx = nullptr;
    int m_videoStreamIndex = -1;

    void open();
    void close();
};

} // namespace hs
