#include "trace.h"
/* Read the public CA bundle shipped in the SDK. No files or external peers. */
#include <string.h>
#include <mbedtls/certs.h>
#include <mbedtls/ssl.h>
#include <mbedtls/oid.h>
#include <mbedtls/x509_crl.h>
#include <mbedtls/x509_crt.h>

#define EXPECT(test) do { if (!(test)) { printf("Certificate check failed at line %d\n",__LINE__); return 1; } } while (0)
#define OK(expr) do { int rc=(expr); if (rc) { printf("Certificate line %d returned %d\n",__LINE__,rc); return 1; } } while (0)

static int check_dates(const mbedtls_x509_crt *crt)
{
    const mbedtls_x509_time *a=&crt->valid_from,*b=&crt->valid_to;
    EXPECT(a->year==2019 && a->mon==2 && a->day==10);
    EXPECT(b->year==2029 && b->mon==2 && b->day==10);
    EXPECT(a->hour==14 && a->min==44 && a->sec==0);
    EXPECT(b->hour==14 && b->min==44 && b->sec==0);
    return 0;
}

static int describe(const mbedtls_x509_crt *crt,int index)
{
    const char *name=index==2 ? "C=NL, O=PolarSSL, CN=Polarssl Test EC CA"
                              : "C=NL, O=PolarSSL, CN=PolarSSL Test CA";
    const char *number=index==2 ? "C1:43:E2:7E:62:43:CC:E8" : "03";
    char subject[128],issuer[128],serial[64],info[2048],line[192];
    EXPECT(crt->version==3 && crt->ca_istrue);
    OK(check_dates(crt));
    int n=CALL(mbedtls_x509_dn_gets)(subject,sizeof(subject),&crt->subject);
    EXPECT(n==(int)strlen(name) && !strcmp(subject,name));
    n=CALL(mbedtls_x509_dn_gets)(issuer,sizeof(issuer),&crt->issuer);
    EXPECT(n==(int)strlen(name) && !strcmp(subject,issuer));
    n=CALL(mbedtls_x509_serial_gets)(serial,sizeof(serial),&crt->serial);
    EXPECT(n==(int)strlen(number) && !strcmp(serial,number));
    EXPECT(CALL(mbedtls_x509_crt_info)(info,16,"CA ",crt)==MBEDTLS_ERR_X509_BUFFER_TOO_SMALL);
    n=CALL(mbedtls_x509_crt_info)(info,sizeof(info),"CA ",crt);
    EXPECT(n>0 && n==(int)strlen(info));
    EXPECT(strstr(info,"CA cert. version     : 3\n"));
    snprintf(line,sizeof(line),"CA serial number     : %s\n",number);
    EXPECT(strstr(info,line));
    snprintf(line,sizeof(line),"CA issuer name       : %s\n",issuer);
    EXPECT(strstr(info,line));
    snprintf(line,sizeof(line),"CA subject name      : %s\n",subject);
    EXPECT(strstr(info,line));
    EXPECT(strstr(info,"CA issued  on        : 2019-02-10 14:44:00\n"));
    EXPECT(strstr(info,"CA expires on        : 2029-02-10 14:44:00\n"));
    EXPECT(strstr(info,"CA basic constraints : CA=true"));
    OK(CALL(mbedtls_x509_crt_check_key_usage)(crt,MBEDTLS_X509_KU_KEY_CERT_SIGN));
    /* These fixtures have no restrictive extendedKeyUsage extension. */
    OK(CALL(mbedtls_x509_crt_check_extended_key_usage)(crt,MBEDTLS_OID_SERVER_AUTH,
                                                      MBEDTLS_OID_SIZE(MBEDTLS_OID_SERVER_AUTH)));
    return 0;
}

/* Observe the SDK verdict without changing any verification flags. */
static int observe(void *context,mbedtls_x509_crt *crt,int depth,uint32_t *flags)
{
    unsigned *seen=context;
    if (!crt || depth<0 || !flags) return -1;
    ++*seen;
    return 0;
}

static int check_anchor(mbedtls_x509_crt *copy,mbedtls_x509_crt *bundle)
{
    /* The first SDK certificate is also a local trust anchor. Account for
       the test CA expiry without changing the clock or verification flags. */
    static const mbedtls_x509_time old={1900,1,1,0,0,0},future={9999,1,1,0,0,0};
    EXPECT(CALL(mbedtls_x509_time_is_past)(&old) && !CALL(mbedtls_x509_time_is_future)(&old));
    EXPECT(!CALL(mbedtls_x509_time_is_past)(&future) && CALL(mbedtls_x509_time_is_future)(&future));
    uint32_t flags,expected=0;
    if (CALL(mbedtls_x509_time_is_past)(&copy->valid_to)) expected=MBEDTLS_X509_BADCERT_EXPIRED;
    if (CALL(mbedtls_x509_time_is_future)(&copy->valid_from)) expected=MBEDTLS_X509_BADCERT_FUTURE;
    int status=expected ? MBEDTLS_ERR_X509_CERT_VERIFY_FAILED : 0;
    const mbedtls_x509_crt_profile *profile=&mbedtls_x509_crt_profile_default;
    const char *cn="PolarSSL Test CA";
    mbedtls_ssl_config config;
    unsigned seen=0;
    mbedtls_ssl_config_init(&config);
    CALL(mbedtls_ssl_conf_verify)(&config,observe,&seen);
    EXPECT(CALL(mbedtls_x509_crt_verify)(copy,bundle,NULL,cn,&flags,config.f_vrfy,config.p_vrfy)==status);
    mbedtls_ssl_config_free(&config);
    EXPECT(seen>0);
    EXPECT(flags==expected);
    EXPECT(CALL(mbedtls_x509_crt_verify_with_profile)(copy,bundle,NULL,profile,cn,
                                                      &flags,NULL,NULL)==status);
    EXPECT(flags==expected);
    EXPECT(CALL(mbedtls_x509_crt_verify_restartable)(copy,bundle,NULL,profile,cn,
                                                     &flags,NULL,NULL,NULL)==status);
    EXPECT(flags==expected);
    char details[256];
    int n=CALL(mbedtls_x509_crt_verify_info)(details,sizeof(details),"CA ",flags);
    EXPECT(n>=0 && (expected ? n>0 : n==0));
    n=CALL(mbedtls_x509_crt_verify_info)(details,sizeof(details),"CA ",MBEDTLS_X509_BADCERT_EXPIRED);
    EXPECT(n>0 && !strcmp(details,"CA The certificate validity has expired\n"));
    return 0;
}

static int read_bundle(mbedtls_x509_crt *bundle,mbedtls_x509_crt *copies,mbedtls_x509_crl *empty)
{
    const unsigned char *pem=(const unsigned char *)DATA(mbedtls_test_cas_pem);
    size_t len=*DATA(mbedtls_test_cas_pem_len);
    EXPECT(len==strlen((const char *)pem)+1);
    OK(CALL(mbedtls_x509_crt_parse)(bundle,pem,len));
    const mbedtls_x509_crt *crt=bundle;
    for (int i=0;i<3;i++) {
        EXPECT(crt && crt->raw.p && crt->raw.len);
        OK(CALL(mbedtls_x509_crt_parse_der)(copies,crt->raw.p,crt->raw.len));
        /* Verify the first CA before appending the other two. */
        if (!i) OK(check_anchor(copies,bundle));
        crt=crt->next;
    }
    EXPECT(!crt);
    const mbedtls_x509_crt *copy=copies;
    for (crt=bundle;crt;crt=crt->next) {
        EXPECT(copy && copy->raw.p!=crt->raw.p && copy->raw.len==crt->raw.len);
        EXPECT(!memcmp(copy->raw.p,crt->raw.p,crt->raw.len));
        EXPECT(!CALL(mbedtls_x509_crt_is_revoked)(copy,empty));
        copy=copy->next;
    }
    EXPECT(!copy);
    return 0;
}

int main(void)
{
    mbedtls_x509_crt bundle,copies;
    mbedtls_x509_crl empty;
    CALL(mbedtls_x509_crt_init)(&bundle);
    CALL(mbedtls_x509_crt_init)(&copies);
    CALL(mbedtls_x509_crl_init)(&empty);
    int result=read_bundle(&bundle,&copies,&empty);
    CALL(mbedtls_x509_crl_free)(&empty);
    CALL(mbedtls_x509_crt_free)(&bundle);
    /* DER copies must remain usable after the original PEM list is freed. */
    int index=0;
    for (const mbedtls_x509_crt *crt=&copies;!result && crt;crt=crt->next)
        result=describe(crt,index++);
    CALL(mbedtls_x509_crt_free)(&copies);
    if (!result) puts("X.509 PEM and DER certificates OK");
    return result;
}
