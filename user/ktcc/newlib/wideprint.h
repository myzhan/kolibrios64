/* Glue for newlib vfwprintf. Format once, either to a bounded wchar_t
   array or to a wide FILE. Keep stream writes in complete UTF-8 scalars. */
#define _DOTS , ...
#define _REENT_SMALL_CHECK_INIT(p) ((void)0)
#define _stdout_r(p) stdout
#define _free_r(p,b) free(b)
#define _VFWPRINTF_R _vfwprintf_r
#define VFWPRINTF vfwprintf
#define CHAR_MAX 127
typedef unsigned long u_long;
typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned long uintptr_t;
typedef long intmax_t;
void free(void *);
size_t strlen(const char *);
int snprintf(char *,size_t,const char *,...);
extern FILE *stdout;
size_t __k64_write_buffered(FILE *,const char *,size_t);

typedef struct {
    FILE *file;
    wchar_t *next;
    size_t left, used;
    char bytes[512];
} WideOutput;

static int wide_flush(WideOutput *out) {
    size_t bytes=out->used;
    out->used=0;
    if (!bytes) return 0;
    return __k64_write_buffered(out->file,out->bytes,bytes)==bytes ? 0 : EOF;
}

static int wide_append(WideOutput *out,const wchar_t *src,size_t count) {
    if (!out->file) {
        while (count--) {
            wint_t wc=*src++;
            if (wc>0x10ffff || (wc>=0xd800 && wc<=0xdfff)) {
                errno=EILSEQ;
                return EOF;
            }
            if (!out->left) {
                errno=EOVERFLOW;
                return EOF;
            }
            *out->next++=wc;
            --out->left;
        }
        return 0;
    }
    mbstate_t state={0};
    while (count--) {
        if (sizeof(out->bytes)-out->used<MB_LEN_MAX && wide_flush(out)) return EOF;
        if ((wint_t)*src<128) {
            out->bytes[out->used++]=*src++;
            continue;
        }
        size_t n=wcrtomb(out->bytes+out->used,*src++,&state);
        if (n==(size_t)-1) return EOF;
        out->used+=n;
    }
    return 0;
}

/* The CRT already rounds binary64 and x87 values. Format one floating
   field at a time. Its output alphabet in the C locale is ASCII. */
static int wide_float(WideOutput *out,wint_t spec,int flags,wchar_t sign,
                      int width,int prec,va_list ap) {
    char fmt[16], *p=fmt, local[128], *field=local;
    *p++='%';
    if (flags&ALT) *p++='#';
    if (flags&LADJUST) *p++='-';
    if (flags&ZEROPAD) *p++='0';
    if (sign) *p++=sign;
    *p++='*';
    *p++='.';
    *p++='*';
    if (flags&LONGDBL) *p++='L';
    *p++=spec;
    *p=0;
    double d;
    long double ld;
    if (flags&LONGDBL) ld=va_arg(ap,long double);
    else d=va_arg(ap,double);
    size_t capacity=sizeof(local);
    int n;
    for (;;) {
        if (flags&LONGDBL) n=snprintf(field,capacity,fmt,width,prec,ld);
        else n=snprintf(field,capacity,fmt,width,prec,d);
        if (n<0 || (size_t)n<capacity) break;
        if (field!=local) { n=EOF; break; }
        capacity=(size_t)n+1;
        field=malloc(capacity);
        if (!field) { errno=ENOMEM; return EOF; }
    }
    if (n<0) errno=EOVERFLOW;
    wchar_t chunk[128];
    for (int i=0;i<n;) {
        int len=n-i>128 ? 128 : n-i;
        for (int j=0;j<len;++j) chunk[j]=field[i++];
        if (wide_append(out,chunk,len)) { n=EOF; break; }
    }
    if (field!=local) free(field);
    return n;
}

static int wide_format(WideOutput *out,const wchar_t *fmt,va_list ap);
static int _vfwprintf_r(struct _reent *r,FILE *f,const wchar_t *fmt,va_list ap) {
    if (!f || !(f->flags&WR) || fwide(f,1)<=0 || !fmt) {
        if (f) f->error=1;
        errno=EINVAL;
        return EOF;
    }
    WideOutput out={f};
    int n=wide_format(&out,fmt,ap);
    if (wide_flush(&out) || n<0) {
        f->error=1;
        return EOF;
    }
    return n;
}
