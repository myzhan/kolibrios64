/*
 * Template C-- program.
*/

#define MEMSIZE 4096*15

#include "../lib/io.h"
#include "../lib/strings.h"
#include "../lib/gui.h"

#define WIN_W 12*10+30
#define WIN_H 80

void main()
{
	word btn;
	loop() switch(WaitEvent())
	{
		case evButton:
			btn = GetButtonID();
			if (btn == 1) ExitProcess();
			break;

		case evKey:
			GetKeys();
			if (key_scancode == SCAN_CODE_ESC) ExitProcess();
			break;

		case evReDraw:
			draw_window();
			break;
	}
}


// Native kernel ABI signature and version, independent of the i386 build.
char abi[9], version[12];
void ReadVersion()
{
    byte record[16];
    qword signature=cmm_call(13,103,0,0,0);
    DSQWORD[#abi]=signature;
    if (cmm_call(13,173,#record,sizeof(record),0)) {
        strcpy(#version,"unknown");
        return;
    }
    strcpy(#version,"v");
    strcat(#version,itoa(DSWORD[#record+6]));
    chrcat(#version,'.');
    strcat(#version,itoa(record[5]));
}

void draw_window()
{
	sc.get();
	ReadVersion();
	DefineUnDragableWindow(screen.w-(WIN_W)-15, GetClientHeight()+1-WIN_H-15, WIN_W-1, WIN_H-1);
	DrawBar(0,0,WIN_W,WIN_H,0x414155);
	DrawWideRectangle(0,0,WIN_W,WIN_H, 3, 0x5555FF);
	WriteText(15, 20,    0x81, 0xFFFF55, #abi);
	WriteText(15, 20+25, 0x81, 0xFFFF55, #version);
}
