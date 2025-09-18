/**
 * @file reader.hpp
 * @brief Defines the Reader class for parsing YAML configuration files.
 */
#ifndef CORE__CONFIGURATION__READER_HPP_
#define CORE__CONFIGURATION__READER_HPP_

#include <memory>
#include <optional>
#include <string>

#include "core/filesystem/path.hpp"

namespace core::configuration {

/**
 * @class Reader
 * @brief A class for reading configuration values from a YAML file.
 */
class Reader {
 public:
  /**
   * @brief Defines the possible errors that can occur when reading a
   * configuration.
   */
  enum class Error : std::uint8_t {
    kSuccess,  ///< Operation was successful.
    kFileNotFound,  ///< The specified file could not be found.
    kInvalidYamlFormat,  ///< The file content is not valid YAML.
    kKeyNotFound  ///< The requested key does not exist.
  };
  /**
   * @brief Loads a configuration from a YAML file.
   * @param path The path to the YAML file.
   * @return A Reader object representing the loaded configuration.
   */
  static auto LoadFromFile(const core::filesystem::Path& path) -> Reader;

  // Rule of 5: Default move, delete copy
  Reader(const Reader&) = delete;
  auto operator=(const Reader&) -> Reader& = delete;

  /**
   * @brief Move constructor.
   */
  Reader(Reader&&) noexcept;

  /**
   * @brief Move assignment operator.
   *
   * @return A reference to this object.
   */
  auto operator=(Reader&&) noexcept -> Reader&;

  /**
   * @brief Destructor.
   */
  ~Reader();

  /**
   * @brief Checks if the reader is in a valid state.
   * @return True if the configuration was loaded successfully, false otherwise.
   */
  explicit operator bool() const;

  /**
   * @brief Gets the error that occurred during loading.
   * @return The error code.
   */
  [[nodiscard]] auto GetError() const -> Error;

  /**
   * @brief Reads a value of a specific type from the configuration.
   * @tparam T The type of the value to read.
   * @param key The key of the value to read.
   * @return An optional containing the value if found and the type matches,
   * otherwise nullopt.
   */
  template <typename T>
  [[nodiscard]] auto Read(const std::string& key) const -> std::optional<T>;

  /**
   * @brief Gets a new Reader for a sub-node in the configuration.
   * @param key The key of the sub-node.
   * @return A new Reader for the sub-node. If the key is not found, the
   * returned reader will be invalid.
   */
  [[nodiscard]] auto GetNode(const std::string& key) const -> Reader;

 private:
  class Implementation;
  explicit Reader(std::unique_ptr<Implementation> implementation);

  std::unique_ptr<Implementation> implementation_;
};

}  // namespace core::configuration

#endif  // CORE__CONFIGURATION__READER_HPP_
