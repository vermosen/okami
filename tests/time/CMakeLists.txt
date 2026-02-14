
add_executable(tests_time 
  date_test.cpp
  calendar_test.cpp
  gregorian_test.cpp
  target_test.cpp
  eurex_test.cpp
)

target_link_libraries(tests_time
  okami
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests_time)