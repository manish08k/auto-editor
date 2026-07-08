#pragma once
#include <opencv2/opencv.hpp>
#include <string>

namespace hs {

// A transition blends the tail of clip A with the head of clip B over
// [0, durationMicros]. `t` passed to blend() is normalized progress 0..1.
// The Rule Engine's `ADD_TRANSITION` action inserts one of these at a cut.
class ITransition {
public:
    virtual ~ITransition() = default;
    virtual std::string name() const = 0;
    virtual cv::Mat blend(const cv::Mat& outgoing, const cv::Mat& incoming, double t) const = 0;
};

} // namespace hs
