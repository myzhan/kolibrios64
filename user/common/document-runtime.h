// Freestanding SysV AMD64 support for document converters.
#include <stdarg.h>
#include <stddef.h>
extern long native_call(long,long,long,long,long);
extern _Noreturn void quit(int);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define EOF (-1)
static int isdigit(int c) {return c>='0' && c<='9';}
static int tolower(int c) {return c>='A' && c<='Z'?c+32:c;}
static int toupper(int c) {return c>='a' && c<='z'?c-32:c;}
static int atoi(const char *p) {
    int neg=*p=='-',v=0;
    if(neg || *p=='+') p++;
    while(isdigit(*p)) v=v*10+*p++-'0';
    return neg?-v:v;
}
static size_t strlen(const char *s) {size_t i=0;while(s[i]) i++;return i;}
static int strncmp(const char *s,const char *t,size_t n) {
    while(n && *s && *s==*t) {s++;t++;n--;}
    return n?*s-*t:0;
}
static int strcmp(const char *s,const char *t) {return strncmp(s,t,(size_t)-1);}
static char *strchr(const char *s,int c) {
    do {if(*s==c) return (char *)s;} while(*s++);
    return NULL;
}
static char *strcpy(char *dst,const char *s) {char *p=dst;while((*p++=*s++)) {}return dst;}
static char *strcat(char *dst,const char *s) {strcpy(dst+strlen(dst),s);return dst;}
void *memcpy(void *dst,const void *src,size_t n) {
    char *d=dst;const char *s=src;
    while(n--) *d++=*s++;
    return dst;
}
void *memset(void *dst,int ch,size_t n) {
    char *d=dst;while(n--) *d++=ch;
    return dst;
}
static void bzero(void *p,size_t n) {memset(p,0,n);}

// One document per process. Recycle the small token and attribute allocations.
typedef struct Block {struct Block *next;size_t size;} Block;
static Block *pool[10];
static size_t used,capacity;
static char *heap_base;
static void *malloc(size_t bytes) {
    size_t n=16,k=0;
    while(n<bytes && k<9) {n*=2;k++;}
    if(n<bytes) {if(bytes>64UL<<20) return NULL;n=(bytes+15)&~15UL;k=10;}
    Block *b;
    if(k<10 && pool[k]) {
        b=pool[k];pool[k]=b->next;
    } else {
        size_t end=used+sizeof(Block)+n;
        if(end>capacity) {
            size_t required=(end+65535)&~65535UL;
            long base=OS(13,57,required,0,0);
            if(base<0) return NULL;
            heap_base=(char *)base;capacity=required;
        }
        b=(Block *)(heap_base+used);used=end;b->size=k<10?k:n;
    }
    return b+1;
}
static void free(void *p) {
    if(!p) return;
    Block *b=(Block *)p-1;
    if(b->size<10) {b->next=pool[b->size];pool[b->size]=b;}
}

typedef struct Chunk {struct Chunk *next;int n;char data[8176];} Chunk;
typedef struct {int fd;const char *path;Chunk *first,*last;char *str;} FILE;
static FILE input_file,output_file,diagnostics;
#define stdout (&output_file)
#define stderr (&diagnostics)
static char console[512];
static int pending;
static void flush_console(void) {
    int pos=0;
    while(pos<pending) {
        long n=OS(14,1,console+pos,pending-pos,0);
        if(n<=0) quit(1);
        pos+=n;
    }
    pending=0;
}
static void write_char(FILE *f,char ch) {
    if(f->str) {*f->str++=ch;return;}
    if(!f->path) {
        console[pending++]=ch;
        if(pending==sizeof(console) || ch=='\n') flush_console();
        return;
    }
    if(!f->last || f->last->n==sizeof(f->last->data)) {
        Chunk *chunk=malloc(sizeof(Chunk));
        if(!chunk) quit(1);
        chunk->next=NULL;chunk->n=0;
        if(f->last) f->last->next=chunk;
        else f->first=chunk;
        f->last=chunk;
    }
    f->last->data[f->last->n++]=ch;
}
static void write_string(FILE *f,const char *s) {
    if(s) while(*s) write_char(f,*s++);
}
static _Noreturn void fail(const char *s) {write_string(stderr,s);flush_console();quit(1);}
static FILE *fopen(const char *path,const char *mode) {
    if(*mode=='r') {
        input_file.fd=OS(4,path,0,0,0);
        return input_file.fd<0?NULL:&input_file;
    }
    FILE *f=malloc(sizeof(FILE));
    if(!f) fail("Out of memory\n");
    *f=(FILE){.path=path};
    return f;
}
static size_t fread(void *buf,size_t size,size_t count,FILE *f) {
    long n=OS(5,f->fd,buf,size*count,0);
    if(n<0) fail("Read failed\n");
    return n/size;
}
static void fclose(FILE *f) {
    if(f==&input_file) {OS(6,f->fd,0,0,0);return;}
    if(OS(11,6,f->path,0,0)<0) fail("Cannot create output\n");
    for(Chunk *p=f->first;p;) {
        if(OS(11,7,p->data,p->n,0)<0) {OS(11,9,0,0,0);fail("Write failed\n");}
        Chunk *next=p->next;free(p);p=next;
    }
    if(OS(11,8,0,0,0)<0) {OS(11,9,0,0,0);fail("Cannot commit output\n");}
    if(f!=stdout) free(f);
}
static _Noreturn void exit(int code) {
    if(!code && stdout->path) fclose(stdout);
    flush_console();quit(code);
}
static void format_to(FILE *f,const char *fmt,va_list ap) {
    if(!fmt) return;
    while(*fmt) {
        if(*fmt!='%') {write_char(f,*fmt++);continue;}
        fmt++;
        int width=0,wide=0;
        while(isdigit(*fmt)) width=width*10+*fmt++-'0';
        if(*fmt=='l') {fmt++;wide=1;}
        if(*fmt=='s') write_string(f,va_arg(ap,const char *));
        else if(*fmt=='c') write_char(f,va_arg(ap,int));
        else if(*fmt=='d' || *fmt=='u' || *fmt=='x') {
            unsigned long n;
            if(*fmt=='d') {
                long v=wide?va_arg(ap,long):va_arg(ap,int);
                n=v;
                if(v<0) {write_char(f,'-');n=0-n;width--;}
            } else n=wide?va_arg(ap,unsigned long):va_arg(ap,unsigned);
            int radix=*fmt=='x'?16:10,i=0;
            char buf[24];
            do {buf[i++]="0123456789abcdef"[n%radix];n/=radix;} while(n);
            while(width-->i) write_char(f,'0');
            while(i) write_char(f,buf[--i]);
        } else {
            write_char(f,'%');
            if(*fmt!='%') continue;
        }
        fmt++;
    }
}
static void fprintf(FILE *f,const char *fmt,...) {
    va_list ap;va_start(ap,fmt);format_to(f,fmt,ap);va_end(ap);
}
static void sprintf(char *buf,const char *fmt,...) {
    FILE dst={.str=buf};
    va_list ap;va_start(ap,fmt);format_to(&dst,fmt,ap);va_end(ap);
    *dst.str=0;
}
#define printf(...) fprintf(stdout,__VA_ARGS__)
