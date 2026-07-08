#include "ColorCorrectionEffect.h"

namespace hs {

void ColorCorrectionEffect::apply(cv::Mat& frame) const {
    double brightness = parameter("brightness", 0.0);   // -100..100
    double contrast   = parameter("contrast", 0.0);      // -100..100
    double saturation = parameter("saturation", 0.0);    // -100..100
    double exposure   = parameter("exposure", 0.0);      // stops, e.g. +15 means +0.15 EV-ish
    double gamma      = parameter("gamma", 1.0);

    double alpha = 1.0 + (contrast / 100.0);          // contrast gain
    double beta  = brightness + exposure;              // additive brightness

    frame.convertTo(frame, -1, alpha, beta);

    if (saturation != 0.0) {
        cv::Mat hsv;
        cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);
        std::vector<cv::Mat> channels;
        cv::split(hsv, channels);
        channels[1].convertTo(channels[1], -1, 1.0 + saturation / 100.0, 0);
        cv::merge(channels, hsv);
        cv::cvtColor(hsv, frame, cv::COLOR_HSV2BGR);
    }

    if (gamma != 1.0) {
        cv::Mat lut(1, 256, CV_8U);
        uchar* p = lut.ptr();
        for (int i = 0; i < 256; ++i) {
            p[i] = cv::saturate_cast<uchar>(std::pow(i / 255.0, 1.0 / gamma) * 255.0);
        }
        cv::LUT(frame, lut, frame);
    }
}

} // namespace hs
