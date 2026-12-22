// Exercise the translated patterns/history.h with deterministic allocation
// failure, including a move on every successful growth.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "history.cpp"

static bool fail;
static size_t mapped;
extern "C" long history_resize(void *old, unsigned long bytes) {
    if (bytes && fail) return -1;
    void *p=bytes ? malloc(bytes) : nullptr;
    if (old && p) memcpy(p,old,mapped);
    free(old);
    mapped=bytes;
    return (long)p;
}

int main() {
    _history h{};
    fail=true;
    assert(!history_prepare(&h) && !h.active);
    fail=false;
    assert(history_prepare(&h));
    assert(history_add(&h,"/first",0x301));
    assert(!history_step(&h,-1));
    h.items.data[0].scroll=90;
    assert(history_add(&h,"/second",0));
    fail=true;
    assert(history_add(&h,"/second",0) && h.active==2);
    assert(!history_add(&h,"/third",0) && h.active==2);
    assert(!strcmp(h.current(),"/second") && h.items.count==2);
    assert(history_step(&h,-1) && history_add(&h,"/first",0x301));
    assert(history_step(&h,1));
    fail=false;
    for (unsigned i=2;i<301;i++) {
        char s[4096];
        snprintf(s,sizeof s,"/page%u",i);
        if (i==300) { memset(s,'&',4095); s[4095]=0; }
        assert(history_add(&h,s,0));
    }
    assert(strlen(h.current())==4095 && h.active==301);
    assert(h.items.data[0].encoding==3 && h.items.data[0].source==1);
    assert(history_add(&h,"WebView:history",0));
    unsigned rows[9];
    assert(history_rows(&h,rows,7)==8 && rows[0]==~0u && rows[7]==300);
    h.items.data[h.active-1].page=1;
    assert(history_rows(&h,rows,7)==9 && rows[0]==~0u && rows[1]==287 && rows[8]==~1u);
    h.items.data[h.active-1].page=42;
    assert(history_rows(&h,rows,7)==8 && rows[0]==0 && rows[7]==~1u);
    assert(history_step(&h,-1) && history_step(&h,-1));
    assert(history_add(&h,"/branch",0) && h.active==301 && !history_step(&h,1));
    assert(history_add(&h,"WebView:history",0) && history_add(&h,"/last",0));
    assert(history_add(&h,"WebView:history",0));
    assert(history_rows(&h,rows,7)==8 && rows[7]==302 && rows[6]==300);
    history_release(&h);
    assert(!mapped && !h.active && !h.items.count && !h.items.data);
    puts("PASS native C-- history, 300+ URLs, paging, branches, allocation failure and release");
}
