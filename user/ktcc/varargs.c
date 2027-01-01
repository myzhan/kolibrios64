/* SysV AMD64 va_list is an array of one 24-byte record. As a parameter
   it decays to a pointer. Install one canonical record per translation
   unit so a header-free __builtin_va_list and <stdarg.h> interoperate. */
static Sym *k64_va_tag;

static Sym *k64_va_field(Sym *prev, const char *name, CType *type, int offset)
{
    int id = tok_alloc(name, strlen(name))->tok;
    prev->next = sym_push(id | SYM_FIELD, type, 0, offset);
    return prev->next;
}

static void k64_init_va_list(void)
{
    CType type, field;
    Sym *p;
    int name = tok_alloc("__va_list_tag", 13)->tok;
    type.t = TOK_STRUCT;
    type.ref = NULL;
    k64_va_tag = sym_push(name | SYM_STRUCT, &type, 8, 24);
    field.t = VT_INT | VT_UNSIGNED;
    field.ref = NULL;
    p = k64_va_field(k64_va_tag, "gp_offset", &field, 0);
    p = k64_va_field(p, "fp_offset", &field, 4);
    /* The original runtime aliases the low word before va_start. */
    p = k64_va_field(p, "overflow_offset", &field, 8);
    p->r = 1;
    p = k64_va_field(p, "overflow_arg_area", &char_pointer_type, 8);
    k64_va_field(p, "reg_save_area", &char_pointer_type, 16);
    type.t = VT_STRUCT;
    type.ref = k64_va_tag;
    mk_pointer(&type);
    type.t |= VT_ARRAY | VT_TYPEDEF;
    type.ref->c = 1;
    sym_push(TOK_K64_VA_LIST, &type, 0, 0);
}

static void k64_va_operand(int write)
{
    CType *type;
    expr_eq();
    type = &vtop->type;
    if ((type->t & VT_BTYPE) != VT_PTR ||
        (pointed_type(type)->t & VT_BTYPE) != VT_STRUCT ||
        pointed_type(type)->ref != k64_va_tag ||
        (write && (pointed_type(type)->t & VT_CONSTANT)))
        tcc_error("expected va_list operand");
}

/* Use the same __va_start / __va_arg entry points as TinyCC's stdarg.h.
   Passing the caller's frame explicitly also works in libtcc memory mode. */
static void k64_va_call(int op, const char *name, int n)
{
    if (nocode_wanted) {
        vtop -= n;
        return;
    }
    vpush_global_sym(&func_old_type, op);
    vtop->sym->asm_label = tok_alloc(name, strlen(name))->tok;
    vrott(n + 1);
    gfunc_call(n);
}

static void k64_va_builtin(int op)
{
    CType type;
    int align, size, bt, kind;
    next();
    skip('(');
    k64_va_operand(op != TOK_builtin_va_end);
    k64_note_effect();
    if (op == TOK_builtin_va_start) {
        int saved = nocode_wanted, saved_const = const_wanted;
        if (!func_var || !cur_text_section)
            tcc_error("__builtin_va_start requires a variadic function");
        skip(',');
        /* The last named parameter identifies the end of the fixed
           arguments. Actual locations are known from the prologue. */
        nocode_wanted = K64_DISCARDED;
        const_wanted = 0;
        expr_eq();
        vpop();
        nocode_wanted = saved;
        const_wanted = saved_const;
        skip(')');
        vset(&char_pointer_type, VT_LOCAL, 0);
        k64_va_call(op, "__va_start", 2);
    } else if (op == TOK_builtin_va_copy) {
        indir();
        skip(',');
        k64_va_operand(0);
        indir();
        skip(')');
        vstore();
        vpop();
    } else if (op == TOK_builtin_va_arg) {
        skip(',');
        parse_type(&type);
        skip(')');
        bt = type.t & VT_BTYPE;
        if (bt == VT_VOID || bt == VT_FUNC || (type.t & (VT_ARRAY | VT_VLA)) ||
            (size = type_size(&type, &align)) <= 0)
            tcc_error("expected complete object type for __builtin_va_arg");
        if (bt == VT_BOOL || bt == VT_SHORT || bt == VT_BYTE || bt == VT_FLOAT)
            tcc_error("request the promoted type in __builtin_va_arg");
        kind = classify_x86_64_va_arg(&type);
        if (kind == 3 || kind == 4 || kind == 5) {
            k64_mixed_va(&type, kind == 5 ? -1 : kind == 3 ? 0 : 8, align);
            return;
        }
        vpushi(kind);
        vpushi(size);
        vpushi(align);
        k64_va_call(op, "__va_arg", 4);
        if (nocode_wanted) {
            vset(&type, VT_LOCAL, 0);
        } else {
            mk_pointer(&type);
            vset(&type, REG_IRET, 0);
            indir();
            if (bt != VT_STRUCT)
                gv(bt == VT_LDOUBLE ? RC_ST0 : bt == VT_DOUBLE ? RC_FLOAT : RC_INT);
        }
        return;
    } else {
        skip(')');
        vpop(); /* No resources to release on this target. */
    }
    vseti(VT_LOCAL, 0);
    vtop->type.t = VT_VOID;
}
