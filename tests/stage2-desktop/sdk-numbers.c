/* Exercise the installed Mbed TLS integer interfaces from a KTCC client.
 * Inputs are ordinary signed numbers and fixed public test examples. */
#include <stdio.h>
#include <string.h>
#include <mbedtls/bignum.h>
#include "trace.h"

#define CHECK(ok) do { if (!(ok)) { printf("Numbers failed line %d: %s\n", __LINE__, #ok); return 1; } } while (0)

static int formats(mbedtls_mpi *a, mbedtls_mpi *b)
{
    /* 2^128 + 4, with two extra leading bytes in the wire representation. */
    static const unsigned char wire[19] = {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4};
    static const char decimal[] = "340282366920938463463374607431768211460";
    unsigned char bytes[sizeof(wire)];
    char text[96];
    size_t len;
    CHECK(!CALL(mbedtls_mpi_read_binary)(a, wire, sizeof(wire)));
    CHECK(CALL(mbedtls_mpi_size)(a) == 17 && CALL(mbedtls_mpi_bitlen)(a) == 129);
    CHECK(CALL(mbedtls_mpi_lsb)(a) == 2 && CALL(mbedtls_mpi_get_bit)(a, 128) == 1);
    CHECK(!CALL(mbedtls_mpi_get_bit)(a, 127));
    CHECK(!CALL(mbedtls_mpi_read_string)(b, 10, decimal));
    CHECK(!CALL(mbedtls_mpi_cmp_mpi)(a, b));
    CHECK(CALL(mbedtls_mpi_write_binary)(b, bytes, 16) == MBEDTLS_ERR_MPI_BUFFER_TOO_SMALL);
    CHECK(!CALL(mbedtls_mpi_write_binary)(b, bytes, sizeof(bytes)));
    CHECK(!memcmp(bytes, wire, sizeof(wire)));
    CHECK(CALL(mbedtls_mpi_write_string)(a, 10, NULL, 0, &len) == MBEDTLS_ERR_MPI_BUFFER_TOO_SMALL);
    CHECK(len >= sizeof(decimal) && len <= sizeof(text));
    CHECK(!CALL(mbedtls_mpi_write_string)(a, 10, text, len, &len));
    CHECK(len == sizeof(decimal) && !strcmp(text, decimal));
    CHECK(!CALL(mbedtls_mpi_write_string)(a, 16, text, sizeof(text), &len));
    CHECK(len == 35 && !strcmp(text, "0100000000000000000000000000000004"));
    CHECK(!CALL(mbedtls_mpi_grow)(b, 12) && b->n == 12);
    CHECK(!CALL(mbedtls_mpi_shrink)(b, 1) && b->n < 12);
    CHECK(!CALL(mbedtls_mpi_cmp_mpi)(a, b));
    CHECK(!CALL(mbedtls_mpi_set_bit)(a, 2, 0));
    CHECK(!CALL(mbedtls_mpi_shift_r)(a, 128) && !CALL(mbedtls_mpi_cmp_int)(a, 1));
    CHECK(!CALL(mbedtls_mpi_shift_l)(a, 128));
    CHECK(!CALL(mbedtls_mpi_set_bit)(a, 2, 1) && !CALL(mbedtls_mpi_cmp_mpi)(a, b));
    CHECK(!CALL(mbedtls_mpi_read_string)(a, 16, "-ABCD"));
    CHECK(!CALL(mbedtls_mpi_write_string)(a, 10, text, sizeof(text), &len));
    CHECK(len == 7 && !strcmp(text, "-43981"));
    return 0;
}

static int arithmetic(mbedtls_mpi *a, mbedtls_mpi *b, mbedtls_mpi *q, mbedtls_mpi *r)
{
    unsigned less;
    mbedtls_mpi_uint rem;
    CHECK(!CALL(mbedtls_mpi_lset)(a, -17) && !CALL(mbedtls_mpi_lset)(b, 5));
    CHECK(CALL(mbedtls_mpi_cmp_abs)(a, b) > 0 && CALL(mbedtls_mpi_cmp_mpi)(a, b) < 0);
    CHECK(!CALL(mbedtls_mpi_grow)(a, 8) && !CALL(mbedtls_mpi_grow)(b, 8));
    CHECK(!CALL(mbedtls_mpi_lt_mpi_ct)(a, b, &less) && less == 1);
    CHECK(!CALL(mbedtls_mpi_lt_mpi_ct)(b, a, &less) && less == 0);
    CHECK(!CALL(mbedtls_mpi_copy)(q, a));
    CHECK(!CALL(mbedtls_mpi_safe_cond_assign)(q, b, 0) && !CALL(mbedtls_mpi_cmp_int)(q, -17));
    CHECK(!CALL(mbedtls_mpi_safe_cond_assign)(q, b, 1) && !CALL(mbedtls_mpi_cmp_int)(q, 5));
    CHECK(!CALL(mbedtls_mpi_safe_cond_swap)(a, b, 0));
    CHECK(!CALL(mbedtls_mpi_cmp_int)(a, -17) && !CALL(mbedtls_mpi_cmp_int)(b, 5));
    CHECK(!CALL(mbedtls_mpi_safe_cond_swap)(a, b, 1));
    CHECK(!CALL(mbedtls_mpi_cmp_int)(a, 5) && !CALL(mbedtls_mpi_cmp_int)(b, -17));
    CALL(mbedtls_mpi_swap)(a, b);
    CHECK(!CALL(mbedtls_mpi_add_abs)(q, a, b) && !CALL(mbedtls_mpi_cmp_int)(q, 22));
    CHECK(!CALL(mbedtls_mpi_sub_abs)(q, a, b) && !CALL(mbedtls_mpi_cmp_int)(q, 12));
    CHECK(!CALL(mbedtls_mpi_add_mpi)(q, a, b) && !CALL(mbedtls_mpi_cmp_int)(q, -12));
    CHECK(!CALL(mbedtls_mpi_sub_mpi)(q, a, b) && !CALL(mbedtls_mpi_cmp_int)(q, -22));
    CHECK(!CALL(mbedtls_mpi_add_int)(q, a, 5) && !CALL(mbedtls_mpi_cmp_int)(q, -12));
    CHECK(!CALL(mbedtls_mpi_sub_int)(q, a, 5) && !CALL(mbedtls_mpi_cmp_int)(q, -22));
    CHECK(!CALL(mbedtls_mpi_mul_int)(q, a, 5) && !CALL(mbedtls_mpi_cmp_int)(q, -85));
    CHECK(!CALL(mbedtls_mpi_div_int)(q, r, a, 5));
    CHECK(!CALL(mbedtls_mpi_cmp_int)(q, -3) && !CALL(mbedtls_mpi_cmp_int)(r, -2));
    CHECK(!CALL(mbedtls_mpi_mod_int)(&rem, a, 5) && rem == 3);
    CHECK(!CALL(mbedtls_mpi_mod_mpi)(r, a, b) && !CALL(mbedtls_mpi_cmp_int)(r, 3));
    CHECK(CALL(mbedtls_mpi_div_int)(q, r, a, 0) == MBEDTLS_ERR_MPI_DIVISION_BY_ZERO);

    CHECK(!CALL(mbedtls_mpi_lset)(a, 7) && !CALL(mbedtls_mpi_lset)(b, 11));
    CHECK(!CALL(mbedtls_mpi_lset)(r, 3));
    CHECK(!CALL(mbedtls_mpi_exp_mod)(q, a, r, b, NULL) && !CALL(mbedtls_mpi_cmp_int)(q, 2));
    CHECK(!CALL(mbedtls_mpi_inv_mod)(q, a, b) && !CALL(mbedtls_mpi_cmp_int)(q, 8));
    return 0;
}

/* Fixed products, quotients and GCD pairs from the original bignum.c
 * mbedtls_mpi_self_test. Compare independent expected values directly. */
static int samples(mbedtls_mpi *a, mbedtls_mpi *b, mbedtls_mpi *q, mbedtls_mpi *r)
{
    static const int pairs[][3] = {{693,609,21}, {1764,868,28}, {768454923,542167814,1}};
    for (unsigned i = 0; i < sizeof(pairs)/sizeof(pairs[0]); ++i) {
        CHECK(!CALL(mbedtls_mpi_lset)(a, pairs[i][0]));
        CHECK(!CALL(mbedtls_mpi_lset)(b, pairs[i][1]));
        CHECK(!CALL(mbedtls_mpi_gcd)(q, a, b) && !CALL(mbedtls_mpi_cmp_int)(q, pairs[i][2]));
    }
    CHECK(!CALL(mbedtls_mpi_read_string)(a, 16,
        "EFE021C2645FD1DC586E69184AF4A31ED5F53E93B5F123FA41680867BA110131"
        "944FE7952E2517337780CB0DB80E61AAE7C8DDC6C5C6AADEB34EB38A2F40D5E6"));
    CHECK(!CALL(mbedtls_mpi_read_string)(b, 16,
        "0066A198186C18C10B2F5ED9B522752A9830B69916E535C8F047518A889A43A5"
        "94B6BED27A168D31D4A52F88925AA8F5"));
    CHECK(!CALL(mbedtls_mpi_mul_mpi)(q, a, b));
    CHECK(!CALL(mbedtls_mpi_read_string)(r, 16,
        "602AB7ECA597A3D6B56FF9829A5E8B859E857EA95A03512E2BAE7391688D264A"
        "A5663B0341DB9CCFD2C4C5F421FEC8148001B72E848A38CAE1C65F78E56ABDEF"
        "E12D3C039B8A02D6BE593F0BBBDA56F1ECF677152EF804370C1A305CAF3B5BF1"
        "30879B56C61DE584A0F53A2447A51E"));
    CHECK(!CALL(mbedtls_mpi_cmp_mpi)(q, r));
    CHECK(!CALL(mbedtls_mpi_div_mpi)(q, r, a, b));
    CHECK(!CALL(mbedtls_mpi_read_string)(a, 16, "256567336059E52CAE22925474705F39A94"));
    CHECK(!CALL(mbedtls_mpi_read_string)(b, 16,
        "6613F26162223DF488E9CD48CC132C7A0AC93C701B001B092E4E5B9F73BCD27B"
        "9EE50D0657C77F374E903CDFA4C642"));
    CHECK(!CALL(mbedtls_mpi_cmp_mpi)(q, a) && !CALL(mbedtls_mpi_cmp_mpi)(r, b));
    return 0;
}

/* Single-use test callback supplying fixed public bytes. */
static int fixture(void *arg, unsigned char *buf, size_t size)
{
    unsigned *used = arg;
    if (*used || !size) return MBEDTLS_ERR_MPI_BAD_INPUT_DATA;
    *used = 1;
    memset(buf, 0xfb, size);
    return 0;
}

static int callback_checks(mbedtls_mpi *x)
{
    unsigned used = 0;
    CHECK(!CALL(mbedtls_mpi_fill_random)(x, 3, fixture, &used));
    CHECK(used && !CALL(mbedtls_mpi_cmp_int)(x, 0xfbfbfb));
    used = 0;
    CHECK(!CALL(mbedtls_mpi_gen_prime)(x, 8, 0, fixture, &used));
    CHECK(used && !CALL(mbedtls_mpi_cmp_int)(x, 251));
    CHECK(!CALL(mbedtls_mpi_is_prime)(x, fixture, &used));
    CHECK(!CALL(mbedtls_mpi_is_prime_ext)(x, 8, fixture, &used));
    CHECK(!CALL(mbedtls_mpi_lset)(x, 12));
    CHECK(CALL(mbedtls_mpi_is_prime_ext)(x, 8, fixture, &used) == MBEDTLS_ERR_MPI_NOT_ACCEPTABLE);
    return 0;
}

int main(void)
{
    mbedtls_mpi a, b, q, r;
    CALL(mbedtls_mpi_init)(&a);
    CALL(mbedtls_mpi_init)(&b);
    CALL(mbedtls_mpi_init)(&q);
    CALL(mbedtls_mpi_init)(&r);
    int failed = formats(&a, &b) || arithmetic(&a, &b, &q, &r) ||
                 samples(&a, &b, &q, &r) || callback_checks(&a);
    CALL(mbedtls_mpi_free)(&r);
    CALL(mbedtls_mpi_free)(&q);
    CALL(mbedtls_mpi_free)(&b);
    CALL(mbedtls_mpi_free)(&a);
    return failed;
}
