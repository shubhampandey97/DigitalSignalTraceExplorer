#pragma once

#include <QSettings>
#include <QString>

namespace dste {

class AppSettings final {
  public:
    AppSettings();
    explicit AppSettings(const QString& fileName);

    [[nodiscard]] QString theme() const;
    void setTheme(const QString& theme);

    [[nodiscard]] int recentFileLimit() const;
    void setRecentFileLimit(int limit);

    void sync();

  private:
    QSettings settings_;
};

} // namespace dste
