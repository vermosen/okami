#include "eurex.h"

namespace okami {
namespace time {
namespace calendars {

bool eurex::is_additional_holiday(const date& d) const {
    int year, month, day;
    d.to_ymd(year, month, day);
    
    // Christmas Eve (24 December)
    if (month == 12 && day == 24) {
        return true;
    }
    
    // New Year's Eve (31 December)
    if (month == 12 && day == 31) {
        return true;
    }
    
    return false;
}

bool eurex::is_business_day(const date& d) const {
    // Check if it's New Year's Eve or Christmas Eve first, as these are additional holidays 
    if (is_additional_holiday(d)) {
        return false;
    }
    
    // Otherwise, delegate to parent class (target)
    return target::is_business_day(d);
}

std::vector<date> eurex::holidays(int year) const {
    // Start with parent class holidays
    std::vector<date> result = target::holidays(year);
    
    // Add Christmas Eve
    result.push_back(date(year, 12, 24));
    
    // Add New Year's Eve
    result.push_back(date(year, 12, 31));
    
    return result;
}

} // namespace calendars
} // namespace time
} // namespace okami
