#include "trace.h"
/* In-memory SDK writer exercise. Generate fresh local test instances and
   serialize only the public certificate and request. No files or trust store. */
#include <string.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/oid.h>
#include <mbedtls/ssl.h>
#include <mbedtls/ssl_internal.h>
#include <mbedtls/x509_crt.h>
#include <mbedtls/x509_csr.h>

#define EXPECT(test) do { if (!(test)) { printf("Writer check failed at line %d\n",__LINE__); return 1; } } while (0)
#define OK(expr) do { int rc=(expr); if (rc) { printf("Writer line %d returned %d\n",__LINE__,rc); return 1; } } while (0)

typedef unsigned char byte;
enum { SEQ=MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE };
static const char subject[]="CN=guest.invalid, O=K64 SDK";
static const char issuer[]="CN=Writer test, O=K64 SDK";
static const char host[]="guest.invalid";
/* GeneralNames with one dNSName, shared by the request and certificate. */
static const byte names[]="\x30\x0f\x82\x0d" "guest.invalid";

static mbedtls_entropy_context entropy;
static mbedtls_ctr_drbg_context rng;
static mbedtls_pk_context client,writer;
static mbedtls_x509write_cert certificate;
static mbedtls_x509write_csr request;
static mbedtls_x509_crt crt[2];
static mbedtls_x509_csr csr[2];

static int generate(mbedtls_pk_context *key)
{
    const mbedtls_pk_info_t *info=mbedtls_pk_info_from_type(MBEDTLS_PK_ECKEY);
    EXPECT(info);
    OK(mbedtls_pk_setup(key,info));
    OK(CALL(mbedtls_ecp_gen_key)(MBEDTLS_ECP_DP_SECP256R1,mbedtls_pk_ec(*key),
                                 mbedtls_ctr_drbg_random,&rng));
    EXPECT(mbedtls_pk_get_bitlen(key)==256);
    return 0;
}

/* Exercise the three verification interfaces across the four readbacks,
   checking each signature once. Only compare the signed bodies bytewise. */
enum verifier { STANDARD, EXTENDED, RESTARTABLE };
static int verify(enum verifier method,mbedtls_pk_context *key,
                  const mbedtls_x509_buf *body,const mbedtls_x509_buf *sig)
{
    byte digest[32];
    OK(mbedtls_md(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),body->p,body->len,digest));
    if (method==STANDARD)
        return CALL(mbedtls_pk_verify)(key,MBEDTLS_MD_SHA256,digest,sizeof(digest),sig->p,sig->len);
    if (method==EXTENDED)
        return CALL(mbedtls_pk_verify_ext)(MBEDTLS_PK_ECDSA,NULL,key,MBEDTLS_MD_SHA256,
                                           digest,sizeof(digest),sig->p,sig->len);
    /* Use the documented synchronous form of the restartable API. */
    return CALL(mbedtls_pk_verify_restartable)(key,MBEDTLS_MD_SHA256,digest,sizeof(digest),
                                               sig->p,sig->len,NULL);
}

/* In this SDK the CSR reader intentionally skips attributes and the CRT
   reader does not expose identifier values. Read their actual DER fields. */
static int extensions(byte *p,const byte *end,int is_crt)
{
    static const byte usage[]={3,2,7,MBEDTLS_X509_KU_DIGITAL_SIGNATURE};
    static const byte type[]={3,2,6,MBEDTLS_X509_NS_CERT_TYPE_SSL_SERVER};
    enum { USAGE=1, TYPE=2, NAMES=4, BASIC=8, SUBJECT=16, AUTHORITY=32 };
    const byte *subject_id=NULL,*authority_id=NULL;
    int seen=0;
    size_t n;
    OK(mbedtls_asn1_get_tag(&p,end,&n,SEQ));
    EXPECT(p+n==end);
    while (p<end) {
        OK(mbedtls_asn1_get_tag(&p,end,&n,SEQ));
        const byte *next=p+n;
        mbedtls_asn1_buf oid={0};
        OK(mbedtls_asn1_get_tag(&p,next,&oid.len,MBEDTLS_ASN1_OID));
        oid.p=p;
        p+=oid.len;
        int critical=0,bit;
        if (p<next && *p==MBEDTLS_ASN1_BOOLEAN)
            OK(mbedtls_asn1_get_bool(&p,next,&critical));
        OK(mbedtls_asn1_get_tag(&p,next,&n,MBEDTLS_ASN1_OCTET_STRING));
        EXPECT(p+n==next);
        if (!MBEDTLS_OID_CMP(MBEDTLS_OID_KEY_USAGE,&oid)) {
            bit=USAGE;
            EXPECT(n==sizeof(usage) && !memcmp(p,usage,n));
        } else if (!MBEDTLS_OID_CMP(MBEDTLS_OID_NS_CERT_TYPE,&oid)) {
            bit=TYPE;
            EXPECT(n==sizeof(type) && !memcmp(p,type,n));
        } else if (!MBEDTLS_OID_CMP(MBEDTLS_OID_SUBJECT_ALT_NAME,&oid)) {
            bit=NAMES;
            EXPECT(n==sizeof(names)-1 && !memcmp(p,names,n));
        } else if (!MBEDTLS_OID_CMP(MBEDTLS_OID_BASIC_CONSTRAINTS,&oid)) {
            bit=BASIC;
            EXPECT(n==2 && p[0]==SEQ && !p[1]);
        } else if (!MBEDTLS_OID_CMP(MBEDTLS_OID_SUBJECT_KEY_IDENTIFIER,&oid)) {
            bit=SUBJECT;
            EXPECT(n==22 && p[0]==MBEDTLS_ASN1_OCTET_STRING && p[1]==20);
            subject_id=p+2;
        } else {
            bit=AUTHORITY;
            EXPECT(!MBEDTLS_OID_CMP(MBEDTLS_OID_AUTHORITY_KEY_IDENTIFIER,&oid));
            EXPECT(n==24 && p[0]==SEQ && p[1]==22 && p[2]==0x80 && p[3]==20);
            authority_id=p+4;
        }
        EXPECT(!!critical==(is_crt && bit==USAGE));
        EXPECT(!(seen&bit));
        seen|=bit;
        p+=n;
    }
    int expected=USAGE|TYPE|NAMES;
    if (is_crt) {
        expected|=BASIC|SUBJECT|AUTHORITY;
        EXPECT(subject_id && authority_id && memcmp(subject_id,authority_id,20));
    }
    EXPECT(seen==expected);
    return 0;
}

static int check_request(mbedtls_x509_csr *r)
{
    char text[128];
    EXPECT(r->version==1 && r->sig_md==MBEDTLS_MD_SHA256 && r->sig_pk==MBEDTLS_PK_ECDSA);
    EXPECT(mbedtls_x509_dn_gets(text,sizeof(text),&r->subject)>0 && !strcmp(text,subject));
    OK(verify(r==csr ? STANDARD : EXTENDED,&r->pk,&r->cri,&r->sig));

    /* Skip the SubjectPublicKeyInfo and read the extensionRequest attribute. */
    byte *p=r->subject_raw.p+r->subject_raw.len;
    const byte *end=r->cri.p+r->cri.len;
    size_t n;
    OK(mbedtls_asn1_get_tag(&p,end,&n,SEQ));
    p+=n;
    OK(mbedtls_asn1_get_tag(&p,end,&n,MBEDTLS_ASN1_CONSTRUCTED|MBEDTLS_ASN1_CONTEXT_SPECIFIC));
    EXPECT(p+n==end);
    OK(mbedtls_asn1_get_tag(&p,end,&n,SEQ));
    EXPECT(p+n==end);
    OK(mbedtls_asn1_get_tag(&p,end,&n,MBEDTLS_ASN1_OID));
    EXPECT(n==MBEDTLS_OID_SIZE(MBEDTLS_OID_PKCS9_CSR_EXT_REQ));
    EXPECT(!memcmp(p,MBEDTLS_OID_PKCS9_CSR_EXT_REQ,n));
    p+=n;
    OK(mbedtls_asn1_get_tag(&p,end,&n,MBEDTLS_ASN1_CONSTRUCTED|MBEDTLS_ASN1_SET));
    EXPECT(p+n==end);
    return extensions(p,end,0);
}

static int write_request(void)
{
    byte der[2048],pem[2048];
    CALL(mbedtls_x509write_csr_set_key)(&request,&client);
    CALL(mbedtls_x509write_csr_set_md_alg)(&request,MBEDTLS_MD_SHA256);
    OK(CALL(mbedtls_x509write_csr_set_subject_name)(&request,subject));
    OK(CALL(mbedtls_x509write_csr_set_key_usage)(&request,MBEDTLS_X509_KU_DIGITAL_SIGNATURE));
    OK(CALL(mbedtls_x509write_csr_set_ns_cert_type)(&request,MBEDTLS_X509_NS_CERT_TYPE_SSL_SERVER));
    OK(CALL(mbedtls_x509write_csr_set_extension)(&request,MBEDTLS_OID_SUBJECT_ALT_NAME,
              MBEDTLS_OID_SIZE(MBEDTLS_OID_SUBJECT_ALT_NAME),names,sizeof(names)-1));
    int n=CALL(mbedtls_x509write_csr_der)(&request,der,sizeof(der),mbedtls_ctr_drbg_random,&rng);
    EXPECT(n>0 && n<=sizeof(der));
    OK(mbedtls_x509_csr_parse_der(&csr[0],der+sizeof(der)-n,n));
    OK(CALL(mbedtls_x509write_csr_pem)(&request,pem,sizeof(pem),mbedtls_ctr_drbg_random,&rng));
    EXPECT(strstr((char *)pem,"-----BEGIN CERTIFICATE REQUEST-----")==(char *)pem);
    OK(mbedtls_x509_csr_parse(&csr[1],pem,strlen((char *)pem)+1));
    OK(check_request(&csr[0]));
    OK(check_request(&csr[1]));
    EXPECT(csr[0].cri.len==csr[1].cri.len && !memcmp(csr[0].cri.p,csr[1].cri.p,csr[0].cri.len));
    OK(CALL(mbedtls_pk_check_pair)(&csr[0].pk,&client));
    return 0;
}

static int check_certificate(mbedtls_x509_crt *c)
{
    char text[128];
    EXPECT(c->version==3 && c->sig_md==MBEDTLS_MD_SHA256 && c->sig_pk==MBEDTLS_PK_ECDSA);
    EXPECT(c->serial.len==2 && c->serial.p[0]==0x12 && c->serial.p[1]==0x34);
    EXPECT(mbedtls_x509_dn_gets(text,sizeof(text),&c->issuer)>0 && !strcmp(text,issuer));
    EXPECT(mbedtls_x509_dn_gets(text,sizeof(text),&c->subject)>0 && !strcmp(text,subject));
    EXPECT(c->subject_raw.len==csr[0].subject_raw.len);
    EXPECT(!memcmp(c->subject_raw.p,csr[0].subject_raw.p,c->subject_raw.len));
    EXPECT(c->valid_from.year==2049 && c->valid_from.mon==12 && c->valid_from.day==31);
    EXPECT(c->valid_from.hour==23 && c->valid_from.min==59 && c->valid_from.sec==58);
    EXPECT(c->valid_to.year==2050 && c->valid_to.mon==1 && c->valid_to.day==2);
    EXPECT(c->valid_to.hour==3 && c->valid_to.min==4 && c->valid_to.sec==5);
    EXPECT(!c->ca_istrue && (c->ext_types&MBEDTLS_X509_EXT_BASIC_CONSTRAINTS));
    EXPECT(c->ns_cert_type==MBEDTLS_X509_NS_CERT_TYPE_SSL_SERVER);
    EXPECT(c->key_usage==MBEDTLS_X509_KU_DIGITAL_SIGNATURE);
    EXPECT(!c->subject_alt_names.next && c->subject_alt_names.buf.len==sizeof(host)-1);
    EXPECT(!memcmp(c->subject_alt_names.buf.p,host,sizeof(host)-1));
    OK(extensions(c->v3_ext.p,c->v3_ext.p+c->v3_ext.len,1));
    return verify(RESTARTABLE,&writer,&c->tbs,&c->sig);
}

static int write_certificate(void)
{
    byte der[2048],pem[2048];
    mbedtls_mpi serial;
    mbedtls_mpi_init(&serial);
    OK(mbedtls_mpi_lset(&serial,0x1234));
    CALL(mbedtls_x509write_crt_set_version)(&certificate,MBEDTLS_X509_CRT_VERSION_3);
    OK(CALL(mbedtls_x509write_crt_set_serial)(&certificate,&serial));
    mbedtls_mpi_free(&serial);
    /* Exercise both UTCTime and GeneralizedTime without reading the clock. */
    OK(CALL(mbedtls_x509write_crt_set_validity)(&certificate,"20491231235958","20500102030405"));
    OK(CALL(mbedtls_x509write_crt_set_subject_name)(&certificate,subject));
    OK(CALL(mbedtls_x509write_crt_set_issuer_name)(&certificate,issuer));
    CALL(mbedtls_x509write_crt_set_subject_key)(&certificate,&csr[0].pk);
    CALL(mbedtls_x509write_crt_set_issuer_key)(&certificate,&writer);
    CALL(mbedtls_x509write_crt_set_md_alg)(&certificate,MBEDTLS_MD_SHA256);
    OK(CALL(mbedtls_x509write_crt_set_basic_constraints)(&certificate,0,-1));
    OK(CALL(mbedtls_x509write_crt_set_key_usage)(&certificate,MBEDTLS_X509_KU_DIGITAL_SIGNATURE));
    OK(CALL(mbedtls_x509write_crt_set_ns_cert_type)(&certificate,MBEDTLS_X509_NS_CERT_TYPE_SSL_SERVER));
    OK(CALL(mbedtls_x509write_crt_set_subject_key_identifier)(&certificate));
    OK(CALL(mbedtls_x509write_crt_set_authority_key_identifier)(&certificate));
    OK(CALL(mbedtls_x509write_crt_set_extension)(&certificate,MBEDTLS_OID_SUBJECT_ALT_NAME,
              MBEDTLS_OID_SIZE(MBEDTLS_OID_SUBJECT_ALT_NAME),0,names,sizeof(names)-1));
    int n=CALL(mbedtls_x509write_crt_der)(&certificate,der,sizeof(der),mbedtls_ctr_drbg_random,&rng);
    EXPECT(n>0 && n<=sizeof(der));
    OK(mbedtls_x509_crt_parse_der(&crt[0],der+sizeof(der)-n,n));
    OK(CALL(mbedtls_x509write_crt_pem)(&certificate,pem,sizeof(pem),mbedtls_ctr_drbg_random,&rng));
    EXPECT(strstr((char *)pem,"-----BEGIN CERTIFICATE-----")==(char *)pem);
    OK(mbedtls_x509_crt_parse(&crt[1],pem,strlen((char *)pem)+1));
    OK(check_certificate(&crt[0]));
    OK(check_certificate(&crt[1]));
    EXPECT(crt[0].tbs.len==crt[1].tbs.len && !memcmp(crt[0].tbs.p,crt[1].tbs.p,crt[0].tbs.len));
    OK(CALL(mbedtls_pk_check_pair)(&crt[0].pk,&client));
    return 0;
}

static int run(void)
{
    static const byte label[]="K64 SDK local writer";
    OK(mbedtls_ctr_drbg_seed(&rng,mbedtls_entropy_func,&entropy,label,sizeof(label)-1));
    OK(generate(&client));
    OK(generate(&writer));
    OK(write_request());
    OK(write_certificate());
    /* Both encodings must register the same newly generated local identity. */
    mbedtls_ssl_config conf;
    mbedtls_ssl_config_init(&conf);
    for (int i=0;i<2;i++)
        OK(CALL(mbedtls_ssl_conf_own_cert)(&conf,&crt[i],&client));
    mbedtls_ssl_key_cert *pair=conf.key_cert;
    for (int i=0;i<2;i++) {
        EXPECT(pair && pair->cert==&crt[i] && pair->key==&client);
        pair=pair->next;
    }
    EXPECT(!pair);
    mbedtls_ssl_config_free(&conf);
    return 0;
}

int main(void)
{
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&rng);
    mbedtls_pk_init(&client);
    mbedtls_pk_init(&writer);
    for (int i=0;i<2;i++) {
        mbedtls_x509_crt_init(&crt[i]);
        mbedtls_x509_csr_init(&csr[i]);
    }
    CALL(mbedtls_x509write_csr_init)(&request);
    CALL(mbedtls_x509write_crt_init)(&certificate);
    int result=run();
    CALL(mbedtls_x509write_crt_free)(&certificate);
    CALL(mbedtls_x509write_csr_free)(&request);
    for (int i=0;i<2;i++) {
        mbedtls_x509_crt_free(&crt[i]);
        mbedtls_x509_csr_free(&csr[i]);
    }
    mbedtls_pk_free(&client);
    mbedtls_pk_free(&writer);
    mbedtls_ctr_drbg_free(&rng);
    mbedtls_entropy_free(&entropy);
    EXPECT(!certificate.subject && !certificate.issuer && !certificate.extensions);
    EXPECT(!request.subject && !request.extensions);
    if (!result) puts("X.509 certificate and request writers OK");
    return result;
}
