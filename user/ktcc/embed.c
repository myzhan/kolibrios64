/* Native libtcc. This TinyCC revision has one global compiler context.
 * Keep the executable mapping alive until its owner calls tcc_delete. */
#define K64_BOOTSTRAP 1
#define K64_EMBEDDED 1
#include "main.c"

static long module_handle;
static unsigned char *module_image;
static int output_kind,finished;
static DefTable definitions;
static LinkOptions link_options;
static DriverInput *libraries;
static int library_count,debug;

TCCState *tcc_new(void) {
    if(tcc_state) return NULL;
    TCCState *s=core_new();
    if(!s) return NULL;
    compiler_target(s);
    memset(&definitions,0,sizeof(definitions));
    memset(&link_options,0,sizeof(link_options));
    link_options.defs=&definitions;
    library_count=debug=k64_debug_lines=output_kind=finished=0;
    return s;
}

void tcc_delete(TCCState *s) {
    if(!s || s!=tcc_state) return;
    if(module_handle) call(10,25,module_handle,0,0);
    module_handle=0;
    module_image=NULL;
    /* Diagnostics inside nested headers may unwind before tcc_close. */
    while(file) tcc_close();
    libraries=NULL; /* release_compiler_pages also owns the deferred queue */
    s->ppfp=s->dffp=NULL; /* The caller owns stdout, even with -dM. */
    core_delete(s);
    release_compiler_pages();
}

/* TinyCC catches parse errors internally. Use the same error path for
 * link and file errors so they return control to the embedding program. */
#define BEGIN_JOB(s) \
    if(!(s) || (s)!=tcc_state || finished) return -1; \
    if(setjmp((s)->error_jmp_buf)) { (s)->error_set_jmp_enabled=0; return -1; } \
    (s)->error_set_jmp_enabled=1
#define END_JOB(s) do { (s)->error_set_jmp_enabled=0; return (s)->nb_errors?-1:0; } while(0)

static void check_kind(TCCState *s,int kind) {
    if(!kind) return;
    if(link_options.stack_bytes && kind!=TCC_OUTPUT_EXE) tcc_error("-stack requires executable output");
    if((definitions.entry || definitions.layout || s->section_align || s->has_text_addr) && kind!=TCC_OUTPUT_EXE)
        tcc_error("entry and section layout require executable output");
    if(s->soname && kind!=TCC_OUTPUT_DLL) tcc_error("-soname requires DLL output");
    if(s->static_link && kind==TCC_OUTPUT_DLL) tcc_error("-static conflicts with DLL output");
    if(kind==TCC_OUTPUT_PREPROCESS && (link_options.used || library_count))
        tcc_error("linker options require a link");
    if(kind!=TCC_OUTPUT_PREPROCESS && s->dflag)
        tcc_error("-dM and -dD require preprocessing");
    if(kind!=TCC_OUTPUT_PREPROCESS && (s->option_C || s->Pflag))
        tcc_error("-C and -P require preprocessing");
    if((kind==TCC_OUTPUT_MEMORY || kind==TCC_OUTPUT_PREPROCESS) &&
       (s->gen_deps || s->deps_outfile || s->k64_target_count || s->k64_phony))
        tcc_error("dependency output requires a file");
    if(debug && kind!=TCC_OUTPUT_EXE && kind!=TCC_OUTPUT_OBJ)
        tcc_error("-g requires object or executable output");
    if(s->leading_underscore && (kind==TCC_OUTPUT_EXE || kind==TCC_OUTPUT_MEMORY))
        tcc_error("-fleading-underscore is incompatible with the native executable ABI");
}

int tcc_set_output_type(TCCState *s,int kind) {
    if(output_kind || kind<TCC_OUTPUT_MEMORY || kind>TCC_OUTPUT_PREPROCESS) return -1;
    BEGIN_JOB(s);
    check_kind(s,kind);
    if(kind==TCC_OUTPUT_PREPROCESS) {
        s->output_type=kind;
        s->ppfp=stdout;
    }
    if(!s->nostdinc) tcc_add_sysinclude_path(s,"{B}/INCLUDE");
    tcc_add_library_path(s,"{B}/LIB");
    if(s->normalize_inc_dirs) tcc_normalize_inc_dirs(s);
    output_kind=kind;
    END_JOB(s);
}

int tcc_set_options(TCCState *s,const char *options) {
    if(!options) return -1;
    BEGIN_JOB(s);
    char *input=tcc_strdup(options),*cursor=input,**args=NULL,*arg;
    int count=0;
    while((arg=argument(&cursor))) dynarray_add((void ***)&args,&count,arg);
    dynarray_add((void ***)&args,&count,NULL);
    char **argv=args;
    while((arg=*argv++)) {
        if(!strncmp(arg,"-Wl,",4)) {
            linker_list(s,&link_options,arg+4);
            continue;
        }
        if(link_options.pending) tcc_error("missing linker argument for '%s'",link_options.pending);
        if(*arg!='-') tcc_error("expected an option, got '%s'",arg);
        if(!strncmp(arg,"--",2) || !strcmp(arg,"-static") || !strcmp(arg,"-u") ||
           !strcmp(arg,"-e") || !strncmp(arg,"-stack=",7) || !strcmp(arg,"-soname") || !strncmp(arg,"-soname=",8)) {
            linker_token(s,&link_options,tcc_strdup(arg));
            if(link_options.pending) {
                if(!*argv) tcc_error("missing linker argument for '%s'",arg);
                linker_value(s,&link_options,tcc_strdup(*argv++));
            }
        } else if(!strcmp(arg,"-g")) debug=1;
        else if(arg[1]=='L' || arg[1]=='l') {
            char *value=arg[2]?arg+2:*argv++;
            if(!value || !*value) tcc_error("missing argument for '%s'",arg);
            if(arg[1]=='L') tcc_add_library_path(s,value);
            else {
                if(library_count==ARG_COUNT) tcc_error("too many libraries");
                if(!(library_count&(library_count-1))) {
                    unsigned capacity=library_count?2*library_count:1;
                    libraries=tcc_realloc(libraries,capacity*sizeof(*libraries));
                }
                libraries[library_count].name=tcc_strdup(value);
                libraries[library_count].group=link_options.group;
                libraries[library_count++].whole=link_options.whole;
            }
        } else {
            int was_unsigned=s->char_is_unsigned;
            if(!compiler_option(s,arg,&argv)) tcc_error("unsupported option '%s'",arg);
            if(was_unsigned!=s->char_is_unsigned) {
                tcc_undefine_symbol(s,"__CHAR_UNSIGNED__");
                if(s->char_is_unsigned) tcc_define_symbol(s,"__CHAR_UNSIGNED__",NULL);
            }
        }
    }
    if(link_options.pending) tcc_error("missing linker argument for '%s'",link_options.pending);
    if(link_options.group) tcc_error("missing --end-group");
    if(link_options.entry) {
        definitions.entry=link_options.entry;
        definitions.command_entry=1;
    }
    s->alacarte_link=!link_options.whole;
    check_kind(s,output_kind);
    tcc_free(args);
    tcc_free(input);
    END_JOB(s);
}

/* Command-line -l requests may precede all the source submitted via the
 * API. Resolve them at final link. Explicit tcc_add_library remains eager. */
static void link_libraries(TCCState *s) {
    ArchiveGroup group={0};
    for(int i=0;i<library_count;i++) {
        if(i && libraries[i-1].group && libraries[i].group!=libraries[i-1].group)
            finish_group(s,&group);
        const char *path=find_library_file(s,libraries[i].name);
        add_input(s,path);
        s->alacarte_link=!libraries[i].whole;
        load_link_file(s,&definitions,output_kind==TCC_OUTPUT_OBJ,path,libraries[i].group?&group:NULL);
    }
    finish_group(s,&group);
    check_kind(s,output_kind);
    s->alacarte_link=1;
    if(s->nb_errors) tcc_error(NULL);
}

int tcc_compile_string(TCCState *s,const char *text) {
    if(!s || s!=tcc_state || !text || !output_kind || finished) return -1;
    if(output_kind!=TCC_OUTPUT_PREPROCESS) {
        k64_debug_lines=debug;
        int result=compile_input_unit(s,TCC_FILETYPE_C,text);
        k64_debug_lines=0;
        return result;
    }
    BEGIN_JOB(s);
    int n=strlen(text);
    parse_flags=0;
    preprocess_output(s,stdout);
    tcc_open_bf(s,"<string>",n);
    memcpy(file->buffer,text,n);
    tcc_preprocess(s);
    tcc_close();
    END_JOB(s);
}

int tcc_add_file(TCCState *s,const char *path,int type) {
    if(!output_kind || !path) return -1;
    BEGIN_JOB(s);
    int from_stdin=!strcmp(path,"-");
    if(from_stdin) kt_stdin_eof=0;
    else add_input(s,path);
    const char *ext=strrchr(path,'.');
    if(!type) {
        if(ext && !strcmp(ext,".S")) type=TCC_FILETYPE_ASM_PP;
        else if(ext && !strcmp(ext,".s")) type=TCC_FILETYPE_ASM;
        else if(link_extension(ext))
            type=TCC_FILETYPE_BINARY;
        else type=TCC_FILETYPE_C;
    }
    if(type==TCC_FILETYPE_BINARY) {
        if(from_stdin) tcc_error("standard input requires a source language");
        if(output_kind==TCC_OUTPUT_PREPROCESS) tcc_error("expected a source file");
        load_link_file(s,&definitions,output_kind==TCC_OUTPUT_OBJ,path,NULL);
        check_kind(s,output_kind);
    } else {
        Sym *before=define_stack;
        parse_flags=0;
        if(type==TCC_FILETYPE_ASM || type==TCC_FILETYPE_ASM_PP) {
            tcc_define_symbol(s,"__ASSEMBLER__",NULL);
            parse_flags=PARSE_FLAG_ASM_FILE;
        } else if(type!=TCC_FILETYPE_C) tcc_error("unsupported file type");
        if(output_kind==TCC_OUTPUT_PREPROCESS) preprocess_output(s,stdout);
        if(tcc_open(s,path)<0) tcc_error("cannot open '%s'",path);
        k64_debug_lines=debug && type==TCC_FILETYPE_C;
        int result=output_kind==TCC_OUTPUT_PREPROCESS?tcc_preprocess(s):
                   compile_input_unit(s,type,NULL);
        k64_debug_lines=0;
        tcc_close();
        if(from_stdin && ferror(stdin)) tcc_error("standard input read failed");
        if(type!=TCC_FILETYPE_C) { free_defines(before); parse_flags=0; }
        s->error_set_jmp_enabled=0;
        return result;
    }
    END_JOB(s);
}

int tcc_add_library(TCCState *s,const char *name) {
    if(!name || !*name || !output_kind || output_kind==TCC_OUTPUT_PREPROCESS) return -1;
    BEGIN_JOB(s);
    const char *path=find_library_file(s,name);
    s->error_set_jmp_enabled=0;
    return tcc_add_file(s,path,TCC_FILETYPE_BINARY);
}

int tcc_output_file(TCCState *s,const char *path) {
    if(!path || !*path || (output_kind!=TCC_OUTPUT_OBJ && output_kind!=TCC_OUTPUT_DLL &&
                            output_kind!=TCC_OUTPUT_EXE)) return -1;
    BEGIN_JOB(s);
    finished=1;
    if(s->nb_errors) { s->error_set_jmp_enabled=0; return -1; }
    if(!s->gen_deps && (s->deps_outfile || s->k64_target_count || s->k64_phony))
        tcc_error("dependency options require -MD or -MMD");
    if(s->gen_deps && !s->deps_outfile) s->deps_outfile=with_suffix(path,".d");
    link_libraries(s);
    check_outputs(s,path);
    DebugMap *map=NULL;
    if(output_kind==TCC_OUTPUT_OBJ) publish_object(s,path,NULL,1);
    else if(output_kind==TCC_OUTPUT_EXE) {
        unsigned size;
        const char *entry=definitions.entry;
        if(debug) map=collect_debug(s,debug_output_path(s,path));
        if(!s->nostdlib && link_runtime(s,entry)) tcc_error(NULL);
        check_outputs(s,path);
        if(map) check_outputs(s,map->path);
        unsigned char *image=native_image(s,DRIVER_TCC,&definitions,0,entry,link_options.stack_bytes,&size);
        if(map) publish_debug(s,path,image,size,map,NULL);
        else publish_link(s,path,image,size,NULL,NULL,0);
    } else publish_module(s,&definitions,path,s->soname!=NULL);
    END_JOB(s);
}

int tcc_add_symbol(TCCState *s,const char *name,const void *ptr) {
    if(output_kind!=TCC_OUTPUT_MEMORY || !name || !*name || !ptr) return -1;
    BEGIN_JOB(s);
    core_add_symbol(s,name,ptr);
    END_JOB(s);
}

static void bind_runtime(TCCState *s) {
    static const struct { const char *name; const void *address; } functions[]={
#define BIND(f) {#f,(const void *)f}
        BIND(__va_start),BIND(__va_arg),
        BIND(printf),BIND(puts),BIND(putchar),BIND(sprintf),BIND(snprintf),
        BIND(malloc),BIND(calloc),BIND(realloc),BIND(free),
        BIND(memcpy),BIND(memmove),BIND(memset),BIND(memcmp),BIND(memchr),
        BIND(strlen),BIND(strcmp),BIND(strcpy),BIND(atoi)
#undef BIND
    };
    for(unsigned i=0;i<sizeof(functions)/sizeof(*functions);i++) {
        int id=find_elf_sym(symtab_section,functions[i].name);
        if(id && ((Elf64_Sym *)symtab_section->data)[id].st_shndx==SHN_UNDEF)
            core_add_symbol(s,functions[i].name,functions[i].address);
    }
}

/* A direct PC32 call cannot depend on the unknown future module base.
 * Keep indirect data references absolute. Only PC-relative calls need
 * a local, register-preserving JMP via a pointer in the RX section. */
static void callback_stubs(TCCState *s) {
    Section *stubs=NULL;
    for(int i=1;i<s->nb_sections;i++) {
        Section *sec=s->sections[i];
        if(!sec->reloc || !(sec->sh_flags&SHF_ALLOC)) continue;
        Elf64_Rela *r;
        for_each_elem(sec->reloc,0,r,Elf64_Rela) {
            unsigned type=ELF64_R_TYPE(r->r_info);
            if(type!=R_X86_64_PC32 && type!=R_X86_64_PLT32) continue;
            Elf64_Sym *sym=(Elf64_Sym *)symtab_section->data+ELF64_R_SYM(r->r_info);
            if(sym->st_shndx!=SHN_ABS) continue;
            if(type==R_X86_64_PC32 && (!(sec->sh_flags&SHF_EXECINSTR) ||
               !r->r_offset || r->r_offset>sec->data_offset ||
               (sec->data[r->r_offset-1]!=0xe8 && sec->data[r->r_offset-1]!=0xe9)))
                tcc_error("callback needs a call or jump");
            if(!stubs) {
                stubs=new_section(s,".callbacks",SHT_PROGBITS,SHF_ALLOC|SHF_EXECINSTR);
                stubs->sh_addralign=16;
            }
            unsigned long addr=sym->st_value;
            sym->st_value=stubs->data_offset;
            sym->st_shndx=stubs->sh_num;
            sym->st_other=STV_HIDDEN;
            static const unsigned char jump[8]={0xff,0x25,2,0,0,0,0x66,0x90};
            unsigned char *slot=section_ptr_add(stubs,16);
            memcpy(slot,jump,8);
            memcpy(slot+8,&addr,8);
        }
    }
}

int tcc_relocate(TCCState *s,void *location) {
    if(!s || s!=tcc_state || output_kind!=TCC_OUTPUT_MEMORY || module_handle ||
       (location && location!=TCC_RELOCATE_AUTO)) return -1;
    if(!module_image) {
        BEGIN_JOB(s);
        finished=1;
        link_libraries(s);
        if(!s->nostdlib) bind_runtime(s);
        callback_stubs(s);
        module_image=emit_module(s,&definitions,NULL,"memory");
        s->error_set_jmp_enabled=0;
    }
    if(!location) return read32le(module_image+20);
    long handle=call(10,90,module_image,read32le(module_image+8),0);
    if(handle<=0) return -1;
    module_handle=handle;
    return 0;
}

void *tcc_get_symbol(TCCState *s,const char *name) {
    if(!s || s!=tcc_state || !module_handle || !name) return NULL;
    long addr=call(10,29,module_handle,name,0);
    return addr>0?(void *)addr:NULL;
}

int tcc_run(TCCState *s,int argc,char **argv) {
    if(tcc_relocate(s,TCC_RELOCATE_AUTO)<0) return -1;
    int (*entry)(int,char **)=tcc_get_symbol(s,"main");
    return entry?entry(argc,argv):-1;
}
