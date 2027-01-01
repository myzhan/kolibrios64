/* Compare the assembled Oberon callback with the native C example.
   Only fixed-size buffers are accessed, regardless of advertised counts. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "c_drv.c"

extern int oberon_add(const ioctl_t *, uint32_t *, uint64_t caller_tid);

static void check(uint64_t code, uint64_t in, uint64_t out, uint32_t a, uint32_t b) {
    ioctl_t req = { UINT64_C(0x100000003), code, in, out, {a, b} };
    const ioctl_t original = req;
    uint32_t actual[] = { 0xbadf00d, 0xdeadbeef, 0x53327749 };
    uint32_t expected[] = { 0xbadf00d, 0xdeadbeef, 0x53327749 };
    const int valid = code == 0 && in >= 8 && out >= 4;
    int status = oberon_add(&req, actual + 1, UINT64_C(0x100000001));
    assert(!memcmp(&original, &req, sizeof req));
    assert(status == (valid ? 4 : -1));
    assert(status == service_proc(&req, expected + 1));
    assert(actual[1] == (valid ? a + b : 0xdeadbeef));
    assert(!memcmp(actual, expected, sizeof actual));
}

int main(void) {
    const uint64_t sizes[] = {0, 1, 3, 4, 7, 8, 9, 4096, UINT64_C(1) << 32, UINT64_MAX};
    const uint64_t codes[] = {0, 1, UINT64_C(1) << 32, UINT64_MAX};
    for (size_t i = 0; i < sizeof sizes / sizeof *sizes; ++i)
        for (size_t j = 0; j < sizeof sizes / sizeof *sizes; ++j)
            for (size_t k = 0; k < sizeof codes / sizeof *codes; ++k)
                check(codes[k], sizes[i], sizes[j], 43, 532);
    check(0, 8, 4, UINT32_MAX, 1);
    check(0, 8, 4, UINT32_MAX, UINT32_MAX);
    check(0, 8, 4, INT32_MAX, 1);
    check(0, 8, 4, UINT32_C(0x80000000), UINT32_C(0x80000000));
    puts("PASS TEST_DRV 404 requests, full-width opcode/length, 32-bit addition, guards and C parity");
}
