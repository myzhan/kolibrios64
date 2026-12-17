// SPDX-License-Identifier: GPL-2.0-only
// Read-only AML subset for ACPI batteries, AC adapters and PCI routing.
// Compile supported expressions at boot. Never execute firmware bytecode
// or follow AML addresses outside checked ACPI NVS and private EC regions.
#include <stdint.h>
#include <stddef.h>

typedef uint8_t Byte;
typedef uint32_t U;
typedef uint64_t L;
typedef const Byte *Ptr;
typedef struct {Ptr p,end;} Span;
#include "acpi-pci-types.h"
typedef struct {U value; Byte shift,width;} Value; // width 0 = literal
enum { MAX_OPS=192, COMPUTED=255, EC_FIELD=128, DEVICE=1, INCOMPLETE=4 };
typedef struct {Value a,b,c; U op;} Operation;
typedef struct {U id; Span body; Value field; U bytes;} Object;
typedef struct {Ptr end; U first,device;} Scope;
enum { MAX_OBJECTS=1024, MAX_DEPTH=32, SLOTS=8, UNKNOWN=0xffffffffU };
typedef struct {U start,end;} Range;
typedef struct {
    Value sta,state,rate,remaining,voltage,unit,full,design,warn,low;
    Range presence,details;
} Battery;
typedef struct {
    U count,adapters,used,ec_ready,ec_devices;
    Battery slots[SLOTS];
    Value psr[SLOTS];
    Range power[SLOTS];
    U operations;
    Operation code[MAX_OPS];
    Scope scopes[MAX_DEPTH];
    Object objects[MAX_OBJECTS];
    U path[MAX_DEPTH],path_lengths[MAX_DEPTH],path_length;
    U ec_path[MAX_DEPTH],ec_length,ec_fields,ec_regions;
    struct {U id,base,bytes;} regions[8];
    struct {U id; Value field;} ec_names[64];
    PrtTable prt;
} Registry;
typedef struct {
    U count,source,present,state,percent,minutes,remaining,full,rate,voltage,unit,design,warn,low;
} Sample;
_Static_assert(offsetof(Registry,count)==0 && offsetof(Registry,adapters)==4,"driver inventory");
_Static_assert(offsetof(Registry,ec_ready)==12,"EC inventory");
_Static_assert(sizeof(Registry)<=81920,"battery registry");
_Static_assert(sizeof(Sample)==56,"SYSTEM_BATTERY");
extern int battery_nvs(U address,U size);
extern U battery_nvs_byte(U address);
extern U battery_ec_byte(U offset);

static U bat_readle(Ptr p,unsigned n) {
    U v=0;
    for(unsigned i=0;i<n;i++) v|=(U)p[i]<<(8*i);
    return v;
}
static int bat_length_aml(Span *s,U *n) {
    if(s->p==s->end) return 0;
    U lead=*s->p++,more=lead>>6;
    if(s->end-s->p<more || (more && (lead&0x30))) return 0;
    *n=more?((lead&15)|(bat_readle(s->p,more)<<4)):lead;
    s->p+=more;
    return 1;
}
static int bat_package(Span *s,Span *body) {
    Ptr start=s->p;
    U n;
    if(!bat_length_aml(s,&n) || n>s->end-start || n<s->p-start) return 0;
    *body=(Span){s->p,start+n};
    s->p=body->end;
    return 1;
}
static int bat_segment(Span *s,U *id) {
    if(s->p==s->end || s->end-s->p<4) return 0;
    for(int i=0;i<4;i++) {
        Byte c=s->p[i];
        if(c!='_' && !(c>='A' && c<='Z') && !(i && c>='0' && c<='9')) return 0;
    }
    *id=bat_readle(s->p,4);
    s->p+=4;
    return 1;
}
static int bat_path(Span *s) {
    while(s->p<s->end && (*s->p==0x5c || *s->p==0x5e)) s->p++;
    if(s->p==s->end) return 0;
    unsigned count=1;
    if(*s->p==0x2e) {count=2;s->p++;}
    else if(*s->p==0x2f && s->end-s->p>=2) {count=s->p[1];s->p+=2;}
    else if(!*s->p) {s->p++;return 1;}
    U id;
    for(unsigned i=0;i<count;i++) if(!bat_segment(s,&id)) return 0;
    return 1;
}
static int bat_number(Span *s,U *v) {
    if(s->p==s->end) return 0;
    U op=*s->p,n;
    if(op==0 || op==1 || op==255) {
        *v=op==255?UNKNOWN:op;
        s->p++;
        return 1;
    }
    if(op==10) n=1;
    else if(op==11) n=2;
    else if(op==12) n=4;
    else if(op==14) n=8;
    else return 0;
    if(s->end-s->p<=n) return 0;
    if(n==8 && bat_readle(s->p+5,4)) return 0;
    *v=bat_readle(s->p+1,n>4?4:n);
    s->p+=n+1;
    return 1;
}
// Keep resolved scope segments, not pointers into reclaimable firmware
// tables. A branch that would overwrite its parent's path remains usable
// for unqualified operands, but cannot export qualified names.
static U bat_scope_path(Registry *r,Ptr p,Ptr end,U count) {
    if(count>MAX_DEPTH || p==end) return UNKNOWN;
    U at=count;
    if(*p==0x5c) {at=0;p++;}
    while(p<end && *p==0x5e) {
        if(!at) return UNKNOWN;
        at--;p++;
    }
    if(p==end) return UNKNOWN;
    if(*p==0x2e) p++;
    else if(*p==0x2f) p+=2;
    else if(!*p) return at==count?at:UNKNOWN;
    while(p<end) {
        if(at>=MAX_DEPTH || end-p<4) return UNKNOWN;
        U id=bat_readle(p,4);
        if(at<count && r->path[at]!=id) return UNKNOWN;
        r->path[at++]=id;
        p+=4;
    }
    return at<count?UNKNOWN:at;
}
static int bat_inside_ec(Registry *r,U length) {
    if(!r->ec_ready || length>MAX_DEPTH || length<r->ec_length) return 0;
    for(U i=0;i<r->ec_length;i++) if(r->path[i]!=r->ec_path[i]) return 0;
    return 1;
}
static int bat_ec_scope(Registry *r,U length) {
    return length==r->ec_length && bat_inside_ec(r,length);
}
static int bat_ec_field(Registry *r,U id,Value *out) {
    for(U i=0;i<r->ec_fields;i++) {
        if(r->ec_names[i].id==id) {
            *out=r->ec_names[i].field;
            return 1;
        }
    }
    return 0;
}
static int bat_ec_reference(Registry *r,Span *s,Value *out) {
    if(!r->ec_ready || !r->ec_length) return 0;
    U at=r->path_length;
    if(*s->p==0x5c) {at=0;s->p++;}
    else {
        if(at>MAX_DEPTH) return 0;
        while(s->p<s->end && *s->p==0x5e) {
            if(!at) return 0;
            at--;s->p++;
        }
        if(at>r->ec_length) return 0;
        for(U i=0;i<at;i++) if(r->path[i]!=r->ec_path[i]) return 0;
    }
    if(s->p==s->end) return 0;
    U n=1,id;
    if(*s->p==0x2e) {s->p++;n=2;}
    else if(*s->p==0x2f && s->end-s->p>=2) {n=s->p[1];s->p+=2;}
    if(at+n!=r->ec_length+1) return 0;
    while(at<r->ec_length) {
        if(!bat_segment(s,&id) || id!=r->ec_path[at++]) return 0;
    }
    if(!bat_segment(s,&id)) return 0;
    return bat_ec_field(r,id,out);
}
static int bat_skip_data(Span *s) {
    U v;
    Span body;
    if(s->p==s->end) return 0;
    if(bat_number(s,&v)) return 1;
    if(*s->p==13) {
        s->p++;
        while(s->p<s->end) if(!*s->p++) return 1;
        return 0;
    }
    if(*s->p>=0x11 && *s->p<=0x13) {
        s->p++;
        return bat_package(s,&body);
    }
    return bat_path(s);
}
static Object *bat_lookup(Registry *r,U id,U first) {
    for(U i=r->used;i>first;i--) if(r->objects[i-1].id==id) return &r->objects[i-1];
    return NULL;
}
static Object *bat_named(Registry *r,const char *name,U first) {
    return bat_lookup(r,bat_readle((Ptr)name,4),first);
}
static void bat_add(Registry *r,Object o) {
    if(r->used<MAX_OBJECTS) r->objects[r->used++]=o;
}
// Compile only pure integer terms. The result array is topologically ordered:
// operands refer to literals, validated NVS fields or earlier operations.
// A method's locals are private value bindings, never firmware references.
typedef struct {Value local[8]; U defined,budget;} Terms;
static int bat_emit(Registry *r,U op,Value a,Value b,Value c,Value *out) {
    if(r->operations>=MAX_OPS) return 0;
    r->code[r->operations]=(Operation){a,b,c,op};
    *out=(Value){r->operations++,0,COMPUTED};
    return 1;
}
static int bat_term(Registry *r,Span *s,Value *out,Terms *t,U depth) {
    if(depth>=10 || !t->budget || s->p==s->end) return 0;
    t->budget--;
    U v;
    if(bat_number(s,&v)) {*out=(Value){v,0,0};return 1;}
    U op=*s->p;
    if(op==0x5c || op==0x5e || op==0x2e || op==0x2f)
        return bat_ec_reference(r,s,out);
    if(op>=0x60 && op<=0x67) {
        if(!(t->defined&(1U<<(op-0x60)))) return 0;
        s->p++;
        *out=t->local[op-0x60];
        return 1;
    }
    if(bat_segment(s,&v)) {
        Object *o=bat_lookup(r,v,0);
        if(!o) return bat_inside_ec(r,r->path_length) && bat_ec_field(r,v,out);
        if(o->bytes) return 0;
        if(o->field.width) {*out=o->field;return 1;}
        Span body=o->body;
        U saved=t->defined;
        t->defined=0;
        int valid=bat_term(r,&body,out,t,depth+1) && body.p==body.end;
        t->defined=saved;
        return valid;
    }
    // Add, Subtract, Multiply, Divide, shifts, bit operations, Mod,
    // logical operators and unsigned comparisons.
    if(op!=0x72 && op!=0x74 && !(op>=0x77 && op<=0x80) &&
       op!=0x85 && !(op>=0x90 && op<=0x95)) return 0;
    s->p++;
    Value a,b={0},empty={0};
    if(!bat_term(r,s,&a,t,depth+1)) return 0;
    if(op!=0x80 && op!=0x92 && !bat_term(r,s,&b,t,depth+1)) return 0;
    // Arithmetic must discard every side effect (including the remainder).
    if(op==0x78 && (s->p==s->end || *s->p++)) return 0;
    if(op<0x90 && (s->p==s->end || *s->p++)) return 0;
    return bat_emit(r,op,a,b,empty,out);
}
static int bat_store_local(Span *s,Terms *t,Value v) {
    if(s->p==s->end || *s->p<0x60 || *s->p>0x67) return 0;
    unsigned index=*s->p++-0x60;
    t->local[index]=v;
    t->defined|=1U<<index;
    return 1;
}
static int bat_return(Registry *r,Span s,Value *out,Terms *t) {
    return s.p<s.end && *s.p++==0xa4 && bat_term(r,&s,out,t,0) && s.p==s.end;
}
static int bat_result(Registry *r,Span s,Value *out) {
    Terms t;
    t.defined=0;
    t.budget=96;
    int stores=0;
    while(s.p<s.end && *s.p==0x70) {
        s.p++;
        Value v;
        if(++stores>32 || !bat_term(r,&s,&v,&t,0) || !bat_store_local(&s,&t,v)) return 0;
    }
    if(s.p<s.end && *s.p==0xa0) {
        // If (predicate) { Return (yes) } [Else] { Return (no) }
        Span body;
        Value cond,yes,no;
        s.p++;
        if(!bat_package(&s,&body) || !bat_term(r,&body,&cond,&t,0) ||
           !bat_return(r,body,&yes,&t)) return 0;
        if(s.p<s.end && *s.p==0xa1) {
            s.p++;
            if(!bat_package(&s,&body) || s.p!=s.end) return 0;
            s=body;
        }
        return bat_return(r,s,&no,&t) && bat_emit(r,0xa0,cond,yes,no,out);
    }
    if(stores) return bat_return(r,s,out,&t);
    return bat_term(r,&s,out,&t,0) && s.p==s.end;
}
static Value bat_get(Registry *r,const char *name,U first,U fallback) {
    Object *o=bat_named(r,name,first);
    if(!o) return (Value){fallback,0,0};
    U mark=r->operations;
    Value v;
    if(bat_result(r,o->body,&v)) return v;
    r->operations=mark;
    return (Value){UNKNOWN,0,0};
}
static int bat_compile_items(Registry *r,Object *o,Value *values,U need,U minimum) {
    if(!o) return 0;
    Span s=o->body,body;
    Terms t;
    t.defined=0;
    t.budget=160;
    // Model Store(value, Index(package, slot, NullName)) locally. Never
    // mutate the AML namespace or write through a firmware reference.
    U assigned=0, target=0, highest=0;
    Span local_package={0};
    Byte package_slot=0;
    if(s.p<s.end && *s.p==0x70) {
        for(unsigned stores=0;s.p<s.end && *s.p==0x70;stores++) {
            U name,index;
            Value v;
            s.p++;
            if(stores>=32 || s.p==s.end) return 0;
            if(*s.p==0x12) {
                // A temporary package belongs exclusively to this method.
                if(target) return 0;
                local_package.p=s.p;
                if(!bat_skip_data(&s) || s.p==s.end || *s.p<0x60 || *s.p>0x67) return 0;
                local_package.end=s.p;
                package_slot=*s.p++;
                t.defined&=~(1U<<(package_slot-0x60));
                target=package_slot;
                continue;
            }
            if(!bat_term(r,&s,&v,&t,0) || s.p==s.end ||
               (package_slot && *s.p==package_slot)) return 0;
            if(bat_store_local(&s,&t,v)) continue;
            if(*s.p++!=0x88 || s.p==s.end) return 0;
            if(package_slot) name=*s.p++;
            else if(!bat_segment(&s,&name)) return 0;
            if((target && target!=name) || !bat_number(&s,&index) ||
               index>=255 || s.p==s.end || *s.p++) return 0;
            target=name;
            if(index>highest) highest=index;
            if(index<need) {
                values[index]=v;
                assigned|=1U<<index;
            }
        }
        if(s.p==s.end || *s.p++!=0xa4) return 0;
        if(package_slot) {
            if(s.end-s.p!=1 || *s.p!=package_slot) return 0;
            s=local_package;
        } else if(target) {
            U returned;
            if(!bat_segment(&s,&returned) || returned!=target || s.p!=s.end) return 0;
            o=bat_lookup(r,target,0);
            if(!o) return 0;
            s=o->body;
        }
    }
    for(int i=0;i<8 && s.p<s.end && *s.p!=0x12;i++) {
        U id;
        if(!bat_segment(&s,&id) || s.p!=s.end) return 0;
        o=bat_lookup(r,id,0);
        if(!o) return 0;
        s=o->body;
    }
    if(s.p==s.end || *s.p++!=0x12 || !bat_package(&s,&body) || s.p!=s.end ||
       body.p==body.end || *body.p<minimum) return 0;
    U count=*body.p++;
    if(target && highest>=count) return 0;
    for(U i=0;i<count;i++) {
        // AML permits packages with fewer initializers than elements.
        if(i<need && !(assigned&(1U<<i))) {
            if(!bat_term(r,&body,&values[i],&t,0)) return 0;
        } else if(body.p<body.end && !bat_skip_data(&body)) return 0;
    }
    return body.p==body.end;
}
static int bat_items(Registry *r,Object *o,Value *values,U need,U minimum) {
    U mark=r->operations;
    if(bat_compile_items(r,o,values,need,minimum)) return 1;
    r->operations=mark;
    return 0;
}
static int bat_is_hid(Object *o,const char *name,U eisa) {
    if(!o) return 0;
    Span s=o->body;
    U n;
    if(bat_number(&s,&n)) return eisa && n==eisa && s.p==s.end;
    int bytes=eisa?8:9;
    if(s.end-s.p!=bytes+1 || *s.p++!=13) return 0;
    for(int i=0;i<bytes;i++) if(s.p[i]!=name[i]) return 0;
    return 1;
}
// Only bind a private PNP0C09 with a literal resource template for the
// standard data and command ports. No port is ever taken from an AML field.
static int bat_ec_port(Span *s,U port) {
    if(s->p==s->end) return 0;
    Ptr p=s->p;
    if(*p==0x47 && s->end-p>=8 && p[1]<=1 && bat_readle(p+2,2)==port &&
       bat_readle(p+4,2)==port && p[6]<=1 && p[7]==1) s->p+=8;
    else if(*p==0x4b && s->end-p>=4 && bat_readle(p+1,2)==port && p[3]==1) s->p+=4;
    else return 0;
    return 1;
}
// Resolve a named resource buffer returned by a zero-argument method.
// Short aliases cannot escape the device or form an unbounded cycle.
static int bat_static_data(Registry *r,U first,Object *o,Span *s) {
    for(U depth=0;o && depth<8;depth++) {
        U name;
        *s=o->body;
        Span ref=*s;
        if(!bat_segment(&ref,&name) || ref.p!=ref.end) return s->p!=s->end;
        o=bat_lookup(r,name,first);
    }
    return 0;
}
// OperationRegion offsets and lengths may be references to previously
// declared constants. Never derive a physical address from a live field.
static int bat_constant(Registry *r,Span *s,U *value) {
    U id;
    Span data;
    if(bat_number(s,value)) return 1;
    if(!bat_segment(s,&id) || !bat_static_data(r,0,bat_lookup(r,id,0),&data)) return 0;
    return bat_number(&data,value) && data.p==data.end;
}
static int bat_ec_literal(Registry *r,U first,const char *name,U fallback,U *v) {
    Object *o=bat_named(r,name,first);
    if(!o) {*v=fallback;return 1;}
    Span s;
    return bat_static_data(r,first,o,&s) && bat_number(&s,v) && s.p==s.end;
}
static int bat_ec_resources(Registry *r,U first) {
    U lock,sta,size;
    if(!bat_is_hid(bat_named(r,"_HID",first),"PNP0C09",0x090cd041) ||
       !bat_ec_literal(r,first,"_GLK",0,&lock) || lock ||
       !bat_ec_literal(r,first,"_STA",15,&sta) || (sta&3)!=3) return 0;
    Object *o=bat_named(r,"_CRS",first);
    Span s,body;
    if(!bat_static_data(r,first,o,&s) || *s.p++!=0x11 || !bat_package(&s,&body) || s.p!=s.end ||
       !bat_number(&body,&size) || body.end-body.p!=size) return 0;
    Ptr start=body.p;
    if(!bat_ec_port(&body,0x62) || !bat_ec_port(&body,0x66) ||
       body.end-body.p!=2 || body.p[0]!=0x79) return 0;
    if(!body.p[1]) return 1;
    Byte sum=0;
    while(start<body.end) sum+=*start++;
    return !sum;
}
static void bat_publish(Registry *r,U first) {
    Object *hid=bat_named(r,"_HID",first);
    if(bat_is_hid(hid,"ACPI0003",0)) {
        if(r->adapters<SLOTS) {
            U i=r->adapters++;
            r->power[i].start=r->operations;
            r->psr[i]=bat_get(r,"_PSR",first,UNKNOWN);
            r->power[i].end=r->operations;
        }
        return;
    }
    if(r->count==SLOTS || !bat_is_hid(hid,"PNP0C0A",0x0a0cd041)) return;
    Battery *b=&r->slots[r->count++];
    b->presence.start=r->operations;
    b->sta=bat_get(r,"_STA",first,0x1f);
    b->presence.end=b->details.start=r->operations;
    Value fields[9];
    Value unknown={UNKNOWN,0,0};
    b->state=b->rate=b->remaining=b->voltage=unknown;
    if(bat_items(r,bat_named(r,"_BST",first),fields,4,4)) {
        b->state=fields[0];b->rate=fields[1];b->remaining=fields[2];b->voltage=fields[3];
    }
    b->unit=b->full=b->design=b->warn=b->low=unknown;
    unsigned base=bat_items(r,bat_named(r,"_BIX",first),fields,8,20);
    if(base || bat_items(r,bat_named(r,"_BIF",first),fields,7,13)) {
        b->unit=fields[base];b->design=fields[base+1];b->full=fields[base+2];
        b->warn=fields[base+5];b->low=fields[base+6];
    }
    b->details.end=r->operations;
}
static int bat_fields_aml(Registry *r,Span s,int ec) {
    U id,bit=0,n;
    if(!bat_segment(&s,&id) || s.p==s.end) return 0;
    U base=0,bytes=0;
    if(ec) {
        for(U i=0;i<r->ec_regions;i++) {
            if(r->regions[i].id!=id) continue;
            base=r->regions[i].base;
            bytes=r->regions[i].bytes;
        }
    } else {
        Object *region=bat_lookup(r,id,0);
        if(!region) return 0;
        base=region->field.value;
        bytes=region->bytes;
    }
    if(!bytes) return 0;
    U flags=*s.p++;
    if((flags&0x10) || (ec && (flags&15)>1)) return 0;
    while(s.p<s.end) {
        if(!*s.p) {id=0;s.p++;}
        else if(*s.p==1 && s.end-s.p>=3) {
            if(ec && ((s.p[1]&15)>1 || s.p[2])) return 0;
            s.p+=3;
            continue;
        }
        else if(!bat_segment(&s,&id)) return 0;
        if(!bat_length_aml(&s,&n) || n>bytes*8-bit) return 0;
        if(id && n && n<=32) {
            Value v={base+bit/8,(ec?EC_FIELD:0)|(bit%8),n};
            if(ec) {
                Value old;
                if(r->ec_fields>=64) return 0;
                if(bat_ec_field(r,id,&old)) {r->ec_ready=0;return 0;}
                r->ec_names[r->ec_fields].id=id;
                r->ec_names[r->ec_fields++].field=v;
            } else bat_add(r,(Object){.id=id,.field=v});
        }
        bit+=n;
    }
    return 1;
}

#include "acpi-pci-routing.h"

enum { DISCOVER, REGIONS, FIELDS, PUBLISH };
// Walk scoped objects without recursion. Recognize Return and bounded
// package updates. Unsupported terms end their own scope.
static void bat_walk(Registry *r,Span s,U pass) {
    r->used=0;
    r->path_lengths[0]=0;
    unsigned depth=0;
    r->scopes[0]=(Scope){s.end,0,0};
    for(;;) {
        if(s.p>=s.end || r->used==MAX_OBJECTS) {
            Scope frame=r->scopes[depth];
            r->path_length=r->path_lengths[depth];
            if(pass==DISCOVER && (frame.device&DEVICE) &&
               bat_is_hid(bat_named(r,"_HID",frame.first),"PNP0C09",0x090cd041)) {
                r->ec_devices++;
                r->ec_ready=r->ec_devices==1 && !(frame.device&INCOMPLETE) &&
                            r->used<MAX_OBJECTS && r->path_length && r->path_length<=MAX_DEPTH &&
                            bat_ec_resources(r,frame.first);
                if(r->ec_ready) {
                    r->ec_length=r->path_length;
                    for(U i=0;i<r->ec_length;i++) r->ec_path[i]=r->path[i];
                }
            }
            if(pass==REGIONS && bat_ec_scope(r,r->path_length) && !(frame.device&DEVICE)) {
                // Reopened scopes may add fields, never override ownership.
                if((frame.device&INCOMPLETE) || bat_named(r,"_GLK",frame.first) ||
                   bat_named(r,"_STA",frame.first) || bat_named(r,"_CRS",frame.first) ||
                   bat_named(r,"_HID",frame.first)) r->ec_ready=0;
            }
            if(r->path_length && r->path_length<=PRT_DEPTH && r->used<MAX_OBJECTS &&
               !(frame.device&INCOMPLETE)) {
                if(pass==DISCOVER && (frame.device&DEVICE)) prt_discover(r,frame.first);
                if(pass==PUBLISH) prt_publish(r,frame.first);
            }
            if(pass==PUBLISH && (frame.device&DEVICE)) bat_publish(r,frame.first);
            r->used=frame.first;
            if(!depth) return;
            s.p=frame.end;
            s.end=r->scopes[--depth].end;
            continue;
        }
        U op=*s.p++,id;
        if(op==0x5b && s.p<s.end) op=0x5b00+*s.p++;
        Span body;
        if(op==0x10 || op==0x5b82 || op==0x5b85) {
            if(!bat_package(&s,&body)) goto stop;
            Ptr path=body.p;
            if(!bat_path(&body) || depth+1>=MAX_DEPTH) continue;
            r->path_lengths[depth+1]=bat_scope_path(r,path,body.p,r->path_lengths[depth]);
            r->scopes[++depth]=(Scope){body.end,r->used,op==0x5b82};
            s=body;
        } else if(op==8) {
            if(!bat_segment(&s,&id)) goto stop;
            Ptr start=s.p;
            if(!bat_skip_data(&s)) goto stop;
            bat_add(r,(Object){.id=id,.body={start,s.p}});
        } else if(op==0x14 || op==0x5b81 || op==0x5b83 || op==0x5b84 ||
                  op==0x5b86 || op==0x5b87 || op==0xa0 || op==0xa1 || op==0xa2) {
            if(!bat_package(&s,&body)) goto stop;
            if(op==0x5b81) {
                if(pass==PUBLISH) {
                    U mark=r->used;
                    if(!bat_fields_aml(r,body,0)) r->used=mark;
                } else if(pass==FIELDS && bat_ec_scope(r,r->path_lengths[depth])) {
                    U mark=r->ec_fields;
                    if(!bat_fields_aml(r,body,1)) r->ec_fields=mark;
                }
            }
            if(op==0x14 && bat_segment(&body,&id) && body.end-body.p>=2) {
                if(*body.p++&7) body.p=body.end;
                else if(*body.p==0xa4) body.p++;
                else if(*body.p!=0x70 && *body.p!=0xa0) body.p=body.end;
                bat_add(r,(Object){.id=id,.body=body});
            }
        } else if(op==0x5b80) {
            U address,size;
            if(!bat_segment(&s,&id) || s.p==s.end) goto stop;
            U space=*s.p++;
            if(!bat_constant(r,&s,&address) || !bat_constant(r,&s,&size)) goto stop;
            if(pass==PUBLISH) {
                // Even a rejected region shadows an outer name. Its fields
                // must never resolve against the parent's physical address.
                U bytes=0;
                if(space==0 && size && size<=0x100000 && (L)address+size<=0x100000000ULL &&
                   battery_nvs(address,size)) bytes=size;
                bat_add(r,(Object){.id=id,.field={address,0,0},.bytes=bytes});
            }
            if(pass==REGIONS && space==3 && bat_ec_scope(r,r->path_lengths[depth])) {
                if(address>=256 || !size || size>256-address || r->ec_regions>=8) {
                    r->ec_ready=0;
                    continue;
                }
                for(U i=0;i<r->ec_regions;i++)
                    if(r->regions[i].id==id) r->ec_ready=0;
                r->regions[r->ec_regions].id=id;
                r->regions[r->ec_regions].base=address;
                r->regions[r->ec_regions++].bytes=size;
            }
        } else if(op==6) {
            Ptr start=s.p;
            if(!bat_path(&s)) goto stop;
            Ptr end=s.p;
            if(bat_segment(&s,&id)) bat_add(r,(Object){.id=id,.body={start,end}});
            else if(!bat_path(&s)) goto stop;
        } else if(op==0x5b01 || op==0x5b02 || op==0x15) {
            if(!bat_path(&s)) goto stop;
            unsigned extra=op==0x15?2:op==0x5b01;
            if(s.end-s.p<extra) goto stop;
            s.p+=extra;
        } else if(op!=0xa3) {
stop:       r->scopes[depth].device|=INCOMPLETE;
            s.p=s.end;
        }
    }
}
// The caller supplies one verified DSDT and up to 32 SSDTs. Resolve
// resources across the entire namespace before compiling any clients.
void battery_parse(Registry *r,const Span *tables,U count) {
    if(count>33) return;
    for(U pass=DISCOVER;pass<=PUBLISH;pass++) {
        if((pass==REGIONS || pass==FIELDS) && !r->ec_ready) continue;
        for(U i=0;i<count;i++) bat_walk(r,tables[i],pass);
    }
}
// No shared scratch space: concurrent battery queries use separate samples.
// One snapshot per syscall, including repeated references to the same EC
// byte. A failed transaction invalidates dependent values only. No retry
// within this sample and no fallback from an EC offset to physical memory.
typedef struct {
    L data[MAX_OPS];
    Byte invalid[MAX_OPS];
    Byte ec_address[32],ec_value[32];
    U ec_count,ec_enabled;
} Readings;
static U bat_ec_read(Readings *sample,U address,Byte *invalid) {
    for(U i=0;i<sample->ec_count;i++)
        if(sample->ec_address[i]==address) return sample->ec_value[i];
    if(sample->ec_enabled && sample->ec_count<32 && address<256) {
        U value=battery_ec_byte(address);
        if(value<=255) {
            sample->ec_address[sample->ec_count]=address;
            sample->ec_value[sample->ec_count++]=value;
            return value;
        }
    }
    sample->ec_enabled=0;
    *invalid=1;
    return 0;
}
static L bat_read(Value v,Readings *sample,Byte *invalid) {
    if(v.width==COMPUTED) {
        *invalid|=sample->invalid[v.value];
        return sample->data[v.value];
    }
    if(!v.width) return v.value;
    L n=0;
    U shift=v.shift&7;
    for(unsigned i=0;i*8U<(U)v.width+shift;i++) {
        U byte=(v.shift&EC_FIELD)?bat_ec_read(sample,v.value+i,invalid):battery_nvs_byte(v.value+i);
        n|=(L)byte<<(8*i);
    }
    return (n>>shift)&((1ULL<<v.width)-1);
}
static L bat_eval(const Operation *op,Readings *sample,Byte *invalid) {
    L a=bat_read(op->a,sample,invalid);
    if(op->op==0xa0) return bat_read(a?op->b:op->c,sample,invalid);
    L b=bat_read(op->b,sample,invalid);
    switch(op->op) {
    case 0x72: return a+b;
    case 0x74: return a-b;
    case 0x77: return a*b;
    case 0x78: if(b) return a/b; break;
    case 0x79: return b<64?a<<b:0;
    case 0x7a: return b<64?a>>b:0;
    case 0x7b: return a&b;
    case 0x7c: return ~(a&b);
    case 0x7d: return a|b;
    case 0x7e: return ~(a|b);
    case 0x7f: return a^b;
    case 0x80: return ~a;
    case 0x85: if(b) return a%b; break;
    case 0x90: return -(L)(a && b);
    case 0x91: return -(L)(a || b);
    case 0x92: return -(L)!a;
    case 0x93: return -(L)(a==b);
    case 0x94: return -(L)(a>b);
    case 0x95: return -(L)(a<b);
    }
    *invalid=1;
    return 0;
}
static U bat_sample_value(Readings *sample,Value v) {
    Byte invalid=0;
    L n=bat_read(v,sample,&invalid);
    return invalid || n>UNKNOWN?UNKNOWN:(U)n;
}
// Each method has a private graph. Never read the fields of an unqueried
// slot, or its status package when the presence check failed.
static void bat_evaluate(const Registry *r,Readings *sample,Range range) {
    for(U i=range.start;i<range.end;i++) {
        sample->invalid[i]=0;
        sample->data[i]=bat_eval(&r->code[i],sample,&sample->invalid[i]);
    }
}
int battery_sample(Registry *r,U index,Sample *out) {
    if(index>=r->count && index) return -3;
    Readings sample;
    sample.ec_count=0;
    sample.ec_enabled=r->ec_ready;
    U source=UNKNOWN;
    for(U i=0;i<r->adapters;i++) {
        bat_evaluate(r,&sample,r->power[i]);
        Value psr=r->psr[i];
        U on=bat_sample_value(&sample,psr);
        // AML logical true is all ones. Distinguish that result from an
        // unavailable field, which uses the same low bits in the public ABI.
        if(psr.width==COMPUTED && !sample.invalid[psr.value] &&
           sample.data[psr.value]==~(L)0 && r->code[psr.value].op>=0x90 &&
           r->code[psr.value].op<=0x95) on=1;
        if(on==1) {source=1;break;}
        if(on==0) source=0;
    }
    *out=(Sample){r->count,source,0,UNKNOWN,UNKNOWN,UNKNOWN,UNKNOWN,UNKNOWN,
                  UNKNOWN,UNKNOWN,UNKNOWN,UNKNOWN,UNKNOWN,UNKNOWN};
    if(!r->count) return 0;
    Battery *b=&r->slots[index];
    bat_evaluate(r,&sample,b->presence);
    U sta=bat_sample_value(&sample,b->sta);
    if(sta==UNKNOWN) {out->present=UNKNOWN;return 0;}
    if((sta&0x11)!=0x11) return 0;
    out->present=1;
    bat_evaluate(r,&sample,b->details);
    out->state=bat_sample_value(&sample,b->state);
    out->rate=bat_sample_value(&sample,b->rate);
    out->remaining=bat_sample_value(&sample,b->remaining);
    out->voltage=bat_sample_value(&sample,b->voltage);
    out->unit=bat_sample_value(&sample,b->unit);
    out->design=bat_sample_value(&sample,b->design);
    out->full=bat_sample_value(&sample,b->full);
    out->warn=bat_sample_value(&sample,b->warn);
    out->low=bat_sample_value(&sample,b->low);
    if(out->remaining!=UNKNOWN) {
        if(out->full && out->full!=UNKNOWN)
            out->percent=out->remaining>=out->full?100:(L)out->remaining*100/out->full;
        if((out->state&3)==1 && out->rate && out->rate!=UNKNOWN) {
            L minutes=(L)out->remaining*60/out->rate;
            if(minutes<UNKNOWN) out->minutes=minutes;
        }
    }
    return 0;
}
