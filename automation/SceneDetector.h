#pragma once
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>
#include <cstdint>

namespace hs {

// Deterministic scene-cut detection via histogram + pixel difference
// (no ML), as specified. Feeds the RuleEngine's `scene_change` condition.
class SceneDetector {
public:
    struct SceneChange {
        int64_t timestampMicros;
        double histogramDiff; // 0..1, higher = more different
    };

    explicit SceneDetector(double threshold = 0.35) : m_threshold(threshold) {}

    std::vector<SceneChange> detect(const std::string& videoPath);

private:
    static double compareHistograms(const cv::Mat& a, const cv::Mat& b);
    double m_threshold;
};

} // namespace hs
