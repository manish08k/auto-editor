#include "ExportProfile.h"

namespace hs {

RenderSettings ExportProfile::youtube1080p(const std::string& outputPath) {
    RenderSettings s;
    s.outputPath = outputPath;
    s.width = 1920; s.height = 1080; s.frameRate = 30.0;
    s.videoBitrate = 8'000'000; s.videoCodec = "libx264"; s.audioCodec = "aac";
    return s;
}

RenderSettings ExportProfile::youtube4k(const std::string& outputPath) {
    RenderSettings s = youtube1080p(outputPath);
    s.width = 3840; s.height = 2160;
    s.videoBitrate = 35'000'000;
    return s;
}

RenderSettings ExportProfile::instagramReel(const std::string& outputPath) {
    RenderSettings s;
    s.outputPath = outputPath;
    s.width = 1080; s.height = 1920; s.frameRate = 30.0;
    s.videoBitrate = 5'000'000; s.videoCodec = "libx264"; s.audioCodec = "aac";
    return s;
}

RenderSettings ExportProfile::tiktok(const std::string& outputPath) {
    return instagramReel(outputPath); // same spec: 1080x1920 vertical, similar bitrate
}

RenderSettings ExportProfile::linkedIn(const std::string& outputPath) {
    RenderSettings s;
    s.outputPath = outputPath;
    s.width = 1080; s.height = 1080; s.frameRate = 30.0;
    s.videoBitrate = 6'000'000; s.videoCodec = "libx264"; s.audioCodec = "aac";
    return s;
}

std::vector<std::string> ExportProfile::availableProfileNames() {
    return {"YouTube 1080p", "YouTube 4K", "Instagram Reel", "TikTok", "LinkedIn"};
}

} // namespace hs
