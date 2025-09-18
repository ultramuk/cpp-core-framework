# =============================================================================
# Catch2 Test Framework Configuration
# =============================================================================

add_external_dependency(
  Catch2
  https://github.com/catchorg/Catch2.git
  v3.5.2
  "Testing framework"
)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
