#include "dste/core/Logging.h"

#include <gtest/gtest.h>

TEST(LoggingTests, CoreCategoryHasExpectedName) {
    EXPECT_STREQ(logCore().categoryName(), "dste.core");
}

TEST(LoggingTests, UiCategoryHasExpectedName) {
    EXPECT_STREQ(logUi().categoryName(), "dste.ui");
}

TEST(LoggingTests, CategoriesAreAvailable) {
    EXPECT_NE(logCore().categoryName(), nullptr);
    EXPECT_NE(logUi().categoryName(), nullptr);
}
