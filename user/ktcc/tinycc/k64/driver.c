/* Keep the original CLI, preprocessor, compiler and ELF writer together.
 * Adapt the x86-64 relocatable object boundary only. */
#include "libtcc.c"
#undef ONE_SOURCE

/* TinyCC 0.9.26 aligns e_shoff to four bytes even for ELF64. Move just
 * the final section table, leaving all section offsets intact. */
static int align_table(const char *name)
{
    Elf64_Ehdr eh;
    int rc = -1;
    FILE *f = fopen(name, "r+b");
    if (!f) return -1;
    if (fread(&eh, sizeof eh, 1, f) == 1 && eh.e_shentsize == sizeof(Elf64_Shdr)) {
        if (!(eh.e_shoff & 7)) {
            rc = 0;
        } else if ((eh.e_shoff & 7) == 4) {
            size_t size = sizeof(Elf64_Shdr) * eh.e_shnum;
            void *table = tcc_malloc(size);
            if (!fseek(f, eh.e_shoff, SEEK_SET) && fread(table, 1, size, f) == size &&
                !fseek(f, eh.e_shoff, SEEK_SET) && fwrite("\0\0\0", 1, 4, f) == 4 &&
                fwrite(table, 1, size, f) == size && !fseek(f, 0, SEEK_SET)) {
                eh.e_shoff += 4;
                if (fwrite(&eh, sizeof eh, 1, f) == 1) rc = 0;
            }
            tcc_free(table);
        }
    }
    return fclose(f) ? -1 : rc;
}

static int output_object(TCCState *s, const char *name)
{
    if (s->output_type != TCC_OUTPUT_OBJ || s->output_format != TCC_OUTPUT_FORMAT_ELF)
        return tcc_output_file(s, name);
    for (int i = 1; i < s->nb_sections; i++) {
        Section *sec = s->sections[i];
        if (sec->sh_type == SHT_SYMTAB || sec->sh_type == SHT_RELA)
            sec->sh_addralign = 8;
        if (sec->sh_type != SHT_RELA) continue;
        if (!sec->sh_info || sec->sh_info >= s->nb_sections ||
            sec->data_offset % sizeof(Elf64_Rela))
            tcc_error("bad relocation table");
        Section *target = s->sections[sec->sh_info];
        /* The old generator emits the displacement in the instruction.
         * ELF64 consumers use only r_addend. Imported objects already
         * have zeroes here, including on the second pass through -r. */
        for (size_t pos = 0; pos < sec->data_offset; pos += sizeof(Elf64_Rela)) {
            Elf64_Rela *r = (Elf64_Rela *)(sec->data + pos);
            int width;
            switch (ELF64_R_TYPE(r->r_info)) {
            case R_X86_64_64:
                width = 8;
                break;
            case R_X86_64_PC32: case R_X86_64_PLT32: case R_X86_64_GOTPCREL:
            case R_X86_64_32: case R_X86_64_32S:
                width = 4;
                break;
            default:
                continue;
            }
            if (!target->data || target->data_offset < width ||
                r->r_offset > target->data_offset - width)
                tcc_error("bad relocation offset");
            unsigned char *p = target->data + r->r_offset;
            r->r_addend += width == 8 ? (long)read64le(p) : (int)read32le(p);
            memset(p, 0, width);
        }
    }
    if (tcc_output_file(s, name)) return -1;
    if (align_table(name)) tcc_error("cannot align ELF64 section headers in '%s'", name);
    return 0;
}

#define tcc_output_file output_object
#include "tcc.c"
