// Notify 0.8, SoUrcerer 2010, Leency 2012-2013, GNU GPLv2.
// Port of misc/notify.c. The independent @NOTIFY service implements Notify 3.
#include "../lib/kolibri.h"
#include "../lib/strings.h"
#include "../lib/gui.h"

#define DEFAULT_TEXT "This program shows notices. Open it with params."
#define PADDING 15
#define WIN_SIZE_Y 28
int WIN_X,WIN_Y,WIN_SIZE_X=256,TEXT_X,TEXT_Y;
int delay=400;
addr shadow_buf_24;
byte corners[6];

void Text() {
    for (int x=-1;x<=1;x++)
        for (int y=-1;y<=1;y++)
            if (x || y) WriteText(TEXT_X+x,TEXT_Y+y,0x80,0,param);
    WriteText(TEXT_X,TEXT_Y,0x80,0xffffff,param);
}
void DrawBackground() {
    DefineUnDragableWindow(WIN_X,WIN_Y,WIN_SIZE_X-1,WIN_SIZE_Y-1);
    DefineHiddenButton(0,0,WIN_SIZE_X,WIN_SIZE_Y,1);
    PutPaletteImage(shadow_buf_24,WIN_SIZE_X,WIN_SIZE_Y,0,0,24,0);
    PutPaletteImage(#corners,1,1,0,0,24,0);
    PutPaletteImage(#corners+3,1,1,0,WIN_SIZE_Y-1,24,0);
    DrawBar(WIN_SIZE_X-1,0,1,WIN_SIZE_Y,0x333333);
    Text();
}
void main() {
    if (!param[0]) strcpy(#param,DEFAULT_TEXT);
    int len=(int)strlen(#param);
    if (len*6>WIN_SIZE_X) {
        WIN_SIZE_X=len*6+PADDING;
        delay=len*10;
    }
    if (WIN_SIZE_X>screen.w) WIN_SIZE_X=screen.w;
    if (WIN_SIZE_X<128) return;
    WIN_X=screen.w-WIN_SIZE_X;
    WIN_Y=GetClientTop();
    if (WIN_Y<GetSkinHeight()) WIN_Y=GetSkinHeight();
    int bottom=GetClientHeight()+1;
    while (WIN_Y+WIN_SIZE_Y<=bottom && GetPixelColorFromScreen(screen.w-1,WIN_Y)==0x333333)
        WIN_Y+=WIN_SIZE_Y+17;
    if (WIN_Y+WIN_SIZE_Y>bottom) return;
    TEXT_X=(WIN_SIZE_X-len*6)/2+1;
    TEXT_Y=WIN_SIZE_Y/2-4;
    shadow_buf_24=malloc(WIN_SIZE_X*WIN_SIZE_Y*3);
    if (!shadow_buf_24 || !CopyScreen(shadow_buf_24,WIN_X,WIN_Y,WIN_SIZE_X,WIN_SIZE_Y)) return;
    for (int i=0;i<3;i++) {
        corners[i]=DSBYTE[shadow_buf_24+i];
        corners[i+3]=DSBYTE[shadow_buf_24+(WIN_SIZE_Y-1)*WIN_SIZE_X*3+i];
    }
    SetWindowLayerBehaviour(-1,ZPOS_ALWAYS_TOP);
    SetEventMask(EVM_REDRAW+EVM_BUTTON+EVM_KEY);
    int step=0;
    qword start=cmm_ticks(),next=start;
    loop() {
        qword now=cmm_ticks();
        if (now-start>=(qword)delay) break;
        int event=WaitEventTimeout(next>now ? (long)(next-now) : 0);
        if (event==evButton) break;
        // The release of Enter from Run may arrive after the first frame.
        if (event==evKey) {
            GetKeys();
            if (!(key_scancode&128)) break;
        }
        now=cmm_ticks();
        if (step<6 && now>=next) {
            ShadowImage(shadow_buf_24,WIN_SIZE_X,WIN_SIZE_Y,1);
            step++;
            if (!(step&1)) ShadowImage(#corners,2,1,1);
            next=step<6 ? now+5 : start+delay;
            DrawBackground();
        } else if (event==evReDraw) DrawBackground();
    }
    free(shadow_buf_24);
}
