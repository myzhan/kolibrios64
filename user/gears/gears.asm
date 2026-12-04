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
virtual at RGB_DATA_END
depth_buffer rd VIEW_W*VIEW_H
align 16
camera rb 1024*16
polygon_a rb 8*16
polygon_b rb 8*16
screen_poly rb 8*16
degree_x rd 1
degree_y rd 1
rotation rd 1
scale rd 1
zoom_steps rd 1
cos_x rd 1
sin_x rd 1
cos_y rd 1
sin_y rd 1
cos_w rd 1
sin_w rd 1
offset_x rd 1
offset_y rd 1
wheel rd 1
face_count rd 1
vertex_count rd 1
face_stream rq 1
mesh_ptr rq 1
color_table rq 1
paused rd 1
frames rd 1
last_tick rq 1
clock_tick rq 1
previous_frame rq 1
fps_text rb 24
span_x rd 1
span_y rd 1
x_end rd 1
y_end rd 1
edge_row rd 3
edge_dx rd 3
edge_dy rd 3
align 16
end virtual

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
        fld     dword [degree_x]
        fmul    dword [radians]
        fsincos
        fstp    dword [cos_x]
        fstp    dword [sin_x]
        fld     dword [degree_y]
        fmul    dword [radians]
        fsincos
        fstp    dword [cos_y]
        fstp    dword [sin_y]
        lea     rax, [mesh]
        mov     [mesh_ptr], rax
        mov     dword [wheel], 0
.gear:
        mov     eax, [wheel]
        lea     rdi, [centers]
        mov     rdx, [rdi + rax*8]
        mov     qword [offset_x], rdx
        lea     rdi, [palette]
        shl     eax, 10
        add     rdi, rax
        mov     [color_table], rdi
        fld     dword [rotation]
        cmp     dword [wheel], 0
        je      .angle
        fadd    st0, st0
        fchs
        cmp     dword [wheel], 1
        jne     .third
        fsub    dword [off_green]
        jmp     .angle
.third:
        fsub    dword [off_blue]
.angle:
        fmul    dword [radians]
        fsincos
        fstp    dword [cos_w]
        fstp    dword [sin_w]
        call    draw_gear
        inc     dword [wheel]
        cmp     dword [wheel], 3
        jb      .gear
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
.advance:
        mov     rax, [clock_tick]
        sub     rax, [last_tick]
        cmp     rax, 100
        jb      .step
        mov     ecx, eax
        imul    eax, [frames], 100
        xor     edx, edx
        div     ecx
        lea     rdi, [fps_text]
        call    format_decimal
        mov     rax, [clock_tick]
        mov     [last_tick], rax
        mov     dword [frames], 0
.step:
        ; Original FPS helper returns elapsed centiseconds since the last frame.
        mov     rax, [clock_tick]
        mov     rdx, [previous_frame]
        mov     [previous_frame], rax
        test    rdx, rdx
        cmovz   rdx, rax
        sub     rax, rdx
        cvtsi2ss xmm0, rax
        mulss   xmm0, [step_angle]
        addss   xmm0, [step_base]
        addss   xmm0, [rotation]
        comiss  xmm0, [turn]
        jb      .store
        subss   xmm0, [turn]
.store:
        movss   [rotation], xmm0
        jmp     .paint

draw_label:
        lea     r8, [frame+4*STRIDE]
        lea     r8, [r8+rdi*4]
        mov     ebx, 0xc0c0c0
        jmp     draw_text6
include '../common/text6.inc'

; Transform (XMM0,XMM1,XMM2) by the wheel rotation, then by the camera.
wheel_rotate:
        movaps  xmm3, xmm0
        mulss   xmm0, [cos_w]
        movaps  xmm4, xmm1
        mulss   xmm4, [sin_w]
        subss   xmm0, xmm4
        mulss   xmm1, [cos_w]
        mulss   xmm3, [sin_w]
        addss   xmm1, xmm3
        ret
view_rotate:
        movaps  xmm3, xmm0
        mulss   xmm0, [cos_y]
        movaps  xmm4, xmm2
        mulss   xmm4, [sin_y]
        addss   xmm0, xmm4
        mulss   xmm2, [cos_y]
        mulss   xmm3, [sin_y]
        subss   xmm2, xmm3
        movaps  xmm4, xmm2
        mulss   xmm4, [sin_x]
        movaps  xmm3, xmm1
        mulss   xmm1, [cos_x]
        subss   xmm1, xmm4
        mulss   xmm2, [cos_x]
        mulss   xmm3, [sin_x]
        addss   xmm2, xmm3
        ret

draw_gear:
        mov     rsi, [mesh_ptr]
        lodsd
        mov     ebp, eax
        lodsd
        mov     [face_count], eax
        lea     rdi, [camera]
.vertex:
        movss   xmm0, [rsi]
        movss   xmm1, [rsi+4]
        movss   xmm2, [rsi+8]
        call    wheel_rotate
        addss   xmm0, [offset_x]
        addss   xmm1, [offset_y]
        call    view_rotate
        mulss   xmm0, [scale]
        mulss   xmm1, [scale]
        mulss   xmm2, [scale]
        movss   xmm3, [camera_z]
        subss   xmm3, xmm2
        movss   [rdi], xmm0
        movss   [rdi+4], xmm1
        movss   [rdi+8], xmm3

        movss   xmm0, [rsi+12]
        movss   xmm1, [rsi+16]
        movss   xmm2, [rsi+20]
        call    wheel_rotate
        call    view_rotate
        addss   xmm0, xmm1
        addss   xmm2, xmm2
        addss   xmm0, xmm2
        mulss   xmm0, [light_scale]    ; direction is (1,1,2) normalized
        xorps   xmm1, xmm1
        maxss   xmm0, xmm1
        addss   xmm0, [ambient]
        mulss   xmm0, [light_units]
        movss   [rdi+12], xmm0
        add     rsi, 24
        add     rdi, 16
        dec     ebp
        jnz     .vertex
        mov     [face_stream], rsi
.face:
        mov     rsi, [face_stream]
        lea     rdi, [polygon_a]
        lea     rdx, [camera]
        mov     ecx, 3
.copy:
        movzx   eax, word [rsi]
        add     rsi, 2
        shl     eax, 4
        movups  xmm0, [rdx+rax]
        movups  [rdi], xmm0
        add     rdi, 16
        loop    .copy
        mov     [face_stream], rsi
        lea     rsi, [polygon_a]
        lea     rdi, [polygon_b]
        mov     ecx, 3
        movss   xmm6, [five]
        movss   xmm7, [one]
        call    clip_plane
        cmp     eax, 3
        jb      .next
        mov     ecx, eax
        lea     rsi, [polygon_b]
        lea     rdi, [polygon_a]
        movss   xmm6, [far_plane]
        movss   xmm7, [minus_one]
        call    clip_plane
        cmp     eax, 3
        jb      .next
        mov     [vertex_count], eax
        mov     ecx, eax
        lea     rsi, [polygon_a]
        lea     rdi, [screen_poly]
.project:
        movss   xmm0, [one]
        divss   xmm0, [rsi+8]
        movss   xmm1, [focal]
        mulss   xmm1, xmm0
        movss   xmm2, [rsi]
        mulss   xmm2, xmm1
        cvtss2si eax, xmm2
        add     eax, VIEW_W/2
        stosd
        mulss   xmm1, [rsi+4]
        cvtss2si eax, xmm1
        neg     eax
        add     eax, VIEW_H/2
        stosd
        movss   [rdi], xmm0
        mov     eax, [rsi+12]
        mov     [rdi+4], eax
        add     rdi, 8
        add     rsi, 16
        loop    .project
        mov     ebp, 1
.fan:
        push    rbp
        lea     r8, [screen_poly]
        mov     eax, ebp
        shl     eax, 4
        lea     r9, [r8+rax]
        lea     r10, [r9+16]
        call    triangle
        pop     rbp
        inc     ebp
        lea     eax, [rbp+1]
        cmp     eax, [vertex_count]
        jb      .fan
.next:
        dec     dword [face_count]
        jnz     .face
        mov     rax, [face_stream]
        mov     [mesh_ptr], rax
        ret

; Clip XY, view depth and intensity together at the near or far plane.
clip_plane:
        mov     eax, ecx
        dec     eax
        shl     eax, 4
        movups  xmm5, [rsi+rax]
        movss   xmm4, [rsi+rax+8]
        subss   xmm4, xmm6
        mulss   xmm4, xmm7
        xor     edx, edx
        xorps   xmm3, xmm3
.edge:
        movups  xmm0, [rsi]
        movss   xmm1, [rsi+8]
        subss   xmm1, xmm6
        mulss   xmm1, xmm7
        comiss  xmm4, xmm3
        setae   al
        comiss  xmm1, xmm3
        setae   ah
        cmp     al, ah
        je      .inside
        movaps  xmm2, xmm4
        subss   xmm2, xmm1
        movaps  xmm8, xmm4
        divss   xmm8, xmm2
        shufps  xmm8, xmm8, 0
        movaps  xmm2, xmm0
        subps   xmm2, xmm5
        mulps   xmm2, xmm8
        addps   xmm2, xmm5
        movups  [rdi], xmm2
        add     rdi, 16
        inc     edx
.inside:
        test    ah, ah
        jz      .skip
        movups  [rdi], xmm0
        add     rdi, 16
        inc     edx
.skip:
        movaps  xmm5, xmm0
        movaps  xmm4, xmm1
        add     rsi, 16
        loop    .edge
        mov     eax, edx
        ret

VIEW_X = 0
include '../common/mesh-raster.inc'

radians dd 0.01745329252
centers dd -3.0,-2.0, 3.1,-2.0, -3.1,4.2
off_green dd 9.0
off_blue dd 25.0
camera_z dd 40.0
far_plane dd 60.0
focal dd 1000.0
one dd 1.0
minus_one dd -1.0
five dd 5.0
minus_five dd -5.0
zoom dd 0.85
light_scale dd 0.40824829
ambient dd 0.2
light_units dd 200.0
step_angle dd 0.3
step_base dd 0.01
turn dd 360.0
fps_label db 'FPS:',0
instructions db 'ESC - exit, Arrow keys - rotate, +/- zoom, P - pause',0
font6 file '../charsets/fonts/cp866-6x9.raw'
macro make_palette red,green,blue
        repeat 256
                rr = (%-1)*red/200
                gg = (%-1)*green/200
                bb = (%-1)*blue/200
                if rr > 255
                        rr = 255
                end if
                if gg > 255
                        gg = 255
                end if
                if bb > 255
                        bb = 255
                end if
                dd (rr shl 16) or (gg shl 8) or bb
        end repeat
end macro
palette:
        make_palette 204,26,0
        make_palette 0,204,51
        make_palette 51,51,255
mesh file 'mesh.bin'
