#include "document-runtime.h"

// Embedded pictures are named relative to the exported document. Keep the
// name in the RTF output relative, and leave unrelated existing files intact.
static char picture_target[4096];
static int picture_available(const char *name) {
    char info[128];
    size_t prefix=0;
    const char *path=stdout->path;
    if(path) for(size_t i=0;path[i];i++) if(path[i]=='/') prefix=i+1;
    if(prefix+strlen(name)>=sizeof picture_target) fail("Picture path too long\n");
    if(prefix) memcpy(picture_target,path,prefix);
    strcpy(picture_target+prefix,name);
    if(path) {
        size_t i=0;
        while(path[i] && tolower(path[i])==tolower(picture_target[i])) i++;
        if(!path[i] && !picture_target[i]) return 0;
    }
    long status=OS(8,picture_target,info,0,0);
    if(status<0 && status!=-3) fail("Cannot check picture path\n");
    return status==-3;
}
int main(int,char **);
static char arguments[4096];
_Noreturn void run_unrtf(const char *raw) {
    char *argv[16]={"unrtf"};
    int argc=1;
    char *dst=arguments;
    while(*raw) {
        while(*raw==' ' || *raw=='\t') raw++;
        if(!*raw) break;
        int quote=0;
        char *arg=dst;
        while(*raw && (quote || (*raw!=' ' && *raw!='\t'))) {
            if(*raw=='"') quote=!quote;
            else *dst++=*raw;
            raw++;
        }
        if(quote || argc>=15) fail("Invalid arguments\n");
        *dst++=0;
        argv[argc++]=arg;
    }
    for(int i=1;i<argc;i++) if(!strcmp(argv[i],"-o")) {
        if(i+1==argc || stdout->path) fail("Expected one output path\n");
        stdout->path=argv[i+1];
        argc-=2;
        for(int j=i;j<argc;j++) argv[j]=argv[j+2];
        i--;
    }
    argv[argc]=NULL;
    exit(main(argc,argv));
}
