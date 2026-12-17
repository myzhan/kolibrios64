/* Native adaptation of drivers/i2chid/hidmin.inc and ptp_decode.
 * Track absolute contacts by ID, not by the slot a device packs them in. */
enum { PAD_SLOTS=5, PAD_AGE=8, PAD_DRAG=20, PAD_PULSE=10, PAD_TAP=30, PAD_DIST=64 };
struct pad_field { uint16_t bit, width; };
struct finger_fields { struct pad_field tip, id, x, y; };
struct pad_map {
    struct finger_fields finger[PAD_SLOTS];
    struct pad_field count, button[3];
    unsigned id, slots, bytes, max_x, max_y, mode, mode_bytes;
};
struct pad_contact { unsigned id, active, thumb, seen, generation; int x,y,x0,y0; };
struct pad_tracking {
    struct pad_contact slot[PAD_SLOTS];
    unsigned generation,complete,pending,down, owner, start, peak, moved, strip, dragging;
    unsigned physical, pulse, expiry, last, previous_count;
    int x0,y0,y,fx,fy,rx,ry,scroll;
};
struct pad_config {
    unsigned speed,jitter,jitter_buttons,scroll_step,scroll_invert;
    unsigned tap_enable,tap_drag,right_click,button_zone,right_split;
};
struct pad_motion { int x,y,wheel; unsigned buttons; };
struct pad {
    struct pad_motion motion;
    struct pad_config config;
    struct pad_map map;
    struct pad_tracking track;
    uint16_t input[256],feature[256];
};
static void pad_clear(void *dest,unsigned n) {
    volatile uint8_t *p=dest;
    while (n--) *p++=0;
}
static void pad_reset(struct pad *pad) {
    pad_clear(&pad->motion,sizeof pad->motion);
    pad_clear(&pad->track,sizeof pad->track);
}
static unsigned pad_bits(const uint8_t *data,struct pad_field f) {
    unsigned bits=0;
    for (unsigned i=0;i<f.width;i++) {
        unsigned pos=f.bit+i;
        bits|=((data[pos/8]>>(pos%8))&1u)<<i;
    }
    return bits;
}
struct pad_global { unsigned id,page,width,count,max; };

/* Input and Feature offsets have separate namespaces. Require an actual
 * Touch Pad application so a touchscreen or pen cannot turn into a pad. */
static int pad_scan(struct pad *p,const uint8_t *data,unsigned n,unsigned capacity,
                    unsigned selected) {
    struct pad_map *m=&p->map;
    pad_clear(m,sizeof *m);
    pad_reset(p);
    pad_clear(p->input,sizeof p->input);
    pad_clear(p->feature,sizeof p->feature);
    struct pad_global stack[5],*g=stack;
    pad_clear(g,sizeof *g);
    unsigned depth=0,pad_depth=0,usages[32],used=0,minimum=0,range=0;
    unsigned numbered=0;
    while (n) {
        unsigned tag=*data++; --n;
        if (tag==0xfe) {
            if (n<2 || data[0]+2u>n) return 0;
            unsigned skip=data[0]+2u; n-=skip; data+=skip; continue;
        }
        unsigned size=tag&3, v=0;
        if (size==3) size=4;
        if (size>n) return 0;
        n-=size;
        for (unsigned i=0;i<size;i++) v|=(unsigned)*data++<<(8*i);
        unsigned code=tag&0xfc;
        switch (code) {
        case 0x04: if (v>65535) return 0; g->page=v; break;
        case 0x24: g->max=v; break;
        case 0x74: if (v>32) return 0; g->width=v; break;
        case 0x84: if (!v || v>255) return 0; g->id=v; numbered=1; break;
        case 0x94: if (v>2048) return 0; g->count=v; break;
        case 0xa4: if (g==stack+4) return 0; g[1]=*g; ++g; break;
        case 0xb4: if (g==stack) return 0; --g; break;
        case 0x08: case 0x18: case 0x28:
            if (size<4) v|=g->page<<16;
            if (code==0x18) { minimum=v; range=1; break; }
            if (code==0x28) {
                if (!range || minimum>v || minimum>>16!=v>>16) return 0;
                range=0;
            } else minimum=v;
            for (unsigned j=0;j<=v-minimum && used<32;j++) usages[used++]=minimum+j;
            break;
        case 0xa0:
            ++depth;
            if (!pad_depth && v==1 && used && usages[0]==0xd0005) pad_depth=depth;
            break;
        case 0xc0:
            if (!depth) return 0;
            if (depth==pad_depth) pad_depth=0;
            --depth;
            break;
        case 0x80: case 0xb0: {
            uint16_t *bits=(code==0x80?p->input:p->feature)+g->id;
            unsigned base=*bits, end=base+g->width*g->count;
            if (end>65535) return 0;
            *bits=end;
            if ((v&7)!=2 || !used || !g->width || g->width>16) break;
            for (unsigned i=0;i<g->count && i<used;i++) {
                unsigned u=usages[i];
                struct pad_field f={base+i*g->width,g->width};
                if (code==0xb0) {
                    if (u==0xd0052 && !f.bit && g->width>=2) m->mode=g->id;
                    continue;
                }
                if (!pad_depth) continue;
                if (!selected) {
                    if (u==0xd0042) return g->id+1;
                    continue;
                }
                if (g->id+1!=selected) continue;
                m->id=g->id;
                if (u==0xd0042) {
                    if (m->slots==PAD_SLOTS) return 0;
                    m->finger[m->slots++].tip=f;
                } else if (u==0xd0054) m->count=f;
                else if (u>=0x90001 && u<=0x90003) m->button[u-0x90001]=f;
                else if (m->slots) {
                    struct finger_fields *ff=&m->finger[m->slots-1];
                    if (u==0xd0051) ff->id=f;
                    if (u==0x10030) { ff->x=f; m->max_x=g->max; }
                    if (u==0x10031) { ff->y=f; m->max_y=g->max; }
                }
            }
            break;
        }
        }
        if (!(tag&12)) { if (range) return 0; used=0; }
    }
    if (depth || range || g!=stack || !m->slots || (numbered && !m->id)) return 0;
    for (unsigned i=0;i<m->slots;i++)
        if (!m->finger[i].x.width || !m->finger[i].y.width) return 0;
    if (!m->max_x || m->max_x>65535) m->max_x=1707;
    if (!m->max_y || m->max_y>65535) m->max_y=1060;
    m->bytes=(p->input[m->id]+7)/8+!!m->id;
    if (m->mode) {
        m->mode_bytes=(p->feature[m->mode]+7)/8;
        if (!m->mode_bytes || m->mode_bytes>8) m->mode=0;
    }
    return m->bytes<=capacity;
}

/* Composite pads may put unrelated input reports before the contacts,
 * or place buttons and count before Tip Switch in the same report. */
static int pad_parse(struct pad *p,const uint8_t *data,unsigned n,unsigned capacity) {
    unsigned selected=pad_scan(p,data,n,capacity,0);
    return selected && pad_scan(p,data,n,capacity,selected);
}

static int pad_abs(int a) { return a<0 ? -a : a; }
static int pad_axis(int x,int *anchor,int margin,int *remainder,int speed) {
    int delta=x-*anchor;
    if (pad_abs(delta)<=margin) return 0;
    delta+=delta<0 ? margin : -margin;
    *anchor+=delta;
    int total=delta*speed+*remainder;
    *remainder=total%200;
    return total/200;
}
static int pad_emit(struct pad *p,int dx,int dy,int wheel,unsigned buttons) {
    if (!dx && !dy && !wheel && buttons==p->motion.buttons) return 0;
    p->motion.x=dx; p->motion.y=dy;
    p->motion.wheel=wheel; p->motion.buttons=buttons;
    return -4;
}
/* Time-based releases must also run when the pad returns empty frames. */
static int pad_tick(struct pad *p,unsigned now) {
    struct pad_tracking *t=&p->track;
    if (t->pulse && !p->motion.buttons) return pad_emit(p,0,0,0,t->pulse);
    if (t->pulse && (int32_t)(now-t->expiry)>=0) {
        t->pulse=0;
        return pad_emit(p,0,0,0,t->physical);
    }
    return 0;
}
static int pad_report(struct pad *p,const uint8_t *data,unsigned length,unsigned now) {
    const struct pad_map *m=&p->map;
    struct pad_tracking *t=&p->track;
    const struct pad_config *cfg=&p->config;
    if (length<m->bytes || (m->id && *data++!=m->id)) return 0;
    unsigned count=pad_bits(data,m->count), buttons=0;
    for (unsigned i=0;i<3;i++) if (pad_bits(data,m->button[i])) buttons|=1u<<i;
    int zone=m->max_y*(100-cfg->button_zone)/100;
    int split=m->max_x*cfg->right_split/100;
    if (count>PAD_SLOTS) return 0;
    if (count || !t->pending || now-t->last>PAD_AGE) {
        ++t->generation;
        t->pending=count;
        t->complete=count || m->slots>1;
    }
    t->last=now;
    for (unsigned i=0;i<PAD_SLOTS;i++)
        if (now-t->slot[i].seen>PAD_AGE) t->slot[i].active=0;
    for (unsigned i=0;i<m->slots;i++) {
        const struct finger_fields *ff=&m->finger[i];
        unsigned id=ff->id.width ? pad_bits(data,ff->id) : i;
        int tip=!!pad_bits(data,ff->tip);
        int x=pad_bits(data,ff->x),y=pad_bits(data,ff->y);
        struct pad_contact *c=0,*available=0,*oldest=0;
        for (unsigned j=0;j<PAD_SLOTS;j++) {
            struct pad_contact *a=&t->slot[j];
            if (a->active && a->id==id) c=a;
            if (!a->active && !available) available=a;
            if (a->generation!=t->generation && (!oldest || now-a->seen>now-oldest->seen))
                oldest=a;
        }
        if (!tip) {
            /* Unused slots in packed frames frequently contain ID zero. */
            if (c && m->slots==1) c->active=0;
            continue;
        }
        if (!c) {
            c=available ? available : oldest;
            if (!c) continue;
            c->id=id; c->active=1; c->x0=x; c->y0=y;
            c->thumb=y>=zone;
        }
        if (pad_abs(x-c->x0)>48 || pad_abs(y-c->y0)>48) c->thumb=0;
        c->seen=now; c->generation=t->generation; c->x=x; c->y=y;
    }
    /* Hybrid reports send the total only on the first packet. */
    if (t->pending>m->slots) { t->pending-=m->slots; return 0; }
    t->pending=0;
    struct pad_contact *owner=0,*first=0,*thumb=0;
    unsigned fingers=0;
    for (unsigned i=0;i<PAD_SLOTS;i++) {
        struct pad_contact *c=&t->slot[i];
        if (t->complete && c->generation!=t->generation) c->active=0;
        if (!c->active) continue;
        if (c->thumb) { thumb=c; continue; }
        ++fingers;
        if (!first) first=c;
        if (t->down && c->id==t->owner) owner=c;
    }
    if (!fingers && thumb) { first=thumb; fingers=1; }
    if (!owner) owner=first;
    if (!buttons) t->physical=0;
    else if (!t->physical) {
        t->physical=buttons;
        if (buttons==1 && (cfg->right_click&2) && fingers>=2) t->physical=fingers>=3?4:2;
        else if (buttons==1 && (cfg->right_click&1) && thumb && thumb->x>=split) t->physical=2;
    }
    int dx=0,dy=0,wheel=0;
    if (!owner) {
        if (t->down && cfg->tap_enable && !t->moved && !t->strip && !buttons &&
            now-t->start<=PAD_TAP) {
            t->pulse=t->peak>=3?4:t->peak==2?2:1;
            t->expiry=now+(t->pulse==1 && cfg->tap_drag ? PAD_DRAG : PAD_PULSE);
            if (t->dragging) {
                t->down=t->dragging=0;
                return pad_emit(p,0,0,0,0);
            }
        }
        t->down=t->dragging=0;
    } else {
        int x=owner->x,y=owner->y;
        if (!t->down || t->owner!=owner->id) {
            unsigned handover=t->down;
            t->dragging=!handover && t->pulse==1 && cfg->tap_drag;
            t->pulse=0;
            /* The first finger can lift before the others in a tap.
             * Reset the motion origin without restarting the gesture. */
            if (!handover) {
                t->moved=!!buttons;
                t->start=now;
                t->peak=fingers; t->strip=y>=zone;
            } else {
                if (buttons || t->previous_count<2 || t->strip || owner->thumb ||
                    pad_abs(x-owner->x0)>PAD_DIST || pad_abs(y-owner->y0)>PAD_DIST)
                    t->moved=1;
                if (fingers>t->peak) t->peak=fingers;
            }
            t->owner=owner->id; t->down=1;
            t->x0=t->fx=x; t->y0=t->fy=y;
            t->scroll=t->rx=t->ry=0;
        } else {
            if (fingers>t->peak) t->peak=fingers;
            if (buttons || pad_abs(x-t->x0)>PAD_DIST || pad_abs(y-t->y0)>PAD_DIST)
                t->moved=1;
            if (fingers>=2 && !t->dragging) {
                t->scroll+=(t->y-y)*(cfg->scroll_invert ? -1 : 1);
                wheel=t->scroll/(int)cfg->scroll_step;
                t->scroll%= (int)cfg->scroll_step;
                if (wheel>127) wheel=127;
                if (wheel< -127) wheel=-127;
                if (wheel) t->moved=1;
                t->fx=x; t->fy=y; t->rx=t->ry=0;
            } else if (t->previous_count<2) {
                int margin=t->strip ? cfg->jitter_buttons : cfg->jitter;
                if (now-t->start<=8) margin*=2;
                dx=pad_axis(x,&t->fx,margin,&t->rx,cfg->speed);
                dy=pad_axis(y,&t->fy,margin,&t->ry,cfg->speed);
            } else { t->fx=x; t->fy=y; }
        }
        t->y=y;
    }
    t->previous_count=fingers;
    return pad_emit(p,dx,dy,wheel,t->physical | t->pulse | t->dragging);
}
