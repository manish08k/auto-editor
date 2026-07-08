#pragma once
#include "Timeline.h"
#include "Result.h"
#include <string>
#include <cstdint>
#include <functional>

namespace hs {

struct RenderSettings {
    std::string outputPath;
    int width = 1920;
    int height = 1080;
    double frameRate = 30.0;
    int64_t videoBitrate = 8'000'000; // bits/sec
    std::string videoCodec = "libx264";
    std::string audioCodec = "aac";
    bool useHardwareEncoding = false; // spec: "Hardware Encoding"
};

// Walks the Timeline frame-by-frame, composites all tracks (applying
// effects/transitions/keyframes), and muxes the result with FFmpeg's
// encoder API. This is the final "Rendering" stage of both the manual
// export flow and the automatic-editing pipeline.
class RenderEngine {
public:
    // progressCallback receives 0.0..1.0
    Result<std::string> render(const Timeline& timeline, const RenderSettings& settings,
                                std::function<void(double)> progressCallback = nullptr);
};

} // namespace hs
