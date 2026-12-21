# PCL: Physics Class Library (physical quantities with unit conversions).
#
# Builds standalone (tests on by default) or as a subproject (tests off unless PCL_BUILD_TESTS is
# set). GCL (and through it SCL) is added automatically when it sits next to this directory and no
# parent project has defined it yet.
cmake_minimum_required(VERSION 3.24)

project(PCL LANGUAGES CXX DESCRIPTION "Physics Class Library")

option(PCL_BUILD_TESTS "Build the PCL unit tests" ${PROJECT_IS_TOP_LEVEL})

add_library(PCL STATIC
  source/common.cpp
  source/distance.cpp
  source/mass.cpp
  source/pressure.cpp
  source/temperature.cpp
  source/velocity.cpp
  )
add_library(PCL::PCL ALIAS PCL)

target_compile_features(PCL PUBLIC cxx_std_23)
set_target_properties(PCL PROPERTIES CXX_EXTENSIONS OFF POSITION_INDEPENDENT_CODE ON)
target_include_directories(PCL PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(PCL PUBLIC GCL::GCL)

if(NOT TARGET GCL AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/../GCL/CMakeLists.txt)
  add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../GCL ${CMAKE_CURRENT_BINARY_DIR}/GCL)
endif()

if(PCL_BUILD_TESTS)
  enable_testing()
  add_subdirectory(test)
endif()
