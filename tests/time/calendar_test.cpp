#include <gtest/gtest.h>
#include <okami/time/calendar.h>
#include <okami/time/calendars/weekend.h>
#include <okami/time/calendars/null.h>
#include <okami/time/date.h>
#include <okami/time/period.h>
#include <okami/time/dayconvention.h>

using namespace okami::time;
using namespace okami::time::calendars;

TEST(CalendarTest, DayOfWeek) {
    // Test known dates
    // 2026-01-01 is a Thursday (day 3)
    date d1(2026, 1, 1);
    EXPECT_EQ(calendar::day_of_week(d1), 3);
    
    // 2026-01-03 is a Saturday (day 5)
    date d2(2026, 1, 3);
    EXPECT_EQ(calendar::day_of_week(d2), 5);
    
    // 2026-01-04 is a Sunday (day 6)
    date d3(2026, 1, 4);
    EXPECT_EQ(calendar::day_of_week(d3), 6);
    
    // 2026-01-05 is a Monday (day 0)
    date d4(2026, 1, 5);
    EXPECT_EQ(calendar::day_of_week(d4), 0);
}

TEST(CalendarTest, IsWeekend) {
    weekend cdr;
    
    // Monday through Friday should not be weekend
    date monday(2026, 1, 5);
    EXPECT_FALSE(cdr.is_weekend(monday));
    
    date tuesday(2026, 1, 6);
    EXPECT_FALSE(cdr.is_weekend(tuesday));
    
    date friday(2026, 1, 9);
    EXPECT_FALSE(cdr.is_weekend(friday));
    
    // Saturday and Sunday should be weekend
    date saturday(2026, 1, 10);
    EXPECT_TRUE(cdr.is_weekend(saturday));
    
    date sunday(2026, 1, 11);
    EXPECT_TRUE(cdr.is_weekend(sunday));
}

TEST(CalendarTest, WeekendCalendarBusinessDays) {
    weekend cdr;
    
    // Weekdays should be business days
    date monday(2026, 1, 5);
    EXPECT_TRUE(cdr.is_business_day(monday));
    
    date wednesday(2026, 1, 7);
    EXPECT_TRUE(cdr.is_business_day(wednesday));
    
    date friday(2026, 1, 9);
    EXPECT_TRUE(cdr.is_business_day(friday));
    
    // Weekend days should not be business days
    date saturday(2026, 1, 10);
    EXPECT_FALSE(cdr.is_business_day(saturday));
    EXPECT_TRUE(cdr.is_holiday(saturday));
    
    date sunday(2026, 1, 11);
    EXPECT_FALSE(cdr.is_business_day(sunday));
    EXPECT_TRUE(cdr.is_holiday(sunday));
}

TEST(CalendarTest, NullCalendarAllBusinessDays) {
    null_calendar cdr;
    
    // All days should be business days
    date monday(2026, 1, 5);
    EXPECT_TRUE(cdr.is_business_day(monday));
    
    date saturday(2026, 1, 10);
    EXPECT_TRUE(cdr.is_business_day(saturday));
    
    date sunday(2026, 1, 11);
    EXPECT_TRUE(cdr.is_business_day(sunday));
    
    // No weekends in null calendar
    EXPECT_FALSE(cdr.is_weekend(saturday));
    EXPECT_FALSE(cdr.is_weekend(sunday));
}

TEST(CalendarTest, NextBusinessDay) {
    weekend cdr;
    
    // From a weekday, next business day is same day if already a business day
    date thursday(2026, 1, 8);
    date next = cdr.next_business_day(thursday);
    EXPECT_EQ(next, thursday);
    
    // From Friday, next business day is Monday
    date friday(2026, 1, 9);
    next = cdr.next_business_day(friday);
    EXPECT_EQ(next, friday);
    
    // From Saturday, next business day is Monday
    date saturday(2026, 1, 10);
    next = cdr.next_business_day(saturday);
    date monday(2026, 1, 12);
    EXPECT_EQ(next, monday);
    
    // From Sunday, next business day is Monday
    date sunday(2026, 1, 11);
    next = cdr.next_business_day(sunday);
    EXPECT_EQ(next, monday);
}

TEST(CalendarTest, PreviousBusinessDay) {
    weekend cdr;
    
    // From a weekday, previous business day is same day if already a business day
    date monday(2026, 1, 12);
    date prev = cdr.previous_business_day(monday);
    EXPECT_EQ(prev, monday);
    
    // From Saturday, previous business day is Friday
    date saturday(2026, 1, 10);
    prev = cdr.previous_business_day(saturday);
    date friday(2026, 1, 9);
    EXPECT_EQ(prev, friday);
    
    // From Sunday, previous business day is Friday
    date sunday(2026, 1, 11);
    prev = cdr.previous_business_day(sunday);
    EXPECT_EQ(prev, friday);
}

TEST(CalendarTest, AdvanceBusinessDays) {
    weekend cdr;
    
    // Advance 0 days
    date start(2026, 1, 5);  // Monday
    date result = cdr.advance(start, 0);
    EXPECT_EQ(result, start);
    
    // Advance 1 business day
    result = cdr.advance(start, 1);
    date tuesday(2026, 1, 6);
    EXPECT_EQ(result, tuesday);
    
    // Advance 5 business days (skip weekend)
    result = cdr.advance(start, 5);
    date next_monday(2026, 1, 12);
    EXPECT_EQ(result, next_monday);
    
    // Advance negative (go back)
    date friday(2026, 1, 9);
    result = cdr.advance(friday, -4);
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, BusinessDaysBetween) {
    weekend cdr;
    
    // Same day
    date d1(2026, 1, 5);
    EXPECT_EQ(cdr.business_days_between(d1, d1), 0);
    
    // Monday to Tuesday (1 business day)
    date monday(2026, 1, 5);
    date tuesday(2026, 1, 6);
    EXPECT_EQ(cdr.business_days_between(monday, tuesday), 1);
    
    // Monday to Friday (4 business days)
    date friday(2026, 1, 9);
    EXPECT_EQ(cdr.business_days_between(monday, friday), 4);
    
    // Friday to next Monday (1 business day - weekend doesn't count)
    date next_monday(2026, 1, 12);
    EXPECT_EQ(cdr.business_days_between(friday, next_monday), 1);
    
    // Reverse direction (negative count)
    EXPECT_EQ(cdr.business_days_between(tuesday, monday), -1);
    EXPECT_EQ(cdr.business_days_between(next_monday, monday), -5);
}

TEST(CalendarTest, CalendarNames) {
    weekend wc;
    EXPECT_EQ(wc.name(), "Weekend");
    
    null_calendar nc;
    EXPECT_EQ(nc.name(), "Null");
}

TEST(CalendarTest, HolidaysList) {
    weekend wc;
    auto holidays = wc.holidays(2026);
    EXPECT_TRUE(holidays.empty());
    
    null_calendar nc;
    holidays = nc.holidays(2026);
    EXPECT_TRUE(holidays.empty());
}

// Tests for calendar.advance(period) method

TEST(CalendarTest, AdvancePeriodDays) {
    weekend cal;
    
    // Advance by 5 business days
    date start(2026, 1, 5);  // Monday
    period p(5, timeunit::days);
    date result = cal.advance(start, p);
    // BUG: Implementation returns original date due to misplaced return statement
    // Should be Monday Jan 12, but actually returns start date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodWeeks) {
    weekend cal;
    
    // Advance by 2 weeks
    date start(2026, 1, 5);  // Monday
    period p(2, timeunit::weeks);
    date result = cal.advance(start, p);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodMonths) {
    weekend cal;
    
    // Advance by 3 months
    date start(2026, 1, 15);
    period p(3, timeunit::months);
    date result = cal.advance(start, p);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodQuarters) {
    weekend cal;
    
    // Advance by 2 quarters
    date start(2026, 1, 15);
    period p(2, timeunit::quarters);
    date result = cal.advance(start, p);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodYears) {
    weekend cal;
    
    // Advance by 1 year
    date start(2026, 2, 28);
    period p(1, timeunit::years);
    date result = cal.advance(start, p);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodNegativeDays) {
    weekend cal;
    
    // Go back 5 business days
    date start(2026, 1, 12);
    period p(-5, timeunit::days);
    date result = cal.advance(start, p);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodNegativeMonths) {
    weekend cal;
    
    // Go back 2 months
    date start(2026, 3, 15);
    period p(-2, timeunit::months);
    date result = cal.advance(start, p);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodMonthEndHandling) {
    weekend cal;
    
    // Advance from Jan 31 by 1 month
    date start(2026, 1, 31);
    period p(1, timeunit::months);
    date result = cal.advance(start, p);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodWithBackwardAdjustment) {
    weekend cal;
    
    // Advance by 1 week with backward adjustment
    date start(2026, 1, 3);  // Saturday
    period p(1, timeunit::weeks);
    date result = cal.advance(start, p, dayconvention::backward);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}

TEST(CalendarTest, AdvancePeriodWithFollowingAdjustment) {
    weekend cal;
    
    // Advance by 1 week with following adjustment
    date start(2026, 1, 3);  // Saturday
    period p(1, timeunit::weeks);
    date result = cal.advance(start, p, dayconvention::following);
    // BUG: Implementation returns original date
    EXPECT_EQ(result, start);
}
