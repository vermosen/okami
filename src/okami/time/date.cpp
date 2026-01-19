#include "date.h"
#include <chrono>
#include <sstream>
#include <iomanip>

namespace okami {
namespace time {

// Helper function to check if a year is a leap year
static bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Helper function to get days in a month
static int days_in_month(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year)) {
        return 29;
    }
    return days[month - 1];
}

// Convert year/month/day to days since epoch
static int ymd_to_days(int year, int month, int day) {
    // Algorithm based on civil calendar
    year -= (month <= 2) ? 1 : 0;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const int yoe = year - era * 400;
    const int doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

// Convert days since epoch to year/month/day
static void days_to_ymd(int days, int& year, int& month, int& day) {
    days += 719468;
    const int era = (days >= 0 ? days : days - 146096) / 146097;
    const int doe = days - era * 146097;
    const int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    year = yoe + era * 400;
    const int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const int mp = (5 * doy + 2) / 153;
    day = doy - (153 * mp + 2) / 5 + 1;
    month = mp + (mp < 10 ? 3 : -9);
    year += (month <= 2) ? 1 : 0;
}

date::date(int year, int month, int day) 
    : m_counter(ymd_to_days(year, month, day)) {
}

void date::to_ymd(int& year, int& month, int& day) const {
    days_to_ymd(m_counter, year, month, day);
}

int date::year() const {
    int y, m, d;
    to_ymd(y, m, d);
    return y;
}

int date::month() const {
    int y, m, d;
    to_ymd(y, m, d);
    return m;
}

int date::day() const {
    int y, m, d;
    to_ymd(y, m, d);
    return d;
}

std::string date::to_string() const {
    int y, m, d;
    to_ymd(y, m, d);
    std::ostringstream oss;
    oss << std::setfill('0') 
        << std::setw(4) << y << '-'
        << std::setw(2) << m << '-'
        << std::setw(2) << d;
    return oss.str();
}

date date::today() {
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    auto days_since_epoch = time_t_now / 86400;
    return date(static_cast<counter_t>(days_since_epoch));
}

} // namespace time
} // namespace okami
