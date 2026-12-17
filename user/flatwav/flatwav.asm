; Native port of macgub's 3D wavy rotating area.
WINDOW_CLIENT_WIDTH = 240
WINDOW_CLIENT_HEIGHT = 280
DEMO_X = 120
DEMO_Y = 120
include '../common/rgb-demo.inc'

MESH_COLUMNS = 10
MESH_ROWS = 5
FACE_COUNT = 54
AREA_X = 5
AREA_Y = 20
AREA_W = 220
AREA_H = 260
COLOR_X = 120
SPEED_X = 168
BUTTON_Y = 3
BUTTON_W = 46
BUTTON_H = 18
FRACTION_BITS = 12

virtual at RGB_DATA_END
points rd MESH_COLUMNS * MESH_ROWS * 3
sorted_faces rq FACE_COUNT             ; signed depth, then face number
vertices rd 6
ink rd 1
long_step rd 1
upper_step rd 1
lower_step rd 1
angle rd 1
phase rd 1
sine_y rd 1
cosine_y rd 1
sine_z rd 1
cosine_z rd 1
offset_x rd 1
offset_y rd 1
offset_z rd 1
flag_mode rb 1
fast_mode rb 1
end virtual

main:
        fninit
        set_native_caption title
.paint:
        call    project_mesh
        call    sort_faces
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
        xor     eax, eax
        rep stosd
        call    paint_faces
        mov     ebx, 0x888888
        mov     r12d, COLOR_SELECTED
        cmp     byte [flag_mode], 0
        cmovne  ebx, r12d
        canvas_box COLOR_X, BUTTON_Y, BUTTON_W, BUTTON_H, ebx
        mov     ebx, 0x888888
        cmp     byte [fast_mode], 0
        cmovne  ebx, r12d
        canvas_box SPEED_X, BUTTON_Y, BUTTON_W, BUTTON_H, ebx
        canvas_text COLOR_X + 3, BUTTON_Y + 1, COLOR_TEXT, color_label
        canvas_text SPEED_X + 3, BUTTON_Y + 1, COLOR_TEXT, speed_label
        call    present_canvas
        inc     dword [angle]
        cmp     dword [angle], 360
        jb      .wait
        mov     dword [angle], 0
.wait:
        movzx   esi, byte [fast_mode]
        xor     esi, 1
        mov     edi, EVENT_KEY or EVENT_POINTER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      quit
        jz      .paint
        test    al, EVENT_KEY
        jz      .pointer
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    eax, eax
        js      .paint
        test    edx, POLL_PRESS
        jz      .paint
        mov     ecx, eax
        shr     ecx, 16
        sub     ecx, BUTTON_Y
        cmp     ecx, BUTTON_H
        jae     .paint
        movzx   eax, ax
        lea     ecx, [rax - COLOR_X]
        cmp     ecx, BUTTON_W
        jb      .color
        sub     eax, SPEED_X
        cmp     eax, BUTTON_W
        jae     .paint
        xor     byte [fast_mode], 1
        jmp     .paint
.color:
        xor     byte [flag_mode], 1
        jmp     .paint

project_mesh:
        fldpi
        fidiv   dword [quarter_turn]
        fimul   dword [angle]
        fst     dword [phase]
        fld     st0
        fmul    dword [half]
        fsincos
        fstp    dword [cosine_z]
        fstp    dword [sine_z]
        fsincos
        fstp    dword [cosine_y]
        fstp    dword [sine_y]
        lea     rdi, [points]
        xor     ebx, ebx                ; original z, relative to the pivot
.row:
        mov     ecx, 70                 ; original x
.column:
        mov     [rdi], ecx
        fild    dword [rdi]
        fidiv   dword [wave_amplitude]
        fadd    dword [phase]
        fsin
        fimul   dword [wave_amplitude]
        fistp   dword [offset_y]        ; original y minus 75
        sub     dword [offset_y], 50    ; relative to the y pivot at 125
        lea     eax, [rcx - 110]
        mov     [offset_x], eax
        mov     [offset_z], ebx
        ; Rotate about y, then about z. Round at the original transform boundaries.
        fild    dword [offset_x]
        fmul    dword [sine_y]
        fild    dword [offset_z]
        fmul    dword [cosine_y]
        faddp   st1, st0
        fistp   dword [rdi + 8]
        fild    dword [offset_x]
        fmul    dword [cosine_y]
        fild    dword [offset_z]
        fmul    dword [sine_y]
        fsubp   st1, st0
        fistp   dword [offset_x]
        fild    dword [offset_x]
        fmul    dword [cosine_z]
        fild    dword [offset_y]
        fmul    dword [sine_z]
        faddp   st1, st0
        fistp   dword [rdi]
        fild    dword [offset_y]
        fmul    dword [cosine_z]
        fild    dword [offset_x]
        fmul    dword [sine_z]
        fsubp   st1, st0
        fistp   dword [rdi + 4]
        ; Oblique projection adds 0.707*z to x and subtracts it from y.
        fild    dword [rdi + 8]
        fmul    dword [projection]
        fld     st0
        fiadd   dword [rdi]
        fistp   dword [rdi]
        fchs
        fiadd   dword [rdi + 4]
        fistp   dword [rdi + 4]
        add     dword [rdi], 110
        add     dword [rdi + 4], 125
        add     rdi, 12
        add     ecx, 10
        cmp     ecx, 170
        jb      .column
        add     ebx, 20
        cmp     ebx, MESH_ROWS * 20
        jb      .row
        ret

; Stable descending depth order, matching the original paint order.
sort_faces:
        lea     rsi, [faces]
        lea     rdi, [sorted_faces]
        lea     r8, [points]
        xor     ebx, ebx
.face:
        xor     eax, eax
        mov     ecx, 3
.depth:
        movzx   edx, byte [rsi]
        imul    edx, 12
        add     eax, [r8 + rdx + 8]
        inc     rsi
        loop    .depth
        cdq
        mov     ecx, 3
        idiv    ecx
        mov     edx, ebx
        shl     rdx, 32
        or      rax, rdx
        mov     ecx, ebx
.insert:
        test    ecx, ecx
        jz      .placed
        mov     rdx, [rdi + rcx*8 - 8]
        cmp     edx, eax
        jge     .placed
        mov     [rdi + rcx*8], rdx
        dec     ecx
        jmp     .insert
.placed:
        mov     [rdi + rcx*8], rax
        inc     ebx
        cmp     ebx, FACE_COUNT
        jb      .face
        ret

paint_faces:
        lea     r12, [sorted_faces]
        lea     r14, [points]
        xor     r13d, r13d
.face:
        mov     eax, 100
        sub     eax, [r12 + r13*8]
        movzx   eax, al
        imul    eax, 0x101
        cmp     byte [flag_mode], 0
        je      .ink
        mov     eax, 0xff0000
        cmp     r13d, 25
        jae     .ink
        mov     eax, 0xffffff
.ink:
        mov     [ink], eax
        mov     eax, [r12 + r13*8 + 4]
        lea     rdx, [faces]
        lea     rdx, [rdx + rax*2]
        add     rdx, rax
        lea     rdi, [vertices]
        mov     ecx, 3
.vertex:
        movzx   eax, byte [rdx]
        imul    eax, 12
        mov     esi, [r14 + rax]
        cmp     esi, AREA_W
        jae     .next
        mov     eax, [r14 + rax + 4]
        cmp     eax, AREA_H
        jae     .next
        add     esi, AREA_X
        mov     [rdi], esi
        add     eax, AREA_Y
        mov     [rdi + 4], eax
        add     rdi, 8
        inc     rdx
        loop    .vertex
        call    fill_triangle
.next:
        inc     r13d
        cmp     r13d, FACE_COUNT
        jb      .face
        ret

include '../common/demo-triangle.inc'

title db '3D Wavy Rotating Area', 0
title.end = $ - 1
color_label db 'Color', 0
speed_label db 'Speed', 0
quarter_turn dd 90
wave_amplitude dd 20
half dd 0.5
projection dd 0.707
faces:
repeat 3, row:0
        repeat MESH_COLUMNS - 1, column:0
                db row * MESH_COLUMNS + column, row * MESH_COLUMNS + column + 1, (row + 1) * MESH_COLUMNS + column
                db (row + 1) * MESH_COLUMNS + column, (row + 1) * MESH_COLUMNS + column + 1, row * MESH_COLUMNS + column + 1
        end repeat
end repeat
assert $ - faces = FACE_COUNT * 3
