#include <gtest/gtest.h>
#include "RuleParser.h"

using namespace hs;

TEST(RuleParser, ParsesSilenceCutRule) {
    auto result = RuleParser::parse("WHEN silence > 500ms\nCUT");
    ASSERT_TRUE(result.isOk());
    ASSERT_EQ(result.value().size(), 1u);

    const Rule& rule = result.value().front();
    EXPECT_EQ(rule.condition.metric, ConditionMetric::Silence);
    EXPECT_EQ(rule.condition.comparator, Comparator::GreaterThan);
    EXPECT_DOUBLE_EQ(rule.condition.threshold, 500.0);
    EXPECT_EQ(rule.action.type, ActionType::Cut);
}

TEST(RuleParser, ParsesTransitionRuleWithStringArg) {
    auto result = RuleParser::parse("WHEN scene_change\nADD_TRANSITION fade");
    ASSERT_TRUE(result.isOk());
    const Rule& rule = result.value().front();
    EXPECT_EQ(rule.condition.metric, ConditionMetric::SceneChange);
    EXPECT_EQ(rule.condition.comparator, Comparator::Always);
    EXPECT_EQ(rule.action.type, ActionType::AddTransition);
    EXPECT_EQ(rule.action.stringArg, "fade");
}

TEST(RuleParser, ParsesMultipleRulesInSequence) {
    std::string source =
        "WHEN silence > 500ms\nCUT\n\n"
        "WHEN motion > 75\nSPEED 1.25x\n\n"
        "WHEN brightness < 40\nEXPOSURE +15";

    auto result = RuleParser::parse(source);
    ASSERT_TRUE(result.isOk());
    ASSERT_EQ(result.value().size(), 3u);

    EXPECT_EQ(result.value()[1].action.type, ActionType::Speed);
    EXPECT_DOUBLE_EQ(result.value()[1].action.numericArg, 1.25);

    EXPECT_EQ(result.value()[2].condition.metric, ConditionMetric::Brightness);
    EXPECT_EQ(result.value()[2].condition.comparator, Comparator::LessThan);
    EXPECT_DOUBLE_EQ(result.value()[2].action.numericArg, 15.0);
}

TEST(RuleParser, RejectsUnknownMetric) {
    auto result = RuleParser::parse("WHEN not_a_real_metric > 5\nCUT");
    EXPECT_TRUE(result.isErr());
}
