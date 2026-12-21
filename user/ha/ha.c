// Hot Angles 0.3.8, programs/other/ha/HA.ASM and ReadMe.txt.
// Parse into a private KHA2 staging record. Only a complete record is applied.
#include <stdint.h>
enum { FIELD = 4096 };
struct Action { char path[FIELD], arguments[FIELD]; };
struct Angles { uint32_t magic, mode, key, radius; struct Action actions[4]; };
_Static_assert(sizeof(struct Angles) == 32784, "KHA2");

static int field(char *dest, const char *src) {
    unsigned i = 0;
    for (; src[i]; ++i) {
        if (i == FIELD-1) return 0;
        dest[i] = src[i];
    }
    dest[i] = 0;
    return 1;
}

static unsigned number(const char *s) {
    unsigned n = 0;
    while (*s) {
        unsigned digit = *s++ - '0';
        if (digit > 9 || n > 25) return 0;
        n = n*10 + digit;
    }
    return n <= 255 ? n : 0;
}

// Caller supplies one spare byte for an unterminated final line.
int parse_angles(char *data, unsigned long size, struct Angles *out) {
    char *line[9], *p = data, *end = data + size;
    *end = 0;
    unsigned count = 0;
    while (p < end) {
        if (count == 9) return 0;
        line[count++] = p;
        while (p < end && *p != '\r' && *p != '\n') {
            if (!*p) return 0;
            ++p;
        }
        if (p < end) {
            char sep = *p;
            *p++ = 0;
            if (sep == '\r' && *p == '\n') ++p;
        }
    }
    if (count < 8 || !line[0][0] || line[0][1]) return 0;
    char mode = line[0][0];
    if (mode == 'n') mode = '0';
    if (mode == 'y') mode = '1';
    if (mode < '0' || mode > '3') return 0;
    out->magic = 0x3241484b;
    out->mode = mode-'0';
    // The label in line 6 and optional text size in line 9 are UI preferences.
    out->key = number(line[6]);
    out->radius = number(line[7]);
    if (!out->key || out->key > 127 || !out->radius) return 0;
    for (unsigned i = 0; i < 4; ++i) {
        char *path = line[i+1], *split = path;
        while (*split && *split != '|') ++split;
        const char *args = *split ? split+1 : split;
        while (split > path && (split[-1] == ' ' || split[-1] == '\t')) --split;
        *split = 0;
        if (!field(out->actions[i].path,path) || !field(out->actions[i].arguments,args))
            return 0;
    }
    return 1;
}
