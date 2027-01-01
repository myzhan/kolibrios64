/* Standalone LP64 support from user/ktcc/{runtime,platform,libc}.c at 696ad84f.
   The Lua console and TinyPy block layout are independent of the SDK CRT. */

void *memset(void *dst,int c,size_t n) {
    char *d=dst;
    while(n--) *d++=c;
    return dst;
}
void *memcpy(void *dst,const void *src,size_t n) {
    char *d=dst;
    const char *s=src;
    while(n--) *d++=*s++;
    return dst;
}
void *memmove(void *dst,const void *src,size_t n) {
    char *d=dst;
    const char *s=src;
    if (d<s) return memcpy(d,s,n);
    while(n) {n--;d[n]=s[n];}
    return dst;
}
size_t strlen(const char *s) {size_t n=0;while(s[n]) n++;return n;}
int strcmp(const char *a,const char *b) {
    while(*a&&*a==*b) {a++;b++;}
    return (unsigned char)*a-(unsigned char)*b;
}
char *strcpy(char *d,const char *s) {return memcpy(d,s,strlen(s)+1);}
int k64_write(const char *p,size_t n) {
    while(n) {
        long r=console_io(1,(char *)p,n);
        if(r<=0) return -1;
        p+=r;n-=r;
    }
    return 0;
}

#include "../tinypy/heap.c"

void *realloc(void *old,size_t n) {
    if (!old) return malloc(n);
    if (!n) {free(old);return NULL;}
    size_t capacity=((Block*)old)[-1].bytes-sizeof(Block);
    if (n<=capacity) return old;
    void *p=malloc(n);
    if (p) { memcpy(p,old,capacity);free(old); }
    return p;
}

#include "ctype-table.inc"

/* Guest libc for LP64. The generator prepends the original ctype table. */
static unsigned class_of(int c) {
    return (unsigned)c<256 ? __is[c+1] : 0;
}
int isalnum(int c) {return class_of(c)&1;}
int isalpha(int c) {return class_of(c)&2;}
int iscntrl(int c) {return class_of(c)&4;}
int isdigit(int c) {return class_of(c)&8;}
int isgraph(int c) {return class_of(c)&16;}
int islower(int c) {return class_of(c)&32;}
int isprint(int c) {return class_of(c)&64;}
int ispunct(int c) {return class_of(c)&128;}
int isspace(int c) {return class_of(c)&256;}
int isupper(int c) {return class_of(c)&512;}
int isxdigit(int c) {return class_of(c)&1024;}
int isblank(int c) {return c==' ' || c=='\t';}
int isascii(int c) {return (unsigned)c<128;}
int toascii(int c) {return c&127;}

void *calloc(size_t count,size_t size) {
    if(size && count>(size_t)-1/size) return 0;
    void *p=malloc(count*size);
    return p?memset(p,0,count*size):0;
}
int memcmp(const void *a,const void *b,size_t n) {
    const unsigned char *x=a,*y=b;
    while(n--) {
        if(*x!=*y) return *x-*y;
        ++x; ++y;
    }
    return 0;
}
void *memchr(const void *a,int c,size_t n) {
    const unsigned char *p=a;
    while(n--) {
        if(*p==(unsigned char)c) return (void *)p;
        ++p;
    }
    return 0;
}
size_t strnlen(const char *s,size_t n) {
    size_t i=0;
    while(i<n && s[i]) ++i;
    return i;
}
int strncmp(const char *a,const char *b,size_t n) {
    while(n--) {
        if(*a!=*b || !*a) return (unsigned char)*a-(unsigned char)*b;
        ++a; ++b;
    }
    return 0;
}
char *strncpy(char *dst,const char *src,size_t n) {
    size_t len=strnlen(src,n);
    memcpy(dst,src,len);
    if(len<n) memset(dst+len,0,n-len);
    return dst;
}
char *strncat(char *dst,const char *src,size_t n) {
    size_t offset=strlen(dst),len=strnlen(src,n);
    memcpy(dst+offset,src,len);
    dst[offset+len]=0;
    return dst;
}
char *strcat(char *dst,const char *src) {
    strcpy(dst+strlen(dst),src);
    return dst;
}
char *strdup(const char *s) {
    size_t n=strlen(s)+1;
    char *d=malloc(n);
    return d?memcpy(d,s,n):0;
}
char *strchr(const char *s,int c) {
    do {
        if((unsigned char)*s==(unsigned char)c) return (char *)s;
    } while(*s++);
    return 0;
}
char *strrchr(const char *s,int c) {
    char *last=0;
    do {
        if((unsigned char)*s==(unsigned char)c) last=(char *)s;
    } while(*s++);
    return last;
}
char *strstr(const char *s,const char *sub) {
    size_t n=strlen(sub);
    if(!n) return (char *)s;
    while(*s) {
        if(*s==*sub && !strncmp(s,sub,n)) return (char *)s;
        ++s;
    }
    return 0;
}
size_t strspn(const char *s,const char *set) {
    size_t n=0;
    while(s[n] && strchr(set,s[n])) ++n;
    return n;
}
size_t strcspn(const char *s,const char *set) {
    size_t n=0;
    while(s[n] && !strchr(set,s[n])) ++n;
    return n;
}
char *strpbrk(const char *s,const char *set) {
    s+=strcspn(s,set);
    return *s?(char *)s:0;
}
char *strtok_r(char *s,const char *delim,char **next) {
    if(!s) s=*next;
    if(!s) return 0;
    s+=strspn(s,delim);
    char *end=s+strcspn(s,delim);
    if(*end) *end++=0;
    *next=end;
    return *s?s:0;
}
char *strtok(char *s,const char *delim) {
    static char *next;
    return strtok_r(s,delim,&next);
}

int errno;
static int digit_value(unsigned char c) {
    if(isdigit(c)) return c-'0';
    if(isalpha(c)) return (c|32)-'a'+10;
    return 36;
}
static unsigned long parse_integer(const char *s,char **end,int base,int uns) {
    if(end) *end=(char *)s;
    if(base && (base<2 || base>36)) {errno=22; return 0;}
    while(isspace(*s)) ++s;
    int negative=*s=='-';
    if(negative || *s=='+') ++s;
    if((base==0 || base==16) && s[0]=='0' && (s[1]=='x' || s[1]=='X') && isxdigit(s[2])) {
        s+=2;
        base=16;
    }
    if(!base) base=*s=='0'?8:10;
    unsigned long limit=uns?~0UL:(~0UL>>1)+negative;
    unsigned long value=0,cutoff=limit/base;
    int overflow=0,digit;
    const char *first=s;
    while((digit=digit_value(*s))<base) {
        if(value>cutoff || (value==cutoff && (unsigned)digit>limit%base)) overflow=1;
        else value=value*base+digit;
        ++s;
    }
    if(end && s!=first) *end=(char *)s;
    if(overflow) {errno=34; return uns?limit:negative?-limit:limit;}
    return negative?-value:value;
}
long strtol(const char *s,char **end,int base) {return parse_integer(s,end,base,0);}
unsigned long strtoul(const char *s,char **end,int base) {return parse_integer(s,end,base,1);}
long long strtoll(const char *s,char **end,int base) {return strtol(s,end,base);}
unsigned long long strtoull(const char *s,char **end,int base) {return strtoul(s,end,base);}
int atoi(const char *s) {return strtol(s,0,10);}
long atol(const char *s) {return strtol(s,0,10);}
long long atoll(const char *s) {return strtol(s,0,10);}

#include "stdlib.inc"

#include "streams.c"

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

#include "../tinypy/math.c"
