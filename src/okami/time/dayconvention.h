#pragma once

namespace okami {
namespace time {

/**
 * @brief Day convention enumeration for date adjustments
 */
enum class dayconvention {
    unadjusted,
    backward,
    following,
    modifiedfollowing
};

} // namespace time
} // namespace okami
