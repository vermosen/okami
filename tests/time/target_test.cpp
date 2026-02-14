#include <gtest/gtest.h>
#include <okami/time/calendars/target.h>

using namespace okami::time;
using namespace okami::time::calendars;

TEST(TargetCalendarTest, CalendarName) {
    target cdr;
    EXPECT_EQ(cdr.name(), "Target");
}

TEST(TargetCalendarTest, WeekendNotBusinessDay) {
    target cdr;
    // January 25, 2026 is a Sunday
    date sunday(2026, 1, 25);
    EXPECT_FALSE(cdr.is_business_day(sunday));
    
    // January 24, 2026 is a Saturday
    date saturday(2026, 1, 24);
    EXPECT_FALSE(cdr.is_business_day(saturday));
}

TEST(TargetCalendarTest, NewYearsDay) {
    target cdr;
    date new_years(2026, 1, 1);
    EXPECT_FALSE(cdr.is_business_day(new_years));
}

TEST(TargetCalendarTest, LabourDay) {
    target cdr;
    date labour_day(2026, 5, 1);
    EXPECT_FALSE(cdr.is_business_day(labour_day));
}

TEST(TargetCalendarTest, ChristmasDay) {
    target cdr;
    date christmas(2026, 12, 25);
    EXPECT_FALSE(cdr.is_business_day(christmas));
}

TEST(TargetCalendarTest, BoxingDay) {
    target cdr;
    date boxing_day(2026, 12, 26);
    EXPECT_FALSE(cdr.is_business_day(boxing_day));
}

TEST(TargetCalendarTest, GoodFriday) {
    target cdr;
    // Good Friday 2026 is April 3
    date good_friday(2026, 4, 3);
    EXPECT_FALSE(cdr.is_business_day(good_friday));
}

TEST(TargetCalendarTest, EasterMonday) {
    target cdr;
    // Easter Monday 2026 is April 6
    date easter_monday(2026, 4, 6);
    EXPECT_FALSE(cdr.is_business_day(easter_monday));
}

TEST(TargetCalendarTest, RegularWeekdayIsBusinessDay) {
    target cdr;
    // January 15, 2026 is a Thursday (not a holiday)
    date thursday(2026, 1, 15);
    EXPECT_TRUE(cdr.is_business_day(thursday));
}

TEST(TargetCalendarTest, HolidaysList2026) {
    target cdr;
    auto hdays = cdr.holidays(2026);
    
    // Should have 6 holidays
    EXPECT_EQ(hdays.size(), 6);
    
    // Check that all expected holidays are present
    std::vector<date> expected = {
        date(2026, 1, 1),   // New Year's Day
        date(2026, 5, 1),   // Labour Day
        date(2026, 12, 25), // Christmas Day
        date(2026, 12, 26), // Boxing Day
        date(2026, 4, 3),   // Good Friday
        date(2026, 4, 6)    // Easter Monday
    };
    
    for (const auto& d : expected) {
        EXPECT_TRUE(std::find(hdays.begin(), hdays.end(), d) != hdays.end())
            << "Holiday " << d.to_string() << " not found";
    }
}
