#include "FadeTransition.h"

namespace hs {

cv::Mat FadeTransition::blend(const cv::Mat& outgoing, const cv::Mat& incoming, double t) const {
    cv::Mat result;
    cv::addWeighted(outgoing, 1.0 - t, incoming, t, 0.0, result);
    return result;
}

} // namespace hs
