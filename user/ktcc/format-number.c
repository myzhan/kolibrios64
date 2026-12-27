/* Emit signs and base prefixes before width padding, without storing
   padding in the original formatter's small conversion buffers. */
static size_t field(out_fct_type out,char *dst,size_t at,size_t cap,
                    const char *prefix,unsigned pre,const char *s,unsigned len,
                    unsigned zeros,unsigned width,unsigned flags) {
    unsigned n=pre+zeros+len;
    unsigned pad=width>n?width-n:0;
    if(!(flags&FLAGS_LEFT)) {
        if(flags&FLAGS_ZEROPAD) zeros+=pad;
        else for(unsigned i=0;i<pad;i++) out(' ',dst,at++,cap);
    }
    for(unsigned i=0;i<pre;i++) out(prefix[i],dst,at++,cap);
    for(unsigned i=0;i<zeros;i++) out('0',dst,at++,cap);
    for(unsigned i=0;i<len;i++) out(s[i],dst,at++,cap);
    if(flags&FLAGS_LEFT) for(unsigned i=0;i<pad;i++) out(' ',dst,at++,cap);
    return at;
}
static char number_sign(int neg,unsigned flags) {
    return neg?'-':flags&FLAGS_PLUS?'+':flags&FLAGS_SPACE?' ':0;
}
static size_t _ntoa_format(out_fct_type out,char *dst,size_t at,size_t cap,
                           char *s,size_t len,int negative,unsigned base,
                           unsigned prec,unsigned width,unsigned flags) {
    char prefix[2];
    prefix[0]=number_sign(negative,flags);
    unsigned pre=prefix[0]?1:0;
    if(flags&FLAGS_HASH) {
        if(base==8) {
            if(prec<=len && (!len || s[len-1]!='0')) prec=len+1;
        } else if(base==16 || base==2) {
            prefix[0]='0';
            prefix[1]=base==2?'b':flags&FLAGS_UPPERCASE?'X':'x';
            pre=2;
        }
    }
    for(unsigned i=0;i<len/2;i++) {
        char c=s[i]; s[i]=s[len-i-1]; s[len-i-1]=c;
    }
    return field(out,dst,at,cap,prefix,pre,s,len,prec>len?prec-len:0,width,flags);
}

/* A finite binary64 or x87 number is m * 2^e. For negative e, form
   m * 5^-e and move the decimal point. Avoid rounding via double. */
static int decimal_digits(unsigned long m,int e,unsigned *blocks,char *digits,int *point) {
    if(!m) { digits[0]='0'; *point=1; return 1; }
    int n=0,scale=e<0?-e:0;
    while(m) { blocks[n++]=m%1000000000; m/=1000000000; }
    int steps=e<0?-e:e;
    while(steps) {
        int k=steps>12?12:steps;
        unsigned factor=1;
        steps-=k;
        while(k--) factor*=e<0?5:2;
        unsigned long carry=0;
        for(int i=0;i<n;i++) {
            carry+=(unsigned long)blocks[i]*factor;
            blocks[i]=carry%1000000000;
            carry/=1000000000;
        }
        if(carry) blocks[n++]=carry;
    }
    int len=0;
    while(n) {
        unsigned v=blocks[--n];
        for(unsigned div=100000000;div;div/=10) {
            unsigned digit=v/div;
            if(len || digit) digits[len++]='0'+digit;
            v%=div;
        }
    }
    *point=len-scale;
    return len;
}
static int round_digits(char *s,int n,int keep,int *point) {
    if(keep>=n) return n;
    int up=0;
    if(keep>=0) {
        up=s[keep]>'5';
        if(s[keep]=='5') {
            up=keep && (s[keep-1]&1);
            for(int i=keep+1;i<n;i++) if(s[i]!='0') up=1;
        }
    }
    if(up) {
        int i=keep;
        while(i && s[i-1]=='9') s[--i]='0';
        if(i) ++s[i-1];
        else { s[0]='1'; ++*point; return 1; }
    }
    if(keep<=0) { s[0]='0'; *point=1; return 1; }
    return keep;
}
/* binary64 has 52 fraction bits. The explicit integer bit of the
   x87 significand shares its leading hex digit with three fraction bits.
   Keep the minimum normal exponent for subnormals. */
static size_t hex_field(out_fct_type out,char *dst,size_t at,size_t cap,
                        unsigned long m,int e,char sign,unsigned prec,
                        unsigned width,unsigned flags) {
    int upper=flags&FLAGS_UPPERCASE;
    const char *hex=upper?"0123456789ABCDEF":"0123456789abcdef";
    unsigned digits=flags&FLAGS_LONG_DOUBLE?15:13;
    e=m?e+4*(int)digits:0;
    if(!(flags&FLAGS_PRECISION)) {
        while(digits && !(m&15)) { m>>=4; --digits; }
        prec=digits;
    } else if(prec<digits) {
        unsigned drop=4*(digits-prec);
        unsigned long half=1UL<<(drop-1),tail=m&((1UL<<drop)-1);
        m>>=drop;
        if(tail>half || (tail==half && (m&1))) ++m;
        digits=prec;
        /* A rounded x87 leading digit can carry past f. */
        if((m>>(4*digits))==16) { m>>=4; e+=4; }
    }
    char prefix[3],text[1074+10];
    unsigned pre=0,n=0;
    if(sign) prefix[pre++]=sign;
    prefix[pre++]='0';
    prefix[pre++]=upper?'X':'x';
    text[n++]=hex[m>>(digits*4)];
    if(prec || (flags&FLAGS_HASH)) text[n++]='.';
    for(unsigned i=0;i<prec;i++)
        text[n++]=i<digits?hex[(m>>(4*(digits-i-1)))&15]:'0';
    text[n++]=upper?'P':'p';
    text[n++]=e<0?'-':'+';
    if(e<0) e=-e;
    int div=1;
    while(div<=e/10) div*=10;
    for(;div;div/=10) text[n++]='0'+e/div%10;
    return field(out,dst,at,cap,prefix,pre,text,n,0,width,flags);
}

static size_t float_field(out_fct_type out,char *dst,size_t at,size_t cap,
                            va_list va,unsigned prec,unsigned width,unsigned flags,int exp) {
    unsigned long m;
    int e,negative,special,nan;
    if(flags&FLAGS_LONG_DOUBLE) {
        /* x86-64 SysV passes the padded 80-bit value on the stack. */
        union { long double ld; struct { unsigned long mant; unsigned short se; } x; } v;
        v.ld=va_arg(va,long double);
        m=v.x.mant;
        negative=v.x.se>>15;
        e=v.x.se&32767;
        special=e==32767;
        nan=m!=0x8000000000000000UL;
        e=(e?e:1)-16446;
    } else {
        union { double f; unsigned long u; } v;
        v.f=va_arg(va,double);
        m=v.u&0xfffffffffffffUL;
        negative=v.u>>63;
        e=(v.u>>52)&2047;
        special=e==2047;
        nan=m!=0;
        if(e) m|=1UL<<52;
        e=(e?e:1)-1075;
    }
    char sign=number_sign(negative,flags);
    int upper=flags&FLAGS_UPPERCASE;
    if(special) {
        const char *word=nan?(upper?"NAN":"nan"):(upper?"INF":"inf");
        return field(out,dst,at,cap,&sign,!!sign,word,3,0,width,flags&~FLAGS_ZEROPAD);
    }
    if(flags&FLAGS_HEX_FLOAT)
        return hex_field(out,dst,at,cap,m,e,sign,prec,width,flags);
    /* Common range fits on the stack. x87 extremes require at most
       11515 significant digits or 4933 integer digits plus precision. */
    unsigned small[86],*large=0;
    char buf[780],tmp[1440],*digits=buf,*text=tmp;
    if(m && (e < -1074 || e > 971)) {
        large=malloc(1280*sizeof(unsigned)+11520+6040);
        if(!large) return (size_t)-1;
        digits=(char *)(large+1280);
        text=digits+11520;
    }
    int point,len=decimal_digits(m,e,large?large:small,digits,&point);
    int general=flags&FLAGS_ADAPT_EXP;
    int p=(flags&FLAGS_PRECISION)?prec:6;
    if(general && !p) p=1;
    len=round_digits(digits,len,general?p:exp?p+1:point+p,&point);
    if(general) {
        exp=point-1 < -4 || point>p;
        p-=exp?1:point;
        if(!(flags&FLAGS_HASH)) {
            while(len>1 && digits[len-1]=='0') len--;
            int useful=len-(exp?1:point);
            if(p>useful) p=useful>0?useful:0;
        }
    }
    int w=exp?1:point,n=0;
    if(w<=0) text[n++]='0';
    for(int i=0;i<w;i++) text[n++]=i<len?digits[i]:'0';
    if(p || (flags&FLAGS_HASH)) text[n++]='.';
    for(int i=w;i<w+p;i++) text[n++]=i>=0 && i<len?digits[i]:'0';
    if(exp) {
        int e=point-1;
        text[n++]=upper?'E':'e';
        text[n++]=e<0?'-':'+';
        if(e<0) e=-e;
        if(e>=1000) text[n++]='0'+e/1000;
        if(e>=100) text[n++]='0'+e/100%10;
        text[n++]='0'+e/10%10;
        text[n++]='0'+e%10;
    }
    at=field(out,dst,at,cap,&sign,!!sign,text,n,0,width,flags);
    if(large) free(large);
    return at;
}
