/* Exercise the native transport with a two-entry DesignWare RX FIFO.
 * The same register model runs in the host probe and the guest fixture. */
#include <stdint.h>
#define DW_MODEL
static unsigned dw_read(volatile unsigned *,unsigned);
static void dw_write(volatile unsigned *,unsigned,unsigned);
static uint64_t clock_now(void);
#include "designware.c"

static const uint8_t mouse[]={
    5,1,9,2,0xa1,1,0x85,7,9,1,0xa1,0,5,9,0x19,1,0x29,3,
    0x15,0,0x25,1,0x75,1,0x95,3,0x81,2,0x75,5,0x95,1,0x81,3,
    5,1,9,0x30,9,0x31,9,0x38,0x15,0x81,0x25,0x7f,0x75,8,0x95,3,0x81,6,0xc0,0xc0
};
/* Touch Pad, one contact per packet (hybrid), report 4. Mode uses an
 * extended ID with two feature bytes to catch truncated SET_REPORT. */
#define FINGER 5,13,9,34,0xa1,2,9,0x42,0x75,1,0x95,1,0x81,2, \
    9,0x51,0x75,7,0x81,2,5,1,9,0x30,9,0x31,0x26,0xff,7,0x75,16,0x95,2,0x81,2,0xc0
#define PAD_HEADER 5,13,9,5,0xa1,1,0x85,4
#define PAD_END 5,13,9,0x54,0x75,8,0x95,1,0x81,2,5,9,9,1,0x75,1,0x81,2, \
    0x75,7,0x81,3,0xc0,5,13,9,14,0xa1,1,0x85,18,9,0x52,0x75,8,0x95,2,0xb1,2,0xc0
static const uint8_t touch[]={PAD_HEADER,FINGER,PAD_END};
struct model {
    unsigned regs[64], touchpad, mode, reg, written, queued, taken, power, reset, polls, bad, drop;
    unsigned stall, missing, stops, restarts, stall_enable, broken, explicit_only, replay, asleep;
};
_Static_assert(sizeof(struct model)<=512,"model allocation");
static uint64_t clock_now(void) { return 0; }

static void dw_write(volatile unsigned *io,unsigned off,unsigned value) {
    struct model *m=(struct model *)io;
    io[off/4]=value;
    if (off==ENABLE) {
        if (value==1) {
            m->reg=m->written=m->queued=m->taken=0;
            if (io[TAR/4]!=0x15 || m->missing) io[RAW/4]=ABORT;
        }
        if (!m->stall_enable) io[ENABLED/4]=value&1;
        return;
    }
    if (off!=DATA) return;
    if (!(io[ENABLE/4]&1)) m->bad++;
    if (value&STOP) m->stops++;
    if (value&READ) {
        if (!!(value&RESTART)!=(!m->queued && !!m->written)) m->bad++;
        if (value&RESTART) m->restarts++;
        if (m->written && m->written!=2) m->bad++;
        if (++m->queued-m->taken>2) m->bad++;
        if (value&STOP) {
            unsigned expected=m->reg==0x1234 ? (m->touchpad ? sizeof touch : sizeof mouse)
                : m->reg==0 || m->reg==0x34 ? (m->touchpad ? 10 : 7) : 30;
            if (m->queued!=expected) m->bad++;
            if (!m->reg && m->explicit_only) io[RAW/4]=ABORT;
            if (m->reg==0x1234 && m->asleep && !m->reset) io[RAW/4]=ABORT;
        }
    } else {
        if (m->touchpad && (m->written>=4 || (m->written==2 && (value&255)==0x3f))) {
            static const uint8_t feature[]={0x35,0,0x3f,3,18,0x36,0,5,0,18,3,3};
            if (m->written>=sizeof feature || (value&255)!=feature[m->written]) m->bad++;
            if (m->written>=4) {
                m->written++;
                if (value&STOP) {
                    if (m->written!=sizeof feature || !m->reset) m->bad++;
                    if (!m->bad) m->mode=1;
                }
                return;
            }
        }
        if (m->written>=4) { m->bad++; return; }
        m->reg|=(value&255)<<(8*m->written++);
        if (!(value&STOP)) return;
        if (m->reg==0x08000035) m->power++;
        else if (m->reg==0x01000035 && m->power) m->reset++;
        else m->bad++;
    }
}

static unsigned dw_read(volatile unsigned *io,unsigned off) {
    struct model *m=(struct model *)io;
    if (off==TYPE) return 0x44570140;
    if (off==PARAM) return 0x180;
    if (off==CLEAR) { io[RAW/4]=0; return 0; }
    if (off==STATUS) return m->stall ? 0 : TFNF|TFE|(m->taken<m->queued ? RFNE : 0);
    if (off!=DATA) return io[off/4];
    unsigned i=m->taken++;
    if (i>=m->queued) { m->bad++; return 0; }
    if (m->reg==0x20) {
        static const uint8_t desc[30]={30,0,0,1,sizeof mouse,0,0x34,0x12,0x34,0,7,0,0,0,0,0,0x35,0};
        if (m->touchpad) {
            if (i==4) return sizeof touch;
            if (i==10) return 10;
            if (i==18) return 0x36;
        }
        if (i==11 && m->broken) return 1;
        return desc[i];
    }
    if (m->reg==0x1234) return m->touchpad ? touch[i] : mouse[i];
    if (m->reg && m->reg!=0x34) return 0xff;
    if (!m->reset) m->bad++;
    if (!i) ++m->polls;
    unsigned n=m->replay ? 10 : m->polls;
    if (m->touchpad) {
        if (!m->mode || n<5 || n>13) return 0;
        /* Move, lift, then double tap without a hardware button. */
        unsigned down=n==5 || n==6 || n==9 || n==12;
        /* The guest fixture doubles speed in SYSTEM.INI. */
        unsigned x=n==5 ? 1200 : m->touchpad==2 ? 715 : 232;
        unsigned y=n==5 ? 800 : m->touchpad==2 ? 503 : 208;
        switch (i) {
        case 0: return 10;
        case 2: return 4;
        case 3: return 2+down;
        case 4: return x&255;
        case 5: return x>>8;
        case 6: return y&255;
        case 7: return y>>8;
        case 8: return down;
        default: return 0;
        }
    }
    if (n<5 || n>=14) return 0;
    /* From 517,387 to 34,92, then double click. */
    if (!i) return m->drop ? 8 : 7;
    if (i==2) return 7;
    if (i==3) return n==10 || n==12;
    if (i==4 && n<10) return n==9 ? 173 : n==6 ? 155 : n==8 ? 157 : 156;
    if (i==5 && n<8) return n==7 ? 161 : 156;
    return 0;
}

#ifdef DW_HOST
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "hid-pointer.c"
static struct hid_pointer_layout bank[HID_LAYOUTS];
static void touchpad_test(void) {
    struct dw d={0};
    struct model m={.touchpad=1};
    struct pad *p=&d.pad;
    p->config=(struct pad_config){100,1,45,64,0,1,1,1,15,50};
    int clicks=0,x=0,y=0;
    for (unsigned tick=0;tick<100;tick++) {
        int n=dw_hid_step(&d,m.regs,tick,1);
        if (n==-4) {
            x+=p->motion.x; y+=p->motion.y; clicks+=p->motion.buttons;
        } else assert(n==0 || n==-2 || n==sizeof touch);
    }
    assert(m.mode && !m.bad && clicks==2 && x==-483 && y==-295 && !p->motion.buttons);
    static const uint8_t mixed[]={PAD_HEADER,0x85,7,5,9,9,2,0x75,8,0x95,1,0x81,2,
        0x85,4,9,3,0x81,2,FINGER,PAD_END};
    assert(pad_parse(p,mixed,sizeof mixed,9));
    assert(p->map.id==4 && p->map.bytes==9 && !p->map.button[1].width &&
           p->map.button[2].width==8 && p->map.finger[0].tip.bit==8);
    static const uint8_t full[]={PAD_HEADER,FINGER,FINGER,FINGER,PAD_END};
    assert(!pad_parse(p,full,sizeof full,17));
    assert(!pad_parse(p,full,sizeof full-1,18));
    assert(pad_parse(p,full,sizeof full,18));
    uint8_t frame[18]={4};
    #define CONTACT(i,id,x,y) do { uint8_t *f=frame+1+5*(i); f[0]=(id)*2+1; \
        f[1]=(x)&255; f[2]=(x)>>8; f[3]=(y)&255; f[4]=(y)>>8; } while(0)
    #define REPORT(NOW,N) (frame[16]=(N),pad_report(p,frame,sizeof frame,(NOW)))
    CONTACT(0,1,100,600);
    CONTACT(1,2,500,700);
    assert(!REPORT(1,2));
    CONTACT(1,1,100,536);
    CONTACT(0,2,500,700);
    assert(REPORT(2,2)==-4 && p->motion.wheel==1 && !p->motion.x);
    frame[6]=2;
    assert(!REPORT(3,1)); /* owner lifted, remaining contact must not jump */
    frame[1]=4;
    assert(!REPORT(4,0));
    CONTACT(0,1,1000,500); CONTACT(1,2,400,700); CONTACT(2,3,800,800);
    assert(!REPORT(10,3));
    frame[1]=2; frame[6]=4; frame[11]=6;
    assert(REPORT(11,0)==-4 && p->motion.buttons==4);
    assert(pad_tick(p,21)==-4 && !p->motion.buttons);
    CONTACT(0,1,1800,2000); frame[17]=1;
    assert(REPORT(24,1)==-4 && p->motion.buttons==2);
    CONTACT(0,1,900,1400);
    REPORT(25,1); assert(p->motion.buttons==2);
    frame[1]=2; frame[17]=0;
    assert(REPORT(26,0)==-4 && !p->motion.buttons);
    CONTACT(0,1,200,300); REPORT(31,1); frame[1]=2;
    assert(REPORT(32,0)==-4 && p->motion.buttons==1);
    CONTACT(0,1,200,300); REPORT(33,1); CONTACT(0,1,500,300);
    assert(REPORT(34,1)==-4 && p->motion.x==149 && p->motion.buttons==1);
    frame[1]=2;
    assert(REPORT(35,0)==-4 && !p->motion.buttons);
    /* Staggered releases retain the peak count even if the owner lifts first. */
    CONTACT(0,1,100,300); CONTACT(1,2,400,300); CONTACT(2,3,700,300);
    assert(!REPORT(36,3));
    frame[1]=2; assert(!REPORT(37,2));
    frame[6]=4; assert(!REPORT(38,1));
    frame[11]=6; assert(REPORT(39,0)==-4 && p->motion.buttons==4);
    assert(pad_parse(p,touch,sizeof touch,8));
    uint8_t one[8]={4,3,10,0,20,0,2,0};
    assert(!pad_report(p,one,8,40));
    one[1]=5; one[6]=0;
    assert(!pad_report(p,one,8,41) && p->track.peak==2);
    one[1]=2; one[6]=2; pad_report(p,one,8,42);
    one[1]=4; one[6]=0;
    assert(pad_report(p,one,8,43)==-4 && p->motion.buttons==2);
    puts("PASS PTP feature negotiation, hybrid and parallel IDs, gestures and drag");
}

int main(void) {
    touchpad_test();
    struct dw d={0};
    struct model m={0};
    unsigned tick=0xfffffff0;
    m.regs[CON/4]=77;
    int online=0, clicks=0,x=0,y=0;
    for (int i=0;i<120;++i) {
        int n=dw_hid_step(&d,m.regs,tick++,1);
        assert(n!=-1);
        if (n==-2) { online++; continue; }
        if (!n) continue;
        if (!online) {
            assert(n==sizeof mouse);
            d.accepted=hid_pointer_parse(d.bytes,n,bank,d.max_input-2)==1;
            assert(d.accepted);
        } else {
            struct hid_digitizer_state state={0};
            struct hid_pointer_packet pkt={0};
            assert(n==5 && hid_pointer_decode(d.bytes+2,n,bank,&pkt,&state));
            x+=pkt.x; y+=pkt.y; clicks+=pkt.buttons;
        }
    }
    assert(online==1 && m.reset==1 && m.power==2 && !m.bad && m.restarts>=2);
    assert(x==-483 && y==-295 && clicks==2);
    assert(m.regs[FS_H/4]==130 && m.regs[FS_L/4]==200 && m.regs[HOLD/4]==28);
    m.polls=4; m.drop=1;
    assert(!dw_hid_step(&d,m.regs,tick++,1));
    m.drop=0; m.explicit_only=1;
    for (int i=0;i<4;++i) dw_hid_step(&d,m.regs,tick++,1);
    assert(d.explicit_reg && !d.errors && m.reg==0x34);
    m.explicit_only=0;
    m.replay=1;
    assert(dw_hid_step(&d,m.regs,tick++,1)==5);
    for (int i=1;i<100;i++) assert(!dw_hid_step(&d,m.regs,tick++,1));
    assert(dw_hid_step(&d,m.regs,tick++,1)==-3);
    for (int i=0;i<20;i++) dw_hid_step(&d,m.regs,tick++,1);
    assert(m.reset==2 && d.state==POLL);
    m.missing=1;
    int done=0;
    for (int i=0;i<12;++i) if (dw_hid_step(&d,m.regs,tick++,1)==-1) { done=1; break; }
    assert(done && m.regs[CON/4]==77 && !m.bad);
    for (unsigned problem=0;problem<4;++problem) {
        d=(struct dw){0}; m=(struct model){0};
        d.amd=1;
        m.stall=problem==0;
        m.broken=problem==1;
        m.stall_enable=problem==2;
        m.regs[ENABLED/4]=m.stall_enable;
        m.regs[CON/4]=89;
        done=0;
        for (int i=0;i<200;i++) {
            int n=dw_hid_step(&d,m.regs,tick++,1);
            if (n==-1) { done=1; break; }
            if (n>0) assert(m.regs[FS_H/4]==145 && m.regs[FS_L/4]==225 && m.regs[HOLD/4]==45);
            assert(n==0 || (problem==3 && n==sizeof mouse));
        }
        if (problem==1 || problem==3) assert(d.pass==2);
        assert(done && m.regs[CON/4]==89 && !m.power && !m.bad);
    }
    d=(struct dw){0}; m=(struct model){.asleep=1};
    for (int i=0;i<50;i++) {
        int n=dw_hid_step(&d,m.regs,tick++,1);
        if (n==sizeof mouse) d.accepted=1;
    }
    assert(m.reset==1 && d.state==POLL && !m.bad);
    puts("PASS DesignWare FIFO, descriptor scan, reset, wrap, pointer, invalid lengths, timeout and restore");
}
#endif
