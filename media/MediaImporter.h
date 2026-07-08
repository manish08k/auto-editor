#pragma once
#include "MediaClip.h"
#include "Result.h"
#include <vector>
#include <string>

namespace hs {

// Entry point for "Media Import" (drag & drop / file dialog). Validates
// extensions against the supported-format list from the spec, then
// delegates to MediaProbe for each accepted file.
class MediaImporter {
public:
    static bool isSupportedExtension(const std::string& path);
    static std::vector<Result<MediaClip>> importFiles(const std::vector<std::string>& paths);

private:
    static const std::vector<std::string>& supportedExtensions();
};

} // namespace hs
