/* Legacy ListPlay source lists use Windows Cyrillic and DOS separators. */
static const uint16_t cp1251_special[] = {
    0x0402, 0x0403, 0x201a, 0x0453, 0x201e, 0x2026, 0x2020, 0x2021,
    0x20ac, 0x2030, 0x0409, 0x2039, 0x040a, 0x040c, 0x040b, 0x040f,
    0x0452, 0x2018, 0x2019, 0x201c, 0x201d, 0x2022, 0x2013, 0x2014,
    0xfffd, 0x2122, 0x0459, 0x203a, 0x045a, 0x045c, 0x045b, 0x045f,
    0x00a0, 0x040e, 0x045e, 0x0408, 0x00a4, 0x0490, 0x00a6, 0x00a7,
    0x0401, 0x00a9, 0x0404, 0x00ab, 0x00ac, 0x00ad, 0x00ae, 0x0407,
    0x00b0, 0x00b1, 0x0406, 0x0456, 0x0491, 0x00b5, 0x00b6, 0x00b7,
    0x0451, 0x2116, 0x0454, 0x00bb, 0x0458, 0x0405, 0x0455, 0x0457,
};

static void add_listplay_track(const char *list, const char *line, unsigned count, int legacy) {
    if (count >= PATH_BYTES || tracks == TRACKS) return;
    while (count && (*line == ' ' || *line == '\t')) { ++line; --count; }
    while (count && (line[count - 1] == ' ' || line[count - 1] == '\t')) --count;
    if (!count || *line == '#') return;
    if (*line == '"' && count >= 2 && line[count - 1] == '"') {
        ++line;
        count -= 2;
    }
    if (!count) return;
    if (legacy && count >= 3 && lowercase(*line) >= 'a' && lowercase(*line) <= 'z' &&
        line[1] == ':' && (line[2] == '/' || line[2] == '\\')) {
        line += 2;
        count -= 2;
    }

    char *out = playlist[tracks];
    unsigned used = 0;
    if (*line != '/' && *line != '\\') {
        for (unsigned i = 0; list[i]; ++i)
            if (list[i] == '/') used = i + 1;
        if (used >= PATH_BYTES) return;
        memcpy(out, list, used);
    }
    for (unsigned i = 0; i < count; ++i) {
        unsigned c = (unsigned char)line[i];
        if (c < 32 || c == ':' || used + 1 >= PATH_BYTES) return;
        if (c == '\\') c = '/';
        if (legacy && c >= 128) {
            unsigned code = c >= 192 ? 0x410 + c - 192 : cp1251_special[c - 128];
            unsigned bytes = code < 0x800 ? 2 : 3;
            if (used + bytes >= PATH_BYTES) return;
            if (bytes == 3) {
                out[used++] = 0xe0 | (code >> 12);
                out[used++] = 0x80 | ((code >> 6) & 63);
            } else {
                out[used++] = 0xc0 | (code >> 6);
            }
            c = 0x80 | (code & 63);
        }
        out[used++] = c;
    }
    out[used] = 0;
    ++tracks;
}
