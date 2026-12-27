#define K64_CONSOLE_EXTERNAL
#include <conio.h>
#include <math.h>

static int complete(int ch, char **line, int *capacity, int *cursor)
{
    static char alternative[] = "replaced";
    if (ch != '\t' || *cursor != 0) return 0;
    *line = alternative;
    *capacity = sizeof alternative;
    *cursor = sizeof alternative - 1;
    return 3;
}

int main(void)
{
    char text[8];
    volatile double x = 25;
    if (con_init() || sqrt(x) != 5 || con_kbhit()) return 1;
    if (ungetc('\t', stdin) != '\t' || !con_kbhit()) return 2;
    char *result = con_gets2(complete, text, sizeof text);
    if (!result || strcmp(result, "replaced") || con_kbhit()) return 3;
    con_printf("KTCC archives %d ready\n", (int)sqrt(x));
    for (int i = 0; i < 1500 && !con_kbhit(); ++i) k64_call(10, 4, 1, 0, 0);
    if (!con_kbhit() || !con_kbhit() || con_getch2() != 0x1071 || con_kbhit()) return 4;
    int col=-1, row=-1;
    int height=con_set_cursor_height(5);
    if (con_get_cursor_height()!=5 || con_set_cursor_height(height)!=5) return 5;
    unsigned flags=con_set_flags(0x1e);
    if (con_get_flags()!=0x1e || con_set_flags(flags)!=0x1e) return 6;
    con_write_asciiz("\033[0m");
    con_cls();
    con_write_asciiz("KTCC _ursor OK");
    con_set_cursor_pos(5,0);
    con_write_string("c",1);
    con_get_cursor_pos(&col,&row);
    if (col!=6 || row!=0) return 7;
    con_set_cursor_pos(0,1);
    con_write_asciiz("KTCC poll OK\n");
    return 0;
}
