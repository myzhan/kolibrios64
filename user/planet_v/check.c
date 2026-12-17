/* Exercise native-size grids beyond the 1024x768 QEMU test desktop. Mock
 * only the platform and image source. A pixel's color encodes its tile. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "planet.c"

static int reads, missing, target, reject;
static void *arena;

long native_call(long sys,long a,long b,long c,long d) {
    if(sys==13 && a==57) return (long)arena;
    if(sys==13 && a==99 && b==8) return d && reject ? -1 : target;
    if(sys==4) {
        ++reads;
        return missing ? -1 : 10;
    }
    if(sys==7) return c==2 ? 54 : 0;
    if(sys==5) {
        memset((void *)b,0,c);
        memcpy((void *)b,"\x89PNG\r\n\x1a\n",8);
        return c;
    }
    return 0;
}
int decode_png(int fd,long len,Pixel *dst,int w,int h) {
    assert(fd==10 && len==54 && w==TILE && h==TILE);
    unsigned x,y,z;
    assert(sscanf(filename,"/Cache/z%u/%*u/x%u/%*u/y%u.png",&z,&x,&y)==3 && z==(unsigned)zoom);
    for(int i=0;i<TILE*TILE;i++) dst[i]=x+(y<<16);
    return 0;
}
int k64_jpeg_file(int a,unsigned long b,unsigned long c,struct k64_decoded_image *d,unsigned e,unsigned f) {
    abort();
}
long k64_image_resize(unsigned long n) { abort(); }
int decode_tile_gif(int a,long b,const Byte *c,Pixel *d) { abort(); }
const char *pick_folder(void) { abort(); }
int click_event(void) { abort(); }
int key_event(void) { abort(); }
void present(int w,int h) { assert(w==W && h==H); }
const Byte *glyphs(void) { static Byte font[256*9]; return font; }

static void verify(void) {
    draw();
    assert(frame[(H-3)*W+W-3]==0x788690);
    for(int j=35;j<BOTTOM;j++) for(int i=5;i<RIGHT;i++) {
        unsigned x=mx+(i-5)/TILE, y=my+(j-35)/TILE;
        assert(frame[j*W+i]==x+(y<<16));
    }
}

int main(void) {
    arena=malloc(3840UL*2160*4);
    assert(arena && create_canvas(0,485,301,485,301)>=0);
    zoom=18;
    mx=79227;
    my=40980;
    ntypes=1;
    copy(ext[0],".png");
    copy(cache,"/Cache");
    assert(tile_path(zoom,mx,my) && !strcmp(filename,"/Cache/z18/77/x79227/40/y40980.png"));
    const int sizes[][2]={{485,301},{486,302},{745,551},{997,813},{3840,2160},{485,301}};
    for(unsigned k=0;k<sizeof sizes/sizeof sizes[0];k++) {
        target=sizes[k][0]|sizes[k][1]<<16;
        assert(resize_canvas() && W==sizes[k][0] && H==sizes[k][1]);
        repaint();
        verify();
        reads=0;
        key(77<<8);
        assert(reads<=2*((H-45+255)/256));
        verify();
        key(80<<8);
        verify();
        key(75<<8);
        verify();
        key(72<<8);
        verify();
    }
    target=1024|(700<<16);
    reject=1;
    assert(!resize_canvas() && retry_resize && W==485 && H==301);
    verify();
    missing=1;
    reads=0;
    parent=children=1;
    refresh();
    assert(reads==10); // exact, five ancestors, four children
    free(arena);
    puts("PASS Planet viewer clipped edges, incremental pan, 4K grid and failed resize");
}
