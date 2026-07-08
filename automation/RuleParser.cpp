#include "RuleParser.h"
#include <sstream>
#include <algorithm>
#include <cctype>

namespace hs {

static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static ConditionMetric parseMetric(const std::string& token) {
    if (token == "silence") return ConditionMetric::Silence;
    if (token == "scene_change") return ConditionMetric::SceneChange;
    if (token == "motion") return ConditionMetric::Motion;
    if (token == "brightness") return ConditionMetric::Brightness;
    if (token == "export") return ConditionMetric::Export;
    throw std::runtime_error("Unknown condition metric: " + token);
}

static ActionType parseActionType(const std::string& token) {
    if (token == "CUT") return ActionType::Cut;
    if (token == "ADD_TRANSITION") return ActionType::AddTransition;
    if (token == "SPEED") return ActionType::Speed;
    if (token == "EXPOSURE") return ActionType::Exposure;
    if (token == "ADD_WATERMARK") return ActionType::AddWatermark;
    if (token == "FADE") return ActionType::Fade;
    if (token == "NORMALIZE") return ActionType::Normalize;
    throw std::runtime_error("Unknown action: " + token);
}

Result<Rule> RuleParser::parseLinePair(const std::string& whenLine, const std::string& actionLine) {
    try {
        std::istringstream whenStream(whenLine);
        std::string keyword, metricToken, comparatorToken, thresholdToken;
        whenStream >> keyword; // "WHEN"
        whenStream >> metricToken;

        Condition condition;
        condition.metric = parseMetric(metricToken);

        if (whenStream >> comparatorToken) {
            if (comparatorToken == ">") condition.comparator = Comparator::GreaterThan;
            else if (comparatorToken == "<") condition.comparator = Comparator::LessThan;
            else if (comparatorToken == "==") condition.comparator = Comparator::Equals;

            whenStream >> thresholdToken;
            // strip trailing unit suffixes like "ms", "x", "%"
            std::string numeric;
            for (char c : thresholdToken) {
                if (std::isdigit(c) || c == '.' || c == '-') numeric += c;
            }
            if (!numeric.empty()) condition.threshold = std::stod(numeric);
        } else {
            condition.comparator = Comparator::Always;
        }

        std::istringstream actionStream(actionLine);
        std::string actionToken, argToken;
        actionStream >> actionToken;

        Action action;
        action.type = parseActionType(actionToken);

        std::string rest;
        std::getline(actionStream, rest);
        rest = trim(rest);

        if (!rest.empty()) {
            if (rest.front() == '"') {
                action.stringArg = rest.substr(1, rest.size() - 2);
            } else {
                std::string numeric;
                for (char c : rest) {
                    if (std::isdigit(c) || c == '.' || c == '-' || c == '+') numeric += c;
                }
                if (!numeric.empty()) action.numericArg = std::stod(numeric);
                else action.stringArg = rest;
            }
        }

        Rule rule;
        rule.condition = condition;
        rule.action = action;
        rule.sourceText = trim(whenLine) + "\n" + trim(actionLine);
        return Result<Rule>::Ok(rule);

    } catch (const std::exception& e) {
        return Result<Rule>::Err(std::string("Rule parse error: ") + e.what());
    }
}

Result<std::vector<Rule>> RuleParser::parse(const std::string& source) {
    std::vector<Rule> rules;
    std::istringstream stream(source);
    std::string line;
    std::vector<std::string> nonEmptyLines;

    while (std::getline(stream, line)) {
        std::string t = trim(line);
        if (!t.empty()) nonEmptyLines.push_back(t);
    }

    for (size_t i = 0; i + 1 < nonEmptyLines.size(); i += 2) {
        auto result = parseLinePair(nonEmptyLines[i], nonEmptyLines[i + 1]);
        if (result.isErr()) return Result<std::vector<Rule>>::Err(result.error());
        rules.push_back(result.value());
    }
    return Result<std::vector<Rule>>::Ok(rules);
}

std::string RuleParser::serialize(const std::vector<Rule>& rules) {
    std::ostringstream out;
    for (const auto& rule : rules) out << rule.sourceText << "\n\n";
    return out.str();
}

} // namespace hs
