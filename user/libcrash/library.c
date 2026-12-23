/* Small freestanding subset of libcrash.  The ABI deliberately keeps the
 * original context-first interface so existing native applications can use
 * the library without a compatibility shim. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct {
    u32 h[8];
    u64 bits;
    u8 block[64];
    u32 used;
} sha256_ctx;
static u32 rotr(u32 x, unsigned n) { return (x >> n) | (x << (32 - n)); }
static const u32 K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
static void transform(sha256_ctx *c, const u8 *p) {
    u32 w[64], a, b, d, e, f, g, h, t1, t2;
    for (u32 i = 0; i < 16; i++)
        w[i] =
            (u32)p[4 * i] << 24 | (u32)p[4 * i + 1] << 16 | (u32)p[4 * i + 2] << 8 | p[4 * i + 3];
    for (u32 i = 16; i < 64; i++) {
        u32 s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
        u32 s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    a = c->h[0];
    b = c->h[1];
    d = c->h[3];
    e = c->h[4];
    f = c->h[5];
    g = c->h[6];
    h = c->h[7];
    u32 cc = c->h[2];
    for (u32 i = 0; i < 64; i++) {
        u32 S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25), ch = (e & f) ^ ((~e) & g);
        t1 = h + S1 + ch + K[i] + w[i];
        u32 S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22), maj = (a & b) ^ (a & cc) ^ (b & cc);
        t2 = S0 + maj;
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = cc;
        cc = b;
        b = a;
        a = t1 + t2;
    }
    c->h[0] += a;
    c->h[1] += b;
    c->h[2] += cc;
    c->h[3] += d;
    c->h[4] += e;
    c->h[5] += f;
    c->h[6] += g;
    c->h[7] += h;
}
void sha256_init(void *v) {
    sha256_ctx *c = v;
    c->h[0] = 0x6a09e667;
    c->h[1] = 0xbb67ae85;
    c->h[2] = 0x3c6ef372;
    c->h[3] = 0xa54ff53a;
    c->h[4] = 0x510e527f;
    c->h[5] = 0x9b05688c;
    c->h[6] = 0x1f83d9ab;
    c->h[7] = 0x5be0cd19;
    c->bits = 0;
    c->used = 0;
}
void sha256_update(void *v, const void *data, u64 n) {
    sha256_ctx *c = v;
    const u8 *p = data;
    c->bits += n * 8;
    while (n) {
        u32 k = 64 - c->used;
        if ((u64)k > n)
            k = (u32)n;
        for (u32 i = 0; i < k; i++)
            c->block[c->used + i] = p[i];
        c->used += k;
        p += k;
        n -= k;
        if (c->used == 64) {
            transform(c, c->block);
            c->used = 0;
        }
    }
}
void sha256_finish(void *v, void *out) {
    sha256_ctx *c = v;
    u32 n = c->used;
    c->block[n++] = 0x80;
    while (n != 56) {
        if (n == 64) {
            transform(c, c->block);
            n = 0;
        }
        c->block[n++] = 0;
    }
    for (int i = 0; i < 8; i++)
        c->block[56 + i] = (u8)(c->bits >> (56 - 8 * i));
    transform(c, c->block);
    u8 *o = out;
    for (int i = 0; i < 8; i++) {
        u32 value = c->h[i];
        o[4 * i] = value >> 24;
        o[4 * i + 1] = value >> 16;
        o[4 * i + 2] = value >> 8;
        o[4 * i + 3] = value;
    }
}

// The sha256_finish alias in the first K64 release took a separate output.
// Original libcrash finish entry points always take the context alone.
void sha2_256_init(void *ctx) { sha256_init(ctx); }
void sha2_256_update(void *ctx, const void *in, u64 len) { sha256_update(ctx, in, len); }
void sha2_256_finish(void *ctx) { sha256_finish(ctx, ctx); }
void sha2_224_init(void *v) {
    sha256_ctx *c = v;
    c->h[0] = 0xc1059ed8;
    c->h[1] = 0x367cd507;
    c->h[2] = 0x3070dd17;
    c->h[3] = 0xf70e5939;
    c->h[4] = 0xffc00b31;
    c->h[5] = 0x68581511;
    c->h[6] = 0x64f98fa7;
    c->h[7] = 0xbefa4fa4;
    c->bits = 0;
    c->used = 0;
}

void sha2_224_update(void *ctx, const void *in, u64 len) { sha256_update(ctx, in, len); }
void sha2_224_finish(void *ctx) { sha256_finish(ctx, ctx); }
typedef struct {
    u32 s[4];
    u64 bits;
    u8 b[64];
    u32 n;
} md5c;
static u32 rol32(u32 x, unsigned n) { return (x << n) | (x >> (32 - n)); }
static void md5_x(md5c *c, const u8 *p) {
    u32 a = c->s[0], b = c->s[1], d = c->s[3], x[16];
    for (int i = 0; i < 16; i++)
        x[i] = (u32)p[4 * i] | (u32)p[4 * i + 1] << 8 | (u32)p[4 * i + 2] << 16 |
               (u32)p[4 * i + 3] << 24;
    u32 cc = c->s[2];
#define R(a, b, c, d, k, s, t) a = b + rol32(a + ((b & c) | (~b & d)) + x[k] + t, s)
    R(a, b, cc, d, 0, 7, 0xd76aa478);
    R(d, a, b, cc, 1, 12, 0xe8c7b756);
    R(cc, d, a, b, 2, 17, 0x242070db);
    R(b, cc, d, a, 3, 22, 0xc1bdceee);
    R(a, b, cc, d, 4, 7, 0xf57c0faf);
    R(d, a, b, cc, 5, 12, 0x4787c62a);
    R(cc, d, a, b, 6, 17, 0xa8304613);
    R(b, cc, d, a, 7, 22, 0xfd469501);
    R(a, b, cc, d, 8, 7, 0x698098d8);
    R(d, a, b, cc, 9, 12, 0x8b44f7af);
    R(cc, d, a, b, 10, 17, 0xffff5bb1);
    R(b, cc, d, a, 11, 22, 0x895cd7be);
    R(a, b, cc, d, 12, 7, 0x6b901122);
    R(d, a, b, cc, 13, 12, 0xfd987193);
    R(cc, d, a, b, 14, 17, 0xa679438e);
    R(b, cc, d, a, 15, 22, 0x49b40821);
#undef R
#define R(a, b, c, d, k, s, t) a = b + rol32(a + ((b & d) | (c & ~d)) + x[k] + t, s)
    R(a, b, cc, d, 1, 5, 0xf61e2562);
    R(d, a, b, cc, 6, 9, 0xc040b340);
    R(cc, d, a, b, 11, 14, 0x265e5a51);
    R(b, cc, d, a, 0, 20, 0xe9b6c7aa);
    R(a, b, cc, d, 5, 5, 0xd62f105d);
    R(d, a, b, cc, 10, 9, 0x02441453);
    R(cc, d, a, b, 15, 14, 0xd8a1e681);
    R(b, cc, d, a, 4, 20, 0xe7d3fbc8);
    R(a, b, cc, d, 9, 5, 0x21e1cde6);
    R(d, a, b, cc, 14, 9, 0xc33707d6);
    R(cc, d, a, b, 3, 14, 0xf4d50d87);
    R(b, cc, d, a, 8, 20, 0x455a14ed);
    R(a, b, cc, d, 13, 5, 0xa9e3e905);
    R(d, a, b, cc, 2, 9, 0xfcefa3f8);
    R(cc, d, a, b, 7, 14, 0x676f02d9);
    R(b, cc, d, a, 12, 20, 0x8d2a4c8a);
#undef R
#define R(a, b, c, d, k, s, t) a = b + rol32(a + (b ^ c ^ d) + x[k] + t, s)
    static const u32 md5c3[16] = {0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
                                  0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
                                  0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
                                  0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665};
    int q1[] = {5, 8, 11, 14, 1, 4, 7, 10, 13, 0, 3, 6, 9, 12, 15, 2};
    static const int sh3[] = {4, 11, 16, 23};
    for (int i = 0; i < 16; i++) {
        R(a, b, cc, d, q1[i], sh3[i % 4], md5c3[i]);
        u32 z = a;
        a = d;
        d = cc;
        cc = b;
        b = z;
    }
#undef R
#define R(a, b, c, d, k, s, t) a = b + rol32(a + (c ^ (b | ~d)) + x[k] + t, s)
    static const int q4[] = {0, 7, 14, 5, 12, 3, 10, 1, 8, 15, 6, 13, 4, 11, 2, 9};
    static const u32 md5c4[] = {0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
                                0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
                                0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
                                0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391};
    static const int sh4[] = {6, 10, 15, 21};
    for (int i = 0; i < 16; i++) {
        R(a, b, cc, d, q4[i], sh4[i % 4], md5c4[i]);
        u32 z = a;
        a = d;
        d = cc;
        cc = b;
        b = z;
    }
#undef R
    c->s[0] += a;
    c->s[1] += b;
    c->s[2] += cc;
    c->s[3] += d;
}
void md5_init(void *v) {
    md5c *c = v;
    c->s[0] = 0x67452301;
    c->s[1] = 0xefcdab89;
    c->s[2] = 0x98badcfe;
    c->s[3] = 0x10325476;
    c->bits = 0;
    c->n = 0;
}
void md5_update(void *v, const void *d, u64 n) {
    md5c *c = v;
    const u8 *p = d;
    c->bits += n * 8;
    while (n) {
        u32 k = 64 - c->n;
        if (k > n)
            k = n;
        for (u32 i = 0; i < k; i++)
            c->b[c->n + i] = p[i];
        c->n += k;
        p += k;
        n -= k;
        if (c->n == 64) {
            md5_x(c, c->b);
            c->n = 0;
        }
    }
}
void md5_finish(void *v) {
    md5c *c = v;
    u32 n = c->n;
    c->b[n++] = 128;
    while (n != 56) {
        if (n == 64) {
            md5_x(c, c->b);
            n = 0;
        }
        c->b[n++] = 0;
    }
    for (int i = 0; i < 8; i++)
        c->b[56 + i] = c->bits >> (8 * i);
    md5_x(c, c->b);
    // MD5 state words are already in little-endian digest order on x86-64.
}
void crc32_init(void *ctx) { *(u32 *)ctx = ~0u; }
void crc32_update(void *ctx, const void *data, u64 len) {
    u32 x = *(u32 *)ctx;
    const u8 *s = data;
    while (len--) {
        x ^= *s++;
        for (int i = 0; i < 8; i++)
            x = (x >> 1) ^ ((0u - (x & 1)) & 0xedb88320);
    }
    *(u32 *)ctx = x;
}
void crc32_finish(void *ctx) { *(u32 *)ctx = __builtin_bswap32(~*(u32 *)ctx); }

#define ONESHOT(name)                                                                              \
    void name##_oneshot(void *ctx, const void *data, u64 len) {                                    \
        name##_init(ctx);                                                                          \
        name##_update(ctx, data, len);                                                             \
        name##_finish(ctx);                                                                        \
    }
ONESHOT(crc32)
ONESHOT(md5)
ONESHOT(sha2_224)
ONESHOT(sha2_256)
void sha256_oneshot(void *ctx, const void *in, u64 len) { sha2_256_oneshot(ctx, in, len); }
