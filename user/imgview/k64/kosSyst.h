#pragma once
// K64 interface for programs/other/outdated/imgview. Keep the original
// on-disk structure widths, including Dword on an LP64 target.
using Byte = unsigned char;
using Word = unsigned short;
using Dword = unsigned;
using Pixel = unsigned;
using RGB = const Pixel;

enum { PATH = 4096, MAX_SIDE = 8192 };

extern "C" {
long native_call(long,long,long,long,long);
const Byte *glyphs();
const char *pick_image();
void present(int,int);
int key_event();
unsigned long pointer_event();
#include "resize.h"
}
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define W client_width
#define H client_height

static int clamp(int n, int lo, int hi) { return n < lo ? lo : n > hi ? hi : n; }
static int abs(int n) { return n < 0 ? -n : n; }

static bool read_exact(int fd, Byte *p, unsigned n) {
    while (n) {
        unsigned chunk = n < 32768 ? n : 32768;
        long got = OS(5,fd,p,chunk,0);
        if (got <= 0 || got > chunk) return false;
        p += got;
        n -= got;
    }
    return true;
}
static unsigned get16(const Byte *p) { return p[0] | p[1] << 8; }
static unsigned get32(const Byte *p) { return get16(p) | get16(p+2) << 16; }
template<class T>
static void header_copy(T &dest, const Byte *src) {
    Byte *out = reinterpret_cast<Byte *>(&dest);
    for (unsigned i = 0; i < sizeof(T); ++i) out[i] = src[i];
}

// All decoders write native BGRX into the reserved heap prefix. The
// larger BMPs are streamed directly as padded rows, without a file copy.
static Byte *decoded;
static Byte row_bytes[MAX_SIDE*4], palette[256*4];
static int bmp_fd;

struct sProcessInfo { struct { int work_width, work_height; } processInfo; };
struct Button { int x, y, width, height, id; };
static Button buttons[8];
static int button_count;
static void status();

static void kos_DefineButton(int x, int y, int w, int h, int id, int) {
    // The legacy button extent includes the last pixel.
    if (button_count < 8)
        buttons[button_count++] = {x,y,w+1,h+1,id & 0xffffff};
}
static void kos_DrawBar(int x, int y, int w, int h, Pixel color) {
    for (int j = 0; j < h; ++j)
        for (int i = 0; i < w; ++i) frame[(y+j)*W+x+i] = color;
}
static void kos_PutImage(const Pixel *sprite, int w, int h, int x, int y) {
    for (int j = 0; j < h; ++j)
        for (int i = 0; i < w; ++i) frame[(y+j)*W+x+i] = *sprite++;
}
