/* Inline-asm slots 16..31 are hardware XMM numbers. The expression
   allocator has a smaller register set (including ST0 at slot 24).
   Never pass the asm slot number to the expression allocator. */
static int k64_xmm_size(SValue *sv)
{
    int align, size, bt = sv->type.t & VT_BTYPE;
    if ((sv->type.t & (VT_BITFIELD | VT_ARRAY | VT_VLA)) ||
        bt == VT_LDOUBLE || bt == VT_FUNC ||
        (bt == VT_STRUCT && !(sv->r & VT_LVAL)))
        return 0;
    size = type_size(&sv->type, &align);
    return size == 4 || size == 8 || size == 16 ? size : 0;
}

/* save_regs has already spilled live C expressions. Do these moves
   before loading GPR inputs and after writing GPR outputs, so RAX is
   free even when the template binds it to an operand. */
static void k64_xmm_move(ASMOperand *op, int output)
{
    SValue sv = *op->vt;
    int reg = op->reg - TREG_XMM0, size = k64_xmm_size(&sv);
    int local = 0, immediate = !(sv.r & VT_LVAL), offset = sv.c.i;
    int location = sv.r & VT_VALMASK;
    int rex = reg >= 8 ? 4 : 0;

    if (!size || (output && immediate))
        tcc_error("invalid XMM operand");
    if (immediate) {
        /* Keep the representation of floating constants, including -0. */
        sv.type.t = size == 4 ? VT_INT : VT_LLONG;
        load(TREG_RAX, &sv);
        if (size == 8)
            rex |= 8;
    } else if (location == VT_LOCAL) {
        local = 1;
    } else {
        sv.type.t = VT_PTR;
        if (location == VT_LLOCAL) {
            sv.r = VT_LOCAL | VT_LVAL;
        } else if (location == VT_CONST) {
            sv.r &= ~VT_LVAL;
        } else {
            tcc_error("invalid XMM address");
        }
        load(TREG_RAX, &sv);
    }

    /* MOVD / MOVQ / MOVDQU. Memory transfers use exactly the C width
       and never require alignment, even for a packed vector field. */
    g(size == 16 || (size == 8 && !output && !immediate) ? 0xf3 : 0x66);
    if (rex)
        g(0x40 | rex);
    g(0x0f);
    if (size == 16)
        g(output ? 0x7f : 0x6f);
    else if (size == 8 && !immediate)
        g(output ? 0xd6 : 0x7e);
    else
        g(output ? 0x7e : 0x6e);
    reg = (reg & 7) << 3;
    if (!local) {
        g(reg | (immediate ? 0xc0 : 0)); /* RAX or [RAX] */
    } else if (offset == (signed char)offset) {
        g(reg | 0x45);
        g(offset);
    } else {
        g(reg | 0x85);
        gen_le32(offset);
    }
}
