#pragma once
#include "ITransition.h"

namespace hs {

// Random-pixel dissolve: at progress t, a growing fraction of pixels are
// swapped from `outgoing` to `incoming` based on a fixed per-pixel noise
// threshold (deterministic given a seed, no ML).
class DissolveTransition : public ITransition {
public:
    explicit DissolveTransition(unsigned seed = 42) : m_seed(seed) {}
    std::string name() const override { return "dissolve"; }
    cv::Mat blend(const cv::Mat& outgoing, const cv::Mat& incoming, double t) const override;

private:
    unsigned m_seed;
};

} // namespace hs
