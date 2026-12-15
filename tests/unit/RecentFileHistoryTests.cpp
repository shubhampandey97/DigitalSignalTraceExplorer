
#include "dste/core/ProjectError.h"
#include "dste/core/RecentFileHistory.h"

#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <string_view>

#include <QTemporaryDir>

constexpr std::size_t kExpandedMaximumEntries = 5;

namespace {

using dste::RecentFileHistory;
using namespace std::chrono_literals;

TEST(RecentFileHistoryTests, StartsEmpty) {
    const RecentFileHistory history;

    EXPECT_TRUE(history.empty());
    EXPECT_EQ(history.size(), 0U);
    EXPECT_EQ(history.maximumEntries(), 10U);
}

TEST(RecentFileHistoryTests, StoresAbsoluteNormalizedPaths) {
    RecentFileHistory history;
    const std::filesystem::path input =
        std::filesystem::path(".") / "signals" / ".." / "capture.vcd";

    history.add(input);

    ASSERT_EQ(history.size(), 1U);
    EXPECT_TRUE(history.paths().front().is_absolute());
    EXPECT_EQ(history.paths().front().filename(), "capture.vcd");
    EXPECT_EQ(history.paths().front(), history.paths().front().lexically_normal());
}

TEST(RecentFileHistoryTests, MostRecentlyAddedPathAppearsFirst) {
    RecentFileHistory history;

    history.add("first.vcd");
    history.add("second.vcd");

    ASSERT_EQ(history.size(), 2U);
    EXPECT_EQ(history.paths()[0].filename(), "second.vcd");
    EXPECT_EQ(history.paths()[1].filename(), "first.vcd");
}

TEST(RecentFileHistoryTests, AddingDuplicateMovesPathToFront) {
    RecentFileHistory history;

    history.add("first.vcd");
    history.add("second.vcd");
    history.add("first.vcd");

    ASSERT_EQ(history.size(), 2U);
    EXPECT_EQ(history.paths()[0].filename(), "first.vcd");
    EXPECT_EQ(history.paths()[1].filename(), "second.vcd");
}

TEST(RecentFileHistoryTests, RespectsMaximumEntryCount) {
    RecentFileHistory history(2);

    history.add("first.vcd");
    history.add("second.vcd");
    history.add("third.vcd");

    ASSERT_EQ(history.size(), 2U);
    EXPECT_EQ(history.paths()[0].filename(), "third.vcd");
    EXPECT_EQ(history.paths()[1].filename(), "second.vcd");
}

TEST(RecentFileHistoryTests, ZeroMaximumEntriesStoresNothing) {
    RecentFileHistory history(0);

    history.add("capture.vcd");

    EXPECT_TRUE(history.empty());
}

TEST(RecentFileHistoryTests, ReducingMaximumRemovesOldestEntries) {
    RecentFileHistory history;

    history.add("first.vcd");
    history.add("second.vcd");
    history.add("third.vcd");

    history.setMaximumEntries(2);

    ASSERT_EQ(history.size(), 2U);
    EXPECT_EQ(history.paths()[0].filename(), "third.vcd");
    EXPECT_EQ(history.paths()[1].filename(), "second.vcd");
}

TEST(RecentFileHistoryTests, RejectsEmptyPath) {
    RecentFileHistory history;

    EXPECT_THROW(history.add(std::filesystem::path{}), dste::ProjectError);
}

TEST(RecentFileHistoryTests, RecordsOpeningTimestamp) {
    RecentFileHistory history;
    const auto openedAt = RecentFileHistory::TimePoint{} + 42s;

    history.add("capture.vcd", openedAt);

    const auto timestamp = history.lastOpenedAt("capture.vcd");

    ASSERT_TRUE(timestamp.has_value());
    EXPECT_EQ(*timestamp, openedAt);
}

TEST(RecentFileHistoryTests, ReturnsEmptyOptionalForUnknownTimestamp) {
    const RecentFileHistory history;

    EXPECT_FALSE(history.lastOpenedAt("missing.vcd").has_value());
}

TEST(RecentFileHistoryTests, FindsFileByFilename) {
    RecentFileHistory history;
    history.add(std::filesystem::path("signals") / "capture.vcd");

    const auto found = history.findByFilename(std::string_view("capture.vcd"));

    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->filename(), "capture.vcd");
}

TEST(RecentFileHistoryTests, ReturnsEmptyOptionalForUnknownFilename) {
    RecentFileHistory history;
    history.add("capture.vcd");

    EXPECT_FALSE(history.findByFilename(std::string_view("missing.vcd")).has_value());
}

TEST(RecentFileHistoryTests, RetainsPathEvenWhenFileDoesNotExist) {
    QTemporaryDir temporaryDirectory;
    ASSERT_TRUE(temporaryDirectory.isValid());

    const std::filesystem::path path =
        std::filesystem::path(temporaryDirectory.path().toStdString()) /
        "nonexistent_capture_file.vcd";

    ASSERT_FALSE(std::filesystem::exists(path));

    RecentFileHistory history;
    history.add(path);

    ASSERT_EQ(history.size(), 1U);
    EXPECT_EQ(history.paths().front(), std::filesystem::absolute(path).lexically_normal());
}

TEST(RecentFileHistoryTests, UpdatingDuplicateRefreshesTimestamp) {
    RecentFileHistory history;
    const auto firstTime = RecentFileHistory::TimePoint{} + 10s;
    const auto secondTime = RecentFileHistory::TimePoint{} + 20s;

    history.add("capture.vcd", firstTime);
    history.add("capture.vcd", secondTime);

    const auto timestamp = history.lastOpenedAt("capture.vcd");

    ASSERT_TRUE(timestamp.has_value());
    EXPECT_EQ(*timestamp, secondTime);
    EXPECT_EQ(history.size(), 1U);
}

TEST(RecentFileHistoryTests, EvictedEntryHasNoTimestamp) {
    RecentFileHistory history(1);

    history.add("first.vcd");
    history.add("second.vcd");

    EXPECT_FALSE(history.lastOpenedAt("first.vcd").has_value());
    EXPECT_TRUE(history.lastOpenedAt("second.vcd").has_value());
}

TEST(RecentFileHistoryTests, SettingMaximumToZeroClearsHistory) {
    RecentFileHistory history;

    history.add("first.vcd");
    history.add("second.vcd");

    history.setMaximumEntries(0);

    EXPECT_TRUE(history.empty());
    EXPECT_EQ(history.maximumEntries(), 0U);
    EXPECT_FALSE(history.lastOpenedAt("first.vcd").has_value());
    EXPECT_FALSE(history.lastOpenedAt("second.vcd").has_value());
}

TEST(RecentFileHistoryTests, IncreasingMaximumPreservesExistingEntries) {
    RecentFileHistory history(2);

    history.add("first.vcd");
    history.add("second.vcd");

    history.setMaximumEntries(kExpandedMaximumEntries);

    EXPECT_EQ(history.maximumEntries(), kExpandedMaximumEntries);
    ASSERT_EQ(history.size(), 2U);
    EXPECT_EQ(history.paths()[0].filename(), "second.vcd");
    EXPECT_EQ(history.paths()[1].filename(), "first.vcd");
}

} // namespace
