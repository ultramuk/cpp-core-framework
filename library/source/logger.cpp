/**
 * @file logger.cpp
 * @brief Implements the Logger class for flexible logging.
 */
#include "core/logger.hpp"

#include <memory>
#include <string>

#include "core/filesystem/path.hpp"
#include "spdlog/common.h"
#include "spdlog/logger.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/spdlog.h"

namespace core {

class Logger::Implementation {
 public:
  explicit Implementation(const std::string& logger_name, Logger::Level level) {
    logger_ = std::make_shared<spdlog::logger>(logger_name);
    spdlog::register_logger(logger_);
    logger_->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%n] [%^%l%$] %v");
    logger_->set_level(ConvertToSpdlogLevel(level));
  }

  ~Implementation() { spdlog::drop(logger_->name()); }

  Implementation(const Implementation&) = delete;

  auto operator=(const Implementation&) -> Implementation& = delete;

  Implementation(Implementation&&) = default;

  auto operator=(Implementation&&) -> Implementation& = default;

  void AddFileSink(const core::filesystem::Path& file_path) {
    auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
        file_path.ConvertToString(), true);
    logger_->sinks().push_back(file_sink);
  }

  void AddConsoleSink() {
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    logger_->sinks().push_back(console_sink);
  }

  void Log(Logger::Level level, const std::string& message) {
    switch (level) {
      case Logger::Level::kTrace:
        logger_->trace(message);
        break;
      case Logger::Level::kDebug:
        logger_->debug(message);
        break;
      case Logger::Level::kInfo:
        logger_->info(message);
        break;
      case Logger::Level::kWarn:
        logger_->warn(message);
        break;
      case Logger::Level::kError:
        logger_->error(message);
        break;
      case Logger::Level::kFatal:
        logger_->critical(message);
        break;
    }
  }

 private:
  static auto ConvertToSpdlogLevel(core::Logger::Level level)
      -> spdlog::level::level_enum {
    auto return_value = spdlog::level::off;
    switch (level) {
      case core::Logger::Level::kTrace:
        return_value = spdlog::level::trace;
        break;
      case core::Logger::Level::kDebug:
        return_value = spdlog::level::debug;
        break;
      case core::Logger::Level::kInfo:
        return_value = spdlog::level::info;
        break;
      case core::Logger::Level::kWarn:
        return_value = spdlog::level::warn;
        break;
      case core::Logger::Level::kError:
        return_value = spdlog::level::err;
        break;
      case core::Logger::Level::kFatal:
        return_value = spdlog::level::critical;
        break;
    }
    return return_value;
  }

  std::shared_ptr<spdlog::logger> logger_;
};

Logger::Logger(const std::string& logger_name, Level level)
    : logger_implementation_(
          std::make_unique<Implementation>(logger_name, level)) {}

Logger::~Logger() = default;

void Logger::Log(Level level, const std::string& message) {
  logger_implementation_->Log(level, message);
}

void Logger::Trace(const std::string& message) { Log(Level::kTrace, message); }

void Logger::Debug(const std::string& message) { Log(Level::kDebug, message); }

void Logger::Info(const std::string& message) { Log(Level::kInfo, message); }

void Logger::Warn(const std::string& message) { Log(Level::kWarn, message); }

void Logger::Error(const std::string& message) { Log(Level::kError, message); }

void Logger::Fatal(const std::string& message) { Log(Level::kFatal, message); }

void Logger::AddFileSink(const core::filesystem::Path& file_path) {
  logger_implementation_->AddFileSink(file_path);
}

void Logger::AddConsoleSink() { logger_implementation_->AddConsoleSink(); }

}  // namespace core
