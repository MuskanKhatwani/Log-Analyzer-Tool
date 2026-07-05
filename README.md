# Log Analyzer

A small C++17 command-line tool that parses build and test logs and classifies
each line — compiler errors, linker errors, test failures, and warnings — then
prints a summary. It exits non-zero when a log contains failures, so it can gate
a CI step.

The logic lives in a small core library (`loganalyzer_core`) with a thin CLI on
top, so the classification rules are unit-tested directly with **GoogleTest**.
The project builds with **CMake**.

## Building

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

This requires CMake 3.14+ and a C++17 compiler (GCC, Clang, or MSVC).
GoogleTest is fetched automatically by CMake; no manual install needed.

## Running

```bash
# Analyze a log file
./build/loganalyzer samples/build.log

# Or pipe a build into it
make 2>&1 | ./build/loganalyzer
```

Example output:

```
==== Log Analysis Summary ====
Total lines analyzed : 13
Errors               : 3
Linker errors        : 1
Test failures        : 1
Warnings             : 1

Linker Error (1):
  line 7: main.cpp:20: undefined reference to `compute(int)'
...
```

Exit code is `1` when errors, linker errors, or test failures are present,
otherwise `0`.

## Running the tests

```bash
ctest --test-dir build --output-on-failure
```

## Project layout

```
include/loganalyzer/   Public headers
src/                   Library sources + CLI (main.cpp)
tests/                 GoogleTest unit tests
samples/               Example log to try the tool on
CMakeLists.txt         CMake build (library + CLI + tests)
```

## How it works

`LogClassifier` holds an ordered list of case-insensitive regex rules and
returns the first matching `Category` for a line (specific patterns such as
linker errors are checked before the generic "error", so they are not
swallowed). `LogAnalyzer` runs the classifier over a stream line by line and
collects the results into a `Report`, which keeps per-category counts and the
matching lines with their original line numbers.
