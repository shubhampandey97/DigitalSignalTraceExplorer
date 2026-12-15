#include "dste/core/AppSettings.h"

#include "dste/core/ProjectError.h"

namespace dste {
namespace {

constexpr auto kThemeKey = "appearance/theme";
constexpr auto kDefaultTheme = "system";

constexpr auto kRecentFileLimitKey = "files/recentFileLimit";
constexpr int kDefaultRecentFileLimit = 10;
constexpr int kMinimumRecentFileLimit = 0;
constexpr int kMaximumRecentFileLimit = 50;

} // namespace

AppSettings::AppSettings() = default;

AppSettings::AppSettings(const QString& fileName) : settings_(fileName, QSettings::IniFormat) {}

QString AppSettings::theme() const {
    return settings_.value(QString::fromLatin1(kThemeKey), QString::fromLatin1(kDefaultTheme))
        .toString();
}

void AppSettings::setTheme(const QString& themeValue) {
    if (themeValue != QStringLiteral("system") && themeValue != QStringLiteral("light") &&
        themeValue != QStringLiteral("dark")) {
        throw ProjectError("Invalid theme. Expected system, light, or dark.");
    }

    settings_.setValue(QString::fromLatin1(kThemeKey), themeValue);
}

int AppSettings::recentFileLimit() const {
    return settings_.value(QString::fromLatin1(kRecentFileLimitKey), kDefaultRecentFileLimit)
        .toInt();
}

void AppSettings::setRecentFileLimit(int limit) {
    if (limit < kMinimumRecentFileLimit || limit > kMaximumRecentFileLimit) {
        throw ProjectError("Recent file limit must be between 0 and 50.");
    }

    settings_.setValue(QString::fromLatin1(kRecentFileLimitKey), limit);
}

void AppSettings::sync() {
    settings_.sync();

    if (settings_.status() != QSettings::NoError) {
        throw ProjectError("Unable to save application settings.");
    }
}

} // namespace dste
