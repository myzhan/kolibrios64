#ifndef K64_SYS_RTC_H
#define K64_SYS_RTC_H
#include <sys/ksys.h>

/* Original KTCC function 22. The public fields are BCD, while K64
 * SYSTEM_RTC_SET receives binary fields with the reverse byte order. */
typedef enum KSYS_SET_TIME_ERR {
    KSYS_SET_TIME_OK = 0,
    KSYS_SET_TIME_WRONG_PARAM = 1,
    KSYS_SET_TIME_CMOS = 2
} ksys_set_time_err;

static inline unsigned k64_rtc_decode(unsigned byte)
{
    unsigned ones = byte & 15, tens = byte >> 4;
    return ones > 9 || tens > 9 ? 100 : tens * 10 + ones;
}

static inline ksys_set_time_err k64_rtc_result(long status)
{
    if (status == 0) return KSYS_SET_TIME_OK;
    return status == -1 ? KSYS_SET_TIME_WRONG_PARAM : KSYS_SET_TIME_CMOS;
}

static inline ksys_set_time_err _ksys_set_time(ksys_time_t time)
{
    unsigned h = k64_rtc_decode(time.hour);
    unsigned m = k64_rtc_decode(time.min);
    unsigned s = k64_rtc_decode(time.sec);
    if (h > 23 || m > 59 || s > 59) return KSYS_SET_TIME_WRONG_PARAM;
    /* A zero date leaves the calendar untouched, including at midnight. */
    return k64_rtc_result(k64_call(13, 68, 0, h << 16 | m << 8 | s, 0));
}

static inline ksys_set_time_err _ksys_set_date(ksys_date_t date)
{
    unsigned y = k64_rtc_decode(date.year);
    unsigned m = k64_rtc_decode(date.month);
    unsigned d = k64_rtc_decode(date.day);
    if (y > 99 || !m || m > 12 || !d || d > 31) return KSYS_SET_TIME_WRONG_PARAM;

    /* The i386 call writes CMOS registers 7..9 and retains the century.
     * Let K64 validate the full Gregorian date and update the weekday.
     * RTC_KEEP_TIME (2) avoids writing back a stale time sample. */
    long today = k64_call(13, 0, 0, 0, 0);
    if (today <= 0) return KSYS_SET_TIME_CMOS;
    y += ((unsigned)today >> 16) / 100 * 100;
    return k64_rtc_result(k64_call(13, 68, y << 16 | m << 8 | d, 0, 2));
}
#endif
