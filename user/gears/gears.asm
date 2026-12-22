; Native implementation of the TinyGL gears demo, based on Brian Paul's
; gear geometry and the KolibriOS asm_fork camera, lighting and controls.
WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 395
DEMO_X = 50
DEMO_Y = 32
include '../common/rgb-demo.inc'
VIEW_W = 400
VIEW_H = 380
VIEW_Y = 15
include 'layout.inc'

main:
        fninit
        mov     dword [degree_x], 20.0
        mov     dword [degree_y], 30.0
        mov     dword [scale], 1.0
        mov     dword [fps_text], '0'
.paint:
        lea     rdi, [depth_buffer]
        xor     eax, eax
        mov     ecx, VIEW_W*VIEW_H
        rep stosd
        lea     rdi, [frame+VIEW_Y*STRIDE]
        mov     ecx, VIEW_W*VIEW_H
        rep stosd
        canvas_box 0, 0, CLIENT_W, VIEW_Y, 0x404040
        ; Stock labels use the desktop six-pixel font and fit on one line.
        lea     rsi, [instructions]
        mov     edi, 8
        call    draw_label
        lea     rsi, [fps_label]
        mov     edi, 338
        call    draw_label
        lea     rsi, [fps_text]
        mov     edi, 365
        call    draw_label
include 'scene.inc'
        call    present_canvas
        inc     dword [frames]
.wait:
        mov     edi, EVENT_KEY
        mov     esi, 1
        cmp     dword [paused], 0
        je      .event
        mov     rsi, EVENT_FOREVER
.event:
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     [clock_tick], rdx
        test    eax, EVENT_KEY
        jz      .advance
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        and     edx, 0x7f
        cmp     edx, 1
        je      quit
        cmp     edx, 25
        jne     .control
        xor     dword [paused], 1
        mov     rax, [clock_tick]
        mov     [last_tick], rax
        mov     [previous_frame], rax
        mov     dword [frames], 0
        jmp     .wait
.control:
        movss   xmm0, [five]
        lea     rdi, [degree_x]
        cmp     edx, 0x48
        je      .rotate
        cmp     edx, 0x50
        je      .negative
        lea     rdi, [degree_y]
        cmp     edx, 0x4b
        je      .rotate
        cmp     edx, 0x4d
        je      .negative
        mov     eax, [zoom_steps]
        cmp     edx, 13
        je      .zoom_in
        cmp     edx, 12
        jne     .wait
        cmp     eax, -25
        jle     .wait
        dec     eax
        jmp     .zoom
.zoom_in:
        cmp     eax, 12
        jge     .wait
        inc     eax
.zoom:
        mov     [zoom_steps], eax
        movss   xmm0, [one]
        test    eax, eax
        jz      .set_scale
        js      .smaller
.bigger:
        divss   xmm0, [zoom]
        dec     eax
        jnz     .bigger
        jmp     .set_scale
.smaller:
        mulss   xmm0, [zoom]
        inc     eax
        jnz     .smaller
.set_scale:
        movss   [scale], xmm0
        jmp     .paint
.negative:
        movss   xmm0, [minus_five]
.rotate:
        addss   xmm0, [rdi]
        movss   [rdi], xmm0
        jmp     .paint
include 'animate.inc'

draw_label:
        lea     r8, [frame+4*STRIDE]
        lea     r8, [r8+rdi*4]
        mov     ebx, 0xc0c0c0
        jmp     draw_text6
include '../common/text6.inc'

include 'render.inc'
