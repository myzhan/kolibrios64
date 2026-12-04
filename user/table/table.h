#ifndef K64_TABLE_H
#define K64_TABLE_H

typedef unsigned long Size;
typedef unsigned int U32;

enum { SIDE = 99, CELL_BYTES = 256, PATH_BYTES = 128 };
enum { FRESH, VISITING, CALCULATED, BAD_FORMULA };
enum { SYS_OPEN = 4, SYS_READ = 5, SYS_CLOSE = 6, SYS_STAT = 8,
       SYS_MUTATE = 11, SYS_SYSTEM = 13, SYS_WAIT_EVENT = 15 };

typedef struct {
    char text[CELL_BYTES];
    double value;
    unsigned char state;
} Cell;

typedef struct {
    Cell cell[SIDE][SIDE];
    unsigned short width[SIDE], height[SIDE];
} Sheet;

extern long native_call(long syscall, long operation, long a, long b, long c);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

static unsigned length(const char *s) {
    unsigned n = 0;
    while (s[n]) ++n;
    return n;
}

static int smaller(int a, int b) { return a < b ? a : b; }
static int greater(int a, int b) { return a > b ? a : b; }

static void copy_string(char *out, const char *in, unsigned capacity) {
    unsigned i = 0;
    while (i + 1 < capacity && in[i]) { out[i] = in[i]; ++i; }
    out[i] = 0;
}

static char upper(char c) { return c >= 'a' && c <= 'z' ? c - ('a' - 'A') : c; }
static int letter(char c) { return upper(c) >= 'A' && upper(c) <= 'Z'; }
static int digit(char c) { return c >= '0' && c <= '9'; }

static unsigned uint_text(char *out, unsigned n) {
    char reverse[10];
    unsigned size = 0;
    do { reverse[size++] = '0' + n % 10; n /= 10; } while (n);
    for (unsigned i = 0; i < size; ++i) out[i] = reverse[size - 1 - i];
    out[size] = 0;
    return size;
}

static unsigned column_text(char *out, unsigned column) {
    unsigned count = 0;
    if (column >= 26) out[count++] = 'A' + column / 26 - 1;
    out[count++] = 'A' + column % 26;
    out[count] = 0;
    return count;
}

#endif
