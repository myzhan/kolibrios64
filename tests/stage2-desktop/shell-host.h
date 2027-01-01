/* Keep the real C output path, with a model of the console syscall. */
#include <stdlib.h>
#include "../../user/shell/shell.c"

void shell_quit(unsigned long status)
{
    (void)status;
    abort();
}

static inline int diagnostic(const char *text, unsigned size, const char *message)
{
    return size == strlen(message) && !memcmp(text, message, size);
}
