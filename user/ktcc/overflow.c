/* GNU checked integer arithmetic, inserted before unary() in tccgen.c.
   Generic calls retain the signedness of each operand independently. */
enum { K64_ADD, K64_SUB, K64_MUL };
enum { K64_PREDICATE = -2 };

static int k64_overflow_constant(SValue *v)
{
    return (v->r & (VT_VALMASK | VT_LVAL | VT_SYM)) == VT_CONST;
}

static int k64_overflow_operand(int declared)
{
    CType type;
    int bt, source;
    expr_eq();
    bt = vtop->type.t & VT_BTYPE;
    if (!is_integer_btype(bt) && bt != VT_ENUM && bt != VT_BOOL)
        tcc_error("overflow builtin requires integer operands");
    if (declared == K64_PREDICATE && k64_overflow_constant(vtop)) {
        type.t = VT_LLONG | (vtop->type.t & VT_UNSIGNED);
        type.ref = NULL;
        gen_cast(&type);
        return type.t;
    }
    if (nocode_wanted)
        return 0;
    if (vtop->r & VT_MUSTCAST) {
        type = vtop->type;
        gen_cast(&type);
    }
    /* Take the value before parsing the next argument, including a
       volatile load, postincrement, comparison or bitfield extraction. */
    gv(RC_RAX);
    source = vtop->type.t & (VT_BTYPE | VT_UNSIGNED);
    /* Sign or zero extend the actual source first, even when an explicit
       cast to unsigned left a wider register holding stale high bits. */
    if ((source & VT_BTYPE) != VT_LLONG)
        o(source & VT_UNSIGNED ? 0xc089 : 0xc06348); /* zero/sign extend eax */
    /* For typed 32-bit operations the instruction itself truncates. */
    if (declared >= 0)
        source = declared;
    vtop->type.t = VT_LLONG | (source & VT_UNSIGNED);
    vtop->type.ref = NULL;
    return source;
}

static int k64_overflow_width(int target)
{
    int bt = target & VT_BTYPE;
    if (target & VT_BITFIELD)
        return (target >> (VT_STRUCT_SHIFT + 6)) & 63;
    return bt == VT_BYTE ? 8 : bt == VT_SHORT ? 16 : bt == VT_INT ? 32 : 64;
}

/* Largest magnitude representable with the given sign. A negative zero
   from subtraction or multiplication is still representable as zero. */
static uint64_t k64_overflow_limit(int target, int negative)
{
    int width = k64_overflow_width(target);
    if (target & VT_UNSIGNED)
        return negative ? 0 : ~(uint64_t)0 >> (64 - width);
    return ((uint64_t)1 << (width - 1)) - !negative;
}

/* Keep both magnitudes unsigned, including abs(INT64_MIN). Test the
   limit before adding or multiplying so this also works in self-hosted
   TinyCC, which has no source-language unsigned __int128. */
static int k64_overflow_fold(int op, int target, int left, int right)
{
    uint64_t a = vtop[-2].c.i, b = vtop[-1].c.i, limit;
    int na = !(left & VT_UNSIGNED) && (a >> 63);
    int nb = !(right & VT_UNSIGNED) && (b >> 63);
    if (na)
        a = -a;
    if (nb)
        b = -b;
    if (op == K64_MUL)
        return b && a > k64_overflow_limit(target, na != nb) / b;
    if (op == K64_SUB)
        nb = !nb;
    if (na != nb) {
        if (a >= b)
            return a - b > k64_overflow_limit(target, na);
        return b - a > k64_overflow_limit(target, nb);
    }
    limit = k64_overflow_limit(target, na);
    return a > limit || b > limit - a;
}

static void k64_overflow_store(int bt)
{
    /* Store the truncated answer even on overflow. MOV preserves flags. */
    if (bt == VT_BYTE)
        o(0x028841);                /* mov [r10],al */
    else {
        if (bt == VT_SHORT)
            g(0x66);
        o(bt == VT_LLONG ? 0x028949 : 0x028941);
    }
}

/* The operands are in RAX and RCX, the destination address in R10.
   For equal 32/64-bit types use the processor's own carry/overflow flags.
   Otherwise form the full result RDX:RAX, then compare with the truncated
   result extended back to 128 bits without reading the destination. */
static void k64_overflow_emit(int op, int left, int right, int target, int store_result)
{
    int bt = target & VT_BTYPE;
    int uns = target & VT_UNSIGNED;
    if (left == target && right == target && (bt == VT_INT || bt == VT_LLONG)) {
        if (bt == VT_LLONG)
            g(0x48);
        if (op == K64_MUL)
            o(uns ? 0xe1f7 : 0xc1af0f); /* mul ecx / imul eax,ecx */
        else
            o(op == K64_ADD ? 0xc801 : 0xc829);
        if (store_result)
            k64_overflow_store(bt);
        o(uns ? 0xc0920f : 0xc0900f); /* setc/seto al */
    } else {
        if (left & VT_UNSIGNED)
            o(0xd231);              /* xor edx,edx */
        else
            o(0x9948);              /* cqo */
        if (right & VT_UNSIGNED)
            o(0xc03145);            /* xor r8d,r8d */
        else {
            o(0xc88949);            /* mov r8,rcx */
            o(0x3ff8c149);          /* sar r8,63 */
        }
        if (op == K64_MUL) {
            /* For each negative operand the unsigned low-half product
               overcounts the high half by the other operand. */
            o(0xca2148);            /* and rdx,rcx */
            o(0xc02149);            /* and r8,rax */
            o(0xd00149);            /* add r8,rdx */
            o(0xe1f748);            /* mul rcx */
            o(0xc2294c);            /* sub rdx,r8 */
        } else if (op == K64_ADD) {
            o(0xc80148);            /* add rax,rcx */
            o(0xc2114c);            /* adc rdx,r8 */
        } else {
            o(0xc82948);            /* sub rax,rcx */
            o(0xc2194c);            /* sbb rdx,r8 */
        }
        if (store_result)
            k64_overflow_store(bt);
        if (bt == VT_LLONG && !(target & VT_BITFIELD)) {
            if (uns)
                o(0xd28548);        /* test rdx,rdx */
            else {
                o(0x3ff8c148);      /* sar rax,63 */
                o(0xc23148);        /* xor rdx,rax */
            }
        } else {
            if (target & VT_BITFIELD) {
                int shift = 64 - k64_overflow_width(target);
                o(0xc18948);        /* mov rcx,rax */
                o(0xe1c148);        /* shl rcx,shift */
                g(shift);
                o(uns ? 0xe9c148 : 0xf9c148); /* shr/sar rcx,shift */
                g(shift);
            } else if (bt == VT_BYTE)
                o(uns ? 0xc8b60f : 0xc8be0f48); /* extend al into rcx */
            else if (bt == VT_SHORT)
                o(uns ? 0xc8b70f : 0xc8bf0f48);
            else
                o(uns ? 0xc189 : 0xc86348);
            o(0xc83148);            /* xor rax,rcx */
            if (!uns) {
                o(0x3ff9c148);      /* sar rcx,63 */
                o(0xca3148);        /* xor rdx,rcx */
            }
            o(0xc20948);            /* or rdx,rax */
        }
        o(0xc0950f);                /* setne al */
    }
    o(0xc0b60f);                    /* movzx eax,al */
}

static void k64_overflow(int op, int declared)
{
    int left, right, target, constant = 0;
    int predicate = declared == K64_PREDICATE;
    int saved_nocode = nocode_wanted;
    int check_only = predicate && (saved_nocode || const_wanted);
    if (check_only)
        nocode_wanted = K64_TRACK_EFFECTS;
    next();
    skip('(');
    left = k64_overflow_operand(declared);
    skip(',');
    right = k64_overflow_operand(declared);
    skip(',');
    expr_eq();
    skip(')');
    if (predicate) {
        target = vtop->type.t;
        if (!is_integer_btype(target & VT_BTYPE))
            tcc_error("overflow predicate requires an integer result type");
        /* Do not promote or load an ordinary lvalue. Preserve its bitfield
           metadata before evaluating a required volatile access. */
        if ((target & VT_VOLATILE) && (vtop->r & VT_LVAL)) {
            if (nocode_wanted)
                k64_note_effect();
            else
                gv(RC_INT);
        }
        if (!(target & VT_BITFIELD))
            target &= VT_BTYPE | VT_UNSIGNED;
        constant = k64_overflow_constant(vtop - 2) && k64_overflow_constant(vtop - 1)
                   && nocode_wanted != K64_HAS_EFFECTS;
        if (check_only) {
            int effects = nocode_wanted == K64_HAS_EFFECTS;
            nocode_wanted = saved_nocode;
            if (effects)
                k64_note_effect();
        }
    } else {
        k64_note_effect();
        if ((vtop->type.t & VT_BTYPE) != VT_PTR)
            tcc_error("overflow builtin requires a result pointer");
        target = vtop->type.ref->type.t;
        if (!is_integer_btype(target & VT_BTYPE) || (target & VT_CONSTANT))
            tcc_error("overflow builtin requires a writable integer result");
        target &= VT_BTYPE | VT_UNSIGNED;
        if (declared >= 0 && target != declared)
            tcc_error("wrong result type for overflow builtin");
    }
    if (constant || check_only || nocode_wanted) {
        int result = constant ? k64_overflow_fold(op, target, left, right) : 0;
        vpop();
        vpop();
        vpop();
        vseti(constant ? VT_CONST : VT_LOCAL, result);
    } else {
        save_regs(3);
        if (!predicate)
            gv(RC_R10);
        vpop();
        gv(RC_RCX);
        vpop();
        gv(RC_RAX);
        k64_overflow_emit(op, left, right, target, !predicate);
        vtop->r = TREG_RAX;
        vtop->r2 = VT_CONST;
    }
    vtop->type.t = VT_BOOL;
    vtop->type.ref = NULL;
}
