set(target_name example)

file(GLOB src_file ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

add_executable(${target_name} "")

target_sources(${target_name}
  PRIVATE
    ${src_file}
  )

target_link_libraries(${target_name}
  PUBLIC
    s::common
  )

target_compile_options(${target_name}
  PRIVATE
    -std=c++11
  )
