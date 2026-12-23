#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdarg.h>
#include <limits.h>
#include <float.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#define LUA_LIB
typedef long intmax_t;
#define ltable_c
#define lobject_c
#define match lua_pattern_match
#define LUA_COMPAT_ALL
#define LUA_ANSI
#define BUFSIZ 1024
#define EOVERFLOW 75
#define CLOCKS_PER_SEC 100
#define HUGE_VAL __builtin_inf()
static double fabs(double x) {return __builtin_fabs(x);}
#define assert(x) ((void)0)
#define exit kexit
#define setjmp(b) __builtin_setjmp(b)
#define longjmp(b,n) __builtin_longjmp(b,1)
typedef void *jmp_buf[5];
typedef long time_t;
struct tm {int tm_sec,tm_min,tm_hour,tm_mday,tm_mon,tm_year,tm_wday,tm_yday,tm_isdst;};
extern double positive_power(double,double);
extern long k64_call(long,long,long,long,long);
#define call(n,a,b,c,d) k64_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static int finish(int status);
static _Noreturn void exit(int status) {call(0,finish(status),0,0,0);__builtin_unreachable();}
_Noreturn void abort(void) { exit(1); }
#include "ui.c"
#include "runtime.inc"
#include "port.c"

#include "modules.inc"
#define main interpreter
#include "lua.c"
#undef main
#define main compiler
#define pmain compiler_main
#define progname compiler_name
#define writer compiler_writer
#include "luac.c"
#undef main

int lua_tool(char *args,int compile) {
    static char *argv[130];
    attached=call(14,2,0,0,0)==1;
    int n=1;
    argv[0]=compile?"luac":"lua";
    while(args && *args) {
        while(*args==' ' || *args=='\t') ++args;
        if(!*args) break;
        if(n>=129) {puts("Too many arguments");return finish(1);}
        char *out=args,quote=0;
        argv[n++]=out;
        while(*args && (quote || (*args!=' ' && *args!='\t'))) {
            char ch=*args++;
            if(ch==quote) quote=0;
            else if(!quote && (ch=='"' || ch=='\'')) quote=ch;
            else if (quote && ch=='\\' && *args==quote) *out++=*args++;
            else *out++=ch;
        }
        if(quote) {puts("Unclosed quote");return finish(1);}
        if(*args) args++;
        *out=0;
    }
    argv[n]=0;
    return finish(compile ? compiler(n,argv) : interpreter(n,argv));
}
