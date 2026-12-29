#include <conio.h>
#include <stdio.h>
#include <string.h>

void cursor_mode(int enable);

static int read_key(const char *expected)
{
    int buffer[5];
    unsigned char *bytes=(unsigned char *)buffer;
    memset(bytes,0xa5,sizeof buffer);
    /* One complete event, including SS3 or CSI, with a 16-byte reserve.
       A short request must leave that same key pending. */
    if(con_get_input(buffer,15)!=0) return 0;
    int n=con_get_input(buffer,16);
    if(n!=strlen(expected) || memcmp(bytes,expected,n)) return 0;
    for(unsigned i=n;i<sizeof buffer;i++) if(bytes[i]!=0xa5) return 0;
    return 1;
}

int main(void)
{
    if(con_init()) return 1;
    con_cls();
    puts("Normal arrows");
    if(!read_key("\033[A") || !read_key("\033[F")) return 2;

    cursor_mode(1);
    puts("Application arrows");
    if(!read_key("\033OA") || !read_key("\033OB") || !read_key("\033OC") ||
       !read_key("\033OD") || !read_key("\033OH") || !read_key("\033OF")) return 3;
    puts("Other keys");
    if(!read_key("\033OP") || !read_key("\033[15~") || !read_key("\033[24~") ||
       !read_key("\033[5~") || !read_key("\033[3~") || !read_key("q")) return 4;
    if(con_getch2()!=0x4b00 || con_getch()!=0 || con_getch()!=0x4d) return 5;

    /* Flags, titles and ordinary files cannot change the cursor prefix. */
    FILE *file=fopen("/private.txt","wb");
    if(!file || fwrite("\033[?1l",1,5,file)!=5 || fclose(file)) return 6;
    unsigned saved=con_set_flags(CON_IGNORE_SPECIALS|7);
    con_write_asciiz("\033[?1l");
    if(!(con_set_flags(saved)&CON_IGNORE_SPECIALS)) return 10;
    con_write_asciiz("\033[0m");
    con_write_asciiz("\033[?10l\033]2;ignore \033[?1l\007");
    puts("Still application");
    if(!read_key("\033OD")) return 7;

    cursor_mode(0);
    puts("Normal again");
    if(!read_key("\033[D")) return 8;

    /* The first 512 bytes end with ESC and '['. */
    char block[515];
    memset(block,' ',510);
    memcpy(block+510,"\033[?1h",5);
    con_write_string(block,sizeof block);
    con_write_asciiz("\nBoundary\n");
    if(!read_key("\033OC")) return 9;
    con_write_asciiz("\033[?1l");
    puts("PASS console input");
    return 0;
}
