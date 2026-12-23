/* Native adaptation of contrib/media/dr_flac/dr_flac.c. Keep dr_flac.h
 * untouched and preserve the original callbacks and allocation ABI. */
#include <stddef.h>
extern long native_call(long,long,long,long,long);
static void *resize(void *ptr,size_t n) {
    long result=native_call(10,50,(long)ptr,n,0);
    return result>0?(void*)result:NULL;
}
#define DRFLAC_MALLOC(n) resize(NULL,n)
#define DRFLAC_REALLOC(p,n) resize(p,n)
#define DRFLAC_FREE(p) ((void)resize(p,0))
#define DRFLAC_ASSERT(e) ((void)0)
#define DR_FLAC_NO_STDIO
#define DR_FLAC_NO_SIMD
#define DRFLAC_IMPLEMENTATION
#define DRFLAC_API static
#define DRFLAC_PRIVATE static
#include "dr_flac.h"

drflac *flac_open(drflac_read_proc read,drflac_seek_proc seek,void *user,
                  const drflac_allocation_callbacks *alloc) {
    return drflac_open(read,seek,user,alloc);
}
drflac *flac_open_relaxed(drflac_read_proc read,drflac_seek_proc seek,drflac_container type,
                          void *user,const drflac_allocation_callbacks *alloc) {
    return drflac_open_relaxed(read,seek,type,user,alloc);
}
void flac_close(drflac *f) { drflac_close(f); }
drflac_uint64 flac_read(drflac *f,drflac_uint64 n,drflac_int16 *dst) {
    return drflac_read_pcm_frames_s16(f,n,dst);
}
drflac_bool32 flac_seek(drflac *f,drflac_uint64 where) {
    return drflac_seek_to_pcm_frame(f,where);
}
