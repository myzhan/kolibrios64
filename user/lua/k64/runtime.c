#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <kolibri.h>

char *getenv(const char *key)
{
    if (!strcmp(key, "LUA_PATH_5_2"))
        return "?.lua;?/init.lua;/kolibrios/develop/lua/?.lua;/kolibrios/develop/lua/?/init.lua";
    return NULL;
}

/* The child inherits the console. Wait for the same process we launched. */
typedef struct { long status, value; } Child;
extern Child wait_call(long,long,long,long,long) __asm__("k64_call");

int system(const char *line)
{
    if (!line) return 1;
    while (*line == ' ') ++line;
    const char *end = strchr(line, ' ');
    size_t len = end ? end-line : strlen(line);
    char name[4096];
    if (!len || len >= sizeof name) { errno = EINVAL; return -1; }
    memcpy(name, line, len);
    name[len] = 0;
    if (!end) end = "";
    while (*end == ' ') ++end;
    long pid = k64_call(10, 26, (long)name, (long)end, 0);
    if (pid < 0) { errno = ENOENT; return -1; }
    Child result = wait_call(10, 11, pid, 0, 0);
    if (result.status) { errno = EIO; return -1; }
    return result.value;
}
