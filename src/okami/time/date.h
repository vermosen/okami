#pragma once

#include <cstdint>
#include <chrono>
#include <string>

namespace okami {
namespace time {

// Constexpr helper to convert year/month/day to days since epoch
constexpr int ymd_to_days_constexpr(int year, int month, int day) {
    // Algorithm based on civil calendar
    year -= (month <= 2) ? 1 : 0;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const int yoe = year - era * 400;
    const int doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

/**
 * @brief A date class that stores days from epoch (January 1, 1970)
 */
class date {
public:
    using counter_t = int32_t;

    /**
     * @brief Default constructor - initializes to epoch (1970-01-01)
     */
    constexpr date() noexcept : m_counter(0) {}

    /**
     * @brief Construct from days since epoch
     * @param days Number of days since January 1, 1970
     */
    constexpr explicit date(counter_t days) noexcept : m_counter(days) {}

    /**
     * @brief Construct from year, month, day
     * @param year Year (e.g., 2026)
     * @param month Month (1-12)
     * @param day Day of month (1-31)
     */
    constexpr date(int year, int month, int day) 
        : m_counter(ymd_to_days_constexpr(year, month, day)) {}

    /**
     * @brief Get the number of days since epoch
     * @return Days since January 1, 1970
     */
    constexpr counter_t days_since_epoch() const noexcept {
        return m_counter;
    }

    /**
     * @brief Get year, month, day components
     */
    void to_ymd(int& year, int& month, int& day) const;

    /**
     * @brief Get the year component
     */
    int year() const;

    /**
     * @brief Get the month component (1-12)
     */
    int month() const;

    /**
     * @brief Get the day component (1-31)
     */
    int day() const;

    /**
     * @brief Convert to string in ISO format (YYYY-MM-DD)
     */
    std::string to_string() const;

    /**
     * @brief Get today's date
     */
    static date today();

    // Comparison operators
    constexpr bool operator==(const date& other) const noexcept {
        return m_counter == other.m_counter;
    }

    constexpr bool operator!=(const date& other) const noexcept {
        return m_counter != other.m_counter;
    }

    constexpr bool operator<(const date& other) const noexcept {
        return m_counter < other.m_counter;
    }

    constexpr bool operator<=(const date& other) const noexcept {
        return m_counter <= other.m_counter;
    }

    constexpr bool operator>(const date& other) const noexcept {
        return m_counter > other.m_counter;
    }

    constexpr bool operator>=(const date& other) const noexcept {
        return m_counter >= other.m_counter;
    }

    // Arithmetic operators
    constexpr date operator+(counter_t days) const noexcept {
        return date(m_counter + days);
    }

    constexpr date operator-(counter_t days) const noexcept {
        return date(m_counter - days);
    }

    constexpr counter_t operator-(const date& other) const noexcept {
        return m_counter - other.m_counter;
    }

    date& operator+=(counter_t days) noexcept {
        m_counter += days;
        return *this;
    }

    date& operator-=(counter_t days) noexcept {
        m_counter -= days;
        return *this;
    }

private:
    counter_t m_counter;
};

} // namespace time
} // namespace okami
