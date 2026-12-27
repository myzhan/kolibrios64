/* Native port of programs/other/kpack/kpackl.asm. The original utility
 * quietly replaces one file in place. Do not open a desktop window or
 * send progress messages to the invoking build script. */
#include "../kpack/pack.h"

static int kernel_name(const char *file) {
    const char *base=file;
    for(;*file;file++) if(*file=='/') base=file+1;
    for(const char *p="kernel.mnt";*p;p++,base++) {
        unsigned ch=(Byte)*base;
        if(ch>='A' && ch<='Z') ch+='a'-'A';
        if(ch!=(unsigned)*p) return 0;
    }
    return !*base;
}

static char path[4096];
void kpackl_main(const char *arg) {
    if(!arg) return;
    while(*arg==' ' || *arg=='\t') ++arg;
    int quoted=*arg=='"';
    if(quoted) ++arg;
    unsigned n=0;
    while(*arg && (quoted?*arg!='"':*arg!=' ' && *arg!='\t')) {
        if(n==sizeof path-1) return;
        path[n++]=*arg++;
    }
    if(!n || (quoted && *arg!='"')) return;
    if(quoted) ++arg;
    while(*arg==' ' || *arg=='\t') ++arg;
    if(*arg) return;
    path[n]=0;
    if(!kernel_name(path)) process_file(path,path,pack_file);
}
