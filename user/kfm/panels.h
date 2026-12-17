// KFM draw.inc, drw_dbut.inc and text.inc. All hit rectangles use the
// same client coordinates as their labels, including odd client widths.
enum { CHROME=0xcccccc, PAPER=0xffffff, INK=0, CURSOR=0xbbddff,
       SORTED=0xccccff, DRIVE=0x6060ff, PATH_BG=0xffffcc, MARK=0xff0000 };
static void kfm_box(int x,int y,int w,int h,unsigned color) {
    for(int j=0;j<h;j++)
        for(int i=0;i<w;i++) frame[(y+j)*WIDTH+x+i]=color;
}

static void bitmap(int x,int y,int w,int h,const unsigned char *src) {
    for(int j=0;j<h;j++)
        for(int i=0;i<w;i++,src+=3)
            frame[(y+j)*WIDTH+x+i]=src[0]|src[1]<<8|src[2]<<16;
}

#include "../common/compact-text.h"
static void small(int x,int y,int cells,unsigned ink,const char *s) {
    compact_text(x,y,cells,ink,s,5);
}

static int column_x(unsigned col) {
    int right=PANE_WIDTH-TRACK;
    return col==0?62:col==1?right-146:col==2?right-108:col==3?right-62:right;
}

static void date_string(char *s,unsigned stamp) {
    unsigned year=1980+(stamp>>25),month=(stamp>>21)&15,day=(stamp>>16)&31;
    s[0]='0'+day/10;s[1]='0'+day%10;s[2]='.';
    s[3]='0'+month/10;s[4]='0'+month%10;s[5]='.';
    decimal(s+6,year);
}

static void compact_size(char *s,unsigned long bytes) {
    unsigned unit=0;
    while(bytes>99999 && unit<6) {bytes>>=10;unit++;}
    decimal(s,bytes);
    unsigned n=0;
    while(s[n]) n++;
    s[n]="bKMGTPE"[unit];s[n+1]=0;
}

static void paint_pane(unsigned which) {
    const Pane *pane=&panes[which];
    int x=4+which*(WIDTH/2),right=PANE_WIDTH-TRACK;
    char label[32];
    kfm_box(x,2,PANE_WIDTH,15,active==which?CURSOR:PAPER);
    small(x+4,5,(PANE_WIDTH-8)/6,INK,pane->path);
    kfm_box(x,56,60,12,PAPER);
    volume_path(label,pane->volume);
    small(x+2,58,8,INK,label);
    kfm_box(x+50,56,10,12,DRIVE);
    small(x+52,58,1,PAPER,"/");
    for(unsigned i=0;i<4;i++) {
        int left=column_x(i);
        kfm_box(x+left,56,column_x(i+1)-left-2,12,pane->sort==i?SORTED:PAPER);
        small(x+left+3,58,4,INK,sorts[i]);
    }
    kfm_box(x,LIST_TOP,right,LIST_HEIGHT,PAPER);
    const unsigned char *icons=kfm_icons();
    for(unsigned i=pane->first;i<pane->count && i<pane->first+VISIBLE_ROWS;i++) {
        const Item *item=pane->items+i;
        unsigned ink=item->marked?MARK:INK;
        int y=LIST_TOP+(i-pane->first)*ROW_HEIGHT;
        if(which==active && i==pane->selected) kfm_box(x,y,right,ROW_HEIGHT,CURSOR);
        bitmap(x+1,y+1,10,9,icons+item->icon*270);
        small(x+13,y+1,(column_x(1)-15)/6,ink,item->name);
        if(item->parent) continue;
        const char *ext=extension(item->name);
        small(x+column_x(1)+1,y+1,6,ink,item->directory?"<DIR>":ext==item->name?"":ext);
        if(!item->directory) {
            compact_size(label,item->bytes);
            small(x+column_x(2)+1,y+1,7,ink,label);
        }
        if(item->modified>>16) {
            date_string(label,item->modified);
            small(x+column_x(3)+1,y+1,10,ink,label);
        }
    }
    FileScroll track=pane_track(pane);
    kfm_box(x+right,LIST_TOP,TRACK,LIST_HEIGHT,0xeeeeee);
    kfm_box(x+right+1,LIST_TOP+track.offset,TRACK-2,track.length,track.limit?0x909090:CHROME);
}

enum { DRIVE_WIDTH=60, TOOL_X=15, TOOL_Y=20, TOOL_STEP=26 };
static int command_x(unsigned i) {return 4+i*(WIDTH-8)/COMMAND_COUNT;}
static unsigned drive_at(unsigned index) {
    unsigned long mask=volume_mask;
    while(index && mask) {mask&=mask-1;index--;}
    return mask?(unsigned)__builtin_ctzl(mask):VOLUME_LIMIT;
}
static void paint_panels(void) {
    kfm_box(0,0,WIDTH,HEIGHT,CHROME);
    kfm_box(4,19,WIDTH-8,18,PAPER);
    bitmap(TOOL_X,TOOL_Y,198,16,kfm_toolbar());
    for(unsigned i=0;i<(unsigned)(WIDTH-8)/DRIVE_WIDTH;i++) {
        unsigned volume=drive_at(i);
        if(volume==VOLUME_LIMIT) break;
        char label[8];
        volume_path(label,volume);
        int x=4+i*DRIVE_WIDTH;
        kfm_box(x,40,DRIVE_WIDTH-2,13,panes[active].volume==volume?DRIVE:0x008800);
        small(x+3,42,8,PAPER,label);
    }
    paint_pane(0);paint_pane(1);
    const Pane *p=panes+active;
    const char *message=status;
    if(p->failed) message="Could not read the directory.";
    else if(p->truncated) message=p->count==ITEM_LIMIT ? "Showing the first 32768 entries." : "Not enough memory to display all entries.";
    kfm_box(4,HEIGHT-50,WIDTH-8,16,message?BACK:PATH_BG);
    kfm_text(12,HEIGHT-50,message?MARKED:INK,message?message:p->path);
    char value[24];
    decimal(value,marked_count(p));
    small(8,HEIGHT-32,9,INK,"Selected:");
    small(68,HEIGHT-32,6,INK,value);
    decimal(value,p->count);
    small(110,HEIGHT-32,6,INK,"Items:");
    small(152,HEIGHT-32,6,INK,value);
    for(unsigned i=0;i<COMMAND_COUNT;i++) {
        int x=command_x(i),width=command_x(i+1)-x-2,num=i<9?10:18;
        kfm_box(x,FOOTER_Y,width,15,0x00aa00);
        kfm_box(x,FOOTER_Y,num,15,DRIVE);
        decimal(value,i+1);
        small(x+2,FOOTER_Y+3,2,PAPER,value);
        small(x+num+3,FOOTER_Y+3,(width-num-3)/6,PAPER,commands[modifier_row][i]);
    }
}
