#include <strings.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <assert.h>
#include <errno.h>
#include <sys/ksys.h>

typedef struct {
    char library[80];
    int count,ordinal;
    char last[80];
} TCCState;

static int add_dllref(TCCState *s,const char *name) {
    assert(strlen(name)<sizeof(s->library));
    strcpy(s->library,name);
    return 19;
}
static void pe_putimport(TCCState *s,int dll,const char *name,int ordinal) {
    assert(dll==19 && strlen(name)<sizeof(s->last));
    strcpy(s->last,name);
    s->count++;
    s->ordinal=ordinal;
}
#define ST_FUNC static
#define PUB_FUNC static
#include "parser.h"

static void definitions(void) {
    TCCState s={0};
    int fd=open("/libimg.def",O_RDONLY);
    assert(fd>=3 && pe_load_def(&s,fd)==0);
    assert(!strcmp(s.library,"LIBIMG.K64") && s.count==14 && !strcmp(s.last,"img_get_scaled_size"));
    long at=lseek(fd,0,SEEK_CUR);
    assert(at>50 && at==lseek(fd,0,SEEK_END) && !close(fd));
    fd=open("/other.def",O_RDONLY);
    assert(fd>=3 && lseek(fd,4,SEEK_SET)==4 && !pe_load_def(&s,fd));
    assert(!strcasecmp(s.library,"mixed.dll") && s.count==16);
    assert(!strcmp(s.last,"hello") && s.ordinal==21 && !close(fd));
    fd=open("/bad.def",O_RDONLY);
    assert(fd>=3 && pe_load_def(&s,fd)==-1 && !lseek(fd,0,SEEK_SET) && !close(fd));
    assert(!strncasecmp("ABc1","abc2",3) && !strncasecmp("x","Z",0));
    assert(strcasecmp("Abc","aBd")<0 && strcasecmp("\xff","\x80")>0);
    assert(strncasecmp("a","AB",2)<0 && !strncasecmp("A\0ignored","a",30));
}

static void shared(void) {
    FILE original;
    FILE *first=fopen_r("/shared","w+b",&original);
    assert(first && !setvbuf(first,NULL,_IOFBF,32));
    assert(fputs("old",first)==0);
    int a=fileno(first), b=dup(a), c=dup(b);
    assert(a>=3 && b>=3 && c>=3 && a!=b && b!=c && a!=c);
    assert(lseek(b,0,SEEK_CUR)==3);
    FILE *second=fdopen(b,"rb+");
    assert(second && !setvbuf(second,NULL,_IOFBF,16));
    assert(!fputs("-new",second) && ftell(first)==7);
    assert(write(c,"!",1)==1 && ftell(second)==8 && ftell(first)==8);
    char buf[16];
    assert(!fseek(first,0,SEEK_SET) && fgetc(first)=='o');
    assert(fgetc(second)=='l' && read(c,buf,2)==2 && !memcmp(buf,"d-",2));
    assert(fgetc(first)=='n' && fgetc(second)=='e');
    assert(!fclose_r(first) && !original.flags);
    assert(dup(a)==-1 && errno==EBADF);
    assert(read(c,buf,sizeof buf)==2 && !memcmp(buf,"w!",2));
    assert(lseek(b,0x100000000L,SEEK_SET)==0x100000000L);
    assert(!fclose(second) && lseek(c,1,SEEK_CUR)==0x100000001L);
    assert(!lseek(c,0,SEEK_SET));
    int d=dup(c);
    assert(d>=3 && fdopen(d,"a") && write(c,"+",1)==1 && lseek(d,0,SEEK_CUR)==9);
    assert(!close(c) && !close(d));

    /* Same name, distinct open descriptions. Reopen detaches the old
       description while preserving the other aliases and descriptor ID. */
    first=fopen("/shared","r");
    second=fopen("/shared","r");
    assert(first && second);
    a=fileno(first);
    b=dup(a);
    assert(b>=3 && read(b,buf,4)==4 && ftell(first)==4 && ftell(second)==0);
    assert(freopen("/other.def","r",first)==first && fileno(first)==a);
    assert(read(b,buf,1)==1 && *buf=='n' && ftell(second)==0 && ftell(first)==0);
    assert(!fclose(first) && !close(b) && !fclose(second));
}

static void temporary(void) {
    FILE *f=tmpfile();
    char name[L_tmpnam],buf[8];
    assert(f && !fputs("test",f));
    strcpy(name,f->path);
    int fd=dup(fileno(f));
    assert(fd>=3 && freopen(NULL,"rb",f)==f && fgetc(f)=='t');
    assert(!fclose(f) && read(fd,buf,3)==3 && !memcmp(buf,"est",3));
    assert(!close(fd) && !fopen(name,"rb") && errno==ENOENT);
    f=tmpfile();
    assert(f);
    strcpy(name,f->path);
    fd=dup(fileno(f));
    assert(fd>=3 && !freopen(NULL,"bad",f) && write(fd,"ok",2)==2);
    assert(!close(fd) && !fopen(name,"rb") && errno==ENOENT);
}
int main(void) {
    definitions();
    shared();
    temporary();
    int ends[2];
    assert(!_ksys_posix_pipe2(ends,0));
    assert(dup(ends[0])==-1 && errno==ENOTSUP);
    assert(!close(ends[0]) && !close(ends[1]));
    int copy=dup(STDOUT_FILENO);
    assert(copy>=3 && write(copy,"dup ",4)==4 && !close(copy));
    puts("OK");
    return 0;
}
