/* Local fixes for the original parser.c only. */
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/* Removing a label or substituting an RTC field shifts the suffix of
 * the line to the left within the same buffer. */
static char *avra_move(char *dst, const char *src)
{
    return memmove(dst, src, strlen(src)+1);
}
#define strcpy avra_move

/* parse_line compares the scratch array before copying .stabs/.stabn
 * into it. Compare the current input instead. Leave RTC comparisons at
 * their actual cursor. */
#define strncmp(src,key,n) strncmp((src)==temp ? line : (src), (key), (n))

/* parse_file's final line lives in fi, which is released immediately
 * after fclose. Preserve the separator for an enclosing .include. */
static int avra_close(struct prog_info *pi, struct file_info *fi, FILE *stream)
{
    if (pi->list_line == fi->buff) pi->list_line = "";
    return fclose(stream);
}
#define fclose(stream) avra_close(pi, fi, (stream))
/* Some shipped .equ lines have over 400 bytes of trailing explanation.
 * Keep the original file_info layout. Only discard the excess comment
 * after an unquoted ';', leaving instructions and string literals subject
 * to the original limit. The only fgetc calls in parser.c are in fgets_new. */
static int avra_getc(FILE *stream, const char *start, const char *cursor)
{
    int c = fgetc(stream);
    if (cursor - start != LINEBUFFER_LENGTH - 1 || c == EOF || IS_ENDLINE(c))
        return c;
    while (start < cursor) {
        if (*start == '"' || *start == '\'' || *start == '\\') break;
        if (*start++ == ';') {
            do c = fgetc(stream); while (c != EOF && !IS_ENDLINE(c));
            break;
        }
    }
    return c;
}
#define fgetc(stream) avra_getc((stream), s, ptr)
#include "parser.c"
