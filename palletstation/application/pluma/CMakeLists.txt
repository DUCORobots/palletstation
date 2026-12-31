set(target_name pluma)
file(GLOB src_file_     ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB include_file_ ${CMAKE_CURRENT_SOURCE_DIR}/*.h)
file(GLOB include_file_hpp_ ${CMAKE_CURRENT_SOURCE_DIR}/*.hpp)

list(APPEND dir
    ./
 )
foreach(_dir ${dir})
file(GLOB src_file     ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.cpp)
file(GLOB include_file ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.h)
list(APPEND src
    ${src_file_}
    ${include_file_}
    ${src_file}
    ${include_file}
    ${include_file_hpp_}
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
  )

target_link_libraries(${target_name}
  PUBLIC
  dl
  )

set_target_properties(${target_name}
  PROPERTIES
    POSITION_INDEPENDENT_CODE 1
    SOVERSION ${PROJECT_VERSION}
    OUTPUT_NAME "pluma"
  )

target_compile_options(${target_name}
  PRIVATE
    -std=c++14
  )
