/**
 * @file path.hpp
 * @brief Defines a wrapper class for std::filesystem::path.
 */
#ifndef CORE__FILESYSTEM__PATH_HPP_
#define CORE__FILESYSTEM__PATH_HPP_

#include <filesystem>
#include <string>

namespace core::filesystem {

/**
 * @brief A wrapper around std::filesystem::path to provide a simplified and
 *        consistent interface for path manipulations.
 * @details This class simplifies common operations such as path construction,
 *          concatenation, and component extraction (filename, extension).
 */
class Path {
 public:
  /**
   * @brief Constructs a Path from a std::string.
   * @param path_string The string representation of the path.
   */
  explicit Path(const std::string& path_string);

  /**
   * @brief Default constructor is deleted.
   * @details A Path object must be constructed from a string representation.
   *          This prevents the creation of an empty or uninitialized path.
   */
  Path() = delete;

  /**
   * @brief Default copy constructor.
   */
  Path(const Path&) = default;

  /**
   * @brief Default copy assignment operator.
   * @return A reference to this instance.
   */
  auto operator=(const Path&) -> Path& = default;

  /**
   * @brief Default move constructor.
   */
  Path(Path&&) noexcept = default;

  /**
   * @brief Default move assignment operator.
   * @return A reference to this instance.
   */
  auto operator=(Path&&) noexcept -> Path& = default;

  /**
   * @brief Default destructor.
   */
  ~Path();

  /**
   * @brief Converts the path to its string representation.
   * @details Provides the underlying path as a standard string, which can be
   *          used for display or with other APIs that require string inputs.
   * @return The path as a std::string.
   */
  [[nodiscard]] auto ConvertToString() const -> std::string;

  /**
   * @brief Appends a path component using the / operator.
   * @details This operator provides an intuitive way to construct new paths by
   *          appending segments, similar to how paths are written in a shell.
   *          It ensures that the path separator is handled correctly.
   * @param appended_path The path component to append.
   * @return A new Path object representing the combined path.
   */
  [[nodiscard]] auto operator/(const Path& appended_path) const -> Path;

  /**
   * @brief Extracts the filename component from the path.
   * @details The filename is the final component of the path, including its
   *          extension (e.g., "file.txt" from "/path/to/file.txt").
   * @return A new Path object containing only the filename.
   */
  [[nodiscard]] auto GetFilename() const -> Path;

  /**
   * @brief Extracts the extension from the path's filename.
   * @details The extension is the part of the filename after the last dot.
   *          If the filename starts with a dot and has no other dots (e.g.,
   *          ".bashrc"), it is considered to have no extension.
   * @return A string containing the extension, including the dot (e.g.,
   *          ".txt"). Returns an empty string if there is no extension.
   */
  [[nodiscard]] auto GetExtension() const -> std::string;

 private:
  std::filesystem::path path_;  ///< Internal storage for the filesystem path.
};

}  // namespace core::filesystem

#endif  // CORE__FILESYSTEM__PATH_HPP_
