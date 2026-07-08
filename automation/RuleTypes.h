#pragma once
#include <string>
#include <variant>
#include <vector>

namespace hs {

// Models the rule DSL from the spec, e.g.:
//   WHEN silence > 500ms       CUT
//   WHEN scene_change          ADD_TRANSITION fade
//   WHEN motion > 75           SPEED 1.25x
//   WHEN brightness < 40       EXPOSURE +15
//   WHEN export                ADD_WATERMARK "Highh Studio"

enum class ConditionMetric { Silence, SceneChange, Motion, Brightness, Export };
enum class Comparator { GreaterThan, LessThan, Equals, Always };

struct Condition {
    ConditionMetric metric;
    Comparator comparator = Comparator::Always;
    double threshold = 0.0; // interpreted per-metric (ms, %, 0-255, ...)
};

enum class ActionType { Cut, AddTransition, Speed, Exposure, AddWatermark, Fade, Normalize };

struct Action {
    ActionType type;
    std::string stringArg;   // e.g. transition name, watermark text
    double numericArg = 0.0; // e.g. speed multiplier, exposure delta
};

struct Rule {
    Condition condition;
    Action action;
    std::string sourceText; // original line, kept for the rule editor UI
};

} // namespace hs
