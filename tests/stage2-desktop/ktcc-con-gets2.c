/* Exercise the callback protocol of libraries/console/examples/test_gets2.asm
 * through real Terminal keyboard events and the KTCC C interface. */
#include <conio.h>

static char larger[80];
static int events;

static int at(int col,int row)
{
    int x=-1,y=-1;
    con_get_cursor_pos(&x,&y);
    return col==x && row==y;
}

static int edit(int code,char **line,int *limit,int *pos)
{
    static const unsigned char keys[]={0x0f,0x3b,0x3c,0x48,0x50};
    if(events>=5 || code!=keys[events++]) goto error;
    switch(code) {
    case 0x0f:
        if(!at(2,1) || *pos!=1 || *limit!=8 || strcmp(*line,"abxy")) goto error;
        strcpy(larger,"a[autocomplete]bxy");
        *line=larger;
        *limit=sizeof larger;
        *pos=15;
        return 1;
    case 0x3b:
        if(!at(16,1) || *pos!=15 || *line!=larger || *limit!=sizeof larger) goto error;
        con_write_asciiz("\nF1 help\nAgain> ");
        return 2;
    case 0x3c:
        if(!at(25,3) || *pos!=15) goto error;
        return 0;
    case 0x48:
        if(!at(25,3) || *pos!=15) goto error;
        strcpy(*line,"previous string");
        *pos=strlen(*line);
        return 1;
    case 0x50:
        if(!at(22,3) || *pos!=15) goto error;
        strcpy(*line,"next");
        *pos=4;
        return 1;
    }
error:
    con_printf("\nBad event %d code %x pos %d\n",events,code,*pos);
    *line=NULL;
    return 3;
}

static int stop(int code,char **line,int *limit,int *pos)
{
    if(code!=0x3d || *pos!=1 || !at(8,10)) *line=NULL;
    return 3;
}

int main(void)
{
    char text[8],full[5];
    if(con_init()) return 1;
    con_cls();
    con_set_cursor_height(0);
    con_set_cursor_pos(65,0);
    con_write_asciiz("Input> ");
    char *p=con_gets2(edit,text,sizeof text);
    if(p!=larger || events!=5 || strcmp(p,"txt\n") || !at(0,4)) return 2;
    con_set_cursor_pos(66,6);
    con_write_asciiz("Full> ");
    if(!con_gets(full,sizeof full) || strcmp(full,"xabc") || !at(2,7)) return 3;
    con_set_cursor_pos(65,9);
    con_write_asciiz("Clear> ");
    if(!con_gets(text,sizeof text) || strcmp(text,"ok\n") || !at(0,10)) return 4;
    con_write_asciiz("Stop> ");
    if(con_gets2(stop,text,sizeof text)!=text || strcmp(text,"az")) return 5;
    con_write_asciiz("\nPASS con_gets2\n");
    return 0;
}
