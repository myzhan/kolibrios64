/* These GNU calls work without <string.h>. Distinguish compiler-created
   strings from named arrays and writable compound literals. The marker
   belongs to the anonymous symbol, never to a generated SValue. */
enum { K64_LITERAL = 1 << 28 };

static const unsigned char *k64_literal(SValue *arg, size_t *remaining)
{
    Sym *s;
    ElfW(Sym) *entry;
    if ((arg->r & (VT_VALMASK | VT_LVAL | VT_SYM)) != (VT_CONST | VT_SYM))
        return NULL;
    s = arg->sym;
    if (s->v < SYM_FIRST_ANOM || !(s->r & K64_LITERAL) ||
        s->c <= 0 || s->c >= symtab_section->data_offset / sizeof(*entry))
        return NULL;
    entry = (ElfW(Sym) *)symtab_section->data + s->c;
    if (entry->st_shndx != data_section->sh_num ||
        entry->st_value > data_section->data_offset ||
        entry->st_size > data_section->data_offset - entry->st_value ||
        (unsigned long long)arg->c.i >= entry->st_size)
        return NULL;
    *remaining = entry->st_size - arg->c.i;
    return data_section->data + entry->st_value + arg->c.i;
}

/* Look up the bytes only after parsing all arguments. A nested initializer
   can move .data. For memchr keep the original symbol and a RELA addend. */
static int k64_fold_memory(int op, int count, CType *result)
{
    SValue *args = vtop - count + 1;
    const unsigned char *a, *b;
    size_t len, other, i, limit;
    int cmp = 0;
    if (op == TOK_builtin_memset || op == TOK_builtin_memcpy || op == TOK_builtin_memmove)
        return 0;
    a = k64_literal(args, &len);
    if (!a)
        return 0;
    if (op == TOK_builtin_strlen) {
        for (i = 0; i < len && a[i]; ++i) {}
        if (i == len)
            return 0;
        --vtop;
        vpush64(result->t, i);
        return 1;
    }
    if (count == 3) {
        if ((vtop->r & (VT_VALMASK | VT_LVAL | VT_SYM)) != VT_CONST)
            return 0;
        limit = vtop->c.i;
        if (limit > len)
            return 0;
    } else {
        limit = len;
    }
    if (op == TOK_builtin_memchr) {
        if ((args[1].r & (VT_VALMASK | VT_LVAL | VT_SYM)) != VT_CONST)
            return 0;
        vtop = args;
        vtop->type = *result;
        for (i = 0; i < limit; ++i) {
            if (a[i] == (unsigned char)args[1].c.i) {
                vtop->c.i += i;
                return 1;
            }
        }
        --vtop;
        vset(result, VT_CONST, 0);
        return 1;
    }
    b = k64_literal(args + 1, &other);
    if (!b || (op == TOK_builtin_memcmp && limit > other))
        return 0;
    for (i = 0; i < limit && i < other; ++i) {
        cmp = (int)a[i] - (int)b[i];
        if (cmp || (op == TOK_builtin_strcmp && !a[i]))
            break;
    }
    vtop -= count;
    vpushi(cmp);
    return 1;
}

static void k64_memory_builtin(int op)
{
    int count = op == TOK_builtin_strlen ? 1 : op == TOK_builtin_strcmp ? 2 : 3;
    int write = op == TOK_builtin_memcpy || op == TOK_builtin_memmove || op == TOK_builtin_memset;
    CType length = size_type, pointer, result, target;
    int i;
    length.t |= VT_UNSIGNED;
    pointer.t = VT_VOID;
    pointer.ref = NULL;
    mk_pointer(&pointer);
    result = write || op == TOK_builtin_memchr ? pointer :
             op == TOK_builtin_strlen ? length : int_type;
    next();
    skip('(');
    for (i = 0; i < count; ++i) {
        if (i)
            skip(',');
        expr_eq();
        if (i == 2 || (i == 1 && (op == TOK_builtin_memset || op == TOK_builtin_memchr))) {
            int bt = vtop->type.t & VT_BTYPE;
            if (!is_integer_btype(bt) && bt != VT_ENUM && bt != VT_BOOL && !is_float(bt))
                tcc_error("expected arithmetic argument to memory builtin");
            target = i == 2 ? length : int_type;
        } else {
            if ((vtop->type.t & VT_BTYPE) != VT_PTR && !is_null_pointer(vtop))
                tcc_error("expected pointer argument to memory builtin");
            target.t = count < 3 ? VT_BYTE : VT_VOID;
            if (i || !write)
                target.t |= VT_CONSTANT;
            target.ref = NULL;
            mk_pointer(&target);
        }
        gen_assign_cast(&target);
    }
    skip(')');
    if (k64_fold_memory(op, count, &result))
        return;
    if (nocode_wanted) {
        k64_note_effect();
        vtop -= count;
        vset(&result, VT_LOCAL, 0);
    } else {
        /* Use a separate compiler identifier to avoid capturing a local
           named e.g. memcpy. Emit an ordinary libc symbol in the object. */
        const char *name = get_tok_str(op, NULL) + sizeof("__builtin_") - 1;
        int label = tok_alloc(name, strlen(name))->tok;
        vpush_global_sym(&func_old_type, op);
        vtop->sym->asm_label = label;
        vrott(count + 1);
        gfunc_call(count);
        vset(&result, REG_IRET, 0);
    }
}
