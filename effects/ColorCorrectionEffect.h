#pragma once
#include "IEffect.h"

namespace hs {

// Covers Brightness, Contrast, Saturation, Exposure, Gamma from the spec's
// Color Correction section as a single configurable effect. Curves/
// White-Balance/LUT would follow the same IEffect pattern as separate
// classes (LutEffect, CurvesEffect, WhiteBalanceEffect).
class ColorCorrectionEffect : public IEffect {
public:
    std::string name() const override { return "Color Correction"; }
    void apply(cv::Mat& frame) const override;
};

} // namespace hs
