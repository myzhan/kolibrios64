/* Exercise the installed kos_mbedtls ABI with public test vectors and a
 * local file. The CALL expressions also identify the actual ELF imports. */
#include <stdio.h>
#include <string.h>
#include <mbedtls/md.h>
#include <mbedtls/md5.h>
#include <mbedtls/ripemd160.h>
#include <mbedtls/sha1.h>
#include <mbedtls/sha256.h>
#include <mbedtls/sha512.h>
#include "trace.h"

#define CHECK(ok) do { if (!(ok)) { printf("Digest failed line %d: %s\n", __LINE__, #ok); return 1; } } while (0)
static const unsigned char abc[] = "abc";
static unsigned char sample[8193];
static const char path[] = "/digest.dat";

typedef struct vector {
    const char *name;
    mbedtls_md_type_t type;
    unsigned size;
    const char *expected;
    int (*exercise)(const struct vector *, const unsigned char *, const void *);
} vector;

/* Do not let a previous result satisfy the next check if an output
 * parameter was left untouched. */
static int matches(unsigned char *out, const void *expected, size_t n)
{
    int same = !memcmp(out, expected, n);
    memset(out, 0, n);
    return same;
}

/* Start with the legacy interface and clone the partial stream. Complete
 * the two copies with different chunk sizes. For the block entry points
 * compare the public state to both md_process and an ordinary block update.
 * Only update accounts for message length, so do not compare byte counters. */
static int test_md5(const vector *v, const unsigned char *file_sum, const void *block)
{
    mbedtls_md5_context a, b;
    const mbedtls_md5_context *generic = block;
    unsigned char out[MBEDTLS_MD_MAX_SIZE];
    CALL(mbedtls_md5)(abc, 3, out);
    CHECK(matches(out, v->expected, v->size));
    CHECK(!CALL(mbedtls_md5_ret)(sample, sizeof(sample), out));
    CHECK(matches(out, file_sum, v->size));

    CALL(mbedtls_md5_init)(&a);
    CALL(mbedtls_md5_init)(&b);
    CALL(mbedtls_md5_starts)(&a);
    CALL(mbedtls_md5_update)(&a, sample, 73);
    CALL(mbedtls_md5_clone)(&b, &a);
    CALL(mbedtls_md5_update)(&a, sample+73, sizeof(sample)-73);
    CALL(mbedtls_md5_finish)(&a, out);
    CHECK(matches(out, file_sum, v->size));
    CHECK(!CALL(mbedtls_md5_update_ret)(&b, sample+73, 55));
    CHECK(!CALL(mbedtls_md5_update_ret)(&b, sample+128, sizeof(sample)-128));
    CHECK(!CALL(mbedtls_md5_finish_ret)(&b, out));
    CHECK(matches(out, file_sum, v->size));

    CHECK(!CALL(mbedtls_md5_starts_ret)(&a));
    CALL(mbedtls_md5_clone)(&b, &a);
    CALL(mbedtls_md5_process)(&a, sample);
    CHECK(!CALL(mbedtls_internal_md5_process)(&b, sample));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CHECK(!memcmp(a.state, generic->state, sizeof(a.state)));
    CHECK(!CALL(mbedtls_md5_starts_ret)(&b));
    CHECK(!CALL(mbedtls_md5_update_ret)(&b, sample, sizeof(b.buffer)));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CALL(mbedtls_md5_free)(&a);
    CALL(mbedtls_md5_free)(&b);
    return 0;
}

static int test_ripemd160(const vector *v, const unsigned char *file_sum, const void *block)
{
    mbedtls_ripemd160_context a, b;
    const mbedtls_ripemd160_context *generic = block;
    unsigned char out[MBEDTLS_MD_MAX_SIZE];
    CALL(mbedtls_ripemd160)(abc, 3, out);
    CHECK(matches(out, v->expected, v->size));
    CHECK(!CALL(mbedtls_ripemd160_ret)(sample, sizeof(sample), out));
    CHECK(matches(out, file_sum, v->size));

    CALL(mbedtls_ripemd160_init)(&a);
    CALL(mbedtls_ripemd160_init)(&b);
    CALL(mbedtls_ripemd160_starts)(&a);
    CALL(mbedtls_ripemd160_update)(&a, sample, 73);
    CALL(mbedtls_ripemd160_clone)(&b, &a);
    CALL(mbedtls_ripemd160_update)(&a, sample+73, sizeof(sample)-73);
    CALL(mbedtls_ripemd160_finish)(&a, out);
    CHECK(matches(out, file_sum, v->size));
    CHECK(!CALL(mbedtls_ripemd160_update_ret)(&b, sample+73, 55));
    CHECK(!CALL(mbedtls_ripemd160_update_ret)(&b, sample+128, sizeof(sample)-128));
    CHECK(!CALL(mbedtls_ripemd160_finish_ret)(&b, out));
    CHECK(matches(out, file_sum, v->size));

    CHECK(!CALL(mbedtls_ripemd160_starts_ret)(&a));
    CALL(mbedtls_ripemd160_clone)(&b, &a);
    CALL(mbedtls_ripemd160_process)(&a, sample);
    CHECK(!CALL(mbedtls_internal_ripemd160_process)(&b, sample));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CHECK(!memcmp(a.state, generic->state, sizeof(a.state)));
    CHECK(!CALL(mbedtls_ripemd160_starts_ret)(&b));
    CHECK(!CALL(mbedtls_ripemd160_update_ret)(&b, sample, sizeof(b.buffer)));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CALL(mbedtls_ripemd160_free)(&a);
    CALL(mbedtls_ripemd160_free)(&b);
    return 0;
}

static int test_sha1(const vector *v, const unsigned char *file_sum, const void *block)
{
    mbedtls_sha1_context a, b;
    const mbedtls_sha1_context *generic = block;
    unsigned char out[MBEDTLS_MD_MAX_SIZE];
    CALL(mbedtls_sha1)(abc, 3, out);
    CHECK(matches(out, v->expected, v->size));
    CHECK(!CALL(mbedtls_sha1_ret)(sample, sizeof(sample), out));
    CHECK(matches(out, file_sum, v->size));

    CALL(mbedtls_sha1_init)(&a);
    CALL(mbedtls_sha1_init)(&b);
    CALL(mbedtls_sha1_starts)(&a);
    CALL(mbedtls_sha1_update)(&a, sample, 73);
    CALL(mbedtls_sha1_clone)(&b, &a);
    CALL(mbedtls_sha1_update)(&a, sample+73, sizeof(sample)-73);
    CALL(mbedtls_sha1_finish)(&a, out);
    CHECK(matches(out, file_sum, v->size));
    CHECK(!CALL(mbedtls_sha1_update_ret)(&b, sample+73, 55));
    CHECK(!CALL(mbedtls_sha1_update_ret)(&b, sample+128, sizeof(sample)-128));
    CHECK(!CALL(mbedtls_sha1_finish_ret)(&b, out));
    CHECK(matches(out, file_sum, v->size));

    CHECK(!CALL(mbedtls_sha1_starts_ret)(&a));
    CALL(mbedtls_sha1_clone)(&b, &a);
    CALL(mbedtls_sha1_process)(&a, sample);
    CHECK(!CALL(mbedtls_internal_sha1_process)(&b, sample));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CHECK(!memcmp(a.state, generic->state, sizeof(a.state)));
    CHECK(!CALL(mbedtls_sha1_starts_ret)(&b));
    CHECK(!CALL(mbedtls_sha1_update_ret)(&b, sample, sizeof(b.buffer)));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CALL(mbedtls_sha1_free)(&a);
    CALL(mbedtls_sha1_free)(&b);
    return 0;
}

static int test_sha256(const vector *v, const unsigned char *file_sum, const void *block)
{
    mbedtls_sha256_context a, b;
    const mbedtls_sha256_context *generic = block;
    unsigned char out[MBEDTLS_MD_MAX_SIZE];
    CALL(mbedtls_sha256)(abc, 3, out, v->size == 28);
    CHECK(matches(out, v->expected, v->size));
    CHECK(!CALL(mbedtls_sha256_ret)(sample, sizeof(sample), out, v->size == 28));
    CHECK(matches(out, file_sum, v->size));

    CALL(mbedtls_sha256_init)(&a);
    CALL(mbedtls_sha256_init)(&b);
    CALL(mbedtls_sha256_starts)(&a, v->size == 28);
    CALL(mbedtls_sha256_update)(&a, sample, 73);
    CALL(mbedtls_sha256_clone)(&b, &a);
    CALL(mbedtls_sha256_update)(&a, sample+73, sizeof(sample)-73);
    CALL(mbedtls_sha256_finish)(&a, out);
    CHECK(matches(out, file_sum, v->size));
    CHECK(!CALL(mbedtls_sha256_update_ret)(&b, sample+73, 55));
    CHECK(!CALL(mbedtls_sha256_update_ret)(&b, sample+128, sizeof(sample)-128));
    CHECK(!CALL(mbedtls_sha256_finish_ret)(&b, out));
    CHECK(matches(out, file_sum, v->size));

    CHECK(!CALL(mbedtls_sha256_starts_ret)(&a, v->size == 28));
    CALL(mbedtls_sha256_clone)(&b, &a);
    CALL(mbedtls_sha256_process)(&a, sample);
    CHECK(!CALL(mbedtls_internal_sha256_process)(&b, sample));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CHECK(!memcmp(a.state, generic->state, sizeof(a.state)));
    CHECK(!CALL(mbedtls_sha256_starts_ret)(&b, v->size == 28));
    CHECK(!CALL(mbedtls_sha256_update_ret)(&b, sample, sizeof(b.buffer)));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CALL(mbedtls_sha256_free)(&a);
    CALL(mbedtls_sha256_free)(&b);
    return 0;
}

static int test_sha512(const vector *v, const unsigned char *file_sum, const void *block)
{
    mbedtls_sha512_context a, b;
    const mbedtls_sha512_context *generic = block;
    unsigned char out[MBEDTLS_MD_MAX_SIZE];
    CALL(mbedtls_sha512)(abc, 3, out, v->size == 48);
    CHECK(matches(out, v->expected, v->size));
    CHECK(!CALL(mbedtls_sha512_ret)(sample, sizeof(sample), out, v->size == 48));
    CHECK(matches(out, file_sum, v->size));

    CALL(mbedtls_sha512_init)(&a);
    CALL(mbedtls_sha512_init)(&b);
    CALL(mbedtls_sha512_starts)(&a, v->size == 48);
    CALL(mbedtls_sha512_update)(&a, sample, 73);
    CALL(mbedtls_sha512_clone)(&b, &a);
    CALL(mbedtls_sha512_update)(&a, sample+73, sizeof(sample)-73);
    CALL(mbedtls_sha512_finish)(&a, out);
    CHECK(matches(out, file_sum, v->size));
    CHECK(!CALL(mbedtls_sha512_update_ret)(&b, sample+73, 55));
    CHECK(!CALL(mbedtls_sha512_update_ret)(&b, sample+128, sizeof(sample)-128));
    CHECK(!CALL(mbedtls_sha512_finish_ret)(&b, out));
    CHECK(matches(out, file_sum, v->size));

    CHECK(!CALL(mbedtls_sha512_starts_ret)(&a, v->size == 48));
    CALL(mbedtls_sha512_clone)(&b, &a);
    CALL(mbedtls_sha512_process)(&a, sample);
    CHECK(!CALL(mbedtls_internal_sha512_process)(&b, sample));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CHECK(!memcmp(a.state, generic->state, sizeof(a.state)));
    CHECK(!CALL(mbedtls_sha512_starts_ret)(&b, v->size == 48));
    CHECK(!CALL(mbedtls_sha512_update_ret)(&b, sample, sizeof(b.buffer)));
    CHECK(!memcmp(a.state, b.state, sizeof(a.state)));
    CALL(mbedtls_sha512_free)(&a);
    CALL(mbedtls_sha512_free)(&b);
    return 0;
}

/* Public "abc" vectors from the self tests in mbedtls/library. */
static const vector vectors[] = {
    {"MD5", MBEDTLS_MD_MD5, 16,
        "\x90\x01\x50\x98\x3c\xd2\x4f\xb0\xd6\x96\x3f\x7d\x28\xe1\x7f\x72", test_md5},
    {"RIPEMD160", MBEDTLS_MD_RIPEMD160, 20,
        "\x8e\xb2\x08\xf7\xe0\x5d\x98\x7a\x9b\x04\x4a\x8e\x98\xc6\xb0\x87"
        "\xf1\x5a\x0b\xfc", test_ripemd160},
    {"SHA1", MBEDTLS_MD_SHA1, 20,
        "\xa9\x99\x3e\x36\x47\x06\x81\x6a\xba\x3e\x25\x71\x78\x50\xc2\x6c"
        "\x9c\xd0\xd8\x9d", test_sha1},
    {"SHA224", MBEDTLS_MD_SHA224, 28,
        "\x23\x09\x7d\x22\x34\x05\xd8\x22\x86\x42\xa4\x77\xbd\xa2\x55\xb3"
        "\x2a\xad\xbc\xe4\xbd\xa0\xb3\xf7\xe3\x6c\x9d\xa7", test_sha256},
    {"SHA256", MBEDTLS_MD_SHA256, 32,
        "\xba\x78\x16\xbf\x8f\x01\xcf\xea\x41\x41\x40\xde\x5d\xae\x22\x23"
        "\xb0\x03\x61\xa3\x96\x17\x7a\x9c\xb4\x10\xff\x61\xf2\x00\x15\xad", test_sha256},
    {"SHA384", MBEDTLS_MD_SHA384, 48,
        "\xcb\x00\x75\x3f\x45\xa3\x5e\x8b\xb5\xa0\x3d\x69\x9a\xc6\x50\x07"
        "\x27\x2c\x32\xab\x0e\xde\xd1\x63\x1a\x8b\x60\x5a\x43\xff\x5b\xed"
        "\x80\x86\x07\x2b\xa1\xe7\xcc\x23\x58\xba\xec\xa1\x34\xc8\x25\xa7", test_sha512},
    {"SHA512", MBEDTLS_MD_SHA512, 64,
        "\xdd\xaf\x35\xa1\x93\x61\x7a\xba\xcc\x41\x73\x49\xae\x20\x41\x31"
        "\x12\xe6\xfa\x4e\x89\xa9\x7e\xa2\x0a\x9e\xee\xe6\x4b\x55\xd3\x9a"
        "\x21\x92\x99\x2a\x27\x4f\xc1\xa8\x36\xba\x3c\x23\xa3\xfe\xeb\xbd"
        "\x45\x4d\x44\x23\x64\x3c\xe8\x0e\x2a\x9a\xc9\x4f\xa5\x4c\xa4\x9f", test_sha512},
};

static int check_file(const vector *v)
{
    const mbedtls_md_info_t *info = CALL(mbedtls_md_info_from_type)(v->type);
    CHECK(info && info == CALL(mbedtls_md_info_from_string)(v->name));
    CHECK(CALL(mbedtls_md_get_type)(info) == v->type);
    CHECK(CALL(mbedtls_md_get_size)(info) == v->size);
    CHECK(!strcmp(CALL(mbedtls_md_get_name)(info), v->name));
    unsigned char expected[MBEDTLS_MD_MAX_SIZE], out[MBEDTLS_MD_MAX_SIZE], buf[509];
    CHECK(!CALL(mbedtls_md)(info, abc, 3, out) && matches(out, v->expected, v->size));
    CHECK(!CALL(mbedtls_md)(info, sample, sizeof(sample), expected));

    mbedtls_md_context_t a, b;
    CALL(mbedtls_md_init)(&a);
    CALL(mbedtls_md_init)(&b);
    CHECK(!CALL(mbedtls_md_setup)(&a, info, 0));
    CHECK(!CALL(mbedtls_md_setup)(&b, info, 0));
    CHECK(!CALL(mbedtls_md_starts)(&a));
    FILE *f = fopen(path, "rb");
    CHECK(f);
    size_t n, total = 0;
    while ((n = fread(buf, 1, sizeof(buf), f)) != 0) {
        CHECK(total+n <= sizeof(sample) && !memcmp(buf, sample+total, n));
        CHECK(!CALL(mbedtls_md_update)(&a, buf, n));
        total += n;
        if (total == sizeof(buf)) CHECK(!CALL(mbedtls_md_clone)(&b, &a));
    }
    CHECK(!ferror(f) && !fclose(f) && total == sizeof(sample));
    CHECK(!CALL(mbedtls_md_finish)(&a, out) && matches(out, expected, v->size));
    CHECK(!CALL(mbedtls_md_update)(&b, sample+sizeof(buf), total-sizeof(buf)));
    CHECK(!CALL(mbedtls_md_finish)(&b, out) && matches(out, expected, v->size));
    CHECK(!CALL(mbedtls_md_starts)(&a));
    CHECK(!CALL(mbedtls_md_process)(&a, sample));
    CHECK(!v->exercise(v, expected, a.md_ctx));
    CALL(mbedtls_md_free)(&a);
    CALL(mbedtls_md_free)(&b);
    return 0;
}

static int check_hmac(void)
{
    /* RFC 4231 case 1, also used by the original FFmpeg FATE hmac test. */
    static const unsigned char msg[] = "Hi There";
    static const unsigned char expected[] =
        "\xb0\x34\x4c\x61\xd8\xdb\x38\x53\x5c\xa8\xaf\xce\xaf\x0b\xf1\x2b"
        "\x88\x1d\xc2\x00\xc9\x83\x3d\xa7\x26\xe9\x37\x6c\x2e\x32\xcf\xf7";
    unsigned char key[20], out[32], full[32];
    memset(key, 0x0b, sizeof(key));
    const mbedtls_md_info_t *info = CALL(mbedtls_md_info_from_type)(MBEDTLS_MD_SHA256);
    CHECK(!CALL(mbedtls_md_hmac)(info, key, sizeof(key), msg, sizeof(msg)-1, out));
    CHECK(matches(out, expected, sizeof(out)));
    mbedtls_md_context_t ctx;
    CALL(mbedtls_md_init)(&ctx);
    CHECK(!CALL(mbedtls_md_init_ctx)(&ctx, info));
    CHECK(!CALL(mbedtls_md_hmac_starts)(&ctx, key, sizeof(key)));
    CHECK(!CALL(mbedtls_md_hmac_update)(&ctx, msg, 3));
    CHECK(!CALL(mbedtls_md_hmac_update)(&ctx, msg+3, sizeof(msg)-4));
    CHECK(!CALL(mbedtls_md_hmac_finish)(&ctx, out));
    CHECK(matches(out, expected, sizeof(out)));
    CHECK(!CALL(mbedtls_md_hmac_reset)(&ctx));
    CHECK(!CALL(mbedtls_md_hmac_update)(&ctx, sample, sizeof(sample)));
    CHECK(!CALL(mbedtls_md_hmac_finish)(&ctx, out));
    CHECK(!CALL(mbedtls_md_hmac)(info, key, sizeof(key), sample, sizeof(sample), full));
    CHECK(matches(out, full, sizeof(out)));
    CALL(mbedtls_md_free)(&ctx);
    return 0;
}

int main(void)
{
    for (unsigned i = 0; i < sizeof(sample); ++i) sample[i] = i * 19 + i / 256;
    FILE *f = fopen(path, "wb");
    CHECK(f && fwrite(sample, 1, sizeof(sample), f) == sizeof(sample) && !fclose(f));
    CHECK(!CALL(mbedtls_md_info_from_string)("UNKNOWN"));
    CHECK(!CALL(mbedtls_md_info_from_type)(MBEDTLS_MD_NONE));
    const int *list = CALL(mbedtls_md_list)();
    CHECK(list);
    for (unsigned i = 0; i < sizeof(vectors)/sizeof(vectors[0]); ++i) {
        const int *p = list;
        while (*p && *p != vectors[i].type) ++p;
        CHECK(*p == vectors[i].type);
        CHECK(!check_file(&vectors[i]));
    }
    CHECK(!remove(path));
    return check_hmac();
}
