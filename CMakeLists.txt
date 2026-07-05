cmake_minimum_required(VERSION 3.14)

project(log_analyzer
    VERSION 1.0.0
    DESCRIPTION "A C++ tool that parses build/test logs and classifies errors"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# ---- Core library ---------------------------------------------------------
# All the logic lives here (everything except main.cpp), so it can be reused
# and, importantly, unit-tested without going through the CLI.
add_library(loganalyzer_core
    src/LogCategory.cpp
    src/LogClassifier.cpp
    src/Report.cpp
    src/LogAnalyzer.cpp)

target_include_directories(loganalyzer_core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(loganalyzer_core PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(loganalyzer_core PRIVATE /W4)
else()
    target_compile_options(loganalyzer_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ---- CLI executable -------------------------------------------------------
add_executable(loganalyzer src/main.cpp)
target_link_libraries(loganalyzer PRIVATE loganalyzer_core)

# ---- Tests ----------------------------------------------------------------
option(BUILD_TESTING "Build the unit tests" ON)

if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
    # Keep GoogleTest from overriding this project's compiler/runtime settings.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(loganalyzer_tests
        tests/test_classifier.cpp
        tests/test_analyzer.cpp)
    target_link_libraries(loganalyzer_tests
        PRIVATE loganalyzer_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(loganalyzer_tests)
endif()
