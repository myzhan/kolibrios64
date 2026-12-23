// Native adaptation of programs/bcc32/examples/template/template.cpp
#include "runtime.h"

using namespace Kolibri;

const char header[] = "bcc32 program template";

bool KolibriOnStart(TStartData &kos_start, TThreadData th)
{
	kos_start.Left = 10;
	kos_start.Top = 40;
	kos_start.Width = 500;
	kos_start.Height = 500;
	kos_start.WinData.WindowColor = 0xFFFFFF;
	kos_start.WinData.WindowType = 0x34; // 0x34 - fixed, 0x33 - not fixed
	kos_start.WinData.Title = header;
	return true;
}

// The original template leaves the client empty for the developer.
void KolibriOnPaint() {}
void KolibriOnButton(long, TThreadData) {}

#define HAS_BUTTON
#include "dispatch.h"
