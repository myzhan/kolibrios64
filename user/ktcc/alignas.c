/* C11 alignment specifiers belong to the declared object or member,
   never to the base type or to a tag defined in the same declaration. */
static int k64_complete_type(CType *type);

static void k64_alignas(AttributeDef *ad)
{
    CType type;
    AttributeDef operand;
    int saved = nocode_wanted, bt, n;
    uint64_t value;
    next();
    skip('(');
    nocode_wanted = K64_TRACK_EFFECTS;
    if (parse_btype(&type, &operand)) {
        type_decl(&type, &operand, &n, TYPE_ABSTRACT);
        if (type.t & VT_STORAGE)
            tcc_error("invalid type in _Alignas");
        value = k64_complete_type(&type);
        if (operand.a.aligned > value)
            value = operand.a.aligned;
    } else {
        expr_const1();
        bt = vtop->type.t & VT_BTYPE;
        if ((!is_integer_btype(bt) && bt != VT_BOOL && bt != VT_ENUM) ||
            (vtop->r & (VT_VALMASK | VT_LVAL | VT_SYM)) != VT_CONST ||
            nocode_wanted == K64_HAS_EFFECTS)
            tcc_error("expected an integer constant or type in _Alignas");
        value = bt == VT_LLONG ? vtop->c.i : (uint32_t)vtop->c.i;
        vpop();
    }
    nocode_wanted = saved;
    skip(')');
    if (value > 4096 || (value & (value - 1)))
        tcc_error("_Alignas requires zero or a power of two up to 4096");
    ad->alignas_seen = 1;
    if (ad->c_alignment < value)
        ad->c_alignment = value;
}

static int k64_natural_alignment(CType *type)
{
    int align;
    while (type->t & VT_VLA)
        type = &type->ref->type;
    type_size(type, &align);
    return align;
}

static void k64_apply_alignment(CType *type, AttributeDef *ad, int bitfield)
{
    int bt = type->t & VT_BTYPE;
    if (!ad->alignas_seen)
        return;
    if (ad->register_object || bitfield || (type->t & VT_TYPEDEF) ||
        bt == VT_VOID || bt == VT_FUNC)
        tcc_error("_Alignas requires an object or non-bit-field member");
    if (ad->c_alignment) {
        if (ad->c_alignment < k64_natural_alignment(type))
            tcc_error("_Alignas cannot reduce natural alignment");
        if (ad->a.aligned < ad->c_alignment)
            ad->a.aligned = ad->c_alignment;
    }
}

/* Symbols keep the required alignment separately from the type. An
   extern declaration may omit it, but explicit requests must agree
   and a later definition must honor the declaration. */
static void k64_object_alignment(CType *type, AttributeDef *ad, int v, int scope)
{
    Sym *old;
    int prior, requested;
    k64_apply_alignment(type, ad, 0);
    ad->realign = 0;
    if ((type->t & (VT_TYPEDEF | VT_INLINE)) || (type->t & VT_BTYPE) == VT_FUNC ||
        (scope != VT_CONST && !(type->t & VT_EXTERN)))
        return;
    old = sym_find(v);
    if (!old || (old->type.t & VT_BTYPE) == VT_FUNC)
        return;
    prior = old->object_align;
    requested = ad->a.aligned;
    if (ad->c_alignment && prior && prior != ad->c_alignment)
        tcc_error("conflicting _Alignas declarations");
    if (old->strict_align && !ad->c_alignment &&
        (!(type->t & VT_EXTERN) || tok == '='))
        tcc_error("definition must match previous _Alignas");
    if (!(old->type.t & VT_EXTERN) && ad->c_alignment && !old->strict_align) {
        /* Realign an earlier tentative definition in BSS or COMMON.
           Reuse its ELF symbol so existing references follow the move. */
        if (old->initialized || scope != VT_CONST)
            tcc_error("conflicting _Alignas definition");
        ad->realign = 1;
        type->t = (type->t & ~VT_EXTERN) | (old->type.t & VT_STATIC);
    }
    if (prior > requested)
        ad->a.aligned = prior;
}

/* RBP is aligned to 16. Reserve a padded slot so an aligned address can
   be recomputed at each use, even on a jump past the declaration. The
   extra space is part of the fixed frame, not a per-iteration alloca. */
static int k64_frame_slot(int size, int align)
{
    int base, unit = align > 16 ? 16 : align;
    if (size < 0 || (long)loc - size - align < -2147483647L)
        tcc_error("stack frame too large");
    base = (loc - size) & -unit;
    loc = base - (align - unit);
    return base;
}

static void k64_frame_value(CType *type, int flags, int addr, int base, int align)
{
    if (align <= 16 || nocode_wanted) {
        vset(type, flags, addr);
        return;
    }
    vset(&size_type, VT_LOCAL, base);
    vpushs(-align);
    gen_op('&');
    if (addr != base) {
        vpushs(addr - base);
        gen_op('+');
    }
    vtop->type = *type;
    vtop->r |= flags & ~VT_VALMASK;
}

/* All writes of a local initializer, including zero-fill of omitted
   fields, are relative to the same aligned base. Save this pair around
   nested compound literals and initializer expressions. */
static int k64_init_base, k64_init_align;
