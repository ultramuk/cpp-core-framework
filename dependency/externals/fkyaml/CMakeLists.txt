# =============================================================================
# Add External Package: fkYAML
# =============================================================================
# This file adds the fkYAML library as an external dependency using FetchContent.
# fkYAML is a C++ header-only YAML library.

include(${CMAKE_SOURCE_DIR}/cmake/library/add_external_package.cmake)

# --- Add fkYAML Package ---
add_external_package(
  REPOSITORY_URL "https://github.com/fktn-k/fkYAML.git"
  REPOSITORY_TAG "v0.4.2"
  LIBRARIES fkYAML::fkYAML
)