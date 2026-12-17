// Row layout for engine/layout.h flex containers. HTML measurement supplies
// both min-content and max-content widths using the same fonts as painting.
typedef struct {const unsigned char *p,*end;} Token;
typedef struct {
    int display,wrap,justify,align,gap,rowgap,grow,shrink,basis,reverse;
    Token tracks,areas,area;
    int column,span,clip,order;
} Options;
typedef struct __attribute__((packed)) {
    int offset,ideal,minimum,inset,left,right,automatic;
    int grow,shrink,width,x,last;
    void *box;
    // The measurement pass runs before box heights and margins are known.
    union {int order,fixed_height;};
    union {int control,bottom_margin;};
    Token area;
    int column,span;
    union {int row,maximum;}; // max-width during flex sizing, then row index
    int rows,own,clip;
} Item;
_Static_assert(sizeof(Item)==104 && sizeof(Options)==104,"flex item stride");

static int fx_equal(Token s,const char *word) {
    while (s.p<s.end && *word && (*s.p|32)==*word) {s.p++; word++;}
    return s.p==s.end && !*word;
}
static Token fx_next(Token *s) {
    while (s->p<s->end && *s->p<=32) s->p++;
    Token t={s->p,s->p};
    while (s->p<s->end && *s->p>32) s->p++;
    t.end=s->p;
    return t;
}
static int fx_number(Token s,int pixels) {
    int n=0;
    const unsigned char *first=s.p;
    while (s.p<s.end && (unsigned)(*s.p-'0')<10) {
        n=n*10+(*s.p++-'0');
        if (n>32768) return -1;
    }
    if (first==s.p) return -1;
    if (pixels && fx_equal(s,"rem")) return n<=2048 ? 16*n : -1;
    if (pixels && (fx_equal(s,"px") || (!n && fx_equal(s,"%")))) return n;
    return s.p==s.end && (!pixels || !n) ? n : -1;
}
// -1 means auto. More negative values encode a percentage until the
// containing row width is known.
static int fx_parse_basis(Token token) {
    if (token.p<token.end && token.end[-1]=='%') {
        token.end--;
        int n=fx_number(token,0);
        return n<=0 ? n : -1-n;
    }
    return fx_number(token,1);
}
static int fx_min(int,int);
static int fx_max(int,int);
#include "css-grid.h"

void wv_flex_css(Options *o,const unsigned char *p,unsigned n,int property) {
    Token s={p,p+n},a=fx_next(&s),b=fx_next(&s),c=fx_next(&s);
    int k=fx_number(a,0),v=fx_number(a,1);
    switch (property) {
    case 0:
        o->display=fx_equal(a,"flex") || fx_equal(a,"inline-flex") ? 1 :
                   fx_equal(a,"grid") || fx_equal(a,"inline-grid") ? 2 :
                   fx_equal(a,"contents") ? 3 : fx_equal(a,"none") ? -1 : 0;
        break;
    case 1: o->wrap=fx_equal(a,"wrap") || fx_equal(a,"wrap-reverse"); break;
    case 21: {
        int wrap=-1,direction=-2;
        if (c.p!=c.end) break;
        for (int i=0;i<2;i++) {
            Token t=i ? b : a;
            if (t.p==t.end) break;
            if (wrap<0 && (fx_equal(t,"wrap") || fx_equal(t,"wrap-reverse") || fx_equal(t,"nowrap")))
                wrap=!fx_equal(t,"nowrap");
            else if (direction==-2 && (fx_equal(t,"row") || fx_equal(t,"row-reverse")))
                direction=fx_equal(t,"row-reverse");
            else if (direction==-2 && (fx_equal(t,"column") || fx_equal(t,"column-reverse")))
                direction=-1;
            else return;
        }
        o->wrap=wrap==1;
        o->reverse=direction==-2 ? 0 : direction;
        break;
    }
    case 2:
        o->justify=fx_equal(a,"center") ? 1 :
            fx_equal(a,"space-between") ? 2 : fx_equal(a,"space-around") ? 3 :
            fx_equal(a,"space-evenly") ? 4 : fx_equal(a,"flex-end") || fx_equal(a,"end") ? 5 : 0;
        break;
    case 3:
        o->align=fx_equal(a,"center") ? 1 :
            fx_equal(a,"flex-end") || fx_equal(a,"end") ? 2 :
            fx_equal(a,"flex-start") || fx_equal(a,"start") ? 3 : 0;
        break;
    case 4:
        if (v>=0) {
            int x=fx_number(b,1);
            o->rowgap=v; o->gap=x<0 ? v : x;
        }
        break;
    case 5: if (v>=0) o->gap=v; break;
    case 6: if (v>=0) o->rowgap=v; break;
    case 7:
        if (fx_equal(a,"auto") || fx_equal(a,"none") || fx_equal(a,"initial")) {
            o->grow=fx_equal(a,"auto"); o->shrink=!fx_equal(a,"none"); o->basis=-1;
        } else if (k>=0) {
            int shrink=fx_number(b,0);
            o->grow=k; o->shrink=shrink<0 ? 1 : shrink;
            Token basis=shrink<0 ? b : c;
            o->basis=basis.p==basis.end ? 0 : fx_parse_basis(basis);
        } else if (fx_parse_basis(a)!=-1) {o->grow=o->shrink=1; o->basis=fx_parse_basis(a);}
        break;
    case 8: if (k>=0) o->grow=k; break;
    case 9: if (k>=0) o->shrink=k; break;
    case 10: o->basis=fx_parse_basis(a); break;
    case 11:
        o->reverse=fx_equal(a,"row-reverse") ? 1 :
                   fx_equal(a,"column") || fx_equal(a,"column-reverse") ? -1 : 0;
        break;
    case 12: o->tracks=(Token){p,p+n}; break;
    case 13:
        s=(Token){p,p+n};
        grid_part(&s,'/');
        if (s.p<s.end) o->tracks=grid_trim(s);
        break;
    case 14: o->areas=(Token){p,p+n}; break;
    case 15: o->area=a; break;
    case 16: case 17: case 18: {
        s=(Token){p,p+n};
        if (property!=18) {
            Token start=grid_part(&s,'/');
            Token name=fx_next(&start);
            o->column=fx_max(0,fx_number(name,0));
            if (property==17) break;
            o->span=fx_equal(name,"span") ? fx_number(fx_next(&start),0) : 1;
        }
        Token end=fx_next(&s);
        if (fx_equal(end,"span")) o->span=fx_number(fx_next(&s),0);
        else if (fx_equal(end,"-1")) o->span=GRID_COLS;
        else if (end.p<end.end) o->span=fx_number(end,0)-fx_max(o->column,1);
        break;
    }
    case 20: {
        int sign=1;
        if (a.p<a.end && (*a.p=='-' || *a.p=='+')) sign=*a.p++=='-' ? -1 : 1;
        int value=fx_number(a,0);
        if (value>=0 && b.p==b.end) o->order=sign*value;
        break;
    }
    case 19: o->clip=fx_equal(a,"hidden") || fx_equal(a,"clip"); break;
    }
}
static int fx_max(int a,int b) {return a>b?a:b;}
static int fx_min(int a,int b) {return a<b?a:b;}
static int fx_outer(const Item *item) {return item->width+item->left+item->right;}
static void fx_line(Item *items,int count,int width,const Options *o) {
    int space=width-(count-1)*o->gap,grow=0,autos=0;
    for (int i=0;i<count;i++) {
        Item *a=items+i;
        space-=fx_outer(a);
        grow+=a->grow;
        autos+=!!(a->automatic&1)+!!(a->automatic&2);
    }
    // Freeze zero-basis columns whose proportional share would be too
    // small for a word. Redistribute the remainder to the other columns.
    for (int i=0;i<count && grow;i++) {
        Item *a=items+i;
        if (a->width>=a->minimum) continue;
        int need=a->minimum-a->width;
        if ((long long)space*a->grow >= (long long)need*grow) continue;
        space-=need;
        a->width=a->minimum;
        grow-=a->grow;
        a->grow=0;
        i=-1;
    }
    if (space>0 && grow) {
        // Divide the extra width in source order, carrying rounding errors.
        for (int i=0;i<count && grow;i++) {
            int add=(long long)space*items[i].grow/grow;
            items[i].width+=add;
            grow-=items[i].grow;
            space-=add;
        }
    }
    // Freeze items at the width of their longest unbreakable word before
    // redistributing any deficit. Never reduce a column to one character.
    while (space<0) {
        long long weight=0;
        for (int i=0;i<count;i++) if (items[i].width>items[i].minimum)
            weight+=(long long)items[i].shrink*items[i].width;
        if (!weight) break;
        int before=space;
        for (int i=0;i<count && weight;i++) {
            Item *a=items+i;
            if (a->width<=a->minimum) continue;
            long long factor=(long long)a->shrink*a->width;
            int take=fx_min(a->width-a->minimum,(-space*factor)/weight);
            weight-=factor;
            a->width-=take;
            space+=take;
        }
        if (space==before) break;
    }
    // layout.h leaves growth beyond max-width to auto margins and
    // justify-content. Do not transfer it to the next growing sibling.
    for (int i=0;i<count;i++) {
        Item *a=items+i;
        if (a->maximum<=0) continue;
        int limit=fx_max(a->minimum,a->maximum+a->inset);
        if (a->width>limit) {
            space+=a->width-limit;
            a->width=limit;
        }
    }
    if (space>0 && autos) {
        for (int i=0;i<count;i++) {
            Item *a=items+i;
            if (a->automatic&1) {a->left=space/autos--; space-=a->left;}
            if (a->automatic&2) {a->right=space/autos--; space-=a->right;}
        }
    }
    int x=0;
    space=fx_max(0,space);
    for (int i=0;i<count;i++) {
        Item *a=items+i;
        int shift=0;
        if (o->justify==1) shift=space/2;
        if (o->justify==2 && count>1) shift=i*space/(count-1);
        if (o->justify==3) shift=(2*i+1)*space/(2*count);
        if (o->justify==4) shift=(i+1)*space/(count+1);
        if (o->justify==5) shift=space;
        a->x=x+a->left+shift;
        if (o->reverse) a->x=width-a->x-a->width;
        a->x=fx_max(0,fx_min(a->x,width-a->width));
        x+=fx_outer(a)+o->gap;
    }
    items[count-1].last=1;
}
// Stable insertion sort as in flex_sort_order. Keep records in document
// order during HTML parsing: form fields, links and selectors depend on it.
static void fx_sort(Item *items,int n,int source) {
    for (int i=1;i<n;i++) for (int j=i;j>0;j--) {
        Item *a=items+j-1,*b=a+1;
        if (source ? a->offset<=b->offset : a->order<=b->order) break;
        unsigned char *p=(unsigned char *)a,*q=(unsigned char *)b;
        for (unsigned k=0;k<sizeof(Item);k++) {
            unsigned char tmp=p[k]; p[k]=q[k]; q[k]=tmp;
        }
    }
}
static int fx_rows(Item *items,int count,int width,const Options *o) {
    int start=0,used=0,required=0;
    width=fx_max(1,width);
    if (o->display==2) return grid_columns(items,count,width,o);
    for (int i=0;i<count;i++) {
        Item *a=items+i;
        a->last=0; a->box=0;
        if (a->ideal<-1) a->ideal=(int)((long long)width*(-1-a->ideal)/100);
        a->minimum=fx_min(width,fx_max(a->control ? 1 : 16,a->minimum+a->inset));
        a->width=fx_min(width,fx_max(a->minimum,a->ideal+a->inset));
        if (!a->ideal && a->grow) a->width=fx_min(width,fx_max(16,a->inset));
        // When even the unbreakable portions exceed the viewport,
        // continue on another line instead of painting over a sibling.
        int need=(a->shrink ? a->minimum : fx_max(a->width,a->minimum))+a->left+a->right;
        if (i>start && (required+o->gap+need>width ||
                        (o->wrap && used+o->gap+fx_outer(a)>width))) {
            fx_line(items+start,i-start,width,o);
            required=used=0; start=i;
        }
        if (i>start) used+=o->gap;
        used+=fx_outer(a);
        required+=need+(i>start ? o->gap : 0);
    }
    if (count>start) fx_line(items+start,count-start,width,o);
    return 1;
}
int wv_flex_rows(Item *items,int count,int width,Options *o) {
    int sorted=1;
    for (int i=1;i<count;i++) if (items[i-1].order>items[i].order) sorted=0;
    if (!sorted) fx_sort(items,count,0);
    int ok=fx_rows(items,count,width,o);
    if (!sorted && ok) {
        // A later source item can end up on the first line. Use the same
        // deferred row placement as grid until every item's height is known.
        if (o->display!=2) {
            int row=0;
            for (int i=0;i<count;i++) {
                items[i].row=row;
                items[i].rows=1;
                row+=items[i].last;
            }
            o->display=2;
        }
        fx_sort(items,count,1);
        for (int i=0;i<count;i++) items[i].last=i==count-1;
    }
    return ok;
}
#include "css-position.h"
