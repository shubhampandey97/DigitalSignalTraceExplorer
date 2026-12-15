
#pragma once

#include <stdexcept>
#include <string>

namespace dste {

class ProjectError final : public std::runtime_error {
  public:
    explicit ProjectError(const std::string& message) : std::runtime_error(message) {}
};

} // namespace dste
