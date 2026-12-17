// SPDX-License-Identifier: GPL-3.0-or-later
#include "coff-tools.h"
#include "libini.h"
#include "numbers.h"
extern long native_call(long,long,long,long,long);
static int usage(void) {
    print("ini list FILE [SECTION]\n"
          "ini get|int|color|shortcut FILE SECTION KEY\n"
          "ini set|setint|setcolor FILE SECTION KEY VALUE\n"
          "ini delete FILE SECTION\n"
          "Quote values with spaces. Colors use R,G,B decimal.\n");
    return 1;
}
static int section_name(const char *path,const char *section) {
    print("["); print(section); print("]\n");
    return 1;
}
static int key_value(const char *path,const char *section,const char *key,const char *value) {
    print(key); print("="); print(value); print("\n");
    return 1;
}
static char text[4096];
static int execute(long h,int n) {
#define LINK(fn) long addr=native_call(10,29,h,(long)#fn,0); \
    if(addr<=0) return -1; __typeof__(&fn) call=(__typeof__(&fn))addr
    const char *op=paths[0],*path=paths[1],*sec=paths[2],*key=paths[3],*val=paths[4];
    if(n==2 && same(op,"list")) { LINK(ini_enum_sections); return call(path,section_name); }
    if(n==3 && same(op,"list")) { LINK(ini_enum_keys); return call(path,sec,key_value); }
    if(n==3 && same(op,"delete")) { LINK(ini_del_section); return call(path,sec); }
    int v;
    if(n==5) {
        if(same(op,"set")) { LINK(ini_set_str); return call(path,sec,key,val,length(val)); }
        if(same(op,"setint") && number(&val,&v) && !*val) {
            LINK(ini_set_int); return call(path,sec,key,v);
        }
        if(same(op,"setcolor") && rgb(val,&v)) {
            LINK(ini_set_color); return call(path,sec,key,v);
        }
    }
    if(n!=4) return usage();
    if(same(op,"get")) {
        LINK(ini_get_str);
        if(call(path,sec,key,text,sizeof(text),0)) return -1;
    } else if(same(op,"int")) {
        LINK(ini_get_int);
        v=call(path,sec,key,0);
        if(!v && call(path,sec,key,1)) return -1;
        format_number(text,v);
    } else if(same(op,"color")) {
        LINK(ini_get_color);
        v=call(path,sec,key,-1);
        if(v<0) return -1;
        format_rgb(text,v);
    } else if(same(op,"shortcut")) {
        LINK(ini_get_shortcut);
        unsigned mods=0;
        v=call(path,sec,key,-1,&mods);
        if(v<0) return -1;
        format_number(text,v);
        print("Scan "); print(text); print(" modifiers ");
        format_number(text,mods);
    } else return usage();
    print(text); print("\n");
    return 0;
}
int tool_main(const char *args) {
    int n=split_args(args);
    if(n<2 || n>5) return usage();
    long h=native_call(10,23,(long)"/LIB/LIBINI.K64",0,0);
    if(h<0) { print("Cannot load /LIB/LIBINI.K64\n"); return 1; }
    int rc=execute(h,n);
    native_call(10,25,h,0,0);
    if(rc<0) print("INI operation failed\n");
    if(rc==1 && same(paths[0],"delete")) print("Section not found\n");
    return rc!=0;
}
