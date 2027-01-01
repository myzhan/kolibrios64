/* Offline SDK interoperability. Both endpoints are disposable local
   contexts. No test key material is written to the disk or trace. */
#include "trace.h"
#include <string.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/ecdh.h>
#include <mbedtls/hkdf.h>
#include <mbedtls/platform_util.h>

#define CHECK(x) do { if (!(x)) { printf("SDK agreement line %d\n",__LINE__); return 1; } } while (0)
#define OK(x) CHECK((x)==0)
#define RANDOM mbedtls_ctr_drbg_random,&rng
#define GROUP MBEDTLS_ECP_DP_SECP256R1

static mbedtls_entropy_context entropy;
static mbedtls_ctr_drbg_context rng;
static mbedtls_ecdh_context server,client,imported;
static mbedtls_ecp_keypair local,peer;
static mbedtls_mpi shared;
static unsigned char first[32],second[32];

/* RFC 5869, appendix A.1, with the installed SHA-256 implementation. */
static int hkdf(void)
{
    static const unsigned char expected[42]={
        0x3c,0xb2,0x5f,0x25,0xfa,0xac,0xd5,0x7a,0x90,0x43,0x4f,0x64,0xd0,0x36,
        0x2f,0x2a,0x2d,0x2d,0x0a,0x90,0xcf,0x1a,0x5a,0x4c,0x5d,0xb0,0x2d,0x56,
        0xec,0xc4,0xc5,0xbf,0x34,0x00,0x72,0x08,0xd5,0xb8,0x87,0x18,0x58,0x65
    };
    unsigned char input[22],salt[13],info[10],prk[32],out[42];
    const mbedtls_md_info_t *md=mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    CHECK(md!=NULL);
    memset(input,0x0b,sizeof(input));
    for(int i=0;i<13;i++) salt[i]=i;
    for(int i=0;i<10;i++) info[i]=0xf0+i;
    OK(CALL(mbedtls_hkdf)(md,salt,sizeof(salt),input,sizeof(input),info,sizeof(info),out,sizeof(out)));
    CHECK(!memcmp(out,expected,sizeof(out)));
    memset(out,0,sizeof(out));
    OK(CALL(mbedtls_hkdf_extract)(md,salt,sizeof(salt),input,sizeof(input),prk));
    OK(CALL(mbedtls_hkdf_expand)(md,prk,sizeof(prk),info,sizeof(info),out,sizeof(out)));
    CHECK(!memcmp(out,expected,sizeof(out)));
    return 0;
}

static int agreement(void)
{
    static const unsigned char label[]="K64 SDK offline agreement";
    unsigned char message[160];
    const unsigned char *cursor=message;
    size_t size,a,b;
    OK(mbedtls_ctr_drbg_seed(&rng,mbedtls_entropy_func,&entropy,label,sizeof(label)-1));
    OK(CALL(mbedtls_ecdh_setup)(&server,GROUP));
    OK(CALL(mbedtls_ecdh_make_params)(&server,&size,message,sizeof(message),RANDOM));
    CHECK(size && size<=sizeof(message));
    OK(CALL(mbedtls_ecdh_read_params)(&client,&cursor,message+size));
    CHECK(cursor==message+size);
    OK(CALL(mbedtls_ecdh_make_public)(&client,&size,message,sizeof(message),RANDOM));
    CHECK(size && size<=sizeof(message));
    OK(CALL(mbedtls_ecdh_read_public)(&server,message,size));
    OK(CALL(mbedtls_ecdh_calc_secret)(&client,&a,first,sizeof(first),RANDOM));
    OK(CALL(mbedtls_ecdh_calc_secret)(&server,&b,second,sizeof(second),RANDOM));
    CHECK(a==sizeof(first) && b==a && !memcmp(first,second,a));

    /* Check that importing an SDK key pair and the peer's public part
       interoperates with a separate endpoint using the typed group API. */
    OK(mbedtls_ecp_group_load(&local.grp,GROUP));
    OK(mbedtls_ecp_group_load(&peer.grp,GROUP));
    OK(CALL(mbedtls_ecp_gen_keypair)(&local.grp,&local.d,&local.Q,RANDOM));
    OK(CALL(mbedtls_ecdh_gen_public)(&peer.grp,&peer.d,&peer.Q,RANDOM));
    OK(CALL(mbedtls_ecdh_get_params)(&imported,&local,MBEDTLS_ECDH_OURS));
    OK(CALL(mbedtls_ecdh_get_params)(&imported,&peer,MBEDTLS_ECDH_THEIRS));
    OK(CALL(mbedtls_ecdh_calc_secret)(&imported,&a,first,sizeof(first),RANDOM));
    OK(CALL(mbedtls_ecdh_compute_shared)(&peer.grp,&shared,&local.Q,&peer.d,RANDOM));
    OK(mbedtls_mpi_write_binary(&shared,second,sizeof(second)));
    CHECK(a==sizeof(first) && !memcmp(first,second,a));
    return 0;
}

int main(void)
{
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&rng);
    mbedtls_ecdh_init(&server);
    mbedtls_ecdh_init(&client);
    mbedtls_ecdh_init(&imported);
    mbedtls_ecp_keypair_init(&local);
    mbedtls_ecp_keypair_init(&peer);
    mbedtls_mpi_init(&shared);
    int rc=hkdf() || agreement();
    mbedtls_platform_zeroize(first,sizeof(first));
    mbedtls_platform_zeroize(second,sizeof(second));
    mbedtls_mpi_free(&shared);
    mbedtls_ecp_keypair_free(&peer);
    mbedtls_ecp_keypair_free(&local);
    mbedtls_ecdh_free(&imported);
    mbedtls_ecdh_free(&client);
    mbedtls_ecdh_free(&server);
    mbedtls_ctr_drbg_free(&rng);
    mbedtls_entropy_free(&entropy);
    return rc;
}
