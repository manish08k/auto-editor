#pragma once
#include "ITransition.h"

namespace hs {

// Cross-fade (linear alpha blend). The "Automatic Fade" rule from the spec
// (WHEN scene_change -> ADD_TRANSITION fade) resolves to this class.
class FadeTransition : public ITransition {
public:
    std::string name() const override { return "fade"; }
    cv::Mat blend(const cv::Mat& outgoing, const cv::Mat& incoming, double t) const override;
};

} // namespace hs
