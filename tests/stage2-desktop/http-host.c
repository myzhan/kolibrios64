/* Offline counterpart to the QEMU test. The peer reads the actual wire
 * requests over stdio. Each C/S/D record is a TCP connect/send/close. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <kolibri.h>

static unsigned char *image;
static unsigned char input[65536];
static unsigned pending, pos, limit;
static int connected, eof;
struct result { long value, ticks; };

/* Inject input between a completed response and the next send. */
void http_host_idle(int fin)
{
    assert(connected && !pending && !eof);
    if (fin) eof = 1;
    else pending = 1;
}

static struct result kernel(long op, void *buf, long n, long service)
{
    long rc = 0;
    if (service == 4) rc = -3; /* no APP.INI */
    else if (service == 13) {
        switch (op) {
        case 45:
            assert(!connected);
            connected = 1;
            printf("C %ld\n", n);
            break;
        case 46:
            assert(connected && !pending && !eof);
            printf("S %ld\n", n);
            assert(fwrite(buf, 1, n, stdout) == (size_t)n);
            fflush(stdout);
            assert(scanf("%u %d", &pending, &eof) == 2 && getchar() == '\n');
            assert(pending <= sizeof(input) && fread(input, 1, pending, stdin) == pending);
            pos = 0;
            rc = n;
            break;
        case 47:
            assert(connected && n == 4096);
            if (!pending) rc = eof ? 0 : -12;
            else {
                rc = pending < limit ? pending : limit;
                memcpy(buf, input + pos, rc);
                pos += rc;
                pending -= rc;
            }
            break;
        case 48:
            assert(connected);
            connected = pending = eof = 0;
            puts("D");
            break;
        case 192:
            assert(connected);
            rc = pending ? (long)pending : (eof ? 0 : -12);
            break;
        default: abort();
        }
    } else assert(service == 15);
    static long ticks;
    return (struct result){rc, ++ticks};
}

long k64_call(long service, long op, long arg, long index, long unused)
{
    assert(service == 10 && !unused);
    if (op == 4 || op == 25) return 0;
    if (op == 23) {
        assert(!strcmp((char *)arg, "/LIB/HTTP.K64"));
        if (!image) {
            FILE *f = fopen("host.k64", "rb");
            image = mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANON, -1, 0);
            assert(f && image != MAP_FAILED);
            size_t size = fread(image, 1, 65536, f);
            fclose(f);
            assert(!memcmp(image, "K64LIB02", 8) && size == ((unsigned *)image)[2]);
            assert(!mprotect(image, size, PROT_READ|PROT_EXEC));
            *(void **)(image + 65528) = (void *)kernel;
            limit = atoi(getenv("HTTP_READ_LIMIT"));
            assert(limit && limit <= 4096);
        }
        return 1;
    }
    assert(op == 24 && arg == 1);
    return (long)(image + ((unsigned *)image)[8 + 2*index]);
}

long k64_call6(long service, long op, long handle, long index, long dest, long cap, long unused)
{
    assert(service == 10 && op == 32 && handle == 1 && !unused);
    if (index >= ((unsigned *)image)[3]) return -3;
    char *name = (char *)image + ((unsigned *)image)[9 + 2*index];
    assert(strlen(name) < (size_t)cap);
    return strlen(strcpy((char *)dest, name));
}
