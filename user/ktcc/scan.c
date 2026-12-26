/* Adapted from KTCC libc.obj/source/stdio/{sscanf,vsscanf}.c for the
   freestanding LP64 runtime. All destinations use general-register slots. */
enum scan_rank {
    rank_char=-2, rank_short=-1, rank_int=0, rank_long=1,
    rank_longlong=2, rank_ptr=3
};

static const char *skipspace(const char *p) {
    while(isspace((unsigned char)*p)) ++p;
    return p;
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
static const char *scan_integer(const char *q,unsigned width,int base,unsigned long *out) {
    int minus=*q=='-';
    if(minus || *q=='+') { ++q; --width; }
    if(width>=3 && (!base || base==16) && q[0]=='0' &&
       (q[1]=='x' || q[1]=='X') && isxdigit((unsigned char)q[2])) {
        q+=2;
        width-=2;
        base=16;
    }
    if(!base) base=*q=='0'?8:10;
    const char *start=q;
    unsigned long value=0;
    while(width) {
        int digit=digit_value((unsigned char)*q);
        if(digit>=base) break;
        value=value*base+digit;
        ++q;
        --width;
    }
    if(q==start) return 0;
    *out=minus?-value:value;
    return q;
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

int vsscanf(const char *buffer,const char *format,__va_list_struct *ap) {
    const char *p=format,*q=buffer;
    int converted=0;
    while(*p) {
        char ch=*p++;
        if(isspace((unsigned char)ch)) { q=skipspace(q); continue; }
        if(ch!='%' || *p=='%') {
            if(ch=='%') ++p;
            if(!*q) goto input_failure;
            if(*q!=ch) break;
            ++q;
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
            if(!suppress) scan_store(scan_arg(ap),rank,q-buffer);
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
            if(ch=='s') q=skipspace(q);
            if(!*q) goto input_failure;
            const char *start=q;
            while(width && *q) {
                unsigned c=(unsigned char)*q;
                if(ch=='s' && isspace(c)) break;
                if(ch=='[' && !(map[c/64]&(1UL<<(c%64)))) break;
                ++q;
                --width;
            }
            if(ch=='c' && width) goto input_failure;
            if(q==start) break;
            if(!suppress) {
                char *dst=scan_arg(ap);
                memcpy(dst,start,q-start);
                if(ch!='c') dst[q-start]=0;
                ++converted;
            }
            continue;
        }
        if(ch=='f' || ch=='F' || ch=='e' || ch=='E' || ch=='g' || ch=='G') {
            q=skipspace(q);
            if(!*q) goto input_failure;
            char *tail;
            long double v=strntold(q,&tail,width);
            if(tail==q) break;
            q=tail;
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
        q=skipspace(q);
        if(!*q) goto input_failure;
        unsigned long value;
        q=scan_integer(q,width,base,&value);
        if(!q) break;
        if(!suppress) {
            scan_store(scan_arg(ap),rank,value);
            ++converted;
        }
    }
    return converted;
input_failure:
    return converted?converted:-1;
}
int sscanf(const char *s,const char *format,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return vsscanf(s,format,&ap);
}
