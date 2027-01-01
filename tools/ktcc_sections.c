/* ELF64 section selection for GNU assembly. Each stack level remembers
   both destinations so .previous keeps working after a nested .popsection. */
static void asm_switch(TCCState *s, Section *target)
{
    s->asm_previous = cur_text_section;
    use_section1(s, asm_resume(s, target));
}

static uint64_t asm_constant(TCCState *s)
{
    ExprValue e;
    asm_expr(s, &e);
    if (e.sym)
        expect("absolute expression");
    return e.v;
}

static int asm_section_family(const char *name, const char *prefix)
{
    size_t n = strlen(prefix);
    return !strncmp(name, prefix, n) && (!name[n] || name[n] == '.');
}

static int asm_section_flags(const char *p)
{
    int flags = 0;
    for (; *p; p++) {
        switch (*p) {
        case 'a': flags |= SHF_ALLOC; break;
        case 'w': flags |= SHF_WRITE; break;
        case 'x': flags |= SHF_EXECINSTR; break;
        case 'M': flags |= SHF_MERGE; break;
        case 'S': flags |= SHF_STRINGS; break;
        case 'R': flags |= 0x200000; break; /* SHF_GNU_RETAIN */
        default: tcc_error("unsupported ELF section flag '%c'", *p);
        }
    }
    if ((flags & SHF_STRINGS) && !(flags & SHF_MERGE))
        tcc_error("ELF string section requires merge flag");
    return flags;
}

static void asm_section(TCCState *s, int push)
{
    Section *sec = NULL;
    int i, type = SHT_PROGBITS, flags = SHF_ALLOC, entsize = 0;
    char name[241];
    size_t used = 0;
    uint64_t number = 0;
    next();
    while (tok != TOK_LINEFEED && tok != ';' && tok != TOK_EOF && tok != ',') {
        const char *part = tok == TOK_STR ? tokc.str.data : get_tok_str(tok, NULL);
        size_t n = strlen(part);
        if ((tok == TOK_STR && tokc.str.size != n+1) || n >= sizeof(name)-used)
            tcc_error("invalid ELF section name");
        memcpy(name+used, part, n);
        used += n;
        next();
    }
    if (!used)
        expect("section name");
    name[used] = 0;
    for (i = 1; i < s->nb_sections; ++i) {
        if (!strcmp(name, s->sections[i]->name)) {
            sec = s->sections[i];
            break;
        }
    }
    if (sec) {
        type = sec->sh_type;
        flags = sec->sh_flags;
        entsize = sec->sh_entsize;
        if (type != SHT_PROGBITS && type != SHT_NOBITS && type != SHT_INIT_ARRAY &&
            type != SHT_FINI_ARRAY && type != SHT_PREINIT_ARRAY)
            tcc_error("reserved ELF section '%s'", name);
    } else if (asm_section_family(name, ".text")) {
        flags |= SHF_EXECINSTR;
    } else if (asm_section_family(name, ".data")) {
        flags |= SHF_WRITE;
    } else if (asm_section_family(name, ".bss")) {
        flags |= SHF_WRITE;
        type = SHT_NOBITS;
    } else if (asm_section_family(name, ".init_array") ||
               asm_section_family(name, ".fini_array") ||
               asm_section_family(name, ".preinit_array")) {
        flags |= SHF_WRITE;
        type = name[1] == 'i' ? SHT_INIT_ARRAY :
               name[1] == 'f' ? SHT_FINI_ARRAY : SHT_PREINIT_ARRAY;
    } else if (!strcmp(name, ".note.GNU-stack") || !strcmp(name, ".comment") ||
               !strncmp(name, ".debug_", 7)) {
        flags = 0;
    }
    if (tok == ',') {
        next();
        if (push && tok != TOK_STR) {
            number = asm_constant(s);
            if (tok != ',')
                goto attributes_done;
            next();
        }
        if (tok != TOK_STR || strlen(tokc.str.data)+1 != tokc.str.size)
            expect("ELF section flags");
        flags = asm_section_flags(tokc.str.data);
        next();
        if (tok == ',') {
            const char *kind;
            next();
            if (tok == '@' || tok == '%')
                next();
            kind = tok == TOK_STR ? tokc.str.data : get_tok_str(tok, NULL);
            if (!strcmp(kind, "progbits")) type = SHT_PROGBITS;
            else if (!strcmp(kind, "nobits")) type = SHT_NOBITS;
            else if (!strcmp(kind, "init_array")) type = SHT_INIT_ARRAY;
            else if (!strcmp(kind, "fini_array")) type = SHT_FINI_ARRAY;
            else if (!strcmp(kind, "preinit_array")) type = SHT_PREINIT_ARRAY;
            else tcc_error("unsupported ELF section type '%s'", kind);
            next();
        }
        if (flags & SHF_MERGE) {
            uint64_t width;
            skip(',');
            width = asm_constant(s);
            if (!width || width > KT_OBJECT_LIMIT || type != SHT_PROGBITS)
                tcc_error("invalid ELF merge entry size");
            entsize = width;
        }
    }
attributes_done:
    if (type == SHT_NOBITS && (!(flags & SHF_WRITE) || (flags & SHF_EXECINSTR)))
        tcc_error("invalid NOBITS section flags");
    if (type == SHT_INIT_ARRAY || type == SHT_FINI_ARRAY || type == SHT_PREINIT_ARRAY) {
        if (flags != (SHF_ALLOC | SHF_WRITE))
            tcc_error("invalid ELF callback section flags");
        entsize = 8;
    }
    if (sec) {
        if (sec->sh_type != type || sec->sh_flags != flags || sec->sh_entsize != entsize)
            tcc_error("conflicting ELF section attributes for '%s'", name);
    } else {
        sec = new_section(s, name, type, flags);
        sec->sh_entsize = entsize;
        sec->sh_addralign = (type == SHT_PROGBITS || type == SHT_NOBITS) ? 1 : 8;
    }
    if (push) {
        unsigned depth = s->asm_section_depth;
        if (depth >= sizeof(s->asm_sections)/sizeof(s->asm_sections[0]))
            tcc_error("assembly section stack full");
        s->asm_sections[depth].current = cur_text_section;
        s->asm_sections[depth].previous = s->asm_previous;
        s->asm_section_depth++;
    }
    asm_switch(s, asm_numbered(s, sec, number));
}

static void asm_pad(TCCState *s, int mode)
{
    Section *sec = cur_text_section;
    AsmPart *part = asm_part(s, sec->sh_num);
    uint64_t n, size, limit = 0;
    int value = 0;
    int align = mode == TOK_ASMDIR_align || mode == TOK_ASMDIR_p2align || mode == TOK_ASMDIR_balign;
    if (align && (sec->sh_flags & SHF_EXECINSTR))
        value = 0x90;
    next();
    n = asm_constant(s);
    if (mode == TOK_ASMDIR_p2align) {
        if (n > 30)
            tcc_error("invalid p2align, must be between 0 and 30");
        n = 1UL << n;
    }
    if (align) {
        if (!n)
            n = 1;
        if (n > KT_OBJECT_LIMIT || (n & (n-1)))
            tcc_error("alignment must be a positive power of two");
        size = (-((uint64_t)ind)) & (n-1);
    } else if (mode == TOK_ASMDIR_org) {
        if (part)
            tcc_error(".org in numbered subsection");
        if (n < ind)
            tcc_error("attempt to .org backwards");
        size = n-ind;
    } else {
        size = n;
    }
    if (tok == ',') {
        next();
        if (tok != ',')
            value = (unsigned char)asm_constant(s);
        if (align && tok == ',') {
            next();
            limit = asm_constant(s);
            if ((int64_t)limit < 0)
                tcc_error("negative alignment limit");
        }
    }
    if (align && part && n > 1) {
        /* The final cursor includes all lower numbered subsections, even
           those that appear later in the input. Defer this alignment. */
        AsmPart *tail;
        if (sec->sh_type == SHT_NOBITS && value)
            tcc_error("nonzero fill in NOBITS section");
        tail = asm_insert_part(s, &part->next, part->parent, part->number);
        tail->first = part->first;
        part->first->last = tail;
        tail->align = n;
        tail->limit = limit;
        tail->fill = value;
        use_section1(s, &tail->code);
        return;
    }
    if (align && sec->sh_addralign < n)
        sec->sh_addralign = n;
    if (!size || (limit && size > limit))
        return;
    if ((unsigned)ind > KT_OBJECT_LIMIT || size > KT_OBJECT_LIMIT - ind)
        tcc_error("assembly padding too large");
    if (sec->sh_type == SHT_NOBITS) {
        if (value)
            tcc_error("nonzero fill in NOBITS section");
    } else {
        sec->data_offset = ind;
        memset(section_ptr_add(sec, size), value, size);
    }
    ind += size;
}

static void asm_leb128(TCCState *s, int sign)
{
    if (cur_text_section->sh_type == SHT_NOBITS)
        tcc_error("LEB128 requires initialized storage");
    do {
        uint64_t value;
        int more;
        next();
        value = asm_constant(s);
        do {
            unsigned byte = value & 127;
            if (sign) {
                value = (int64_t)value >> 7;
                more = value != ((byte & 64) ? (uint64_t)-1 : 0);
            } else {
                value >>= 7;
                more = value != 0;
            }
            g(byte | (more ? 128 : 0));
        } while (more);
    } while (tok == ',');
}

static void asm_fill(TCCState *s)
{
    Section *sec = cur_text_section;
    AsmPart *part = asm_part(s, sec->sh_num);
    uint64_t count, width = 1;
    uint32_t value = 0;
    unsigned i, bytes;
    uint8_t *dst;
    next();
    count = asm_constant(s);
    if (tok == ',') {
        next();
        width = asm_constant(s);
        if ((int64_t)width < 0)
            tcc_error("negative assembly fill width");
        if (width > 8)
            width = 8;
        if (tok == ',') {
            next();
            value = asm_constant(s);
        }
    }
    if (!width || !count)
        return;
    if ((unsigned)ind > KT_OBJECT_LIMIT || count > (KT_OBJECT_LIMIT-ind)/width)
        tcc_error("assembly fill too large");
    bytes = count * width;
    /* GNU as uses the low 32 bits even when a field is eight bytes. */
    if (width < 4)
        value &= (1u << (width*8))-1;
    if (sec->sh_type == SHT_NOBITS) {
        if (value)
            tcc_error("nonzero fill in NOBITS section");
    } else {
        sec->data_offset = ind;
        dst = section_ptr_add(sec, bytes);
        for (i = 0; i < width; ++i) {
            dst[i] = value;
            value >>= 8;
        }
        /* Double the initialized prefix until the final, partial copy. */
        while (i < bytes) {
            unsigned step = i < bytes-i ? i : bytes-i;
            memcpy(dst+i, dst, step);
            i += step;
        }
    }
    ind += bytes;
}
