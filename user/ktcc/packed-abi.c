/* AMD64 classifies aggregates containing unaligned fields as MEMORY.
   Packing alone is insufficient: e.g. { int n; char tag; } can still be
   passed in a register. Use the final byte offsets, including array strides. */
static int k64_unaligned(CType *type, int offset)
{
    int align, size, i;
    Sym *field;

    if (type->t & VT_BITFIELD)
        return 0;
    if (type->t & VT_ARRAY) {
        CType *element = &type->ref->type;
        size = type_size(element, &align);
        if (size <= 0 || type->ref->c <= 0)
            return 0;
        /* Called only for aggregates of at most two eightbytes. */
        if (type->ref->c > 16 || size > 16)
            return 1;
        for (i = 0; i < type->ref->c; ++i)
            if (k64_unaligned(element, offset + i * size))
                return 1;
        return 0;
    }
    type_size(type, &align);
    if (offset & (align - 1))
        return 1;
    if ((type->t & VT_BTYPE) == VT_STRUCT) {
        for (field = type->ref->next; field; field = field->next)
            if (k64_unaligned(&field->type, offset + field->c))
                return 1;
    }
    return 0;
}
