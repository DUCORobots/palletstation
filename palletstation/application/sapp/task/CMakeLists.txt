set(target_name sapp_task)

file(GLOB ui_file	${CMAKE_CURRENT_SOURCE_DIR}/*.ui)
file(GLOB qrc_file      ${CMAKE_CURRENT_SOURCE_DIR}/*.qrc)
file(GLOB src_file 	${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB include_file 	${CMAKE_CURRENT_SOURCE_DIR}/*.h)

list(APPEND src
    ${ui_file}
    ${qrc_file}
    ${src_file}
    ${include_file}
  )

add_library(${target_name} STATIC "")

target_sources(${target_name}
  PRIVATE
    ${src}
  )

target_include_directories(${target_name}
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../..
    ${CMAKE_CURRENT_BINARY_DIR}/gen-cpp
  )

target_link_libraries(${target_name}
  PRIVATE
    s
    sapp_script

  )

set_target_properties(${target_name}
  PROPERTIES
    POSITION_INDEPENDENT_CODE 1
    SOVERSION ${PROJECT_VERSION}
    OUTPUT_NAME ${target_name}
  )

target_compile_options(${target_name}
  PRIVATE
     -std=c++14
  )


foreach(_exe ${exe_list})
  file(GLOB ${_exe}_exe_src_file      ${CMAKE_CURRENT_SOURCE_DIR}/${_exe}/*.cpp)
  file(GLOB ${_exe}_exe_src_c_file    ${CMAKE_CURRENT_SOURCE_DIR}/${_exe}/*.c)
  file(GLOB ${_exe}_exe_include_file  ${CMAKE_CURRENT_SOURCE_DIR}/${_exe}/*.h)

  list(APPEND ${_exe}_exe_src
    ${${_exe}_exe_src_file}
    ${${_exe}_exe_src_c_file}
    ${${_exe}_exe_include_file}
    )




  install(
    TARGETS
      ${_exe}
    ARCHIVE
      DESTINATION ${INSTALL_LIBDIR}
      COMPONENT lib
    RUNTIME
      DESTINATION ${INSTALL_BINDIR}
      COMPONENT bin
    LIBRARY
      DESTINATION ${INSTALL_LIBDIR}
      COMPONENT lib
    )
endforeach()
