/* The guest RTC has no timezone service. Treat its readings as UTC. */
static unsigned rtc_bcd(unsigned n) { return (n/10)*16+n%10; }
ksys_time_t _ksys_get_time(void) {
    long v=k64_call(13,3,0,0,0);
    ksys_time_t t;
    t.val=v<0 ? ~0U : rtc_bcd(v>>16)|(rtc_bcd((v>>8)&255)<<8)|(rtc_bcd(v&255)<<16);
    return t;
}
ksys_date_t _ksys_get_date(void) {
    long v=k64_call(13,0,0,0,0);
    ksys_date_t d;
    d.val=v<=0 ? ~0U : rtc_bcd((v>>16)%100)|(rtc_bcd((v>>8)&255)<<8)|(rtc_bcd(v&255)<<16);
    return d;
}
static long floor_div(long n,long d) { return n/d-(n%d<0); }
static long jan1(long year) {
    long y=year-1;
    return y*365+floor_div(y,4)-floor_div(y,100)+floor_div(y,400)-719162;
}
static int month_days(long year,int m) {
    static const char days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    return days[m]+(m==1 && year%4==0 && (year%100!=0 || year%400==0));
}
struct tm *gmtime_r(const time_t *stamp,struct tm *out) {
    if(!stamp || !out) return 0;
    long days=floor_div(*stamp,86400), secs=*stamp%86400;
    if(secs<0) secs+=86400;
    /* Each Gregorian cycle contains exactly 146097 days. */
    long year=1970+floor_div(days*400,146097);
    while(jan1(year)>days) year--;
    while(jan1(year+1)<=days) year++;
    if(year-1900 < -2147483648L || year-1900 > 2147483647L) return 0;
    out->tm_year=year-1900;
    out->tm_yday=days-jan1(year);
    out->tm_wday=((days+4)%7+7)%7;
    int i=0,day=out->tm_yday;
    while(day>=month_days(year,i)) { day-=month_days(year,i); i++; }
    out->tm_mon=i;
    out->tm_mday=day+1;
    out->tm_isdst=0;
    out->tm_hour=secs/3600;
    out->tm_min=secs/60%60;
    out->tm_sec=secs%60;
    return out;
}
struct tm *localtime_r(const time_t *t,struct tm *out) { return gmtime_r(t,out); }
struct tm *gmtime(const time_t *t) { static struct tm buf; return gmtime_r(t,&buf); }
struct tm *localtime(const time_t *t) { return gmtime(t); }
time_t mktime(struct tm *in) {
    if(!in) return -1;
    long carry=floor_div(in->tm_mon,12);
    long year=1900L+in->tm_year+carry;
    long day=jan1(year)+in->tm_mday-1;
    for(int i=0;i<in->tm_mon-carry*12;i++) day+=month_days(year,i);
    time_t result=day*86400+in->tm_hour*3600L+in->tm_min*60L+in->tm_sec;
    return gmtime_r(&result,in)?result:-1;
}
time_t time(time_t *out) {
    time_t result=-1;
    for(int i=0;i<3;i++) {
        long date=k64_call(13,0,0,0,0), clock=k64_call(13,3,0,0,0);
        if(date<=0 || clock<0 || date!=k64_call(13,0,0,0,0)) continue;
        struct tm v;
        v.tm_year=(date>>16)-1900;
        v.tm_mon=((date>>8)&255)-1;
        v.tm_mday=date&255;
        v.tm_hour=clock>>16;
        v.tm_min=(clock>>8)&255;
        v.tm_sec=clock&255;
        result=mktime(&v);
        break;
    }
    if(out) *out=result;
    return result;
}
double difftime(time_t a,time_t b) {
    if((a<0)==(b<0)) return (double)(a-b);
    return (double)a-(double)b;
}

/* SYS_SYSTEM.UPTIME returns nanoseconds in RAX and 100 Hz ticks in RDX. */
unsigned long _ksys_get_ns_count(void) { return k64_call(13,164,0,0,0); }
clock_t clock(void) { return k64_call6(13,164,0,0,0,0,0).bytes; }
unsigned _ksys_get_tick_count(void) { return (unsigned)clock(); }
