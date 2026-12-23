// Interfaces used by the portable ANSI build of Lua 5.2.
static double pow(double a,double b) {
    if(!b || a==1) return 1;
    if(!a) return b<0 ? __builtin_inf() : 0;
    if(a>0) return positive_power(a,b);
    if(b>=0x1p63 || b< -0x1p63 || (long)b!=b) return __builtin_nan("");
    double v=positive_power(-a,b);
    return (long)b&1 ? -v:v;
}
// Lua uses %.14g for both tostring and numeric writes. The guest libc's
// compact printf retains trailing zeroes and only nine fractional digits.
static int number_text(char *out,double value) {
    char *p=out;
    if(__builtin_signbit(value)) {*p++='-';value=-value;}
    if(!__builtin_isfinite(value)) {
        strcpy(p,__builtin_isnan(value)?"nan":"inf");
        return p-out+3;
    }
    int exponent=0;
    long double v=value;
    if(v) {
        while(v>=10) {v/=10;++exponent;}
        while(v<1) {v*=10;--exponent;}
    }
    unsigned long n=(unsigned long)(v*10000000000000.L+0.5L);
    if(n>=100000000000000UL) {n/=10;++exponent;}
    char digits[14];
    for(int i=13;i>=0;i--) {digits[i]='0'+n%10;n/=10;}
    int len=14;
    while(len>1 && digits[len-1]=='0') --len;
    int exp=exponent < -4 || exponent>=14;
    int point=exp ? 1 : exponent+1;
    if(point<1) {
        *p++='0';*p++='.';
        for(int i=point;i<0;i++) *p++='0';
    }
    for(int i=0;i<len || i<point;i++) {
        if(point>0 && i==point) *p++='.';
        *p++=i<len?digits[i]:'0';
    }
    if(exp) {
        *p++='e';
        *p++=exponent<0?'-':'+';
        int e=abs(exponent);
        if(e>=100) *p++='0'+e/100;
        *p++='0'+e/10%10;
        *p++='0'+e%10;
    }
    *p=0;
    return p-out;
}

#include "printf.inc"
static int sprintf(char *s,const char *fmt,...) {
    va_list ap;va_start(ap,fmt);
    int n=!strcmp(fmt,"%.14g") ? number_text(s,va_arg(ap,double)) :
          _vsnprintf(_out_buffer,s,SIZE_MAX,fmt,ap);
    va_end(ap);
    return n;
}
static int print_to(FILE *f,const char *fmt,va_list ap) {
    char text[512],*p=text;
    if(!strcmp(fmt,"%.14g")) {
        int n=number_text(text,va_arg(ap,double));
        return fwrite(text,1,n,f)==(size_t)n ? n:-1;
    }
    va_list copy;
    va_copy(copy,ap);
    int n=_vsnprintf(_out_buffer,p,sizeof(text),fmt,copy);
    va_end(copy);
    if(n<0) return -1;
    if(n>=(int)sizeof(text)) {
        p=malloc((size_t)n+1);
        if(!p) return -1;
        _vsnprintf(_out_buffer,p,n+1,fmt,ap);
    }
    if(fwrite(p,1,n,f)!=(size_t)n) n=-1;
    if(p!=text) free(p);
    return n;
}
int printf(const char *fmt,...) {
    va_list ap;va_start(ap,fmt);int n=print_to(stdout,fmt,ap);va_end(ap);return n;
}
int fprintf(FILE *f,const char *fmt,...) {
    va_list ap;va_start(ap,fmt);int n=print_to(f,fmt,ap);va_end(ap);return n;
}
int puts(const char *s) {return fputs(s,stdout)<0 ? -1:fputc(10,stdout);}
int putchar(int ch) {return fputc(ch,stdout);}
enum { LC_ALL, LC_COLLATE, LC_CTYPE, LC_MONETARY, LC_NUMERIC, LC_TIME };
static char *setlocale(int cat,const char *s) {return !s || !*s || !strcmp(s,"C") ? "C":0;}
static struct lconv {char *decimal_point;} numeric={ "." };
#define localeconv() (&numeric)
#define strcoll strcmp
static char *strerror(int e) {return e==34 ? "Out of range":"File or device unavailable";}
static char *getenv(const char *key) {
    return 0;
}
static FILE *freopen(const char *name,const char *mode,FILE *old) {
    fclose(old);
    return fopen(name,mode);
}
#define L_tmpnam 32
static char *tmpnam(char *buffer) {
    static unsigned counter;
    for(int i=0;i<100;i++) {
        sprintf(buffer,"/L%07X.TMP",++counter);
        unsigned long info[5];
        if(call(11,34,buffer,info,sizeof info)) return buffer;
    }
    return NULL;
}
static FILE *tmpfile(void) {
    char name[L_tmpnam];
    FILE *f=tmpnam(name) ? fopen(name,"w+bx") : NULL;
    if(f) f->temporary=1;
    return f;
}
static int fscanf(FILE *f,const char *fmt,double *out) {
    char text[128],*end;
    int c,n=0;
    do c=fgetc(f);while(isspace(c));
    while(c>=0 && n<127 && strchr("0123456789-+.eE",c)) {
        text[n++]=c;
        c=fgetc(f);
    }
    ungetc(c,f);
    text[n]=0;
    *out=strtod(text,&end);
    return end!=text;
}
enum {_IONBF,_IOLBF,_IOFBF};
static int setvbuf(FILE *f,char *p,int mode,size_t n) {return mode==_IONBF ? 0:-1;}
extern long lua_ticks(void);
static long clock(void) {return lua_ticks();}
static time_t mktime(struct tm *t) {
    long year=(long)t->tm_year+1900,month=t->tm_mon;
    if(month<0) {long n=(11-month)/12;month+=12*n;year-=n;}
    year+=month/12;
    month%=12;
    if(month<2) --year;
    long era=(year>=0 ? year : year-399)/400;
    long y=year-era*400;
    long days=era*146097 + y*365+y/4-y/100 + (153*(month<2 ? month+10 : month-2)+2)/5+t->tm_mday-1-719468;
    return days*86400+3600L*t->tm_hour+60L*t->tm_min+t->tm_sec;
}
static time_t time(time_t *out) {
    unsigned d=call(13,0,0,0,0),h=call(13,3,0,0,0);
    struct tm t={h&255,(h>>8)&255,(h>>16)&255,d&255,((d>>8)&255)-1,(d>>16)-1900};
    time_t n=mktime(&t);
    if(out) *out=n;
    return n;
}
#define gmtime localtime
#define difftime(a,b) ((double)(a)-(b))
char *tzname[]={"UTC","UTC"};
long timezone;
#include "strftime.inc"
extern Input k64_result(long,long,long,long,long);
static int system(const char *cmd) {
    if(!cmd) return 1;
    if(!*cmd || strlen(cmd)>=4095) return -1;
    char *args=malloc(strlen(cmd)+1);
    if(!args) return -1;
    strcpy(args,cmd);
    char *p=args;
    while(*p && *p!=' ') ++p;
    if(*p) *p++=0;
    long pid=call(10,26,args,p,0);
    free(args);
    if(pid<0) return -1;
    Input wait=k64_result(10,11,pid,0,0);
    return wait.value ? -1 : wait.extra;
}
#define fgets lua_getline
