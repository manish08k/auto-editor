#include <gtest/gtest.h>
#include "Timeline.h"
#include "MediaClip.h"

using namespace hs;

static std::shared_ptr<Clip> makeClip(const std::string& id, int64_t start, int64_t duration) {
    auto source = std::make_shared<MediaClip>();
    source->filePath = "/tmp/" + id + ".mp4";
    source->type = MediaType::Video;
    auto clip = std::make_shared<Clip>(id, source);
    clip->startMicros = start;
    clip->durationMicros = duration;
    clip->sourceOutMicros = duration;
    return clip;
}

TEST(Track, ClipAtFindsCorrectClip) {
    Track track(TrackType::Video, "V1");
    track.addClip(makeClip("a", 0, 1'000'000));
    track.addClip(makeClip("b", 1'000'000, 1'000'000));

    auto found = track.clipAt(500'000);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ((*found)->id(), "a");

    found = track.clipAt(1'500'000);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ((*found)->id(), "b");

    found = track.clipAt(5'000'000);
    EXPECT_FALSE(found.has_value());
}

TEST(Track, SplitClipAtDividesDurationCorrectly) {
    Track track(TrackType::Video, "V1");
    track.addClip(makeClip("a", 0, 1'000'000));

    ASSERT_TRUE(track.splitClipAt(400'000));
    ASSERT_EQ(track.clips().size(), 2u);
    EXPECT_EQ(track.clips()[0]->durationMicros, 400'000);
    EXPECT_EQ(track.clips()[1]->startMicros, 400'000);
    EXPECT_EQ(track.clips()[1]->durationMicros, 600'000);
}

TEST(Track, RippleDeleteShiftsSubsequentClips) {
    Track track(TrackType::Video, "V1");
    track.addClip(makeClip("a", 0, 1'000'000));
    track.addClip(makeClip("b", 1'000'000, 1'000'000));

    ASSERT_TRUE(track.rippleDelete("a"));
    ASSERT_EQ(track.clips().size(), 1u);
    EXPECT_EQ(track.clips()[0]->startMicros, 0);
}

TEST(Timeline, DurationMicrosReflectsLongestTrack) {
    Timeline timeline;
    Track& v1 = timeline.addTrack(TrackType::Video, "V1");
    v1.addClip(makeClip("a", 0, 2'000'000));
    v1.addClip(makeClip("b", 2'000'000, 3'000'000));

    EXPECT_EQ(timeline.durationMicros(), 5'000'000);
}
