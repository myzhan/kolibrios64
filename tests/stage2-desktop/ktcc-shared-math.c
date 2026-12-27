/* A freestanding module. Only balance and advance should be exported. */
extern unsigned long utf8_count_codepoints(const char *);

long balance = 0x100000007L;
static long *volatile slot = &balance;
static long calls;
#ifdef LARGE_MODULE
static volatile unsigned char seed[98305] = {42};
static volatile unsigned char workspace[(2 << 20) + 17];
static volatile unsigned char *volatile tail = &workspace[sizeof(workspace)-1];
#endif

static long step(const char *text)
{
    return ++calls + (long)utf8_count_codepoints(text);
}

long advance(const char *text)
{
#ifdef LARGE_MODULE
    if (seed[0]!=42 || seed[98304] || tail!=workspace+sizeof(workspace)-1 ||
        *tail!=calls || workspace[65536]) return -1;
    ++*tail;
#endif
    long *p = slot;
    *p += step(text);
    return *p;
}
