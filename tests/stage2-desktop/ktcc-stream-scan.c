/* Compiled in the guest. The Python fixture supplies /SCAN.DAT and keys. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#define CHECK(expr) do { if (!(expr)) { printf("scan failed at %d\n", __LINE__); return 1; } } while (0)

static int from_file(FILE *file, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vfscanf(file, format, args);
    va_end(args);
    return result;
}

static int from_console(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vscanf(format, args);
    va_end(args);
    return result;
}

static int from_string(const char *s, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vsscanf(s, format, args);
    va_end(args);
    return result;
}

int main(void)
{
    int i = 0, j = 0, used = -1;
    double d = 0;
    float f = 0;
    long double ld = 0;
    char ch, first[8], last[8];

    CHECK(from_string("3e+7", "%3f%n", &f, &used) == 1 && f == 3 && used == 1);
    CHECK(sscanf(" abc/7", "%7[^/]%c%i%n", first, &ch, &i, &used) == 3);
    CHECK(!strcmp(first, " abc") && ch == '/' && i == 7 && used == 6);

    FILE *file = fopen("/SCAN.DAT", "rb");
    CHECK(file && fscanf(file, "%d%n", &i, &used) == 1);
    CHECK(i == -12 && used == 5 && ftell(file) == 5);
    /* A mismatch must put the comma back, even on a second call. */
    CHECK(fscanf(file, "%d", &i) == 0 && i == -12 && ftell(file) == 5);
    CHECK(fscanf(file, ":%d", &i) == 0 && fgetc(file) == ',');
    CHECK(ungetc('/', file) == '/' && ftell(file) == 5);
    CHECK(from_file(file, "%c%i%i%3s%2[a-z]%n", &ch, &i, &j, first, last, &used) == 5);
    CHECK(ch == '/' && i == 28 && j == 255 && !strcmp(first, "abc") && !strcmp(last, "de"));
    CHECK(used == 15 && ftell(file) == 20);
    unsigned char byte = 0;
    CHECK(fscanf(file, " %*[]A]%hhu", &byte) == 1 && byte == 77);

    CHECK(fscanf(file, "%8lf|%2f%Le%n", &d, &f, &ld, &used) == 3);
    CHECK(d == -125 && f == .5f && ld > .699L && ld < .701L && used == 19);
    CHECK(fscanf(file, "!%d%n", &i, &used) == 1 && i == 90 && used == 3);
    /* Numeric lookahead can be NUL. Neither NUL nor 0xff denotes file EOF. */
    CHECK(fscanf(file, "%4c", first) == 1 && !memcmp(first, "\0\xffxy", 4));
    CHECK(fscanf(file, " code=%2d%2d%%%n", &i, &j, &used) == 2);
    CHECK(i == 12 && j == 34 && used == 12);
    CHECK(fscanf(file, "%lf;", &d) == 1 && d == .625);
    CHECK(fscanf(file, "%f", &f) == 0 && f == .5f && fgetc(file) == 'x');
    long value = 0;
    CHECK(fscanf(file, "::%ld%d", &value, &i) == 1 && value == 2147483648L);
    CHECK(feof(file) && !ferror(file) && fscanf(file, "%7s", first) == EOF);
    CHECK(!fseek(file, -2, SEEK_END) && fscanf(file, "%2c", first) == 1);
    CHECK(!memcmp(first, "48", 2) && !feof(file));
    CHECK(fscanf(file, "%c", &ch) == EOF && feof(file));
    CHECK(ungetc(255, file) == 255 && !feof(file));
    CHECK(fscanf(file, "%2c", first) == EOF && feof(file) && !ferror(file));
    CHECK(!fclose(file));
    file = fopen("/SCAN.TMP", "wb");
    CHECK(file && fscanf(file, "%d", &i) == EOF && ferror(file) && !feof(file));
    CHECK(!fclose(file) && !remove("/SCAN.TMP"));

    puts("scan exact width");
    CHECK(scanf("%2d%n", &i, &used) == 1 && i == 72 && used == 2);
    puts("scan across lines");
    CHECK(from_console("%3[a-z] %lf", first, &d) == 2);
    CHECK(!strcmp(first, "ab") && d == -1.5);
    CHECK(scanf("%d", &i) == 0 && getchar() == 'x');
    puts("stream scan OK");
    return 0;
}
