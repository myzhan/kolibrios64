// Off-screen checks exercise the same engine, without kernel bindings.
#define HOST_PROBE
#include "engine.c"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static Scene state;
static Pixel image[W*H];
static unsigned char blob[300000] __attribute__((aligned(16)));
static unsigned hash(void) {
    unsigned h=0;
    for(int i=0;i<W*H;i++) h=(h*16777619u)^image[i];
    return h;
}
static void tap(int k) { key(k);key(k|128);controls(); }

int main(void) {
    size_t size=fread(blob,1,sizeof blob,stdin);
    const Assets *a=(const Assets *)blob;
    assert(size>sizeof(*a));
    for(int i=0;i<256;i++) assert(a->tiles+1024*(1+a->index[i])<=blob+size);
    init(&state,image,a);
    render();
    assert(state.triangles>50);
    unsigned initial_hash=hash();
    fwrite(image,1,sizeof image,stdout);
    animate();render();
    assert(hash()!=initial_hash);
    tap(57); // pause
    unsigned still=hash();
    animate();render();
    assert(hash()==still);
    tap(72);render();
    assert(hash()!=still && state.camera.y==PERIOD-16);
    tap(80);render();assert(hash()==still);
    tap(23);for(int i=0;i<5;i++) tap(20);
    render();assert(hash()!=still && state.bias==5);
    tap(23);render();assert(hash()==still);
    tap(57);tap(30);
    for(int i=0;i<256;i++) {
        // Simultaneous world and camera rotation with clipped triangles.
        key(75);key(71);key(79);key(72);
        if(!(i%40)) tap(23);
        controls();render();animate();
    }
    return 0;
}
