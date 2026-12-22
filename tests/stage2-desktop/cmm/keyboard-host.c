// Feed exactly one queued event at a time, independently of held state.
#include <assert.h>
#include "runtime.h"
static qword next;
static int reads;
qword cmm_box_event(void) { reads++; return next; }
dword cmm_key_modifiers(void) { return KEY_RSHIFT; }
static void queue(byte text,byte scan,word flags) {
    next=text | ((qword)scan<<32) | ((qword)flags<<40);
}
int main(void) {
    queue(0x81,SCAN_CODE_KEY_B,0x0844);
    assert(GetKeys()==0x81 && reads==1);
    assert(key_ascii==0x81 && key_scancode==SCAN_CODE_KEY_B);
    assert(key_modifier==(KEY_RCTRL|KEY_SCROLLLOCK));
    assert(EAX==key_editbox && AH==0x81 && AL==0);
    assert(key_editbox==0x308100);
    assert(GetKeyModifier()==KEY_RSHIFT && key_modifier==KEY_RSHIFT && reads==1);
    queue(0,SCAN_CODE_PGUP,0x2038);
    assert(GetKey()==((SCAN_CODE_PGUP<<16)|(ASCII_KEY_PGUP<<8)));
    assert(key_modifier==(KEY_RALT|KEY_CAPSLOCK|KEY_NUMLOCK));
    queue(0,SCAN_CODE_PGUP|128,0);
    assert(GetKeys()==0 && key_ascii==0 && key_scancode==(SCAN_CODE_PGUP|128));
    queue('9',SCAN_CODE_PGUP,0x20);
    assert(GetKeys()=='9');
    queue('a',SCAN_CODE_KEY_A,0x0d);
    assert(GetKeyScancode()==SCAN_CODE_KEY_A && AL==SCAN_CODE_KEY_A);
    assert(key_modifier==(KEY_LSHIFT|KEY_LCTRL|KEY_LALT));
    queue(27,SCAN_CODE_ESC,0);
    assert(GetKeys()==27 && key_modifier==0 && reads==6);
    return 0;
}
