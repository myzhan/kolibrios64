#include <stdio.h>

extern unsigned long count;
extern unsigned long add_text(const char *text);
static unsigned long *volatile total = &count;

int main(void)
{
    if (*total || add_text("Hello") != 5) return 1;
    if (add_text("\xe4\xb8\x96\xe7\x95\x8c") != 7 || *total != 7) return 2;
    printf("Counted %lu Unicode characters\n", count);
    return 0;
}
