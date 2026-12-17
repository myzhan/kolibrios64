// Native ktcc/libc.obj/samples/clayer/dialog.c. No arguments runs the
// original two dialogs. Individual modes can also be launched from Shell.
#include "coff-tools.h"
#include "dialog.h"
extern long native_call(long,long,long,long,long);
#define PROC(op,a,b) native_call(10,op,(long)(a),(long)(b),0)
#define IMPORT(fn) __typeof__(&fn) fn=(void*)PROC(29,h,#fn); if((long)fn<=0) return 1
static open_dialog file_state;
static color_dialog color;
static struct { unsigned size; char data[256]; } filter;

static void channel(unsigned value) {
    char s[4];
    s[3]=0;
    unsigned n=3;
    value&=255;
    do { s[--n]='0'+value%10; value/=10; } while(value);
    print(s+n);
}
static int usage(void) {
    print("dialog [open [DIRECTORY [EXT,EXT...]] | folder [DIRECTORY]]\n"
          "dialog save [DIRECTORY [NAME [EXT]]] | color [RRGGBB]\n");
    return 1;
}
static int sample(long h,int n) {
    IMPORT(lib_init);
    IMPORT(OpenDialog_init);
    IMPORT(OpenDialog_set_file_name);
    IMPORT(OpenDialog_set_file_ext);
    IMPORT(OpenDialog_start);
    IMPORT(ColorDialog_init);
    IMPORT(ColorDialog_start);
    if(lib_init()) return 1;
    int with_file=!n || !same(paths[0],"color");
    int with_color=!n || !with_file;
    if(with_file) {
        if(!n || same(paths[0],"open")) file_state.mode=OPEN;
        else if(same(paths[0],"save")) file_state.mode=SAVE;
        else if(same(paths[0],"folder")) file_state.mode=SELECT;
        else return usage();
        if(n>(file_state.mode==OPEN?3:file_state.mode==SAVE?4:2)) return usage();
        file_state.dir_default_path=n>=2?paths[1]:0;
        OpenDialog_init(&file_state);
        if(file_state.mode==SAVE && n>=3) {
            if(!OpenDialog_set_file_name(&file_state,paths[2])) return usage();
            if(n==4 && !OpenDialog_set_file_ext(&file_state,paths[3])) return usage();
        }
        if(file_state.mode==OPEN && n==3) {
            unsigned len=length(paths[2]);
            if(len>=sizeof filter.data) return usage();
            filter.size=len+1;
            for(unsigned i=0;i<len;i++) filter.data[i]=paths[2][i]==','?0:paths[2][i];
            file_state.filter_area=(const od_filter*)&filter;
        }
        if(OpenDialog_start(&file_state)==UNAVAILABLE) { print("OpenDialog unavailable\n"); return 1; }
    }
    if(with_color) {
        if(n>2) return usage();
        ColorDialog_init(&color);
        if(n==2) {
            if(length(paths[1])!=6) return usage();
            for(unsigned i=0;i<6;i++) {
                unsigned c=(byte)paths[1][i];
                if(c>='0' && c<='9') c-='0';
                else if((c|32)>='a' && (c|32)<='f') c=(c|32)-'a'+10;
                else return usage();
                color.color=(color.color<<4)|c;
            }
        }
        if(ColorDialog_start(&color)==UNAVAILABLE) { print("ColorDialog unavailable\n"); return 1; }
    }
    if(with_file) {
        if(file_state.status==SUCCESS) {
            print("File selected '"); print(file_state.openfile_path); print("'\n");
        } else print("No file selected!\n");
    }
    if(with_color) {
        if(color.status==SUCCESS) {
            char hex[7];
            for(unsigned i=0;i<6;i++) hex[i]="0123456789ABCDEF"[(color.color>>(20-i*4))&15];
            hex[6]=0;
            print("Color selected: #"); print(hex); print("\nRed:"); channel(color.color>>16);
            print(" Green:"); channel(color.color>>8);
            print(" Blue:"); channel(color.color); print("\n");
        } else print("No color selected!\n");
    }
    return 0;
}
int tool_main(const char *args) {
    int n=split_args(args);
    if(n<0) return usage();
    long h=PROC(23,"/LIB/PROC_LIB.K64",0);
    if(h<=0) { print("Cannot load PROC_LIB.K64\n"); return 1; }
    int status=sample(h,n);
    PROC(25,h,0);
    return status;
}
