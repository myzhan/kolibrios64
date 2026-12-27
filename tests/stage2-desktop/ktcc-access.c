#include <sys/ksys.h>
#include <stdio.h>
#define CHECK(expr) do { if (!(expr)) return __LINE__; } while (0)

static int probe(long saved)
{
    unsigned int record[4];
    long other = saved & ~(0x101L << 32);
    CHECK(_ksys_get_HD() == ((saved >> 32) & 1));
    CHECK(_ksys_get_PCI() == ((saved >> 40) & 1));
    CHECK(!_ksys_allow_PCI(-2) && !_ksys_get_PCI());
    CHECK(!_ksys_allow_HD(3) && _ksys_get_HD() == 1);
    CHECK(k64_call(13, 115, 0, 0, 0) == (other | 1L << 32));
    CHECK(k64_call(13, 27, (long)record, 0, 0) == -5);
    CHECK(k64_call(13, 116, 0, 0, 4) == -5);
    CHECK(!_ksys_allow_PCI(3) && _ksys_get_PCI() == 1);
    CHECK(!_ksys_allow_HD(2) && !_ksys_get_HD());
    CHECK(k64_call(13, 115, 0, 0, 0) == (other | 1L << 40));
    CHECK(k64_call(13, 27, (long)record, 0, 0) >= 0);
    CHECK(record[1] && record[1] != 0xffffffffu);
    CHECK(k64_call(13, 116, record[0], 0, 4) == record[1]);
    return 0;
}

int main(void)
{
    long saved = k64_call(13, 115, 0, 0, 0);
    CHECK(saved >= 0);
    int line = probe(saved);
    _ksys_allow_HD(saved >> 32);
    _ksys_allow_PCI(saved >> 40);
    CHECK(k64_call(13, 115, 0, 0, 0) == saved);
    if (line) printf("Access check failed at line %d\n", line);
    else puts("Access restored");
    return line;
}
