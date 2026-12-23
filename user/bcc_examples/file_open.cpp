// Native x64 adaptation of programs/bcc32/examples/file_open/file_open.cpp.
#define HAS_CLOSE
#define PROC(op,a,b) OS(10,op,a,b,0)
#include "runtime.h"

using namespace Kolibri;

const char header[] = "File open";
unsigned char* f_data = 0;

bool KolibriOnStart(TStartData &kos_start, TThreadData /*th*/)
{
    kos_start.Left = 10;
    kos_start.Top = 40;
    kos_start.Width = 300;
    kos_start.Height = 220;
    kos_start.WinData.WindowColor = 0xFFFFFF;
    kos_start.WinData.WindowType = 0x34; // 0x34 - fixed, 0x33 - not fixed
    kos_start.WinData.Title = header;

    return true;
}

void KolibriOnPaint(void)
{
    DrawButton(2,0xf0f0f0, 10,10,50,20);
    DrawText(20,16,0,"1.txt");
    DrawButton(3,0xf0f0f0, 70,10,50,20);
    DrawText(80,16,0,"2.txt");

    if (!f_data) return;
    const unsigned char *p=f_data;
    for (unsigned y=45; *p && y+9<=screen->h; y+=9) {
        char buf[300];
        unsigned j=0;
        while (*p && *p!=13 && *p!=10) {
            if (j+1<sizeof(buf)) buf[j++]=*p;
            p++;
        }
        buf[j]=0;
        DrawText(10,y,0,buf);
        while (*p==13 || *p==10) p++;
    }
}

void KolibriOnButton(long id, TThreadData /*th*/)
{
    if (id!=2 && id!=3) return;
    const char *path=id==2?"/SYS/BCC32/FILE_OPEN/1.TXT":"/SYS/BCC32/FILE_OPEN/2.TXT";
    long file=OS(4,path,0,0,0);
    if (file<0) {
        SetWindowCaption(id==2?"Error open file '1.txt'":"Error open file '2.txt'");
        return;
    }
    long length=OS(7,file,0,2,0);
    // The original line walker reads a terminating byte beyond the file.
    long mem=length>=0 && length<=1024*1024 ? PROC(48,length+1,0) : 0;
    if (mem>0 && OS(7,file,0,0,0)==0 && OS(5,file,mem,length,0)==length) {
        if (f_data) PROC(49,f_data,0);
        f_data=(unsigned char*)mem;
        f_data[length]=0;
        SetWindowCaption(id==2?"1.txt":"2.txt");
    } else {
        if (mem>0) PROC(49,mem,0);
        SetWindowCaption("Error reading file");
    }
    OS(6,file,0,0,0);
}

bool KolibriOnClose(TThreadData /*th*/) {
    if (f_data) { PROC(49,f_data,0); f_data=nullptr; }
    return true;
}

#define HAS_BUTTON
#include "dispatch.h"
