#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "docky.c"

static char input[160*1024+1];
static struct Dock dock;

static int parse(const char *text) {
    size_t n = strlen(text);
    assert(n < sizeof input);
    memcpy(input,text,n);
    memset(&dock,0,sizeof dock);
    return parse_dock(input,n,&dock);
}

int main(void) {
    assert(parse("\xef\xbb\xbf[@]\r\nLOCATION=4\nfsize = 1\nashow=1\n"
                 "; comment\n[Music]\nPath = media/midamp\nparam=/my file=a\n"
                 "icon=130\n$=1\n[Disk]\npath=1:/My App\n[Sys]\npath=/SYS/@VOLUME"));
    assert(dock.edge == 4 && dock.flags == 3 && dock.count == 3);
    assert(dock.pins[0].icon == 130 && dock.pins[0].separator == 1);
    assert(!strcmp(dock.pins[0].args,"/my file=a"));
    assert(!strcmp(dock.pins[0].path,"/SYS/media/midamp"));
    assert(!strcmp(dock.pins[1].path,"1:/My App"));
    assert(!strcmp(dock.pins[2].path,"/SYS/@VOLUME"));
    assert(parse("[@]\nlocation=0") == STOP_DOCK);
    assert(parse("[@]\nlocation=0\n[Pin]\npath=setup") == IMPORT_DOCK);
    assert(!parse("[@]\nlocation=1"));
    assert(!parse("[@]\nlocation=5\n[X]\npath=test"));
    assert(!parse("[X]\npath=test\nicon=131"));
    assert(!parse("[X]\npath=test\n$=2"));
    assert(!parse("[X]\npath=test\n[Y]\nicon=1"));
    assert(!parse("[X\npath=test"));
    assert(!parse("[12345678901234567890123456789012]\npath=test"));
    char pins[1024] = {0};
    for (int i = 0; i < 17; ++i) {
        snprintf(pins+strlen(pins),64,"[item%d]\npath=app%d\n",i,i);
        assert(parse(pins) == (i < 16));
    }
    char path_text[4200] = "[X]\npath=";
    char *name = path_text + strlen(path_text);
    memset(name,'x',4090);
    assert(parse(path_text) && strlen(dock.pins[0].path) == 4095);
    name[4090] = 'x';
    assert(!parse(path_text));
    puts("PASS Docky INI paths, parameters, limits and settings");
}
