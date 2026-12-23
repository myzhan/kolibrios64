/* programs/develop/scc/example/klib.h, KolibriOS port by jacekm.pl@gmail.com.
 * K64 uses client coordinates and native system calls. Keep the original
 * control layout and K&R control routines, widening pointer-bearing words. */
#ifndef __KLIB_H__
#define __KLIB_H__
#include <stdlib.h>
#include <string.h>
typedef struct { long value, extra; } SccResult;
extern SccResult k64_call(long,long,long,long,long);
#define SYS(n,a,b,c,d) k64_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define PACK(x,y) (((unsigned)(x)<<16) | (unsigned short)(y))
static struct { int x,y,w,h,id; } targets[256];
static int ntargets, last_button, last_key, set_size;
static int get_event(void) {
    for (;;) {
        long ev=SYS(15,2048|16|2|1,-1,0,0).value;
        if (ev<0) exit(1);
        if (ev&16) { last_button=1; return 3; }
        if (ev&2048) return 1;
        if (ev&1) {
            last_key=SYS(2,0,0,0,0).value;
            return 2;
        }
        if (ev&2) {
            SccResult m=SYS(3,0x434c4e54,0,0,0);
            int x=(short)m.value,y=(short)(m.value>>16);
            if (!(m.extra&256)) continue;
            for (int i=ntargets-1;i>=0;i--) {
                if ((unsigned)(x-targets[i].x)<targets[i].w &&
                    (unsigned)(y-targets[i].y)<targets[i].h) {
                    last_button=targets[i].id;
                    return 3;
                }
            }
        }
    }
}
static int get_button(void) { return last_button; }
static int get_key(void) { return last_key; }
static void begin_draw(void) { ntargets=0; }
static void end_draw(void) { SYS(13,72,1,0,0); }
static void window(int x,int y,int w,int h,int area,int grab,int frame) {
    if (w<1 || h<1 || w>65535 || h>65535) exit(1);
    if (set_size!=PACK(h,w)) {
        if (SYS(13,31,PACK(h,w),PACK(y,x),0).value<0) exit(1);
        set_size=PACK(h,w);
        SYS(13,35,"Small C",7,0);
    }
    SYS(13,157,w,h,area&0xffffff);
    if ((area>>24&15)==3) SYS(13,157,w,24,grab&0xffffff);
}
static void draw_label(int x,int y,int color,const char *p) {
    if (p) SYS(13,159,PACK(x,y),0x80000000u|(color&0x10ffffff),p);
}
#define label(x,y,c,p) draw_label(x,y,c,(const char *)(p))
static void button(int x,int y,int w,int h,int color,int id) {
    int i=0;
    if (w<=0 || h<=0) return;
    while (i<ntargets && targets[i].id!=id) i++;
    if (i==256) return;
    if (i==ntargets) ++ntargets;
    targets[i].x=x; targets[i].y=y; targets[i].w=w; targets[i].h=h; targets[i].id=id;
    SYS(13,157,PACK(x,w),PACK(y,h),color);
}
static void s_quit(void) { exit(0); }

// Button + Text
buttonT(x1,y1,w,h,color,id,p_string, str_color)
int x1,y1,w,h;  /* esp +28 +24 +20 +16 */
int color,id;
char *p_string;
int str_color;

{
	button(x1,y1,w,h,color,id);
	label(x1+4,y1+2,str_color,p_string);
}

// CONTROLS:
#define CheckBox	1

/* CheckBox
array[ ]:
0	int type
1	int id
2	int x,
3	int y,
4	int color,
5	int colorText
6	int checked
*/
int renderControls();
char cbt[2] = " ";
checkbox(cb)
long *cb;
{
	if (cb[6] == 1) // cheked is set
		cbt[0] = 'X';
	else
		cbt[0] = ' ';

	buttonT(cb[2], cb[3], 12,10,cb[4],cb[1],cbt,cb[5]);
}

eventControls(control,count,id)
long *control;
int count;
int id;
{
	int i;
	long *cont;
	for (i=0; i<count; i++)
	{
		cont = (long *)control[i];
		switch (cont[0])
		{
			case CheckBox:
				if (cont[1]==id)
				{
					cont[6] = 1 - cont[6];
					renderControls(control,count);
					return 1;
				}
			break;
		}
	}
	return 0;
}

renderControls(control, count)
long *control;
int count;
{
	int i;
	long *cont;

	for (i=0; i<count; i++)
	{
		cont = (long *)control[i];
		switch (cont[0])
		{
			case CheckBox:
				checkbox(cont);
			break;
		}
	}
}
#endif
