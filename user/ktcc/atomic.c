/* Scalar C11 and GCC atomics for the native x86-64 frontend. The same emitter
   runs in the host seed, the guest compiler, and libtcc. */
enum {
    K64_A_LOCK_FREE = -2, K64_A_INIT, K64_A_FENCE, K64_A_SIGNAL, K64_A_LOAD, K64_A_STORE, K64_A_EXCHANGE,
    K64_A_CLEAR, K64_A_TEST, K64_A_CAS_OLD, K64_A_CAS_BOOL, K64_A_CAS_EXPECT,
    K64_A_ADD, K64_A_SUB, K64_A_AND, K64_A_OR, K64_A_XOR, K64_A_NAND
};

/* [r10] is the target, [r11] the optional expected value. Operands never
   require an alignment fixup or an out-of-line helper on this target. */
static void k64_atomic_mem(int width, int lock, int code, int modrm)
{
    if (width == 2)
        g(0x66);
    if (lock)
        g(0xf0);
    g(width == 8 ? 0x49 : 0x41);
    o(code);
    g(modrm);
}

/* RCX contains the operand. For legacy CAS, RAX contains the expected
   value. Use full barriers even for weaker orders, and implement weak
   compare-exchange with the same strong instruction. */
static void k64_atomic_emit(int op, int width, int uns, int after)
{
    int byte = width == 1, retry;
    if (op == K64_A_FENCE) {
        o(0xf0ae0f);                    /* mfence */
        return;
    }
    if (op == K64_A_SIGNAL)
        return; /* This compiler never moves memory accesses across calls. */
    if (op == K64_A_LOAD) {
        k64_atomic_mem(width, 0, byte ? 0x8a : 0x8b, 0x02);
    } else if (op <= K64_A_TEST) {
        if (op == K64_A_CLEAR)
            o(0xc931);                  /* xor ecx,ecx */
        if (op == K64_A_TEST) {
            g(0xb9);                    /* mov ecx,1 */
            gen_le32(1);
        }
        if (op == K64_A_STORE && after)
            o(0xc88948);                /* assignment yields the new value */
        k64_atomic_mem(width, 0, byte ? 0x86 : 0x87, 0x0a); /* xchg [r10],rcx */
        if ((op == K64_A_STORE && !after) || op == K64_A_CLEAR)
            return;
        if (op == K64_A_TEST) {
            o(0xc984);                  /* test cl,cl */
            o(0xc0950f);                /* setne al */
            o(0xc0b60f);
            return;
        }
        if (op != K64_A_STORE)
            o(0xc88948);                /* mov rax,rcx */
    } else if (op <= K64_A_CAS_EXPECT) {
        if (op == K64_A_CAS_EXPECT)
            k64_atomic_mem(width, 0, byte ? 0x8a : 0x8b, 0x03); /* mov rax,[r11] */
        k64_atomic_mem(width, 1, byte ? 0xb00f : 0xb10f, 0x0a);
        if (op == K64_A_CAS_EXPECT) {
            g(0x74);                    /* je success (MOV preserves ZF) */
            g(3 + (width == 2));
            k64_atomic_mem(width, 0, byte ? 0x88 : 0x89, 0x03); /* mov [r11],rax */
        }
        if (op != K64_A_CAS_OLD) {
            o(0xc0940f);                /* sete al */
            o(0xc0b60f);
            return;
        }
    } else if (op == K64_A_ADD || op == K64_A_SUB) {
        if (op == K64_A_SUB)
            o(0xd9f748);                /* neg rcx */
        o(0xca8948);                    /* mov rdx,rcx */
        k64_atomic_mem(width, 1, byte ? 0xc00f : 0xc10f, 0x12); /* lock xadd [r10],rdx */
        o(after ? 0x0a048d48 : 0xd08948); /* lea rax,[rdx+rcx] or mov rax,rdx */
    } else {
        k64_atomic_mem(width, 0, byte ? 0x8a : 0x8b, 0x02); /* mov rax,[r10] */
        retry = ind;
        o(0xc28948);                    /* mov rdx,rax */
        o(op == K64_A_OR ? 0xca0948 : op == K64_A_XOR ? 0xca3148 : 0xca2148);
        if (op == K64_A_NAND)
            o(0xd2f748);                /* not rdx */
        k64_atomic_mem(width, 1, byte ? 0xb00f : 0xb10f, 0x12);
        g(0x75);                        /* jne retry with updated rax */
        g(retry - ind - 1);
        if (after)
            o(0xd08948);                /* mov rax,rdx */
    }
    if (width == 1)
        o(uns ? 0xc0b60f : 0xc0be0f);
    else if (width == 2)
        o(uns ? 0xc0b70f : 0xc0bf0f);
    else if (width == 4)
        o(0xc089);                      /* remove stale upper bits */
}

/* C11 pointer arithmetic uses elements. The GNU fetch builtins take
   byte counts, so the C11 and implicit paths scale before entering XADD. */
static int k64_atomic_stride(CType *ptr)
{
    CType *item = pointed_type(ptr);
    int align, size = type_size(item, &align);
    if (size <= 0 || (item->t & VT_VLA) || (item->t & VT_BTYPE) == VT_VOID ||
        (item->t & VT_BTYPE) == VT_FUNC)
        tcc_error("atomic pointer arithmetic needs a complete object type");
    return size;
}

static void k64_atomic_scale(int stride)
{
    if (stride != 1) {
        vpushi(stride);
        gen_op('*');
    }
}

/* The target address and RHS are evaluated once. A general compound
   assignment keeps those operands in frame slots over the CMPXCHG retry
   and lets the normal C expression generator perform the promotions. */
static void k64_atomic_assign(int op, int post)
{
    CType value = vtop[-1].type;
    int bt = value.t & VT_BTYPE, rhs = vtop->type.t & VT_BTYPE;
    int align, width = type_size(&value, &align), retry, kind = -1;
    k64_note_effect();
    if (value.t & VT_CONSTANT)
        tcc_error("assignment to const atomic object");
    value.t &= ~(VT_ATOMIC | VT_VOLATILE | VT_STORAGE);
    if (op == '=') {
        kind = K64_A_STORE;
        gen_assign_cast(&value);
    } else if (bt == VT_PTR) {
        CType offset = {VT_LLONG, NULL};
        if ((op != '+' && op != '-') || (!is_integer_btype(rhs) && rhs != VT_ENUM && rhs != VT_BOOL))
            tcc_error("invalid atomic pointer operation");
        gen_cast(&offset);
        k64_atomic_scale(k64_atomic_stride(&value));
        kind = op == '+' ? K64_A_ADD : K64_A_SUB;
    } else if (bt != VT_BOOL && (is_integer_btype(rhs) || rhs == VT_BOOL || rhs == VT_ENUM)) {
        if (op == '+') kind = K64_A_ADD;
        if (op == '-') kind = K64_A_SUB;
        if (op == '&') kind = K64_A_AND;
        if (op == '|') kind = K64_A_OR;
        if (op == '^') kind = K64_A_XOR;
        if (kind >= 0)
            gen_cast(&value);
    }
    if (nocode_wanted) {
        vpop();
        vpop();
        vset(&value, VT_LOCAL, 0);
        return;
    }
    if (kind < 0 && !is_integer_btype(rhs) && rhs != VT_BOOL && rhs != VT_ENUM)
        tcc_error("expected an integer operand for atomic compound assignment");
    gv(RC_INT);
    vswap();
    vtop->type = value;
    mk_pointer(&vtop->type);
    gaddrof();
    gv(RC_INT);
    vswap();
    save_regs(0);
    if (kind >= 0) {
        gv(RC_RCX);
        vpop();
        gv(RC_R10);
        vpop();
        k64_atomic_emit(kind, width, value.t & VT_UNSIGNED, !post);
    } else {
        retry = ind;
        vpushv(vtop - 1);
        indir();
        gv(RC_RAX);
        save_regs(0);
        vdup();
        vpushv(vtop - 2);
        gen_op(op);
        gen_cast(&value);
        gv(RC_RCX);
        vpop();
        gv(RC_RAX);
        vpop();
        vpop();
        gv(RC_R10);
        vpop();
        k64_atomic_mem(width, 1, width == 1 ? 0xb00f : 0xb10f, 0x0a);
        oad(0x850f, retry - ind - 6);   /* jne retry */
        if (!post)
            o(0xc88948);
    }
    vset(&value, TREG_RAX, 0);
}

/* Order and weak arguments may have side effects. A run-time order
   always maps to the strongest ordering supported by this instruction. */
static int k64_atomic_order(int op, int failure)
{
    int bt, known = -1;
    expr_eq();
    bt = vtop->type.t & VT_BTYPE;
    if (!is_integer_btype(bt) && bt != VT_BOOL && bt != VT_ENUM)
        tcc_error("atomic order and weak arguments must be integers");
    if (op >= 0 && k64_overflow_constant(vtop)) {
        uint64_t order = vtop->c.i;
        if (order > 5 || ((failure || op == K64_A_LOAD) && (order == 3 || order == 4)) ||
            ((op == K64_A_STORE || op == K64_A_CLEAR) && order != 0 && order != 3 && order != 5))
            tcc_error("invalid atomic memory order");
        known = order;
    }
    if (!nocode_wanted && (vtop->type.t & VT_VOLATILE) && (vtop->r & VT_LVAL))
        gv(RC_INT);
    vpop();
    return known;
}

static void k64_atomic_value(CType *value)
{
    skip(',');
    expr_eq();
    gen_assign_cast(value);
    if (!nocode_wanted)
        gv(RC_INT);
}

/* Evaluate the size and address once. A supported width is a power of
   two up to eight and the address must be a multiple of that width. */
static void k64_atomic_lock_free(void)
{
    CType word = {VT_LLONG | VT_UNSIGNED, NULL}, boolean = {VT_BOOL, NULL};
    expr_eq();
    gen_cast(&word);
    if (!nocode_wanted)
        gv(RC_INT);
    skip(',');
    expr_eq();
    gen_cast(&word);
    skip(')');
    if (nocode_wanted) {
        vpop();
        vpop();
        vset(&boolean, VT_LOCAL, 0);
        return;
    }
    gv(RC_INT);
    save_regs(0);
    gv(RC_RCX);
    vpop();
    gv(RC_RAX);
    vpop();
    o(0xc10948);                       /* or rcx,rax (address | width) */
    o(0xc8ff48);                       /* dec rax (width - 1) */
    o(0x08f88348);                     /* cmp rax,8 */
    o(0xc2920f);                       /* setb dl */
    o(0xc18548);                       /* test rcx,rax */
    o(0xc0940f);                       /* sete al */
    o(0xd020);                         /* and al,dl */
    o(0xc0b60f);                       /* movzx eax,al */
    vset(&boolean, TREG_RAX, 0);
}

/* modern selects legacy __sync (0), GNU __atomic (1) or C11 (2). */
static void k64_atomic(int op, int modern, int after)
{
    CType result, value, expected;
    int bt, size = 0, align, args = 0, compare, operand, flag, success, failure;
    int init = op == K64_A_INIT;
    next();
    skip('(');
    if (op == K64_A_LOCK_FREE) {
        k64_atomic_lock_free();
        return;
    }
    if (init)
        op = K64_A_STORE;
    result.t = VT_VOID;
    result.ref = NULL;
    flag = op == K64_A_TEST || (modern && op == K64_A_CLEAR);
    compare = op == K64_A_CAS_EXPECT || op == K64_A_CAS_BOOL || op == K64_A_CAS_OLD;
    operand = op != K64_A_LOAD && op != K64_A_CLEAR && op != K64_A_TEST;
    if (op != K64_A_FENCE && op != K64_A_SIGNAL) {
        expr_eq();
        if ((vtop->type.t & VT_BTYPE) != VT_PTR)
            tcc_error("atomic operation requires a pointer");
        value = *pointed_type(&vtop->type);
        if (modern == 2 && !(value.t & VT_ATOMIC))
            tcc_error("C11 operation requires an atomic object");
        if (op != K64_A_LOAD && (value.t & VT_CONSTANT))
            tcc_error("atomic operation requires writable storage");
        value.t &= ~(VT_VOLATILE | VT_CONSTANT | VT_STORAGE | VT_ATOMIC);
        if (flag) {
            value.t = VT_BYTE | VT_UNSIGNED;
            value.ref = NULL;
        }
        bt = value.t & VT_BTYPE;
        if ((!is_integer_btype(bt) && bt != VT_PTR && !(modern && (bt == VT_BOOL || bt == VT_ENUM) && op < K64_A_ADD)) ||
            (value.t & (VT_ARRAY | VT_VLA)))
            tcc_error("atomic operation requires an integer or pointer object");
        size = type_size(&value, &align);
        if (!nocode_wanted)
            gv(RC_INT);
        ++args;
        if (op == K64_A_TEST || op == K64_A_CAS_EXPECT || op == K64_A_CAS_BOOL)
            result.t = VT_BOOL;
        else if (op != K64_A_STORE && op != K64_A_CLEAR)
            result = value;
        if (op == K64_A_CAS_EXPECT) {
            skip(',');
            expr_eq();
            if ((vtop->type.t & VT_BTYPE) != VT_PTR)
                tcc_error("atomic compare-exchange requires an expected pointer");
            expected = *pointed_type(&vtop->type);
            expected.t &= ~VT_VOLATILE;
            if ((expected.t & VT_CONSTANT) || !k64_types_match(&expected, &value))
                tcc_error("wrong expected type for atomic compare-exchange");
            if (!nocode_wanted)
                gv(RC_INT);
            ++args;
        } else if (compare) {
            k64_atomic_value(&value);
            ++args;
        }
        if (operand) {
            if (op >= K64_A_ADD && bt == VT_PTR) {
                if (modern == 2 && op != K64_A_ADD && op != K64_A_SUB)
                    tcc_error("invalid atomic pointer operation");
                value.t = VT_LLONG | VT_UNSIGNED;
                value.ref = NULL;
            }
            k64_atomic_value(&value);
            if (modern == 2 && op >= K64_A_ADD && bt == VT_PTR)
                k64_atomic_scale(k64_atomic_stride(&result));
            ++args;
        }
        if (modern && !init)
            skip(',');
    }
    if (modern && !init) {
        if (op == K64_A_CAS_EXPECT && modern == 1) {
            k64_atomic_order(-1, 0);
            skip(',');
        }
        success = k64_atomic_order(op, 0);
        if (op == K64_A_CAS_EXPECT) {
            skip(',');
            failure = k64_atomic_order(op, 1);
            if (success >= 0 && (failure > success || (success == 3 && failure > 0)))
                tcc_error("failure order is stronger than success order");
        }
    }
    skip(')');
    k64_note_effect();
    if (nocode_wanted) {
        while (args-- > 0)
            vpop();
        vseti(VT_LOCAL, 0);
    } else {
        /* Evaluate all operands before reserving fixed registers. Spill
           other expressions so nested atomic calls also work. */
        save_regs(0);
        if (args) {
            if (operand) {
                gv(RC_RCX);
                vpop();
            }
            if (compare) {
                gv(op == K64_A_CAS_EXPECT ? RC_R11 : RC_RAX);
                vpop();
            }
            gv(RC_R10);
            vpop();
        }
        k64_atomic_emit(op, size, result.t & VT_UNSIGNED, after);
        vseti(TREG_RAX, 0);
    }
    vtop->type = result;
}
