option(BUILD_LOG_DEBUG "BUILD_LOG_DEBUG" OFF)
if(BUILD_LOG_DEBUG)
    add_definitions(-DBUILD_LOG_DEBUG)
endif()

set(target_name palletstation)
add_subdirectory(common)
add_subdirectory(pluma)
add_subdirectory(sapp)
add_subdirectory(pallect_config_plugin)

list(APPEND dir
  .
  )

foreach(_dir ${dir})
    file(GLOB     _src_file       ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.cpp)
    list(APPEND   src_file        ${_src_file})
    file(GLOB     _inc_file       ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.h)
    list(APPEND   inc_file        ${_inc_file})
endforeach()

add_executable(${target_name} "")

target_sources(${target_name}
  PRIVATE
    ${inc_file}
    ${src_file}
  )

target_include_directories(${target_name}
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/${INSTALL_INCLUDEDIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:${INSTALL_INCLUDEDIR}>
  )

target_link_libraries(${target_name}
  PUBLIC
    sapp
    sapp_common
    pluma
    s::common
    pthread
    pallect_config_plugin
  )

target_compile_options(${target_name}
  PRIVATE
    -std=c++14
  )
