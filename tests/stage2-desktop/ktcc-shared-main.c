#include <stdio.h>
#include <sys/ksys.h>

extern long balance;
extern long advance(const char *);
static long *volatile saved = &balance;

int main(int argc, char **argv)
{
    const long initial = 0x100000007L;
    long *p = &balance;
    if (balance != initial || saved != p) return 1;
    /* Two UTF-8 code points, one grapheme, three bytes. The first call
       increments the module's private counter from zero to one. */
    if (advance("a\xcc\x81") != initial + 3 || *p != initial + 3) return 2;
    *p = 2 * initial;
    if (advance("X") != 2 * initial + 3 || balance != 2 * initial + 3) return 3;
    if (argc > 1) return 0;

    /* A second process starts with fresh data and BSS. Its writes must
       leave the parent's instance and private call count intact. */
    balance = -100;
    long pid = k64_call(10, 26, (long)argv[0], (long)"child", 0);
    if (pid <= 0 || k64_call(10, 11, pid, 0, 0)) return 4;
    if (*p != -100 || advance("") != -97 || balance != -97) return 5;
    puts("KTCC shared OK");
    return 0;
}
