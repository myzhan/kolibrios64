// SPDX-License-Identifier: GPL-2.0-only
// clang -O2 -fsanitize=address,undefined check.c -o /tmp/check-synergyc
// No real socket or host input is used. Replay partial reads and writes.
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include "synergyc.c"

uint32_t frame[WIDTH*HEIGHT];
static unsigned screen=1920|(1080u<<16),cursor=235|(912u<<16);
static int enabled,opens,closes,connected,refuse,revoked,dns_pending,eof;
static unsigned x,y,mask,scan,keys,resets;
static long dx,dy;
static uint8_t incoming[65536],sent[65536];
static unsigned start,end,written,fragment=1;
static uint64_t now;

long load_bounded(const char *p,void *dst,unsigned long cap) {return -3;}
int click_event(void) {return -1;}
unsigned key_event(void) {return 0;}
uint64_t clock_ticks(void) {return now;}
void present_canvas(void) {}
void draw_text(int x,int y,unsigned ink,const char *s) {
    assert(x>=0 && y>=0 && x+8*strlen(s)<=WIDTH && y+16<=HEIGHT);
}
long resolve_start(const char *host) {
    assert(enabled && !strcmp(host,"lan.test"));
    return dns_pending ? 0 : 0x0100007f;
}
long resolve_poll(void) {return 0x0100007f;}
long input_session(long operation,long a,long b) {
    if (operation==BEGIN) {
        assert(!enabled);
        if (refuse) return -1;
        opens++; enabled=1;
        return 0;
    }
    if (operation==END) {
        enabled=0; closes++; mask=scan=0;
        return 0;
    }
    if (revoked || !enabled) return -1;
    switch (operation) {
    case QUERY: return 0;
    case RESET: mask=scan=0; resets++; return 0;
    case MOVE: x=a; y=b; return x>=(screen&65535) || y>=(screen>>16) ? -1 : 0;
    case BUTTONS: mask=a; return 0;
    case KEY: scan=a; keys++; return 0;
    case WHEEL: dy=a; dx=b; return 0;
    default: assert(0);
    }
}
long native_call(long call,long op,long a,long b,long c) {
    if (call==10 && op==RING_ALLOC) {
        assert(!rx && a==RX_CAP);
        FILE *f=tmpfile();
        assert(f && !ftruncate(fileno(f),RX_CAP));
        unsigned char *p=mmap(NULL,2*RX_CAP,PROT_NONE,MAP_PRIVATE|MAP_ANON,-1,0);
        assert(p!=MAP_FAILED);
        for (unsigned i=0;i<2;i++) {
            void *view=p+i*RX_CAP;
            assert(mmap(view,RX_CAP,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_FIXED,
                        fileno(f),0)==view);
        }
        fclose(f);
        return (long)p;
    }
    if (call==10 && op==RING_FREE) {
        assert(rx && a==(long)rx && !munmap(rx,2*RX_CAP));
        return 0;
    }
    assert(call==13);
    switch (op) {
    case SCREEN:return screen;
    case POINTER:return cursor;
    case DNS_CLOSE:return 0;
    case CONNECT:
        assert(enabled && a==0x0100007f && b==24800);
        connected=1;
        return 0;
    case STATE:return connected;
    case CLOSE:connected=0;return 0;
    case SEND:
        assert(connected && enabled && b>0);
        if (now%5==0) return AGAIN;
        if (b>fragment) b=fragment;
        assert(written+b<=sizeof sent);
        memcpy(sent+written,(void *)a,b);written+=b;
        return b;
    case RECV:
        assert(connected && enabled && b>0);
        if (start==end) return eof?0:AGAIN;
        if (b>fragment) b=fragment;
        if (b>end-start) b=end-start;
        memcpy((void *)a,incoming+start,b);start+=b;
        return b;
    default:assert(0);
    }
}
static void button(void) {click(BUTTON_X|(BUTTON_Y<<16),now);}
static void packet(const char *body,unsigned n) {
    assert(end+4+n<=sizeof incoming);
    put32(incoming+end,n);
    memcpy(incoming+end+4,body,n);
    end+=4+n;
}
static void process(void) {
    unsigned budget=2000;
    while (phase && (start<end || queued || used)) {
        assert(--budget);
        pump(++now);
    }
}
static void greeting(void) {
    button();
    packet("Synergy\0\1\0\6",11);
    packet("QINF",4);
    process();
    assert(phase==READY && !inside);
}
int main(void) {
    char settings[]="[local]\r\nname  = k64\n[remote]\nip = lan.test\nport\t= 24800\r\n";
    configure(settings);
    message("Not connected.");
    paint();
    assert(!phase && !opens);
    edit(0x1c0d);
    click(0,0);
    assert(!opens);
    refuse=1; button();
    assert(!phase && !opens);
    refuse=0;
    set_field(PORT,"65536");
    button();
    assert(!phase && !opens);
    set_field(PORT,"24800");
    dns_pending=1;
    greeting();
    assert(!memcmp(sent,"\0\0\0\x12" "Synergy\0\1\0\6\0\0\0\3k64",22));
    assert(written==44 && be32(sent+22)==18 && tag(sent+26,"DINF"));
    assert(be16(sent+34)==1920 && be16(sent+36)==1080);
    assert(be16(sent+40)==235 && be16(sent+42)==912);
    fragment=4096; written=0;
    screen=3840|(2160u<<16);
    pump(++now); process();
    assert(written==22 && be16(sent+12)==3840 && be16(sent+14)==2160);
    packet("DKDN\0\0\0\0\0\x1e",10); process();
    assert(!keys);
    written=0;
    packet("CALV",4);
    packet("CINN\0\x15\0\x16\0\0\0\0\0\0",14);
    packet("DMMV\1\0\2\0",8);
    packet("DMDN\2",5);
    packet("DMDN\3",5);
    packet("DKDN\0\0\0\0\1\x48",10);
    process();
    assert(inside && x==256 && y==512 && mask==6 && keys==1 && scan==0x148);
    assert(tag(sent+4,"CALV") && tag(sent+12,"CNOP"));
    packet("DKRP\0\0\0\0\0\1\1\x48",12);
    packet("DKUP\0\0\0\0\1\x48",10);
    packet("DMUP\3",5);
    packet("DMWM\0\x78\xff\x88",8);
    process();
    assert(mask==4 && keys==3 && scan==0x1c8 && dx==1 && dy==-1);
    packet("COUT",4); process();
    assert(!inside && !mask && !scan && resets==2);
    uint8_t block[16500]={0};
    memcpy(block,"DCLP",4);
    // Place the next prefix two bytes before the boundary and force a
    // short read exactly at the wrap.
    packet((const char *)block,RX_CAP-head-6);
    process();
    assert(head==RX_CAP-2 && !used);
    fragment=2;
    packet("CALV",4); process();
    assert(head==6 && !used);
    fragment=4096;
    packet((const char *)block,sizeof block);
    packet("CALV",4); process();
    assert(!skip && phase==READY);
    revoked=1; pump(++now);
    assert(!phase && !enabled && !connected && opens==closes);
    revoked=0; dns_pending=0;
    greeting();
    packet("CINN",4);process();
    assert(!phase && !enabled);
    greeting();
    packet("CBYE",4);process();
    assert(!phase && !enabled && !connected);
    greeting(); eof=1; pump(++now); eof=0;
    assert(!phase && !enabled);
    greeting(); pump(deadline);
    assert(!phase && !enabled);
    greeting(); button();
    assert(!phase && !enabled && opens==closes && !rx);
    return 0;
}
