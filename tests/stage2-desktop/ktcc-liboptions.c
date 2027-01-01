/* Exercise the published libtcc.h API from an independently linked C client. */
#include <libtcc.h>
#include <stdio.h>

static int errors;
static void diagnostic(void *p,const char *text) {
    if(text && *text) ++*(int *)p;
}
static TCCState *context(void) {
    TCCState *s=tcc_new();
    errors=0;
    tcc_set_error_func(s,&errors,diagnostic);
    return s;
}

static int compile_entry(void) {
    TCCState *s=context();
    if(tcc_set_options(s,"-g -MD -MF /custom.mk -I \"/with spaces\" -isystem /headers "
                       "-D LIMIT=50 -U LIMIT -DLIMIT=39 -std=c99 -Wall -Werror -funsigned-char "
                       "-O2 -e entrypoint -Wl,--defsym,tag=0x10000002a -Wl,-Ttext=100402000") ||
       tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_add_file(s,"/custom.c",TCC_FILETYPE_C) ||
       tcc_output_file(s,"/custom.bin") || errors) return 21;
    tcc_delete(s);
    return 0;
}

static int dependencies(void) {
    TCCState *s=context();
    if(tcc_set_options(s,"-MMD -MP -MF /library.mk -MT raw -MQ \"x $y#z\"") ||
       tcc_set_options(s,"-I \"/with spaces\" -isystem /headers") ||
       tcc_set_output_type(s,TCC_OUTPUT_OBJ) ||
       tcc_add_file(s,"/src/item.c",TCC_FILETYPE_C) ||
       tcc_output_file(s,"/library.o") || errors) return 31;
    tcc_delete(s);
    return 0;
}

static int memory(void) {
    TCCState *s=context();
    if(tcc_set_options(s,"-nostdinc -B /kolibrios/develop/tcc -iwithprefix include "
                       "-static -L /kolibrios/develop/tcc/lib -Wl,--whole-archive "
                       "-l tcc1 -Wl,--no-whole-archive -O2 -O0 -funsigned-char") ||
       tcc_set_options(s,"-fsigned-char -std=c99 -std=gnu99 -fno-common") ||
       tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"#include <stdlib.h>\n"
           "#if defined(__OPTIMIZE__) || defined(__STRICT_ANSI__) || defined(__CHAR_UNSIGNED__)\n"
           "#error bad option reset\n#endif\n"
           "int calc(int size){char *x=alloca(size);x[size-1]=-1;return x[size-1]+43;}") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO) || errors) return 22;
    int (*calc)(int)=tcc_get_symbol(s,"calc");
    if(!calc || calc(500)!=42 || !tcc_get_symbol(s,"__floatundidf")) return 23;
    tcc_delete(s);
    return 0;
}

static int output(int dll,int fail) {
    TCCState *s=context();
    if(tcc_set_options(s,dll?"-MD -Wl,-soname=/lib/published.k64":"-g -MD") ||
       tcc_set_output_type(s,dll?TCC_OUTPUT_DLL:TCC_OUTPUT_EXE) ||
       tcc_add_file(s,"/part.c",0)) return 24;
    if(!dll && tcc_compile_string(s,"int main(void){return 99;}")) return 25;
    int rc=tcc_output_file(s,fail?(dll?"/old.k64":"/old.bin"):"/published.k64");
    if((rc<0)!=fail || (!!errors)!=fail) return 26;
    tcc_delete(s);
    return 0;
}

static int object(void) {
    for(int fail=0;fail<2;fail++) {
        TCCState *s=context();
        if(tcc_set_options(s,"-MD -g") || tcc_set_output_type(s,TCC_OUTPUT_OBJ) ||
           tcc_add_file(s,"/part.c",0)) return 31;
        int rc=tcc_output_file(s,fail?"/old.o":"/part.o");
        if((rc<0)!=fail || (!!errors)!=fail) return 32;
        tcc_delete(s);
    }
    return 0;
}

static int invalid(void) {
    static const char *list[]={"-I","-MF","-Wl,--entry","-e","-L","-l","-std=invalid",
                               "-funsupported","-Wl,-Ttext=xyz","-D\"unfinished","-O2a"};
    for(int i=0;i<sizeof(list)/sizeof(*list);i++) {
        TCCState *s=context();
        if(tcc_set_options(s,list[i])>=0 || !errors) return 27;
        tcc_delete(s);
    }
    TCCState *s=context();
    if(tcc_set_options(s,"-Wl,-e,entry") || tcc_set_output_type(s,TCC_OUTPUT_MEMORY)>=0 ||
       !errors) return 28;
    tcc_delete(s);
    s=context();
    if(tcc_set_output_type(s,TCC_OUTPUT_EXE) || tcc_set_options(s,"-soname x")>=0 ||
       !errors) return 29;
    tcc_delete(s);
    s=context();
    if(tcc_set_options(s,"-g -MD -MF /PART.C") || tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_add_file(s,"/part.c",0) || tcc_output_file(s,"/custom.bin")>=0 || !errors) return 30;
    tcc_delete(s);
    return 0;
}

int main(void) {
    int r=compile_entry();
    if(!r) r=dependencies();
    if(!r) r=memory();
    if(!r) r=output(1,0);
    if(!r) r=output(1,1);
    if(!r) r=output(0,1);
    if(!r) r=object();
    if(!r) r=invalid();
    if(!r) puts("libtcc options OK");
    return r;
}
