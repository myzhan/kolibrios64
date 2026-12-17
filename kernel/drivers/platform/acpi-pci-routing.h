// SPDX-License-Identifier: GPL-2.0-only
// Included after the common bounded AML term and namespace readers.
extern U pci_isa_gsi(U irq);

static U prt_literal(Registry *r,U first,const char *name,U fallback) {
    Object *o=bat_named(r,name,first);
    Span s;
    U n;
    if(!o) return fallback;
    if(!bat_static_data(r,first,o,&s) || !bat_number(&s,&n) || s.p!=s.end) return UNKNOWN;
    return n;
}

// SourceIndex zero with one IRQ or Extended IRQ descriptor. Multiple
// alternatives require evaluating firmware policy, so leave them unresolved.
static U prt_link_irq(Registry *r,U first) {
    Span s,b;
    U bytes,status=prt_literal(r,first,"_STA",15);
    if(status==UNKNOWN || (status&3)!=3 ||
       !bat_static_data(r,first,bat_named(r,"_CRS",first),&s) ||
       *s.p++!=0x11 || !bat_package(&s,&b) || s.p!=s.end ||
       !bat_number(&b,&bytes) || b.end-b.p!=bytes || bytes<5 ||
       b.end[-2]!=0x79) return UNKNOWN;
    Ptr p=b.p;
    if((bytes==5 && p[0]==0x22) || (bytes==6 && p[0]==0x23)) {
        U mask=bat_readle(p+1,2);
        if(mask && !(mask&(mask-1))) return pci_isa_gsi(__builtin_ctz(mask));
    }
    if(bytes==11 && p[0]==0x89 && bat_readle(p+1,2)==6 && p[4]==1)
        return bat_readle(p+5,4);
    return UNKNOWN;
}

static int prt_prefix(const PrtNode *n,const U *path,U length) {
    if(n->length<length) return 0;
    for(U j=0;j<length;j++) if(n->path[j]!=path[j]) return 0;
    return 1;
}

static U prt_node(const PrtTable *p,const U *path,U length) {
    U found=UNKNOWN;
    for(U i=0;i<p->nodes;i++) {
        const PrtNode *n=p->node+i;
        if(n->length!=length || !prt_prefix(n,path,length)) continue;
        if(found!=UNKNOWN) return UNKNOWN;
        found=i;
    }
    return found;
}

static void prt_discover(Registry *r,U first) {
    PrtTable *p=&r->prt;
    Object *hid=bat_named(r,"_HID",first);
    U type,value;
    if(bat_is_hid(hid,"PNP0A03",0x030ad041) || bat_is_hid(hid,"PNP0A08",0x080ad041)) {
        if(prt_literal(r,first,"_SEG",0)!=0) return;
        type=PRT_ROOT;
        value=prt_literal(r,first,"_BBN",0);
        if(value>255) return;
    } else if(bat_is_hid(hid,"PNP0C0F",0x0f0cd041)) {
        type=PRT_LINK;
        value=prt_link_irq(r,first);
    } else {
        type=PRT_DEVICE;
        value=prt_literal(r,first,"_ADR",UNKNOWN);
        if((value>>16)>31 || (value&65535)>7) return;
    }
    if(p->nodes==PRT_NODES) {p->overflow=1;return;}
    PrtNode *n=&p->node[p->nodes++];
    n->type=type;n->value=value;n->length=r->path_length;
    for(U i=0;i<n->length;i++) n->path[i]=r->path[i];
}

static U prt_source(Registry *r,Span *s) {
    U path[PRT_DEPTH],length=r->path_length,count=1;
    int search=1;
    for(U j=0;j<length;j++) path[j]=r->path[j];
    if(s->p==s->end) return UNKNOWN;
    if(*s->p==0x5c) {length=0;s->p++;search=0;}
    while(s->p<s->end && *s->p==0x5e) {
        if(!length) return UNKNOWN;
        length--;s->p++;search=0;
    }
    if(s->p==s->end) return UNKNOWN;
    if(*s->p==0x2e) {count=2;s->p++;}
    else if(*s->p==0x2f && s->end-s->p>=2) {count=s->p[1];s->p+=2;}
    if(!count || count>PRT_DEPTH-length) return UNKNOWN;
    for(U j=0;j<count;j++) if(!bat_segment(s,&path[length+j])) return UNKNOWN;
    for(;;) {
        U k=prt_node(&r->prt,path,length+count);
        if(k!=UNKNOWN) {
            PrtNode *n=&r->prt.node[k];
            return n->type==PRT_LINK?n->value:UNKNOWN;
        }
        if(!search || count!=1 || !length) return UNKNOWN;
        path[length-1]=path[length];
        length--;
    }
}

static void prt_publish(Registry *r,U first) {
    PrtTable *p=&r->prt;
    Object *o=bat_named(r,"_PRT",first);
    if(!o) return;
    U owner=prt_node(p,r->path,r->path_length);
    if(owner==UNKNOWN || p->node[owner].type==PRT_LINK) return;
    p->node[owner].invalid=1;
    Span s,rows;
    if(!bat_static_data(r,first,o,&s) || *s.p++!=0x12 ||
       !bat_package(&s,&rows) || s.p!=s.end || rows.p==rows.end) return;
    U mark=p->rows,count=*rows.p++;
    while(count--) {
        Span row;
        U address,pin,source,index;
        if(rows.p==rows.end || *rows.p++!=0x12 || !bat_package(&rows,&row) ||
           row.p==row.end || *row.p++!=4 || !bat_number(&row,&address) ||
           !bat_number(&row,&pin) || pin>3 || (address>>16)>31) goto malformed;
        int direct=bat_number(&row,&source);
        if(!direct) source=prt_source(r,&row);
        if(!bat_number(&row,&index) || row.p!=row.end) goto malformed;
        if(p->rows==PRT_ROWS) {p->overflow=1;return;}
        PrtRow *e=&p->row[p->rows++];
        e->owner=owner;e->address=address;e->pin=pin|((U)direct<<8);
        e->gsi=direct?(source?UNKNOWN:index):(index?UNKNOWN:source);
    }
    if(rows.p==rows.end) {p->node[owner].invalid=0;return;}
malformed:
    p->rows=mark;
}

// SysV ABI. Walk from the segment-zero root down to each _ADR, then
// look for the nearest route, swizzling once per intervening PCI bridge.
// Bit 32 identifies a direct PCI route with standard low/level semantics.
// Link descriptors need a separate polarity/trigger check before programming.
L pci_prt_resolve(const Registry *r,U bdf,U pin,const U *parents,const L *ari) {
    const PrtTable *p=&r->prt;
    U ids[PRT_DEPTH],owners[PRT_DEPTH],count=0,bus;
    if(!pin || pin>4 || bdf>65535 || !p->rows || p->overflow) return UNKNOWN;
    pin--;
    for(;;) {
        if(count>=PRT_DEPTH) return UNKNOWN;
        ids[count++]=bdf;
        bus=bdf>>8;
        if(!parents[bus]) break;
        bdf=parents[bus]-1;
        if((bdf>>8)>=bus) return UNKNOWN;
    }
    U owner=UNKNOWN;
    for(U i=0;i<p->nodes;i++) if(p->node[i].type==PRT_ROOT && p->node[i].value==bus) {
        if(owner!=UNKNOWN) return UNKNOWN;
        owner=i;
    }
    if(owner==UNKNOWN) return UNKNOWN;
    for(U j=count;j-->0;) {
        owners[j]=owner;
        if(!j || owner==UNKNOWN) continue;
        const PrtNode *parent=&p->node[owner];
        U address=((ids[j]>>3&31)<<16)|(ids[j]&7);
        owner=UNKNOWN;
        for(U i=0;i<p->nodes;i++) {
            const PrtNode *n=&p->node[i];
            if(n->type==PRT_DEVICE && n->value==address &&
               n->length==parent->length+1 && prt_prefix(n,parent->path,parent->length)) {
                if(owner!=UNKNOWN) return UNKNOWN;
                owner=i;
            }
        }
    }
    for(U j=0;j<count;j++) {
        U id=ids[j],b=id>>8,slot=(ari[b>>6]>>(b&63)&1)?0:(id>>3&31);
        if(owners[j]!=UNKNOWN && p->node[owners[j]].invalid) return UNKNOWN;
        U result=UNKNOWN,found=0,direct=1;
        for(U i=0;i<p->rows;i++) {
            const PrtRow *e=&p->row[i];
            U fn=e->address&65535;
            if(e->owner!=owners[j] || (e->pin&255)!=pin || (e->address>>16)!=slot ||
               (fn!=65535 && fn!=(id&7))) continue;
            if(found && result!=e->gsi) return UNKNOWN;
            found=1;result=e->gsi;direct&=e->pin>>8;
        }
        if(found) return result|((L)direct<<32);
        pin=(pin+slot)&3;
    }
    return UNKNOWN;
}
