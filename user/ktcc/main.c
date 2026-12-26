/* Original TinyCC frontend, C generator, assembler and ELF relocator.
 * Only the final image writer and driver are specific to KolibriOS64. */
#ifdef K64_HOST
#include "host.h"
#else
#include "platform.c"
#endif
/* TinyCC emits 16-byte SysV slots containing 80-bit x87 constants.
 * Apple Silicon hosts use binary64 long double. Never copy the trailing
 * bytes of CValue or host ABI padding into an executable. */
static void store_x87(void *out,long double value) {
    memset(out,0,16);
#if __LDBL_MANT_DIG__ == 64
    memcpy(out,&value,10);
#elif __LDBL_MANT_DIG__ == 53
    unsigned long bits;
    memcpy(&bits,&value,8);
    unsigned short se=(bits>>48)&0x8000;
    int exponent=(bits>>52)&2047;
    unsigned long mantissa=(bits&0xfffffffffffffUL)<<11;
    if(exponent==2047) se|=0x7fff;
    else if(exponent) se|=exponent+16383-1023;
    else if(mantissa) {
        int shift=__builtin_clzl(mantissa);
        mantissa<<=shift;
        se|=16383-1022-shift;
    }
    if(exponent) mantissa|=1UL<<63;
    memcpy(out,&mantissa,8);
    memcpy((char *)out+8,&se,2);
#else
#error Unsupported host long double representation
#endif
}
#include "libtcc.c"
#include "runtime.inc"
#include "frontend.c"

extern const unsigned char *startup_template(void);
enum { STARTUP_BYTES=224, WORKER_OFFSET=208, CLIP_READ_OFFSET=160, GENERATION_OFFSET=144, CALL_OFFSET=104, CALL6_OFFSET=118, RX_LIMIT=0x200000, RW_LIMIT=0x1ef000 };
#define RX_BASE 0x100400000UL
#define RW_BASE 0x100600000UL

static int publish(const char *path, const unsigned char *p, unsigned n) {
    if (call(11,6,path,0,0)!=0) return -1;
    while(n) {
        unsigned piece=n>16384?16384:n;
        if(call(11,7,p,piece,0)!=0) goto fail;
        n-=piece;p+=piece;
    }
    if (call(11,8,0,0,0)==0) return 0;
fail:
    call(11,9,0,0,0);
    return -1;
}

/* K64APP01 has an RX file image and an initially zeroed RW region.
 * Relocate initialized data at its final RW address before serializing it.
 * Uninitialized sections consume virtual space but no image bytes. */
static void emit_native(TCCState *s,const char *path,int cmm) {
    add_elf_sym(symtab_section,RX_BASE+WORKER_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_worker");
    add_elf_sym(symtab_section,RX_BASE+CALL_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_call");
    add_elf_sym(symtab_section,RX_BASE+CALL6_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_call6");
    add_elf_sym(symtab_section,RX_BASE+GENERATION_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_generation");
    if (cmm) add_elf_sym(symtab_section,RX_BASE+CLIP_READ_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"cmm_clip_read");
    relocate_common_syms();
    ElfW(Sym) *sym;
    for_each_elem(symtab_section,1,sym,ElfW(Sym))
        if (sym->st_shndx!=SHN_UNDEF) sym->st_other=STV_HIDDEN;
    build_got_entries(s);
    size_t rx=STARTUP_BYTES,rw=0,copy=0;
    for (int part=0;part<3;part++) {
        for(int i=1;i<s->nb_sections;i++) {
            Section *sec=s->sections[i];
            if (!(sec->sh_flags&SHF_ALLOC)) continue;
            int kind=sec->sh_type==SHT_NOBITS?2:(sec->sh_flags&SHF_WRITE)?1:0;
            if(kind!=part) continue;
            if ((sec->sh_flags&(SHF_WRITE|SHF_EXECINSTR))==(SHF_WRITE|SHF_EXECINSTR))
                tcc_error("writable executable section '%s'",sec->name);
            size_t *pos=part?&rw:&rx,align=sec->sh_addralign;
            if (align<16) align=16;
            if (align>RX_LIMIT||(align&(align-1))) tcc_error("bad section alignment");
            *pos=(*pos+align-1)&-align;
            sec->sh_addr=(part?RW_BASE:RX_BASE)+*pos;
            *pos+=sec->data_offset;
            if(rx>RX_LIMIT||rw>RW_LIMIT) tcc_error("image too large for K64APP01");
        }
        if(part==1) copy=rw;
    }
    rx=(rx+15)&~15UL;
    if(rx+copy>RX_LIMIT) tcc_error("initialized data exceeds file image");
    relocate_syms(s,0);
    if (s->nb_errors) exit(1);
    int entry=find_elf_sym(symtab_section,"__k64_start");
    ElfW(Sym) *symbols=(ElfW(Sym)*)symtab_section->data;
    if(!entry||symbols[entry].st_value<RX_BASE||symbols[entry].st_value>=RX_BASE+rx)
        tcc_error("bad entry point");
    unsigned char *image=tcc_mallocz(rx+copy);
    memcpy(image,startup_template(),STARTUP_BYTES);
    write64le(image+24,symbols[entry].st_value);
    write32le(image+32,rx);
    write32le(image+36,copy);
    for(int i=1;i<s->nb_sections;i++) {
        Section *sec=s->sections[i];
        if(!(sec->sh_flags&SHF_ALLOC)||sec->sh_type==SHT_NOBITS||!sec->data_offset) continue;
        if(sec->reloc) relocate_section(s,sec);
        size_t off=sec->sh_addr>=RW_BASE?rx+sec->sh_addr-RW_BASE:sec->sh_addr-RX_BASE;
        memcpy(image+off,sec->data,sec->data_offset);
    }
    if(s->nb_errors) exit(1);
    if (publish(path,image,rx+copy)) tcc_error("cannot save '%s'",path);
    printf("%s: %s (%u bytes)\r\n",cmm?"C--":"TCC",path,(unsigned)(rx+copy));
}

static char *argument(char **cursor) {
    char *p=*cursor;
    while(*p==' '||*p=='\t') p++;
    if(!*p) return NULL;
    char *start=p,*out=p;
    int quoted=0;
    while(*p&&(quoted||(*p!=' '&&*p!='\t'))) {
        if(*p=='"') quoted^=1;
        else *out++=*p;
        p++;
    }
    if(quoted) tcc_error("unterminated quote");
    *cursor=p+!!*p;
    *out=0;
    return start;
}

/* FAT32 names are case-insensitive. Compare absolute and relative
 * spellings in the current directory before opening an output stream. */
static const char *canonical(const char *src,char *dst) {
    char *end=dst;
    if (src[0] && src[1]==':') { *end++=*src++; *end++=*src++; }
    char *base=end;
    if (*src!='/') {
        if(!getcwd(base,4096)) tcc_error("cannot read working directory");
        end+=strlen(base);
        if (end>base && end[-1]=='/') --end;
    }
    while(*src) {
        if (*src=='/') {src++;continue;}
        const char *next=strchr(src,'/');
        if (!next) next=src+strlen(src);
        if(next-src==2 && src[0]=='.' && src[1]=='.') {
            while(end>base && *--end!='/') {}
        } else if (!(next-src==1 && *src=='.')) {
            if((end-dst)+(next-src)>=4095) tcc_error("path too long");
            *end++='/';
            while(src<next) {
                char c=*src++;
                *end++=c>='a'&&c<='z'?c-32:c;
            }
        }
        src=next;
    }
    *end=0;
    return dst;
}

static int link_optional(TCCState *s,const char *const *names,const char *source) {
    for(;*names;names++) {
        int index=find_elf_sym(symtab_section,*names);
        if(index && ((ElfW(Sym)*)symtab_section->data)[index].st_shndx==SHN_UNDEF)
            return tcc_compile_string(s,source);
    }
    return 0;
}

int compiler_main(const char *cmd,int cmm) {
    TCCState *s=tcc_new();
    s->output_type=TCC_OUTPUT_OBJ;
    s->nostdlib=1;
    tcc_undefine_symbol(s,"__STDC_HOSTED__");
    tcc_define_symbol(s,"__STDC_HOSTED__","0");
    tcc_undefine_symbol(s,"__unix__");
    tcc_undefine_symbol(s,"__unix");
    tcc_undefine_symbol(s,"unix");
    tcc_define_symbol(s,"__KOLIBRIOS64__","1");
    char *args=tcc_strdup(cmd?cmd:""),*p,*dest=NULL;
    char *files[64];
    unsigned count=0;
    while((p=argument(&args))) {
        if (cmm && (!strncmp(p,"/OPATH=",7) || !strncmp(p,"-OPATH=",7))) {
            dest=p+7;
            if (!*dest) tcc_error("missing /OPATH destination");
        } else if (*p!='-') {
            if(count>=64) tcc_error("too many source files");
            files[count++]=p;
        } else if(p[1]&&strchr("oIDU",p[1])) {
            char *value=p[2]?p+2:argument(&args);
            if (!value||!*value) tcc_error("missing argument for '%s'",p);
            if (p[1]=='o') dest=value;
            if (p[1]=='I') tcc_add_include_path(s,value);
            if (p[1]=='U') tcc_undefine_symbol(s,value);
            if (p[1]=='D') {
                char *v=strchr(value,'=');
                if (v) *v++=0;
                tcc_define_symbol(s,value,v);
            }
        } else if(!strcmp(p,"-v")) s->verbose++;
        else if(!strcmp(p,"-Wall")) s->warn_implicit_function_declaration=1;
        else if(!strcmp(p,"-Werror")) s->warn_error=1;
        else if(!strcmp(p,"-w")) s->warn_none=1;
        else if(!strcmp(p,"-h")||!strcmp(p,"--help")) {count=0;break;}
        else tcc_error("unsupported option '%s'",p);
    }
    if(!count) {
        if(cmm) {
            printf("C-- for KolibriOS64 x86-64\r\ncmm [-I dir] [-D name=value] [-o output] source.c\r\n"
                   "cmm -o /demo.bin /kolibrios/develop/c--/template/t.c\r\n");
            return 0;
        }
        printf("TinyCC " TCC_VERSION " for KolibriOS64 x86-64\r\n"
               "tcc [-I dir] [-D name=value] [-U name] [-o output] file.c ...\r\n"
               "tcc -o /hello.bin /kolibrios/develop/tcc/hello.c\r\n");
        return 0;
    }
    if (!dest) {
        dest=tcc_malloc(strlen(files[0])+5);
        strcpy(dest,files[0]);
        char *dot=strrchr(dest,'.'),*slash=strrchr(dest,'/');
        if(dot&&(!slash||slash<dot)) *dot=0;
        strcat(dest,".bin");
    }
    if(cmm && count!=1) tcc_error("expected one C-- source file");
    static char dest_path[4100],input_path[4100];
    canonical(dest,dest_path);
    tcc_add_sysinclude_path(s,"/KOLIBRIOS/DEVELOP/TCC/INCLUDE");
    for(unsigned i=0;i<count;i++) {
        if(!strcmp(dest_path,canonical(files[i],input_path))) tcc_error("output would replace the input");
        if(cmm) {
            if(cmm_compile(s,files[i])) return 1;
            continue;
        }
        if(tcc_open(s,files[i])<0) tcc_error("cannot open '%s'",files[i]);
        if(tcc_compile(s)) return 1;
        tcc_close();
    }
    if(tcc_compile_string(s,runtime_source)) return 1;
    /* Link optional libc units only when the input has an unresolved
       reference. Keep the formatter out of small C and C-- executables. */
    static const char *const date_symbols[]={"strftime","asctime","asctime_r","ctime","ctime_r",0};
    static const char *const dir_symbols[]={"getcwd","setcwd","chdir","mkdir","rmdir",
        "opendir","readdir","closedir","telldir","seekdir","rewinddir","strerror",0};
    if(link_optional(s,dir_symbols,directory_source) ||
       link_optional(s,date_symbols,timefmt_source) ||
       link_optional(s,pipe_symbols,pipe_source) ||
       link_optional(s,math_symbols,math_source) ||
       link_optional(s,gui_symbols,gui_source) ||
       link_optional(s,conversion_symbols,conversion_source)) return 1;
    emit_native(s,dest,cmm);
    return 0;
}
