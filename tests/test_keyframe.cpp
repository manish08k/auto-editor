#include <gtest/gtest.h>
#include "Keyframe.h"

using namespace hs;

TEST(KeyframeTrack, InterpolatesLinearlyBetweenTwoKeyframes) {
    KeyframeTrack track;
    track.addKeyframe({0, 0.0, InterpolationType::Linear});
    track.addKeyframe({1'000'000, 100.0, InterpolationType::Linear});

    EXPECT_DOUBLE_EQ(track.valueAt(0), 0.0);
    EXPECT_DOUBLE_EQ(track.valueAt(1'000'000), 100.0);
    EXPECT_DOUBLE_EQ(track.valueAt(500'000), 50.0);
}

TEST(KeyframeTrack, ClampsBeforeFirstAndAfterLastKeyframe) {
    KeyframeTrack track;
    track.addKeyframe({1'000'000, 10.0, InterpolationType::Linear});
    track.addKeyframe({2'000'000, 20.0, InterpolationType::Linear});

    EXPECT_DOUBLE_EQ(track.valueAt(0), 10.0);
    EXPECT_DOUBLE_EQ(track.valueAt(5'000'000), 20.0);
}

TEST(KeyframeTrack, HoldInterpolationDoesNotInterpolate) {
    KeyframeTrack track;
    track.addKeyframe({0, 5.0, InterpolationType::Hold});
    track.addKeyframe({1'000'000, 50.0, InterpolationType::Linear});

    EXPECT_DOUBLE_EQ(track.valueAt(500'000), 5.0);
}
