/*
WHOIS port for KolibriOS (Adapted by turbocat2001).
The main code is taken from the site:
https://www.binarytides.com/whois-client-code-in-c-with-linux-sockets/

Adapted from programs/develop/ktcc/libc.obj/samples/whois.c for the
native KTCC socket and console interfaces.
*/
#include <clayer/network.h>
#include <sys/socket.h>
#include <conio.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { HOST_SIZE = 254, MAX_REPLY = 1024 * 1024, MAX_SERVERS = 3 };
enum { STREAM_BEGIN = 6, STREAM_APPEND, STREAM_COMMIT, STREAM_ABORT };
static int staged, write_failed;

/* Preserve an existing report if a later referral fails. */
static void output(const char *text)
{
    size_t left = strlen(text);
    if (write_failed) return;
    if (!staged) {
#ifdef DEBUG
        write_failed = fputs(text, stderr) == EOF;
#else
        write_failed = fputs(text, stdout) == EOF;
#endif
        return;
    }
    while (left) {
        size_t n = left > 16384 ? 16384 : left;
        if (k64_call(11, STREAM_APPEND, (long)text, n, 0)) {
            write_failed = 1;
            return;
        }
        text += n;
        left -= n;
    }
}

static void report(const char *format, ...)
{
    char message[384];
    va_list ap;
    va_start(ap, format);
    int n = vsnprintf(message, sizeof(message), format, ap);
    va_end(ap);
    if (n < 0 || n >= (int)sizeof(message)) write_failed = 1;
    else output(message);
}

static void show_help(void)
{
    puts("Usage: whois <host> [-f <file>]\n");
    puts(" host         Connect to server host");
    puts(" -f file      Redirecting output to file\n");
    puts("Example: whois google.com -f my.txt");
}

static int starts_with(const char *text, const char *prefix)
{
    while (*prefix)
        if (tolower((unsigned char)*text++) != *prefix++) return 0;
    return 1;
}

/* Accept only a DNS name, including when it comes from a remote reply. */
static int hostname(char *dest, const char *text)
{
    size_t length = strlen(text);
    if (length && text[length-1] == '.') --length;
    if (!length || length >= HOST_SIZE) return 0;
    int label = 0;
    for (size_t i = 0; i < length; ++i) {
        int c = tolower((unsigned char)text[i]);
        if (c == '.') {
            if (!label || text[i-1] == '-') return 0;
            label = 0;
        } else {
            if (!isalnum(c) && !(c == '-' && label)) return 0;
            if (++label > 63) return 0;
        }
    }
    if (!label || text[length-1] == '-') return 0;
    for (size_t i = 0; i < length; ++i) dest[i] = tolower((unsigned char)text[i]);
    dest[length] = 0;
    return 1;
}

/* Parse complete lines after reassembly. Prefer the registrar field to
   registry information repeated elsewhere in the same result. */
static int referral(char *response, char *next)
{
    int rank = 0;
    char *line = strtok(response, "\r\n");
    while (line) {
        while (*line == ' ' || *line == '\t') ++line;
        int priority = 0;
        if (starts_with(line, "registrar whois server:")) {
            line += 23;
            priority = 3;
        } else if (starts_with(line, "whois server:")) {
            line += 13;
            priority = 2;
        } else if (starts_with(line, "whois:") || starts_with(line, "refer:")) {
            line += 6;
            priority = 1;
        } else if (starts_with(line, "whois.")) priority = 1;
        if (priority > rank) {
            while (*line == ' ' || *line == '\t') ++line;
            if (starts_with(line, "whois://")) line += 8;
            size_t n = strlen(line);
            while (n && (line[n-1] == ' ' || line[n-1] == '\t')) line[--n] = 0;
            if (hostname(next, line)) rank = priority;
        }
        line = strtok(NULL, "\r\n");
    }
    return rank;
}

static char *whois_query(const char *server, const char *query)
{
    struct addrinfo hints, *addr_info;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET4;
    hints.ai_socktype = SOCK_STREAM;
    report("\nResolving: %s ...\n", server);
    if (getaddrinfo(server, "43", &hints, &addr_info)) {
        output("Failed\n");
        return NULL;
    }
    report("Found ip: %s \n", inet_ntoa(addr_info->ai_addr->sin_addr));
    int sock = socket(AF_INET4, SOCK_STREAM, IPPROTO_TCP);
    char *response = NULL;
    if (sock < 0 || connect(sock, addr_info->ai_addr, addr_info->ai_addrlen) < 0) {
        report("connect failed, errno = %d\n", errno);
        goto fail;
    }

    report("\nQuerying for: %s ...\n", query);
    char message[HOST_SIZE + 2];
    int length = snprintf(message, sizeof(message), "%s\r\n", query);
    if (length < 0 || length >= (int)sizeof(message)) goto fail;
    for (int sent = 0; sent < length;) {
        int n = send(sock, message + sent, length - sent, MSG_NOFLAG);
        if (n <= 0) {
            report("send failed, errno = %d\n", errno);
            goto fail;
        }
        sent += n;
    }

    size_t used = 0, capacity = 4096;
    char buffer[1500];
    response = malloc(capacity);
    if (!response) goto fail;
    for (;;) {
        int n = recv(sock, buffer, sizeof(buffer), MSG_NOFLAG);
        if (n < 0) {
            report("recv failed, errno = %d\n", errno);
            goto fail;
        }
        if (!n) break;
        if (used + n > MAX_REPLY || memchr(buffer, 0, n)) goto fail;
        if (used + n + 1 > capacity) {
            capacity = capacity < MAX_REPLY ? capacity * 2 : MAX_REPLY + 1;
            char *grown = realloc(response, capacity);
            if (!grown) goto fail;
            response = grown;
        }
        memcpy(response + used, buffer, n);
        used += n;
    }
    if (!used) goto fail;
    response[used] = 0;
    output("Done\n");
    close(sock);
    freeaddrinfo(addr_info);
    return response;
fail:
    if (sock >= 0) close(sock);
    freeaddrinfo(addr_info);
    free(response);
    return NULL;
}

static int get_whois_data(const char *domain)
{
    const char *ext = strrchr(domain, '.');
    ext = ext ? ext + 1 : domain;
    char servers[MAX_SERVERS][HOST_SIZE];
    strcpy(servers[0], "whois.iana.org");
    for (int hop = 0; hop < MAX_SERVERS; ++hop) {
        if (hop == 1) report("\nTLD Whois server is : %s\n", servers[hop]);
        if (hop == 2) report("\nRegistrar Whois server is : %s\n", servers[hop]);
        char *response = whois_query(servers[hop], hop ? domain : ext);
        if (!response) {
            puts("Whois query failed");
            return EXIT_FAILURE;
        }
        if (!hop) output("\n\nResponse is:\n\n");
        /* Preserve the raw text in files. Suppress terminal escape sequences. */
        if (!staged) {
            for (char *p = response; *p; ++p) {
                unsigned char c = *p;
                if ((c < 32 && c != '\r' && c != '\n' && c != '\t') || c == 127)
                    *p = '.';
            }
        }
        output(response);
        if (write_failed) {
            free(response);
            return EXIT_FAILURE;
        }
        int follow = hop + 1 < MAX_SERVERS && referral(response, servers[hop+1]);
        free(response);
        if (!follow) {
            if (!hop) report("\nTLD whois server for %s not found\n", ext);
            break;
        }
        for (int i = 0; i <= hop; ++i)
            if (!strcmp(servers[i], servers[hop+1])) return EXIT_SUCCESS;
    }
    return EXIT_SUCCESS;
}

int main(int argc, char **argv)
{
    if (argc != 2 && !(argc == 4 && !strcmp(argv[2], "-f"))) {
        show_help();
        return argc == 1 ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    const char *host = argv[1];
    if (starts_with(host, "http://")) host += 7;
    else if (starts_with(host, "https://")) host += 8;
    if (starts_with(host, "www.")) host += 4;
    char domain[HOST_SIZE];
    if (!hostname(domain, host)) {
        puts("Invalid domain");
        return EXIT_FAILURE;
    }
    if (argc == 4) {
        if (k64_call(11, STREAM_BEGIN, (long)argv[3], 0, 0)) {
            printf("Error writing to file: '%s' !\n", argv[3]);
            return EXIT_FAILURE;
        }
        staged = 1;
    } else {
        con_init();
        con_set_title("Whois");
    }
    int status = get_whois_data(domain);
    if (write_failed) status = EXIT_FAILURE;
    if (staged) {
        if (!status && k64_call(11, STREAM_COMMIT, 0, 0, 0)) {
            puts("Whois report commit failed");
            status = EXIT_FAILURE;
        }
        if (status) k64_call(11, STREAM_ABORT, 0, 0, 0);
    }
    return status;
}
