#pragma once
#include "RuleTypes.h"
#include "Timeline.h"
#include "SceneDetector.h"
#include "SilenceDetector.h"
#include "BeatDetector.h"
#include <vector>
#include <string>

namespace hs {

// Analysis results gathered for one source clip before rules are applied.
// This is the output of the pipeline stages: Scene/Motion/Silence/Beat/
// Brightness detection, all deterministic/DSP/CV based (no AI).
struct AnalysisContext {
    std::vector<SceneDetector::SceneChange> sceneChanges;
    std::vector<SilenceDetector::SilentRegion> silentRegions;
    std::vector<int64_t> beatsMicros;
    // motion score / brightness curve would be added here by their
    // respective analyzers (MotionAnalyzer, BrightnessAnalyzer).
};

// Applies parsed Rules against an AnalysisContext to mutate a Track/Timeline:
// cutting at silence, inserting transitions at scene changes, ramping speed
// on high motion, adjusting exposure on low brightness, stamping watermarks
// on export. This is the "Rule Engine -> Timeline Generator" stage of the
// automatic-editing pipeline.
class RuleEngine {
public:
    explicit RuleEngine(std::vector<Rule> rules) : m_rules(std::move(rules)) {}

    // Returns the number of edits (cuts/transitions/property changes) applied.
    int apply(Track& track, const AnalysisContext& analysis) const;

private:
    bool conditionMet(const Condition& condition, const AnalysisContext& analysis,
                       int64_t timeMicros, double sampleValue) const;
    std::vector<Rule> m_rules;
};

} // namespace hs
