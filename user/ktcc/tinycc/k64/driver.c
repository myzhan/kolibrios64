/* Compile the same modules as libtcc.c's ONE_SOURCE build. Keep the
 * codegen hook private to the original parser. */
#include "tcc.h"
/* In the upstream lexer the only call uses a cast, while the definition
 * starts with "const". Redirect that call and keep the original parser
 * available for integers, decimal constants and binary extensions. */
static void native_number(const char *);
#define K64_CAST(...) , native_number,
#define K64_NUMBER_PICK(first, parser, ...) parser
#define K64_NUMBER_EXPAND(...) K64_NUMBER_PICK(__VA_ARGS__)
#define parse_number(p) K64_NUMBER_EXPAND(K64_CAST p, parse_number, unused)(p)
#include "tccpp.c"
#undef parse_number
#undef K64_NUMBER_EXPAND
#undef K64_NUMBER_PICK
#undef K64_CAST

/* TinyCC 0.9.26 accumulates at most 64 bits and scales via double,
 * losing low digits and the x87 exponent range. The guest libc rounds
 * hexadecimal mantissas directly to the requested precision. */
static void native_number(const char *p)
{
    if (p[0]!='0' || (p[1]!='x' && p[1]!='X') || !strpbrk(p+2,"pP")) {
        parse_number(p);
        return;
    }
    size_t len = strlen(p);
    if (len > STRING_MAX_SIZE) tcc_error("number too long");
    char *end;
    int suffix = p[len-1];
    if (suffix=='F' || suffix=='f') {
        tok = TOK_CFLOAT;
        tokc.f = strtof(p,&end);
        --len;
    } else if (suffix=='L' || suffix=='l') {
        tok = TOK_CLDOUBLE;
        tokc.ld = strtold(p,&end);
        --len;
    } else {
        tok = TOK_CDOUBLE;
        tokc.d = strtod(p,&end);
    }
    if (end!=p+len) tcc_error("invalid hexadecimal floating constant");
}

/* C99 5.1.2.2.3: falling off the end of main returns zero. TinyCC
 * resolves the explicit returns (rsym) immediately before the epilogue.
 * Emit the zero first so all explicit returns jump over it. Compare
 * the list itself, as many unrelated empty chains also have value 0. */
static void resolve_jump_list(int chain, int returning)
{
    if (returning && (func_vt.t & VT_BTYPE) == VT_INT && !strcmp(funcname, "main")) {
        vpushi(0);
        gv(RC_IRET);
        vpop();
    }
    gsym(chain);
}
/* -fimplicit-long is for old K&R programs that pass addresses in
 * untyped results. Keep the ordinary int type (and explicit int) intact.
 * Only decl0 can introduce an untyped file-scope declaration. The parser
 * calls parse_btype(&btype, ...) there, in function parameter lists and
 * in struct definitions. Leave all other uses and the prototype alone. */
static int implicit_long;
static int parse_btype(CType *, AttributeDef *);
static int legacy_btype(CType *type, AttributeDef *ad, const char *caller)
{
    if (parse_btype(type, ad)) return 1;
    if (!implicit_long || cur_text_section || strcmp(caller, "decl0") ||
        tok < TOK_DEFINE || tok == TOK_ASM1 || tok == TOK_ASM2 || tok == TOK_ASM3)
        return 0;
    type->t = VT_LLONG;
    type->ref = NULL;
    return 1;
}
#define k64_base(t,a) legacy_btype(t,a,__func__)
#define btype_K64_SELECT , k64_base
#define K64_PICK_BASE(arg,fn,...) fn
#define K64_EXPAND_BASE(...) K64_PICK_BASE(__VA_ARGS__)
#define parse_btype(t,a) K64_EXPAND_BASE(t##_K64_SELECT,parse_btype)(t,a)
#define gsym(chain) resolve_jump_list((chain), (void *)&(chain) == &rsym)
#include "aggregate.h"
#undef gsym
#undef parse_btype
#undef K64_EXPAND_BASE
#undef K64_PICK_BASE
#undef btype_K64_SELECT
#undef k64_base

#include "tccelf.c"
#include "x86_64-gen.c"
/* The SDK's thread trampolines issue SYSCALL in inline assembly. This
 * opcode is absent from the upstream fixed instruction table. The parser
 * checks for the end of the instruction after this hook returns. */
static void native_opcode(TCCState *s, int opcode)
{
    if (!strcmp(get_tok_str(opcode, NULL), "syscall")) {
        g(0x0f);
        g(0x05);
    } else {
        asm_opcode(s, opcode);
    }
}
/* Translate the original drawing interrupt after loading the input
 * registers. Preserve tccasm.c's normal token and constraint cleanup. */
#include "draw.h"
#define asm_gen_code(ops, n, out, store, regs, reg) do { \
    asm_gen_code(ops, n, out, store, regs, reg); \
    if (!(store)) native_drawing(ops, n, out, astr1); \
} while (0)
#define asm_opcode native_opcode
#include "tccasm.c"
#undef asm_opcode
#undef asm_gen_code
#include "i386-asm.c"
#undef ONE_SOURCE
/* libtcc creates the function type for implicit calls at the start of
 * each C unit. Its return width must match a later K&R definition. */
static Sym *legacy_symbol(int v, CType *type, int r, int c)
{
    Sym *sym = sym_push(v,type,r,c);
    if (type == &int_type && v == SYM_FIELD && c == FUNC_OLD) {
        sym->a.func_proto = 1;
        if (implicit_long) sym->type.t = VT_LLONG;
    }
    return sym;
}
#define sym_push legacy_symbol
#include "libtcc.c"
#undef sym_push

#include "link.h"

/* TinyCC 0.9.26 aligns e_shoff to four bytes even for ELF64. Move just
 * the final section table, leaving all section offsets intact. */
static int align_table(const char *name)
{
    Elf64_Ehdr eh;
    int rc = -1;
    FILE *f = fopen(name, "r+b");
    if (!f) return -1;
    if (fread(&eh, sizeof eh, 1, f) == 1 && eh.e_shentsize == sizeof(Elf64_Shdr)) {
        if (!(eh.e_shoff & 7)) {
            rc = 0;
        } else if ((eh.e_shoff & 7) == 4) {
            size_t size = sizeof(Elf64_Shdr) * eh.e_shnum;
            void *table = tcc_malloc(size);
            if (!fseek(f, eh.e_shoff, SEEK_SET) && fread(table, 1, size, f) == size &&
                !fseek(f, eh.e_shoff, SEEK_SET) && fwrite("\0\0\0", 1, 4, f) == 4 &&
                fwrite(table, 1, size, f) == size && !fseek(f, 0, SEEK_SET)) {
                eh.e_shoff += 4;
                if (fwrite(&eh, sizeof eh, 1, f) == 1) rc = 0;
            }
            tcc_free(table);
        }
    }
    return fclose(f) ? -1 : rc;
}

static int output_object(TCCState *s, const char *name)
{
    if (native_target(s)) {
        if (s->output_type == TCC_OUTPUT_DLL) return link_module(s,name);
        return link_program(s,name,NULL);
    }
    if (s->output_type != TCC_OUTPUT_OBJ || s->output_format != TCC_OUTPUT_FORMAT_ELF)
        return tcc_output_file(s, name);
    for (int i = 1; i < s->nb_sections; i++) {
        Section *sec = s->sections[i];
        if (sec->sh_type == SHT_SYMTAB || sec->sh_type == SHT_RELA)
            sec->sh_addralign = 8;
        if (sec->sh_type != SHT_RELA) continue;
        if (!sec->sh_info || sec->sh_info >= s->nb_sections ||
            sec->data_offset % sizeof(Elf64_Rela))
            tcc_error("bad relocation table");
        Section *target = s->sections[sec->sh_info];
        /* The old generator emits the displacement in the instruction.
         * ELF64 consumers use only r_addend. Imported objects already
         * have zeroes here, including on the second pass through -r. */
        for (size_t pos = 0; pos < sec->data_offset; pos += sizeof(Elf64_Rela)) {
            Elf64_Rela *r = (Elf64_Rela *)(sec->data + pos);
            int width;
            switch (ELF64_R_TYPE(r->r_info)) {
            case R_X86_64_64:
                width = 8;
                break;
            case R_X86_64_PC32: case R_X86_64_PLT32: case R_X86_64_GOTPCREL:
            case R_X86_64_32: case R_X86_64_32S:
                width = 4;
                break;
            default:
                continue;
            }
            if (!target->data || target->data_offset < width ||
                r->r_offset > target->data_offset - width)
                tcc_error("bad relocation offset");
            unsigned char *p = target->data + r->r_offset;
            r->r_addend += width == 8 ? (long)read64le(p) : (int)read32le(p);
            memset(p, 0, width);
        }
    }
    if (tcc_output_file(s, name)) return -1;
    if (align_table(name)) tcc_error("cannot align ELF64 section headers in '%s'", name);
    return 0;
}

/* Enable only the CLI's run dispatch. Upstream tccrun.c targets a
 * different process ABI, so native execution is handled in link.h. */
#include "options.h"
#define main upstream_main
#define tcc_new native_compiler
#define tcc_add_file add_input
#define tcc_add_library add_native_library
#define TCC_IS_NATIVE
#define tcc_run run_program
#define tcc_set_output_type configure_output
#define tcc_output_file output_object
#include "tcc.c"
