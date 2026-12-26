#include <shell_api.h>

char string[256];

int main()
{
    if (!shell_ping() || !shell_get_pid()) return 1;
    shell_cls();
    shell_printf("SHELL PID=%d\n\r", shell_get_pid());

    shell_puts("This is a test console application for Shell\n\r");
    shell_puts("Type a string (255 symbols max): ");

    if (!shell_gets(string, sizeof(string))) return 2;
    shell_printf("You typed: %s\n\r", string);

    shell_puts("Press any key: ");
    string[0] = shell_getc();
    shell_printf("\n\rYou pressed: %c", string[0]);
    shell_exit();
    return 0;
}