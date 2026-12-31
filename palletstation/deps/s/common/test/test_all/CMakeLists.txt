list(APPEND all_dir
  Math
  )

foreach(_dir ${all_dir})
  set(test_name Test${_dir})

  file(GLOB _inc ${CMAKE_CURRENT_SOURCE_DIR}/${_dir}/*.h)
  list(APPEND include_file ${_inc})

  add_executable(${test_name} "")

  target_sources(${test_name}
    PRIVATE
      ${test_name}.cpp
      ${include_file}
    )

  target_link_libraries(${test_name}
    PRIVATE
      s::common
      gtest
      gtest_main
      pthread
    )

  add_test(
    NAME ${test_name}
    COMMAND ${test_name}
  )

endforeach()
