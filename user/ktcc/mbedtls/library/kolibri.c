/* K64 platform bindings for KolibriOS kos_mbedtls 2.16.6. SPDX-License-Identifier: GPL-2.0 */
#include <mbedtls/platform.h>
#include <mbedtls/entropy.h>
#include <mbedtls/entropy_poll.h>
#include <stdint.h>
#include <string.h>
#include <kolibri.h>

int mbedtls_init(void) {
    static mbedtls_platform_context context;
    return mbedtls_platform_setup(&context);
}

/* A single hardware request returns either a full sample or an error.
 * The accumulator can request another sample on the next poll. */
int mbedtls_hardware_poll(void *ctx,unsigned char *out,size_t n,size_t *written) {
    (void)ctx;
    *written=0;
    if(n>256) n=256;
    if(k64_random_bytes(out,n)!=(long)n) return MBEDTLS_ERR_ENTROPY_SOURCE_FAILED;
    *written=n;
    return 0;
}

/* Preserve the original 32-bit observation widths and symbol names. These
 * values are for compatibility only. Never substitute them for RDRAND. */
typedef struct { long value,extra; } K64Pair;
extern K64Pair k64_observe(long,long,long,long,long,long,long) __asm__("k64_call6");

static int sample(unsigned char *out,size_t n,size_t *written,uint32_t value) {
    *written=0;
    if(n>=sizeof(value)) {
        memcpy(out,&value,sizeof(value));
        *written=sizeof(value);
    }
    return 0;
}

#define LEGACY_POLL(id,expr) \
int mbedtls_sysfn_##id##_poll(void *ctx,unsigned char *p,size_t n,size_t *w) { \
    (void)ctx; return sample(p,n,w,(expr)); \
}

static uint32_t seconds(void) {
    uint32_t t=k64_call(13,3,0,0,0);
    return (t>>16)*3600+((t>>8)&255)*60+(t&255);
}
static uint32_t packed_xy(unsigned op,unsigned minus_one) {
    uint32_t v=k64_call(13,op,0,0,0);
    return (((v&65535)-minus_one)<<16)|(((v>>16)-minus_one)&65535);
}

LEGACY_POLL(3,seconds())
LEGACY_POLL(26_9,k64_observe(13,164,0,0,0,0,0).extra)
LEGACY_POLL(14,packed_xy(9,1))
LEGACY_POLL(18_4,k64_call(13,174,0,0,0))
LEGACY_POLL(37_0,packed_xy(11,0))
LEGACY_POLL(66_3,k64_observe(13,41,0,0,0,0,0).extra)
LEGACY_POLL(68_0,k64_call(13,143,0,0,0))

/* The upstream PadLock accelerator uses 32-bit VIA assembly. Advertise
 * no hardware support and serve direct legacy calls via portable AES. */
#include <mbedtls/padlock.h>
int mbedtls_padlock_has_support(int feature) {
    (void)feature;
    return 0;
}
int mbedtls_padlock_xcryptecb(mbedtls_aes_context *ctx,int mode,
                             const unsigned char input[16],unsigned char output[16]) {
    return mbedtls_aes_crypt_ecb(ctx,mode,input,output);
}
int mbedtls_padlock_xcryptcbc(mbedtls_aes_context *ctx,int mode,size_t n,
                             unsigned char iv[16],const unsigned char *in,unsigned char *out) {
    return mbedtls_aes_crypt_cbc(ctx,mode,n,iv,in,out);
}
