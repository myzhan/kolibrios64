#include <stdio.h>
#include <string.h>
#include <kolibri.h>
#include <mbedtls/entropy.h>
#include <mbedtls/entropy_poll.h>
#include <mbedtls/aes.h>
#include <mbedtls/sha256.h>
#include <mbedtls/base64.h>
#include <mbedtls/certs.h>
#include <mbedtls/x509_crt.h>
#include <mbedtls/version.h>
extern int mbedtls_init(void);
#define VERIFY(expr) do { if(!(expr)) { printf("Failed line %d, %s\n",__LINE__,#expr); return 1; } } while(0)

static mbedtls_entropy_context e;
static unsigned char data[258];
static int (*polls[])(void *,unsigned char *,size_t,size_t *)={
    mbedtls_sysfn_3_poll,mbedtls_sysfn_26_9_poll,mbedtls_sysfn_14_poll,
    mbedtls_sysfn_18_4_poll,mbedtls_sysfn_37_0_poll,mbedtls_sysfn_66_3_poll,
    mbedtls_sysfn_68_0_poll
};

int main(int argc,char **argv) {
    size_t written;
    VERIFY(!mbedtls_init());
    VERIFY(mbedtls_version_get_number()==0x02100600);
    memset(data,55,sizeof(data));
    VERIFY(k64_random_bytes(NULL,0)==0);
    VERIFY(k64_random_bytes(data,257)==-1);
    VERIFY(k64_random_bytes(data,(size_t)-1)==-1);
    VERIFY(k64_random_bytes((void *)-4,8)==-11);
    VERIFY(k64_random_bytes(NULL,32)==-11);
    VERIFY(k64_random_bytes((void *)main,1)==-11);
    mbedtls_entropy_init(&e);
    VERIFY(e.source_count==1);
    if(argc>1 && !strcmp(argv[1],"unsupported")) {
        VERIFY(k64_random_bytes(data,16)==-6);
        VERIFY(mbedtls_hardware_poll(NULL,data,32,&written)==MBEDTLS_ERR_ENTROPY_SOURCE_FAILED);
        VERIFY(!written);
        VERIFY(mbedtls_entropy_func(&e,data,32)==MBEDTLS_ERR_ENTROPY_SOURCE_FAILED);
        for(int i=0;i<258;i++) VERIFY(data[i]==55);
        mbedtls_entropy_free(&e);
        puts("Unsupported CPU handled");
        return 0;
    }
    VERIFY(k64_random_bytes(data+1,17)==17 && data[0]==55 && data[18]==55);
    VERIFY(k64_random_bytes(data+1,256)==256 && data[0]==55 && data[257]==55);
    VERIFY(mbedtls_entropy_func(&e,data,32)==0);
    mbedtls_entropy_free(&e);
    for(int i=0;i<7;i++) {
        VERIFY(!polls[i](NULL,data,3,&written) && written==0);
        VERIFY(!polls[i](NULL,data,8,&written) && written==4);
    }
    puts("Entropy OK");
    VERIFY(!mbedtls_aes_self_test(0));
    VERIFY(!mbedtls_sha256_self_test(0));
    VERIFY(!mbedtls_base64_self_test(0));
    puts("Self tests OK");
    mbedtls_x509_crt chain;
    mbedtls_x509_crt_init(&chain);
    VERIFY(!mbedtls_x509_crt_parse(&chain,(const unsigned char *)mbedtls_test_cas_pem,
                                   mbedtls_test_cas_pem_len));
    VERIFY(chain.raw.len && chain.next);
    mbedtls_x509_crt_free(&chain);
    puts("Certificates OK");
    FILE *f=fopen("/rng","rb");
    VERIFY(f && !fseek(f,0,SEEK_END) && ftell(f)==768*MBEDTLS_ENTROPY_BLOCK_SIZE);
    fclose(f);
    puts("File OK");
    return 0;
}
