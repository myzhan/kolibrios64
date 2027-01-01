#include "trace.h"
/* In-process TLS 1.2 client and server, based on the SDK tlsloop.c sample.
   All credentials are freshly generated. Sessions, tickets and DTLS cookies
   stay in memory and are passed only to their owning library APIs. */
#include <string.h>
#include <time.h>
#include <mbedtls/ssl.h>
#include <mbedtls/ssl_internal.h>
#include <mbedtls/ssl_cache.h>
#include <mbedtls/ssl_cookie.h>
#include <mbedtls/ssl_ticket.h>
#include <mbedtls/entropy.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/platform_util.h>
#include <mbedtls/certs.h>

#define EXPECT(test) do { if (!(test)) { printf("TLS check failed at line %d\n",__LINE__); return 1; } } while (0)
#define OK(expr) do { int rc=(expr); if (rc) { printf("TLS line %d returned %d\n",__LINE__,rc); return 1; } } while (0)

enum { CACHE, TICKETS, DATAGRAM };
typedef struct endpoint {
    mbedtls_ssl_config config;
    mbedtls_ssl_context ssl;
    struct endpoint *peer;
    unsigned char bytes[32768];
    unsigned size, packets, lengths[16];
    clock_t started;
    uint32_t intermediate, final;
    int datagram, defer_write;
} endpoint;

static endpoint side[2];
static mbedtls_ctr_drbg_context rng;
static mbedtls_entropy_context entropy;
static mbedtls_ssl_cache_context cache;
static mbedtls_ssl_ticket_context tickets;
static mbedtls_ssl_cookie_ctx cookies;
static mbedtls_ssl_session saved;
static mbedtls_x509_crt roots;
static unsigned char psk[32];
static const unsigned char identity[]="K64 memory client";
static const char host[]="localhost";
static const int suites[]={MBEDTLS_TLS_PSK_WITH_AES_128_GCM_SHA256,0};
static const char suite_name[]="TLS-PSK-WITH-AES-128-GCM-SHA256";
static const char *client_protocols[]={"k64/1","k64/2",NULL};
static const char *server_protocols[]={"k64/2",NULL};
static unsigned cache_stores, cache_hits, issued, accepted, challenges, verified, names, identities;

/* Preserve datagram boundaries. TLS stream reads may consume only a prefix. */
static int send_bytes(void *ctx,const unsigned char *buf,size_t n)
{
    endpoint *sender=ctx, *dest=sender->peer;
    if (sender->defer_write) {
        sender->defer_write=0;
        return MBEDTLS_ERR_SSL_WANT_WRITE;
    }
    if (n>sizeof(dest->bytes)-dest->size) return MBEDTLS_ERR_SSL_WANT_WRITE;
    if (dest->datagram) {
        if (dest->packets==16) return MBEDTLS_ERR_SSL_WANT_WRITE;
        dest->lengths[dest->packets++]=n;
    }
    memcpy(dest->bytes+dest->size,buf,n);
    dest->size+=n;
    return n;
}

static int receive_bytes(void *ctx,unsigned char *buf,size_t n)
{
    endpoint *src=ctx;
    if (!src->size) return MBEDTLS_ERR_SSL_WANT_READ;
    if (src->datagram) {
        if (!src->packets || src->lengths[0]>n) return MBEDTLS_ERR_SSL_BUFFER_TOO_SMALL;
        n=src->lengths[0];
        --src->packets;
        memmove(src->lengths,src->lengths+1,src->packets*sizeof(unsigned));
    } else if (n>src->size) n=src->size;
    memcpy(buf,src->bytes,n);
    src->size-=n;
    memmove(src->bytes,src->bytes+n,src->size);
    return n;
}

static void start_timer(void *ctx,uint32_t intermediate,uint32_t final)
{
    endpoint *e=ctx;
    e->started=clock();
    e->intermediate=intermediate;
    e->final=final;
}

static int timer(void *ctx)
{
    endpoint *e=ctx;
    if (!e->final) return -1;
    unsigned long elapsed=(clock()-e->started)*1000/CLOCKS_PER_SEC;
    return elapsed>=e->final ? 2 : elapsed>=e->intermediate;
}

static int identify(void *ctx,mbedtls_ssl_context *ssl,const unsigned char *name,size_t n)
{
    if (n!=sizeof(identity)-1 || memcmp(name,identity,n)) return -1;
    ++identities;
    return CALL(mbedtls_ssl_set_hs_psk)(ssl,ctx,sizeof(psk));
}

static int server_name(void *ctx,mbedtls_ssl_context *ssl,const unsigned char *name,size_t n)
{
    if (n!=sizeof(host)-1 || memcmp(name,host,n)) return -1;
    ++names;
    CALL(mbedtls_ssl_set_hs_authmode)(ssl,MBEDTLS_SSL_VERIFY_REQUIRED);
    CALL(mbedtls_ssl_set_hs_ca_chain)(ssl,ctx,NULL);
    return 0;
}

static int store(void *ctx,const mbedtls_ssl_session *session)
{
    int rc=CALL(mbedtls_ssl_cache_set)(ctx,session);
    if (!rc) ++cache_stores;
    return rc;
}

static int lookup(void *ctx,mbedtls_ssl_session *session)
{
    int rc=CALL(mbedtls_ssl_cache_get)(ctx,session);
    if (!rc) ++cache_hits;
    return rc;
}

static int issue(void *ctx,const mbedtls_ssl_session *s,unsigned char *begin,
                 const unsigned char *end,size_t *len,uint32_t *life)
{
    int rc=CALL(mbedtls_ssl_ticket_write)(ctx,s,begin,end,len,life);
    if (!rc) ++issued;
    return rc;
}

static int accept_ticket(void *ctx,mbedtls_ssl_session *s,unsigned char *buf,size_t n)
{
    int rc=CALL(mbedtls_ssl_ticket_parse)(ctx,s,buf,n);
    if (!rc) ++accepted;
    return rc;
}

static int challenge(void *ctx,unsigned char **out,unsigned char *end,
                     const unsigned char *id,size_t size)
{
    int rc=CALL(mbedtls_ssl_cookie_write)(ctx,out,end,id,size);
    if (!rc) ++challenges;
    return rc;
}

static int verify_cookie(void *ctx,const unsigned char *buf,size_t n,
                         const unsigned char *id,size_t size)
{
    int rc=CALL(mbedtls_ssl_cookie_check)(ctx,buf,n,id,size);
    if (!rc) ++verified;
    return rc;
}

/* The original DLL also exports these version and signature descriptors.
   Check their C ABI against the installed headers and bundled test certificate. */
static int descriptors(void)
{
    unsigned char ver[2];
    int major,minor;
    CALL(mbedtls_ssl_write_version)(3,3,MBEDTLS_SSL_TRANSPORT_STREAM,ver);
    EXPECT(ver[0]==3 && ver[1]==3);
    CALL(mbedtls_ssl_read_version)(&major,&minor,MBEDTLS_SSL_TRANSPORT_STREAM,ver);
    EXPECT(major==3 && minor==3);
    CALL(mbedtls_ssl_write_version)(3,3,MBEDTLS_SSL_TRANSPORT_DATAGRAM,ver);
    EXPECT(ver[0]==0xfe && ver[1]==0xfd);
    CALL(mbedtls_ssl_read_version)(&major,&minor,MBEDTLS_SSL_TRANSPORT_DATAGRAM,ver);
    EXPECT(major==3 && minor==3);

    mbedtls_ssl_sig_hash_set_t map;
    CALL(mbedtls_ssl_sig_hash_set_const_hash)(&map,MBEDTLS_MD_NONE);
    CALL(mbedtls_ssl_sig_hash_set_add)(&map,MBEDTLS_PK_RSA,MBEDTLS_MD_SHA256);
    CALL(mbedtls_ssl_sig_hash_set_add)(&map,MBEDTLS_PK_ECDSA,MBEDTLS_MD_SHA384);
    EXPECT(CALL(mbedtls_ssl_sig_hash_set_find)(&map,MBEDTLS_PK_RSA)==MBEDTLS_MD_SHA256);
    EXPECT(CALL(mbedtls_ssl_sig_hash_set_find)(&map,MBEDTLS_PK_ECDSA)==MBEDTLS_MD_SHA384);
    EXPECT(CALL(mbedtls_ssl_hash_from_md_alg)(MBEDTLS_MD_SHA256)==MBEDTLS_SSL_HASH_SHA256);
    EXPECT(CALL(mbedtls_ssl_md_alg_from_hash)(MBEDTLS_SSL_HASH_SHA256)==MBEDTLS_MD_SHA256);
    EXPECT(CALL(mbedtls_ssl_sig_from_pk_alg)(MBEDTLS_PK_RSA)==MBEDTLS_SSL_SIG_RSA);
    EXPECT(CALL(mbedtls_ssl_pk_alg_from_sig)(MBEDTLS_SSL_SIG_RSA)==MBEDTLS_PK_RSA);

    mbedtls_x509_crt server;
    uint32_t flags=0;
    const mbedtls_ssl_ciphersuite_t *info=mbedtls_ssl_ciphersuite_from_id(
        MBEDTLS_TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256);
    EXPECT(info!=NULL);
    mbedtls_x509_crt_init(&server);
    OK(mbedtls_x509_crt_parse_der(&server,mbedtls_test_srv_crt_rsa_sha256_der,
                                mbedtls_test_srv_crt_rsa_sha256_der_len));
    EXPECT(CALL(mbedtls_ssl_sig_from_pk)(&server.pk)==MBEDTLS_SSL_SIG_RSA);
    OK(CALL(mbedtls_ssl_check_cert_usage)(&server,info,MBEDTLS_SSL_IS_SERVER,&flags));
    EXPECT(!flags);
    mbedtls_x509_crt_free(&server);
    return 0;
}

static int describe_suite(void)
{
    const int *list=CALL(mbedtls_ssl_list_ciphersuites)();
    while (*list && *list!=suites[0]) ++list;
    EXPECT(*list==suites[0]);
    EXPECT(CALL(mbedtls_ssl_get_ciphersuite_id)(suite_name)==*list);
    EXPECT(!strcmp(CALL(mbedtls_ssl_get_ciphersuite_name)(*list),suite_name));
    const mbedtls_ssl_ciphersuite_t *info=CALL(mbedtls_ssl_ciphersuite_from_id)(*list);
    EXPECT(info && CALL(mbedtls_ssl_ciphersuite_from_string)(suite_name)==info);
    EXPECT(CALL(mbedtls_ssl_ciphersuite_uses_psk)(info));
    EXPECT(!CALL(mbedtls_ssl_ciphersuite_uses_ec)(info));
    EXPECT(CALL(mbedtls_ssl_get_ciphersuite_sig_alg)(info)==MBEDTLS_PK_NONE);
    EXPECT(CALL(mbedtls_ssl_get_ciphersuite_sig_pk_alg)(info)==MBEDTLS_PK_NONE);
    EXPECT(!CALL(mbedtls_ssl_ciphersuite_from_string)("unknown suite"));
    return 0;
}

static int connect_bio(endpoint *e)
{
    CALL(mbedtls_ssl_set_bio)(&e->ssl,e,send_bytes,receive_bytes,NULL);
    if (e==side) OK(CALL(mbedtls_ssl_set_hostname)(&e->ssl,host));
    if (e->datagram) {
        CALL(mbedtls_ssl_set_mtu)(&e->ssl,1200);
        CALL(mbedtls_ssl_set_datagram_packing)(&e->ssl,1);
        CALL(mbedtls_ssl_set_timer_cb)(&e->ssl,e,start_timer,timer);
        if (e!=side)
            OK(CALL(mbedtls_ssl_set_client_transport_id)(&e->ssl,identity,sizeof(identity)-1));
    }
    return 0;
}

static int configure(int i,int mode)
{
    static const int hashes[]={MBEDTLS_MD_SHA256,MBEDTLS_MD_SHA384,MBEDTLS_MD_NONE};
    static const mbedtls_ecp_group_id curves[]={MBEDTLS_ECP_DP_SECP256R1,MBEDTLS_ECP_DP_NONE};
    endpoint *e=&side[i];
    mbedtls_ssl_config *conf=&e->config;
    e->peer=&side[1-i];
    e->datagram=mode==DATAGRAM;
    int role=i ? MBEDTLS_SSL_IS_SERVER : MBEDTLS_SSL_IS_CLIENT;
    int transport=e->datagram ? MBEDTLS_SSL_TRANSPORT_DATAGRAM : MBEDTLS_SSL_TRANSPORT_STREAM;
    OK(CALL(mbedtls_ssl_config_defaults)(conf,role,transport,MBEDTLS_SSL_PRESET_DEFAULT));
    CALL(mbedtls_ssl_conf_endpoint)(conf,role);
    CALL(mbedtls_ssl_conf_transport)(conf,transport);
    CALL(mbedtls_ssl_conf_min_version)(conf,3,3);
    CALL(mbedtls_ssl_conf_max_version)(conf,3,3);
    CALL(mbedtls_ssl_conf_rng)(conf,mbedtls_ctr_drbg_random,&rng);
    CALL(mbedtls_ssl_conf_ciphersuites)(conf,suites);
    CALL(mbedtls_ssl_conf_ciphersuites_for_version)(conf,suites,3,3);
    CALL(mbedtls_ssl_conf_authmode)(conf,MBEDTLS_SSL_VERIFY_REQUIRED);
    CALL(mbedtls_ssl_conf_read_timeout)(conf,0);
    OK(CALL(mbedtls_ssl_conf_max_frag_len)(conf,MBEDTLS_SSL_MAX_FRAG_LEN_512));
    OK(CALL(mbedtls_ssl_conf_alpn_protocols)(conf,i ? server_protocols : client_protocols));
    if (mode==CACHE) {
        /* Certificate policy is configured here, but PSK authentication
           does not send a certificate. Check that distinction below. */
        CALL(mbedtls_ssl_conf_ca_chain)(conf,&roots,NULL);
        CALL(mbedtls_ssl_conf_cert_profile)(conf,&mbedtls_x509_crt_profile_default);
        CALL(mbedtls_ssl_conf_curves)(conf,curves);
        CALL(mbedtls_ssl_conf_sig_hashes)(conf,hashes);
        CALL(mbedtls_ssl_conf_arc4_support)(conf,MBEDTLS_SSL_ARC4_DISABLED);
        CALL(mbedtls_ssl_conf_encrypt_then_mac)(conf,MBEDTLS_SSL_ETM_ENABLED);
        CALL(mbedtls_ssl_conf_extended_master_secret)(conf,MBEDTLS_SSL_EXTENDED_MS_ENABLED);
        CALL(mbedtls_ssl_conf_legacy_renegotiation)(conf,MBEDTLS_SSL_LEGACY_NO_RENEGOTIATION);
        static const unsigned char period[8]={0,0,0,0,0,16,0,0};
        CALL(mbedtls_ssl_conf_renegotiation_period)(conf,period);
        CALL(mbedtls_ssl_conf_renegotiation_enforced)(conf,16);
        EXPECT(!memcmp(conf->renego_period,period,sizeof(period)) && conf->renego_max_records==16);
        CALL(mbedtls_ssl_conf_renegotiation)(conf,MBEDTLS_SSL_RENEGOTIATION_DISABLED);
        CALL(mbedtls_ssl_conf_truncated_hmac)(conf,MBEDTLS_SSL_TRUNC_HMAC_DISABLED);
        CALL(mbedtls_ssl_conf_cbc_record_splitting)(conf,MBEDTLS_SSL_CBC_RECORD_SPLITTING_ENABLED);
        if (i) {
            CALL(mbedtls_ssl_conf_cert_req_ca_list)(conf,MBEDTLS_SSL_CERT_REQ_CA_LIST_ENABLED);
            CALL(mbedtls_ssl_conf_session_cache)(conf,&cache,lookup,store);
        } else {
            CALL(mbedtls_ssl_conf_fallback)(conf,MBEDTLS_SSL_IS_NOT_FALLBACK);
            CALL(mbedtls_ssl_conf_dhm_min_bitlen)(conf,2048);
        }
    } else if (mode==TICKETS && i) {
        CALL(mbedtls_ssl_conf_session_tickets_cb)(conf,issue,accept_ticket,&tickets);
    } else if (mode==DATAGRAM) {
        CALL(mbedtls_ssl_conf_handshake_timeout)(conf,3000,9000);
        CALL(mbedtls_ssl_conf_dtls_anti_replay)(conf,MBEDTLS_SSL_ANTI_REPLAY_ENABLED);
        CALL(mbedtls_ssl_conf_dtls_badmac_limit)(conf,8);
        if (i) CALL(mbedtls_ssl_conf_dtls_cookies)(conf,challenge,verify_cookie,&cookies);
    }
    if (i) {
        CALL(mbedtls_ssl_conf_sni)(conf,server_name,&roots);
        CALL(mbedtls_ssl_conf_psk_cb)(conf,identify,psk);
    } else {
        CALL(mbedtls_ssl_conf_session_tickets)(conf,mode==TICKETS ?
            MBEDTLS_SSL_SESSION_TICKETS_ENABLED : MBEDTLS_SSL_SESSION_TICKETS_DISABLED);
        OK(CALL(mbedtls_ssl_conf_psk)(conf,psk,sizeof(psk),identity,sizeof(identity)-1));
    }
    OK(CALL(mbedtls_ssl_setup)(&e->ssl,conf));
    if (mode==CACHE) {
        OK(CALL(mbedtls_ssl_check_curve)(&e->ssl,curves[0]));
        OK(CALL(mbedtls_ssl_check_sig_hash)(&e->ssl,hashes[0]));
    }
    return connect_bio(e);
}

static int handshake(void)
{
    int done[2]={0}, retries=0;
    OK(CALL(mbedtls_ssl_handshake_step)(&side[0].ssl));
    if (!side[0].datagram) {
        /* Drive the first stream record with the independent client and
           server entry points. Defer one write, then buffer only the header.
           The regular handshake must continue with that same buffered input. */
        mbedtls_ssl_context *client=&side[0].ssl,*server=&side[1].ssl;
        OK(CALL(mbedtls_ssl_handshake_server_step)(server));
        EXPECT(server->state==MBEDTLS_SSL_CLIENT_HELLO && !side[1].size);
        side[0].defer_write=1;
        EXPECT(CALL(mbedtls_ssl_handshake_client_step)(client)==MBEDTLS_ERR_SSL_WANT_WRITE);
        size_t pending=client->out_left;
        EXPECT(pending>5 && !side[1].size);
        OK(CALL(mbedtls_ssl_flush_output)(client));
        EXPECT(!client->out_left && side[1].size==pending);
        OK(CALL(mbedtls_ssl_fetch_input)(server,5));
        EXPECT(server->in_left==5 && side[1].size==pending-5);
    }
    /* Trace the public handshake entry once per connection. Subsequent
       calls drive the nonblocking endpoints until both have completed. */
    int (*advance)(mbedtls_ssl_context *)=CALL(mbedtls_ssl_handshake);
    for (int step=0;step<128;step++) {
        int i=step%2;
        if (done[i]) continue;
        endpoint *e=&side[i];
        int rc=advance(&e->ssl);
        if (rc==MBEDTLS_ERR_SSL_WANT_READ || rc==MBEDTLS_ERR_SSL_WANT_WRITE) continue;
        if (rc==MBEDTLS_ERR_SSL_HELLO_VERIFY_REQUIRED && i && e->datagram && !retries) {
            ++retries;
            OK(CALL(mbedtls_ssl_session_reset)(&e->ssl));
            OK(connect_bio(e));
            continue;
        }
        if (rc) { printf("Handshake side %d returned %d\n",i,rc); return 1; }
        done[i]=1;
        if (done[1-i]) return 0;
    }
    puts("Handshake limit reached");
    return 1;
}

static int negotiated(endpoint *e)
{
    const char *version=e->datagram ? "DTLSv1.2" : "TLSv1.2";
    EXPECT(!strcmp(CALL(mbedtls_ssl_get_version)(&e->ssl),version));
    EXPECT(!strcmp(CALL(mbedtls_ssl_get_ciphersuite)(&e->ssl),suite_name));
    const char *protocol=CALL(mbedtls_ssl_get_alpn_protocol)(&e->ssl);
    EXPECT(protocol && !strcmp(protocol,"k64/2"));
    EXPECT(!CALL(mbedtls_ssl_get_peer_cert)(&e->ssl));
    EXPECT(CALL(mbedtls_ssl_get_verify_result)(&e->ssl)==0);
    EXPECT(CALL(mbedtls_ssl_get_max_frag_len)(&e->ssl)==512);
    EXPECT(CALL(mbedtls_ssl_get_max_out_record_payload)(&e->ssl)==512);
    int overhead=CALL(mbedtls_ssl_get_record_expansion)(&e->ssl);
    EXPECT(overhead>0 && overhead+512<1200);
    return 0;
}

static int exchange(endpoint *from,unsigned seed)
{
    unsigned char sent[529],got[529];
    mbedtls_ssl_context *tx=&from->ssl,*rx=&from->peer->ssl;
    for (unsigned i=0;i<sizeof(sent);i++) sent[i]=(unsigned char)(seed+i);
    EXPECT(CALL(mbedtls_ssl_write)(tx,sent,from->datagram ? 512 : sizeof(sent))==512);
    EXPECT(CALL(mbedtls_ssl_read)(rx,got,23)==23);
    EXPECT(CALL(mbedtls_ssl_get_bytes_avail)(rx)==489 && CALL(mbedtls_ssl_check_pending)(rx));
    EXPECT(CALL(mbedtls_ssl_read)(rx,got+23,sizeof(got)-23)==489);
    EXPECT(!CALL(mbedtls_ssl_get_bytes_avail)(rx));
    EXPECT(CALL(mbedtls_ssl_write)(tx,sent+512,17)==17);
    EXPECT(CALL(mbedtls_ssl_read)(rx,got+512,17)==17);
    EXPECT(!memcmp(sent,got,sizeof(sent)));
    return 0;
}

static int close_pair(void)
{
    unsigned char byte;
    if (side->datagram) {
        OK(CALL(mbedtls_ssl_send_alert_message)(&side->ssl,MBEDTLS_SSL_ALERT_LEVEL_WARNING,
                                                MBEDTLS_SSL_ALERT_MSG_CLOSE_NOTIFY));
    } else OK(CALL(mbedtls_ssl_close_notify)(&side->ssl));
    EXPECT(CALL(mbedtls_ssl_read)(&side[1].ssl,&byte,1)==MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY);
    EXPECT(!side[0].size && !side[1].size);
    return 0;
}

static int test_pair(int mode)
{
    unsigned before=identities, sni=names;
    OK(configure(0,mode));
    OK(configure(1,mode));
    OK(handshake());
    EXPECT(identities==before+1 && names>sni);
    OK(negotiated(side));
    OK(negotiated(side+1));
    OK(exchange(side,17));
    OK(exchange(side+1,42));
    if (mode!=DATAGRAM) OK(CALL(mbedtls_ssl_get_session)(&side->ssl,&saved));
    OK(close_pair());
    if (mode==DATAGRAM) {
        EXPECT(challenges && verified);
        puts("DTLS 1.2 cookie and exchange OK");
        return 0;
    }
    for (int i=0;i<2;i++) {
        OK(CALL(mbedtls_ssl_session_reset)(&side[i].ssl));
        OK(connect_bio(&side[i]));
    }
    OK(CALL(mbedtls_ssl_set_session)(&side->ssl,&saved));
    OK(handshake());
    EXPECT(identities==before+1);
    if (mode==CACHE) EXPECT(cache_stores && cache_hits);
    else EXPECT(issued && accepted);
    OK(negotiated(side));
    OK(exchange(side+1,81));
    OK(close_pair());
    puts(mode==CACHE ? "TLS 1.2 cache resume OK" : "TLS 1.2 ticket resume OK");
    return 0;
}

static int test_all(void)
{
    OK(descriptors());
    OK(describe_suite());
    OK(mbedtls_ctr_drbg_seed(&rng,mbedtls_entropy_func,&entropy,identity,sizeof(identity)-1));
    OK(mbedtls_ctr_drbg_random(&rng,psk,sizeof(psk)));
    OK(mbedtls_x509_crt_parse(&roots,(const unsigned char *)mbedtls_test_cas_pem,
                              mbedtls_test_cas_pem_len));
    CALL(mbedtls_ssl_cache_set_timeout)(&cache,120);
    CALL(mbedtls_ssl_cache_set_max_entries)(&cache,2);
    OK(CALL(mbedtls_ssl_ticket_setup)(&tickets,mbedtls_ctr_drbg_random,&rng,
                                      MBEDTLS_CIPHER_AES_256_GCM,120));
    OK(CALL(mbedtls_ssl_cookie_setup)(&cookies,mbedtls_ctr_drbg_random,&rng));
    CALL(mbedtls_ssl_cookie_set_timeout)(&cookies,120);
    for (int mode=CACHE;mode<=DATAGRAM;mode++) {
        memset(side,0,sizeof(side));
        CALL(mbedtls_ssl_session_init)(&saved);
        for (int i=0;i<2;i++) {
            CALL(mbedtls_ssl_init)(&side[i].ssl);
            CALL(mbedtls_ssl_config_init)(&side[i].config);
        }
        int result=test_pair(mode);
        for (int i=0;i<2;i++) {
            CALL(mbedtls_ssl_free)(&side[i].ssl);
            CALL(mbedtls_ssl_config_free)(&side[i].config);
        }
        CALL(mbedtls_ssl_session_free)(&saved);
        if (result) return result;
    }
    return 0;
}

int main(void)
{
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&rng);
    mbedtls_x509_crt_init(&roots);
    CALL(mbedtls_ssl_cache_init)(&cache);
    CALL(mbedtls_ssl_ticket_init)(&tickets);
    CALL(mbedtls_ssl_cookie_init)(&cookies);
    int result=test_all();
    CALL(mbedtls_ssl_cookie_free)(&cookies);
    CALL(mbedtls_ssl_ticket_free)(&tickets);
    CALL(mbedtls_ssl_cache_free)(&cache);
    mbedtls_x509_crt_free(&roots);
    mbedtls_platform_zeroize(psk,sizeof(psk));
    mbedtls_ctr_drbg_free(&rng);
    mbedtls_entropy_free(&entropy);
    return result;
}
