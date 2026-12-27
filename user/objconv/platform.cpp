// SPDX-License-Identifier: GPL-3.0-or-later
// Freestanding AMD64 runtime for Agner Fog's Objconv.
#include <limits.h>
#include <stddef.h>
#include <stdarg.h>

extern "C" {
long obj_call(long,long,long,long,long);
long console_out(const char*, size_t);
[[noreturn]] void exit(int);
void *memcpy(void *,const void *,size_t);
void *memmove(void *,const void *,size_t);
void *memset(void *,int,size_t);
void *memchr(const void *,int,size_t);
size_t strlen(const char*);
int strcmp(const char*,const char*);
int strncmp(const char*,const char*,size_t);
int strncasecmp(const char*,const char*,size_t);
int strcasecmp(const char*,const char*);
char *strcat(char*,const char*);
char *strncat(char*,const char*,size_t);
char *strchr(const char*,int);
char *strstr(const char*,const char*);
char *strcpy(char*,const char*);
char *strncpy(char*,const char*,size_t);
int atoi(const char*);
int printf(const char*,...);
int sprintf(char*,const char*,...);
int snprintf(char*,size_t,const char*,...);
using time_t = long;
time_t time(time_t*);
char *ctime(const time_t*);
struct FILE;
FILE *fopen(const char*,const char*);
int fclose(FILE*);
int fseek(FILE*,long,int);
void rewind(FILE*);
long ftell(FILE*);
size_t fread(void*,size_t,size_t,FILE*);
size_t fwrite(const void*,size_t,size_t,FILE*);
}
#define SEEK_END 2
#define fprintf(stream,...) printf(__VA_ARGS__)

#define OS(n,a,b,c,d) obj_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

// Each CMemoryBuffer owns a resizable lifetime. Page blocks are independent
// so the larger allocations can be returned to the OS during conversion.
void *operator new[](size_t size) {
    long block = OS(10,48,size ? size : 1,0,0);
    if (block <= 0) {
        printf("\nObjconv: out of memory\n");
        exit(1);
    }
    return (void *)block;
}
void operator delete[](void *block) noexcept {
    if (block) OS(10,49,block,0,0);
}
void operator delete[](void *block, size_t) noexcept { delete[] (char *)block; }
// Only CCommandLineInterpreter has a static destructor. Its buffers are
// reclaimed automatically together with the address space.
extern "C" int atexit(void (*)()) { return 0; }

void *memcpy(void *out, const void *in, size_t n) {
    void *result=out;
    __asm__("rep movsb" : "+D"(out), "+S"(in), "+c"(n) : : "memory");
    return result;
}
void *memmove(void *out, const void *in, size_t n) {
    if ((size_t)out - (size_t)in >= n) return memcpy(out,in,n);
    while (n) { --n; ((char *)out)[n]=((const char *)in)[n]; }
    return out;
}
void *memset(void *out, int value, size_t n) {
    void *result=out;
    __asm__("rep stosb" : "+D"(out), "+c"(n) : "a"(value) : "memory");
    return result;
}
void *memchr(const void *s,int c,size_t n) {
    auto p=(const unsigned char *)s;
    for (; n; ++p,--n) if (*p==(unsigned char)c) return (void *)p;
    return nullptr;
}
size_t strlen(const char *s) { auto p=s; while (*p) ++p; return p-s; }
char *strcpy(char *d, const char *s) {
    auto p=d;
    while ((*p++=*s++)) {}
    return d;
}
char *strncpy(char *d,const char *s,size_t n) {
    size_t i=0;
    while (i<n && *s) d[i++]=*s++;
    memset(d+i,0,n-i);
    return d;
}
char *strncat(char *d,const char *s,size_t n) {
    char *p=d+strlen(d);
    while (n-- && *s) *p++=*s++;
    *p=0;
    return d;
}
char *strcat(char *d,const char *s) { strcpy(d+strlen(d),s); return d; }
static int lower(unsigned char c) { return c>='A' && c<='Z' ? c+32 : c; }
int strncmp(const char *a,const char *b,size_t n) {
    while (n--) {
        int diff=(unsigned char)*a-(unsigned char)*b;
        if (diff || !*a) return diff;
        ++a; ++b;
    }
    return 0;
}
int strncasecmp(const char *a,const char *b,size_t n) {
    while (n--) {
        int diff=lower(*a)-lower(*b);
        if (diff || !*a) return diff;
        ++a; ++b;
    }
    return 0;
}
int strcmp(const char *a,const char *b) { return strncmp(a,b,~0ul); }
int strcasecmp(const char *a,const char *b) { return strncasecmp(a,b,~0ul); }
char *strchr(const char *s,int c) {
    while (*s && *s!=(char)c) ++s;
    return *s==(char)c ? (char*)s : nullptr;
}
char *strstr(const char *s,const char *q) {
    size_t n=strlen(q);
    if (!n) return (char*)s;
    while (*s) {
        if (!strncmp(s,q,n)) return (char*)s;
        ++s;
    }
    return nullptr;
}
int atoi(const char *s) {
    while (*s==' ' || (*s>='\t' && *s<='\r')) ++s;
    bool neg=*s=='-';
    if (neg || *s=='+') ++s;
    unsigned x=0;
    while (*s>='0' && *s<='9') x=x*10+(*s++-'0');
    return neg ? -x : x;
}

// Objconv performs one synchronous read or write at a time. Writes use the
// kernel's staging interface so a failed conversion never truncates a file.
struct FILE { long fd; bool failed; };
static FILE stream;
FILE *fopen(const char *name,const char *mode) {
    if (*mode=='w') {
        if (OS(11,6,name,0,0)) return nullptr;
        stream={-1,false};
    } else {
        long fd=OS(4,name,0,0,0);
        if (fd<0) return nullptr;
        stream={fd,false};
    }
    return &stream;
}
int fclose(FILE *f) {
    if (f->fd>=0) return OS(6,f->fd,0,0,0);
    if (!f->failed && !OS(11,8,0,0,0)) return 0;
    OS(11,9,0,0,0);
    return -1;
}
int fseek(FILE *f,long offset,int whence) {
    return OS(7,f->fd,offset,whence,0)<0 ? -1 : 0;
}
void rewind(FILE *f) { fseek(f,0,0); }
long ftell(FILE *f) { return OS(7,f->fd,0,1,0); }
size_t fread(void *out,size_t width,size_t count,FILE *f) {
    if (!width || count > size_t(-1)/width) return 0;
    size_t n=width*count, done=0;
    while (done<n) {
        long rc=OS(5,f->fd,(char *)out+done,n-done,0);
        if (rc<=0) break;
        done+=rc;
    }
    return done/width;
}
size_t fwrite(const void *in,size_t width,size_t count,FILE *f) {
    if (!width) return 0;
    if (count > size_t(-1)/width) { f->failed=true; return 0; }
    size_t n=width*count,done=0;
    while (done<n) {
        size_t block=n-done<16384 ? n-done : 16384;
        if (OS(11,7,(const char *)in+done,block,0)) {
            f->failed=true;
            break;
        }
        done+=block;
    }
    return done/width;
}

static int month_days(int year, int month) {
    static const unsigned char days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    return days[month-1] + (month==2 && year%4==0 && (year%100!=0 || year%400==0));
}
time_t time(time_t *result) {
    long date=OS(13,0,0,0,0), t=OS(13,3,0,0,0);
    int year=date>>16,month=date>>8&255,day=date&255;
    if (t<0 || year<1970 || year>9999 || month<1 || month>12 || day<1 || day>31) return -1;
    long days=day-1;
    for (int y=1970; y<year; ++y) days+=337+month_days(y,2);
    for (int m=1; m<month; ++m) days+=month_days(year,m);
    time_t value=days*86400+(t>>16)*3600+(t>>8&255)*60+(t&255);
    if (result) *result=value;
    return value;
}
char *ctime(const time_t *value) {
    static char buf[28];
    static const char *const days[]={"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
    static const char *const months[]={"Jan","Feb","Mar","Apr","May","Jun",
                                      "Jul","Aug","Sep","Oct","Nov","Dec"};
    if (*value<0 || *value>=253402300800L) return nullptr;
    int left=*value/86400, clock=*value%86400, weekday=(left+4)%7;
    int year=1970, month=1;
    while (left>=337+month_days(year,2)) left-=337+month_days(year++,2);
    while (left>=month_days(year,month)) left-=month_days(year,month++);
    snprintf(buf,sizeof buf,"%s %s %2i %02i:%02i:%02i %04i\n",
             days[weekday],months[month-1],left+1,clock/3600,clock/60%60,clock%60,year);
    return buf;
}

// Objconv uses %.2f for its version and %.7G, %.8G, %.16G for literals.
// Expand the significand in base ten before rounding, including subnormals.
static char *real_text(char *p, double x, int precision, bool general) {
    unsigned long bits;
    memcpy(&bits,&x,8);
    if (bits>>63) *p++='-';
    int exponent=(bits>>52)&2047;
    unsigned long m=bits&((1ul<<52)-1);
    if (exponent==2047) return strcpy(p,m?"NAN":"INF")+3;
    if (exponent) m|=1ul<<52;
    exponent=(exponent?exponent:1)-1075;
    unsigned char digits[800];
    int n=0;
    do { digits[n++]=m%10; m/=10; } while (m);
    int shift=exponent<0 ? -exponent : exponent;
    if (digits[0] || n>1) {
        for (int i=0;i<shift;++i) {
            int carry=0;
            for (int j=0;j<n;++j) {
                int next=digits[j]*(exponent<0 ? 5 : 2)+carry;
                digits[j]=next%10;
                carry=next/10;
            }
            if (carry) digits[n++]=carry;
        }
    } else exponent=0;
    int power=n-1+(exponent<0?exponent:0);
    int keep=general ? precision : power+1+precision;
    if (keep<1 || keep>32) return strcpy(p,"0")+1;
    if (n>keep) {
        int i=n-keep;
        bool sticky=false;
        for (int j=0;j<i-1;++j) sticky |= digits[j]!=0;
        if (digits[i-1]>5 || (digits[i-1]==5 && (sticky || (digits[i]&1)))) {
            while (i<n && digits[i]==9) digits[i++]=0;
            if (i==n) { digits[n++]=1; ++power; }
            else ++digits[i];
        }
    }
    if (general) {
        if (keep>n) keep=n;
        while (keep>1 && digits[n-keep]==0) --keep;
    }
    bool scientific=general && (power < -4 || power>=precision);
    int point=scientific ? 1 : power+1;
    for (int j=point>0?0:point-1;j<keep || j<point;++j) {
        if (j==point) *p++='.';
        *p++='0'+(j>=0 && j<n && j<keep ? digits[n-1-j] : 0);
    }
    if (scientific) {
        *p++='E';
        *p++=power<0 ? '-' : '+';
        if (power<0) power=-power;
        if (power>=100) *p++='0'+power/100;
        *p++='0'+power/10%10;
        *p++='0'+power%10;
    }
    return p;
}

static int format_text(char *out,size_t cap,const char *fmt,va_list args) {
    size_t length=0;
    auto put=[&](char c) {
        if (length+1<cap) out[length]=c;
        ++length;
    };
    while (*fmt) {
        if (*fmt!='%') { put(*fmt++); continue; }
        ++fmt;
        bool left=*fmt=='-';
        if (left) ++fmt;
        bool zero=*fmt=='0';
        int width=0, precision=6;
        while (*fmt>='0' && *fmt<='9') width=width*10+*fmt++-'0';
        if (*fmt=='.') {
            ++fmt; precision=0;
            while (*fmt>='0' && *fmt<='9') precision=precision*10+*fmt++-'0';
        }
        char type=*fmt;
        if (!type) break;
        ++fmt;
        char buf[64];
        const char *str=buf;
        int size=1;
        if (type=='s') {
            str=va_arg(args,const char *);
            if (!str) str="(null)";
            size=strlen(str);
        } else if (type=='c') buf[0]=va_arg(args,int);
        else if (type=='f' || type=='G') size=real_text(buf,va_arg(args,double),precision,type=='G')-buf;
        else if (type=='X' || type=='i' || type=='u' || type=='d') {
            bool sign=type=='i'||type=='d';
            unsigned number=sign ? (unsigned)va_arg(args,int) : va_arg(args,unsigned);
            unsigned base=type=='X' ? 16 : 10;
            bool negative=sign && (int)number<0;
            if (negative) number=0-number;
            char *p=buf+sizeof buf;
            do { *--p="0123456789ABCDEF"[number%base]; number/=base; } while (number);
            if (negative && zero) { put('-'); --width; }
            else if (negative) *--p='-';
            str=p; size=buf+sizeof buf-p;
        } else buf[0]=type;
        if (!left) while (width>size) { put(zero ? '0' : ' '); --width; }
        for (int i=0;i<size;++i) put(str[i]);
        if (left) while (width-->size) put(' ');
    }
    if (cap) out[length<cap?length:cap-1]=0;
    return length;
}
int sprintf(char *out,const char *fmt,...) {
    va_list args; va_start(args,fmt);
    int n=format_text(out,~0ul,fmt,args);
    va_end(args);
    return n;
}
int snprintf(char *out,size_t cap,const char *fmt,...) {
    va_list args; va_start(args,fmt);
    int n=format_text(out,cap,fmt,args);
    va_end(args);
    return n;
}
int printf(const char *fmt,...) {
    static char output[16384];
    va_list args; va_start(args,fmt);
    int n=format_text(output,sizeof output,fmt,args);
    va_end(args);
    if (n>=(int)sizeof output) n=sizeof output-1;
    for (int i=0;i<n;) {
        long done=console_out(output+i,n-i);
        if (done<=0) return -1;
        i+=done;
    }
    return n;
}

int objconv_program(int,char **);
extern "C" int obj_main(const char *text) {
    static char commandline[4096], *argv[2049];
    static char name[]="objconv";
    int argc=1;
    argv[0]=name;
    char *d=commandline;
    while (text && *text) {
        while (*text==' ' || *text=='\t') ++text;
        if (!*text) break;
        if (argc>=2048) return 1;
        argv[argc++]=d;
        bool quoted=false;
        while (*text && (quoted || (*text!=' ' && *text!='\t'))) {
            if (*text=='"') quoted=!quoted;
            else {
                if (d==commandline+sizeof commandline-1) return 1;
                *d++=*text;
            }
            ++text;
        }
        if (quoted) {
            printf("Objconv: unterminated quote\n");
            return 1;
        }
        *d++=0;
    }
    argv[argc]=nullptr;
    return objconv_program(argc,argv);
}

#define main objconv_program
