// Inspect the two entries copied by the guest-built Pipet.
#include "../lib/clipboard.h"
#include "../lib/fs.h"
#include "../lib/patterns/rgb.h"

void main() {
    _rgb color;
    color.SetRgb(254,249,119);
    if (color.RgbToDword()!=0xfef977 || MixColors(0xff0000,0x0000ff,128)!=0x80007f) return;
    dword n=Clipboard__GetSlotCount();
    if (n<2 || Clipboard__GetSlotData(n)) return;
    addr p=Clipboard__GetSlotData(n-2);
    if (!p || DSDWORD[p]!=23 || DSDWORD[p+4]!=SLOT_DATA_TYPE_TEXT ||
        DSDWORD[p+8]!=1 || strncmp(p+12,"254,249,119",11)) return;
    free((void *)p);
    p=Clipboard__GetSlotData(n-1);
    if (!p || DSDWORD[p]!=18 || DSDWORD[p+4]!=SLOT_DATA_TYPE_TEXT ||
        DSDWORD[p+8]!=1 || strncmp(p+12,"000000",6)) return;
    if (!Clipboard__SetSlotData(17,p) || Clipboard__SetSlotData(18,p)) return;
    free((void *)p);
    if (Clipboard__GetSlotCount()!=n+1 || Clipboard__DeleteLastSlot() ||
        Clipboard__GetSlotCount()!=n) return;
    // Preserve a rectangular CP1251 selection across a complete slot round trip.
    p=Clipboard__GetSlotData(n-1);
    if (!p) return;
    DSDWORD[p+4]=SLOT_DATA_TYPE_TEXT_BLOCK;
    DSDWORD[p+8]=4;
    if (!Clipboard__SetSlotData(18,p) || Clipboard__GetSlotCount()!=n) return;
    DSDWORD[p+8]=2;
    DSBYTE[p+14]=13;
    DSBYTE[p+15]=10;
    if (Clipboard__SetSlotData(18,p)) return;
    free((void *)p);
    p=Clipboard__GetSlotData(n);
    if (!p || DSDWORD[p]!=18 || DSDWORD[p+4]!=SLOT_DATA_TYPE_TEXT_BLOCK ||
        DSDWORD[p+8]!=2 || strncmp(p+12,"00\r\n00",6)) return;
    // The old snapshot ABI must still present the selection as ordinary text.
    CmmResult count=CMM_CALL(13,4,0,0,0);
    CmmResult legacy=k64_call6(13,130,n,0,0,count.extra,-1);
    if (legacy.value!=6 || legacy.extra!=0) return;
    free((void *)p);
    // Leave the block selected for the independent ClipView reader.
    CreateFile(2,"OK","/CLIP.OK");
}
