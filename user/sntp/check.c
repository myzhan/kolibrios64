// In a temporary directory assemble check-sample.asm to sample.bin with
// fasm2 and compile this file with an x86-64 C compiler (clang -arch x86_64
// on macOS). The SysV ABI returns both uint64_t fields in RAX and RDX.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#ifdef __APPLE__
#define SAMPLE "_sample"
#else
#define SAMPLE "sample"
#endif
__asm__(".text\n.globl " SAMPLE "\n" SAMPLE ":\n.incbin \"sample.bin\"\n");
struct stamp { uint64_t raw, rtc; };
extern struct stamp sample(const void *, uint64_t, uint64_t);

static void check(uint64_t rx, uint64_t tx, unsigned ticks,
                  uint64_t pivot, uint64_t raw, uint64_t rtc) {
    uint64_t packet[6] = {0, 0, 0, 0, __builtin_bswap64(rx), __builtin_bswap64(tx)};
    struct stamp result = sample(packet, pivot, ticks);
    if (result.raw != raw || result.rtc != rtc)
        fprintf(stderr, "%u ticks, got %llu/%llu expected %llu/%llu\n",ticks,
            (unsigned long long) result.raw, (unsigned long long) result.rtc,
            (unsigned long long) raw, (unsigned long long) rtc);
    assert(result.raw == raw && result.rtc == rtc);
}

int main(void) {
    const uint64_t second = 1ULL << 32;
    const uint64_t base = 7 * second, quarter = second / 4;
    check(0, base + quarter, 100, 8, 7, 7); // missing T2
    check(0, base + 2 * quarter, 0, 8, 7, 8);
    check(base + quarter, base + quarter, 50, 8, 7, 8);
    check(base, base + quarter, 50, 8, 7, 7); // server processing excluded
    check(base, base + quarter, 24, 8, 7, 7); // one tick negative
    check(base, base + quarter, 23, 8, UINT64_MAX, UINT64_MAX);
    check(base + 1, base, 0, 8, UINT64_MAX, UINT64_MAX);
    check(base, base, 201, 8, UINT64_MAX, UINT64_MAX);
    check(-quarter, quarter, 50, second - 1, second, second);
    check(-quarter, -quarter, 0, second + 1, second - 1, second);
    check(-quarter, -quarter, 200, second, second - 1, second + 1);
    const uint64_t sign = 1ULL << 63;
    check(sign - 1, sign, 1, second / 2, second / 2, second / 2);
    puts("PASS SNTP fractional delay, processing time, rounding and era rollover");
}
