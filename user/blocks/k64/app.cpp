// Native C++ entry point for the original Blocks renderer. The host-side
// parser and resize checks include the same C code and use stock gl.h.
#include "blocks.c"

static constexpr float delt_size = 3.0f;
static int old_x, old_y;

static void draw_list(Block *block);

static void glColor3ub(Byte r, Byte g, Byte b)
{
    glColor3f(r/255.f, g/255.f, b/255.f);
}
static void rect(int x,int y,int w,int h,U rgb) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j*W+i]=rgb;
}
static void label_text(int x,int y,U rgb,const char *s) {
    for(;*s && x+6<W;s++,x+=6) {
        const Byte *p=glyphs()+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) frame[(j+y)*W+x+i]=rgb;
    }
}
static const char *step_text()
{
    static char num[5];
    num[4]=0;
    U n=step,i=4;
    do {num[--i]='0'+n%10;n/=10;} while(n);
    return num+i;
}
static void scrollbar_h_draw()
{
    rect(100,4,200,19,0x808080);
    rect(101,5,198,17,0xffffff);
    label_text(106,9,0,"<");
    label_text(289,9,0,">");
    int thumb=last?152*step/last:0;
    rect(116+thumb,5,last?16:168,17,0x808080);
}

static void check_box_draw(const char *label)
{
    rect(310,6,16,16,0x808080);
    rect(311,7,14,14,0xffffff);
    if(single) rect(314,10,8,8,0);
    label_text(332,10,0xffffff,label);
}

#include "blocks.cpp"

static void draw_list(Block *block)
{
    // Display lists belong to the current TinyGL context. Keep the model
    // bound to its geometry across a resize and rebuild each list lazily.
    if (!block->list) {
        BlockList entry{nullptr,0,block->count,block->v,block->n};
        compile_list(&entry);
        block->list = entry.id_l;
    }
    if (block->list) glCallList(block->list);
}

static void render()
{
    draw_3d();
    KolibriOnPaint();
    for(int y=0;y<3;y++) for(int x=0;x<3-y;x++) {
        int pos=(H-3-3*y)*W+W-3-3*x;
        frame[pos]=0x788690;
        frame[pos-1]=0xc0c8cf;
    }
    present(W,H);
}
static void zoom(int direction) {
    KolibriOnMouse(old_x,old_y,direction,false);
}
static int pointer(void) {
    unsigned long event=block_pointer();
    U flags=event>>32;
    int x=event&65535,y=(event>>16)&65535;
    if((U)event==~0u) {drag=0;return 0;}
    if(flags&256) {
        drag=0;
        if(y>=TOP) {drag=1;old_x=x;old_y=y;return 0;}
        if(x>=10 && x<60) open_model(choose_model());
        else if(x>=310 && x<440) single^=1;
        else if(x>=100 && x<116) {if(step) step--;}
        else if(x>=284 && x<300) {if(step<last) step++;}
        else if(x>=116 && x<284) drag=2;
        else return 0;
        if(!drag) return 1;
    }
    if(!(flags&1)) {drag=0;return 0;}
    if(drag==2) {
        U value=x<=124?0:x>=276?last:((x-124)*last+76)/152;
        if(step==value) return 0;
        step=value;
        return 1;
    }
    if(drag==1 && (x!=old_x || y!=old_y)) {
        KolibriOnMouse(x,y,0,true);
        return 1;
    }
    return 0;
}
extern "C" void blocks_main(const char *arg) {
    W=INITIAL_W;H=INITIAL_H;
    long mem=native_call(13,57,heap_bytes(W,H),0,0);
    frame=mem<0?fallback_frame:(U *)(mem+GEOM);
    if(mem<0 || !geometry((Byte *)mem)) {
        error=mem<0?"Cannot allocate renderer":"Cannot read block.bin";
        KolibriOnPaint();
        present(W,H);
        while(native_call(15,1,-1,0,0)>0 && ((key_event()>>8)&255)!=1) {}
        return;
    }
    viewport();
    native_call(13,99,7,0,MIN_W|(MIN_H<<16));
    angle_x=135;scale=.1f;
    open_model(arg);
    int dirty=1;
    for(;;) {
        if(dirty) render();
        dirty=0;
        long e=native_call(15,11|(retry_resize?0:RESIZE),drag?1:retry_resize?25:-1,0,0);
        if(e<0) break;
        if((e&RESIZE)||retry_resize) dirty|=resize();
        if(e&1) {
            int k=key_event(),scan=(k>>8)&255;
            if(scan==1) break;
            if(scan==13) zoom(-1);
            else if(scan==12) zoom(1);
            else if(scan==71) step=0;
            else if(scan==79) step=last;
            else if(scan==57) single^=1;
            else if(scan==61 || (k&255)=='o') open_model(choose_model());
            else if(!KolibriOnKeyPress(scan)) continue;
            dirty=1;
        }
        if((e&2) || drag) dirty|=pointer();
        if(e&8) {zoom(native_call(13,50,0,0,0));dirty=1;}
    }
}
