/* Freestanding host services used by the TinyCC single translation unit. */
#include "platform.h"

extern long native_call(long,long,long,long,long);
#define call(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

void exit(int status) {
    call(0,status,0,0,0);
    __builtin_unreachable();
}
void abort(void) {
    fprintf(stderr,"tcc: internal compiler error\n");
    exit(1);
}

/* Bucket small allocations so tokens do not cost a complete page each.
 * Process teardown returns any remaining pages, including fatal error paths. */
typedef struct block {
    struct block *next;
    size_t bytes;
} Block;
static Block *bins[24];
static unsigned class_for(size_t total) {
    unsigned k=5;
    while ((1UL<<k)<total) k++;
    return k;
}
void *malloc(size_t n) {
    if (n>=(1<<23)-sizeof(Block)) return NULL;
    unsigned k=class_for(n+sizeof(Block));
    size_t size=1UL<<k;
    if (!bins[k]) {
        size_t bytes=size<4096?4096:size;
        long address=call(10,48,bytes,0,0);
        if (address<=0) return NULL;
        while (bytes) {
            bytes-=size;
            Block *b=(Block*)(address+bytes);
            b->next=bins[k];
            bins[k]=b;
        }
    }
    Block *b=bins[k];
    bins[k]=b->next;
    b->bytes=size;
    return b+1;
}
void free(void *p) {
    if (!p) return;
    Block *b=(Block*)p-1;
    if (b->bytes>=65536) {
        call(10,49,b,0,0);
    } else {
        unsigned k=class_for(b->bytes);
        b->next=bins[k];
        bins[k]=b;
    }
}
void *realloc(void *old,size_t n) {
    if (!old) return malloc(n);
    if (!n) {free(old);return NULL;}
    size_t capacity=((Block*)old)[-1].bytes-sizeof(Block);
    if (n<=capacity) return old;
    void *p=malloc(n);
    if (p) { memcpy(p,old,capacity);free(old); }
    return p;
}
void *memmove(void *d,const void *s,size_t n) {
    unsigned char *a=d;
    const unsigned char *b=s;
    if ((uintptr_t)a <= (uintptr_t)b) return memcpy(d,s,n);
    while(n) {n--;a[n]=b[n];}
    return d;
}
int memcmp(const void *x,const void *y,size_t n) {
    const unsigned char *p=x,*q=y;
    for (size_t i=0;i<n;i++) if (p[i]!=q[i]) return p[i]-q[i];
    return 0;
}
size_t strlen(const char *p) { const char *q=p;while (*q) q++;return q-p; }
int strcmp(const char *a,const char *b) {
    while (*a && *a==*b) {a++;b++;}
    return (unsigned char)*a-(unsigned char)*b;
}
int strncmp(const char *a,const char *b,size_t n) {
    for(size_t i=0;i<n;i++) {
        int r=(unsigned char)a[i]-(unsigned char)b[i];
        if (r||!a[i]) return r;
    }
    return 0;
}
char *strcpy(char *d,const char *s) {return memcpy(d,s,strlen(s)+1);}
char *strcat(char *d,const char *s) {strcpy(d+strlen(d),s);return d;}
char *strchr(const char *s,int c) {
    do {if (*s==(char)c) return (char*)s;} while (*s++);
    return NULL;
}
char *strrchr(const char *s,int c) {
    char *last=NULL;
    do {if (*s==(char)c) last=(char*)s;} while (*s++);
    return last;
}

static void output(const char *s,size_t n) {
    while (n) {
        long len=call(14,1,s,n>512?512:n,0);
        if (len<=0) break;
        n-=len;s+=len;
    }
}
int fputs(const char *s,FILE *f) {output(s,strlen(s));return 0;}
int fputc(int c,FILE *f) {char ch=c;output(&ch,1);return c;}
int fflush(FILE *f) {return 0;}

int vsnprintf(char *buf,size_t cap,const char *fmt,va_list ap) {
    size_t pos=0;
#define PUT(c) do {if (pos+1<cap) buf[pos]=(c);pos++;} while (0)
    while (*fmt) {
        if (*fmt!='%') { PUT(*fmt);fmt++;continue; }
        fmt++;
        int pad=*fmt=='0'?'0':' ',width=0,wide=0,limit=-1;
        if (*fmt=='*') {fmt++;width=va_arg(ap,int);}
        else while (*fmt>='0'&&*fmt<='9') width=width*10+*fmt++-'0';
        if (*fmt=='.') {
            fmt++;limit=0;
            if (*fmt=='*') {fmt++;limit=va_arg(ap,int);}
            else while (*fmt>='0'&&*fmt<='9') limit=limit*10+*fmt++-'0';
        }
        while (*fmt=='l'||*fmt=='z') {wide=1;fmt++;}
        char spec=*fmt;
        if (!spec) break;
        fmt++;
        char tmp[48],*s=tmp+sizeof(tmp);
        int n=0;
        if (spec=='s') {
            s=va_arg(ap,char*);
            if (!s) s="(null)";
            while ((limit<0||n<limit)&&s[n]) n++;
        } else if (spec=='c'||spec=='%') {
            *--s=spec=='%'?'%':va_arg(ap,int);n=1;
        } else {
            unsigned base=spec=='o'?8:(spec=='x'||spec=='X'||spec=='p')?16:10;
            unsigned long v;int neg=0;
            if (spec=='d'||spec=='i') {
                long z=wide?va_arg(ap,long):va_arg(ap,int);
                neg=z<0;v=neg?0UL-(unsigned long)z:(unsigned long)z;
            } else v=(wide||spec=='p')?va_arg(ap,unsigned long):va_arg(ap,unsigned);
            do {
                *--s=(spec=='X'?"0123456789ABCDEF":"0123456789abcdef")[v%base];
                v/=base;
            } while(v);
            if (neg) *--s='-';
            n=tmp+sizeof(tmp)-s;
        }
        while (width-->n) PUT(pad);
        for (int i=0;i<n;i++) PUT(s[i]);
    }
    if (cap) buf[pos<cap?pos:cap-1]=0;
    return pos;
#undef PUT
}
#define FORMAT(dst,cap) va_list ap;va_start(ap,fmt);int n=vsnprintf(dst,cap,fmt,ap);va_end(ap)
int snprintf(char *buf,size_t cap,const char *fmt,...) { FORMAT(buf,cap); return n; }
int sprintf(char *buf,const char *fmt,...) { FORMAT(buf,SIZE_MAX); return n; }
int fprintf(FILE *f,const char *fmt,...) { char buf[2304];FORMAT(buf,sizeof(buf));fputs(buf,f);return n; }
int printf(const char *fmt,...) { char buf[2304];FORMAT(buf,sizeof(buf));fputs(buf,stdout);return n; }
#undef FORMAT

int open(const char *name,int flags,...) {
    long fd=call(4,name,0,0,0);
    return fd<0?-1:fd+1;
}
int close(int fd) {return call(6,fd-1,0,0,0);}
long read(int fd,void *data,size_t n) {
    long r=call(5,fd-1,data,n,0);
    if(r<0) {fprintf(stderr,"tcc: read failed\n");exit(1);}
    return r;
}
char *getcwd(char *p,size_t cap) {
    return call(10,75,p,cap,0)<0?NULL:p;
}
int stat(const char *name,struct stat *out) {
    unsigned long info[8];
    int r=call(11,38,name,info,0);
    if (r<0) return -1;
    out->st_size=info[0];
    out->st_mode=(info[1]&16)?0x4000:0;
    out->st_dev=0;
    unsigned long hash=5381;
    while (*name) hash=hash*33+(unsigned char)*name++;
    out->st_ino=hash;
    return 0;
}

unsigned long strtoul(const char *s,char **end,int base) {
    const char *start=s;
    while (*s==' '||*s=='\t') s++;
    int neg=*s=='-';
    if (*s=='+'||neg) s++;
    if ((!base||base==16)&&*s=='0'&&(s[1]=='x'||s[1]=='X')) {s+=2;base=16;}
    if(!base) base=*s=='0'?8:10;
    const char *digits=s;
    unsigned long value=0;
    for(;;s++) {
        unsigned x=(unsigned)(*s-'0')<10?*s-'0':(unsigned)((*s|32)-'a')<26?(*s|32)-'a'+10:36;
        if (x>=(unsigned)base) break;
        value=value*base+x;
    }
    if (end) *end=(char*)(digits==s?start:s);
    return neg?-value:value;
}
long long strtoll(const char *s,char **end,int base) {return strtoul(s,end,base);}
int atoi(const char *s) {return strtoll(s,NULL,10);}
static long double scaled(long double x,long double base,int exp) {
    if (!x) return x;
    if (exp<0) {base=1/base;exp=-exp;}
    while(exp>0) {if (exp&1) x*=base;exp>>=1;base*=base;}
    return x;
}
double ldexp(double x,int exp) {return scaled(x,2,exp);}
long double strtold(const char *s,char **end) {
    long double v=0;int neg=*s=='-',dec=0,exp=0;
    if (*s=='+'||neg) s++;
    while(*s) {
        if (*s=='.'&&!dec) {s++;dec=1;continue;}
        if ((unsigned)(*s-'0')>=10) break;
        v=10*v+(*s++-'0');exp-=dec;
    }
    if (*s=='e'||*s=='E') {
        char *tail; long e=strtoll(s+1,&tail,10);
        s=tail;exp+=e>65536?65536:e< -65536?-65536:(int)e;
    }
    if (end) *end=(char*)s;
    return scaled(neg?-v:v,10,exp);
}
double strtod(const char *s,char **end) {return strtold(s,end);}
float strtof(const char *s,char **end) {return strtold(s,end);}
time_t time(time_t *t) {return *t=call(13,3,0,0,0);}
struct tm *localtime(const time_t *t) {
    static struct tm tm;
    unsigned date=call(13,0,0,0,0);
    tm.tm_year=(date>>16)-1900;
    tm.tm_mon=((date>>8)&255)-1;
    if ((unsigned)tm.tm_mon>11) tm.tm_mon=0;
    tm.tm_mday=date&255;
    tm.tm_hour=(*t>>16)&255;
    tm.tm_min=(*t>>8)&255;
    tm.tm_sec=*t&255;
    return &tm;
}
