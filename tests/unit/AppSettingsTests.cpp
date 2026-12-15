#include "dste/core/AppSettings.h"
#include "dste/core/ProjectError.h"

#include <gtest/gtest.h>

#include <QTemporaryDir>

#include <stdexcept>

constexpr int kTestRecentFileLimit = 25;

TEST(AppSettingsTests, ProvidesDefaultValues) {
    QTemporaryDir temporaryDirectory;
    ASSERT_TRUE(temporaryDirectory.isValid());

    const QString fileName = temporaryDirectory.filePath("settings.ini");
    const dste::AppSettings settings(fileName);

    EXPECT_EQ(settings.theme(), QStringLiteral("system"));
    EXPECT_EQ(settings.recentFileLimit(), 10);
}

TEST(AppSettingsTests, StoresAndLoadsTheme) {
    QTemporaryDir temporaryDirectory;
    ASSERT_TRUE(temporaryDirectory.isValid());

    const QString fileName = temporaryDirectory.filePath("settings.ini");

    {
        dste::AppSettings settings(fileName);
        settings.setTheme(QStringLiteral("dark"));
        settings.sync();
    }

    const dste::AppSettings loadedSettings(fileName);
    EXPECT_EQ(loadedSettings.theme(), QStringLiteral("dark"));
}

TEST(AppSettingsTests, StoresAndLoadsRecentFileLimit) {
    QTemporaryDir temporaryDirectory;
    ASSERT_TRUE(temporaryDirectory.isValid());

    const QString fileName = temporaryDirectory.filePath("settings.ini");

    {
        dste::AppSettings settings(fileName);
        settings.setRecentFileLimit(kTestRecentFileLimit);
        settings.sync();
    }

    const dste::AppSettings loadedSettings(fileName);
    EXPECT_EQ(loadedSettings.recentFileLimit(), kTestRecentFileLimit);
}

TEST(AppSettingsTests, RejectsInvalidTheme) {
    QTemporaryDir temporaryDirectory;
    ASSERT_TRUE(temporaryDirectory.isValid());

    dste::AppSettings settings(temporaryDirectory.filePath("settings.ini"));

    EXPECT_THROW(settings.setTheme(QStringLiteral("neon")), dste::ProjectError);
}

TEST(AppSettingsTests, RejectsRecentFileLimitOutsideRange) {
    QTemporaryDir temporaryDirectory;
    ASSERT_TRUE(temporaryDirectory.isValid());

    dste::AppSettings settings(temporaryDirectory.filePath("settings.ini"));

    EXPECT_THROW(settings.setRecentFileLimit(-1), dste::ProjectError);
    EXPECT_THROW(settings.setRecentFileLimit(51), dste::ProjectError);
}

TEST(AppSettingsTests, AcceptsRecentFileLimitBoundaries) {
    QTemporaryDir temporaryDirectory;
    ASSERT_TRUE(temporaryDirectory.isValid());

    dste::AppSettings settings(temporaryDirectory.filePath("settings.ini"));

    EXPECT_NO_THROW(settings.setRecentFileLimit(0));
    EXPECT_NO_THROW(settings.setRecentFileLimit(50));
}
