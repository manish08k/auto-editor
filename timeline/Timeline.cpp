#include "Timeline.h"
#include <algorithm>

namespace hs {

Track& Timeline::addTrack(TrackType type, const std::string& name) {
    m_tracks.push_back(std::make_unique<Track>(type, name));
    return *m_tracks.back();
}

int64_t Timeline::durationMicros() const {
    int64_t maxEnd = 0;
    for (const auto& track : m_tracks) {
        for (const auto& clip : track->clips()) {
            maxEnd = std::max(maxEnd, clip->endMicros());
        }
    }
    return maxEnd;
}

} // namespace hs
