/* Guest build of the same native compiler as ktcc.asm. The -nostdlib
 * entry receives the original command line from startup.inc. */
#define K64_BOOTSTRAP 1
#include "main.c"

const unsigned char *startup_template(void) {
    /* The first 224 bytes are position independent. emit_native replaces
     * the three program-specific fields before publishing each image. */
    return (const unsigned char *)RX_BASE;
}

int _start(char *command) {
#if defined(XDPK_FRONTEND)
    return compiler_main(command, DRIVER_XDPK);
#elif defined(CMM_FRONTEND)
    return compiler_main(command, DRIVER_CMM);
#elif defined(AS_FRONTEND)
    return compiler_main(command, DRIVER_AS);
#elif defined(LD_FRONTEND)
    return compiler_main(command, DRIVER_LD);
#else
    return compiler_main(command, DRIVER_TCC);
#endif
}
