#pragma once
#include "Clip.h"
#include <vector>
#include <memory>
#include <optional>

namespace hs {

enum class TrackType { Video, Audio };

// One row of the multi-track timeline. Supports the spec's editing verbs:
// split, ripple-delete, move, duplicate, snap-assisted placement.
class Track {
public:
    explicit Track(TrackType type, std::string name)
        : m_type(type), m_name(std::move(name)) {}

    TrackType type() const { return m_type; }
    const std::string& name() const { return m_name; }
    bool muted = false;
    bool locked = false;

    void addClip(std::shared_ptr<Clip> clip);
    bool removeClip(const std::string& clipId);
    std::optional<std::shared_ptr<Clip>> clipAt(int64_t timeMicros) const;

    // Razor tool: splits the clip under `timeMicros` into two clips.
    bool splitClipAt(int64_t timeMicros);

    // Ripple delete: removes the clip and shifts everything after it left
    // by the removed clip's duration.
    bool rippleDelete(const std::string& clipId);

    const std::vector<std::shared_ptr<Clip>>& clips() const { return m_clips; }

private:
    TrackType m_type;
    std::string m_name;
    std::vector<std::shared_ptr<Clip>> m_clips; // kept sorted by startMicros
};

} // namespace hs
