#ifndef K64_SYS_TYPES_H
#define K64_SYS_TYPES_H
#include <stddef.h>
#include <time.h>

/* Native file offsets and transfer counts use the full register width.
   Directory identifiers and DOS mode bits retain the SDK's 32-bit ABI. */
typedef long off_t;
typedef long ssize_t;
typedef unsigned ino_t;
typedef unsigned mode_t;
typedef unsigned dev_t;
#endif
