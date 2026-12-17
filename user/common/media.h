extern long native_call(long,long,long,long,long),place(int,int);
extern int key_event(void),click_event(void);
extern unsigned long block_pointer(void);
extern void present(int,int);
extern const unsigned char *glyphs(void);
extern unsigned *frame;
static void rect(int stride,int x,int y,int w,int h,unsigned color) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) frame[(y+j)*stride+x+i]=color;
}
static void button(int stride,int x,int y,int w,int h,unsigned color) {
    rect(stride,x,y,w,h,0x777777);
    rect(stride,x,y,w-1,h-1,0xffffff);
    rect(stride,x+1,y+1,w-2,h-2,color);
}
