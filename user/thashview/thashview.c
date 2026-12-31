/* Native interface for TinyHashView 2.6.2 by Logaev Maxim (GPLv2).
 * gen-thashview.py supplies the original libcryptal declarations and code. */
enum { W=665,H=125,GREEN=0x067d06,RED=0xff0000,PAPER=0xf0f0f0,BUTTON=0xd4d4d4 };
extern long native_call(long,long,long,long,long),clip_text(char *,long);
extern const char *choose_path(void);
extern int key_event(void), click_event(void);
extern void present(int,int);
extern const BYTE *glyphs(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static unsigned *const pixels=(unsigned *)0x100600000UL;
static const char *file_path;
static char sums[3][65],entry_text[65],title_text[64];
static const char *stock_hint(int alg) {
    if (alg==0) return "Click the 'MD5:' button to show the md5-checksum!";
    if (alg==1) return "Click the 'SHA1:' button to show the sha1-checksum!";
    return "Click the 'SHA256:' button to show the sha256-checksum!";
}
static const int digest_bytes[]={16,20,32};
static int cursor,entry_len,color,working,failed;
static BYTE chunk[4096];
static void box(int x,int y,int w,int h,unsigned ink) {
    for (int j=0;j<h;++j)
        for (int i=0;i<w;++i) pixels[(y+j)*W+x+i]=ink;
}
static void write_text(int x,int y,const char *str,unsigned ink) {
    const BYTE *font=glyphs();
    for (;*str && x+8<=W;++str,x+=8) {
        const BYTE *g=font+(BYTE)*str*16;
        for (int j=0;j<16 && y+j<H;++j)
            for (int i=0;i<8;++i) if (g[j]&(128>>i)) pixels[(y+j)*W+x+i]=ink;
    }
}
static void button(int x,int y,int w,const char *msg,int green) {
    box(x,y,w,20,0x919191); box(x+1,y+1,w-2,18,green?GREEN:BUTTON);
    write_text(x+4,y+3,msg,green?0xffffff:0);
}
static void refresh(void) {
    box(0,0,W,H,PAPER);
    for (int i=0;i<3;++i) {
        int y=6+i*30;
        button(10,y,60,i==0?"MD5:":i==1?"SHA1:":"SHA256:",1);
        const char *value=sums[i][0]?sums[i]:stock_hint(i);
        if (working==i+1) value="Please wait! Calculating checksum...";
        if (failed==i+1) value="Could not read file";
        write_text(80,y+4,value,0);
        button(610,y,42,"Copy",0);
    }
    box(10,97,525,19,0x919191); box(11,98,523,17,0xffffff);
    write_text(14,98,entry_text,color);
    box(14+8*cursor,114,6,1,0);
    button(540,96,45,"Paste",0);
    button(592,96,60,"Compare",1);
    present(W,H);
}
static int compute(int alg) {
    union { MD5_CTX md5; SHA1_CTX sha1; SHA256_CTX sha256; } ctx;
    BYTE output[32];
    const char hex[]="0123456789abcdef";
    working=alg+1; failed=0; sums[alg][0]=0;
    refresh();
    long fd=OS(4,file_path,0,0,0),n=-1;
    if (fd>=0) {
        if (!alg) md5_init(&ctx.md5);
        else if (alg==1) sha1_init(&ctx.sha1);
        else sha256_init(&ctx.sha256);
        while ((n=OS(5,fd,chunk,sizeof chunk,0))>0) {
            if (!alg) md5_update(&ctx.md5,chunk,n);
            else if (alg==1) sha1_update(&ctx.sha1,chunk,n);
            else sha256_update(&ctx.sha256,chunk,n);
        }
        OS(6,fd,0,0,0);
    }
    working=0;
    if (n<0) { failed=alg+1; return 0; }
    if (!alg) md5_final(&ctx.md5,output);
    else if (alg==1) sha1_final(&ctx.sha1,output);
    else sha256_final(&ctx.sha256,output);
    for (int i=0;i<digest_bytes[alg];++i) {
        sums[alg][2*i]=hex[output[i]>>4];
        sums[alg][2*i+1]=hex[output[i]&15];
    }
    sums[alg][2*digest_bytes[alg]]=0;
    return 1;
}
static void compare_value(void) {
    color=RED;
    for (int i=0;i<3;++i) {
        if (entry_len!=digest_bytes[i]*2) continue;
        if (!sums[i][0] && !compute(i)) return;
        for (int j=0;j<entry_len;++j) if (sums[i][j]!=entry_text[j]) return;
        color=GREEN;
        return;
    }
}
#define NOTICE(msg,icon) OS(13,63,msg,sizeof(msg)-1,icon)
static void compare_hash(void) {
    compare_value();
    if (color==GREEN) NOTICE("The checksum matches :)",4);
    else NOTICE("The checksum does not match! :(",3);
}
static void paste_hash(void) {
    long count=OS(13,4,0,0,0);
    if (count<=0) return;
    char fresh[65];
    long n=clip_text(fresh,count-1);
    if (n<0 || n>64) return;
    entry_len=0;
    while (entry_len<n && fresh[entry_len]) {
        entry_text[entry_len]=fresh[entry_len]; ++entry_len;
    }
    cursor=entry_len; entry_text[cursor]=0; color=0;
    NOTICE("Pasted from clipboard!",6);
}
static void edit_key(int key) {
    int scan=key>>8,ch=key&255;
    if (scan==0x14b && cursor) --cursor;
    else if (scan==0x14d && cursor<entry_len) ++cursor;
    else if (scan==0x147) cursor=0;
    else if (scan==0x14f) cursor=entry_len;
    else if ((scan==14 && cursor) || (scan==0x153 && cursor<entry_len)) {
        if (scan==14) --cursor;
        for (int i=cursor;i<entry_len;++i) entry_text[i]=entry_text[i+1];
        --entry_len; color=0;
    } else if (ch>=32 && ch<=126 && entry_len<64) {
        for (int i=entry_len;i>=cursor;--i) entry_text[i+1]=entry_text[i];
        entry_text[cursor++]=ch; ++entry_len; color=0;
    }
}
void checksum_main(const char *arg) {
    file_path=arg && *arg?arg:choose_path();
    if (!file_path) { NOTICE("No file selected!",2); return; }
    long probe=OS(4,file_path,0,0,0);
    if (probe<0) { NOTICE("File not found!",2); return; }
    OS(6,probe,0,0,0);
    int len=0,start=0;
    while (file_path[len]) ++len;
    if (len>44) start=len-44;
    int i=0;
    for (;start<len;++start) title_text[i++]=file_path[start];
    for (const char *s=" - thashview 2.6.2";*s;++s) title_text[i++]=*s;
    OS(13,35,title_text,i,0);
    long pointer=OS(13,11,0,0,0);
    int x=pointer&65535,y=(pointer>>16)&65535;
    if (x>1024-W) x=1024-W;
    if (y>740-H-24) y=740-H-24;
    OS(13,31,W|(H<<16),x|(y<<16),0);
    refresh();
    for (;;) {
        long ev=OS(15,3,-1,0,0);
        if (ev&1) {
            int k=key_event();
            if ((k>>8)==1) return;
            if ((k>>8)==28) compare_hash(); else edit_key(k);
            refresh();
        }
        if (!(ev&2)) continue;
        int p=click_event();
        if (p<0) continue;
        int px=p&65535,py=p>>16;
        if (py>=6 && py<86 && (py-6)%30<20) {
            int alg=(py-6)/30;
            if (px>=10 && px<70) compute(alg);
            else if (px>=610 && px<652 && sums[alg][0]) {
                // The original Paste accepts only CP866 text slots.
                // Preserve the ASCII digest while tagging the clipboard entry.
                if (OS(13,131,sums[alg],2*digest_bytes[alg],1)>=0)
                    NOTICE("Copied to clipboard!",6);
            }
        } else if (py>=96 && py<116) {
            if (px>=540 && px<585) paste_hash();
            else if (px>=592 && px<652) compare_hash();
            else if (px>=10 && px<535) {
                cursor=px<14?0:(px-14+4)/8;
                if (cursor>entry_len) cursor=entry_len;
            }
        }
        refresh();
    }
}
