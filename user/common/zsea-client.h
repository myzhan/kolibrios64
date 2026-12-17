// Native zSea plugin client. Retain both the plugin header check and conversion.
#include "coff-tools.h"
#include "zsea-raw.h"
typedef int (*Convert)(Request *);
typedef struct { long value; unsigned long size; } Result;
extern Result process_call(long,long,long);
static int convert(Convert check,Convert start,const char *input,const char *output) {
    Result file=process_call(51,(long)input,0);
    if(file.value<=0) { print("Cannot read " RAW_FORMAT "\n"); return 1; }
    Request request={.input=(byte*)file.value,.length=file.size};
    int failed=check(&request) || start(&request) || request.status || !request.raw;
    process_call(49,file.value,0);
    if(failed) { print("Invalid " RAW_FORMAT " or insufficient memory\n"); return 1; }
    byte *raw=request.raw;
#ifdef ZSEA_RAW1
    // The final relative frame offset plus its unpadded RAW record.
    long offset=u32(raw+16ul*u32(raw+4));
    long length=offset+u32(raw+offset+28)+u32(raw+offset+32);
#else
    long length=(long)u32(raw+28)+u32(raw+32);
#endif
    failed=save_output(output,(const char*)raw,length)<0;
    process_call(49,(long)raw,0);
    print(failed?"Cannot write RAW\n":"Converted " RAW_FORMAT " to RAW\n");
    return failed;
}
int tool_main(const char *args) {
    int count=split_args(args);
    if(count<=0 || count%2) {
        print(RAW_COMMAND " INPUT." RAW_FORMAT " OUTPUT.RAW [INPUT." RAW_FORMAT " OUTPUT.RAW ...]\n");
        return 1;
    }
    long lib=process_call(23,(long)"/LIB/CNV_" RAW_FORMAT ".K64",0).value;
    if(lib<=0) { print("Cannot load CNV_" RAW_FORMAT ".K64\n"); return 1; }
#define SYMBOL(name) process_call(29,lib,(long)name).value
    long check=SYMBOL("Check_Header"),start=SYMBOL("START");
    long version=SYMBOL("version"),ext=SYMBOL("Associations");
    int failed=0;
    if(check<=0 || start<=0 || version<=0 || ext<=0 ||
       u32((byte*)version)!=0x10002 || !same((char*)ext+4,RAW_FORMAT)) {
        print("Invalid CNV_" RAW_FORMAT ".K64\n");
        failed=1;
    } else for(int i=0;i<count;i+=2)
        failed|=convert((Convert)check,(Convert)start,paths[i],paths[i+1]);
    process_call(25,lib,0);
    return failed;
}
