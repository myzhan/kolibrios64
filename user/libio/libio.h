// SPDX-License-Identifier: LGPL-2.1-or-later
// Libs-Dev libio.inc, native SysV x86-64. As upstream, O_SHARE and O_TEXT
// are reserved. File positions and byte counts now use signed 64-bit longs.
typedef struct LibFile LibFile;
typedef struct {
    unsigned attributes,encoding;
    unsigned char created[8],accessed[8],modified[8];
    unsigned long size;
    char name[264];
} FileInfo;
enum {
    IO_BINARY=0, IO_READ=1, IO_WRITE=2, IO_CREATE=4, IO_SHARE=8, IO_TEXT=16,
    IO_SEEK_SET=0, IO_SEEK_CUR=1, IO_SEEK_END=2,
    FA_READONLY=1, FA_HIDDEN=2, FA_SYSTEM=4, FA_LABEL=8,
    FA_FOLDER=16, FA_ARCHIVED=32, FA_ANY=63
};
int lib_init(void);
unsigned version(void);
FileInfo *file_find_first(const char *dir,const char *pattern,unsigned attrs);
FileInfo *file_find_next(FileInfo *result);
int file_find_close(FileInfo *result);
long file_size(const char *path);
LibFile *file_open(const char *path,unsigned mode);
long file_read(LibFile *handle,void *data,long count);
long file_write(LibFile *handle,const void *data,long count);
// SEEK_END counts *backwards* from EOF, matching file.seek in libio.asm.
int file_seek(LibFile *handle,long offset,unsigned origin);
long file_tell(LibFile *handle);
int file_iseof(LibFile *handle);
int file_seteof(LibFile *handle);
int file_truncate(LibFile *handle);
int file_close(LibFile *handle);
