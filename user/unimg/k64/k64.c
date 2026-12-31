/* Native bindings for Magomed Kostoev and Kiril Lipatov's FAT12.C.
 * The disk image is private memory. Validate the complete allocation graph
 * before the original recursive extractor issues any mkdir or write. */
#include <conio.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>

static int cluster_bytes, default_output;
static void checked_image(void *raw, size_t item, size_t count, FILE *file);

static void stop(const char *message) {
    con_printf("Error in Fat12: %s\n", message);
    con_exit(0);
    exit(1);
}

/* Both original int 40h requests end in a packed pointer. The inline
 * request in writeFile has an additional native pointer at offset 16. */
static void file_request(const void *request) {
    const char *p = request, *name;
    int fn;
    memcpy(&fn, p, sizeof(fn));
    if (fn == 9) {
        memcpy(&name, p+21, sizeof(name));
        if (mkdir(name)) {
            /* /tmp0 and its mount point already exist, and can reject
             * mkdir without reporting a regular EEXIST. */
            struct stat st;
            if (stat(name, &st) || !S_ISDIR(st.st_mode)) stop("Cannot create directory");
        }
    } else {
        int size;
        const void *data;
        if (fn != 2) stop("Invalid file operation");
        memcpy(&size, p+12, sizeof(size));
        memcpy(&data, p+16, sizeof(data));
        memcpy(&name, p+16+sizeof(data)+1, sizeof(name));
        if (k64_call(11, 36, (long)name, (long)data, size)) stop("Cannot write file");
    }
}

/* mkdir_p allocates a work string on every file without freeing it.
 * It has only one live invocation and the kernel limits paths to 4095. */
static char *work_path(size_t n) {
    static char path[4096];
    if (n > sizeof(path)) stop("Output path too long");
    return path;
}

/* Name decoding can briefly copy the final 13-unit slot, including
 * padding, before trimming it. Reserve that scratch space beyond the
 * logical capacity, including after a grow. */
static void *ensure(void *old, size_t n) {
    void *p = realloc(old, n+16);
    if (!p) stop("Not enough memory");
    return p;
}

/* The only variable-length memcpy in FAT12.C copies a file cluster.
 * Its final size % cluster_bytes means a whole cluster when zero.
 * Empty files never enter the copy loop after the preflight below. */
static void *copy_bytes(void *to, const void *from, size_t n) {
    return memcpy(to, from, n ? n : cluster_bytes);
}

#define main upstream_main
#define mkdir unimg_mkdir
#define asm file_request(&info);
#define volatile(...)
#define fread checked_image
#define calloc(n, size) work_path((n)*(size))
#define malloc(n) ensure(NULL, n)
#define realloc ensure
#define memcpy copy_bytes
#pragma pack(push,1)
#include <fat12.c>
#pragma pack(pop)
#undef memcpy
#undef realloc
#undef malloc
#undef calloc
#undef fread
#undef volatile
#undef asm
#undef mkdir
#undef main
#undef printf
#undef puts

static unsigned char seen[4086];
static int clusters;

static void claim(int c) {
    if (c < 2 || c >= clusters+2 || c >= 0xff0 || seen[c])
        stop("Invalid or shared cluster");
    seen[c] = 1;
}

static void check_file(const Fat12 *fs, unsigned char *entry, int c) {
    unsigned size = get32(entry, 28);
    if (!size) {
        if (c) stop("Unexpected cluster on empty file");
        entry[26] = 0xff;
        entry[27] = 0x0f;
        return;
    }
    while (size) {
        claim(c);
        c = fat12__getNextClaster(fs, c);
        size = size > cluster_bytes ? size-cluster_bytes : 0;
    }
    if (c < 0xff8) stop("Excess or invalid cluster");
}

static int safe_byte(unsigned c) {
    return c >= 32 && c != '/' && c != '\\' && c != ':';
}

/* The 32-bit parser looks backwards from each short entry to contiguous
 * long-name slots. Validate slot order and the DOS checksum. Use the short
 * alias for discontiguous slots or characters its byte decoder cannot emit. */
typedef struct {
    unsigned char *slots[20];
    int count, next, checksum;
} LongName;

static void check_name(unsigned char *e, LongName *lfn) {
    if (e[0] == ' ' || e[0] == '.') stop("Invalid short name");
    unsigned sum = 0;
    for (int i = 0; i < 11; ++i) {
        if (!safe_byte(e[i])) stop("Invalid short name");
        sum = (((sum & 1) << 7) + (sum >> 1) + e[i]) & 255;
    }
    if (!lfn->count) {
        if ((e[-21] & 15) == 15) stop("Unexpected long name");
        /* The original tests byte 9, not 8, for an extension. */
        if (e[8] != ' ' && e[9] == ' ') e[9] = 0;
        return;
    }
    if (lfn->next) stop("Incomplete long name");
    int use = sum == lfn->checksum && lfn->count <= 18;
    int length = 0, ended = 0;
    static const unsigned char offsets[] = {1,3,5,7,9,14,16,18,20,22,24,28,30};
    for (int i = 0; i < lfn->count; ++i) {
        unsigned char *slot = lfn->slots[i];
        if (slot != e-32*(i+1)) use = 0;
        for (int j = 0; j < 13; ++j) {
            unsigned char *p = slot+offsets[j];
            unsigned ch = get16(p, 0);
            if (ch == 0 || ch == 0xffff) {
                ended = 1;
                /* The old decoder counts every non-FFFF unit as data. */
                p[0] = p[1] = 0xff;
            } else {
                if (ended || !safe_byte(ch) || (!length && ch == '.')) stop("Invalid long name");
                if (ch > 127) use = 0;
                ++length;
            }
        }
    }
    if (!length || length <= 13*(lfn->count-1)) use = 0;
    if (!use) {
        for (int i = 0; i < lfn->count; ++i) memset(lfn->slots[i], 0, 32);
        if (e[8] != ' ' && e[9] == ' ') e[9] = 0;
        if ((e[-21] & 15) == 15) stop("Unexpected long name");
    }
    lfn->count = 0;
}

static void check_folder(const Fat12 *fs, int c, int depth) {
    if (depth > 48) stop("Directory depth exceeded");
    LongName lfn = {0};
    int ended = 0;
    do {
        int offset = fs->rootDirectory, entries = fs->maxRootEntries;
        if (depth) {
            claim(c);
            offset = fat12__getOffsetByClaster(fs, c);
            entries = cluster_bytes / 32;
        }
        for (int i = 0; i < entries; ++i) {
            unsigned char *e = (unsigned char *)fs->image+offset+32*i;
            if (!e[0]) ended = 1;
            if (ended || e[0] == 229 || (e[11] != 15 && (e[11]&8)) ||
                !memcmp(e, ".          ", 11) || !memcmp(e, "..         ", 11)) {
                memset(e, 0, 32);
                lfn.count = 0;
                continue;
            }
            if (e[11] == 15) {
                int seq = e[0] & 63;
                if (e[0]&64) {
                    lfn.count = lfn.next = seq;
                    lfn.checksum = e[13];
                }
                if (!seq || seq > 20 || seq != lfn.next || e[13] != lfn.checksum ||
                    (e[0]&128) || e[12] || get16(e,26)) stop("Invalid long name slots");
                lfn.slots[--lfn.next] = e;
                continue;
            }
            check_name(e, &lfn);
            int child = get16(e, 26);
            if (e[11]&16) check_folder(fs, child, depth+1);
            else check_file(fs, e, child);
        }
        if (!depth) break;
        c = fat12__getNextClaster(fs, c);
    } while (c < 0xff8);
}

static void checked_image(void *raw, size_t item, size_t count, FILE *file) {
    unsigned char *p = raw;
    if (item != 1 || count < 512 || count > 64*1024*1024 || fread(raw, 1, count, file) != count)
        stop("Invalid image size");
    unsigned bps = get16(p, 11), spc = p[13], reserved = get16(p, 14);
    unsigned roots = get16(p, 17), total = get16(p, 19), spf = get16(p, 22);
    if (!total) total = get32(p, 32);
    if (bps < 512 || bps > 4096 || (bps & (bps-1)) || !spc || spc > 128 ||
        (spc & (spc-1)) || !reserved || !p[16] || !spf || !roots || total > count/bps)
        stop("Invalid boot sector");
    unsigned root = reserved + p[16]*spf;
    unsigned first = root + (roots*32+bps-1)/bps;
    if (first >= total) stop("Invalid data region");
    clusters = (total-first)/spc;
    if (!clusters || clusters >= 4085 || (clusters+1)*3/2+2 > spf*bps)
        stop("Invalid FAT12 geometry");
    Fat12 fs = {0};
    fs.image = raw;
    fs.firstFat = reserved*bps;
    fs.rootDirectory = root*bps;
    fs.dataRegion = first*bps;
    fs.maxRootEntries = roots;
    fs.bytesPerSector = bps;
    fs.sectorsPerClaster = spc;
    cluster_bytes = bps*spc;
    check_folder(&fs, 0, 0);
    /* FAT12.C locates the data area by counting 32-byte entries. Hide
     * any unused tail of the final root sector in the private copy. */
    unsigned padded = (first-root)*bps/32;
    if (padded > 65535) stop("Invalid root directory");
    memset(p+root*bps+roots*32, 0, (padded-roots)*32);
    p[17] = padded;
    p[18] = padded >> 8;

    /* Match /SYS/UNIMG when extracting to /tmp0/1: create a temporary
     * volume only after validation, and never replace an existing disk. */
    if (default_output && !(k64_call(13, 73, 0, 0, 0) & 1) &&
        k64_call(13, 73, 2, 0, 96) < 0 && !(k64_call(13, 73, 0, 0, 0) & 1))
        stop("Cannot create temporary disk");
}

int main(int argc, char **argv) {
    char relative[4096];
    if (argc >= 2) {
        if (!*argv[1] || strlen(argv[1]) > 4086 ||
            (argc >= 3 && (!*argv[2] || strlen(argv[2]) >= 4096)))
            stop("Invalid path");
        default_output = argc < 3 || argv[2][0] == '-';
        /* The default output path is built from the last slash. */
        if (!strchr(argv[1], '/')) {
            strcpy(relative, "./");
            strcat(relative, argv[1]);
            argv[1] = relative;
        }
    }
    return upstream_main(argc, argv) ? 1 : 0;
}
