typedef unsigned long Word;
typedef struct { long value; Word extra; } Reply;
extern Reply native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define SYS(a,b,c,d) OS(13,a,b,c,d).value
static unsigned ft_length(const char *s,unsigned limit) {
    unsigned i=0;
    while(i<limit && s[i]) i++;
    return i;
}
static unsigned pack(int x,int y) { return ((unsigned)y<<16)|(x&65535); }
static void title(const char *caption) {
    SYS(35,caption,ft_length(caption,255),0);
}
static void rect(int x,int y,int w,int h,int rgb) {
    if(w>0 && h>0) SYS(157,pack(w,x),pack(h,y),rgb);
}
static void text(int x,int y,const char *s,int ink) {
    SYS(159,pack(y,x),0xb0000000u|ink,s); // terminated UTF-8, 8x16
}
static int pressed(Reply r,int x,int y,int w,int h) {
    return (r.extra&256) && (unsigned)((r.value&65535)-x)<(unsigned)w &&
           (unsigned)((r.value>>16)-y)<(unsigned)h;
}
