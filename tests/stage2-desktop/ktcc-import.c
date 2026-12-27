/* Imported functions use the ordinary SysV ABI, including address constants
   that the startup code copies from the executable to writable data. */
#include <stdio.h>
#include <string.h>
#include <sys/ksys.h>

typedef int codec(const char *, char *, int);
extern codec encode_alias, encode_ordinal, base64_decode;
extern size_t utf8_count_codepoints(const char *);
extern size_t utf8_count_graphemes(const char *);

static codec *volatile encode = encode_ordinal;
static size_t (*volatile count)(const char *) = utf8_count_graphemes;

static int imports(void)
{
    const char data[] = {'K', 0, (char)0xff};
    const char text[] = "a\xcc\x81\xf0\x9f\x8d\x8b";
    char encoded[8], decoded[8];
    if (encode_alias(data, encoded, sizeof(data)) != 4 || strcmp(encoded, "SwD/"))
        return 1;
    if (base64_decode(encoded, decoded, 4) != 3 || memcmp(decoded, data, 3))
        return 2;
    if (encode("A", encoded, 1) != 4 || strcmp(encoded, "QQ=="))
        return 3;
    if (utf8_count_codepoints(text) != 3 || count(text) != 2)
        return 4;
    return 0;
}

int main(int argc, char **argv)
{
    int status = imports();
    if (status || argc > 1) return status;

    /* PROCESS_SPAWN_CHECKED waits for the loader. Both children have the
       same C code, but only one has all its dependencies on disk. */
    if (k64_call(10, 26, (long)"/gone.bin", (long)"child", 0) >= 0) return 5;
    long pid = k64_call(10, 26, (long)argv[0], (long)"child", 0);
    if (pid <= 0 || k64_call(10, 11, pid, 0, 0)) return 6;
    if (imports()) return 7;
    puts("KTCC imports OK");
    return 0;
}
