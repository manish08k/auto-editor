#include "PlaybackEngine.h"
#include "Logger.h"
#include <algorithm>

namespace hs {

void PlaybackEngine::play()  { m_state = PlaybackState::Playing; }
void PlaybackEngine::pause() { m_state = PlaybackState::Paused; }
void PlaybackEngine::stop()  { m_state = PlaybackState::Stopped; m_currentTimeMicros = 0; renderCurrentFrame(); }

void PlaybackEngine::seek(int64_t timeMicros) {
    m_currentTimeMicros = std::clamp<int64_t>(timeMicros, 0, m_timeline.durationMicros());
    renderCurrentFrame();
}

void PlaybackEngine::stepFrame(int delta) {
    int64_t frameDurationMicros = static_cast<int64_t>(1'000'000.0 / m_timeline.frameRate());
    seek(m_currentTimeMicros + delta * frameDurationMicros);
}

void PlaybackEngine::tick(double deltaSeconds) {
    if (m_state != PlaybackState::Playing) return;
    m_currentTimeMicros += static_cast<int64_t>(deltaSeconds * 1'000'000 * m_playbackSpeed);
    if (m_currentTimeMicros >= m_timeline.durationMicros()) {
        m_currentTimeMicros = m_timeline.durationMicros();
        m_state = PlaybackState::Stopped;
    }
    renderCurrentFrame();
}

FrameDecoder* PlaybackEngine::decoderFor(const std::string& filePath) {
    auto it = m_decoderCache.find(filePath);
    if (it != m_decoderCache.end()) return it->second.get();
    auto [inserted, ok] = m_decoderCache.emplace(filePath, std::make_unique<FrameDecoder>(filePath));
    return inserted->second.get();
}

void PlaybackEngine::renderCurrentFrame() {
    // Composite pass: walk video tracks top-to-bottom, first opaque clip
    // under the playhead wins. A production compositor would alpha-blend
    // per clip opacity/keyframes here instead of a straight "top wins".
    for (const auto& track : m_timeline.tracks()) {
        if (track->type() != TrackType::Video || track->muted) continue;
        auto clipOpt = track->clipAt(m_currentTimeMicros);
        if (!clipOpt) continue;

        auto clip = *clipOpt;
        FrameDecoder* decoder = decoderFor(clip->source()->filePath);
        int64_t sourceTime = clip->sourceInMicros + (m_currentTimeMicros - clip->startMicros);
        decoder->seekTo(sourceTime);
        if (auto frame = decoder->nextFrame()) {
            if (onFrameReady) onFrameReady(*frame);
        }
        return;
    }
}

} // namespace hs
