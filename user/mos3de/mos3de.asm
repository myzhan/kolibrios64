; MOS3DE, native x86-64 port of Dieter Marfurt's rotating textured cube.
WINDOW_CLIENT_WIDTH = 320
WINDOW_CLIENT_HEIGHT = 240
DEMO_X = 192
DEMO_Y = 119
include '../common/rgb-demo.inc'

main:
        and     rsp, -16
        xor     r14d, r14d
        mov     r15d, 48
.next:
        add     r14d, 10
        cmp     r14d, 3600
        jb      .mouse
        xor     r14d, r14d
.mouse:
        ; Keep the last magnification while outside this window.
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_POINTER_CLIENT
        syscall
        test    rax, rax
        js      .paint
        movzx   ebx, ax
        shr     eax, 16
        cmp     ax, r8w
        jae     .paint
        shr     r8d, 16
        cmp     ebx, r8d
        jae     .paint
        imul    eax, ebx, CLIENT_H
        xor     edx, edx
        div     r8d
        add     eax, 22
        mov     r15d, 220
        cmp     eax, r15d
        cmovb   r15d, eax
.paint:
        xor     eax, eax
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
        rep     stosd
        lea     rdi, [frame]
        lea     rsi, [mesh]
        lea     rdx, [sinus]
        lea     rcx, [texture]
        mov     r8d, r14d
        mov     r9d, r15d
        call    render
        call    present_canvas
        mov     edi, EVENT_KEY
        mov     esi, 1
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .next
        mov     eax, SYS_READ_KEY
        syscall
        cmp     dl, 1
        je      quit
        jmp     .next

include 'native.inc'
