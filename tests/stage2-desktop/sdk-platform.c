/* Use the installed K64 declarations, including the platform entry and
 * the software fallback for legacy PadLock callers. */
#include <mbedtls/platform.h>
#include <mbedtls/platform_util.h>
#include <mbedtls/version.h>
#include <mbedtls/entropy.h>
#include <mbedtls/entropy_poll.h>
#include <mbedtls/padlock.h>
#include <mbedtls/error.h>
#include <mbedtls/debug.h>
#include <string.h>
#include <time.h>
#include "trace.h"

#define CHECK(expr) do { if (!(expr)) { printf("Platform check failed at %d: %s\n", __LINE__, #expr); return 1; } } while (0)

static int compatibility(void)
{
    /* Confirm buffer lengths on the seven legacy observation callbacks.
     * These are never used as replacements for hardware entropy. */
    size_t written;
    unsigned char sample[8];
#define POLL(fn) do { \
    memset(sample, 0x5a, sizeof(sample)); \
    CHECK(!CALL(fn)(NULL, sample, 3, &written) && !written && sample[0] == 0x5a); \
    CHECK(!CALL(fn)(NULL, sample, sizeof(sample), &written) && written == 4 && sample[4] == 0x5a); \
} while (0)
    POLL(mbedtls_sysfn_3_poll);
    POLL(mbedtls_sysfn_26_9_poll);
    POLL(mbedtls_sysfn_14_poll);
    POLL(mbedtls_sysfn_18_4_poll);
    POLL(mbedtls_sysfn_37_0_poll);
    POLL(mbedtls_sysfn_66_3_poll);
    POLL(mbedtls_sysfn_68_0_poll);
    CHECK(!CALL(mbedtls_padlock_has_support)(MBEDTLS_PADLOCK_ACE));
    mbedtls_aes_context c;
    unsigned char input[16] = {1}, key[16] = {2}, iv[16] = {0}, a[16], b[16];
    mbedtls_aes_init(&c);
    CHECK(!mbedtls_aes_setkey_enc(&c, key, 128));
    CHECK(!CALL(mbedtls_padlock_xcryptecb)(&c, MBEDTLS_AES_ENCRYPT, input, a));
    CHECK(!CALL(mbedtls_padlock_xcryptcbc)(&c, MBEDTLS_AES_ENCRYPT, 16, iv, input, b));
    CHECK(!memcmp(a,b,16) && !memcmp(b,iv,16));
    mbedtls_aes_free(&c);
    return 0;
}

static int observations;
static int observe(void *ctx, unsigned char *out, size_t count, size_t *written)
{
    ++observations;
    return mbedtls_hardware_poll(ctx,out,count,written);
}

int main(void)
{
    char text[128];
    mbedtls_platform_context ctx;
    CHECK(!CALL(mbedtls_init)());
    CHECK(!CALL(mbedtls_platform_setup)(&ctx));
    CHECK(CALL(mbedtls_version_get_number)() == MBEDTLS_VERSION_NUMBER);
    CALL(mbedtls_version_get_string)(text);
    CHECK(!strcmp(text, "2.16.6"));
    CALL(mbedtls_version_get_string_full)(text);
    CHECK(!strcmp(text, MBEDTLS_VERSION_STRING_FULL));
    CHECK(!CALL(mbedtls_version_check_feature)("MBEDTLS_SSL_TLS_C"));
    CHECK(CALL(mbedtls_version_check_feature)("K64_NONEXISTENT") == -1);
    CALL(mbedtls_debug_set_threshold)(0);
    CALL(mbedtls_strerror)(MBEDTLS_ERR_ENTROPY_SOURCE_FAILED, text, sizeof(text));
    CHECK(strstr(text, "ENTROPY") != NULL);
    struct tm tm;
    mbedtls_time_t date = 951782400;
    CHECK(CALL(mbedtls_platform_gmtime_r)(&date,&tm) == &tm);
    CHECK(tm.tm_year == 100 && tm.tm_mon == 1 && tm.tm_mday == 29);
    CHECK(!compatibility());
    mbedtls_entropy_context pool;
    unsigned char bytes[32];
    CALL(mbedtls_entropy_init)(&pool);
    CHECK(pool.source_count == 1);
    CHECK(!CALL(mbedtls_entropy_add_source)(&pool,observe,NULL,16,MBEDTLS_ENTROPY_SOURCE_WEAK));
    CHECK(!CALL(mbedtls_entropy_gather)(&pool) && observations > 0);
    CHECK(!CALL(mbedtls_entropy_update_manual)(&pool,(unsigned char *)text,strlen(text)));
    CHECK(!CALL(mbedtls_entropy_func)(&pool,bytes,sizeof(bytes)));
    CALL(mbedtls_entropy_free)(&pool);
    CALL(mbedtls_platform_zeroize)(bytes,sizeof(bytes));
    for (int i=0;i<sizeof(bytes);++i) CHECK(!bytes[i]);
    CALL(mbedtls_platform_teardown)(&ctx);
    return 0;
}
