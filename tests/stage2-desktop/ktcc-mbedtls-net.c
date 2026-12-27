/* The synthetic peer checks the socket transport separately from TLS. */
#include <mbedtls/net_sockets.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    unsigned char reply[32];
    int n=0;
    mbedtls_net_context net;
    mbedtls_net_init(&net);
    if(net.fd!=-1 || mbedtls_net_send(&net,reply,1)!=MBEDTLS_ERR_NET_INVALID_CONTEXT ||
       mbedtls_net_recv(&net,reply,1)!=MBEDTLS_ERR_NET_INVALID_CONTEXT) return 1;
    if(mbedtls_net_connect(&net,"transport.test","4422",MBEDTLS_NET_PROTO_TCP)) return 2;
    if(mbedtls_net_send(&net,(const unsigned char *)"request",7)!=7) return 3;
    while(n<sizeof(reply)) {
        int r=mbedtls_net_recv(&net,reply+n,sizeof(reply)-n);
        if(r<0) return 4;
        if(!r) break;
        n+=r;
    }
    mbedtls_net_free(&net);
    mbedtls_net_free(&net);
    if(net.fd!=-1 || n!=12 || memcmp(reply,"split answer",12)) return 5;
    if(mbedtls_net_connect(&net,"missing.transport.test","4422",MBEDTLS_NET_PROTO_TCP)
       !=MBEDTLS_ERR_NET_UNKNOWN_HOST || net.fd!=-1) return 6;
    puts("Transport OK");
    return 0;
}
