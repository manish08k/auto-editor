#include "VignetteEffect.h"

namespace hs {

void VignetteEffect::apply(cv::Mat& frame) const {
    double strength = parameter("strength", 0.5);
    cv::Mat mask(frame.size(), CV_32F);

    cv::Point2f center(frame.cols / 2.0f, frame.rows / 2.0f);
    float maxDist = std::hypot(center.x, center.y);

    for (int y = 0; y < frame.rows; ++y) {
        for (int x = 0; x < frame.cols; ++x) {
            float dist = std::hypot(x - center.x, y - center.y) / maxDist;
            mask.at<float>(y, x) = 1.0f - static_cast<float>(strength) * dist * dist;
        }
    }

    cv::Mat mask3;
    cv::cvtColor(mask, mask3, cv::COLOR_GRAY2BGR);
    cv::Mat frameFloat;
    frame.convertTo(frameFloat, CV_32FC3);
    frameFloat = frameFloat.mul(mask3);
    frameFloat.convertTo(frame, CV_8UC3);
}

} // namespace hs
