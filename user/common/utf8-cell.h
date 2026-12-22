// Decode a single scalar without crossing a byte span or a NUL. A malformed
// byte consumes one cell so a bad path never stalls a drawing loop.
static unsigned utf8_cell(const char *text,unsigned available,unsigned *code) {
    const unsigned char *s=(const unsigned char *)text;
    *code='?';
    if (!available || !s[0]) return 0;
    unsigned lead=s[0];
    if (lead<128) { *code=lead; return 1; }
    if (lead<0xc2 || lead>0xf4) return 1;
    unsigned bytes=lead<0xe0 ? 2 : lead<0xf0 ? 3 : 4;
    if (bytes>available) return 1;
    unsigned value=lead & (127u>>bytes);
    for (unsigned i=1;i<bytes;i++) {
        if ((s[i]&192)!=128) return 1;
        value=(value<<6)|(s[i]&63);
    }
    if ((bytes==3 && value<0x800) || (bytes==4 && value<0x10000) ||
        (value>=0xd800 && value<=0xdfff) || value>0x10ffff) return 1;
    *code=value;
    return bytes;
}
static unsigned utf8_cell_width(unsigned code) {
    return code>=0x3000 && code<0xa000 ? 2 : 1;
}
