
#pragma once

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace dste {

class RecentFileHistory final {
  public:
    using Clock = std::chrono::system_clock;
    using TimePoint = Clock::time_point;

    explicit RecentFileHistory(std::size_t maximumEntries = 10);

    void add(const std::filesystem::path& filePath, TimePoint openedAt = Clock::now());

    void setMaximumEntries(std::size_t maximumEntries);

    [[nodiscard]] std::size_t maximumEntries() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] bool empty() const noexcept;

    [[nodiscard]] const std::vector<std::filesystem::path>& paths() const noexcept;

    [[nodiscard]] std::optional<TimePoint>
    lastOpenedAt(const std::filesystem::path& filePath) const;

    [[nodiscard]] std::optional<std::filesystem::path>
    findByFilename(std::string_view filename) const;

  private:
    [[nodiscard]] static std::filesystem::path normalizePath(const std::filesystem::path& filePath);

    std::size_t maximumEntries_;
    std::vector<std::filesystem::path> paths_;
    std::unordered_map<std::filesystem::path, TimePoint> timestamps_;
};

} // namespace dste
