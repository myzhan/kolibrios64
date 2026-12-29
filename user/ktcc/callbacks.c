/* Included in TinyCC's tccgen.c by gen-ktcc.py. A zero field means that
 * the attribute was absent. Keep explicit priority zero distinct from the
 * default (unnumbered section), even on a prototype without a body. */
static void expr_const1(void);

static void k64_callback_priority(unsigned *slot,unsigned value)
{
    if (*slot && *slot != value)
        tcc_error("conflicting callback priorities");
    *slot = value;
}

static int k64_callback_attribute(AttributeDef *ad,int token)
{
    const char *name = get_tok_str(token, NULL);
    unsigned *slot, priority = 65536;
    if (!strcmp(name, "constructor") || !strcmp(name, "__constructor__"))
        slot = &ad->callbacks.init;
    else if (!strcmp(name, "destructor") || !strcmp(name, "__destructor__"))
        slot = &ad->callbacks.fini;
    else
        return 0;
    if (tok == '(') {
        next();
        if (tok != ')') {
            /* expr_const returns int. Inspect the full value before any
             * narrowing, including enum constants and 64-bit expressions. */
            expr_const1();
            int type = vtop->type.t & VT_BTYPE;
            if ((vtop->r & (VT_VALMASK | VT_LVAL | VT_SYM)) != VT_CONST ||
                (type != VT_INT && type != VT_LLONG && type != VT_SHORT &&
                 type != VT_BYTE && type != VT_BOOL && type != VT_ENUM) ||
                vtop->c.i > 65535 || tok != ')')
                tcc_error("callback priority must be an integer constant in 0..65535");
            priority = vtop->c.i;
            vpop();
        }
        skip(')');
    }
    k64_callback_priority(slot, priority + 1);
    return 1;
}

static int k64_has_callbacks(CallbackAttributes attr)
{
    return attr.init || attr.fini;
}

static void k64_check_callback(const CType *type, int scope, const AttributeDef *ad)
{
    if (scope != VT_CONST || (type->t & VT_BTYPE) != VT_FUNC ||
        (type->t & VT_TYPEDEF) || ad->alias_target ||
        (type->ref->type.t & VT_BTYPE) != VT_VOID || type->ref->next ||
        type->ref->c == FUNC_ELLIPSIS)
        tcc_error("callback attribute requires a file-scope void function with no arguments");
}

/* The named function symbol lives until the end of this translation unit.
 * Its type.ref, including the argument list, may be replaced at definition. */
static void k64_merge_callbacks(Sym *sym, const AttributeDef *ad)
{
    if (ad->callbacks.init)
        k64_callback_priority(&sym->callbacks.init, ad->callbacks.init);
    if (ad->callbacks.fini)
        k64_callback_priority(&sym->callbacks.fini, ad->callbacks.fini);
}

static void k64_emit_callback(Sym *sym, unsigned value, int type)
{
    if (!value)
        return;
    char name[32];
    const char *base = type == SHT_INIT_ARRAY ? ".init_array" : ".fini_array";
    if (value == 65537)
        strcpy(name, base);
    else
        snprintf(name, sizeof(name), "%s.%u", base, value - 1);
    Section *sec = find_section(tcc_state, name);
    if ((sec->sh_type != SHT_PROGBITS && sec->sh_type != type) ||
        (sec->sh_flags & ~(SHF_ALLOC | SHF_WRITE)) || (sec->data_offset & 7))
        tcc_error("invalid callback array '%s'", name);
    sec->sh_type = type;
    sec->sh_flags = SHF_ALLOC | SHF_WRITE;
    sec->sh_entsize = sec->sh_addralign = 8;
    size_t offset = sec->data_offset;
    memset(section_ptr_add(sec, 8), 0, 8);
    put_elf_reloca(symtab_section, sec, offset, R_X86_64_64, sym->c, 0);
}
