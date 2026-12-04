/* The original game paints BGR triples into a fixed 320x200 surface. */
extern long native_call(long,long,long,long,long),clock_ticks(void);
extern int key_event(void);
extern void present(int,int);
__attribute__((visibility("hidden"))) extern char AZ[],CAR_01[],CAR_02[],DONKEY_01[],DONKEY_02[];
static char pixels[320*200*3];
static void kol_paint_image(int x,int y,int w,int h,const char *image) {
    unsigned *out=(unsigned *)0x100600000UL;
    const unsigned char *p=(const unsigned char *)image;
    for(int i=0;i<w*h;++i,p+=3) out[i]=p[0]|(p[1]<<8)|(p[2]<<16);
    present(w,h);
}
static void kol_sleep(int ticks) {native_call(15,0,ticks,0,0);}
static void kol_sound_speaker(char *seq) {
    unsigned n=0;
    while(seq[3*n]) ++n;
    native_call(13,60,(long)seq,n,0);
}
static unsigned kol_event_check(void) {
    /* Poll also delivers the title-bar close request. */
    native_call(3,0x434c4e54,0,0,0);
    return native_call(15,1,0,0,0)&1?2:0;
}
static unsigned kol_key_get(void) {
    int key=key_event(),scan=key>>8;
    if(scan&128) return 0;
    int ch=scan==1?27:scan==28?13:key&255;
    return (unsigned)ch<<8;
}
