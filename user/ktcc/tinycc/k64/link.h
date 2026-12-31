/* Native output for the upstream TinyCC x86-64 driver. Let tccelf.c
 * resolve archives, common symbols, GOT entries and relocations. Only
 * the image layout, syscall entry points and launch protocol are K64. */
#include "image.h"

/* Use the installed compiler's definition parser, import stubs and
 * loader metadata. Retain the original TinyCC ELF link for other inputs. */
enum { OBJECT_LIMIT = 64U << 20 };
static void trace_link_file(const char *path, int found)
{
    if (tcc_state->verbose == 3 || (tcc_state->verbose == 2 && found))
        printf("%s %s\n",found ? "->" : "nf",path);
}
#include "def.h"
#include "arrays.h"
#include "imports.h"
static DefTable definitions;

typedef struct { long status, value; } NativeResult;
extern NativeResult k64_call(long,long,long,long,long);
#define native_call k64_call
#define call(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d)).status
#include "run.h"
#include "publish.h"
#include "outputs.h"

static int native_target(TCCState *s)
{
    return (s->output_type == TCC_OUTPUT_EXE || s->output_type == TCC_OUTPUT_DLL) &&
           !s->nostdlib &&
           s->output_format == TCC_OUTPUT_FORMAT_ELF;
}

static int configure_output(TCCState *s, int type)
{
    /* This revision predates the C11 keyword. Retain the compile-time
     * check, including repeated assertions within the same scope. */
    if (type != TCC_OUTPUT_PREPROCESS)
        tcc_define_symbol(s,"_Static_assert(expr,msg)",
                          "extern char __k64_assertion[1 / !!(expr)]");
    if (!native_target(s) && type != TCC_OUTPUT_MEMORY)
        return tcc_set_output_type(s, type);
    /* Bypass Unix crt1.o and crti.o but retain normal include and library
     * search paths. Use the same static archives as a K64 C client. */
    if (type == TCC_OUTPUT_MEMORY && s->output_type == TCC_OUTPUT_MEMORY && s->outfile)
        tcc_error("-run cannot be combined with -o");
    if (type == TCC_OUTPUT_DLL) {
        if (s->static_link) tcc_error("cannot combine -static and -shared");
        if (!s->outfile) {
            for (int i = 0; i < s->nb_files; ++i) {
                const char *src = s->files[i]+1;
                if (!strncmp(src,"-l",2)) continue;
                s->outfile = with_suffix(!strcmp(src,"-") ? "a" : tcc_basename(src),".k64");
                break;
            }
        }
    } else if (s->soname) tcc_error("-soname requires -shared");
    s->static_link = 1;
    int rc = tcc_set_output_type(s, TCC_OUTPUT_OBJ);
    s->output_type = type;
    return rc;
}

static int link_source(TCCState *s, const char *source)
{
    return tcc_compile_string(s,source);
}

static int needs_symbol(const char *name)
{
    int i = find_elf_sym(symtab_section, name);
    return i && ((Elf64_Sym *)symtab_section->data)[i].st_shndx == SHN_UNDEF;
}

static void link_crt(TCCState *s, const char *entry)
{
    if (!find_elf_sym(symtab_section, entry))
        add_elf_sym(symtab_section, 0, 0, ELF64_ST_INFO(STB_GLOBAL,STT_FUNC),
                    0, SHN_UNDEF, entry);
    /* The original -run tests call math functions without an explicit
     * -lm. Static archive lookup pulls members only when referenced. */
    if (tcc_add_library(s, "m") < 0 || tcc_add_library(s, "c") < 0 || tcc_add_library(s, "tcc1") < 0)
        tcc_error("cannot load the K64 C runtime");
    if (needs_symbol("setjmp") || needs_symbol("longjmp")) {
        if (tcc_add_library_internal(s, "%s/%s", "setjmp.o", 0,
                                     s->library_paths, s->nb_library_paths) < 0)
            tcc_error("cannot load setjmp.o");
    }
    if (needs_symbol("__errno")) {
        int i = find_elf_sym(symtab_section, "errno");
        Elf64_Sym e = ((Elf64_Sym *)symtab_section->data)[i];
        if (i && e.st_shndx != SHN_UNDEF)
            add_elf_sym(symtab_section,e.st_value,e.st_size,e.st_info,0,e.st_shndx,"__errno");
    }
}

/* Resolve FAT aliases before opening any output, including .def and
 * .d files. The normal tcc.c dependency writer runs after publication
 * and cannot roll back the module if a sidecar fails. */
extern int __k64_absolute_path(char *, const char *);
static char *output_path(TCCState *s, const char *name)
{
    char *dest = tcc_malloc(4096), src[4096];
    if (!name || !*name || __k64_absolute_path(dest,name) < 0)
        tcc_error("invalid output path");
    for (int i = 0; i < s->nb_target_deps; i++) {
        if (__k64_absolute_path(src,s->target_deps[i]) >= 0 && !strcasecmp(src,dest))
            tcc_error("output would replace input '%s'",s->target_deps[i]);
    }
    return dest;
}

static void publish_native(TCCState *s, const char *name, unsigned char *data,
                           unsigned bytes, CString *definition)
{
    char *dest = output_path(s,name);
    char *def = definition ? with_suffix(name,".def") : NULL;
    char *side = def ? output_path(s,def) : NULL;
    if (side && !strcasecmp(side,dest))
        tcc_error("definition file would replace the module");
    if (s->gen_deps) {
        if (!s->deps_outfile) s->deps_outfile = with_suffix(name,".d");
        char *dep = output_path(s,s->deps_outfile);
        if (!strcasecmp(dep,dest) || (side && !strcasecmp(dep,side)))
            tcc_error("dependency file would replace output");
        tcc_free(s->deps_outfile);
        s->deps_outfile = dep;
    }
    publish_link(s,dest,data,bytes,side,definition ? definition->data : NULL,
                 definition ? definition->size : 0);
    s->gen_deps = 0;
    tcc_free(side);
    tcc_free(def);
    tcc_free(dest);
}

static int link_module(TCCState *s, const char *name)
{
    char path[4096];
    if (s->has_text_addr) tcc_error("fixed text address is not supported for modules");
    if (!name || __k64_absolute_path(path,name) < 0)
        tcc_error("invalid module path");
    char *module = s->soname ? s->soname : path;
    char *valid = strchr(module,'"') ? NULL : def_module(module);
    if (!valid) tcc_error("invalid module name");
    tcc_free(valid);
    /* K64LIB03 records its own runtime fixups. Resolve all local references
     * like a static final link, without the Unix dynamic symbol table. */
    s->output_type = TCC_OUTPUT_EXE;
    CString definition;
    unsigned char *image = emit_module(s,&definitions,&definition,module);
    publish_native(s,name,image,read32le(image+8),&definition);
    cstr_free(&definition);
    tcc_free(image);
    return 0;
}

static int link_program(TCCState *s, const char *name, char *args)
{
    static const unsigned char startup[] = {
#include "startup.h"
    };
    static const struct { const char *name; int offset; } hooks[] = {
        {"k64_call",CALL_OFFSET}, {"k64_call6",CALL6_OFFSET},
        {"k64_worker",WORKER_OFFSET}, {"k64_generation",GENERATION_OFFSET},
        {"k64_clip_read",CLIP_READ_OFFSET}
    };
    int slots[sizeof(hooks)/sizeof(hooks[0])];
    const char *entry = args ? "__k64_run_start" : "__k64_start";
    if (s->has_text_addr) tcc_error("fixed text address is not supported for native output");
    if (sizeof startup != STARTUP_BYTES) tcc_error("invalid startup template");
    s->output_type = TCC_OUTPUT_EXE;
    link_crt(s, entry);
    int entry_index = startup_symbol(entry);
    if (!entry_index) tcc_error("missing startup '%s'",entry);
    NativeArrays arrays;
    native_arrays(s,&arrays);
    link_array_startup(s,entry_index,&arrays);
    relocate_common_syms();
    native_boundaries(s,&arrays);
    for (int i = 0; i < sizeof(slots)/sizeof(slots[0]); i++)
        slots[i] = add_elf_sym(symtab_section,0,0,ELF64_ST_INFO(STB_GLOBAL,STT_FUNC),
                               0,SHN_ABS,hooks[i].name);
    /* Resolve K64 imports before fixing visibility. Otherwise the ELF
     * linker builds a Unix PLT for these new functions, bypassing the
     * loader-patched K64 stubs on the first call. */
    NativeImports *imports = native_imports(s, &definitions, 0);
    Elf64_Sym *sym;
    for_each_elem(symtab_section,1,sym,Elf64_Sym)
        if (sym->st_shndx != SHN_UNDEF) sym->st_other = STV_HIDDEN;
    build_got_entries(s);

    /* Recompute addresses before applying any relocations if initialized
     * data or BSS outgrows the compact 2 MiB layout. */
    unsigned long code = RX_BASE, data = RW_BASE;
    unsigned header = 40, metadata, prefix;
    unsigned long rx, rw, copy;
    for (;;) {
        metadata = imports->count ? header + native_import_bytes(imports)
                                  : header == SEGMENT_HEADER ? header : 0;
        if (metadata > 4096) tcc_error("application import table exceeds one page");
        prefix = (metadata+15)&~15u;
        rx = prefix + STARTUP_BYTES;
        rw = 0;
        for (int part = 0; part < 3; part++) {
            for (int i = 1; i < s->nb_sections; i++) {
                Section *sec = s->sections[i];
                if (!(sec->sh_flags & SHF_ALLOC) || array_section_name(sec->sh_type)) continue;
                int kind = sec->sh_type == SHT_NOBITS ? 2 : !!(sec->sh_flags & SHF_WRITE);
                if (kind != part) continue;
                if (part && (sec->sh_flags & SHF_EXECINSTR))
                    tcc_error("writable code in '%s'",sec->name);
                unsigned long align = sec->sh_addralign;
                if (align < s->section_align) align = s->section_align;
                if (align < 16) align = 16;
                if (align > RX_LIMIT || (align & (align-1))) tcc_error("bad section alignment");
                unsigned long *pos = part ? &rw : &rx;
                *pos = (*pos+align-1) & -align;
                sec->sh_addr = (part ? data : code) + *pos;
                *pos += sec->data_offset;
                if (rx > (64UL<<20) || rw > SEGMENT_RW_LIMIT) tcc_error("native image too large");
            }
            if (part == 1)
                copy = rw = native_place_arrays(&arrays,data,rw,s->section_align,SEGMENT_RW_LIMIT);
        }
        rx = (rx+15) & ~15UL;
        if (header == SEGMENT_HEADER || (rx+copy <= RX_LIMIT && rw <= RW_LIMIT)) break;
        header = SEGMENT_HEADER;
        code = SEGMENT_RX;
        data = SEGMENT_RW;
    }
    if (header == SEGMENT_HEADER) rx = (rx+4095) & ~4095UL;
    if (rx+copy > (64UL<<20)) tcc_error("native file too large");
    Elf64_Sym *symbols = (Elf64_Sym *)symtab_section->data;
    for (int i = 0; i < sizeof(slots)/sizeof(slots[0]); i++)
        symbols[slots[i]].st_value = code + prefix + hooks[i].offset;
    relocate_syms(s,0);
    if (s->nb_errors) return 1;
    unsigned long start = symbols[find_elf_sym(symtab_section,entry)].st_value;
    if (start < code+prefix+STARTUP_BYTES || start >= code+rx) tcc_error("bad entry point");
    unsigned char *image = tcc_mallocz(rx+copy);
    memcpy(image+prefix,startup,STARTUP_BYTES);
    if (prefix) {
        memcpy(image,"K64APP01",8);
        write32le(image+8,header);
        write32le(image+12,prefix+40);
        write64le(image+16,1 | (imports->count ? 2 : 0) | (header == SEGMENT_HEADER ? 4 : 0));
        if (header == SEGMENT_HEADER) {
            write32le(image+40,rx);
            write32le(image+44,rw);
        }
        if (imports->count) {
            write32le(image+24,imports->deps);
            write32le(image+28,imports->count);
            write32le(image+32,metadata);
            unsigned cursor = header+4*imports->deps+12*imports->count;
            native_write_imports(imports,image,header,&cursor,rx);
            if (cursor != metadata) tcc_error("invalid import metadata size");
        }
    }
    write64le(image+prefix+24,start);
    write32le(image+prefix+32,rx-prefix);
    write32le(image+prefix+36,header == SEGMENT_HEADER ? 0 : copy);
    for (int i = 1; i < s->nb_sections; i++) {
        Section *sec = s->sections[i];
        if (!(sec->sh_flags & SHF_ALLOC) || sec->sh_type == SHT_NOBITS || !sec->data_offset) continue;
        if (sec->reloc) relocate_section(s,sec);
        unsigned long offset = sec->sh_addr >= data ? rx+sec->sh_addr-data : sec->sh_addr-code;
        memcpy(image+offset,sec->data,sec->data_offset);
    }
    int rc = 1;
    if (!s->nb_errors) {
        if (args) rc = run_native(image,rx+copy,args);
        else { publish_native(s,name,image,rx+copy,NULL); rc = 0; }
    }
    tcc_free(image);
    return rc;
}

static int run_program(TCCState *s, int argc, char **argv)
{
    if (s->nostdlib || argc < 1) tcc_error("invalid -run options");
    char *args = run_arguments(s,argv);
    int result = link_program(s,NULL,args);
    tcc_free(args);
    return result;
}
#undef call
#undef native_call
