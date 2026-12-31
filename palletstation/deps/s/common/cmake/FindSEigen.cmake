# Name         FindSEigen.cmake
# Version      0.1.0
# Variable     SEigen_FOUND
# Intro        for compatibility with 3.2-3.3 version of Eigene3
# Changelog    1.0.0    @2019.1    zuofangrui    init

find_package(Eigen3 ${PACKAGE_FIND_VERSION} REQUIRED CONFIG)

if(NOT TARGET s::eigen)
  add_library(s::eigen INTERFACE IMPORTED)

  if(TARGET Eigen3::Eigen)
    set_target_properties(s::eigen
      PROPERTIES
        INTERFACE_LINK_LIBRARIES Eigen3::Eigen
        INTERFACE_COMPILE_DEFINITIONS EIGEN_MPL2_ONLY
      )
  else()
    set_target_properties(s::eigen
      PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${EIGEN3_INCLUDE_DIRS}"
        INTERFACE_COMPILE_DEFINITIONS EIGEN_MPL2_ONLY
      )
  endif()
endif()

list(APPEND SEigen_LIBRARIES s::eigen)

set(SEigen_VERSION "${EIGEN3_VERSION_MAJOR}.${EIGEN3_VERSION_MINOR}.${EIGEN3_VERSION_PATCH}")

include(FindPackageHandleStandardArgs)

find_package_handle_standard_args(SEigen
  FOUND_VAR
    SEigen_FOUND
  REQUIRED_VARS
    SEigen_LIBRARIES
  )
