
add_executable(tests_ceres main.cpp)

target_link_libraries(tests_ceres
  okami
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests_ceres)