/* GNU floating-point builtins used by the original SDK math headers. */
ST_FUNC void gen_le64(int64_t c);

enum {
    K64_FP_CLASS, K64_FP_FINITE, K64_FP_INF, K64_FP_INF_SIGN,
    K64_FP_NAN, K64_FP_NORMAL, K64_FP_SIGN,
    K64_FP_GT, K64_FP_GE, K64_FP_LT, K64_FP_LE, K64_FP_LG, K64_FP_UNORDERED
};

/* The five indices follow the argument order of __builtin_fpclassify.
   The answer can be an arbitrary integer, including a negative value. */
enum { K64_NAN, K64_INF, K64_NORMAL, K64_SUBNORMAL, K64_ZERO };

/* Negation must reverse the sign of zero, infinity and NaN too.
   Subtracting from -0.0 can keep the NaN sign and forces a runtime
   operation in static initializers such as -HUGE_VAL. */
static void k64_fp_negate(int bt)
{
    if (k64_overflow_constant(vtop)) {
        if (bt == VT_LDOUBLE)
            vtop->c.ld = -vtop->c.ld;
        else
            vtop->c.i ^= 1ULL << (bt == VT_FLOAT ? 31 : 63);
    } else if (!nocode_wanted) {
        save_regs(1);
        if (bt == VT_LDOUBLE) {
            gv(RC_ST0);
            o(0xe0d9);                  /* fchs */
        } else {
            gv(RC_XMM0);
            g(0x66);
            if (bt == VT_DOUBLE)
                g(0x48);
            o(0xc07e0f);                /* movd/movq rax,xmm0 */
            o(0xf8ba0f48);              /* btc rax,sign */
            g(bt == VT_FLOAT ? 31 : 63);
            g(0x66);
            if (bt == VT_DOUBLE)
                g(0x48);
            o(0xc06e0f);                /* movd/movq xmm0,rax */
        }
    } else {
        vpop();
        vseti(VT_LOCAL, 0);
        vtop->type.t = bt;
    }
}

static int k64_fp_class_constant(int bt, CValue *value, int *negative)
{
    uint64_t mag, inf, low;
    if (bt == VT_LDOUBLE) {
        unsigned char raw[16];
        int exponent;
        store_x87(raw, value->ld);
        *negative = raw[9] >> 7;
        exponent = ((raw[9] & 127) << 8) | raw[8];
        memcpy(&mag, raw, 8);
        if (exponent == 32767)
            return mag == (1ULL << 63) ? K64_INF : K64_NAN;
        if (exponent)
            return K64_NORMAL;
        return mag ? K64_SUBNORMAL : K64_ZERO;
    }
    if (bt == VT_FLOAT) {
        mag = (uint32_t)value->i;
        *negative = mag >> 31;
        mag &= 0x7fffffff;
        inf = 0x7f800000;
        low = 0x00800000;
    } else {
        *negative = value->i >> 63;
        mag = value->i & 0x7fffffffffffffffULL;
        inf = 0x7ff0000000000000ULL;
        low = 0x0010000000000000ULL;
    }
    return mag > inf ? K64_NAN : mag == inf ? K64_INF :
           mag >= low ? K64_NORMAL : mag ? K64_SUBNORMAL : K64_ZERO;
}

static void k64_fp_select(int condition, int result)
{
    g(0xba);                            /* mov edx,result */
    gen_le32(result);
    o(0xc2000f | (condition << 8));     /* cmovcc eax,edx */
}

static void k64_fp_emit_class(int bt, int op, int *codes)
{
    int i;
    if (bt == VT_LDOUBLE) {
        /* FXAM distinguishes an x87 subnormal from an ordinary number.
           Keep C1 (the sign) separate from C3:C2:C0 (the class). */
        static const int status[] = {0x0100,0x0500,0x0400,0x4400,0x4000};
        gv(RC_ST0);
        o(0xe5d9);                      /* fxam */
        o(0xe0df);                      /* fnstsw ax */
        vpop();                         /* pop ST(0) */
        o(0xc189);                      /* mov ecx,eax */
        o(0x09e8c1);                    /* shr eax,9 */
        o(0x01e083);                    /* and eax,1 */
        if (op == K64_FP_SIGN)
            return;
        o(0xe181); gen_le32(0x4500);    /* and ecx,4500h */
        if (op == K64_FP_INF_SIGN) {
            o(0xc001); o(0xd8f7);       /* add eax,eax; neg eax */
            o(0xc0ff);                  /* inc eax */
            o(0xf981); gen_le32(0x0500);
            k64_fp_select(0x45, 0);     /* cmovne */
            return;
        }
        g(0xb8); gen_le32(codes[K64_NAN]);
        for (i = K64_INF; i <= K64_ZERO; ++i) {
            o(0xf981); gen_le32(status[i]);
            k64_fp_select(0x44, codes[i]);
        }
    } else {
        /* Classify the unconverted binary32 or binary64 bit pattern.
           Widening to x87 first would normalize subnormals. */
        gv(RC_XMM0);
        vpop();
        g(0x66);
        if (bt == VT_DOUBLE)
            g(0x48);
        o(0xc17e0f);                    /* movd/movq rcx,xmm0 */
        if (op == K64_FP_SIGN || op == K64_FP_INF_SIGN) {
            o(0xc88948);                /* mov rax,rcx */
            if (bt == VT_DOUBLE)
                g(0x48);
            o(0xe8c1); g(bt == VT_FLOAT ? 31 : 63);
            if (op == K64_FP_SIGN)
                return;
            o(0xc001); o(0xd8f7); o(0xc0ff); /* 1 - 2*sign */
        }
        if (bt == VT_DOUBLE)
            g(0x48);
        o(0xc901);                      /* double magnitude without sign */
        if (op != K64_FP_INF_SIGN) {
            g(0xb8); gen_le32(codes[K64_NORMAL]);
            o(0xba48);
            gen_le64(bt == VT_FLOAT ? 0x01000000 : 0x0020000000000000ULL);
            o(0xd13948);                /* cmp rcx,rdx */
            k64_fp_select(0x42, codes[K64_SUBNORMAL]);
            o(0xc98548);                /* test rcx,rcx */
            k64_fp_select(0x44, codes[K64_ZERO]);
        }
        o(0xba48);
        gen_le64(bt == VT_FLOAT ? 0xff000000U : 0xffe0000000000000ULL);
        o(0xd13948);
        if (op == K64_FP_INF_SIGN)
            k64_fp_select(0x45, 0);
        else {
            k64_fp_select(0x44, codes[K64_INF]);
            k64_fp_select(0x47, codes[K64_NAN]);
        }
    }
}

static void k64_fp_class(int op)
{
    int bt, i, codes[5], negative, cls;
    next();
    skip('(');
    for (i = 0; i < 5; ++i) {
        if (op == K64_FP_CLASS) {
            int saved = nocode_wanted;
            nocode_wanted = K64_TRACK_EFFECTS;
            expr_const1();
            bt = vtop->type.t & VT_BTYPE;
            if ((!is_integer_btype(bt) && bt != VT_BOOL && bt != VT_ENUM) ||
                !k64_overflow_constant(vtop) || nocode_wanted == K64_HAS_EFFECTS)
                tcc_error("floating classification codes must be integer constants");
            codes[i] = (int)vtop->c.i;
            vpop();
            nocode_wanted = saved;
            skip(',');
        } else {
            codes[i] = op == K64_FP_FINITE ? i >= K64_NORMAL :
                       op == K64_FP_NAN ? i == K64_NAN :
                       op == K64_FP_NORMAL ? i == K64_NORMAL : i == K64_INF;
        }
    }
    expr_eq();
    skip(')');
    bt = vtop->type.t & VT_BTYPE;
    if (bt != VT_FLOAT && bt != VT_DOUBLE && bt != VT_LDOUBLE)
        tcc_error("expected a floating-point argument");
    if (k64_overflow_constant(vtop)) {
        cls = k64_fp_class_constant(bt, &vtop->c, &negative);
        vpop();
        vpushi(op == K64_FP_SIGN ? negative :
               op == K64_FP_INF_SIGN && negative ? -codes[cls] : codes[cls]);
    } else if (nocode_wanted) {
        vpop();
        vseti(VT_LOCAL, 0);
    } else {
        save_regs(1);
        k64_fp_emit_class(bt, op, codes);
        vseti(TREG_RAX, 0);
    }
}

static void k64_fp_compare(int op)
{
    int bt, other, result;
    CType type;
    next();
    skip('(');
    expr_eq();
    skip(',');
    expr_eq();
    skip(')');
    bt = vtop[-1].type.t & VT_BTYPE;
    other = vtop->type.t & VT_BTYPE;
    if ((!is_float(bt) && !is_float(other)) ||
        (!is_float(bt) && !is_integer_btype(bt) && bt != VT_BOOL && bt != VT_ENUM) ||
        (!is_float(other) && !is_integer_btype(other) && other != VT_BOOL && other != VT_ENUM))
        tcc_error("expected real arguments including a floating-point value");
    bt = bt == VT_LDOUBLE || other == VT_LDOUBLE ? VT_LDOUBLE :
         bt == VT_DOUBLE || other == VT_DOUBLE ? VT_DOUBLE : VT_FLOAT;
    type.t = bt;
    type.ref = NULL;
    if (op == K64_FP_LT || op == K64_FP_LE)
        vswap();
    gen_cast(&type);
    vswap();
    gen_cast(&type);
    vswap();
    if (k64_overflow_constant(vtop) && k64_overflow_constant(vtop - 1)) {
        CValue *a = &vtop[-1].c, *b = &vtop->c;
#define K64_FP_COMPARE(field) (op == K64_FP_UNORDERED ? \
    a->field != a->field || b->field != b->field : op == K64_FP_LG ? \
    a->field < b->field || a->field > b->field : op == K64_FP_GE || op == K64_FP_LE ? \
    a->field >= b->field : a->field > b->field)
        result = bt == VT_FLOAT ? K64_FP_COMPARE(f) :
                 bt == VT_DOUBLE ? K64_FP_COMPARE(d) : K64_FP_COMPARE(ld);
#undef K64_FP_COMPARE
        vtop -= 2;
        vpushi(result);
    } else if (nocode_wanted) {
        vpop();
        vpop();
        vseti(VT_LOCAL, 0);
    } else {
        save_regs(0);
        if (bt == VT_LDOUBLE) {
            gv(RC_ST0);
            --vtop;                     /* leave right operand on x87 stack */
            gv(RC_ST0);
            --vtop;
            o(0xe9df);                  /* fucomip st(0),st(1) */
            o(0xd8dd);                  /* fstp st(0) */
        } else {
            gv(RC_XMM1);
            vpop();
            gv(RC_XMM0);
            vpop();
            if (bt == VT_DOUBLE)
                g(0x66);
            o(0xc12e0f);                /* ucomiss/ucomisd xmm0,xmm1 */
        }
        g(0x0f);
        g(op == K64_FP_UNORDERED ? 0x9a : op == K64_FP_LG ? 0x95 :
          op == K64_FP_GE || op == K64_FP_LE ? 0x93 : 0x97);
        g(0xc0);
        o(0xc0b60f);                    /* movzx eax,al */
        vseti(TREG_RAX, 0);
    }
}

static void k64_fp_special(int bt, int nan)
{
    CType type;
    next();
    skip('(');
    if (nan) {
        if (tok != TOK_STR || tokc.str.size != 1)
            tcc_error("expected an empty NaN payload string");
        next();
    }
    skip(')');
    vpush64(VT_DOUBLE, nan ? 0x7ff8000000000000ULL : 0x7ff0000000000000ULL);
    type.t = bt;
    type.ref = NULL;
    gen_cast(&type);
}
