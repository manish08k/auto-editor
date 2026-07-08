#pragma once
#include "IEffect.h"

namespace hs {

// Gaussian blur. parameter("radius") controls kernel size.
class BlurEffect : public IEffect {
public:
    std::string name() const override { return "Blur"; }
    void apply(cv::Mat& frame) const override;
};

} // namespace hs
