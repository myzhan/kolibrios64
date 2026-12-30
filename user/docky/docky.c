// Import programs/system/docky INI sections in display order.
#include <stdint.h>
struct Pin { uint32_t icon, separator; char name[32], path[4096], args[4096]; };
struct Dock { uint32_t magic, edge, flags, count; struct Pin pins[16]; };
_Static_assert(sizeof(struct Dock) == 131728, "KDK2");

static int same(const char *s, const char *lower) {
    while (*s) {
        unsigned char ch = *s++;
        if (ch >= 'A' && ch <= 'Z') ch += 32;
        if (ch != *lower++) return 0;
    }
    return !*lower;
}

static char *trim(char *s) {
    while (*s == ' ' || *s == '\t') ++s;
    char *end = s;
    while (*end) ++end;
    while (end > s && (end[-1] == ' ' || end[-1] == '\t')) *--end = 0;
    return s;
}

static int copy(char *dst, unsigned cap, const char *s) {
    while (*s) {
        if (--cap == 0) return 0;
        *dst++ = *s++;
    }
    *dst = 0;
    return 1;
}

// All numeric fields are in [0,130].
static unsigned number(const char *s) {
    if (!*s) return 131;
    unsigned n = 0;
    while (*s) {
        unsigned digit = *s++ - '0';
        if (digit > 9) return 131;
        n = 10*n + digit;
        if (n > 130) return 131;
    }
    return n;
}

static int path(char *dst, const char *value) {
    if (!*value) return 0;
    if (*value == '/' || (value[1] == ':' && value[2] == '/'))
        return copy(dst,4096,value);
    if (!copy(dst,4096,"/SYS/")) return 0;
    return copy(dst+5,4091,value);
}

// A settings-only file can turn off the dock without losing any saved pins.
// Keep a complete, disabled stock layout importable on its first boot.
enum { INVALID_DOCK, IMPORT_DOCK, STOP_DOCK };

// The loader provides zeroed storage and one spare byte at data[size].
int parse_dock(char *data, unsigned long size, struct Dock *out) {
    char *p = data, *end = data+size;
    *end = 0;
    if (size >= 3 && (unsigned char)p[0] == 0xef && (unsigned char)p[1] == 0xbb &&
        (unsigned char)p[2] == 0xbf) p += 3;
    out->magic = 0x324b444b;
    out->edge = 2;
    struct Pin *pin = 0;
    while (p < end) {
        char *line = p;
        while (p < end && *p != '\r' && *p != '\n') {
            if (!*p) return 0;
            ++p;
        }
        if (p < end) *p++ = 0;
        line = trim(line);
        if (!*line || *line == ';' || *line == '#') continue;
        if (*line == '[') {
            char *name = ++line;
            while (*line && *line != ']') ++line;
            if (!*line || line[1]) return 0;
            *line = 0;
            name = trim(name);
            if (same(name,"@")) { pin = 0; continue; }
            if (!*name || out->count >= 16) return 0;
            pin = &out->pins[out->count++];
            if (!copy(pin->name,sizeof pin->name,name)) return 0;
            continue;
        }
        char *value = line;
        while (*value && *value != '=') ++value;
        if (!*value) return 0;
        *value++ = 0;
        value = trim(value);
        char *key = trim(line);
        if (!pin) {
            if (same(key,"location")) {
                out->edge = number(value);
                if (out->edge > 4) return 0;
            } else if (same(key,"fsize") || same(key,"ashow")) {
                unsigned bit = same(key,"fsize") ? 1 : 2, flag = number(value);
                if (flag > 1) return 0;
                out->flags = (out->flags & ~bit) | (flag*bit);
            }
        } else if (same(key,"path")) {
            if (!path(pin->path,value)) return 0;
        } else if (same(key,"param")) {
            if (!copy(pin->args,sizeof pin->args,value)) return 0;
        } else if (same(key,"icon")) {
            pin->icon = number(value);
            if (pin->icon > 130) return 0;
        } else if (same(key,"$")) {
            pin->separator = number(value);
            if (pin->separator > 1) return 0;
        }
    }
    for (unsigned i = 0; i < out->count; ++i)
        if (!out->pins[i].path[0]) return 0;
    if (out->count) return IMPORT_DOCK;
    return out->edge == 0 ? STOP_DOCK : INVALID_DOCK;
}
