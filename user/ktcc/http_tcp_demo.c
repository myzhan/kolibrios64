/* From programs/develop/ktcc/libc.obj/samples/http_tcp_demo.c. */
#include <clayer/network.h>
#include <sys/socket.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    const char *host = argc > 1 ? argv[1] : "kolibrios.org";
    long port = 80;
    if (argc == 3) {
        char *end;
        port = strtol(argv[2], &end, 10);
        if (*end) port = 0;
    }
    if (argc > 3 || !*host || strlen(host) > 253 || port < 1 || port > 65535) {
        puts("Usage: http_tcp_demo [host [port]]");
        return EXIT_FAILURE;
    }
    for (const char *p = host; *p; ++p)
        if ((unsigned char)*p <= 32 || *p == 127) return EXIT_FAILURE;

    printf("Connecting to %s on port %ld\n", host, port);
    struct addrinfo *addr_info;
    char port_str[16];
    sprintf(port_str, "%ld", port);
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET4;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port_str, &hints, &addr_info) != 0) {
        printf("Host %s not found!\n", host);
        return EXIT_FAILURE;
    }
    printf("IP address of %s is %s\n", host, inet_ntoa(addr_info->ai_addr->sin_addr));

    char request[384];
    int length = snprintf(request, sizeof(request),
        "GET /en/ HTTP/1.1\r\nHost: %s%s%s\r\nConnection: close\r\n\r\n",
        host, port == 80 ? "" : ":", port == 80 ? "" : port_str);
    if (length < 0 || length >= (int)sizeof(request)) {
        freeaddrinfo(addr_info);
        return EXIT_FAILURE;
    }
    printf("request = %s\n", request);

    int status = EXIT_FAILURE;
    int sock = socket(AF_INET4, SOCK_STREAM, IPPROTO_TCP);
    puts("Connecting...");
    if (sock < 0 || connect(sock, addr_info->ai_addr, addr_info->ai_addrlen) != 0) {
        printf("Connection failed, errno = %d\n", errno);
        goto done;
    }
    puts("Connected successfully");
    puts("Sending request...");
    for (int sent = 0; sent < length;) {
        int n = send(sock, request + sent, length - sent, MSG_NOFLAG);
        if (n <= 0) {
            printf("Sending failed, errno = %d\n", errno);
            goto done;
        }
        sent += n;
    }
    puts("Request sent successfully, waiting for response...");

    /* Render the entire response, including fragments after the first read.
       Keep control sequences from changing the terminal state. */
    char buf[512];
    int received = 0;
    for (;;) {
        int n = recv(sock, buf, sizeof(buf), MSG_NOFLAG);
        if (n < 0) {
            printf("Receive failed, errno = %d\n", errno);
            goto done;
        }
        if (!n) break;
        if (!received) printf("Response = ");
        received = 1;
        for (int i = 0; i < n; ++i) {
            unsigned char c = buf[i];
            if ((c < 32 && c != '\r' && c != '\n' && c != '\t') || c == 127)
                buf[i] = '.';
        }
        if (fwrite(buf, 1, n, stdout) != (size_t)n) goto done;
    }
    if (received) {
        puts("\n goodbye)");
        status = EXIT_SUCCESS;
    } else puts("Empty response");
done:
    if (sock >= 0) close(sock);
    freeaddrinfo(addr_info);
    return status;
}
