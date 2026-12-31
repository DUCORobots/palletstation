add_library(s::uuid INTERFACE IMPORTED)

set_target_properties(s::uuid
  PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES ${PROJECT_SOURCE_DIR}/3rdparty/uuid/include
    INTERFACE_LINK_LIBRARIES ${PROJECT_SOURCE_DIR}/3rdparty/uuid/lib/libuuid.so.1.3.0
  )

list(APPEND SUuid_LIBRARIES s::uuid)

include(FindPackageHandleStandardArgs)

find_package_handle_standard_args(SUuid
  FOUND_VAR
    SUuid_FOUND
  REQUIRED_VARS
    SUuid_LIBRARIES
  )
