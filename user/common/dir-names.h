#include "dirent.h"

// Directory names live in reusable blocks between the two pane tables and
// the canvas. Growing the heap moves only the canvas, repainted after load.
enum { NAME_BLOCK = 65536, NAME_BLOCKS = (64 * 1024 * 1024) / NAME_BLOCK };
typedef struct {
    char *next_name;
    unsigned available;
} NamePool;
static NamePool *name_owner[NAME_BLOCKS];
static char *name_base;
static long name_table_size(void);
static unsigned name_blocks;

static void release_pool(NamePool *pool) {
    for (unsigned i = 0; i < name_blocks; ++i)
        if (name_owner[i] == pool) name_owner[i] = 0;
    pool->available = 0;
}

static int resize_names(unsigned blocks) {
    long prefix = name_table_size() + blocks * NAME_BLOCK;
    long base = native_call(13, 57, prefix + 4L * client_width * client_height, 0, 0);
    if (base <= 0) return 0;
    name_base = (char *)(base + name_table_size());
    name_blocks = blocks;
    client_prefix = prefix;
    frame = (unsigned *)(base + prefix);
    return 1;
}

static void trim_names(void) {
    unsigned count = name_blocks;
    while (count && !name_owner[count - 1]) --count;
    if (count < name_blocks) resize_names(count);
}

static const char *pool_name(NamePool *pool, const Dirent *entry) {
    char alias[13];
    const char *name = entry->name;
    if (!*name) {
        alias_name(alias, entry->raw_name);
        name = alias;
    }
    unsigned len = ft_length(name, sizeof(entry->name));
    if (len == sizeof(entry->name)) return 0;
    ++len;
    if (len > pool->available) {
        unsigned i = 0;
        while (i < name_blocks && name_owner[i]) ++i;
        if (i == name_blocks && (i == NAME_BLOCKS || !resize_names(i + 1))) return 0;
        name_owner[i] = pool;
        pool->next_name = name_base + i * NAME_BLOCK;
        pool->available = NAME_BLOCK;
    }
    char *out = pool->next_name;
    for (unsigned j = 0; j < len; ++j) out[j] = name[j];
    pool->next_name += len;
    pool->available -= len;
    return out;
}
