; Piton 0.3.1 by A. Bogomaz, native K64 window and clock.
WINDOW_CLIENT_WIDTH = 256
WINDOW_CLIENT_HEIGHT = 272
DEMO_X = 280
DEMO_Y = 30
include '../common/rgb-demo.inc'
include '../common/console.inc'

main:
        and     rsp,-16
        set_native_caption caption
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,eax
        call    piton_init
        mov     r12,-1
.draw:
        call    present_canvas
        test    r12,r12
        js      .idle
        ; As in kol_sleep(7), keyboard activity must not speed up movement.
        mov     rsi,r12
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        xor     esi,esi
        jmp     .poll
.idle:
        mov     rsi,EVENT_FOREVER
.poll:
        mov     edi,EVENT_KEY
        mov     eax,SYS_WAIT_EVENT
        syscall
        xor     edi,edi
        test    eax,EVENT_KEY
        jz      .tick
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,0x80
        jz      .press
        xor     esi,esi
        jmp     .poll
.press:
        and     edx,0x7f
        lea     rcx,[scancodes]
        movzx   edi,byte [rcx+rdx]
.tick:
        call    piton_tick
        movsxd  r12,eax
        jmp     .draw
caption db 'Piton 0.3.1'
.end:
scancodes:
        db 0,27
        times 0x39-($-scancodes) db 0
        db 32
        times 0x48-($-scancodes) db 0
        db 178,0,0,176,0,179,0,0,177
        times 128-($-scancodes) db 0
include 'core.inc'
