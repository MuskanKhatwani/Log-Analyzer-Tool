#include "loganalyzer/LogClassifier.hpp"

#include <gtest/gtest.h>

using loganalyzer::Category;
using loganalyzer::LogClassifier;

class ClassifierTest : public ::testing::Test {
protected:
    LogClassifier classifier;
};

TEST_F(ClassifierTest, DetectsGccCompilerError) {
    EXPECT_EQ(classifier.classify("main.cpp:10:5: error: 'x' was not declared"),
              Category::Error);
}

TEST_F(ClassifierTest, DetectsMsvcCompilerError) {
    EXPECT_EQ(classifier.classify("main.cpp(10): error C2065: 'x': undeclared identifier"),
              Category::Error);
}

TEST_F(ClassifierTest, DetectsGccLinkerError) {
    EXPECT_EQ(classifier.classify("undefined reference to `foo()'"),
              Category::LinkerError);
}

TEST_F(ClassifierTest, DetectsMsvcLinkerError) {
    EXPECT_EQ(classifier.classify("error LNK2019: unresolved external symbol"),
              Category::LinkerError);
}

TEST_F(ClassifierTest, LinkerErrorTakesPriorityOverGenericError) {
    // The line contains the word "error" but should be a LinkerError.
    EXPECT_EQ(classifier.classify("fatal error LNK1120: 1 unresolved externals"),
              Category::LinkerError);
}

TEST_F(ClassifierTest, DetectsGoogleTestFailure) {
    EXPECT_EQ(classifier.classify("[  FAILED  ] MySuite.MyCase (0 ms)"),
              Category::TestFailure);
}

TEST_F(ClassifierTest, DetectsWarning) {
    EXPECT_EQ(classifier.classify("main.cpp:5:1: warning: unused variable 'y'"),
              Category::Warning);
}

TEST_F(ClassifierTest, DetectsBuildSuccess) {
    EXPECT_EQ(classifier.classify("Build succeeded: 0 errors, 0 warnings"),
              Category::BuildSuccess);
}

TEST_F(ClassifierTest, ClassificationIsCaseInsensitive) {
    EXPECT_EQ(classifier.classify("ERROR: something broke"), Category::Error);
    EXPECT_EQ(classifier.classify("Warning: heads up"), Category::Warning);
}

TEST_F(ClassifierTest, UnrecognizedLineIsInfo) {
    EXPECT_EQ(classifier.classify("Compiling module foo ..."), Category::Info);
}
