#pragma once

#include <okami/time/date.h>
#include <okami/time/dayconvention.h>
#include <string>
#include <vector>

namespace okami {
namespace time {

// Forward declarations
class period;
enum class dayconvention;

/**
 * @brief Abstract base class for calendars that determine business days
 * 
 * A calendar defines which days are business days and which are holidays.
 * This is useful for financial calculations and scheduling.
 */
class calendar {
public:
    /**
     * @brief Virtual destructor
     */
    virtual ~calendar() = default;

    /**
     * @brief Check if a given date is a business day
     * @param d The date to check
     * @return true if the date is a business day, false otherwise
     */
    virtual bool is_business_day(const date& d) const = 0;

    /**
     * @brief Check if a given date is a holiday
     * @param d The date to check
     * @return true if the date is a holiday, false otherwise
     */
    virtual bool is_holiday(const date& d) const {
        return !is_business_day(d);
    }

    /**
     * @brief Check if a given date is a weekend
     * @param d The date to check
     * @return true if the date is a weekend (Saturday or Sunday)
     */
    virtual bool is_weekend(const date& d) const;

    /**
     * @brief Get the next business day on or after the given date
     * @param d The starting date
     * @return The next business day
     */
    date next_business_day(const date& d) const;

    /**
     * @brief Get the previous business day on or before the given date
     * @param d The starting date
     * @return The previous business day
     */
    date previous_business_day(const date& d) const;

    /**
     * @brief Adjust a date according to a day convention
     * @param d The date to adjust
     * @param convention The day convention to apply
     * @return The adjusted date
     */
    date adjust(const date& d, dayconvention convention) const;

        /**
     * @brief Advance by a number of business days
     * @param d The starting date
     * @param n Number of business days to advance (can be negative)
     * @return The resulting date
     */
    date advance(const date& d, int n) const;

    /**
     * @brief Advance by a period
     * @param d The starting date
     * @param p The period to advance by
     * @return The resulting date
     */
    date advance(const date& d, const period& p, dayconvention conv = dayconvention::unadjusted) const;

    /**
     * @brief Count business days between two dates (exclusive)
     * @param from Start date
     * @return Number of business days between the dates
     */
    int business_days_between(const date& from, const date& to) const;

    /**
     * @brief Get the calendar name
     * @return The name of the calendar
     */
    virtual std::string name() const = 0;

    /**
     * @brief Get list of holidays for a given year
     * @param year The year
     * @return Vector of holiday dates
     */
    virtual std::vector<date> holidays(int year) const = 0;

    /**
     * @brief Get the day of week (0 = Monday, 6 = Sunday)
     * @param d The date
     * @return Day of week
     */
    static int day_of_week(const date& d);

protected:
};

} // namespace time
} // namespace okami
