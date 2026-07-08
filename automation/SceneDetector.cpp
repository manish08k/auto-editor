#include "SceneDetector.h"
#include "Logger.h"

namespace hs {

double SceneDetector::compareHistograms(const cv::Mat& a, const cv::Mat& b) {
    cv::Mat histA, histB, hsvA, hsvB;
    cv::cvtColor(a, hsvA, cv::COLOR_BGR2HSV);
    cv::cvtColor(b, hsvB, cv::COLOR_BGR2HSV);

    int hBins = 50, sBins = 60;
    int histSize[] = {hBins, sBins};
    float hRanges[] = {0, 180};
    float sRanges[] = {0, 256};
    const float* ranges[] = {hRanges, sRanges};
    int channels[] = {0, 1};

    cv::calcHist(&hsvA, 1, channels, cv::Mat(), histA, 2, histSize, ranges);
    cv::calcHist(&hsvB, 1, channels, cv::Mat(), histB, 2, histSize, ranges);
    cv::normalize(histA, histA, 0, 1, cv::NORM_MINMAX);
    cv::normalize(histB, histB, 0, 1, cv::NORM_MINMAX);

    // Bhattacharyya distance: 0 = identical, 1 = completely different.
    return cv::compareHist(histA, histB, cv::HISTCMP_BHATTACHARYYA);
}

std::vector<SceneDetector::SceneChange> SceneDetector::detect(const std::string& videoPath) {
    std::vector<SceneChange> changes;
    cv::VideoCapture capture(videoPath);
    if (!capture.isOpened()) {
        Log::error("SceneDetector: could not open {}", videoPath);
        return changes;
    }

    double fps = capture.get(cv::CAP_PROP_FPS);
    if (fps <= 0) fps = 30.0;

    cv::Mat previousFrame, currentFrame;
    int64_t frameIndex = 0;

    while (capture.read(currentFrame)) {
        if (!previousFrame.empty()) {
            double diff = compareHistograms(previousFrame, currentFrame);
            if (diff > m_threshold) {
                int64_t timestampMicros = static_cast<int64_t>((frameIndex / fps) * 1'000'000);
                changes.push_back({timestampMicros, diff});
            }
        }
        currentFrame.copyTo(previousFrame);
        ++frameIndex;
    }

    Log::info("SceneDetector: found {} scene changes in {}", changes.size(), videoPath);
    return changes;
}

} // namespace hs
