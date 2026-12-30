/* C11 type queries for the LP64 frontend. A long has the machine
   representation of long long but need not select the same expression. */
static int k64_types_match(CType *a, CType *b)
{
    int bt;
    Sym *x, *y;
    if (!is_compatible_types(a, b))
        return 0;
    bt = a->t & VT_BTYPE;
    if (bt == VT_ENUM)
        return a->ref == b->ref;
    if (bt == VT_LLONG)
        return !((a->t ^ b->t) & VT_LP64_LONG);
    if (bt == VT_PTR) {
        if ((a->t & VT_ARRAY) && a->ref->c >= 0 && b->ref->c >= 0 &&
            a->ref->c != b->ref->c)
            return 0;
        return k64_types_match(pointed_type(a), pointed_type(b));
    }
    if (bt == VT_FUNC) {
        x = a->ref;
        y = b->ref;
        if (!k64_types_match(&x->type, &y->type))
            return 0;
        if (x->c == FUNC_OLD || y->c == FUNC_OLD)
            return 1;
        for (x = x->next, y = y->next; x && y; x = x->next, y = y->next)
            if (!k64_types_match(&x->type, &y->type))
                return 0;
        return !x && !y;
    }
    return 1;
}

/* The real-valued newlib tgmath macros also query the corresponding
   complex types. Keep their scalar type names distinct in a type query
   without exposing an arithmetic or calling convention for _Complex. */
static int k64_query_type(CType *type)
{
    int complex_type = tok == TOK_K64_COMPLEX;
    if (complex_type)
        next();
    parse_type(type);
    if (!complex_type && tok == TOK_K64_COMPLEX) {
        complex_type = 1;
        next();
    }
    if (complex_type && !is_float(type->t))
        tcc_error("expected floating type with _Complex");
    type->t &= ~(VT_CONSTANT | VT_VOLATILE | VT_ATOMIC);
    return complex_type;
}

static void k64_compatible_types(void)
{
    CType a, b;
    int first, second;
    next();
    skip('(');
    first = k64_query_type(&a);
    skip(',');
    second = k64_query_type(&b);
    skip(')');
    vpushi(first == second && k64_types_match(&a, &b));
}

static int k64_constant_condition(const char *name)
{
    int saved = nocode_wanted, valid, bt;
    nocode_wanted = K64_TRACK_EFFECTS;
    expr_const1();
    bt = vtop->type.t & VT_BTYPE;
    if ((!is_integer_btype(bt) && bt != VT_BOOL && bt != VT_ENUM) ||
        (vtop->r & (VT_VALMASK | VT_LVAL | VT_SYM)) != VT_CONST ||
        nocode_wanted == K64_HAS_EFFECTS)
        tcc_error("%s requires an integer constant expression", name);
    valid = bt == VT_LLONG ? vtop->c.i != 0 : (uint32_t)vtop->c.i != 0;
    vpop();
    nocode_wanted = saved;
    return valid;
}

static void k64_static_assert(void)
{
    int valid;
    char message[256];
    next();
    skip('(');
    valid = k64_constant_condition("_Static_assert");
    skip(',');
    if (tok != TOK_STR)
        expect("string literal in _Static_assert");
    message[0] = 0;
    while (tok == TOK_STR) {
        pstrcat(message, sizeof(message), tokc.str.data);
        next();
    }
    skip(')');
    if (!valid)
        tcc_error("static assertion failed: %s", message);
    skip(';');
}

static int k64_complete_type(CType *type)
{
    int align, bt = type->t & VT_BTYPE;
    if (bt == VT_VOID || bt == VT_FUNC || type_size(type, &align) < 0)
        tcc_error("expected a complete object type");
    return align;
}

static void k64_alignof(void)
{
    CType type;
    int saved = nocode_wanted;
    next();
    skip('(');
    nocode_wanted = 1;
    parse_type(&type);
    nocode_wanted = saved;
    skip(')');
    vpushs(k64_complete_type(&type));
    vtop->type.t |= VT_UNSIGNED;
}

typedef struct K64Association {
    struct K64Association *next;
    CType type;
    TokenString expr;
} K64Association;

/* Save expanded tokens, including locations. A default clause may come
   before a matching type. Commas inside a ?: middle operand are legal. */
static void k64_save_association(TokenString *expr)
{
    int nesting = 0, middle = 0;
    tok_str_new(expr);
    while (tok != ')' || nesting) {
        if (tok < 0)
            tcc_error("unterminated selection");
        if (!nesting) {
            if (tok == ',' && !middle)
                break;
            if (tok == '?')
                ++middle;
            if (tok == ':' && middle)
                --middle;
        }
        if (tok == '(' || tok == '[' || tok == '{')
            ++nesting;
        if (tok == ')' || tok == ']' || tok == '}')
            if (--nesting < 0)
                tcc_error("unbalanced delimiter in selection");
        tok_str_add_tok(expr);
        next();
    }
    if (!expr->len)
        expect("selection expression");
    tok_str_add(expr, -1);
    tok_str_add(expr, 0);
}

static void k64_parse_association(TokenString *expr)
{
    ParseState state;
    save_parse_state(&state);
    begin_macro(expr, 0);
    next();
    expr_eq();
    if (tok != -1)
        tcc_error("unexpected token in selection expression");
    /* alloc=0 releases the token buffer, but leaves its owner intact. */
    end_macro();
    restore_parse_state(&state);
}

/* Check the discarded expression first. Replaying a saved first arm last
   keeps the selected SValue, including its address and any pending
   comparison jumps, intact. There is no ?: conversion between the arms. */
enum { K64_DISCARDED = 4 };

static void k64_choose_expr(void)
{
    TokenString selected;
    int first, saved = nocode_wanted, saved_const = const_wanted;
    next();
    skip('(');
    first = k64_constant_condition("__builtin_choose_expr");
    skip(',');
    if (first) {
        k64_save_association(&selected);
        skip(',');
    }
    nocode_wanted = K64_DISCARDED;
    const_wanted = 0;
    expr_eq();
    vpop();
    nocode_wanted = saved;
    const_wanted = saved_const;
    if (first) {
        k64_parse_association(&selected);
    } else {
        skip(',');
        expr_eq();
    }
    skip(')');
}

static void k64_generic(void)
{
    CType control;
    int saved = nocode_wanted, saved_const = const_wanted;
    K64Association *list = NULL, *selected = NULL, *fallback = NULL, *p;
    next();
    skip('(');
    nocode_wanted = 1;
    const_wanted = 0;
    expr_eq();
    control = vtop->type;
    vpop();
    convert_parameter_type(&control);
    control.t &= ~(VT_VLA | VT_ATOMIC);
    if (control.t & VT_BITFIELD)
        control.t &= ~(VT_BITFIELD | (0xfff << VT_STRUCT_SHIFT));
    do {
        K64Association *item = tcc_mallocz(sizeof(*item));
        skip(',');
        if (tok == TOK_DEFAULT) {
            if (fallback)
                tcc_error("duplicate default in _Generic");
            fallback = item;
            next();
        } else {
            parse_type(&item->type);
            k64_complete_type(&item->type);
            if (item->type.t & VT_VLA)
                tcc_error("variable type in _Generic association");
            for (p = list; p; p = p->next)
                if (p != fallback && k64_types_match(&item->type, &p->type))
                    tcc_error("duplicate compatible type in _Generic");
            if (k64_types_match(&control, &item->type)) {
                if (selected)
                    tcc_error("multiple matching types in _Generic");
                selected = item;
            }
        }
        skip(':');
        k64_save_association(&item->expr);
        item->next = list;
        list = item;
    } while (tok == ',');
    if (!selected)
        selected = fallback;
    if (!selected)
        tcc_error("no matching type in _Generic");
    /* Type-check every unselected expression with code suppressed. Parse
       the chosen one last, preserving its lvalue or function designator. */
    for (p = list; p; p = p->next) {
        if (p != selected) {
            k64_parse_association(&p->expr);
            vpop();
        }
    }
    nocode_wanted = saved;
    const_wanted = saved_const;
    k64_parse_association(&selected->expr);
    while (list) {
        p = list->next;
        tcc_free(list);
        list = p;
    }
    skip(')');
}
