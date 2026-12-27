/* Exercise the KTCC convenience header with the archive and implicit CRT. */
#include <tcclib.h>
#include <errno.h>
#include <sys/ksys.h>
#include <assert.h>

static int allocated(char **text,const char *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int n=vasprintf(text,fmt,ap);
    va_end(ap);
    return n;
}
static int output(int fd,const char *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int n=vdprintf(fd,fmt,ap);
    va_end(ap);
    return n;
}

static void formatting(void) {
    char *text;
    assert(allocated(&text,"%d%d%d%d%d%d%d %.2f %s",1,2,3,4,5,6,7,3.25,"end")==16);
    assert(!strcmp(text,"1234567 3.25 end"));
    free(text);
    assert(asprintf(&text,"%c%0600d",0,45)==601);
    assert(!text[0] && text[1]=='0' && !strcmp(text+599,"45"));
    free(text);
    assert(!asprintf(&text,"%s","") && !*text);
    free(text);
    assert(asprintf(&text,"%5000d",1)==-1 && !text);
    assert(dprintf(0,"x")==-1 && errno==EBADF);
    assert(dprintf(2,"descriptor %d\n",2)==13);
    assert(fdopen(1,"w")==stdout && fdopen(0,"r")==stdin);
}

static void streams(void) {
    int fd[2];
    assert(!_ksys_posix_pipe2(fd,0));
    assert(fd[0]>2 && fd[1]>2);
    assert(!fdopen(fd[0],"w") && errno==EINVAL);
    assert(!fdopen(fd[1],"rb+") && errno==EINVAL);
    assert(dprintf(fd[0],"x")==-1 && errno==EBADF);
    assert(output(fd[1],"%s%c%x\n","abc",0,0xab)==7);
    FILE *out=fdopen(fd[1],"wb"), *in=fdopen(fd[0],"rb");
    assert(out && in && !fdopen(fd[0],"r") && errno==EBUSY);
    assert(!setvbuf(out,NULL,_IOFBF,16) && !setvbuf(in,NULL,_IOFBF,16));
    assert(fseek(in,0,SEEK_CUR)==-1 && errno==ESPIPE);
    assert(ftell(out)==-1 && errno==ESPIPE);
    assert(fprintf(out,"hello %d\n",42)==9);
    assert(!fclose(out) && _ksys_posix_close(fd[1])==-1);
    assert(dprintf(fd[1],"x")==-1 && errno==EBADF);
    char buf[24];
    assert(fread(buf,1,7,in)==7 && !memcmp(buf,"abc\0ab\n",7));
    assert(fgetc(in)=='h' && ungetc('H',in)=='H');
    assert(fgets(buf,sizeof(buf),in) && !strcmp(buf,"Hello 42\n"));
    assert(fgetc(in)==EOF && feof(in) && !ferror(in) && !fclose(in));
    assert(!fdopen(fd[0],"r") && errno==EBADF);
    assert(!_ksys_posix_pipe2(fd,0) && !_ksys_posix_close(fd[0]));
    assert(dprintf(fd[1],"broken")==-1 && errno==EPIPE);
    assert(!_ksys_posix_close(fd[1]));
}

typedef struct { long first,second; } Pair;
extern Pair pair_create(long,long,long,long,long,long,long) __asm__("k64_call6");
static void duplex(void) {
    Pair p=pair_create(10,83,0,0,0,0,0);
    assert(p.first>2 && p.second>2);
    FILE *a=fdopen(p.first,"r+"), *b=fdopen(p.second,"w+b");
    assert(a && b);
    assert(fputc('R',a)=='R' && fgetc(b)=='R');
    assert(fputc('W',b)=='W' && fgetc(a)=='W');
    assert(!fclose(a) && !fclose(b));
}

static volatile int worker_done;
static void error_worker(void) {
    if(dlerror() || dlopen("missing.k64",RTLD_NOW) || !dlerror() || dlerror()) exit(77);
    worker_done=1;
    _ksys_exit();
}

static void modules(void) {
    assert(!dlerror() && !dlopen("missing.k64",RTLD_NOW));
    assert(dlerror() && !dlerror());
    assert(!dlopen("unicode.k64",RTLD_NOW|RTLD_LAZY));
    assert(_ksys_create_thread(error_worker,NULL)>0);
    while(!worker_done) _ksys_thread_yield();
    assert(!strcmp(dlerror(),"Invalid loader flags") && !dlerror());
    const char *name="utf8.count_codepoints";
    void *first=dlopen("unicode.k64",RTLD_LAZY);
    assert(first && !dlerror());
    assert(!dlsym(RTLD_DEFAULT,name) && dlerror());
    void *second=dlopen("/lib/./UNICODE.K64",RTLD_NOW|RTLD_GLOBAL);
    assert(first==second && !dlclose(first));
    unsigned long (*count)(const char *)=dlsym(second,name);
    assert(count && count("K64\xe4\xb8\x96")==4);
    void *scope=dlopen(NULL,RTLD_NOW);
    assert(scope && dlsym(scope,name)==count && dlsym(RTLD_DEFAULT,name)==count);
    assert(!dlclose(scope));
    assert(!dlsym(second,"Unknown") && dlerror() && !dlerror());
    assert(!dlclose(second) && !dlsym(second,name) && dlerror());
    assert(dlclose(second)<0 && dlerror());
    assert(!dlsym(RTLD_DEFAULT,name) && dlerror());
    for(int i=0;i<12;++i) {
        first=dlopen("unicode.k64",RTLD_NOW);
        assert(first && dlsym(first,name) && !dlclose(first));
    }
}

int main(void) {
    formatting();
    streams();
    duplex();
    puts("tcclib streams OK");
    modules();
    puts("tcclib modules OK");
    return 0;
}
