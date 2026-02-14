#include <gtest/gtest.h>
#include <okami/time/calendars/gregorian.h>
#include <okami/time/calendars/target.h>
#include <okami/time/date.h>

using namespace okami::time;
using namespace okami::time::calendars;

TEST(GregorianCalendarTest, EasterSunday2024) {
    // Easter 2024 was on March 31
    date easter = gregorian::easter_sunday(2024);
    EXPECT_EQ(easter.year(), 2024);
    EXPECT_EQ(easter.month(), 3);
    EXPECT_EQ(easter.day(), 31);
}

TEST(GregorianCalendarTest, EasterSunday2025) {
    // Easter 2025 is on April 20
    date easter = gregorian::easter_sunday(2025);
    EXPECT_EQ(easter.year(), 2025);
    EXPECT_EQ(easter.month(), 4);
    EXPECT_EQ(easter.day(), 20);
}

TEST(GregorianCalendarTest, EasterSunday2026) {
    // Easter 2026 will be on April 5
    date easter = gregorian::easter_sunday(2026);
    EXPECT_EQ(easter.year(), 2026);
    EXPECT_EQ(easter.month(), 4);
    EXPECT_EQ(easter.day(), 5);
}

TEST(GregorianCalendarTest, EasterSunday2027) {
    // Easter 2027 will be on March 28
    date easter = gregorian::easter_sunday(2027);
    EXPECT_EQ(easter.year(), 2027);
    EXPECT_EQ(easter.month(), 3);
    EXPECT_EQ(easter.day(), 28);
}

TEST(GregorianCalendarTest, EasterSunday2000) {
    // Easter 2000 was on April 23
    date easter = gregorian::easter_sunday(2000);
    EXPECT_EQ(easter.year(), 2000);
    EXPECT_EQ(easter.month(), 4);
    EXPECT_EQ(easter.day(), 23);
}

TEST(GregorianCalendarTest, GoodFriday) {
    // Good Friday 2026 is 2 days before Easter (April 3)
    date good_friday = gregorian::good_friday(2026);
    EXPECT_EQ(good_friday.year(), 2026);
    EXPECT_EQ(good_friday.month(), 4);
    EXPECT_EQ(good_friday.day(), 3);
    
    // Verify it's 2 days before Easter
    date easter = gregorian::easter_sunday(2026);
    EXPECT_EQ(easter - good_friday, 2);
}

TEST(GregorianCalendarTest, EasterMonday) {
    // Easter Monday 2026 is 1 day after Easter (April 6)
    date easter_monday = gregorian::easter_monday(2026);
    EXPECT_EQ(easter_monday.year(), 2026);
    EXPECT_EQ(easter_monday.month(), 4);
    EXPECT_EQ(easter_monday.day(), 6);
    
    // Verify it's 1 day after Easter
    date easter = gregorian::easter_sunday(2026);
    EXPECT_EQ(easter_monday - easter, 1);
}

TEST(GregorianCalendarTest, WeekendsNotBusinessDays) {
    target cdr;
    
    // Saturday and Sunday should not be business days
    date saturday(2026, 1, 10);
    EXPECT_FALSE(cdr.is_business_day(saturday));
    
    date sunday(2026, 1, 11);
    EXPECT_FALSE(cdr.is_business_day(sunday));
}

TEST(GregorianCalendarTest, GoodFridayNotBusinessDay) {
    target cdr;
    
    // Good Friday 2026 (April 3) should not be a business day
    date good_friday(2026, 4, 3);
    EXPECT_FALSE(cdr.is_business_day(good_friday));
    EXPECT_TRUE(cdr.is_holiday(good_friday));
}

TEST(GregorianCalendarTest, EasterMondayNotBusinessDay) {
    target cdr;
    
    // Easter Monday 2026 (April 6) should not be a business day
    date easter_monday(2026, 4, 6);
    EXPECT_FALSE(cdr.is_business_day(easter_monday));
    EXPECT_TRUE(cdr.is_holiday(easter_monday));
}

TEST(GregorianCalendarTest, RegularWeekdayIsBusinessDay) {
    target cdr;
    
    // A regular Tuesday should be a business day (if not a fixed holiday)
    date tuesday(2026, 1, 6);
    EXPECT_TRUE(cdr.is_business_day(tuesday));
    EXPECT_FALSE(cdr.is_holiday(tuesday));
}

TEST(GregorianCalendarTest, HolidaysList) {
    target cdr;
    
    auto holidays_2026 = cdr.holidays(2026);
    
    // Target calendar has 6 holidays: New Year, Labour Day, Good Friday, Easter Monday, Christmas, Boxing Day
    EXPECT_EQ(holidays_2026.size(), 6);
    
    // Check that Good Friday and Easter Monday are in the list
    date good_friday(2026, 4, 3);
    date easter_monday(2026, 4, 6);
    
    bool found_good_friday = false;
    bool found_easter_monday = false;
    
    for (const auto& holiday : holidays_2026) {
        if (holiday == good_friday) found_good_friday = true;
        if (holiday == easter_monday) found_easter_monday = true;
    }
    
    EXPECT_TRUE(found_good_friday);
    EXPECT_TRUE(found_easter_monday);
}

TEST(GregorianCalendarTest, AdvanceOverEaster) {
    target cdr;
    
    // Start on Thursday before Easter (April 2, 2026)
    date thursday(2026, 4, 2);
    
    // Advance 1 business day should skip Good Friday (Fri), Sat, Sun, Easter Mon
    // and land on Tuesday April 7
    date next = cdr.advance(thursday, 1);
    date expected(2026, 4, 7);
    EXPECT_EQ(next, expected);
}

TEST(GregorianCalendarTest, EasterVariousCenturies) {
    // Test Easter calculation across different centuries
    
    // 19th century: Easter 1800 was on April 13
    date easter_1800 = gregorian::easter_sunday(1800);
    EXPECT_EQ(easter_1800.month(), 4);
    EXPECT_EQ(easter_1800.day(), 13);
    
    // 20th century: Easter 1900 was on April 15
    date easter_1900 = gregorian::easter_sunday(1900);
    EXPECT_EQ(easter_1900.month(), 4);
    EXPECT_EQ(easter_1900.day(), 15);
    
    // 21st century: Easter 2100 will be on March 28
    date easter_2100 = gregorian::easter_sunday(2100);
    EXPECT_EQ(easter_2100.month(), 3);
    EXPECT_EQ(easter_2100.day(), 28);
}

TEST(GregorianCalendarTest, CacheValidation) {
    // Test Easter calculation for years across different ranges
    
    // Year 1999
    date easter_1999 = gregorian::easter_sunday(1999);
    EXPECT_EQ(easter_1999.month(), 4);
    EXPECT_EQ(easter_1999.day(), 4);
    
    // Year 2000
    date easter_2000 = gregorian::easter_sunday(2000);
    EXPECT_EQ(easter_2000.month(), 4);
    EXPECT_EQ(easter_2000.day(), 23);
    
    // Year 2150
    date easter_2150 = gregorian::easter_sunday(2150);
    EXPECT_EQ(easter_2150.month(), 4);
    EXPECT_EQ(easter_2150.day(), 12);
    
    // Year 2300
    date easter_2300 = gregorian::easter_sunday(2300);
    EXPECT_EQ(easter_2300.month(), 4);
    EXPECT_EQ(easter_2300.day(), 8);
    
    // Year 2301
    date easter_2301 = gregorian::easter_sunday(2301);
    EXPECT_EQ(easter_2301.month(), 3);
    EXPECT_EQ(easter_2301.day(), 31);
}
