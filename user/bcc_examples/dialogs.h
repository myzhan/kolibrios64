#define PROC(op,a,b) OS(10,op,a,b,0)
#include "../proc_lib/dialog.h"
static long library;

template<class Fn> static Fn *load_function(const char *name) {
    return reinterpret_cast<Fn *>(PROC(29,library,name));
}
static bool LoadLibrary() {
    library=PROC(23,"/LIB/PROC_LIB.K64",0);
    if (library<=0) return false;
    auto init=load_function<decltype(lib_init)>("lib_init");
    return (long)init>0 && !init();
}
