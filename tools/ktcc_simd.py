"""Extend the original KTCC x86-64 assembler tables and ModRM encoder."""
import re


def replace_once(s, old, new):
    assert s.count(old) == 1, old
    return s.replace(old, new)


def tokens(s):
    # Keep the original eight-entry register groups contiguous.
    marker = 'DEF_ASM(db7)'
    return replace_once(s, marker, marker + ''.join(f'\n DEF_ASM(xmm{r})' for r in range(8, 16)))


def instructions(s):
    # Keep original MMX encodings and add the corresponding 66-prefixed
    # XMM forms. ALT shares a mnemonic token with the first definition.
    tail = []
    xmm, rm, mem, imm = 'OPT_SSE', 'OPT_EA | OPT_SSE', 'OPT_MEM', 'OPT_IM8'
    seen = set(re.findall(r'DEF_ASM_OP\d\((\w+),', s))

    def add(name, opcode, *args, group=0):
        line = f'DEF_ASM_OP{len(args)}({name}, {opcode:#x}, {group}, OPC_MODRM, {", ".join(args)})'
        tail.append(f'ALT({line})' if name in seen else '    ' + line)
        seen.add(name)

    # These two entries in TinyCC 0.9.26 declare XMM but emit MMX.
    for name in ('pavgb', 'pavgw'):
        s, count = re.subn(r'(DEF_ASM_OP2\('+name+r',[^\n]+)', lambda m: m[1].replace(xmm, 'OPT_MMX'), s)
        assert count == 1
    for name, code, group, operands in re.findall(
            r'DEF_ASM_OP2\((\w+), (0x\w+), (\d), OPC_MODRM, ([^)]*OPT_MMX[^)]*)\)', s):
        if name != 'movq':
            add(name, int(code, 16) | 0x660000, *operands.strip().replace('OPT_MMX', xmm).split(', '),
                group=int(group))

    # Remove the original MOV* entries, which incorrectly accept a GPR
    # instead of an XMM register or memory. Replace their token definitions.
    for name, load, store in [('movups', 0x0f10, 0x0f11), ('movaps', 0x0f28, 0x0f29),
                              ('movhps', 0x0f16, 0x0f17), ('movlps', 0x0f12, 0x0f13),
                              ('movdqu', 0xf30f6f, 0xf30f7f), ('movdqa', 0x660f6f, 0x660f7f),
                              ('movapd', 0x660f28, 0x660f29), ('movupd', 0x660f10, 0x660f11),
                              ('movss', 0xf30f10, 0xf30f11), ('movsd', 0xf20f10, 0xf20f11),
                              ('movq', 0xf30f7e, 0x660fd6)]:
        if name in ('movups', 'movaps', 'movhps'):
            s, count = re.subn(r'^.*DEF_ASM_OP2\('+name+r',.*\n', '', s, flags=re.M)
            assert count == 2
            seen.remove(name)
        add(name, load, mem if name in ('movhps','movlps') else rm, xmm)
        add(name, store, xmm, mem)
    # The memory cases have already matched above. Mark the GPR as
    # the r/m field for both directions, including XMM -> GPR.
    add('movq', 0x660f6e, 'OPT_EA | OPT_REG64', xmm)
    add('movq', 0x660f7e, xmm, 'OPT_EA | OPT_REG64')
    add('movntdqa', 0x660f382a, mem, xmm)
    add('cvtss2si', 0xf30f2d, rm, 'OPT_REG32')
    add('cvttss2si', 0xf30f2c, rm, 'OPT_REG32')
    for i, op in enumerate(('pminsb','pminsd','pminuw','pminud','pmaxsb','pmaxsd','pmaxuw','pmaxud')):
        add(op, 0x660f3838 + i, rm, xmm)
    add('movntdq', 0x660fe7, xmm, mem)
    add('movntps', 0x0f2b, xmm, mem)
    add('pmovmskb', 0x660fd7, xmm, 'OPT_REG32')
    add('movmskps', 0x0f50, xmm, 'OPT_REG32')
    for name, code in [('pshufd', 0x660f70), ('pshufhw', 0xf30f70), ('pshuflw', 0xf20f70),
                       ('shufps', 0x0fc6), ('palignr', 0x660f3a0f)]:
        add(name, code, imm, rm, xmm)
    add('pslldq', 0x660f73, imm, xmm, group=7)
    add('psrldq', 0x660f73, imm, xmm, group=3)
    for name, code in [('paddq', 0x660fd4), ('psubq', 0x660ffb), ('punpcklqdq', 0x660f6c),
                       ('punpckhqdq', 0x660f6d), ('pmuludq', 0x660ff4), ('pmulhuw', 0x660fe4),
                       ('psadbw', 0x660ff6), ('pshufb', 0x660f3800), ('pmaddubsw', 0x660f3804),
                       ('pmulhrsw', 0x660f380b), ('pcmpeqq', 0x660f3829), ('pmulld', 0x660f3840),
                       ('andps', 0x0f54), ('andnps', 0x0f55), ('orps', 0x0f56), ('xorps', 0x0f57)]:
        add(name, code, rm, xmm)
    s = replace_once(s, 'DEF_ASM_OP2(rcpss, 0x0f53', 'DEF_ASM_OP2(rcpss, 0xf30f53')
    for suffix, prefix in [('ss', 0xf30000), ('sd', 0xf20000), ('pd', 0x660000)]:
        for op, opcode in [('add', 0x58), ('sub', 0x5c), ('mul', 0x59), ('div', 0x5e),
                           ('min', 0x5d), ('max', 0x5f), ('sqrt', 0x51)]:
            add(op + suffix, prefix | 0x0f00 | opcode, rm, xmm)
    for op, opcode in [('andpd', 0x54), ('andnpd', 0x55), ('orpd', 0x56), ('xorpd', 0x57)]:
        add(op, 0x660f00 | opcode, rm, xmm)
    add('cvtss2sd', 0xf30f5a, rm, xmm)
    add('cvtsd2ss', 0xf20f5a, rm, xmm)
    for group, name in enumerate(('prefetchnta', 'prefetcht0', 'prefetcht1', 'prefetcht2')):
        add(name, 0x0f18, mem, group=group)
    return replace_once(s, '#undef ALT', '\n'.join(tail) + '\n\n#undef ALT')


def encoder(s):
    def patch(old, new):
        nonlocal s
        s = replace_once(s, old, new)
    patch('TOK_ASM_alllast TOK_ASM_pxor', 'TOK_ASM_alllast TOK_ASM_prefetcht2')
    patch('    uint16_t opcode;', '    uint32_t opcode;')
    patch('    OPT_COMPOSITE_FIRST,', '    OPT_MEM,\n    OPT_COMPOSITE_FIRST,')
    patch('            case OPT_IM:', '''            case OPT_MEM:
                v = OP_EA;
                break;
            case OPT_IM:''')
    patch('        } else if (tok >= TOK_ASM_dr0', '''        } else if (tok >= TOK_ASM_xmm8 && tok <= TOK_ASM_xmm15) {
            op->type = OP_SSE;
            op->reg = tok - TOK_ASM_xmm8 + 8;
        } else if (tok >= TOK_ASM_dr0''')
    patch('    reg = ts->tok;', '''    reg = ts->tok;
    if (reg >= TOK_ASM_xmm0 && reg <= TOK_ASM_xmm7) {
        clobber_regs[TREG_XMM0 + reg - TOK_ASM_xmm0] = 1;
        return;
    }
    if (reg >= TOK_ASM_xmm8 && reg <= TOK_ASM_xmm15) {
        clobber_regs[TREG_XMM0 + 8 + reg - TOK_ASM_xmm8] = 1;
        return;
    }''')
    patch('''    op1 = v >> 8;
    if (op1)
        g(op1);
    g(v);''', '''    /* REX.R and REX.B depend on the final ModRM operand order. */
    unsigned encoding = v;''')
    patch('        asm_modrm(reg, &ops[modrm_index], &rip_end);\n    }', '''    }

    /* A single REX follows all legacy prefixes. W is implicit for
       push/pop and explicit for the widening integer moves. */
    unsigned rex = opcode_rex;
    int force_rex = 0, high_byte = 0;
    if ((s == 3 && !(opcode >= TOK_ASM_pushw && opcode <= TOK_ASM_pop)) ||
        opcode == TOK_ASM_movabsq || opcode == TOK_ASM_bswapq ||
        (opcode == TOK_ASM_bswap && (ops[0].type & OP_REG64)) ||
        (opcode >= TOK_ASM_movslq && opcode <= TOK_ASM_movzwq))
        rex |= 8;
    for (i = 0; i < nb_ops; ++i) {
        force_rex |= ops[i].low_byte;
        high_byte |= ops[i].high_byte;
    }
    if (encoding > 0xffffff)
        g(encoding >> 24);
    else if (encoding > 0xffff)
        g(encoding >> 16);
    if (pa->instr_type & OPC_MODRM) {
        Operand *rm = &ops[modrm_index];
        if (reg >= 8)
            rex |= 4;
        if (rm->reg >= 8)
            rex |= 1;
        if (rm->reg2 >= 8)
            rex |= 2;
        if ((encoding == 0x660f6e || encoding == 0x660f7e) && (rm->type & OP_REG64))
            rex |= 8;
    }
    if (rex || force_rex) {
        if (high_byte)
            tcc_error("high byte register cannot be encoded with REX");
        g(0x40 | rex);
    }
    if (encoding > 0xffffff)
        g(encoding >> 16);
    if (encoding > 0xff)
        g(encoding >> 8);
    g(encoding);
    if (pa->instr_type & OPC_MODRM) {
        Operand *rm = &ops[modrm_index];
        if (rm->reg >= 8)
            rm->reg &= 7;
        if (rm->reg2 >= 8)
            rm->reg2 &= 7;
        asm_modrm(reg & 7, rm, &rip_end);
    }''')
    return s


def constraints(s, helpers):
    """Add XMM allocation to the upstream two-mask inline asm allocator."""
    def patch(old, new):
        nonlocal s
        s = replace_once(s, old, new)

    patch('/* return the constraint priority', helpers + '\n/* return the constraint priority')
    patch("        case 'r':\n            pr = 3;", "        case 'x':\n        case 'r':\n            pr = 3;")
    patch('if ((unsigned)k >= i || i < nb_outputs)', 'if ((unsigned)k >= nb_outputs || i < nb_outputs)')
    patch("        case 'q':\n            /* eax", """        case 'x':
            if (k64_xmm_size(op->vt)) {
                for (reg = TREG_XMM0; reg < NB_ASM_REGS; ++reg)
                    if (!is_reg_allocated(reg))
                        goto reg_found;
            }
            goto try_next;
        case 'q':
            /* eax""")
    patch("        case 'm':\n        case 'g':\n            /* nothing", """        case 'm':
        case 'g':
            /* An xm input can fall back to memory when every XMM
               register is live. Materialize a non-addressable value
               once, before any of the template's input moves. */
            if (c == 'm' && strchr(op->constraint, 'x')) {
                if (op->vt->type.t & VT_BITFIELD)
                    goto try_next;
                if (!(op->vt->r & VT_LVAL)) {
                    if (!k64_xmm_size(op->vt))
                        goto try_next;
                    vpushv(op->vt);
                    gv(is_float(vtop->type.t) ? RC_FLOAT : RC_INT);
                    save_regs(0);
                    *op->vt = *vtop;
                    vpop();
                }
            }
            /* nothing""")
    patch('            operands[op->input_index].reg = op->reg;', '''            if (op->reg >= TREG_XMM0 &&
                (op->is_rw || k64_xmm_size(op->vt) != k64_xmm_size(operands[op->input_index].vt)))
                tcc_error("incompatible matching XMM constraint");
            operands[op->input_index].reg = op->reg;''')
    patch('    for(i=0;i<nb_operands;i++) {\n        op = &operands[i];\n        if (op->reg >= 0 &&',
          '    for(i=0;i<nb_outputs;i++) {\n        op = &operands[i];\n        if (op->reg >= 0 && op->reg < TREG_XMM0 &&')
    patch('        /* choose register operand size */', '''        if (reg >= TREG_XMM0) {
            if (modifier && modifier != 'x')
                tcc_error("invalid XMM operand modifier");
            snprintf(buf, sizeof(buf), "%%xmm%d", reg - TREG_XMM0);
            cstr_cat(add_str, buf, -1);
            return;
        }
        if (modifier == 'x')
            tcc_error("expected XMM register");
        /* choose register operand size */''')
    patch('        /* generate load code */', '''        for (i = 0; i < nb_operands; ++i) {
            op = &operands[i];
            if (op->reg >= TREG_XMM0 && (i >= nb_outputs || op->is_rw))
                k64_xmm_move(op, 0);
        }
        /* generate load code */''')
    assert s.count('            if (op->reg >= 0) {') == 2
    s = s.replace('            if (op->reg >= 0) {',
                  '            if (op->reg >= 0 && op->reg < TREG_XMM0) {')
    patch('        /* generate reg restore code */', '''        for (i = 0; i < nb_outputs; ++i)
            if (operands[i].reg >= TREG_XMM0)
                k64_xmm_move(operands + i, 1);
        /* generate reg restore code */''')
    return s


def inline_operands(s):
    s = replace_once(s, "*str == 'b' || *str == 'w' || *str == 'h'",
                     "*str == 'b' || *str == 'w' || *str == 'h' || *str == 'x' || *str == 'q'")
    # A saved indirect operand may name a complete 16-byte object. Do
    # not materialize it through an integer register before allocation.
    return replace_once(s, """                    !strchr(op->constraint, 'm')) {
                    gv(RC_INT);""", """                    !strchr(op->constraint, 'm') && !strchr(op->constraint, 'x') &&
                    (vtop->type.t & VT_BTYPE) != VT_STRUCT) {
                    gv(is_float(vtop->type.t) ? RC_FLOAT : RC_INT);""")
