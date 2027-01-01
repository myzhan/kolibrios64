/* Original TinyCC frontend, C generator, assembler and ELF relocator.
 * Only the final image writer and driver are specific to KolibriOS64. */
/* Bound input and output sizes before TinyCC's int-sized section math.
 * This limit is independent of the executable loader's RX/RW layout. */
#define KT_OBJECT_LIMIT (64U*1024*1024)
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
#if defined(K64_BOOTSTRAP) || __LDBL_MANT_DIG__ == 64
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
struct Sym;
static void k64_put_common(struct Sym *sym,int align,int size);
static int k64_debug_lines;
static void k64_debug_line(void);
static void k64_preinclude(void);
static void k64_incbin(const char *path,int offset,int count);
static void k64_asm_include(const char *path);
struct TCCState;
static void k64_record_header(struct TCCState *s,int system);
/* TinyCC stores working symbols in the same type as disk symbols. Keep
 * the 24-byte ELF format at the file boundary, but allow every section
 * number in memory, including 0xfff1 and 0xfff2. Reserve special values
 * above the maximum number of section headers in any input or output. */
#include "elf.h"
typedef Elf64_Sym FileSymbol;
enum { FILE_RESERVED=SHN_LORESERVE, FILE_ABS=SHN_ABS, FILE_COMMON=SHN_COMMON };
typedef struct {
    Elf64_Word st_name;
    unsigned char st_info,st_other;
    unsigned st_shndx;
    Elf64_Addr st_value;
    Elf64_Xword st_size;
} LinkSymbol;
#define Elf64_Sym LinkSymbol
#undef SHN_LORESERVE
#undef SHN_ABS
#undef SHN_COMMON
#define SHN_LORESERVE 0x7fff0000
#define SHN_ABS (SHN_LORESERVE+FILE_ABS)
#define SHN_COMMON (SHN_LORESERVE+FILE_COMMON)
#include "libtcc.c"
#include "runtime.inc"
enum { DRIVER_TCC, DRIVER_CMM, DRIVER_XDPK, DRIVER_AS, DRIVER_LD };
#ifdef K64_EMBEDDED
static const unsigned char *startup_template(void) {
    static const unsigned char bytes[]={
#include "host-startup.inc"
    };
    return bytes;
}
#else
#include "frontend.c"

extern const unsigned char *startup_template(void);
#endif
#include "image.h"
#include "publish.h"

/* The native linker reads snapshots rather than using tcc_open. Match
 * its tracing levels, reporting successful files only at the actual open. */
static void trace_link_file(const char *path,int found) {
    if(tcc_state->verbose==3 || (tcc_state->verbose==2 && found))
        printf("%s %s\n",found?"->":"nf",path);
}

static int link_candidate(const char *path) {
    struct stat st;
    if(stat(path,&st)==0 && !S_ISDIR(st.st_mode)) return 1;
    trace_link_file(path,0);
    return 0;
}

/* Process forced headers through the regular preprocessor. The synthetic
 * file has no parent directory, so quoted paths start at the compiler's
 * working directory and then follow -I and -isystem in their normal order.
 * Its EOF returns to the actual input, preserving its name and line one. */
static void k64_preinclude(void) {
    TCCState *s=tcc_state;
    if(!s->k64_use_headers) return;
    s->k64_use_headers=0;
    if(!s->k64_headers_len) return;
    *s->include_stack_ptr++=file;
    tcc_open_bf(s,"<command-line>",s->k64_headers_len);
    memcpy(file->buffer,s->k64_headers,s->k64_headers_len);
    if(s->do_debug) put_stabs(file->filename,N_BINCL,0,0,0);
}

static void force_header(TCCState *s,const char *path) {
    const char begin[]="#include \"";
    const char end[]="\"\n";
    size_t n=strlen(path);
    if(n>=sizeof(file->filename) || strchr(path,'"') || strchr(path,'\r') || strchr(path,'\n') || path[n-1]=='\\')
        tcc_error("invalid -include path");
    size_t bytes=sizeof(begin)-1+n+sizeof(end)-1;
    if(bytes>KT_OBJECT_LIMIT-s->k64_headers_len) tcc_error("too many -include directives");
    if(s->k64_headers_len+bytes>s->k64_headers_cap) {
        int cap=s->k64_headers_cap?s->k64_headers_cap:128;
        while(cap<s->k64_headers_len+bytes) cap*=2;
        s->k64_headers=tcc_realloc(s->k64_headers,cap);
        s->k64_headers_cap=cap;
    }
    char *dst=s->k64_headers+s->k64_headers_len;
    memcpy(dst,begin,sizeof(begin)-1);
    memcpy(dst+sizeof(begin)-1,path,n);
    memcpy(dst+sizeof(begin)-1+n,end,sizeof(end)-1);
    s->k64_headers_len+=bytes;
}

#include "object.c"
#include "def.c"
#include "module.c"
#include "ldscript.h"
/* Keep the command token short enough for the debugger. The file
 * limit includes full addresses and line endings, independent of how
 * many labels fit. Entries and their hash slots grow together. */
enum { DBG_BYTES=KT_OBJECT_LIMIT, DBG_NAME=80 };
#define DBG_LINE ".k64.line."
typedef struct {
    const char *path;
    unsigned count,bytes,omitted,capacity;
    unsigned *slots;
    struct { char *name; unsigned symbol,line_unit; } *row;
} DebugMap;

static unsigned debug_slot(DebugMap *m,const char *name) {
    unsigned hash=2166136261u,mask=2*m->capacity-1;
    for(const unsigned char *p=(const unsigned char *)name;*p;p++)
        hash=(hash^*p)*16777619u;
    unsigned slot=hash&mask;
    while(m->slots[slot] && strcmp(m->row[m->slots[slot]-1].name,name))
        slot=(slot+1)&mask;
    return slot;
}

static void grow_debug_map(DebugMap *m) {
    m->capacity=m->capacity?2*m->capacity:256;
    m->row=tcc_realloc(m->row,m->capacity*sizeof(*m->row));
    tcc_free(m->slots);
    m->slots=tcc_mallocz(2*m->capacity*sizeof(*m->slots));
    for(unsigned i=0;i<m->count;i++)
        m->slots[debug_slot(m,m->row[i].name)]=i+1;
}

/* KolDbg expressions split tokens at spaces and arithmetic operators. */
static void debug_name(char *dst,const char *p,unsigned cap) {
    while(*p && cap--) {
        unsigned char c=*p++;
        *dst++=((c>='a' && c<='z') || (c>='A' && c<='Z') ||
                (c>='0' && c<='9') || strchr("_$.:",c))?c:'_';
    }
    *dst=0;
}

/* Called at TinyCC's function and statement debug sites. Local NOTYPE
 * labels follow section offsets across -c, archives and partial links. */
static void k64_debug_line(void) {
    if(nocode_wanted || !file || !cur_text_section || file->line_num<=0) return;
    char unit[49],name[DBG_NAME+1];
    debug_name(unit,tcc_basename(file->filename),sizeof(unit)-1);
    snprintf(name,sizeof(name),DBG_LINE "%s:%d",unit,file->line_num);
    put_elf_sym(symtab_section,ind,0,ELF64_ST_INFO(STB_LOCAL,STT_NOTYPE),
                0,cur_text_section->sh_num,name);
}

static int debug_reserved(const char *name) {
    static const char *const names[]={
        "base","entry","size","$","rip","rsp","rflags","rax","rbx","rcx","rdx",
        "rsi","rdi","rbp","r8","r9","r10","r11","r12","r13","r14","r15",
        "al","bl","cl","dl","ah","bh","ch","dh","ax","bx","cx","dx","si","di",
        "bp","sp","eax","ebx","ecx","edx","esi","edi","ebp","esp","eip",NULL
    };
    for(int i=0;names[i];i++) if(!strcmp(name,names[i])) return 1;
    return 0;
}

static void debug_add(DebugMap *m,const char *raw,unsigned index,unsigned line_unit) {
    char name[DBG_NAME+1];
    debug_name(name,raw,DBG_NAME);
    if(!*name) return;
    if(m->count==m->capacity) grow_debug_map(m);
    unsigned slot;
    for(unsigned suffix=2;;suffix++) {
        slot=debug_slot(m,name);
        if(!m->slots[slot]) break;
        /* The function and first statement often share a line. Keep the
         * first stop per translation unit, and retain different units
         * that happen to share the same basename. */
        if(line_unit && m->row[m->slots[slot]-1].line_unit==line_unit) return;
        debug_name(name,raw,DBG_NAME-12);
        sprintf(name+strlen(name),".%u",suffix);
    }
    unsigned length=21+strlen(name); /* 0x, 16 hex digits, space, CRLF */
    if(m->bytes+length>DBG_BYTES) { m->omitted++; return; }
    m->bytes+=length;
    m->row[m->count].name=tcc_strdup(name);
    m->row[m->count].symbol=index;
    m->row[m->count].line_unit=line_unit;
    m->slots[slot]=++m->count;
}

/* Capture user definitions before the implicit runtime is linked. Keep
 * symbol indices until RX/RW layout, GOT and COMMON allocation are final. */
static DebugMap *collect_debug(TCCState *s,const char *path) {
    DebugMap *m=tcc_mallocz(sizeof(*m));
    m->path=path;
    Elf64_Sym *tab=(Elf64_Sym *)symtab_section->data,*sym;
    /* A large data table must not crowd main out of the map. */
    for(int pass=0;pass<4;pass++) {
        char unit[49]="local";
        unsigned owner=1;
        for_each_elem(symtab_section,1,sym,Elf64_Sym) {
            unsigned type=ELF64_ST_TYPE(sym->st_info),part=sym->st_shndx;
            const char *name=native_symbol_name(sym);
            if(type==STT_FILE) {
                owner=1+(sym-tab);
                debug_name(unit,tcc_basename(name),sizeof(unit)-1);
                continue;
            }
            if(!*name || !part || (type!=STT_FUNC && type!=STT_OBJECT && type!=STT_NOTYPE))
                continue;
            if(part!=SHN_COMMON && (part>=s->nb_sections ||
               !(s->sections[part]->sh_flags&SHF_ALLOC) ||
               sym->st_value>=s->sections[part]->data_offset)) continue;
            int local=ELF64_ST_BIND(sym->st_info)==STB_LOCAL;
            int line=local && type==STT_NOTYPE && !strncmp(name,DBG_LINE,sizeof(DBG_LINE)-1);
            if(pass!=(line?3:local?2:type==STT_FUNC?0:1)) continue;
            if(local && !strncmp(name,"L.",2) && name[2]>='0' && name[2]<='9') continue;
            char full[DBG_NAME+1];
            if(line) name+=sizeof(DBG_LINE)-1;
            else if(local || debug_reserved(name)) {
                snprintf(full,sizeof(full),"%s.%s",local?unit:"sym",name);
                name=full;
            }
            debug_add(m,name,sym-tab,line?owner:0);
        }
    }
    tcc_free(m->slots);
    m->slots=NULL;
    return m;
}

static void publish_debug(TCCState *s,const char *path,unsigned char *image,
                          unsigned len,DebugMap *map,const char *tool);
static void publish_link(TCCState *s,const char *path,unsigned char *image,unsigned len,
                         const char *sidecar,unsigned char *data,unsigned bytes);

#ifndef K64_EMBEDDED
#include "run.h"
#endif

/* Explicit CRT0 owns the main adapter even if -lc supplied the default
 * __k64_start as well. TINY leaves the entry to the caller. The original
 * KolibriOS linker looks up start, and K64 also accepts _start. */
static const char *startup_override(void) {
    if(startup_symbol("__k64_crt0")) return "_start";
    if(startup_symbol("__k64_tiny_init")) {
        if(startup_symbol("start")) return "start";
        if(startup_symbol("_start")) return "_start";
    }
    return 0;
}

static void startup_alias(const char *name,int source) {
    Elf64_Sym *tab=(Elf64_Sym *)symtab_section->data;
    if(!source || startup_symbol(name)) tcc_error("invalid startup binding '%s'",name);
    add_elf_sym(symtab_section,tab[source].st_value,tab[source].st_size,
                tab[source].st_info,0,tab[source].st_shndx,name);
}

/* The template calls an ordinary SysV int entry(char *raw_args).
 * Resolve it before import stubs can turn an undefined symbol into code.
 * Assembly labels often have no STT_FUNC annotation. */
static int native_entry(TCCState *s,int run,const char *custom) {
    const char *override=custom || run?0:startup_override();
    const char *name=custom?custom:run?"__k64_run_start":override?override:"__k64_start";
    Elf64_Sym *tab=(Elf64_Sym *)symtab_section->data;
    int index=find_elf_sym(symtab_section,name);
    if(s->nostdlib && !custom && !override) {
        int start=find_elf_sym(symtab_section,"_start");
        if(start && tab[start].st_shndx!=SHN_UNDEF) {
            if(index && tab[index].st_shndx!=SHN_UNDEF)
                tcc_error("ambiguous -nostdlib entry: _start and __k64_start");
            index=start;
            name="_start";
        }
        if(!index || tab[index].st_shndx==SHN_UNDEF)
            tcc_error("-nostdlib requires _start or __k64_start");
    }
    Elf64_Sym *sym=tab+index;
    unsigned part=sym->st_shndx,type=ELF64_ST_TYPE(sym->st_info);
    if(!part || part>=s->nb_sections || (type!=STT_FUNC && type!=STT_NOTYPE) ||
       (s->sections[part]->sh_flags&(SHF_ALLOC|SHF_EXECINSTR))!=(SHF_ALLOC|SHF_EXECINSTR) ||
       sym->st_value>=s->sections[part]->data_offset)
        tcc_error("invalid native entry '%s'",name);
    return index;
}

/* K64APP01 has an RX file image and an initially zeroed RW region.
 * Relocate initialized data at its final RW address before serializing it.
 * Uninitialized sections consume virtual space but no image bytes. */
static unsigned char *native_image(TCCState *s,int mode,DefTable *defs,int run,
                                   const char *custom,unsigned stack_bytes,unsigned *size) {
    int entry=native_entry(s,run,custom);
    NativeArrays arrays;
    native_arrays(s,&arrays);
    if(!custom && !s->nostdlib && !startup_symbol("__k64_tiny_init"))
        link_array_startup(s,entry,&arrays);
    if(startup_symbol("__k64_crt0") && !startup_symbol("exit"))
        startup_alias("exit",startup_symbol("__k64_crt_exit"));
    int tiny=startup_symbol("__k64_tiny_init");
    if(tiny) {
        if(entry==tiny) tcc_error("recursive tiny startup");
        startup_alias("__k64_tiny_target",entry);
        entry=native_entry(s,0,"__k64_tiny_init");
    }
    relocate_common_syms();
    native_boundaries(s,&arrays);
    /* The original libc exports the integer __errno. Resolve references
     * to it at the same BSS offset as the native CRT's errno, including
     * when libc.a supplied the runtime. Leave explicit definitions alone. */
    int alias=find_elf_sym(symtab_section,"__errno");
    int err=find_elf_sym(symtab_section,"errno");
    if(alias && err) {
        ElfW(Sym) *tab=(ElfW(Sym) *)symtab_section->data;
        if(tab[alias].st_shndx==SHN_UNDEF && tab[err].st_shndx!=SHN_UNDEF)
            add_elf_sym(symtab_section,tab[err].st_value,tab[err].st_size,
                        tab[err].st_info,0,tab[err].st_shndx,"__errno");
    }
    NativeImports *m=native_imports(s,defs,0);
    unsigned metadata=m->count ? 40+native_import_bytes(m):stack_bytes?40:0;
    if(metadata>4096) tcc_error("application import table exceeds one page");
    unsigned prefix=(metadata+15)&~15u;
    unsigned long startup=RX_BASE+prefix;
    int stub[6], stub_count=0;
    stub[stub_count++]=add_elf_sym(symtab_section,startup+WORKER_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_worker");
    stub[stub_count++]=add_elf_sym(symtab_section,startup+CALL_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_call");
    stub[stub_count++]=add_elf_sym(symtab_section,startup+CALL6_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_call6");
    stub[stub_count++]=add_elf_sym(symtab_section,startup+GENERATION_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_generation");
    stub[stub_count++]=add_elf_sym(symtab_section,startup+CLIP_READ_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"k64_clip_read");
    if (mode==DRIVER_CMM) stub[stub_count++]=add_elf_sym(symtab_section,startup+CLIP_READ_OFFSET,0,
                ELFW(ST_INFO)(STB_GLOBAL,STT_FUNC),0,SHN_ABS,"cmm_clip_read");
    ElfW(Sym) *sym;
    for_each_elem(symtab_section,1,sym,ElfW(Sym))
        if (sym->st_shndx!=SHN_UNDEF) sym->st_other=STV_HIDDEN;
    build_got_entries(s);
    if(defs->layout && defs->layout->sections && s->has_text_addr) tcc_error("-Ttext conflicts with SECTIONS");
    unsigned places=0;
    LayoutStep *steps=defs->layout?layout_plan(s,defs->layout,&places):NULL;
    size_t rx,rw,copy;
    unsigned header=40;
    unsigned long rx_base=RX_BASE,rw_base=RW_BASE;
    /* The final GOT size is known. Try the compact ABI first. Only
     * relayout unrelocated sections if the program actually outgrows it. */
layout:
    layout_begin(s,defs->layout);
    rx=prefix+STARTUP_BYTES;
    rw=copy=0;
    for (int part=0;part<3;part++) {
        size_t *pos=part?&rw:&rx;
        for(unsigned i=steps?0:1;i<(steps?places:s->nb_sections);i++) {
            Section *sec;
            if(steps) {
                LayoutStep *step=steps+i;
                if(step->part!=part) continue;
                sec=step->section;
                if(!sec) {
                    layout_place(s,defs->layout,step->op,part?rw_base:rx_base,pos);
                    if(rx>KT_OBJECT_LIMIT||rw>SEGMENT_RW_LIMIT) tcc_error("image too large for K64APP01");
                    continue;
                }
            } else {
                sec=s->sections[i];
                if(!(sec->sh_flags&SHF_ALLOC) || array_section_name(sec->sh_type) || layout_part(sec)!=part)
                    continue;
            }
            if ((sec->sh_flags&(SHF_WRITE|SHF_EXECINSTR))==(SHF_WRITE|SHF_EXECINSTR))
                tcc_error("writable executable section '%s'",sec->name);
            size_t align=sec->sh_addralign;
            if (align<16) align=16;
            if (align<s->section_align) align=s->section_align;
            if (align>RX_LIMIT||(align&(align-1))) tcc_error("bad section alignment");
            if(sec==text_section && s->has_text_addr) {
                if(s->text_addr<RX_BASE+rx || s->text_addr>=RX_BASE+RX_LIMIT ||
                   (s->text_addr&(align-1))) tcc_error("invalid K64APP01 text address");
                rx=s->text_addr-RX_BASE;
            }
            *pos=(*pos+align-1)&-align;
            sec->sh_addr=(part?rw_base:rx_base)+*pos;
            *pos+=sec->data_offset;
            if(rx>KT_OBJECT_LIMIT||rw>SEGMENT_RW_LIMIT) tcc_error("image too large for K64APP01");
        }
        if(part==1) copy=rw=native_place_arrays(&arrays,rw_base,rw,s->section_align,SEGMENT_RW_LIMIT);
    }
    rx=(rx+15)&~15UL;
    if(header==40 && (rx+copy>RX_LIMIT || rw>RW_LIMIT)) {
        if(s->has_text_addr) tcc_error("fixed text address requires compact K64APP01");
        header=SEGMENT_HEADER;
        metadata=header+(m->count?native_import_bytes(m):0);
        if(metadata>4096) tcc_error("application import table exceeds one page");
        prefix=(metadata+15)&~15u;
        rx_base=SEGMENT_RX;
        rw_base=SEGMENT_RW;
        ElfW(Sym) *tab=(ElfW(Sym)*)symtab_section->data;
        for(int j=0;j<stub_count;j++)
            tab[stub[j]].st_value+=rx_base+prefix-startup;
        goto layout;
    }
    if(header==SEGMENT_HEADER) rx=(rx+4095)&~4095UL;
    if(rx+copy>KT_OBJECT_LIMIT) tcc_error("initialized data exceeds file image");
    tcc_free(steps);
    layout_finish(s,defs->layout);
    relocate_syms(s,0);
    if (s->nb_errors) tcc_error(NULL);
    ElfW(Sym) *symbols=(ElfW(Sym)*)symtab_section->data;
    if(!entry||symbols[entry].st_value<rx_base||symbols[entry].st_value>=rx_base+rx)
        tcc_error("bad entry point");
    unsigned char *image=tcc_mallocz(rx+copy);
    layout_emit(defs->layout,image,rx);
    if(prefix) {
        memcpy(image,"K64APP01",8);
        write32le(image+8,header);
        write32le(image+12,prefix+40);
        write64le(image+16,1|(m->count?2:0)|(header==SEGMENT_HEADER?4:0)|(stack_bytes?8:0));
        write32le(image+36,stack_bytes);
        if(header==SEGMENT_HEADER) {
            write32le(image+40,rx);
            write32le(image+44,rw);
        }
        if(m->count) {
            write32le(image+24,m->deps);
            write32le(image+28,m->count);
            write32le(image+32,metadata);
            unsigned cursor=header+m->deps*4+m->count*12;
            native_write_imports(m,image,header,&cursor,rx);
            assert(cursor==metadata);
        }
    }
    /* The template's RIP-relative LEA points at the template itself. */
    memcpy(image+prefix,startup_template(),STARTUP_BYTES);
    write64le(image+prefix+24,symbols[entry].st_value);
    write32le(image+prefix+32,rx-prefix);
    /* The segment loader has already initialized globals before entry. */
    write32le(image+prefix+36,header==SEGMENT_HEADER?0:copy);
    for(int i=1;i<s->nb_sections;i++) {
        Section *sec=s->sections[i];
        if(!(sec->sh_flags&SHF_ALLOC)||sec->sh_type==SHT_NOBITS||!sec->data_offset) continue;
        if(sec->reloc) relocate_section(s,sec);
        size_t off=sec->sh_addr>=rw_base?rx+sec->sh_addr-rw_base:sec->sh_addr-rx_base;
        memcpy(image+off,sec->data,sec->data_offset);
    }
    if(s->nb_errors) tcc_error(NULL);
    *size=rx+copy;
    return image;
}

#ifndef K64_EMBEDDED
static int emit_native(TCCState *s,const char *path,int mode,DefTable *defs,char **run_argv,
                       DebugMap *map,const char *custom,unsigned stack_bytes) {
    const char *tool=mode==DRIVER_XDPK?"XDPK":mode==DRIVER_CMM?"C--":mode==DRIVER_LD?"LD":"TCC";
    char *args=run_argv?run_arguments(s,run_argv):NULL;
    unsigned size;
    unsigned char *image=native_image(s,mode,defs,args!=NULL,custom,stack_bytes,&size);
    if(args) return run_native(image,size,args);
    if(map) publish_debug(s,path,image,size,map,tool);
    else publish_link(s,path,image,size,NULL,NULL,0);
    printf("%s: %s (%u bytes)\r\n",tool,path,size);
    return 0;
}

#endif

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
        for(char *q=base;q<end;q++) if(*q>='a' && *q<='z') *q-=32;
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

static void check_outputs(TCCState *s,const char *dest) {
    static char out[4100],input[4100],dep[4100];
    if(dest) canonical(dest,out);
    int has_dep=s->gen_deps && s->deps_outfile;
    if(has_dep) {
        canonical(s->deps_outfile,dep);
        if(dest&&!strcmp(out,dep)) tcc_error("dependency file would replace the output");
    }
    for(int i=0;i<s->nb_target_deps;i++) {
        canonical(s->target_deps[i],input);
        if((dest&&!strcmp(out,input)) || (has_dep&&!strcmp(dep,input)))
            tcc_error("output would replace the input");
    }
}

static void add_input(TCCState *s,const char *path) {
    dynarray_add((void ***)&s->target_deps,&s->nb_target_deps,tcc_strdup(path));
}

/* Tag the next dependency before tccpp appends it. Keep every input in
 * target_deps for collision checks, even if Make will not see its name. */
enum { DEP_INPUT, DEP_HEADER, DEP_SYSTEM };
static void k64_record_header(TCCState *s,int system) {
    if(!s->gen_deps) return;
    int index=s->nb_target_deps;
    if(index>=s->k64_dep_capacity) {
        int old=s->k64_dep_capacity,cap=old?old:16;
        while(cap<=index) cap*=2;
        s->k64_dep_kind=tcc_realloc(s->k64_dep_kind,cap);
        memset(s->k64_dep_kind+old,DEP_INPUT,cap-old);
        s->k64_dep_capacity=cap;
    }
    s->k64_dep_kind[index]=system?DEP_SYSTEM:DEP_HEADER;
}

/* The guest file interface is sequential. Skip in bounded chunks, then
 * read only the requested bytes into their place in the output section. */
static size_t append_binary(Section *sec,const char *path,int skip,int count) {
    struct stat st;
    if(stat(path,&st)<0 || S_ISDIR(st.st_mode)) tcc_error("cannot open '%s'",path);
    if(st.st_size<0 || st.st_size>KT_OBJECT_LIMIT || skip<0 || skip>st.st_size ||
       count < -1 || count>st.st_size-skip) tcc_error("invalid binary range for '%s'",path);
    if(count==-1) count=st.st_size-skip;
    if(sec->data_offset>KT_OBJECT_LIMIT-count) tcc_error("binary section too large");
    if(!count) return 0;
    unsigned char *out=section_ptr_add(sec,count);
    unsigned char discard[4096];
    int fd=open(path,O_RDONLY);
    trace_link_file(path,fd>=0);
    if(fd<0) tcc_error("cannot open '%s'",path);
    for(int left=count;left;) {
        int n=skip?skip:left;
        long got=read(fd,skip?discard:out,n>4096?4096:n);
        if(got<=0) { close(fd); tcc_error("cannot read '%s'",path); }
        if(skip) skip-=got;
        else { left-=got; out+=got; }
    }
    close(fd);
    return count;
}

/* GAS searches the named path and then the -I directories in order.
 * Return an owned path for both .include and .incbin. */
static char *asm_input_name(TCCState *s,const char *path) {
    char *resolved=NULL;
    if(!link_candidate(path) && *path!='/') {
        for(int i=0;i<s->nb_include_paths;i++) {
            const char *dir=s->include_paths[i];
            resolved=tcc_malloc(strlen(dir)+strlen(path)+2);
            strcpy(resolved,dir);
            strcat(resolved,"/");
            strcat(resolved,path);
            if(link_candidate(resolved)) { path=resolved; break; }
            tcc_free(resolved);
            resolved=NULL;
        }
    }
    return resolved?resolved:tcc_strdup(path);
}

static void k64_asm_include(const char *path) {
    TCCState *s=tcc_state;
    if(macro_ptr) tcc_error(".include inside a token replay");
    if(s->include_stack_ptr>=s->include_stack+INCLUDE_STACK_SIZE)
        tcc_error("assembly include nesting too deep");
    char *name=asm_input_name(s,path);
    if(strlen(name)>=sizeof(file->filename)) tcc_error("assembly include name too long");
    for(BufferedFile *parent=file;parent;parent=parent->prev)
        if(!strcmp(parent->filename,name)) tcc_error("recursive assembly include '%s'",name);
    if(!strcmp(name,"-") || tcc_open(s,name)<0) tcc_error("cannot open '%s'",name);
    *s->include_stack_ptr++=file->prev;
    file->k64_asm_include=1;
    k64_record_header(s,0);
    add_input(s,name);
    tcc_free(name);
    tok_flags=TOK_FLAG_BOL|TOK_FLAG_BOF;
    ch=file->buf_ptr[0];
}

static void k64_incbin(const char *path,int offset,int count) {
    TCCState *s=tcc_state;
    Section *sec=cur_text_section;
    if(sec->sh_type==SHT_NOBITS) tcc_error(".incbin requires initialized data");
    char *resolved=asm_input_name(s,path);
    path=resolved;
    add_input(s,path);
    sec->data_offset=ind;
    ind+=append_binary(sec,path,offset,count);
    tcc_free(resolved);
}

/* The same GNU linker script subset as tcc_load_ldscript in 32-bit KTCC.
 * The native target is fixed. TARGET/OUTPUT_FORMAT are metadata only. */
enum { LD_DEPTH=16, LD_FILES=4096, LD_BYTES=1024*1024 };
typedef struct {
    DefTable *defs;
    int relocatable,depth,files;
    size_t bytes;
    char *active[LD_DEPTH];
} LinkInputs;

static int link_extension(const char *ext) {
    return ext && (def_equal(ext,".a") || def_equal(ext,".o") ||
                   def_equal(ext,".def") || def_equal(ext,".ld") ||
                   def_equal(ext,".lds") || def_equal(ext,".so"));
}

static void read_link_file(TCCState *,LinkInputs *,const char *,ArchiveGroup *);

static char *script_path(TCCState *s,const char *parent,const char *name) {
    if(name[0]=='-' && name[1]=='l' && name[2]) return find_library_file(s,name+2);
    int absolute=name[0]=='/' || name[1]==':';
    const char *slash=strrchr(parent,'/');
    for(int i=absolute?-1:-2;i<(absolute?0:s->nb_library_paths);i++) {
        if(i==-2 && !slash) continue;
        const char *dir=i==-2?parent:i==-1?"":s->library_paths[i];
        size_t n=i==-2?(size_t)(slash-parent+1):strlen(dir);
        char *path=tcc_malloc(n+strlen(name)+2);
        memcpy(path,dir,n);
        if(n && path[n-1]!='/') path[n++]='/';
        strcpy(path+n,name);
#ifndef K64_HOST
        /* The guest filesystem does not walk dot components itself. */
        char *full=tcc_malloc(4100);
        canonical(path,full);
        tcc_free(path);
        path=tcc_strdup(full);
        tcc_free(full);
#endif
        if(link_candidate(path)) return path;
        tcc_free(path);
    }
    tcc_error("cannot open '%s' from '%s'",name,parent);
}

static char *script_space(char *p) {
    for(;;) {
        if(*p && (unsigned char)*p<=' ') { p++; continue; }
        if(p[0]!='/' || p[1]!='*') return p;
        p+=2;
        while(*p && !(p[0]=='*' && p[1]=='/')) p++;
        if(!*p) tcc_error("unterminated linker script comment");
        p+=2;
    }
}

static char *script_word(char **cursor) {
    char *p=*cursor,*start=p;
    int quote=*p=='"' || *p=='\'' ? *p : 0;
    if(quote) {
        start=++p;
        while(*p && *p!=quote) p++;
        if(!*p) tcc_error("unterminated linker script string");
    } else {
        while((unsigned char)*p>' ' && !strchr("(),;{}",*p) && !(p[0]=='/' && p[1]=='*')) p++;
    }
    size_t n=p-start;
    if(!n || n>4095) tcc_error("invalid linker script token");
    char *word=tcc_malloc(n+1);
    memcpy(word,start,n);
    word[n]=0;
    *cursor=script_space(p+!!quote);
    return word;
}

static void script_input(TCCState *s,LinkInputs *in,const char *path,const char *name,ArchiveGroup *group) {
    if(++in->files>LD_FILES) tcc_error("too many linker script inputs");
    char *child=script_path(s,path,name);
    /* The dependency list owns the path through the last group pass. */
    dynarray_add((void ***)&s->target_deps,&s->nb_target_deps,child);
    read_link_file(s,in,child,group);
}

static void script_search(TCCState *s,const char *path,const char *dir) {
    if(s->nb_library_paths>=LD_FILES) tcc_error("too many linker search paths");
    const char *slash=strrchr(path,'/');
    size_t n=slash && dir[0]!='/' && dir[1]!=':'?(size_t)(slash-path+1):0;
    char *full=tcc_malloc(n+strlen(dir)+1);
    memcpy(full,path,n);
    strcpy(full+n,dir);
#ifndef K64_HOST
    char *clean=tcc_malloc(4100);
    canonical(full,clean);
    tcc_free(full);
    full=tcc_strdup(*clean?clean:"/");
    tcc_free(clean);
#endif
    dynarray_add((void ***)&s->library_paths,&s->nb_library_paths,full);
}

static char *script_list(TCCState *s,LinkInputs *in,const char *path,char *p,
                         ArchiveGroup *group,int skip,int level) {
    if(*p!='(' || level>=LD_DEPTH) tcc_error("invalid linker script list in '%s'",path);
    p=script_space(p+1);
    while(*p!=')') {
        int quoted=*p=='"' || *p=='\'';
        char *name=script_word(&p);
        if(!quoted && !strcmp(name,"AS_NEEDED")) {
            /* Upstream KTCC parses optional shared libraries but skips loading them. */
            p=script_list(s,in,path,p,group,1,level+1);
        } else if(!skip) {
            script_input(s,in,path,name,group);
        }
        tcc_free(name);
        if(*p==',') p=script_space(p+1);
    }
    return script_space(p+1);
}

static void read_script(TCCState *s,LinkInputs *in,const char *path,char *p,ArchiveGroup *outer) {
    if(in->depth==LD_DEPTH) tcc_error("linker script nesting too deep");
    char *full=tcc_malloc(4100);
    canonical(path,full);
    for(int i=0;i<in->depth;i++)
        if(!strcmp(in->active[i],full)) tcc_error("recursive linker script '%s'",path);
    in->active[in->depth++]=full;
    p=script_space(p);
    if(!*p) tcc_error("empty linker script '%s'",path);
    while(*p) {
        char *cmd=script_word(&p);
        if(!strcmp(cmd,"SECTIONS")) p=script_sections(in->defs,p);
        else if(!strcmp(cmd,"INCLUDE")) {
            char *file=script_word(&p);
            script_input(s,in,path,file,outer);
            tcc_free(file);
        } else if(!strcmp(cmd,"ENTRY") || !strcmp(cmd,"EXTERN") || !strcmp(cmd,"SEARCH_DIR")) {
            if(*p!='(') tcc_error("expected '(' after %s",cmd);
            p=script_space(p+1);
            do {
                char *arg=script_word(&p);
                if(!strcmp(cmd,"SEARCH_DIR")) script_search(s,path,arg);
                else if(!strcmp(cmd,"EXTERN")) linker_symbol(arg,SHN_UNDEF,0);
                else if(!in->defs->command_entry) {
                    if(in->defs->entry) tcc_error("multiple entry points");
                    linker_symbol(arg,SHN_UNDEF,0);
                    in->defs->entry=tcc_strdup(arg);
                }
                tcc_free(arg);
                if(strcmp(cmd,"EXTERN")) break;
                if(*p==',') p=script_space(p+1);
            } while(*p!=')');
            if(*p!=')') tcc_error("expected ')' after %s argument",cmd);
            p=script_space(p+1);
        } else {
            int grouped=!strcmp(cmd,"GROUP");
            int skip=!strcmp(cmd,"OUTPUT_FORMAT") || !strcmp(cmd,"TARGET");
            if(!grouped && !skip && strcmp(cmd,"INPUT"))
                tcc_error("unsupported linker script command '%s'",cmd);
            ArchiveGroup local={0};
            int own=grouped && !outer;
            p=script_list(s,in,path,p,own?&local:outer,skip,0);
            if(own) finish_group(s,&local);
        }
        tcc_free(cmd);
        if(*p==';') p=script_space(p+1);
    }
    --in->depth;
    tcc_free(full);
}

static void read_link_file(TCCState *s,LinkInputs *in,const char *path,ArchiveGroup *group) {
    const char *ext=strrchr(path,'.');
    if(ext && def_equal(ext,".def")) {
        if(s->static_link) tcc_error("-static does not accept module definitions");
        if(in->relocatable) tcc_error("-r does not accept module definitions");
        read_def(in->defs,path);
        return;
    }
    size_t size;
    unsigned char *buf=object_snapshot(path,&size);
    if(buf[0]=='!') {
        merge_archive(s,path,buf,size,group);
        return;
    }
    if(buf[0]==0x7f || (ext && def_equal(ext,".o"))) {
        merge_object(s,path,buf,size);
    } else {
        if(size>LD_BYTES-in->bytes) tcc_error("linker script too large");
        in->bytes+=size;
        for(size_t i=0;i<size;i++)
            if(!buf[i]) tcc_error("invalid linker script '%s'",path);
        buf=tcc_realloc(buf,size+1);
        buf[size]=0;
        read_script(s,in,path,(char *)buf,group);
    }
    tcc_free(buf);
}

static void load_link_file(TCCState *s,DefTable *defs,int relocatable,const char *path,ArchiveGroup *group) {
    LinkInputs inputs={defs,relocatable};
    read_link_file(s,&inputs,path,group);
}

/* The command driver and libtcc both retain the options in effect at
 * each input. The expanded argument budget also bounds deferred -l. */
enum { ARG_COUNT=4096 };
typedef struct {
    char *name;
    int group;
    unsigned short position;
    unsigned char library,language,whole,binary;
} DriverInput;

#ifndef K64_EMBEDDED
/* As in KTCC's tcc_parse_args1(), list files have one argument per
 * line. Embedded spaces and quotes are part of the argument. Expand once
 * so every translation unit sees the same options and list contents. */
enum { LIST_DEPTH=8, LIST_BYTES=256*1024, LIST_COUNT=128 };
typedef struct {
    int argc,nlists;
    int run,operand,program_args,binutils;
    unsigned bytes;
    char **argv,**lists;
    DriverInput *inputs;
    char *active[LIST_DEPTH];
} Arguments;

static void expand_argument(Arguments *args,char *value,int depth) {
    /* A script interpreter can receive "-run -Iinc -Llib -lfoo" as
     * one argument. Parse its option tail once, before looking for the
     * source. Do not split a program argument or a compiler operand. */
    if(depth>=0 && !args->program_args && !args->operand && !args->run &&
       !strncmp(value,"-run",4) && (value[4]==' ' || value[4]=='\t' || value[4]=='-')) {
        char *cursor=value+4,*opt;
        expand_argument(args,"-run",depth);
        while((opt=argument(&cursor))) expand_argument(args,opt,depth);
        return;
    }
    if(value[0]!='@' || !value[1] || depth<0 || args->program_args || args->operand) {
        if(args->argc==ARG_COUNT) tcc_error("too many arguments");
        /* The first input after -run is argv[0]. From there on even @file
         * and -options are literal program arguments, including in a list.
         * A separate compiler option operand isn't an input file. */
        if(depth>=0 && !args->program_args) {
            if(args->operand) args->operand=0;
            else if(value[0]!='-' || !value[1]) args->program_args=args->run;
            else if(args->binutils && !strcmp(value,"--")) args->program_args=1;
            else if(args->binutils && (!strcmp(value,"--output") || !strcmp(value,"--MD") ||
                    !strcmp(value,"-m") || !strcmp(value,"-T") || !strcmp(value,"-Ttext") ||
                    !strcmp(value,"-b") || !strcmp(value,"--format") || !strcmp(value,"-z") ||
                    !strcmp(value,"--script"))) args->operand=1;
            else if(!strcmp(value,"-run")) args->run=1;
            else args->operand=(value[1]&&!value[2]&&strchr("oIDUBLlxue",value[1])) ||
                               !strcmp(value,"-soname") || !strcmp(value,"--soname") ||
                               !strcmp(value,"-T") || !strcmp(value,"--script") ||
                               !strcmp(value,"--entry") || !strcmp(value,"--undefined") ||
                               !strcmp(value,"--defsym") || !strcmp(value,"--Ttext") ||
                               !strcmp(value,"--section-alignment") || !strcmp(value,"--stack") ||
                               !strcmp(value,"-isystem") || !strcmp(value,"-iwithprefix") ||
                               !strcmp(value,"-MF") || !strcmp(value,"-MT") ||
                               !strcmp(value,"-MQ") || !strcmp(value,"-include");
        }
        dynarray_add((void ***)&args->argv,&args->argc,value);
        return;
    }
    char *path=value+1;
    if(depth==LIST_DEPTH) tcc_error("list files nested too deeply");
    if(args->nlists==LIST_COUNT) tcc_error("too many list files");
    static char full[4100];
    canonical(path,full);
    for(int i=0;i<depth;i++)
        if(!strcmp(args->active[i],full)) tcc_error("recursive list file '%s'",path);
    args->active[depth]=tcc_strdup(full);
    dynarray_add((void ***)&args->lists,&args->nlists,path);
    struct stat st;
    if(stat(path,&st)<0 || S_ISDIR(st.st_mode)) tcc_error("cannot open list file '%s'",path);
    if(st.st_size<0 || st.st_size>LIST_BYTES-args->bytes) tcc_error("list files too large");
    unsigned size=st.st_size;
    args->bytes+=size;
    char *data=tcc_malloc(size+1);
    int fd=open(path,O_RDONLY);
    if(fd<0) tcc_error("cannot open list file '%s'",path);
    for(unsigned pos=0;pos<size;) {
        unsigned n=size-pos;
        long got=read(fd,data+pos,n>4096?4096:n);
        if(got<=0) {close(fd);tcc_error("cannot read list file '%s'",path);}
        pos+=got;
    }
    close(fd);
    data[size]=0;
    if(strlen(data)!=size) tcc_error("NUL in list file '%s'",path);
    char *p=data;
    if(size>=3&&!memcmp(p,"\xef\xbb\xbf",3)) p+=3;
    while(*p) {
        char *line=p;
        while(*p&&*p!='\r'&&*p!='\n') p++;
        char *end=p;
        if(*p) p++;
        while(line<end&&(*line==' '||*line=='\t')) line++;
        while(end>line&&(end[-1]==' '||end[-1]=='\t')) end--;
        *end=0;
        if(*line&&*line!=';') expand_argument(args,line,depth+1);
    }
    tcc_free(args->active[depth]);
}

#endif

#define K64_DEP_OPTIONS
#include "outputs.h"

static char *debug_output_path(TCCState *s,const char *dest) {
    char *path=with_suffix(dest,".dbg");
    char *a=tcc_malloc(4100),*b=tcc_malloc(4100);
    if(!strcmp(canonical(dest,a),canonical(path,b)))
        tcc_error("debug file would replace the executable");
    check_outputs(s,path);
    tcc_free(a);
    tcc_free(b);
    return path;
}

static void publish_object(TCCState *s,const char *path,DependencyFile *combined,int last) {
    unsigned size;
    unsigned char *image=object_image(s,&size);
    DependencyFile single={0},*dep=combined?combined:&single;
    if(s->gen_deps) append_dependencies(s,path,dep);
    OutputFile files[2]={{s->deps_outfile,dep->data,NULL,dep->size}};
    publish_files(files,s->gen_deps && last,path,image,size);
    tcc_free(image);
    tcc_free(single.data);
#ifndef K64_EMBEDDED
    printf("TCC: %s (%u bytes)\r\n",path,size);
#endif
}

static void publish_module(TCCState *s,DefTable *defs,const char *path,int write_def) {
    char *module_name=tcc_malloc(4100);
    canonical(path,module_name);
    if(!def_module(module_name)) tcc_error("invalid module path");
    char *defpath=write_def?with_suffix(path,".def"):NULL;
    if(defpath) {
        check_outputs(s,defpath);
        char *other=tcc_malloc(4100);
        if(!strcmp(module_name,canonical(defpath,other)))
            tcc_error("definition file would replace the module");
    }
    CString def={0};
    unsigned char *image=emit_module(s,defs,defpath?&def:NULL,s->soname?s->soname:module_name);
    unsigned size=read32le(image+8);
    publish_link(s,path,image,size,defpath,def.data,def.size);
#ifndef K64_EMBEDDED
    printf("TCC: %s (%u bytes)\r\n",path,size);
#endif
}

static void publish_debug(TCCState *s,const char *path,unsigned char *image,
                          unsigned len,DebugMap *map,const char *tool) {
    Elf64_Sym *tab=(Elf64_Sym *)symtab_section->data;
    unsigned char *buf=tcc_malloc(map->bytes+1);
    unsigned pos=0;
    for(unsigned i=0;i<map->count;i++) {
        unsigned long addr=tab[map->row[i].symbol].st_value;
        pos+=sprintf((char *)buf+pos,"0x%016lX %s\r\n",addr,map->row[i].name);
    }
    assert(pos==map->bytes);
    publish_link(s,path,image,len,map->path,buf,pos);
    if(!tool) return;
    printf("%s: %s (%u symbols)\r\n",tool,map->path,map->count);
    if(map->omitted) printf("%s: KolDbg limit, omitted %u symbols\r\n",tool,map->omitted);
}

#ifndef K64_EMBEDDED
static char *default_output(const char *src,const char *suffix) {
    // Use the original KTCC fallback name for unnamed input.
    return !strcmp(src,"-")?tcc_strdup("a.out"):with_suffix(src,suffix);
}

/* Index each canonical path once instead of calling getcwd for every
 * input/output pair. At most half the slots are occupied. */
enum { BATCH_NEW, BATCH_SOURCE, BATCH_OBJECT, BATCH_DEPENDENCY };
typedef struct { char *name; int kind; } BatchName;

static BatchName *batch_name(BatchName *names,unsigned mask,const char *path) {
    static char key[4100];
    canonical(path,key);
    unsigned hash=0;
    for(const unsigned char *p=(unsigned char *)key;*p;p++) hash=hash*31+*p;
    while(names[hash&mask].name && strcmp(names[hash&mask].name,key)) hash++;
    BatchName *slot=names+(hash&mask);
    if(!slot->name) slot->name=tcc_strdup(key);
    return slot;
}

/* Validate all destinations before the first write. Compact argv in
 * place so later translation units only replay compiler options. */
static void check_batch(TCCState *s,Arguments *args,unsigned count,int scan) {
    unsigned capacity=8;
    while(capacity<2*(3*count+args->nlists)) capacity*=2;
    BatchName *names=tcc_mallocz(capacity*sizeof(*names));
    unsigned mask=capacity-1;
    for(int i=0;i<args->nlists;i++) batch_name(names,mask,args->lists[i])->kind=BATCH_SOURCE;
    for(unsigned i=0;i<count;i++) {
        DriverInput *input=args->inputs+i;
        if(!input->language && link_extension(strrchr(input->name,'.')))
            tcc_error("expected a C source file");
        if(strcmp(input->name,"-")) batch_name(names,mask,input->name)->kind=BATCH_SOURCE;
        args->argv[input->position]=NULL;
    }
    /* A dependency-only batch publishes one combined file after every
       input and all its headers have passed check_outputs(). */
    for(unsigned i=0;!scan && i<count;i++) {
        char *out=default_output(args->inputs[i].name,".o");
        BatchName *slot=batch_name(names,mask,out);
        if(slot->kind==BATCH_SOURCE) tcc_error("output would replace the input");
        if(slot->kind==BATCH_DEPENDENCY) tcc_error("dependency file would replace the output");
        if(slot->kind!=BATCH_NEW) tcc_error("duplicate output '%s'",out);
        slot->kind=BATCH_OBJECT;
        if(s->gen_deps && (!s->deps_outfile || !i)) {
            char *dep=s->deps_outfile?s->deps_outfile:with_suffix(out,".d");
            slot=batch_name(names,mask,dep);
            if(slot->kind==BATCH_SOURCE) tcc_error("output would replace the input");
            if(slot->kind!=BATCH_NEW) tcc_error("dependency file would replace the output");
            slot->kind=BATCH_DEPENDENCY;
            if(!s->deps_outfile) tcc_free(dep);
        }
        tcc_free(out);
    }
    for(unsigned i=0;i<capacity;i++) tcc_free(names[i].name);
    tcc_free(names);
    int n=0;
    for(int i=0;i<args->argc;i++) if(args->argv[i]) args->argv[n++]=args->argv[i];
    args->argv[n]=NULL;
}

static void print_paths(const char *label,char **paths,int count) {
    printf("%s:\r\n",label);
    for(int i=0;i<count;i++) if(paths[i]) printf("  %s\r\n",paths[i]);
}

/* The freestanding compiler's printf supports integer conversions. Keep
 * the original -bench fields and precision without pulling in float I/O. */
static void print_bench(unsigned long start) {
    unsigned long ms=bench_ms()-start;
    if(!ms) ms=1;
    unsigned long rate=(total_bytes+50*ms)/(100*ms);
    printf("%d idents, %d lines, %d bytes, %lu.%03lu s, %lu lines/s, %lu.%lu MB/s\r\n",
           tok_ident-TOK_IDENT,total_lines,total_bytes,ms/1000,ms%1000,
           total_lines*1000UL/ms,rate/10,rate%10);
}

#endif

/* KTCC's C grammar targets C99. Restrict the dialect selector to the
 * modes with real parser switches in this version of TinyCC. */
static void set_dialect(TCCState *s,const char *name) {
    int strict=!strcmp(name,"c99") || !strcmp(name,"c9x");
    if(!strict && strcmp(name,"gnu99") && strcmp(name,"gnu9x"))
        tcc_error("unsupported C standard '%s'",name);
    gnu_ext=tcc_ext=!strict;
    tcc_undefine_symbol(s,"__STRICT_ANSI__");
    if(strict) tcc_define_symbol(s,"__STRICT_ANSI__",NULL);
}

/* Keep the driver and the embedded compiler on the same parser. A
 * separate operand is consumed only for an option that expects one. */
static int compiler_option(TCCState *s,char *arg,char ***cursor) {
    if(!strcmp(arg,"-nostdinc")) s->nostdinc=1;
    else if(!strcmp(arg,"-nostdlib")) s->nostdlib=1;
    /* The original KolibriOS flag requests a file without BSS bytes.
       native_image already reserves SHT_NOBITS without serializing it. */
    else if(!strcmp(arg,"-nobss")) return 1;
    else if(!strcmp(arg,"-P") || !strcmp(arg,"-P0")) s->Pflag=LINE_MACRO_OUTPUT_FORMAT_NONE;
    else if(!strcmp(arg,"-P1")) s->Pflag=LINE_MACRO_OUTPUT_FORMAT_STD;
    else if(!strcmp(arg,"-dM") || !strcmp(arg,"-dD")) s->dflag=arg[2];
    else if(!strcmp(arg,"-C")) s->option_C=1;
    else if(!strcmp(arg,"-w")) s->warn_none=1;
    else if(arg[1]=='v') {
        for(const char *p=arg+1;*p;p++) {
            if(*p!='v') tcc_error("unsupported option '%s'",arg);
            if(s->verbose<3) s->verbose++;
        }
    }
    else if(!strncmp(arg,"-include",8)) {
        char *path=arg[8]?arg+8:*(*cursor)++;
        if(!path || !*path) tcc_error("missing argument for '-include'");
        force_header(s,path);
    }
    else if(!strcmp(arg,"-MD") || !strcmp(arg,"-MMD")) {
        s->gen_deps=1;
        s->k64_user_deps=arg[2]=='M';
    } else if(!strcmp(arg,"-MP")) s->k64_phony=1;
    else if(!strncmp(arg,"-MT",3) || !strncmp(arg,"-MQ",3)) {
        char *value=arg[3]?arg+3:*(*cursor)++;
        if(!value || !*value || strchr(value,'\n') || strchr(value,'\r'))
            tcc_error("invalid target for '%s'",arg);
        char *target=tcc_malloc(strlen(value)+2);
        target[0]=arg[2];
        strcpy(target+1,value);
        dynarray_add((void ***)&s->k64_targets,&s->k64_target_count,target);
    }
    else if(!strcmp(arg,"-fPIC") || !strcmp(arg,"-fpic")) return 1;
    else if(!strncmp(arg,"-std=",5)) set_dialect(s,arg+5);
    else if(arg[1]=='f') {
        if(tcc_set_flag(s,arg+2,1)<0) tcc_error("unsupported option '%s'",arg);
    } else if(arg[1]=='W') {
        if(!strncmp(arg,"-Wl",3)) tcc_error("expected -Wl,<options>");
        if(tcc_set_warning(s,arg+2,1)<0 && s->warn_unsupported)
            tcc_warning("unsupported option '%s'",arg);
    } else if(arg[1]=='O') {
        /* Upstream changes the preprocessor environment only. */
        const char *level=arg+2;
        int enabled=0;
        for(;*level;level++) {
            if(*level<'0' || *level>'9') tcc_error("invalid -O level");
            enabled|=*level!='0';
        }
        tcc_undefine_symbol(s,"__OPTIMIZE__");
        if(enabled) tcc_define_symbol(s,"__OPTIMIZE__",NULL);
    } else {
        int prefix=!strncmp(arg,"-iwithprefix",12);
        int system_dir=!strncmp(arg,"-isystem",8);
        int dep=!strncmp(arg,"-MF",3);
        if(!prefix && !system_dir && !dep && (!arg[1] || !strchr("IDUB",arg[1]))) return 0;
        char *value=arg+(prefix?12:system_dir?8:dep?3:2);
        if(!*value) value=*(*cursor)++;
        if(!value || !*value) tcc_error("missing argument for '%s'",arg);
        if(prefix) {
            char *path=tcc_malloc(strlen(value)+5);
            strcpy(path,"{B}/");
            tcc_add_sysinclude_path(s,strcat(path,value));
            tcc_free(path);
        } else if(system_dir) tcc_add_sysinclude_path(s,value);
        else if(dep) {
            tcc_free(s->deps_outfile);
            s->deps_outfile=tcc_strdup(value);
        } else if(arg[1]=='I') tcc_add_include_path(s,value);
        else if(arg[1]=='B') tcc_set_lib_path(s,value);
        else if(arg[1]=='U') tcc_undefine_symbol(s,value);
        else {
            char *eq=strchr(value,'=');
            if(eq) *eq=0;
            tcc_define_symbol(s,value,eq?eq+1:NULL);
            if(eq) *eq='=';
        }
    }
    return 1;
}

/* Like the original KTCC, list the initial environment before opening
 * the first input. Later #define and #undef directives are printed by
 * tccpp as they occur. In -dM mode there is no ordinary token stream,
 * including for the comment printer. Both streams borrow the same FILE. */
static void preprocess_output(TCCState *s,FILE *out) {
    s->k64_use_headers=1;
    s->output_type=TCC_OUTPUT_PREPROCESS;
    s->ppfp=s->dflag=='M'?NULL:out;
    if(!s->ppfp) s->option_C=0;
    if(s->dflag && !s->dffp) {
        s->dffp=out;
        print_defines();
    }
}

#ifndef K64_EMBEDDED
static int input_language(const char *name) {
    if(!strcmp(name,"none")) return 0;
    if(!strcmp(name,"c")) return TCC_FILETYPE_C;
    if(!strcmp(name,"assembler") || !strcmp(name,"assembler-with-cpp"))
        return TCC_FILETYPE_ASM_PP;
    tcc_error("unsupported language '%s'",name);
    return 0;
}

#endif

/* Linker operands are parsed separately from -W warnings. The original
 * tcc_set_linker also accepts options with one or two dashes and values
 * following '=' or ','. Keep whole-archive state at each input position. */
typedef struct {
    char *pending,*entry;
    DefTable *defs;
    int whole,used,group,serial;
    unsigned stack_bytes;
} LinkOptions;

static unsigned long linker_number(const char *text,unsigned base) {
    const char *p=text;
    if(p[0]=='0' && (p[1]=='x'||p[1]=='X')) { base=16; p+=2; }
    if(!*p) tcc_error("missing linker number");
    unsigned long n=0;
    for(;*p;p++) {
        int ch=*p|32;
        unsigned d=ch>='0'&&ch<='9'?ch-'0':ch>='a'&&ch<='f'?ch-'a'+10:16;
        if(d>=base || n>(~0UL-d)/base) tcc_error("invalid linker number '%s'",text);
        n=n*base+d;
    }
    return n;
}

static void linker_symbol(const char *name,unsigned section,unsigned long value) {
    for(const char *p=name;;p++) {
        if((*p>='a'&&*p<='z')||(*p>='A'&&*p<='Z')||
           (*p>='0'&&*p<='9'&&p!=name)||*p=='_'||*p=='.'||*p=='$') continue;
        if(*p || p==name || p-name>255) tcc_error("invalid linker symbol '%s'",name);
        break;
    }
    add_elf_sym(symtab_section,value,0,ELF64_ST_INFO(STB_GLOBAL,STT_NOTYPE),0,section,name);
}

static void linker_value(TCCState *s,LinkOptions *options,char *val) {
    const char *key=options->pending;
    options->pending=NULL;
    if(!val || !*val || *val=='-') tcc_error("missing argument for linker option '%s'",key);
    if(!strcmp(key,"u") || !strcmp(key,"undefined")) {
        linker_symbol(val,SHN_UNDEF,0);
    } else if(!strcmp(key,"e") || !strcmp(key,"entry")) {
        if(options->entry) tcc_error("multiple entry points");
        options->entry=val;
        linker_symbol(val,SHN_UNDEF,0);
    } else if(!strcmp(key,"defsym")) {
        char *eq=strchr(val,'=');
        if(!eq) tcc_error("--defsym expects name=expression");
        *eq++=0;
        layout_defsym(options->defs,val,eq);
    } else if(!strcmp(key,"soname")) {
        if(s->soname) tcc_error("multiple module names");
        if(strchr(val,'"') || !def_module(val)) tcc_error("invalid module name '%s'",val);
        s->soname=tcc_strdup(val);
    } else if(!strcmp(key,"stack")) {
        unsigned long bytes=linker_number(val,10);
        if(!bytes || bytes>128UL*1024*1024) tcc_error("invalid stack reservation '%s'",val);
        options->stack_bytes=(bytes+4095)&~4095UL;
    } else if(!strcmp(key,"section-alignment")) {
        unsigned long align=linker_number(val,16);
        if(align<16 || align>RX_LIMIT || (align&(align-1)))
            tcc_error("invalid section alignment '%s'",val);
        s->section_align=align;
    } else if(!strcmp(key,"Ttext")) {
        s->text_addr=linker_number(val,16);
        s->has_text_addr=1;
    }
}

static void linker_token(TCCState *s,LinkOptions *options,char *arg) {
    if(options->pending) { linker_value(s,options,arg); return; }
    if(*arg!='-') tcc_error("expected linker option, got '%s'",arg);
    char *key=arg+(arg[1]=='-'?2:1);
    char *val=strchr(key,'=');
    if(val) *val++=0;
    options->used=1;
    if(!val && !strcmp(key,"whole-archive")) options->whole=1;
    else if(!val && !strcmp(key,"no-whole-archive")) options->whole=0;
    else if(!val && !strcmp(key,"start-group")) {
        if(options->group) tcc_error("nested --start-group");
        options->group=++options->serial;
    } else if(!val && !strcmp(key,"end-group")) {
        if(!options->group) tcc_error("unmatched --end-group");
        options->group=0;
    } else if(!val && !strcmp(key,"nostdlib")) s->nostdlib=1;
    else if(!val && !strcmp(key,"static")) s->static_link=1;
    else if(!strcmp(key,"e") || !strcmp(key,"entry") || !strcmp(key,"u") ||
            !strcmp(key,"undefined") || !strcmp(key,"defsym") || !strcmp(key,"soname") ||
            !strcmp(key,"section-alignment") || !strcmp(key,"stack") || !strcmp(key,"Ttext")) {
        options->pending=key;
        if(val) linker_value(s,options,val);
    } else tcc_error("unsupported linker option '%s'",arg);
}

static void linker_list(TCCState *s,LinkOptions *options,const char *arg) {
    char *part=tcc_strdup(arg);
    while(part) {
        char *next=strchr(part,',');
        if(next) *next++=0;
        if(!*part) tcc_error("empty -Wl argument");
        linker_token(s,options,part);
        part=next;
    }
}

static int unresolved(const char *name) {
    int index=find_elf_sym(symtab_section,name);
    return index && ((ElfW(Sym)*)symtab_section->data)[index].st_shndx==SHN_UNDEF;
}

/* Compiling the bundled CRT installs its own parse recovery point.
 * Restore the surrounding library job before any further linker errors. */
static int link_source(TCCState *s,const char *source) {
#ifdef K64_EMBEDDED
    jmp_buf outer;
    memcpy(outer,s->error_jmp_buf,sizeof(outer));
    int rc=core_compile_string(s,source);
    memcpy(s->error_jmp_buf,outer,sizeof(outer));
    s->error_set_jmp_enabled=1;
    return rc;
#else
    return tcc_compile_string(s,source);
#endif
}

static int link_optional(TCCState *s,const char *const *names,const char *source) {
    for(;*names;names++) {
        if(unresolved(*names)) return link_source(s,source);
    }
    return 0;
}

/* TinyCC keeps a single macro stack. Save its boundary and the active
 * binding of each predefined token before applying driver or libtcc
 * options. #undef clears the token table without popping the stack, so
 * just discarding newer definitions cannot undo -U or shadowing. Macro
 * symbols use prev for stack order and next for function parameters.
 * Their otherwise unused prev_tok can hold the original token binding. */
static Sym *target_defines;

static int link_runtime(TCCState *s,const char *entry) {
    /* Treat the embedded CRT like a prebuilt library. Source dialect and
     * code generation switches belong only to the user's inputs. */
    free_defines(target_defines);
    for(Sym *d=target_defines;d;d=d->prev)
        if(d->v>=TOK_IDENT && d->v<tok_ident)
            table_ident[d->v-TOK_IDENT]->sym_define=d->prev_tok;
    gnu_ext=tcc_ext=1;
    s->nocommon=1;
    s->implicit_long=s->char_is_unsigned=s->old_struct_init_code=s->ms_extensions=s->dollars_in_identifiers=0;
    /* Either half may already have been pulled from an explicit libc.a.
     * Only the default C entry needs an adapter that calls main. */
    if(!startup_symbol("__k64_close_streams") && link_source(s,runtime_source)) return 1;
    if(!entry && !startup_override() && !startup_symbol("__k64_start") &&
       link_source(s,crtmain_source)) return 1;
    /* Link optional libc units only when the input has an unresolved
       reference. Keep the formatter out of small C and C-- executables. */
    static const char *const date_symbols[]={"strftime","asctime","asctime_r","ctime","ctime_r",0};
    static const char *const dir_symbols[]={"stat","fstat","utime","access","isatty","getcwd","setcwd","chdir","mkdir","rmdir",
        "opendir","readdir","closedir","telldir","seekdir","rewinddir","strerror","perror",0};
    static const char *const loader_symbols[]={"dlopen","dlclose","dlsym","dlerror",0};
    static const char *const fd_symbols[]={"open","creat","close","dup","read","write","lseek",
        "unlink","truncate","ftruncate","__k64_socket_io",0};
    static const char *const option_symbols[]={"getopt","getopt_long","getopt_long_only","getsubopt",
        "optarg","optind","opterr","optopt","optreset","suboptarg",0};
    if(link_optional(s,loader_symbols,loader_source) ||
       link_optional(s,option_symbols,getopt_source) ||
       link_optional(s,alloc_symbols,alloc_source) ||
       link_optional(s,memmem_symbols,memmem_source) ||
       link_optional(s,strcasestr_symbols,strcasestr_source) ||
       link_optional(s,memscan_symbols,memscan_source) ||
       link_optional(s,bsdmem_symbols,bsdmem_source) ||
       link_optional(s,strcopy_symbols,strcopy_source) ||
       link_optional(s,strcase_symbols,strcase_source) ||
       link_optional(s,strsplit_symbols,strsplit_source) ||
       link_optional(s,locale_symbols,locale_source) ||
       link_optional(s,widetime_symbols,widetime_source) ||
       link_optional(s,wideint_symbols,wideint_source) ||
       link_optional(s,widefloat_symbols,widefloat_source) ||
       link_optional(s,widescan_symbols,widescan_source) ||
       link_optional(s,widectype_symbols,widectype_source) ||
       link_optional(s,widewidth_symbols,widewidth_source) ||
       link_optional(s,wideprint_symbols,wideprint_source) ||
       link_optional(s,widestr_symbols,widestr_source) ||
       link_optional(s,widestdio_symbols,widestdio_source) ||
       link_optional(s,multibyte_symbols,multibyte_source) ||
       ((unresolved("glob") || unresolved("globfree")) && link_source(s,glob_source)) ||
       (unresolved("fnmatch") && link_source(s,fnmatch_source)) ||
       (unresolved("ftw") && link_source(s,ftw_source)) ||
       (unresolved("regcomp") && link_source(s,regcomp_source)) ||
       (unresolved("regexec") && link_source(s,regexec_source)) ||
       (unresolved("regerror") && link_source(s,regerror_source)) ||
       (unresolved("regfree") && link_source(s,regfree_source)) ||
       link_optional(s,dir_symbols,directory_source) ||
       link_optional(s,date_symbols,timefmt_source) ||
       link_optional(s,pipe_symbols,pipe_source) ||
       link_optional(s,shell_symbols,shell_source) ||
       link_optional(s,network_symbols,network_source) ||
       link_optional(s,socket_symbols,socket_source) ||
       link_optional(s,fd_symbols,descriptor_source) ||
       link_optional(s,sdl_symbols,sdl_source) ||
       link_optional(s,math_symbols,math_source) ||
       link_optional(s,gui_symbols,gui_source) ||
       link_optional(s,conversion_symbols,conversion_source)) return 1;
    if(unresolved("alloca")) {
        char *path=tcc_malloc(strlen(s->tcc_lib_path)+sizeof("/LIB/LIBTCC1.A"));
        strcpy(path,s->tcc_lib_path);
        strcat(path,"/LIB/LIBTCC1.A");
        add_input(s,path);
        load_object(s,path,1);
    }
    if(unresolved("setjmp") || unresolved("longjmp")) {
        char *context=tcc_malloc(strlen(s->tcc_lib_path)+sizeof("/LIB/SETJMP.O"));
        strcpy(context,s->tcc_lib_path);
        strcat(context,"/LIB/SETJMP.O");
        add_input(s,context);
        load_object(s,context,0);
    }
    return 0;
}

static void compiler_target(TCCState *s) {
    s->output_type=TCC_OUTPUT_OBJ;
    gnu_ext=tcc_ext=1;
    tcc_undefine_symbol(s,"__STDC_HOSTED__");
    tcc_define_symbol(s,"__STDC_HOSTED__","0");
    tcc_undefine_symbol(s,"__unix__");
    tcc_undefine_symbol(s,"__unix");
    tcc_undefine_symbol(s,"unix");
    tcc_define_symbol(s,"__KOLIBRIOS64__","1");
    tcc_set_lib_path(s,"/KOLIBRIOS/DEVELOP/TCC");
    target_defines=define_stack;
    for(Sym *d=target_defines;d;d=d->prev)
        d->prev_tok=define_find(d->v);
}

#ifndef K64_EMBEDDED
/* Raw resources are placed in the section itself. Stream into its final
 * storage so loading a large font does not require a second copy. */
static void link_binary(const char *path) {
    size_t len=strlen(path);
    if(len>255-8-6) tcc_error("binary symbol name too long");
    char name[256]="_binary_";
    for(size_t i=0;i<len;i++) {
        unsigned char c=path[i];
        name[8+i]=((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9'))?c:'_';
    }
    size_t start=data_section->data_offset;
    size_t size=append_binary(data_section,path,0,-1);
    strcpy(name+8+len,"_start");
    linker_symbol(name,data_section->sh_num,start);
    strcpy(name+8+len,"_end");
    linker_symbol(name,data_section->sh_num,start+size);
    strcpy(name+8+len,"_size");
    linker_symbol(name,SHN_ABS,size);
}

static int compile_job(TCCState *s,Arguments *args,int mode,unsigned unit,
                       unsigned *jobs,DependencyFile *rules) {
    compiler_target(s);
    int cmm=mode==DRIVER_CMM,as_mode=mode==DRIVER_AS,ld_mode=mode==DRIVER_LD;
    char **argv=args->argv,*p,*dest=NULL,**run_argv=NULL;
    DriverInput *files=args->inputs;
    LinkOptions link={0};
    int binary=0,noexecstack=0,scan=0;
    int forced=as_mode?TCC_FILETYPE_ASM:0,stdin_seen=0,operands=0;
    int compile_only=0,preprocess=0,shared=0,merge=0,run=0,debug=0;
    DefTable defs={0};
    link.defs=&defs;
    unsigned count=0,run_position=0;
    /* AS combines all its sources in one ELF64 object. LD always reads
       binary/linker inputs, including names without conventional suffixes.
       Keep argument expansion, output transactions and archive selection
       in the compiler driver, so neither frontend needs a subprocess. */
    if(as_mode) merge=1;
    while((p=*argv++)) {
        if(!operands && !as_mode && !cmm &&
           ((!strncmp(p,"-T",2) && strcmp(p,"-Ttext") && strncmp(p,"-Ttext=",7)) ||
             !strcmp(p,"--script") || !strncmp(p,"--script=",9))) {
            char *path=p[1]=='T'?(p[2]?p+2:*argv++):p[8]?p+9:*argv++;
            if(!path || !*path || *path=='-') tcc_error("missing linker script");
            files[count++]=(DriverInput){.name=path,.language=TCC_FILETYPE_BINARY,
                                         .whole=link.whole,.group=link.group};
            link.used=1;
            continue;
        }
        if((as_mode || ld_mode) && !operands && p[0]=='-' && p[1]) {
            if(!strcmp(p,"--")) { operands=1; continue; }
            if(!strcmp(p,"--version") || !strcmp(p,"-V")) {
                printf("%s (KolibriOS64 KTCC " TCC_VERSION ") x86-64 ELF\r\n",as_mode?"as":"ld");
                return 0;
            }
            if(!strcmp(p,"--help") || !strcmp(p,"-h")) {
                printf(as_mode?"as [--64] [--defsym name=value] [-I dir] [-o object] file...\r\n":
                        "ld [-r|-shared] [-T script] [-b binary|elf64-x86-64] [-e symbol] [-L dir] [-l name] [-o output] object...\r\n");
                return 0;
            }
            if(!strcmp(p,"--output")) p="-o";
            else if(!strncmp(p,"--output=",9)) {
                dest=p+9;
                if(!*dest) tcc_error("missing output path");
                continue;
            } else if(as_mode) {
                if(!strcmp(p,"--64")) continue;
                if(!strcmp(p,"--MD")) {
                    s->gen_deps=1;
                    compiler_option(s,"-MF",&argv);
                    continue;
                }
                if(!strcmp(p,"--fatal-warnings")) p="-Werror";
                else if(!strcmp(p,"--no-warn")) p="-w";
                else if(!strcmp(p,"--defsym") || !strncmp(p,"--defsym=",9)) {
                    linker_token(s,&link,tcc_strdup(p));
                    if(link.pending) linker_value(s,&link,*argv++);
                    continue;
                } else if(p[1]=='I' || p[1]=='D' || p[1]=='U') {
                    forced=TCC_FILETYPE_ASM_PP;
                } else if(p[1]!='o' && strcmp(p,"-w") && strcmp(p,"-v") &&
                          strcmp(p,"-g") && strcmp(p,"-MD") && strncmp(p,"-MF",3))
                    tcc_error("unsupported as option '%s'",p);
            } else if(p[1]=='b' || !strcmp(p,"--format") || !strncmp(p,"--format=",9)) {
                char *fmt=p[1]=='b'?p+2:p+8;
                if(!*fmt) fmt=*argv++;
                else if(p[1]=='-') fmt++;
                if(!fmt || !*fmt) tcc_error("missing ld input format");
                if(!strcmp(fmt,"binary")) binary=1;
                else if(!strcmp(fmt,"elf64-x86-64")) binary=0;
                else tcc_error("unsupported ld input format '%s'",fmt);
                continue;
            } else if(p[1]=='z') {
                char *option=p[2]?p+2:*argv++;
                if(!option || strcmp(option,"noexecstack")) tcc_error("ld expects -z noexecstack");
                noexecstack=1;
                continue;
            } else if(!strcmp(p,"-m") || !strncmp(p,"-melf",5)) {
                char *emulation=p[2]?p+2:*argv++;
                if(!emulation || strcmp(emulation,"elf_x86_64")) tcc_error("ld expects elf_x86_64");
                continue;
            } else if(!strcmp(p,"--relocatable") || !strcmp(p,"-i")) p="-r";
            else if(!strcmp(p,"--shared")) p="-shared";
            else if(!strcmp(p,"--strip-all") || !strcmp(p,"-s")) { debug=0; continue; }
            else if(!strcmp(p,"-Ttext") || !strncmp(p,"-Ttext=",7)) {
                linker_token(s,&link,tcc_strdup(p));
                if(link.pending) linker_value(s,&link,*argv++);
                continue;
            } else if(p[1]!='-' && !strchr("oLl",p[1]) && strcmp(p,"-r") &&
                       strcmp(p,"-e") && strcmp(p,"-u") && strcmp(p,"-g") &&
                       strcmp(p,"-v") && strcmp(p,"-static") && strcmp(p,"-nostdlib") &&
                       strcmp(p,"-shared") && strcmp(p,"-soname"))
                tcc_error("unsupported ld option '%s'",p);
        }
        if(!operands && !cmm && !strncmp(p,"-Wl,",4)) {
            linker_list(s,&link,p+4);
            continue;
        }
        if(link.pending) tcc_error("missing linker argument for '%s'",link.pending);
        if (cmm && (!strncmp(p,"/OPATH=",7) || !strncmp(p,"-OPATH=",7))) {
            dest=p+7;
            if (!*dest) tcc_error("missing /OPATH destination");
        } else if (operands || *p!='-' || (!cmm && !p[1])) {
            if(*p=='-' && !p[1] && stdin_seen++) tcc_error("standard input specified twice");
            /* A -run script cannot name its libraries after the source:
             * those words belong to main(). Put it ahead of the -l
             * requests in its option tail so archive selection can see
             * its undefined symbols. Preserve the earlier link order. */
            unsigned pos=run?run_position:count;
            if(pos<count) memmove(files+pos+1,files+pos,(count-pos)*sizeof(*files));
            count++;
            DriverInput *in=files+pos;
            *in=(DriverInput){.name=p,.position=argv-args->argv-1,.language=forced,
                              .whole=link.whole,.group=link.group,.binary=binary};
            if(run) { run_argv=argv-1; break; }
        } else if(!cmm && ((!strncmp(p,"--",2) && strcmp(p,"--help")) ||
                  !strcmp(p,"-static") || !strcmp(p,"-u") || !strcmp(p,"-e") ||
                  !strncmp(p,"-stack=",7) || !strcmp(p,"-soname") || !strncmp(p,"-soname=",8))) {
            linker_token(s,&link,tcc_strdup(p));
            if(link.pending) linker_value(s,&link,*argv++);
        } else if((!cmm || (p[1] && strchr("IDU",p[1])) || !strcmp(p,"-w") ||
                   !strcmp(p,"-Wall") || !strcmp(p,"-Werror")) && compiler_option(s,p,&argv)) {
            continue;
        } else if(!cmm && p[1]=='x') {
            char *value=p[2]?p+2:*argv++;
            if(!value||!*value) tcc_error("missing argument for '-x'");
            forced=input_language(value);
        } else if(!cmm && (p[1]=='L'||p[1]=='l')) {
            char *value=p[2]?p+2:*argv++;
            if(!value || !*value) tcc_error("missing argument for '%s'",p);
            if(p[1]=='L') {
                dynarray_add((void ***)&s->library_paths,&s->nb_library_paths,tcc_strdup(value));
            } else {
                DriverInput *in=files+count++;
                in->name=value;
                in->library=1;
                in->whole=link.whole;
                in->group=link.group;
            }
        } else if(p[1]=='o') {
            dest=p[2]?p+2:*argv++;
            if(!dest || !*dest) tcc_error("missing argument for '%s'",p);
        } else if(!cmm&&!strcmp(p,"-run")) {
            if(run) tcc_error("duplicate -run");
            run=1;
            run_position=count;
        } else if(!cmm && (!strcmp(p,"-M") || !strcmp(p,"-MM"))) {
            scan=preprocess=s->gen_deps=1;
            s->k64_user_deps=p[2]=='M';
        } else if(!cmm&&!strcmp(p,"-bench")) s->do_bench=1;
        else if(!cmm&&!strcmp(p,"-g")) debug=1;
        else if(!cmm&&!strcmp(p,"-c")) compile_only=1;
        else if(!cmm&&!strcmp(p,"-shared")) shared=1;
        else if(!cmm&&!strcmp(p,"-r")) merge=1;
        else if(!cmm&&!strcmp(p,"-print-search-dirs")) s->print_search_dirs=1;
        else if(!cmm&&!strcmp(p,"-E")) preprocess=1;
        else if(!cmm&&!strcmp(p,"-dumpversion")) {printf(TCC_VERSION "\n");return 0;}
        else if(cmm&&!strcmp(p,"-v")) s->verbose++;
        else if(!strcmp(p,"-h")||!strcmp(p,"--help")) {count=0;break;}
        else tcc_error("unsupported option '%s'",p);
    }
    if(as_mode || ld_mode) {
        if(!count) {
            if(ld_mode) tcc_error("ld: no input files");
            files[count++]=(DriverInput){.name="-",.language=forced};
        }
        if(!dest) dest="a.out";
        if(as_mode) {
            for(unsigned i=0;i<count;i++) files[i].language=forced;
        }
    }
    if(unit) {
        files+=unit;
        count=1;
    }
    if(scan) {
        if(s->dflag || s->option_C) tcc_error("dependency scan conflicts with macro or comment output");
        if(dest && !s->deps_outfile) s->deps_outfile=tcc_strdup(dest);
        dest=NULL;
        compile_only=debug=0;
    }
    if(link.pending) tcc_error("missing linker argument for '%s'",link.pending);
    if(link.group) tcc_error("missing --end-group");
    if(link.used && (compile_only || preprocess)) tcc_error("linker options require a link");
    if(link.stack_bytes && (shared || merge)) tcc_error("-stack requires executable output");
    if(link.entry && (run || shared || merge)) tcc_error("-e requires an executable output");
    if(s->static_link && shared) tcc_error("-static conflicts with -shared");
    if(s->soname && !shared) tcc_error("-soname requires -shared");
    if((s->section_align || s->has_text_addr) && (shared || merge))
        tcc_error("section layout requires a native executable");
    if(s->nb_errors) return 1;
    if(debug && (run || preprocess || shared))
        tcc_error("-g conflicts with -run, -E or -shared");
    if(run) {
        if(!run_argv||!**run_argv) tcc_error("-run requires an input file");
        if(s->nostdlib) tcc_error("-run requires the standard runtime");
        if(compile_only||merge||shared||preprocess||dest||s->gen_deps||s->deps_outfile)
            tcc_error("-run conflicts with file output options");
    }
    if(!cmm) tcc_add_library_path(s,"{B}/LIB");
    if(!s->nostdinc) tcc_add_sysinclude_path(s,"{B}/INCLUDE");
    if(s->normalize_inc_dirs) tcc_normalize_inc_dirs(s);
    if(s->char_is_unsigned) tcc_define_symbol(s,"__CHAR_UNSIGNED__",NULL);
    if(!cmm&&s->verbose&&!unit)
        printf("tcc version " TCC_VERSION " (x86-64 KolibriOS64)\r\n");
    if(s->print_search_dirs||(!cmm&&s->verbose==2&&!count)) {
        printf("install: %s\r\n",s->tcc_lib_path);
        print_paths("include",s->include_paths,s->nb_include_paths);
        print_paths("system include",s->sysinclude_paths,s->nb_sysinclude_paths);
        print_paths("libraries",s->library_paths,s->nb_library_paths);
        return 0;
    }
    if(!count&&!cmm&&s->verbose) return 0;
    if(!count) {
        if(cmm) {
            printf("C-- for KolibriOS64 x86-64\r\ncmm [-I dir] [-D name=value] [-o output] source.c\r\n"
                   "cmm -o /demo.bin /kolibrios/develop/c--/template/t.c\r\n");
            return 0;
        }
        printf("TinyCC " TCC_VERSION " for KolibriOS64 x86-64\r\n"
               "tcc [-I dir] [-D name=value] [-U name] [-o output] file.c|file.o|file.a ...\r\n"
               "tcc [options] -run [options] infile [arguments...]\r\n"
               "tcc \"-run -Iinc -Llib -lfoo\" script.c [arguments...]\r\n"
               "tcc - reads source from stdin (Ctrl+D ends input)\r\n"
               "tcc [-iwithprefix dir] [-Olevel] (sets __OPTIMIZE__ only)\r\n"
               "tcc [-g] [-nobss] [-bench] [-W[no-]warning] file.c\r\n"
               "tcc [-std=c99|gnu99] [-f[no-]flag] [-x c|assembler|none] infile\r\n"
               "tcc -nostdlib file.c (entry: int _start(char *raw_args) or __k64_start)\r\n"
               "tcc main.o [module.def] -L dir -l name -o output\r\n"
               "tcc [-static] [-stack=bytes] [-Wl,options] [-u symbol] [-e entry] files...\r\n"
               "tcc -shared -o module.k64 file.c|file.o ...\r\n"
               "tcc -c [-MD|-MMD] [-MF file.d] file.c ... (one -o for one file)\r\n"
               "tcc -M|-MM [-MP] [-MT target] [-MQ name] [-MF file.d] file.c ...\r\n"
               "tcc -r -o combined.o file.c|file.o|file.a ...\r\n"
               "tcc @args.txt (one argument per line)\r\n"
               "tcc -v (inputs), -vv (opened files), -vvv (also missing candidates)\r\n"
               "tcc [-include file] [-B dir] [-isystem dir] [-nostdinc] -print-search-dirs\r\n"
               "tcc -E [-P|-P1] [-C] [-dM|-dD] [-o file.i] file.c\r\n"
               "tcc -o /hello.bin /kolibrios/develop/tcc/hello.c\r\n");
        return 0;
    }
    if(compile_only && count!=1 && dest) tcc_error("multiple files with -c and -o");
    if(s->leading_underscore && !(compile_only||merge||shared||preprocess))
        tcc_error("-fleading-underscore is incompatible with the native executable ABI");
    if(merge && (compile_only||shared||preprocess)) tcc_error("-r conflicts with -c, -shared or -E");
    if(shared && (compile_only||preprocess)) tcc_error("-shared conflicts with -c or -E");
    if(preprocess && !scan && (count!=1||compile_only||s->gen_deps))
        tcc_error("-E expects one source without -c or -MD");
    if(!preprocess && s->dflag) tcc_error("-dM and -dD require -E");
    if(!preprocess && (s->option_C||s->Pflag)) tcc_error("-C and -P require -E");
    if(!s->gen_deps && (s->deps_outfile || s->k64_phony || s->k64_target_count))
        tcc_error("dependency options require -M, -MM, -MD or -MMD");
    if(cmm && count!=1) tcc_error("expected one C-- source file");
    for(unsigned i=0;i<count;i++) {
        if(files[i].library) {
            if(compile_only || scan) tcc_error("cannot specify libraries with -c or -M");
            if(!i) files[i].name=find_library_file(s,files[i].name);
        }
    }
    if((compile_only || scan) && count>1) {
        check_batch(s,args,count,scan);
        *jobs=count;
        count=1;
    }
    int combined=*jobs>1 && s->deps_outfile;
    if(!dest && !preprocess && !run)
        dest=merge?"a.out":default_output(files[0].name,compile_only?".o":shared?".k64":".bin");
    if(s->gen_deps&&!scan&&!s->deps_outfile) s->deps_outfile=with_suffix(dest,".d");
    defs.entry=link.entry;
    defs.command_entry=link.entry!=NULL;
    for(unsigned i=0;i<count;i++)
        if((!i || !files[i].library) && strcmp(files[i].name,"-")) add_input(s,files[i].name);
    for(int i=0;i<args->nlists;i++) add_input(s,args->lists[i]);
    check_outputs(s,dest);
    char *debug_path=debug && !compile_only && !merge?debug_output_path(s,dest):NULL;
    ArchiveGroup group={0};
    for(unsigned i=0;i<count;i++) {
        if(i && files[i-1].group && files[i].group!=files[i-1].group) finish_group(s,&group);
        /* Earlier scripts can extend the library search path. */
        if(i && files[i].library) {
            files[i].name=find_library_file(s,files[i].name);
            add_input(s,files[i].name);
        }
        if(!cmm&&s->verbose==1) printf("-> %s\r\n",files[i].name);
        if(cmm) {
            if(cmm_compile(s,files[i].name)) return 1;
            continue;
        }
        const char *ext=files[i].language?NULL:strrchr(files[i].name,'.');
        if(files[i].binary) {
            link_binary(files[i].name);
            continue;
        }
        if(ld_mode || files[i].library || files[i].language==TCC_FILETYPE_BINARY || link_extension(ext)) {
            if(compile_only||preprocess) tcc_error("expected a C source file");
            s->alacarte_link=!files[i].whole;
            load_link_file(s,&defs,merge,files[i].name,files[i].group?&group:NULL);
            s->alacarte_link=1;
            if(s->nb_errors) return 1;
            continue;
        }
        int kind=files[i].language;
        if(ext && !strcmp(ext,".S")) kind=TCC_FILETYPE_ASM_PP;
        if(ext && !strcmp(ext,".s")) kind=TCC_FILETYPE_ASM;
        int assembler=kind==TCC_FILETYPE_ASM || kind==TCC_FILETYPE_ASM_PP;
        Sym *before=define_stack;
        parse_flags=0;
        if(assembler) {
            tcc_define_symbol(s,"__ASSEMBLER__",NULL);
            parse_flags=PARSE_FLAG_ASM_FILE;
        }
        char *buf=NULL;
        size_t length=0;
        FILE *stream=NULL;
        if(scan) {
            /* Walk the normal preprocessor without retaining its text. */
            preprocess_output(s,NULL);
        } else if(preprocess) {
            stream=dest?open_memstream(&buf,&length):stdout;
            if(!stream) tcc_error("cannot open preprocessor stream");
            preprocess_output(s,stream);
        }
        if(tcc_open(s,files[i].name)<0) tcc_error("cannot open '%s'",files[i].name);
        if(preprocess) {
            int result=tcc_preprocess(s);
            tcc_close();
            s->ppfp=s->dffp=NULL;
            if(dest && fclose(stream)) tcc_error("cannot finish preprocessor stream");
            if(result || s->nb_errors) return 1;
            if(scan) {
                check_outputs(s,NULL);
                char *target=default_output(tcc_basename(files[i].name),".o");
                append_dependencies(s,target,rules);
                tcc_free(target);
                if(unit+1==*jobs) {
                    const char *path=s->deps_outfile;
                    if(!path || !strcmp(path,"-")) fputs((char *)rules->data,stdout);
                    else if(publish(path,rules->data,rules->size)) tcc_error("cannot save '%s'",path);
                }
                return 0;
            }
            if(dest) {
                check_outputs(s,dest);
                if(length>OBJECT_LIMIT||publish(dest,(unsigned char *)buf,length))
                    tcc_error("cannot save '%s'",dest);
                printf("TCC: %s (%u bytes)\r\n",dest,(unsigned)length);
            }
            return 0;
        }
        k64_debug_lines=debug && !assembler;
        int result=compile_input_unit(s,assembler?kind:TCC_FILETYPE_C,NULL);
        k64_debug_lines=0;
        tcc_close();
        if(assembler) {
            free_defines(before);
            parse_flags=0;
        }
        if(result || s->nb_errors) return 1;
    }
    finish_group(s,&group);
    if((defs.entry || defs.layout) && (run || shared || merge))
        tcc_error("linker script layout requires executable output");
    check_outputs(s,dest);
    if(compile_only||merge) {
        if(noexecstack) new_section(s,".note.GNU-stack",SHT_PROGBITS,0)->sh_addralign=1;
        publish_object(s,dest,combined?rules:NULL,!combined||unit+1==*jobs);
        if(*jobs>1) tcc_free(dest);
        return 0;
    }
    if(shared) {
        publish_module(s,&defs,dest,1);
        return 0;
    }
    DebugMap *map=debug_path?collect_debug(s,debug_path):NULL;
    if(!s->nostdlib && link_runtime(s,defs.entry)) return 1;
    check_outputs(s,dest);
    if(debug_path) check_outputs(s,debug_path);
    int status=emit_native(s,dest,mode,&defs,run_argv,map,defs.entry,link.stack_bytes);
    return status;
}

/* The Pascal translator returns one complete C translation unit. Keep its
 * command-line grammar independent of TinyCC and C-- linker switches. */
#include "xp_frontend.c"

static int compile_xdpk(TCCState *s,char **argv) {
    const char *path=NULL,*dest=NULL;
    int nosmart=0,debug=0,help=0;
    while(*argv) {
        const char *opt=*argv++;
        if(!strcmp(opt,"-h") || !strcmp(opt,"--help")) help=1;
        else if(!strcmp(opt,"-nosmart")) nosmart=1;
        else if(!strcmp(opt,"-g")) debug=1;
        else if(!strcmp(opt,"-o")) {
            if(dest) tcc_error("XDPK: multiple output files");
            dest=*argv++;
            if(!dest || !*dest || *dest=='-') tcc_error("XDPK: missing output path");
        } else if(*opt=='-') tcc_error("XDPK: unsupported option '%s'",opt);
        else if(path || !*opt) tcc_error("XDPK: expected one Pascal source");
        else path=opt;
    }
    if(help || !path) {
        printf("XD Pascal for KolibriOS64 x86-64\r\n"
               "Usage: xdpk <file.pas> [-nosmart] [-g] [-o output]\r\n");
        return !help;
    }
    compiler_target(s);
#ifdef K64_HOST_INCLUDE
    tcc_add_sysinclude_path(s,K64_HOST_INCLUDE);
#else
    tcc_add_sysinclude_path(s,"{B}/INCLUDE");
#endif
    if(!dest) dest=with_suffix(path,".kex");
    add_input(s,path);
    check_outputs(s,dest);
    char *debug_path=debug?debug_output_path(s,dest):NULL;
    /* Keep the source pinned across publication. FAT long names and
     * their 8.3 aliases can identify the same directory entry. */
    int input=open(path,O_RDONLY);
    if(input<0) tcc_error("XDPK: cannot open '%s'",path);
#ifdef K64_HOST
    /* POSIX allows replacement of open paths, including names reached
     * through different symbolic links to the parent directory. */
    struct stat original,out;
    if(fstat(input,&original)) tcc_error("XDPK: cannot inspect '%s'",path);
    for(int i=0;i<=debug;i++) {
        if(!stat(i?debug_path:dest,&out) && out.st_dev==original.st_dev &&
           out.st_ino==original.st_ino) tcc_error("output would replace the input");
    }
#endif
    char *source=xp_translate(s,path,input,nosmart);
    if(!source || !*source) tcc_error("XDPK: empty translation");
#ifdef K64_HOST
    if(emit_xdpk_c) {
        int failed=fputs(source,stdout)==EOF || fflush(stdout);
        tcc_free(source);
        return failed;
    }
#endif
    k64_debug_lines=debug;
    int result=tcc_compile_string(s,source);
    k64_debug_lines=0;
    tcc_free(source);
    if(result || s->nb_errors) return 1;
    DebugMap *map=debug?collect_debug(s,debug_path):NULL;
    if(link_runtime(s,NULL)) return 1;
    /* Translation, preprocessing and runtime linking may add inputs. */
    check_outputs(s,dest);
    if(debug) check_outputs(s,debug_path);
    DefTable defs={0};
    result=emit_native(s,dest,DRIVER_XDPK,&defs,NULL,map,NULL,0);
    close(input);
    return result;
}

int compiler_main(const char *cmd,int mode) {
    TCCState *s=tcc_new();
    Arguments args={.binutils=mode==DRIVER_AS || mode==DRIVER_LD};
    char *cursor=tcc_strdup(cmd?cmd:""),*value;
    while((value=argument(&cursor))) expand_argument(&args,value,mode==DRIVER_CMM || mode==DRIVER_XDPK?-1:0);
    dynarray_add((void ***)&args.argv,&args.argc,NULL);
    if(mode==DRIVER_XDPK) return compile_xdpk(s,args.argv);
    /* argc includes the terminator. Every input consumes at least one
       token, so one allocation covers all -c jobs, even with @lists. */
    args.inputs=tcc_mallocz(args.argc*sizeof(*args.inputs));
    unsigned jobs=1;
    unsigned long start=bench_ms();
    DependencyFile rules={0};
    for(unsigned unit=0;unit<jobs;unit++) {
        /* TinyCC keeps tokens and some symbol state globally. Recreate
           the compiler and replay the options for each separate object. */
        if(unit) {
            tcc_delete(s);
            s=tcc_new();
        }
        int result=compile_job(s,&args,mode,unit,&jobs,&rules);
        if(s->do_bench && unit+1==jobs) print_bench(start);
        if(result) return result;
    }
    tcc_free(args.inputs);
    tcc_free(rules.data);
    return 0;
}
#endif
