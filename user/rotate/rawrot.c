#include "coff-tools.h"
#include "zsea-raw.h"
typedef int (*Rotate)(Request*,unsigned);
typedef struct { long value; unsigned long size; } Result;
extern Result process_call(long,long,long);

static int apply(Rotate rotate,char **args) {
    if(args[0][1] || *args[0]<'1' || *args[0]>'4') { print("Invalid direction\n"); return 1; }
    Result file=process_call(51,(long)args[1],0);
    if(file.value<=0) { print("Cannot read RAW\n"); return 1; }
    Request r={.raw=(byte*)file.value,.length=file.size};
    int status=rotate(&r,*args[0]-'0');
    if(status) print(status==2?"Insufficient memory\n":"Invalid or unsupported RAW\n");
    else if(save_output(args[2],(char*)r.raw,r.length)<0) {
        print("Cannot write RAW\n");
        status=1;
    } else print("Transformed RAW\n");
    if(r.raw!=(byte*)file.value) process_call(49,(long)r.raw,0);
    process_call(49,file.value,0);
    return status!=0;
}
int tool_main(const char *args) {
    int count=split_args(args);
    if(count<=0 || count%3) {
        print("rawrot DIRECTION INPUT.RAW OUTPUT.RAW [...]\n"
              "1 clockwise, 2 counterclockwise, 3 mirror left/right, 4 flip up/down\n"
              "RAW and RAW1 with 1, 2, 4, 8, 15, 16, 24, 32, 48 or 64 bits per pixel\n");
        return 1;
    }
    long lib=process_call(23,(long)"/LIB/ROTATE.K64",0).value;
    if(lib<=0) { print("Cannot load ROTATE.K64\n"); return 1; }
    long rotate=process_call(29,lib,(long)"START").value;
    int failed=0;
    if(rotate<=0) { print("Missing ROTATE entry\n"); failed=1; }
    else for(int i=0;i<count;i+=3) failed|=apply((Rotate)rotate,paths+i);
    process_call(25,lib,0);
    return failed;
}
