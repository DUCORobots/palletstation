#######################################################################
#                                                                     #
#                                                                     #
#                                                                     #
#                                 2023                                #
#                                                                     #
#                                                                     #
#  ██████╗ ██╗   ██╗ ██████╗ ██████╗ ███╗   ███╗██╗███╗   ██╗██████╗  #
#  ██╔══██╗██║   ██║██╔════╝██╔═══██╗████╗ ████║██║████╗  ██║██╔══██╗ #
#  ██║  ██║██║   ██║██║     ██║   ██║██╔████╔██║██║██╔██╗ ██║██║  ██║ #
#  ██║  ██║██║   ██║██║     ██║   ██║██║╚██╔╝██║██║██║╚██╗██║██║  ██║ #
#  ██████╔╝╚██████╔╝╚██████╗╚██████╔╝██║ ╚═╝ ██║██║██║ ╚████║██████╔╝ #
#  ╚═════╝  ╚═════╝  ╚═════╝ ╚═════╝ ╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═════╝  #
#                                                                     #
#                                                                     #
#                       ———————— Siasun ————————                      #
#                                                                     #
#######################################################################

# <CMake版本>
cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

# <工程配置>
project(palletstation
  LANGUAGES C CXX
  VERSION 1.0.0
  )

# <构建类型>
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()
add_compile_options("-fPIC")
add_definitions(-DEIGEN_MPL2_ONLY)
# <C++标准>
set(CMAKE_CXX_STANDARD 14)          # c++标准
set(CMAKE_CXX_EXTENSIONS OFF)       # 只启用ISO C++标准的编译器标志，而不使用特定编译器的扩展
set(CMAKE_CXX_STANDARD_REQUIRED ON) # 语言标准是否必须
                                    # ON:如果此版本不可用，CMake将报错
                                    # OFF:如果此版本不可用,CMake将查找标准的下一个版本
                                    #     c++17->c++14->c++11->c++98
set(INSTALL_LIBDIR "${CMAKE_CURRENT_BINARY_DIR}")
# <添加自定义cmake模块>
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

# <工具>
  # 命令：cpack --config CPackConfig.cmake
#include(SUtility)
#get_git_hash(GIT_HASH)
#message(${GIT_HASH})
string(TIMESTAMP BUILD_TIME "%Y%m%d%H%M")

configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/version.in
  ${CMAKE_BINARY_DIR}/version.h
  @ONLY
  )
include_directories(${CMAKE_BINARY_DIR})

# <打包>
  # 命令：cpack --config CPackConfig.cmake
#include(SCPackProcess)

#option(BUILD_ENCRYPTION "" OFF)
#if(BUILD_ENCRYPTION)
#    add_definitions(-DBUILD_ENCRYPTION)
#endif()

# <安装>
# 安装：sudo dpkg -i xxx.deb
# 解压：dpkg -x xxx.deb <dir>

# 安装路径
#set(CMAKE_INSTALL_PREFIX /usr/local)                   # 系统目录
set(CMAKE_INSTALL_PREFIX ${CMAKE_BINARY_DIR}/install)  # 构建目录

# <构建>
option(BUILD_DOC "Build tools" OFF)
if(BUILD_DOC)
    add_subdirectory(doc)                       # 文档
endif()

add_subdirectory(3rdparty)                     # 第三方库
add_subdirectory(deps)                         # 第三方库
add_subdirectory(application)                  # 源文件

# <测试>
#     命令：make CTEST_OUTPUT_ON_FAILURE=1 test
#          ctest -V

