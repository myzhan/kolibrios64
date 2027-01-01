"""K64 changes to the original TinyCC assembler, shared by all three drivers."""

from pathlib import Path

DIRECTIVES = ('include', 'set', 'equ', 'equiv', 'if', 'ifeq', 'ifne', 'iflt', 'ifle',
              'ifgt', 'ifge', 'ifdef', 'ifndef', 'ifb', 'ifnb', 'ifc', 'ifnc', 'elseif', 'else', 'endif', 'error',
              'macro', 'endm', 'exitm', 'purgem', 'irp', 'irpc')


def patch(name, source):
    def replace(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Unexpected {name} at {old!r}')
        source = source.replace(old, new)

    if name == 'libtcc.c':
        replace('    gen_inline_functions();', '    gen_inline_functions();\n    asm_macro_clear(s1);')
        replace('    int bench = s1->do_bench;', '    int bench = s1->do_bench;\n    asm_macro_clear(s1);')
    if name == 'tcc.h':
        replace('    Sym *asm_labels;', '''    Sym *asm_labels;
    struct AsmMacro *asm_macros;
    unsigned asm_serial, asm_depth, asm_calls, asm_leaving;''')
        replace('typedef struct ExprValue {\n    uint32_t v;', 'typedef struct ExprValue {\n    uint64_t v;')
        replace('    int include_next_index; /* next search path */',
                '    int k64_asm_include;\n    int include_next_index; /* next search path */')
    if name == 'tcctok.h':
        replace(' DEF_ASMDIR(ascii)', ' DEF_ASMDIR(ascii)\n' +
                '\n'.join(f' DEF_ASMDIR({d})' for d in DIRECTIVES))
    if name == 'tccpp.c':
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
    replace('    case TOK_ASMDIR_align:', DIRECTIVE_CASES + '    case TOK_ASMDIR_align:')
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
            '    asm_free_labels(s1);\n    asm_macro_clear(s1);\n    cur_text_section->data_offset = ind;\n\n    free_defines(define_start);')
    replace('    tcc_assemble_internal(s1, 0);\n    tcc_close();',
            '    tcc_assemble_internal(s1, 0);\n    asm_free_labels(s1);\n    tcc_close();')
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


HELPERS = '''/* .set and .equ can reassign constants but cannot replace a code label.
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
