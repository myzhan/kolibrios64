/* asctime and ctime share their 26-byte output, as specified by C.
   Use the same Sunday-first English names as libc.obj's strftime. */
static char date_string[26];
char *asctime_r(const struct tm *v,char *dst) {
    if (!v || !dst || (unsigned)v->tm_wday>6 || (unsigned)v->tm_mon>11 ||
        v->tm_year < -900 || v->tm_year > 8099 ||
        strftime(dst,26,"%a %b %e %T %Y\n",v)!=25) {
        errno=22;
        return 0;
    }
    return dst;
}
char *asctime(const struct tm *v) { return asctime_r(v,date_string); }
char *ctime_r(const time_t *stamp,char *dst) {
    struct tm v;
    return asctime_r(localtime_r(stamp,&v),dst);
}
char *ctime(const time_t *stamp) { return ctime_r(stamp,date_string); }
