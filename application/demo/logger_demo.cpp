#include <core/filesystem/path.hpp>
#include <core/logger.hpp>

#include <iostream>

auto main() -> int {
  std::cout << "=== C++ Core Framework - Logger Demo ===\n\n";

  // Create logger instance
  core::Logger logger("demo", core::Logger::Level::kDebug);

  // Add sinks for console and file logging
  logger.AddConsoleSink();
  const core::filesystem::Path LogFile("demo_output.log");
  logger.AddFileSink(LogFile);

  std::cout << "Logger created with console and file sinks: "
            << LogFile.ConvertToString() << "\n\n";

  // Demonstrate various log levels
  std::cout << "Demonstrating various log levels:\n";

  logger.Debug("Debug message - useful information during development");
  logger.Info("Info message - general information");
  logger.Warn("Warning message - potential issue detected");
  logger.Error("Error message - problem occurred");

  std::cout << "\nThe above logs have been written to both console and file ('demo_output.log')!\n\n";

  // Demonstrate logger instance with different level
  std::cout << "Creating logger that only outputs ERROR level:\n";
  core::Logger error_only_logger("error-only", core::Logger::Level::kError);
  error_only_logger.AddConsoleSink();  // Add sink for console output

  error_only_logger.Debug("This DEBUG will not be output");
  error_only_logger.Info("This INFO will not be output");
  error_only_logger.Warn("This WARNING will not be output");
  error_only_logger.Error("This ERROR will be output");

  std::cout << "\nYou can see that only ERROR was output above (other levels were filtered)\n";

  std::cout
      << "\nDemo complete! Check the log file for persistent output.\n";

  return 0;
}
