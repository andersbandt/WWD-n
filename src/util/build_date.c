/*
 * build_date: see build_date.h. Kept in its own tiny file so forcing it to
 * recompile on every build (CMakeLists.txt) costs nothing.
 */
#include <string.h>

#include <util/build_date.h>

Date build_date(void)
{
    /* __DATE__ is always "Mmm dd yyyy", day space-padded: "Nov 23 2026",
     * "Dec  3 2026". */
    static const char months[] = "JanFebMarAprMayJunJulAugSepOctNovDec";
    const char *s = __DATE__;
    Date d = {.day = 1, .month = 1, .year = 2026};

    for (int m = 0; m < 12; m++) {
        if (strncmp(s, &months[m * 3], 3) == 0) {
            d.month = (uint8_t)(m + 1);
            break;
        }
    }

    d.day  = (uint8_t)(((s[4] == ' ') ? 0 : (s[4] - '0')) * 10 + (s[5] - '0'));
    d.year = (uint16_t)((s[7] - '0') * 1000 + (s[8] - '0') * 100 +
                        (s[9] - '0') * 10 + (s[10] - '0'));
    return d;
}
