/* GCC scalar machine modes on SysV AMD64. Use identifier spellings
   here: a plain 'mode', 'word' or 'byte' is still legal in C code. */
static void k64_parse_mode(AttributeDef *ad)
{
    static const struct {
        const char *name;
        unsigned type;
    } modes[] = {
        {"QI", VT_BYTE}, {"byte", VT_BYTE}, {"HI", VT_SHORT},
        {"SI", VT_INT}, {"DI", VT_LLONG}, {"word", VT_LLONG},
        {"pointer", VT_LLONG}, {"SF", VT_FLOAT}, {"DF", VT_DOUBLE},
        {"XF", VT_LDOUBLE}
    };
    const char *name;
    size_t n;
    unsigned i;
    skip('(');
    if (tok < TOK_IDENT)
        expect("machine mode");
    name = get_tok_str(tok, NULL);
    n = strlen(name);
    if (n > 4 && name[0] == '_' && name[1] == '_' &&
        name[n-2] == '_' && name[n-1] == '_') {
        name += 2;
        n -= 4;
    }
    for (i = 0; i < sizeof(modes)/sizeof(modes[0]); ++i) {
        if (strlen(modes[i].name) == n && !memcmp(name, modes[i].name, n))
            break;
    }
    if (i == sizeof(modes)/sizeof(modes[0]))
        tcc_error("unsupported machine mode '%s'", get_tok_str(tok, NULL));
    /* Zero means no attribute. VT_INT itself has value zero. */
    if (ad->a.mode && ad->a.mode != modes[i].type + 1)
        tcc_error("conflicting machine modes");
    ad->a.mode = modes[i].type + 1;
    next();
    skip(')');
}

/* Mode zero is unset. Scalar modes use VT_BTYPE + 1. */
#define K64_VECTOR_MODE 15
static void k64_parse_vector(AttributeDef *ad)
{
    skip('(');
    if (expr_const() != 16)
        tcc_error("only 16-byte vectors are supported");
    skip(')');
    if (ad->a.mode && ad->a.mode != K64_VECTOR_MODE)
        tcc_error("conflicting machine modes");
    ad->a.mode = K64_VECTOR_MODE;
}

static void k64_apply_mode(CType *type, unsigned mode)
{
    int src = type->t & VT_BTYPE, dst;
    if (!mode)
        return;
    if (mode == K64_VECTOR_MODE) {
        CType tag, lanes = *type;
        Sym *record;
        int align, size;
        if (k64_vector(type))
            return;
        if ((type->t & (VT_ARRAY | VT_ATOMIC)) ||
            (src != VT_BYTE && src != VT_SHORT && src != VT_INT &&
             src != VT_LLONG && src != VT_FLOAT && src != VT_DOUBLE))
            tcc_error("invalid vector element type");
        tag.t = TOK_STRUCT;
        tag.ref = NULL;
        record = sym_push(anon_sym++ | SYM_STRUCT, &tag, 16, 16);
        record->is_vector = 1;
        lanes.t &= ~(VT_STORAGE | VT_CONSTANT | VT_VOLATILE);
        size = type_size(&lanes, &align);
        mk_pointer(&lanes);
        lanes.t |= VT_ARRAY;
        lanes.ref->c = 16 / size;
        record->next = sym_push(SYM_FIELD, &lanes, 0, 0);
        type->t = (type->t & (VT_STORAGE | VT_CONSTANT | VT_VOLATILE)) | VT_STRUCT;
        type->ref = record;
        return;
    }
    dst = mode - 1;
    if (is_integer_btype(src) && is_integer_btype(dst)) {
        /* DI, pointer and word use LP64 long rank. QI keeps the original
           signedness even if the compiler defaults plain char to unsigned. */
        type->t &= ~(VT_BTYPE | VT_LP64_LONG);
        type->t |= dst | VT_DEFSIGN;
        if (dst == VT_LLONG)
            type->t |= VT_LP64_LONG;
    } else if (is_float(src) && is_float(dst)) {
        type->t = (type->t & ~VT_BTYPE) | dst;
    } else {
        tcc_error("machine mode does not match the declared scalar type");
    }
}

/* Attributes may precede the type, follow the name or appear within
   parentheses. Resolve the completed declarator once. A declaration
   specifier is shared by comma-separated names, a suffix is local. */
static void k64_decl_body(CType *type, AttributeDef *ad, int *v, int td);

static void type_decl(CType *type, AttributeDef *ad, int *v, int td)
{
    unsigned inherited = ad->a.mode;
    k64_decl_body(type, ad, v, td);
    k64_apply_mode(type, ad->a.mode);
    ad->a.mode = inherited;
}
