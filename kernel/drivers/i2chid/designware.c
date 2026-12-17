/* Native port of drivers/i2chid/{dwi2c.inc,i2chid.asm}. The desktop
 * calls us with interrupts masked. Keep FIFO progress between slices
 * instead of sleeping in the middle of controller or device setup. */
#include <stdint.h>
#include <stddef.h>
#include "touchpad.h"

enum { CON=0, TAR=4, DATA=0x10, SS_H=0x14, SS_L=0x18, FS_H=0x1c, FS_L=0x20,
       MASK=0x30, RAW=0x34, RX_TL=0x38, TX_TL=0x3c, CLEAR=0x40, ENABLE=0x6c,
       STATUS=0x70, HOLD=0x7c, ENABLED=0x9c, PARAM=0xf4, TYPE=0xfc };
enum { READ=256, STOP=512, RESTART=1024, ABORT=64, TFNF=2, TFE=4, RFNE=8, ACTIVE=32 };
enum { INIT, PROBE, REPORT, VALIDATE, POWER, RESET, ACK, WAKE, MODE, POLL, RESTORE };
enum { IDLE, DISABLING, RUNNING, ABORTING };
static const uint8_t addresses[] = {
    0x2c,0x15,0x2a,0x1f,0x10,0x20,0x2b,0x0a,0x05,0x06,0x07,0x14,0x2d,0x3c,0x49,0x4a,0x4b,0x5d
};
static const uint8_t registers[] = {1,0x20,2};
static const uint8_t settings[] = {CON,TAR,FS_H,FS_L,SS_H,SS_L,HOLD,RX_TL,TX_TL,MASK};
struct dw {
    uint8_t bytes[2048];
    unsigned max_input, accepted, amd;
    struct pad pad;
    unsigned data_reg, sp1064;
    uint8_t command[18];
    unsigned saved[sizeof settings], enabled, depth;
    unsigned state, next, due, errors, explicit_reg, pass;
    unsigned descriptor, report_reg, input_reg, command_reg;
    unsigned phase, writes, reads, sent, queued, received, deadline;
    uint32_t output;
    unsigned ready, silent, got_input, previous, duplicates, limit;
    uint8_t last[256];
};
_Static_assert(offsetof(struct dw,max_input)==2048 && offsetof(struct dw,accepted)==2052 && offsetof(struct dw,amd)==2056
               && offsetof(struct dw,pad)==2060 && offsetof(struct dw,pad.config)==2076
               && sizeof(struct dw)<=4608,"i2chid.inc state");
#ifndef DW_MODEL
static inline unsigned dw_read(volatile unsigned *io, unsigned reg) { return io[reg/4]; }
static inline void dw_write(volatile unsigned *io, unsigned reg, unsigned value) { io[reg/4]=value; }
static inline uint64_t clock_now(void) { return __builtin_readcyclecounter(); }
#endif

static unsigned word(const uint8_t *p) { return p[0] | (p[1]<<8); }

static void advance(struct dw *d) {
    d->state=PROBE;
    if (++d->next==sizeof addresses * sizeof registers) {
        if (d->pass++) d->state=RESTORE;
        else { d->next=0; d->due+=10; }
    }
    d->accepted=d->errors=d->explicit_reg=d->ready=0;
    d->previous=d->duplicates=d->got_input=d->silent=0;
    d->limit=100;
}

static void begin(struct dw *d, unsigned now) {
    d->writes=2;
    d->reads=0;
    switch(d->state) {
    case PROBE:
        d->output=registers[d->next % sizeof registers];
        d->reads=30;
        break;
    case REPORT:
        d->output=d->report_reg;
        d->reads=d->descriptor;
        break;
    case MODE: {
        const struct pad_map *m=&d->pad.map;
        unsigned pos=0;
        d->command[pos++]=d->command_reg;
        d->command[pos++]=d->command_reg>>8;
        d->command[pos++]=0x30|(m->mode>=15 ? 15 : m->mode);
        d->command[pos++]=3; /* SET_REPORT, Feature */
        if (m->mode>=15) d->command[pos++]=m->mode;
        d->command[pos++]=d->data_reg;
        d->command[pos++]=d->data_reg>>8;
        d->command[pos++]=m->mode_bytes+3;
        d->command[pos++]=0;
        d->command[pos++]=m->mode;
        for (unsigned i=0;i<m->mode_bytes;i++) d->command[pos++]=3;
        d->writes=pos;
        break;
    }
    case POWER: case RESET: case WAKE:
        d->writes=4;
        d->output=d->command_reg | (d->state==RESET ? 1u : 8u)<<24;
        break;
    default:
        d->writes=d->explicit_reg ? 2 : 0;
        d->output=d->input_reg;
        d->reads=d->max_input;
        break;
    }
    d->sent=d->queued=d->received=0;
    d->deadline=now+5;
    d->phase=DISABLING;
}

/* Count outstanding read commands against RX capacity, including bytes
 * still on the wire. Never put STOP between a register and its data. */
static int transfer(struct dw *d, volatile unsigned *io, unsigned now) {
    unsigned raw=dw_read(io,RAW);
    if (raw & (ABORT|2|8)) {
        dw_write(io,ENABLE,0);
        (void)dw_read(io,CLEAR);
        return -1;
    }
    unsigned status=dw_read(io,STATUS);
    if ((status & RFNE) && d->received<d->queued) {
        d->bytes[d->received++]=dw_read(io,DATA);
        d->deadline=now+5;
    } else if ((status & TFNF) && d->sent<d->writes) {
        unsigned cmd=d->state==MODE ? d->command[d->sent] : (d->output>>(8*d->sent))&255;
        d->sent++;
        if (d->sent==d->writes && !d->reads) cmd|=STOP;
        dw_write(io,DATA,cmd);
    } else if ((status & TFNF) && d->queued<d->reads && d->queued-d->received<d->depth) {
        unsigned cmd=READ;
        if (!d->queued && d->writes) cmd|=RESTART;
        if (++d->queued==d->reads) cmd|=STOP;
        dw_write(io,DATA,cmd);
    } else if (d->sent==d->writes && d->received==d->reads &&
               (status & (TFE|ACTIVE))==TFE) {
        if (dw_read(io,RAW)&ABORT) return -1;
        return 1;
    }
    return 0;
}

/* >0: descriptor (before binding) or size-prefixed input (after binding).
 * -4: emit a relative touchpad sample from pad.motion.
 * -3: release input before resetting a stuck device.
 * -2: reset settled, publish endpoint. -1: finished with this controller. */
int dw_hid_step(struct dw *d, volatile unsigned *io, unsigned now, uint64_t budget) {
    uint64_t start=clock_now();
    if (d->phase==IDLE) {
        if (d->state==INIT) {
            if (dw_read(io,TYPE)!=0x44570140 || (dw_read(io,STATUS)&(ACTIVE|RFNE))) return -1;
            d->enabled=dw_read(io,ENABLE)&1;
            for (unsigned i=0;i<sizeof settings;i++) d->saved[i]=dw_read(io,settings[i]);
            unsigned param=dw_read(io,PARAM);
            d->depth=(param&128) ? ((param>>8)&255)+1 : 8;
            d->due=now;
        }
        if (d->state==POLL && (d->accepted&2) && pad_tick(&d->pad,now)) return -4;
        if ((int32_t)(now-d->due)<0) return 0;
        if (d->state==VALIDATE) {
            if (!d->accepted) { advance(d); return 0; }
            if (!d->ready) d->state=POWER;
            else if ((d->accepted&2) && d->pad.map.mode) d->state=MODE;
            else { d->state=POLL; return -2; }
        }
        dw_write(io,ENABLE,0);
        begin(d,now);
    }
    for (unsigned spins=0;spins<65536;spins++) {
        if (!(spins&15) && clock_now()-start>=budget) return 0;
        if (d->phase==ABORTING) {
            if ((dw_read(io,ENABLE)&2) && (int32_t)(now-d->deadline)<0) return 0;
            dw_write(io,ENABLE,0);
            d->phase=DISABLING;
            d->deadline=now+5;
            d->state=RESTORE;
        }
        if ((int32_t)(now-d->deadline)>=0) {
            if (d->phase==DISABLING) return -1;
            dw_write(io,ENABLE,3);
            d->phase=ABORTING;
            d->deadline=now+2;
            return 0;
        }
        if (d->phase==DISABLING) {
            if (dw_read(io,ENABLED)&1) continue;
            if (d->state==RESTORE) {
                for (unsigned i=0;i<sizeof settings;i++) dw_write(io,settings[i],d->saved[i]);
                dw_write(io,ENABLE,d->enabled);
                return -1;
            }
            if (d->state==INIT) {
                dw_write(io,MASK,0);
                dw_write(io,CON,0x65);
                unsigned high=d->amd ? 145 : 130, low=d->amd ? 225 : 200;
                dw_write(io,FS_H,high); dw_write(io,FS_L,low);
                dw_write(io,SS_H,4*high); dw_write(io,SS_L,4*low);
                dw_write(io,HOLD,d->amd ? 45 : 28); dw_write(io,RX_TL,0); dw_write(io,TX_TL,0);
                d->state=PROBE;
                d->limit=100;
                begin(d,now);
            }
            dw_write(io,TAR,addresses[d->next / sizeof registers]);
            (void)dw_read(io,CLEAR);
            dw_write(io,ENABLE,1);
            d->phase=RUNNING;
        }
        int rc=transfer(d,io,now);
        if (!rc) continue;
        dw_write(io,ENABLE,0);
        d->phase=IDLE;
        d->due=now;
        if (rc<0 && d->state!=ACK && d->state!=WAKE && d->state!=MODE) {
            if (d->state==POLL) {
                if (++d->errors==3) d->explicit_reg^=1;
                if (d->errors>=8) d->state=RESTORE;
                d->due=now+1;
            } else if (d->state==REPORT && !d->ready) {
                /* Sleeping devices may not serve their report map until
                 * after the first power/reset cycle. */
                d->state=POWER;
            } else if (d->accepted && d->ready) d->state=RESTORE;
            else advance(d);
            return 0;
        }
        d->errors=0;
        const uint8_t *p=d->bytes;
        switch(d->state) {
        case PROBE:
            d->descriptor=word(p+4);
            d->max_input=word(p+10);
            if (word(p)!=30 || word(p+2)!=0x100 || !d->descriptor ||
                d->descriptor>sizeof d->bytes || d->max_input<3 || d->max_input>256) {
                advance(d);
                break;
            }
            d->report_reg=word(p+6);
            d->input_reg=word(p+8);
            d->command_reg=word(p+16);
            d->data_reg=word(p+18);
            d->sp1064=word(p+20)==0x093a && word(p+22)==0x0255;
            d->state=REPORT;
            break;
        case REPORT:
            if (pad_parse(&d->pad,p,d->descriptor,d->max_input-2)) {
                d->accepted=2;
                if (d->sp1064 && !d->pad.map.mode) {
                    d->pad.map.mode=3;
                    d->pad.map.mode_bytes=1;
                }
            }
            d->state=VALIDATE;
            return d->descriptor;
        case POWER:
            d->state=RESET;
            d->due=now+1;
            break;
        case RESET:
            d->state=ACK;
            d->due=now+15;
            break;
        case ACK:
            d->state=WAKE;
            break;
        case WAKE:
            d->ready=1;
            d->due=now+1;
            if (!d->accepted) { d->state=REPORT; break; }
            if (d->accepted&2) {
                pad_reset(&d->pad);
                if (d->pad.map.mode) { d->state=MODE; break; }
            }
            d->state=POLL;
            return -2;
        case MODE:
            /* A device may already be in precision mode or may continue
             * emitting its compatibility collection after a rejected write. */
            d->state=POLL;
            return -2;
        case POLL: {
            d->due=now+1;
            unsigned n=word(p);
            if (n<3 || n>d->max_input) {
                d->previous=d->duplicates=0;
                if (!d->got_input && ++d->silent==150) {
                    d->explicit_reg^=1;
                    d->silent=0;
                }
                break;
            }
            /* Some pads replay their last packet until it changes.
             * Ignore trailing bytes outside the HID length prefix. */
            unsigned i=0;
            if (n==d->previous) while (i<n && p[i]==d->last[i]) ++i;
            if (i==n) {
                if (++d->duplicates<d->limit) break;
                d->limit=d->limit>=1500 ? 3000 : 2*d->limit;
                d->duplicates=d->got_input=d->previous=d->silent=d->explicit_reg=0;
                d->state=RESET;
                return -3;
            }
            for (i=0;i<n;i++) d->last[i]=p[i];
            d->previous=n;
            d->got_input=1;
            d->duplicates=0;
            d->limit=100;
            if (d->accepted&2) {
                unsigned id=d->pad.map.id;
                if (!id || p[2]==id) return pad_report(&d->pad,p+2,n-2,now);
                if (!(d->accepted&1)) break;
            }
            return n-2;
        }
        }
        return 0;
    }
    return 0;
}
