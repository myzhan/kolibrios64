/* TCC Graph. Compile the original translation units directly, with local
 * K64 implementations of just their SDK surface. No i386 pointers cross
 * the boundary and the original edit field still owns its filename. */
#define fabs graph_fabs
#include <math.h>
#include "tcc_current/func.c"
// parser.h declares an unused argument while parser.c passes none.
#define putback(...) putback()
#include "tcc_current/parser.c"
#undef putback
#include "tcc_current/main.c"

enum { WIDTH=592, HEIGHT=442, FILE_LIMIT=128*1024 };
extern long native_call(long,long,long,long,long);
extern int load_bounded(const char *,void *,unsigned);
extern int key_event(void),click_event(void);
extern void present(int,int);
extern const unsigned char *glyphs(void);
extern const unsigned char font6[] __attribute__((visibility("hidden")));
extern unsigned frame[HEIGHT][WIDTH] __attribute__((visibility("hidden")));
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

#include "runtime.c"
#include "input.c"
#include "window.c"

int graph_start(char *arg) {
    char *args[]={"graph",arg,NULL};
    if (*arg=='"') {
        size_t n=strlen(arg);
        if(n>=2 && arg[n-1]=='"') {arg[n-1]=0; args[1]=arg+1;}
    }
    if(strlen(args[1])>=sizeof(edit_path)) return 1;
    return main(1+(*args[1]!=0),args);
}
