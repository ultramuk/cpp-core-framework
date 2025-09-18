#include <core/configuration/reader.hpp>
#include <core/filesystem/path.hpp>

#include <cstdint>
#include <iostream>
#include <optional>

auto main() -> int {
  std::cout << "=== C++ Core Framework - Configuration Demo ===\n\n";

  // Load configuration from YAML file (using copy in build directory)
  const core::filesystem::Path ConfigPath("demo_config.yaml");
  std::cout << "Loading configuration file: " << ConfigPath.ConvertToString() << "\n\n";

  auto config = core::configuration::Reader::LoadFromFile(ConfigPath);

  // Check if configuration load was successful
  if (config.GetError() != core::configuration::Reader::Error::kSuccess) {
    std::cout << "Configuration file load failed!\n";
    std::cout << "Please check if 'demo_config.yaml' file exists in the same directory as the executable.\n";
    std::cout << "Please check if CMake automatically copied the configuration file.\n";
    return 1;
  }

  std::cout << "Configuration loaded successfully!\n\n";

  // Demonstrate reading various types of values
  std::cout << "Reading configuration values:\n";

  // Read application settings
  auto app_name = config.Read<std::string>("application.name");
  if (app_name.has_value()) {
    std::cout << "Application name: " << app_name.value() << "\n";
  }

  auto app_version = config.Read<std::string>("application.version");
  if (app_version.has_value()) {
    std::cout << "Application version: " << app_version.value() << "\n";
  }

  auto debug_enabled = config.Read<bool>("application.debug");
  if (debug_enabled.has_value()) {
    std::cout << "Debug mode: " << (debug_enabled.value() ? "enabled" : "disabled")
              << "\n";
  }

  std::cout << "\n";

  // Read server settings
  auto server_host = config.Read<std::string>("server.host");
  if (server_host.has_value()) {
    std::cout << "Server host: " << server_host.value() << "\n";
  }

  auto server_port = config.Read<std::int64_t>("server.port");
  if (server_port.has_value()) {
    std::cout << "Server port: " << server_port.value() << "\n";
  }

  auto max_connections = config.Read<std::int64_t>("server.max_connections");
  if (max_connections.has_value()) {
    std::cout << "Max connections: " << max_connections.value() << "\n";
  }

  std::cout << "\n";

  // Read database settings
  auto db_url = config.Read<std::string>("database.url");
  if (db_url.has_value()) {
    std::cout << "Database URL: " << db_url.value() << "\n";
  }

  auto db_timeout = config.Read<double>("database.timeout");
  if (db_timeout.has_value()) {
    std::cout << "Database timeout: " << db_timeout.value() << " seconds\n";
  }

  std::cout << "\n";

  // Demonstrate error handling for non-existent keys
  std::cout << "Error handling demonstration:\n";
  auto missing_key = config.Read<std::string>("nonexistent.key");
  if (!missing_key.has_value()) {
    std::cout << "'nonexistent.key' not found (expected)\n";
  }

  std::cout << "\nDemo complete! The configuration system successfully loaded and parsed the YAML file.\n";

  return 0;
}