#pragma once

#include <okami/time/calendar.h>

namespace okami {
namespace time {

/**
 * @brief A null calendar where all days are business days
 * 
 * This calendar has no weekends or holidays - every day is a business day.
 */
class null_calendar : public calendar {
public:
    bool is_business_day(const date& d) const override {
        return true;
    }

    bool is_weekend(const date& d) const override {
        return false;
    }

    std::string name() const override {
        return "Null";
    }

    std::vector<date> holidays(int year) const override {
        return {};
    }
};

} // namespace time
} // namespace okami
