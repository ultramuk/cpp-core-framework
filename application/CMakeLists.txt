# =============================================================================
# Applications Configuration
# =============================================================================

function(configure_application_executable target_name source_file)
  add_executable(${target_name} ${source_file})

  target_link_libraries(${target_name}
    PRIVATE
    ${PROJECT_NAME}
  )

  if(ENABLE_COVERAGE)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
      target_link_options(${target_name} PRIVATE --coverage)
    endif()
  endif()
endfunction()

# Application Executables Configuration
set(APPLICATION_CONFIGS
  "logger_demo|demo/logger_demo.cpp"
  "configuration_demo|demo/configuration_demo.cpp"
)

set(APPLICATION_TARGETS)
foreach(APPLICATION_CONFIG ${APPLICATION_CONFIGS})
  string(REPLACE "|" ";" APPLICATION_CONFIG_LIST ${APPLICATION_CONFIG})
  list(GET APPLICATION_CONFIG_LIST 0 TARGET_NAME)
  list(GET APPLICATION_CONFIG_LIST 1 SOURCE_FILE)
  configure_application_executable(${TARGET_NAME} ${SOURCE_FILE})
  list(APPEND APPLICATION_TARGETS ${TARGET_NAME})
endforeach()

# Copy application config file to build directory
configure_file(
  ${CMAKE_SOURCE_DIR}/config/demo_config.yaml
  ${CMAKE_CURRENT_BINARY_DIR}/demo_config.yaml
  COPYONLY
)

# Set output directory for applications
set_target_properties(${APPLICATION_TARGETS}
  PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/demos"
)

message(STATUS "")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "Application Configuration")
message(STATUS "")
message(STATUS "Application Executables")
foreach(TARGET ${APPLICATION_TARGETS})
  message(STATUS "  ${TARGET}")
endforeach()
message(STATUS "  Output Directory:   ${CMAKE_BINARY_DIR}/demos")
message(STATUS "-----------------------------------------------------------------------------")
message(STATUS "")

# =============================================================================
# Installation
# =============================================================================
install(TARGETS ${APPLICATION_TARGETS}
  RUNTIME DESTINATION bin/demos
)

install(FILES ${CMAKE_SOURCE_DIR}/config/demo_config.yaml
  DESTINATION bin/demos
)
