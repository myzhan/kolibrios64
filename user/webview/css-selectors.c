// WebView selector engine. The path runs from body through the current tag.
// A mask records which nodes match a selector prefix. This avoids enumerating
// combinations of nested :is() alternatives or backtracking over ancestors.
typedef unsigned char Byte;
typedef struct __attribute__((packed)) {const Byte *p,*end;} Span;
typedef struct __attribute__((packed)) {
    unsigned selector, length, values, end, rank;
    unsigned long long order;
} Rule;
typedef struct __attribute__((packed)) {
    unsigned offset;
    unsigned short length,parent,index,children;
    unsigned short group,position,group_size,collision;
    unsigned end;
    unsigned short previous,last_child;
    Byte role,mapped,closed,flags;
} Node;
typedef struct { unsigned offset,index; } Close;
typedef struct __attribute__((packed)) {
    unsigned count,open,closes,inline_table;
    unsigned short buckets[1024];
    Node nodes[8193];
    Close closing[8192];
} Tree;
_Static_assert(sizeof(Tree)==16+2048+8193*32+8192*8,"sheet_tree size");
typedef struct __attribute__((packed)) {Span tag,id,classes; const Byte *key; const Node *node;} Cache;
_Static_assert(sizeof(Cache)==64,"sheet_keys stride");
typedef struct {
    const Byte *raw;
    const Span *parents;
    Span self;
    Cache *cache;
    Tree *tree;
    int last;
    unsigned *budget;
} Path;
typedef struct {Byte yes[66];} Mask;

static int sel_peek(Span s) { return s.p<s.end ? *s.p : 0; }
static int sel_take(Span *s,int c) {
    if (s->p>=s->end || *s->p!=c) return 0;
    s->p++;
    return 1;
}
static void sel_space(Span *s) {
    while (s->p<s->end && *s->p<=32) s->p++;
}
static int sel_lower(int c) {return c>='A' && c<='Z' ? c+32 : c;}
static int sel_equal(Span a,Span b,int fold) {
    if (!a.p || a.end-a.p!=b.end-b.p) return 0;
    while (a.p<a.end) {
        int c=*a.p++, d=*b.p++;
        if (c!=d && (!fold || sel_lower(c)!=sel_lower(d))) return 0;
    }
    return 1;
}
#define WORD(x) ((Span){(const Byte *)(x),(const Byte *)(x)+sizeof(x)-1})
#define IS(s,x) sel_equal(s,WORD(x),1)
static Span sel_name(Span *s) {
    const Byte *p=s->p;
    while (s->p<s->end) {
        int c=sel_lower(*s->p);
        if (c<128 && c!='-' && c!='_' && !(c>='a' && c<='z') && !(c>='0' && c<='9')) break;
        s->p++;
    }
    return (Span){p,s->p};
}
static Span sel_quoted(Span *s) {
    int q=*s->p++;
    const Byte *p=s->p;
    while (s->p<s->end && *s->p!=q) s->p++;
    Span value={p,s->p};
    if (!sel_take(s,q)) value.p=0;
    return value;
}
static Span sel_attr(Span html,Span key) {
    while (html.p<html.end) {
        sel_space(&html);
        if (sel_take(&html,'/') || sel_take(&html,'=')) continue;
        Span name={html.p,html.p};
        while (html.p<html.end && *html.p>32 && *html.p!='=' && *html.p!='/') html.p++;
        name.end=html.p;
        sel_space(&html);
        Span value={html.p,html.p};
        if (sel_take(&html,'=')) {
            sel_space(&html);
            if (sel_peek(html)=='\'' || sel_peek(html)=='"') value=sel_quoted(&html);
            else {
                value.p=html.p;
                while (html.p<html.end && *html.p>32) html.p++;
                value.end=html.p;
            }
        }
        if (sel_equal(name,key,1)) return value;
    }
    return (Span){0,0};
}
static Span sel_html(Path *path,int i) {
    return i==path->last ? path->self : path->parents[i];
}
static Span sel_tag(const Byte *raw,const Node *n) {
    const Byte *end=raw+n->offset;
    return (Span){end-n->length,end};
}
static int sel_has_table(Span s) {
    for (;s.end-s.p>=5;s.p++)
        if (sel_lower(s.p[0])=='t' && sel_lower(s.p[1])=='a' && sel_lower(s.p[2])=='b' &&
            sel_lower(s.p[3])=='l' && sel_lower(s.p[4])=='e') return 1;
    return 0;
}
enum { INLINE_STYLE=1, LIVE=2, CHECKED=4, EMPTY_NODE=8 };
void wv_record_tag(Tree *tree,const Byte *raw,const Byte *attrs,const Byte *end,int close) {
    if (tree->count>=8192) return;
    Span name={attrs,attrs};
    while (name.p>raw && name.p[-1]!='<') {
        if (close && name.p[-1]=='/') break;
        name.p--;
    }
    if (name.end-name.p>65535) return;
    unsigned parent=tree->open;
    if (close) {
        for (int i=0;parent && i<64;i++) {
            Node *n=tree->nodes+parent;
            if (sel_equal(name,sel_tag(raw,n),1)) {
                n->closed=1;
                // Comments do not make a node nonempty, text (even a
                // whitespace text node) does. End points at the opening >.
                if (!n->children && name.p-raw>=2) {
                    const Byte *p=raw+n->end+1,*limit=name.p-2;
                    while (limit-p>=7 && p[0]=='<' && p[1]=='!' && p[2]=='-' && p[3]=='-') {
                        p+=4;
                        while (limit-p>=3 && !(p[0]=='-' && p[1]=='-' && p[2]=='>')) p++;
                        if (limit-p<3) break;
                        p+=3;
                    }
                    if (p==limit) n->flags|=EMPTY_NODE;
                }
                tree->closing[tree->closes++]=(Close){attrs-raw,parent};
                tree->open=n->parent;
                break;
            }
            parent=n->parent;
        }
        return;
    }
    if (parent) {
        Span prev=sel_tag(raw,tree->nodes+parent);
        if (((IS(name,"li") || IS(name,"p") || IS(name,"option") || IS(name,"tr")) &&
              sel_equal(name,prev,1)) ||
             ((IS(name,"td") || IS(name,"th")) && (IS(prev,"td") || IS(prev,"th"))))
            parent=tree->nodes[parent].parent;
    }
    Node *n=tree->nodes+(++tree->count);
    n->offset=attrs-raw;
    n->end=end-raw;
    n->role=n->mapped=n->closed=0;
    // The table keyword can come from a custom property in a stylesheet
    // even when all display declarations are inline.
    Span style=sel_attr((Span){attrs,end},WORD("style"));
    n->flags=style.p ? INLINE_STYLE : 0;
    if (style.p && sel_has_table(style)) tree->inline_table=1;
    n->length=name.end-name.p;
    n->parent=parent;
    n->index=++tree->nodes[parent].children;
    n->children=n->last_child=0;
    n->previous=tree->nodes[parent].last_child;
    tree->nodes[parent].last_child=tree->count;
    // The first element of each (parent, tag name) group owns its count.
    // Once the metadata pass ends, forward and reverse queries are O(1).
    unsigned hash=parent;
    for (const Byte *p=name.p;p<name.end;p++) hash=hash*33+sel_lower(*p);
    unsigned bucket=hash%1024;
    unsigned group=tree->buckets[bucket];
    while (group) {
        Node *first=tree->nodes+group;
        if (first->parent==parent && sel_equal(sel_tag(raw,first),name,1)) break;
        group=first->collision;
    }
    if (!group) {
        group=tree->count;
        n->group_size=0;
        n->collision=tree->buckets[bucket];
        tree->buckets[bucket]=group;
    }
    n->group=group;
    n->position=++tree->nodes[group].group_size;
    if ((end>attrs && end[-1]=='/') || IS(name,"img") || IS(name,"br") || IS(name,"hr") ||
        IS(name,"input") || IS(name,"link") || IS(name,"meta") || IS(name,"base") ||
        IS(name,"area") || IS(name,"embed") || IS(name,"col") || IS(name,"param") ||
        IS(name,"source") || IS(name,"track") || IS(name,"wbr") || IS(name,"script") ||
        IS(name,"style") || IS(name,"title") || IS(name,"iframe") || IS(name,"textarea")) {
        if (!IS(name,"script") && !IS(name,"style") && !IS(name,"title") &&
            !IS(name,"textarea") && !IS(name,"iframe")) n->flags|=EMPTY_NODE;
        tree->open=parent;
    } else tree->open=tree->count;
}
static Node *sel_index(Tree *tree,unsigned offset) {
    unsigned lo=1, hi=tree->count;
    while (lo<=hi) {
        unsigned mid=(lo+hi)/2;
        Node *n=tree->nodes+mid;
        if (n->offset==offset) return n;
        if (n->offset<offset) lo=mid+1;
        else hi=mid-1;
    }
    return 0;
}
// State 2 restores the attribute default. [checked] always tests the markup.
void wv_checked(Tree *tree,unsigned offset,unsigned state) {
    Node *n=sel_index(tree,offset);
    if (!n) return;
    n->flags=(n->flags&~(LIVE|CHECKED)) | (state==2 ? 0 : LIVE | (state ? CHECKED : 0));
}
static Cache *sel_node(Path *path,int i) {
    Cache *c=path->cache+i;
    Span tag=sel_html(path,i);
    if (tag.p!=c->key) {
        c->key=tag.p;
        c->tag=(Span){tag.p,tag.p};
        while (c->tag.p>path->raw && c->tag.p[-1]!='<') c->tag.p--;
        c->id=sel_attr(tag,WORD("id"));
        c->classes=sel_attr(tag,WORD("class"));
        c->node=sel_index(path->tree,tag.p-path->raw);
    }
    return c;
}
// Parse An+B with bounded coefficients, including negative progressions.
static int sel_nth(Span *s,int *a,int *b) {
    sel_space(s);
    Span probe=*s, word=sel_name(&probe);
    if (IS(word,"odd") || IS(word,"even")) {
        *a=2; *b=IS(word,"odd");
        *s=probe;
    } else {
        int sign=sel_take(s,'-') ? -1 : 1;
        if (sign>0) sel_take(s,'+');
        int n=0,digits=0;
        while ((unsigned)(sel_peek(*s)-'0')<10) {
            if (n>100000) return 0;
            n=n*10+(*s->p++-'0'); digits++;
        }
        if (sel_take(s,'n') || sel_take(s,'N')) {
            *a=sign*(digits?n:1);
            *b=0;
            sel_space(s);
            if (sel_peek(*s)=='+' || sel_peek(*s)=='-') {
                sign=(*s->p++=='-')?-1:1;
                sel_space(s);
                if ((unsigned)(sel_peek(*s)-'0')>=10) return 0;
                while ((unsigned)(sel_peek(*s)-'0')<10) {
                    if (*b>100000) return 0;
                    *b=*b*10+(*s->p++-'0');
                }
                *b*=sign;
            }
        } else {
            if (!digits) return 0;
            *a=0; *b=n*sign;
        }
    }
    sel_space(s);
    return sel_take(s,')');
}
static int sel_test(Span value,int op,Span test,int fold) {
    if (!value.p) return 0;
    if (!op) return 1;
    if (op=='=') return sel_equal(value,test,fold);
    int n=test.end-test.p;
    if (!n || value.end-value.p<n) return 0;
    if (op=='~') {
        while (value.p<value.end) {
            sel_space(&value);
            const Byte *p=value.p;
            while (value.p<value.end && *value.p>32) value.p++;
            if (sel_equal((Span){p,value.p},test,fold)) return 1;
        }
        return 0;
    }
    if (op=='$') value.p=value.end-n;
    if (op=='|' && value.end-value.p>n && value.p[n]!='-') return 0;
    do {
        if (sel_equal((Span){value.p,value.p+n},test,fold)) return 1;
        value.p++;
    } while (op=='*' && value.end-value.p>=n);
    return 0;
}

enum {TAG,CLASS,ID,ATTRIBUTE,FORWARD,REVERSE,ONLY,LINK,ROOT,TOGGLED,EMPTY};
static int sel_complex(Span *,Path *,Mask *,unsigned);
static int sel_group(Span *s,Path *path,Mask *result,unsigned depth,int invert) {
    if (!depth) return -1;
    int highest=0;
    Mask any, branch;
    int last=path ? path->last : -1;
    for (int i=0;i<=last;i++) any.yes[i]=0;
    do {
        int rank=sel_complex(s,path,&branch,depth-1);
        if (rank<0) return -1;
        if (rank>highest) highest=rank;
        for (int i=0;i<=last;i++) any.yes[i]|=branch.yes[i];
    } while (sel_take(s,','));
    if (!sel_take(s,')')) return -1;
    for (int i=0;i<=last;i++) result->yes[i]&=any.yes[i]^invert;
    return highest;
}
static int sel_complex(Span *s,Path *path,Mask *result,unsigned depth) {
    const Byte *start=s->p;
    int rank=0, last=path ? path->last : -1;
    for (int i=0;i<=last;i++) result->yes[i]=!!sel_html(path,i).p;
    for (;;) {
        sel_space(s);
        int terms=0;
        while (s->p<s->end && *s->p>32 && *s->p!=',' && *s->p!='>' && *s->p!='+' && *s->p!='~' && *s->p!=')') {
            int kind,op=0,fold=0,a=0,b=1,typed=0;
            Span key={0,0},test={0,0};
            terms++;
            if (sel_take(s,':')) {
                key=sel_name(s);
                if (sel_take(s,'(')) {
                    typed=IS(key,"nth-of-type") || IS(key,"nth-last-of-type");
                    if (typed || IS(key,"nth-child") || IS(key,"nth-last-child")) {
                        kind=(IS(key,"nth-child") || IS(key,"nth-of-type")) ? FORWARD : REVERSE;
                        if (!sel_nth(s,&a,&b)) return -1;
                        rank+=256;
                        goto evaluate;
                    }
                    int where=IS(key,"where"), invert=IS(key,"not");
                    if (!where && !invert && !IS(key,"is") && !IS(key,"matches") &&
                        !IS(key,"-webkit-any") && !IS(key,"-moz-any")) return -1;
                    int sub=sel_group(s,path,result,depth,invert);
                    if (sub<0) return -1;
                    if (!where) rank+=sub;
                    continue;
                }
                if (IS(key,"first-of-type")) {kind=FORWARD; typed=1;}
                else if (IS(key,"last-of-type")) {kind=REVERSE; typed=1;}
                else if (IS(key,"only-of-type")) {kind=ONLY; typed=1;}
                else if (IS(key,"first-child")) kind=FORWARD;
                else if (IS(key,"last-child")) kind=REVERSE;
                else if (IS(key,"only-child")) kind=ONLY;
                else if (IS(key,"link") || IS(key,"any-link")) kind=LINK;
                else if (IS(key,"root")) kind=ROOT;
                else if (IS(key,"empty")) kind=EMPTY;
                else if (IS(key,"checked")) kind=TOGGLED;
                else if (IS(key,"disabled")) kind=ATTRIBUTE;
                else return -1;
                rank+=256;
            } else if (sel_take(s,'[')) {
                kind=ATTRIBUTE;
                rank+=256;
                sel_space(s);
                key=sel_name(s);
                if (key.p==key.end) return -1;
                sel_space(s);
                if (!sel_take(s,']')) {
                    op=sel_peek(*s);
                    if (op=='~'||op=='|'||op=='^'||op=='$'||op=='*') s->p++;
                    if (!sel_take(s,'=')) return -1;
                    sel_space(s);
                    if (sel_peek(*s)=='\'' || sel_peek(*s)=='"') test=sel_quoted(s);
                    else { test=sel_name(s); if (test.p==test.end) return -1; }
                    if (!test.p) return -1;
                    sel_space(s);
                    if (sel_take(s,'i') || sel_take(s,'I')) fold=1;
                    else if (!sel_take(s,'s')) sel_take(s,'S');
                    sel_space(s);
                    if (!sel_take(s,']')) return -1;
                }
            } else {
                if (sel_take(s,'#')) {kind=ID; rank+=65536;}
                else if (sel_take(s,'.')) {kind=CLASS; rank+=256;}
                else {
                    if (terms>1) return -1;
                    if (sel_take(s,'*')) continue;
                    kind=TAG;
                    rank++;
                }
                key=sel_name(s);
                if (key.p==key.end) return -1;
            }
evaluate:
            for (int i=0;i<=last;i++) {
                if (!result->yes[i]) continue;
                Cache *c=sel_node(path,i);
                int hit;
                if (kind==TAG) hit=sel_equal(c->tag,key,1);
                else if (kind==CLASS) hit=sel_test(c->classes,'~',key,0);
                else if (kind==ID) hit=sel_equal(c->id,key,0);
                else if (kind==LINK) hit=IS(c->tag,"a") && sel_attr(sel_html(path,i),WORD("href")).p;
                else if (kind==FORWARD || kind==REVERSE || kind==ONLY) {
                    const Node *n=c->node;
                    hit=0;
                    if (n) {
                        const Node *nodes=path->tree->nodes;
                        int count=typed ? nodes[n->group].group_size : nodes[n->parent].children;
                        int index=typed ? n->position : n->index;
                        if (kind==REVERSE) index=count+1-index;
                        int delta=index-b;
                        hit=kind==ONLY ? count==1 : a ? delta%a==0 && delta/a>=0 : !delta;
                    }
                }
                else if (kind==EMPTY) hit=c->node && (c->node->flags&EMPTY_NODE);
                else if (kind==TOGGLED) {
                    if (!IS(c->tag,"input")) hit=!!sel_attr(sel_html(path,i),WORD("selected")).p;
                    else if (c->node && (c->node->flags&LIVE)) hit=!!(c->node->flags&CHECKED);
                    else hit=!!sel_attr(sel_html(path,i),WORD("checked")).p;
                }
                else if (kind==ROOT) hit=IS(c->tag,"body") || IS(c->tag,"html");
                else hit=sel_test(sel_attr(sel_html(path,i),key),op,test,fold);
                result->yes[i]=hit;
            }
        }
        if (!terms) return -1;
        sel_space(s);
        if (s->p==s->end || *s->p==',' || *s->p==')') return rank;
        // A sibling is outside the ancestor mask. Re-evaluate the prefix
        // with just the last element replaced. The cache is keyed by raw
        // attribute address and can safely be reused by the original path.
        const Byte *prefix_end=s->p;
        if (sel_take(s,'+') || sel_take(s,'~')) {
            if (!depth) return -1;
            int adjacent=prefix_end[0]=='+';
            for (int i=0;i<=last;i++) {
                result->yes[i]=0;
                if (!sel_html(path,i).p) continue;
                const Node *cur=sel_node(path,i)->node;
                while (cur && cur->previous) {
                    if (!*path->budget) return -1;
                    --*path->budget;
                    cur=path->tree->nodes+cur->previous;
                    Path other=*path;
                    other.last=i;
                    other.self=(Span){path->raw+cur->offset,path->raw+cur->end};
                    Span prefix={start,prefix_end};
                    Mask matched;
                    if (sel_complex(&prefix,&other,&matched,depth-1)<0) return -1;
                    if (matched.yes[i]) { result->yes[i]=1; break; }
                    if (adjacent) break;
                }
            }
            continue;
        }
        int direct=sel_take(s,'>'), ancestor=0;
        for (int i=0;i<=last;i++) {
            int old=result->yes[i];
            result->yes[i]=ancestor && sel_html(path,i).p;
            ancestor=direct ? old : (ancestor|old);
        }
    }
}

// Return consumed bytes in the low word and specificity in the high word.
// Skip an unsupported selector without treating commas inside it as siblings.
unsigned long long wv_selector_rank(const Byte *start,unsigned size) {
    Span s={start,start+size};
    int parens=0,brackets=0,quote=0;
    while (s.p<s.end) {
        int c=*s.p;
        if (quote) { if (c==quote) quote=0; }
        else if (c=='\'' || c=='"') quote=c;
        else if (c=='(') parens++;
        else if (c==')' && parens) parens--;
        else if (c=='[') brackets++;
        else if (c==']' && brackets) brackets--;
        else if (c==',' && !parens && !brackets) break;
        s.p++;
    }
    unsigned len=s.p-start;
    while (s.p>start && s.p[-1]<=32) s.p--;
    Span part={start,s.p};
    int rank=part.end-start>255 ? -1 : sel_complex(&part,0,0,6);
    if (part.p!=part.end) rank=-1;
    return ((unsigned long long)(unsigned)rank<<32)|len;
}
unsigned wv_select(const Byte *text,const Rule *rules,Rule const **matches,
                   const Byte *raw,const Span *parents,unsigned long long info) {
    unsigned depth=info, total=info>>32;
    if (depth>64 || total>256) return 0;
    const Span *self=parents+65;
    Cache *cache=(Cache *)(self+1);
    typedef struct __attribute__((packed)) {Tree *tree;} TreePtr;
    Tree *tree=((const TreePtr *)(cache+66))->tree;
    unsigned budget=8192;
    Path path={raw,parents,*self,cache,tree,depth+(parents[depth].p!=self->p),&budget};
    unsigned count=0;
    for (unsigned i=0;i<total;i++) {
        const Rule *r=rules+i;
        Span part={text+r->selector,text+r->selector+r->length};
        Mask result;
        if (sel_complex(&part,&path,&result,6)>=0 && result.yes[path.last]) matches[count++]=r;
    }
    return count;
}

// Display-table boxes use the existing HTML table engine. Preserve the DOM
// names so selectors such as .row > div:first-child still match their source.
// Constants mirror html-token.inc.
enum { TABLE=20, ROW=21, CELL=22, CAPTION=27, GROUP=39 };
static int sel_table_native(Span tag) {
    if (IS(tag,"table")) return TABLE;
    if (IS(tag,"tr")) return ROW;
    if (IS(tag,"th") || IS(tag,"td")) return CELL;
    if (IS(tag,"tbody") || IS(tag,"thead") || IS(tag,"tfoot")) return GROUP;
    return 0;
}
int wv_table_needed(const Tree *tree,const Byte *css,unsigned len) {
    return tree->count && (tree->inline_table || sel_has_table((Span){css,css+len}));
}
// Return an index and depth for the ordinary cascade. The layout and width
// probes use the same cached roles even while skipping nested tables.
unsigned long long wv_table_node(Tree *t,const Byte *raw,Span *parents,
                                 unsigned prev,unsigned role,int stylesheet) {
    if (prev) t->nodes[prev].role=role;
    for (unsigned i=prev+1;i<=t->count;i++) {
        Node *n=t->nodes+i;
        Span name=sel_tag(raw,n);
        n->mapped=0;
        n->role=sel_table_native(name);
        if (n->role || !n->closed || (!stylesheet && !(n->flags&INLINE_STYLE))) continue;
        if (IS(name,"body") || IS(name,"head") || IS(name,"html") ||
            IS(name,"style") || IS(name,"script") || IS(name,"title") ||
            IS(name,"textarea") || IS(name,"select") || IS(name,"form")) continue;
        unsigned chain[64],depth=0,p=n->parent;
        parents[0]=(Span){0,0};
        while (p && depth<64) {
            Node *a=t->nodes+p;
            Span tag=sel_tag(raw,a);
            if (IS(tag,"body")) { parents[0]=(Span){raw+a->offset,raw+a->end}; break; }
            if (IS(tag,"html")) break;
            chain[depth++]=p;
            p=a->parent;
        }
        if (depth==64) continue;
        for (unsigned j=0;j<depth;j++) {
            Node *a=t->nodes+chain[depth-j-1];
            parents[j+1]=(Span){raw+a->offset,raw+a->end};
        }
        parents[65]=(Span){raw+n->offset,raw+n->end};
        return ((unsigned long long)depth<<32)|i;
    }
    // table_has_cells: only rows and row groups may intervene. A table
    // containing ordinary flow content must stay a block, as in layout.h.
    unsigned tables=0;
    for (unsigned i=1;i<=t->count;i++) {
        Node *n=t->nodes+i;
        if (n->role!=CELL) continue;
        Node *p=t->nodes+n->parent;
        if (p->role==ROW) p=t->nodes+p->parent;
        if (p->role==GROUP) p=t->nodes+p->parent;
        if (p->role!=TABLE) continue;
        for (Node *a=n;a!=p;a=t->nodes+a->parent) a->mapped=a->role;
        p->mapped=TABLE;
        tables++;
    }
    if (tables) for (unsigned i=1;i<=t->count;i++) {
        Node *n=t->nodes+i;
        if (n->role==CAPTION && t->nodes[n->parent].mapped==TABLE) n->mapped=CAPTION;
    }
    return (unsigned long long)tables<<32;
}
unsigned wv_table_tag(const Tree *tree,unsigned offset,int close) {
    unsigned lo=0,hi=close ? tree->closes : tree->count;
    while (lo<hi) {
        unsigned mid=(lo+hi)/2;
        unsigned value=close ? tree->closing[mid].offset : tree->nodes[mid+1].offset;
        if (value==offset) return tree->nodes[close ? tree->closing[mid].index : mid+1].mapped;
        if (value<offset) lo=mid+1;
        else hi=mid;
    }
    return 0;
}
