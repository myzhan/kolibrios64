#include "output.h"
enum { TEXT_CAP=65536 };
static Voice voice;
int speak_file(const char *path) {
    if(!path || !*path) return 1;
    long address=OS(13,57,BANK_CAP+TEXT_CAP+1,0,0);
    if(address<0) return 2;
    Byte *bank=(Byte *)address,*text=bank+BANK_CAP;
    long n=load_bounded(path,text,TEXT_CAP);
    if(n<=0) return 2;
    text[n]=0;
    long bytes=load_bounded(VOICE_PATH,bank,BANK_CAP);
    if(bytes<=0 || !voice_start(&voice,bank,bytes,text)) return 2;
    int state;
    while((state=pump(&voice))>0) OS(15,0,1,0,0);
    return state<0?3:0;
}
