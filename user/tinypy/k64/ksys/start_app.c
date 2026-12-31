/* TinyPy includes this function from its VM. Use the native ABI for
 * process creation and keep full pointers until the syscall boundary. */
#include <sys/ksys.h>
static inline int start_app(char *name, char *args)
{
    return _ksys_exec(name, args ? args : "");
}
