/* Native GNU dynamic stack allocation. The frame pointer keeps fixed
   locals and spilled expressions addressable after every adjustment. */
static uint64_t k64_stack_constant(void)
{
    int saved = nocode_wanted, bt;
    uint64_t value;
    skip(',');
    nocode_wanted = K64_TRACK_EFFECTS;
    expr_const1();
    bt = vtop->type.t & VT_BTYPE;
    if ((!is_integer_btype(bt) && bt != VT_ENUM && bt != VT_BOOL) ||
        !k64_overflow_constant(vtop) || nocode_wanted == K64_HAS_EFFECTS)
        tcc_error("expected an integer constant in stack allocation");
    value = bt == VT_LLONG ? vtop->c.i : (uint32_t)vtop->c.i;
    if (!(vtop->type.t & VT_UNSIGNED) &&
        (bt == VT_LLONG ? (int64_t)value < 0 : (int32_t)value < 0))
        tcc_error("negative stack alignment or maximum size");
    vpop();
    nocode_wanted = saved;
    return value;
}

static void k64_stackalloc(int extra)
{
    CType type;
    int bt, align = 16;
    next();
    skip('(');
    expr_eq();
    bt = vtop->type.t & VT_BTYPE;
    if (!is_integer_btype(bt) && bt != VT_BOOL && bt != VT_ENUM)
        tcc_error("stack allocation requires an integer size");
    if (extra) {
        uint64_t bits = k64_stack_constant();
        if (bits < 8 || bits > 0x80000000ULL || (bits & (bits - 1)))
            tcc_error("expected a power-of-two stack alignment in bits");
        if (bits > 128)
            align = bits >> 3;
        if (extra == 2)
            k64_stack_constant(); /* maximum is advisory, not a size clamp */
    }
    skip(')');
    k64_note_effect();
    if (!nocode_wanted) {
        if (!local_stack)
            tcc_error("stack allocation outside a function");
        type.t = VT_LLONG | VT_LP64_LONG | VT_UNSIGNED;
        type.ref = NULL;
        gen_cast(&type);
        save_regs(1);
        gv(RC_RCX);
    }
    vpop();
    if (!nocode_wanted) {
        /* Form the new SP before committing it. Zero and subtraction
           underflow return NULL with the stack pointer unchanged. */
        o(0xd231);                     /* xor edx,edx */
        o(0xc98548);                   /* test rcx,rcx */
        o(0xe08948);                   /* mov rax,rsp */
        o(0xc2440f48);                 /* cmovz rax,rdx */
        o(0xc82948);                   /* sub rax,rcx */
        o(0xc2420f48);                 /* cmovb rax,rdx */
        o(0xe08148);                   /* and rax,-align */
        gen_le32(-align);
        o(0xe0450f48);                 /* cmovnz rsp,rax */
        if (vlas_in_scope)
            gen_vla_sp_save(vla_sp_root_loc);
    }
    type.t = VT_VOID;
    type.ref = NULL;
    mk_pointer(&type);
    vset(&type, nocode_wanted ? VT_LOCAL : TREG_RAX, 0);
}

/* A VLA owns its own base slot: changing it would redirect later
   accesses to the array. Keep the lowest persistent SP separately in
   the root slot and restore min(saved VLA base, persistent SP). This
   also covers a jump back to a loop header emitted before the alloca. */
static void vla_sp_restore(void)
{
    if (!vlas_in_scope)
        return;
    if (vla_sp_loc == vla_sp_root_loc) {
        gen_vla_sp_restore(vla_sp_root_loc);
    } else {
        o(0x9d8b4c);                   /* mov r11,[rbp+base] */
        gen_le32(vla_sp_loc);
        o(0x9d3b4c);                   /* cmp r11,[rbp+root] */
        gen_le32(vla_sp_root_loc);
        o(0x9d470f4c);                 /* cmova r11,[rbp+root] */
        gen_le32(vla_sp_root_loc);
        o(0xdc894c);                   /* mov rsp,r11 */
    }
}
