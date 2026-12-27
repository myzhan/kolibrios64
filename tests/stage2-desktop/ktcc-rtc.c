/* Run only inside the disposable QEMU guest. */
#include <sys/rtc.h>
#include <stdio.h>

#define CHECK(expr) do { if (!(expr)) return __LINE__; } while (0)
#define DATE(y, m, d) ((y) << 16 | (m) << 8 | (d))
static long date_now(void) { return k64_call(13, 0, 0, 0, 0); }
static long time_now(void) { return k64_call(13, 3, 0, 0, 0); }

static int probe(void)
{
    static const unsigned invalid_times[] = {
        0x000024, 0x006000, 0x600000, 0x00001a, 0x002f00, 0x1a0000
    };
    static const unsigned invalid_dates[] = {
        0x0101a0, 0x01011a, 0x010a24, 0x1a0124, 0x000124, 0x010024,
        0x011324, 0x320124, 0x310424, 0x311124, 0x300224, 0x290223
    };
    ksys_time_t t;
    ksys_date_t d;
    CHECK(KSYS_SET_TIME_OK == 0 && KSYS_SET_TIME_WRONG_PARAM == 1 && KSYS_SET_TIME_CMOS == 2);

    CHECK(!k64_call(13, 68, DATE(2025, 1, 1), 0, 2));
    t.val = 0x124519;
    CHECK(_ksys_set_time(t) == KSYS_SET_TIME_OK);
    d.val = 0x290224;
    CHECK(_ksys_set_date(d) == KSYS_SET_TIME_OK);
    CHECK(date_now() == DATE(2024, 2, 29));
    CHECK(_ksys_get_date().val == d.val);
    /* Seconds may advance between the write and the two reads. */
    long raw = time_now();
    CHECK(raw >= (19 << 16 | 45 << 8 | 12) && raw <= (19 << 16 | 45 << 8 | 18));
    t = _ksys_get_time();
    CHECK(t.hour == 0x19 && t.min == 0x45 && t.sec >= 0x12 && t.sec <= 0x18);

    for (unsigned i = 0; i < sizeof(invalid_times)/sizeof(*invalid_times); ++i) {
        t.val = invalid_times[i];
        CHECK(_ksys_set_time(t) == KSYS_SET_TIME_WRONG_PARAM);
    }
    for (unsigned i = 0; i < sizeof(invalid_dates)/sizeof(*invalid_dates); ++i) {
        d.val = invalid_dates[i];
        CHECK(_ksys_set_date(d) == KSYS_SET_TIME_WRONG_PARAM);
    }
    CHECK(date_now() == DATE(2024, 2, 29));
    CHECK((time_now() >> 8) == (19 << 8 | 45));

    /* A midnight write must not be confused with RTC_KEEP_TIME. */
    t.val = 0;
    CHECK(_ksys_set_time(t) == KSYS_SET_TIME_OK);
    raw = time_now();
    CHECK(raw >= 0 && raw <= 6 && date_now() == DATE(2024, 2, 29));
    d.val = 0x290200;
    CHECK(_ksys_set_date(d) == KSYS_SET_TIME_OK && date_now() == DATE(2000, 2, 29));
    d.val = 0x311299;
    CHECK(_ksys_set_date(d) == KSYS_SET_TIME_OK && date_now() == DATE(2099, 12, 31));
    CHECK(_ksys_get_date().val == d.val);
    /* Native date writes can change the century. The KTCC call cannot. */
    CHECK(!k64_call(13, 68, DATE(1995, 1, 1), 0, 2));
    d.val = 0x300998;
    CHECK(_ksys_set_date(d) == KSYS_SET_TIME_OK && date_now() == DATE(1998, 9, 30));
    CHECK(!k64_call(13, 68, DATE(2101, 1, 1), 0, 2));
    d.val = 0x290200;
    CHECK(_ksys_set_date(d) == KSYS_SET_TIME_WRONG_PARAM);
    CHECK(date_now() == DATE(2101, 1, 1));
    d.val = 0x290204;
    CHECK(_ksys_set_date(d) == KSYS_SET_TIME_OK && date_now() == DATE(2104, 2, 29));
    CHECK(_ksys_get_date().val == d.val);
    return 0;
}

int main(void)
{
    long date = date_now(), time = time_now();
    CHECK(date > 0 && time >= 0);
    int line = probe();
    long observed = date_now();
    CHECK(!k64_call(13, 68, date, time, 0));
    if (line) printf("RTC check failed at line %d, date %lx\n", line, observed);
    else puts("RTC round trip OK");
    return line;
}
