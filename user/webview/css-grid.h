// Port of engine/layout.h grid_children. Each column participates in
// intrinsic measurement once, even when several rows use the same track.
#define GRID_COLS 16
#define GRID_ROWS 96
typedef struct { int width,weight,minimum,preferred,automatic,clip; } Track;
static Token grid_trim(Token t) {
    while (t.p<t.end && *t.p<=32) t.p++;
    while (t.end>t.p && t.end[-1]<=32) t.end--;
    return t;
}
static Token grid_part(Token *s,int separator) {
    *s=grid_trim(*s);
    Token a={s->p,s->p};
    int nest=0;
    while (s->p<s->end) {
        int c=*s->p;
        if (!nest && (separator ? c==separator : c<=32)) break;
        nest+=(c=='(')-(c==')');
        s->p++;
    }
    a.end=s->p;
    if (s->p<s->end) s->p++;
    return grid_trim(a);
}
static int grid_function(Token *s,const char *name) {
    if (s->p>=s->end || s->end[-1]!=')') return 0;
    Token word={s->p,s->p};
    while (word.end<s->end && *word.end!='(') word.end++;
    if (word.end==s->end || !fx_equal(word,name)) return 0;
    s->p=word.end+1;
    s->end--;
    return 1;
}
static int grid_weight(Token t) {
    if (t.end-t.p<3 || (t.end[-2]|32)!='f' || (t.end[-1]|32)!='r') return 0;
    t.end-=2;
    Token whole=grid_part(&t,'.');
    int n=whole.p==whole.end ? 0 : fx_number(whole,0);
    if (n<0) return 0;
    return 10*n+(t.p<t.end && (unsigned)(*t.p-'0')<10 ? *t.p-'0' : 0);
}
static int grid_tracks(Track *tr,Token s,int width,int gap,int count) {
    int n=0;
    while (n<GRID_COLS && s.p<s.end) {
        Token t=grid_part(&s,0);
        if (t.p==t.end) break;
        int copies=1,fit=0,minimum=0,clip=0;
        if (grid_function(&t,"repeat")) {
            Token k=grid_part(&t,',');
            fit=fx_equal(k,"auto-fit");
            copies=fit || fx_equal(k,"auto-fill") ? -1 : fx_number(k,0);
            t=grid_trim(t);
        }
        if (grid_function(&t,"minmax")) {
            Token low=grid_part(&t,',');
            minimum=fx_max(0,fx_number(low,1));
            clip=minimum==0;
            t=grid_trim(t);
        }
        if (copies<0) {
            if (!minimum) return 0;
            copies=fx_max(1,(width+gap)/(minimum+gap));
            if (fit) copies=fx_min(copies,count);
            minimum=fx_min(width,minimum);
        }
        int fixed=fx_parse_basis(t),weight=grid_weight(t);
        if (fixed<-1) fixed=(int)((long long)width*(-fixed-1)/100);
        if (fixed==-1 && !weight && !fx_equal(t,"auto") && !fx_equal(t,"min-content")
            && !fx_equal(t,"max-content")) return 0;
        while (copies-->0 && n<GRID_COLS) {
            Track *a=tr+n++;
            a->width=fx_max(0,fixed);
            a->weight=weight;
            a->automatic=!weight && fixed==-1;
            a->minimum=minimum;
            a->preferred=0;
            a->clip=clip;
        }
    }
    return n;
}
static int grid_name(Token a,Token b) {
    if (a.end-a.p!=b.end-b.p) return 0;
    while (a.p<a.end) if (*a.p++!=*b.p++) return 0;
    return 1;
}
// Resolve named rectangles without sorting the DOM or changing link order.
static int grid_areas(Item *items,int count,Token s) {
    int rows=0,cols=0;
    for (int i=0;i<count;i++) items[i].row=-1;
    while (s.p<s.end && rows<GRID_ROWS) {
        s=grid_trim(s);
        if (s.p==s.end) break;
        int q=*s.p++;
        if (q!=39 && q!=34) return 0;
        Token line={s.p,s.p};
        while (s.p<s.end && *s.p!=q) s.p++;
        if (s.p==s.end) return 0;
        line.end=s.p++;
        int col=0;
        while (line.p<line.end) {
            Token name=fx_next(&line);
            if (name.p==name.end) break;
            if (col>=GRID_COLS) return 0;
            if (*name.p!='.') for (int i=0;i<count;i++) {
                Item *a=items+i;
                if (!a->area.p || !grid_name(a->area,name)) continue;
                if (a->row<0) {a->row=rows;a->column=col;}
                if (col<a->column) return 0;
                a->span=col-a->column+1;
                a->rows=rows-a->row+1;
            }
            col++;
        }
        if (rows && col!=cols) return 0;
        cols=col;
        rows++;
    }
    for (int i=0;i<count;i++) if (items[i].row<0) return 0;
    return cols;
}
static int grid_columns(Item *items,int count,int width,const Options *o) {
    Track tracks[GRID_COLS];
    int gap=o->gap,n=grid_tracks(tracks,o->tracks,width,gap,count);
    if (o->areas.p) {
        int cols=grid_areas(items,count,o->areas);
        if (!cols) return 0;
        while (n<cols) {
            Track *t=tracks+n++;
            t->width=t->weight=t->minimum=t->preferred=t->clip=0;
            t->automatic=1;
        }
    } else {
        if (!n) return 0;
        int fixed=0;
        for (int i=0;i<count;i++) if (items[i].own)
            fixed=fx_max(fixed,items[i].own+items[i].left+items[i].right+items[i].inset);
        for (int j=0;j<n;j++) if (!tracks[j].weight) fixed=0;
        if (fixed) n=fx_min(n,fx_max(1,(width+gap)/(fixed+gap)));
        int col=0,row=0;
        for (int i=0;i<count;i++) {
            Item *a=items+i;
            int span=fx_max(1,fx_min(n,a->span));
            if (a->column>0) {
                int start=fx_min(n,a->column)-1;
                if (start<col) row++;
                col=start;
            } else if (col+span>n) {row++;col=0;}
            a->column=col;
            a->span=fx_min(span,n-col);
            a->row=row;
            a->rows=1;
            col+=a->span;
            if (col>=n) {col=0;row++;}
        }
    }
    for (int i=0;i<count;i++) {
        Item *a=items+i;
        if (a->span!=1) continue;
        Track *t=tracks+a->column;
        int inset=a->inset+a->left+a->right;
        if (!t->clip && !a->clip)
            t->minimum=fx_max(t->minimum,a->minimum+inset);
        t->preferred=fx_max(t->preferred,fx_max(a->ideal+inset,t->minimum));
    }
    int free=width-(n-1)*gap,weight=0,autos=0,give=0,reserve=0;
    for (int j=0;j<n;j++) {
        Track *t=tracks+j;
        if (t->automatic) {
            autos++;
            t->width=t->preferred;
            give+=t->width-t->minimum;
        }
        if (t->weight) reserve+=t->minimum;
        free-=t->width;
        weight+=t->weight;
    }
    int need=fx_min(give,reserve-free);
    for (int j=0;j<n && need>0 && give;j++) {
        Track *t=tracks+j;
        if (!t->automatic) continue;
        int extra=t->width-t->minimum;
        int take=(long long)need*extra/give;
        t->width-=take;free+=take;need-=take;give-=extra;
    }
    if (!weight) {
        for (int j=0;j<n && free>0;j++) if (tracks[j].automatic) {
            int extra=free/autos--;
            tracks[j].width+=extra;
            free-=extra;
        }
    }
    for (int j=0;j<n && weight;j++) {
        Track *t=tracks+j;
        if (!t->weight || (long long)free*t->weight>=(long long)t->minimum*weight) continue;
        t->width=t->minimum;
        free-=t->width;weight-=t->weight;t->weight=0;
        j=-1;
    }
    for (int j=0;j<n;j++) {
        Track *t=tracks+j;
        if (!t->weight) continue;
        t->width=(long long)free*t->weight/weight;
        free-=t->width;weight-=t->weight;
    }
    for (int i=0;i<count;i++) {
        Item *a=items+i;
        int x=0,w=-gap;
        for (int j=0;j<a->column;j++) x+=tracks[j].width+gap;
        for (int j=0;j<a->span;j++) w+=tracks[a->column+j].width+gap;
        a->x=x+a->left;
        a->width=fx_max(1,w-a->left-a->right);
        a->last=i==count-1;
        a->box=0;
    }
    return 1;
}
// Measure all cells at the same origin. Delay final Y placement until the
// last cell closes so a late cell can enlarge an earlier row.
int wv_grid_heights(Item *items,int count,const Options *o) {
    int h[GRID_ROWS+1],n=0;
    for (int i=0;i<count;i++) n=fx_max(n,items[i].row+items[i].rows);
    if (n>GRID_ROWS) return 0;
    for (int j=0;j<n;j++) h[j]=0;
    for (int pass=0;pass<2;pass++) for (int i=0;i<count;i++) {
        Item *a=items+i;
        if ((a->rows>1)!=pass) continue;
        int deficit=a->ideal-(a->rows-1)*o->rowgap;
        for (int j=0;j<a->rows;j++) deficit-=h[a->row+j];
        if (deficit>0) h[a->row+a->rows-1]+=deficit;
    }
    int y=0;
    for (int j=0;j<n;j++) {
        int size=h[j];h[j]=y;
        if (size) y+=size+o->rowgap;
    }
    h[n]=y;
    for (int i=0;i<count;i++) {
        Item *a=items+i;
        int extra=fx_max(0,h[a->row+a->rows]-h[a->row]-o->rowgap-a->ideal);
        a->minimum=h[a->row]+(o->align==1 ? extra/2 : o->align==2 ? extra : 0);
        a->inset=(!o->align && !a->fixed_height) ? extra : 0;
    }
    return fx_max(0,y-o->rowgap);
}
