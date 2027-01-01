"""Long-mode register and addressing support for KTCC's original assembler."""
from ktcc_simd import replace_once


def tokens(s):
    names = ['spl', 'bpl', 'sil', 'dil', 'rip']
    # Match the original OP_REG8..OP_REG64 bit order in groups of eight.
    names += [f'r{i}{width}' for width in ('b', 'w', 'd', '') for i in range(8, 16)]
    s = replace_once(s, 'DEF_ASM(xmm15)', 'DEF_ASM(xmm15)' +
                     ''.join(f'\n DEF_ASM({name})' for name in names))
    return replace_once(s, 'DEF_ASM(movslq)', '''DEF_ASM(movslq)
 DEF_ASM(movsbq)
 DEF_ASM(movswq)
 DEF_ASM(movzbq)
 DEF_ASM(movzwq)''')


def instructions(s):
    # Long mode needs a full moffs64 address for A0..A3. Use ModRM instead.
    # INC/DEC short forms are REX prefixes in this mode.
    for line in ('DEF_ASM_OP2(movb, 0xa0', 'DEF_ASM_OP2(movb, 0xa2',
                 'DEF_ASM_OP1(incw, 0x40', 'DEF_ASM_OP1(decw, 0x48'):
        match, = [l for l in s.splitlines(True) if line in l]
        s = replace_once(s, match, '')
    s = replace_once(s, '0xc6, 0, OPC_MODRM | OPC_BWLQ, OPT_IM,',
                     '0xc6, 0, OPC_MODRM | OPC_BWLQ, OPT_IMNO64,')
    for count in (2, 3):
        s = replace_once(s, f'DEF_ASM_OP{count}(imulw, 0x69, 0, OPC_MODRM | OPC_WLQ, OPT_IMW,',
                         f'DEF_ASM_OP{count}(imulw, 0x69, 0, OPC_MODRM | OPC_WLQ, OPT_IMNO64,')
    s = replace_once(s, 'OPC_REG | OPC_WLQ, OPT_REG64))', 'OPC_REG | OPC_WLQ, OPT_REGW))')
    s = replace_once(s, 'DEF_ASM_OP1(bswap, 0x0fc8, 0, OPC_REG, OPT_REG32 )',
                     '''DEF_ASM_OP1(bswap, 0x0fc8, 0, OPC_REG, OPT_REG32)
ALT(DEF_ASM_OP1(bswap, 0x0fc8, 0, OPC_REG, OPT_REG64))
    DEF_ASM_OP1(bswapq, 0x0fc8, 0, OPC_REG, OPT_REG64)
    DEF_ASM_OP1(bswapl, 0x0fc8, 0, OPC_REG, OPT_REG32)
    DEF_ASM_OP2(movabsq, 0xb8, 0, OPC_REG, OPT_IM64, OPT_REG64)''')
    return replace_once(s, '''ALT(DEF_ASM_OP2(movslq, 0x4863, 0, OPC_MODRM, OPT_REG32 | OPT_EA, OPT_REG))
ALT(DEF_ASM_OP2(movzbw, 0x0fb6, 0, OPC_MODRM | OPC_WL, OPT_REG8 | OPT_EA, OPT_REGW))''',
'''ALT(DEF_ASM_OP2(movslq, 0x63, 0, OPC_MODRM, OPT_REG32 | OPT_EA, OPT_REG64))
ALT(DEF_ASM_OP2(movsbq, 0x0fbe, 0, OPC_MODRM, OPT_REG8 | OPT_EA, OPT_REG64))
ALT(DEF_ASM_OP2(movswq, 0x0fbf, 0, OPC_MODRM, OPT_REG16 | OPT_EA, OPT_REG64))
ALT(DEF_ASM_OP2(movzbq, 0x0fb6, 0, OPC_MODRM, OPT_REG8 | OPT_EA, OPT_REG64))
ALT(DEF_ASM_OP2(movzwq, 0x0fb7, 0, OPC_MODRM, OPT_REG16 | OPT_EA, OPT_REG64))
ALT(DEF_ASM_OP2(movzbw, 0x0fb6, 0, OPC_MODRM | OPC_D16, OPT_REG8 | OPT_EA, OPT_REG16))
ALT(DEF_ASM_OP2(movzbl, 0x0fb6, 0, OPC_MODRM, OPT_REG8 | OPT_EA, OPT_REG32))''')


def encoder(s):
    def patch(old, new):
        nonlocal s
        s = replace_once(s, old, new)

    patch('    uint8_t shift;', '''    uint8_t shift;
    uint8_t addr_size, rip;
    uint8_t low_byte, high_byte; /* SPL..DIL require REX, AH..BH forbid it */''')
    patch('    indir = 0;', '''    op->reg = op->reg2 = -1;
    op->addr_size = op->rip = op->low_byte = op->high_byte = 0;
    indir = 0;''')
    patch('            op->reg = reg & 7;', '''            op->reg = reg & 7;
            op->high_byte = tok >= TOK_ASM_ah && tok <= TOK_ASM_bh;''')
    patch('        } else if (tok >= TOK_ASM_xmm8', '''        } else if (tok >= TOK_ASM_r8b && tok <= TOK_ASM_r15) {
            reg = tok - TOK_ASM_r8b;
            op->reg = 8 + (reg & 7);
            op->type = OP_REG8 << (reg >> 3);
        } else if (tok >= TOK_ASM_spl && tok <= TOK_ASM_dil) {
            op->reg = 4 + tok - TOK_ASM_spl;
            op->type = OP_REG8;
            op->low_byte = 1;
        } else if (tok >= TOK_ASM_xmm8''')
    start = s.index('static int asm_parse_reg(void)')
    end = s.index('static void parse_operand', start)
    s = s[:start] + '''static int asm_parse_reg(Operand *op, int index)
{
    int reg, size = 64;
    skip('%');
    if (tok >= TOK_ASM_eax && tok <= TOK_ASM_edi) {
        reg = tok - TOK_ASM_eax;
        size = 32;
    } else if (tok >= TOK_ASM_rax && tok <= TOK_ASM_rdi) {
        reg = tok - TOK_ASM_rax;
    } else if (tok >= TOK_ASM_r8d && tok <= TOK_ASM_r15d) {
        reg = tok - TOK_ASM_r8d + 8;
        size = 32;
    } else if (tok >= TOK_ASM_r8 && tok <= TOK_ASM_r15) {
        reg = tok - TOK_ASM_r8 + 8;
    } else if (!index && tok == TOK_ASM_rip) {
        op->rip = 1;
        reg = -1;
    } else {
        expect("address register");
    }
    if (index && (reg == 4 || op->rip))
        tcc_error("invalid index register");
    if (op->addr_size && op->addr_size != size)
        tcc_error("mixed address register sizes");
    op->addr_size = size;
    next();
    return reg;
}

''' + s[end:]
    patch("if (tok == '%') {\n                unget_tok", "if (tok == '%' || tok == ',') {\n                unget_tok")
    patch('op->reg = asm_parse_reg();', 'op->reg = asm_parse_reg(op, 0);')
    patch('op->reg2 = asm_parse_reg();', 'op->reg2 = asm_parse_reg(op, 1);')
    patch('if (op->reg == -1 && op->reg2 == -1)\n            op->type',
          'if (!op->rip && op->reg == -1 && op->reg2 == -1)\n            op->type')
    patch('                *rip_end = ind;', '''                *rip_end = ind;
            } else if (op->rip) {
                g(0x05 + (reg << 3));
                gen_le32(op->e.v);''')
    patch('    /* generate data16 prefix if needed */', '''    /* Check explicit register widths before stripping REX bits. The
       shift count in CL is independent of the operand size. */
    if (pa->instr_type & OPC_WLQ) {
        int stack_op = opcode >= TOK_ASM_pushw && opcode <= TOK_ASM_pop;
        for (i = 0; i < nb_ops; i++) {
            int width = ops[i].type & OP_REG;
            if (width && !(op_type[i] & OP_CL) &&
                (reg_to_size[width] != s || (stack_op && s == 2)))
                tcc_error("incorrect register size");
            if (s == 3 && pa->op_type[i] == OPT_IMNO64 && !ops[i].e.sym &&
                ops[i].e.v != (uint64_t)(int64_t)(int32_t)ops[i].e.v)
                tcc_error("expected sign-extended 32-bit immediate");
        }
    }
    /* generate data16 prefix if needed */''')
    patch('    /* generate data16 prefix if needed */', '''    for (i = 0; i < nb_ops; ++i)
        if (ops[i].addr_size == 32)
            g(0x67);
    /* generate data16 prefix if needed */''')
    patch('''#ifdef TCC_TARGET_X86_64
    else if (s == 3) {
        /* generate REX prefix */
        if ((opcode != TOK_ASM_push && opcode != TOK_ASM_pop)
            || !(ops[0].type & OP_REG64))
            g(0x48);
    }
#endif
''', '')
    patch('    v = pa->opcode;', '''    unsigned opcode_rex = 0;
    v = pa->opcode;''')
    patch('                v += ops[i].reg;', '''                opcode_rex = ops[i].reg >= 8;
                v += ops[i].reg & 7;''')

    # Extended clobbers must preserve the SysV nonvolatile registers.
    # Keep KTCC's existing eight-register allocator for constraint outputs.
    patch('#define NB_SAVED_REGS 3', '#define NB_SAVED_REGS 7')
    patch('{ 3, 6, 7 };', '{ 3, 6, 7, 12, 13, 14, 15 };')
    for base in ('0x50', '0x58'):
        patch(f'                g({base} + reg);', f'''                if (reg >= 8)
                    g(0x41);
                g({base} + (reg & 7));''')
    patch('        reg -= TOK_ASM_rax;', '''        reg -= TOK_ASM_rax;
    } else if (reg >= TOK_ASM_r8b && reg <= TOK_ASM_r15) {
        reg = 8 + ((reg - TOK_ASM_r8b) & 7);
    } else if (reg >= TOK_ASM_spl && reg <= TOK_ASM_dil) {
        reg = 4 + reg - TOK_ASM_spl;
    } else if (reg >= TOK_ASM_al && reg <= TOK_ASM_bh) {
        reg = (reg - TOK_ASM_al) & 3;''')
    patch('%d(%%ebp)', '%d(%%rbp)')
    patch('get_tok_str(TOK_ASM_eax + reg, NULL)', 'get_tok_str(TOK_ASM_rax + reg, NULL)')
    patch('else if ((sv->type.t & VT_BTYPE) == VT_LLONG)', '''else if ((sv->type.t & VT_BTYPE) == VT_LLONG ||
                 (sv->type.t & VT_BTYPE) == VT_PTR)''')
    patch('''        if (size == 1 && reg >= 4)
            size = 4;

        if (modifier == 'b') {
            if (reg >= 4)
                tcc_error("cannot use byte register");''', '''
        if (modifier == 'b') {''')
    patch('reg = TOK_ASM_al + reg;', 'reg = reg < 4 ? TOK_ASM_al + reg : TOK_ASM_spl + reg - 4;')
    return s
