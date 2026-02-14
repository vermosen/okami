#include <gtest/gtest.h>
#include <okami/time/calendars/eurex.h>
#include <okami/time/date.h>

using namespace okami::time;
using namespace okami::time::calendars;

TEST(EurexCalendarTest, ChristmasEveIsHoliday) {
    eurex cdr;
    
    // December 24, 2026 (Christmas Eve)
    date christmas_eve(2026, 12, 24);
    EXPECT_FALSE(cdr.is_business_day(christmas_eve));
    EXPECT_TRUE(cdr.is_holiday(christmas_eve));
}

TEST(EurexCalendarTest, ChristmasIsHoliday) {
    eurex cdr;
    
    // December 25, 2026 (Christmas)
    date christmas(2026, 12, 25);
    EXPECT_FALSE(cdr.is_business_day(christmas));
    EXPECT_TRUE(cdr.is_holiday(christmas));
}

TEST(EurexCalendarTest, BoxingDayIsHoliday) {
    eurex cdr;
    
    // December 26, 2026 (Boxing Day)
    date boxing_day(2026, 12, 26);
    EXPECT_FALSE(cdr.is_business_day(boxing_day));
    EXPECT_TRUE(cdr.is_holiday(boxing_day));
}

TEST(EurexCalendarTest, NewYearIsHoliday) {
    eurex cdr;
    
    // January 1, 2026 (New Year's Day)
    date new_year(2026, 1, 1);
    EXPECT_FALSE(cdr.is_business_day(new_year));
    EXPECT_TRUE(cdr.is_holiday(new_year));
}

TEST(EurexCalendarTest, NewYearEveIsHoliday) {
    eurex cdr;
    
    // December 31, 2026 (New Year's Eve)
    date new_year_eve(2026, 12, 31);
    EXPECT_FALSE(cdr.is_business_day(new_year_eve));
    EXPECT_TRUE(cdr.is_holiday(new_year_eve));
}

TEST(EurexCalendarTest, LabourDayIsHoliday) {
    eurex cdr;
    
    // May 1, 2026 (Labour Day)
    date labour_day(2026, 5, 1);
    EXPECT_FALSE(cdr.is_business_day(labour_day));
    EXPECT_TRUE(cdr.is_holiday(labour_day));
}

TEST(EurexCalendarTest, GoodFridayIsHoliday) {
    eurex cdr;
    
    // Good Friday 2026 (April 3)
    date good_friday(2026, 4, 3);
    EXPECT_FALSE(cdr.is_business_day(good_friday));
    EXPECT_TRUE(cdr.is_holiday(good_friday));
}

TEST(EurexCalendarTest, EasterMondayIsHoliday) {
    eurex cdr;
    
    // Easter Monday 2026 (April 6)
    date easter_monday(2026, 4, 6);
    EXPECT_FALSE(cdr.is_business_day(easter_monday));
    EXPECT_TRUE(cdr.is_holiday(easter_monday));
}

TEST(EurexCalendarTest, WeekendsNotBusinessDays) {
    eurex cdr;
    
    // Saturday and Sunday should not be business days
    date saturday(2026, 1, 10);
    EXPECT_FALSE(cdr.is_business_day(saturday));
    
    date sunday(2026, 1, 11);
    EXPECT_FALSE(cdr.is_business_day(sunday));
}

TEST(EurexCalendarTest, RegularWeekdayIsBusinessDay) {
    eurex cdr;
    
    // A regular Tuesday should be a business day
    date tuesday(2026, 1, 6);
    EXPECT_TRUE(cdr.is_business_day(tuesday));
    EXPECT_FALSE(cdr.is_holiday(tuesday));
}

TEST(EurexCalendarTest, HolidaysList) {
    eurex cdr;
    
    auto holidays_2026 = cdr.holidays(2026);
    
    // Eurex calendar has 8 holidays: Target's 6 + Christmas Eve + New Year's Eve
    EXPECT_EQ(holidays_2026.size(), 8);
    
    // Verify all expected holidays are present
    date new_year(2026, 1, 1);
    date labour_day(2026, 5, 1);
    date good_friday(2026, 4, 3);
    date easter_monday(2026, 4, 6);
    date christmas_eve(2026, 12, 24);
    date christmas(2026, 12, 25);
    date boxing_day(2026, 12, 26);
    date new_year_eve(2026, 12, 31);
    
    bool found_new_year = false;
    bool found_labour_day = false;
    bool found_good_friday = false;
    bool found_easter_monday = false;
    bool found_christmas_eve = false;
    bool found_christmas = false;
    bool found_boxing_day = false;
    bool found_new_year_eve = false;
    
    for (const auto& holiday : holidays_2026) {
        if (holiday == new_year) found_new_year = true;
        if (holiday == labour_day) found_labour_day = true;
        if (holiday == good_friday) found_good_friday = true;
        if (holiday == easter_monday) found_easter_monday = true;
        if (holiday == christmas_eve) found_christmas_eve = true;
        if (holiday == christmas) found_christmas = true;
        if (holiday == boxing_day) found_boxing_day = true;
        if (holiday == new_year_eve) found_new_year_eve = true;
    }
    
    EXPECT_TRUE(found_new_year);
    EXPECT_TRUE(found_labour_day);
    EXPECT_TRUE(found_good_friday);
    EXPECT_TRUE(found_easter_monday);
    EXPECT_TRUE(found_christmas_eve);
    EXPECT_TRUE(found_christmas);
    EXPECT_TRUE(found_boxing_day);
    EXPECT_TRUE(found_new_year_eve);
}

TEST(EurexCalendarTest, CalendarName) {
    eurex cdr;
    EXPECT_EQ(cdr.name(), "Eurex");
}

TEST(EurexCalendarTest, ChristmasPeriodNotBusinessDays) {
    eurex cdr;
    
    // The entire Christmas period should be non-business days
    // (Christmas Eve, Christmas, Boxing Day)
    date dec_24(2026, 12, 24);
    date dec_25(2026, 12, 25);
    date dec_26(2026, 12, 26);
    
    EXPECT_FALSE(cdr.is_business_day(dec_24));
    EXPECT_FALSE(cdr.is_business_day(dec_25));
    EXPECT_FALSE(cdr.is_business_day(dec_26));
}
