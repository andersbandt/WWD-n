#ifndef UTIL_BUILD_DATE_H
#define UTIL_BUILD_DATE_H

#include <peripheral/clock.h>   /* Date */

/**
 * @brief The date this firmware was built, from the compiler's __DATE__.
 *
 * Used as the seed for the date setter when the RV-3028 has lost power and
 * come back at its 2000-01-01 reset default (see rv3028_time_is_set()). It
 * is always the right year and usually the right month, and it moves forward
 * on its own every time the board is reflashed.
 *
 * CMakeLists.txt forces build_date.c to recompile on every build — __DATE__
 * is frozen at the time its translation unit was compiled, so without that
 * an incremental build would keep shipping the date of the last full one.
 */
Date build_date(void);

#endif /* UTIL_BUILD_DATE_H */
