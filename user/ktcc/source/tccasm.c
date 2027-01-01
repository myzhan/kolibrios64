/*
 *  GAS like assembler for TCC
 *
 *  Copyright (c) 2001-2004 Fabrice Bellard
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "tcc.h"
#ifdef CONFIG_TCC_ASM

ST_FUNC int asm_get_local_label_name(TCCState *s1, unsigned int n)
{
    char buf[64];
    TokenSym *ts;

    snprintf(buf, sizeof(buf), "L..%u", n);
    ts = tok_alloc(buf, strlen(buf));
    return ts->tok;
}

ST_FUNC void asm_expr(TCCState *s1, ExprValue *pe);
static int tcc_assemble_internal(TCCState *s1, int do_preprocess);
static Sym sym_dot;

/* We do not use the C expression parser to handle symbols. Maybe the
   C expression parser could be tweaked to do so. */

static void asm_expr_unary(TCCState *s1, ExprValue *pe)
{
    Sym *sym;
    int op, label;
    unsigned long n;
    const char *p;

    switch(tok) {
    case TOK_PPNUM:
        p = tokc.str.data;
        n = strtoul(p, (char **)&p, 0);
        if (*p == 'b' || *p == 'f') {
            /* backward or forward label */
            label = asm_get_local_label_name(s1, n);
            sym = label_find(label);
            if (*p == 'b') {
                /* backward : find the last corresponding defined label */
                if (sym && sym->r == 0)
                    sym = sym->prev_tok;
                if (!sym)
                    tcc_error("local label '%d' not found backward", (int)n);
            } else {
                /* forward */
                if (!sym || sym->r) {
                    /* if the last label is defined, then define a new one */
                    sym = label_push(&s1->asm_labels, label, 0);
                    sym->type.t = VT_STATIC | VT_VOID;
                }
            }
            pe->v = 0;
            pe->sym = sym;
        } else if (*p == '\0') {
            pe->v = n;
            pe->sym = NULL;
        } else {
            tcc_error("invalid number syntax");
        }
        next();
        break;
    case '+':
        next();
        asm_expr_unary(s1, pe);
        break;
    case '-':
    case '~':
        op = tok;
        next();
        asm_expr_unary(s1, pe);
        if (pe->sym)
            tcc_error("invalid operation with label");
        if (op == '-')
            pe->v = -pe->v;
        else
            pe->v = ~pe->v;
        break;
    case TOK_CCHAR:
    case TOK_LCHAR:
	pe->v = tokc.i;
	pe->sym = NULL;
	next();
	break;
    case '(':
        next();
        asm_expr(s1, pe);
        skip(')');
        break;
    case '.':
        pe->v = 0;
        pe->sym = &sym_dot;
        sym_dot.type.t = VT_VOID | VT_STATIC;
        sym_dot.r = cur_text_section->sh_num;
        sym_dot.jnext = ind;
        next();
        break;
    default:
        if (tok >= TOK_IDENT) {

            if (!label_find(tok)) {
                int id = find_elf_sym(symtab_section, get_tok_str(tok, NULL));
                Elf64_Sym *symbols = (Elf64_Sym *)symtab_section->data;
                if (id && symbols[id].st_shndx == SHN_ABS) {
                    pe->v = symbols[id].st_value;
                    pe->sym = NULL;
                    next();
                    break;
                }
            }
            /* label case : if the label was not found, add one */
            sym = label_find(tok);
            if (!sym) {
                sym = label_push(&s1->asm_labels, tok, 0);
                /* NOTE: by default, the symbol is global */
                sym->type.t = VT_VOID;
            }
            if (sym->r == SHN_ABS) {
                /* if absolute symbol, no need to put a symbol value */
                pe->v = sym->jnext;
                pe->sym = NULL;
            } else {
                pe->v = 0;
                pe->sym = sym;
            }
            next();
        } else {
            tcc_error("bad expression syntax [%s]", get_tok_str(tok, &tokc));
        }
        break;
    }
}

static void asm_expr_prod(TCCState *s1, ExprValue *pe)
{
    int op;
    ExprValue e2;

    asm_expr_unary(s1, pe);
    for(;;) {
        op = tok;
        if (op != '*' && op != '/' && op != '%' &&
            op != TOK_SHL && op != TOK_SAR)
            break;
        next();
        asm_expr_unary(s1, &e2);
        if (pe->sym || e2.sym)
            tcc_error("invalid operation with label");
        switch(op) {
        case '*':
            pe->v *= e2.v;
            break;
        case '/':
            if (e2.v == 0) {
            div_error:
                tcc_error("division by zero");
            }
            pe->v /= e2.v;
            break;
        case '%':
            if (e2.v == 0)
                goto div_error;
            pe->v %= e2.v;
            break;
        case TOK_SHL:
            pe->v = e2.v < 64 ? pe->v << e2.v : 0;
            break;
        default:
        case TOK_SAR:
            pe->v = e2.v < 64 ? pe->v >> e2.v : 0;
            break;
        }
    }
}

static void asm_expr_logic(TCCState *s1, ExprValue *pe)
{
    int op;
    ExprValue e2;

    asm_expr_prod(s1, pe);
    for(;;) {
        op = tok;
        if (op != '&' && op != '|' && op != '^')
            break;
        next();
        asm_expr_prod(s1, &e2);
        if (pe->sym || e2.sym)
            tcc_error("invalid operation with label");
        switch(op) {
        case '&':
            pe->v &= e2.v;
            break;
        case '|':
            pe->v |= e2.v;
            break;
        default:
        case '^':
            pe->v ^= e2.v;
            break;
        }
    }
}

static inline void asm_expr_sum(TCCState *s1, ExprValue *pe)
{
    int op;
    ExprValue e2;

    asm_expr_logic(s1, pe);
    for(;;) {
        op = tok;
        if (op != '+' && op != '-')
            break;
        next();
        asm_expr_logic(s1, &e2);
        if (op == '+') {
            if (pe->sym != NULL && e2.sym != NULL)
                goto cannot_relocate;
            pe->v += e2.v;
            if (pe->sym == NULL && e2.sym != NULL)
                pe->sym = e2.sym;
        } else {
            pe->v -= e2.v;
            /* NOTE: we are less powerful than gas in that case
               because we store only one symbol in the expression */
            if (!pe->sym && !e2.sym) {
                /* OK */
            } else if (pe->sym && !e2.sym) {
                /* OK */
            } else if (pe->sym && e2.sym) {
                if (pe->sym == e2.sym) {
                    /* OK */
                } else if (pe->sym->r == e2.sym->r && pe->sym->r != 0) {
                    /* we also accept defined symbols in the same section */
                    pe->v += pe->sym->jnext - e2.sym->jnext;
                } else {
                    goto cannot_relocate;
                }
                pe->sym = NULL; /* same symbols can be subtracted to NULL */
            } else {
            cannot_relocate:
                tcc_error("invalid operation with label");
            }
        }
    }
}

ST_FUNC void asm_expr(TCCState *s1, ExprValue *pe)
{
    asm_expr_sum(s1, pe);
    while (tok == TOK_EQ || tok == TOK_NE || tok == TOK_LT ||
           tok == TOK_LE || tok == TOK_GT || tok == TOK_GE) {
        ExprValue rhs;
        int op = tok;
        next();
        asm_expr_sum(s1, &rhs);
        if (pe->sym || rhs.sym)
            tcc_error("expected absolute operands for comparison");
        int64_t a = pe->v, b = rhs.v;
        /* GNU as produces all bits set for true. */
        pe->v = -(op == TOK_EQ ? a == b : op == TOK_NE ? a != b :
                  op == TOK_LT ? a < b : op == TOK_GT ? a > b :
                  op == TOK_LE ? a <= b : a >= b);
    }
}

ST_FUNC int asm_int_expr(TCCState *s1)
{
    ExprValue e;
    asm_expr(s1, &e);
    if (e.sym)
        expect("constant");
    return e.v;
}

/* NOTE: the same name space as C labels is used to avoid using too
   much memory when storing labels in TokenStrings */
static void asm_new_label1(TCCState *s1, int label, int is_local,
                           int sh_num, long value)
{
    Sym *sym;

    sym = label_find(label);
    if (sym) {
        if (sym->r) {
            /* the label is already defined */
            if (!is_local) {
                tcc_error("assembler label '%s' already defined",
                      get_tok_str(label, NULL));
            } else {
                /* redefinition of local labels is possible */
                goto new_label;
            }
        }
    } else {
    new_label:
        sym = label_push(&s1->asm_labels, label, 0);
        sym->type.t = VT_STATIC | VT_VOID;
    }
    sym->r = sh_num;
    sym->jnext = value;
}

static void asm_new_label(TCCState *s1, int label, int is_local)
{
    asm_new_label1(s1, label, is_local, cur_text_section->sh_num, ind);
}

/* Subsection zero stays in the real output section. Keep the other
   contributions private until all fragments of the unit have been seen.
   Use the gap between the largest possible ELF index and SHN_LORESERVE
   in the in-memory LinkSymbol. No temporary section gets an ELF header. */
#define ASM_PART_BASE 0x40000000U
typedef struct AsmPart {
    struct AsmPart *next, *first, *last;
    Section *parent;
    unsigned number, align, fill;
    unsigned long limit, base;
    Section rel, code;
} AsmPart;

static AsmPart *asm_part(TCCState *s, unsigned index)
{
    unsigned i = index - ASM_PART_BASE;
    return i < (unsigned)s->asm_part_count ? s->asm_parts[i] : NULL;
}

static Section *asm_label_section(TCCState *s, unsigned index)
{
    AsmPart *p = asm_part(s, index);
    return p ? &p->code : s->sections[index];
}

static Section *asm_resume(TCCState *s, Section *sec)
{
    AsmPart *p = asm_part(s, sec->sh_num);
    return p ? &p->first->last->code : sec;
}

static AsmPart *asm_insert_part(TCCState *s, AsmPart **slot, Section *sec, unsigned number)
{
    AsmPart *p;
    if (s->asm_part_count >= KT_OBJECT_LIMIT / sizeof(AsmPart))
        tcc_error("too many assembly fragments");
    p = tcc_mallocz(sizeof(*p) + strlen(sec->name));
    p->code.sh_num = ASM_PART_BASE + s->asm_part_count;
    dynarray_add((void ***)&s->asm_parts, &s->asm_part_count, p);
    p->next = *slot;
    *slot = p;
    p->parent = sec;
    p->first = p->last = p;
    p->number = number;
    p->align = p->code.sh_addralign = 1;
    p->code.sh_flags = sec->sh_flags;
    p->code.sh_type = sec->sh_type;
    p->code.sh_entsize = sec->sh_entsize;
    p->code.reloc = &p->rel;
    strcpy(p->code.name, sec->name);
    return p;
}

static Section *asm_numbered(TCCState *s, Section *sec, uint64_t number)
{
    AsmPart *p = asm_part(s, sec->sh_num);
    AsmPart **slot = &s->asm_order;
    if (number > 8192)
        tcc_error("invalid subsection number");
    if (p)
        sec = p->parent;
    if (!number)
        return sec;
    while ((p = *slot) != NULL && p->number <= number) {
        if (p->parent == sec && p->number == number)
            return &p->last->code;
        slot = &p->last->next;
    }
    return &asm_insert_part(s, slot, sec, number)->code;
}

static void asm_clear_parts(TCCState *s)
{
    int i;
    for (i = 0; i < s->asm_part_count; ++i) {
        AsmPart *p = s->asm_parts[i];
        tcc_free(p->code.data);
        tcc_free(p->rel.data);
    }
    dynarray_reset(&s->asm_parts, &s->asm_part_count);
    s->asm_order = NULL;
    s->asm_previous = NULL;
}

static int asm_finish_parts(TCCState *s)
{
    AsmPart *p;
    Elf64_Sym *symbols, *sym;
    unsigned i;
    if (!s->asm_order)
        return 0;
    symbols = (Elf64_Sym *)symtab_section->data;
    for (p = s->asm_order; p; p = p->next) {
        Section *dst = p->parent;
        unsigned long size = p->code.data_offset;
        unsigned long pad = -dst->data_offset & (p->align - 1);
        Elf64_Rela *rel = (Elf64_Rela *)p->rel.data;
        if (p->limit && pad > p->limit)
            pad = 0;
        if (dst->data_offset > KT_OBJECT_LIMIT || pad > KT_OBJECT_LIMIT - dst->data_offset ||
            size > KT_OBJECT_LIMIT - dst->data_offset - pad) {
            tcc_error_noabort("combined assembly section too large");
            return -1;
        }
        if (dst->sh_addralign < p->align)
            dst->sh_addralign = p->align;
        p->base = dst->data_offset + pad;
        if (dst->sh_type == SHT_NOBITS) {
            dst->data_offset += pad + size;
        } else {
            if (pad)
                memset(section_ptr_add(dst, pad), p->fill, pad);
            if (size)
                memcpy(section_ptr_add(dst, size), p->code.data, size);
        }
        for (i = 0; i < p->rel.data_offset / sizeof(*rel); ++i, ++rel) {
            unsigned id = ELF64_R_SYM(rel->r_info);
            long add = rel->r_addend;
            /* A .quad . relocation uses a zero-valued section symbol. */
            if (ELF64_ST_TYPE(symbols[id].st_info) == STT_SECTION &&
                symbols[id].st_shndx == p->code.sh_num)
                add += p->base;
            put_elf_reloca(symtab_section, dst, p->base + rel->r_offset,
                           ELF64_R_TYPE(rel->r_info), id, add);
        }
    }
    for (i = 1; i < symtab_section->data_offset / sizeof(*symbols); ++i) {
        sym = symbols + i;
        p = asm_part(s, sym->st_shndx);
        if (p) {
            sym->st_shndx = p->parent->sh_num;
            if (ELF64_ST_TYPE(sym->st_info) != STT_SECTION)
                sym->st_value += p->base;
        }
    }
    if (cur_text_section && (p = asm_part(s, cur_text_section->sh_num)) != NULL) {
        cur_text_section = p->parent;
        ind = cur_text_section->data_offset;
    }
    asm_clear_parts(s);
    return 0;
}

static void asm_free_labels(TCCState *st)
{
    Sym *s, *s1;
    Section *sec;

    for(s = st->asm_labels; s != NULL; s = s1) {
        s1 = s->prev;
        /* define symbol value in object file */
        if (s->r == SHN_COMMON) {
            k64_put_common(s, s->jnext, s->asm_size);
        } else if (s->r) {
            if (s->r == SHN_ABS)
                sec = SECTION_ABS;
            else
                sec = asm_label_section(st, s->r);
            put_extern_sym2(s, sec, s->jnext, s->asm_size, 0);
            Elf64_Sym *es = (Elf64_Sym *)symtab_section->data + s->c;
            int type = s->type.t & VT_BTYPE;
            es->st_info = ELF64_ST_INFO((s->type.t & VT_STATIC) ? STB_LOCAL :
                       (s->type.t & VT_WEAK) ? STB_WEAK : STB_GLOBAL,
                       type == VT_FUNC ? STT_FUNC : type == VT_VOID ? STT_NOTYPE : STT_OBJECT);
            es->st_other = (s->type.t & VT_VIS_MASK) >> VT_VIS_SHIFT;
        }
        /* remove label */
        table_ident[s->v - TOK_IDENT]->sym_label = NULL;
        sym_free(s);
    }
    st->asm_labels = NULL;
}

static void use_section1(TCCState *s1, Section *sec)
{
    cur_text_section->data_offset = ind;
    cur_text_section = sec;
    ind = cur_text_section->data_offset;
}

/* ELF64 section selection for GNU assembly. Each stack level remembers
   both destinations so .previous keeps working after a nested .popsection. */
static void asm_switch(TCCState *s, Section *target)
{
    s->asm_previous = cur_text_section;
    use_section1(s, asm_resume(s, target));
}

static uint64_t asm_constant(TCCState *s)
{
    ExprValue e;
    asm_expr(s, &e);
    if (e.sym)
        expect("absolute expression");
    return e.v;
}

static int asm_section_family(const char *name, const char *prefix)
{
    size_t n = strlen(prefix);
    return !strncmp(name, prefix, n) && (!name[n] || name[n] == '.');
}

static int asm_section_flags(const char *p)
{
    int flags = 0;
    for (; *p; p++) {
        switch (*p) {
        case 'a': flags |= SHF_ALLOC; break;
        case 'w': flags |= SHF_WRITE; break;
        case 'x': flags |= SHF_EXECINSTR; break;
        case 'M': flags |= SHF_MERGE; break;
        case 'S': flags |= SHF_STRINGS; break;
        case 'R': flags |= 0x200000; break; /* SHF_GNU_RETAIN */
        default: tcc_error("unsupported ELF section flag '%c'", *p);
        }
    }
    if ((flags & SHF_STRINGS) && !(flags & SHF_MERGE))
        tcc_error("ELF string section requires merge flag");
    return flags;
}

static void asm_section(TCCState *s, int push)
{
    Section *sec = NULL;
    int i, type = SHT_PROGBITS, flags = SHF_ALLOC, entsize = 0;
    char name[241];
    size_t used = 0;
    uint64_t number = 0;
    next();
    while (tok != TOK_LINEFEED && tok != ';' && tok != TOK_EOF && tok != ',') {
        const char *part = tok == TOK_STR ? tokc.str.data : get_tok_str(tok, NULL);
        size_t n = strlen(part);
        if ((tok == TOK_STR && tokc.str.size != n+1) || n >= sizeof(name)-used)
            tcc_error("invalid ELF section name");
        memcpy(name+used, part, n);
        used += n;
        next();
    }
    if (!used)
        expect("section name");
    name[used] = 0;
    for (i = 1; i < s->nb_sections; ++i) {
        if (!strcmp(name, s->sections[i]->name)) {
            sec = s->sections[i];
            break;
        }
    }
    if (sec) {
        type = sec->sh_type;
        flags = sec->sh_flags;
        entsize = sec->sh_entsize;
        if (type != SHT_PROGBITS && type != SHT_NOBITS && type != SHT_INIT_ARRAY &&
            type != SHT_FINI_ARRAY && type != SHT_PREINIT_ARRAY)
            tcc_error("reserved ELF section '%s'", name);
    } else if (asm_section_family(name, ".text")) {
        flags |= SHF_EXECINSTR;
    } else if (asm_section_family(name, ".data")) {
        flags |= SHF_WRITE;
    } else if (asm_section_family(name, ".bss")) {
        flags |= SHF_WRITE;
        type = SHT_NOBITS;
    } else if (asm_section_family(name, ".init_array") ||
               asm_section_family(name, ".fini_array") ||
               asm_section_family(name, ".preinit_array")) {
        flags |= SHF_WRITE;
        type = name[1] == 'i' ? SHT_INIT_ARRAY :
               name[1] == 'f' ? SHT_FINI_ARRAY : SHT_PREINIT_ARRAY;
    } else if (!strcmp(name, ".note.GNU-stack") || !strcmp(name, ".comment") ||
               !strncmp(name, ".debug_", 7)) {
        flags = 0;
    }
    if (tok == ',') {
        next();
        if (push && tok != TOK_STR) {
            number = asm_constant(s);
            if (tok != ',')
                goto attributes_done;
            next();
        }
        if (tok != TOK_STR || strlen(tokc.str.data)+1 != tokc.str.size)
            expect("ELF section flags");
        flags = asm_section_flags(tokc.str.data);
        next();
        if (tok == ',') {
            const char *kind;
            next();
            if (tok == '@' || tok == '%')
                next();
            kind = tok == TOK_STR ? tokc.str.data : get_tok_str(tok, NULL);
            if (!strcmp(kind, "progbits")) type = SHT_PROGBITS;
            else if (!strcmp(kind, "nobits")) type = SHT_NOBITS;
            else if (!strcmp(kind, "init_array")) type = SHT_INIT_ARRAY;
            else if (!strcmp(kind, "fini_array")) type = SHT_FINI_ARRAY;
            else if (!strcmp(kind, "preinit_array")) type = SHT_PREINIT_ARRAY;
            else tcc_error("unsupported ELF section type '%s'", kind);
            next();
        }
        if (flags & SHF_MERGE) {
            uint64_t width;
            skip(',');
            width = asm_constant(s);
            if (!width || width > KT_OBJECT_LIMIT || type != SHT_PROGBITS)
                tcc_error("invalid ELF merge entry size");
            entsize = width;
        }
    }
attributes_done:
    if (type == SHT_NOBITS && (!(flags & SHF_WRITE) || (flags & SHF_EXECINSTR)))
        tcc_error("invalid NOBITS section flags");
    if (type == SHT_INIT_ARRAY || type == SHT_FINI_ARRAY || type == SHT_PREINIT_ARRAY) {
        if (flags != (SHF_ALLOC | SHF_WRITE))
            tcc_error("invalid ELF callback section flags");
        entsize = 8;
    }
    if (sec) {
        if (sec->sh_type != type || sec->sh_flags != flags || sec->sh_entsize != entsize)
            tcc_error("conflicting ELF section attributes for '%s'", name);
    } else {
        sec = new_section(s, name, type, flags);
        sec->sh_entsize = entsize;
        sec->sh_addralign = (type == SHT_PROGBITS || type == SHT_NOBITS) ? 1 : 8;
    }
    if (push) {
        unsigned depth = s->asm_section_depth;
        if (depth >= sizeof(s->asm_sections)/sizeof(s->asm_sections[0]))
            tcc_error("assembly section stack full");
        s->asm_sections[depth].current = cur_text_section;
        s->asm_sections[depth].previous = s->asm_previous;
        s->asm_section_depth++;
    }
    asm_switch(s, asm_numbered(s, sec, number));
}

static void asm_pad(TCCState *s, int mode)
{
    Section *sec = cur_text_section;
    AsmPart *part = asm_part(s, sec->sh_num);
    uint64_t n, size, limit = 0;
    int value = 0;
    int align = mode == TOK_ASMDIR_align || mode == TOK_ASMDIR_p2align || mode == TOK_ASMDIR_balign;
    if (align && (sec->sh_flags & SHF_EXECINSTR))
        value = 0x90;
    next();
    n = asm_constant(s);
    if (mode == TOK_ASMDIR_p2align) {
        if (n > 30)
            tcc_error("invalid p2align, must be between 0 and 30");
        n = 1UL << n;
    }
    if (align) {
        if (!n)
            n = 1;
        if (n > KT_OBJECT_LIMIT || (n & (n-1)))
            tcc_error("alignment must be a positive power of two");
        size = (-((uint64_t)ind)) & (n-1);
    } else if (mode == TOK_ASMDIR_org) {
        if (part)
            tcc_error(".org in numbered subsection");
        if (n < ind)
            tcc_error("attempt to .org backwards");
        size = n-ind;
    } else {
        size = n;
    }
    if (tok == ',') {
        next();
        if (tok != ',')
            value = (unsigned char)asm_constant(s);
        if (align && tok == ',') {
            next();
            limit = asm_constant(s);
            if ((int64_t)limit < 0)
                tcc_error("negative alignment limit");
        }
    }
    if (align && part && n > 1) {
        /* The final cursor includes all lower numbered subsections, even
           those that appear later in the input. Defer this alignment. */
        AsmPart *tail;
        if (sec->sh_type == SHT_NOBITS && value)
            tcc_error("nonzero fill in NOBITS section");
        tail = asm_insert_part(s, &part->next, part->parent, part->number);
        tail->first = part->first;
        part->first->last = tail;
        tail->align = n;
        tail->limit = limit;
        tail->fill = value;
        use_section1(s, &tail->code);
        return;
    }
    if (align && sec->sh_addralign < n)
        sec->sh_addralign = n;
    if (!size || (limit && size > limit))
        return;
    if ((unsigned)ind > KT_OBJECT_LIMIT || size > KT_OBJECT_LIMIT - ind)
        tcc_error("assembly padding too large");
    if (sec->sh_type == SHT_NOBITS) {
        if (value)
            tcc_error("nonzero fill in NOBITS section");
    } else {
        sec->data_offset = ind;
        memset(section_ptr_add(sec, size), value, size);
    }
    ind += size;
}

static void asm_leb128(TCCState *s, int sign)
{
    if (cur_text_section->sh_type == SHT_NOBITS)
        tcc_error("LEB128 requires initialized storage");
    do {
        uint64_t value;
        int more;
        next();
        value = asm_constant(s);
        do {
            unsigned byte = value & 127;
            if (sign) {
                value = (int64_t)value >> 7;
                more = value != ((byte & 64) ? (uint64_t)-1 : 0);
            } else {
                value >>= 7;
                more = value != 0;
            }
            g(byte | (more ? 128 : 0));
        } while (more);
    } while (tok == ',');
}

static void asm_fill(TCCState *s)
{
    Section *sec = cur_text_section;
    AsmPart *part = asm_part(s, sec->sh_num);
    uint64_t count, width = 1;
    uint32_t value = 0;
    unsigned i, bytes;
    uint8_t *dst;
    next();
    count = asm_constant(s);
    if (tok == ',') {
        next();
        width = asm_constant(s);
        if ((int64_t)width < 0)
            tcc_error("negative assembly fill width");
        if (width > 8)
            width = 8;
        if (tok == ',') {
            next();
            value = asm_constant(s);
        }
    }
    if (!width || !count)
        return;
    if ((unsigned)ind > KT_OBJECT_LIMIT || count > (KT_OBJECT_LIMIT-ind)/width)
        tcc_error("assembly fill too large");
    bytes = count * width;
    /* GNU as uses the low 32 bits even when a field is eight bytes. */
    if (width < 4)
        value &= (1u << (width*8))-1;
    if (sec->sh_type == SHT_NOBITS) {
        if (value)
            tcc_error("nonzero fill in NOBITS section");
    } else {
        sec->data_offset = ind;
        dst = section_ptr_add(sec, bytes);
        for (i = 0; i < width; ++i) {
            dst[i] = value;
            value >>= 8;
        }
        /* Double the initialized prefix until the final, partial copy. */
        while (i < bytes) {
            unsigned step = i < bytes-i ? i : bytes-i;
            memcpy(dst+i, dst, step);
            i += step;
        }
    }
    ind += bytes;
}

/* Common data is coalesced by the normal ELF linker. Local declarations
   reserve zero-filled bytes immediately, without changing the active section. */
static void asm_common(TCCState *s, int local)
{
    int name;
    Sym *sym;
    ExprValue size, align;
    next();
    if (tok < TOK_IDENT)
        expect("common symbol");
    name = tok;
    sym = label_find(name);
    if (!sym) {
        sym = label_push(&s->asm_labels, name, 0);
        sym->type.t = VT_VOID;
    }
    local |= !!(sym->type.t & VT_STATIC);
    if (sym->r && (local || sym->r != SHN_COMMON))
        tcc_error("common symbol already defined");
    next();
    skip(',');
    asm_expr(s, &size);
    if (size.sym || size.v > KT_OBJECT_LIMIT)
        tcc_error("invalid assembly common size");
    if (tok == ',') {
        next();
        asm_expr(s, &align);
        if (align.sym || !align.v || align.v > KT_OBJECT_LIMIT || (align.v & (align.v-1)))
            tcc_error("invalid assembly common alignment");
    } else {
        align.v = 1;
        while (align.v < (local ? 8 : 16) && align.v * 2 <= size.v)
            align.v *= 2;
    }
    sym->type.t = (sym->type.t & ~VT_BTYPE) | VT_INT;
    if (local) {
        unsigned long start = cur_text_section == bss_section ? ind : bss_section->data_offset;
        start = (start + align.v - 1) & -align.v;
        if (start + size.v > KT_OBJECT_LIMIT)
            tcc_error("assembly BSS too large");
        sym->type.t |= VT_STATIC;
        sym->r = bss_section->sh_num;
        sym->jnext = start;
        sym->asm_size = size.v;
        bss_section->data_offset = start + size.v;
        if (cur_text_section == bss_section)
            ind = bss_section->data_offset;
        if (bss_section->sh_addralign < align.v)
            bss_section->sh_addralign = align.v;
    } else {
        if (sym->r != SHN_COMMON || sym->jnext < align.v)
            sym->jnext = align.v;
        sym->r = SHN_COMMON;
        if (size.v > sym->asm_size)
            sym->asm_size = size.v;
    }
}

/* .set and .equ can reassign constants but cannot replace a code label.
   A section-relative alias must have a known section at definition time. */
static void asm_assign(TCCState *s, int name, int once)
{
    ExprValue e;
    Sym *old = label_find(name);
    asm_expr(s, &e);
    if (e.sym && !e.sym->r)
        tcc_error("undefined alias target");
    if (old && old->r == SHN_ABS && !once && !e.sym) {
        old->jnext = e.v;
        return;
    }
    asm_new_label1(s, name, 0, e.sym ? e.sym->r : SHN_ABS,
                   e.v + (e.sym ? e.sym->jnext : 0));
}

typedef struct {
    int active, taken, otherwise;
} AsmBranch;

static void asm_skip_statement(void)
{
    while (tok != TOK_LINEFEED && tok != ';' && tok != TOK_EOF)
        next();
}

static int asm_text_condition(int command);

static void asm_branch(TCCState *s, AsmBranch *stack, int *depth)
{
    int command = tok, enabled;
    AsmBranch *b;
    if (command < TOK_ASMDIR_elseif) {
        if (*depth >= 64)
            tcc_error("assembler conditional nesting too deep");
        b = &stack[(*depth)++];
        b->taken = b->otherwise = 0;
    } else {
        if (!*depth)
            tcc_error("unmatched assembler conditional");
        b = &stack[*depth-1];
        if (command == TOK_ASMDIR_endif) {
            --*depth;
            next();
            return;
        }
        if (b->otherwise)
            tcc_error("branch after .else");
    }
    enabled = (*depth == 1 || b[-1].active) && !b->taken;
    if (command < TOK_ASMDIR_ifb || command > TOK_ASMDIR_ifnc) {
        next();
    } else if (enabled) {
        enabled = asm_text_condition(command);
        goto result;
    }
    if (command == TOK_ASMDIR_else) {
        b->otherwise = 1;
    } else if (!enabled) {
        asm_skip_statement();
    } else if (command == TOK_ASMDIR_ifdef || command == TOK_ASMDIR_ifndef) {
        if (tok < TOK_IDENT)
            expect("symbol");
        Sym *local = label_find(tok);
        int id = find_elf_sym(symtab_section, get_tok_str(tok, NULL));
        Elf64_Sym *tab = (Elf64_Sym *)symtab_section->data;
        enabled = (local && local->r) || (id && tab[id].st_shndx != SHN_UNDEF);
        if (command == TOK_ASMDIR_ifndef)
            enabled = !enabled;
        next();
    } else {
        ExprValue expr;
        asm_expr(s, &expr);
        if (expr.sym)
            expect("absolute condition");
        int64_t value = expr.v;
        enabled = command == TOK_ASMDIR_ifeq ? value == 0 :
                  command == TOK_ASMDIR_iflt ? value < 0 :
                  command == TOK_ASMDIR_ifle ? value <= 0 :
                  command == TOK_ASMDIR_ifgt ? value > 0 :
                  command == TOK_ASMDIR_ifge ? value >= 0 : value != 0;
    }
result:
    b->active = enabled;
    b->taken |= enabled;
}

/* GNU assembly macros. Preserve punctuation and whitespace until expansion:
   operands such as 8(%r12,%r13,4) and label suffixes must be tokenized again.
   Input is already processed by CPP for .S, never for a raw .s file. */
#define ASM_MAX_PARAMS 64
typedef struct {
    char *name, *value;
    int required, rest, assigned;
} AsmParam;

typedef struct AsmMacro {
    struct AsmMacro *next;
    int name, count;
    unsigned uses;
    char *header, *body;
    AsmParam params[ASM_MAX_PARAMS];
} AsmMacro;

static void asm_macro_free(AsmMacro *m)
{
    tcc_free(m->header);
    tcc_free(m->body);
    tcc_free(m);
}

static void asm_macro_clear(TCCState *s)
{
    while (s->asm_macros) {
        AsmMacro *m = s->asm_macros;
        s->asm_macros = m->next;
        asm_macro_free(m);
    }
    s->asm_serial = s->asm_depth = s->asm_calls = s->asm_leaving = 0;
}

static AsmMacro **asm_lookup(TCCState *s, int name)
{
    AsmMacro **p = &s->asm_macros;
    while (*p && (*p)->name != name)
        p = &(*p)->next;
    return p;
}

static int asm_eol(void)
{
    return tok == ';' || tok == TOK_LINEFEED || tok == TOK_EOF;
}

/* Keep quoted strings as PP tokens. Otherwise parsing a string before
   substitution would interpret e.g. \n as an escape instead of a formal. */
static char *asm_collect(int end)
{
    int flags = parse_flags, level = 1, first = 1;
    CString text;
    cstr_new(&text);
    parse_flags = (flags | PARSE_FLAG_SPACES | PARSE_FLAG_ACCEPT_STRAYS) & ~PARSE_FLAG_TOK_STR;
    for (;;) {
        next();
        if (!end && asm_eol())
            break;
        if (tok == TOK_EOF)
            tcc_error("missing %s", get_tok_str(end, NULL));
        if (first && tok != ' ' && tok != '\t') {
            if (tok == end && !--level) {
                parse_flags = flags;
                next();
                if (!asm_eol())
                    expect("end of macro or repeat");
                break;
            }
            if (end == TOK_ASMDIR_endm && tok == TOK_ASMDIR_macro)
                ++level;
            if (end == TOK_ASMDIR_endr && (tok == TOK_ASMDIR_rept ||
                    tok == TOK_ASMDIR_irp || tok == TOK_ASMDIR_irpc))
                ++level;
            first = 0;
        }
        if (asm_eol())
            first = 1;
        cstr_cat(&text, get_tok_str(tok, &tokc), -1);
    }
    parse_flags = flags;
    cstr_ccat(&text, 0);
    /* CString uses the preprocessor's temporary allocator. Macro bodies
       and headers can live across subsequent inline asm statements. */
    char *copy = tcc_strdup(text.data);
    cstr_free(&text);
    return copy;
}

static char *asm_spaces(char *p)
{
    while (*p == ' ' || *p == '\t')
        ++p;
    return p;
}

static int asm_name_char(int c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') || c == '_';
}

/* Split only at top level. Preserve commas in indexed addresses, quoted
   strings and parenthesized constants. Strip a matching pair of quotes. */
static char *asm_argument(char **cursor, int rest)
{
    char *arg = asm_spaces(*cursor), *p = arg, *end;
    int depth = 0, quote = 0;
    while (*p) {
        int c = *p;
        if (quote) {
            if (c == '\\' && p[1])
                ++p;
            else if (c == quote)
                quote = 0;
        } else if (c == '"' || c == '\'') {
            quote = c;
        } else if (c == '(' || c == '[') {
            ++depth;
        } else if (c == ')' || c == ']') {
            --depth;
        } else if (!depth && !rest && (c == ',' || c == ' ' || c == '\t')) {
            break;
        }
        ++p;
    }
    if (depth || quote)
        tcc_error("unbalanced assembler argument");
    end = p;
    p = asm_spaces(p);
    if (*p == ',')
        ++p;
    *cursor = asm_spaces(p);
    while (end > arg && (end[-1] == ' ' || end[-1] == '\t'))
        --end;
    if (!rest && end - arg >= 2 && *arg == '"' && end[-1] == '"')
        ++arg, --end;
    *end = 0;
    return arg;
}

static int asm_text_condition(int command)
{
    char *line = asm_collect(0), *p = asm_spaces(line);
    int result;
    if (command == TOK_ASMDIR_ifb || command == TOK_ASMDIR_ifnb) {
        result = !*p;
    } else {
        char *left, *right;
        int quoted = 0;
        char *comma = p;
        while (*comma && (*comma != ',' || quoted)) {
            if (*comma == '\\' && comma[1])
                ++comma;
            else if (*comma == '"')
                quoted = !quoted;
            ++comma;
        }
        if (!*comma)
            expect("comma in string comparison");
        *comma++ = 0;
        left = asm_argument(&p, 0);
        right = asm_argument(&comma, 0);
        if (*p || *comma)
            tcc_error("unexpected string comparison operand");
        result = !strcmp(left, right);
    }
    tcc_free(line);
    return command == TOK_ASMDIR_ifnb || command == TOK_ASMDIR_ifnc ? !result : result;
}

static int asm_param_index(AsmParam *params, int n, const char *name, int len)
{
    int i;
    for (i = 0; i < n; i++)
        if (strlen(params[i].name) == len && !memcmp(params[i].name, name, len))
            return i;
    return -1;
}

static void asm_define(TCCState *s)
{
    char *args;
    AsmMacro *m;
    next();
    if (tok < TOK_IDENT)
        expect("macro name");
    if (*asm_lookup(s, tok))
        tcc_error("duplicate assembler macro");
    m = tcc_mallocz(sizeof(*m));
    m->name = tok;
    m->next = s->asm_macros;
    s->asm_macros = m;
    m->header = asm_collect(0);
    args = asm_spaces(m->header);
    if (*args == ',')
        args = asm_spaces(args + 1);
    while (*args) {
        AsmParam *param = &m->params[m->count];
        char *p;
        if (m->count == ASM_MAX_PARAMS)
            tcc_error("too many macro parameters");
        p = param->name = asm_argument(&args, 0);
        while (asm_name_char(*p))
            ++p;
        if (p == param->name || asm_param_index(m->params, m->count, param->name, p-param->name) >= 0)
            tcc_error("invalid or duplicate macro parameter");
        param->value = "";
        if (*p == '=') {
            param->value = p+1;
        } else if (!strcmp(p, ":req")) {
            param->required = 1;
        } else if (!strcmp(p, ":vararg") && !*args) {
            param->rest = 1;
        } else if (*p) {
            tcc_error("invalid macro qualifier");
        }
        *p = 0;
        ++m->count;
    }
    m->body = asm_collect(TOK_ASMDIR_endm);
}

/* Re-enter the ordinary parser without resetting the section, local labels,
   CPP include stack or the caller's conditional branch stack. */
static void asm_expand(TCCState *s, const char *body, AsmParam *params, int n,
                       int is_macro, unsigned count)
{
    int flags = parse_flags, saved_ch = ch, saved_tok_flags = tok_flags;
    BufferedFile *parent = file;
    ParseState state;
    CString out;
    unsigned serial = s->asm_serial;
    const char *p;
    if (++s->asm_depth > 32)
        tcc_error("assembler expansion nesting too deep");
    if (is_macro) {
        ++s->asm_serial;
        ++s->asm_calls;
    }
    cstr_new(&out);
    for (p = body; *p; ) {
        if (*p != '\\' || !p[1]) {
            cstr_ccat(&out, *p++);
        } else if (p[1] == '(' && p[2] == ')') {
            p += 3;
        } else if (is_macro && (p[1] == '@' || p[1] == '+')) {
            char buf[24];
            snprintf(buf, sizeof(buf), "%u", p[1] == '@' ? serial : count);
            cstr_cat(&out, buf, -1);
            p += 2;
        } else {
            const char *start = ++p;
            int i;
            while (asm_name_char(*p))
                ++p;
            i = asm_param_index(params, n, start, p-start);
            if (i >= 0)
                cstr_cat(&out, params[i].value, -1);
            else {
                /* Nested iterator or a literal escape in a string. */
                cstr_ccat(&out, '\\');
                if (start != p)
                    cstr_cat(&out, start, p-start);
            }
        }
        if (out.size > KT_OBJECT_LIMIT)
            tcc_error("assembler expansion too large");
    }
    cstr_ccat(&out, '\n');
    save_parse_state(&state);
    tcc_open_bf(s, file->filename, out.size);
    memcpy(file->buffer, out.data, out.size);
    cstr_free(&out);
    macro_ptr = NULL;
    tcc_assemble_internal(s, 0);
    /* .exitm may have short-circuited a nested .include. */
    while (file->prev != parent) {
        --s->include_stack_ptr;
        tcc_close();
    }
    tcc_close();
    restore_parse_state(&state);
    parse_flags = flags;
    tok_flags = saved_tok_flags;
    ch = saved_ch;
    --s->asm_depth;
    if (is_macro) {
        --s->asm_calls;
        s->asm_leaving = 0;
    }
}

static void asm_invoke(TCCState *s, AsmMacro *m)
{
    AsmParam args[ASM_MAX_PARAMS];
    char *line = asm_collect(0), *p = asm_spaces(line);
    int i = 0, keyed = 0;
    memcpy(args, m->params, m->count * sizeof(*args));
    while (*p) {
        char *key = p, *value;
        while (asm_name_char(*key))
            ++key;
        if (key != p && *key == '=' && key[1] != '=') {
            i = asm_param_index(args, m->count, p, key-p);
            if (i < 0)
                tcc_error("unknown macro parameter");
            p = key+1;
            keyed = 1;
        } else if (keyed) {
            tcc_error("positional argument after keyword");
        }
        if (i >= m->count || args[i].assigned)
            tcc_error("too many or repeated macro arguments");
        value = asm_argument(&p, args[i].rest);
        if (*value)
            args[i].value = value;
        args[i++].assigned = 1;
    }
    for (i = 0; i < m->count; i++)
        if (args[i].required && !*args[i].value)
            tcc_error("missing required macro argument '%s'", args[i].name);
    asm_expand(s, m->body, args, m->count, 1, m->uses++);
    tcc_free(line);
}

static void asm_repeat(TCCState *s)
{
    int command = tok, times = 0;
    char *body, *list = NULL, *p = NULL;
    AsmParam item = {0};
    next();
    if (command == TOK_ASMDIR_rept) {
        ExprValue e;
        asm_expr(s, &e);
        if (e.sym || e.v > KT_OBJECT_LIMIT)
            tcc_error("invalid repeat count");
        times = e.v;
        if (!asm_eol())
            expect("end of repeat count");
    } else {
        if (tok < TOK_IDENT)
            expect("iterator name");
        item.name = tcc_strdup(get_tok_str(tok, NULL));
        next();
        if (tok != ',')
            expect("comma after iterator");
        list = asm_collect(0);
        p = asm_spaces(list);
    }
    body = asm_collect(TOK_ASMDIR_endr);
    if (command == TOK_ASMDIR_rept) {
        while (times-- > 0 && !s->asm_leaving)
            asm_expand(s, body, NULL, 0, 0, 0);
    } else if (command == TOK_ASMDIR_irp) {
        do {
            item.value = asm_argument(&p, 0);
            asm_expand(s, body, &item, 1, 0, 0);
        } while (*p && !s->asm_leaving);
    } else {
        char c[2] = {0};
        if (*p == '"')
            p = asm_argument(&p, 0);
        item.value = c;
        do {
            c[0] = *p;
            asm_expand(s, body, &item, 1, 0, 0);
        } while (*p && *++p && !s->asm_leaving);
    }
    tcc_free(item.name);
    tcc_free(list);
    tcc_free(body);
}

static void asm_parse_directive(TCCState *s1)
{
    int n, size, tok1;
    Section *sec;

    /* assembler directive */
    sec = cur_text_section;
    switch(tok) {
    case TOK_ASMDIR_set:
    case TOK_ASMDIR_equ:
    case TOK_ASMDIR_equiv:
        tok1 = tok;
        next();
        if (tok < TOK_IDENT)
            expect("symbol");
        n = tok;
        next();
        skip(',');
        asm_assign(s1, n, tok1 == TOK_ASMDIR_equiv);
        break;
    case TOK_ASMDIR_error:
        next();
        tcc_error("%s", tok == TOK_STR ? (char *)tokc.str.data : ".error");
        break;
    case TOK_ASMDIR_include:
        {
            char *path;
            next();
            if (tok != TOK_STR || tokc.str.size < 2 ||
                strlen(tokc.str.data) != tokc.str.size - 1)
                expect("assembly file name");
            path = tcc_strdup(tokc.str.data);
            next();
            if (tok != ';' && tok != TOK_LINEFEED)
                expect("end of line");
            k64_asm_include(path);
            tcc_free(path);
        }
        break;
    case TOK_ASMDIR_align:
    case TOK_ASMDIR_balign:
    case TOK_ASMDIR_p2align:
    case TOK_ASMDIR_skip:
    case TOK_ASMDIR_space:
    case TOK_ASMDIR_zero:
    case TOK_ASMDIR_org:
        asm_pad(s1, tok);
        break;
    case TOK_ASMDIR_uleb128:
    case TOK_ASMDIR_sleb128:
        asm_leb128(s1, tok == TOK_ASMDIR_sleb128);
        break;
    case TOK_ASMDIR_quad:
        size = 8;
        goto asm_data;
    case TOK_ASMDIR_byte:
        size = 1;
        goto asm_data;
    case TOK_ASMDIR_word:
    case TOK_ASMDIR_short:
        size = 2;
        goto asm_data;
    case TOK_ASMDIR_long:
    case TOK_ASMDIR_int:
        size = 4;
    asm_data:
        next();
        for(;;) {
            ExprValue e;
            asm_expr(s1, &e);
            if (sec->sh_type != SHT_NOBITS) {
                if (size == 8) {
                    if (e.sym == &sym_dot) {
                        int id = put_elf_sym(symtab_section, 0, 0,
                            ELF64_ST_INFO(STB_LOCAL, STT_SECTION), 0, sec->sh_num, NULL);
                        put_elf_reloca(symtab_section, sec, ind, R_X86_64_64, id, ind + e.v);
                        gen_le64(0);
                    } else {
                        gen_addr64(e.sym ? VT_SYM : 0, e.sym, e.v);
                    }
                } else if (size == 4) {
                    gen_expr32(&e);
                } else {
                    if (e.sym)
                        expect("constant");
                    if (size == 1)
                        g(e.v);
                    else
                        gen_le16(e.v);
                }
            } else {
                if (e.sym || e.v)
                    tcc_error("nonzero initializer in NOBITS section");
                if ((unsigned)ind > KT_OBJECT_LIMIT-size)
                    tcc_error("assembly data too large");
                ind += size;
            }
            if (tok != ',')
                break;
            next();
        }
        break;
    case TOK_ASMDIR_fill:
        asm_fill(s1);
        break;
    case TOK_ASMDIR_rept:
    case TOK_ASMDIR_irp:
    case TOK_ASMDIR_irpc:
        asm_repeat(s1);
        break;
    case TOK_ASMDIR_macro:
        asm_define(s1);
        break;
    case TOK_ASMDIR_purgem:
        {
            AsmMacro **link, *old;
            next();
            link = asm_lookup(s1, tok);
            if (!(old = *link))
                tcc_error("undefined assembler macro");
            *link = old->next;
            asm_macro_free(old);
            next();
            break;
        }
    case TOK_ASMDIR_exitm:
        if (!s1->asm_calls)
            tcc_error(".exitm outside a macro");
        s1->asm_leaving = 1;
        break;
    case TOK_ASMDIR_endm:
    case TOK_ASMDIR_endr:
        tcc_error("unexpected macro or repeat terminator");
        break;
    case TOK_ASMDIR_comm:
    case TOK_ASMDIR_lcomm:
        asm_common(s1, tok == TOK_ASMDIR_lcomm);
        break;
    case TOK_ASMDIR_local:
    case TOK_ASMDIR_globl:
    case TOK_ASMDIR_global:
    case TOK_ASMDIR_weak:
    case TOK_ASMDIR_hidden:
    tok1 = tok;
	do {
            Sym *sym;

            next();
            if (tok < TOK_IDENT)
                expect("symbol");
            sym = label_find(tok);
            if (!sym) {
                sym = label_push(&s1->asm_labels, tok, 0);
                sym->type.t = VT_VOID;
            }
	    if (tok1 == TOK_ASMDIR_local)
                sym->type.t = (sym->type.t & ~VT_WEAK) | VT_STATIC;
            else if (tok1 != TOK_ASMDIR_hidden)
                sym->type.t &= ~VT_STATIC;
            if (tok1 == TOK_ASMDIR_weak)
                sym->type.t |= VT_WEAK;
	    else if (tok1 == TOK_ASMDIR_hidden)
	        sym->type.t |= STV_HIDDEN << VT_VIS_SHIFT;
            next();
	} while (tok == ',');
	break;
    case TOK_ASMDIR_incbin:
        {
            int offset = 0, count = -1;
            char *path;
            next();
            if (tok != TOK_STR || tokc.str.size < 2 ||
                strlen(tokc.str.data) != tokc.str.size - 1)
                expect("binary file name");
            path = tcc_strdup(tokc.str.data);
            next();
            if (tok == ',') {
                next();
                offset = asm_int_expr(s1);
                if (tok == ',') {
                    next();
                    count = asm_int_expr(s1);
                    if (count < 0)
                        tcc_error("negative .incbin count");
                }
            }
            k64_incbin(path, offset, count);
            tcc_free(path);
        }
        break;
    case TOK_ASMDIR_string:
    case TOK_ASMDIR_ascii:
    case TOK_ASMDIR_asciz:
        {
            const uint8_t *p;
            int i, size, t;

            t = tok;
            next();
            for(;;) {
                if (tok != TOK_STR)
                    expect("string constant");
                p = tokc.str.data;
                size = tokc.str.size;
                if (t == TOK_ASMDIR_ascii && size > 0)
                    size--;
                for(i = 0; i < size; i++) {
                    if (sec->sh_type != SHT_NOBITS)
                        g(p[i]);
                    else if (p[i] || (unsigned)ind >= KT_OBJECT_LIMIT)
                        tcc_error("invalid string in NOBITS section");
                    else
                        ind++;
                }
                next();
                if (tok == ',') {
                    next();
                } else if (tok != TOK_STR) {
                    break;
                }
            }
	}
	break;
    case TOK_ASMDIR_text:
    case TOK_ASMDIR_data:
    case TOK_ASMDIR_bss:
    case TOK_ASMDIR_subsection:
        tok1 = tok;
        next();
        if (tok1 == TOK_ASMDIR_text) sec = text_section;
        if (tok1 == TOK_ASMDIR_data) sec = data_section;
        if (tok1 == TOK_ASMDIR_bss) sec = bss_section;
        asm_switch(s1, asm_numbered(s1, sec,
            tok == ';' || tok == TOK_LINEFEED || tok == TOK_EOF ? 0 : asm_constant(s1)));
        break;
    case TOK_ASMDIR_file:
        {
            char filename[512];

            filename[0] = '\0';
            next();

            if (tok == TOK_STR)
                pstrcat(filename, sizeof(filename), tokc.str.data);
            else
                pstrcat(filename, sizeof(filename), get_tok_str(tok, NULL));

            if (s1->warn_unsupported)
                tcc_warning("ignoring .file %s", filename);

            next();
        }
        break;
    case TOK_ASMDIR_ident:
        {
            char ident[256];

            ident[0] = '\0';
            next();

            if (tok == TOK_STR)
                pstrcat(ident, sizeof(ident), tokc.str.data);
            else
                pstrcat(ident, sizeof(ident), get_tok_str(tok, NULL));

            if (s1->warn_unsupported)
                tcc_warning("ignoring .ident %s", ident);

            next();
        }
        break;
    case TOK_ASMDIR_size:
        {
            Sym *sym;
            ExprValue bytes;
            next();
            if (tok < TOK_IDENT)
                expect("symbol");
            sym = label_find(tok);
            if (!sym) {
                sym = label_push(&s1->asm_labels, tok, 0);
                sym->type.t = VT_VOID;
            }
            next();
            skip(',');
            asm_expr(s1, &bytes);
            if (bytes.sym || (int64_t)bytes.v < 0 || sym->r == SHN_COMMON)
                tcc_error("invalid assembly symbol size");
            sym->asm_size = bytes.v;
        }
        break;
    case TOK_ASMDIR_type:
        {
            Sym *sym;
            const char *newtype;

            next();
            if (tok < TOK_IDENT)
                expect("symbol");
            sym = label_find(tok);
            if (!sym) {
                sym = label_push(&s1->asm_labels, tok, 0);
                sym->type.t = VT_VOID;
            }

            next();
            skip(',');
            if (tok == TOK_STR) {
                newtype = tokc.str.data;
            } else {
                if (tok == '@' || tok == '%')
                    next();
                newtype = get_tok_str(tok, NULL);
            }

            if (!strcmp(newtype, "function") || !strcmp(newtype, "STT_FUNC")) {
                sym->type.t = (sym->type.t & ~VT_BTYPE) | VT_FUNC;
            } else if (!strcmp(newtype, "object") || !strcmp(newtype, "STT_OBJECT")) {
                sym->type.t = (sym->type.t & ~VT_BTYPE) | VT_INT;
            } else if (!strcmp(newtype, "notype") || !strcmp(newtype, "STT_NOTYPE")) {
                sym->type.t = (sym->type.t & ~VT_BTYPE) | VT_VOID;
            }
            else if (s1->warn_unsupported)
                tcc_warning("change type of '%s' from 0x%x to '%s' ignored",
                    get_tok_str(sym->v, NULL), sym->type.t, newtype);

            next();
        }
        break;
    case TOK_ASMDIR_section:
    case TOK_ASMDIR_pushsection:
        asm_section(s1, tok == TOK_ASMDIR_pushsection);
        break;
    case TOK_ASMDIR_popsection:
        next();
        if (!s1->asm_section_depth)
            tcc_error("empty assembly section stack");
        n = --s1->asm_section_depth;
        use_section1(s1, asm_resume(s1, s1->asm_sections[n].current));
        s1->asm_previous = s1->asm_sections[n].previous;
        break;
    case TOK_ASMDIR_previous:
        next();
        if (!s1->asm_previous)
            tcc_error("no previous section referenced");
        asm_switch(s1, s1->asm_previous);
        break;
#ifdef TCC_TARGET_I386
    case TOK_ASMDIR_code16:
        {
            next();
            s1->seg_size = 16;
        }
        break;
    case TOK_ASMDIR_code32:
        {
            next();
            s1->seg_size = 32;
        }
        break;
#endif
#ifdef TCC_TARGET_X86_64
    /* added for compatibility with GAS */
    case TOK_ASMDIR_code64:
        next();
        break;
#endif
    default:
        tcc_error("unknown assembler directive '.%s'", get_tok_str(tok, NULL));
        break;
    }
}


/* assemble a file */
static int tcc_assemble_internal(TCCState *s1, int do_preprocess)
{
    int opcode;
    AsmBranch branches[64];
    int depth = 0;

#if 0
    /* print stats about opcodes */
    {
        const ASMInstr *pa;
        int freq[4];
        int op_vals[500];
        int nb_op_vals, i, j;

        nb_op_vals = 0;
        memset(freq, 0, sizeof(freq));
        for(pa = asm_instrs; pa->sym != 0; pa++) {
            freq[pa->nb_ops]++;
            for(i=0;i<pa->nb_ops;i++) {
                for(j=0;j<nb_op_vals;j++) {
                    if (pa->op_type[i] == op_vals[j])
                        goto found;
                }
                op_vals[nb_op_vals++] = pa->op_type[i];
            found: ;
            }
        }
        for(i=0;i<nb_op_vals;i++) {
            int v = op_vals[i];
            if ((v & (v - 1)) != 0)
                printf("%3d: %08x\n", i, v);
        }
        printf("size=%d nb=%d f0=%d f1=%d f2=%d f3=%d\n",
               sizeof(asm_instrs), sizeof(asm_instrs) / sizeof(ASMInstr),
               freq[0], freq[1], freq[2], freq[3]);
    }
#endif

    /* XXX: undefine C labels */

    ch = file->buf_ptr[0];
    tok_flags = TOK_FLAG_BOL | TOK_FLAG_BOF;
    parse_flags = PARSE_FLAG_ASM_FILE | PARSE_FLAG_TOK_STR;
    if (do_preprocess)
        parse_flags |= PARSE_FLAG_PREPROCESS;
    next();
    for(;;) {
        if (tok == TOK_EOF)
            break;
        parse_flags |= PARSE_FLAG_LINEFEED; /* XXX: suppress that hack */
    redo:
        if (tok >= TOK_ASMDIR_if && tok <= TOK_ASMDIR_endif) {
            asm_branch(s1, branches, &depth);
        } else if (depth && !branches[depth-1].active) {
            if (tok == TOK_ASMDIR_macro)
                tcc_free(asm_collect(TOK_ASMDIR_endm));
            else if (tok == TOK_ASMDIR_irp || tok == TOK_ASMDIR_irpc || tok == TOK_ASMDIR_rept)
                tcc_free(asm_collect(TOK_ASMDIR_endr));
            else
                asm_skip_statement();
        } else if (tok == '#') {
            /* horrible gas comment */
            while (tok != TOK_LINEFEED)
                next();
        } else if (tok >= TOK_ASMDIR_FIRST && tok <= TOK_ASMDIR_LAST) {
            asm_parse_directive(s1);
        } else if (tok == TOK_PPNUM) {
            const char *p;
            int n;
            p = tokc.str.data;
            n = strtoul(p, (char **)&p, 10);
            if (*p != '\0')
                expect("':'");
            /* new local label */
            asm_new_label(s1, asm_get_local_label_name(s1, n), 1);
            next();
            skip(':');
            goto redo;
        } else if (tok >= TOK_IDENT) {
            AsmMacro *m = *asm_lookup(s1, tok);
            if (m) {
                asm_invoke(s1, m);
                goto statement_done;
            }
            /* instruction or label */
            opcode = tok;
            next();
            if (tok == ':') {
                /* new label */
                asm_new_label(s1, opcode, 0);
                next();
                goto redo;
            } else if (tok == '=') {
                next();
                asm_assign(s1, opcode, 0);
            } else {
                if (cur_text_section->sh_type == SHT_NOBITS)
                    tcc_error("instruction in NOBITS section");
                asm_opcode(s1, opcode);
            }
        }
    statement_done:
        if (s1->asm_leaving)
            return 0;
        /* end of line */
        if (tok != ';' && tok != TOK_LINEFEED){
            expect("end of line");
        }
        parse_flags &= ~PARSE_FLAG_LINEFEED; /* XXX: suppress that hack */
        next();
    }

    if (depth)
        tcc_error("missing .endif");

    return 0;
}

/* Assemble the current file */
ST_FUNC int tcc_assemble(TCCState *s1, int do_preprocess)
{
    Sym *define_start;
    int ret;

    preprocess_init(s1);

    /* default section is text */
    cur_text_section = text_section;
    ind = cur_text_section->data_offset;

    define_start = define_stack;

    /* an elf symbol of type STT_FILE must be put so that STB_LOCAL
       symbols can be safely used */
    put_elf_sym(symtab_section, 0, 0,
                ELFW(ST_INFO)(STB_LOCAL, STT_FILE), 0,
                SHN_ABS, file->filename);

    s1->asm_previous = NULL;
    s1->asm_section_depth = 0;
    if (do_preprocess) k64_preinclude();
    ret = tcc_assemble_internal(s1, do_preprocess);
    if (s1->asm_section_depth)
        tcc_error("missing .popsection");

    asm_free_labels(s1);
    asm_macro_clear(s1);
    cur_text_section->data_offset = ind;
    if (asm_finish_parts(s1)) ret = -1;

    free_defines(define_start);

    return ret;
}

/********************************************************************/
/* GCC inline asm support */

/* assemble the string 'str' in the current C compilation unit without
   C preprocessing. NOTE: str is modified by modifying the '\0' at the
   end */
static void tcc_assemble_inline(TCCState *s1, char *str, int len)
{
    Section *saved_section = cur_text_section;
    int saved_parse_flags;
    const int *saved_macro_ptr;

    saved_parse_flags = parse_flags;
    saved_macro_ptr = macro_ptr;

    tcc_open_bf(s1, ":asm:", len);
    memcpy(file->buffer, str, len);

    macro_ptr = NULL;
    s1->asm_previous = NULL;
    s1->asm_section_depth = 0;
    tcc_assemble_internal(s1, 0);
    if (s1->asm_section_depth)
        tcc_error("missing .popsection");
    asm_free_labels(s1);
    if (asm_part(s1, cur_text_section->sh_num))
        use_section1(s1, saved_section);
    tcc_close();

    parse_flags = saved_parse_flags;
    macro_ptr = saved_macro_ptr;
}

/* find a constraint by its number or id (gcc 3 extended
   syntax). return -1 if not found. Return in *pp in char after the
   constraint */
ST_FUNC int find_constraint(ASMOperand *operands, int nb_operands,
                           const char *name, const char **pp)
{
    int index;
    TokenSym *ts;
    const char *p;

    if (isnum(*name)) {
        index = 0;
        while (isnum(*name)) {
            index = (index * 10) + (*name) - '0';
            name++;
        }
        if ((unsigned)index >= nb_operands)
            index = -1;
    } else if (*name == '[') {
        name++;
        p = strchr(name, ']');
        if (p) {
            ts = tok_alloc(name, p - name);
            for(index = 0; index < nb_operands; index++) {
                if (operands[index].id == ts->tok)
                    goto found;
            }
            index = -1;
        found:
            name = p + 1;
        } else {
            index = -1;
        }
    } else {
        index = -1;
    }
    if (pp)
        *pp = name;
    return index;
}

static void subst_asm_operands(ASMOperand *operands, int nb_operands,
                               int nb_outputs,
                               CString *out_str, CString *in_str)
{
    int c, index, modifier;
    const char *str;
    ASMOperand *op;
    SValue sv;

    cstr_new(out_str);
    str = in_str->data;
    for(;;) {
        c = *str++;
        if (c == '%') {
            if (*str == '%') {
                str++;
                goto add_char;
            }
            modifier = 0;
            if (*str == 'c' || *str == 'n' ||
                *str == 'b' || *str == 'w' || *str == 'h' || *str == 'x' || *str == 'q')
                modifier = *str++;
            index = find_constraint(operands, nb_operands, str, &str);
            if (index < 0)
                tcc_error("invalid operand reference after %%");
            op = &operands[index];
            sv = *op->vt;
            if (op->reg >= 0) {
                sv.r = op->reg;
                if ((op->vt->r & VT_VALMASK) == VT_LLOCAL && op->is_memory)
                    sv.r |= VT_LVAL;
            }
            subst_asm_operand(out_str, &sv, modifier);
        } else {
        add_char:
            cstr_ccat(out_str, c);
            if (c == '\0')
                break;
        }
    }
}


static void parse_asm_operands(ASMOperand *operands, int *nb_operands_ptr,
                               int is_output)
{
    ASMOperand *op;
    int nb_operands;

    if (tok != ':') {
        nb_operands = *nb_operands_ptr;
        for(;;) {
            if (nb_operands >= MAX_ASM_OPERANDS)
                tcc_error("too many asm operands");
            op = &operands[nb_operands++];
            op->id = 0;
            if (tok == '[') {
                next();
                if (tok < TOK_IDENT)
                    expect("identifier");
                op->id = tok;
                next();
                skip(']');
            }
            if (tok != TOK_STR)
                expect("string constant");
            op->constraint = tcc_malloc(tokc.str.size);
            strcpy(op->constraint, tokc.str.data);
            next();
            skip('(');
            gexpr();
            if (is_output) {
                test_lvalue();
            } else {
                /* we want to avoid LLOCAL case, except when the 'm'
                   constraint is used. Note that it may come from
                   register storage, so we need to convert (reg)
                   case */
                if ((vtop->r & VT_LVAL) &&
                    ((vtop->r & VT_VALMASK) == VT_LLOCAL ||
                     (vtop->r & VT_VALMASK) < VT_CONST) &&
                    !strchr(op->constraint, 'm') && !strchr(op->constraint, 'x') &&
                    (vtop->type.t & VT_BTYPE) != VT_STRUCT) {
                    gv(is_float(vtop->type.t) ? RC_FLOAT : RC_INT);
                }
            }
            op->vt = vtop;
            skip(')');
            if (tok == ',') {
                next();
            } else {
                break;
            }
        }
        *nb_operands_ptr = nb_operands;
    }
}

/* parse the GCC asm() instruction */
ST_FUNC void asm_instr(void)
{
    CString astr, astr1;
    ASMOperand operands[MAX_ASM_OPERANDS];
    int nb_outputs, nb_operands, i, must_subst, out_reg;
    uint8_t clobber_regs[NB_ASM_REGS];

    next();
    /* since we always generate the asm() instruction, we can ignore
       volatile */
    if (tok == TOK_VOLATILE1 || tok == TOK_VOLATILE2 || tok == TOK_VOLATILE3) {
        next();
    }
    parse_asm_str(&astr);
    nb_operands = 0;
    nb_outputs = 0;
    must_subst = 0;
    memset(clobber_regs, 0, sizeof(clobber_regs));
    if (tok == ':') {
        next();
        must_subst = 1;
        /* output args */
        parse_asm_operands(operands, &nb_operands, 1);
        nb_outputs = nb_operands;
        if (tok == ':') {
            next();
            if (tok != ')') {
                /* input args */
                parse_asm_operands(operands, &nb_operands, 0);
                if (tok == ':') {
                    /* clobber list */
                    /* XXX: handle registers */
                    next();
                    for(;;) {
                        if (tok != TOK_STR)
                            expect("string constant");
                        asm_clobber(clobber_regs, tokc.str.data);
                        next();
                        if (tok == ',') {
                            next();
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    skip(')');
    /* NOTE: we do not eat the ';' so that we can restore the current
       token after the assembler parsing */
    if (tok != ';')
        expect("';'");

    if (nocode_wanted) {
        for (i = 0; i < nb_operands; ++i) {
            tcc_free(operands[i].constraint);
            vpop();
        }
        cstr_free(&astr);
        next();
        return;
    }
    /* save all values in the memory */
    save_regs(0);

    /* compute constraints */
    asm_compute_constraints(operands, nb_operands, nb_outputs,
                            clobber_regs, &out_reg);

    /* substitute the operands in the asm string. No substitution is
       done if no operands (GCC behaviour) */
#ifdef ASM_DEBUG
    printf("asm: \"%s\"\n", (char *)astr.data);
#endif
    if (must_subst) {
        subst_asm_operands(operands, nb_operands, nb_outputs, &astr1, &astr);
        cstr_free(&astr);
    } else {
        astr1 = astr;
    }
#ifdef ASM_DEBUG
    printf("subst_asm: \"%s\"\n", (char *)astr1.data);
#endif

    /* generate loads */
    asm_gen_code(operands, nb_operands, nb_outputs, 0,
                 clobber_regs, out_reg);

    /* assemble the string with tcc internal assembler */
    if (!strcmp(astr1.data, "int $0x40")) {
        /* Only translate calls with a known, input-only register ABI.
           Never execute a 32-bit OS interrupt in the 64-bit guest. */
        static const unsigned char pre[] = {80,81,82,86,87,65,80,65,81,65,82,65,83,73,137,249,65,137,240,73,137,210,137,202,137,222,191}, post[] = {184,13,0,0,0,15,5,65,91,65,90,65,89,65,88,95,94,90,89,88};
        unsigned mask = 0;
        int service = -1, operation = 0;
        for (i = 0; i < nb_operands; ++i) {
            ASMOperand *op = operands + i;
            if (op->reg < 0 || op->reg > 7 || op->is_memory ||
                op->constraint[0] != "acdb--SD"[op->reg] || op->constraint[1])
                tcc_error("invalid int 0x40 register");
            mask |= 1u << op->reg;
            if (op->reg == 0 && op->vt->r == VT_CONST)
                service = op->vt->c.i;
        }
        /* A/B/C/D for pixel, rectangle and line. Text adds SI and
           optionally DI, defaulting to a zero background. */
        if (!nb_outputs && mask == 15 && nb_operands == 4) {
            if (service == 1) operation = 156;
            if (service == 13) operation = 157;
            if (service == 38) operation = 158;
        }
        if (!nb_outputs && service == 4 &&
            ((mask == 79 && nb_operands == 5) || (mask == 207 && nb_operands == 6)))
            operation = 159;
        if (!operation)
            tcc_error("unsupported int 0x40 service or operands");
        for (i = 0; i < sizeof(pre); ++i) g(pre[i]);
        gen_le32(operation);
        if (!(mask & 128)) {
            g(0x45); g(0x31); g(0xc9); /* xor r9d,r9d */
        }
        for (i = 0; i < sizeof(post); ++i) g(post[i]);
    } else {
        tcc_assemble_inline(tcc_state, astr1.data, astr1.size - 1);
    }

    /* restore the current C token */
    next();

    /* store the output values if needed */
    asm_gen_code(operands, nb_operands, nb_outputs, 1,
                 clobber_regs, out_reg);

    /* free everything */
    for(i=0;i<nb_operands;i++) {
        ASMOperand *op;
        op = &operands[i];
        tcc_free(op->constraint);
        vpop();
    }
    cstr_free(&astr1);
}

ST_FUNC void asm_global_instr(void)
{
    CString astr;

    next();
    parse_asm_str(&astr);
    skip(')');
    /* NOTE: we do not eat the ';' so that we can restore the current
       token after the assembler parsing */
    if (tok != ';')
        expect("';'");

#ifdef ASM_DEBUG
    printf("asm_global: \"%s\"\n", (char *)astr.data);
#endif
    cur_text_section = text_section;
    ind = cur_text_section->data_offset;

    /* assemble the string with tcc internal assembler */
    tcc_assemble_inline(tcc_state, astr.data, astr.size - 1);

    cur_text_section->data_offset = ind;

    /* restore the current C token */
    next();

    cstr_free(&astr);
}
#endif /* CONFIG_TCC_ASM */
