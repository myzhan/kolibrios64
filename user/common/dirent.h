#pragma once

typedef struct {
    unsigned attr, padding;
    unsigned long size;
    char raw_name[11], reserved;
    unsigned modified;
    char name[984];
    unsigned created;
    unsigned short accessed;
    unsigned char create_fraction, reserved_tail;
} Dirent;

_Static_assert(sizeof(Dirent) == 1024, "UTF-8 directory ABI");
_Static_assert(__builtin_offsetof(Dirent, created) == 1016 &&
               __builtin_offsetof(Dirent, accessed) == 1020 &&
               __builtin_offsetof(Dirent, create_fraction) == 1022, "long directory timestamps");

static void alias_name(char *out, const char *raw) {
    unsigned n = 0;
    for (unsigned i = 0; i < 8 && raw[i] != ' '; ++i) out[n++] = raw[i];
    if (raw[8] != ' ') {
        out[n++] = '.';
        for (unsigned i = 8; i < 11 && raw[i] != ' '; ++i) out[n++] = raw[i];
    }
    out[n] = 0;
}
