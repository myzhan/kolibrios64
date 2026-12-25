#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define NDEBUG
#include <assert.h>

static int step;
static void last(void) { if(step==2) puts("exit order OK"); }
static void middle(void) { if(step==1) step++; }
static void first(void) { step++; atexit(middle); }

int main(void) {
    assert(++step);
    if(atexit(last) || atexit(first)) return 2;
    exit(7);
}
