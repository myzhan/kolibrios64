#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include "backend.h"
#include <string.h>

static unsigned icons[75*18*18],big[131*32*32];
static int fail_write,fail_read,dark;
static char saved[65537]="[WebView]\nRelay=keep\n[Eolite]\nUnknown=yes\n[Other]\nWinX=99\n";
static const char *system_ini="[system]\nfont smoothing=on\n";
static int pos=100|(54<<16);

static unsigned char devices[16*18*17*3],font_data[256*9];
static char tool[96],argument[4096];
static long tick;
static unsigned char assets[246*34+14*13*3*3+190*268];
static unsigned long heap[8*1024*1024/8],clipboard[FT_CAP/8];
static unsigned listed,opens,launches,clip_op;
static int idle_rows=3, fail_listing;
static Dirent entries[]={
    {.name="subfolder",.attr=16},
    {.name="alpha.txt",.size=124},
    {.name="beta.bin",.size=10},
};
static unsigned long slot_data[FT_CAP/8],revision;
static unsigned clip_bytes,mutations,operation,worker_screen[550*192];
static int cancel_worker,changed_source,fail_spawn,changed_target,change_during_prompt;
static int conflict_attr,existing_new;
static const unsigned char *answers;
static char mutated[4096],destination[4096];
const unsigned char *eolite_assets(void) {return assets;}

// A second, nested directory fixture for merging existing folders.
static int merge_fixture,merge_open,merge_cursor[8],merge_closed[8];
static const char *const folders[]={"/","/src/","/dst/","/src/tree","/src/tree/sub","/src/tree/drop"};
static Dirent tree[][5]={
    {{.name="src",.attr=16,.raw_name="SRC        "},{.name="dst",.attr=16}},
    {{.name="tree",.attr=16,.raw_name="TREE~1     "}},
    {{.name="tree",.attr=16}},
    {{.name="sub",.attr=16},{.name="drop",.attr=16},{.name="lock.txt",.attr=1}},
    {{.name="alpha.txt",.size=124},{.name="beta.bin",.size=10}},
    {{.name="beta.bin",.size=10}},
};
static int merge_operation;
static long merge_open_dir(const char *name) {
    if (!strncmp(name,"0:/",3)) name+=2;
    for (int i=0;i<6;i++) if (!strcmp(folders[i],name)) {
        assert(!merge_closed[i]);
        merge_cursor[i]=0;
        merge_open++;merge_closed[i]=1;
        return i+20;
    }
    return -3;
}
static long merge_read_dir(int fd,Dirent *out,int capacity) {
    int i=fd-20;
    assert(i>=0 && i<6 && merge_closed[i] && capacity>=sizeof *out);
    Dirent *e=&tree[i][merge_cursor[i]++];
    if (!*e->name) return 0;
    memcpy(out,e,sizeof *e);
    return sizeof *e;
}

static unsigned saved_attr=33;
static int link_entry;
long native_call(long n,long a,long b,long c,long d) {
    if (n==SYS_MUTATE && a==19) return link_entry?1:-3;
    if (n==SYS_MUTATE && (a==12 || a==13)) {
        unsigned *record=(unsigned *)c;
        if (a==13) {
            record[0]=saved_attr;
            record[1]=((44u<<9|2<<5|29)<<16)|(23<<11|59<<5|29);
            record[2]=(199u<<16)|(45u<<9|3<<5|1);
            record[3]=0;
            return 0;
        }
        assert(d==1);
        if (fail_write) return -1;
        saved_attr=record[0];
        return 0;
    }
    if (n==SYS_PROCESS && a==26) {
        if (fail_spawn) return -1;
        copy_text(tool,sizeof tool,(char *)b);
        copy_text(argument,sizeof argument,(char *)c);
        return 1;
    }
    if (n==SYS_MUTATE && a==0) {
        if (fail_write) return -1;
        assert(!strcmp((char *)b,config_path) && d<sizeof saved);
        saved[d]=0;
        memcpy(saved,(void *)c,d);
        return 0;
    }
    if (n==SYS_SYSTEM && a==40) return pos;
    if (n==SYS_SYSTEM && a==120 && dark) {
        unsigned values[10]={0,0,0,0,0,0x101010,0x204060,0xffff00,0xffffff,0x334455};
        assert(c==sizeof values);
        memcpy((void *)b,values,c);
        return c;
    }
    if (n==SYS_SYSTEM && a==57 && b==sizeof worker_screen) return (long)worker_screen;
    if (n==SYS_SYSTEM && a==57) {assert(b<=sizeof heap);return (long)heap;}
    if (merge_fixture && n==SYS_OPEN) return merge_open_dir((const char *)a);
    if (merge_fixture && n==SYS_CLOSE) {
        assert(a>=20 && a<26 && merge_closed[a-20]);
        merge_closed[a-20]=0;merge_open--;
        return 0;
    }
    if (merge_fixture && n==SYS_SYSTEM && a==105) return merge_read_dir(b,(Dirent *)c,d);
    if (n==SYS_OPEN) {listed=0;opens++;return 3;}
    if (n==SYS_SYSTEM && a==105) {
        if (listed++) return 0;
        if (fail_listing) return -3;
        assert(b==3 && d>=sizeof entries);
        memcpy((void *)c,entries,idle_rows*sizeof(Dirent));
        return idle_rows*sizeof(Dirent);
    }
    if (n==SYS_WAIT && a==19 && b==-1) {
        assert(answers && *answers);
        return 1;
    }
    if (n==SYS_WAIT) return a==19?(cancel_worker?16:0):-1;
    return 0;
}
long load_bounded(const char *name,void *dest,long capacity) {
    if (!strcmp(name,"/SYS/FONTS/TAHOMA.KF")) {
        FILE *fp=fopen("../fb2read/tahoma.kf","rb");
        assert(fp);
        int n=fread(dest,1,capacity,fp);
        fclose(fp);
        return n;
    }
    int app=!strcmp(name,config_path);
    if (app && fail_read) return -10;
    const char *src=app?saved:system_ini;
    assert(capacity>=strlen(src));
    memcpy(dest,src,strlen(src));
    return strlen(src);
}
// Small fixture for the common assembly INI API. QEMU exercises its real parser.
char *ini_position(char *data,const char *section,const char *key,int size) {
    char name[64];
    snprintf(name,sizeof name,"[%s]",section);
    for (char *p=data;p<data+size;p++) if (data+size-p>=strlen(name) && !memcmp(p,name,strlen(name))) {
        while (p<data+size) {
            while (p<data+size && *p!='\n') p++;
            if (p==data+size || ++p==data+size || *p=='[') return NULL;
            if (data+size-p>strlen(key) && !memcmp(p,key,strlen(key)) && p[strlen(key)]=='=')
                return p+strlen(key)+1;
        }
    }
    return NULL;
}
int get_setting(const char *sec,const char *key,char *data,int n,char *out,int cap) {
    char *p=ini_position(data,sec,key,n);
    if (!p) return 0;
    char *start=p;
    while (p<data+n && *p!='\n') p++;
    if (p-start>=cap) return 0;
    memcpy(out,start,p-start);out[p-start]=0;
    return 1;
}
int ini_store(char *data,const char *sec,const char *key,int n,const char *value,int cap) {
    char *p=ini_position(data,sec,key,n);
    char line[100];
    if (p) {
        char *end=memchr(p,'\n',data+n-p);
        assert(end);
        size_t bytes=strlen(value);
        assert(n+bytes<cap);
        memmove(p+bytes,end,data+n-end);
        memcpy(p,value,bytes);
        return n+bytes-(end-p);
    }
    char *at=ini_position(data,sec,"Unknown",n);
    assert(at);
    at=memchr(at,'\n',data+n-at)+1;
    int len=snprintf(line,sizeof line,"%s=%s\n",key,value);
    assert(len+n<=cap);
    memmove(at+len,at,data+n-at);
    memcpy(at,line,len);
    return n+len;
}
const unsigned char *kfm2_devices(void){return devices;}
const unsigned *kfm2_icons(void){return icons;}
const unsigned *kfm2_large_icons(void){return big;}
const unsigned char *glyphs(void){return font_data;}
const unsigned char *text_cjk_glyph(unsigned n){return 0;}
const unsigned char *compact_unicode_glyph(unsigned n){return 0;}
long clock_ticks(void){return tick+=100;}
long kfm_open(const char *path){launches++;return 1;}
static char conflict_path[FT_PATH];
void kfm_text(int x,int y,unsigned c,const char *s){
    assert(x>=0 && y>=0 && x<WIDTH && y<HEIGHT);
    if(frame==worker_screen && x==18 && y==44) copy_text(conflict_path,sizeof conflict_path,s);
}
static char copied_path[PATH_LIMIT];
static int reject_copy;
long text_clip_push(const char *p,unsigned long n){
    if(reject_copy) return -1;
    assert(n<sizeof copied_path);
    memcpy(copied_path,p,n);
    copied_path[n]=0;
    return n;
}
long text_clip_read(void *p,unsigned long n){return -1;}
long kfm_mutate(unsigned a,const char *b,const char *c,unsigned long d) {
    assert(d==media_generation && b);
    if (merge_fixture) {
        if (a==REMOVE_EMPTY) {
            assert(merge_operation==MOVE && !strcmp(b,"/src/tree/drop") && !c);
        } else {
            assert(a==merge_operation && strstr(b,"/beta.bin") && c && !strncmp(c,"/dst/tree/",10));
        }
    }
    mutations++;operation=a;
    copy_text(mutated,sizeof mutated,b);
    copy_text(destination,sizeof destination,c?c:"");
    return 0;
}
long kfm_stream(unsigned a,const void *b,unsigned long c,unsigned long d){abort();}
long kfm_move_stream(const char *a,unsigned long b,long c,unsigned long d){abort();}
long ft_workspace(unsigned n){assert(n==FT_CAP);return (long)clipboard;}
long ft_push(void *a,unsigned n) {
    assert(n<=sizeof slot_data);
    memcpy(slot_data,a,n);
    clip_op=((TransferHeader *)a)->op;
    clip_bytes=n;revision++;
    return 0;
}
long ft_read(void *a,unsigned b,unsigned long *c) {
    if (!clip_bytes || clip_bytes>b) return -1;
    memcpy(a,slot_data,clip_bytes);*c=revision;
    return clip_bytes;
}
unsigned long ft_revision(void){return revision;}
long ft_pop_at(unsigned long n){
    if (n!=revision) return -1;
    revision++;clip_bytes=clip_op=0;
    return 0;
}
long ft_stat(const char *p,unsigned long *n) {
    if (!strcmp(p,"/missing") || !strncmp(p,"/dest/",6) || (!existing_new && strstr(p,"/NEW_"))) return -3;
    memset(n,0,8*sizeof *n);
    if (merge_fixture) {
        if (strstr(p,"lock.txt")) {
            if (!strncmp(p,"/dst/",5)) return 0;
            n[1]=1;return 0;
        }
        if (!strncmp(p,"/dst/tree/",10) && strstr(p,"/beta.bin")) return -3;
    }
    if (!strncmp(p,"/other/",7)) {n[0]=456+changed_target;n[1]=conflict_attr;return 0;}
    if (strstr(p,"alpha.txt")) n[0]=124+changed_source;
    else if (strstr(p,"beta.bin")) n[0]=10;
    else n[1]=DIRECTORY;
    return 0;
}
long ft_mutate(unsigned a,const char *b,const char *c,unsigned long d){abort();}
unsigned long kfm_key_event(void){return 0;}
unsigned long text_key_event(void) {
    assert(answers && *answers);
    if (change_during_prompt==1) changed_source=1;
    if (change_during_prompt==2) changed_target=1;
    if (change_during_prompt==3) revision++;
    return (unsigned long)*answers++<<32;
}
unsigned kfm_media(unsigned long *a){*a=7;return 3;}
static unsigned mouse_mods;
unsigned kfm_modifiers(void){return mouse_mods;}
unsigned long nav_pointer(void){return 0;}
int kfm_scroll(unsigned *p){return 0;}
int kfm_hscroll(unsigned *p){return 0;}
void present(int x,int y){}
static void asset(const char *name,void *dst,unsigned bytes) {
    FILE *f=fopen(name,"rb");
    assert(f && fread(dst,1,bytes,f)==bytes && fgetc(f)==EOF);
    fclose(f);
}
static void key(unsigned raw,unsigned mods) {
    assert(!eolite_key(raw,0,mods));
    paint();
    assert(active==0);
}
static void click(int x,int y) {
    assert(!eolite_click(x|(y<<16)));
    paint();
    assert(active==0);
}
// A worker has its own BSS and window, but sees the global clipboard.
static void worker(const char *command) {
    Pane *parent=panes;panes=0;
    unsigned *screen=frame;
    int w=WIDTH,h=HEIGHT;
    dialog=BROWSE;
    memset(&batch,0,sizeof batch);
    assert(worker_command(command));
    panes=parent;
    frame=screen;client_width=w;client_height=h;
    deleting=0;dialog=BROWSE;
}
static void answer(const char *command,const char *keys) {
    answers=(const unsigned char *)keys;
    worker(command);
    assert(!*answers);
    answers=0;
}
static void named_job(int moving,const char *target,const char *name) {
    assert(ft_begin("/sys",moving?FT_MOVE_AS:FT_COPY_AS,media_generation));
    assert(!ft_add("alpha.txt",124,0,0));
    unsigned n=strlen(name)+1;
    memcpy((char*)transfer+ft_used,name,n);
    ft_used+=n;
    assert(!ft_push(transfer,ft_used));
    snprintf(argument,sizeof argument,"-v%d@%lu %s",moving,revision,target);
}
static void check_named(void) {
    unsigned before=mutations;
    named_job(0,"/dest","自定义 name.txt");
    assert(ft_snapshot(media_generation)); // private entries cannot be pasted
    worker("-v0 /dest");assert(clip_bytes);
    worker(argument);
    assert(operation==COPY && !strcmp(destination,"/dest/自定义 name.txt") && !clip_bytes);
    named_job(1,"/sys","beta.bin");
    answer(argument,"\x13");
    assert(operation==MOVE_REPLACE && !strcmp(destination,"/sys/beta.bin") && !clip_bytes);
    assert(mutations==before+2);
    named_job(1,"/sys","ALPHA.TXT");worker(argument);
    named_job(0,"0:/sys","alpha.txt");worker(argument);
    named_job(0,"/other","name.txt");answer(argument,"\x01");
    assert(conflict_cancelled && !clip_bytes);
    named_job(1,"/other","name.txt");answer(argument,"\x1f");assert(!clip_bytes);
    named_job(1,"/dest","out.txt");cancel_worker=1;worker(argument);cancel_worker=0;
    assert(!clip_bytes);
    named_job(0,"/dest","../bad");worker(argument);
    named_job(0,"/dest","valid");--clip_bytes;worker(argument);
    named_job(0,"/dest","valid");++clip_bytes;worker(argument);
    named_job(0,"/dest","valid");((TransferHeader*)slot_data)->count=2;worker(argument);
    named_job(0,"/dest","valid");++revision;worker(argument);
    assert(clip_bytes && mutations==before+2);
    named_job(1,"/other","locked.txt");conflict_attr=1;
    answer(argument,"\x13\x1f");conflict_attr=0;
    assert(!clip_bytes && mutations==before+2);
}
static void conflicts(void) {
    unsigned before=mutations;
    key(0x2e,CTRL);
    answer("-v0 /other","\x01");
    answer("-v0 /other","\x1f");
    for (int i=1;i<=3;i++) {
        change_during_prompt=i;
        answer("-v0 /other","\x13");
        changed_source=changed_target=change_during_prompt=0;
    }
    conflict_attr=1;
    answer("-v0 /other","\x13\x1f");
    conflict_attr=DIRECTORY;
    answer("-v0 /other","\x13\x1f");
    conflict_attr=0;
    assert(before==mutations && clip_bytes);
    answer("-v0 /other","\x13");
    assert(mutations==before+1 && operation==COPY_REPLACE);
    key(0x2d,CTRL);
    answer("-v1 /other","\x1f");
    assert(mutations==before+1 && clip_bytes);
    answer("-v1 /other","\x13");
    assert(mutations==before+2 && operation==MOVE_REPLACE && !clip_bytes);
    // A checkbox applies the chosen action to subsequent conflicts only.
    assert(ft_begin("/sys",FT_COPY,media_generation));
    assert(!ft_add("alpha.txt",124,0,0) && !ft_add("beta.bin",10,0,0));
    ft_publish();
    answer("-v0 /other","\x39\x1f");
    assert(skipped==2 && mutations==before+2);
    answer("-v0 /other","\x39\x13");
    assert(mutations==before+4 && operation==COPY_REPLACE && !strcmp(mutated,"/sys/beta.bin"));
    // NEW_alpha.txt is itself selected. Replacing it would destroy the
    // source of the next operation. A folder cannot be its own descendant.
    existing_new=1;
    assert(ft_begin("/sys",FT_COPY,media_generation));
    assert(!ft_add("alpha.txt",124,0,0) && !ft_add("NEW_alpha.txt",124,0,0));
    ft_publish();
    answer("-v0 /sys","\x13\x1f\x1f");
    assert(skipped==2 && mutations==before+4);
    existing_new=0;
    assert(ft_begin("/sys",FT_COPY,media_generation));
    assert(!ft_add("subfolder",0,0,DIRECTORY));
    ft_publish();
    worker("-v0 0:/sys/SUBFOLDER/subdirectory");
    assert(mutations==before+4 && batch.reason && strstr(batch.reason,"itself"));
}
static void check_merges(void) {
    merge_fixture=1;
    copy_text(source_path,PATH_LIMIT,"/src/tree");
    copy_text(dest_path,PATH_LIMIT,"0:/src/TREE~1");
    // Qualified and unqualified spellings resolve to the same directory.
    assert(!separate_folders() && !merge_open);
    for (int mode=0;mode<2;mode++) {
        unsigned before=mutations;
        merge_operation=mode?MOVE:COPY;
        assert(ft_begin("/src",mode?FT_MOVE:FT_COPY,media_generation));
        assert(!ft_add("tree",0,0,DIRECTORY));
        ft_publish();
        answer(mode?"-v1 /dst":"-v0 /dst","\x39\x1f");
        assert(!batch.reason && mutations==before+2+mode && merge_open==0);
        assert(!info.depth && !batch.handle && !batch.tree);
        assert(mode?!clip_bytes:clip_bytes);
    }
    assert(ft_begin("/src",FT_MOVE,media_generation));
    assert(!ft_add("tree",0,0,DIRECTORY));
    ft_publish();
    unsigned before=mutations;
    answer("-v1 /dst","\x01");
    assert(conflict_cancelled && !info.depth && !merge_open && mutations==before && clip_bytes);
    merge_fixture=0;
}
static void check_progress(void) {
    unsigned *old=frame;
    int w=WIDTH,h=HEIGHT;
    client_width=550;client_height=192;frame=worker_screen;
    assert(!progress_width(5,0) && progress_width(8,4)==512);
    assert(progress_width(1ul<<63,~0ul)==256);
    batch.count=2;batch.cursor=1;batch.at=~0u;
    batch.op=COPY_ITEMS;
    draw_operation(0,0,0); // a first-pass offset must never be dereferenced
    assert(frame[90*550+274]==0x00ff00 && frame[90*550+275]==0xffffff);
    assert(frame[154*550+429]==SELECTED);
    batch.op=DELETE_ITEMS;
    draw_operation(0,0,0);
    assert(frame[90*550+19]==0xf17a65);
    batch.applying=1;batch.op=MOVE_ITEMS;batch.handle=1;batch.copied=1024;
    draw_operation("/src/child",2,4096);
    assert(frame[110*550+146]==0x00ff00 && frame[110*550+147]==BACK);
    memset(&batch,0,sizeof batch);
    strcpy(ft_target,"/dest/long-directory-name/another-directory-name/very-long-subdirectory/文件.txt");
    answers=(const unsigned char *)"\x1f";
    assert(conflict_dialog(0)==SKIP_CONFLICT && !*answers);
    assert(strstr(conflict_path,"/dest/...") && strstr(conflict_path,"/文件.txt"));
    answers=0;
    frame=old;client_width=w;client_height=h;
}
static void check_background(void) {
    check_progress();
    assert(!strcmp(current()->name,"alpha.txt"));
    key(0x2e,CTRL);
    worker("-d /sys/alpha.txt");
    worker("-v1 /dest");
    worker("-v0 /missing");
    worker("-v2 /dest");
    worker("-v0 /dest/../other");
    worker("-v0@18446744073709551616 /dest");
    assert(!mutations && clip_bytes);
    cancel_worker=1;worker("-v0 /dest");cancel_worker=0;
    changed_source=1;worker("-v0 /dest");changed_source=0;
    assert(!mutations && clip_bytes);
    worker("-v0 /dest");
    assert(mutations==1 && operation==COPY && !strcmp(destination,"/dest/alpha.txt") && clip_bytes);
    worker("-v /sys");
    assert(mutations==2 && !strcmp(destination,"/sys/NEW_alpha.txt"));
    key(0x2d,CTRL);
    worker("-v1 /dest");
    assert(mutations==3 && operation==MOVE && !clip_bytes);
    key(0x42,0);assert(dialog==DELETE_ITEMS);key(1,0);
    assert(!clip_bytes && !worker_pid);
    fail_spawn=1;key(0x42,0);key(0x1c,0);fail_spawn=0;
    assert(!clip_bytes && !worker_pid && status);
    key(0x42,0);key(0x1c,0);
    assert(worker_pid && clip_op==FT_DELETE && !strncmp(argument,"-d@",3));
    revision++;worker(argument);
    assert(mutations==3 && clip_bytes);
    worker("-d /sys/beta.bin");
    assert(mutations==3);
    assert(check_worker());
    open_argument("/sys/alpha.txt");
    key(0x39,0);key(0x150,0);key(0x39,0);
    key(0x42,0);key(0x1c,0);
    assert(strstr(argument," /sys/alpha.txt"));
    worker(argument);
    assert(mutations==5 && operation==DELETE_FILE && !strcmp(mutated,"/sys/beta.bin") && !clip_bytes);
    assert(check_worker());
    open_argument("/sys/alpha.txt");
    key(0x2e,CTRL);
    open_argument("/dest");
    key(0x2f,CTRL);
    assert(dialog==PROGRESS);
    advance_batch();assert(dialog==PASTE_ITEMS);
    key(0x1c,0);assert(worker_pid && !strncmp(argument,"-v0@",4));
    worker(argument);assert(mutations==6 && operation==COPY);
    assert(check_worker());
    open_argument("/sys/alpha.txt");
}
int main(void) {
    char shown[64];
    path_show_format(shown,sizeof shown,"/sys/中/ф",10,0,name_cells);
    assert(!strcmp(shown,"/sys/中/ф"));
    path_show_format(shown,sizeof shown,"/sys/目录/abcdefgh/文件.txt",17,0,name_cells);
    assert(!strcmp(shown,"/sys/.../文件.txt"));
    path_show_format(shown,sizeof shown,"/sys/目录/abcdefgh/文件.txt",15,0,name_cells);
    assert(!strcmp(shown,"/sys/...件.txt"));
    asset("../kfm2/dev.raw",devices,sizeof devices);
    asset("../../kernel/desktop/assets/classic-menu.bgrx",icons,sizeof icons);
    asset("../../kernel/desktop/assets/classic-font.raw",font_data,sizeof font_data);
    asset("../../kernel/desktop/assets/dock-icons.bgra",big,sizeof big);
    asset("toolbar.raw",assets,246*34);
    asset("actions.raw",assets+246*34,14*13*3*3);
    asset("blue_hl8.raw",assets+246*34+14*13*3*3,190*268);
    cmm_entry("");
    assert(WIDTH==550 && HEIGHT==517 && LIST_TOP==57 && ROW_HEIGHT==19);
    assert(device_count==4 && !strcmp(panes->path,"/sys"));
    assert(visit_count==1 && current()->parent);
    key(0x0f,0);
    key(0x150,0);
    key(0x1c,CTRL);
    assert(!strcmp(tool,"/PROGRAMS/EOLITE.BIN") && !strcmp(argument,"/sys/subfolder"));
    assert(!strcmp(panes->path,"/sys") && visit_count==1);
    key(0x1c,0);
    assert(!strcmp(panes->path,"/sys/subfolder"));
    click(16,12);
    assert(!strcmp(panes->path,"/sys") && !strcmp(current()->name,"subfolder"));
    click(53,12);
    assert(!strcmp(panes->path,"/sys/subfolder"));
    click(93,12);
    assert(!strcmp(panes->path,"/sys") && !strcmp(current()->name,"subfolder"));
    key(0x14b,ALT);
    assert(!strcmp(panes->path,"/sys/subfolder"));
    assert(!middle_gesture(280|(250<<16),1028));
    assert(!middle_gesture(430|(250<<16),4));
    assert(middle_gesture(431|(250<<16),4)); paint();
    assert(!strcmp(panes->path,"/sys"));
    assert(!middle_gesture(252|(250<<16),4)); // one gesture per hold
    assert(!middle_gesture(440|(250<<16),1028));
    assert(middle_gesture(289|(250<<16),0)); paint();
    assert(!strcmp(panes->path,"/sys/subfolder"));
    assert(!middle_gesture(300|(260<<16),1028));
    assert(!middle_gesture(296|(160<<16),4));
    assert(middle_gesture(296|(159<<16),4)); paint();
    assert(!strcmp(panes->path,"/sys"));
    assert(!middle_gesture(320|(260<<16),1028));
    assert(!middle_gesture(-1,4) && !middle_down);
    unsigned probes=opens;
    assert(!idle_refresh(1) && !idle_refresh(0) && opens==probes);
    assert(!idle_refresh(0) && opens==probes+1 && !idle_pending());
    fail_listing=1;tick+=150;assert(!idle_refresh(0) && panes->count==4);
    fail_listing=0;
    // Same count, same file size, new case and new file. Keep the marked
    // selection on the other entry, even when a size change reorders it.
    panes->selected=2;
    sort_pane(panes,BY_SIZE);
    assert(!strcmp(current()->name,"alpha.txt") && panes->selected==3);
    current()->marked=1;
    strcpy(entries[2].name,"BETA.bin");
    tick+=150;assert(idle_refresh(0) && !strcmp(panes->items[2].name,"BETA.bin"));
    strcpy(entries[2].name,"replacement.dat");
    tick+=150;assert(idle_refresh(0) && !strcmp(panes->items[2].name,"replacement.dat"));
    entries[1].size=4;
    tick+=150;assert(idle_refresh(0) && panes->selected==2 && current()->marked);
    assert(!strcmp(current()->name,"alpha.txt") && current()->bytes==4);
    entries[1].modified=77;
    tick+=150;assert(idle_refresh(0) && current()->modified==77);
    entries[1].attr=1;
    tick+=150;assert(idle_refresh(0) && current()->attributes==1);
    tick+=150;assert(!idle_refresh(0) && current()->marked);
    entries[1]=(Dirent){.name="alpha.txt",.size=124};
    entries[2]=(Dirent){.name="beta.bin",.size=10};
    panes->selected=1;
    sort_pane(panes,BY_NAME);
    idle_rows=2;
    tick+=150;assert(idle_refresh(0) && panes->count==3 && !strcmp(current()->name,"subfolder"));
    idle_rows=3;key(0x1c,0);
    assert(!strcmp(panes->path,"/sys/subfolder"));
    click(255,17);
    assert(dialog==ADDRESS);
    for (const char *p="/sys/alpha.txt";*p;p++) assert(!eolite_key(0x1e,*p,0));
    key(0x1c,0);
    assert(!strcmp(current()->name,"alpha.txt") && !strcmp(panes->path,"/sys"));
    key(0x1c,CTRL);
    assert(!strcmp(tool,"/PROGRAMS/FILES.BIN") && !strcmp(argument,"~/sys/alpha.txt"));
    const char *oldname=current()->name;
    current()->name="A.JpEg";
    key(0x15d,0);
    assert(dialog==FILE_MENU && menu_rows==EXIF_ROW+1);
    key(0x148,0); key(0x1c,0);
    assert(!strcmp(tool,"/PROGRAMS/EXIF.BIN") && !strcmp(argument,"/sys/A.JpEg"));
    current()->name="a.jpe"; assert(jpeg_selected());
    current()->directory=1; assert(!jpeg_selected()); current()->directory=0;
    current()->name="a.jpeg.tmp"; assert(!jpeg_selected());
    current()->name=oldname;
    key(0x15d,0);assert(menu_rows==EXIF_ROW);key(1,0);
    assert(panes->selected==2 && panes->count==4);
    key(0x3b,0);
    assert(dialog==FILE_INFO && !attrs.mask);
    property_timestamp(shown,property_record[1]>>16,property_record[1]&65535,property_record[2]>>16,0);
    assert(!strcmp(shown,"2024-02-29 23:59:59.99"));
    property_timestamp(shown,property_record[2]&65535,0,0,1);
    assert(!strcmp(shown,"2025-03-01"));
    property_timestamp(shown,120u<<9|2<<5|29,0,0,0);
    assert(!strcmp(shown,"N/A")); // 2100 is not a leap year.
    property_timestamp(shown,0,0,0,1);
    assert(!strcmp(shown,"N/A"));
    key(0x31,0);
    assert(!strcmp(copied_path,"alpha.txt"));
    key(0x2e,0);
    assert(!strcmp(copied_path,"/sys/alpha.txt") && !strcmp(property_copy_notice,"Copied"));
    reject_copy=1;
    click(dialog_x()+325,dialog_y()+15);
    assert(!strcmp(property_copy_notice,"Copy failed") && !attrs.mask);
    reject_copy=0;
    key(0x23,0);
    assert(attrs.mask==2 && attributes_write("/sys/alpha.txt",0) && saved_attr==35);
    assert(!attributes_write("/sys/alpha.txt",DIRECTORY));
    key(0x1f,0);
    assert(!attributes_write("/sys/alpha.txt",ATTR_SYMLINK));
    saved_attr|=ATTR_SYMLINK;
    assert(!attributes_write("/sys/alpha.txt",0));
    saved_attr&=~ATTR_SYMLINK;
    link_entry=1;assert(!attributes_write("/sys/alpha.txt",0));link_entry=0;
    fail_write=1;assert(!attributes_write("/sys/alpha.txt",0));fail_write=0;
    assert(saved_attr==35);
    key(1,0);
    assert(dialog==BROWSE);
    mouse_mods=CTRL;click(401,LIST_TOP+3*ROW_HEIGHT+2);mouse_mods=0;
    assert(marked_count(panes)==2 && current()->marked && !last_click);
    key(0x3b,0);
    assert(info.marked==2 && !property_copy_notice && !property_record[1]);
    key(0x31,0);
    assert(!property_copy_notice);
    click(dialog_x()+325,dialog_y()+15);
    assert(!strcmp(copied_path,panes->path));
    key(1,0);
    eolite_context(391|((LIST_TOP+2*ROW_HEIGHT+2)<<16));
    assert(dialog==FILE_MENU && !paste_only && marked_count(panes)==2);
    for(int i=0;i<3;i++) key(0x150,0);
    key(0x1c,0);
    assert(dialog==BROWSE && clip_op==FT_COPY && ((TransferHeader*)slot_data)->count==2);
    eolite_context(391|((LIST_TOP+ROW_HEIGHT+2)<<16));
    assert(dialog==FILE_MENU && !marked_count(panes));key(1,0);
    mouse_mods=SHIFT;click(401,LIST_TOP+3*ROW_HEIGHT+2);
    assert(marked_count(panes)==2 && !current()->marked);
    click(401,LIST_TOP+ROW_HEIGHT+2);mouse_mods=0;
    assert(!marked_count(panes) && !launches);
    eolite_context(391|((LIST_TOP+6*ROW_HEIGHT+2)<<16));
    assert(dialog==FILE_MENU && paste_only && menu_rows==1);paint();key(1,0);
    key(0x147,0);key(0x15d,0);assert(paste_only && menu_rows==1);key(1,0);
    key(0x150,0);key(0x150,0);
    check_background();
    check_named();
    conflicts();
    check_merges();
    click(145,12);assert(clip_op==FT_MOVE);
    click(179,12);assert(clip_op==FT_COPY);
    key(0x39,0);key(0x1c,SHIFT);assert(launches==1);
    unsigned before=opens;
    key(0x3f,0);assert(opens==before+1 && !marked_count(panes));
    key(0x40,0);assert(dialog==BROWSE);
    key(0x3d,0);assert(!strcmp(tool,"/PROGRAMS/HEED.BIN"));
    key(0x3e,0);assert(!strcmp(tool,"/PROGRAMS/CEDIT.BIN"));
    key(0x21,CTRL);assert(!strcmp(tool,"/PROGRAMS/SEARCH.BIN") && !strcmp(argument,"--root /sys"));
    key(0x31,CTRL);assert(!strcmp(tool,"/PROGRAMS/EOLITE.BIN") && !strcmp(argument,"/sys"));
    click(field_edge(2)+4,45);
    assert(panes->sort==BY_SIZE && !strcmp(panes->items[2].name,"beta.bin"));
    click(WIDTH-40,15);assert(dialog==ANCESTORS);
    click(251,35);assert(!strcmp(panes->path,"/"));
    click(32,DEVICE_Y+DEVICE_H+3);assert(!strcmp(panes->path,"/kolibrios"));
    key(5,CTRL);assert(!strcmp(panes->path,"1:/") && panes->volume==1);
    key(2,CTRL);assert(!strcmp(panes->path,"/sys") && panes->volume==0);
    click(44,actions_y+7);assert(dialog==NEW_FILE);key(1,0);
    click(44,actions_y+25);assert(dialog==NEW_FOLDER);key(1,0);
    click(44,actions_y+43);assert(dialog==OPTIONS);
    key(0x39,0);key(0x1c,0);assert(ROW_HEIGHT==35 && settings==(BIG|STRIPES|DEVICE_NAMES));
    assert(glyph_height>0 && smoothing && strstr(saved,"BigIcons=1") && strstr(saved,"LineHeight=35"));
    assert(strstr(saved,"[WebView]\nRelay=keep") && strstr(saved,"Unknown=yes") && strstr(saved,"[Other]\nWinX=99"));
    key(0x44,0);key(0x39,0);key(1,0);assert(large_icons);
    key(0x44,0);
    for (int i=0;i<4;i++) key(0x150,0);
    key(0x14d,0);key(0x150,0);key(0x14d,0);
    key(0x150,0);begin_edit("/missing",0);key(0x1c,0);assert(dialog==OPTIONS && edit_error);
    key(0x150,0);key(0x39,0);key(0x1c,0);
    assert(font_size==14 && ROW_HEIGHT==36 && strstr(saved,"DefaultPath=/sys"));
    assert(strstr(saved,"FontSize=14") && strstr(saved,"LineHeight=36"));
    char long_path[301];memset(long_path,'a',300);long_path[0]='/';long_path[300]=0;
    key(0x44,0);begin_edit(long_path,0);key(0x1c,0);
    assert(strstr(saved,long_path) && strstr(saved,"[Other]\nWinX=99"));
    system_ini="[system]\nfont smoothing=off\n";
    read_preferences();assert(!smoothing && !strcmp(default_path,long_path) && font_size==14);
    pos=202|(91<<16);eolite_exit();
    assert(strstr(saved,"WinX=202") && strstr(saved,"WinY=67"));
    fail_write=1;key(0x44,0);key(0x1c,0);assert(status);fail_write=0;
    fail_read=1;assert(!persist(1));fail_read=0;
    dark=1;paint();
    assert(colors.dark && colors.ink==0xffffff && colors.paper==0x101010 && colors.selected==0xffff00);
    dark=0;paint();assert(!colors.dark && colors.odd==0xf4f5f5);
    click(400,LIST_TOP+2*ROW_HEIGHT+2);
    assert(panes->selected==2);
    eolite_context(391|((LIST_TOP+3*ROW_HEIGHT+2)<<16));
    assert(dialog==FILE_MENU && panes->selected==3);
    key(1,0);
    click(WIDTH-17,20);assert(dialog==BURGER);
    key(0x148,0);key(0x1c,0);assert(dialog==ABOUT);key(1,0);
    open_argument("/missing");assert(status && !strcmp(panes->path,"/sys"));
    volume_mask=(1ul<<38)-1;
    build_devices();
    for (int i=0;i<3;i++) {
        client_width=i==0?550:i==1?801:1024;
        client_height=i==0?320:i==1?445:768;
        unsigned *canvas=calloc(WIDTH*HEIGHT,sizeof *canvas);
        frame=canvas;
        assert(canvas);
        for (int flags=0;flags<8;flags++) {
            font_size=i==0?9:i==1?13:22;
            line_height=i==0?18:i==1?19:64;
            apply_settings(flags);
            assert((font_size==9)==(glyph_height==0));
            paint();
            click(34,62);
            click(WIDTH-17,14);
            key(1,0);
        }
        free(canvas);
    }
    strcpy(saved,"[Eolite]\nFontSize=4294967309\nLineHeight=-2\nWinW=0\nBoldFont=2\n");
    read_preferences();
    assert(font_size==13 && line_height==19 && win_w==550 && settings==(STRIPES|DEVICE_NAMES));
    kf_size=162;memset(kf,255,162);prepare_font();assert(!glyph_height);
    puts("PASS Eolite single pane, original images, history, toolbar, clipboard, background paste/delete, collision choices, directory merges, volume keys and settings");
}
