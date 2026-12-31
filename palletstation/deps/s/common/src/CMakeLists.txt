if(NOT SEigen)
  find_package(SEigen REQUIRED)
endif()

if(NOT SSpdlog)
  find_package(SSpdlog REQUIRED)
endif()

if(NOT SUuid)
  find_package(SUuid REQUIRED)
endif()

if(NOT SRapidjson)
  find_package(SRapidjson REQUIRED)
endif()

set(target_name common)

list(APPEND dir
  .
  Core
  Math
  Observer
  )

foreach(_dir ${dir})
    file(GLOB     _src_file       ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.cpp)
    list(APPEND   src_file        ${_src_file})
    file(GLOB     _inc_file       ${PROJECT_SOURCE_DIR}/include/${NAMESPACE}/${LIBRARYNAME}/${_dir}/*.h)
    list(APPEND   inc_file        ${_inc_file})
endforeach()

if(BUILD_SHARED)
    add_library(${target_name} SHARED "")
else()
    add_library(${target_name} STATIC "")
endif()

target_sources(${target_name}
  PRIVATE
    ${inc_file}
    ${src_file}
  )

target_include_directories(${target_name}
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/${INSTALL_INCLUDEDIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${INSTALL_INCLUDEDIR}>
  )

target_link_libraries(${target_name}
  PUBLIC
    s::eigen
    s::spdlog
    s::uuid
    s::rapidjson
  )

set_target_properties(${target_name}
  PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    SOVERSION ${PROJECT_VERSION}
    OUTPUT_NAME ${NAMESPACE}_${target_name}
    DEBUG_POSTFIX "_d"
  )

target_compile_options(${target_name}
  PRIVATE
    -std=c++11
  )

install(
  TARGETS
    ${target_name}
  EXPORT
    ${CMAKEFILE_PREFIX}Targets
  LIBRARY
    DESTINATION ${INSTALL_LIBDIR}
    COMPONENT lib
  )

add_library(s::common ALIAS ${target_name})
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(SCommon
  FOUND_VAR
    SCommon_FOUND
  REQUIRED_VARS
    s::common
  )

