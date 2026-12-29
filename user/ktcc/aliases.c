/* TinyCC parser extension included by gen-ktcc.py. Alias names are C
 * identifier tokens local to this translation unit. Defer binding until
 * all definitions, including static targets, have been parsed. */
typedef struct {
    int target, previous;
} K64Alias;

typedef struct {
    K64Alias *items;
    int count;
} K64Aliases;

static void k64_record_alias(K64Aliases *map, Sym *sym, const AttributeDef *ad)
{
    int id = sym->v;
    if (!(sym->type.t & VT_EXTERN) || (sym->type.t & VT_TYPEDEF) ||
        (k64_has_callbacks(sym->callbacks) && (sym->type.t & VT_BTYPE) == VT_FUNC))
        tcc_error("alias conflicts with definition of '%s'", get_tok_str(id, NULL));
    if (id >= map->count) {
        int n = id + 1 + id / 2;
        map->items = tcc_realloc(map->items, n * sizeof(K64Alias));
        memset(map->items + map->count, 0, (n - map->count) * sizeof(K64Alias));
        map->count = n;
    }
    if (map->items[id].target)
        tcc_error("duplicate alias '%s'", get_tok_str(id, NULL));
    map->items[id].target = ad->alias_target;
    /* Do not weaken a strong definition already loaded from another file. */
    if (ad->a.weak) sym->type.t |= VT_WEAK;
}

static void k64_define_alias(Sym *alias, Sym *target)
{
    if (!is_compatible_types(&alias->type, &target->type))
        tcc_error("incompatible alias '%s'", get_tok_str(alias->v, NULL));
    if (!(alias->type.t & VT_EXTERN))
        tcc_error("alias '%s' also has a definition", get_tok_str(alias->v, NULL));
    /* The in-memory ElfW(Sym) has a wide section number. Snapshot its
     * fields before put_extern_sym can grow the table and move the data. */
    ElfW(Sym) src = ((ElfW(Sym) *)symtab_section->data)[target->c];
    if (!src.st_shndx || src.st_shndx >= tcc_state->nb_sections ||
        ELFW(ST_TYPE)(src.st_info) !=
            ((target->type.t & VT_BTYPE) == VT_FUNC ? STT_FUNC : STT_OBJECT))
        tcc_error("alias target '%s' has no storage", get_tok_str(target->v, NULL));
    if (alias->type.t & VT_ARRAY) {
        int align;
        int size = type_size(&alias->type, &align);
        if (size >= 0 && size != src.st_size)
            tcc_error("incompatible alias size for '%s'", get_tok_str(alias->v, NULL));
    }
    /* Re-enter ELF global resolution even for aliases referenced before
     * their declaration. The hash reuses their existing relocation index.
     * Local symbols have no hash entry and are patched directly. */
    if (!(alias->type.t & VT_STATIC)) alias->c = 0;
    put_extern_sym(alias, tcc_state->sections[src.st_shndx], src.st_value, src.st_size);
}

static void k64_resolve_aliases(K64Aliases *map)
{
    K64Alias *items = map->items;
    if (!items) return;
    int emit_inline = 0;
    for (int i = TOK_IDENT; i < map->count; ++i) {
        if (!items[i].target) continue;
        Sym *target = sym_find(items[i].target);
        if (target && (target->type.t & (VT_BTYPE | VT_STATIC | VT_INLINE)) ==
                      (VT_FUNC | VT_STATIC | VT_INLINE)) {
            /* Taking an alias requires the body just like taking &fn. */
            if (!target->c) put_extern_sym(target, text_section, 0, 0);
            emit_inline = 1;
        }
    }
    if (emit_inline) {
        int saved = tok;
        gen_inline_functions();
        tok = saved;
    }
    for (int i = TOK_IDENT; i < map->count; ++i) {
        if (items[i].target <= 0) continue;
        /* Iterative path compression. Positive targets are pending,
           negative targets point straight to an already resolved root. */
        int root = i, head = -1;
        while (root < map->count && items[root].target > 0) {
            K64Alias *item = items + root;
            if (item->previous)
                tcc_error("cyclic alias '%s'", get_tok_str(root, NULL));
            item->previous = head;
            head = root;
            root = item->target;
        }
        if (root < map->count && items[root].target < 0)
            root = -items[root].target;
        Sym *target = sym_find(root);
        if (!target || !(target->r & VT_SYM) || (target->type.t & VT_TYPEDEF) ||
            ((target->type.t & VT_EXTERN) &&
             ((target->type.t & VT_BTYPE) != VT_FUNC || target->type.ref->a.func_proto)) ||
            target->c <= 0 || target->c >= symtab_section->data_offset / sizeof(ElfW(Sym)))
            tcc_error("undefined alias target '%s'", get_tok_str(root, NULL));
        while (head >= 0) {
            k64_define_alias(sym_find(head), target);
            items[head].target = -root;
            head = items[head].previous;
        }
    }
    tcc_free(items);
}
