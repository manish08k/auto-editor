#pragma once
#include <opencv2/opencv.hpp>
#include <string>
#include <unordered_map>

namespace hs {

// Every entry under the spec's Effects/Color Correction sections (Blur,
// Sharpen, Glow, Vignette, Noise, Motion Blur, Border, Shadow, Brightness,
// Contrast, Saturation, Exposure, Gamma, White Balance, Curves, LUT, ...)
// implements this interface. Parameters are named doubles so the UI can
// generically build sliders/keyframe tracks without per-effect UI code.
class IEffect {
public:
    virtual ~IEffect() = default;
    virtual std::string name() const = 0;
    virtual void setParameter(const std::string& key, double value) { m_params[key] = value; }
    virtual double parameter(const std::string& key, double defaultValue = 0.0) const {
        auto it = m_params.find(key);
        return it != m_params.end() ? it->second : defaultValue;
    }
    // Applies the effect in-place to a BGR frame.
    virtual void apply(cv::Mat& frame) const = 0;

protected:
    std::unordered_map<std::string, double> m_params;
};

} // namespace hs
