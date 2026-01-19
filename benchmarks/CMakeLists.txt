
add_executable(date_benchmark date_benchmark.cpp)

target_link_libraries(date_benchmark
  okami
  benchmark::benchmark
)
