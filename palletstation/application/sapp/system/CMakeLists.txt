

file(GLOB src_file 	${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB include_file 	${CMAKE_CURRENT_SOURCE_DIR}/*.h)
file(GLOB ui_file	${CMAKE_CURRENT_SOURCE_DIR}/*.ui)
file(GLOB qrc_file      ${CMAKE_CURRENT_SOURCE_DIR}/*.qrc)


list(APPEND dir
    ./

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

add_library(file_plugin SHARED "")

target_sources(file_plugin
  PRIVATE
    ${src}
  )

target_include_directories(file_plugin
  PUBLIC

  )

target_link_libraries(file_plugin
  PUBLIC

    s::rapidjson
    property
    sapp




  )

set_target_properties(file_plugin
  PROPERTIES
    POSITION_INDEPENDENT_CODE 1
    SOVERSION ${PROJECT_VERSION}
    OUTPUT_NAME "file_plugin"
    #DEBUG_POSTFIX "_d"
    #PUBLIC_HEADER
    #  ${CMAKE_CURRENT_SOURCE_DIR}/plugin2.h;
  )

target_compile_options(file_plugin
  PRIVATE
    -std=c++14
  )

# install lib
install(
  TARGETS
    sapp
  LIBRARY
    DESTINATION ${INSTALL_LIBDIR}
    COMPONENT lib
  ARCHIVE
    DESTINATION ${INSTALL_LIBDIR}
    COMPONENT lib
  )

