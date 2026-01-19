#include <benchmark/benchmark.h>
#include <okami/time/date.h>

using namespace okami::time;

// Benchmark: Check if various years are leap years
static void BM_IsLeapYear(benchmark::State& state) {
    // Test a range of years
    int year = state.range(0);
    
    for (auto _ : state) {
        // Create a date for Feb 29th of the given year
        // If it's not a leap year, the date will be adjusted
        date d(year, 2, 28);
        date next = d + 1;
        
        // Check if the next day is Feb 29 (leap year) or March 1 (not leap year)
        bool is_leap = (next.month() == 2 && next.day() == 29);
        
        benchmark::DoNotOptimize(is_leap);
    }
}

// Register the benchmark with different year values
BENCHMARK(BM_IsLeapYear)->Arg(2000)->Arg(2001)->Arg(2004)->Arg(2100)->Arg(2400);

// Benchmark: Date creation from YMD
static void BM_DateFromYMD(benchmark::State& state) {
    for (auto _ : state) {
        date d(2026, 1, 19);
        benchmark::DoNotOptimize(d);
    }
}
BENCHMARK(BM_DateFromYMD);

// Benchmark: Date arithmetic
static void BM_DateArithmetic(benchmark::State& state) {
    date d(2026, 1, 19);
    
    for (auto _ : state) {
        date result = d + 365;
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_DateArithmetic);

// Benchmark: Date comparison
static void BM_DateComparison(benchmark::State& state) {
    date d1(2026, 1, 19);
    date d2(2026, 1, 20);
    
    for (auto _ : state) {
        bool result = d1 < d2;
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_DateComparison);

// Benchmark: Date to string conversion
static void BM_DateToString(benchmark::State& state) {
    date d(2026, 1, 19);
    
    for (auto _ : state) {
        std::string result = d.to_string();
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_DateToString);

BENCHMARK_MAIN();
