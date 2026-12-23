/* Native binding for the original Tatu Ylonen regex engine. A compiled
 * pattern owns its bytecode. Matches retain an independent register set
 * and a VM reference to the actual subject, including embedded NULs. */
enum { PatternTag=0x5054544e, MatchTag=0x4d415443 };
typedef struct {
    struct re_pattern_buffer code;
    unsigned char fastmap[256];
} Pattern;
typedef struct {
    struct re_registers regs;
    int count;
} Match;

static void release_regex(TP,tp_obj value) {
    if (value.data.magic==PatternTag) free(((Pattern*)value.data.val)->code.buffer);
    free(value.data.val);
}
static void attach_data(TP,tp_obj obj,int tag,void *payload) {
    tp_obj data=tp_data(tp,tag,payload);
    data.data.info->free=release_regex;
    tp_set(tp,obj,tp_string("__data__"),data);
}
static void *payload_of(TP,tp_obj obj,int tag) {
    tp_obj data=tp_get(tp,obj,tp_string("__data__"));
    if (data.type!=TP_DATA || data.data.magic!=tag)
        tp_raise(NULL,tp_string("invalid regex object"));
    return data.data.val;
}
static int checked_index(TP,tp_obj n,int max) {
    double x=tp_type(tp,TP_NUMBER,n).number.val;
    if (!(x>=0 && x<=max) || (int)x!=x)
        tp_raise(0,tp_string("IndexError: regex index out of range"));
    return (int)x;
}
static tp_obj group_text(TP,tp_obj self,Match *m,int i) {
    int a=m->regs.start[i],b=m->regs.end[i];
    if (a<0 || b<0) return tp_None;
    tp_obj src=tp_get(tp,self,tp_string("string"));
    if (src.type!=TP_STRING || b<a || b>src.string.len)
        tp_raise(tp_None,tp_string("invalid match subject"));
    return tp_string_sub(tp,src,a,b);
}
static tp_obj match_group(TP) {
    tp_obj self=TP_OBJ();
    Match *m=payload_of(tp,self,MatchTag);
    int n=tp->params.list.val->len;
    if (!n) return group_text(tp,self,m,0);
    if (n==1) return group_text(tp,self,m,checked_index(tp,TP_OBJ(),RE_NREGS-1));
    tp_obj result=tp_list(tp);
    for (int i=0;i<n;i++) {
        int idx=checked_index(tp,TP_OBJ(),RE_NREGS-1);
        tp_set(tp,result,tp_None,group_text(tp,self,m,idx));
    }
    return result;
}
static tp_obj match_groups(TP) {
    tp_obj self=TP_OBJ();
    Match *m=payload_of(tp,self,MatchTag);
    tp_obj result=tp_list(tp);
    for (int i=1;i<m->count;i++) tp_set(tp,result,tp_None,group_text(tp,self,m,i));
    return result;
}
static tp_obj match_offset(TP,int op) {
    tp_obj self=TP_OBJ();
    Match *m=payload_of(tp,self,MatchTag);
    int i=checked_index(tp,TP_DEFAULT(tp_number(0)),m->count-1);
    tp_obj pair[2]={tp_number(m->regs.start[i]),tp_number(m->regs.end[i])};
    if (op==2) return tp_list_n(tp,2,pair);
    return pair[op];
}
static tp_obj match_start(TP) {return match_offset(tp,0);}
static tp_obj match_end(TP) {return match_offset(tp,1);}
static tp_obj match_span(TP) {return match_offset(tp,2);}

static int run_pattern(TP,Pattern *p,tp_obj s,int pos,int anchored,struct re_registers *regs) {
    unsigned char *bytes=(unsigned char*)s.string.val;
    int n=s.string.len;
    int rc=anchored ? re_match(&p->code,bytes,n,pos,regs)
                    : re_search(&p->code,bytes,n,pos,n-pos,regs);
    if (rc==-1) return 0;
    if (rc<0 || regs->start[0]<pos || regs->end[0]<regs->start[0] || regs->end[0]>n)
        tp_raise(0,tp_string("regex match error"));
    return 1;
}
#define METHOD(o,name,fn) tp_set(tp,o,tp_string(name),tp_method(tp,o,fn))
static tp_obj regex_find(TP,int anchored) {
    tp_obj self=TP_OBJ();
    Pattern *p=payload_of(tp,self,PatternTag);
    tp_obj text=TP_STR();
    int pos=checked_index(tp,TP_DEFAULT(tp_number(0)),text.string.len);
    struct re_registers regs;
    re_errno=TP_RE_NOERR;
    re_steps=10000000;
    if (!run_pattern(tp,p,text,pos,anchored,&regs)) return tp_None;
    tp_obj obj=tp_object(tp);
    Match *m=calloc(1,sizeof(*m));
    m->regs=regs;
    m->count=p->code.num_registers;
    attach_data(tp,obj,MatchTag,m);
    tp_set(tp,obj,tp_string("string"),text);
    METHOD(obj,"group",match_group);
    METHOD(obj,"groups",match_groups);
    METHOD(obj,"start",match_start);
    METHOD(obj,"end",match_end);
    METHOD(obj,"span",match_span);
    return obj;
}
static tp_obj regex_obj_search(TP) {return regex_find(tp,0);}
static tp_obj regex_obj_match(TP) {return regex_find(tp,1);}
static tp_obj regex_collect(TP,int split) {
    tp_obj self=TP_OBJ();
    Pattern *p=payload_of(tp,self,PatternTag);
    tp_obj text=TP_STR();
    int n=text.string.len;
    int arg=checked_index(tp,TP_DEFAULT(tp_number(0)),split ? INT32_MAX:n);
    int pos=split ? 0:arg, last=0;
    int left=split && arg ? arg:INT32_MAX;
    tp_obj result=tp_list(tp);
    struct re_registers regs;
    re_errno=TP_RE_NOERR;
    re_steps=10000000;
    while (pos<n && left && run_pattern(tp,p,text,pos,0,&regs)) {
        int a=regs.start[0],b=regs.end[0];
        // TinyPy omits empty fields. A zero-length match must still make
        // progress, without dropping the skipped character from split().
        if (a==b) {pos=b+1;continue;}
        if (!split || a>last) {
            tp_set(tp,result,tp_None,tp_string_sub(tp,text,split ? last:a,split ? a:b));
            --left;
        }
        last=pos=b;
    }
    if (split && last<n) tp_set(tp,result,tp_None,tp_string_sub(tp,text,last,n));
    return result;
}
static tp_obj regex_obj_split(TP) {return regex_collect(tp,1);}
static tp_obj regex_obj_findall(TP) {return regex_collect(tp,0);}
static tp_obj regex_compile(TP) {
    tp_obj pat=TP_STR();
    int syntax=checked_index(tp,TP_DEFAULT(tp_number(RE_SYNTAX_EMACS)),255);
    if (pat.string.len>4096) tp_raise(tp_None,tp_string("regex pattern too long"));
    Pattern *p=calloc(1,sizeof(*p));
    p->code.fastmap=p->fastmap;
    re_errno=TP_RE_NOERR;
    re_set_syntax(syntax);
    char *error=re_compile_pattern((unsigned char*)pat.string.val,pat.string.len,&p->code);
    if (error) {
        free(p->code.buffer);
        free(p);
        tp_raise(tp_None,tp_string(error));
    }
    tp_obj obj=tp_object(tp);
    attach_data(tp,obj,PatternTag,p);
    tp_set(tp,obj,tp_string("__name__"),tp_string("regular expression object"));
    tp_set(tp,obj,tp_string("__doc__"),tp_string("search, match, split and findall"));
    METHOD(obj,"search",regex_obj_search);
    METHOD(obj,"match",regex_obj_match);
    METHOD(obj,"split",regex_obj_split);
    METHOD(obj,"findall",regex_obj_findall);
    return obj;
}
#undef METHOD
