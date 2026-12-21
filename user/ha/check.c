#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "ha.c"

static char input[65537];
static struct Angles angles;

static int parse(const char *text) {
    size_t n = strlen(text);
    assert(n < sizeof input);
    memcpy(input, text, n);
    return parse_angles(input, n, &angles);
}

int main(void) {
    assert(parse("y\r\n/sys/HACONFIG\r\n-\r\n\r\n/With space \t|a|b\r\nSpace\r\n57\r\n10\r\ns\r\n"));
    assert(angles.mode == 1 && angles.key == 57 && angles.radius == 10);
    assert(!strcmp(angles.actions[3].path, "/With space"));
    assert(!strcmp(angles.actions[3].arguments, "a|b"));
    assert(!angles.actions[2].path[0]);
    assert(parse("3\n-\n-\n-\n-\nShift\n42\n255"));
    assert(angles.mode == 3 && angles.key == 42 && angles.radius == 255);
    assert(!parse("3\n-\n-\n-\n-\nShift\n42"));
    assert(!parse("4\n-\n-\n-\n-\nShift\n42\n10"));
    assert(!parse("2\n-\n-\n-\n-\nShift\n128\n10"));
    assert(!parse("2\n-\n-\n-\n-\nShift\n42\n0"));
    assert(!parse("2\n-\n-\n-\n-\nShift\n42\n256"));
    assert(!parse("2\n-\n-\n-\n-\nShift\n42\n10px"));
    assert(!parse("2\n-\n-\n-\n-\nShift\n42\n10\ns\nextra"));
    char nul[] = "n\n-\n-\n-\n-\nSpace\n57\n10\0x";
    assert(!parse_angles(nul, sizeof nul-1, &angles));
    char long_name[FIELD+1];
    memset(long_name, 'x', FIELD);
    long_name[FIELD] = 0;
    for (int n = FIELD-1; n <= FIELD; ++n) {
        int size = snprintf(input, sizeof input, "1\n/%.*s|%.*s\n-\n-\n-\nSpace\n57\n10", n-1,long_name,n,long_name);
        assert(parse_angles(input,size,&angles) == (n < FIELD));
        size = snprintf(input, sizeof input, "1\n/x|%.*s\n-\n-\n-\nSpace\n57\n10",n,long_name);
        assert(parse_angles(input,size,&angles) == (n < FIELD));
    }
    puts("PASS Hot Angles configuration and KHA2 field limits");
}
