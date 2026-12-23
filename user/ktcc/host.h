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

const unsigned char *startup_template(void) {
    static const unsigned char image[208]="K64APP01\030\0\0\0\050\0\0\0\001";
    return image;
}
static long host_call(long n,long op,long ptr,long len,long unused) {
    static FILE *stream;
    if(n!=11) abort();
    if(op==6) {stream=fopen((const char*)ptr,"wb");return !stream;}
    if(op==7) return fwrite((const char*)ptr,1,len,stream)!=len;
    return fclose(stream);
}
#define call(n,a,b,c,d) host_call(n,a,(long)(b),c,d)
int compiler_main(const char *cmd,int cmm);
int main(int argc,char **argv) {
    if (argc==3 && !strcmp(argv[1],"--cmm")) return compiler_main(argv[2],1);
    return argc==2?compiler_main(argv[1],0):1;
}
