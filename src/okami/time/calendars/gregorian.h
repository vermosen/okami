#pragma once

#include <okami/time/calendar.h>

namespace okami {
namespace time {
namespace calendars {

/**
 * @brief Abstract Gregorian calendar base class
 * 
 * This abstract class provides Easter calculation utilities for calendars
 * based on the Gregorian calendar system. Derived classes must implement
 * is_business_day() and holidays() methods to define specific holiday rules.
 * 
 * Easter is calculated using the Anonymous Gregorian algorithm (Meeus/Jones/Butcher)
 */
class gregorian : public calendar {
public:
    /**
     * @brief Virtual destructor
     */
    virtual ~gregorian() = default;

    bool is_business_day(const date& d) const override = 0;

    std::vector<date> holidays(int year) const override = 0;

    /**
     * @brief Calculate Easter Sunday for a given year
     * @param year The year (1583 onwards for Gregorian calendar)
     * @return The date of Easter Sunday
     * 
     * Uses pre-calculated cache for years 2000-2300, otherwise uses
     * the Anonymous Gregorian algorithm (Meeus/Jones/Butcher)
     * Valid for all years in the Gregorian calendar (1583 onwards)
     */
    static date easter_sunday(int year);

    /**
     * @brief Calculate Good Friday for a given year
     * @param year The year
     * @return The date of Good Friday (2 days before Easter Sunday)
     */
    static date good_friday(int year);

    /**
     * @brief Calculate Easter Monday for a given year
     * @param year The year
     * @return The date of Easter Monday (day after Easter Sunday)
     */
    static date easter_monday(int year);
};

} // namespace calendars
} // namespace time
} // namespace okami
