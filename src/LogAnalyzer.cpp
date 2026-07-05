#include "loganalyzer/LogAnalyzer.hpp"

#include <string>

namespace loganalyzer {

namespace {
// True if the string is empty or only whitespace.
bool is_blank(const std::string& s) {
    for (char c : s) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}
} // namespace

Report LogAnalyzer::analyze(std::istream& input) const {
    Report report;
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(input, line)) {
        ++line_number;
        if (is_blank(line)) {
            continue;
        }
        report.add(line_number, classifier_.classify(line), line);
    }

    return report;
}

} // namespace loganalyzer
