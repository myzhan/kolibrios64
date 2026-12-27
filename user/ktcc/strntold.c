/* Adapted from KTCC libc.obj/source/stdlib/strntold.c.
   Copyright (C) 1994 DJ Delorie, see COPYING.DJ for details.
   Strings can rewind an incomplete exponent. Files only have one byte
   of pushback, so a consumed but incomplete prefix fails the match. */
typedef struct {
    const char *text;
    size_t left;
    void *stream;
    int (*peek)(void *);
    void (*take)(void *);
} FloatInput;

static int fp_peek(FloatInput *in) {
    if(!in->left) return -1;
    if(in->stream) return in->peek(in->stream);
    return *in->text?(unsigned char)*in->text:-1;
}
static void fp_take(FloatInput *in) {
    if(in->stream) in->take(in->stream);
    else ++in->text;
    --in->left;
}
static int fp_word(FloatInput *in,const char *word) {
    while(*word) {
        if((fp_peek(in)|32)!=*word++) return 0;
        fp_take(in);
    }
    return 1;
}

typedef union {
    long double value;
    struct {unsigned long m; unsigned short se;} bits;
} Float80;
static long double fp_bits(unsigned long m,unsigned exponent) {
    Float80 x;
    x.bits.m=m;
    x.bits.se=exponent;
    return x.value;
}

/* Retain the leading 64 significant bits and two rounding bits. Scale
   counts powers of two relative to the last bit retained. */
typedef struct {
    unsigned long m;
    long scale;
    int bits,guard,sticky;
} HexInput;
static void fp_digit(HexInput *x,int digit) {
    for(int mask=8;mask;mask>>=1) {
        int bit=!!(digit&mask);
        if(x->bits<64) {
            if(!x->bits && !bit) continue;
            x->m=(x->m<<1)|bit;
            ++x->bits;
        } else {
            if(x->guard<0) x->guard=bit;
            else x->sticky|=bit;
            ++x->scale;
        }
    }
}

/* Round directly to the requested precision, including the subnormal
   boundary. Returning the result in an x87 register is then exact. */
static long double fp_hex(HexInput *x,int precision) {
    unsigned long m=x->m;
    if(!m) return 0;
    int min=precision==24?-149:precision==53?-1074:-16445;
    int max=precision==24?127:precision==53?1023:16383;
    long scale=x->scale;
    int guard=x->guard>0,sticky=x->sticky;
    int bits=x->bits;
    while(bits && (bits>precision || scale<min)) {
        sticky|=guard;
        guard=m&1;
        m>>=1;
        ++scale;
        --bits;
    }
    if(scale<min) {errno=34;return 0;}
    if(guard && (sticky || (m&1))) {
        if(++m==0) {m=1;scale+=64;}
    }
    if(!m) {errno=34;return 0;}
    while(!(m>>63) && scale>-16445) {m<<=1;--scale;}
    long top=scale+63;
    if(top>max) {errno=34;return fp_bits(1UL<<63,32767);}
    if((guard || sticky) && (top<min+precision-1 || !(m>>63))) errno=34;
    return fp_bits(m,(m>>63)?top+16383:0);
}

static int fp_number(FloatInput *in,int precision,long double *out) {
    int c=fp_peek(in),negative=c=='-';
    if(c=='+' || negative) {fp_take(in);c=fp_peek(in);}
    if((c|32)=='i') {
        if(!fp_word(in,"inf")) return 0;
        if((fp_peek(in)|32)=='i') {
            FloatInput save=*in;
            if(!fp_word(in,"inity")) {
                if(in->stream) return 0;
                *in=save;
            }
        }
        *out=fp_bits(1UL<<63,32767|(negative<<15));
        return 1;
    }
    if((c|32)=='n') {
        if(!fp_word(in,"nan")) return 0;
        if(fp_peek(in)=='(') {
            FloatInput save=*in;
            fp_take(in);
            while((c=fp_peek(in))=='_' || (c>='0' && c<='9') ||
                  ((c|32)>='a' && (c|32)<='z')) fp_take(in);
            if(c==')') fp_take(in);
            else if(in->stream) return 0;
            else *in=save;
        }
        *out=fp_bits(3UL<<62,32767|(negative<<15));
        return 1;
    }
    int hex=0,digits=0,point=0,significant=0;
    long double value=0;
    long exponent=0;
    FloatInput zero;
    if(c=='0') {
        fp_take(in);
        digits=1;
        if((fp_peek(in)|32)=='x') {
            zero=*in;
            fp_take(in);
            digits=0;
            hex=1;
        }
    }
    HexInput x={0,0,0,-1,0};
    for(;;) {
        c=fp_peek(in);
        if(c=='.' && !point) point=1;
        else {
            int digit;
            if(c>='0' && c<='9') digit=c-'0';
            else if(hex && (c|32)>='a' && (c|32)<='f') digit=(c|32)-'a'+10;
            else break;
            digits=1;
            if(hex) {
                fp_digit(&x,digit);
                if(point) x.scale-=4;
            } else if(significant<19) {
                value=value*10+digit;
                if(value!=0) ++significant;
                exponent-=point;
            } else exponent+=1-point;
        }
        fp_take(in);
    }
    if(!digits) {
        if(!hex || in->stream) return 0;
        *in=zero;
    } else if((c|32)==(hex?'p':'e')) {
        FloatInput save=*in;
        fp_take(in);
        c=fp_peek(in);
        int minus=c=='-';
        if(c=='+' || minus) {fp_take(in);c=fp_peek(in);}
        if(c<'0' || c>'9') {
            if(in->stream) return 0;
            *in=save;
        } else {
            long power=0;
            while(c>='0' && c<='9') {
                if(power<1000000000000L) power=power*10+(c-'0');
                fp_take(in);
                c=fp_peek(in);
            }
            exponent+=minus?-power:power;
        }
    }
    if(hex) {
        x.scale+=exponent;
        value=fp_hex(&x,precision);
    } else if(value!=0) {
        int divide=exponent<0;
        if(divide) exponent=-exponent;
        long double factor=10;
        while(exponent) {
            if(exponent&1) {
                if(divide) value/=factor;
                else value*=factor;
            }
            exponent>>=1;
            if(exponent) factor*=factor;
        }
        if(precision==24) value=(float)value;
        if(precision==53) value=(double)value;
        if(value==0 || value==value/2) errno=34;
    }
    *out=negative?-value:value;
    return 1;
}

static long double fp_string(const char *s,char **end,size_t n,int precision) {
    if(end) *end=(char *)s;
    while(n && (*s==' ' || (*s>=9 && *s<=13))) { ++s; --n; }
    FloatInput in={s,n,0,0,0};
    long double value;
    if(!fp_number(&in,precision,&value)) return 0;
    if(end) *end=(char *)in.text;
    return value;
}
long double strntold(const char *s,char **end,size_t n) {
    return fp_string(s,end,n,64);
}
