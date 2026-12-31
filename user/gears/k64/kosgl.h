#ifndef K64_GEARS_KOSGL_H
#define K64_GEARS_KOSGL_H
#include <sys/ksys.h>
#include "gl/gl.h"
#include "gl/glu.h"

typedef struct gears_context *KOSGLContext;
KOSGLContext kosglCreateContext(void *,int);
int kosglMakeCurrent(int,int,int,int,KOSGLContext);
void kosglSwapBuffers(void);
void kosglDestroyContext(KOSGLContext);

/* Gears requests an undecorated display by changing its existing window
   to the screen size. K64 provides a separate exclusive scanout API. */
void gears_resize(int,int,int,int);
int gears_geometry(ksys_thread_t *,int);
void gears_bar(unsigned,unsigned,unsigned,unsigned,unsigned);
void gears_number(int,int,int,int,unsigned);
#define _ksys_change_window gears_resize
#define _ksys_thread_info gears_geometry
#define _ksys_draw_bar gears_bar
#define _ksys_draw_number gears_number
#endif
