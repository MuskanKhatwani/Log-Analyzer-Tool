#pragma once

#include <string>

namespace loganalyzer {

// The kinds of log line the analyzer recognizes. Order is not significant here;
// classification priority is decided by the rule order in LogClassifier.
enum class Category {
    LinkerError,
    TestFailure,
    Error,
    Warning,
    BuildSuccess,
    Info
};

// Human-readable name, used in reports.
std::string to_string(Category category);

} // namespace loganalyzer
