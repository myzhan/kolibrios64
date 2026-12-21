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
int start(struct K64HttpState *);
int receive(struct K64HttpState *);
int stop(struct K64HttpState *);
// Borrowed until stop. Validated filename after headers or absolute URL
// after a completed 3xx. NULL when no target can be resolved.
const char *response_target(struct K64HttpState *);
