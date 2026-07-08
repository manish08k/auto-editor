#include "DissolveTransition.h"
#include <random>

namespace hs {

cv::Mat DissolveTransition::blend(const cv::Mat& outgoing, const cv::Mat& incoming, double t) const {
    cv::Mat noise(outgoing.size(), CV_32F);
    cv::RNG rng(m_seed); // fixed seed -> same dissolve pattern every render
    rng.fill(noise, cv::RNG::UNIFORM, 0.0, 1.0);

    cv::Mat mask = noise < static_cast<float>(t); // pixels "revealed" so far
    cv::Mat result = outgoing.clone();
    incoming.copyTo(result, mask);
    return result;
}

} // namespace hs
