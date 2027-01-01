/* Reuse more contexts than there are library slots. Check both direct
 * function calls and mutable data within each private linked image. */
#include <stdio.h>
#include <string.h>
#include <libtcc.h>

static void report(void *p,const char *text) {
    if(text && *text) ++*(int *)p;
}

int main(void) {
    int errors=0;
    for(int i=0;i<12;i++) {
        TCCState *s=tcc_new();
        if(!s || tcc_new()) return 1;
        tcc_set_error_func(s,&errors,report);
        if(tcc_set_options(s,"-DSTART=40 -Werror") ||
           tcc_set_output_type(s,TCC_OUTPUT_MEMORY)) return 2;
        if(tcc_compile_string(s,"int counter=START; int next(void){return ++counter;}")) return 3;
        if(tcc_get_symbol(s,"next") || tcc_relocate(s,NULL)<=0 ||
           tcc_relocate(s,TCC_RELOCATE_AUTO) || tcc_relocate(s,TCC_RELOCATE_AUTO)>=0) return 4;
        int *p=tcc_get_symbol(s,"counter");
        int (*step)(void)=tcc_get_symbol(s,"next");
        if(!step || !p || *p!=40 || step()!=41 || *p!=41 || tcc_get_symbol(s,"missing")) return 5;
        *p=57;
        if(step()!=58) return 6;
        tcc_delete(s);
    }
    TCCState *s=tcc_new();
    tcc_set_error_func(s,&errors,report);
    if(tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"int broken( {")>=0 || !errors) return 7;
    tcc_delete(s);
    s=tcc_new();
    errors=0;
    tcc_set_error_func(s,&errors,report);
    if(tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"extern int missing(void);int f(void){return missing();}") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)>=0 || !errors) return 8;
    tcc_delete(s);
    s=tcc_new();
    if(tcc_set_output_type(s,TCC_OUTPUT_OBJ) ||
       tcc_add_file(s,"part.c",TCC_FILETYPE_C) ||
       tcc_output_file(s,"part.o")) return 9;
    tcc_delete(s);
    s=tcc_new();
    char *argv[]={"test","ok",NULL};
    if(tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_add_file(s,"part.o",TCC_FILETYPE_BINARY) ||
       tcc_compile_string(s,"extern int part(void); int main(int n,char **v){return v[1][0]=='o'?part()+n:0;}") ||
       tcc_run(s,2,argv)!=42) return 10;
    tcc_delete(s);
    s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"unsigned char init[70000]={42}; unsigned char area[2100000];"
           "unsigned char *end=area+2099999;"
           "int step(void){return init[0]+init[69999]+(*end)++;}") ||
       tcc_relocate(s,NULL)<2170000 || tcc_relocate(s,TCC_RELOCATE_AUTO)) return 11;
    int (*large)(void)=tcc_get_symbol(s,"step");
    unsigned char *area=tcc_get_symbol(s,"area");
    if(!large || !area || large()!=42 || large()!=43 || area[2099999]!=2) return 12;
    tcc_delete(s);
    s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_add_include_path(s,"/assets") ||
       tcc_add_file(s,"/asset.s",TCC_FILETYPE_ASM) ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 13;
    unsigned char *asset=tcc_get_symbol(s,"asset");
    if(!asset || memcmp(asset,"\x00\xff\n\x80",4)) return 14;
    tcc_delete(s);
    puts("embedded KTCC OK");
    return 0;
}
