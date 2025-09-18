/**
 * @file path.cpp
 * @brief Implements the Path class for filesystem path manipulations.
 */
#include "core/filesystem/path.hpp"

#include <string>

namespace core::filesystem {

Path::Path(const std::string& path_string) : path_(path_string) {}

Path::~Path() = default;

auto Path::ConvertToString() const -> std::string { return path_.string(); }

auto Path::operator/(const Path& appended_path) const -> Path {
  return Path((path_ / appended_path.path_).string());
}

auto Path::GetFilename() const -> Path {
  return Path(path_.filename().string());
}

auto Path::GetExtension() const -> std::string {
  return path_.extension().string();
}

}  // namespace core::filesystem
