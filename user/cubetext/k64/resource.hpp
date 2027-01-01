// Bridge the stock loader's stdio and C++ allocations to its immutable
// resource. It never reads an arbitrary user-supplied bitmap.
#include <stdio.h>
#include <libc/stubs.h>

namespace {
FILE image;
constexpr size_t texture_size = 256 * 256 * 3;
alignas(16) unsigned char file_buffer[39774 + 1], texture_buffer[texture_size];
alignas(16) unsigned char process_slot[1024];
bool file_used, texture_used, process_used;

bool equal(const char *s, const char *name) {
    while (*s && *s == *name) { ++s; ++name; }
    return *s == *name;
}
} // namespace

static FILE *fopen(const char *path, const char *mode) {
    if (image.open || !equal(path, "./logio.bmp") || !equal(mode, "rb")) return nullptr;
    image.pos = 0;
    image.open = true;
    return &image;
}
static int fclose(FILE *f) {
    if (f != &image || !f->open) return -1;
    f->open = false;
    return 0;
}
extern "C" long filelength(int fd) {
    return fd == 3 && image.open ? long(image.size) : -1;
}
static size_t fread(void *dst, size_t bytes, size_t count, FILE *f) {
    if (f != &image || !f->open || !bytes) return 0;
    size_t available = (f->size - f->pos) / bytes;
    if (count > available) count = available;
    for (size_t i = 0; i < bytes * count; ++i)
        static_cast<unsigned char *>(dst)[i] = f->data[f->pos++];
    return count;
}

// Reopening the GL context must not move the process record, bitmap or
// decoded pixels when the framebuffer heap changes size.
void *operator new(size_t n) {
    if (process_used || n > sizeof(process_slot)) fail();
    process_used = true;
    return process_slot;
}
void operator delete(void *p) noexcept {
    if (p == process_slot) process_used = false;
}
void *operator new[](size_t n) {
    if (n == texture_size && !texture_used) {
        texture_used = true;
        return texture_buffer;
    }
    if (n == image.size + 1 && !file_used) {
        file_used = true;
        return file_buffer;
    }
    fail();
}
void operator delete[](void *p) noexcept {
    if (p == file_buffer) file_used = false;
    if (p == texture_buffer) texture_used = false;
}

// The upstream loader outputs BGR triples for Menuet's TinyGL. K64 TinyGL
// accepts GL_RGB bytes and stores BGRX pixels in its color plane.
static void to_rgb(unsigned char *p) {
    for (size_t i = 0; i < texture_size; i += 3) {
        unsigned char blue = p[i];
        p[i] = p[i + 2];
        p[i + 2] = blue;
    }
}
