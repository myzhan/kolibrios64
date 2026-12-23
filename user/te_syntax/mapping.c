// T_Edit reads the first matching ext_0..9 and syntax_0..9 from Options.
// Keep the exact bytes outside the changed value, including BOM and EOLs.
#define INI_PATH "/KOLIBRIOS/UTILS/TEDIT/T_EDIT.INI"
enum { INI_CAP=4096, EXT_MAX=31 };
typedef struct { int start,len,found; } Span;
typedef struct { Span ext,syn; } Association;
static char original[INI_CAP],replacement[INI_CAP],latest[INI_CAP];
static char extension_text[EXT_MAX+1],map_name[256],old_name[256],map_details[96];
static int mapping,ini_size,slot,proposed;

static int blank(char c) {return c==' ' || c=='\t';}
static int equal_span(int p,int n,const char *s) {
    for(int i=0;i<n;i++) if(!s[i] || lower(s[i])!=lower(original[p+i])) return 0;
    return !s[n];
}
static int span_key(int p,int n,const char *prefix) {
    int k=n-1;
    if(k<1 || !equal_span(p,k,prefix)) return -1;
    int index=original[p+k]-'0';
    return (unsigned)index<10?index:-1;
}
static int reject_map(const char *reason) {message=reason;return 0;}

// Refuse ambiguous keys or partial pairs instead of claiming an occupied
// slot. A remap changes only syntax_N and preserves the ext_N spelling.
static int prepare_change(void) {
    Association table[10]={0};
    int pos=0,active=0,insert=-1,eol=0,eol_size=0;
    if(!extension_text[0]) return reject_map("Enter a file extension without a dot");
    for(int i=0;i<ini_size;i++) if(!original[i]) return reject_map("Invalid T_EDIT.INI");
    if(ini_size>=3 && (Byte)original[0]==239 && (Byte)original[1]==187 &&
       (Byte)original[2]==191) pos=3;
    while(pos<ini_size) {
        int a=pos;
        while(pos<ini_size && original[pos]!=13 && original[pos]!=10) ++pos;
        int b=pos;
        if(pos<ini_size) {
            if(original[pos++]==13 && pos<ini_size && original[pos]==10) ++pos;
            if(!eol_size || active) {eol=b;eol_size=pos-b;}
        }
        while(a<b && blank(original[a])) ++a;
        while(a<b && blank(original[b-1])) --b;
        if(a<b && original[a]=='[') {
            active=0;
            if(original[b-1]!=']') continue;
            ++a;--b;
            while(a<b && blank(original[a])) ++a;
            while(a<b && blank(original[b-1])) --b;
            if(equal_span(a,b-a,"Options")) {
                if(insert>=0) return reject_map("Duplicate Options sections");
                active=1;insert=pos;
            }
            continue;
        }
        if(!active) continue;
        insert=pos;
        if(a==b || original[a]==';' || original[a]=='#') continue;
        int eq=a;
        while(eq<b && original[eq]!='=') ++eq;
        if(eq==b) continue;
        int end=eq;
        while(end>a && blank(original[end-1])) --end;
        int ext=span_key(a,end-a,"ext_"),syn=span_key(a,end-a,"syntax_");
        if(ext<0 && syn<0) continue;
        Span *v=ext>=0?&table[ext].ext:&table[syn].syn;
        if(v->found) return reject_map("Duplicate T_Edit mapping keys");
        ++eq;
        while(eq<b && blank(original[eq])) ++eq;
        *v=(Span){eq,b-eq,1};
    }
    int vacant=-1;
    slot=-1;
    for(int i=0;i<10;i++) {
        Span ext=table[i].ext,syn=table[i].syn;
        if(!ext.found && !syn.found && vacant<0) vacant=i;
        if(ext.found && equal_span(ext.start,ext.len,extension_text)) {
            if(slot>=0) return reject_map("Extension occurs in multiple slots");
            if(!syn.found || syn.len<5 || syn.len>255)
                return reject_map("Incomplete existing mapping");
            slot=i;
        }
    }
    char pair[384];
    int remove=0;
    old_name[0]=0;
    if(slot>=0) {
        Span v=table[slot].syn;
        memcpy(old_name,original+v.start,v.len);old_name[v.len]=0;
        if(!extension(old_name,".syn")) return reject_map("Check existing syntax value");
        if(!compare(map_name,old_name)) return reject_map("This mapping already exists");
        insert=v.start;remove=v.len;
        copy(pair,map_name);
    } else {
        if(vacant<0) return reject_map("No free slots in T_EDIT.INI");
        slot=vacant;
        char nl[3]={'\n',0,0};
        if(eol_size) {memcpy(nl,original+eol,eol_size);nl[eol_size]=0;}
        char *p=pair;
        int add_section=insert<0;
        if(add_section) insert=ini_size;
        int separated=!insert || original[insert-1]==10 || original[insert-1]==13;
        if(!separated) p=copy(p,nl);
        if(add_section) p=copy(copy(p,"[Options]"),nl);
        p=copy(p,"syntax_");*p++='0'+slot;*p++='=';
        p=copy(copy(p,map_name),nl);
        p=copy(p,"ext_");*p++='0'+slot;*p++='=';
        p=copy(p,extension_text);
        if(separated || insert<ini_size) copy(p,nl);
    }
    int n=length(pair);
    proposed=ini_size-remove+n;
    if(proposed>INI_CAP) return reject_map("T_Edit reads at most 4096 INI bytes");
    memcpy(replacement,original,insert);
    memcpy(replacement+insert,pair,n);
    memcpy(replacement+insert+n,original+insert+remove,ini_size-insert-remove);
    char *p=copy(map_details,remove?"Replace slot ":"Add slot ");
    *p++='0'+slot;
    copy(copy(p," for ."),extension_text);
    return 1;
}

#ifndef MAPPING_PROBE
static int valid_table(void) {
    copy(copy(candidate,"/SETTINGS/TEDIT/"),map_name);
    if(exists(candidate)) return reject_map("A Settings override shadows this file");
    copy(copy(candidate,DIR),map_name);
    if(!load_source(candidate)) return reject_map("Cannot map an invalid SYN file");
    return 1;
}
static void start_map(void) {
    if(!count || selected>=count) {message="Select a file in INFO first";return;}
    const char *s=files[selected];
    if(length(s)>255 || !extension(s,".syn") || blank(*s)) {message="Invalid syntax name";return;}
    for(int i=0;s[i];i++) if((Byte)s[i]<32 || s[i]=='/' || s[i]=='\\' || s[i]==':') {
        message="Invalid syntax name";return;
    }
    copy(map_name,s);
    if(!valid_table()) return;
    long n=load_bounded(INI_PATH,original,INI_CAP);
    if(n<0) {message="Cannot read T_EDIT.INI (4096 bytes max)";return;}
    ini_size=n;
    extension_text[0]=0;
    mapping=1;message="Enter extension, then review the mapping";
}
static void map_action(int accept) {
    if(!accept) {mapping=0;message="Mapping canceled";return;}
    if(mapping==1) {
        if(!prepare_change()) return;
        mapping=2;message="Confirm mapping with Enter or cancel with Esc";
        return;
    }
    mapping=0;
    if(!valid_table()) return;
    if(load_bounded(INI_PATH,latest,INI_CAP)!=ini_size) {message="T_EDIT.INI changed. Retry";return;}
    for(int i=0;i<ini_size;i++) if(original[i]!=latest[i]) {
        message="T_EDIT.INI changed. Retry";return;
    }
    message=OS(11,0,INI_PATH,replacement,proposed)?"Cannot write T_EDIT.INI":
        "Mapping saved. Reopen T_Edit to use it";
}
static void map_key(int k,int ch) {
    if(k==1 || k==28) {map_action(k==28);return;}
    if(mapping!=1) return;
    int n=length(extension_text);
    if(k==14 && n) extension_text[n-1]=0;
    else if(k==0x153) extension_text[0]=0;
    else if(n<EXT_MAX && ((ch>='0' && ch<='9') || (lower(ch)>='a' && lower(ch)<='z') ||
            ch=='_' || ch=='+' || ch=='-')) {
        extension_text[n]=lower(ch);extension_text[n+1]=0;
    }
}
#endif
