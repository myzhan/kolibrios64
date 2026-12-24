// K64 adapters for the original Super Star Trek C modules, built as one unit.
#include <stdarg.h>
#define NULL ((void *)0)
#define RAND_MAX 32767
typedef unsigned long usize;
extern long console_out(const char *, usize);
extern long read_key(unsigned char *);
extern long load_bounded(const char *, void *, usize);
extern long save_output(const char *, const void *, usize);
extern unsigned system_seed(void), system_clock(int);
extern _Noreturn void game_exit(int);
#define exit game_exit
#ifdef SST_HOST
static const char game_doc[] = {
#include "manual.inc"
};
#define game_doc_end (game_doc + sizeof game_doc - 1)
#else
extern __attribute__((visibility("hidden"))) const char game_doc[], game_doc_end[];
#endif
extern double sqrt(double), sin(double), cos(double), log(double), floor(double);
extern double atan2(double,double), pow(double,double);
static double fabs(double x) { return __builtin_fabs(x); }
static int abs(int x) { return x<0 ? -x : x; }
int min(int x,int y) { return x<y ? x : y; }
int max(int x,int y) { return x>y ? x : y; }

static unsigned seed;
static void srand(unsigned value) { seed=value; }
void randomize(void) { srand(system_seed()); }
static int rand(void) {
    seed=seed*1103515245u+12345;
    return (seed>>16)&RAND_MAX;
}
static int strlen(const char *p) { int n=0; while(p[n]) n++; return n; }
static int strncmp(const char *s,const char *t,int n) {
    while (n && *s && *s==*t) { ++s; ++t; --n; }
    return n ? *s-*t : 0;
}
static int strcmp(const char *s,const char *t) { return strncmp(s,t,strlen(t)+1); }
static void strcpy(char *s,const char *t) { while ((*s++=*t++)) {} }
static void strcat(char *s,const char *t) { strcpy(s+strlen(s),t); }
static const char *strchr(const char *s,int ch) {
    while (*s && *s!=ch) s++;
    return *s==ch ? s : NULL;
}
static const char *strstr(const char *s,const char *sub) {
    int n=strlen(sub);
    while (*s && strncmp(s,sub,n)) ++s;
    return *s ? s : NULL;
}
static int isdigit(int c) { return c>='0' && c<='9'; }
static int toupper(int c) { return c>='a' && c<='z' ? c-32 : c; }
static int tolower(int c) { return c>='A' && c<='Z' ? c+32 : c; }
static int scan_number(const char *p,double *value,int *consumed) {
    int i=(*p=='+' || *p=='-'), start=i;
    double result=0, weight=0.1;
    while (isdigit(p[i])) {
        result=result*10+(p[i++]-'0');
        if (result>1000000) return 0;
    }
    if (p[i]=='.') {
        if (start==i && !isdigit(p[i+1])) return 0;
        ++i;
        while (isdigit(p[i])) { result+=(p[i++]-'0')*weight; weight*=0.1; }
    }
    if (start==i) return 0;
    *consumed=i;
    *value=*p=='-' ? -result : result;
    return 1;
}

static void output(const char *s,usize n) {
    while (n) {
        long written=console_out(s,n);
        if (written<=0) exit(1);
        s+=written;
        n-=written;
    }
}
static void putchar(char c) { output(&c,1); }
static int getchar(void) {
    unsigned char c;
    if (read_key(&c)!=1 || c==27) exit(0);
    return c==13 ? 10 : c;
}

// The game uses one stream at a time. Saves and victory plaques are buffered
// until close, while the manual is read directly from the executable.
typedef struct {
    const char *input;
    unsigned offset, size;
    char path[128], bytes[8192];
} FILE;
static FILE stream;
#define stdin NULL
#define stdout NULL
static FILE *fopen(const char *name,const char *mode) {
    FILE *f=&stream;
    f->offset=f->size=0;
    f->input=NULL;
    if (*mode=='r' && !mode[1]) {
        f->input=game_doc;
        f->size=(usize)game_doc_end-(usize)game_doc;
    } else {
        if (!*name || strlen(name)>=sizeof f->path || strchr(name,'/') || strchr(name,'\\')) return NULL;
        strcpy(f->path,name);
        if (*mode=='r') {
            long n=load_bounded(name,f->bytes,sizeof f->bytes);
            if (n<0) return NULL;
            f->input=f->bytes;
            f->size=n;
        }
    }
    return f;
}
static void fwrite(const void *data,usize n,int count,FILE *fp) {
    const char *p=data;
    if (count!=1 || n>sizeof fp->bytes-fp->size) exit(1);
    while (n--) fp->bytes[fp->size++]=*p++;
}
static void fread(void *data,usize n,int count,FILE *fp) {
    char *p=data;
    if (count!=1 || n>fp->size-fp->offset) exit(1);
    while (n--) *p++=fp->input[fp->offset++];
}
static void fputs(const char *s,FILE *fp) {
    if (fp) fwrite(s,strlen(s),1,fp);
    else output(s,strlen(s));
}
static void fclose(FILE *fp) {
    if (!fp->input && save_output(fp->path,fp->bytes,fp->size)<0)
        fputs("File write failed.\n",stdout);
}
static char *fgets(char *buf,int capacity,FILE *fp) {
    int n=0;
    if (fp) {
        while (n<capacity-1 && fp->offset<fp->size) {
            buf[n++]=fp->input[fp->offset++];
            if (buf[n-1]=='\n') break;
        }
    } else {
        for (;;) {
            int c=getchar();
            if (c=='\n') { putchar(buf[n++]='\n'); break; }
            if ((c==8 || c==127) && n) { --n; output("\b \b",3); }
            if (c>=32 && c<127 && n<capacity-2) putchar(buf[n++]=c);
        }
    }
    buf[n]=0;
    return n ? buf : NULL;
}

static void format(FILE *fp,char *dest,usize cap,const char *fmt,va_list args) {
    usize used=0;
    while (*fmt && used+1<cap) {
        if (*fmt!='%') { dest[used++]=*fmt++; continue; }
        ++fmt;
        int width=0, precision=0;
        if (*fmt=='*') { width=va_arg(args,int); ++fmt; }
        while (isdigit(*fmt)) width=width*10+(*fmt++-'0');
        if (*fmt=='.') {
            ++fmt;
            if (*fmt=='*') { precision=va_arg(args,int); ++fmt; }
            while (isdigit(*fmt)) precision=precision*10+(*fmt++-'0');
        }
        char tmp[40], *s=tmp+sizeof(tmp)-1;
        *s=0;
        int kind=*fmt++;
        if (kind=='s') s=va_arg(args,char *);
        else if (kind=='c') *--s=va_arg(args,int);
        else if (kind=='%') *--s='%';
        else {
            int real=kind=='f' || kind=='g';
            double v=real ? va_arg(args,double) : va_arg(args,int);
            if (kind=='g') precision=3;
            precision=min(precision,8);
            double scaled=fabs(v);
            for (int j=0;j<precision;j++) scaled*=10;
            unsigned long number=scaled<1e19 ? (unsigned long)(scaled+0.5) : 0;
            int digits=0;
            do {
                if (precision && digits==precision) *--s='.';
                *--s='0'+number%10;
                number/=10;
                ++digits;
            } while (number || digits<=precision);
            if (v<0) *--s='-';
        }
        for (int j=strlen(s);j<width && used+1<cap;j++) dest[used++]=' ';
        while (*s && used+1<cap) dest[used++]=*s++;
    }
    dest[used]=0;
    if (fp) fputs(dest,fp);
}
static void fprintf(FILE *fp,const char *fmt,...) {
    va_list args;
    char buf[512];
    va_start(args,fmt);
    format(fp,buf,sizeof buf,fmt,args);
    va_end(args);
    if (!fp) fputs(buf,stdout);
}
#define printf(...) fprintf(stdout,__VA_ARGS__)
static void bufprint(char *buf,usize cap,const char *fmt,...) {
    va_list args;
    va_start(args,fmt);
    format(NULL,buf,cap,fmt,args);
    va_end(args);
}
#define sprintf(buf,...) bufprint(buf,sizeof(buf),__VA_ARGS__)

#define INCLUDED
#include "game/sst.h"
#include "game/sst.c"
#include "game/setup.c"
#include "game/reports.c"
#include "game/battle.c"
#include "game/moving.c"
#include "game/events.c"
#include "game/ai.c"
#include "game/planets.c"
#include "game/finish.c"

int sst_run(const char *args) {
    char *argv[4]={"sst","-f",NULL,NULL};
    int argc=1;
    if (args && !strncmp(args,"-f",2) && (!args[2] || args[2]==' ')) {
        ++argc;
        args+=2;
    }
    if (args && *args && strlen(args)<sizeof line-1) argv[argc++]=(char *)args;
    return game_main(argc,argv);
}
