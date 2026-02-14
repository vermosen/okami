#include "calendar.h"
#include "period.h"
#include "dayconvention.h"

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

// Helper function to get day of week
// Returns 0 = Monday, 1 = Tuesday, ..., 6 = Sunday
int calendar::day_of_week(const date& d) {
    // January 1, 1970 (epoch, day 0) was a Thursday
    // Thursday = 3 in our 0=Monday system
    // So: (days_since_epoch + 3) % 7 gives us the day of week
    int days = d.days_since_epoch();
    int dow = (days + 3) % 7;
    
    // Handle negative modulo correctly
    if (dow < 0) {
        dow += 7;
    }
    
    return dow;
}

bool calendar::is_weekend(const date& d) const {
    int dow = day_of_week(d);
    return (dow == 5 || dow == 6);  // Saturday or Sunday
}

date calendar::next_business_day(const date& d) const {
    date result = d;
    
    // Keep advancing until we find a business day
    while (!is_business_day(result)) {
        result += 1;
    }
    
    return result;
}

date calendar::previous_business_day(const date& d) const {
    date result = d;
    
    // Keep going back until we find a business day
    while (!is_business_day(result)) {
        result -= 1;
    }
    
    return result;
}

date calendar::adjust(const date& d, dayconvention convention) const {

    auto rv = d;

    switch (convention) {
        case dayconvention::unadjusted:
            break;
            
        case dayconvention::backward:
            while(!is_business_day(rv)) {
                rv = previous_business_day(rv);
            }
            break;
            
        case dayconvention::following:
            while(!is_business_day(rv)) {
                rv = next_business_day(rv);
            }
            break;
            
        case dayconvention::modifiedfollowing:
            auto candidate = adjust(rv, dayconvention::following);
            // If following crosses into next month, use backward instead
            if (rv.month() != candidate.month()) {
                return adjust(rv, dayconvention::backward);
            }
            break;
        }
    
    return rv;
}

date calendar::advance(const date& d, int n) const {
    if (n == 0) {
        return d;
    }
    
    date result = d;
    int step = (n > 0) ? 1 : -1;
    int remaining = (n > 0) ? n : -n;
    
    while (remaining > 0) {
        result += step;
        
        if (is_business_day(result)) {
            --remaining;
        }
    }
    
    return result;
}

date calendar::advance(const date& d, const period& p, dayconvention conv) const {

    int year, month, day;
    d.to_ymd(year, month, day);
    date rv = d;
    
    switch (p.unit()) {

        case timeunit::days: {

            for (int i = 0; i < std::abs(p.count()); ++i) {
                rv = advance(rv, (p.count() > 0) ? 1 : -1);
            }
            break;
        }

        case timeunit::weeks: {
            rv = rv + (p.count() * 7);
            break;
        }

        case timeunit::months: {
            month += p.count();
            // Normalize month
            while (month > 12) {
                month -= 12;
                year++;
            }
            while (month < 1) {
                month += 12;
                year--;
            }
            // Adjust day if it exceeds days in the new month
            int max_day = days_in_month(year, month);
            if (day > max_day) {
                day = max_day;
            }
            rv = date(year, month, day);
            break;
        }

        case timeunit::quarters: {
            rv = advance(d, period(p.count() * 3, timeunit::months));
            break;
        }

        case timeunit::years: {
            year += p.count();
            // Handle leap year adjustment for Feb 29
            if (month == 2 && day == 29 && !is_leap_year(year)) {
                day = 28;
            }
            rv = date(year, month, day);
            break;
        }


    }   
            
    rv = adjust(rv, conv);
    return rv;
}

int calendar::business_days_between(const date& from, const date& to) const {
    if (from == to) {
        return 0;
    }
    
    int count = 0;
    bool forward = (to > from);
    date current = from;
    date end = to;
    int step = forward ? 1 : -1;
    
    // Advance from the start and count business days up to and including 'to'
    while (current != end) {
        current += step;
        if (is_business_day(current)) {
            count += step;
        }
    }
    
    return count;
}

} // namespace time
} // namespace okami
