; Native port of Jason Delozier's Color Slider Control Demonstration.
WINDOW_CLIENT_WIDTH = 200
WINDOW_CLIENT_HEIGHT = 200
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'

TRACK_TOP = 30
TRACK_HEIGHT = 150
TRACK_WIDTH = 25
RAIL_TOP = TRACK_TOP + 10
RAIL_LENGTH = TRACK_HEIGHT - 20
RAIL_BOTTOM = RAIL_TOP + RAIL_LENGTH

virtual at RGB_DATA_END
channels rb 3
decimal_rgb rb 9
end virtual

main:
        set_native_caption title
        mov     word [channels], 0x8080
        mov     byte [channels+2], 0x80
.repaint:
        call    draw_sliders
        call    present_canvas
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY or EVENT_POINTER
        mov     esi, 2
        syscall
        test    eax, eax
        js      quit
        test    eax, EVENT_KEY
        jz      .pointer
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
.pointer:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        cmp     rax, -1
        je      .wait
        test    edx, POLL_PRESS or 1
        jz      .wait
        mov     edx, eax
        movzx   eax, ax
        shr     edx, 16
        cmp     edx, TRACK_TOP
        jb      .wait
        cmp     edx, TRACK_TOP + TRACK_HEIGHT
        jae     .wait
        lea     rsi, [left_edges]
        xor     ecx, ecx
.channel:
        movzx   r8d, byte [rsi+rcx]
        cmp     eax, r8d
        jb      .wait
        add     r8d, TRACK_WIDTH
        cmp     eax, r8d
        jb      .drag
        inc     ecx
        cmp     ecx, 3
        jb      .channel
        jmp     .wait
.drag:
        mov     eax, RAIL_BOTTOM
        sub     eax, edx
        mov     edx, 0
        cmovs   eax, edx
        mov     r8d, RAIL_LENGTH
        cmp     eax, r8d
        cmova   eax, r8d
        imul    eax, 255
        add     eax, RAIL_LENGTH / 2
        div     r8d
        lea     rsi, [channels]
        cmp     [rsi+rcx], al
        je      .wait
        mov     [rsi+rcx], al
        jmp     .repaint

draw_sliders:
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
        mov     eax, 0xffffff
        rep     stosd
        lea     r12, [left_edges]
        lea     r13, [channels]
        xor     ebx, ebx
.channel:
        movzx   r14d, byte [r12+rbx]
        canvas_box r14d, TRACK_TOP, TRACK_WIDTH, TRACK_HEIGHT, 0xebebeb
        lea     r15d, [r14d+TRACK_WIDTH/2]
        canvas_box r15d, RAIL_TOP, 1, RAIL_LENGTH+1, 0
        movzx   eax, byte [r13+rbx]
        imul    eax, RAIL_LENGTH
        add     eax, 127
        xor     edx, edx
        mov     ecx, 255
        div     ecx
        mov     r15d, RAIL_BOTTOM-5
        sub     r15d, eax
        canvas_box r14d, r15d, TRACK_WIDTH, 10, 0
        inc     ebx
        cmp     ebx, 3
        jb      .channel
        movzx   eax, byte [r13]
        shl     eax, 8
        mov     al, [r13+1]
        shl     eax, 8
        mov     al, [r13+2]
        mov     ebx, eax
        canvas_box 134, 89, 53, 64, ebx
        mov     eax, ebx
        lea     rdi, [decimal_rgb]
        call    format_decimal
        canvas_text 134, 72, 0, decimal_rgb
        ret

left_edges db 10, 55, 100
title db 'Color Slider'
.end:
