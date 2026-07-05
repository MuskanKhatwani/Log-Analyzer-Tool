#include "loganalyzer/LogClassifier.hpp"

namespace loganalyzer {

namespace {
// Case-insensitive ECMAScript regex helper.
std::regex make(const std::string& pattern) {
    return std::regex(pattern, std::regex::ECMAScript | std::regex::icase);
}
} // namespace

LogClassifier::LogClassifier() {
    // Order matters: the first match wins. Specific patterns come first so a
    // linker error or a test failure is not swallowed by the generic "error".
    rules_ = {
        // Linker errors (GCC/Clang: "undefined reference", MSVC: LNK####).
        {make(R"((undefined reference|unresolved external symbol|\bLNK[0-9]{3,}\b))"),
         Category::LinkerError},

        // Test failures (CTest / GoogleTest / generic).
        {make(R"((\[\s*FAILED\s*\]|tests? failed|assertion failed|FAIL:))"),
         Category::TestFailure},

        // Compiler / generic errors (GCC/Clang "error:", MSVC C####, "fatal error").
        {make(R"((\berror\b|\bfatal error\b|\bC[0-9]{4}\b))"),
         Category::Error},

        // Warnings.
        {make(R"((\bwarning\b))"),
         Category::Warning},

        // Successful build markers.
        {make(R"((build succeeded|build successful|0 errors|== passed))"),
         Category::BuildSuccess},
    };
}

Category LogClassifier::classify(const std::string& line) const {
    for (const auto& rule : rules_) {
        if (std::regex_search(line, rule.pattern)) {
            return rule.category;
        }
    }
    return Category::Info;
}

} // namespace loganalyzer
