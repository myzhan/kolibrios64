/* Compile like shell-files.c with dead code removal for unrelated commands. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/shell/shell.c"

char command[COMMAND_BYTES];
const char long_command_error[] = "Command exceeds the input limit.\n";
static const unsigned char *input;
static unsigned used;
static char output[COMMAND_BYTES * 12];

long shell_read(unsigned char *c)
{
    if (!*input) return 0;
    *c = *input++;
    return 1;
}

void shell_write(const char *src, unsigned size)
{
    assert(used + size < sizeof output);
    memcpy(output + used, src, size);
    used += size;
    output[used] = 0;
}

static void check_input(const char *keys, const char *line)
{
    input = (const unsigned char *)keys;
    used = 0;
    assert(command_get() == 1);
    assert(!strcmp(command, line) && !*input);
}

int main(void)
{
    check_input("aЖ𐍈z\002\002ы\006\177\n", "aЖы𐍈");
    assert(strstr(output, "\033[7m𐍈\033[27mz"));
    check_input("\033[A\001\006\177\005\b\n", "aы");
    check_input("\020\020\016\033[Dx\033[C\n", "axы");
    check_input("\001\177\002ab\005\006\177\025z\n", "z");
    check_input("end\001front\005!\n", "frontend!");
    check_input("xx\002\b\177\n", "");
    char text[COMMAND_BYTES + 16];
    memset(text, 'a', COMMAND_BYTES - 1);
    strcpy(text + COMMAND_BYTES - 1, "\001\177b\005\n");
    input = (const unsigned char *)text;
    used = 0;
    assert(command_get() == 1);
    assert(command[0] == 'b' && strlen(command) == COMMAND_BYTES - 1);
    strcpy(text + COMMAND_BYTES - 1, "\001Ж\n");
    input = (const unsigned char *)text;
    used = 0;
    assert(command_get() == 0 && strstr(output, long_command_error));
    assert(command_get() < 0);
    puts("PASS Shell editor UTF-8, insertion, deletion, controls, history, limit and EOF");
}
