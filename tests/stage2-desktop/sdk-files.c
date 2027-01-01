/* K64 FAT32 interoperability using only the SDK's public test CA bundle. */
#include <dirent.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include <mbedtls/certs.h>
#include <mbedtls/md.h>
#include <mbedtls/pk.h>
#include <mbedtls/x509_crt.h>
#include <mbedtls/version.h>
#include "trace.h"

#define CHECK(c) do { if (!(c)) { printf("Files check %d: %s\n",__LINE__,#c); return 1; } } while (0)

static int save(const char *name,const void *data,size_t length)
{
    FILE *f=fopen(name,"wb");
    CHECK(f && fwrite(data,1,length,f)==length);
    CHECK(!fclose(f));
    return 0;
}

static int public_formats(mbedtls_pk_context *source)
{
    unsigned char der[2048], pem[2048], raw[2048];
    mbedtls_pk_context key;
    CALL(mbedtls_pk_init)(&key);
    mbedtls_pk_type_t type=CALL(mbedtls_pk_get_type)(source);
    CHECK(type==MBEDTLS_PK_RSA && !strcmp(CALL(mbedtls_pk_get_name)(source),"RSA"));
    const mbedtls_pk_info_t *info=CALL(mbedtls_pk_info_from_type)(type);
    CHECK(info && !CALL(mbedtls_pk_setup)(&key,info));
    CHECK(CALL(mbedtls_pk_can_do)(&key,type));
    CALL(mbedtls_pk_free)(&key);

    int n=CALL(mbedtls_pk_write_pubkey_der)(source,der,sizeof(der));
    CHECK(n>0 && n<=sizeof(der));
    unsigned char *start=der+sizeof(der)-n;
    CHECK(!save("/pub.der",start,n));
    unsigned char *end=raw+sizeof(raw);
    int length=CALL(mbedtls_pk_write_pubkey)(&end,raw,source);
    CHECK(length>0 && length<n && end==raw+sizeof(raw)-length);
    CHECK(!memcmp(end,der+sizeof(der)-length,length));
    CHECK(!CALL(mbedtls_pk_write_pubkey_pem)(source,pem,sizeof(pem)));
    CHECK(!save("/pub.pem",pem,strlen((char *)pem)));
    for(int i=0;i<4;i++) {
        CALL(mbedtls_pk_init)(&key);
        if(i==0) CHECK(!mbedtls_pk_parse_public_keyfile(&key,"/pub.der"));
        if(i==1) CHECK(!mbedtls_pk_parse_public_keyfile(&key,"/pub.pem"));
        if(i==2) CHECK(!CALL(mbedtls_pk_parse_public_key)(&key,pem,strlen((char *)pem)+1));
        if(i==3) {
            unsigned char *p=start;
            CHECK(!CALL(mbedtls_pk_parse_subpubkey)(&p,start+n,&key) && p==start+n);
        }
        CHECK(CALL(mbedtls_pk_get_type)(&key)==type);
        CHECK(CALL(mbedtls_pk_get_bitlen)(&key)==2048);
        CHECK(CALL(mbedtls_pk_write_pubkey_der)(&key,raw,sizeof(raw))==n);
        CHECK(!memcmp(raw+sizeof(raw)-n,start,n));
        CALL(mbedtls_pk_free)(&key);
    }
    return 0;
}

int main(void)
{
    CHECK(mbedtls_version_check_feature("MBEDTLS_FS_IO")==0);
    CHECK(!mkdir("/certs") && !mkdir("/certs/sub"));
    const char *path="/certs/root long name.pem";
    const size_t size=mbedtls_test_cas_pem_len-1;
    CHECK(!save(path,mbedtls_test_cas_pem,size));
    const mbedtls_md_info_t *md=mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    unsigned char file[32], memory[32];
    CHECK(md && !mbedtls_md_file(md,path,file));
    CHECK(!mbedtls_md(md,(const unsigned char *)mbedtls_test_cas_pem,size,memory));
    CHECK(!memcmp(file,memory,32));
    CHECK(mbedtls_md_file(md,"/absent",file)==MBEDTLS_ERR_MD_FILE_IO_ERROR);
    mbedtls_x509_crt bundle,dir;
    mbedtls_x509_crt_init(&bundle);
    mbedtls_x509_crt_init(&dir);
    CHECK(!mbedtls_x509_crt_parse_file(&bundle,path));
    CHECK(!mbedtls_x509_crt_parse_path(&dir,"/certs"));
    mbedtls_x509_crt *a=&bundle,*b=&dir;
    for(int i=0;i<3;i++) {
        CHECK(a && b && a->raw.len && a->raw.len==b->raw.len);
        CHECK(!memcmp(a->raw.p,b->raw.p,a->raw.len));
        a=a->next; b=b->next;
    }
    CHECK(!a && !b);
    CHECK(!public_formats(&bundle.pk));
    mbedtls_x509_crt_free(&dir);
    mbedtls_x509_crt_free(&bundle);
    puts("K64 certificate directory and public formats OK");
    return 0;
}
