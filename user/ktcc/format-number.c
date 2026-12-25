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

/* A finite binary64 is m * 2^e. For negative e, form m * 5^-e and
   move the decimal point. At most 768 significant decimal digits.
   Integer conversion avoids a libm dependency and double rounding. */
static int decimal_digits(unsigned long bits,char *digits,int *point) {
    int e=(bits>>52)&2047;
    unsigned long m=bits&0xfffffffffffffUL;
    if(e) m|=1UL<<52;
    if(!m) { digits[0]='0'; *point=1; return 1; }
    e=(e?e:1)-1075;
    unsigned blocks[86];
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
static size_t decimal_field(out_fct_type out,char *dst,size_t at,size_t cap,
                            double value,unsigned prec,unsigned width,unsigned flags,int exp) {
    union { double f; unsigned long u; } v;
    v.f=value;
    char sign=number_sign(v.u>>63,flags);
    int upper=flags&FLAGS_UPPERCASE;
    if(((v.u>>52)&2047)==2047) {
        const char *word=(v.u&0xfffffffffffffUL)?(upper?"NAN":"nan"):(upper?"INF":"inf");
        return field(out,dst,at,cap,&sign,!!sign,word,3,0,width,flags&~FLAGS_ZEROPAD);
    }
    char digits[770],text[1440];
    int point,len=decimal_digits(v.u,digits,&point);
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
        if(e>=100) text[n++]='0'+e/100;
        text[n++]='0'+e/10%10;
        text[n++]='0'+e%10;
    }
    return field(out,dst,at,cap,&sign,!!sign,text,n,0,width,flags);
}
