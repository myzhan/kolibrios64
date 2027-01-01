/*
 *  SSL client demonstration program
 *
 *  Copyright (C) 2006-2015, ARM Limited, All Rights Reserved
 *  SPDX-License-Identifier: GPL-2.0
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with this program; if not, write to the Free Software Foundation, Inc.,
 *  51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 *  This file is part of mbed TLS (https://tls.mbed.org)
 */
/* K64 uses the native static SDK and a caller-supplied PEM trust file.
 * Run ssl_client1 [ca.pem [host /path port]] or enter the three prompts. */
#include <mbedtls/platform.h>
#include "mbedtls/net_sockets.h"
#include "mbedtls/debug.h"
#include "mbedtls/ssl.h"
#include "mbedtls/entropy.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/error.h"
#define STDIO_MAX_MEM 4096

#include <string.h>

#define SERVER_NAME_SIZE    255
#define SERVER_PORT_SIZE    16
#define REQUEST_URL_SIZE    (STDIO_MAX_MEM-SERVER_NAME_SIZE-64)

static char server_port[SERVER_PORT_SIZE];
static char server_name[SERVER_NAME_SIZE];
static char request_url[REQUEST_URL_SIZE];
static char get_request[STDIO_MAX_MEM];

#define DEBUG_LEVEL 1

static int load_ca(mbedtls_x509_crt *ca, const char *path)
{
    int result = MBEDTLS_ERR_X509_FILE_IO_ERROR;
    FILE *f = fopen(path, "rb");
    if (!f) return result;
    if (fseek(f, 0, SEEK_END) == 0) {
        long size = ftell(f);
        if (size > 0 && size <= 4*1024*1024 && fseek(f, 0, SEEK_SET) == 0) {
            unsigned char *pem = malloc(size + 1);
            if (!pem) result = MBEDTLS_ERR_X509_ALLOC_FAILED;
            else if (fread(pem, 1, size, f) == (size_t)size) {
                pem[size] = 0;
                result = mbedtls_x509_crt_parse(ca, pem, size + 1);
            }
            free(pem);
        }
    }
    fclose(f);
    return result;
}

static void my_debug( void *ctx, int level,
                      const char *file, int line,
                      const char *str )
{
    ((void) level);

    //mbedtls_fprintf( (FILE *) ctx, "%s:%04d: %s", file, line, str );
    //fflush(  (FILE *) ctx  );
    printf("%s:%04d: %s", file, line, str );
}

static int field(char *dest, size_t size, const char *prompt, const char *arg)
{
    if (arg) {
        if (strlen(arg) >= size) return 0;
        strcpy(dest, arg);
    } else {
        puts(prompt);
        if (!fgets(dest, size, stdin)) return 0;
        size_t n = strcspn(dest, "\r\n");
        if (!dest[n] && !feof(stdin)) return 0;
        dest[n] = 0;
    }
    for (char *p = dest; *p; ++p)
        if ((unsigned char)*p <= 32 || *p == 127) return 0;
    return *dest != 0;
}

int main( int argc, char **argv )
{
    if (argc > 2 && argc != 5) {
        puts("usage: ssl_client1 [ca.pem [host /path port]]");
        return 1;
    }
    if (mbedtls_init()) return 1;
    const char *ca_path = argc > 1 ? argv[1] : "/ca.pem";
    if (!field(server_name, sizeof(server_name), "Enter server name : ", argc == 5 ? argv[2] : NULL) ||
        !field(request_url, sizeof(request_url), "Enter request_url : ", argc == 5 ? argv[3] : NULL) ||
        !field(server_port, sizeof(server_port), "Enter server port : ", argc == 5 ? argv[4] : NULL) ||
        request_url[0] != '/' || strspn(server_port, "0123456789") != strlen(server_port) ||
        strlen(server_port) > 5 || atoi(server_port) < 1 || atoi(server_port) > 65535) {
        puts("Invalid host, path or port");
        return 1;
    }
    int n = snprintf(get_request, sizeof(get_request),
        "GET %s HTTP/1.1\r\nHost: %s%s%s\r\nConnection: close\r\n\r\n",
        request_url, server_name, strcmp(server_port, "443") ? ":" : "",
        strcmp(server_port, "443") ? server_port : "");
    if (n <= 0 || n >= (int)sizeof(get_request)) return 1;
    int ret = 1, len;
    int exit_code = MBEDTLS_EXIT_FAILURE;
    mbedtls_net_context server_fd;
    uint32_t flags;
    unsigned char buf[STDIO_MAX_MEM];
    const char *pers = "ssl_client1";
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context ctr_drbg;
    mbedtls_ssl_context ssl;
    mbedtls_ssl_config conf;
    mbedtls_x509_crt cacert;

#if defined(MBEDTLS_DEBUG_C)
   // mbedtls_debug_set_threshold( DEBUG_LEVEL );
#endif

    /*
     * 0. Initialize the RNG and the session data
     */
    mbedtls_net_init( &server_fd );
    mbedtls_ssl_init( &ssl );
    mbedtls_ssl_config_init( &conf );
    mbedtls_x509_crt_init( &cacert );
    mbedtls_ctr_drbg_init( &ctr_drbg );
    mbedtls_printf( "\n  . Seeding the random number generator..." );
    //fflush( stdout );
    mbedtls_entropy_init( &entropy );
    if( ( ret = mbedtls_ctr_drbg_seed( &ctr_drbg, mbedtls_entropy_func, &entropy,
                               (const unsigned char *) pers,
                               strlen( pers ) ) ) != 0 )
    {
        mbedtls_printf( " failed\n  ! mbedtls_ctr_drbg_seed returned %d\n", ret );
        goto exit;
    }

    mbedtls_printf( " ok\n" );

    /*
     * 0. Initialize certificates
     */;
    mbedtls_printf( "  . Loading the CA root certificate ..." );
    //fflush( stdout );

    ret = load_ca(&cacert, ca_path);
    if( ret != 0 )
    {
        mbedtls_printf(" failed to load CA file %s\n", ca_path);
        goto exit;
    }

    mbedtls_printf( " ok (%d skipped)\n", ret );

    /*
     * 1. Start the connection
     */
    mbedtls_printf( "  . Connecting to tcp/%s/%s...", server_name, server_port );
    //fflush( stdout );

    if( ( ret = mbedtls_net_connect( &server_fd, server_name,
                                         server_port, MBEDTLS_NET_PROTO_TCP ) ) != 0 )
    {
        mbedtls_printf( " failed\n  ! mbedtls_net_connect returned %d\n\n", ret );
        goto exit;
    }

    mbedtls_printf( " ok\n" );

    /*
     * 2. Setup stuff
     */
    mbedtls_printf( "  . Setting up the SSL/TLS structure..." );
    //fflush( stdout );

    if( ( ret = mbedtls_ssl_config_defaults( &conf,
                    MBEDTLS_SSL_IS_CLIENT,
                    MBEDTLS_SSL_TRANSPORT_STREAM,
                    MBEDTLS_SSL_PRESET_DEFAULT ) ) != 0 )
    {
        mbedtls_printf( " failed\n  ! mbedtls_ssl_config_defaults returned %d\n\n", ret );
        goto exit;
    }

    mbedtls_printf( " ok\n" );

    mbedtls_ssl_conf_authmode( &conf, MBEDTLS_SSL_VERIFY_REQUIRED );
    mbedtls_ssl_conf_ca_chain( &conf, &cacert, NULL );
    mbedtls_ssl_conf_rng( &conf, mbedtls_ctr_drbg_random, &ctr_drbg );
    mbedtls_ssl_conf_dbg( &conf, my_debug, stdout );

    if( ( ret = mbedtls_ssl_setup( &ssl, &conf ) ) != 0 )
    {
        mbedtls_printf( " failed\n  ! mbedtls_ssl_setup returned %d\n\n", ret );
        goto exit;
    }

    if( ( ret = mbedtls_ssl_set_hostname( &ssl, server_name ) ) != 0 )
    {
        mbedtls_printf( " failed\n  ! mbedtls_ssl_set_hostname returned %d\n\n", ret );
        goto exit;
    }

    mbedtls_ssl_set_bio( &ssl, &server_fd, mbedtls_net_send, mbedtls_net_recv, NULL );
    /*
     * 4. Handshake
     */
    mbedtls_printf( "  . Performing the SSL/TLS handshake..." );
    //fflush( stdout );

    while( ( ret = mbedtls_ssl_handshake( &ssl ) ) != 0 )
    {
        if( ret != MBEDTLS_ERR_SSL_WANT_READ && ret != MBEDTLS_ERR_SSL_WANT_WRITE )
        {
            mbedtls_printf( " failed\n  ! mbedtls_ssl_handshake returned -0x%x\n\n", -ret );
            goto exit;
        }
    }

    mbedtls_printf( " ok\n" );

    /*
     * 5. Verify the server certificate
     */
    mbedtls_printf( "  . Verifying peer X.509 certificate..." );

    if( ( flags = mbedtls_ssl_get_verify_result( &ssl ) ) != 0 )
    {
        char vrfy_buf[512];

        mbedtls_printf( " failed\n" );

        mbedtls_x509_crt_verify_info( vrfy_buf, sizeof( vrfy_buf ), "  ! ", flags );

        mbedtls_printf( "%s\n", vrfy_buf );
        ret = MBEDTLS_ERR_X509_CERT_VERIFY_FAILED;
        goto exit;
    }
    else
        mbedtls_printf( " ok\n" );

    /*
     * 3. Write the GET request
     */
    mbedtls_printf( "  > Write to server:" );
    //fflush( stdout );

    int sent = 0;
    while (sent < n) {
        ret = mbedtls_ssl_write(&ssl, (const unsigned char *)get_request + sent, n - sent);
        if (ret == MBEDTLS_ERR_SSL_WANT_READ || ret == MBEDTLS_ERR_SSL_WANT_WRITE)
            continue;
        if (ret <= 0) goto exit;
        sent += ret;
    }
    mbedtls_printf(" %d bytes written\n\n%s", sent, get_request);

    /*
     * 7. Read the HTTP response
     */
    mbedtls_printf( "  < Read from server:" );
    //fflush( stdout );

    do
    {
        len = sizeof( buf ) - 1;
        memset( buf, 0, sizeof( buf ) );
        ret = mbedtls_ssl_read( &ssl, buf, len );

        if( ret == MBEDTLS_ERR_SSL_WANT_READ || ret == MBEDTLS_ERR_SSL_WANT_WRITE )
            continue;

        if( ret == MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY )
            break;

        if( ret < 0 )
        {
            mbedtls_printf( "failed\n  ! mbedtls_ssl_read returned %d\n\n", ret );
            goto exit;
        }

        if( ret == 0 )
        {
            mbedtls_printf( "\n\nEOF\n\n" );
            break;
        }

        len = ret;
        mbedtls_printf( " %d bytes read\n\n", len );
        if (fwrite(buf, 1, len, stdout) != (size_t)len) goto exit;
    }
    while( 1 );

    mbedtls_ssl_close_notify( &ssl );

    exit_code = MBEDTLS_EXIT_SUCCESS;

exit:
//#ifdef MBEDTLS_ERROR_C
    if( exit_code != MBEDTLS_EXIT_SUCCESS && ret < 0 )
    {
        static char error_buf[100];
        mbedtls_strerror( ret, error_buf, 100 );
        mbedtls_printf("Last error was: %d - %s\n\n", ret, error_buf );
    }
//#endif

    mbedtls_net_free( &server_fd );

    mbedtls_x509_crt_free( &cacert );
    mbedtls_ssl_free( &ssl );
    mbedtls_ssl_config_free( &conf );
    mbedtls_ctr_drbg_free( &ctr_drbg );
    mbedtls_entropy_free( &entropy );


    return( exit_code );
}
