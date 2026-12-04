/* Native bindings for the KolibriOS C++ games' kosSyst interface. */
using Byte=unsigned char;
using Word=unsigned short;
using Dword=unsigned int;
using size_t=unsigned long;
#define NULL nullptr
#define MAX_PATH 256
#define KM_SCANS 1
#define KM_CHARS 0
#define FO_READ 0
#define FO_WRITE 2
#define abs(a) ((a)<0?-(a):(a))
#define __cdecl
struct RGB {
    Byte b,g,r;
    constexpr RGB(Dword v=0): b(v),g(v>>8),r(v>>16) {}
};
struct PRINTK { const char *fmtline; Dword args[11]; };
struct kosFileInfo { Dword rwMode,offsetLow,offsetHigh,dataCount; Byte *bufferPtr; char fileURL[256]; };
struct sProcessInfo { struct { Word window_state; } processInfo; };
extern "C" {
void *memcpy(void *,const void *,size_t);
void *memmove(void *,const void *,size_t);
void *memset(void *,int,size_t);
size_t strlen(const char *);
char *strcpy(char *,const char *);
char *strrchr(char *,int);
long native_call(long,long,long,long,long);
long clock_ticks();
int click_event(),key_event();
void present(int,int);
const Byte *glyphs();
}

extern "C" int atexit(void (*)());
Dword rtlRand();
void rtlSrand(Dword);
void rtlDebugOutString(const char *);
void native_note();
long kos_FileSystemAccess(kosFileInfo *);
void kos_SetKeyboardDataMode(int);
void kos_SetWindowCaption(const char *);
void kos_ChangeWindow(int,int,int,int);
void kos_DefineAndDrawWindow(int,int,int,int,int,int,int,int,const char *);
void kos_PutImage(const RGB *,int,int,int,int);
void kos_DrawBar(int,int,int,int,Dword);
void kos_WriteTextToWindow(int,int,int,Dword,const char *,int);
void kos_DisplayNumberToWindow(Dword,Dword,int,int,Dword,int,bool);
void kos_DefineButton(int,int,int,int,int,Dword);
bool kos_GetButtonID(Dword &);
int kos_GetSkinHeight();
[[noreturn]] void kos_ExitApp();
void kos_ProcessInfo(sProcessInfo *,int=-1);
void kos_WindowRedrawStatus(int);
int kos_WaitForEvent(Dword timeout=0xffffffffU);
int kos_CheckForEvent();
bool kos_GetKey(Byte &);
void kos_Pause(Dword);
Dword kos_GetSystemClock();
void sprintk(char *,const PRINTK *);
constexpr int nbDecimal=0;
