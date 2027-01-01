/* Exercise the clayer HTTP adapter with the guest's actual HTTP.K64. */
#include <clayer/http.h>
#include <assert.h>

/* KTCC's original clayer/http.h covers the first six functions. The
 * remaining four follow http.asm (disconnect has no result). Use typed
 * pointers so -Werror checks the prototypes, not just the symbol names. */
static const struct {
    http_msg *(*get)(const char *, http_msg *, unsigned, const char *);
    http_msg *(*head)(const char *, http_msg *, unsigned, const char *);
    http_msg *(*post)(const char *, http_msg *, unsigned, const char *, const char *, unsigned);
    int (*receive)(http_msg *);
    int (*send)(http_msg *, void *, unsigned);
    int (*free_msg)(http_msg *);
    void (*disconnect)(http_msg *);
    char *(*find_header_field)(const http_msg *, const char *);
    char *(*escape)(const char *, unsigned);
    char *(*unescape)(const char *, unsigned);
} api = {
    http_get, http_head, http_post, http_receive, http_send, http_free,
    http_disconnect, http_find_header_field, http_escape, http_unescape
};

static const char *events[10];
static unsigned calls[10], used;
static void mark(const char *event)
{
    unsigned i;
    for (i = 0; i < used; ++i) if (!strcmp(events[i], event)) break;
    if (i == used) {
        assert(used < 10);
        events[used++] = event;
    }
    ++calls[i];
}

#define CALL(name, ...) (mark("http_" #name), api.name(__VA_ARGS__))
#define http_get(...) CALL(get, __VA_ARGS__)
#define http_head(...) CALL(head, __VA_ARGS__)
#define http_post(...) CALL(post, __VA_ARGS__)
#define http_receive(...) CALL(receive, __VA_ARGS__)
#define http_send(...) CALL(send, __VA_ARGS__)
#define http_free(...) (mark("http_free"), api.free_msg(__VA_ARGS__))
#define http_disconnect(...) CALL(disconnect, __VA_ARGS__)
#define http_find_header_field(...) CALL(find_header_field, __VA_ARGS__)
#define http_escape(...) CALL(escape, __VA_ARGS__)
#define http_unescape(...) CALL(unescape, __VA_ARGS__)

static void report(void)
{
#ifdef HTTP_HOST_TEST
    FILE *log = stdout;
#else
#ifdef K64_HTTP_EXTERNAL
    FILE *log = fopen("/archive.log", "wb");
#else
    FILE *log = fopen("/inline.log", "wb");
#endif
#endif
    assert(log);
    for (unsigned i = 0; i < used; ++i)
        assert(fprintf(log, "CALL %s %u\n", events[i], calls[i]) >= 0);
#ifndef HTTP_HOST_TEST
    assert(!fclose(log));
#endif
}

static char url[128];
static int port;

static const char *at(const char *path)
{
    sprintf(url, "http://10.0.2.2:%d/%s", port, path);
    return url;
}

static void uri_helpers(void)
{
    const char *raw = "Az09-._~ +/%?#\xe4\xb8\xad";
    char *escaped = http_escape(raw, 0);
    assert(escaped && !strcmp(escaped, "Az09-._~%20%2B%2F%25%3F%23%E4%B8%AD"));
    char *plain = http_unescape(escaped, strlen(escaped));
    assert(plain && !strcmp(plain, raw));
    free(plain);
    free(escaped);

    const char bounded[] = {'&', 'x', '='};
    escaped = http_escape(bounded, sizeof(bounded));
    assert(escaped && !strcmp(escaped, "%26x%3D"));
    free(escaped);
    plain = http_unescape("a+%2f%00Btail", 9);
    assert(plain && !memcmp(plain, "a+/\0B", 6));
    free(plain);
    assert(!http_escape(NULL, 0) && !http_unescape(NULL, 0));
    assert(!http_unescape("x%", 0) && !http_unescape("%41", 2));
    assert(!http_unescape("%X0", 0) && !http_unescape("%0X", 0));
}

static void stream(unsigned options, int cancel)
{
    http_msg *m = http_get(at("stream"), NULL, HTTP_FLAG_STREAM | options, NULL);
    assert(m);
    http_long_receive(m);
    assert(m->status == 200 && (m->flags & HTTP_FLAG_CONTENT_LENGTH));
    assert(m->content_length == 7000 && m->content_received == 4096);
    assert(!(m->flags & HTTP_FLAG_GOT_ALL_DATA));
    unsigned char *first = m->content_ptr;
    assert(first && m->buffer_length == 0);
    for (int i = 0; i < 4096; ++i) assert(first[i] == (unsigned char)(i*13));
    if (cancel) {
        http_disconnect(m);
        http_disconnect(m);
        assert(!http_receive(m) && !(m->flags & HTTP_FLAG_CONNECTED));
        assert(!(m->flags & HTTP_FLAG_GOT_ALL_DATA) && m->content_received == 4096);
        assert(m->content_ptr == first && first[4095] == (unsigned char)(4095*13));
        const char *length = http_find_header_field(m, "content-length");
        assert(length && !strncmp(length, "7000\r\n", 6));
        assert(!http_free(m));
        return;
    }
    http_long_receive(m);
    assert(m->content_received == 7000 && (m->flags & HTTP_FLAG_GOT_ALL_DATA));
    unsigned char *second = m->content_ptr;
    if (options & HTTP_FLAG_REUSE_BUFFER) assert(first == second);
    else assert(first != second && first[4095] == (unsigned char)(4095*13));
    for (int i = 4096; i < 7000; ++i) assert(second[i-4096] == (unsigned char)(i*13));
    assert(!http_free(m));
}

static void completed(http_msg *m, unsigned status, int connected)
{
    http_long_receive(m);
    assert(m->status == status);
    assert(m->flags & HTTP_FLAG_GOT_ALL_DATA);
    assert(!(m->flags & HTTP_FLAG_TRANSFER_FAILED));
    assert(!!(m->flags & HTTP_FLAG_CONNECTED) == connected);
    assert(m->http_header && strlen(m->http_header) == m->header_length);
    assert(!http_receive(m) && (m->flags & HTTP_FLAG_GOT_ALL_DATA));
}

/* Larger than both the module's scratch space and the kernel TX ring.
 * Make the POST in pieces from a single mutable source buffer. */
static void upload(void)
{
    const unsigned total = 196619;
    unsigned char data[4093];
    const char *type = "application/octet-stream";
#ifdef HTTP_HOST_TEST
    extern void http_host_legacy(int);
    http_host_legacy(1);
    assert(!http_post(at("old"), NULL, 0, NULL, type, total));
    http_msg *old = http_post(at("old"), NULL, 0, NULL, type, 7);
    assert(old && !http_free(old));
    http_host_legacy(0);
#endif
    http_msg *m = http_post(at("cancel"), NULL, 0, NULL, type, total);
    assert(m && http_send(m, "x", 1) == 1);
    assert(!http_receive(m) && (m->flags & HTTP_FLAG_TRANSFER_FAILED));
    assert(http_send(m, "z", 1) == -1);
    assert(http_post(at("cancel"), m, 0, NULL, type, total) == m);
    http_disconnect(m);
    assert(!http_receive(m));
#ifdef HTTP_HOST_TEST
    extern void http_host_drop(void);
    http_host_drop();
    assert(http_post(at("drop"), m, 0, NULL, type, 65536) == m);
    for (int j = 0; j < 32; ++j) {
        memset(data, j, 2048);
        assert(http_send(m, data, 2048) == 2048);
    }
    http_long_receive(m);
    assert(m->flags & HTTP_FLAG_SOCKET_ERROR);
    assert(m->flags & HTTP_FLAG_TRANSFER_FAILED);
    assert(!(m->flags & (HTTP_FLAG_CONNECTED | HTTP_FLAG_GOT_ALL_DATA)));
#endif
    assert(http_post(at("upload")+7, m, HTTP_FLAG_KEEPALIVE, "X-Test: bulk\r\n",
                     type, total) == m);
    for (unsigned i = 0; i < total;) {
        unsigned n = total-i < sizeof(data) ? total-i : sizeof(data);
        for (unsigned j = 0; j < n; ++j) data[j] = (i+j)*17+9;
        assert(http_send(m, data, n) == n);
        i += n;
    }
    memset(data, 0, sizeof(data));
    completed(m, 201, 1);
    assert(m->content_received == 4 && !memcmp(m->content_ptr, "bulk", 4));
    assert(http_head(at("probe")+5, m, 0, NULL) == m);
    completed(m, 200, 0);
    assert(m->content_length == total && !m->content_received);
    assert(http_post(at("empty"), m, 0, NULL, type, 0) == m);
    assert(http_send(m, data, 1) == -1);
    completed(m, 204, 0);
    assert(http_post(at("cancel"), m, 0, NULL, type, total) == m);
    assert(!http_free(m));
}

static void persistent(int other)
{
    unsigned keep = HTTP_FLAG_KEEPALIVE;
    http_msg *m = http_get(at("ka/chunks"), NULL, keep, NULL);
    assert(m && (m->flags & keep));
    assert(!http_get(at("bad"), m, 0, NULL));
    completed(m, 200, 1);
    assert(!strcmp(m->http_header, "HTTP/1.1 200 A: custom\tstatus  \r\nX-Foo: a \t\r\n"
                   "X-Foo:\tb\r\nConnection: keep-alive, x-close\r\n"
                   "Transfer-Encoding: chunked\r\n\r\n"));
    assert(!http_find_header_field(m, "HTTP/1.1 200 A"));
    assert(!strncmp(http_find_header_field(m, "x-foo"), "a \t\r\n", 5));
    assert(m->content_received == 3 && !memcmp(m->content_ptr, "xyz", 3));
    assert(!http_get(at("bad"), m, keep, "Connection: close\r\n"));
    assert(http_head(at("ka/head"), m, keep | HTTP_FLAG_BLOCK, NULL) == m);
    completed(m, 200, 1);
    assert(!strcmp(m->http_header, "HTTP/1.1 200 \r\nContent-Length: 70\r\n\r\n"));
    assert(m->content_length == 70 && !m->content_received);
    assert(http_post(at("ka/post"), m, keep, NULL, "text/plain", 3) == m);
    assert(http_send(m, "x", 1) == 1 && http_send(m, "\0y", 2) == 2);
    completed(m, 201, 1);
    assert(m->content_received == 2 && !memcmp(m->content_ptr, "ok", 2));
    assert(http_get(at("ka/empty"), m, keep, NULL) == m);
    completed(m, 204, 1);
    assert(!m->content_received && !m->content_length);
    assert(http_get(at("ka/cached"), m, keep, NULL) == m);
    completed(m, 304, 1);
    assert(!m->content_received && m->content_length == 55);
    assert(http_get(at("ka/stream"), m, keep | HTTP_FLAG_STREAM, NULL) == m);
    http_long_receive(m);
    assert(m->content_received == 4096 && !(m->flags & HTTP_FLAG_GOT_ALL_DATA));
    assert(!http_get(at("bad"), m, keep, NULL));
    completed(m, 200, 1);
    assert(m->content_received == 7000 && ((char *)m->content_ptr)[2903] == 'z');
    assert(http_get(at("ka/close"), m, keep, NULL) == m);
    completed(m, 200, 0);
    assert(http_get(at("ka/old"), m, keep, NULL) == m);
    completed(m, 200, 0);
    assert(!strcmp(m->http_header, "HTTP/1.0 200 Old\r\nContent-Length: 0\r\n\r\n"));
    assert(http_get(at("ka/eof"), m, keep, NULL) == m);
    completed(m, 200, 0);
    assert(m->content_received == 3 && !memcmp(m->content_ptr, "end", 3));
    const char *bad[] = {"ka/short", "ka/conflict", "ka/extra"};
    for (int i = 0; i < 3; ++i) {
        assert(http_get(at(bad[i]), m, keep, NULL) == m);
        http_long_receive(m);
        assert(m->flags & HTTP_FLAG_TRANSFER_FAILED);
        assert(!(m->flags & (HTTP_FLAG_CONNECTED | HTTP_FLAG_GOT_ALL_DATA)));
    }
    assert(http_get(at("ka/large"), m, keep, NULL) == m);
    completed(m, 200, 1);
    assert(m->http_header[8191] == 'r' && m->http_header[8192] == '\r');
    assert(http_find_header_field(m, "x")[8188] == 's');
    int saved = port;
    port = other;
    assert(http_get(at("ka/empty"), m, keep, NULL) == m);
    completed(m, 204, 1);
    port = saved;
    assert(http_get(at("ka/empty"), m, keep, NULL) == m);
    completed(m, 204, 1);
    http_disconnect(m);
    assert(!(m->flags & HTTP_FLAG_CONNECTED));
    assert(!strcmp(m->http_header, "HTTP/1.1 204 No Content\r\n\r\n"));
    assert(http_get(at("ka/empty"), m, keep, NULL) == m);
    completed(m, 204, 1);
    assert(http_get(at("ka/empty"), m, 0, NULL) == m);
    completed(m, 204, 0);
#ifdef HTTP_HOST_TEST
    /* A FIN before the first send is safe to reconnect. A late byte
       while a POST is being staged must abort before any data is sent. */
    extern void http_host_idle(int);
    assert(http_get(at("ka/empty"), m, keep, NULL) == m);
    completed(m, 204, 1);
    http_host_idle(1);
    assert(http_get(at("ka/empty"), m, keep, NULL) == m);
    completed(m, 204, 1);
    assert(http_post(at("ka/post"), m, keep, NULL, "text/plain", 3) == m);
    http_host_idle(0);
    assert(http_send(m, "x\0y", 3) == -1);
    assert((m->flags & HTTP_FLAG_TRANSFER_FAILED) && !(m->flags & HTTP_FLAG_CONNECTED));
#endif
    assert(!http_free(m));
}

int main(int argc, char **argv)
{
    assert(argc == 3);
    port = atoi(argv[1]);
    uri_helpers();
    http_disconnect(NULL);
    assert(http_free(NULL) == -1 && !http_receive(NULL));
    assert(http_send(NULL, "x", 1) == -1 && !http_find_header_field(NULL, "x"));
    assert(!http_get(NULL, NULL, 0, NULL));
    assert(!http_get("bad-url", NULL, 0, NULL));
    assert(!http_head("ftp://10.0.2.2/", NULL, 0, NULL));
    assert(!http_get("//10.0.2.2:65536/file", NULL, 0, NULL));
    assert(!http_get(at("bad"), NULL, 0, "A: test\n"));
    assert(!http_get(at("bad"), NULL, 0, "X: ok\r\n\r\n"));
    assert(!http_get(at("bad"), NULL, 0, "ContEnt-LenGth: 2\r\n"));
    assert(!http_post(at("bad"), NULL, 0, NULL, "text/plain\r\nX: bad", 1));
    assert(!http_post(at("bad"), NULL, 0, NULL, "text/plain", 0xffffffffu));
    /* Cancelling an unfinished POST must discard the staged request.
       The same record remains usable for a completely new transfer. */
    http_msg *m = http_post(at("bad"), NULL, 0, NULL, "text/plain", 3);
    assert(m && http_send(m, "x", 1) == 1);
    http_disconnect(m);
    assert(http_send(m, "yz", 2) == -1);
    assert(http_get(at("get?q=1"), m, 0, "X-KTCC: test\r\n") == m);
    assert(m && !http_head(at("bad"), m, 0, NULL));
    assert(!http_find_header_field(m, "x-reply"));
    http_long_receive(m);
    assert(m->status == 200 && (m->flags & HTTP_FLAG_HTTP11));
    assert((m->flags & HTTP_FLAG_GOT_HEADER) && (m->flags & HTTP_FLAG_GOT_ALL_DATA));
    assert((m->flags & HTTP_FLAG_CHUNKED) && !(m->flags & HTTP_FLAG_CONNECTED));
    assert(m->http_header && m->header_length == strlen(m->http_header));
    assert(!strncmp(m->http_header, "HTTP/1.1 200 OK\r\n", 17));
    assert(strstr(m->http_header, "X-Reply: first\r\n"));
    assert(!strstr(m->http_header, "Interim") && !strstr(m->http_header, "Trailer:"));
    assert(http_find_header_field(m, "x-RePlY") == strstr(m->http_header, "first\r\n"));
    char *note = http_find_header_field(m, "x-note");
    assert(note && note == strstr(m->http_header, "two words\r\n"));
    assert(!http_find_header_field(m, "reply") && !http_find_header_field(m, "x-rep"));
    assert(!http_find_header_field(m, "interim") && !http_find_header_field(m, "trailer"));
    assert(m->content_length == 7 && m->content_received == 7);
    assert(!memcmp(m->content_ptr, "ab\0cdef", 7));
    assert(!http_receive(m));
    assert(http_head(at("head"), m, HTTP_FLAG_BLOCK, NULL) == m);
    assert(!http_receive(m) && m->status == 200);
    assert((m->flags & HTTP_FLAG_GOT_ALL_DATA) && m->content_length == 128);
    assert(!http_find_header_field(m, "x-reply"));
    assert(!m->content_ptr && !m->content_received);
    assert(http_post(at("post"), m, 0, "X-Test: post\r\n", "application/octet-stream", 5) == m);
    assert(http_send(m, "too long", 8) == -1);
    assert(http_send(m, "x\0", 2) == 2);
    assert(http_send(m, "123", 3) == 3);
    assert(http_send(m, "!", 1) == -1);
    http_long_receive(m);
    assert(m->status == 201 && m->content_length == 6 && m->content_received == 6);
    assert(!memcmp(m->content_ptr, "posted", 6));
    assert(!http_free(m));
    stream(HTTP_FLAG_BLOCK | HTTP_FLAG_REUSE_BUFFER, 0);
    stream(0, 0);
    stream(HTTP_FLAG_BLOCK, 1);
    m = http_get(at("broken"), NULL, 0, NULL);
    assert(m);
    http_long_receive(m);
    assert((m->flags & HTTP_FLAG_INVALID_HEADER) && (m->flags & HTTP_FLAG_TRANSFER_FAILED));
    assert(!(m->flags & HTTP_FLAG_GOT_ALL_DATA));
    assert(!http_free(m));
    upload();
    persistent(atoi(argv[2]));
    report();
    puts("KTCC HTTP OK");
    return 0;
}
