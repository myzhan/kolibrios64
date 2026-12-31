/* Freestanding host services used by the TinyCC single translation unit. */
#ifdef K64_EMBEDDED
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <setjmp.h>
#undef min
#undef max
#define assert(x) ((x)?(void)0:abort())
#define O_RDONLY 0
#define ENOENT 3
#define S_ISDIR(m) ((m)&0x4000)
#define KT_PRIVATE static
#define stat kt_stat
#define open kt_open
#define close kt_close
#define read kt_read
#define getcwd kt_getcwd
#define ldexp kt_ldexp
#define ldexpl kt_ldexpl
struct stat { long st_size, st_mode, st_dev, st_ino; };
static int errno;
extern long k64_call(long,long,long,long,long);
#define call(n,a,b,c,d) k64_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#else
#include "platform.h"
#define KT_PRIVATE

/* The SysV register pair RAX:RDX also conveys a waited child's status. */
typedef struct { long status, value; } NativeResult;
#ifdef K64_BOOTSTRAP
/* Same trampoline used by every image emitted by the linker. */
#define native_call k64_call
extern NativeResult k64_call(long,long,long,long,long);
#include "support.inc"
#else
extern NativeResult native_call(long,long,long,long,long);
#endif
#define call(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d)).status

static unsigned long bench_ms(void) {
    return (unsigned long)call(13,164,0,0,0)/1000000;
}

void exit(int status) {
    call(0,status,0,0,0);
    for (;;) {}
}
void abort(void) {
    fprintf(stderr,"tcc: internal compiler error\n");
    exit(1);
}

#endif

/* Bucket small allocations so tokens do not cost a complete page each.
 * Process teardown returns any remaining pages, including fatal error paths. */
typedef struct block {
    struct block *next;
    size_t bytes;
} Block;
static Block *bins[16];
static unsigned class_for(size_t total) {
    unsigned k=5;
    while ((1UL<<k)<total) k++;
    return k;
}
#ifdef K64_EMBEDDED
/* Also reclaim blocks left by a failed compiler pass or link. */
static void **compiler_pages;
static unsigned compiler_count,compiler_capacity;
static size_t next_slab[16];
/* A single section table can require thousands of source pages. Track
 * the live blocks with native allocations outside the compiler pool so
 * growing the registry never calls back into the allocator. */
static int reserve_compiler_page(void) {
    if(compiler_count<compiler_capacity) return 1;
    unsigned capacity=compiler_capacity?2*compiler_capacity:512;
    size_t bytes=capacity*sizeof(*compiler_pages);
    long addr=compiler_pages?call(10,50,compiler_pages,bytes,0):call(10,48,bytes,0,0);
    if(addr<=0) return 0;
    compiler_pages=(void **)addr;
    compiler_capacity=capacity;
    return 1;
}
static void release_compiler_pages(void) {
    while(compiler_count) call(10,49,compiler_pages[--compiler_count],0,0);
    if(compiler_pages) call(10,49,compiler_pages,0,0);
    compiler_pages=NULL;
    compiler_capacity=0;
    memset(next_slab,0,sizeof(next_slab));
    memset(bins,0,sizeof(bins));
}
#define malloc kt_alloc
#define realloc kt_resize
#define free kt_free
#endif
KT_PRIVATE void *malloc(size_t n) {
    /* Tiny allocations share pages. Large ones are independent native
     * blocks, rounded to pages so a 16 MiB section needs no 32 MiB bin. */
    if (n>0x7fffffffffffffffUL-sizeof(Block)-4095) return NULL;
    size_t total=n+sizeof(Block);
    unsigned k=total>32768 ? 0 : class_for(total);
    size_t size=k ? 1UL<<k : (total+4095)&~4095UL;
    if (!k || !bins[k]) {
        size_t bytes=size<4096?4096:size;
#ifdef K64_EMBEDDED
        if(!reserve_compiler_page()) return NULL;
        if(k && next_slab[k]>bytes) bytes=next_slab[k];
#endif
        long address=call(10,48,bytes,0,0);
        if (address<=0) return NULL;
#ifdef K64_EMBEDDED
        compiler_pages[compiler_count++]=(void *)address;
        if(k && bytes<65536) next_slab[k]=2*bytes;
#endif
        if (!k) {
            Block *b=(Block *)address;
            b->bytes=size;
            return b+1;
        }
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
KT_PRIVATE void free(void *p) {
    if (!p) return;
    Block *b=(Block*)p-1;
    if (b->bytes>32768) {
#ifdef K64_EMBEDDED
        for(unsigned i=0;i<compiler_count;i++) if(compiler_pages[i]==b) {
            compiler_pages[i]=compiler_pages[--compiler_count];
            break;
        }
#endif
        call(10,49,b,0,0);
    } else {
        unsigned k=class_for(b->bytes);
        b->next=bins[k];
        bins[k]=b;
    }
}
KT_PRIVATE void *realloc(void *old,size_t n) {
    if (!old) return malloc(n);
    if (!n) {free(old);return NULL;}
    Block *b=(Block*)old-1;
    size_t capacity=b->bytes-sizeof(Block);
    if (n<=capacity) return old;
    if (b->bytes>32768) {
        if (n>0x7fffffffffffffffUL-sizeof(Block)-4095) return NULL;
        size_t bytes=(n+sizeof(Block)+4095)&~4095UL;
#ifdef K64_EMBEDDED
        unsigned i=0;
        while (i<compiler_count && compiler_pages[i]!=b) i++;
        if (i==compiler_count) return NULL;
#endif
        long address=call(10,50,b,bytes,0);
        if (address<=0) return NULL;
        b=(Block *)address;
#ifdef K64_EMBEDDED
        compiler_pages[i]=b;
#endif
        b->bytes=bytes;
        return b+1;
    }
    void *p=malloc(n);
    if (p) { memcpy(p,old,capacity);free(old); }
    return p;
}
#ifdef K64_EMBEDDED
#undef malloc
#undef realloc
#undef free
#else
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
/* The compiler has one preprocessor output at a time. Keep it private
 * until all includes have been read and the compilation has succeeded. */
static FILE pp_file;
static char **pp_buffer;
static size_t *pp_length,pp_capacity;
static FILE *open_memstream(char **buf,size_t *length) {
    pp_buffer=buf;
    pp_length=length;
    *buf=NULL;
    *length=pp_capacity=0;
    return &pp_file;
}
static void stream_output(FILE *f,const char *data,size_t n) {
    if(f!=&pp_file) {output(data,n);return;}
    if(n>KT_OBJECT_LIMIT-*pp_length) goto full;
    size_t end=*pp_length+n;
    if(end>=pp_capacity) {
        pp_capacity=pp_capacity ? pp_capacity*2 : 4096;
        if(pp_capacity<=end) pp_capacity=end+1;
        if(pp_capacity>KT_OBJECT_LIMIT+1) pp_capacity=KT_OBJECT_LIMIT+1;
        char *buf=realloc(*pp_buffer,pp_capacity);
        if(!buf) goto full;
        *pp_buffer=buf;
    }
    memcpy(*pp_buffer+*pp_length,data,n);
    (*pp_buffer)[end]=0;
    *pp_length=end;
    return;
full:
    fputs("tcc: error: preprocessor output too large\n",stderr);
    exit(1);
}
int fclose(FILE *f) {return f==&pp_file?0:EOF;}
int fputs(const char *s,FILE *f) {stream_output(f,s,strlen(s));return 0;}
int fputc(int c,FILE *f) {char ch=c;stream_output(f,&ch,1);return c;}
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

#endif

/* The kernel provides eight simultaneous file handles, while TinyCC
 * allows 32 nested includes. Keep the first four handles streaming.
 * For deeper inputs copy the file into compiler-owned storage and
 * release its kernel handle before entering the next header. Positive
 * logical handles preserve #line accounting and stdin stays at zero. */
enum { KT_INPUT_BASE=0x10000 };
static struct KTInput {
    unsigned char *data;
    size_t size, pos;
} kt_inputs[40];

KT_PRIVATE int open(const char *name,int flags,...) {
    long fd=call(4,name,0,0,0);
    if(fd<0) return -1;
    if(fd<4) return fd+1;
    unsigned slot=0;
    while(slot<sizeof(kt_inputs)/sizeof(kt_inputs[0]) && kt_inputs[slot].data) slot++;
    unsigned long info[8];
    if(slot==sizeof(kt_inputs)/sizeof(kt_inputs[0]) ||
       call(11,38,name,info,0)<0 || info[0]>KT_OBJECT_LIMIT) goto fail;
    size_t size=info[0], pos=0;
    unsigned char *data=malloc(size?size:1);
    if(!data) goto fail;
    while(pos<size) {
        size_t n=size-pos;
        long got=call(5,fd,data+pos,n>8192?8192:n,0);
        if(got<=0) { free(data); goto fail; }
        pos+=got;
    }
    call(6,fd,0,0,0);
    kt_inputs[slot].data=data;
    kt_inputs[slot].size=size;
    kt_inputs[slot].pos=0;
    return KT_INPUT_BASE+slot;
fail:
    call(6,fd,0,0,0);
    return -1;
}
static struct KTInput *kt_input(int fd) {
    unsigned slot=(unsigned)fd-KT_INPUT_BASE;
    if(slot>=sizeof(kt_inputs)/sizeof(kt_inputs[0]) || !kt_inputs[slot].data) return NULL;
    return &kt_inputs[slot];
}
KT_PRIVATE int close(int fd) {
    if(fd<KT_INPUT_BASE) return call(6,fd-1,0,0,0);
    struct KTInput *input=kt_input(fd);
    if(!input) return -1;
    free(input->data);
    input->data=NULL;
    return 0;
}
/* tcc_open("-", ...) maps to descriptor zero. TinyCC may check the
 * end of a buffer more than once, even after Ctrl+D has been consumed.
 * Do not let another refill steal the next foreground program's input. */
static int kt_stdin_eof;
KT_PRIVATE long read(int fd,void *data,size_t n) {
    long r;
    if(fd>=KT_INPUT_BASE) {
        struct KTInput *input=kt_input(fd);
        if(!input) return -1;
        if(n>input->size-input->pos) n=input->size-input->pos;
        if(n) memcpy(data,input->data+input->pos,n);
        input->pos+=n;
        return n;
    }
    if(fd) r=call(5,fd-1,data,n,0);
    else {
        if(!n || kt_stdin_eof) return 0;
#ifdef K64_EMBEDDED
        // Honor a client's freopen and ungetc. Limit lookahead on a
        // console so a source delimiter cannot swallow the next line.
        size_t used=0;
        while(used<n) {
            int ch=fgetc(stdin);
            if(ch<0 || ch==4) { kt_stdin_eof=1; break; }
            ((unsigned char *)data)[used++]=ch;
            if(ch=='\n') break;
        }
        r=used;
#else
        r=call(14,9,data,n,0);
        if(!r) kt_stdin_eof=1;
#endif
    }
#ifndef K64_EMBEDDED
    if(r<0) {fprintf(stderr,"tcc: read failed\n");exit(1);}
#endif
    return r;
}
KT_PRIVATE char *getcwd(char *p,size_t cap) {
    return call(10,75,p,cap,0)<0?NULL:p;
}
static const char *canonical(const char *src,char *dst);
KT_PRIVATE int stat(const char *name,struct stat *out) {
    unsigned long info[8];
    int r=call(11,38,name,info,0);
    if (r<0) { errno=-r; return -1; }
    out->st_size=info[0];
    out->st_mode=(info[1]&16)?0x4000:0;
    out->st_dev=0;
    /* The guest has no POSIX inode numbers. For -fnormalize-inc-dirs use
     * the same case-folded absolute directory spelling as output checks. */
    static char directory[4100];
    if(S_ISDIR(out->st_mode)) name=canonical(name,directory);
    unsigned long hash=5381;
    while (*name) hash=hash*33+(unsigned char)*name++;
    out->st_ino=hash;
    return 0;
}

#ifndef K64_EMBEDDED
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
#endif
static long double scaled(long double x,long double base,int exp) {
    if (!x) return x;
    if (exp<0) {base=1/base;exp=-exp;}
    while(exp>0) {if (exp&1) x*=base;exp>>=1;base*=base;}
    return x;
}
KT_PRIVATE double ldexp(double x,int exp) {return scaled(x,2,exp);}
KT_PRIVATE long double ldexpl(long double x,int exp) {return scaled(x,2,exp);}
#ifndef K64_EMBEDDED
#include "strntold.c"
long double strtold(const char *s,char **end) {return strntold(s,end,(size_t)-1);}
double strtod(const char *s,char **end) {return fp_string(s,end,(size_t)-1,53);}
float strtof(const char *s,char **end) {return fp_string(s,end,(size_t)-1,24);}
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
#endif
#undef KT_PRIVATE
