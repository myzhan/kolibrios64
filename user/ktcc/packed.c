/* A GNU packed attribute may follow the closing brace. Compute the two
   candidate layouts during the same parse, before anonymous fields are
   flattened or an array bound expression could be evaluated twice. */
static int k64_add_field(int *length, int size, int align)
{
    long start, end;
    if (!align)
        align = 1;
    start = ((long)*length + align - 1) & -(long)align;
    end = start + (size > 0 ? size : 0); /* flexible array */
    if (end > 0x7fffffff)
        tcc_error("aggregate too large");
    *length = end;
    return start;
}
