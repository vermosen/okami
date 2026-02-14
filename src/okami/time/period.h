#pragma once

#include "timeunit.h"
#include <cstdint>

namespace okami {
namespace time {

/**
 * @brief Represents a time period with a unit and count
 */
class period {
public:
    using counter_t = int32_t;

    /**
     * @brief Default constructor - zero period
     */
    constexpr period() noexcept : m_count(0), m_unit(timeunit::days) {}

    /**
     * @brief Construct a period from count and unit
     * @param count Number of units
     * @param unit Time unit
     */
    constexpr period(counter_t count, timeunit unit) noexcept 
        : m_count(count), m_unit(unit) {}

    /**
     * @brief Copy constructor
     * @param other Period to copy from
     */
    constexpr period(const period& other) noexcept 
        : m_count(other.m_count), m_unit(other.m_unit) {}

    /**
     * @brief Get the count
     * @return Number of units
     */
    constexpr counter_t count() const noexcept {
        return m_count;
    }

    /**
     * @brief Get the time unit
     * @return The time unit
     */
    constexpr timeunit unit() const noexcept {
        return m_unit;
    }

    // Comparison operators
    constexpr bool operator==(const period& other) const noexcept {
        return m_count == other.m_count && m_unit == other.m_unit;
    }

    constexpr bool operator!=(const period& other) const noexcept {
        return !(*this == other);
    }

private:
    counter_t m_count;
    timeunit m_unit;
};

} // namespace time
} // namespace okami
