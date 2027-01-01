#define K64_CONSOLE_EXTERNAL
#include <conio.h>
#include <math.h>

/* Record actual archive calls without changing the screen or key queue. */
static const char *names[32];
static unsigned used;

static void trace(const char *name)
{
    for (unsigned i=0; i<used; ++i)
        if (!strcmp(name,names[i])) return;
    if (used<sizeof names/sizeof names[0]) names[used++]=name;
}

#define CALL(name) (trace(#name), name)

static int save_trace(void)
{
    FILE *file=fopen("/console.log","wb");
    if (!file) return 12;
    for (unsigned i=0; i<used; ++i)
        if (fprintf(file,"%s\n",names[i])<0) return 13;
    return fclose(file)!=0;
}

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
    if (CALL(con_init)() || sqrt(x) != 5 || CALL(con_kbhit)()) return 1;
    if (ungetc('\t', stdin) != '\t' || !CALL(con_kbhit)()) return 2;
    char *result = CALL(con_gets2)(complete, text, sizeof text);
    if (!result || strcmp(result, "replaced") || CALL(con_kbhit)()) return 3;
    if (CALL(con_get_font_height)()!=16) return 8;
#ifdef LIBC_ONLY
    if (CALL(con_init_opt)(80,25,80,25,"KTCC runtime")) return 14;
#endif
    CALL(con_set_title)("KTCC console archive");
    CALL(con_printf)("KTCC archives %d ready\n", (int)sqrt(x));
    for (int i = 0; i < 1500 && !CALL(con_kbhit)(); ++i) k64_call(10, 4, 1, 0, 0);
    if (!CALL(con_kbhit)() || !CALL(con_kbhit)() || CALL(con_getch2)() != 0x1071 || CALL(con_kbhit)()) return 4;
    int col=-1, row=-1;
    int height=CALL(con_set_cursor_height)(5);
    if (CALL(con_get_cursor_height)()!=5 || CALL(con_set_cursor_height)(height)!=5) return 5;
    unsigned flags=CALL(con_set_flags)(0x1e);
    if (CALL(con_get_flags)()!=0x1e || CALL(con_set_flags)(flags)!=0x1e) return 6;
    CALL(con_write_asciiz)("\033[0m");
    CALL(con_cls)();
    CALL(con_write_asciiz)("KTCC _ursor OK");
    CALL(con_set_cursor_pos)(5,0);
    CALL(con_write_string)("c",1);
    CALL(con_get_cursor_pos)(&col,&row);
    if (col!=6 || row!=0) return 7;
    CALL(con_set_cursor_pos)(0,1);
    CALL(con_write_asciiz)("KTCC poll OK\n");
    if (CALL(con_getch)()!='a') return 9;
#ifndef LIBC_ONLY
    int key[4];
    if (CALL(con_get_input)(key, sizeof key)!=3 || memcmp(key,"\033[D",3)) return 10;
#endif
    if (CALL(con_gets)(text,sizeof text)!=text || strcmp(text,"ok\n")) return 11;
    CALL(con_exit)(0);
    return save_trace();
}
