/* TinyCC 0.9.26 recurses into every nested aggregate as though its
   braces were omitted. A compatible struct/union variable, however,
   initializes that whole subobject. Send this case through the same
   expression, type-check and copy path as an automatic top-level object. */
static int nested_aggregate_copy(CType *type, Section *sec)
{
    if (sec || (type->t & VT_BTYPE) != VT_STRUCT || tok < TOK_UIDENT)
        return 0;
    Sym *source = sym_find(tok);
    if (!source || (source->type.t & (VT_BTYPE | VT_TYPEDEF)) != VT_STRUCT ||
        source->type.ref != type->ref)
        return 0;

    /* As in is_label(), peek past just the identifier and put it back.
       A member access such as { p.x, p.y } still needs brace elision. */
    int id = tok;
    next();
    int complete = tok == ',' || tok == '}';
    unget_tok(id);
    return complete;
}

/* Only decl_designator passes literal 0 for "first". Keep the prototype,
   definition, top-level calls and recursion under explicit braces intact.
   In a sizing pass the same decision consumes exactly one array element. */
#define K64_INIT_int int
#define K64_INIT_first first
#define K64_INIT_1 1
#define K64_INIT_0 nested_aggregate_copy(type, sec)
#define decl_initializer(t, s, c, f, n) decl_initializer(t, s, c, K64_INIT_##f, n)
#include "tccgen.c"
#undef decl_initializer
#undef K64_INIT_0
#undef K64_INIT_1
#undef K64_INIT_first
#undef K64_INIT_int
