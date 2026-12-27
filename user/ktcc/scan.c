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
    while(isspace(scan_peek(in))) scan_take(in);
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
           (in->file || isxdigit(in->text[in->used+1]))) {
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

static int scan_float(ScanInput *in,unsigned width,long double *out) {
    if(!in->file) {
        /* Preserve strntold's rollback of an incomplete exponent for sscanf. */
        const char *start=(const char *)in->text+in->used;
        char *end;
        *out=strntold(start,&end,width);
        in->used+=end-start;
        return end!=start;
    }
    /* Keep the same 19 significant digits as strntold. Fold the decimal
       point and discarded digits into the exponent, so even a very long
       field has bounded storage. Only strntold does floating-point scaling. */
    char token[48];
    int c=scan_peek(in),negative=c=='-',digits=0,point=0,n=0;
    long exponent=0;
    if(negative || c=='+') { scan_take(in); --width; }
    while(width) {
        c=scan_peek(in);
        if(c=='.' && !point) point=1;
        else if(isdigit(c)) {
            digits=1;
            if(n<19) {
                if(n || c!='0') token[n++]=c;
                exponent-=point;
            } else exponent+=1-point;
        } else break;
        scan_take(in);
        --width;
    }
    if(!digits) return 0;
    if(width && (scan_peek(in)=='e' || scan_peek(in)=='E')) {
        /* A stream can return only one byte. An incomplete exponent is
           a matching failure after its prefix, leaving the delimiter. */
        scan_take(in);
        --width;
        int minus=width && scan_peek(in)=='-';
        if(width && (minus || scan_peek(in)=='+')) { scan_take(in); --width; }
        if(!width || !isdigit(scan_peek(in))) return 0;
        long power=0;
        while(width && isdigit(scan_peek(in))) {
            if(power<10000000000L) power=power*10+(scan_peek(in)-'0');
            scan_take(in);
            --width;
        }
        exponent+=minus?-power:power;
    }
    if(!n) token[n++]='0';
    if(exponent) n+=snprintf(token+n,sizeof(token)-n,"e%ld",exponent);
    *out=strntold(token,0,n);
    if(negative) *out=-*out;
    return 1;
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

static int scan_fields(ScanInput *in,const char *format,__va_list_struct *ap) {
    const char *p=format;
    int converted=0;
    while(*p) {
        unsigned char ch=*p++;
        if(isspace(ch)) { scan_space(in); continue; }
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
        while(isdigit((unsigned char)*p)) {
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
        if(!width) width=ch=='c'?1:~0U;
        if(ch=='c' || ch=='s' || ch=='[') {
            unsigned long map[4];
            if(rank!=rank_int) break; /* no wide-character runtime */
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
                if(ch=='s' && isspace(c)) break;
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
        if(ch=='f' || ch=='F' || ch=='e' || ch=='E' || ch=='g' || ch=='G') {
            scan_space(in);
            if(scan_peek(in)<0) goto input_failure;
            long double v;
            if(!scan_float(in,width,&v)) break;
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
    ScanInput in={file,0,0,scan_empty};
    int result=scan_fields(&in,format,ap);
    if(in.pending>=0) ungetc(in.pending,file);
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
