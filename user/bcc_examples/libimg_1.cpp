// Native adaptation of programs/bcc32/examples/libimg_1/libimg_1.cpp
#include "runtime.h"
#include "image.h"

using namespace Kolibri;

const char header[] = "Image";
unsigned char* img_d = 0;
long img_w, img_h;

bool KolibriOnStart(TStartData &kos_start, TThreadData /*th*/)
{
	kos_start.Left = 10;
	kos_start.Top = 40;
	kos_start.Width = 280;
	kos_start.Height = 200;
	kos_start.WinData.WindowColor = 0xFFFFFF;
	kos_start.WinData.WindowType = 0x33; // 0x34 - fixed, 0x33 - not fixed
	kos_start.WinData.Title = header;
	return true;
}

void KolibriOnPaint(void)
{
	// If button have ID 1, this is close button
	DrawButton(2,0xf0f0f0, 10,10,50,20);
	DrawText(20,16,0,"Open");
	if(img_d) PutImage(img_d,10,40,img_w,img_h);
}

void KolibriOnButton(long id, TThreadData /*th*/)
{
    if (id!=2) return;
    FileInfoBlock *file=FileOpen("1.png");
    if (!file) { SetWindowCaption("Error open file '1.png'"); return; }
    long n=FileGetLength(file);
    void *data=n>0 ? Alloc(n) : nullptr;
    Image *img=data && FileRead(file,data,n)==n ? img_decode(data,n,0) : nullptr;
    FileClose(file);
    Free(data);
    if (!img) { SetWindowCaption("Invalid 1.png"); return; }
    auto next=(Byte *)Alloc(img->length);
    if (next) {
        img_to_rgb2(img,next);
        Free(img_d);
        img_d=next;
        img_w=img->Width;
        img_h=img->Height;
        SetWindowCaption("1.png");
    }
    img_destroy(img);
}

bool KolibriOnClose(TThreadData /*th*/) {
	if(img_d) {Free(img_d); img_d = 0;}
	return true;
}

#define HAS_BUTTON
#define HAS_CLOSE
#include "dispatch.h"
