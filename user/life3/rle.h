/* Life RLE with an optional #P offset. Reject other cellular automata
 * instead of evolving their states under Conway's B3/S23 rule. */
static const char *rle_header(const char *p,const char *end,int *x,int *y) {
    while(p<end) {
        p=lif_spaces(p,end);
        if(p==end) break;
        if(*p=='\n' || *p=='\r') { ++p; continue; }
        if(*p!='#') return p;
        const char *q=p;
        while(p<end && *p!='\n' && *p!='\r') ++p;
        if(x && p-q>2 && q[1]=='P') {
            q+=2;
            if(!lif_number(&q,p,x) || !lif_number(&q,p,y)) return end;
        }
    }
    return end;
}
static int is_rle(const char *p,unsigned len) {
    const char *end=p+len;
    p=rle_header(p,end,0,0);
    return p<end && (*p=='x' || *p=='X');
}
static int rle_token(const char **pos,const char *end,const char *token) {
    const char *p=lif_spaces(*pos,end);
    while(*token) {
        if(p==end || (*p|32)!=(*token|32)) return 0;
        ++p; ++token;
    }
    *pos=p;
    return 1;
}
static int load_rle(const char *data,unsigned len) {
    int ox=LIFE3_BOUND+1,oy=0,w,h;
    const char *end=data+len,*p=rle_header(data,end,&ox,&oy);
    if(!rle_token(&p,end,"x") || !rle_token(&p,end,"=") ||
       !lif_number(&p,end,&w) || w<=0 || !rle_token(&p,end,",") ||
       !rle_token(&p,end,"y") || !rle_token(&p,end,"=") ||
       !lif_number(&p,end,&h) || h<=0) return 0;
    if(rle_token(&p,end,",")) {
        if(!rle_token(&p,end,"rule") || !rle_token(&p,end,"=") ||
           !(rle_token(&p,end,"b3/s23") || rle_token(&p,end,"23/3") ||
             rle_token(&p,end,"s23/b3"))) return 0;
    }
    p=lif_spaces(p,end);
    if(p==end || (*p!='\n' && *p!='\r')) return 0;
    if(ox>LIFE3_BOUND) { ox=-w/2; oy=-h/2; }
    field_begin();
    int x=0,y=0;
    while(p<end) {
        if(*p==' ' || *p=='\t' || *p=='\n' || *p=='\r') { ++p; continue; }
        if(*p=='!') { field_commit(); return 1; }
        int count=1;
        if(*p>='0' && *p<='9') {
            if(!lif_number(&p,end,&count) || count<=0 || p==end) return 0;
        }
        char tag=*p++;
        if(tag=='$') {
            if(count>h-y) return 0;
            y+=count;
            x=0;
        } else {
            if(y>=h || count>w-x) return 0;
            if(tag=='o') {
                for(int i=0;i<count;++i)
                    if(!field_add(ox+x+i,oy+y)) return 0;
            } else if(tag!='b') return 0;
            x+=count;
        }
    }
    return 0;
}
