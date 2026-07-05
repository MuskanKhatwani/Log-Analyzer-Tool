#include "loganalyzer/LogAnalyzer.hpp"

#include <gtest/gtest.h>

#include <sstream>

using loganalyzer::Category;
using loganalyzer::LogAnalyzer;
using loganalyzer::Report;

TEST(AnalyzerTest, CountsEachCategory) {
    std::istringstream log(
        "Compiling main.cpp\n"
        "main.cpp:10:5: error: 'x' was not declared\n"
        "main.cpp:5:1: warning: unused variable 'y'\n"
        "undefined reference to `foo()'\n"
        "[  FAILED  ] Suite.Case\n");

    LogAnalyzer analyzer;
    const Report report = analyzer.analyze(log);

    EXPECT_EQ(report.count(Category::Error), 1u);
    EXPECT_EQ(report.count(Category::Warning), 1u);
    EXPECT_EQ(report.count(Category::LinkerError), 1u);
    EXPECT_EQ(report.count(Category::TestFailure), 1u);
    EXPECT_EQ(report.count(Category::Info), 1u); // the "Compiling" line
}

TEST(AnalyzerTest, SkipsBlankLinesButKeepsLineNumbers) {
    std::istringstream log(
        "line one\n"
        "\n"
        "   \n"
        "main.cpp:9:9: error: boom\n");

    LogAnalyzer analyzer;
    const Report report = analyzer.analyze(log);

    // Two non-blank lines recorded.
    ASSERT_EQ(report.total(), 2u);
    // The error is on physical line 4, not line 2.
    const auto errors = report.by_category(Category::Error);
    ASSERT_EQ(errors.size(), 1u);
    EXPECT_EQ(errors.front().line_number, 4u);
}

TEST(AnalyzerTest, HasFailuresIsTrueWhenErrorsPresent) {
    std::istringstream log("main.cpp:1:1: error: nope\n");
    LogAnalyzer analyzer;
    EXPECT_TRUE(analyzer.analyze(log).has_failures());
}

TEST(AnalyzerTest, HasFailuresIsFalseForCleanLog) {
    std::istringstream log(
        "Compiling ...\n"
        "main.cpp:5:1: warning: minor\n"
        "Build succeeded: 0 errors\n");
    LogAnalyzer analyzer;
    // Warnings alone do not count as failures.
    EXPECT_FALSE(analyzer.analyze(log).has_failures());
}
