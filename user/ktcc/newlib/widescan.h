/* Stream and string adapters for the original newlib vfwscanf parser.
   Retain a single scalar until accepted. Only the stream adapter needs
   to push it back, even after several conversions or a failed match. */
#define _WANT_IO_C99_FORMATS
#define _NO_POS_ARGS
#define FLOATING_POINT
#define GET_ARG(n, ap, type) va_arg(ap, type)
#define _REENT_SMALL_CHECK_INIT(p) ((void)0)
#define CHECK_INIT(p,f) ((void)0)
#define _stdin_r(p) stdin
#define VFWSCANF vfwscanf
#define _VFWSCANF_R _vfwscanf_r
#define __SVFWSCANF_R __svfwscanf_r
typedef long intmax_t;
typedef unsigned long uintptr_t;
extern FILE *stdin;
int __k64_fp_number(FloatInput *,int,long double *);

/* NEWLIB_FLAGS */
typedef struct {
    FILE *file;
    const wchar_t *str;
    size_t used;
    wint_t next;
    int pending, failed;
} WideInput;

static wint_t wide_peek(WideInput *in) {
    if (!in->pending) {
        if (in->file) {
            in->next=fgetwc(in->file);
            if (in->next==WEOF && in->file->error) in->failed=1;
        } else {
            wint_t c=*in->str;
            if (c>0x10ffff || (c>=0xd800 && c<=0xdfff)) {
                errno=EILSEQ;
                in->failed=1;
                c=0;
            }
            in->next=c ? c : WEOF;
        }
        in->pending=1;
    }
    return in->next;
}

static void wide_take(void *opaque) {
    WideInput *in=opaque;
    if (!in->file) ++in->str;
    ++in->used;
    in->pending=0;
}

static void wide_spaces(WideInput *in) {
    while (wide_peek(in)!=WEOF && iswspace(in->next)) wide_take(in);
}

static int wide_fp_peek(void *opaque) {
    wint_t c=wide_peek(opaque);
    return c<128 ? (int)c : -1;
}

static int wide_member(const wchar_t *p,const wchar_t *end,wint_t c) {
    while (p<end) {
        wint_t a=*p++, b=a;
        if (end-p>=2 && p[0]=='-' && (wint_t)p[1]>=a) {
            b=p[1];
            p+=2;
        }
        if (c>=a && c<=b) return 1;
    }
    return 0;
}

/* In fwscanf even the narrow destinations have a width measured in
   input wide characters. Each one can generate up to MB_CUR_MAX bytes.
   Never request a further scalar once the width has been reached. */
static int wide_text(WideInput *in,int kind,int flags,size_t width,
                     const wchar_t *first,const wchar_t *end,int inverse,va_list ap) {
    if (!width) width=kind==CT_CHAR ? 1 : (size_t)-1;
    wchar_t *wide=NULL;
    char *bytes=NULL;
    if (!(flags&SUPPRESS)) {
        if (flags&LONG) wide=va_arg(ap,wchar_t *);
        else bytes=va_arg(ap,char *);
    }
    mbstate_t state={0};
    size_t count=0;
    while (count<width) {
        wint_t c=wide_peek(in);
        if (c==WEOF) {
            if (!count || in->failed || kind==CT_CHAR) return EOF;
            break;
        }
        if (kind==CT_STRING && iswspace(c)) break;
        if (kind==CT_CCL && wide_member(first,end,c)==inverse) break;
        if (wide) *wide++=c;
        if (bytes) {
            size_t len=wcrtomb(bytes,c,&state);
            if (len==(size_t)-1) return EOF;
            bytes+=len;
        }
        wide_take(in);
        ++count;
    }
    if (!count) return 0;
    if (kind!=CT_CHAR) {
        if (wide) *wide=0;
        if (bytes) *bytes=0;
    }
    return 1;
}

/* Reuse newlib's radix and prefix state machine. Accumulate in LP64
   directly to avoid truncating fields to a fixed temporary string. */
static int wide_integer(WideInput *in,int flags,size_t width,int base,
                        int signed_value,unsigned long *result) {
    if (!width) width=(size_t)-1;
    int negative=0, overflow=0;
    unsigned long value=0;
    size_t count=0;
    /* NEWLIB_BASEFIX */
    flags |= SIGNOK | NDIGITS | NZDIGITS;
    while (count<width) {
        wint_t c=wide_peek(in);
        /* NEWLIB_DIGITS */
        break;
    ok:
        if (c=='-' || c=='+') negative=c=='-';
        else if (c=='x' || c=='X') flags|=NDIGITS;
        else {
            unsigned digit=c<='9'? c-'0' : (c|32)-'a'+10;
            if (value>(ULONG_MAX-digit)/base) overflow=1;
            value=value*base+digit;
        }
        wide_take(in);
        ++count;
    }
    if (flags&NDIGITS) return 0;
    if (signed_value && (overflow || value>(unsigned long)LONG_MAX+negative)) {
        errno=ERANGE;
        *result=negative ? (unsigned long)LONG_MIN : LONG_MAX;
    } else if (overflow) {
        errno=ERANGE;
        *result=ULONG_MAX;
    } else *result=negative ? 0UL-value : value;
    return 1;
}

static int wide_scan(WideInput *in,const wchar_t *fmt,va_list ap) {
    wint_t c,wi;
    size_t width;
    int flags,base=0,signed_value=0,nassigned=0;
    const wchar_t *ccls=NULL,*ccle=NULL;
    int cclcompl=0;
    char *cp;
    short *sp;
    int *ip;
    long *lp;
    long long *llp;
    if (!fmt) { errno=EINVAL; return EOF; }
    /* NEWLIB_FORMAT */
        if (!(flags&NOSKIP)) wide_spaces(in);
        if (wide_peek(in)==WEOF) goto input_failure;
        if (c==CT_INT) {
            unsigned long res;
            if (!wide_integer(in,flags,width,base,signed_value,&res)) goto match_failure;
            if (flags&SUPPRESS) continue;
            /* NEWLIB_STORE */
        } else if (c==CT_FLOAT) {
            int precision=flags&LONGDBL ? 64 : flags&LONG ? 53 : 24;
            FloatInput source={NULL,width ? width : (size_t)-1,in,wide_fp_peek,wide_take};
            long double value;
            if (!__k64_fp_number(&source,precision,&value)) goto match_failure;
            if (flags&SUPPRESS) continue;
            if (flags&LONGDBL) *va_arg(ap,long double *)=value;
            else if (flags&LONG) *va_arg(ap,double *)=value;
            else *va_arg(ap,float *)=value;
        } else {
            int ok=wide_text(in,c,flags,width,ccls,ccle,cclcompl,ap);
            if (ok==EOF) goto input_failure;
            if (!ok) goto match_failure;
            if (flags&SUPPRESS) continue;
        }
        ++nassigned;
    }
input_failure:
    return nassigned ? nassigned : EOF;
match_failure:
all_done:
    return nassigned;
}

static int __svfwscanf_r(struct _reent *r,FILE *f,const wchar_t *fmt,va_list ap) {
    if (!f || !(f->flags&RD) || fwide(f,1)<=0) {
        if (f) f->error=1;
        errno=EINVAL;
        return EOF;
    }
    WideInput in={f};
    int result=wide_scan(&in,fmt,ap);
    if (in.pending && in.next!=WEOF && ungetwc(in.next,f)==WEOF) {
        f->error=1;
        return EOF;
    }
    return result;
}

static int _vswscanf_r(struct _reent *r,const wchar_t *str,const wchar_t *fmt,va_list ap) {
    if (!str) { errno=EINVAL; return EOF; }
    WideInput in={NULL,str};
    return wide_scan(&in,fmt,ap);
}
