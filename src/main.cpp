#include "loganalyzer/LogAnalyzer.hpp"
#include "loganalyzer/LogCategory.hpp"
#include "loganalyzer/Report.hpp"

#include <fstream>
#include <iostream>
#include <string>

namespace {

void print_section(const loganalyzer::Report& report, loganalyzer::Category category) {
    const auto entries = report.by_category(category);
    if (entries.empty()) {
        return;
    }
    std::cout << "\n" << loganalyzer::to_string(category)
              << " (" << entries.size() << "):\n";
    for (const auto& e : entries) {
        std::cout << "  line " << e.line_number << ": " << e.text << "\n";
    }
}

void print_report(const loganalyzer::Report& report) {
    std::cout << "==== Log Analysis Summary ====\n";
    std::cout << "Total lines analyzed : " << report.total() << "\n";
    std::cout << "Errors               : " << report.count(loganalyzer::Category::Error) << "\n";
    std::cout << "Linker errors        : " << report.count(loganalyzer::Category::LinkerError) << "\n";
    std::cout << "Test failures        : " << report.count(loganalyzer::Category::TestFailure) << "\n";
    std::cout << "Warnings             : " << report.count(loganalyzer::Category::Warning) << "\n";

    print_section(report, loganalyzer::Category::LinkerError);
    print_section(report, loganalyzer::Category::TestFailure);
    print_section(report, loganalyzer::Category::Error);
    print_section(report, loganalyzer::Category::Warning);
}

} // namespace

int main(int argc, char** argv) {
    loganalyzer::LogAnalyzer analyzer;
    loganalyzer::Report report;

    if (argc > 1) {
        std::ifstream file(argv[1]);
        if (!file) {
            std::cerr << "error: cannot open file '" << argv[1] << "'\n";
            return 2;
        }
        report = analyzer.analyze(file);
    } else {
        // No file given: read from stdin so the tool can be piped into.
        report = analyzer.analyze(std::cin);
    }

    print_report(report);

    // Non-zero exit if the log contains failures, so it can gate a CI step.
    return report.has_failures() ? 1 : 0;
}
