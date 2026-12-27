/* Link and preprocess with the same libtcc that the SDK installs. */
#include <stdio.h>
#include <libtcc.h>
#include <dlfcn.h>

static void diagnostic(void *p,const char *text) {
    if(text && *text) ++*(int *)p;
}

static int make_executable(void) {
    int errors=0;
    TCCState *s=tcc_new();
    tcc_set_error_func(s,&errors,diagnostic);
    if(tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_compile_string(s,"#include <stdio.h>\n"
           "extern int part(void); int n=2; int main(int argc,char **argv){"
           "printf(\"answer=%d\\n\",part()+n);return 37;}") ||
       tcc_add_file(s,"part.o",TCC_FILETYPE_BINARY) ||
       tcc_output_file(s,"/made.bin") || errors ||
       tcc_output_file(s,"/second.bin")>=0) return 1;
    tcc_delete(s);

    /* A failed second link must not replace the first program. */
    s=tcc_new();
    tcc_set_error_func(s,&errors,diagnostic);
    if(tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_compile_string(s,"extern int missing(void);int main(){return missing();}") ||
       tcc_output_file(s,"/made.bin")>=0 || !errors) return 2;
    tcc_delete(s);
    errors=0;
    s=tcc_new();
    tcc_set_error_func(s,&errors,diagnostic);
    if(tcc_set_output_type(s,TCC_OUTPUT_OBJ) ||
       tcc_add_file(s,"part.c",0) || tcc_output_file(s,"/PART.C")>=0 || !errors) return 3;
    tcc_delete(s);
    s=tcc_new();
    if(tcc_set_options(s,"-nostdlib") || tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_compile_string(s,"int _start(char *arg) {return 91;}") ||
       tcc_output_file(s,"/raw.bin")) return 4;
    tcc_delete(s);
    return 0;
}

static int data_test(void) {
    int shared=41;
    TCCState *s=tcc_new();
    if(tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"extern int shared; int *saved=&shared;"
                            "int change(void) {return ++shared;}") ||
       tcc_add_symbol(s,"shared",&shared) || tcc_relocate(s,TCC_RELOCATE_AUTO)) return 5;
    int (*change)(void)=tcc_get_symbol(s,"change");
    int **saved=tcc_get_symbol(s,"saved");
    if(!change || !saved || *saved!=&shared || change()!=42 || shared!=42) return 6;
    tcc_delete(s);
    return 0;
}

static int archive_test(int whole) {
    TCCState *s=tcc_new();
    if(tcc_set_options(s,whole?"-static -Wl,--whole-archive":"-static -Wl,--no-whole-archive") ||
       tcc_add_library_path(s,"/kolibrios/develop/tcc/lib") ||
       tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"#include <stdlib.h>\n"
          "int work(int n){ char *p=alloca(n); p[0]=10; p[n-1]=32;"
          "return ((unsigned long)p&15)?0:p[0]+p[n-1];}") ||
       tcc_add_library(s,"tcc1") || tcc_relocate(s,TCC_RELOCATE_AUTO)) return 8;
    int (*work)(int)=tcc_get_symbol(s,"work");
    if(!work || work(101)!=42 || !tcc_get_symbol(s,"alloca") ||
       !!tcc_get_symbol(s,"__floatundidf")!=whole) return 9;
    tcc_delete(s);
    return 0;
}

static int dll_test(void) {
    TCCState *s=tcc_new();
    tcc_set_lib_path(s,"/kolibrios/develop/tcc");
    tcc_define_symbol(s,"LIMIT","91");
    tcc_undefine_symbol(s,"LIMIT");
    tcc_define_symbol(s,"LIMIT","42");
    if(tcc_add_include_path(s,"/local") || tcc_add_sysinclude_path(s,"/headers") ||
       tcc_set_output_type(s,TCC_OUTPUT_DLL) ||
       tcc_compile_string(s,"#include \"input.h\"\n#include <system.h>\n"
          "int limit(void){return LIMIT+LOCAL-SYSTEM;}") ||
       tcc_output_file(s,"/sample.k64")) return 10;
    tcc_delete(s);
    void *lib=dlopen("/sample.k64",RTLD_NOW);
    if(!lib) return 11;
    int (*limit)(void)=dlsym(lib,"limit");
    if(!limit || limit()!=43 || dlclose(lib)) return 12;
    return 0;
}

int main(void) {
    int result=make_executable();
    if(result) return result;
    result=archive_test(0);
    if(result) return result;
    result=archive_test(1);
    if(result) return result;
    result=dll_test();
    if(result) return result;
    result=data_test();
    if(result) return result;
    TCCState *s=tcc_new();
    if(tcc_set_options(s,"-P -DCOUNT=42") ||
       tcc_set_output_type(s,TCC_OUTPUT_PREPROCESS) ||
       tcc_compile_string(s,"int count = COUNT;\n") ||
       tcc_add_file(s,"part.c",TCC_FILETYPE_C)) return 7;
    tcc_delete(s);
    puts("output modes OK");
    return 0;
}
