#include <assert.h>
#include <libgen.h>
#include <stdio.h>
#include <sys/ksys.h>

int main(void)
{
    char path[] = "/lib//unicode.k64///";
    assert(!strcmp(basename(path), "unicode.k64"));
    assert(!strcmp(dirname(path), "/lib"));
    assert(!_ksys_dlopen("/lib/missing.k64"));
    for (int i = 0; i < 32; i++) {
        ksys_dll_t *table = _ksys_dlopen("/lib/unicode.k64");
        assert(table && !table[4].func_name && !table[4].func_ptr);
        assert(!_ksys_dlsym(table, "missing"));
        long (*count)(const char *) = _ksys_dlsym(table, "utf8.count_codepoints");
        assert(count && count("K\xc3\xa9\xe4\xb8\xad") == 3);
        assert(!_ksys_dlclose(table));
    }
    puts("DLL OK");
    return 0;
}
