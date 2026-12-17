// Dicty v2.4 stores alternating CP866 headwords and quoted definitions.
// Entries are not strictly sorted. Retain the first spelling on duplicates.
enum { DICT_CAP=2500000, SLOTS=131072, QUERY=248, RESULT=4096 };
typedef struct {
    unsigned slots[SLOTS];
    unsigned char data[DICT_CAP+1];
} Lexicon;
static inline unsigned char cp_upper(unsigned char c) {
    if((c>='a' && c<='z') || (c>=160 && c<=175)) return c-32;
    if(c>=224 && c<=239) return c-80;
    return c==241?240:c;
}
static inline unsigned *word_slot(Lexicon *lex,const unsigned char *word) {
    unsigned hash=2166136261u;
    for(int i=0;word[i];i++) hash=(hash^cp_upper(word[i]))*16777619;
    for(unsigned i=0;i<SLOTS;i++) {
        unsigned *slot=lex->slots+((hash+i)&(SLOTS-1));
        if(!*slot) return slot;
        const unsigned char *s=lex->data+*slot-1;
        int j=0;
        while(word[j] && cp_upper(s[j])==cp_upper(word[j])) j++;
        if(!s[j] && !word[j]) return slot;
    }
    return 0;
}
static inline int lex_index(Lexicon *lex,int n) {
    if(n<1 || n>DICT_CAP) return 0;
    for(int i=0;i<SLOTS;i++) lex->slots[i]=0;
    unsigned char *s=lex->data;
    s[n]=0;
    int last=-1,count=0;
    for(int i=0;i<n;) {
        int start=i;
        while(i<n && s[i]!='\r' && s[i]!='\n') {
            if(!s[i]) return 0;
            i++;
        }
        int len=i-start;
        while(i<n && (s[i]=='\r' || s[i]=='\n')) s[i++]=0;
        if(len>=3 && s[start]=='"' && s[start+len-1]=='"' && last>=0 && len-2<RESULT) {
            s[start+len-1]=0;
            unsigned *slot=word_slot(lex,s+last);
            if(!slot) return 0;
            if(!*slot) {
                if(++count>SLOTS/2) return 0;
                *slot=last+1;
            }
            last=-1;
        } else last=(len>0 && len<=QUERY && s[start]!='"' && s[start+len-1]!='"')?start:-1;
    }
    return count;
}
static inline const unsigned char *definition(Lexicon *lex,const unsigned char *word) {
    unsigned *slot=word_slot(lex,word);
    if(!slot || !*slot) return 0;
    const unsigned char *p=lex->data+*slot-1;
    while(*p) p++;
    while(!*p) p++;
    return p+1;
}
