#include "trace.h"
/* Exercise the debug exports used by the SDK's MBEDTLS_SSL_DEBUG_* macros.
   Only fixed demo values and the SDK's public test certificates are supplied.
   Never forward callback text to the guest console or filesystem. */
#include <string.h>
#include <mbedtls/certs.h>
#include <mbedtls/debug.h>

#define EXPECT(test) do { if (!(test)) { printf("Debug check failed at line %d\n",__LINE__); return 1; } } while (0)
#define OK(expr) do { int rc=(expr); if (rc) { printf("Debug line %d returned %d\n",__LINE__,rc); return 1; } } while (0)

static const char file[]="sdk-demo.c";
static struct {
    int source_line,level,count,error;
    const char *expected[4];
    int certificates,subjects;
} log_state;

static void capture(void *ctx,int level,const char *name,int line,const char *text)
{
    if (ctx!=&log_state || !name || strcmp(name,file) || !text ||
        level!=log_state.level || line!=log_state.source_line) {
        log_state.error=1;
        return;
    }
    int i=log_state.count++;
    if (i<4 && log_state.expected[i] && !strstr(text,log_state.expected[i]))
        log_state.error=1;
    if (line==70) {
        if (!strncmp(text,"Test CA #",9)) {
            char header[32];
            snprintf(header,sizeof(header),"Test CA #%d:\n",++log_state.certificates);
            if (strcmp(text,header)) log_state.error=1;
        }
        if (strstr(text,"subject name      : C=NL, O=PolarSSL, CN=Polar")) ++log_state.subjects;
    }
}

static void expect_lines(int line,int level,const char *a,const char *b,const char *c,const char *d)
{
    memset(&log_state,0,sizeof(log_state));
    log_state.source_line=line;
    log_state.level=level;
    log_state.expected[0]=a;
    log_state.expected[1]=b;
    log_state.expected[2]=c;
    log_state.expected[3]=d;
}

static int messages(mbedtls_ssl_context *ssl)
{
    expect_lines(10,2,"sample #42\n",NULL,NULL,NULL);
    mbedtls_debug_set_threshold(0);
    CALL(mbedtls_debug_print_msg)(ssl,1,file,10,"disabled");
    EXPECT(!log_state.error && !log_state.count);
    mbedtls_debug_set_threshold(2);
    CALL(mbedtls_debug_print_msg)(ssl,3,file,10,"above threshold");
    EXPECT(!log_state.error && !log_state.count);
    CALL(mbedtls_debug_print_msg)(ssl,2,file,10,"%s #%d","sample",42);
    EXPECT(!log_state.error && log_state.count==1);

    expect_lines(20,1,"demo() returned -42 (-0x002a)\n",NULL,NULL,NULL);
    CALL(mbedtls_debug_print_ret)(ssl,1,file,20,"read",MBEDTLS_ERR_SSL_WANT_READ);
    EXPECT(!log_state.error && !log_state.count);
    CALL(mbedtls_debug_print_ret)(ssl,1,file,20,"demo",-42);
    EXPECT(!log_state.error && log_state.count==1);

    static const unsigned char data[]="0123456789ABCDEF!\n";
    expect_lines(30,2,"dumping 'demo' (18 bytes)\n","0000:  30 31 32","0010:  21 0a",NULL);
    CALL(mbedtls_debug_print_buf)(ssl,2,file,30,"demo",data,sizeof(data)-1);
    EXPECT(!log_state.error && log_state.count==3);
    return 0;
}

static int display_values(mbedtls_ssl_context *ssl,mbedtls_mpi *number,mbedtls_ecdh_context *empty)
{
    OK(mbedtls_mpi_lset(number,42));
    expect_lines(40,2,"value of 'demo' (6 bits)"," 2a\n",NULL,NULL);
    CALL(mbedtls_debug_print_mpi)(ssl,2,file,40,"demo",number);
    EXPECT(!log_state.error && log_state.count==2);

    /* Display the same zero point directly and through an otherwise empty
       context. There is no connection, key generation or key exchange. */
    OK(CALL(mbedtls_ecp_set_zero)(&empty->Qp));
    expect_lines(50,2,"value of 'demo(X)'"," 01\n","value of 'demo(Y)'"," 01\n");
    CALL(mbedtls_debug_print_ecp)(ssl,2,file,50,"demo",&empty->Qp);
    EXPECT(!log_state.error && log_state.count==4);
    expect_lines(60,2,"value of 'ECDH: Qp(X)'"," 01\n","value of 'ECDH: Qp(Y)'"," 01\n");
    CALL(mbedtls_debug_printf_ecdh)(ssl,2,file,60,empty,MBEDTLS_DEBUG_ECDH_QP);
    EXPECT(!log_state.error && log_state.count==4);
    return 0;
}

static int certificates(mbedtls_ssl_context *ssl,mbedtls_x509_crt *chain)
{
    OK(mbedtls_x509_crt_parse(chain,(const unsigned char *)mbedtls_test_cas_pem,
                              mbedtls_test_cas_pem_len));
    /* Check public certificate item labels and types only. */
    int index=0;
    for (mbedtls_x509_crt *crt=chain;crt;crt=crt->next) {
        mbedtls_pk_debug_item items[MBEDTLS_PK_DEBUG_MAX_ITEMS];
        memset(items,0,sizeof(items));
        OK(CALL(mbedtls_pk_debug)(&crt->pk,items));
        if (index<2) {
            EXPECT(items[0].type==MBEDTLS_PK_DEBUG_MPI && !strcmp(items[0].name,"rsa.N"));
            EXPECT(items[1].type==MBEDTLS_PK_DEBUG_MPI && !strcmp(items[1].name,"rsa.E"));
        } else {
            EXPECT(items[0].type==MBEDTLS_PK_DEBUG_ECP && !strcmp(items[0].name,"eckey.Q"));
        }
        ++index;
    }
    EXPECT(index==3);
    expect_lines(70,2,"Test CA #1:\n","cert. version     : 3",NULL,NULL);
    mbedtls_debug_set_threshold(1);
    CALL(mbedtls_debug_print_crt)(ssl,2,file,70,"Test CA",chain);
    EXPECT(!log_state.error && !log_state.count);
    mbedtls_debug_set_threshold(2);
    CALL(mbedtls_debug_print_crt)(ssl,2,file,70,"Test CA",chain);
    EXPECT(!log_state.error && log_state.certificates==index && log_state.subjects==index);
    return 0;
}

static int check(mbedtls_ssl_context *ssl,mbedtls_ssl_config *conf,
                 mbedtls_mpi *number,mbedtls_ecdh_context *empty,mbedtls_x509_crt *chain)
{
    OK(mbedtls_ssl_config_defaults(conf,MBEDTLS_SSL_IS_CLIENT,MBEDTLS_SSL_TRANSPORT_STREAM,
                                    MBEDTLS_SSL_PRESET_DEFAULT));
    CALL(mbedtls_ssl_conf_dbg)(conf,capture,&log_state);
    OK(mbedtls_ssl_setup(ssl,conf));
    OK(messages(ssl));
    OK(display_values(ssl,number,empty));
    return certificates(ssl,chain);
}

int main(void)
{
    mbedtls_ssl_config conf;
    mbedtls_ssl_context ssl;
    mbedtls_x509_crt chain;
    mbedtls_mpi number;
    mbedtls_ecdh_context empty;
    mbedtls_ssl_config_init(&conf);
    mbedtls_ssl_init(&ssl);
    mbedtls_x509_crt_init(&chain);
    mbedtls_mpi_init(&number);
    CALL(mbedtls_ecdh_init)(&empty);
    int status=check(&ssl,&conf,&number,&empty,&chain);
    mbedtls_debug_set_threshold(0);
    CALL(mbedtls_ecdh_free)(&empty);
    mbedtls_mpi_free(&number);
    mbedtls_x509_crt_free(&chain);
    mbedtls_ssl_free(&ssl);
    mbedtls_ssl_config_free(&conf);
    if (!status) puts("Debug thresholds and callbacks OK");
    return status;
}
