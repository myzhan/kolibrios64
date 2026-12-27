#define TCC_VERSION "0.9.26"
#define CONFIG_TCC_STATIC
#define TCC_TARGET_X86_64
#define TCC_UCLIBC
#define ONE_SOURCE
#ifndef K64_EMBEDDED
#define LIBTCCAPI static
#endif
#define PUB_FUNC static
