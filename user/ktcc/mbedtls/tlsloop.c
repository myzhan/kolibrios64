/* Build with tcc tlsloop.c -lmbedtls -o tlsloop.bin.
 * A local TLS 1.2 demo using a fresh key and two memory-backed endpoints.
 * No sockets, network or external credentials are used. */
#include <stdio.h>
#include <string.h>
#include <mbedtls/ssl.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/platform_util.h>

typedef struct endpoint {
    mbedtls_ssl_context ssl;
    mbedtls_ssl_config config;
    struct endpoint *peer;
    unsigned char data[32768];
    size_t used;
    int ready;
} endpoint;

static endpoint side[2];
static mbedtls_entropy_context entropy;
static mbedtls_ctr_drbg_context rng;
static unsigned char key[32];
static const unsigned char identity[]="K64";
static const int suites[]={MBEDTLS_TLS_PSK_WITH_AES_128_GCM_SHA256,0};

static int send_data(void *ctx,const unsigned char *buf,size_t size) {
    endpoint *dest=((endpoint *)ctx)->peer;
    if(size>sizeof(dest->data)-dest->used) return MBEDTLS_ERR_SSL_WANT_WRITE;
    memcpy(dest->data+dest->used,buf,size);
    dest->used+=size;
    return (int)size;
}

static int receive_data(void *ctx,unsigned char *buf,size_t size) {
    endpoint *src=ctx;
    if(!src->used) return MBEDTLS_ERR_SSL_WANT_READ;
    if(size>src->used) size=src->used;
    memcpy(buf,src->data,size);
    src->used-=size;
    memmove(src->data,src->data+size,src->used);
    return (int)size;
}

#define CHECK(expr) do { int rc=(expr); if(rc) { printf("%s failed (%d)\n",#expr,rc); return 1; } } while(0)

static int exchange(endpoint *src,const char *message) {
    unsigned char buffer[64];
    int n=strlen(message);
    if(mbedtls_ssl_write(&src->ssl,(const unsigned char *)message,n)!=n ||
       mbedtls_ssl_read(&src->peer->ssl,buffer,sizeof(buffer))!=n ||
       memcmp(message,buffer,n)) return 1;
    puts(message);
    return 0;
}

static int demo(void) {
    CHECK(mbedtls_ctr_drbg_seed(&rng,mbedtls_entropy_func,&entropy,identity,sizeof(identity)-1));
    CHECK(mbedtls_ctr_drbg_random(&rng,key,sizeof(key)));
    for(int i=0;i<2;i++) {
        endpoint *p=&side[i];
        p->peer=&side[1-i];
        CHECK(mbedtls_ssl_config_defaults(&p->config,i?MBEDTLS_SSL_IS_SERVER:MBEDTLS_SSL_IS_CLIENT,
                                           MBEDTLS_SSL_TRANSPORT_STREAM,MBEDTLS_SSL_PRESET_DEFAULT));
        mbedtls_ssl_conf_min_version(&p->config,3,3);
        mbedtls_ssl_conf_max_version(&p->config,3,3);
        mbedtls_ssl_conf_rng(&p->config,mbedtls_ctr_drbg_random,&rng);
        mbedtls_ssl_conf_ciphersuites(&p->config,suites);
        CHECK(mbedtls_ssl_conf_psk(&p->config,key,sizeof(key),identity,sizeof(identity)-1));
        CHECK(mbedtls_ssl_setup(&p->ssl,&p->config));
        mbedtls_ssl_set_bio(&p->ssl,p,send_data,receive_data,NULL);
    }
    for(int step=0;step<128;step++) {
        endpoint *p=&side[step%2];
        if(!p->ready) {
            int r=mbedtls_ssl_handshake(&p->ssl);
            if(r==MBEDTLS_ERR_SSL_WANT_READ || r==MBEDTLS_ERR_SSL_WANT_WRITE) continue;
            CHECK(r);
            p->ready=1;
        }
        if(side[0].ready && side[1].ready) {
            puts(mbedtls_ssl_get_version(&p->ssl));
            puts(mbedtls_ssl_get_ciphersuite(&p->ssl));
            CHECK(exchange(side,"Hello from client"));
            CHECK(exchange(side+1,"Hello from server"));
            unsigned char buf[1];
            CHECK(mbedtls_ssl_close_notify(&side[0].ssl));
            if(mbedtls_ssl_read(&side[1].ssl,buf,1)!=MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY)
                return 1;
            puts("Closed");
            return 0;
        }
    }
    puts("Handshake timed out");
    return 1;
}

int main(void) {
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&rng);
    for(int i=0;i<2;i++) {
        mbedtls_ssl_init(&side[i].ssl);
        mbedtls_ssl_config_init(&side[i].config);
    }
    int result=demo();
    for(int i=0;i<2;i++) {
        mbedtls_ssl_free(&side[i].ssl);
        mbedtls_ssl_config_free(&side[i].config);
    }
    mbedtls_platform_zeroize(key,sizeof(key));
    mbedtls_ctr_drbg_free(&rng);
    mbedtls_entropy_free(&entropy);
    return result;
}
