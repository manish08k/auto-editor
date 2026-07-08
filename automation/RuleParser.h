#pragma once
#include "RuleTypes.h"
#include "Result.h"
#include <vector>
#include <string>

namespace hs {

// Parses the plain-text rule DSL into Rule structs. Deliberately small and
// dependency-free (hand-written recursive-descent-ish line parser) rather
// than pulling in a parser generator, since the grammar is tiny:
//
//   rule       := "WHEN" condition action
//   condition  := metric [comparator threshold]
//   action     := action_name [arg]
class RuleParser {
public:
    static Result<std::vector<Rule>> parse(const std::string& source);
    static std::string serialize(const std::vector<Rule>& rules);

private:
    static Result<Rule> parseLinePair(const std::string& whenLine, const std::string& actionLine);
};

} // namespace hs
