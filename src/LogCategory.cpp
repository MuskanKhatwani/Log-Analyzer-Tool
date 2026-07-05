#include "loganalyzer/LogCategory.hpp"

namespace loganalyzer {

std::string to_string(Category category) {
    switch (category) {
        case Category::LinkerError:  return "Linker Error";
        case Category::TestFailure:  return "Test Failure";
        case Category::Error:        return "Error";
        case Category::Warning:      return "Warning";
        case Category::BuildSuccess: return "Build Success";
        case Category::Info:         return "Info";
    }
    return "Unknown";
}

} // namespace loganalyzer
