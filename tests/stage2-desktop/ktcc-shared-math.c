/* A freestanding module. Only balance and advance should be exported. */
extern unsigned long utf8_count_codepoints(const char *);

long balance = 0x100000007L;
static long *volatile slot = &balance;
static long calls;

static long step(const char *text)
{
    return ++calls + (long)utf8_count_codepoints(text);
}

long advance(const char *text)
{
    long *p = slot;
    *p += step(text);
    return *p;
}
