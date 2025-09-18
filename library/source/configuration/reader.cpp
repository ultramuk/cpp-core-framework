/**
 * @file reader.cpp
 * @brief Implements the Reader class for YAML configuration parsing.
 */
#include "core/configuration/reader.hpp"

#include <fkYAML/exception.hpp>
#include <fkYAML/node.hpp>

#include <fstream>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <utility>

#include "core/filesystem/path.hpp"

namespace core::configuration {

/**
 * @class Reader::Implementation
 * @brief The private implementation of the Reader class.
 * @details This class holds the YAML node and the error state, hiding the
 *          fkYAML dependency from the header file.
 */
class Reader::Implementation {
 public:
  /**
   * @brief Constructs an implementation for a successful load.
   * @param root_node The root YAML node.
   */
  // NOLINTNEXTLINE(misc-include-cleaner)
  explicit Implementation(fkyaml::node&& root_node)
      : root_node_{std::move(root_node)}, error_{Error::kSuccess} {}

  /**
   * @brief Constructs an implementation for a failed load.
   * @param error The error that occurred.
   */
  explicit Implementation(Error error) : error_{error} {}

  /**
   * @brief Checks if the underlying YAML node is valid.
   * @return True if the state is kSuccess, false otherwise.
   */
  [[nodiscard]] auto IsValid() const -> bool {
    return error_ == Error::kSuccess;
  }

  /**
   * @brief Gets the current error state.
   * @return The error code.
   */
  [[nodiscard]] auto GetError() const -> Reader::Error { return error_; }

  /**
   * @brief Finds a node by a dot-separated key.
   * @param key The key to search for (e.g., "database.host").
   * @return A pointer to the found node, or nullptr if not found.
   */
  [[nodiscard]] auto FindNode(const std::string& key) const
      -> const fkyaml::node* {
    if (!IsValid()) {
      return nullptr;
    }

    const fkyaml::node* current_node = &root_node_;
    std::stringstream key_stream(key);
    std::string part;

    while (std::getline(key_stream, part, '.')) {
      if (!current_node->is_mapping()) {
        return nullptr;
      }
      if (!current_node->contains(part)) {
        return nullptr;
      }
      current_node = &(*current_node)[part];
    }
    return current_node;
  }

  /**
   * @brief Gets the root YAML node.
   *
   * @return A const reference to the root node.
   */
  [[nodiscard]] auto GetRootNode() const -> const fkyaml::node& {
    return root_node_;
  }

 private:
  fkyaml::node root_node_;
  Reader::Error error_;
};

/**
 * @brief Private constructor to create a Reader from an Implementation.
 * @param implementation A unique pointer to the implementation.
 */
Reader::Reader(std::unique_ptr<Implementation> implementation)
    : implementation_{std::move(implementation)} {}

Reader::~Reader() = default;

Reader::Reader(Reader&&) noexcept = default;
auto Reader::operator=(Reader&&) noexcept -> Reader& = default;

auto Reader::LoadFromFile(const core::filesystem::Path& path) -> Reader {
  std::ifstream file_stream(path.ConvertToString());
  if (!file_stream.good()) {
    return Reader(std::make_unique<Implementation>(Error::kFileNotFound));
  }

  try {
    fkyaml::node root_node = fkyaml::node::deserialize(file_stream);
    return Reader(std::make_unique<Implementation>(std::move(root_node)));
  } catch (const fkyaml::exception&) {
    return Reader(std::make_unique<Implementation>(Error::kInvalidYamlFormat));
  }
}

Reader::operator bool() const {
  return implementation_ && implementation_->IsValid();
}

auto Reader::GetError() const -> Error {
  // A moved-from Reader will have a null implementation. In this state, it is
  // invalid. We can treat it as having a kKeyNotFound error, as it holds no
  // valid node.
  if (!implementation_) {
    return Error::kKeyNotFound;
  }
  return implementation_->GetError();
}

auto Reader::GetNode(const std::string& key) const -> Reader {
  if (!implementation_ || !implementation_->IsValid()) {
    return Reader(std::make_unique<Implementation>(Error::kKeyNotFound));
  }

  const fkyaml::node* found_node = implementation_->FindNode(key);
  if (found_node == nullptr) {
    return Reader(std::make_unique<Implementation>(Error::kKeyNotFound));
  }

  // Create a new node by value to pass to the new Reader instance.
  return Reader(std::make_unique<Implementation>(fkyaml::node(*found_node)));
}

template <typename T>
auto Reader::Read(const std::string& key) const -> std::optional<T> {
  if (!implementation_ || !implementation_->IsValid()) {
    return std::nullopt;
  }

  const fkyaml::node* found_node = implementation_->FindNode(key);
  if (found_node == nullptr) {
    return std::nullopt;
  }

  try {
    return found_node->template get_value<T>();
  } catch (const fkyaml::exception&) {
    return std::nullopt;
  }
}

template auto Reader::Read<bool>(const std::string& key) const
    -> std::optional<bool>;
template auto Reader::Read<std::int64_t>(const std::string& key) const
    -> std::optional<std::int64_t>;
template auto Reader::Read<double>(const std::string& key) const
    -> std::optional<double>;
template auto Reader::Read<std::string>(const std::string& key) const
    -> std::optional<std::string>;

}  // namespace core::configuration
