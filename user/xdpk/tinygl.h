/* SPDX-License-Identifier: BSD-2-Clause
 * XD Pascal TinyGL bindings. Names and types follow TinyGL.pas from
 * Delphi SDK for KolibriOS. The native module uses the SysV x86-64 ABI. */
#ifndef XDPK_TINYGL_H
#define XDPK_TINYGL_H

typedef struct {
    void *glcontext;
    int xsize,ysize,dx,dy,x,y;
} xp_tkosglcontext;
typedef struct { int v[4]; } xp_tglarrayi4;
typedef struct { float v[3]; } xp_tglarrayf3;
typedef struct { float v[4]; } xp_tglarrayf4;

/* One typed import list for declarations and symbol resolution. The
 * module's gluSphere takes a float even though Pascal accepts a Double. */
#define XP_GL_IMPORTS(X) \
    X(void,tgl_open,tgl_open,(unsigned *,int,int,void *,unsigned long)) \
    X(void,glClose,glclose,(void)) \
    X(void,glEnable,glenable,(int)) \
    X(void,glDisable,gldisable,(int)) \
    X(void,glShadeModel,glshademodel,(int)) \
    X(void,glCullFace,glcullface,(int)) \
    X(void,glPolygonMode,glpolygonmode,(int,int)) \
    X(void,glBegin,glbegin,(int)) \
    X(void,glEnd,glend,(void)) \
    X(void,glVertex2f,glvertex2f,(float,float)) \
    X(void,glVertex3f,glvertex3f,(float,float,float)) \
    X(void,glVertex3fv,glvertex3fv,(float *)) \
    X(void,glVertex4f,glvertex4f,(float,float,float,float)) \
    X(void,glColor3f,glcolor3f,(float,float,float)) \
    X(void,glColor3fv,glcolor3fv,(float *)) \
    X(void,glColor4f,glcolor4f,(float,float,float,float)) \
    X(void,glColor4fv,glcolor4fv,(float *)) \
    X(void,glNormal3f,glnormal3f,(float,float,float)) \
    X(void,glNormal3fv,glnormal3fv,(float *)) \
    X(void,glTexCoord2f,gltexcoord2f,(float,float)) \
    X(void,glTexCoord2fv,gltexcoord2fv,(float *)) \
    X(void,glTexCoord4f,gltexcoord4f,(float,float,float,float)) \
    X(void,glEdgeFlag,gledgeflag,(int)) \
    X(void,glMatrixMode,glmatrixmode,(int)) \
    X(void,glLoadMatrixf,glloadmatrixf,(float *)) \
    X(void,glLoadIdentity,glloadidentity,(void)) \
    X(void,glMultMatrixf,glmultmatrixf,(float *)) \
    X(void,glPushMatrix,glpushmatrix,(void)) \
    X(void,glPopMatrix,glpopmatrix,(void)) \
    X(void,glRotatef,glrotatef,(float,float,float,float)) \
    X(void,glTranslatef,gltranslatef,(float,float,float)) \
    X(void,glScalef,glscalef,(float,float,float)) \
    X(void,glViewport,glviewport,(int,int,int,int)) \
    X(void,glFrustum,glfrustum,(double,double,double,double,double,double)) \
    X(int,glGenLists,glgenlists,(int)) \
    X(int,glIsList,glislist,(int)) \
    X(void,glNewList,glnewlist,(int,int)) \
    X(void,glEndList,glendlist,(void)) \
    X(void,glCallList,glcalllist,(int)) \
    X(void,glClear,glclear,(int)) \
    X(void,glClearColor,glclearcolor,(float,float,float,float)) \
    X(void,glClearDepth,glcleardepth,(double)) \
    X(int,glRenderMode,glrendermode,(int)) \
    X(void,glSelectBuffer,glselectbuffer,(int,int *)) \
    X(void,glInitNames,glinitnames,(void)) \
    X(void,glPushName,glpushname,(int)) \
    X(void,glPopName,glpopname,(void)) \
    X(void,glLoadName,glloadname,(int)) \
    X(void,glGenTextures,glgentextures,(int,int *)) \
    X(void,glDeleteTextures,gldeletetextures,(int,int *)) \
    X(void,glBindTexture,glbindtexture,(int,int)) \
    X(void,glTexImage2D,glteximage2d,(int,int,int,int,int,int,int,int,void *)) \
    X(void,glTexEnvi,gltexenvi,(int,int,int)) \
    X(void,glTexParameteri,gltexparameteri,(int,int,int)) \
    X(void,glPixelStorei,glpixelstorei,(int,int)) \
    X(void,glMaterialf,glmaterialf,(int,int,float)) \
    X(void,glMaterialfv,glmaterialfv,(int,int,float *)) \
    X(void,glColorMaterial,glcolormaterial,(int,int)) \
    X(void,glLightfv,gllightfv,(int,int,float *)) \
    X(void,glLightf,gllightf,(int,int,float)) \
    X(void,glLightModeli,gllightmodeli,(int,int)) \
    X(void,glLightModelfv,gllightmodelfv,(int,float *)) \
    X(void,glFlush,glflush,(void)) \
    X(void,glHint,glhint,(int,int)) \
    X(void,glGetIntegerv,glgetintegerv,(int,int *)) \
    X(void,glGetFloatv,glgetfloatv,(int,float *)) \
    X(void,glFrontFace,glfrontface,(int)) \
    X(void,glEnableClientState,glenableclientstate,(int)) \
    X(void,glDisableClientState,gldisableclientstate,(int)) \
    X(void,glArrayElement,glarrayelement,(int)) \
    X(void,glDrawArrays,gldrawarrays,(int,int,int)) \
    X(void,glVertexPointer,glvertexpointer,(int,int,int,void *)) \
    X(void,glColorPointer,glcolorpointer,(int,int,int,void *)) \
    X(void,glNormalPointer,glnormalpointer,(int,int,void *)) \
    X(void,glTexCoordPointer,gltexcoordpointer,(int,int,int,void *)) \
    X(void,glPolygonOffset,glpolygonoffset,(float,float)) \
    X(void *,gluNewQuadric,glunewquadric,(void)) \
    X(void,gluDeleteQuadric,gludeletequadric,(void *)) \
    X(void,gluQuadricDrawStyle,gluquadricdrawstyle,(void *,int)) \
    X(void,gluQuadricOrientation,gluquadricorientation,(void *,int)) \
    X(void,gluQuadricTexture,gluquadrictexture,(void *,int)) \
    X(void,gluDisk,gludisk,(void *,double,double,int,int)) \
    X(void,gluCylinder,glucylinder,(void *,double,double,double,int,int)) \
    X(void,gluSphere,glusphere,(void *,float,int,int))

#define XP_GL_DECLARE(result,raw,name,args) static result (*xp_##name)args;
XP_GL_IMPORTS(XP_GL_DECLARE)
#undef XP_GL_DECLARE

static void *xp_tgl_symbol(const char *name) {
    static long module=-1;
    void *address=xp_export(&module,"/LIB/TINYGL.K64",name);
    if(!address) xp_halt(106);
    return address;
}

static void xp_tinygl_initialization(void) {
    if(xp_tgl_open) return;
#define XP_GL_RESOLVE(result,raw,name,args) xp_##name=(result (*)args)xp_tgl_symbol(#raw);
    XP_GL_IMPORTS(XP_GL_RESOLVE)
#undef XP_GL_RESOLVE
}
#undef XP_GL_IMPORTS

/* The K64 module has one current GL state. Keep it and its private arena
 * across frames. A size or context change starts a fresh state. */
static xp_tkosglcontext *xp_tgl_current;
static struct {
    int x,y,width,height,sx,sy,sw,sh;
    unsigned *pixels;
    int stride,reserved;
} xp_tgl_frame;

static int xp_kosglmakecurrent(int x,int y,int width,int height,xp_tkosglcontext *ctx) {
    if(!ctx || width<1 || width>8192 || height<1 || height>8192) return 0;
    if(!xp_tgl_open) xp_tinygl_initialization();
    int pitch=(width+3)&~3;
    if(ctx!=xp_tgl_current || width!=xp_tgl_frame.width || height!=xp_tgl_frame.height) {
        /* A four-pixel pitch keeps the module's arena 16-byte aligned.
         * Depth storage uses two bytes per pixel in addition to GL state. */
        unsigned long area=(unsigned long)pitch*height;
        unsigned long arena=area*2+(1UL<<20);
        unsigned *pixels=malloc(area*4+arena);
        if(!pixels) xp_halt(203);
        if(xp_tgl_current) {
            xp_glclose();
            free(xp_tgl_frame.pixels);
        }
        xp_tgl_open(pixels,pitch,height,pixels+area,arena);
        xp_glviewport(0,0,width,height);
        xp_tgl_frame.pixels=pixels;
        xp_tgl_frame.width=width;
        xp_tgl_frame.height=height;
        xp_tgl_frame.sw=pitch;
        xp_tgl_frame.sh=height;
        xp_tgl_frame.stride=pitch*4;
        xp_tgl_current=ctx;
    }
    xp_tgl_frame.x=x;
    xp_tgl_frame.y=y;
    ctx->glcontext=xp_tgl_frame.pixels;
    ctx->xsize=width; ctx->ysize=height;
    ctx->dx=width; ctx->dy=height;
    ctx->x=x; ctx->y=y;
    return 1;
}

static void xp_kosglswapbuffers(void) {
    if(!xp_tgl_current) return;
    xp_glflush();
    /* SYSTEM_BLIT_BITMAP clips to the current client, including when the
     * window is moved or resized between MakeCurrent and SwapBuffers. */
    k64_call(13,155,1<<29,(long)&xp_tgl_frame,0);
}

/* The C renderer takes single-precision attributes. Supply the scalar,
 * vector and unsigned-byte forms also exposed by the Pascal unit. */
static void xp_glcolor3ub(unsigned char r,unsigned char g,unsigned char b) {
    xp_glcolor3f(r/255.f,g/255.f,b/255.f);
}
static void xp_gltexcoord1f(float s) { xp_gltexcoord2f(s,0); }
static void xp_gltexcoord3f(float s,float t,float r) { xp_gltexcoord4f(s,t,r,1); }
static void xp_gltexcoord1fv(float *v) { xp_gltexcoord1f(v[0]); }
static void xp_gltexcoord3fv(float *v) { xp_gltexcoord3f(v[0],v[1],v[2]); }
static void xp_gltexcoord4fv(float *v) { xp_gltexcoord4f(v[0],v[1],v[2],v[3]); }
static void xp_glvertex2fv(float *v) { xp_glvertex2f(v[0],v[1]); }
static void xp_glvertex4fv(float *v) { xp_glvertex4f(v[0],v[1],v[2],v[3]); }

#define XP_GL_DOUBLE(name,params,values,vector) \
static void xp_##name##d params { xp_##name##f values; } \
static void xp_##name##dv(double *v) { xp_##name##f vector; }
#define XP_GL_2(name) XP_GL_DOUBLE(name,(double x,double y),(x,y),(v[0],v[1]))
#define XP_GL_3(name) XP_GL_DOUBLE(name,(double x,double y,double z),(x,y,z),(v[0],v[1],v[2]))
#define XP_GL_4(name) XP_GL_DOUBLE(name,(double x,double y,double z,double w),(x,y,z,w),(v[0],v[1],v[2],v[3]))
XP_GL_2(glvertex2)
XP_GL_3(glvertex3)
XP_GL_4(glvertex4)
XP_GL_3(glcolor3)
XP_GL_4(glcolor4)
XP_GL_3(glnormal3)
XP_GL_DOUBLE(gltexcoord1,(double s),(s),(v[0]))
XP_GL_2(gltexcoord2)
XP_GL_3(gltexcoord3)
XP_GL_4(gltexcoord4)
#undef XP_GL_2
#undef XP_GL_3
#undef XP_GL_4
#undef XP_GL_DOUBLE

static void xp_gldrawelements(int mode,int count,int type,const void *indices) {
    /* GL_UNSIGNED_BYTE, GL_UNSIGNED_SHORT, GL_UNSIGNED_INT */
    if(!indices || count<=0 || (type!=0x1401 && type!=0x1403 && type!=0x1405)) return;
    xp_glbegin(mode);
    for(int i=0;i<count;i++) {
        unsigned index=type==0x1401?((const unsigned char *)indices)[i]:
                       type==0x1403?((const unsigned short *)indices)[i]:
                       ((const unsigned *)indices)[i];
        if(index<=0x7fffffff) xp_glarrayelement(index);
    }
    xp_glend();
}

#endif
