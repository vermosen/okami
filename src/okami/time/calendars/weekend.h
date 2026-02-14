#pragma once

#include <okami/time/calendar.h>

namespace okami {
namespace time {
namespace calendars {

/**
 * @brief A simple weekend-only calendar (no holidays)
 * 
 * This calendar considers only weekends as non-business days.
 * All weekdays are business days.
 */
class weekend : public calendar {
public:
    bool is_business_day(const date& d) const override {
        return !is_weekend(d);
    }

    std::string name() const override {
        return "Weekend";
    }

    std::vector<date> holidays(int year) const override {
        return {};  // No holidays
    }
};

} // namespace calendars
} // namespace time
} // namespace okami
