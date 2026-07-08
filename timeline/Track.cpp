#include "Track.h"
#include "Logger.h"
#include <algorithm>

namespace hs {

void Track::addClip(std::shared_ptr<Clip> clip) {
    m_clips.push_back(std::move(clip));
    std::sort(m_clips.begin(), m_clips.end(), [](const auto& a, const auto& b) {
        return a->startMicros < b->startMicros;
    });
}

bool Track::removeClip(const std::string& clipId) {
    auto it = std::find_if(m_clips.begin(), m_clips.end(),
                            [&](const auto& c) { return c->id() == clipId; });
    if (it == m_clips.end()) return false;
    m_clips.erase(it);
    return true;
}

std::optional<std::shared_ptr<Clip>> Track::clipAt(int64_t timeMicros) const {
    for (const auto& clip : m_clips) {
        if (timeMicros >= clip->startMicros && timeMicros < clip->endMicros()) {
            return clip;
        }
    }
    return std::nullopt;
}

bool Track::splitClipAt(int64_t timeMicros) {
    auto found = clipAt(timeMicros);
    if (!found) return false;
    auto original = *found;

    int64_t offsetIntoClip = timeMicros - original->startMicros;
    if (offsetIntoClip <= 0 || offsetIntoClip >= original->durationMicros) return false;

    auto second = std::make_shared<Clip>(original->id() + "_split", original->source());
    *second = *original;
    second->startMicros = timeMicros;
    second->durationMicros = original->durationMicros - offsetIntoClip;
    second->sourceInMicros = original->sourceInMicros + offsetIntoClip;

    original->durationMicros = offsetIntoClip;
    original->sourceOutMicros = original->sourceInMicros + offsetIntoClip;

    addClip(second);
    Log::info("Split clip '{}' at {}us", original->id(), timeMicros);
    return true;
}

bool Track::rippleDelete(const std::string& clipId) {
    auto it = std::find_if(m_clips.begin(), m_clips.end(),
                            [&](const auto& c) { return c->id() == clipId; });
    if (it == m_clips.end()) return false;

    int64_t removedStart = (*it)->startMicros;
    int64_t removedDuration = (*it)->durationMicros;
    m_clips.erase(it);

    for (auto& clip : m_clips) {
        if (clip->startMicros > removedStart) {
            clip->startMicros -= removedDuration;
        }
    }
    return true;
}

} // namespace hs
