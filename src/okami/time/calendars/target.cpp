#include "target.h"

namespace okami {
namespace time {
namespace calendars {

bool target::is_fixed_holiday(const date& d) const {
    int year, month, day;
    d.to_ymd(year, month, day);
    
    // New Year's Day (1 January)
    if (month == 1 && day == 1) {
        return true;
    }
    
    // Labour Day (1 May)
    if (month == 5 && day == 1) {
        return true;
    }
    
    // Christmas Day (25 December)
    if (month == 12 && day == 25) {
        return true;
    }
    
    // Boxing Day (26 December)
    if (month == 12 && day == 26) {
        return true;
    }
    
    return false;
}

bool target::is_business_day(const date& d) const {
    // Weekends are not business days
    if (is_weekend(d)) {
        return false;
    }
    
    // Fixed holidays
    if (is_fixed_holiday(d)) {
        return false;
    }
    
    // Get year to calculate Easter-based holidays
    int year = d.year();
    
    // Good Friday (2 days before Easter)
    if (d == good_friday(year)) {
        return false;
    }
    
    // Easter Monday (1 day after Easter)
    if (d == easter_monday(year)) {
        return false;
    }
    
    return true;
}

std::vector<date> target::holidays(int year) const {
    std::vector<date> year_holidays;
    
    // Fixed holidays
    year_holidays.push_back(date(year, 1, 1));   // New Year's Day
    year_holidays.push_back(date(year, 5, 1));   // Labour Day
    year_holidays.push_back(date(year, 12, 25)); // Christmas Day
    year_holidays.push_back(date(year, 12, 26)); // Boxing Day
    
    // Easter-based holidays
    year_holidays.push_back(good_friday(year));    // Good Friday
    year_holidays.push_back(easter_monday(year));  // Easter Monday
    
    return year_holidays;
}

} // namespace calendars
} // namespace time
} // namespace okami
