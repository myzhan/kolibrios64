#include "codepage-tables.h"

enum { IRC_UTF8, IRC_CP866, IRC_CP1251 };
static unsigned wire_encoding;

static const unsigned short *wire_table(void) {
    return wire_encoding == IRC_CP866 ? irc_cp866 : irc_cp1251;
}

/* Convert only after framing a complete wire line. A legacy byte expands to at
 * most three UTF-8 bytes, including the replacement for an undefined byte. */
static void decode_wire(char *out, const unsigned char *bytes, unsigned count) {
    const unsigned short *table = wire_table();
    for (unsigned i = 0; i < count; ++i) {
        unsigned point = bytes[i] < 128 ? bytes[i] : table[bytes[i] - 128];
        if (point < 128) *out++ = point;
        else {
            if (point < 2048) *out++ = 0xc0 | (point >> 6);
            else {
                *out++ = 0xe0 | (point >> 12);
                *out++ = 0x80 | ((point >> 6) & 63);
            }
            *out++ = 0x80 | (point & 63);
        }
    }
    *out = 0;
}

static unsigned char encode_wire(const unsigned char **cursor) {
    const unsigned char *s = *cursor;
    unsigned point = *s++;
    if (point < 128 || wire_encoding == IRC_UTF8) {
        *cursor = s;
        return point;
    }
    unsigned count = point < 0xe0 ? 1 : point < 0xf0 ? 2 : 3;
    if (point < 0xc2 || point > 0xf4) {
        *cursor = s;
        return '?';
    }
    unsigned minimum = count == 1 ? 128 : count == 2 ? 2048 : 65536;
    point &= 127 >> (count + 1);
    while (count) {
        if ((*s & 0xc0) != 0x80) {
            *cursor = s;
            return '?';
        }
        point = (point << 6) | (*s++ & 63);
        --count;
    }
    *cursor = s;
    if (point < minimum || point > 0xffff || point == 0xfffd) return '?';
    const unsigned short *table = wire_table();
    for (unsigned i = 0; i < 128; ++i)
        if (table[i] == point) return i + 128;
    return '?';
}
