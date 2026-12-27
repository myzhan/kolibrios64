#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/dir.h>
#include <sys/ksys.h>

#define ARGC_VALID 3

enum ARGV_FILE {
    IN = 1,
    OUT = 2
};

void show_help(void)
{
    puts("Usage: defgen [lib.k64] [lib.def]");
}

static int matches(const char *s, size_t n, const char *upper)
{
    if (n != strlen(upper)) return 0;
    for (size_t i = 0; i < n; ++i) {
        char c = s[i];
        if (c >= 'a' && c <= 'z') c -= 'a' - 'A';
        if (c != upper[i]) return 0;
    }
    return 1;
}

/* Resolve relative paths now. The application using the definition may
 * start in another directory. Keep the original spelling of each name. */
static int module_path(char *path, const char *src)
{
    size_t used = 0;
    if (!*src) return 0;
    if (*src != '/') {
        if (!getcwd(path, PATH_MAX) || *path != '/') return 0;
        used = strlen(path);
        if (path[used-1] == '/') --used;
    }
    while (*src) {
        if (*src == '/') {
            ++src;
            continue;
        }
        size_t n = strcspn(src, "/");
        if (n == 2 && !strncmp(src, "..", 2)) {
            while (used && path[--used] != '/') {}
        } else if (n != 1 || *src != '.') {
            if (used + 1 + n >= PATH_MAX) return 0;
            path[used++] = '/';
            memcpy(path + used, src, n);
            used += n;
        }
        src += n;
    }
    path[used] = 0;
    for (size_t i = 0; i < used; ++i) {
        unsigned char c = path[i];
        if (c < 32 || c == 127 || strchr("\\:\"<>|?*", c)) return 0;
        if ((c == ' ' || c == '.') && (!path[i+1] || path[i+1] == '/')) return 0;
    }
    return used != 0;
}

/* The .def reader accepts quoted symbols but has no escape for a quote. */
static int export_quote(const char *name)
{
    size_t n = strlen(name);
    if (!n || n >= 64) return -1;
    int quote = matches(name, n, "LIBRARY") || matches(name, n, "EXPORTS");
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = name[i];
        if (c == '"' || (c < 32 && c != '\t') || c == 127) return -1;
        if (!(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z') &&
            !(c >= '0' && c <= '9') && !strchr("_.$?-", c)) quote = 1;
    }
    return quote;
}

static int write_def(FILE *out, const char *path, const ksys_dll_t *table)
{
    /* A bare name is expanded to /LIB/<stem>.K64 by the linker. */
    const char *leaf = strrchr(path, '/') + 1;
    const char *ext = strrchr(leaf, '.');
    if (matches(path, leaf-path, "/LIB/") && ext && ext != leaf &&
        matches(ext, strlen(ext), ".K64")) path = leaf;
    fprintf(out, strpbrk(path, " ;") ? "LIBRARY \"%s\"\n\n" : "LIBRARY %s\n\n", path);
    fputs("EXPORTS\n", out);
    if (!table->func_name) {
        puts("Module has no named exports.");
        return 0;
    }
    for (int i = 0; table[i].func_name; ++i) {
        const char *name = table[i].func_name;
        int quote = export_quote(name);
        if (quote < 0) {
            printf("Cannot represent export %d in a definition file.\n", i + 1);
            return 0;
        }
        fprintf(out, quote ? "\"%s\"\n" : "%s\n", name);
    }
    return !ferror(out);
}

int main(int argc, char** argv)
{

    if (argc != ARGC_VALID) {
        show_help();
        return 0;
    }

    char path[PATH_MAX];
    if (!module_path(path, argv[IN])) {
        puts("Invalid module path.");
        return 1;
    }
    ksys_dll_t* obj_dll = _ksys_dlopen(path);

    if (!obj_dll) {
        printf("File '%s' not found!\n", argv[IN]);
        return 1;
    }

    FILE* outfile = fopen(argv[OUT], "wx");
    if (!outfile) {
        _ksys_dlclose(obj_dll);
        printf("Unable to create file:'%s'!\n", argv[OUT]);
        return 2;
    }

    int failed = !write_def(outfile, path, obj_dll);
    if (fclose(outfile)) failed = 1;
    _ksys_dlclose(obj_dll);
    if (failed) {
        printf("Cannot write definition file '%s'.\n", argv[OUT]);
        if (remove(argv[OUT])) puts("Could not remove incomplete output.");
    }
    return failed ? 3 : 0;
}
