#ifndef K64_VORBIS_IO_H
#define K64_VORBIS_IO_H
#include <stddef.h>
/* open_file_section accepts this caller-owned buffered input. The seek
 * callback uses absolute offsets. close_handle_on_close must be zero. */
typedef struct {
    void *user;
    size_t (*read)(void *,void *,size_t);
    int (*seek)(void *,unsigned);
    long size,begin,end,pos;
    unsigned char data[16384];
} FILE;
#endif
