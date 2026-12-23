extern "C" {
void tgl_open(unsigned *,int,int,void *,Size);
void glEnable(unsigned);
void glBegin(unsigned);
void glEnd();
void glClear(unsigned);
void glClearColor(float,float,float,float);
void glPushMatrix();
void glPopMatrix();
void glRotatef(float,float,float,float);
void glVertex3f(float,float,float);
void glColor3f(float,float,float);
}
enum { GL_TRIANGLES=4,GL_DEPTH_TEST=0xb71,GL_COLOR_BUFFER_BIT=0x4000,GL_DEPTH_BUFFER_BIT=256 };
struct TinyGLContext { unsigned w,h,*pixels; };
extern TinyGLContext ctx1;
static bool kosglMakeCurrent(int,int,unsigned w,unsigned h,TinyGLContext *ctx) {
    // TinyGL's ZBuffer rounds scanlines to a multiple of four pixels.
    w&=~3u;
    void *arena=Kolibri::Alloc(2<<20);
    ctx->pixels=(unsigned *)Kolibri::Alloc(4*w*h);
    if (!arena || !ctx->pixels) return false;
    ctx->w=w; ctx->h=h;
    tgl_open(ctx->pixels,w,h,arena,2<<20);
    return true;
}
static void kosglSwapBuffers() {
    auto s=Kolibri::screen;
    for (unsigned y=0;y<ctx1.h && y<s->h;y++)
        for (unsigned x=0;x<ctx1.w && x<s->w;x++)
            s->pixels[y*s->w+x]=ctx1.pixels[y*ctx1.w+x];
}
