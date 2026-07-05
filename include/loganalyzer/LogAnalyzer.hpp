#pragma once

#include "loganalyzer/LogClassifier.hpp"
#include "loganalyzer/Report.hpp"

#include <istream>

namespace loganalyzer {

// Drives classification over a whole stream: reads it line by line, classifies
// each non-blank line, and collects the results into a Report.
class LogAnalyzer {
public:
    Report analyze(std::istream& input) const;

private:
    LogClassifier classifier_;
};

} // namespace loganalyzer
