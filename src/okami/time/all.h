#pragma once

/**
 * @file all.h
 * @brief Convenience header that includes all okami/time components
 */

// Core time types
#include "timeunit.h"
#include "dayconvention.h"
#include "period.h"
#include "date.h"
#include "calendar.h"

// Calendar implementations
#include "calendars/null.h"
#include "calendars/weekend.h"
#include "calendars/gregorian.h"
#include "calendars/target.h"
