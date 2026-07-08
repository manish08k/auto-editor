#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace hs {

// Simple energy-based beat detection via FFT over short audio windows
// (classic DSP "spectral flux / energy novelty" approach — no ML).
// Good enough to drive auto-cut-on-the-beat rules; swap in a more advanced
// onset-detection algorithm later without changing the public interface.
class BeatDetector {
public:
    explicit BeatDetector(double sensitivity = 1.3) : m_sensitivity(sensitivity) {}

    std::vector<int64_t> detectBeatsMicros(const std::string& audioPath);

private:
    double m_sensitivity; // energy must exceed sensitivity * local average to count as a beat
};

} // namespace hs
