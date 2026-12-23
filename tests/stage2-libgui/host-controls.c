/* Host-level control tree and callback test. Include implementation so static
 * event helpers are exercised without a kernel or a framebuffer. */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
long native_call(long service,long op,long arg,long unused,long extra) {
    (void)unused; (void)extra;
    if (service==10 && op==48) return (long)calloc(1,(size_t)arg);
    if (service==10 && op==49) { free((void *)arg); return 0; }
    if (service==13 && op==164) return 0;
    return 0;
}
void blit(void *p,int w,int h) {(void)p;(void)w;(void)h;}
unsigned long pointer_event(void) { return 0; }
void text_to(void *p,unsigned xy,unsigned color,const char *s) {(void)p;(void)xy;(void)color;(void)s;}
#include "../../user/libgui/library.c"
static void on_press(Control *c,void *data) { (void)c; ++*(int *)data; }
int main(void) {
    Control *w=CreateWindow();
    Rect r={4,8,120,32};
    Control *b=CreateButtonWithText(&r,"button");
    Text t={10,48,0,0x123456,0,0,"label"};
    Control *label=CreateText(&t);
    Progress p={{10,80,200,16},.25f};
    Control *bar=CreateProgressBar(&p);
    Scroll sb={{10,100,200,16},.4f,.2f,.1f};
    Control *scrollbar=CreateHorizontalScrollBar(&sb);
    if (!w||!b||!label||!bar||!scrollbar) return 1;
    PackControls(w,b); PackControls(w,label); PackControls(w,bar); PackControls(w,scrollbar);
    if (GetControlSizeX(b)!=120 || GetControlPositionY(b)!=8) return 2;
    int count=0;
    Hook *h=SetCallbackFunction(b,PRESSED,on_press,&count);
    if (!h) return 3;
    gui_emit(b,PRESSED);
    if (count!=1) return 4;
    SetControlSizeRequest(b,0,4);
    if (GetControlSizeX(b)!=120) return 5;
    SetControlSizeRequest(b,140,40);
    if (GetControlSizeX(b)!=140 || GetControlSizeY(b)!=40) return 6;
    if (bar->value<.24f || bar->value>.26f || scrollbar->size<.39f || scrollbar->size>.41f) return 7;
    DestroyControl(label); DestroyControl(bar); DestroyControl(scrollbar); DestroyControl(b); DestroyControl(w);
    return 0;
}
