/* C source is UTF-8. Numeric escapes keep their code-unit semantics,
   while universal character names denote one scalar even before a hex digit. */
static int k64_escape_hex(const uint8_t **cursor, int width)
{
    unsigned value = 0;
    const uint8_t *p = *cursor;
    while (!width || p - *cursor < width) {
        int c = *p;
        if (c >= '0' && c <= '9') c -= '0';
        else if (c >= 'A' && c <= 'F') c -= 'A' - 10;
        else if (c >= 'a' && c <= 'f') c -= 'a' - 10;
        else break;
        value = (value << 4) | c;
        ++p;
    }
    if (width) {
        if (p - *cursor != width || value > 0x10ffff ||
            (value >= 0xd800 && value <= 0xdfff))
            tcc_error("invalid universal character name");
    } else if (p == *cursor) {
        tcc_error("empty hexadecimal escape");
    }
    *cursor = p;
    return value;
}

static void k64_literal_utf8(CString *out, unsigned c)
{
    if (c < 0x80) {
        cstr_ccat(out, c);
        return;
    }
    if (c < 0x800) {
        cstr_ccat(out, 0xc0 | (c >> 6));
    } else {
        if (c < 0x10000) {
            cstr_ccat(out, 0xe0 | (c >> 12));
        } else {
            cstr_ccat(out, 0xf0 | (c >> 18));
            cstr_ccat(out, 0x80 | ((c >> 12) & 63));
        }
        cstr_ccat(out, 0x80 | ((c >> 6) & 63));
    }
    cstr_ccat(out, 0x80 | (c & 63));
}

static int k64_literal_scalar(const uint8_t **cursor)
{
    const uint8_t *p = *cursor;
    unsigned c = *p++;
    int need = c < 0xe0 ? 1 : c < 0xf0 ? 2 : 3;
    if (c < 0xc2 || c > 0xf4)
        tcc_error("invalid UTF-8 in wide literal");
    c &= 0x3f >> need;
    for (int i = 0; i < need; ++i) {
        if ((*p & 0xc0) != 0x80)
            tcc_error("invalid UTF-8 in wide literal");
        c = (c << 6) | (*p++ & 63);
    }
    if ((need == 2 && c < 0x800) || (need == 3 && c < 0x10000) ||
        (c >= 0xd800 && c <= 0xdfff) || c > 0x10ffff)
        tcc_error("invalid UTF-8 in wide literal");
    *cursor = p;
    return c;
}
