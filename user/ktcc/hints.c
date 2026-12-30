/* Cache and branch hints for the x86-64 baseline. Parse advisory operands
   as well as the value used by the program, even in unevaluated contexts. */
static int k64_hint_integer(void)
{
    int bt = vtop->type.t & VT_BTYPE;
    return is_integer_btype(bt) || bt == VT_ENUM || bt == VT_BOOL;
}

/* Assume is a promise to the optimizer. Even a call or increment in
   its argument must be checked without causing a side effect. */
static void k64_control_builtin(int op)
{
    next();
    skip('(');
    if (op == TOK_builtin_assume) {
        int saved = nocode_wanted, saved_const = const_wanted, bt;
        nocode_wanted = K64_DISCARDED;
        const_wanted = 0;
        expr_eq();
        bt = vtop->type.t & VT_BTYPE;
        if (!k64_hint_integer() && !is_float(bt) && bt != VT_PTR && bt != VT_FUNC)
            tcc_error("__builtin_assume expects a scalar condition");
        vpop();
        nocode_wanted = saved;
        const_wanted = saved_const;
    }
    skip(')');
    if (op != TOK_builtin_assume) {
        k64_note_effect();
        if (!nocode_wanted)
            o(0x0b0f);  /* UD2. Do not fall through an unreachable path. */
    }
    vseti(VT_LOCAL, 0);
    vtop->type.t = VT_VOID;
}

static uint64_t k64_hint_constant(int probability)
{
    int saved = nocode_wanted;
    CType type;
    uint64_t result = 0;
    skip(',');
    nocode_wanted = K64_TRACK_EFFECTS;
    expr_const1();
    if ((!k64_hint_integer() && !(probability && is_float(vtop->type.t))) ||
        !k64_overflow_constant(vtop) || nocode_wanted == K64_HAS_EFFECTS)
        tcc_error("expected constant hint argument");
    if (!probability && !(vtop->type.t & VT_UNSIGNED) &&
        ((vtop->type.t & VT_BTYPE) == VT_LLONG ?
            (int64_t)vtop->c.i < 0 : (int32_t)vtop->c.i < 0))
        tcc_error("negative memory hint argument");
    type.t = probability ? VT_DOUBLE : VT_LLONG | VT_UNSIGNED;
    type.ref = NULL;
    gen_cast(&type);
    if (probability) {
        if (!(vtop->c.d >= 0 && vtop->c.d <= 1))
            tcc_error("branch probability must be between 0 and 1");
    } else {
        result = vtop->c.i;
    }
    vpop();
    nocode_wanted = saved;
    return result;
}

static void k64_expect_operand(void)
{
    CType type;
    expr_eq();
    if (!k64_hint_integer())
        tcc_error("expected integer argument to branch hint");
    if (vtop->r & VT_MUSTCAST) {
        /* The value of a narrow assignment still needs truncating. */
        type = vtop->type;
        gen_cast(&type);
    }
    type.t = VT_LLONG | VT_LP64_LONG;
    type.ref = NULL;
    if (!nocode_wanted && !k64_overflow_constant(vtop)) {
        int r = gv(RC_INT);
        if ((vtop->type.t & VT_BTYPE) != VT_LLONG) {
            /* A preceding cast from long to unsigned may have left
               nonzero high bits in the physical register. */
            if (!(vtop->type.t & VT_UNSIGNED))
                o(0x6348);           /* movsxd r64,r32 */
            else
                g(0x89);             /* mov r32,r32 */
            g(0xc0 | r << 3 | r);
        }
        vtop->type = type;
    } else {
        gen_cast(&type);
    }
}

static void k64_hint_builtin(int op)
{
    CType pointer;
    int locality = 3;
    next();
    skip('(');
    if (op == TOK_builtin_expect || op == TOK_builtin_expect_with_probability) {
        k64_expect_operand();
        skip(',');
        k64_expect_operand();
        vpop();
        if (op == TOK_builtin_expect_with_probability)
            k64_hint_constant(1);
        skip(')');
        return;
    }
    expr_eq();
    if ((vtop->type.t & VT_BTYPE) != VT_PTR && !is_null_pointer(vtop))
        tcc_error("expected pointer argument to memory hint");
    pointer.t = VT_VOID;
    pointer.ref = NULL;
    mk_pointer(&pointer);
    gen_cast(&pointer);
    if (op == TOK_builtin_prefetch) {
        if (tok == ',') {
            if (k64_hint_constant(0) > 1)
                tcc_error("prefetch intent must be 0 or 1");
            if (tok == ',') {
                uint64_t level = k64_hint_constant(0);
                if (level > 3)
                    tcc_error("prefetch locality must be between 0 and 3");
                locality = level;
            }
        }
        skip(')');
        k64_note_effect();
        if (!nocode_wanted) {
            /* PREFETCHW requires an additional CPUID capability. Both
               intents use the baseline SSE hints NTA, T2, T1, T0. */
            int reg = gv(RC_INT);
            o(0x180f);
            g(((locality ? 4 - locality : 0) << 3) | reg);
        }
        vpop();
        vseti(VT_LOCAL, 0);
        vtop->type.t = VT_VOID;
    } else {
        uint64_t align = k64_hint_constant(0);
        if (!align || (align & (align - 1)))
            tcc_error("alignment must be a positive power of two");
        if (!nocode_wanted && (vtop->r & VT_LVAL))
            gv(RC_INT);
        if (tok == ',') {
            next();
            expr_eq();
            if (!k64_hint_integer())
                tcc_error("expected integer alignment offset");
            if (!nocode_wanted && (vtop->r & VT_LVAL))
                gv(RC_INT);
            vpop();
        }
        skip(')');
    }
}
