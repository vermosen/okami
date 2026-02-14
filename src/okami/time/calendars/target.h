#pragma once

#include <okami/time/calendars/gregorian.h>

namespace okami {
namespace time {
namespace calendars {
/**
 * @brief Target calendar with Western Christian and fixed holidays
 * 
 * This calendar includes:
 * - Weekends (Saturday and Sunday)
 * - Good Friday (Friday before Easter)
 * - Easter Monday (Monday after Easter)
 * - New Year's Day (1 January)
 * - Labour Day (1 May)
 * - Christmas Day (25 December)
 * - Boxing Day (26 December)
 */
class target : public gregorian {
public:
    /**
     * @brief Default constructor
     */
    target() = default;

    bool is_business_day(const date& d) const override;

    std::string name() const override {
        return "Target";
    }

    std::vector<date> holidays(int year) const override;

private:
    /**
     * @brief Check if a date is a fixed holiday
     */
    bool is_fixed_holiday(const date& d) const;
};

} // namespace calendars
} // namespace time
} // namespace okami
