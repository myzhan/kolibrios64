#!/usr/local/bin/tcc -run
/* TinyCC ex4.c. Query the logical desktop surface through KolibriOS64. */
#include <stdio.h>

typedef struct { long dimensions,depth; } GraphicsInfo;
extern GraphicsInfo k64_call(long,long,long,long,long);

int main(void)
{
    GraphicsInfo screen=k64_call(13,175,0,0,0);
    if (screen.dimensions<0) {
        fprintf(stderr,"Could not query desktop display\n");
        return 1;
    }
    printf("KolibriOS64 display opened.\n");
    printf("width = %d\nheight = %d\ndepth = %d\n",
           (int)(screen.dimensions>>16), (int)(screen.dimensions&65535), (int)screen.depth);
    return 0;
}
