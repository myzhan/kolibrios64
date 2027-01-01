/* KTCC client for the public Mbed TLS encoding and name lookup interfaces. */
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <mbedtls/asn1write.h>
#include <mbedtls/base64.h>
#include <mbedtls/oid.h>
#include <mbedtls/pem.h>
#include <mbedtls/platform.h>
#include <mbedtls/x509.h>
#include "trace.h"

#define CHECK(expr) do { if (!(expr)) { printf("ASN.1 failed line %d: %s\n", __LINE__, #expr); return 1; } } while (0)
#define SEQ (MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE)
#define RDN (MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SET)

static int integers(void)
{
    /* Exact DER bytes on each side of a sign or length transition. */
    static const struct {
        int value;
        unsigned char der[6];
    } cases[] = {
        {0,       {2, 1, 0x00}},
        {127,     {2, 1, 0x7f}},
        {128,     {2, 2, 0x00, 0x80}},
        {255,     {2, 2, 0x00, 0xff}},
        {256,     {2, 2, 0x01, 0x00}},
        {300,     {2, 2, 0x01, 0x2c}},
        {32767,   {2, 2, 0x7f, 0xff}},
        {32768,   {2, 3, 0x00, 0x80, 0x00}},
        {65537,   {2, 3, 0x01, 0x00, 0x01}},
        {8388608, {2, 4, 0x00, 0x80, 0x00, 0x00}},
        {INT_MAX, {2, 4, 0x7f, 0xff, 0xff, 0xff}}
    };
    unsigned char buf[6], *end = buf+sizeof(buf), *p;
    for (unsigned i = 0; i < sizeof(cases)/sizeof(cases[0]); ++i) {
        int n = 2 + cases[i].der[1], value = -1;
        p = end;
        CHECK(CALL(mbedtls_asn1_write_int)(&p, end-n, cases[i].value) == n);
        CHECK(p == end-n && !memcmp(p, cases[i].der, n));
        CHECK(!CALL(mbedtls_asn1_get_int)(&p, end, &value));
        CHECK(p == end && value == cases[i].value);
        CHECK(CALL(mbedtls_asn1_write_int)(&p, end-n+1, value) == MBEDTLS_ERR_ASN1_BUF_TOO_SMALL);
    }

    /* get_int accepts only nonnegative values in this version. */
    p = end;
    CHECK(CALL(mbedtls_asn1_write_int)(&p, buf, -1) == 3);
    CHECK(p == end-3 && !memcmp(p, "\x02\x01\xff", 3));
    p = end;
    CHECK(CALL(mbedtls_asn1_write_int)(&p, buf, -129) == 4);
    CHECK(p == end-4 && !memcmp(p, "\x02\x02\xff\x7f", 4));

    /* This SDK exposes generic tag I/O for ENUMERATED (universal tag 10). */
    enum { DRAFT, READY, SENT, ENUMERATED = 0x0a };
    const char status = SENT;
    size_t len;
    p = end;
    CHECK(CALL(mbedtls_asn1_write_tagged_string)(&p, buf, ENUMERATED, &status, 1) == 3);
    CHECK(!memcmp(p, "\x0a\x01\x02", 3));
    CHECK(!CALL(mbedtls_asn1_get_tag)(&p, end, &len, ENUMERATED));
    CHECK(len == 1 && p+len == end && p[0] == SENT);
    return 0;
}

static int primitives(void)
{
    unsigned char buf[320], data[256], *end = buf+sizeof(buf), *p = end;
    int value;
    size_t size;
    for (unsigned i = 0; i < sizeof(data); ++i) data[i] = i;
    CHECK(CALL(mbedtls_asn1_write_octet_string)(&p, buf, data, sizeof(data)) == 260);
    CHECK(!memcmp(p, "\x04\x82\x01\x00", 4));
    CHECK(CALL(mbedtls_asn1_write_int)(&p, buf, 200) == 4);
    CHECK(CALL(mbedtls_asn1_write_bool)(&p, buf, 1) == 3);
    CHECK(!memcmp(p, "\x01\x01\xff\x02\x02\x00\xc8", 7));
    CHECK(!CALL(mbedtls_asn1_get_bool)(&p, end, &value) && value == 1);
    CHECK(!CALL(mbedtls_asn1_get_int)(&p, end, &value) && value == 200);
    CHECK(*p++ == MBEDTLS_ASN1_OCTET_STRING);
    CHECK(!CALL(mbedtls_asn1_get_len)(&p, end, &size) && size == 256);
    CHECK(p+size == end && !memcmp(p, data, size));

    /* A positive 64-bit serial needs a leading zero in DER. */
    unsigned char serial[] = {2, 9, 0, 0x80, 1, 2, 3, 4, 5, 6, 7};
    mbedtls_mpi number;
    mbedtls_mpi_init(&number);
    p = serial;
    CHECK(!CALL(mbedtls_asn1_get_mpi)(&p, serial+sizeof(serial), &number));
    CHECK(p == serial+sizeof(serial));
    p = end;
    CHECK(CALL(mbedtls_asn1_write_mpi)(&p, buf, &number) == sizeof(serial));
    CHECK(!memcmp(p, serial, sizeof(serial)));
    mbedtls_mpi_free(&number);

    mbedtls_asn1_bitstring bits;
    unsigned char mask[] = {0x51, 0xa7};
    p = end;
    CHECK(CALL(mbedtls_asn1_write_bitstring)(&p, buf, mask, 11) == 5);
    CHECK(!CALL(mbedtls_asn1_get_bitstring)(&p, end, &bits));
    CHECK(p == end && bits.len == 2 && bits.unused_bits == 5);
    CHECK(bits.p[0] == 0x51 && bits.p[1] == 0xa0);
    CHECK(CALL(mbedtls_asn1_write_bitstring)(&p, buf, mask, 16) == 5);
    CHECK(!CALL(mbedtls_asn1_get_bitstring_null)(&p, end, &size));
    CHECK(size == 2 && p+size == end && !memcmp(p, mask, size));
    p = buf+1;
    CHECK(CALL(mbedtls_asn1_write_raw_buffer)(&p, buf, mask, 2) == MBEDTLS_ERR_ASN1_BUF_TOO_SMALL);
    CHECK(p == buf+1);
    return 0;
}

/* Metadata lookups only. No keys or algorithm execution are needed. */
static int identifiers(void)
{
    unsigned char buf[64], *end = buf+sizeof(buf), *p = end;
    const char *oid, *desc;
    size_t len;
    char numeric[40];
    mbedtls_asn1_buf alg, params;
    mbedtls_md_type_t md;
    mbedtls_pk_type_t pk;
    mbedtls_cipher_type_t cipher;
    mbedtls_ecp_group_id group;
    int ext;
    CHECK(!CALL(mbedtls_oid_get_oid_by_sig_alg)(MBEDTLS_PK_RSA, MBEDTLS_MD_SHA256, &oid, &len));
    CHECK(len == 9 && !memcmp(oid, MBEDTLS_OID_PKCS1_SHA256, len));
    CHECK(CALL(mbedtls_asn1_write_null)(&p, buf) == 2);
    CHECK(CALL(mbedtls_asn1_write_algorithm_identifier)(&p, buf, oid, len, 2) == 15);
    unsigned char *start = p;
    CHECK(!CALL(mbedtls_asn1_get_alg)(&p, end, &alg, &params));
    CHECK(p == end && params.tag == MBEDTLS_ASN1_NULL && params.len == 0);
    CHECK(!CALL(mbedtls_asn1_get_alg_null)(&start, end, &alg) && start == end);
    CHECK(!CALL(mbedtls_oid_get_sig_alg)(&alg, &md, &pk));
    CHECK(md == MBEDTLS_MD_SHA256 && pk == MBEDTLS_PK_RSA);
    CHECK(!CALL(mbedtls_oid_get_sig_alg_desc)(&alg, &desc) && !strcmp(desc, "RSA with SHA-256"));
    CHECK(CALL(mbedtls_oid_get_numeric_string)(numeric, sizeof(numeric), &alg) > 0);
    CHECK(!strcmp(numeric, "1.2.840.113549.1.1.11"));
    CHECK(CALL(mbedtls_oid_get_numeric_string)(numeric, 4, &alg) == MBEDTLS_ERR_OID_BUF_TOO_SMALL);
    CHECK(CALL(mbedtls_oid_get_attr_short_name)(&alg, &desc) == MBEDTLS_ERR_OID_NOT_FOUND);

    CHECK(!CALL(mbedtls_oid_get_oid_by_pk_alg)(pk, &oid, &len));
    alg.p = (unsigned char *)oid;
    alg.len = len;
    CHECK(!MBEDTLS_OID_CMP(MBEDTLS_OID_PKCS1_RSA, &alg));
    pk = MBEDTLS_PK_NONE;
    CHECK(!CALL(mbedtls_oid_get_pk_alg)(&alg, &pk) && pk == MBEDTLS_PK_RSA);
    CHECK(!CALL(mbedtls_oid_get_oid_by_md)(md, &oid, &len));
    alg.p = (unsigned char *)oid;
    alg.len = len;
    CHECK(!MBEDTLS_OID_CMP(MBEDTLS_OID_DIGEST_ALG_SHA256, &alg));
    md = MBEDTLS_MD_NONE;
    CHECK(!CALL(mbedtls_oid_get_md_alg)(&alg, &md) && md == MBEDTLS_MD_SHA256);
    CHECK(!CALL(mbedtls_oid_get_oid_by_ec_grp)(MBEDTLS_ECP_DP_SECP256R1, &oid, &len));
    alg.p = (unsigned char *)oid;
    alg.len = len;
    CHECK(!MBEDTLS_OID_CMP(MBEDTLS_OID_EC_GRP_SECP256R1, &alg));
    CHECK(!CALL(mbedtls_oid_get_ec_grp)(&alg, &group) && group == MBEDTLS_ECP_DP_SECP256R1);

#define LOOKUP(id) do { alg.p = (unsigned char *)(id); alg.len = MBEDTLS_OID_SIZE(id); } while (0)
    LOOKUP(MBEDTLS_OID_KEY_USAGE);
    CHECK(!CALL(mbedtls_oid_get_x509_ext_type)(&alg, &ext) && ext == MBEDTLS_X509_EXT_KEY_USAGE);
    LOOKUP(MBEDTLS_OID_SERVER_AUTH);
    CHECK(!CALL(mbedtls_oid_get_extended_key_usage)(&alg, &desc));
    CHECK(!strcmp(desc, "TLS Web Server Authentication"));
    LOOKUP(MBEDTLS_OID_HMAC_SHA384);
    CHECK(!CALL(mbedtls_oid_get_md_hmac)(&alg, &md) && md == MBEDTLS_MD_SHA384);
    LOOKUP(MBEDTLS_OID_DES_EDE3_CBC);
    CHECK(!CALL(mbedtls_oid_get_cipher_alg)(&alg, &cipher) && cipher == MBEDTLS_CIPHER_DES_EDE3_CBC);
    LOOKUP(MBEDTLS_OID_PKCS12_PBE_SHA1_DES2_EDE_CBC);
    CHECK(!CALL(mbedtls_oid_get_pkcs12_pbe_alg)(&alg, &md, &cipher));
    CHECK(md == MBEDTLS_MD_SHA1 && cipher == MBEDTLS_CIPHER_DES_EDE_CBC);
#undef LOOKUP
    return 0;
}

/* Four single-valued relative distinguished names, in wire order. */
static const struct {
    const char *oid, *short_name, *value;
    int tag;
} attributes[] = {
    {MBEDTLS_OID_AT_COUNTRY, "C", "CN", MBEDTLS_ASN1_PRINTABLE_STRING},
    {MBEDTLS_OID_AT_ORGANIZATION, "O", "KolibriOS", MBEDTLS_ASN1_UTF8_STRING},
    {MBEDTLS_OID_AT_CN, "CN", "\xe5\xbc\x80\xe5\x8f\x91", MBEDTLS_ASN1_UTF8_STRING},
    {MBEDTLS_OID_PKCS9_EMAIL, "emailAddress", "dev@example.org", MBEDTLS_ASN1_IA5_STRING}
};

static int read_name(unsigned char *p, size_t len)
{
    mbedtls_asn1_sequence first = {0}, *it = &first;
    mbedtls_asn1_named_data *names = NULL, *item;
    unsigned char *end = p+len;
    CHECK(!CALL(mbedtls_asn1_get_sequence_of)(&p, end, &first, RDN) && p == end);
    for (int i = 0; i < 4; ++i) {
        CHECK(it && it->buf.tag == RDN);
        p = it->buf.p;
        end = p+it->buf.len;
        CHECK(!CALL(mbedtls_asn1_get_tag)(&p, end, &len, SEQ) && p+len == end);
        CHECK(!CALL(mbedtls_asn1_get_tag)(&p, end, &len, MBEDTLS_ASN1_OID));
        mbedtls_asn1_buf oid = {MBEDTLS_ASN1_OID, len, p};
        p += len;
        const char *name;
        CHECK(!CALL(mbedtls_oid_get_attr_short_name)(&oid, &name));
        CHECK(!strcmp(name, attributes[i].short_name));
        CHECK(!CALL(mbedtls_asn1_get_tag)(&p, end, &len, attributes[i].tag));
        CHECK(p+len == end && len == strlen(attributes[i].value));
        CHECK(!memcmp(p, attributes[i].value, len));
        item = CALL(mbedtls_asn1_store_named_data)(&names, (char *)oid.p, oid.len, p, len);
        CHECK(item && item->val.len == len && !memcmp(item->val.p, p, len));
        mbedtls_asn1_sequence *next = it->next;
        if (it != &first) mbedtls_free(it);
        it = next;
    }
    CHECK(!it);
    CHECK(!CALL(mbedtls_asn1_find_named_data)(names, MBEDTLS_OID_AT_STATE, 3));
    item = CALL(mbedtls_asn1_find_named_data)(names, MBEDTLS_OID_AT_CN, 3);
    CHECK(item && item->val.len == 6 && !memcmp(item->val.p, attributes[2].value, 6));
    CHECK(CALL(mbedtls_asn1_store_named_data)(&names, MBEDTLS_OID_AT_CN, 3,
          (const unsigned char *)"New Name", 8) == item);
    CHECK(item->val.len == 8 && !memcmp(item->val.p, "New Name", 8));
    item = names;
    names = item->next;
    CALL(mbedtls_asn1_free_named_data)(item);
    CHECK(!item->oid.p && !item->val.p);
    mbedtls_free(item);
    CALL(mbedtls_asn1_free_named_data_list)(&names);
    CHECK(!names);
    return 0;
}

/* Independent Base64 fixture for the 84-byte DER Name, split at column 64. */
#define FIRST "MFIxCzAJBgNVBAYTAkNOMRIwEAYDVQQKDAlLb2xpYnJpT1MxDzANBgNVBAMMBuW8"
#define LAST  "gOWPkTEeMBwGCSqGSIb3DQEJARYPZGV2QGV4YW1wbGUub3Jn"
#define BEGIN_NAME "-----BEGIN NAME-----"
#define END_NAME "-----END NAME-----"
static int transport(const unsigned char *der, size_t n)
{
    static const unsigned char expected[] = BEGIN_NAME "\n" FIRST "\n" LAST "\n" END_NAME "\n";
    unsigned char buf[256], decoded[128];
    size_t size, used;
    CHECK(!CALL(mbedtls_base64_self_test)(0));
    CHECK(CALL(mbedtls_base64_encode)(NULL, 0, &size, der, n) == MBEDTLS_ERR_BASE64_BUFFER_TOO_SMALL);
    CHECK(size == sizeof(FIRST LAST));
    CHECK(!CALL(mbedtls_base64_encode)(buf, sizeof(buf), &used, der, n));
    CHECK(used == size-1 && !memcmp(buf, FIRST LAST, size));
    CHECK(!CALL(mbedtls_base64_decode)(decoded, sizeof(decoded), &size, buf, used));
    CHECK(size == n && !memcmp(decoded, der, n));
    CHECK(CALL(mbedtls_base64_decode)(decoded, sizeof(decoded), &size,
          (const unsigned char *)"ab?d", 4) == MBEDTLS_ERR_BASE64_INVALID_CHARACTER);

    CHECK(!CALL(mbedtls_pem_write_buffer)(BEGIN_NAME "\n", END_NAME "\n", der, n, buf, sizeof(buf), &size));
    CHECK(size == sizeof(expected) && !memcmp(buf, expected, size));
    mbedtls_pem_context pem;
    CALL(mbedtls_pem_init)(&pem);
    CHECK(CALL(mbedtls_pem_read_buffer)(&pem, "-----BEGIN OTHER-----", END_NAME, buf,
          NULL, 0, &used) == MBEDTLS_ERR_PEM_NO_HEADER_FOOTER_PRESENT);
    CHECK(!CALL(mbedtls_pem_read_buffer)(&pem, BEGIN_NAME, END_NAME, buf, NULL, 0, &used));
    CHECK(used == size-1 && pem.buflen == n && !memcmp(pem.buf, der, n));
    CHECK(!read_name(pem.buf, pem.buflen));
    CALL(mbedtls_pem_free)(&pem);
    CHECK(!pem.buf && !pem.buflen);
    return 0;
}

int main(void)
{
    CHECK(!integers());
    CHECK(!primitives());
    CHECK(!identifiers());
    unsigned char der[128], *end = der+sizeof(der), *p = end;
    /* DER writers prepend. Build each AttributeTypeAndValue and wrap it
       in its own SET before writing the enclosing SEQUENCE. */
    for (int i = 3; i >= 0; --i) {
        const char *s = attributes[i].value, *oid = attributes[i].oid;
        unsigned char *stop = p;
        size_t n = strlen(s);
        if (i == 3) CHECK(CALL(mbedtls_asn1_write_ia5_string)(&p, der, s, n) == n+2);
        if (i == 2) CHECK(CALL(mbedtls_asn1_write_utf8_string)(&p, der, s, n) == n+2);
        if (i == 1) CHECK(CALL(mbedtls_asn1_write_tagged_string)(&p, der, attributes[i].tag, s, n) == n+2);
        if (i == 0) CHECK(CALL(mbedtls_asn1_write_printable_string)(&p, der, s, n) == n+2);
        CHECK(CALL(mbedtls_asn1_write_oid)(&p, der, oid, strlen(oid)) == strlen(oid)+2);
        CHECK(CALL(mbedtls_asn1_write_len)(&p, der, stop-p) == 1);
        CHECK(CALL(mbedtls_asn1_write_tag)(&p, der, SEQ) == 1);
        CHECK(CALL(mbedtls_asn1_write_len)(&p, der, stop-p) == 1);
        CHECK(CALL(mbedtls_asn1_write_tag)(&p, der, RDN) == 1);
    }
    CHECK(CALL(mbedtls_asn1_write_len)(&p, der, end-p) == 1);
    CHECK(CALL(mbedtls_asn1_write_tag)(&p, der, SEQ) == 1);
    CHECK(end-p == 84);
    return transport(p, end-p);
}
