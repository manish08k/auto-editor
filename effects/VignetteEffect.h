#pragma once
#include "IEffect.h"

namespace hs {

// Radial darkening toward frame edges. parameter("strength") in [0, 1].
class VignetteEffect : public IEffect {
public:
    std::string name() const override { return "Vignette"; }
    void apply(cv::Mat& frame) const override;
};

} // namespace hs
