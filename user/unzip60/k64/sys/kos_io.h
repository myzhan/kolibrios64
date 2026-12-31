/* Bind the original KOS32 configuration to the native KTCC runtime.
 * Native off_t, long and all file positioning calls already use 64 bits. */
#ifndef K64_UZ_KOS_IO_H
#define K64_UZ_KOS_IO_H
#include <fcntl.h>
#include <unistd.h>
typedef unsigned long z_uint8;
#define Z_UINT8_DEFINED
#define zstat stat
#define zfstat fstat
#define zlseek lseek
#define zfseeko fseek
#define zftello ftell
#define zfopen fopen
#define zfdopen fdopen
#define FZOFFT_FMT "l"
#define FZOFFT_HEX_WID_VALUE "16"
#define mkdir(path, mode) mkdir(path)
/* K64 paths and console streams use UTF-8. Do not reinterpret UTF-8
 * bytes of Unix-created entries through the old Latin-1 to OEM table. */
#define _ISO_INTERN(name) A_TO_N(name)
/* The K64 startup ABI supplies argv and no environment array. Hence no
 * inherited UNZIP/ZIPINFO option defaults. Runtime timestamps use UTC. */
#define getenv(name) ((char *)0)
#define tzset() ((void)0)
#endif
