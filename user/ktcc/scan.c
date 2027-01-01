/* Adapted from KTCC libc.obj/source/stdio/{scanf,fscanf,sscanf,vsscanf}.c for the
   freestanding LP64 runtime. All destinations use general-register slots. */
enum scan_rank {
    rank_char=-2, rank_short=-1, rank_int=0, rank_long=1,
    rank_longlong=2, rank_ptr=3
};

/* Look ahead only on demand. In particular, a width-limited conversion
   must finish without waiting for another byte from the terminal.
   used counts consumed bytes, never the pending character. */
typedef struct {
    FILE *file;
    const unsigned char *text;
    size_t used;
    int pending;
} ScanInput;
enum { scan_empty=-2 };
static int scan_peek(ScanInput *in) {
    if(!in->file) {
        int c=in->text[in->used];
        return c?c:-1;
    }
    if(in->pending==scan_empty) in->pending=fgetc(in->file);
    return in->pending;
}
static void scan_take(ScanInput *in) {
    ++in->used;
    in->pending=scan_empty;
}
static void scan_space(ScanInput *in) {
    while(libc_space(scan_peek(in))) scan_take(in);
}
static void *scan_arg(__va_list_struct *ap) {
    return *(void **)__va_arg(ap,__va_gen_reg,8,8);
}
static void scan_store(void *dst,int rank,unsigned long value) {
    switch(rank) {
    case rank_char: *(unsigned char *)dst=value; break;
    case rank_short: *(unsigned short *)dst=value; break;
    case rank_int: *(unsigned int *)dst=value; break;
    case rank_long: *(unsigned long *)dst=value; break;
    case rank_longlong: *(unsigned long long *)dst=value; break;
    case rank_ptr: *(void **)dst=(void *)value; break;
    }
}

/* KTCC's strntoumax equivalent. The sign and prefix count against width.
   Work directly on the source so even an unbounded field needs no copy. */
static int scan_integer(ScanInput *in,unsigned width,int base,unsigned long *out) {
    int c=scan_peek(in),minus=c=='-',digits=0;
    if(minus || c=='+') { scan_take(in); --width; }
    if(width && scan_peek(in)=='0') {
        scan_take(in);
        --width;
        digits=1;
        if(width>=2 && (!base || base==16) &&
           (scan_peek(in)=='x' || scan_peek(in)=='X') &&
           (in->file || libc_hex(in->text[in->used+1]))) {
            scan_take(in);
            --width;
            base=16;
            digits=0;
        } else if(!base) base=8;
    }
    if(!base) base=10;
    unsigned long value=0;
    while(width && (c=scan_peek(in))>=0) {
        int digit=digit_value(c);
        if(digit>=base) break;
        value=value*base+digit;
        digits=1;
        scan_take(in);
        --width;
    }
    if(!digits) return 0;
    *out=minus?-value:value;
    return 1;
}

static int scan_fp_peek(void *arg) {return scan_peek(arg);}
static void scan_fp_take(void *arg) {scan_take(arg);}
static int scan_float(ScanInput *in,unsigned width,int rank,long double *out) {
    int precision=rank==rank_int?24:rank==rank_long?53:64;
    if(!in->file) {
        const char *start=(const char *)in->text+in->used;
        char *end;
        *out=fp_string(start,&end,width,precision);
        in->used+=end-start;
        return end!=start;
    }
    FloatInput source={0,width,in,scan_fp_peek,scan_fp_take};
    return fp_number(&source,precision,out);
}

/* Build the byte-class bitmap, including a leading literal ']' and
   inclusive ranges. Return the next format character after the set. */
static const char *scan_set(const char *p,unsigned long *map) {
    int inverse=*p=='^';
    if(inverse) ++p;
    memset(map,0,4*sizeof(*map));
    if(!*p) return 0;
    do {
        unsigned first=(unsigned char)*p++,last=first;
        if(*p=='-' && p[1] && p[1]!=']' && (unsigned char)p[1]>=first) {
            last=(unsigned char)p[1];
            p+=2;
        }
        for(unsigned i=first;i<=last;++i) map[i/64]|=1UL<<(i%64);
    } while(*p && *p!=']');
    if(!*p) return 0;
    if(inverse) for(int i=0;i<4;++i) map[i]=~map[i];
    return p+1;
}

/* Decode one scalar, keeping its bytes for a possible scanset mismatch.
   A non-continuation after a bad prefix belongs to the next read. */
static int scan_utf8(ScanInput *in,unsigned char *raw) {
    int c=scan_peek(in);
    if(c<0) return -1;
    raw[0]=c;
    scan_take(in);
    if(c<128) return c;
    if(c<0xc2 || c>0xf4) return -1;
    int n=c<0xe0?2:c<0xf0?3:4;
    int value=c&(0x7f>>n);
    for(int i=1;i<n;++i) {
        c=scan_peek(in);
        if((c&0xc0)!=0x80) return -1;
        raw[i]=c;
        scan_take(in);
        value=(value<<6)|(c&63);
    }
    if((n==3 && value<0x800) || (n==4 && value<0x10000) ||
       (value>=0xd800 && value<=0xdfff) || value>0x10ffff) return -1;
    return value;
}

/* Walk ranges in the format instead of allocating a Unicode bitmap.
   Validate the complete set once before consuming any input. */
static int scan_wide_set(const char *set,const char **after,int scalar) {
    int inverse=*set=='^',found=0;
    ScanInput fmt={0,(const unsigned char *)set+inverse,0,scan_empty};
    unsigned char raw[4];
    do {
        int first=scan_utf8(&fmt,raw),last=first;
        if(first<0) return -1;
        if(scan_peek(&fmt)=='-' && fmt.text[fmt.used+1]!=']') {
            size_t mark=fmt.used;
            scan_take(&fmt);
            last=scan_utf8(&fmt,raw);
            if(last<0) return -1;
            if(last<first) { fmt.used=mark; last=first; }
        }
        if(first<=scalar && scalar<=last) found=1;
    } while(scan_peek(&fmt)!=']');
    if(after) *after=(const char *)fmt.text+fmt.used+1;
    return found!=inverse;
}

static int scan_fields(ScanInput *in,const char *format,__va_list_struct *ap) {
    const char *p=format;
    int converted=0;
    while(*p) {
        unsigned char ch=*p++;
        if(libc_space(ch)) { scan_space(in); continue; }
        if(ch!='%' || *p=='%') {
            if(ch=='%') ++p;
            if(scan_peek(in)<0) goto input_failure;
            if(scan_peek(in)!=ch) break;
            scan_take(in);
            continue;
        }
        int suppress=*p=='*';
        if(suppress) ++p;
        unsigned width=0;
        while(libc_digit((unsigned char)*p)) {
            unsigned digit=*p++-'0';
            width=width>(~0U-digit)/10?~0U:width*10+digit;
        }
        int rank=rank_int;
        switch(*p) {
        case 'h': ++p; rank=rank_short; if(*p=='h') { ++p; rank=rank_char; } break;
        case 'l': ++p; rank=rank_long; if(*p=='l') { ++p; rank=rank_longlong; } break;
        case 'z': case 't': ++p; rank=rank_long; break;
        case 'j': case 'L': case 'q': ++p; rank=rank_longlong; break;
        }
        ch=*p++;
        if(ch=='n') {
            if(!suppress) scan_store(scan_arg(ap),rank,in->used);
            continue;
        }
        if(ch=='C' || ch=='S') { ch+='a'-'A'; rank=rank_long; }
        if(!width) width=ch=='c'?1:~0U;
        if(rank==rank_long && (ch=='c' || ch=='s' || ch=='[')) {
            const char *set=p;
            if(ch=='[' && scan_wide_set(set,&p,-1)<0) break;
            if(ch=='s') scan_space(in);
            if(scan_peek(in)<0) goto input_failure;
            int *dst=suppress?0:scan_arg(ap);
            unsigned count=0;
            while(count<width && scan_peek(in)>=0) {
                if(ch=='s' && libc_space(scan_peek(in))) break;
                unsigned char raw[4];
                size_t mark=in->used;
                int scalar=scan_utf8(in,raw);
                if(scalar<0) {
                    errno=EILSEQ;
                    if(in->file) in->file->error=1;
                    goto input_failure;
                }
                if(ch=='[' && !scan_wide_set(set,0,scalar)) {
                    if(in->file && !__k64_stream_unread(in->file,raw,in->used-mark))
                        goto input_failure;
                    in->used=mark;
                    break;
                }
                if(dst) dst[count]=scalar;
                ++count;
            }
            if(ch=='c' && count<width) goto input_failure;
            if(!count) break;
            if(!suppress) {
                if(ch!='c') dst[count]=0;
                ++converted;
            }
            continue;
        }
        if(ch=='c' || ch=='s' || ch=='[') {
            unsigned long map[4];
            if(rank!=rank_int) break;
            if(ch=='[') {
                p=scan_set(p,map);
                if(!p) break;
            }
            if(ch=='s') scan_space(in);
            if(scan_peek(in)<0) goto input_failure;
            char *dst=suppress?0:scan_arg(ap);
            size_t start=in->used;
            while(width && scan_peek(in)>=0) {
                unsigned c=scan_peek(in);
                if(ch=='s' && libc_space(c)) break;
                if(ch=='[' && !(map[c/64]&(1UL<<(c%64)))) break;
                if(dst && in->file) dst[in->used-start]=c;
                scan_take(in);
                --width;
            }
            if(ch=='c' && width) goto input_failure;
            if(in->used==start) break;
            if(!suppress) {
                if(!in->file) memcpy(dst,in->text+start,in->used-start);
                if(ch!='c') dst[in->used-start]=0;
                ++converted;
            }
            continue;
        }
        if(ch=='a' || ch=='A' || ch=='f' || ch=='F' || ch=='e' || ch=='E' || ch=='g' || ch=='G') {
            scan_space(in);
            if(scan_peek(in)<0) goto input_failure;
            long double v;
            if(!scan_float(in,width,rank,&v)) break;
            if(!suppress) {
                void *dst=scan_arg(ap);
                if(rank==rank_int) *(float *)dst=v;
                else if(rank==rank_long) *(double *)dst=v;
                else if(rank==rank_longlong) *(long double *)dst=v;
                else break;
                ++converted;
            }
            continue;
        }
        int base;
        switch(ch) {
        case 'p': case 'P': rank=rank_ptr; base=16; break;
        case 'i': base=0; break;
        case 'd': case 'u': base=10; break;
        case 'o': base=8; break;
        case 'x': case 'X': base=16; break;
        default: return converted;
        }
        scan_space(in);
        if(scan_peek(in)<0) goto input_failure;
        unsigned long value;
        if(!scan_integer(in,width,base,&value)) break;
        if(!suppress) {
            scan_store(scan_arg(ap),rank,value);
            ++converted;
        }
    }
    return converted;
input_failure:
    return converted?converted:-1;
}
int vfscanf(FILE *file,const char *format,__va_list_struct *ap) {
    if(!byte_stream(file)) return -1;
    ScanInput in={file,0,0,scan_empty};
    int result=scan_fields(&in,format,ap);
    if(in.pending>=0) {
        unsigned char byte=in.pending;
        __k64_stream_unread(file,&byte,1);
    }
    return result;
}
int vscanf(const char *format,__va_list_struct *ap) {
    return vfscanf(stdin,format,ap);
}
int vsscanf(const char *buffer,const char *format,__va_list_struct *ap) {
    ScanInput in={0,(const unsigned char *)buffer,0,scan_empty};
    return scan_fields(&in,format,ap);
}
int fscanf(FILE *file,const char *format,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return vfscanf(file,format,&ap);
}
int scanf(const char *format,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return vscanf(format,&ap);
}
int sscanf(const char *s,const char *format,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return vsscanf(s,format,&ap);
}
