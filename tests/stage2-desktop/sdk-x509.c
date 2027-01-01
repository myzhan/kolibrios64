#include "trace.h"
/* Check the SDK's X.509 formatting exports with two public PEM fixtures.
   No signing, trust decisions, network connections or clock dependencies.
   Source: https://github.com/Mbed-TLS/mbedtls/tree/mbedtls-2.16.6/tests/data_files
   Public fixtures under Apache 2.0 per upstream LICENSE.
   https://github.com/Mbed-TLS/mbedtls/blob/mbedtls-2.16.6/apache-2.0.txt */
#include <string.h>
#include <mbedtls/asn1write.h>
#include <mbedtls/oid.h>
#include <mbedtls/x509_crl.h>
#include <mbedtls/x509_csr.h>

typedef unsigned char byte;
enum { SEQUENCE=MBEDTLS_ASN1_SEQUENCE | MBEDTLS_ASN1_CONSTRUCTED };

/* server1.req.sha256 */
static const byte request[]=
    "-----BEGIN CERTIFICATE REQUEST-----\n"
    "MIICgTCCAWkCAQAwPDELMAkGA1UEBhMCTkwxETAPBgNVBAoMCFBvbGFyU1NMMRow\n"
    "GAYDVQQDDBFQb2xhclNTTCBTZXJ2ZXIgMTCCASIwDQYJKoZIhvcNAQEBBQADggEP\n"
    "ADCCAQoCggEBAKkCHz1AatVVU4v9Nu6CZS4VYV6Jv7joRZDb7ogWUtPxQ1BHlhJZ\n"
    "ZIdr/SvgRvlzvt3PkuGRW+1moG+JKXlFgNCDatVBQ3dfOXwJBEeCsFc5cO2j7BUZ\n"
    "HqgzCEfBBUKp/UzDtN/dBh9NEFFAZ3MTD0D4bYElXwqxU8YwfhU5rPla7n+SnqYF\n"
    "W+cTl4W1I5LZ1CQG1QkliXUH3aYajz8JGb6tZSxk65Wb3P5BXhem2mxbacwCuhQs\n"
    "FiScStzN0PdSZ3PxLaAj/X70McotcMqJCwTbLqZPcG6ezr1YieJTWZ5uWpJl4og/\n"
    "DJQZo93l6J2VE+0p26twEtxaymsXq1KCVLECAwEAAaAAMA0GCSqGSIb3DQEBCwUA\n"
    "A4IBAQCVlSU7qeKri7E3u8JCZbCyjsGJTH9iHYyeDZ/nDLig7iKGYvyNmyzJ76Qu\n"
    "+EntSmL2OtL95Yqooc6h1AQHzoCs+SO2wPoTUs3Ypi9r7vNNVO3ZnnxVtGgqCRVA\n"
    "W+z9W4p2mHXQhgW1HkuLa5JD1SvJViyZbx9z3ie1BQ9NVKfv++ArPIv70zBtA7O3\n"
    "PZNG1JYN30Esz7RsCDRHbz6Npvu9ggUQL/U3mvQQ+Yo+xhwu1yFV+dRH7PebBeQv\n"
    "vjcD2fXDabeofK3zztIpUIyUULX0GGClM9jslgJ/ZHUlArWKpLZph0AgF1Dzts//\n"
    "M6c/sRw7gtjXmV0zq2tf2fL4+e2b\n"
    "-----END CERTIFICATE REQUEST-----\n";

/* crl-rsa-pss-sha256.pem */
static const byte revocations[]=
    "-----BEGIN X509 CRL-----\n"
    "MIICejCCATECAQEwPgYJKoZIhvcNAQEKMDGgDTALBglghkgBZQMEAgGhGjAYBgkq\n"
    "hkiG9w0BAQgwCwYJYIZIAWUDBAIBogQCAgDeMDsxCzAJBgNVBAYTAk5MMREwDwYD\n"
    "VQQKEwhQb2xhclNTTDEZMBcGA1UEAxMQUG9sYXJTU0wgVGVzdCBDQRcNMTQwMTIw\n"
    "MTM1NjE2WhcNMjQwMTE4MTM1NjE2WjAoMBICAQoXDTEzMDkyNDE2MjgzOFowEgIB\n"
    "FhcNMTQwMTIwMTM0MzA1WqBnMGUwYwYDVR0jBFwwWoAUtFrkpbPe0lL2udWmlQ/r\n"
    "PrzH/f+hP6Q9MDsxCzAJBgNVBAYTAk5MMREwDwYDVQQKEwhQb2xhclNTTDEZMBcG\n"
    "A1UEAxMQUG9sYXJTU0wgVGVzdCBDQYIBADA+BgkqhkiG9w0BAQowMaANMAsGCWCG\n"
    "SAFlAwQCAaEaMBgGCSqGSIb3DQEBCDALBglghkgBZQMEAgGiBAICAN4DggEBAEZ4\n"
    "oqp9i5eXrN6aCSTaU1j07MVTFW/U1jQAq6GseB6bEvoEXFMUHJsgAObqCK9flfEC\n"
    "FEqXqWSo33hhPU7AKKttbDLjUYRNnQAPRUnRIl1/a1+UjqgKchWWD9ityeW8ICxo\n"
    "IdATX9reYmPDLIMqTC7zuflYkvrvdEOuBORQP5mn4j8t84MSQF/p4qzaU0XxLo4X\n"
    "ckzZCcHpa45AApCDjJMd9onhFVCYsykiYrF9NQFO8TI4lQ5jv79GoufEzvhY1SPB\n"
    "r1xz4sMpfyaoPaa3SM2/nD65E5jzXell2u2VWNGKv4zAQP0E5yGel+1rklBltadb\n"
    "XLdJyyak33CLBKu+nJc=\n"
    "-----END X509 CRL-----\n";

#define EXPECT(test) do { if (!(test)) { printf("X.509 check failed at line %d\n",__LINE__); return 1; } } while (0)
#define OK(expr) do { int rc=(expr); if (rc) { printf("X.509 line %d returned %d\n",__LINE__,rc); return 1; } } while (0)

static int subject(const mbedtls_x509_csr *csr)
{
    static const char name[]="C=NL, O=PolarSSL, CN=PolarSSL Server 1";
    mbedtls_asn1_named_data *fields=NULL;
    OK(CALL(mbedtls_x509_string_to_names)(&fields,name));
    EXPECT(fields && fields->next && fields->next->next);
    byte buf[128],*end=buf+sizeof(buf),*p=end;
    int n=CALL(mbedtls_x509_write_names)(&p,buf,fields);
    mbedtls_asn1_free_named_data_list(&fields);
    EXPECT(n>0 && n==end-p && n==(int)csr->subject_raw.len);
    EXPECT(!memcmp(p,csr->subject_raw.p,n));

    size_t len;
    OK(mbedtls_asn1_get_tag(&p,end,&len,SEQUENCE));
    EXPECT(p+len==end);
    /* The parsed attributes borrow buf. A CSR container owns the list nodes. */
    mbedtls_x509_csr parsed;
    CALL(mbedtls_x509_csr_init)(&parsed);
    OK(CALL(mbedtls_x509_get_name)(&p,end,&parsed.subject));
    char text[128];
    n=mbedtls_x509_dn_gets(text,sizeof(text),&parsed.subject);
    CALL(mbedtls_x509_csr_free)(&parsed);
    EXPECT(p==end && n==(int)strlen(name) && !strcmp(text,name));
    return 0;
}

static int request_signature(const mbedtls_x509_csr *csr)
{
    /* Re-encode the existing public signature as an opaque BIT STRING. */
    byte buf[512],*end=buf+sizeof(buf),*p=end;
    int n=CALL(mbedtls_x509_write_sig)(&p,buf,(const char *)csr->sig_oid.p,
                                       csr->sig_oid.len,csr->sig.p,csr->sig.len);
    const byte *tail=csr->cri.p+csr->cri.len;
    EXPECT(n>0 && n==end-p && tail+n==csr->raw.p+csr->raw.len);
    EXPECT(!memcmp(p,tail,n));
    mbedtls_x509_buf oid={0},sig={0},params={0};
    byte *start=p;
    OK(CALL(mbedtls_x509_get_alg_null)(&p,end,&oid));
    EXPECT(!MBEDTLS_OID_CMP(MBEDTLS_OID_PKCS1_SHA256,&oid));
    byte *after_algorithm=p;
    OK(CALL(mbedtls_x509_get_sig)(&p,end,&sig));
    EXPECT(p==end && sig.tag==MBEDTLS_ASN1_BIT_STRING && sig.len==csr->sig.len);
    EXPECT(!memcmp(sig.p,csr->sig.p,sig.len));

    OK(CALL(mbedtls_x509_get_alg)(&start,end,&oid,&params));
    EXPECT(start==after_algorithm && params.tag==MBEDTLS_ASN1_NULL && !params.len);
    void *options=NULL;
    mbedtls_md_type_t md;
    mbedtls_pk_type_t pk;
    OK(CALL(mbedtls_x509_get_sig_alg)(&oid,&params,&md,&pk,&options));
    EXPECT(md==MBEDTLS_MD_SHA256 && pk==MBEDTLS_PK_RSA && !options);
    EXPECT(md==csr->sig_md && pk==csr->sig_pk);
    char text[64];
    n=CALL(mbedtls_x509_sig_alg_gets)(text,sizeof(text),&oid,pk,md,options);
    EXPECT(n==(int)strlen("RSA with SHA-256") && !strcmp(text,"RSA with SHA-256"));
    return 0;
}

static int check_request(mbedtls_x509_csr *pem,mbedtls_x509_csr *der)
{
    EXPECT(!pem->raw.p && !der->raw.p);
    OK(CALL(mbedtls_x509_csr_parse)(pem,request,sizeof(request)));
    EXPECT(pem->version==1 && pem->raw.len==645);
    OK(CALL(mbedtls_x509_csr_parse_der)(der,pem->raw.p,pem->raw.len));
    EXPECT(der->raw.p!=pem->raw.p && der->raw.len==pem->raw.len);
    EXPECT(!memcmp(der->raw.p,pem->raw.p,der->raw.len));
    char text[512],other[512],label[32];
    int n=CALL(mbedtls_x509_csr_info)(text,sizeof(text),"* ",pem);
    EXPECT(n>0 && n==(int)strlen(text));
    EXPECT(CALL(mbedtls_x509_csr_info)(other,sizeof(other),"* ",der)==n);
    EXPECT(!strcmp(text,other) && strstr(text,"* CSR version   : 1\n"));
    EXPECT(strstr(text,"* subject name  : C=NL, O=PolarSSL, CN=PolarSSL Server 1\n"));
    EXPECT(strstr(text,"* signed using  : RSA with SHA-256\n"));
    OK(CALL(mbedtls_x509_key_size_helper)(label,sizeof(label),"RSA"));
    EXPECT(!strcmp(label,"RSA key size") && strstr(text,label) && strstr(text,"2048 bits"));
    OK(subject(der));
    return request_signature(der);
}

static int entries(const mbedtls_x509_crl *crl)
{
    const mbedtls_x509_crl_entry *entry=&crl->entry;
    for (int i=0;i<2;i++) {
        EXPECT(entry && entry->raw.len);
        byte *p=entry->raw.p,*end=p+entry->raw.len;
        mbedtls_x509_buf serial={0};
        OK(CALL(mbedtls_x509_get_serial)(&p,end,&serial));
        EXPECT(serial.tag==MBEDTLS_ASN1_INTEGER && serial.len==1);
        EXPECT(serial.p[0]==(i ? 0x16 : 0x0a) && serial.p==entry->serial.p);
        mbedtls_x509_time t;
        OK(CALL(mbedtls_x509_get_time)(&p,end,&t));
        EXPECT(p==end && t.year==(i ? 2014 : 2013) && t.mon==(i ? 1 : 9));
        EXPECT(t.day==(i ? 20 : 24) && t.hour==(i ? 13 : 16));
        EXPECT(t.min==(i ? 43 : 28) && t.sec==(i ? 5 : 38));
        entry=entry->next;
    }
    EXPECT(!entry);
    return 0;
}

static int check_crl(mbedtls_x509_crl *pem,mbedtls_x509_crl *der)
{
    OK(CALL(mbedtls_x509_crl_parse)(pem,revocations,sizeof(revocations)));
    EXPECT(pem->version==2 && pem->raw.len==638 && !pem->next);
    OK(CALL(mbedtls_x509_crl_parse_der)(der,pem->raw.p,pem->raw.len));
    EXPECT(der->raw.p!=pem->raw.p && der->raw.len==pem->raw.len);
    EXPECT(!memcmp(der->raw.p,pem->raw.p,der->raw.len));
    char text[1024],other[1024];
    int n=CALL(mbedtls_x509_crl_info)(text,sizeof(text),"* ",pem);
    EXPECT(n>0 && n==(int)strlen(text));
    EXPECT(CALL(mbedtls_x509_crl_info)(other,sizeof(other),"* ",der)==n);
    EXPECT(!strcmp(text,other) && strstr(text,"* CRL version   : 2\n"));
    EXPECT(strstr(text,"* issuer name   : C=NL, O=PolarSSL, CN=PolarSSL Test CA\n"));
    EXPECT(strstr(text,"* serial number: 0A revocation date: 2013-09-24 16:28:38\n"));
    EXPECT(strstr(text,"* serial number: 16 revocation date: 2014-01-20 13:43:05\n"));
    OK(entries(der));

    /* Compare the fixture's encoded AlgorithmIdentifier with its display. */
    byte *p=der->tbs.p+der->tbs.len,*end=der->raw.p+der->raw.len;
    mbedtls_x509_buf oid={0},params={0};
    OK(CALL(mbedtls_x509_get_alg)(&p,end,&oid,&params));
    EXPECT(!MBEDTLS_OID_CMP(MBEDTLS_OID_RSASSA_PSS,&oid) && params.tag==SEQUENCE);
    mbedtls_md_type_t md,mgf;
    int salt_len;
    OK(CALL(mbedtls_x509_get_rsassa_pss_params)(&params,&md,&mgf,&salt_len));
    EXPECT(md==MBEDTLS_MD_SHA256 && mgf==MBEDTLS_MD_SHA256 && salt_len==0xde);
    EXPECT(strstr(text,"RSASSA-PSS (SHA256, MGF1-SHA256, 0xDE)"));
    return 0;
}

static int extension(void)
{
    /* BasicConstraints with an empty SEQUENCE is the default end-entity form. */
    static const byte value[]={0x30,0x00};
    static const byte expected[]={0x30,0x0c,0x06,0x03,0x55,0x1d,0x13,
                                  0x01,0x01,0xff,0x04,0x02,0x30,0x00};
    mbedtls_asn1_named_data *fields=NULL;
    OK(CALL(mbedtls_x509_set_extension)(&fields,MBEDTLS_OID_BASIC_CONSTRAINTS,
             MBEDTLS_OID_SIZE(MBEDTLS_OID_BASIC_CONSTRAINTS),1,value,sizeof(value)));
    EXPECT(fields && !fields->next);
    byte buf[64],*end=buf+sizeof(buf),*p=end;
    int n=CALL(mbedtls_x509_write_extensions)(&p,buf,fields);
    mbedtls_asn1_free_named_data_list(&fields);
    EXPECT(n==sizeof(expected) && end-p==n && !memcmp(p,expected,n));

    /* The writer emits the list contents. Wrap them in Extensions and [3]. */
    EXPECT(mbedtls_asn1_write_len(&p,buf,n)==1);
    EXPECT(mbedtls_asn1_write_tag(&p,buf,SEQUENCE)==1);
    EXPECT(mbedtls_asn1_write_len(&p,buf,n+2)==1);
    EXPECT(mbedtls_asn1_write_tag(&p,buf,0xa3)==1);
    mbedtls_x509_buf ext={0};
    OK(CALL(mbedtls_x509_get_ext)(&p,end,&ext,3));
    EXPECT(ext.tag==0xa3 && ext.len==n+2 && ext.p+2==p);
    EXPECT(end-p==n && !memcmp(p,expected,n));
    return 0;
}

int main(void)
{
    mbedtls_x509_csr a,b;
    mbedtls_x509_crl c,d;
    CALL(mbedtls_x509_csr_init)(&a);
    CALL(mbedtls_x509_csr_init)(&b);
    int rc=check_request(&a,&b);
    CALL(mbedtls_x509_csr_free)(&a);
    CALL(mbedtls_x509_csr_free)(&b);
    EXPECT(!a.raw.p && !b.raw.p && !a.raw.len && !b.raw.len);
    if (rc) return rc;
    mbedtls_x509_crl_init(&c);
    mbedtls_x509_crl_init(&d);
    rc=check_crl(&c,&d);
    mbedtls_x509_crl_free(&c);
    mbedtls_x509_crl_free(&d);
    if (rc) return rc;
    OK(extension());
    puts("X.509 request, revocation list and DER fields OK");
    return 0;
}
