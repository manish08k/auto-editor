#pragma once
#include "RenderEngine.h"
#include <string>
#include <vector>

namespace hs {

// Named presets from the spec's "Automatic Export Profiles" section
// (YouTube, Instagram, TikTok, LinkedIn, 4K, 1080p). Each maps to concrete
// RenderSettings so the export dialog can just be a dropdown.
class ExportProfile {
public:
    static RenderSettings youtube1080p(const std::string& outputPath);
    static RenderSettings youtube4k(const std::string& outputPath);
    static RenderSettings instagramReel(const std::string& outputPath);   // 1080x1920, 9:16
    static RenderSettings tiktok(const std::string& outputPath);          // 1080x1920, 9:16
    static RenderSettings linkedIn(const std::string& outputPath);        // 1080x1080, 1:1-friendly

    static std::vector<std::string> availableProfileNames();
};

} // namespace hs
