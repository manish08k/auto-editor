#pragma once
#include "Timeline.h"
#include "FrameDecoder.h"
#include <unordered_map>
#include <memory>
#include <functional>

namespace hs {

enum class PlaybackState { Stopped, Playing, Paused };

// Drives real-time preview playback: play/pause/seek/frame-step/speed, as
// specified under "Preview". Composites the active clip on each video track
// at the current playhead and delivers the result via onFrameReady, which
// the QML layer binds to an image provider / texture.
class PlaybackEngine {
public:
    explicit PlaybackEngine(Timeline& timeline) : m_timeline(timeline) {}

    void play();
    void pause();
    void stop();
    void seek(int64_t timeMicros);
    void stepFrame(int delta); // delta = +1 / -1 for frame-by-frame

    void setPlaybackSpeed(double speed) { m_playbackSpeed = speed; }
    PlaybackState state() const { return m_state; }
    int64_t currentTimeMicros() const { return m_currentTimeMicros; }

    // Called by the render/UI loop each tick; advances time when playing and
    // decodes+composites the frame under the playhead.
    void tick(double deltaSeconds);

    std::function<void(const DecodedFrame&)> onFrameReady;

private:
    Timeline& m_timeline;
    PlaybackState m_state = PlaybackState::Stopped;
    int64_t m_currentTimeMicros = 0;
    double m_playbackSpeed = 1.0;

    std::unordered_map<std::string, std::unique_ptr<FrameDecoder>> m_decoderCache;
    FrameDecoder* decoderFor(const std::string& filePath);
    void renderCurrentFrame();
};

} // namespace hs
