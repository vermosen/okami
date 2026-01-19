#include <gtest/gtest.h>

#include <okami/time/date.h>

using namespace okami::time;

TEST(DateTest, DefaultConstructor) {
    date d;
    EXPECT_EQ(d.days_since_epoch(), 0);
}

TEST(DateTest, DaysConstructor) {
    date d(100);
    EXPECT_EQ(d.days_since_epoch(), 100);
}

TEST(DateTest, YMDConstructor) {
    // Test epoch date (1970-01-01)
    date epoch(1970, 1, 1);
    EXPECT_EQ(epoch.days_since_epoch(), 0);
    EXPECT_EQ(epoch.year(), 1970);
    EXPECT_EQ(epoch.month(), 1);
    EXPECT_EQ(epoch.day(), 1);
}

TEST(DateTest, YMDConversion) {
    // Test a known date
    date d(2026, 1, 19);
    EXPECT_EQ(d.year(), 2026);
    EXPECT_EQ(d.month(), 1);
    EXPECT_EQ(d.day(), 19);
}

TEST(DateTest, ToString) {
    date d(2026, 1, 19);
    EXPECT_EQ(d.to_string(), "2026-01-19");
    
    date epoch(1970, 1, 1);
    EXPECT_EQ(epoch.to_string(), "1970-01-01");
}

TEST(DateTest, Comparison) {
    date d1(2026, 1, 19);
    date d2(2026, 1, 20);
    date d3(2026, 1, 19);
    
    EXPECT_LT(d1, d2);
    EXPECT_LE(d1, d2);
    EXPECT_LE(d1, d3);
    EXPECT_GT(d2, d1);
    EXPECT_GE(d2, d1);
    EXPECT_GE(d1, d3);
    EXPECT_EQ(d1, d3);
    EXPECT_NE(d1, d2);
}

TEST(DateTest, Arithmetic) {
    date d(2026, 1, 19);
    
    // Add days
    date next_week = d + 7;
    EXPECT_EQ(next_week.days_since_epoch(), d.days_since_epoch() + 7);
    
    // Subtract days
    date last_week = d - 7;
    EXPECT_EQ(last_week.days_since_epoch(), d.days_since_epoch() - 7);
    
    // Difference between dates
    EXPECT_EQ(next_week - d, 7);
    EXPECT_EQ(d - last_week, 7);
}

TEST(DateTest, CompoundAssignment) {
    date d(2026, 1, 19);
    int original_days = d.days_since_epoch();
    
    d += 10;
    EXPECT_EQ(d.days_since_epoch(), original_days + 10);
    
    d -= 5;
    EXPECT_EQ(d.days_since_epoch(), original_days + 5);
}