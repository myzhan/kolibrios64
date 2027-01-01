/* Developer probe. Exercise the same K64 linker on the build host. */
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <math.h>
#include <signal.h>
#include <fcntl.h>
#include <setjmp.h>
#include <time.h>
#include <assert.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/time.h>

static unsigned long bench_ms(void) {
    struct timeval tv;
    gettimeofday(&tv,NULL);
    return tv.tv_sec*1000UL+tv.tv_usec/1000;
}

const unsigned char *startup_template(void) {
    static const unsigned char image[224]={
#include "host-startup.inc"
    };
    return image;
}
static long host_call(long n,long op,long ptr,long len,long unused) {
    static FILE *stream;
    static char temporary[4120];
    static const char *dest;
    if(n!=11) abort();
    /* Match the guest stream commit semantics for failed multi-file links. */
    if(op==6) {
        dest=(const char *)ptr;
        if(snprintf(temporary,sizeof temporary,"%s.XXXXXX",dest)>=sizeof temporary) return -1;
        int fd=mkstemp(temporary);
        if(fd<0) return -1;
        stream=fdopen(fd,"wb");
        if(!stream) { close(fd); unlink(temporary); return -1; }
        return 0;
    }
    if(op==2) return unlink((const char *)ptr);
    if(op==7) return fwrite((const char*)ptr,1,len,stream)!=len;
    if(!stream) return -1;
    int status=fclose(stream);
    stream=NULL;
    if(!status && op==8 && !rename(temporary,dest)) return 0;
    unlink(temporary);
    return -1;
}
#define call(n,a,b,c,d) host_call(n,a,(long)(b),c,d)
int compiler_main(const char *cmd,int mode);
static int emit_xdpk_c;
int main(int argc,char **argv) {
    if(argc==3 && !strcmp(argv[1],"--emit-xdpk-c")) {
        emit_xdpk_c=1;
        return compiler_main(argv[2],2);
    }
    if (argc==3 && !strcmp(argv[1],"--as")) return compiler_main(argv[2],3);
    if (argc==3 && !strcmp(argv[1],"--ld")) return compiler_main(argv[2],4);
    if (argc==3 && !strcmp(argv[1],"--cmm")) return compiler_main(argv[2],1);
    if (argc>=2 && !strcmp(argv[1],"--xdpk")) {
        if(argc==2) return compiler_main("",2);
        /* A single command string follows the guest/--cmm convention.
         * Also accept shell-separated operands and preserve quoted paths. */
        if(argc==3 && access(argv[2],F_OK)) return compiler_main(argv[2],2);
        size_t size=1;
        for(int i=2;i<argc;i++) {
            if(strchr(argv[i],'"')) return 1;
            size+=strlen(argv[i])+3;
        }
        char *cmd=malloc(size),*p=cmd;
        if(!cmd) return 1;
        for(int i=2;i<argc;i++) p+=sprintf(p,"\"%s\" ",argv[i]);
        int status=compiler_main(cmd,2);
        free(cmd);
        return status;
    }
    return argc==2?compiler_main(argv[1],0):1;
}
