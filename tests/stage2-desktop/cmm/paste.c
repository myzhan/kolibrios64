#include "../lib/clipboard.h"
#include "../lib/fs.h"

dword paints;
struct Page {
    void DrawPage();
} WB1;

// FORM_PASTE
void Page::DrawPage() {
    paints++;
    WriteText(10,10,0x90,0,#fv_text);
}

void main() {
    form_reset();
    fv_count=1;
    form_focus=7;
    fv_node[0]=7;
    DefineAndDrawWindow(20,30,330,100,WINDOW_NORMAL,0xDED7CE,"Paste",0);
    EventFormPaste();
    if (!streq(#fv_text,"zbx") || paints!=1) return;
    if (Clipboard__DeleteLastSlot()) return;
    EventFormPaste();
    if (!streq(#fv_text,"zbxzbx") || paints!=2) return;
    // The original WebView accepts rectangular text as well as plain text.
    Clipboard__CopyText("a\r\nb\tc");
    addr block=Clipboard__GetSlotData(Clipboard__GetSlotCount()-1);
    if (!block || DSDWORD[block]!=18 || DSDWORD[block+4]!=SLOT_DATA_TYPE_TEXT) return;
    DSDWORD[block+4]=SLOT_DATA_TYPE_TEXT_BLOCK;
    if (Clipboard__SetSlotData(18,block)) return;
    free(block);
    block=Clipboard__GetSlotData(Clipboard__GetSlotCount()-1);
    if (!block || DSDWORD[block+4]!=SLOT_DATA_TYPE_TEXT_BLOCK || DSDWORD[block+8]!=1) return;
    free(block);
    EventFormPaste();
    if (!streq(#fv_text,"zbxzbxa b c")) return;
    dword raw[3];
    raw[0]=12;
    raw[1]=SLOT_DATA_TYPE_RAW;
    raw[2]=7;
    if (Clipboard__SetSlotData(12,#raw)) return;
    EventFormPaste();
    if (paints!=3) return;
    dword slot=Clipboard__GetSlotData(Clipboard__GetSlotCount()-1);
    if (!slot || DSDWORD[slot+4]!=SLOT_DATA_TYPE_RAW || DSDWORD[slot+8]!=7) return;
    free(slot);
    dword utf[4];
    utf[0]=14;
    utf[1]=SLOT_DATA_TYPE_TEXT;
    utf[2]=0;
    utf[3]=0x8fd1;
    if (Clipboard__SetSlotData(14,#utf)) return;
    EventFormPaste();
    if (paints!=4 || DSBYTE[#fv_text+11]!=0xef) return;
    CreateFile(strlen(#fv_text),#fv_text,"/PASTE.TXT");
}
