# =============================================================================
# Code Validation Tools Configuration
# =============================================================================

# =============================================================================
# Find Validation Tools
# =============================================================================
find_program(CLANG_FORMAT_EXECUTABLE NAMES clang-format)
find_program(CLANG_TIDY_EXECUTABLE NAMES clang-tidy)

# =============================================================================
# Collect Source Files
# =============================================================================
# All source files for formatting (including tests)
file(GLOB_RECURSE ALL_SOURCE_FILES
  ${CMAKE_SOURCE_DIR}/library/*.cpp
  ${CMAKE_SOURCE_DIR}/library/*.hpp
  ${CMAKE_SOURCE_DIR}/library/*.h
  ${CMAKE_SOURCE_DIR}/test/*.cpp
  ${CMAKE_SOURCE_DIR}/test/*.hpp
  ${CMAKE_SOURCE_DIR}/test/*.h
  ${CMAKE_SOURCE_DIR}/application/*.cpp
  ${CMAKE_SOURCE_DIR}/application/*.hpp
  ${CMAKE_SOURCE_DIR}/application/*.h
)

# Source files for linting (excluding tests)
file(GLOB_RECURSE LINT_SOURCE_FILES
  ${CMAKE_SOURCE_DIR}/library/*.cpp
  ${CMAKE_SOURCE_DIR}/application/*.cpp
)

# =============================================================================
# Validation Targets
# =============================================================================
if(CLANG_FORMAT_EXECUTABLE)
  add_custom_target(format-check
    COMMAND chmod +x ${CMAKE_SOURCE_DIR}/validation/run_formatter.sh
    COMMAND ${CMAKE_SOURCE_DIR}/validation/run_formatter.sh
    ${CLANG_FORMAT_EXECUTABLE} --check ${ALL_SOURCE_FILES}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Checking code formatting..."
    VERBATIM
  )

  add_custom_target(format-fix
    COMMAND chmod +x ${CMAKE_SOURCE_DIR}/validation/run_formatter.sh
    COMMAND ${CMAKE_SOURCE_DIR}/validation/run_formatter.sh
    ${CLANG_FORMAT_EXECUTABLE} ${ALL_SOURCE_FILES}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Fixing code formatting..."
    VERBATIM
  )
endif()

if(CLANG_TIDY_EXECUTABLE)
  add_custom_target(lint-check
    COMMAND chmod +x ${CMAKE_SOURCE_DIR}/validation/run_static_analysis.sh
    COMMAND ${CMAKE_SOURCE_DIR}/validation/run_static_analysis.sh
    ${CLANG_TIDY_EXECUTABLE} ${CMAKE_BINARY_DIR} ${LINT_SOURCE_FILES}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Running static analysis (project code only)..."
    VERBATIM
  )
endif()

if(CLANG_FORMAT_EXECUTABLE OR CLANG_TIDY_EXECUTABLE)
  add_custom_target(validate)

  if(CLANG_FORMAT_EXECUTABLE)
    add_dependencies(validate format-fix)
  endif()

  if(CLANG_TIDY_EXECUTABLE)
    add_dependencies(validate lint-check)
  endif()
endif()

# =============================================================================
# Enforce Validation (Optional)
# =============================================================================
if(TARGET ${PROJECT_NAME} AND ENFORCE_VALIDATION AND TARGET validate)
  add_dependencies(${PROJECT_NAME} validate)
endif()

# =============================================================================
# Configuration Summary
# =============================================================================
message(STATUS "")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "Validation Tools Configuration")
message(STATUS "")
message(STATUS "Tools Found")
message(STATUS "  clang-format: ${CLANG_FORMAT_EXECUTABLE}")
message(STATUS "  clang-tidy:   ${CLANG_TIDY_EXECUTABLE}")

if(ENFORCE_VALIDATION)
  message(STATUS "")
  message(STATUS "Validation")
  message(STATUS "  Status: Enforced before build")
endif()

message(STATUS "")
message(STATUS "Available Targets")

if(CLANG_FORMAT_EXECUTABLE)
  message(STATUS "  format-check: Check code formatting")
  message(STATUS "  format-fix:   Fix code formatting")
endif()

if(CLANG_TIDY_EXECUTABLE)
  message(STATUS "  lint-check:   Run static analysis")
endif()

if(TARGET validate)
  message(STATUS "  validate:     Run all checks")
endif()

message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "")
