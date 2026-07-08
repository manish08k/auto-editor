#pragma once
#include <string>
#include <cstdint>

namespace hs {

enum class MediaType { Video, Audio, Image, ImageSequence, Unknown };

// Metadata describing a single source media file on disk, as returned by
// MediaProbe. This is what gets wrapped by a timeline::Clip when placed
// on a track.
struct MediaClip {
    std::string filePath;
    MediaType type = MediaType::Unknown;

    int64_t durationMicros = 0;   // 0 for still images
    double frameRate = 0.0;       // e.g. 29.97
    int width = 0;
    int height = 0;

    int audioSampleRate = 0;
    int audioChannels = 0;

    std::string videoCodec;
    std::string audioCodec;
};

} // namespace hs
