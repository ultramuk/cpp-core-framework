/**
 * @file logger.cpp
 * @brief Unit tests for the Logger class.
 */
#include "core/logger.hpp"

#include <filesystem>
#include <fstream>
#include <functional>
#include <random>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "core/filesystem/path.hpp"

namespace {

// Helper function to generate random strings
std::string GenerateRandomString(size_t length) {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  static std::uniform_int_distribution<> dis('a', 'z');

  std::string result;
  result.reserve(length);
  for (size_t i = 0; i < length; ++i) {
    result += static_cast<char>(dis(gen));
  }
  return result;
}

// Helper function to generate random logger names
std::string GenerateRandomLoggerName() {
  return GenerateRandomString(8) + "_logger";
}

// Helper function to generate random log messages
std::string GenerateRandomMessage() {
  const auto prefix = GenerateRandomString(5);
  const auto suffix = GenerateRandomString(7);
  return "Test message " + prefix + " with content " + suffix;
}

// Helper function to generate random file paths
std::string GenerateRandomLogFilePath() {
  return "test_" + GenerateRandomString(10) + ".log";
}

// Helper struct for data-driven tests
struct LogTestCase {
  std::string test_name;
  core::Logger::Level message_level;
  std::string level_string;
  std::string message;
  std::function<void(core::Logger&, const std::string&)> log_function;
};

// Helper function to verify log content
void VerifyLogContent(const std::string& file_content,
                      const std::string& logger_name, const std::string& level,
                      const std::string& message) {
  std::regex log_pattern(
      R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d+\]\s+)"  // Timestamp
      R"(\[)" +
      logger_name +
      R"(\]\s+)"  // Logger name
      R"(\[)" +
      level + R"(\]\s+)"  // Log level
      + message + R"(\s*)");

  CAPTURE(file_content, message, level, logger_name);
  REQUIRE(std::regex_search(file_content, log_pattern));
}

void AssertMessageWasLogged(const char* log_file_path, const char* logger_name,
                            const LogTestCase& message_case) {
  REQUIRE(std::filesystem::exists(log_file_path));
  std::ifstream log_file(log_file_path);
  std::stringstream buffer;
  buffer << log_file.rdbuf();
  const std::string FileContent = buffer.str();
  REQUIRE_FALSE(FileContent.empty());
  VerifyLogContent(FileContent, logger_name, message_case.level_string,
                   message_case.message);
}

void AssertMessageWasNotLogged(const char* log_file_path) {
  if (std::filesystem::exists(log_file_path)) {
    std::ifstream log_file(log_file_path);
    std::stringstream buffer;
    buffer << log_file.rdbuf();
    REQUIRE(buffer.str().empty());
  }
}

}  // namespace

TEST_CASE("Logger class functionality", "[core][logger]") {
  SECTION("Logger can be constructed and destructed") {
    // Arrange
    const auto logger_name = GenerateRandomLoggerName();

    // Act & Assert
    REQUIRE_NOTHROW([&logger_name]() { core::Logger logger(logger_name); }());
  }

  SECTION("Logging methods can be called without throwing exceptions") {
    // Arrange
    const auto logger_name = GenerateRandomLoggerName();
    const auto trace_msg = GenerateRandomMessage();
    const auto debug_msg = GenerateRandomMessage();
    const auto info_msg = GenerateRandomMessage();
    const auto warn_msg = GenerateRandomMessage();
    const auto error_msg = GenerateRandomMessage();
    const auto fatal_msg = GenerateRandomMessage();

    core::Logger logger(logger_name);
    logger.Info(info_msg);

    // Act & Assert
    REQUIRE_NOTHROW(logger.Trace(trace_msg));
    REQUIRE_NOTHROW(logger.Debug(debug_msg));
    REQUIRE_NOTHROW(logger.Info(info_msg));
    REQUIRE_NOTHROW(logger.Warn(warn_msg));
    REQUIRE_NOTHROW(logger.Error(error_msg));
    REQUIRE_NOTHROW(logger.Fatal(fatal_msg));
  }
}

TEST_CASE("Logger correctly filters messages by level", "[core][logger]") {
  // Arrange
  const auto log_file_path = GenerateRandomLogFilePath();
  const auto logger_name = GenerateRandomLoggerName();

  struct LoggerLevelConfig {
    std::string name;
    core::Logger::Level level;
  };

  const std::vector<LoggerLevelConfig> LoggerLevelsToTest = {
      {.name = "Trace", .level = core::Logger::Level::kTrace},
      {.name = "Debug", .level = core::Logger::Level::kDebug},
      {.name = "Info", .level = core::Logger::Level::kInfo},
      {.name = "Warn", .level = core::Logger::Level::kWarn},
      {.name = "Error", .level = core::Logger::Level::kError},
      {.name = "Fatal", .level = core::Logger::Level::kFatal}};

  // Generate random messages for each test case
  const auto trace_message = GenerateRandomMessage();
  const auto debug_message = GenerateRandomMessage();
  const auto info_message = GenerateRandomMessage();
  const auto warn_message = GenerateRandomMessage();
  const auto error_message = GenerateRandomMessage();
  const auto fatal_message = GenerateRandomMessage();

  const std::vector<LogTestCase> MessageTestCases = {
      {.test_name = "Trace message",
       .message_level = core::Logger::Level::kTrace,
       .level_string = "trace",
       .message = trace_message,
       .log_function =
           [](core::Logger& logger, const std::string& message) {
             logger.Trace(message);
           }},
      {.test_name = "Debug message",
       .message_level = core::Logger::Level::kDebug,
       .level_string = "debug",
       .message = debug_message,
       .log_function =
           [](core::Logger& logger, const std::string& message) {
             logger.Debug(message);
           }},
      {.test_name = "Info message",
       .message_level = core::Logger::Level::kInfo,
       .level_string = "info",
       .message = info_message,
       .log_function =
           [](core::Logger& logger, const std::string& message) {
             logger.Info(message);
           }},
      {.test_name = "Warn message",
       .message_level = core::Logger::Level::kWarn,
       .level_string = "warning",
       .message = warn_message,
       .log_function =
           [](core::Logger& logger, const std::string& message) {
             logger.Warn(message);
           }},
      {.test_name = "Error message",
       .message_level = core::Logger::Level::kError,
       .level_string = "error",
       .message = error_message,
       .log_function =
           [](core::Logger& logger, const std::string& message) {
             logger.Error(message);
           }},
      {.test_name = "Fatal message",
       .message_level = core::Logger::Level::kFatal,
       .level_string = "critical",
       .message = fatal_message,
       .log_function = [](core::Logger& logger, const std::string& message) {
         logger.Fatal(message);
       }}};

  for (const auto& logger_config : LoggerLevelsToTest) {
    for (const auto& message_case : MessageTestCases) {
      // Dynamically create a section for each combination
      const std::string SectionName =
          "Logger level: " + logger_config.name + ", " + message_case.test_name;

      SECTION(SectionName) {
        // Arrange: Ensure the log file is clean before the test
        if (std::filesystem::exists(log_file_path)) {
          std::filesystem::remove(log_file_path);
        }

        // Act: Create a logger with a specific level and log a message
        {
          core::Logger logger(logger_name, logger_config.level);
          logger.AddFileSink(core::filesystem::Path(log_file_path));
          message_case.log_function(logger, message_case.message);
        }  // Logger is destroyed here, flushing the message

        // Assert
        const bool MessageShouldBeLogged =
            message_case.message_level >= logger_config.level;

        if (MessageShouldBeLogged) {
          AssertMessageWasLogged(log_file_path.c_str(), logger_name.c_str(),
                                 message_case);
        } else {
          AssertMessageWasNotLogged(log_file_path.c_str());
        }

        // Cleanup
        if (std::filesystem::exists(log_file_path)) {
          std::filesystem::remove(log_file_path);
        }
      }
    }
  }
}

// Data-driven test using random values for better coverage
TEST_CASE("Logger handles various random logger names and messages correctly",
          "[core][logger][data-driven]") {
  // Generate different types of test data
  auto test_level =
      GENERATE(core::Logger::Level::kTrace, core::Logger::Level::kDebug,
               core::Logger::Level::kInfo, core::Logger::Level::kWarn,
               core::Logger::Level::kError, core::Logger::Level::kFatal);

  // Arrange
  const auto logger_name = GenerateRandomLoggerName();
  const auto log_message = GenerateRandomMessage();
  const auto log_file_path = GenerateRandomLogFilePath();

  // Ensure clean state
  if (std::filesystem::exists(log_file_path)) {
    std::filesystem::remove(log_file_path);
  }

  // Act
  {
    core::Logger logger(logger_name, test_level);
    logger.AddFileSink(core::filesystem::Path(log_file_path));

    // Test appropriate logging method based on level
    switch (test_level) {
      case core::Logger::Level::kTrace:
        logger.Trace(log_message);
        break;
      case core::Logger::Level::kDebug:
        logger.Debug(log_message);
        break;
      case core::Logger::Level::kInfo:
        logger.Info(log_message);
        break;
      case core::Logger::Level::kWarn:
        logger.Warn(log_message);
        break;
      case core::Logger::Level::kError:
        logger.Error(log_message);
        break;
      case core::Logger::Level::kFatal:
        logger.Fatal(log_message);
        break;
    }
  }  // Logger destroyed, ensuring flush

  // Assert
  REQUIRE(std::filesystem::exists(log_file_path));
  std::ifstream log_file(log_file_path);
  std::stringstream buffer;
  buffer << log_file.rdbuf();
  const std::string file_content = buffer.str();
  REQUIRE_FALSE(file_content.empty());

  // Cleanup
  std::filesystem::remove(log_file_path);
}
