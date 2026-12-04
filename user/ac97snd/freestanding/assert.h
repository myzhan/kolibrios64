#ifndef K64_AUDIO_ASSERT_H
#define K64_AUDIO_ASSERT_H
#define assert(condition) ((condition) ? (void)0 : __builtin_trap())
#endif
