; SPDX-License-Identifier: GPL-2.0-only
; Copyright (C) 2025 KolibriOS team
; Native renderer for the original TinyGL flag demonstration.
WINDOW_CLIENT_WIDTH = 600
WINDOW_CLIENT_HEIGHT = 400
DEMO_X = 50
DEMO_Y = 30
include '../common/rgb-demo.inc'

FLAG_TOP = 20
FLAG_COLS = 41
FLAG_ROWS = 9
FRACTION_BITS = 12

virtual at RGB_DATA_END
vertices rd 6
long_step rd 1
upper_step rd 1
lower_step rd 1
corners rq 4
ink rd 1
wave_phase rd 1
wave_sample rd 1
column_z rd 1
cell_x rd 1
cell_y rd 1
tick_last rq 1
fps_start rq 1
fps_frames rd 1
fps_text rb 11
paused rb 1
end virtual

main:
        fninit
        set_native_caption title
        mov     byte [fps_text], '0'
        xor     edi, edi
        xor     esi, esi
        call    wait_event
        mov     [tick_last], rdx
        mov     [fps_start], rdx
.paint:
        canvas_box 0, 0, CLIENT_W, FLAG_TOP, 0x404040
        canvas_box 0, FLAG_TOP, CLIENT_W, CLIENT_H - FLAG_TOP, 0x8c8c96
        call    draw_flag
        canvas_text 8, 2, 0xc0c0c0, controls
        canvas_text 338, 2, 0xc0c0c0, fps_label
        canvas_text 375, 2, 0xfafafa, fps_text
        call    present_canvas
        mov     esi, 1
        cmp     byte [paused], 0
        je      .animate
        mov     rsi, EVENT_FOREVER
.animate:
        mov     edi, EVENT_KEY
        call    wait_event
        mov     ebx, eax
        cmp     byte [paused], 0
        jne     .input
        mov     rax, rdx
        xchg    rax, [tick_last]
        mov     rcx, rdx
        sub     rcx, rax
        cvtsi2ss xmm0, rcx
        mulss   xmm0, [phase_per_tick]
        addss   xmm0, [wave_phase]
        movss   [wave_phase], xmm0
        inc     dword [fps_frames]
        mov     rcx, rdx
        sub     rcx, [fps_start]
        cmp     rcx, EVENT_TICKS_PER_SECOND
        jb      .input
        mov     [fps_start], rdx
        xor     eax, eax
        xchg    eax, [fps_frames]
        imul    rax, EVENT_TICKS_PER_SECOND
        xor     edx, edx
        div     rcx
        lea     rdi, [fps_text]
        call    format_decimal
.input:
        test    ebx, EVENT_KEY
        jz      .paint
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
        cmp     edx, 0x19               ; P
        jne     .paint
        xor     byte [paused], 1
        jnz     .paint
        xor     edi, edi
        xor     esi, esi
        call    wait_event
        mov     [tick_last], rdx
        mov     [fps_start], rdx
        mov     dword [fps_frames], 0
        jmp     .paint

wait_event:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      quit
        ret

; The rotated columns are strictly ordered by depth even at full wave amplitude.
; Draw from right to left, with each column made of the original 9 quads.
draw_flag:
        mov     r12d, FLAG_COLS - 1
.column:
        cvtsi2ss xmm0, r12d
        mulss   xmm0, [column_phase]
        addss   xmm0, [wave_phase]
        movss   [wave_sample], xmm0
        fld     dword [wave_sample]
        fsin
        fmul    dword [wave_amplitude]
        fadd    dword [offset_z]
        fstp    dword [column_z]
        lea     eax, [r12 + 1]
        cvtsi2ss xmm0, eax
        mulss   xmm0, [cell_spacing]
        addss   xmm0, [offset_x]
        movss   [cell_x], xmm0
        xor     r13d, r13d
.row:
        lea     eax, [r13 + 1]
        cvtsi2ss xmm0, eax
        mulss   xmm0, [cell_spacing]
        addss   xmm0, [offset_y]
        movss   [cell_y], xmm0

        ; Original GL_LIGHT0 diffuse plus the default global ambient light.
        movss   xmm0, [cell_x]
        addss   xmm0, [half_cell]
        movss   xmm1, [cell_y]
        subss   xmm1, [half_cell]
        call    camera_transform
        movss   xmm3, [light_x]
        subss   xmm3, xmm0
        xorps   xmm4, xmm4
        subss   xmm4, xmm1
        movss   xmm5, [light_z]
        subss   xmm5, xmm2
        movaps  xmm0, xmm3
        mulss   xmm0, xmm3
        movaps  xmm1, xmm4
        mulss   xmm1, xmm4
        addss   xmm0, xmm1
        movaps  xmm1, xmm5
        mulss   xmm1, xmm5
        addss   xmm0, xmm1
        sqrtss  xmm0, xmm0
        mulss   xmm3, [normal_x]
        mulss   xmm4, [normal_y]
        mulss   xmm5, [cos_y]
        addss   xmm3, xmm4
        addss   xmm3, xmm5
        divss   xmm3, xmm0
        xorps   xmm0, xmm0
        maxss   xmm3, xmm0
        addss   xmm3, [ambient]
        minss   xmm3, [one]

        mov     eax, FLAG_ROWS - 1
        sub     eax, r13d
        imul    eax, FLAG_COLS
        lea     rdx, [logo]
        add     eax, r12d
        cmp     byte [rdx + rax], 0
        je      .cloth
        mulss   xmm3, [red_channel]
        cvtss2si eax, xmm3
        shl     eax, 16
        jmp     .color
.cloth:
        movaps  xmm0, xmm3
        movaps  xmm1, xmm3
        mulss   xmm0, [cloth_r]
        mulss   xmm1, [cloth_g]
        mulss   xmm3, [cloth_b]
        cvtss2si eax, xmm0
        cvtss2si edx, xmm1
        cvtss2si ecx, xmm3
        shl     eax, 16
        shl     edx, 8
        or      eax, edx
        or      eax, ecx
.color:
        mov     [ink], eax
        xor     r14d, r14d
.project:
        movss   xmm0, [cell_x]
        movss   xmm1, [cell_y]
        test    r14b, 1
        jz      .left
        addss   xmm0, [cell_size]
.left:
        test    r14b, 2
        jnz     .top
        subss   xmm1, [cell_size]
.top:
        call    camera_transform
        movss   xmm3, [focal_length]
        divss   xmm3, xmm2
        mulss   xmm0, xmm3
        mulss   xmm1, xmm3
        addss   xmm0, [viewport_center_x]
        movss   xmm3, [viewport_center_y]
        subss   xmm3, xmm1
        cvtss2si eax, xmm0
        cvtss2si edx, xmm3
        cmp     eax, CLIENT_W
        jae     .next
        cmp     edx, CLIENT_H
        jae     .next
        lea     rcx, [corners]
        mov     [rcx + r14*8], eax
        mov     [rcx + r14*8 + 4], edx
        inc     r14d
        cmp     r14d, 4
        jb      .project
        mov     rax, [corners]
        mov     qword [vertices], rax
        mov     rax, [corners + 8]
        mov     qword [vertices + 8], rax
        mov     rax, [corners + 16]
        mov     qword [vertices + 16], rax
        call    fill_triangle
        mov     rax, [corners + 8]
        mov     qword [vertices], rax
        mov     rax, [corners + 16]
        mov     qword [vertices + 8], rax
        mov     rax, [corners + 24]
        mov     qword [vertices + 16], rax
        call    fill_triangle
.next:
        inc     r13d
        cmp     r13d, FLAG_ROWS
        jb      .row
        dec     r12d
        jns     .column
        ret

; XMM0/XMM1 are model x/y, with z from the current wave column.
; Return the eye-space point in XMM0/XMM1/XMM2.
camera_transform:
        movaps  xmm2, xmm0
        mulss   xmm2, [minus_sin_y]
        movss   xmm3, [column_z]
        mulss   xmm3, [cos_y]
        addss   xmm2, xmm3
        subss   xmm2, [camera_distance]

        mulss   xmm0, [cos_y]
        movss   xmm3, [column_z]
        mulss   xmm3, [sin_y]
        addss   xmm0, xmm3
        movaps  xmm4, xmm0
        mulss   xmm0, [cos_z]
        movaps  xmm3, xmm1
        mulss   xmm3, [sin_z]
        subss   xmm0, xmm3
        mulss   xmm4, [sin_z]
        mulss   xmm1, [cos_z]
        addss   xmm1, xmm4
        ret

include '../common/demo-triangle.inc'

title db 'TinyGL in KolibriOS'
.end: db 0
controls db 'ESC - exit, P - pause',0
fps_label db 'FPS:',0

align 4
cell_size dd 0.04
half_cell dd 0.02
cell_spacing dd 0.045
offset_x dd -0.6
offset_y dd -0.2
offset_z dd -0.1
wave_amplitude dd 0.08
column_phase dd 0.2
phase_per_tick dd -0.01
camera_distance dd 2.0
sin_y dd 0.68199836
minus_sin_y dd -0.68199836
cos_y dd 0.7313537
sin_z dd 0.17364818
cos_z dd 0.98480775
normal_x dd 0.67163604
normal_y dd 0.11843078
focal_length dd -762.0484
viewport_center_x dd 300.0
viewport_center_y dd 210.0
light_x dd 2.0
light_z dd -2.5
ambient dd 0.2
one dd 1.0
red_channel dd 255.0
cloth_r dd 219.045
cloth_g dd 218.025
cloth_b dd 240.975
logo:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 0,0,1,0,0,0,1,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,1,0,1,0,1,0,0,1,1,1,0,0,0,1,1,1,0,0,0
        db 0,0,1,0,0,1,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,1,0,0,0,0,1,0,0,0,1,0,1,0,0,0,1,0,0
        db 0,0,1,0,1,0,0,0,0,1,1,0,0,1,0,1,0,1,1,1,0,0,1,0,0,0,1,0,1,0,0,0,1,0,0,1,1,0,0,0,0
        db 0,0,1,1,1,0,0,0,1,0,0,1,0,1,0,1,0,1,0,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0,0,0,0,1,0,0,0
        db 0,0,1,0,0,1,0,0,1,0,0,1,0,1,0,1,0,1,0,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0,0
        db 0,0,1,0,0,0,1,0,0,1,1,0,0,1,0,1,0,0,1,1,0,0,1,0,0,0,1,0,0,1,1,1,0,0,0,1,1,1,0,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
assert $ - logo = FLAG_COLS * FLAG_ROWS
