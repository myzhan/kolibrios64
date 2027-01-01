/* Classify scalar leaves at their final byte offsets, including elements
   of member arrays and overlapping alternatives of a union. One integer
   in an eightbyte takes precedence over any floats sharing that lane. */
static void k64_classify_fields(CType *ty, int offset, X86_64_Mode *lanes)
{
    int size, align, i, lane;
    Sym *field;
    X86_64_Mode mode;
    if (offset < 0 || offset >= 16)
        return;
    if (ty->t & VT_ARRAY) {
        size = type_size(&ty->ref->type, &align);
        if (size > 0)
            for (i = 0; i < ty->ref->c && offset < 16; ++i, offset += size)
                k64_classify_fields(&ty->ref->type, offset, lanes);
        return;
    }
    if (k64_vector(ty)) {
        lanes[0] = classify_x86_64_merge(lanes[0], x86_64_mode_sse);
        lanes[1] = classify_x86_64_merge(lanes[1], x86_64_mode_sseup);
        return;
    }
    if ((ty->t & VT_BTYPE) == VT_STRUCT) {
        for (field = ty->ref->next; field; field = field->next)
            k64_classify_fields(&field->type, offset + field->c, lanes);
        return;
    }
    mode = (ty->t & VT_BITFIELD) ? x86_64_mode_integer : classify_x86_64_inner(ty);
    size = type_size(ty, &align);
    for (lane = offset / 8; lane < 2 && 8 * lane < offset + size; ++lane)
        lanes[lane] = classify_x86_64_merge(lanes[lane], mode);
}

static X86_64_Mode k64_record_mode(CType *ty)
{
    X86_64_Mode lanes[2] = {x86_64_mode_none, x86_64_mode_none};
    k64_classify_fields(ty, 0, lanes);
    if (lanes[1] == x86_64_mode_sseup) {
        if (lanes[0] == x86_64_mode_sse)
            return x86_64_mode_sseup;
        lanes[1] = x86_64_mode_sse;
    }
    if (lanes[0] == x86_64_mode_integer && lanes[1] == x86_64_mode_sse)
        return x86_64_mode_int_sse;
    if (lanes[0] == x86_64_mode_sse && lanes[1] == x86_64_mode_integer)
        return x86_64_mode_sse_int;
    return classify_x86_64_merge(lanes[0], lanes[1]);
}

static int k64_mixed(X86_64_Mode mode)
{
    return mode == x86_64_mode_int_sse || mode == x86_64_mode_sse_int;
}

/* Read exactly the bytes of the source object. For a short integer tail
   load the last eight bytes and shift, avoiding an out-of-bounds load
   even for a packed nine-byte object at the end of a page. */
static void k64_load_mixed(X86_64_Mode mode, int gp, int xmm)
{
    int align, size = type_size(&vtop->type, &align);
    int off = mode == x86_64_mode_int_sse ? 0 : 8;
    vtop->type = char_pointer_type;
    gaddrof();
    gv(RC_RAX);
    o(!off && size < 16 ? 0x6e0f66 : 0x7e0ff3); /* movd/movq xmm, [rax+disp] */
    g(0x40 | (xmm << 3));
    g(8 - off);
    orex(1, TREG_RAX, gp, 0x8b);
    g(0x40 | (REG_VALUE(gp) << 3));
    g(off ? size - 8 : 0);
    if (off && size < 16) {
        orex(1, gp, 0, 0xc1);
        g(0xe8 | REG_VALUE(gp));
        g((16 - size) * 8);
    }
}

static void k64_store_mixed(X86_64_Mode mode, int addr, int gp, int xmm)
{
    int off = mode == x86_64_mode_int_sse ? 0 : 8;
    gen_modrm64(0x89, gp, VT_LOCAL, NULL, addr + off);
    o(0xd60f66);
    gen_modrm(xmm, VT_LOCAL, NULL, addr + 8 - off);
}

static void k64_store_vector(int addr, int xmm)
{
    o(0x7f0ff3);
    gen_modrm(xmm, VT_LOCAL, NULL, addr);
}

/* Called with the return expression on vtop for a return statement.
   A caller instead receives a normal addressable temporary. */
static void k64_mixed_result(CType *type, int returning)
{
    X86_64_Mode mode = k64_record_mode(type);
    if (returning) {
        if (mode == x86_64_mode_sseup)
            k64_load_vector(0);
        else
            k64_load_mixed(mode, REG_IRET, 0);
    } else {
        if (!nocode_wanted) {
            loc = (loc - 16) & -16;
            if (mode == x86_64_mode_sseup)
                k64_store_vector(loc, 0);
            else
                k64_store_mixed(mode, loc, REG_IRET, 0);
        }
        vset(type, VT_LOCAL | VT_LVAL, loc);
    }
}

/* va_list stores the GPR and XMM lanes in non-adjacent areas. Reassemble
   them in the caller's own temporary, never modifying a shared save area
   or advancing either register counter on an overflow-area access. */
static void k64_mixed_va(CType *type, int gp_offset, int align)
{
    int spill, done;
    if (nocode_wanted) {
        vpop();
        vset(type, VT_LOCAL, 0);
        return;
    }
    save_regs(1);
    gv(RC_RAX);
    if (gp_offset < 0) {
        /* SSEUP occupies the upper half of the same XMM save slot. */
        oad(0x047881, 176);
        spill = oad(0x830f, 0);
        o(0x10508b48);
        o(0x04488b);
        o(0x10044083);
        o(0x0a048d48);            /* lea rax,[rdx+rcx] */
    } else {
        loc = (loc - 16) & -16;
        o(0x303883);                  /* cmp dword [rax],48 */
        spill = oad(0x830f, 0);       /* jae stack */
        oad(0x047881, 176);           /* cmp dword [rax+4],176 */
        spill = oad(0x830f, spill);
        o(0x10508b48);                /* mov rdx,[rax+16] */
        o(0x088b);                    /* mov ecx,[rax] */
        o(0x0a0c8b48);                /* mov rcx,[rdx+rcx] */
        gen_modrm64(0x89, TREG_RCX, VT_LOCAL, NULL, loc + gp_offset);
        o(0x04488b);                  /* mov ecx,[rax+4] */
        o(0x0a0c8b48);
        gen_modrm64(0x89, TREG_RCX, VT_LOCAL, NULL, loc + 8 - gp_offset);
        o(0x080083);                  /* add dword [rax],8 */
        o(0x10044083);                /* add dword [rax+4],16 */
        gen_modrm64(0x8d, TREG_RAX, VT_LOCAL, NULL, loc);
    }
    done = gjmp(0);
    gsym(spill);
    o(0x08488b48);                /* mov rcx,[rax+8] */
    if (align > 8) {
        o(0x0fc18348);            /* add rcx,15 */
        o(0xf0e18348);            /* and rcx,-16 */
    }
    o(0x10518d48);                /* lea rdx,[rcx+16] */
    o(0x08508948);                /* mov [rax+8],rdx */
    o(0xc88948);                  /* mov rax,rcx */
    gsym(done);
    vpop();
    vset(type, REG_IRET | VT_LVAL, 0);
}
