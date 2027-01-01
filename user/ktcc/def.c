/* KTCC import definitions. Follow pe_load_def / tcckx.c for the original
 * EXPORTS prefix dialect. K64LIB ordinals start at zero, unlike PE. */
typedef struct {
    char *local, *name, *path;
    int ordinal;
} DefImport;

typedef struct DefEntry {
    DefImport import;
    struct DefEntry *next;
    int automatic, ambiguous;
} DefEntry;

enum { DEF_BUCKETS = 1024 };
typedef struct {
    DefEntry **buckets;
    struct NativeLayout *layout;
    const char *entry;
    int command_entry;
} DefTable;

static DefEntry *def_lookup(DefTable *defs, const char *name) {
    if (!defs->buckets) return NULL;
    unsigned h = elf_hash((const unsigned char *)name) % DEF_BUCKETS;
    for (DefEntry *p = defs->buckets[h]; p; p = p->next)
        if (!strcmp(name, p->import.local)) return p;
    return NULL;
}

static DefImport *find_def(DefTable *defs, const char *name) {
    DefEntry *entry = def_lookup(defs, name);
    if (!entry) return NULL;
    if (entry->ambiguous) tcc_error("ambiguous import '%s', use an explicit alias", name);
    return &entry->import;
}

static int def_equal(const char *a, const char *b) {
    while (*a && *b) {
        unsigned char x = *a++, y = *b++;
        if (x >= 'a' && x <= 'z') x -= 32;
        if (y >= 'a' && y <= 'z') y -= 32;
        if (x != y) return 0;
    }
    return *a == *b;
}

static void def_add(DefTable *defs, DefImport *item, int automatic) {
    DefEntry *entry = def_lookup(defs, item->local);
    if (entry) {
        DefImport *old = &entry->import;
        if (!entry->automatic && automatic) return;
        if (entry->automatic == automatic) {
            if (def_equal(old->path, item->path) && old->ordinal == item->ordinal &&
                (item->ordinal >= 0 || !strcmp(old->name, item->name))) return;
            /* Independent libraries commonly export version or START.
               An unused collision must not prevent linking other names. */
            if (!automatic && def_equal(old->path,item->path))
                tcc_error("conflicting import '%s'", item->local);
            /* An explicit row later in this or another file can resolve it. */
            entry->ambiguous = 1;
            return;
        }
        if (old->name != old->local) tcc_free(old->name);
        tcc_free(old->local);
    } else {
        if (!defs->buckets)
            defs->buckets = tcc_mallocz(DEF_BUCKETS * sizeof(*defs->buckets));
        unsigned h = elf_hash((const unsigned char *)item->local) % DEF_BUCKETS;
        entry = tcc_malloc(sizeof(*entry));
        entry->next = defs->buckets[h];
        defs->buckets[h] = entry;
    }
    entry->automatic = automatic;
    entry->ambiguous = 0;
    entry->import = *item;
    entry->import.local = tcc_strdup(item->local);
    entry->import.name = item->name == item->local ? entry->import.local : tcc_strdup(item->name);
}

static char *def_space(char *s) {
    while (*s == ' ' || *s == '\t') ++s;
    return s;
}

static char *def_module(char *s) {
    size_t len = strlen(s);
    if (*s == '"') {
        if (len < 3 || s[len-1] != '"') return NULL;
        s[--len] = 0;
        ++s;
        --len;
    }
    if (!len || len >= 4096) return NULL;
    int absolute = *s == '/';
    char *leaf = s + absolute;
    for (char *p = leaf; ; ++p) {
        if (!*p || *p == '/') {
            if (p == leaf || p[-1] == ' ' || p[-1] == '.') return NULL;
            if (!*p) break;
            if (!absolute) return NULL;
            leaf = p + 1;
        } else if (strchr("\\:\"<>|?*\t", *p)) return NULL;
    }
    if (absolute) return tcc_strdup(s);
    const char *ext = strrchr(s, '.');
    if (ext && (def_equal(ext, ".obj") || def_equal(ext, ".dll") || def_equal(ext, ".k64")))
        len = ext - s;
    if (!len || len + 9 >= 4096) return NULL;
    char *path = tcc_malloc(len + 10);
    memcpy(path, "/LIB/", 5);
    memcpy(path + 5, s, len);
    strcpy(path + 5 + len, ".K64");
    return path;
}

/* Keep the original spelling of symbols. RasterWorks exports cntUTF-8
 * and other modules use dotted names. Quoting permits decorated names. */
static int def_symbol(char **cursor, char *out, size_t capacity) {
    char *p = *cursor, *start = p;
    if (*p == '"') {
        start = ++p;
        p = strchr(p, '"');
        if (!p) return 0;
    } else {
        while (*p && !strchr(" \t=@", *p)) {
            unsigned char c = *p;
            if (!(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z') &&
                !(c >= '0' && c <= '9') && !strchr("_.$?-", c)) return 0;
            ++p;
        }
    }
    size_t len = p - start;
    if (!len || len >= capacity) return 0;
    memcpy(out, start, len);
    out[len] = 0;
    *cursor = def_space(p + (*p == '"'));
    return 1;
}

static int def_export(DefTable *defs, char *s, char *module, const char *prefix) {
    char local[4096], target[64];
    DefImport item = { local, local, module, -1 };
    int quoted = *s == '"';
    if (!def_symbol(&s, local, sizeof(local))) return 0;
    if (!quoted && (def_equal(local, "LIBRARY") || def_equal(local, "EXPORTS"))) return 0;
    if (*s == '=') {
        s = def_space(s+1);
        if (*s != '@') {
            if (!def_symbol(&s, target, sizeof(target))) return 0;
            item.name = target;
        }
    } else if (prefix) {
        size_t n = strlen(prefix);
        if (strncmp(local, prefix, n) || !local[n]) return 0;
        item.name = local+n;
    }
    if (*s == '@') {
        s = def_space(s+1);
        if (*s < '0' || *s > '9' || item.name == target) return 0;
        item.ordinal = 0;
        do {
            item.ordinal = item.ordinal*10 + (*s++ - '0');
            if (item.ordinal > 255) return 0;
        } while (*s >= '0' && *s <= '9');
        if (*s && *s != ' ' && *s != '\t') return 0;
        s = def_space(s);
        if (*s && !def_equal(s, "NONAME")) return 0;
        item.name = local;
    } else if (*s || strlen(item.name) >= 64) return 0;
    def_add(defs, &item, 0);
    /* defgen and obj2def emit literal names. Expose a C spelling as
     * well, without allowing it to shadow an explicitly declared name. */
    if (item.name == local && item.ordinal < 0) {
        char alias[65], *q = alias;
        if (*local >= '0' && *local <= '9') *q++ = '_';
        for (char *p = local; *p; ++p) {
            unsigned char c = *p;
            *q++ = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                   (c >= '0' && c <= '9') ? c : '_';
        }
        *q = 0;
        if (strcmp(alias, local)) {
            item.local = alias;
            def_add(defs, &item, 1);
        }
    }
    return 1;
}

static void read_def(DefTable *defs, const char *path) {
    struct stat st;
    if (stat(path, &st) < 0) {
        trace_link_file(path,0);
        tcc_error("cannot open '%s'", path);
    }
    if (st.st_size <= 0 || st.st_size > OBJECT_LIMIT)
        tcc_error("invalid definition file '%s'", path);
    size_t size = st.st_size;
    char *data = tcc_malloc(size+1);
    int fd = open(path, O_RDONLY);
    trace_link_file(path,fd>=0);
    if (fd < 0) tcc_error("cannot open '%s'", path);
    for (size_t pos = 0; pos < size;) {
        size_t n = size-pos;
        long got = read(fd, data+pos, n > 4096 ? 4096 : n);
        if (got <= 0) {
            close(fd);
            tcc_error("cannot read '%s'", path);
        }
        pos += got;
    }
    close(fd);
    data[size] = 0;
    char *p = data, *module = NULL, *prefix = NULL;
    if (size >= 3 && !memcmp(data, "\xef\xbb\xbf", 3)) p += 3;
    int exports = 0, rows = 0, line = 0;
    while (p < data+size) {
        ++line;
        char *s = p, *comment = NULL;
        int quoted = 0;
        while (p < data+size && *p != '\r' && *p != '\n') {
            if (((unsigned char)*p < 32 && *p != '\t') || *p == 127) goto invalid;
            if (!comment && *p == '"') quoted ^= 1;
            if (!quoted && !comment && *p == ';') comment = p;
            ++p;
        }
        if (quoted) goto invalid;
        char *end = comment ? comment : p;
        if (*p == '\r') ++p;
        if (*p == '\n') ++p;
        while (end > s && (end[-1] == ' ' || end[-1] == '\t')) --end;
        *end = 0;
        s = def_space(s);
        if (!*s) continue;
        if (!exports) {
            char *arg = s;
            while (*arg && *arg != ' ' && *arg != '\t') ++arg;
            if (*arg) *arg++ = 0;
            arg = def_space(arg);
            if (!module) {
                if (!def_equal(s, "LIBRARY") || !(module = def_module(arg))) goto invalid;
            } else {
                if (!def_equal(s, "EXPORTS")) goto invalid;
                if (*arg) {
                    if (!def_equal(arg, "prefix")) goto invalid;
                    char *base = strrchr(module, '/')+1;
                    char *ext = strrchr(base, '.');
                    size_t n = ext ? (size_t)(ext-base) : strlen(base);
                    if (!n) goto invalid;
                    prefix = tcc_malloc(n+2);
                    memcpy(prefix, base, n);
                    strcpy(prefix+n, "_");
                }
                exports = 1;
            }
        } else {
            if (!def_export(defs, s, module, prefix)) goto invalid;
            ++rows;
        }
    }
    if (!rows) goto invalid;
    tcc_free(prefix);
    tcc_free(data);
    return;
invalid:
    tcc_error("invalid definition file '%s' at line %d", path, line);
}
