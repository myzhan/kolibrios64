// Native Libs v2 fs interface. All paths are UTF-8. N:/ selects physical volume N. Relative names are
// executable-relative, ./... uses the working directory as in libs_v2.
typedef unsigned long U64;
typedef struct { U64 files, directories; } Counts;
typedef struct { U64 meta[4], size; char name[264]; } Entry;
typedef struct { unsigned version, copied, total, reserved[5]; Entry entries[]; } Folder;
_Static_assert(sizeof(Entry)==304 && sizeof(Folder)==32,"BDFE layout");
// Directory callbacks preview each child before descent. Only the operation
// result confirms commit. Single files notify once on success. Paths are
// borrowed during the call, and destination is null for removal.
typedef void (*Progress)(const char *source,const char *destination);
typedef void (*Report)(const char *path,U64 bytes,Counts counts);

// Caller releases these allocations with fs.free.
char *fs_get_full_path(const char *path);
Folder *fs_get_dir_info(const char *path);
void *fs_read(const char *path,U64 *length);
void fs_free(void *p);
Entry *fs_get_dir_position(Folder *folder,unsigned i);
char *fs_get_file_name(Entry *record);
long fs_get_entries_count(const char *path);
long fs_get_size(const char *path,Counts *counts);
long fs_walk(const char *path,Counts *counts,Report report);
long fs_execute(const char *path,const char *args);
long fs_open(const char *path);
long fs_make_dir(const char *path);
int fs_write(const char *path,const void *data,U64 size);
int fs_copy(const char *src,const char *dst);
int fs_move(const char *src,const char *dst);
int fs_remove(const char *path);
int fs_rename(const char *path,const char *leaf);
int fs_callback_copy(const char *src,const char *dst,Progress progress);
int fs_callback_move(const char *src,const char *dst,Progress progress);
int fs_callback_remove(const char *src,Progress progress);
