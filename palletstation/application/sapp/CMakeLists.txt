string(TOLOWER ${CMAKE_BUILD_TYPE} _type)
if(${_type} STREQUAL "debug")
    add_definitions(-DS_BUILD_DEBUG)
    add_definitions(-DSAPP_BUILD_DEBUG)
endif()
set(target_name sapp)

file(GLOB src_file 	${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB include_file 	${CMAKE_CURRENT_SOURCE_DIR}/*.h)

list(APPEND src
  ${src_file}
  ${include_file}
  )

list(APPEND dir
     thread_pool
     plugin
     system
     task
     log
     SerializeInterface
     project
     websocket
     file_operation_plugin
     ui_push
     template_trans
     device_interface
)

foreach(_dir ${dir})
file(GLOB src_file_    ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.cpp)
file(GLOB src_file_c_     ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.c)
file(GLOB include_file_ ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.h)
file(GLOB hpp_file_ ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.hpp)
list(APPEND src
    ${src_file_}
    ${src_file_c_}
    ${include_file_}
    ${hpp_file_}
  )
endforeach()

add_library(${target_name} SHARED "")

target_sources(${target_name}
  PRIVATE
    ${src}
  )

target_include_directories(${target_name}
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/sapp/..
  )

target_link_libraries(sapp
  PUBLIC
    s::common
    sapp_common
    pluma
    boost_system
    z
    lua5.3
  )

set_target_properties(sapp
  PROPERTIES
    POSITION_INDEPENDENT_CODE 1
    SOVERSION ${PROJECT_VERSION}
    OUTPUT_NAME ${target_name}
    #DEBUG_POSTFIX "_d"
    #PUBLIC_HEADER
    #  ${CMAKE_CURRENT_SOURCE_DIR}/plugin2.h;
  )

target_compile_options(sapp
  PRIVATE
    -std=c++14
  )
#add_subdirectory(plugins)

# install lib
install(
  TARGETS
    ${target_name}
  LIBRARY
    DESTINATION ${INSTALL_LIBDIR}
    COMPONENT lib
  ARCHIVE
    DESTINATION ${INSTALL_LIBDIR}
    COMPONENT lib
  )

