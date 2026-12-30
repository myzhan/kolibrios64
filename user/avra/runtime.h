// SPDX-License-Identifier: GPL-3.0-or-later
// Single-process runtime for the original AVRA parser and output writers.
#include <stddef.h>
#include <stdarg.h>
#include "coff-tools.h"

typedef struct { long pointer; unsigned long bytes; } Loaded;
extern Loaded avra_load(const char *);
extern long avra_reserve(unsigned);
extern int avra_clock(unsigned);
extern _Noreturn void avra_abort(void);

static _Noreturn void fatal(const char *msg) {
    print("avra: ");
    print(msg);
    print("\n");
    avra_abort();
}

// Pass-one definitions stay alive through pass two. No per-object syscall
// or lifetime bookkeeping is needed. The kernel frees all pages on exit.
enum { ARENA = 64 << 20 };
static byte *pool;
static unsigned used;
static void *malloc(size_t n) {
    if (n > ARENA-used) fatal("out of memory");
    void *p = pool+used;
    used += (n+15) & ~(size_t)15;
    return p;
}
static void free(void *p) { (void)p; }
static void *calloc(size_t n, size_t size) {
    if (size && n > ARENA/size) fatal("allocation too large");
    return malloc(n*size); // fresh, demand-zero pages
}
void *memset(void *p, int c, size_t n) {
    for (size_t i=0; i<n; i++) ((byte *)p)[i]=c;
    return p;
}
void *memcpy(void *p, const void *s, size_t n) {
    for (size_t i=0; i<n; i++) ((byte *)p)[i]=((const byte *)s)[i];
    return p;
}
static int tolower(int c) { return c>='A' && c<='Z' ? c+32 : c; }
static int toupper(int c) { return c>='a' && c<='z' ? c-32 : c; }
static int isdigit(int c) { return c>='0' && c<='9'; }
static int isxdigit(int c) { return isdigit(c) || (tolower(c)>='a' && tolower(c)<='f'); }
static int isalnum(int c) { return isdigit(c) || (tolower(c)>='a' && tolower(c)<='z'); }
static int atoi(const char *p) {
    int value=0;
    while (isdigit(*p)) value=10*value+*p++-'0';
    return value;
}
static unsigned strlen(const char *s) { return length(s); }
static int strncmp(const char *a,const char *b,size_t n) {
    while (n && *a && *a==*b) { a++; b++; n--; }
    return n ? (byte)*a-(byte)*b : 0;
}
static int strcmp(const char *a,const char *b) { return strncmp(a,b,SIZE_MAX); }
static char *strchr(const char *s, int c) {
    do { if (*s==c) return (char *)s; } while (*s++);
    return NULL;
}
static char *strstr(const char *s,const char *t) {
    unsigned n=length(t);
    do { if (!strncmp(s,t,n)) return (char *)s; } while (*s++);
    return NULL;
}
// The parser removes prefixes by sliding a suffix left over the original.
static char *strcpy(char *p,const char *s) {
    char *start=p;
    while ((*p++=*s++)) {}
    return start;
}
static char *duplicate(const char *s) { return strcpy(malloc(length(s)+1),s); }
static char *strncpy(char *p,const char *s,size_t n) {
    for (size_t i=0; i<n; i++) p[i]=*s ? *s++ : 0;
    return p;
}
static char *strncat(char *p,const char *s,size_t n) {
    char *dest=p+length(p);
    while (n-- && *s) *dest++=*s++;
    *dest=0;
    return p;
}
static char *strcat(char *p,const char *s) { return strncat(p,s,SIZE_MAX); }

typedef struct File {
    const char *name;
    char *data;
    unsigned size, capacity, pos;
} FILE;
enum { EOF=-1 };
static FILE inputs[255], outputs[6], terminal_out;
static unsigned ninputs, noutputs, depth;
#define stderr (&terminal_out)
extern long avra_cwd(char *);
// Compare canonical paths before publishing any output. Keep the original
// spelling for listings and the object file's source table.
static const char *canonical(const char *name) {
    static char cwd[4096];
    char *path=malloc(4096);
    unsigned used=0;
    if (*name!='/' && *name!='\\') {
        if (!*cwd && avra_cwd(cwd)<0) fatal("cannot read working directory");
        strcpy(path,cwd);
        used=length(path);
        while (used && path[used-1]=='/') used--;
    }
    while (*name) {
        if (*name=='/' || *name=='\\') { name++; continue; }
        const char *start=name;
        while (*name && *name!='/' && *name!='\\') name++;
        unsigned len=name-start;
        if (len==1 && *start=='.') continue;
        if (len==2 && start[0]=='.' && start[1]=='.') {
            while (used && path[--used]!='/') {}
            continue;
        }
        if (used+1+len>=4096) fatal("path too long");
        path[used++]='/';
        memcpy(path+used,start,len);
        used+=len;
    }
    path[used]=0;
    return path;
}
static int same_path(const char *p, const char *q) {
    while (*p && tolower(*p)==tolower(*q)) { p++; q++; }
    return !*p && !*q;
}
static FILE *fopen(const char *name,const char *mode) {
    if (!name || !*name) return NULL;
    name=canonical(name);
    for (unsigned i=0;i<noutputs;i++)
        if (same_path(outputs[i].name,name)) fatal("duplicate output or input overwritten");
    if (*mode=='r') {
        if (++depth>32) fatal("include nesting limit exceeded");
        FILE *fp=malloc(sizeof(FILE));
        for (unsigned i=0;i<ninputs;i++)
            if (same_path(inputs[i].name,name)) { *fp=inputs[i]; return fp; }
        Loaded in=avra_load(name);
        if (in.pointer<=0) { depth--; return NULL; }
        if (in.bytes>ARENA || ninputs==255) fatal("too many or too large source files");
        *fp=(FILE){name,(char *)in.pointer,(unsigned)in.bytes,0,0};
        inputs[ninputs++]=*fp;
        return fp;
    }
    for (unsigned i=0;i<ninputs;i++)
        if (same_path(inputs[i].name,name)) fatal("output would overwrite an input");
    if (noutputs==sizeof outputs / sizeof outputs[0]) fatal("too many outputs");
    FILE *fp=outputs+noutputs++;
    fp->name=name;
    fp->capacity=4096;
    fp->data=malloc(fp->capacity);
    return fp;
}
static void fclose(FILE *fp) { if (!fp->capacity) depth--; }
static int feof(FILE *fp) { return fp->pos==fp->size; }
static int fgetc(FILE *fp) { return feof(fp) ? EOF : (byte)fp->data[fp->pos++]; }
static void ungetc(int c, FILE *fp) { if (c!=EOF && fp->pos) fp->pos--; }
static void perror(const char *name) { print("avra: cannot read "); print(name); print("\n"); }
static void fputc(int c, FILE *fp) {
    if (fp->size==fp->capacity) {
        if (!fp->name) fatal("formatter overflow");
        fp->capacity*=2;
        fp->data=memcpy(malloc(fp->capacity),fp->data,fp->size);
    }
    fp->data[fp->size++]=c;
}
static void vfprintf(FILE *fp,const char *fmt,va_list ap) {
    while (*fmt) {
        if (*fmt!='%') { fputc(*fmt++,fp); continue; }
        fmt++;
        int align_left=(*fmt=='-');
        fmt+=align_left;
        int pad=*fmt=='0' ? '0':' ',width=0;
        while (isdigit(*fmt)) width=width*10+*fmt++-'0';
        char buf[32], *p=buf+sizeof buf;
        const char *arg;
        char c=*fmt++;
        *--p=0;
        if (c=='s') {
            arg=va_arg(ap,const char *);
            if (!arg) arg="";
        } else if (c=='c') {
            fputc(va_arg(ap,int),fp);
            continue;
        } else {
            unsigned base=(c=='x'||c=='X')?16:10;
            unsigned v=va_arg(ap,unsigned);
            int negative=base==10 && (int)v<0;
            if (negative) v=0-v;
            do {
                *--p=(c=='X'?"0123456789ABCDEF":"0123456789abcdef")[v%base];
                v/=base;
            } while (v);
            if (negative) *--p='-';
            arg=p;
        }
        width-=(int)length(arg);
        if (!align_left) while (width-->0) fputc(pad,fp);
        while (*arg) fputc(*arg++,fp);
        if (align_left) while (width-->0) fputc(' ',fp);
    }
    if (fp==stderr) {
        fputc(0,fp);
        print(fp->data);
        fp->size=0;
    }
}
static void fprintf(FILE *fp,const char *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    vfprintf(fp,fmt,ap);
    va_end(ap);
}
#define printf(...) fprintf(stderr,__VA_ARGS__)
static void sprintf(char *out,const char *fmt,...) {
    FILE fp={NULL,out,0,2048,0};
    va_list ap;
    va_start(ap,fmt);
    vfprintf(&fp,fmt,ap);
    va_end(ap);
    fputc(0,&fp);
}

// Take a single timestamp for both passes and the listing.
typedef struct { unsigned year,month,day,hour,minute,second; } time_t;
static time_t time(void *unused) {
    int d=avra_clock(0), t=avra_clock(3);
    if (d<0 || t<0) fatal("clock unavailable");
    return (time_t){d>>16,(d>>8)&255,d&255,t>>16,(t>>8)&255,t&255};
}
#define localtime(p) (p)
static int strftime(char *p,int n,const char *format,time_t *t) {
    unsigned v=format[1]=='Y'?t->year:format[1]=='m'?t->month:format[1]=='d'?t->day:
               format[1]=='H'?t->hour:t->minute;
    p[n-1]=0;
    for (int i=n-2;i>=0;i--) { p[i]='0'+v%10; v/=10; }
    return n-1;
}
static char *ctime(time_t *t) {
    static char date[2048];
    sprintf(date,"%04d-%02d-%02d %02d:%02d:%02d\n",
            t->year,t->month,t->day,t->hour,t->minute,t->second);
    return date;
}
