// Leency and Burer's misc/pipet.c with the native 7x7 sampling grid.
#include "../lib/gui.h"
#include "../lib/fs.h"
#include "../lib/clipboard.h"
#include "../lib/patterns/rgb.h"

#define SIDE 7
#define CELL 12
#define GRID_X 118
#define GRID_Y 14
#define CENTER 24
#define BUTTON_CLOSE 1
#define BUTTON_PICK 2
#define BUTTON_COPY_HEX 3
#define BUTTON_COPY_RGB 4
#define BUTTON_CELL 10

dword pipet_icon[18*18];
dword picked_color,pixels[SIDE*SIDE],sample[SIDE*SIDE];
char picked_color_string[7];
char picked_rgb_string[12];
qword press_token,copy_until;
int selected,copied;
bool pick_active;

void str2col(addr buf,dword number) {
    for (int i=5;i>=0;i--) {
        byte s=number&15;
        DSBYTE[buf+i]=s>9 ? 'A'+s-10 : '0'+s;
        number>>=4;
    }
    DSBYTE[buf+6]=0;
}
void rgb2str(addr dest,int value) {
    DSBYTE[dest]=value/100+'0';
    DSBYTE[dest+1]=value/10%10+'0';
    DSBYTE[dest+2]=value%10+'0';
}
void EventUpdateWindowContent() {
    picked_color=pixels[selected]&0xffffff;
    str2col(#picked_color_string,picked_color);
    rgb.DwordToRgb(picked_color);
    rgb2str(#picked_rgb_string,rgb.r);
    rgb2str(#picked_rgb_string+4,rgb.g);
    rgb2str(#picked_rgb_string+8,rgb.b);
    picked_rgb_string[3]=picked_rgb_string[7]=',';
    picked_rgb_string[11]=0;
    DrawBar(42,14,64,20,picked_color);
    WriteText(34,48,0x90,0,copied==BUTTON_COPY_HEX ? "Copied" : picked_color_string);
    WriteText(copied==BUTTON_COPY_RGB ? 34 : 14,80,0x90,0,
              copied==BUTTON_COPY_RGB ? "Copied" : picked_rgb_string);
}
void draw_window() {
    DefineAndDrawWindow(100,100,221,112,WINDOW_NORMAL,0xddd7cf,"Pipet",0);
    DrawBar(8,12,24,24,0x8e897f);
    DrawBar(9,13,22,22,pick_active ? 0xc1ddff : 0xffffff);
    for (int i=0;i<324;i++) if (!(pipet_icon[i]&0xff000000))
        PutPixel(11+i%18,15+i/18,pipet_icon[i]);
    DefineHiddenButton(8,12,24,24,BUTTON_PICK);
    DrawBar(40,12,68,24,0x8e897f);
    for (int j=0;j<2;j++) {
        DrawBar(8,44+32*j,100,24,0x8e897f);
        DrawBar(9,45+32*j,98,22,0xffffff);
        DefineHiddenButton(8,44+32*j,100,24,BUTTON_COPY_HEX+j);
    }
    DrawBar(116,12,88,88,0x8e897f);
    for (int i=0;i<SIDE*SIDE;i++) {
        int x=GRID_X+i%SIDE*CELL,y=GRID_Y+i/SIDE*CELL;
        DrawBar(x,y,CELL,CELL,pixels[i]);
        if (selected==i) {
            DrawBar(x,y,CELL,CELL,0xff0000);
            DrawBar(x+2,y+2,CELL-4,CELL-4,pixels[i]);
        }
        DefineHiddenButton(x,y,CELL,CELL,BUTTON_CELL+i);
    }
    EventUpdateWindowContent();
}
void EventActivatePick() {
    press_token=~0UL;
    pick_active=true;
    selected=CENTER;
    copied=0;
}
bool sample_screen() {
    qword previous=press_token;
    if (!GetScreenPick(sample,&press_token,SIDE)) return false;
    if (previous!=~0UL && previous!=press_token) pick_active=false;
    bool changed=!pick_active;
    for (int i=0;i<SIDE*SIDE;i++) {
        if (sample[i]!=pixels[i]) changed=true;
        pixels[i]=sample[i];
    }
    return changed;
}
void action(int id) {
    if (id==BUTTON_CLOSE) ExitProcess();
    if (id==BUTTON_PICK) EventActivatePick();
    else if (id==BUTTON_COPY_HEX || id==BUTTON_COPY_RGB) {
        if (Clipboard__CopyText(id==BUTTON_COPY_HEX ? #picked_color_string : #picked_rgb_string)) return;
        copied=id;
        copy_until=cmm_ticks()+50;
    } else if (id>=BUTTON_CELL && id<BUTTON_CELL+SIDE*SIDE) {
        selected=id-BUTTON_CELL;
        pick_active=false;
        copied=0;
    } else return;
    draw_window();
}
void main() {
    // Both compiler paths use the same 18x18 BGRX menu sheet.
    if (ReadFile(39*18*18*4,18*18*4,#pipet_icon,"/SYSTEM/ICONS18.RAW"))
        for (int i=0;i<324;i++) pipet_icon[i]=0xff000000;
    SetEventMask(EVM_REDRAW+EVM_KEY+EVM_BUTTON);
    SetWindowLayerBehaviour(-1,ZPOS_ALWAYS_TOP);
    EventActivatePick();
    loop() {
        int event=WaitEventTimeout(pick_active || copied ? 2 : -1);
        if (event==evButton) action(GetButtonID());
        if (event==evKey) {
            int scan=GetKeyScancode();
            if (scan==1) ExitProcess();
            if (scan==0x19) action(BUTTON_PICK);
            if (scan==0x2e) action(BUTTON_COPY_HEX);
            if (scan==0x13) action(BUTTON_COPY_RGB);
        }
        bool redraw=event==evReDraw;
        if (copied && cmm_ticks()>=copy_until) { copied=0; redraw=true; }
        if (pick_active && sample_screen()) redraw=true;
        if (redraw) draw_window();
    }
}
