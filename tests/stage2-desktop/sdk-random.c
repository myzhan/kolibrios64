#include "trace.h"
/* KTCC SDK interface checks. The fixed inputs below are only for reproducing
   the library's self-tests. Live entropy uses the guest's standard callback. */
#include <string.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/hmac_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/platform_util.h>

#define EXPECT(test) do { if (!(test)) { printf("DRBG check failed at line %d\n",__LINE__); return 1; } } while (0)
#define OK(expr) do { int rc=(expr); if (rc) { printf("DRBG line %d returned %d\n",__LINE__,rc); return 1; } } while (0)

typedef unsigned char byte;
typedef struct {
    const byte *data;
    size_t left;
} fixture;

static int read_fixture(void *ctx,byte *buf,size_t len)
{
    fixture *f=ctx;
    if (len>f->left) return -1;
    memcpy(buf,f->data,len);
    f->data+=len;
    f->left-=len;
    return 0;
}

/* Public PR=false self-test from mbedtls/library/ctr_drbg.c */
static const byte ctr_entropy[]={
    0x5a,0x19,0x4d,0x5e,0x2b,0x31,0x58,0x14,0x54,0xde,0xf6,0x75,
    0xfb,0x79,0x58,0xfe,0xc7,0xdb,0x87,0x3e,0x56,0x89,0xfc,0x9d,
    0x03,0x21,0x7c,0x68,0xd8,0x03,0x38,0x20,0xf9,0xe6,0x5e,0x04,
    0xd8,0x56,0xf3,0xa9,0xc4,0x4a,0x4c,0xbd,0xc1,0xd0,0x08,0x46,
    0xf5,0x98,0x3d,0x77,0x1c,0x1b,0x13,0x7e,0x4e,0x0f,0x9d,0x8e,
    0xf4,0x09,0xf9,0x2e
};
static const byte ctr_nonce[]={
    0x1b,0x54,0xb8,0xff,0x06,0x42,0xbf,0xf5,0x21,0xf1,0x5c,0x1c,
    0x0b,0x66,0x5f,0x3f
};
static const byte ctr_result[]={
    0xa0,0x54,0x30,0x3d,0x8a,0x7e,0xa9,0x88,0x9d,0x90,0x3e,0x07,
    0x7c,0x6f,0x21,0x8f
};

/* Public PR=false self-test from mbedtls/library/hmac_drbg.c */
static const byte hmac_entropy[]={
    0x79,0x34,0x9b,0xbf,0x7c,0xdd,0xa5,0x79,0x95,0x57,0x86,0x66,
    0x21,0xc9,0x13,0x83,0x11,0x46,0x73,0x3a,0xbf,0x8c,0x35,0xc8,
    0xc7,0x21,0x5b,0x5b,0x96,0xc4,0x8e,0x9b,0x33,0x8c,0x74,0xe3,
    0xe9,0x9d,0xfe,0xdf
};
static const byte hmac_result[]={
    0xc6,0xa1,0x6a,0xb8,0xd4,0x20,0x70,0x6f,0x0f,0x34,0xab,0x7f,
    0xec,0x5a,0xdc,0xa9,0xd8,0xca,0x3a,0x13,0x3e,0x15,0x9c,0xa6,
    0xac,0x43,0xc6,0xf8,0xa2,0xbe,0x22,0x83,0x4a,0x4c,0x0a,0x0a,
    0xff,0xb1,0x0d,0x71,0x94,0xf1,0xc1,0xa5,0xcf,0x73,0x22,0xec,
    0x1a,0xe0,0x96,0x4e,0xd4,0xbf,0x12,0x27,0x46,0xe0,0x87,0xfd,
    0xb5,0xb3,0xe9,0x1b,0x34,0x93,0xd5,0xbb,0x98,0xfa,0xed,0x49,
    0xe8,0x5f,0x13,0x0f,0xc8,0xa4,0x59,0xb7
};

static const byte label[]="KTCC SDK callback check";

static int check_ctr(void)
{
    /* The original .def also exports the old combined seed wrapper. Keep it
       confined to this fixture and compare against the current two calls. */
    byte output[2][37];
    for (int i=0;i<2;i++) {
        mbedtls_ctr_drbg_context c;
        fixture f={ctr_entropy,sizeof(ctr_entropy)};
        CALL(mbedtls_ctr_drbg_init)(&c);
        if (i) {
            OK(CALL(mbedtls_ctr_drbg_seed_entropy_len)(&c,read_fixture,&f,ctr_nonce,sizeof(ctr_nonce),32));
        } else {
            CALL(mbedtls_ctr_drbg_set_entropy_len)(&c,32);
            OK(CALL(mbedtls_ctr_drbg_seed)(&c,read_fixture,&f,ctr_nonce,sizeof(ctr_nonce)));
        }
        OK(CALL(mbedtls_ctr_drbg_random)(&c,output[i],sizeof(ctr_result)));
        OK(CALL(mbedtls_ctr_drbg_reseed)(&c,NULL,0));
        OK(CALL(mbedtls_ctr_drbg_random)(&c,output[i],sizeof(ctr_result)));
        EXPECT(!f.left && !memcmp(output[i],ctr_result,sizeof(ctr_result)));

        if (i) CALL(mbedtls_ctr_drbg_update)(&c,label,sizeof(label)-1);
        else OK(CALL(mbedtls_ctr_drbg_update_ret)(&c,label,sizeof(label)-1));
        OK(CALL(mbedtls_ctr_drbg_random_with_add)(&c,output[i],sizeof(output[i]),ctr_nonce,sizeof(ctr_nonce)));
        CALL(mbedtls_ctr_drbg_free)(&c);
    }
    EXPECT(!memcmp(output[0],output[1],sizeof(output[0])));
    return 0;
}

static int check_hmac(void)
{
    /* Match the digest selected in the upstream self-test. */
    const mbedtls_md_info_t *md=mbedtls_md_info_from_type(MBEDTLS_MD_SHA1);
    EXPECT(md);
    mbedtls_hmac_drbg_context c;
    fixture f={hmac_entropy,sizeof(hmac_entropy)};
    byte buf[sizeof(hmac_result)];
    CALL(mbedtls_hmac_drbg_init)(&c);
    OK(CALL(mbedtls_hmac_drbg_seed)(&c,md,read_fixture,&f,NULL,0));
    OK(CALL(mbedtls_hmac_drbg_reseed)(&c,NULL,0));
    OK(CALL(mbedtls_hmac_drbg_random)(&c,buf,sizeof(buf)));
    OK(CALL(mbedtls_hmac_drbg_random)(&c,buf,sizeof(buf)));
    EXPECT(!f.left && !memcmp(buf,hmac_result,sizeof(buf)));
    CALL(mbedtls_hmac_drbg_free)(&c);

    /* Exercise the buffer-based API independently of the reseeding API. */
    byte output[2][37];
    for (int i=0;i<2;i++) {
        CALL(mbedtls_hmac_drbg_init)(&c);
        OK(CALL(mbedtls_hmac_drbg_seed_buf)(&c,md,hmac_entropy,sizeof(hmac_entropy)));
        if (i) CALL(mbedtls_hmac_drbg_update)(&c,label,sizeof(label)-1);
        else OK(CALL(mbedtls_hmac_drbg_update_ret)(&c,label,sizeof(label)-1));
        OK(CALL(mbedtls_hmac_drbg_random_with_add)(&c,output[i],sizeof(output[i]),ctr_nonce,sizeof(ctr_nonce)));
        CALL(mbedtls_hmac_drbg_free)(&c);
    }
    EXPECT(!memcmp(output[0],output[1],sizeof(output[0])));
    return 0;
}

/* Check reseeding through the public entropy callback. Count calls only,
   without inspecting generated bytes, internal state or entropy contents. */
static unsigned requests;
static int guest_entropy(void *ctx,byte *buf,size_t len)
{
    ++requests;
    return mbedtls_entropy_func(ctx,buf,len);
}

static int check_guest(mbedtls_entropy_context *e,mbedtls_ctr_drbg_context *ctr,
                       mbedtls_hmac_drbg_context *hmac)
{
    const mbedtls_md_info_t *md=mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    EXPECT(md);
    byte buf[32];
    OK(CALL(mbedtls_ctr_drbg_seed)(ctr,guest_entropy,e,label,sizeof(label)-1));
    EXPECT(requests);
    CALL(mbedtls_ctr_drbg_set_reseed_interval)(ctr,1);
    requests=0;
    OK(CALL(mbedtls_ctr_drbg_random)(ctr,buf,sizeof(buf)));
    EXPECT(!requests);
    OK(CALL(mbedtls_ctr_drbg_random_with_add)(ctr,buf,sizeof(buf),label,sizeof(label)-1));
    EXPECT(requests==1);
    CALL(mbedtls_ctr_drbg_set_prediction_resistance)(ctr,MBEDTLS_CTR_DRBG_PR_ON);
    OK(CALL(mbedtls_ctr_drbg_random)(ctr,buf,sizeof(buf)));
    EXPECT(requests==2);

    requests=0;
    CALL(mbedtls_hmac_drbg_set_entropy_len)(hmac,32);
    OK(CALL(mbedtls_hmac_drbg_seed)(hmac,md,guest_entropy,e,label,sizeof(label)-1));
    EXPECT(requests);
    CALL(mbedtls_hmac_drbg_set_reseed_interval)(hmac,1);
    requests=0;
    OK(CALL(mbedtls_hmac_drbg_random)(hmac,buf,sizeof(buf)));
    EXPECT(!requests);
    OK(CALL(mbedtls_hmac_drbg_random_with_add)(hmac,buf,sizeof(buf),label,sizeof(label)-1));
    EXPECT(requests==1);
    CALL(mbedtls_hmac_drbg_set_prediction_resistance)(hmac,MBEDTLS_HMAC_DRBG_PR_ON);
    OK(CALL(mbedtls_hmac_drbg_random)(hmac,buf,sizeof(buf)));
    EXPECT(requests==2);
    mbedtls_platform_zeroize(buf,sizeof(buf));
    return 0;
}

int main(void)
{
    OK(check_ctr());
    OK(check_hmac());
    puts("DRBG upstream fixtures and update interfaces OK");
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr;
    mbedtls_hmac_drbg_context hmac;
    mbedtls_entropy_init(&entropy);
    CALL(mbedtls_ctr_drbg_init)(&ctr);
    CALL(mbedtls_hmac_drbg_init)(&hmac);
    int status=check_guest(&entropy,&ctr,&hmac);
    CALL(mbedtls_hmac_drbg_free)(&hmac);
    CALL(mbedtls_ctr_drbg_free)(&ctr);
    mbedtls_entropy_free(&entropy);
    if (!status) puts("DRBG guest entropy callbacks OK");
    return status;
}
