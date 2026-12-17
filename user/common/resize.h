// Client canvas at the end of a private native heap. The application owns
// the prefix; the heap stays at a stable virtual address when resized.
#ifndef K64_RESIZE_H
#define K64_RESIZE_H
enum { RESIZE_EVENT=4096 };
static int client_width,client_height,retry_resize;
static long client_prefix;
unsigned *frame;
static long create_canvas(long prefix,int w,int h,int min_w,int min_h) {
    client_prefix=(prefix+15)&~15L;
    long base=native_call(13,57,client_prefix+4L*w*h,0,0);
    if(base<0) return base;
    frame=(unsigned *)(base+client_prefix);
    client_width=w;client_height=h;
    native_call(13,99,7,0,min_w|(min_h<<16));
    return base;
}
// On failure keep both buffers usable. Back off if memory is exhausted;
// a fresh query also handles a drag that changed during allocation.
static int resize_canvas(void) {
    long size=native_call(13,99,8,0,0);
    retry_resize=0;
    if(size<=0) return 0;
    int w=size&65535,h=(size>>16)&65535;
    long before=client_prefix+4L*client_width*client_height;
    long after=client_prefix+4L*w*h;
    if(after>before && native_call(13,57,after,0,0)<0) {
        retry_resize=1;
        return 0;
    }
    if(native_call(13,99,8,0,size)!=size) {
        if(after>before) native_call(13,57,before,0,0);
        retry_resize=1;
        return 0;
    }
    client_width=w;client_height=h;
    if(after<before) native_call(13,57,after,0,0);
    return 1;
}
static void draw_grip(void) {
    for(int y=0;y<3;y++) for(int x=0;x<3-y;x++) {
        int pos=(client_height-3-3*y)*client_width+client_width-3-3*x;
        frame[pos]=0x788690;
        frame[pos-1]=0xc0c8cf;
    }
}
#endif
