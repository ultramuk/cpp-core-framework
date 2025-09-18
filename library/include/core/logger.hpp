/**
 * @file logger.hpp
 * @brief Defines a flexible logger class with multiple sink support.
 */
#ifndef CORE__LOGGER_HPP_
#define CORE__LOGGER_HPP_

#include <memory>
#include <string>

#include "core/filesystem/path.hpp"

namespace core {

/**
 * @class Logger
 * @brief A simple, self-contained logger class using the pImpl idiom.
 * @details This class provides logging facilities with different severity
 * levels. It is designed to be lightweight and flexible, allowing for the
 * addition of various logging sinks, such as file outputs. The logger's level
 * can be set to control the verbosity of the output.
 */
class Logger {
 public:
  /**
   * @enum Level
   * @brief Defines the severity levels for log messages.
   */
  enum class Level : std::uint8_t {
    kTrace = 0U,  ///< Detailed trace information.
    kDebug = 1U,  ///< Debug-level messages.
    kInfo = 2U,  ///< Informational messages.
    kWarn = 3U,  ///< Warnings that indicate potential issues.
    kError = 4U,  ///< Errors that affect functionality.
    kFatal = 5U  ///< Fatal errors that cause the application to terminate.
  };

  /**
   * @brief Constructs a logger with a given name and logging level.
   * @param logger_name The name of the logger, which will appear in logs.
   * @param level The minimum level of messages to be logged.
   */
  explicit Logger(const std::string& logger_name, Level level = Level::kInfo);

  /**
   * @brief Destructor.
   */
  ~Logger();

  Logger(const Logger&) = delete;
  auto operator=(const Logger&) -> Logger& = delete;
  Logger(Logger&&) noexcept = default;
  auto operator=(Logger&&) noexcept -> Logger& = default;

  /**
   * @brief Logs a message with the Trace severity level.
   * @param message The message to log.
   */
  void Trace(const std::string& message);

  /**
   * @brief Logs a message with the Debug severity level.
   * @param message The message to log.
   */
  void Debug(const std::string& message);

  /**
   * @brief Logs a message with the Info severity level.
   * @param message The message to log.
   */
  void Info(const std::string& message);

  /**
   * @brief Logs a message with the Warn severity level.
   * @param message The message to log.
   */
  void Warn(const std::string& message);

  /**
   * @brief Logs a message with the Error severity level.
   * @param message The message to log.
   */
  void Error(const std::string& message);

  /**
   * @brief Logs a message with the Fatal severity level.
   * @param message The message to log.
   */
  void Fatal(const std::string& message);

  /**
   * @brief Adds a file sink to the logger.
   * @details All subsequent log messages will be written to the specified file
   *          in addition to any other configured sinks.
   * @param file_path The path to the log file.
   */
  void AddFileSink(const core::filesystem::Path& file_path);

  /**
   * @brief Adds a console sink to the logger.
   * @details All subsequent log messages will be written to the console
   *          in addition to any other configured sinks.
   */
  void AddConsoleSink();

 private:
  /**
   * @brief Logs a message at the specified level.
   * @param level The severity level of the message.
   * @param message The message to log.
   */
  void Log(Level level, const std::string& message);

  class Implementation;
  std::unique_ptr<Implementation>
      logger_implementation_;  ///< Pointer to the private implementation
                               ///< (pImpl).
};

}  // namespace core

#endif  // CORE__LOGGER_HPP_
