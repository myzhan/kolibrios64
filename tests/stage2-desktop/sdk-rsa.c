#include "trace.h"
/* Offline interoperation of the SDK's generic PK and RSA interfaces.
   Only public components cross the client boundary. Both PK handles
   and the fresh local key are released before this process exits. */
#include <string.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/md.h>
#include <mbedtls/pk.h>
#include <mbedtls/rsa.h>

#define EXPECT(test) do { if (!(test)) { printf("RSA check failed at %d\n",__LINE__); return 1; } } while (0)
#define OK(call) do { int rc=(call); if (rc) { printf("RSA line %d returned %d\n",__LINE__,rc); return 1; } } while (0)
#define RANDOM mbedtls_ctr_drbg_random,&rng
#define HASH MBEDTLS_MD_SHA256,sizeof(digest),digest

static mbedtls_entropy_context entropy;
static mbedtls_ctr_drbg_context rng;
static mbedtls_pk_context owner, recipient;
static mbedtls_rsa_context imported, copy;
static mbedtls_mpi modulus, exponent;

static int exercise(void)
{
    static const unsigned char tag[]="KolibriOS64 SDK RSA interop";
    static const unsigned char message[]={0, 42, 0, 255, 128, 1};
    unsigned char n[256], e[3], encrypted[256], plain[256], digest[32], signature[256];
    const mbedtls_pk_info_t *info=mbedtls_pk_info_from_type(MBEDTLS_PK_RSA);
    size_t len;
    EXPECT(info);
    OK(mbedtls_ctr_drbg_seed(&rng,mbedtls_entropy_func,&entropy,tag,sizeof(tag)-1));
    OK(mbedtls_pk_setup(&owner,info));
    OK(mbedtls_pk_setup(&recipient,info));
    mbedtls_rsa_context *local=mbedtls_pk_rsa(owner), *peer=mbedtls_pk_rsa(recipient);
    CALL(mbedtls_rsa_set_padding)(local,MBEDTLS_RSA_PKCS_V21,MBEDTLS_MD_SHA256);
    OK(CALL(mbedtls_rsa_gen_key)(local,RANDOM,2048,65537));
    EXPECT(CALL(mbedtls_rsa_get_len)(local)==sizeof(n));
    OK(CALL(mbedtls_rsa_check_privkey)(local));

    /* Encode a public key as MPI values and then as big-endian octets.
       Use the resulting independent contexts from both sides of the API. */
    OK(CALL(mbedtls_rsa_export)(local,&modulus,NULL,NULL,NULL,&exponent));
    OK(CALL(mbedtls_rsa_import)(&imported,&modulus,NULL,NULL,NULL,&exponent));
    OK(CALL(mbedtls_rsa_complete)(&imported));
    OK(CALL(mbedtls_rsa_check_pubkey)(&imported));
    OK(CALL(mbedtls_rsa_copy)(&copy,&imported));
    OK(CALL(mbedtls_rsa_export_raw)(&copy,n,sizeof(n),NULL,0,NULL,0,NULL,0,e,sizeof(e)));
    EXPECT(e[0]==1 && e[1]==0 && e[2]==1);
    CALL(mbedtls_rsa_set_padding)(peer,MBEDTLS_RSA_PKCS_V21,MBEDTLS_MD_SHA256);
    OK(CALL(mbedtls_rsa_import_raw)(peer,n,sizeof(n),NULL,0,NULL,0,NULL,0,e,sizeof(e)));
    OK(CALL(mbedtls_rsa_complete)(peer));
    OK(CALL(mbedtls_rsa_check_pub_priv)(peer,local));

    OK(CALL(mbedtls_pk_encrypt)(&recipient,message,sizeof(message),encrypted,&len,sizeof(encrypted),RANDOM));
    EXPECT(len==sizeof(encrypted));
    OK(CALL(mbedtls_rsa_rsaes_oaep_decrypt)(local,RANDOM,MBEDTLS_RSA_PRIVATE,NULL,0,
                                            &len,encrypted,plain,sizeof(plain)));
    EXPECT(len==sizeof(message) && !memcmp(message,plain,len));
    memset(plain,0,sizeof(plain));
    OK(CALL(mbedtls_rsa_rsaes_oaep_encrypt)(&copy,RANDOM,MBEDTLS_RSA_PUBLIC,NULL,0,
                                            sizeof(message),message,encrypted));
    OK(CALL(mbedtls_pk_decrypt)(&owner,encrypted,sizeof(encrypted),plain,&len,sizeof(plain),RANDOM));
    EXPECT(len==sizeof(message) && !memcmp(message,plain,len));
    memset(plain,0,sizeof(plain));
    OK(CALL(mbedtls_rsa_pkcs1_encrypt)(&imported,RANDOM,MBEDTLS_RSA_PUBLIC,sizeof(message),message,encrypted));
    OK(CALL(mbedtls_rsa_pkcs1_decrypt)(local,RANDOM,MBEDTLS_RSA_PRIVATE,&len,encrypted,plain,sizeof(plain)));
    EXPECT(len==sizeof(message) && !memcmp(message,plain,len));

    OK(mbedtls_md(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),message,sizeof(message),digest));
    OK(CALL(mbedtls_rsa_pkcs1_sign)(local,RANDOM,MBEDTLS_RSA_PRIVATE,HASH,signature));
    OK(CALL(mbedtls_rsa_rsassa_pss_verify)(peer,NULL,NULL,MBEDTLS_RSA_PUBLIC,HASH,signature));
    OK(CALL(mbedtls_rsa_rsassa_pss_sign)(local,RANDOM,MBEDTLS_RSA_PRIVATE,HASH,signature));
    OK(CALL(mbedtls_rsa_rsassa_pss_verify_ext)(&copy,NULL,NULL,MBEDTLS_RSA_PUBLIC,HASH,
                                               MBEDTLS_MD_SHA256,32,signature));
    OK(CALL(mbedtls_rsa_pkcs1_verify)(&imported,NULL,NULL,MBEDTLS_RSA_PUBLIC,HASH,signature));
    return 0;
}

int main(void)
{
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&rng);
    mbedtls_mpi_init(&modulus);
    mbedtls_mpi_init(&exponent);
    mbedtls_pk_init(&owner);
    mbedtls_pk_init(&recipient);
    CALL(mbedtls_rsa_init)(&imported,MBEDTLS_RSA_PKCS_V21,MBEDTLS_MD_SHA256);
    CALL(mbedtls_rsa_init)(&copy,MBEDTLS_RSA_PKCS_V21,MBEDTLS_MD_SHA256);
    int result=exercise();
    CALL(mbedtls_rsa_free)(&copy);
    CALL(mbedtls_rsa_free)(&imported);
    mbedtls_pk_free(&recipient);
    mbedtls_pk_free(&owner);
    mbedtls_mpi_free(&exponent);
    mbedtls_mpi_free(&modulus);
    mbedtls_ctr_drbg_free(&rng);
    mbedtls_entropy_free(&entropy);
    return result;
}
