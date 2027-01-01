/* Subsection zero stays in the real output section. Keep the other
   contributions private until all fragments of the unit have been seen.
   Use the gap between the largest possible ELF index and SHN_LORESERVE
   in the in-memory LinkSymbol. No temporary section gets an ELF header. */
#define ASM_PART_BASE 0x40000000U
typedef struct AsmPart {
    struct AsmPart *next, *first, *last;
    Section *parent;
    unsigned number, align, fill;
    unsigned long limit, base;
    Section rel, code;
} AsmPart;

static AsmPart *asm_part(TCCState *s, unsigned index)
{
    unsigned i = index - ASM_PART_BASE;
    return i < (unsigned)s->asm_part_count ? s->asm_parts[i] : NULL;
}

static Section *asm_label_section(TCCState *s, unsigned index)
{
    AsmPart *p = asm_part(s, index);
    return p ? &p->code : s->sections[index];
}

static Section *asm_resume(TCCState *s, Section *sec)
{
    AsmPart *p = asm_part(s, sec->sh_num);
    return p ? &p->first->last->code : sec;
}

static AsmPart *asm_insert_part(TCCState *s, AsmPart **slot, Section *sec, unsigned number)
{
    AsmPart *p;
    if (s->asm_part_count >= KT_OBJECT_LIMIT / sizeof(AsmPart))
        tcc_error("too many assembly fragments");
    p = tcc_mallocz(sizeof(*p) + strlen(sec->name));
    p->code.sh_num = ASM_PART_BASE + s->asm_part_count;
    dynarray_add((void ***)&s->asm_parts, &s->asm_part_count, p);
    p->next = *slot;
    *slot = p;
    p->parent = sec;
    p->first = p->last = p;
    p->number = number;
    p->align = p->code.sh_addralign = 1;
    p->code.sh_flags = sec->sh_flags;
    p->code.sh_type = sec->sh_type;
    p->code.sh_entsize = sec->sh_entsize;
    p->code.reloc = &p->rel;
    strcpy(p->code.name, sec->name);
    return p;
}

static Section *asm_numbered(TCCState *s, Section *sec, uint64_t number)
{
    AsmPart *p = asm_part(s, sec->sh_num);
    AsmPart **slot = &s->asm_order;
    if (number > 8192)
        tcc_error("invalid subsection number");
    if (p)
        sec = p->parent;
    if (!number)
        return sec;
    while ((p = *slot) != NULL && p->number <= number) {
        if (p->parent == sec && p->number == number)
            return &p->last->code;
        slot = &p->last->next;
    }
    return &asm_insert_part(s, slot, sec, number)->code;
}

static void asm_clear_parts(TCCState *s)
{
    int i;
    for (i = 0; i < s->asm_part_count; ++i) {
        AsmPart *p = s->asm_parts[i];
        tcc_free(p->code.data);
        tcc_free(p->rel.data);
    }
    dynarray_reset(&s->asm_parts, &s->asm_part_count);
    s->asm_order = NULL;
    s->asm_previous = NULL;
}

static int asm_finish_parts(TCCState *s)
{
    AsmPart *p;
    Elf64_Sym *symbols, *sym;
    unsigned i;
    if (!s->asm_order)
        return 0;
    symbols = (Elf64_Sym *)symtab_section->data;
    for (p = s->asm_order; p; p = p->next) {
        Section *dst = p->parent;
        unsigned long size = p->code.data_offset;
        unsigned long pad = -dst->data_offset & (p->align - 1);
        Elf64_Rela *rel = (Elf64_Rela *)p->rel.data;
        if (p->limit && pad > p->limit)
            pad = 0;
        if (dst->data_offset > KT_OBJECT_LIMIT || pad > KT_OBJECT_LIMIT - dst->data_offset ||
            size > KT_OBJECT_LIMIT - dst->data_offset - pad) {
            tcc_error_noabort("combined assembly section too large");
            return -1;
        }
        if (dst->sh_addralign < p->align)
            dst->sh_addralign = p->align;
        p->base = dst->data_offset + pad;
        if (dst->sh_type == SHT_NOBITS) {
            dst->data_offset += pad + size;
        } else {
            if (pad)
                memset(section_ptr_add(dst, pad), p->fill, pad);
            if (size)
                memcpy(section_ptr_add(dst, size), p->code.data, size);
        }
        for (i = 0; i < p->rel.data_offset / sizeof(*rel); ++i, ++rel) {
            unsigned id = ELF64_R_SYM(rel->r_info);
            long add = rel->r_addend;
            /* A .quad . relocation uses a zero-valued section symbol. */
            if (ELF64_ST_TYPE(symbols[id].st_info) == STT_SECTION &&
                symbols[id].st_shndx == p->code.sh_num)
                add += p->base;
            put_elf_reloca(symtab_section, dst, p->base + rel->r_offset,
                           ELF64_R_TYPE(rel->r_info), id, add);
        }
    }
    for (i = 1; i < symtab_section->data_offset / sizeof(*symbols); ++i) {
        sym = symbols + i;
        p = asm_part(s, sym->st_shndx);
        if (p) {
            sym->st_shndx = p->parent->sh_num;
            if (ELF64_ST_TYPE(sym->st_info) != STT_SECTION)
                sym->st_value += p->base;
        }
    }
    if (cur_text_section && (p = asm_part(s, cur_text_section->sh_num)) != NULL) {
        cur_text_section = p->parent;
        ind = cur_text_section->data_offset;
    }
    asm_clear_parts(s);
    return 0;
}
