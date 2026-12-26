#ifndef KOLIBRI_RASTERWORKS_H
#define KOLIBRI_RASTERWORKS_H
#include <sys/dll.h>

/* Keep the module mapped through process teardown. A racing first caller
   releases only its own unused mapping after publishing the export table. */
static inline void *k64_raster_symbol(const char *name)
{
    static ksys_dll_t *volatile cached;
    ksys_dll_t *table = cached;
    if (!table) {
        table = _ksys_dlopen("/LIB/RASTERWORKS.K64");
        if (!table) return NULL;
        ksys_dll_t *old = NULL;
        __asm__ volatile("lock cmpxchgq %2,%1"
                         : "+a"(old), "+m"(cached) : "r"(table) : "memory","cc");
        if (old) {
            _ksys_dlclose(table);
            table = old;
        }
    }
    return _ksys_dlsym(table, name);
}

static inline void drawText(void *canvas, int x, int y, const char *text,
                            int count, int color, int params)
{
    typedef struct { unsigned long width, start; } layout;
    typedef layout (*draw_fn)(void *,unsigned,unsigned,const char *,unsigned,unsigned,unsigned);
    draw_fn draw = (draw_fn)k64_raster_symbol("drawText");
    if (draw) draw(canvas,x,y,text,count,color,params);
}
static inline int countUTF8Z(const char *text, int bytes)
{
    typedef unsigned (*count_fn)(const char *,int);
    count_fn count = (count_fn)k64_raster_symbol("cntUTF-8");
    return count ? (int)count(text,bytes) : -1;
}
static inline int charsFit(int width, int height)
{
    typedef unsigned (*fit_fn)(unsigned,unsigned);
    fit_fn fit = (fit_fn)k64_raster_symbol("charsFit");
    return fit ? (int)fit(width,height) : -1;
}
static inline int strWidth(int count, int height)
{
    typedef unsigned (*width_fn)(unsigned,unsigned);
    width_fn width = (width_fn)k64_raster_symbol("strWidth");
    return width ? (int)width(count,height) : -1;
}
#endif
