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
    CreateFile(2,"OK","/CLIP.OK");
}
