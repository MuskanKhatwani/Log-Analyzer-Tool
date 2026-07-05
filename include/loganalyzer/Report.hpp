#pragma once

#include "loganalyzer/LogCategory.hpp"

#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace loganalyzer {

// A single classified line.
struct Entry {
    std::size_t line_number;
    Category category;
    std::string text;
};

// Aggregates classified lines: keeps every entry plus per-category counts.
class Report {
public:
    void add(std::size_t line_number, Category category, const std::string& text);

    // Number of entries with the given category (0 if none).
    std::size_t count(Category category) const;

    // Total number of entries recorded.
    std::size_t total() const;

    const std::vector<Entry>& entries() const { return entries_; }

    // All entries matching a category, in the order they appeared.
    std::vector<Entry> by_category(Category category) const;

    // True if the log contains anything that should fail a build/CI run
    // (errors, linker errors, or test failures).
    bool has_failures() const;

private:
    std::vector<Entry> entries_;
    std::map<Category, std::size_t> counts_;
};

} // namespace loganalyzer
