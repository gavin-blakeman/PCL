# PCL unit tests (GoogleTest, fetched at a pinned version unless a parent project provides it).

include(FetchContent)

if(NOT TARGET GTest::gtest_main)
  FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        063de7e9578f82b369302001269680b4b1553359  # v1.18.0
    EXCLUDE_FROM_ALL)
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
endif()

add_executable(PCL_tests
  test_common.cpp
  test_distance.cpp
  test_mass.cpp
  test_pressure.cpp
  test_temperature.cpp
  test_velocity.cpp
  )
target_link_libraries(PCL_tests PRIVATE PCL::PCL GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(PCL_tests)
