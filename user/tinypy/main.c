/* TinyPy 1.2+SVN on K64. Share the freestanding console and allocator used
 * by TinyCC. The VM, collector, compiler and builtins come from tinypy.c. */
#include "platform.c"
#include "bootstrap.h"

#undef setjmp
#undef longjmp
#define jmp_buf tp_jmp_buf
typedef void *tp_jmp_buf[5];
#define setjmp(env) __builtin_setjmp(env)
#define longjmp(env,n) __builtin_longjmp(env,n)
typedef long clock_t;
#define CLOCKS_PER_SEC 100
static clock_t clock(void) { return call(13,164,0,0,0)/10000000; }
#define fabs(x) __builtin_fabs((double)(x))
#define atof(s) strtod(s,NULL)
long fwrite(const void *p,size_t size,size_t n,FILE *f) {
    output(p,size*n);
    return n;
}
static void memory_error(void) {
    printf("TinyPy: out of memory\n");
    exit(1);
}
static void *calloc(size_t n,size_t size) {
    if (size && n>SIZE_MAX/size) memory_error();
    void *p=malloc(n*size);
    if (!p) memory_error();
    return memset(p,0,n*size);
}
static void *grow(void *s,size_t n) {
    void *p=realloc(s,n);
    if (!p && n) memory_error();
    return p;
}
#define realloc grow
extern double positive_power(double,double);
static double pow(double a,double b) {
    if (!b) return 1;
    if (!a) return b<0 ? __builtin_inf() : 0;
    if (a>0) return positive_power(a,b);
    if (b>=0x1p63 || b< -0x1p63 || (long)b!=b) return __builtin_nan("");
    double magnitude=positive_power(-a,b);
    return ((long)b&1) ? -magnitude : magnitude;
}
#include "vm.c"
#include "math.c"
#include "modules.h"
#include "ksys.c"
#include "pygame.c"
#include "socket.c"
#include "pygame-init.h"

int tinypy_main(const char *args) {
    static char cmd[4096],directory[4096];
    char *argv[65]={"tinypy"};
    int argc=1;
    char *dst=cmd;
    if (!args || !*args) {
        printf("TinyPy 1.2 for KolibriOS64\nUsage: tinypy script.py [arguments]\n");
        return 0;
    }
    if (strlen(args)>=sizeof cmd) return 1;
    while (*args) {
        while (*args==' ' || *args=='\t') ++args;
        if (!*args) break;
        if (argc==64) {printf("Too many arguments\n");return 1;}
        argv[argc++]=dst;
        int q=0;
        while (*args && (q || (*args!=' ' && *args!='\t'))) {
            if (*args=='"') q=!q;
            else *dst++=*args;
            ++args;
        }
        if (q) {printf("Unclosed quote\n");return 1;}
        *dst++=0;
    }
    if (argc==1) return 1;
    argv[argc]=NULL;
    const char *slash=strrchr(argv[1],'/');
    if (slash) memcpy(directory,argv[1],slash-argv[1]+1);
    tp_vm *tp=tp_init(argc,argv);
    math_init(tp);
    random_init(tp);
    time_t now;
    init_genrand(&_gRandom,(uint32_t)time(&now));
    _gRandom.has_seed=1;
    re_init(tp);
    ksys_init(tp);
    pygame_init(tp);
    socket_init(tp);
    tp_obj globals=tp_dict(tp);
    tp_set(tp,tp->modules,tp_string("k64"),globals);
    tp_set(tp,globals,tp_string("script_dir"),tp_string(directory));
    tp_eval(tp,bootstrap,globals);
    tp_ez_call(tp,"py2bc","tinypy",tp_None);
    tp_deinit(tp);
    return 0;
}
