#include "RuleEngine.h"
#include "Logger.h"

namespace hs {

bool RuleEngine::conditionMet(const Condition& condition, const AnalysisContext&,
                               int64_t, double sampleValue) const {
    switch (condition.comparator) {
        case Comparator::GreaterThan: return sampleValue > condition.threshold;
        case Comparator::LessThan:    return sampleValue < condition.threshold;
        case Comparator::Equals:      return sampleValue == condition.threshold;
        case Comparator::Always:      return true;
    }
    return false;
}

int RuleEngine::apply(Track& track, const AnalysisContext& analysis) const {
    int editsApplied = 0;

    for (const auto& rule : m_rules) {
        switch (rule.condition.metric) {

        case ConditionMetric::Silence:
            for (const auto& region : analysis.silentRegions) {
                double durationMs = (region.endMicros - region.startMicros) / 1000.0;
                if (conditionMet(rule.condition, analysis, region.startMicros, durationMs)) {
                    if (rule.action.type == ActionType::Cut) {
                        track.splitClipAt(region.startMicros);
                        track.splitClipAt(region.endMicros);
                        ++editsApplied;
                    }
                }
            }
            break;

        case ConditionMetric::SceneChange:
            for (const auto& change : analysis.sceneChanges) {
                if (rule.action.type == ActionType::AddTransition) {
                    // A real implementation hands this timestamp + rule.action.stringArg
                    // ("fade", "dissolve", ...) to the TransitionEngine to insert a
                    // transition spanning the cut point.
                    Log::info("Rule: insert '{}' transition at {}us",
                              rule.action.stringArg, change.timestampMicros);
                    ++editsApplied;
                }
            }
            break;

        case ConditionMetric::Export:
            if (rule.action.type == ActionType::AddWatermark) {
                Log::info("Rule: watermark '{}' will be applied at export", rule.action.stringArg);
                ++editsApplied;
            }
            break;

        case ConditionMetric::Motion:
        case ConditionMetric::Brightness:
            // Requires per-frame motion/brightness curves from a MotionAnalyzer /
            // BrightnessAnalyzer (histogram-based, same pattern as SceneDetector).
            // Left as an extension point — wire in analysis.motionCurve /
            // analysis.brightnessCurve once those analyzers are implemented.
            break;
        }
    }

    return editsApplied;
}

} // namespace hs
