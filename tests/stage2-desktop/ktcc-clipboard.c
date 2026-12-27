/* KTCC function 54 compatibility, executed in independent guest processes. */
#include <sys/clipboard.h>
#include <sys/ksys.h>
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { printf("failure line %d\n", __LINE__); return 1; } } while (0)
#define FAILED(p) ((uintptr_t)(p) <= 1 || (p) == (char *)-1)

static const unsigned char bgr[] = { 1, 0, 255, 70, 11, 0 };
static const char block[] = { (char)0xe0, 'a', '\r', '\n', 'b', (char)0xff };
enum { RAW_BYTES = 8203 };

static int produce(void)
{
    CHECK(KSYS_CLIP_TEXT == 0 && KSYS_CLIP_IMAGE == 1 && KSYS_CLIP_RAW == 2);
    CHECK(KSYS_CLIP_UTF8 == 0 && KSYS_CLIP_CP866 == 1 && KSYS_CLIP_CP1251 == 2);
    CHECK(!_ksys_clip_num() && _ksys_clip_pop() == 1);
    CHECK(_ksys_clip_get(-1) == (char *)1 && _ksys_clip_get(0) == (char *)1);
    /* A non-NUL-terminated, unaligned text container as used by the shell. */
    char tmp[18] = {0};
    tmp[5] = KSYS_CLIP_TEXT;
    tmp[9] = KSYS_CLIP_CP866;
    memcpy(tmp + 13, "hello", 5);
    CHECK(!_ksys_clip_set(17, tmp + 1) && !tmp[1]);
    memset(tmp, 0, sizeof(tmp));

    unsigned long revision;
    unsigned meta[2];
    CHECK(k64_clip_count(&revision) == 1);
    char *raw = _ksys_alloc(8 + RAW_BYTES);
    CHECK(raw != NULL);
    ((unsigned *)raw)[0] = 123; /* 54.2 takes the length from its argument. */
    ((unsigned *)raw)[1] = KSYS_CLIP_RAW;
    for (int i = 0; i < RAW_BYTES; ++i) raw[8+i] = (char)(31*i);
    CHECK(!_ksys_clip_set(8 + RAW_BYTES, raw));
    CHECK(((unsigned *)raw)[0] == 123 && _ksys_free(raw));
    tmp[0] = 'X';
    CHECK(k64_clip_read(0, tmp, sizeof(tmp), revision, meta) == -12 && tmp[0] == 'X');

    unsigned image[9] = {0, KSYS_CLIP_IMAGE, 2, 1, 24};
    memcpy((char *)image + 28, bgr, sizeof(bgr));
    CHECK(!_ksys_clip_set(34, (char *)image) && image[0] == 0);

    /* Also exercise the reverse direction, native producers to KTCC. */
    CHECK(!k64_call(13, 206, (long)block, sizeof(block), KSYS_CLIP_CP1251));
    CHECK(!k64_call(13, 131, (long)"x\0y", 3, KSYS_CLIP_KOI8R));
    CHECK(_ksys_clip_num() == 5);
    CHECK(_ksys_clip_unlock() == -1 && _ksys_clip_num() == 5);
    puts("clipboard producer OK");
    return 0;
}

static int consume(void)
{
    unsigned long revision;
    unsigned meta[2];
    char buf[40];
    CHECK(k64_clip_count(&revision) == 5);
    CHECK(k64_clip_read(0, buf, sizeof(buf), revision, meta) == 5);
    CHECK(!meta[0] && meta[1] == KSYS_CLIP_CP866 && !memcmp(buf, "hello", 5));
    CHECK(k64_clip_read(1, NULL, 0, revision, meta) == RAW_BYTES && meta[0] == 2);
    CHECK(k64_clip_read(2, buf, sizeof(buf), revision, meta) == 34 && meta[0] == 1);
    CHECK(((unsigned *)buf)[0] == 34 && !memcmp(buf + 28, bgr, sizeof(bgr)));

    char *a = _ksys_clip_get(0), *b = _ksys_clip_get(0);
    CHECK(!FAILED(a) && !FAILED(b) && a != b);
    CHECK(((unsigned *)a)[0] == 17 && !((unsigned *)a)[1] && ((unsigned *)a)[2] == 1);
    a[12] = 'x';
    CHECK(!strcmp(b + 12, "hello") && _ksys_free(a));
    char *p = _ksys_clip_get(1);
    CHECK(!FAILED(p) && ((unsigned *)p)[0] == 8 + RAW_BYTES && ((unsigned *)p)[1] == 2);
    for (int i = 0; i < RAW_BYTES; ++i) CHECK(p[8+i] == (char)(31*i));
    CHECK(_ksys_free(p));
    p = _ksys_clip_get(2);
    CHECK(!FAILED(p) && !memcmp(p, buf, 34) && _ksys_free(p));
    p = _ksys_clip_get(3);
    CHECK(!FAILED(p) && ((unsigned *)p)[0] == 12 + sizeof(block));
    CHECK(((unsigned *)p)[1] == KSYS_CLIP_TEXT_BLOCK && ((unsigned *)p)[2] == KSYS_CLIP_CP1251);
    CHECK(!memcmp(p + 12, block, sizeof(block)) && !p[12 + sizeof(block)]);
    CHECK(!_ksys_clip_set(12 + sizeof(block), p) && _ksys_free(p));
    CHECK(k64_clip_count(&revision) == 6);
    CHECK(k64_clip_read(5, buf, sizeof(buf), revision, meta) == sizeof(block));
    CHECK(meta[0] == 4 && meta[1] == 2 && !memcmp(buf, block, sizeof(block)));
    p = _ksys_clip_get(4);
    CHECK(!FAILED(p) && ((unsigned *)p)[2] == KSYS_CLIP_KOI8R);
    CHECK(!memcmp(p + 12, "x\0y", 4) && _ksys_free(p));
    CHECK(_ksys_clip_get(6) == (char *)1);
    for (int i = 6; i; --i) CHECK(_ksys_clip_num() == i && !_ksys_clip_pop());
    CHECK(!_ksys_clip_num() && _ksys_clip_pop() == 1);
    CHECK(!strcmp(b + 12, "hello") && _ksys_free(b));
    puts("clipboard consumer OK");
    return 0;
}

static int limits(void)
{
    unsigned h[12] = {0};
    CHECK(!_ksys_clip_num());
    CHECK(_ksys_clip_set(13, NULL) == 1 && _ksys_clip_set(13, (char *)1) == 1);
    CHECK(_ksys_clip_set(-1, (char *)h) == 1 && _ksys_clip_set(12, (char *)h) == 1);
    h[2] = 4;
    CHECK(_ksys_clip_set(13, (char *)h) == 1);
    h[1] = 99;
    CHECK(_ksys_clip_set(13, (char *)h) == 1);
    h[1] = KSYS_CLIP_IMAGE;
    h[2] = 2; h[3] = 2; h[4] = 24;
    CHECK(_ksys_clip_set(39, (char *)h) == 1);
    h[2] = 0xffffffff;
    CHECK(_ksys_clip_set(40, (char *)h) == 1);
    h[2] = 1; h[3] = 1; h[4] = 8; h[5] = 36; h[6] = 4; h[7] = 39; h[8] = 1;
    CHECK(_ksys_clip_set(41, (char *)h) == 1);
    CHECK(!_ksys_clip_num());
    h[7] = 40;
    CHECK(!_ksys_clip_set(41, (char *)h));
    char *p = _ksys_clip_get(0);
    CHECK(!FAILED(p) && !memcmp(p+4, (char *)h+4, 37) && _ksys_free(p));
    CHECK(!_ksys_clip_pop());

    /* A native KLF1 file list is opaque to KTCC. Its own header follows
       the two dwords of the compatibility container, including on re-copy. */
    unsigned files[14] = { 0x31464c4b, 4, 1, 0, 1, 32, '/', 0, 3, 0, 0, 0, 'a', 0 };
    CHECK(!k64_call(13, 6, (long)files, sizeof(files), 3));
    p = _ksys_clip_get(0);
    CHECK(!FAILED(p) && ((unsigned *)p)[0] == 64 && ((unsigned *)p)[1] == KSYS_CLIP_FILES);
    CHECK(!memcmp(p+8, files, sizeof(files)) && !_ksys_clip_set(64, p) && _ksys_free(p));
    unsigned long revision;
    unsigned meta[2], transferred[14];
    CHECK(k64_clip_count(&revision) == 2);
    CHECK(k64_clip_read(1, transferred, sizeof(files), revision, meta) == sizeof(files));
    CHECK(meta[0] == 3 && !memcmp(files, transferred, sizeof(files)));
    CHECK(!_ksys_clip_pop() && !_ksys_clip_pop());

    unsigned bytes = KSYS_CLIP_MAX_BYTES + 8;
    char *maxbuf = _ksys_alloc(bytes);
    CHECK(maxbuf != NULL);
    ((unsigned *)maxbuf)[1] = KSYS_CLIP_RAW;
    maxbuf[8] = 55; maxbuf[bytes-1] = 42;
    CHECK(_ksys_clip_set(bytes + 1, maxbuf) == 1);
    CHECK(!_ksys_clip_set(bytes, maxbuf) && _ksys_free(maxbuf));
    p = _ksys_clip_get(0);
    CHECK(!FAILED(p) && ((unsigned *)p)[0] == bytes && p[8] == 55 && p[bytes-1] == 42);
    CHECK(_ksys_free(p) && !_ksys_clip_pop());
    h[1] = KSYS_CLIP_TEXT; h[2] = KSYS_CLIP_UTF8;
    for (int i = 0; i < 1024; ++i) {
        h[3] = i;
        CHECK(!_ksys_clip_set(16, (char *)h));
    }
    CHECK(_ksys_clip_set(16, (char *)h) == 1 && _ksys_clip_num() == 1024);
    p = _ksys_clip_get(1023);
    CHECK(!FAILED(p) && ((unsigned *)p)[3] == 1023 && _ksys_free(p));
    while (_ksys_clip_num() > 0) CHECK(!_ksys_clip_pop());
    puts("clipboard limits OK");
    return 0;
}

int main(int argc, char **argv)
{
    CHECK(argc == 2);
    if (!strcmp(argv[1], "write")) return produce();
    if (!strcmp(argv[1], "read")) return consume();
    if (!strcmp(argv[1], "limits")) return limits();
    if (!strcmp(argv[1], "original")) {
        char *slot = _ksys_clip_get(0);
        CHECK(!FAILED(slot) && ((unsigned *)slot)[0] == 23);
        CHECK(!((unsigned *)slot)[1] && ((unsigned *)slot)[2] == KSYS_CLIP_CP866);
        CHECK(!strcmp(slot + 12, "legacy text") && _ksys_free(slot));
        CHECK(!_ksys_clip_pop() && !_ksys_clip_num());
        puts("original clipboard writer OK");
        return 0;
    }
    return 1;
}
