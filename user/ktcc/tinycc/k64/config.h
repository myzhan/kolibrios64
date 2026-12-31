/* Private build configuration for the unmodified TinyCC 0.9.26 driver.
 * Both compilers run as K64 processes. Only the generated ELF ABI differs. */
#define TCC_VERSION "0.9.26"
#define CONFIG_TCC_STATIC
#define TCC_UCLIBC
#ifdef K64_CROSS_I386
#define TCC_TARGET_I386
#define CONFIG_TCC_SYSINCLUDEPATHS ""
#define CONFIG_TCC_LIBPATHS ""
#else
#define TCC_TARGET_X86_64
#define CONFIG_TCC_SYSINCLUDEPATHS "{B}/include"
#define CONFIG_TCC_LIBPATHS "{B}/lib"
#endif
#define CONFIG_TCCDIR "/kolibrios/develop/tcc"
#define CONFIG_TCC_CRTPREFIX ""

/* The guest passes arguments without a POSIX environment. Use the
 * driver's normal unset-variable and missing companion compiler paths. */
static inline char *getenv(const char *name) { return (char *)0; }
static inline int execvp(const char *file, char *const argv[]) { return -1; }

/* -s invokes external Unix strip tools, which are absent on K64. */
#define system(command) (tcc_error("external ELF strip is unavailable"), -1)
