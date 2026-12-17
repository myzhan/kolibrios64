// Position offsets are relative to the containing padding box. A translate
// percentage instead uses the positioned element's own border box.
typedef struct { int mode,top,right,bottom,left,tx,ty,max_height; } Position;
typedef struct { int x,y,w,h; } Rect;
_Static_assert(sizeof(Position)==32 && sizeof(Rect)==16,"position ABI");
#define POS_PERCENT 0x100000
#define POS_PIXEL 65536
static int pos_length(Token s) {
    s=grid_trim(s);
    if (s.p==s.end) return 0;
    int sign=1;
    if (*s.p=='-') {sign=-1;s.p++;}
    else if (*s.p=='+') s.p++;
    if (s.p<s.end && s.end[-1]=='%') {
        s.end--;
        int v=fx_number(s,0);
        return v<0 ? 0 : sign*(POS_PERCENT+v);
    }
    int v=fx_number(s,1);
    return v<0 ? 0 : sign*(POS_PIXEL+v);
}
static int pos_value(int value,int basis) {
    if (!value) return 0;
    int sign=value<0?-1:1;
    int n=value*sign;
    if (n>=POS_PERCENT) return sign*(int)((long long)basis*(n-POS_PERCENT)/100);
    return sign*(n-POS_PIXEL);
}
void wv_position_css(Position *o,const unsigned char *p,unsigned n,int key) {
    Token s={p,p+n},a=grid_trim(s);
    switch (key) {
    case 0:
        o->mode=fx_equal(a,"relative") ? 1 : fx_equal(a,"absolute") ? 2 :
                fx_equal(a,"fixed") ? 3 : 0;
        break;
    case 1: o->top=pos_length(a); break;
    case 2: o->right=pos_length(a); break;
    case 3: o->bottom=pos_length(a); break;
    case 4: o->left=pos_length(a); break;
    case 5:
        if (grid_function(&a,"translate")) {
            o->tx=pos_length(grid_part(&a,','));
            o->ty=pos_length(a);
        } else if (grid_function(&a,"translatex")) {
            o->tx=pos_length(a);o->ty=0;
        } else if (grid_function(&a,"translatey")) {
            o->ty=pos_length(a);o->tx=0;
        } else if (fx_equal(a,"none")) o->tx=o->ty=0;
        break;
    case 6: o->max_height=pos_length(a); break;
    case 7: {
        Token t=fx_next(&s),r=fx_next(&s),b=fx_next(&s),l=fx_next(&s);
        o->top=pos_length(t);
        o->right=r.p==r.end?o->top:pos_length(r);
        o->bottom=b.p==b.end?o->top:pos_length(b);
        o->left=l.p==l.end?o->right:pos_length(l);
        break;
    }
    }
}
int wv_position_height(const Position *p,int basis) {
    return pos_value(p->max_height,basis);
}
void wv_position_rect(const Position *p,const Rect *cb,Rect *item,unsigned auto_size) {
    int x=item->x,y=item->y;
    int l=pos_value(p->left,cb->w),r=pos_value(p->right,cb->w);
    int t=pos_value(p->top,cb->h),b=pos_value(p->bottom,cb->h);
    if (p->mode>=2) {
        if ((auto_size&1) && p->left && p->right) item->w=fx_max(1,cb->w-l-r);
        if ((auto_size&2) && p->top && p->bottom && cb->h) item->h=fx_max(1,cb->h-t-b);
        if (p->left) x=cb->x+l;
        else if (p->right) x=cb->x+cb->w-r-item->w;
        if (p->top) y=cb->y+t;
        else if (p->bottom && cb->h) y=cb->y+cb->h-b-item->h;
    } else if (p->mode==1) {
        x+=p->left ? l : -r;
        y+=p->top ? t : -b;
    }
    item->x=fx_max(0,fx_min(65534,x+pos_value(p->tx,item->w)));
    item->y=fx_max(0,y+pos_value(p->ty,item->h));
}

// Re-evaluate a child's Y after layout reveals both its own height and
// the height of the containing block. See block_abs_run in engine/layout.h.
int wv_position_vertical(int top,int bottom,int ty,int origin,int basis,int height) {
    int y=top ? pos_value(top,basis) : basis-height-pos_value(bottom,basis);
    return fx_max(0,origin+y+pos_value(ty,height));
}
