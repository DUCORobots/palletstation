add_library(s::rapidjson INTERFACE IMPORTED)

set_target_properties(s::rapidjson
  PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES ${PROJECT_SOURCE_DIR}/3rdparty/rapidjson/include
  )

list(APPEND SRapidjson_LIBRARIES s::rapidjson)

include(FindPackageHandleStandardArgs)

find_package_handle_standard_args(SRapidjson
  FOUND_VAR
    SRapidjson_FOUND
  REQUIRED_VARS
    SRapidjson_LIBRARIES
  )
