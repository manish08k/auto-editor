#pragma once
#include <cstdint>
#include <map>
#include <string>

namespace hs {

enum class InterpolationType { Linear, EaseIn, EaseOut, EaseInOut, Hold, Bezier };

// A single animatable value at a point in time. Timeline::Clip holds a
// KeyframeTrack per animatable property (position, rotation, scale,
// opacity, brightness, blur, ...) as listed in the spec's Keyframes section.
struct Keyframe {
    int64_t timeMicros = 0;
    double value = 0.0;
    InterpolationType interpolation = InterpolationType::Linear;
};

class KeyframeTrack {
public:
    void addKeyframe(const Keyframe& kf) { m_keyframes[kf.timeMicros] = kf; }
    void removeKeyframe(int64_t timeMicros) { m_keyframes.erase(timeMicros); }
    bool empty() const { return m_keyframes.empty(); }

    // Evaluates the property's value at an arbitrary time via interpolation
    // between the surrounding keyframes.
    double valueAt(int64_t timeMicros) const {
        if (m_keyframes.empty()) return 0.0;
        auto it = m_keyframes.lower_bound(timeMicros);
        if (it == m_keyframes.begin()) return it->second.value;
        if (it == m_keyframes.end()) return std::prev(it)->second.value;

        const Keyframe& b = it->second;
        const Keyframe& a = std::prev(it)->second;
        if (b.timeMicros == a.timeMicros) return a.value;

        double t = static_cast<double>(timeMicros - a.timeMicros) /
                   static_cast<double>(b.timeMicros - a.timeMicros);

        if (a.interpolation == InterpolationType::Hold) return a.value;
        // Linear by default; Ease*/Bezier variants would reshape t here.
        return a.value + (b.value - a.value) * t;
    }

private:
    std::map<int64_t, Keyframe> m_keyframes;
};

} // namespace hs
