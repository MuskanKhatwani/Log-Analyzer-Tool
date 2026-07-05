#include "loganalyzer/Report.hpp"

namespace loganalyzer {

void Report::add(std::size_t line_number, Category category, const std::string& text) {
    entries_.push_back(Entry{line_number, category, text});
    ++counts_[category];
}

std::size_t Report::count(Category category) const {
    const auto it = counts_.find(category);
    return it == counts_.end() ? 0 : it->second;
}

std::size_t Report::total() const {
    return entries_.size();
}

std::vector<Entry> Report::by_category(Category category) const {
    std::vector<Entry> result;
    for (const auto& entry : entries_) {
        if (entry.category == category) {
            result.push_back(entry);
        }
    }
    return result;
}

bool Report::has_failures() const {
    return count(Category::Error) > 0
        || count(Category::LinkerError) > 0
        || count(Category::TestFailure) > 0;
}

} // namespace loganalyzer
