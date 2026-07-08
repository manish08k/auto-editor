#include "BlurEffect.h"

namespace hs {

void BlurEffect::apply(cv::Mat& frame) const {
    int radius = static_cast<int>(parameter("radius", 5.0));
    if (radius < 1) return;
    int kernel = radius * 2 + 1; // must be odd
    cv::GaussianBlur(frame, frame, cv::Size(kernel, kernel), 0);
}

} // namespace hs
