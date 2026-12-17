; An opaque background whose client updates while a different window has focus.
WINDOW_CLIENT_WIDTH = 640
WINDOW_CLIENT_HEIGHT = 220
DEMO_X = 60
DEMO_Y = 140
include '../../user/common/rgb-demo.inc'

main:
        mov     edi,SYSTEM_WINDOW_COMPOSITE
        mov     esi,2
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jns     quit
        xor     r12d,r12d
.paint:
        mov     ecx,0x902011
        mov     eax,0x217182
        test    r12d,r12d
        cmovnz  ecx,eax
        canvas_box 0,0,CLIENT_W,CLIENT_H,ecx
        call    present_canvas
.wait:
        mov     eax,SYS_WAIT_EVENT
        xor     edi,edi
        mov     esi,2
        syscall
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_SCREEN_POINTER
        syscall
        xor     ecx,ecx
        cmp     ax,900
        setae   cl
        cmp     r12d,ecx
        je      .wait
        mov     r12d,ecx
        jmp     .paint
