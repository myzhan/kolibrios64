/* Integer builtins shared by the guest compiler, libtcc and the host seed.
   Inserted into tccgen.c immediately before unary(). */
enum { K64_BSWAP, K64_CLZ, K64_CTZ, K64_FFS, K64_POPCOUNT, K64_PARITY };

static uint64_t k64_fold_bits(int op, int width, uint64_t x)
{
    uint64_t result = 0;
    int i;
    if (width < 64)
        x &= ((uint64_t)1 << width) - 1;
    if (op == K64_BSWAP) {
        for (i = 0; i < width; i += 8) {
            result = (result << 8) | (x & 255);
            x >>= 8;
        }
    } else if (op == K64_CLZ) {
        for (i = width - 1; i >= 0 && !(x >> i); --i)
            ++result;
    } else if (op == K64_CTZ || op == K64_FFS) {
        if (!x)
            return op == K64_FFS ? 0 : width;
        while (!(x & 1)) {
            x >>= 1;
            ++result;
        }
        if (op == K64_FFS)
            ++result;
    } else {
        while (x) {
            x &= x - 1;
            ++result;
        }
        if (op == K64_PARITY)
            result &= 1;
    }
    return result;
}

/* Use only baseline x86-64. BSF and BSR leave their result undefined for
   zero, so select a replacement while their zero flag is still live. */
static void k64_emit_bits(int op, int width)
{
    if (op == K64_BSWAP) {
        if (width == 64)
            g(0x48);
        o(0xc80f);                  /* bswap eax/rax */
        if (width == 16)
            o(0x10e8c1);            /* shr eax,16 */
    } else if (op == K64_CLZ || op == K64_CTZ || op == K64_FFS) {
        if (width == 64)
            g(0x48);
        o(op == K64_CLZ ? 0xc0bd0f : 0xc0bc0f); /* bsr/bsf eax,eax */
        g(0xba);                    /* mov edx,zero result before adjustment */
        gen_le32(op == K64_CLZ ? width * 2 - 1 : op == K64_FFS ? -1 : width);
        o(0xc2440f);                /* cmovz eax,edx */
        if (op == K64_CLZ) {
            o(0xf083);              /* xor eax,width-1 */
            g(width - 1);
        } else if (op == K64_FFS)
            o(0xc0ff);              /* inc eax */
    } else {
        int loop, skip;
        o(0xc931);                  /* xor ecx,ecx */
        if (width == 64)
            g(0x48);
        o(0xc085);                  /* test eax,eax */
        g(0x74);                    /* jz done */
        skip = ind;
        g(0);
        loop = ind;
        o(0xc1ff);                  /* inc ecx */
        if (width == 64)
            g(0x48);
        o(0xff508d);                /* lea edx,[rax-1] */
        if (width == 64)
            g(0x48);
        o(0xd021);                  /* and eax,edx */
        g(0x75);                    /* jnz loop */
        g(loop - ind - 1);
        cur_text_section->data[skip] = ind - skip - 1;
        o(0xc889);                  /* done: mov eax,ecx */
        if (op == K64_PARITY)
            o(0x01e083);            /* and eax,1 */
    }
}

static void k64_bit_builtin(int op, int width)
{
    CType input;
    int bt;
    input.t = VT_UNSIGNED | (width == 64 ? VT_LLONG : width == 16 ? VT_SHORT : VT_INT);
    input.ref = NULL;
    next();
    skip('(');
    expr_eq();
    skip(')');
    bt = vtop->type.t & VT_BTYPE;
    if (!is_integer_btype(bt) && bt != VT_ENUM && bt != VT_BOOL)
        tcc_error("integer argument required for bit builtin");
    if ((vtop->r & (VT_VALMASK | VT_LVAL | VT_SYM)) == VT_CONST) {
        gen_cast(&input);
        vtop->c.i = k64_fold_bits(op, width, vtop->c.i);
    } else if (!nocode_wanted) {
        /* Preserve other operands across the fixed RAX, RCX and RDX
           scratch registers. Load the actual source width exactly once. */
        save_regs(1);
        if (vtop->r & VT_MUSTCAST)
            gen_cast(&input);
        gv(RC_RAX);
        if (width == 64 && (vtop->type.t & VT_BTYPE) != VT_LLONG) {
            if (vtop->type.t & VT_UNSIGNED)
                o(0xc089);          /* mov eax,eax (discard stale high bits) */
            else
                o(0xc06348);        /* movsxd rax,eax */
        }
        k64_emit_bits(op, width);
        vtop->r = TREG_RAX;
        vtop->r2 = VT_CONST;
    }
    vtop->type.t = op == K64_BSWAP ? input.t : VT_INT;
    vtop->type.ref = NULL;
}
