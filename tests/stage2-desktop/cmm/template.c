#define MEMSIZE 1024*50

#include "../lib/gui.h"
#include "../lib/keyboard.h"
int phase;
#include "../lib/fs.h"

void main()
{
	proc_info Form;

	@SetEventMask(EVM_REDRAW + EVM_KEY + EVM_BUTTON + EVM_MOUSE);
	loop() switch(WaitEvent())
	{
		case evMouse:
			mouse.get();
			break;

		case evKey:
			if (GetKeyboardMode()) {
				GetKey();
				if (phase==1 && EAX==0xe000) phase=2;
				else if (phase==2 && EAX==0x4d00) phase=3;
				else if (phase==3 && EAX==0xe000) phase=4;
				else if (phase==4 && EAX==0xcd00) {
					SetKeyboardMode(0);
					phase=5;
				}
				break;
			}
			@GetKeyScancode();
			if (AL == SCAN_CODE_F2) {
				SetKeyboardMode(1);
				phase=1;
			}
			if (phase==5 && AL == SCAN_CODE_ESC) @ExitProcess();
			break;

		case evReDraw:
			sc.get();
			DefineAndDrawWindow(100, 100, 300, 250, 0x34, sc.work, "Template app", 0);
			GetProcessInfo(#Form, SelfInfo);
	}
}
