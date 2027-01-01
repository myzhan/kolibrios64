// K64LIB02 SysV ABI. Caller keeps state alive from prepare until stop.
// prepare builds a GET. Append headers/body within capacity before start.
// receive returns 1 pending, 0 complete, -1 failure. Consume delivered bytes
// even on the last successful call. Fields are consecutive NUL-ended lines.
struct K64HttpState {
    char *request;
    unsigned capacity,length;
    unsigned long expected;
    unsigned flags,status,delivered,fields;
    unsigned char span[4096];
    char lines[32768];
};
int prepare(struct K64HttpState *,const char *);
// prepare_ex accepts bit 8 (KEEPALIVE) for direct HTTP/1.1. After a
// successful receive, bit 5 (CONNECTED) means the same state may be
// prepared again on the retained socket. A final request can pass 0.
// For a larger POST, request K64_HTTP_EXTERNAL_REQUEST and verify the
// same bit in flags after prepare_ex. Older modules leave it clear.
// The caller can then replace request with the complete wire request
// and set length = capacity to its size before start. Keep it alive
// until receive reports CONNECTED (done sending), completion or stop.
// Without this opt-in only append within the default capacity as above.
// Always stop the last transfer, including after a failed start.
#define K64_HTTP_EXTERNAL_REQUEST (1u << 24)
int prepare_ex(struct K64HttpState *,const char *,unsigned);
int start(struct K64HttpState *);
int receive(struct K64HttpState *);
int stop(struct K64HttpState *);
// Borrowed until stop. Validated filename after headers or absolute URL
// after a completed 3xx. NULL when no target can be resolved.
const char *response_target(struct K64HttpState *);
// Final status line including the original reason, without CRLF. Borrowed
// until stop or the next prepare. NULL before headers or after adopt.
const char *response_status_line(struct K64HttpState *);

// Receiver side of a WebView download. Pass the decimal pipe reader from
// -wv and keep info alive until stop. Success takes ownership of the reader
// and the transferred default TCP socket. Call receive as usual. Once the
// header flag is set, info and response_target are available. The original
// header lines are not forwarded. There is no prepare/start or second GET.
struct K64HttpHandoff {
    unsigned kind;  // 1 save, 2 view in KIV after successful save
    char url[4096];
};
int adopt(struct K64HttpState *,const char *reader,struct K64HttpHandoff *info);
