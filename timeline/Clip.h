#pragma once
#include "MediaClip.h"
#include "Keyframe.h"
#include <string>
#include <unordered_map>
#include <memory>

namespace hs {

// A placed instance of a MediaClip on a Track. Multiple Clips may reference
// the same underlying MediaClip (e.g. the same source used twice).
class Clip {
public:
    Clip(std::string id, std::shared_ptr<MediaClip> source)
        : m_id(std::move(id)), m_source(std::move(source)) {}

    const std::string& id() const { return m_id; }
    const std::shared_ptr<MediaClip>& source() const { return m_source; }

    // Position on the timeline.
    int64_t startMicros = 0;
    int64_t durationMicros = 0;

    // In/out points within the source media.
    int64_t sourceInMicros = 0;
    int64_t sourceOutMicros = 0;

    // Simple scalar properties. Keyframed properties live in m_keyframes.
    double speed = 1.0;
    double opacity = 1.0;
    bool reversed = false;
    bool muted = false;

    KeyframeTrack& keyframes(const std::string& property) { return m_keyframes[property]; }
    bool hasKeyframes(const std::string& property) const {
        auto it = m_keyframes.find(property);
        return it != m_keyframes.end() && !it->second.empty();
    }

    int64_t endMicros() const { return startMicros + durationMicros; }

private:
    std::string m_id;
    std::shared_ptr<MediaClip> m_source;
    std::unordered_map<std::string, KeyframeTrack> m_keyframes; // "position.x", "rotation", "scale", "opacity", "blur", ...
};

} // namespace hs
