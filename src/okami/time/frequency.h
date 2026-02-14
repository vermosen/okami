#pragma once

namespace okami {
namespace time {

/**
 * @brief Time unit enumeration for date calculations
 */
enum class frequency {
    once = 0,
    annual = 1,
    semiannual = 2,
    quarterly = 4,
    monthly = 12
};

} // namespace time
} // namespace okami
