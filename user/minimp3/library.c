/* Same decoder as contrib/media/minimp3/minimp3.c, using the existing
 * K64 adaptation with its scratch space moved off the 16 KiB stack. */
#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION
#include "../ac97snd/minimp3.h"
