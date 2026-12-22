// Native storage for the original C-- patterns/history.h. Entries include
// the redirect destination, scroll offset, source flag and encoding override.
// Each tab owns its block. Never keep an entry pointer across reserve().
using dword = unsigned;
struct Visit {
    dword scroll;
    unsigned char encoding, source;
    unsigned short pad;
    dword page, reserved;
    char url[4096];
};
extern "C" long history_resize(void *, unsigned long);
static int cmm_compare(const char *a, const char *b) {
    if (!a || !b) return a != b;
    while (*a && *a==*b) ++a, ++b;
    return (unsigned char)*a-(unsigned char)*b;
}

struct collection {
    Visit *data;
    int count, capacity;
    char *get(int i) { return i>=0 && i<count ? data[i].url : nullptr; }
    bool reserve(int n) {
        if (n<=capacity) return true;
        int next=capacity ? capacity*2 : 2;
        long base=history_resize(data, next*sizeof(Visit));
        if (base<=0) return false;
        data=(Visit *)base;
        capacity=next;
        return true;
    }
    void truncate(int n) { count=n; }
    void add(const char *url) {
        Visit &v=data[count++];
        v.scroll=v.page=0;
        unsigned i=0;
        while (url[i] && i<sizeof(v.url)-1) { v.url[i]=url[i]; ++i; }
        v.url[i]=0;
    }
    void drop() {
        if (data) history_resize(data,0);
        data=nullptr;
        count=capacity=0;
    }
};

#include "history-translated.h"

static_assert(sizeof(Visit)==4112 && __builtin_offsetof(Visit,url)==16);
static_assert(sizeof(_history)==24 && __builtin_offsetof(_history,active)==16);

extern "C" int history_prepare(_history *h) { return h->items.reserve(1); }
extern "C" void history_release(_history *h) { h->clear(); }
extern "C" int history_step(_history *h,int direction) {
    return direction<0 ? h->back() : h->forward();
}
extern "C" int history_add(_history *h,const char *url,unsigned mode) {
    // Reloading the current address must work even at the memory limit.
    if (cmm_compare(url,h->current()) && !h->items.reserve(h->active+1)) return 0;
    h->add(url);
    Visit &v=h->items.data[h->active-1];
    v.source=(unsigned char)mode;
    v.encoding=(unsigned char)(mode>>8);
    v.scroll=v.page=0;
    return 1;
}

// Use the newest page first, in visit order within a page. Internal
// history documents are excluded before counting page boundaries.
extern "C" unsigned history_rows(_history *h, unsigned *rows, unsigned limit) {
    if (!h->active || !limit) return 0;
    Visit *v=h->items.data;
    unsigned page=v[h->active-1].page, skip=page*limit, used=0;
    for (int i=h->active-2;i>=0;--i) {
        if (!cmm_compare(v[i].url,"WebView:history")) continue;
        if (skip) { --skip; continue; }
        if (used==limit) { rows[used++]=0xffffffffu; break; }
        rows[used++]=i;
    }
    for (unsigned i=0;i<used/2;++i) {
        unsigned j=used-1-i, t=rows[i];
        rows[i]=rows[j]; rows[j]=t;
    }
    if (page) rows[used++]=0xfffffffeu;
    return used;
}
