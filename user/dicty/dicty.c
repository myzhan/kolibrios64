// Native port of the cmm_apps Dicty 2.4 English/Russian dictionary.
#include "lexicon.h"
#include "../speech/output.h"
#include "../common/resize.h"
#define W client_width
#define H client_height
#define COLS ((W-20)/8)
#define ROWS (H<125?1:(H-109)/16)
#define EDIT_COLS ((W-164)/8)
extern const Byte *speaker_ptr(void),*glyphs(void);
extern int key_event(void),key_modifiers(void),click_event(void);
extern void present(int,int);
typedef struct {
    Lexicon lex[2];
    Byte bank[BANK_CAP],clip[4096],spoken[RESULT];
} Memory;
static Memory *mem;

static Voice voice;
static Byte query[QUERY+1],header[QUERY+1],answer[RESULT];
static int russian,ready[2],caret,anchor,left,scroll,lines,playing,voice_size,found;
static int row_start[RESULT],row_size[RESULT];
static const char *problem;
static int clamp(int n,int max) {return n<0 || max<0?0:n>max?max:n;}
static int length_of(const Byte *s) {int n=0;while(s[n]) n++;return n;}
static void set_label(Byte *dest,const char *s) {
    while(*s) *dest++=(Byte)*s++;
    *dest=0;
}
static void wrap(void) {
    int i=0;
    lines=scroll=0;
    while(answer[i]) {
        int n=0,space=0;
        while(n<COLS && answer[i+n]) {
            if(answer[i+n]==' ') space=n;
            n++;
        }
        if(answer[i+n] && space) n=space;
        row_start[lines]=i;row_size[lines++]=n;
        i+=n;
        while(answer[i]==' ') i++;
    }
}
static void translate(void) {
    found=0;problem=0;
    if(!ready[russian]) {
        Lexicon *l=mem->lex+russian;
        long n=load_bounded(russian?"/KOLIBRIOS/UTILS/RUS_ENG.DICT":"/KOLIBRIOS/UTILS/ENG_RUS.DICT",l->data,DICT_CAP);
        ready[russian]=n>0 && lex_index(l,n)>0;
    }
    int n=length_of(query);
    if(!n) set_label(header,russian?"RUS\032ENG":"ENG\032RUS");
    else for(int i=0;i<=n;i++) header[i]=cp_upper(query[i]);
    if(!ready[russian]) set_label(answer,"Dictionary unavailable");
    else if(!n) set_label(answer,"Dictionary loaded");
    else {
        const Byte *value=definition(mem->lex+russian,query);
        if(!value) set_label(answer,"Word isn't found in the dictionary");
        else {
            int i=0;
            while(value[i]) {answer[i]=i?cp_lower(value[i]):cp_upper(value[i]);i++;}
            answer[i]=0;found=1;
        }
    }
    wrap();
}
static void stop_voice(void) {
    if(playing) OS(13,81,0,0,0);
    playing=0;
}
static void pronounce(void) {
    if(playing) {stop_voice();return;}
    if(!found || russian) return;
    if(voice_size<=0) voice_size=load_bounded(VOICE_PATH,mem->bank,BANK_CAP);
    for(int i=0,n=length_of(answer);i<=n;i++) mem->spoken[i]=answer[i];
    playing=voice_size>0 && voice_start(&voice,mem->bank,voice_size,mem->spoken);
    problem=playing?0:"Speech data unavailable";
}
static void box(int x,int y,int w,int h,U rgb) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j*W+i]=rgb;
}
static void text_at(int x,int y,int n,const void *src,U ink) {
    const Byte *s=src,*font=glyphs();
    for(int k=0;k<n && s[k];k++,x+=8) {
        const Byte *p=font+s[k]*16;
        for(int j=0;j<16;j++) for(int i=0;i<8;i++)
            if(p[j]&(128>>i)) frame[(y+j)*W+x+i]=ink;
    }
}
static void draw(void) {
    box(0,0,W,45,0xeaeaea);box(0,45,W,1,0x9b9b9b);
    box(0,46,W,H-46,0xffffff);
    box(10,10,W-138,26,0x9b9b9b);box(11,11,W-140,24,0xffffff);
    if(caret<left) left=caret;
    if(caret>left+EDIT_COLS) left=caret-EDIT_COLS;
    int a=anchor<caret?anchor:caret,b=anchor<caret?caret:anchor;
    int len=length_of(query);
    for(int i=left;i<len && i<left+EDIT_COLS;i++) {
        int x=16+(i-left)*8,match=a<=i && i<b;
        if(match) box(x,14,8,18,0x4274a6);
        text_at(x,15,1,query+i,match?0xffffff:0);
    }
    box(16+8*(caret-left),14,1,18,0x111111);
    box(W-79,12,20,20,0x808080);box(W-78,13,18,18,0xd2d2d2);
    text_at(W-73,15,1,"\032",0);
    text_at(W-111,16,11,russian?"RUS     ENG":"ENG     RUS",0);
    text_at(11,54,COLS,header,0x800080);text_at(12,54,COLS,header,0x800080);
    for(int i=0;i<ROWS && i+scroll<lines;i++) {
        int j=scroll+i;
        text_at(10,77+16*i,row_size[j],answer+row_start[j],0);
    }
    if(lines>ROWS) {
        box(W-8,77,6,16*ROWS,0xeeeeee);
        box(W-8,77+16*ROWS*scroll/lines,6,16*ROWS*ROWS/lines,0x6487a1);
    }
    if(!russian && H>=125) {
        const Byte *p=speaker_ptr()+playing*23*20*3;
        for(int y=H-32;y<H-12;y++) for(int x=W-38;x<W-15;x++,p+=3)
            frame[y*W+x]=p[0]|p[1]<<8|p[2]<<16;
    }
    if(problem && H>=125) text_at(10,H-30,(W-60)/8,problem,0x990000);
    draw_grip();
    present(W,H);
}
static void remove_selection(void) {
    int start=anchor<caret?anchor:caret,end=anchor<caret?caret:anchor;
    int n=length_of(query);
    for(int i=end;i<=n;i++) query[start+i-end]=query[i];
    anchor=caret=start;
}
static void append_char(Byte c) {
    int n=length_of(query);
    if(n>=QUERY) return;
    for(int i=n;i>=caret;i--) query[i+1]=query[i];
    query[caret++]=c;anchor=caret;
}
static void paste_text(const Byte *s,int n,int initial) {
    int utf8=1;
    for(int i=0;i<n && s[i];i++) if(s[i]>=128) {
        if((s[i]!=208 && s[i]!=209) || i+1==n || (s[i+1]&192)!=128) {utf8=0;break;}
        i++;
    }
    remove_selection();
    for(int i=0;i<n && s[i]>=32 && caret<QUERY;i++) {
        Byte c=s[i];
        if(utf8 && c>=128) {
            int u=((c&31)<<6)|(s[++i]&63);
            if(u==1025 || u==1105) c=240+(u==1105);
            else if(u>=1040 && u<=1087) c=128+u-1040;
            else if(u>=1088 && u<=1103) c=224+u-1088;
            else continue;
        }
        if(initial && c>=128) russian=1;
        append_char(c);
    }
}
static void copy_text(const Byte *s,int n) {
    int j=0;
    for(int i=0;i<n && j<4094;i++) {
        Byte c=s[i];
        if(c<128) {mem->clip[j++]=c;continue;}
        int u=c<176?1040+c-128:c>=224 && c<240?1088+c-224:c==240?1025:c==241?1105:0;
        if(!u) continue;
        mem->clip[j++]=192|(u>>6);mem->clip[j++]=128|(u&63);
    }
    if(j) OS(13,6,mem->clip,j,0);
}
static void swap_language(void) {
    stop_voice();russian^=1;anchor=0;caret=length_of(query);translate();
}
static Byte ru_key(int scan,Byte c) {
    // JCUKEN fallback when the desktop is using an English layout.
    static const Byte table[54]={
        [16]=169,230,227,170,165,173,163,232,233,167,229,234,
        [30]=228,235,162,160,175,224,174,171,164,166,237,241,
        [44]=239,231,225,172,168,226,236,161,238,46
    };
    if(c>=128 || scan>=54 || !table[scan]) return c;
    return table[scan];
}
static int handle_key(void) {
    int k=key_event(),scan=(k>>8)&255,ch=k&255,mods=key_modifiers();
    if(!scan || scan&128) return 0;
    if(scan==1) return 1;
    if(scan==15 || scan==60) {swap_language();return 0;}
    if(scan==28 || scan==63) {pronounce();return 0;}
    if(scan==73 || scan==81) {scroll=clamp(scroll+(scan==73?-ROWS:ROWS),lines-ROWS);return 0;}
    int n=length_of(query);
    if(scan==75 || scan==77 || scan==71 || scan==79) {
        caret=scan==71?0:scan==79?n:clamp(caret+(scan==75?-1:1),n);
        if(!(mods&3)) anchor=caret;
        return 0;
    }
    if((mods&4) || (ch>0 && ch<=26 && scan!=14)) {
        if(scan==30) {anchor=0;caret=n;}
        if(scan==46 || scan==45) {
            int a=anchor<caret?anchor:caret,b=anchor<caret?caret:anchor;
            if(b>a) copy_text(query+a,b-a);
            else if(scan==46) copy_text(answer,length_of(answer));
            if(scan==45 && b>a) {remove_selection();translate();}
        }
        if(scan==47) {
            long len=OS(13,5,OS(13,4,0,0,0)-1,mem->clip,sizeof mem->clip);
            if(len>0 && len<=(long)sizeof mem->clip) {paste_text(mem->clip,len,0);translate();}
        }
        return 0;
    }
    if(scan==14 || scan==83) {
        if(caret==anchor) anchor=clamp(caret+(scan==14?-1:1),n);
        remove_selection();
    } else if(ch>=32 && ch!=127) {
        remove_selection();
        append_char(russian?ru_key(scan,ch):ch);
    } else return 0;
    translate();
    return 0;
}
static void handle_click(void) {
    int pos=click_event();
    if(pos<0) return;
    int x=pos&65535,y=pos>>16;
    if(x>=W-79 && x<W-59 && y>=12 && y<32) swap_language();
    if(x>=10 && x<W-128 && y>=10 && y<36)
        caret=anchor=clamp(left+(x-12)/8,length_of(query));
    if(!russian && H>=125 && x>=W-43 && x<W-10 && y>=H-37 && y<H-7) pronounce();
}
void dicty_main(const Byte *arg) {
    long base=create_canvas(sizeof(Memory),500,326,400,116);
    if(base<0) return;
    mem=(Memory *)base;
    if(arg && *arg) paste_text(arg,length_of(arg),1);
    translate();
    int redraw=1;
    for(;;) {
        if(redraw) draw();
        long events=OS(15,11|(retry_resize?0:RESIZE_EVENT),playing?1:retry_resize?25:-1,0,0);
        if(events<0) break;
        redraw=events!=0;
        if(((events&RESIZE_EVENT) || retry_resize) && resize_canvas()) {
            int pos=lines?row_start[scroll]:0;
            wrap();
            while(scroll+1<lines && row_start[scroll+1]<=pos) scroll++;
            scroll=clamp(scroll,lines-ROWS);
            left=clamp(left,length_of(query)-EDIT_COLS);
            redraw=1;
        }
        if((events&1) && handle_key()) break;
        if(events&2) handle_click();
        if(events&8) scroll=clamp(scroll+(int)OS(13,50,0,0,0)*3,lines-ROWS);
        if(playing) {
            int state=pump(&voice);
            if(state<=0) {
                if(state<0) problem="Speech playback unavailable";
                playing=0;redraw=1;
            }
        }
    }
    stop_voice();
}
