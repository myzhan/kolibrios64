// Native counterpart of browser/engine/style.h css_var_* and css_calc_*.
// Input spans point into HTML or the stylesheet and are never NUL terminated.
typedef unsigned char Byte;
typedef long long Number;
typedef struct { const Byte *p, *end; } Span;
typedef struct __attribute__((packed)) {
    unsigned selector, length, values, end, rank;
    unsigned long long order;
} Rule;
// Same layout as sheet_inline through sheet_matches in sheet-state.inc.
typedef struct __attribute__((packed)) {
    Span style;
    unsigned count, matched;
    const Rule *matches[];
} Scope;
typedef struct {
    const Byte *text;
    const Rule *rules;
    const Scope *scope;
    unsigned remaining;
    Byte *out;
    int used;
    unsigned basis;
} Context;

static int wv_peek(Span *s) { return s->p < s->end ? *s->p : 0; }
static int wv_take(Span *s, int ch) {
    if (s->p == s->end || *s->p != ch) return 0;
    s->p++;
    return 1;
}
static void wv_space(Span *s) {
    while (s->p < s->end && *s->p <= ' ') s->p++;
}
static void wv_trim(Span *s) {
    wv_space(s);
    while (s->end > s->p && s->end[-1] <= ' ') s->end--;
}
static int wv_name(int c) {
    return ((c|32)>='a' && (c|32)<='z') || (c>='0' && c<='9')
        || c=='-' || c=='_' || c>=128;
}
// Case-fold up to four ASCII letters without reading across the span.
static unsigned wv_word(Span s, int n) {
    unsigned key=0;
    while (n-- && s.p<s.end) key=(key<<8)|(*s.p++|32);
    return key;
}
static Span wv_lookup(Context *ctx, Span name) {
    Span found={0,0};
    const Scope *scope=ctx->scope;
    unsigned end=scope->count+scope->matched;
    // Root defaults, then matching rules in specificity order, then inline.
    for (unsigned i=0; i<=end; i++) {
        if (!ctx->remaining) break;
        ctx->remaining--;
        Span block=scope->style;
        if (i<end) {
            const Rule *r;
            if (i<scope->count) {
                r=ctx->rules+i;
                if (r->length!=5) continue;
                const Byte *sel=ctx->text+r->selector;
                if (*sel!=':' || wv_word((Span){sel+1,sel+5},4)!=0x726f6f74) continue;
            } else {
                r=scope->matches[i-scope->count];
            }
            block=(Span){ctx->text+r->values,ctx->text+r->end};
        }
        if (!block.p) continue;
        while (block.p<block.end) {
            if (!ctx->remaining) return found;
            ctx->remaining--;
            Span key={block.p,block.end};
            while (block.p<block.end && *block.p!=';' && *block.p!=':') block.p++;
            key.end=block.p;
            if (wv_take(&block,';')) continue;
            if (!wv_take(&block,':')) break;
            Span value={block.p,block.end};
            while (block.p<block.end && *block.p!=';') block.p++;
            value.end=block.p;
            wv_take(&block,';');
            wv_trim(&key);
            if (key.end-key.p!=name.end-name.p) continue;
            const Byte *p=name.p;
            while (key.p<key.end && *key.p==*p) { key.p++; p++; }
            if (key.p==key.end) { wv_trim(&value); found=value; }
        }
    }
    return found;
}

#define UNIT 10000LL
#define LIMIT (1000000LL*UNIT)
static int wv_expr(Span *, unsigned, Number *,unsigned);
static int wv_atom(Span *s,unsigned depth,Number *result,unsigned basis) {
    wv_space(s);
    int negative=wv_take(s,'-');
    if (!negative) wv_take(s,'+');
    Number v=0;
    if (wv_take(s,'(')) {
        if (!depth || !wv_expr(s,depth-1,&v,basis)) return 0;
    } else {
        int digits=0;
        while ((unsigned)(wv_peek(s)-'0')<10) {
            v=v*10+(*s->p++-'0');
            if (v>1000000) return 0;
            digits++;
        }
        v*=UNIT;
        if (wv_take(s,'.')) {
            Number scale=UNIT;
            while ((unsigned)(wv_peek(s)-'0')<10) {
                scale/=10;
                v+=scale*(*s->p++-'0');
                digits++;
            }
        }
        if (!digits) return 0;
        if (wv_word(*s,2)==0x7078) s->p+=2; // px
        else if (wv_word(*s,2)==0x656d) { v*=14; s->p+=2; }
        else if (wv_word(*s,3)==0x72656d) { v*=14; s->p+=3; }
        else if (wv_take(s,'%')) {
            if (!basis || basis>65535) return 0;
            v=v*basis/100;
        }
    }
    if (v>LIMIT || v< -LIMIT) return 0;
    *result=negative ? -v : v;
    return 1;
}
static int wv_expr(Span *s,unsigned depth,Number *result,unsigned basis) {
    Number sum=0;
    int subtract=0;
    for (;;) {
        Number term;
        if (!wv_atom(s,depth,&term,basis)) return 0;
        wv_space(s);
        while (wv_peek(s)=='*' || wv_peek(s)=='/') {
            int divide=*s->p++=='/';
            Number v;
            if (!wv_atom(s,depth,&v,basis)) return 0;
            if (divide) {
                if (!v) return 0;
                term=term*UNIT/v;
            } else {
                if (__builtin_mul_overflow(term,v,&term)) return 0;
                term/=UNIT;
            }
            if (term>LIMIT || term< -LIMIT) return 0;
            wv_space(s);
        }
        sum+=subtract ? -term : term;
        if (sum>LIMIT || sum< -LIMIT) return 0;
        if (wv_take(s,')')) { *result=sum; return 1; }
        subtract=wv_take(s,'-');
        if (!subtract && !wv_take(s,'+')) return 0;
    }
}
static int wv_expand(Context *ctx,Span s,unsigned depth,int math) {
    if (!depth) return 0;
    int boundary=1;
    while (s.p<s.end) {
        if (ctx->used>=255) return 0;
        unsigned key=boundary ? wv_word(s,4) : 0;
        if (!math && key==0x76617228) { // var(
            s.p+=4;
            Span name={s.p,s.end};
            while (s.p<s.end && *s.p!=',' && *s.p!=')') s.p++;
            name.end=s.p;
            wv_trim(&name);
            if (name.end-name.p<3 || name.p[0]!='-' || name.p[1]!='-') return 0;
            Span v=wv_lookup(ctx,name);
            if (!ctx->remaining) return 0;
            if (wv_take(&s,',')) {
                Span fallback={s.p,s.end};
                int level=0;
                while (s.p<s.end) {
                    if (*s.p==')' && !level) break;
                    level+=(*s.p=='(')-(*s.p==')');
                    s.p++;
                }
                fallback.end=s.p;
                wv_trim(&fallback);
                if (!v.p) v=fallback;
            }
            if (!wv_take(&s,')') || !v.p || !wv_expand(ctx,v,depth-1,0)) return 0;
        } else if (math && key==0x63616c63 && s.end-s.p>=5 && s.p[4]=='(') {
            s.p+=5;
            Number n;
            if (!wv_expr(&s,4,&n,ctx->basis) || n<0 || ctx->used>246) return 0;
            unsigned px=n/UNIT, scale=1;
            while (scale<=px/10) scale*=10;
            do {
                ctx->out[ctx->used++]='0'+px/scale;
                px%=scale;
                scale/=10;
            } while (scale);
            ctx->out[ctx->used++]='p';
            ctx->out[ctx->used++]='x';
        } else {
            int c=*s.p++;
            ctx->out[ctx->used++]=c;
            if (c=='\'' || c=='"') {
                while (s.p<s.end) {
                    if (ctx->used>=255) return 0;
                    ctx->out[ctx->used++]=*s.p;
                    if (*s.p++==c) break;
                }
            }
            boundary=!wv_name(c);
        }
    }
    return 1;
}
int wv_values(const Byte *p,unsigned len,Byte *out,const Byte *text,const Rule *rules,const Scope *scope,unsigned basis) {
    Byte temp[256];
    Context ctx={text,rules,scope,4096,temp,0,basis};
    if (!wv_expand(&ctx,(Span){p,p+len},8,0)) return -1;
    Span expanded={temp,temp+ctx.used};
    ctx.out=out;
    ctx.used=0;
    if (!wv_expand(&ctx,expanded,1,1) || !ctx.used) return -1;
    out[ctx.used]=0;
    return ctx.used;
}

// engine/style.h css_text_indent: a large displacement is used by logo
// replacements. Ordinary paragraph indents leave the line unchanged.
int wv_hide_indent(const Byte *p,unsigned len) {
    Span s={p,p+len};
    Number v;
    if (!len || !wv_atom(&s,0,&v,0) || s.p!=s.end) return 0;
    if ((unsigned)(p[len-1]-'0')<10) return 0;
    return v>=1000*UNIT || v<=-1000*UNIT;
}
