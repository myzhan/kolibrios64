/* SPDX-License-Identifier: BSD-2-Clause
 * XD Pascal System services embedded in each translation unit. Keep this
 * independent of the installed C headers. Only the KTCC CRT is required. */
#ifndef XDPK_RUNTIME_H
#define XDPK_RUNTIME_H

extern long k64_call(long,long,long,long,long);
extern int k64_write(const char *,unsigned long);
extern int getchar(void);
extern void exit(int);

/* XD Pascal strings are arrays [1..256] of Char, terminated by #0.
 * Keep character arrays and PAnsiChar compatible with the same layout. */
typedef struct { unsigned char data[256]; } xp_string;

static unsigned xp_length(const xp_string *s) {
    unsigned n=0;
    while(n<255 && s->data[n]) n++;
    return n;
}
static int xp_strlen(xp_string s) { return xp_length(&s); }

static xp_string xp_bytes(const char *src,unsigned n) {
    xp_string s={{0}};
    if(n>255) n=255;
    if(src) for(unsigned i=0;i<n && src[i];i++) s.data[i]=(unsigned char)src[i];
    return s;
}
static xp_string xp_str(const char *src) { return xp_bytes(src,255); }
static xp_string xp_chrstr(int ch) {
    xp_string s={{0}};
    s.data[0]=ch;
    return s;
}
static xp_string xp_concat(xp_string a,xp_string b) {
    unsigned n=xp_length(&a);
    for(unsigned i=0;n<255 && b.data[i];i++) a.data[n++]=b.data[i];
    a.data[n]=0;
    return a;
}
static xp_string xp_copy(xp_string s,int first,int count) {
    if(first<1) first=1;
    if(count<=0 || first>255) return xp_str("");
    int left=256-first;
    return xp_bytes((const char *)s.data+first-1,count<left?count:left);
}
static int xp_cmp(xp_string a,xp_string b) {
    for(unsigned i=0;i<255;i++) {
        if(a.data[i]!=b.data[i]) return (int)a.data[i]-b.data[i];
        if(!a.data[i]) break;
    }
    return 0;
}
static int xp_upcase(unsigned char ch) {
    return ch>='a' && ch<='z'?ch-32:ch;
}

extern void *malloc(unsigned long);
extern void free(void *);
extern void *memmove(void *,const void *,unsigned long);
extern void *memset(void *,int,unsigned long);
extern double sin(double),cos(double),exp(double),sqrt(double),log(double),atan(double);

/* Cache successful module loads. A failed probe can be retried if a
 * library is installed later in the process lifetime. */
static void *xp_export(long *module,const char *path,const char *name) {
    if(*module<0) *module=k64_call(10,23,(long)path,0,0);
    if(*module<0) return 0;
    long p=k64_call(10,29,*module,(long)name,0);
    return p>0?(void *)p:0;
}

static int xp_argc;
static char **xp_argv;
static int xp_console;
static unsigned xp_seed=1;
static unsigned char xp_input[4096];
static unsigned xp_start,xp_end;
static int xp_after_cr,xp_input_eof;

static void xp_init(int argc,char **argv) {
    xp_argc=argc;
    xp_argv=argv;
    xp_console=k64_call(14,2,0,0,0)==1;
    xp_start=xp_end=0;
    xp_after_cr=xp_input_eof=0;
}

static int xp_paramcount(void) { return xp_argc>0 ? xp_argc-1 : 0; }
static xp_string xp_paramstr(int i) {
    return xp_str(i>=0 && i<xp_argc ? xp_argv[i] : "");
}
static void xp_halt(int status) { exit(status); }
static int xp_index(long index,long low,long high) {
    if(index<low || index>high) xp_halt(201);
    return (int)(index-low);
}

static int xp_gettickcount(void) {
    return (unsigned long)k64_call(13,164,0,0,0)/1000000UL;
}
typedef struct { unsigned char day,month; unsigned short year; } xp_tfiledate;
typedef struct { unsigned char seconds,minutes,hours,zero; } xp_tfiletime;
typedef struct {
    int attributes,flags;
    xp_tfiletime creationtime; xp_tfiledate creationdate;
    xp_tfiletime accesstime; xp_tfiledate accessdate;
    xp_tfiletime modifytime; xp_tfiledate modifydate;
    int sizelo,sizehi;
} xp_tfileattributes;
#ifdef XP_FILES
typedef struct xp_file xp_file;
static xp_file *xp_output;
static void xp_filewrite(const char *,int);
static void xp_write(const char *src,int n) {
    if(xp_output) xp_filewrite(src,n);
    else k64_write(src,n);
}
#else
#define xp_write k64_write
#endif
static void xp_newline(void) { xp_write("\r\n",2); }

/* TERM supplies raw bytes. Echo and edit the current line before exposing
 * it to Read, then keep the terminator available for a following ReadLn.
 * Defer the LF test after CR so Enter never waits for a second key. */
static int xp_peek(void) {
    if(xp_start<xp_end) return xp_input[xp_start];
    xp_start=xp_end=0;
    while(!xp_input_eof) {
        int ch=getchar();
        if(ch<0 || (ch==4 && xp_console)) { xp_input_eof=1; break; }
        if(xp_after_cr) {
            xp_after_cr=0;
            if(ch=='\n') continue;
        }
        if(ch=='\r' || ch=='\n') {
            xp_after_cr=ch=='\r';
            xp_input[xp_end++]='\n';
            if(xp_console) xp_newline();
            break;
        }
        if(xp_console && (ch==8 || ch==127)) {
            if(xp_end) {
                xp_end--;
                k64_write("\b \b",3);
            }
        } else if(xp_end+1<sizeof xp_input) {
            xp_input[xp_end++]=ch;
            if(xp_console) k64_write((const char *)xp_input+xp_end-1,1);
        }
    }
    return xp_end?xp_input[0]:-1;
}

static int xp_readchar(void) {
    int ch=xp_peek();
    if(ch<0) return 0;
    xp_start++;
    return ch;
}

static void xp_readln(void) {
    while(xp_peek()>=0 && xp_readchar()!='\n') {}
}

static int xp_readint(void) {
    int ch;
    while((ch=xp_peek())>=0 && ch<=32) xp_start++;
    int negative=ch=='-';
    if(negative || ch=='+') xp_start++;
    unsigned value=0;
    while((ch=xp_peek())>='0' && ch<='9') {
        value=value*10+(ch-'0');
        xp_start++;
    }
    return (int)(negative?0u-value:value);
}

static xp_string xp_readstr(void) {
    xp_string s={{0}};
    int ch,n=0;
    while((ch=xp_peek())>=0 && ch!='\n') {
        if(n<255) s.data[n++]=ch;
        xp_start++;
    }
    return s;
}

static void xp_fieldwrite(const char *src,int n,int width) {
    static const char spaces[]="                                ";
    if(width>255) width=255;
    while(width>n) {
        int count=width-n>32?32:width-n;
        xp_write(spaces,count);
        width-=count;
    }
    if(n) xp_write(src,n);
}
static void xp_putstr(xp_string s,int width) {
    xp_fieldwrite((const char *)s.data,xp_length(&s),width);
}
static void xp_putchar(int ch,int width) {
    char c=ch;
    xp_fieldwrite(&c,1,width);
}
static void xp_putbool(int flag,int width) {
    xp_fieldwrite(flag?"TRUE":"FALSE",flag?4:5,width);
}

static xp_string xp_integer_text(long number) {
    char digits[24];
    int i=sizeof digits;
    unsigned long n=number<0 ? 0UL-(unsigned long)number : (unsigned long)number;
    do {
        digits[--i]='0'+n%10;
        n/=10;
    } while(n);
    if(number<0) digits[--i]='-';
    return xp_bytes(digits+i,sizeof digits-i);
}
static void xp_putint(long number,int width) {
    xp_putstr(xp_integer_text(number),width);
}

/* Match System.WriteReal's decimal digit truncation, optional sign space
 * and three-digit exponent. Pascal leaves DecPlaces at zero by default. */
static xp_string xp_real_text(double number,int width,int precision) {
    char buf[40];
    int n=0,exponent=0;
    if(number!=number) return xp_str("NaN");
    if(number<0) { buf[n++]='-'; number=-number; }
    if(number>1.7976931348623157e308) {
        return xp_str(n?"-Inf":"Inf");
    }
    int scientific=precision<=0 || number>1000000000.;
    if(scientific) {
        if(!n) buf[n++]=' ';
        while(number>=10.) { number/=10.; exponent++; }
        while(number>0. && number<1.) { number*=10.; exponent--; }
        precision=width>0?width-8:16;
        if(precision<1) precision=1;
    }
    if(precision>16) precision=16;
    unsigned whole=(unsigned)number;
    double part=number-whole;
    unsigned divisor=1;
    while(whole/divisor>=10) divisor*=10;
    do {
        buf[n++]='0'+whole/divisor%10;
        divisor/=10;
    } while(divisor);
    buf[n++]='.';
    while(precision-->0) {
        part*=10.;
        int d=(int)part;
        if(d>9) d=9;
        buf[n++]='0'+d;
        part-=d;
    }
    if(scientific) {
        buf[n++]='e';
        buf[n++]=exponent<0?'-':'+';
        if(exponent<0) exponent=-exponent;
        buf[n++]='0'+exponent/100;
        buf[n++]='0'+exponent/10%10;
        buf[n++]='0'+exponent%10;
    }
    if(width<=n) return xp_bytes(buf,n);
    if(width>255) width=255;
    xp_string text={{0}};
    for(int i=0;i<width;i++) text.data[i]=i<width-n?' ':buf[i-width+n];
    return text;
}
static void xp_putreal(double number,int width,int precision) {
    xp_putstr(xp_real_text(number,width,precision),width);
}

extern long strtol(const char *,char **,int);
extern double strtod(const char *,char **);

static void xp_ival(xp_string s,int *out,int *code) {
    s.data[255]=0;
    char *start=(char *)s.data,*end;
    int hex=*start=='$';
    long value=strtol(start+hex,&end,hex?16:10);
    *out=(int)value;
    *code=(*end || end==start+hex || value!=*out)?(int)(end-start)+1:0;
}
static void xp_val(xp_string s,double *out,int *code) {
    s.data[255]=0;
    char *start=(char *)s.data,*end;
    *out=strtod(start,&end);
    *code=(*end || end==start)?(int)(end-start)+1:0;
}
static void *xp_allocate(long bytes) {
    if(bytes<=0) return 0;
    void *p=malloc(bytes);
    if(!p) xp_halt(203);
    return p;
}
static void xp_setlength(xp_string *s,int n) {
    if(n>=0) s->data[xp_index(n,0,255)]=0;
}

static int xp_sqr_i(int n) { return (int)((unsigned)n*n); }
static double xp_sqr_r(double x) { return x*x; }
static double xp_abs(double x) { return x==0.?0.:x<0.?-x:x; }

/* Original FISTP uses round-to-nearest with ties going to an even integer. */
static int xp_round(double x) {
    if(!(x>-2147483649. && x<2147483648.)) return (-2147483647-1);
    long whole=(long)x;
    double fraction=xp_abs(x-whole);
    if(fraction>.5 || (fraction==.5 && (whole&1))) whole+=x<0.?-1:1;
    return (int)whole;
}

static void xp_randomize(void) {
    unsigned long now=k64_call(13,164,0,0,0);
    xp_seed=(unsigned)(now^(now>>32))|1u;
}
static double xp_randomreal(void) {
    /* System.Random multiplier, with the signed range biased into [0,1). */
    xp_seed*=1975433173u;
    return (xp_seed^0x80000000u)/4294967296.;
}
static int xp_random(int limit) {
    return limit>0?(int)(xp_randomreal()*limit):0;
}

#endif
