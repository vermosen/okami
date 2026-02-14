#pragma once

#include <okami/time/calendars/target.h>

namespace okami {
namespace time {
namespace calendars {
/**
 * @brief Eurex calendar
 * 
 * This calendar extends the Target calendar with additional holidays:
 * - All Target calendar holidays (weekends, Good Friday, Easter Monday,
 *   New Year's Day, Labour Day, Christmas Day, Boxing Day)
 * - Christmas Eve (24 December)
 * - New Year's Eve (31 December)
 */
class eurex : public target {
public:
    /**
     * @brief Default constructor
     */
    eurex() = default;

    bool is_business_day(const date& d) const override;

    std::string name() const override {
        return "Eurex";
    }

    std::vector<date> holidays(int year) const override;

private:
    /**
     * @brief Check if a date is Christmas Eve or New Year's Eve
     */
    bool is_additional_holiday(const date& d) const;
};

} // namespace calendars
} // namespace time
} // namespace okami
