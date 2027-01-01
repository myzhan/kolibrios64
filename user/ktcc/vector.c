/* A private aggregate gives vectors the existing address, initialization
   and copy machinery. Only this tag has AMD64 SSE + SSEUP classification. */
static int k64_vector(CType *type)
{
    return (type->t & VT_BTYPE) == VT_STRUCT && type->ref && type->ref->is_vector;
}

static CType *k64_element(CType *type)
{
    return &type->ref->next->type.ref->type;
}

static void k64_load_vector(int xmm)
{
    vtop->type = char_pointer_type;
    gaddrof();
    gv(RC_RAX);
    o(0x6f0ff3);                  /* movdqu xmm, [rax] */
    g(xmm << 3);
}

static void k64_vector_binary(int op)
{
    CType result = vtop[-1].type;
    int prefix, bt, code = 0;
    if (!k64_vector(&result) || !k64_vector(&vtop->type) ||
        !is_compatible_types(k64_element(&result), k64_element(&vtop->type)))
        tcc_error("incompatible vector operands");
    bt = k64_element(&result)->t & VT_BTYPE;
    prefix = bt != VT_FLOAT;
    if (bt == VT_FLOAT || bt == VT_DOUBLE) {
        switch (op) {
        case '+': code = 0x58; break;
        case '-': code = 0x5c; break;
        case '*': code = 0x59; break;
        case '/': code = 0x5e; break;
        }
    } else {
        int lane = bt == VT_BYTE ? 0 : bt == VT_SHORT ? 1 : bt == VT_INT ? 2 : 3;
        switch (op) {
        case '+': code = lane == 3 ? 0xd4 : 0xfc + lane; break;
        case '-': code = 0xf8 + lane; break;
        case '&': code = 0xdb; break;
        case '|': code = 0xeb; break;
        case '^': code = 0xef; break;
        case '*': if (lane == 1) code = 0xd5; break;
        }
    }
    if (!code)
        tcc_error("unsupported vector operation");
    result.t &= ~(VT_CONSTANT | VT_VOLATILE | VT_STORAGE);
    if (!nocode_wanted) {
        save_regs(0);
        k64_load_vector(1);
        vpop();
        k64_load_vector(0);
        if (prefix)
            g(0x66);
        g(0x0f);
        g(code);
        g(0xc1);
        loc = (loc - 16) & -16;
        o(0x857f0ff3);            /* movdqu [rbp+loc], xmm0 */
        gen_le32(loc);
    } else {
        vpop();
    }
    vpop();
    vset(&result, VT_LOCAL | VT_LVAL, loc);
}
