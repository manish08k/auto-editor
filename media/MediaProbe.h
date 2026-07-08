#pragma once
#include "MediaClip.h"
#include "Result.h"
#include <string>

namespace hs {

// Wraps libavformat to read container/stream metadata without decoding
// frames. This is the "Frame Extraction"/"Audio Extraction" precursor step
// referenced in the automatic-editing pipeline: probing happens first so
// downstream analysis knows what streams exist.
class MediaProbe {
public:
    static Result<MediaClip> probe(const std::string& filePath);

private:
    static MediaType classify(const std::string& videoCodec,
                               const std::string& audioCodec,
                               bool isStillImageContainer);
};

} // namespace hs
