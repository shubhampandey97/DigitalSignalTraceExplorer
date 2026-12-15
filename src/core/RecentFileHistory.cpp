
#include "dste/core/RecentFileHistory.h"

#include "dste/core/ProjectError.h"

#include <algorithm>
#include <system_error>
#include <utility>

namespace dste {

RecentFileHistory::RecentFileHistory(std::size_t maximumEntries)
    : maximumEntries_(maximumEntries) {}

void RecentFileHistory::add(const std::filesystem::path& filePath, TimePoint openedAt) {
    const std::filesystem::path normalizedPath = normalizePath(filePath);

    if (maximumEntries_ == 0) {
        return;
    }

    // Prepare the complete update without modifying the current state.
    auto updatedPaths = paths_;
    auto updatedTimestamps = timestamps_;

    const auto existing = updatedTimestamps.find(normalizedPath);

    if (existing != updatedTimestamps.end()) {
        updatedPaths.erase(std::remove(updatedPaths.begin(), updatedPaths.end(), normalizedPath),
                           updatedPaths.end());
    }

    updatedTimestamps.insert_or_assign(normalizedPath, openedAt);
    updatedPaths.insert(updatedPaths.begin(), normalizedPath);

    while (updatedPaths.size() > maximumEntries_) {
        updatedTimestamps.erase(updatedPaths.back());
        updatedPaths.pop_back();
    }

    // Commit only after all potentially throwing preparation has succeeded.
    paths_.swap(updatedPaths);
    timestamps_.swap(updatedTimestamps);
}

void RecentFileHistory::setMaximumEntries(std::size_t maximumEntries) {
    auto updatedPaths = paths_;
    auto updatedTimestamps = timestamps_;

    while (updatedPaths.size() > maximumEntries) {
        updatedTimestamps.erase(updatedPaths.back());
        updatedPaths.pop_back();
    }

    paths_.swap(updatedPaths);
    timestamps_.swap(updatedTimestamps);
    maximumEntries_ = maximumEntries;
}

std::size_t RecentFileHistory::maximumEntries() const noexcept {
    return maximumEntries_;
}

std::size_t RecentFileHistory::size() const noexcept {
    return paths_.size();
}

bool RecentFileHistory::empty() const noexcept {
    return paths_.empty();
}

const std::vector<std::filesystem::path>& RecentFileHistory::paths() const noexcept {
    return paths_;
}

std::optional<RecentFileHistory::TimePoint>
RecentFileHistory::lastOpenedAt(const std::filesystem::path& filePath) const {
    const std::filesystem::path normalizedPath = normalizePath(filePath);
    const auto found = timestamps_.find(normalizedPath);

    if (found == timestamps_.end()) {
        return std::nullopt;
    }

    return found->second;
}

std::optional<std::filesystem::path>
RecentFileHistory::findByFilename(std::string_view filename) const {
    for (const auto& path : paths_) {
        if (path.filename().u8string() == filename) {
            return path;
        }
    }

    return std::nullopt;
}

std::filesystem::path RecentFileHistory::normalizePath(const std::filesystem::path& filePath) {
    if (filePath.empty()) {
        throw ProjectError("File path must not be empty.");
    }

    std::error_code error;
    std::filesystem::path absolutePath = std::filesystem::absolute(filePath, error);

    if (error) {
        throw ProjectError("Unable to convert file path to an absolute path: " + error.message());
    }

    return absolutePath.lexically_normal();
}

} // namespace dste
