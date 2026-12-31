set(spdlog_DIR ${PROJECT_SOURCE_DIR}/3rdparty/spdlog/lib/spdlog/cmake)

find_package(spdlog CONFIG REQUIRED)

add_library(s::spdlog INTERFACE IMPORTED)

set_target_properties(s::spdlog
  PROPERTIES
    INTERFACE_LINK_LIBRARIES spdlog::spdlog
  )

list(APPEND SSpdlog_LIBRARIES s::spdlog)

include(FindPackageHandleStandardArgs)

find_package_handle_standard_args(SSpdlog
  FOUND_VAR
    SSpdlog_FOUND
  REQUIRED_VARS
    SSpdlog_LIBRARIES
  )
