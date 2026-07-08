#include "MediaImporter.h"
#include "MediaProbe.h"
#include <algorithm>
#include <filesystem>

namespace hs {

const std::vector<std::string>& MediaImporter::supportedExtensions() {
    static const std::vector<std::string> exts = {
        ".mp4", ".mov", ".mkv", ".avi",
        ".mp3", ".wav",
        ".png", ".jpg", ".jpeg"
    };
    return exts;
}

bool MediaImporter::isSupportedExtension(const std::string& path) {
    std::string ext = std::filesystem::path(path).extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    const auto& exts = supportedExtensions();
    return std::find(exts.begin(), exts.end(), ext) != exts.end();
}

std::vector<Result<MediaClip>> MediaImporter::importFiles(const std::vector<std::string>& paths) {
    std::vector<Result<MediaClip>> results;
    results.reserve(paths.size());

    for (const auto& path : paths) {
        if (!isSupportedExtension(path)) {
            results.push_back(Result<MediaClip>::Err("Unsupported file type: " + path));
            continue;
        }
        results.push_back(MediaProbe::probe(path));
    }
    return results;
}

} // namespace hs
