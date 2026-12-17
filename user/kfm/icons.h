static unsigned lower(unsigned c) {
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

static int compare_text(const char *a, const char *b) {
    while (*a && lower((unsigned char)*a) == lower((unsigned char)*b)) {
        ++a;
        ++b;
    }
    return (int)lower((unsigned char)*a) - (int)lower((unsigned char)*b);
}

static const char *extension(const char *name) {
    const char *dot = 0;
    while (*name) {
        if (*name == '.') dot = name + 1;
        ++name;
    }
    return dot ? dot : name;
}

/* Stock kfm.ini uses a tagged, whitespace-delimited icon table. */
enum { ICON_RULES = 256, ICON_COUNT = 18 };
static struct { const char *ext; unsigned id; } icon_rules[ICON_RULES];
static unsigned icon_count;

/* The mutable, NUL-terminated buffer owns the extension strings. Publish
 * the parsed mappings only after finding the matching section end. */
static void parse_icons(char *icon_ini) {
    icon_count = 0;
    unsigned count = 0, in_table = 0;
    for (char *p = icon_ini; *p;) {
        char *line = p;
        while (*p && *p != '\r' && *p != '\n') ++p;
        if (*p) *p++ = 0;
        if (!in_table) {
            if (!compare_text(line, "<>icons_associations")) in_table = 1;
            continue;
        }
        if (!compare_text(line, "<>end")) {
            icon_count = count;
            return;
        }
        char *value = line;
        while (*value && *value != ' ' && *value != '\t') ++value;
        if (value == line || !*value || count == ICON_RULES) continue;
        *value++ = 0;
        while (*value == ' ' || *value == '\t') ++value;
        unsigned id = 0, digits = 0;
        while (*value >= '0' && *value <= '9' && digits < 4) {
            id = id * 10 + *value++ - '0';
            ++digits;
        }
        if (*value || digits != 4 || id >= ICON_COUNT) continue;
        icon_rules[count].ext = line;
        icon_rules[count++].id = id;
    }
}

static unsigned file_icon(const char *name) {
    const char *ext = extension(name);
    if (ext != name && *ext)
        for (unsigned i = 0; i < icon_count; ++i)
            if (!compare_text(ext, icon_rules[i].ext)) return icon_rules[i].id;
    return 2;
}
