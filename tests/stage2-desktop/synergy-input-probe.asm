; Test-only receiver. Blue = ready, orange = left click, green = 'a' make,
; cyan = 'a' released. It never records input or transmits anything.
WINDOW_CLIENT_WIDTH = 204
WINDOW_CLIENT_HEIGHT = 100
DEMO_X = 760
DEMO_Y = 110
include '../../user/common/rgb-demo.inc'
include '../../user/common/process.inc'
main:
        mov     r12d, 0x264fab
        call    show
        mov     eax, 10
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [target]
        xor     edx, edx
        syscall
        test    rax, rax
        js      quit
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY or EVENT_POINTER
        mov     rsi, EVENT_FOREVER
        syscall
        test    eax, EVENT_POINTER
        jz      .key
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        mov     r12d, 0xef9b27
        jmp     .update
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     r12d, 0xef9b27
        jne     .release
        cmp     dl, 0x1e
        jne     .wait
        cmp     al, 'a'
        jne     .wait
        mov     r12d, 0x37da62
        jmp     .update
.release:
        cmp     r12d, 0x37da62
        jne     .wait
        cmp     dl, 0x9e
        jne     .wait
        mov     r12d, 0x24dce5
.update:
        call    show
        jmp     .wait
show:
        lea     rdi, [frame]
        mov     eax, r12d
        mov     ecx, CLIENT_W*CLIENT_H
        rep     stosd
        jmp     present_canvas
target db '/PROGRAMS/SYNERGYC.BIN',0
