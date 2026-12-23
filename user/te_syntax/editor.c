// Native frontend for the original t_edit_synt binary-to-source workflow.
// generate.py supplies the KPack helpers and K64 native_call binding.
#include "convert.c"
extern void present(int,int),draw_text(int,int,unsigned,const char *);
extern int click_event(void);
extern U32 syntax_key(void);
extern long load_bounded(const char *,void *,long),read_clipboard(long,void *,long);
extern const U32 book[] __attribute__((visibility("hidden")));

#define DIR "/KOLIBRIOS/UTILS/TEDIT/INFO/"
enum { W=744,H=452, MAX_FILES=128, PATH=1024, LINES=65536,
       LIST_ROWS=11, COLS=60, ROWS=21, LIST=0, OUTPUT=1, EDIT=2,
       INK=0x121212, BACK=0xd4d4d4, BLUE=0x0084c4, WHITE=0xffffff };
static U32 *const pixels=(U32 *)0x100600000UL;
static char files[MAX_FILES][PATH],input[4096],output[PATH],candidate[4096];
static char command[2*PATH+4],paste[4096];
static Byte *packed,*plain;
static int count,selected,list_top,focus,path_pos,path_first,path_selected,confirm;
static const char *message;
typedef struct { char *data; int len,pos,anchor,dirty; } Buffer;
static Buffer doc,previous;
static char *workspace;
static int undo_ready,redo,*line,rows,row,top,left;

#include "strings.h"
static int clamp(int v,int max) {return v<0 || max<0 ? 0 : v>max ? max : v;}
static void scan(void) {
    Byte rec[1024];
    count=selected=list_top=0;
    long fd=OS(4,DIR,0,0,0);
    if(fd<0) return;
    while(count<MAX_FILES && OS(13,105,fd,rec,sizeof rec)==sizeof rec) {
        if(rec[0]&16) continue;
        char *name=(char *)rec+32,alias[13];
        if(!*name) {
            int j=0;
            for(int i=16;i<27;i++) if(rec[i]!=' ') {
                if(i==24) alias[j++]='.';
                alias[j++]=rec[i];
            }
            alias[j]=0;name=alias;
        }
        if(*name=='.' || !extension(name,".syn")) continue;
        int i=count++;
        while(i && compare(name,files[i-1])<0) {copy(files[i],files[i-1]);i--;}
        copy(files[i],name);
    }
    OS(6,fd,0,0,0);
}

static int load_source(const char *path) {
    long n=load_bounded(path,packed,SYN_MAX);
    if(n<=0) return 0;
    if(n<16 || load32(packed)!=0x4b43504b) return convert(packed,n,workspace);
    unsigned size=load32(packed+4),method=load32(packed+8);
    if(!size || size>SYN_MAX || (method!=1 && method!=65 && method!=129)) return 0;
    int footer=method==1?0:5;
    if(n<16+footer) return 0;
    store32(packed+12,__builtin_bswap32(load32(packed+12)));
    if(!decode_kp(plain,size,packed+11,n-11-footer)) return 0;
    if(footer && !restore(plain,size,method==129,load32(packed+n-5),packed[n-1])) return 0;
    return convert(plain,size,workspace);
}
static void index_lines(void) {
    rows=1;
    for(int i=0;i<doc.len;i++) if(doc.data[i]=='\n') line[rows++]=i+1;
    line[rows]=doc.len+1;
}
static void reveal(void) {
    row=0;
    while(row+1<rows && line[row+1]<=doc.pos) ++row;
    int col=doc.pos-line[row];
    if(top>row) top=row;
    if(row>=top+ROWS) top=row-ROWS+1;
    if(left>col) left=col;
    if(col>=left+COLS) left=col-COLS+1;
}
static void open_source(const char *path) {
    int n=load_source(path);
    if(!n) {message="Cannot load this SYN file";return;}
    char *old=doc.data;
    doc=(Buffer){workspace,n,0,0,0};
    workspace=old;
    copy(input,path);
    top=left=undo_ready=0;
    index_lines();reveal();
    focus=EDIT;
    message="Source ready";
}
static int exists(const char *p) {
    unsigned long info[8];
    return OS(8,p,info,0,0)>=0;
}
static void write_source(int build) {
    if(!*input || !doc.len) {message="Load a syntax file first";return;}
    if(!extension(output,".asm") || output[0]!='/') {
        message="Use an absolute .ASM path";return;
    }
    for(const char *p=output;*p;p++) if(*p==',') {message="Remove commas from path";return;}
    char *syn=copy(command,output);
    *syn++=',';
    char *end=copy(syn,output);
    copy(end-3,"SYN");
    int action=build?3:2;
    if(confirm!=action && (exists(output) || (build && exists(syn)))) {
        confirm=action;
        message="Replace existing output? Enter confirms, Esc cancels.";
        return;
    }
    confirm=0;
    if(!save(output,(const Byte *)doc.data,doc.len)) {message="Cannot save ASM file";return;}
    doc.dirty=0;
    if(undo_ready) previous.dirty=1;
    message="ASM saved";
    if(build) message=OS(10,26,"/PROGRAMS/FASM.BIN",command,0)>0?
        "ASM saved. See FASM for build results":"ASM saved. Cannot launch FASM";
}
static void load_selected(void) {
    if(!count) {message="No SYN files in INFO";return;}
    if(doc.dirty && confirm!=1) {
        confirm=1;message="Discard edits and load? Enter confirms, Esc cancels.";return;
    }
    confirm=0;
    copy(copy(candidate,DIR),files[selected]);
    open_source(candidate);
}

#include "mapping.c"

enum { FIND=3 };
static char query[21];
static int first(void) {return doc.pos<doc.anchor?doc.pos:doc.anchor;}
static int last(void) {return doc.pos>doc.anchor?doc.pos:doc.anchor;}
static int end_of(int r) {return line[r+1]-1;}
static int position_at(int r,int c) {
    if(r<0) return 0;
    if(r>=rows) return doc.len;
    return line[r]+clamp(c,end_of(r)-line[r]);
}
static void replace(int a,int b,const char *s,int n) {
    if(a==b && !n) return;
    int size=doc.len+n-(b-a),total=rows;
    for(int i=a;i<b;i++) if(doc.data[i]=='\n') --total;
    for(int i=0;i<n;i++) if(s[i]=='\n') ++total;
    if(size>=SOURCE_MAX || total>LINES) {message="Document too large";return;}
    char *spare=previous.data;
    previous=doc;
    undo_ready=1;
    redo=0;
    doc.data=spare;
    memcpy(spare,previous.data,a);
    if(n) memcpy(spare+a,s,n);
    memcpy(spare+a+n,previous.data+b,doc.len-b+1);
    doc.len=size;
    doc.dirty=1;
    doc.pos=doc.anchor=a+n;
    index_lines();reveal();
    message="Modified";
}
static void find_next(void) {
    int n=length(query);
    if(!n) {focus=FIND;message="Enter text to find";return;}
    for(int i=0;i<doc.len;i++) {
        int start=(last()+i)%doc.len;
        if(start+n>doc.len) continue;
        int j=0;
        while(j<n && lower(doc.data[start+j])==lower(query[j])) j++;
        if(j==n) {
            doc.anchor=start;doc.pos=start+n;
            reveal();focus=EDIT;message="F3 finds next";return;
        }
    }
    message="Text not found";
}
static void edit(int k,int ch,int shift,int ctrl) {
    int a=first(),b=last(),p=doc.pos,c=p-line[row];
    if(ctrl) {
        if(k==30) {doc.anchor=0;doc.pos=doc.len;reveal();return;}
        if(k==44 || k==21) {
            if(undo_ready && redo==(k==21)) {
                Buffer tmp=doc;doc=previous;previous=tmp;
                redo=!redo;
                message=redo?"Undo":"Redo";
                index_lines();reveal();
            }
            return;
        }
        if(k==46 || k==45) {
            if(b>a && OS(13,6,doc.data+a,b-a,0)>=0) {
                if(k==45) replace(a,b,0,0);
                else message="Copied";
            }
            return;
        }
        if(k==47) {
            long items=OS(13,4,0,0,0);
            long size=items>0?read_clipboard(items-1,paste,sizeof paste):0;
            if(size<=0 || size>(long)sizeof paste) {message="Paste up to 4096 text bytes";return;}
            int n=0;
            for(int i=0;i<size;i++) {
                Byte v=paste[i];
                if(v==13 && i+1<size && paste[i+1]==10) continue;
                if(v==13) v=10;
                if(!v && i==size-1) break;
                if((v<32 && v!=10 && v!=9) || v>126) {message="Paste ASCII source text";return;}
                paste[n++]=v;
            }
            if(n) replace(a,b,paste,n);
            return;
        }
    }
    if(k==0x147) p=ctrl?0:line[row];
    else if(k==0x14f) p=ctrl?doc.len:end_of(row);
    else if(k==0x148) p=position_at(row-1,c);
    else if(k==0x150) p=position_at(row+1,c);
    else if(k==0x149) p=position_at(row-ROWS,c);
    else if(k==0x151) p=position_at(row+ROWS,c);
    else if(k==0x14b) p=(!shift && b>a)?a:clamp(p-1,doc.len);
    else if(k==0x14d) p=(!shift && b>a)?b:clamp(p+1,doc.len);
    else if(k==14 || k==0x153) {
        if(a==b && k==14 && a) a--;
        if(a==b && k==0x153 && b<doc.len) b++;
        replace(a,b,0,0);return;
    } else if(!ctrl && (k==28 || (ch>=32 && ch<127))) {
        char value=k==28?'\n':ch;
        replace(a,b,&value,1);return;
    } else return;
    doc.pos=p;
    if(!shift) doc.anchor=p;
    reveal();
}
static void edit_path(int k,int ch,int ctrl) {
    int n=length(output);
    if(ctrl && k==30) {path_selected=1;return;}
    if(k==0x147) path_pos=0;
    else if(k==0x14f) path_pos=n;
    else if(k==0x14b && path_pos>0) path_pos--;
    else if(k==0x14d && path_pos<n) path_pos++;
    else if(k==14 || k==0x153 || (!ctrl && ch>=32 && ch<127)) {
        if(path_selected) {path_pos=n=0;output[0]=0;}
        if(k==14 || k==0x153) {
            if(k==14 && path_pos==0) return;
            if(k==14) --path_pos;
            for(int j=path_pos;j<n;j++) output[j]=output[j+1];
        } else if(n<PATH-1) {
            for(int j=n;j>=path_pos;j--) output[j+1]=output[j];
            output[path_pos++]=ch;
        }
    } else return;
    path_selected=0;
}
static void move_list(int i) {
    selected=clamp(i,count-1);
    if(selected<list_top) list_top=selected;
    if(selected>=list_top+LIST_ROWS) list_top=selected-LIST_ROWS+1;
}
static int close_editor(void) {
    if(!doc.dirty || confirm==4) return 1;
    confirm=4;message="Discard edits and close? Enter confirms, Esc cancels.";
    return 0;
}
static int keypress(U32 event) {
    int k=(event>>8)&65535,ch=event&255,ctrl=(event>>24)&4,shift=(event>>24)&3;
    if(k&128) return 0;
    if(mapping) {map_key(k,ch);return 0;}
    if(confirm) {
        if(k==1) {confirm=0;message="Canceled";}
        if(k==28) {
            if(confirm==4) return 1;
            if(confirm==1) load_selected();
            else write_source(confirm==3);
            confirm=0;
        }
        return 0;
    }
    if(k==1) {
        if(focus==FIND || focus==OUTPUT) {focus=EDIT;path_selected=0;return 0;}
        return close_editor();
    }
    if(k==15) {
        focus=focus==FIND?EDIT:(focus+(shift?2:1))%3;
        path_selected=focus==OUTPUT;
        return 0;
    }
    if(k==60 || (ctrl && k==31)) write_source(0);
    else if(k==67) write_source(1);
    else if(k==62 || (ctrl && k==24)) load_selected();
    else if(k==63) {scan();focus=LIST;message="File list refreshed";}
    else if(k==64) start_map();
    else if(ctrl && k==33) {query[0]=0;focus=FIND;}
    else if(k==61) find_next();
    else if(focus==LIST) {
        if(k==28) load_selected();
        if(k==0x148) move_list(selected-1);
        if(k==0x150) move_list(selected+1);
        if(k==0x147) move_list(0);
        if(k==0x14f) move_list(count-1);
        if(k==0x149) move_list(selected-LIST_ROWS);
        if(k==0x151) move_list(selected+LIST_ROWS);
        if(!ctrl && ch>=32 && ch<127) for(int i=1;i<=count;i++) {
            int r=(selected+i)%count;
            if(lower(files[r][0])==lower(ch)) {move_list(r);break;}
        }
    } else if(focus==FIND) {
        int n=length(query);
        if(k==28) find_next();
        else if(k==14 && n) query[n-1]=0;
        else if(ch>=32 && ch<127 && n<20) {query[n]=ch;query[n+1]=0;}
    } else if(focus==OUTPUT) {
        if(k==28) {focus=EDIT;path_selected=0;}
        else edit_path(k,ch,ctrl);
    } else edit(k,ch,shift,ctrl);
    return 0;
}

static void box(int x,int y,int w,int h,U32 c) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) pixels[j*W+i]=c;
}
static void digits(int x,int y,int value,int n,U32 color) {
    char s[12];s[n]=0;
    while(n) {s[--n]='0'+value%10;value/=10;}
    draw_text(x,y,color,s);
}
static void slice(int x,int y,const char *s,int n,U32 color) {
    char buf[64];
    for(int j=0;j<n;j++) buf[j]=s[j]=='\t'?' ':s[j];
    buf[n]=0;
    draw_text(x,y,color,buf);
}
static void button(int x,int y,int width,const char *caption,int hot) {
    box(x,y,width,24,hot?0xce0000:0xacacac);
    box(x+1,y+1,width-2,22,hot?0xd00000:0xe4e4e4);
    draw_text(x+8,y+4,hot?0xffff00:INK,caption);
}
static int widest(void) {
    int max=0;
    for(int i=top;i<top+ROWS && i<rows;i++)
        if(end_of(i)-line[i]>max) max=end_of(i)-line[i];
    return clamp(max-COLS+1,SOURCE_MAX);
}
static void draw(void) {
    box(0,0,W,H,BACK);
    box(8,6,180,218,0x8080ff);
    box(8,6,180,20,focus==LIST?0x0000ff:0x4949d0);
    draw_text(14,8,WHITE,"Syntax files");
    digits(146,8,count,3,WHITE);
    for(int i=0;i<LIST_ROWS && list_top+i<count;i++) {
        int y=26+18*i,r=list_top+i;
        if(selected==r) box(8,y,180,18,0x3333b0);
        for(int j=0;j<256;j++) {
            U32 color=book[j]&0xffffff;
            if(color!=0x8080ff) pixels[(y+1+j/16)*W+13+j%16]=color;
        }
        slice(34,y+1,files[r],clamp(length(files[r]),18),WHITE);
    }
    button(8,230,87,"Load F4",0);
    button(101,230,87,"Save F2",1);
    button(8,260,180,"Build SYN   F9",0);
    draw_text(10,299,INK,"F5   Refresh list");
    draw_text(10,319,INK,"Tab  Change focus");
    draw_text(10,339,INK,"Ctrl+F   Find  F3");
    box(8,360,180,22,focus==FIND?BLUE:0x999999);
    box(9,361,178,20,WHITE);
    draw_text(12,363,INK,query);
    if(focus==FIND) box(12+8*length(query),363,1,16,INK);
    button(8,392,180,"Map selected   F6",0);
    draw_text(198,9,INK,"Input");
    draw_text(198,35,INK,"Output");
    box(256,6,480,22,WHITE);
    box(256,32,480,22,focus==OUTPUT?BLUE:0x999999);
    box(257,33,478,20,WHITE);
    int n=length(input);
    draw_text(261,9,INK,input+clamp(n-58,n));
    n=length(output);
    if(path_first>path_pos) path_first=path_pos;
    if(path_pos-path_first>=58) path_first=path_pos-57;
    if(focus==OUTPUT && path_selected) box(260,35,468,16,BLUE);
    slice(261,35,output+path_first,clamp(n-path_first,58),focus==OUTPUT&&path_selected?WHITE:INK);
    if(focus==OUTPUT && !path_selected) box(261+(path_pos-path_first)*8,35,1,16,INK);
    box(194,60,542,366,BLUE);
    draw_text(201,62,WHITE,"Row         Col         Lines");
    digits(236,62,row+1,5,WHITE);
    digits(334,62,doc.pos-line[row]+1,7,WHITE);
    digits(446,62,rows,5,WHITE);
    if(doc.dirty) draw_text(645,62,0xffff00,"Modified");
    box(244,80,480,336,0);
    int a=first(),b=last();
    for(int i=0;i<ROWS && top+i<rows;i++) {
        int y=80+16*i,r=top+i,end=end_of(r),start=line[r]+left;
        if(r==row) box(194,y,50,16,0x005585);
        digits(200,y,r+1,5,WHITE);
        if(end>=start) {
            int lo=clamp(a-start,COLS),hi=clamp(b-start,clamp(end-start,COLS));
            if(hi>lo) box(244+lo*8,y,(hi-lo)*8,16,0x37568c);
            slice(244,y,doc.data+start,clamp(end-start,COLS),0x00ffff);
            int col=doc.pos-start;
            if(r==row && focus==EDIT && col>=0 && col<COLS) box(244+8*col,y,1,16,0xffff00);
        }
    }
    int v=clamp(rows-ROWS,LINES),h=widest();
    box(725,80+(v?clamp(top,v)*316/v:0),10,v?20:336,WHITE);
    box(244+(h?clamp(left,h)*448/h:0),417,h?32:480,8,WHITE);
    if(mapping) {
        box(92,100,560,224,INK);
        box(94,102,556,220,BACK);
        box(94,102,556,26,BLUE);
        draw_text(108,107,WHITE,"T_Edit file extension mapping");
        draw_text(108,140,INK,"Selected syntax in INFO");
        slice(108,160,map_name,clamp(length(map_name),65),INK);
        if(mapping==1) {
            draw_text(108,191,INK,"Extension without the dot");
            box(108,213,274,22,WHITE);
            draw_text(113,216,INK,extension_text);
            box(113+8*length(extension_text),216,1,16,INK);
        } else {
            draw_text(108,191,INK,map_details);
            draw_text(108,215,INK,old_name[0]?"Current syntax":"Unused slot");
            if(old_name[0]) slice(108,235,old_name,clamp(length(old_name),65),INK);
        }
        button(108,279,180,mapping==1?"Review   Enter":"Save     Enter",mapping==2);
        button(456,279,180,"Cancel   Esc",0);
    }
    draw_text(10,431,INK,message);
    present(W,H);
}
static void click(int x,int y) {
    if(confirm) return;
    if(mapping) {
        if(y>=279 && y<303) {
            if(x>=108 && x<288) map_action(1);
            if(x>=456 && x<636) map_action(0);
        }
        return;
    }
    path_selected=0;
    if(x>=8 && x<188) {
        if(y>=26 && y<224) {
            int r=list_top+(y-26)/18;
            if(r<count) {move_list(r);focus=LIST;}
        } else if(y>=230 && y<254) {
            if(x<95) load_selected();
            if(x>=101) write_source(0);
        } else if(y>=260 && y<284) write_source(1);
        else if(y>=360 && y<382) focus=FIND;
        else if(y>=392 && y<416) start_map();
    } else if(x>=256 && x<736 && y>=32 && y<54) {
        focus=OUTPUT;
        path_pos=clamp(path_first+(x-257)/8,length(output));
    } else if(x>=194 && x<736 && y>=80 && y<416) {
        focus=EDIT;
        if(x>=724) top=(y-80)*clamp(rows-ROWS,LINES)/335;
        else {
            int r=top+(y-80)/16;
            doc.pos=doc.anchor=position_at(r,x<244?0:left+(x-244)/8);
            reveal();
        }
    } else if(x>=244 && x<724 && y>=416 && y<426) {
        focus=EDIT;left=(x-244)*widest()/479;
    }
}
void editor_main(const char *arg) {
    long heap=OS(13,57,3*SOURCE_MAX+2*SYN_MAX+4*(LINES+1),0,0);
    if(heap<=0) return;
    doc.data=(char *)heap;
    previous.data=doc.data+SOURCE_MAX;
    workspace=previous.data+SOURCE_MAX;
    packed=(Byte *)workspace+SOURCE_MAX;
    plain=packed+SYN_MAX;
    line=(int *)(plain+SYN_MAX);
    line[0]=0;
    index_lines();
    scan();
    copy(output,DIR "CUSTOM.ASM");path_pos=length(output);
    message="Select a SYN file and press Enter";
    if(arg && *arg) {
        int n=length(arg);
        if(n>=2 && arg[0]=='"' && arg[n-1]=='"') {arg++;n-=2;}
        if(n>0 && n<(int)sizeof candidate) {
            memcpy(candidate,arg,n);candidate[n]=0;
            open_source(candidate);
        }
    }
    for(;;) {
        draw();
        long ev=OS(15,1|2|8|16|2048,-1,0,0);
        if(ev<0) return;
        if(ev&16) {
            if(mapping) map_action(0);
            else if(close_editor()) return;
        }
        if((ev&1) && keypress(syntax_key())) return;
        if(ev&2) {
            int pos=click_event();
            if(pos>=0) click(pos&65535,pos>>16);
        }
        if(ev&8) {
            long steps=OS(13,50,0,0,0);
            if(!confirm && !mapping && steps) {
                int delta=steps>0?-1:1;
                if(focus==LIST) move_list(selected+delta);
                else top=clamp(top+3*delta,rows-ROWS);
            }
        }
    }
}
