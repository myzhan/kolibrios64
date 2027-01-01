"""K64 changes to the original TinyCC assembler, shared by all three drivers."""

from pathlib import Path

DIRECTIVES = ('include', 'set', 'equ', 'equiv', 'if', 'ifeq', 'ifne', 'iflt', 'ifle',
              'ifgt', 'ifge', 'ifdef', 'ifndef', 'ifb', 'ifnb', 'ifc', 'ifnc', 'elseif', 'else', 'endif', 'error',
              'macro', 'endm', 'exitm', 'purgem', 'irp', 'irpc', 'local', 'comm', 'lcomm',
              'pushsection', 'popsection', 'zero', 'balign', 'uleb128', 'sleb128', 'subsection')


def patch(name, source):
    def replace(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Unexpected {name} at {old!r}')
        source = source.replace(old, new)

    if name == 'libtcc.c':
        replace('    gen_inline_functions();', '    gen_inline_functions();\n    if (!s1->nb_errors) asm_finish_parts(s1);\n    asm_macro_clear(s1);')
        replace('    int bench = s1->do_bench;', '    int bench = s1->do_bench;\n    asm_clear_parts(s1);\n    asm_macro_clear(s1);')
    if name == 'tcc.h':
        replace('    Sym *asm_labels;', '''    Sym *asm_labels;
    struct AsmMacro *asm_macros;
    struct AsmPart **asm_parts, *asm_order;
    int asm_part_count;
    Section *asm_previous;
    struct { Section *current, *previous; } asm_sections[64];
    unsigned asm_section_depth;
    unsigned asm_serial, asm_depth, asm_calls, asm_leaving;''')
        replace('typedef struct ExprValue {\n    uint32_t v;', 'typedef struct ExprValue {\n    uint64_t v;')
        replace('    int include_next_index; /* next search path */',
                '    int k64_asm_include;\n    int include_next_index; /* next search path */')
    if name == 'tcctok.h':
        replace(' DEF_ASMDIR(ascii)', ' DEF_ASMDIR(ascii)\n' +
                '\n'.join(f' DEF_ASMDIR({d})' for d in DIRECTIVES))
    if name == 'tccpp.c':
        replace('    s->r = flags;', '    s->r = flags;\n    s->asm_size = 0;')
        # Raw .s and inline asm use the ordinary include stack without CPP.
        # Only unwind the frames that the assembler itself has pushed.
        replace('} else if (!(parse_flags & PARSE_FLAG_PREPROCESS)) {\n                tok = TOK_EOF;',
                '} else if (!(parse_flags & PARSE_FLAG_PREPROCESS) && !file->k64_asm_include) {\n                tok = TOK_EOF;')
    if name == 'i386-asm.c':
        # An imm32 is sign extended by long-mode arithmetic. The optimized
        # imm8 row starts at addw rather than addb, one suffix later.
        replace('if (op->e.v == (uint32_t)op->e.v)',
                'if (op->e.v == (uint32_t)op->e.v || op->e.v == (uint64_t)(int64_t)(int)op->e.v)')
        replace('''            s = (opcode - pa->sym) % NBWLX;
        } else if (pa->instr_type & OPC_SHIFT)''', '''            s = (opcode - pa->sym) % NBWLX;
            if (!(pa->instr_type & OPC_B) && ++s == NBWLX)
                continue;
        } else if (pa->instr_type & OPC_SHIFT)''')
    if name != 'tccasm.c':
        return source

    replace('    int op, n, label;', '    int op, label;\n    unsigned long n;')
    replace('not found backward", n);', 'not found backward", (int)n);')
    replace('int sh_num, int value)', 'int sh_num, long value)')
    replace('    asm_expr_sum(s1, pe);\n}', COMPARISON)
    replace('            pe->v <<= e2.v;', '            pe->v = e2.v < 64 ? pe->v << e2.v : 0;')
    replace('            pe->v >>= e2.v;', '            pe->v = e2.v < 64 ? pe->v >> e2.v : 0;')
    # Read AS --defsym values without creating a second, undefined label.
    replace('            /* label case : if the label was not found, add one */', '''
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
            /* label case : if the label was not found, add one */''')
    first = source.index('    case TOK_ASMDIR_quad:')
    last = source.index('    case TOK_ASMDIR_byte:', first)
    replace(source[first:last], '''    case TOK_ASMDIR_quad:
        size = 8;
        goto asm_data;
''')
    replace('                if (size == 4) {\n                    gen_expr32(&e);', '''                if (size == 8) {
                    if (e.sym == &sym_dot) {
                        int id = put_elf_sym(symtab_section, 0, 0,
                            ELF64_ST_INFO(STB_LOCAL, STT_SECTION), 0, sec->sh_num, NULL);
                        put_elf_reloca(symtab_section, sec, ind, R_X86_64_64, id, ind + e.v);
                        gen_le64(0);
                    } else {
                        gen_addr64(e.sym ? VT_SYM : 0, e.sym, e.v);
                    }
                } else if (size == 4) {
                    gen_expr32(&e);''')
    labels = 'static void asm_free_labels(TCCState *st)'
    replace(labels, Path(__file__).with_name('ktcc_subsections.c').read_text() + '\n' + labels)
    replace('sec = st->sections[s->r];', 'sec = asm_label_section(st, s->r);')
    # Record the final attributes even if an early reference has already
    # allocated the ELF entry. C and assembler symbols share the same table.
    replace('''        if (s->r) {
            if (s->r == SHN_ABS)''','''        if (s->r == SHN_COMMON) {
            k64_put_common(s, s->jnext, s->asm_size);
        } else if (s->r) {
            if (s->r == SHN_ABS)''')
    replace('            put_extern_sym2(s, sec, s->jnext, 0, 0);', '''            put_extern_sym2(s, sec, s->jnext, s->asm_size, 0);
            Elf64_Sym *es = (Elf64_Sym *)symtab_section->data + s->c;
            int type = s->type.t & VT_BTYPE;
            es->st_info = ELF64_ST_INFO((s->type.t & VT_STATIC) ? STB_LOCAL :
                       (s->type.t & VT_WEAK) ? STB_WEAK : STB_GLOBAL,
                       type == VT_FUNC ? STT_FUNC : type == VT_VOID ? STT_NOTYPE : STT_OBJECT);
            es->st_other = (s->type.t & VT_VIS_MASK) >> VT_VIS_SHIFT;''')
    first = source.index('    case TOK_ASMDIR_size:')
    last = source.index('    case TOK_ASMDIR_type:', first)
    replace(source[first:last], '''    case TOK_ASMDIR_size:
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
''')
    replace('''                sym->type.t = (sym->type.t & ~VT_BTYPE) | VT_FUNC;
            }''', '''                sym->type.t = (sym->type.t & ~VT_BTYPE) | VT_FUNC;
            } else if (!strcmp(newtype, "object") || !strcmp(newtype, "STT_OBJECT")) {
                sym->type.t = (sym->type.t & ~VT_BTYPE) | VT_INT;
            } else if (!strcmp(newtype, "notype") || !strcmp(newtype, "STT_NOTYPE")) {
                sym->type.t = (sym->type.t & ~VT_BTYPE) | VT_VOID;
            }''')
    replace('    case TOK_ASMDIR_globl:', '''    case TOK_ASMDIR_comm:
    case TOK_ASMDIR_lcomm:
        asm_common(s1, tok == TOK_ASMDIR_lcomm);
        break;
    case TOK_ASMDIR_local:
    case TOK_ASMDIR_globl:''')
    replace('if (tok1 != TOK_ASMDIR_hidden)\n                sym->type.t &= ~VT_STATIC;',
            '''if (tok1 == TOK_ASMDIR_local)
                sym->type.t = (sym->type.t & ~VT_WEAK) | VT_STATIC;
            else if (tok1 != TOK_ASMDIR_hidden)
                sym->type.t &= ~VT_STATIC;''')
    replace('''            next();
            sym = label_find(tok);
            if (!sym) {
                sym = label_push(&s1->asm_labels, tok, 0);
                sym->type.t = VT_VOID;
            }
\t    if (tok1''', '''            next();
            if (tok < TOK_IDENT)
                expect("symbol");
            sym = label_find(tok);
            if (!sym) {
                sym = label_push(&s1->asm_labels, tok, 0);
                sym->type.t = VT_VOID;
            }
\t    if (tok1''')
    replace('''            const char *newtype;

            next();
            sym = label_find(tok);''','''            const char *newtype;

            next();
            if (tok < TOK_IDENT)
                expect("symbol");
            sym = label_find(tok);''')
    macros = Path(__file__).with_name('ktcc_macros.c').read_text()
    marker = 'static void asm_parse_directive(TCCState *s1)'
    replace(marker, HELPERS + '\n' + macros + '\n' + marker)
    first = source.index('    case TOK_ASMDIR_rept:')
    last = source.index('    case TOK_ASMDIR_org:', first)
    replace(source[first:last], '''    case TOK_ASMDIR_rept:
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
''')
    first = source.index('static void use_section(TCCState')
    last = source.index('/* Common data is coalesced', first)
    replace(source[first:last], Path(__file__).with_name('ktcc_sections.c').read_text() + '\n')
    replace('    int n, offset, v, size, tok1;', '    int n, size, tok1;')
    replace('    uint8_t *ptr;\n', '')
    first = source.index('    case TOK_ASMDIR_align:')
    last = source.index('    case TOK_ASMDIR_quad:', first)
    replace(source[first:last], DIRECTIVE_CASES + '''    case TOK_ASMDIR_align:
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
''')
    first = source.index('    case TOK_ASMDIR_org:', source.index('    case TOK_ASMDIR_endr:'))
    last = source.index('    case TOK_ASMDIR_comm:', first)
    replace(source[first:last], '')
    first = source.index('    case TOK_ASMDIR_text:')
    last = source.index('    case TOK_ASMDIR_file:', first)
    replace(source[first:last], '''    case TOK_ASMDIR_text:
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
''')
    first = source.index('    case TOK_ASMDIR_section:')
    last = source.index('#ifdef TCC_TARGET_I386', first)
    replace(source[first:last], '''    case TOK_ASMDIR_section:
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
''')
    replace('                ind += size;\n            }\n            if (tok', '''                if (e.sym || e.v)
                    tcc_error("nonzero initializer in NOBITS section");
                if ((unsigned)ind > KT_OBJECT_LIMIT-size)
                    tcc_error("assembly data too large");
                ind += size;
            }
            if (tok''')
    first = source.index('    case TOK_ASMDIR_fill:')
    last = source.index('    case TOK_ASMDIR_rept:', first)
    replace(source[first:last], '''    case TOK_ASMDIR_fill:
        asm_fill(s1);
        break;
''')
    replace('''                for(i = 0; i < size; i++)
                    g(p[i]);''', '''                for(i = 0; i < size; i++) {
                    if (sec->sh_type != SHT_NOBITS)
                        g(p[i]);
                    else if (p[i] || (unsigned)ind >= KT_OBJECT_LIMIT)
                        tcc_error("invalid string in NOBITS section");
                    else
                        ind++;
                }''')
    replace('                asm_opcode(s1, opcode);', '''                if (cur_text_section->sh_type == SHT_NOBITS)
                    tcc_error("instruction in NOBITS section");
                asm_opcode(s1, opcode);''')
    # An expansion shares its caller's section stack. Top-level assembly
    # streams and separate inline strings must never leak section pointers.
    for call in ('ret = tcc_assemble_internal(s1, do_preprocess);', 'tcc_assemble_internal(s1, 0);'):
        replace('    '+call, '''    s1->asm_previous = NULL;
    s1->asm_section_depth = 0;
    ''' + call + '''
    if (s1->asm_section_depth)
        tcc_error("missing .popsection");''')
    replace('    int opcode;\n\n#if 0', '''    int opcode;
    AsmBranch branches[64];
    int depth = 0;

#if 0''')
    replace("    redo:\n        if (tok == '#') {", """    redo:
        if (tok >= TOK_ASMDIR_if && tok <= TOK_ASMDIR_endif) {
            asm_branch(s1, branches, &depth);
        } else if (depth && !branches[depth-1].active) {
            if (tok == TOK_ASMDIR_macro)
                tcc_free(asm_collect(TOK_ASMDIR_endm));
            else if (tok == TOK_ASMDIR_irp || tok == TOK_ASMDIR_irpc || tok == TOK_ASMDIR_rept)
                tcc_free(asm_collect(TOK_ASMDIR_endr));
            else
                asm_skip_statement();
        } else if (tok == '#') {""")
    replace('''                int n;
                next();
                n = asm_int_expr(s1);
                asm_new_label1(s1, opcode, 0, SHN_ABS, n);
                goto redo;''', '''                next();
                asm_assign(s1, opcode, 0);''')
    replace('''            /* instruction or label */
            opcode = tok;''', '''            AsmMacro *m = *asm_lookup(s1, tok);
            if (m) {
                asm_invoke(s1, m);
                goto statement_done;
            }
            /* instruction or label */
            opcode = tok;''')
    replace('''        /* end of line */
        if (tok != ';' && tok != TOK_LINEFEED)''', '''    statement_done:
        if (s1->asm_leaving)
            return 0;
        /* end of line */
        if (tok != ';' && tok != TOK_LINEFEED)''')
    replace('    asm_free_labels(s1);', '''    if (depth)
        tcc_error("missing .endif");''')
    # .rept recursively uses the same parser. Keep all labels in scope
    # until the containing assembly unit is finished.
    replace('    cur_text_section->data_offset = ind;\n\n    free_defines(define_start);',
            '    asm_free_labels(s1);\n    asm_macro_clear(s1);\n    cur_text_section->data_offset = ind;\n    if (asm_finish_parts(s1)) ret = -1;\n\n    free_defines(define_start);')
    replace('    int saved_parse_flags;', '    Section *saved_section = cur_text_section;\n    int saved_parse_flags;')
    replace('    tcc_close();\n\n    parse_flags = saved_parse_flags;',
            '    asm_free_labels(s1);\n    if (asm_part(s1, cur_text_section->sh_num))\n        use_section1(s1, saved_section);\n    tcc_close();\n\n    parse_flags = saved_parse_flags;')
    return source


COMPARISON = '''    asm_expr_sum(s1, pe);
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
}'''


HELPERS = '''/* Common data is coalesced by the normal ELF linker. Local declarations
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
'''


DIRECTIVE_CASES = '''    case TOK_ASMDIR_set:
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
'''
