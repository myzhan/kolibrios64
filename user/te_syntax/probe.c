#include <stdio.h>
#include <string.h>
#include "convert.c"
#include "strings.h"
#define MAPPING_PROBE
static const char *message;
#include "mapping.c"
static Byte data[SYN_MAX+1] __attribute__((aligned(4)));
static char source[SOURCE_MAX];
int main(int argc,char **argv) {
    if(argc==2) {
        if(length(argv[1])>EXT_MAX) return 1;
        copy(extension_text,argv[1]);copy(map_name,"CUSTOM.SYN");
        ini_size=fread(original,1,sizeof original,stdin);
        if(getchar()!=EOF || !prepare_change()) return 1;
        return fwrite(replacement,1,proposed,stdout)!=(unsigned)proposed;
    }
    int n=convert(data,fread(data,1,sizeof data,stdin),source);
    return !n || fwrite(source,1,n,stdout)!=(unsigned)n;
}
