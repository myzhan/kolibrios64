void *memset(void *dst,int c,size_t n) {
    char *d=dst;
    while(n--) *d++=c;
    return dst;
}
void *memcpy(void *dst,const void *src,size_t n) {
    char *d=dst;
    const char *s=src;
    while(n--) *d++=*s++;
    return dst;
}

enum {
    __va_gen_reg, __va_float_reg, __va_stack
};

#undef __va_start
#undef __va_arg
#undef __va_copy
#undef __va_end

void __va_start(__va_list_struct *ap, void *fp)
{
    const unsigned int *meta = (const unsigned int *)((char *)fp - 16);
    ap->gp_offset = meta[0];
    ap->fp_offset = meta[1];
    ap->overflow_arg_area = (char *)fp + meta[2];
    ap->reg_save_area = (char *)fp - 176 - 16;
}

void *__va_arg(__va_list_struct *ap,
               int arg_type,
               int size, int align)
{
    size = (size + 7) & ~7;
    align = (align + 7) & ~7;
    switch (arg_type) {
    case __va_gen_reg:
        if (ap->gp_offset + size <= 48) {
            ap->gp_offset += size;
            return ap->reg_save_area + ap->gp_offset - size;
        }
        goto use_overflow_area;

    case __va_float_reg:
        /* An SSE aggregate of two eightbytes uses two XMM slots.
           Their low halves are the only live bytes for scalar SysV
           arguments. Join the halves in the first slot's spare space. */
        if (ap->fp_offset + 2 * size <= 128 + 48) {
            char *slot = ap->reg_save_area + ap->fp_offset;
            ap->fp_offset += 2 * size;
            if (size == 16) memcpy(slot + 8, slot + 16, 8);
            return slot;
        }
        goto use_overflow_area;

    case __va_stack:
    use_overflow_area:
        ap->overflow_arg_area += size;
        ap->overflow_arg_area = (char*)((intptr_t)(ap->overflow_arg_area + align - 1) & -(intptr_t)align);
        return ap->overflow_arg_area - size;

    default:
#ifndef __TINYC__
        fprintf(stderr, "unknown ABI type for __va_arg\n");
#endif
        abort();
    }
}
