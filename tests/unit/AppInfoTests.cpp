#include "dste/AppInfo.h"

#include <gtest/gtest.h>

TEST(AppInfoTests, ApplicationNameIsDefined) {
    EXPECT_STREQ(dste::kApplicationName, "Digital Signal Trace Explorer");
}

TEST(AppInfoTests, ApplicationVersionIsDefined) {
    EXPECT_STREQ(dste::kApplicationVersion, "0.1.0");
}
