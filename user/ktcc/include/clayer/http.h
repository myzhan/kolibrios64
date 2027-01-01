/* KTCC libc.obj/include/clayer/http.h, Magomed Kostoev (2020).
 * The native HTTP.K64 module owns one default TCP connection at a time.
 * Set KEEPALIVE to retain a reusable HTTP/1.1 connection. Pass the
 * completed record to the next request, or disconnect/free it. Without
 * KEEPALIVE the request closes the connection at completion. Large POSTs
 * use heap storage when the transport advertises that capability. */
#ifndef KOLIBRI_HTTP_H
#define KOLIBRI_HTTP_H

#include <sys/dll.h>
#include <clayer/k64_http.h>
#include <stdio.h>
#include <time.h>
#include <ctype.h>

#define HTTP_FLAG_HTTP11          (1u << 0)
#define HTTP_FLAG_GOT_HEADER      (1u << 1)
#define HTTP_FLAG_GOT_ALL_DATA    (1u << 2)
#define HTTP_FLAG_CONTENT_LENGTH  (1u << 3)
#define HTTP_FLAG_CHUNKED         (1u << 4)
#define HTTP_FLAG_CONNECTED       (1u << 5)
#define HTTP_FLAG_KEEPALIVE       (1u << 8)
#define HTTP_FLAG_STREAM          (1u << 9)
#define HTTP_FLAG_REUSE_BUFFER    (1u << 10)
#define HTTP_FLAG_BLOCK           (1u << 11)
#define HTTP_FLAG_INVALID_HEADER  (1u << 16)
#define HTTP_FLAG_NO_RAM          (1u << 17)
#define HTTP_FLAG_SOCKET_ERROR    (1u << 18)
#define HTTP_FLAG_TIMEOUT_ERROR   (1u << 19)
#define HTTP_FLAG_TRANSFER_FAILED (1u << 20)

typedef struct http_msg_s {
    unsigned socket, flags;
    unsigned char *write_ptr;
    unsigned buffer_length;
    unsigned char *chunk_ptr;
    unsigned timestamp, status, header_length;
    void *content_ptr;
    unsigned long content_length, content_received;
    char *http_header;
} http_msg;

/* Define K64_HTTP_EXTERNAL for -lhttp. The default standalone header
 * and the archive share the same transfer layout and implementation.
 * Disconnect leaves the header and body alive until reuse or http_free.
 * Field values point into http_header and end at CRLF, not at a NUL.
 * URI functions return malloc'd strings. Zero length selects ASCIIZ,
 * otherwise length bounds the input, excluding an optional terminator.
 * A malformed or incomplete percent escape makes http_unescape return NULL. */
#if defined(K64_HTTP_EXTERNAL) && !defined(K64_HTTP_IMPLEMENTATION)
http_msg *http_get(const char *, http_msg *, unsigned, const char *);
http_msg *http_head(const char *, http_msg *, unsigned, const char *);
http_msg *http_post(const char *, http_msg *, unsigned, const char *, const char *, unsigned);
int http_send(http_msg *, void *, unsigned);
int http_receive(http_msg *);
void http_disconnect(http_msg *);
int http_free(http_msg *);
char *http_find_header_field(const http_msg *, const char *);
char *http_escape(const char *, unsigned);
char *http_unescape(const char *, unsigned);
#else
#ifdef K64_HTTP_IMPLEMENTATION
#define K64_HTTP_API
#else
#define K64_HTTP_API static inline
#endif

typedef int (*k64_http_op)(struct K64HttpState *);
typedef int (*k64_http_prepare)(struct K64HttpState *, const char *, unsigned);
typedef const char *(*k64_http_status_line)(struct K64HttpState *);
typedef struct k64_http_buffer {
    struct k64_http_buffer *prev;
    unsigned char data[4097];
} k64_http_buffer;
typedef struct {
    http_msg msg;
    struct K64HttpState state;
    ksys_dll_t *module;
    k64_http_op start_fn, receive_fn, stop_fn;
    unsigned remaining, external, offset, last;
    k64_http_buffer *buffers;
} k64_http_transfer;

static inline void k64_http_release_request(k64_http_transfer *t)
{
    if (!t->external) return;
    free(t->state.request);
    t->state.request = NULL;
    t->external = 0;
}

static inline void k64_http_stop(k64_http_transfer *t)
{
    if (t->module) {
        t->stop_fn(&t->state);
        _ksys_dlclose(t->module);
        t->module = NULL;
    }
    k64_http_release_request(t);
    t->msg.flags &= ~HTTP_FLAG_CONNECTED;
}

static inline void k64_http_clear(k64_http_transfer *t)
{
    if (!t->buffers) free(t->msg.content_ptr);
    while (t->buffers) {
        k64_http_buffer *b = t->buffers;
        t->buffers = b->prev;
        free(b);
    }
    free(t->msg.http_header);
    memset(&t->msg, 0, sizeof(t->msg));
}

K64_HTTP_API void http_disconnect(http_msg *msg)
{
    if (msg) k64_http_stop((k64_http_transfer *)msg);
}

K64_HTTP_API int http_free(http_msg *msg)
{
    if (!msg) return -1;
    k64_http_transfer *t = (k64_http_transfer *)msg;
    k64_http_stop(t);
    k64_http_clear(t);
    free(t);
    return 0;
}

/* Match a complete field name on a line boundary. HTTP.K64 preserves the
 * peer's spelling, unlike http.obj which converts field names to lowercase. */
K64_HTTP_API char *http_find_header_field(const http_msg *msg, const char *name)
{
    if (!msg || !(msg->flags & HTTP_FLAG_GOT_HEADER) || !msg->http_header ||
        !name || !*name) return NULL;
    char *end = msg->http_header + msg->header_length;
    char *line = memchr(msg->http_header, '\n', msg->header_length);
    if (!line) return NULL;
    ++line; /* A reason phrase can itself contain a colon. */
    while (line < end) {
        char *lf = memchr(line, '\n', end - line);
        char *limit = lf ? lf : end;
        if (limit > line && limit[-1] == '\r') --limit;
        if (line == limit) break;
        char *p = line;
        const char *key = name;
        while (p < limit && *key && *p != ':' &&
               tolower((unsigned char)*p) == tolower((unsigned char)*key)) {
            ++p;
            ++key;
        }
        if (!*key) {
            while (p < limit && (*p == ' ' || *p == '\t')) ++p;
            if (p < limit && *p == ':') {
                ++p;
                while (p < limit && (*p == ' ' || *p == '\t')) ++p;
                return p;
            }
        }
        if (!lf) break;
        line = lf + 1;
    }
    return NULL;
}

/* http.obj bits_must_escape leaves only ASCII letters, digits and -._~.
 * Encode UTF-8 bytewise and keep '+' distinct from a space. */
K64_HTTP_API char *http_escape(const char *uri, unsigned length)
{
    static const char hex[] = "0123456789ABCDEF";
    if (!uri) return NULL;
    size_t n = length ? strnlen(uri, length) : strlen(uri);
    if (n > ((size_t)-1 - 1) / 3) return NULL;
    char *out = malloc(3*n + 1);
    if (!out) return NULL;
    char *p = out;
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = uri[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '.' || c == '_' || c == '~') {
            *p++ = c;
        } else {
            *p++ = '%';
            *p++ = hex[c >> 4];
            *p++ = hex[c & 15];
        }
    }
    *p = 0;
    return out;
}

static inline int k64_http_hex(unsigned char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

K64_HTTP_API char *http_unescape(const char *uri, unsigned length)
{
    if (!uri) return NULL;
    size_t n = length ? strnlen(uri, length) : strlen(uri);
    char *out = malloc(n + 1);
    if (!out) return NULL;
    char *p = out;
    for (size_t i = 0; i < n; ++i) {
        if (uri[i] != '%') {
            *p++ = uri[i];
            continue;
        }
        if (n - i < 3) goto invalid;
        int hi = k64_http_hex(uri[i+1]), lo = k64_http_hex(uri[i+2]);
        if (hi < 0 || lo < 0) goto invalid;
        *p++ = (hi << 4) | lo;
        i += 2;
    }
    *p = 0;
    return out;
invalid:
    free(out);
    return NULL;
}

/* A caller may append whole fields. Keep request framing under the
 * transport's control and reject early blank lines and split values. */
static inline int k64_http_extra(const char *s)
{
    while (*s) {
        const char *name = s;
        while (*s && *s != ':') {
            if (!isalnum((unsigned char)*s) && !strchr("!#$%&'*+-.^_`|~", *s)) return 0;
            ++s;
        }
        if (!*s || s == name) return 0;
        char key[18];
        size_t n = s - name;
        if (n < sizeof(key)) {
            for (size_t i = 0; i < n; ++i) key[i] = tolower((unsigned char)name[i]);
            key[n] = 0;
            if (!strcmp(key, "content-length") || !strcmp(key, "transfer-encoding") ||
                !strcmp(key, "connection") || !strcmp(key, "host")) return 0;
        }
        while (*s && *s != '\r') {
            if (((unsigned char)*s < 32 && *s != '\t') || *s == 127) return 0;
            ++s;
        }
        if (*s != '\r' || s[1] != '\n') return 0;
        s += 2;
    }
    return 1;
}

/* http.obj accepts host[:port]/path and //host/path. Never strip an
 * explicit protocol, especially https, or bypass the module URL parser. */
static inline int k64_http_prepare_url(k64_http_prepare prep, struct K64HttpState *s,
                                       const char *url, unsigned flags)
{
    if (!strncasecmp(url, "http://", 7) || !strncasecmp(url, "https://", 8))
        return prep(s, url, flags);
    if (url[0] == '/' && url[1] == '/') url += 2;
    else if (!strpbrk(url, ":./")) return -1;
    size_t n = strnlen(url, 4096);
    if (!n || n+7 >= 4096) return -1;
    char *absolute = malloc(n+8);
    if (!absolute) return -1;
    memcpy(absolute, "http://", 7);
    memcpy(absolute+7, url, n+1);
    int result = prep(s, absolute, flags);
    free(absolute);
    return result;
}

static inline http_msg *k64_http_open(const char *url, http_msg *id, unsigned flags,
    const char *extra, int head, const char *type, unsigned length)
{
    k64_http_transfer *t = (k64_http_transfer *)id;
    if (!url || !*url || (t && t->module && !(id->flags & HTTP_FLAG_GOT_ALL_DATA)))
        return NULL;
    if (!extra) extra = "";
    if (!k64_http_extra(extra)) return NULL;
    if (type) {
        if (!*type) return NULL;
        for (const char *p = type; *p; ++p)
            if ((unsigned char)*p < 32 || *p == 127) return NULL;
    }
    if (!t) t = calloc(1, sizeof(*t));
    if (!t) return NULL;
    struct K64HttpState *s = &t->state;
    if (!t->module) {
        ksys_dll_t *lib = _ksys_dlopen("/LIB/HTTP.K64");
        if (!lib) goto fail;
        t->start_fn = (k64_http_op)_ksys_dlsym(lib, "start");
        t->receive_fn = (k64_http_op)_ksys_dlsym(lib, "receive");
        t->stop_fn = (k64_http_op)_ksys_dlsym(lib, "stop");
        if (!t->start_fn || !t->receive_fn || !t->stop_fn) {
            _ksys_dlclose(lib);
            goto fail;
        }
        t->module = lib;
    }
    k64_http_prepare prep = (k64_http_prepare)_ksys_dlsym(t->module, "prepare_ex");
    unsigned options = flags & HTTP_FLAG_KEEPALIVE;
    if (length) options |= K64_HTTP_EXTERNAL_REQUEST;
    if (!prep || k64_http_prepare_url(prep, s, url, options)) goto fail;
    char *r = s->request;
    unsigned n = s->length;
    if (!r || n < 8 || n > s->capacity || memcmp(r, "GET ", 4) ||
        memcmp(r+n-4, "\r\n\r\n", 4)) goto fail;
    n -= 2;
    if (type || head) {
        memmove(r+4, r+3, n-3);
        memcpy(r, type ? "POST" : "HEAD", 4);
        ++n;
    }
    size_t size = strlen(extra);
    if (size > s->capacity-n) goto fail;
    memcpy(r+n, extra, size);
    n += size;
    if (type) {
        int used = snprintf(r+n, s->capacity-n, "Content-Type: %s\r\nContent-Length: %u\r\n",
                            type, length);
        if (used < 0 || (unsigned)used >= s->capacity-n) goto fail;
        n += used;
    }
    if (s->capacity-n < 2) goto fail;
    memcpy(r+n, "\r\n", 2);
    s->length = n+2;
    if (length > s->capacity-s->length) {
        if (!(s->flags & K64_HTTP_EXTERNAL_REQUEST) || length > 0xffffffffu-s->length)
            goto fail;
        char *request = malloc(s->length+length);
        if (!request) goto fail;
        memcpy(request, r, s->length);
        s->request = request;
        s->capacity = s->length+length;
        t->external = 1;
    }
    if (!length && t->start_fn(s)) goto fail;
    k64_http_clear(t);
    t->msg.flags = flags & (HTTP_FLAG_KEEPALIVE | HTTP_FLAG_BLOCK |
                            HTTP_FLAG_STREAM | HTTP_FLAG_REUSE_BUFFER);
    t->msg.timestamp = clock();
    t->remaining = length;
    t->offset = t->last = 0;
    return &t->msg;
fail:
    k64_http_stop(t);
    if (!id) free(t);
    return NULL;
}

K64_HTTP_API http_msg *http_get(const char *url, http_msg *id, unsigned flags, const char *extra)
{
    return k64_http_open(url, id, flags, extra, 0, NULL, 0);
}

K64_HTTP_API http_msg *http_head(const char *url, http_msg *id, unsigned flags, const char *extra)
{
    return k64_http_open(url, id, flags, extra, 1, NULL, 0);
}

K64_HTTP_API http_msg *http_post(const char *url, http_msg *id, unsigned flags,
    const char *extra, const char *type, unsigned length)
{
    return type ? k64_http_open(url, id, flags, extra, 0, type, length) : NULL;
}

K64_HTTP_API int http_send(http_msg *id, void *data, unsigned length)
{
    k64_http_transfer *t = (k64_http_transfer *)id;
    if (!t || !t->module || !t->remaining || !data || length > t->remaining ||
        length > 0x7fffffff) return -1;
    memcpy(t->state.request+t->state.length, data, length);
    t->state.length += length;
    t->remaining -= length;
    if (!t->remaining && t->start_fn(&t->state)) {
        id->flags |= HTTP_FLAG_SOCKET_ERROR | HTTP_FLAG_TRANSFER_FAILED;
        k64_http_stop(t);
        return -1;
    }
    return length;
}

/* Preserve the wire status (including an empty reason), spelling, order,
 * duplicates and whitespace. Only the CRLF separators need restoring. */
static inline int k64_http_header(k64_http_transfer *t)
{
    http_msg *m = &t->msg;
    struct K64HttpState *s = &t->state;
    k64_http_status_line get_line =
        (k64_http_status_line)_ksys_dlsym(t->module, "response_status_line");
    const char *line = get_line ? get_line(s) : NULL;
    if (!line) {
        m->flags |= HTTP_FLAG_INVALID_HEADER;
        return 0;
    }
    size_t length = strlen(line);
    size_t cap = length + 5 + 2*s->fields;
    char *p = m->http_header = malloc(cap);
    if (!p) {
        m->flags |= HTTP_FLAG_NO_RAM;
        return 0;
    }
    memcpy(p, line, length);
    p += length;
    *p++ = '\r';
    *p++ = '\n';
    for (unsigned i = 0; i < s->fields;) {
        size_t n = strlen(s->lines+i);
        memcpy(p, s->lines+i, n);
        p += n;
        *p++ = '\r';
        *p++ = '\n';
        i += n+1;
    }
    strcpy(p, "\r\n");
    m->header_length = p+2-m->http_header;
    m->timestamp = clock();
    return 1;
}

/* A full streaming buffer is returned before consuming any excess bytes
 * from the current native span. The next call resumes from that offset. */
static inline int k64_http_copy(k64_http_transfer *t)
{
    http_msg *m = &t->msg;
    unsigned n = t->state.delivered - t->offset;
    if (m->flags & HTTP_FLAG_STREAM) {
        if (!m->buffer_length) {
            if (!t->buffers || !(m->flags & HTTP_FLAG_REUSE_BUFFER)) {
                k64_http_buffer *b = malloc(sizeof(*b));
                if (!b) return 0;
                b->prev = t->buffers;
                t->buffers = b;
            }
            m->write_ptr = m->content_ptr = t->buffers->data;
            m->buffer_length = 4096;
        }
        if (n > m->buffer_length) n = m->buffer_length;
    } else if (m->buffer_length < n) {
        size_t cap = m->content_received + n;
        if (cap < 4096) cap = 4096;
        else if (m->content_received > 4096) cap = m->content_received * 2;
        void *p = realloc(m->content_ptr, cap+1);
        if (!p) return 0;
        m->content_ptr = p;
        m->write_ptr = (unsigned char *)p + m->content_received;
        m->buffer_length = cap - m->content_received;
    }
    memcpy(m->write_ptr, t->state.span+t->offset, n);
    t->offset += n;
    m->write_ptr += n;
    *m->write_ptr = 0;
    m->buffer_length -= n;
    m->content_received += n;
    m->timestamp = clock();
    return 1;
}

K64_HTTP_API int http_receive(http_msg *m)
{
    k64_http_transfer *t = (k64_http_transfer *)m;
    if (!t || !t->module || (m->flags & HTTP_FLAG_GOT_ALL_DATA)) return 0;
    if (t->remaining) {
        m->flags |= HTTP_FLAG_TRANSFER_FAILED;
        k64_http_stop(t);
        return 0;
    }
    struct K64HttpState *s = &t->state;
    for (;;) {
        if (t->offset == s->delivered) {
            t->offset = 0;
            int result = t->receive_fn(s);
            if (s->flags & HTTP_FLAG_CONNECTED) k64_http_release_request(t);
            m->status = s->status;
            m->flags = (m->flags & 0xf00) | (s->flags & ~HTTP_FLAG_GOT_ALL_DATA);
            if (m->flags & HTTP_FLAG_GOT_HEADER) {
                if (!m->http_header && !k64_http_header(t)) goto failed;
                if (m->flags & HTTP_FLAG_CONTENT_LENGTH) m->content_length = s->expected;
            }
            if (result < 0) goto failed;
            t->last = !result;
        }
        int copied = t->offset < s->delivered;
        if (copied && !k64_http_copy(t)) {
            m->flags |= HTTP_FLAG_NO_RAM;
            goto failed;
        }
        if (t->last && t->offset == s->delivered) {
            if (!(m->flags & HTTP_FLAG_CONTENT_LENGTH)) m->content_length = m->content_received;
            m->flags |= HTTP_FLAG_GOT_ALL_DATA;
            if (!(m->flags & HTTP_FLAG_CONNECTED)) k64_http_stop(t);
            return 0;
        }
        if (copied && (m->flags & HTTP_FLAG_STREAM) && !m->buffer_length) return 0;
        if (!(m->flags & HTTP_FLAG_BLOCK)) return -1;
        if (!s->delivered) k64_call(10, 4, 1, 0, 0);
    }
failed:
    m->flags |= HTTP_FLAG_TRANSFER_FAILED;
    k64_http_stop(t);
    return 0;
}

#undef K64_HTTP_API
#endif

#define http_long_receive(id) do { while (http_receive(id)) k64_call(10, 4, 1, 0, 0); } while (0)
#endif
