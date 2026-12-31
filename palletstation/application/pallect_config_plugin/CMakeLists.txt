string(TOLOWER ${CMAKE_BUILD_TYPE} _type)
if(${_type} STREQUAL "debug")
    add_definitions(-DS_BUILD_DEBUG)
    add_definitions(-DSAPP_BUILD_DEBUG)
endif()
set(target_name pallect_config_plugin)
add_compile_options(-fPIC)

file(GLOB src_file 	${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB include_file 	${CMAKE_CURRENT_SOURCE_DIR}/*.h ${CMAKE_CURRENT_SOURCE_DIR}/*.hpp)

list(APPEND src
  ${src_file}
  ${include_file}
  )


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

add_library(${target_name} SHARED "")

target_sources(${target_name}
  PRIVATE
    ${src}
  )

#提交代码时注释以下
#set(OpenCV_DIR /home/ubuntu/duco_mind/deps/s/vision/3rdparty/opencv/lib/cmake/opencv4)
#set(OpenCV_INCLUDE_DIRS /home/ubuntu/duco_mind/deps/s/vision/3rdparty/opencv/include/opencv4)
#find_package(OpenCV REQUIRED)
#include_directories(include ${OpenCV_INCLUDE_DIRS})
#提交代码时注释以上

target_include_directories(${target_name}
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${PROJECT_SOURCE_DIR}/3rdparty/ducocobot/include
  )



target_link_libraries(${target_name}
   s::common
   sapp
   pluma
   ${PROJECT_SOURCE_DIR}/3rdparty/ducocobot/lib/libDucoCobotAPI.a
   #提交代码时注释以下
#   ${OpenCV_LIBS}
#提交代码时注释以上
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

