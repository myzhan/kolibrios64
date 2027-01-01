/* Only the low-level buffered transfers are shared with byte stdio.
   Their callers validate access and select the FILE orientation. */
extern FILE *stdin, *stdout;
int __k64_stream_unread(FILE *,const unsigned char *,unsigned);
size_t __k64_read_buffered(FILE *,char *,size_t);
size_t __k64_write_buffered(FILE *,const char *,size_t);

#define _DEFUN_VOID(name) name(void)
#define _REENT_SMALL_CHECK_INIT(p) ((void)0)
#define CHECK_INIT(p,f) ((void)0)
#define _newlib_flockfile_start(f) ((void)0)
#define _newlib_flockfile_end(f) ((void)0)
#define _newlib_flockfile_exit(f) ((void)0)
#define BUFSIZ IO_SIZE
#define __SORD (BYTE_STREAM|WIDE_STREAM)
#define __SWID WIDE_STREAM
#define ORIENT(f,m) do { if (!((f)->flags & __SORD)) (f)->flags |= (m)>0 ? WIDE_STREAM : BYTE_STREAM; } while (0)

static int wide_access(FILE *f,int access) {
    if (f && (f->flags & access) && fwide(f,1)>0) return 1;
    if (f) f->error=1;
    errno=EINVAL;
    return 0;
}

/* UTF-8 has no shift state between complete scalars. A short read
   from a terminal or a pipe must never request the next character. */
static wint_t wide_read(FILE *fp) {
    mbstate_t state={0};
    wchar_t wc;
    char byte;
    for (;;) {
        if (!__k64_read_buffered(fp,&byte,1)) {
            if (!state.__count || !fp->eof) return WEOF;
            break;
        }
        size_t n=mbrtowc(&wc,&byte,1,&state);
        if (n==(size_t)-2) continue;
        if (n==(size_t)-1) break;
        return (wint_t)wc;
    }
    fp->error=1;
    errno=EILSEQ;
    return WEOF;
}
