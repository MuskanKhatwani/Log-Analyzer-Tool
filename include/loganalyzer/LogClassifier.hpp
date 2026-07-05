#pragma once

#include "loganalyzer/LogCategory.hpp"

#include <regex>
#include <string>
#include <vector>

namespace loganalyzer {

// Classifies a single log line into a Category by matching it against an
// ordered list of regex rules. The first rule that matches wins, so more
// specific patterns (e.g. linker errors) are placed before generic ones
// (e.g. any "error"). If nothing matches, the line is Info.
class LogClassifier {
public:
    // Constructs the classifier with a sensible default rule set covering
    // common C/C++ build and test output (GCC/Clang/MSVC, CTest, GoogleTest).
    LogClassifier();

    Category classify(const std::string& line) const;

private:
    struct Rule {
        std::regex pattern;
        Category category;
    };

    std::vector<Rule> rules_;
};

} // namespace loganalyzer
