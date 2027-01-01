#include "trace.h"
/* In-memory interoperability check with a fresh disposable SDK fixture.
   Only function names and test status are sent to the batch runner. */
#include <string.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/ecdsa.h>
#include <mbedtls/pk.h>
#include <mbedtls/platform_util.h>
#include <mbedtls/sha256.h>

#define CHECK(x) do { if (!(x)) { printf("SDK signature line %d\n",__LINE__); return 1; } } while (0)
#define OK(x) CHECK((x)==0)

static mbedtls_ctr_drbg_context rng;
static mbedtls_entropy_context entropy;
static mbedtls_ecdsa_context original,reader;
static mbedtls_pk_context der,pem,public_part;
static mbedtls_mpi r,s;
static unsigned char scratch[1024];

static int roundtrip(void)
{
    static const unsigned char text[]="K64 offline SDK signature fixture";
    unsigned char digest[32],sig[MBEDTLS_ECDSA_MAX_LEN];
    size_t len;
    OK(mbedtls_ctr_drbg_seed(&rng,mbedtls_entropy_func,&entropy,text,sizeof(text)-1));
    OK(mbedtls_sha256_ret(text,sizeof(text)-1,digest,0));
    OK(CALL(mbedtls_ecdsa_genkey)(&original,MBEDTLS_ECP_DP_SECP256R1,mbedtls_ctr_drbg_random,&rng));
    OK(CALL(mbedtls_ecp_check_privkey)(&original.grp,&original.d));

    /* Use the typed PK wrapper for the format conversion. Each parse
       must produce an independent context after the buffer is wiped. */
    OK(mbedtls_pk_setup(&der,mbedtls_pk_info_from_type(MBEDTLS_PK_ECKEY)));
    OK(CALL(mbedtls_ecdsa_from_keypair)(mbedtls_pk_ec(der),&original));
    OK(CALL(mbedtls_pk_write_key_pem)(&der,scratch,sizeof(scratch)));
    OK(CALL(mbedtls_pk_parse_key)(&pem,scratch,strlen((char *)scratch)+1,NULL,0));
    mbedtls_platform_zeroize(scratch,sizeof(scratch));
    mbedtls_pk_free(&der);
    mbedtls_pk_init(&der);
    int n=CALL(mbedtls_pk_write_key_der)(&pem,scratch,sizeof(scratch));
    CHECK(n>0 && n<=sizeof(scratch));
    OK(CALL(mbedtls_pk_parse_key)(&der,scratch+sizeof(scratch)-n,n,NULL,0));
    mbedtls_platform_zeroize(scratch,sizeof(scratch));
    n=mbedtls_pk_write_pubkey_der(&der,scratch,sizeof(scratch));
    CHECK(n>0 && n<=sizeof(scratch));
    OK(mbedtls_pk_parse_public_key(&public_part,scratch+sizeof(scratch)-n,n));
    OK(CALL(mbedtls_ecp_check_pub_priv)(mbedtls_pk_ec(public_part),&original));
    OK(CALL(mbedtls_ecdsa_from_keypair)(&reader,mbedtls_pk_ec(public_part)));

    /* Cross the two API layers in both directions. The build has the
       restartable ABI but uses synchronous calls with NULL contexts. */
    OK(CALL(mbedtls_pk_sign)(&der,MBEDTLS_MD_SHA256,digest,sizeof(digest),sig,&len,
                             mbedtls_ctr_drbg_random,&rng));
    OK(CALL(mbedtls_ecdsa_read_signature)(&reader,digest,sizeof(digest),sig,len));
    OK(CALL(mbedtls_pk_sign_restartable)(&pem,MBEDTLS_MD_SHA256,digest,sizeof(digest),sig,&len,
                                         mbedtls_ctr_drbg_random,&rng,NULL));
    OK(CALL(mbedtls_ecdsa_read_signature_restartable)(&reader,digest,sizeof(digest),sig,len,NULL));
    OK(CALL(mbedtls_ecdsa_write_signature)(&original,MBEDTLS_MD_SHA256,digest,sizeof(digest),
                                           sig,&len,mbedtls_ctr_drbg_random,&rng));
    OK(mbedtls_pk_verify(&public_part,MBEDTLS_MD_SHA256,digest,sizeof(digest),sig,len));
    OK(CALL(mbedtls_ecdsa_write_signature_restartable)(&original,MBEDTLS_MD_SHA256,digest,
                           sizeof(digest),sig,&len,mbedtls_ctr_drbg_random,&rng,NULL));
    OK(mbedtls_pk_verify(&public_part,MBEDTLS_MD_SHA256,digest,sizeof(digest),sig,len));
    OK(CALL(mbedtls_ecdsa_write_signature_det)(&original,digest,sizeof(digest),sig,&len,MBEDTLS_MD_SHA256));
    OK(mbedtls_pk_verify(&public_part,MBEDTLS_MD_SHA256,digest,sizeof(digest),sig,len));

    OK(CALL(mbedtls_ecdsa_sign)(&original.grp,&r,&s,&original.d,digest,sizeof(digest),
                                mbedtls_ctr_drbg_random,&rng));
    OK(CALL(mbedtls_ecdsa_verify)(&reader.grp,digest,sizeof(digest),&reader.Q,&r,&s));
    OK(CALL(mbedtls_ecdsa_sign_det)(&original.grp,&r,&s,&original.d,digest,sizeof(digest),MBEDTLS_MD_SHA256));
    OK(CALL(mbedtls_ecdsa_verify)(&reader.grp,digest,sizeof(digest),&reader.Q,&r,&s));
    OK(CALL(mbedtls_ecdsa_sign_det_ext)(&original.grp,&r,&s,&original.d,digest,sizeof(digest),
                                        MBEDTLS_MD_SHA256,mbedtls_ctr_drbg_random,&rng));
    OK(CALL(mbedtls_ecdsa_verify)(&reader.grp,digest,sizeof(digest),&reader.Q,&r,&s));
    return 0;
}

int main(void)
{
    mbedtls_ctr_drbg_init(&rng);
    mbedtls_entropy_init(&entropy);
    mbedtls_pk_init(&der);
    mbedtls_pk_init(&pem);
    mbedtls_pk_init(&public_part);
    mbedtls_mpi_init(&r);
    mbedtls_mpi_init(&s);
    CALL(mbedtls_ecdsa_init)(&original);
    CALL(mbedtls_ecdsa_init)(&reader);
    int result=roundtrip();
    mbedtls_platform_zeroize(scratch,sizeof(scratch));
    CALL(mbedtls_ecdsa_free)(&reader);
    CALL(mbedtls_ecdsa_free)(&original);
    mbedtls_mpi_free(&r);
    mbedtls_mpi_free(&s);
    mbedtls_pk_free(&public_part);
    mbedtls_pk_free(&pem);
    mbedtls_pk_free(&der);
    mbedtls_entropy_free(&entropy);
    mbedtls_ctr_drbg_free(&rng);
    return result;
}
