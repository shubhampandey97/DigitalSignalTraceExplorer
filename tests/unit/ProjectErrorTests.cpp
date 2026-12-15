
#include "dste/core/ProjectError.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

TEST(ProjectErrorTests, PreservesErrorMessage) {
    const std::string expectedMessage = "Unable to open VCD file.";

    const dste::ProjectError error(expectedMessage);

    EXPECT_EQ(error.what(), expectedMessage);
}

TEST(ProjectErrorTests, CanBeCaughtAsStandardException) {
    EXPECT_THROW({ throw dste::ProjectError("File processing failed."); }, std::runtime_error);
}

TEST(ProjectErrorTests, SupportsEmptyErrorMessage) {
    const dste::ProjectError error("");

    EXPECT_STREQ(error.what(), "");
}
