#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace hs {

// Amplitude-based silence detection over decoded PCM audio (via FFmpeg).
// Feeds the RuleEngine's `silence` condition, e.g. WHEN silence > 500ms CUT.
class SilenceDetector {
public:
    struct SilentRegion {
        int64_t startMicros;
        int64_t endMicros;
    };

    // thresholdDb: amplitude below this (in dBFS) counts as silence.
    // minDurationMicros: minimum length for a region to be reported.
    explicit SilenceDetector(double thresholdDb = -40.0, int64_t minDurationMicros = 300'000)
        : m_thresholdDb(thresholdDb), m_minDurationMicros(minDurationMicros) {}

    std::vector<SilentRegion> detect(const std::string& audioOrVideoPath);

private:
    double m_thresholdDb;
    int64_t m_minDurationMicros;
};

} // namespace hs
