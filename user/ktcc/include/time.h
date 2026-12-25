#ifndef K64_TIME_H
#define K64_TIME_H
#include <stddef.h>
typedef long time_t;
typedef unsigned long clock_t;
#define CLOCKS_PER_SEC 100
clock_t clock(void);
struct tm {
    int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year;
    int tm_wday, tm_yday, tm_isdst;
};
time_t time(time_t *);
struct tm *gmtime_r(const time_t *,struct tm *);
struct tm *localtime_r(const time_t *,struct tm *);
struct tm *gmtime(const time_t *);
struct tm *localtime(const time_t *);
time_t mktime(struct tm *);
double difftime(time_t,time_t);
size_t strftime(char *,size_t,const char *,const struct tm *);
char *asctime(const struct tm *);
char *asctime_r(const struct tm *,char *);
char *ctime(const time_t *);
char *ctime_r(const time_t *,char *);
#endif
