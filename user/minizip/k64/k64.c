/* KTCC bindings for Gilles Vollant's MiniZip / MiniUnz 1.01e.
 * The CLI sources and the shared original library sources stay unmodified. */
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <utime.h>
#include <time.h>

/* Keep member names relative to the extraction directory. The original
 * CLIs use fixed 256-byte name buffers and assume a trailing NUL. */
static int valid_member(const char *name) {
    if (!*name || *name == '/' || strchr(name, ':') || strchr(name, '\\')) return 0;
    while (*name) {
        if ((unsigned char)*name < 32) return 0;
        if (name[0] == '.' && name[1] == '.' && (!name[2] || name[2] == '/')) return 0;
        const char *next = strchr(name, '/');
        if (!next) break;
        name = next + 1;
    }
    return 1;
}

static int failed;
#define main upstream_main
#ifdef K64_MINIUNZ
#include <unzip.h>

static unzFile archive;

/* Inspect every name before the CLI attempts to list or open any of them.
 * The old unzGetCurrentFileInfo only terminates a name when it fits. */
static unzFile open_archive(const char *path) {
    unzFile file = unzOpen(path);
    if (!file) return NULL;
    unz_global_info info;
    if (unzGetGlobalInfo(file, &info) != UNZ_OK) goto bad;
    for (uLong i = 0; i < info.number_entry; ++i) {
        unz_file_info entry;
        char name[256];
        if (i && unzGoToNextFile(file) != UNZ_OK) goto bad;
        if (unzGetCurrentFileInfo(file, &entry, name, sizeof(name), NULL, 0, NULL, 0) != UNZ_OK ||
            entry.size_filename >= sizeof(name) || strlen(name) != entry.size_filename ||
            !valid_member(name)) goto bad;
    }
    if (unzGoToFirstFile(file) != UNZ_OK) goto bad;
    archive = file;
    return file;
bad:
    unzClose(file);
    return NULL;
}

/* The KolibriOS unix branch fills out the broken-down time but has its
 * utime call commented out. Apply it at the existing mktime call site. */
static time_t stamp(const char *path, struct tm *date) {
    time_t t = mktime(date);
    struct utimbuf times = {t, t};
    if (t != -1 && utime(path, &times)) {
        printf("Cannot set modification time on %s\n", path);
        failed = 1;
    }
    return t;
}

static int open_member(unzFile file, const char *password) {
    unz_file_info info;
    if (unzGetCurrentFileInfo(file, &info, NULL, 0, NULL, 0, NULL, 0) != UNZ_OK ||
        ((info.flag & 1) && !password)) {
        failed = 1;
        return UNZ_PARAMERROR;
    }
    int status = unzOpenCurrentFilePassword(file, (info.flag & 1) ? password : NULL);
    if (status != UNZ_OK) failed = 1;
    return status;
}

static int close_member(unzFile file) {
    int status = unzCloseCurrentFile(file);
    if (status != UNZ_OK) failed = 1;
    return status;
}

#define unzOpen open_archive
#define unzOpenCurrentFilePassword open_member
#define unzCloseCurrentFile close_member
#define mkdir(path, permissions) mkdir(path)
#define mktime(tm) stamp(filename, tm)
#include <miniunz.c>
#else
#include <zip.h>

/* Keep the native path when opening the input, and drop only the volume
 * prefix and leading slashes when storing its name in the central directory. */
static const char *member_name(const char *name) {
    if (name[0] && name[1] == ':') name += 2;
    while (*name == '/') ++name;
    return name;
}

static int close_archive(zipFile file, const char *comment) {
    int status = zipClose(file, comment);
    if (status != ZIP_OK) failed = 1;
    return status;
}

#define zipOpenNewFileInZip3(file, name, ...) zipOpenNewFileInZip3(file, member_name(name), __VA_ARGS__)
#define zipClose close_archive
#include <minizip.c>
#endif
#undef main

int main(int argc, char **argv) {
    int first = 0;
    for (int i = 1; i < argc; ++i) {
        const char *arg = argv[i];
        if (!*arg || strlen(arg) >= MAXFILENAME - 1) {
            puts("Invalid or too long file name");
            return 1;
        }
        if (*arg != '-') {
            if (!first) first = i;
            continue;
        }
        /* As in the original CLI, -p consumes the next argument,
         * even when it begins with an option character. */
        if (strpbrk(arg, "pP")) {
            if (i+1 == argc || !*argv[i+1]) return 1;
            ++i;
        }
#ifdef K64_MINIUNZ
        if (strpbrk(arg, "dD") && i+1 == argc) return 1;
#endif
    }
    if (argc > 1 && !first) return 1;
#ifndef K64_MINIUNZ
    /* The original opens the archive before checking inputs. Validate
     * these first so an absent input cannot truncate a previous backup. */
    if (first) {
        char target[MAXFILENAME+4];
        strcpy(target, argv[first]);
        if (!strchr(target, '.')) strcat(target, ".zip");
        struct stat archive_info;
        int exists = !stat(target, &archive_info);
        for (int i = first+1; i < argc; ++i) {
            struct stat s;
            if (!valid_member(member_name(argv[i])) || stat(argv[i], &s) ||
                !S_ISREG(s.st_mode) || s.st_size >= 0xffffffffL ||
                (exists && archive_info.st_dev == s.st_dev && archive_info.st_ino == s.st_ino)) {
                printf("Cannot add %s\n", argv[i]);
                return 1;
            }
        }
    }
#endif
    int result = upstream_main(argc, argv);
#ifdef K64_MINIUNZ
    if (archive && unzClose(archive) != UNZ_OK) failed = 1;
#endif
    return result ? result : failed;
}
