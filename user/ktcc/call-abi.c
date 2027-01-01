/* Assign the argument registers in source order. A two-lane aggregate
   uses either every required register or none. After a spill a later
   scalar can still fill the last register in either bank. */
static int k64_place_arguments(int *count, int *gp, int *fp, int *saved_sp)
{
    int stack[VSTACK_SIZE], bytes = 0, left, frame, i, size, align, n, r;
    int copy = 0, stack_align = 16;
    X86_64_Mode mode;
    for (i = 0; i < *count; ++i) {
        CType *ty = &vtop[i + 1 - *count].type;
        int ngp = 0, nfp = 0;
        mode = classify_x86_64_arg(ty, NULL, &size, &align, &n);
        if (k64_mixed(mode))
            ngp = nfp = 1;
        else if (mode == x86_64_mode_integer)
            ngp = n;
        else if (mode == x86_64_mode_sse || mode == x86_64_mode_sseup)
            nfp = n;
        if ((ngp || nfp) && *gp + ngp <= REGN && *fp + nfp <= 8) {
            *gp += ngp;
            *fp += nfp;
            stack[i] = -1;
        } else {
            if (stack_align < align)
                stack_align = align;
            if ((ty->t & VT_BTYPE) == VT_STRUCT)
                copy = 1;
            bytes = (bytes + align - 1) & -align;
            stack[i] = bytes;
            bytes += size;
        }
    }
    if (!bytes)
        return 0;
    left = frame = (bytes + 15) & -16;
    if ((vtop->r & VT_VALMASK) == VT_CMP)
        gv(RC_INT);
    /* A structure copy can call memmove. Reserve its complete aligned
       outgoing frame before doing any such calls. */
    if (stack_align > 16) {
        /* The first stack argument, not the return address, starts on
           the extended boundary. Restore the exact pre-call SP even
           when there are dynamic arrays or alloca blocks in scope. */
        *saved_sp = loc = (loc - PTR_SIZE) & -PTR_SIZE;
        gen_vla_sp_save(loc);
        oad(0xe48148, -stack_align);
        frame = (frame + stack_align - 1) & -stack_align;
    }
    if (copy)
        oad(0xec8148, frame);
    for (i = *count - 1; i >= 0; --i) {
        int off = stack[i];
        if (off < 0)
            continue;
        vrotb(*count - i);
        classify_x86_64_arg(&vtop->type, NULL, &size, &align, &n);
        if (copy) {
            r = get_reg(RC_INT);
            orex(1, 0, r, 0x8d);
            g(0x84 | (REG_VALUE(r) << 3));  /* lea r,[rsp+off] */
            g(0x24);
            gen_le32(off);
            vset(&vtop->type, r | VT_LVAL, 0);
            vswap();
            vstore();
        } else {
            if (left > off + size)
                oad(0xec8148, left - off - size);
            switch (vtop->type.t & VT_BTYPE) {
            case VT_LDOUBLE:
                gv(RC_ST0);
                oad(0xec8148, size);
                o(0x7cdb);             /* fstpt 0(%rsp) */
                g(0x24);
                g(0);
                break;
            case VT_FLOAT:
            case VT_DOUBLE:
                r = gv(RC_FLOAT);
                o(0x50);               /* push %rax */
                o(0xd60f66);           /* movq %xmmN,(%rsp) */
                o(0x04 + REG_VALUE(r)*8);
                o(0x24);
                break;
            default:
                r = gv(RC_INT);
                orex(0, r, 0, 0x50 + REG_VALUE(r));
                break;
            }
            left = off;
        }
        vpop();
        --*count;
    }
    return frame;
}
