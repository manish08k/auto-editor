#pragma once
#include "Track.h"
#include <vector>
#include <memory>
#include <string>

namespace hs {

// Owns all tracks and global timeline settings (frame rate, resolution).
// This is what the Playback and Rendering engines walk to produce frames.
class Timeline {
public:
    Timeline(double frameRate = 30.0, int width = 1920, int height = 1080)
        : m_frameRate(frameRate), m_width(width), m_height(height) {}

    Track& addTrack(TrackType type, const std::string& name);
    const std::vector<std::unique_ptr<Track>>& tracks() const { return m_tracks; }

    double frameRate() const { return m_frameRate; }
    int width() const { return m_width; }
    int height() const { return m_height; }

    int64_t durationMicros() const;

private:
    double m_frameRate;
    int m_width;
    int m_height;
    std::vector<std::unique_ptr<Track>> m_tracks;
};

} // namespace hs
