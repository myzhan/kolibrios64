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
if defined GCC_GEARS
        ; Eye-space point light (5,5,10). Projection shifts depth by 20.
        movss   xmm3, [five]
        movaps  xmm4, xmm3
        subss   xmm3, [rdi]
        subss   xmm4, [rdi+4]
        movss   xmm5, [light_z]
        addss   xmm5, [rdi+8]
        mulss   xmm0, xmm3
        mulss   xmm1, xmm4
        mulss   xmm2, xmm5
        addss   xmm0, xmm1
        addss   xmm0, xmm2
        mulss   xmm3, xmm3
        mulss   xmm4, xmm4
        mulss   xmm5, xmm5
        addss   xmm3, xmm4
        addss   xmm3, xmm5
        sqrtss  xmm3, xmm3
        divss   xmm0, xmm3
else
        addss   xmm0, xmm1
        addss   xmm2, xmm2
        addss   xmm0, xmm2
        mulss   xmm0, [light_scale]    ; direction is (1,1,2) normalized
end if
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
if defined GCC_GEARS
        movss   xmm6, [one]
else
        movss   xmm6, [five]
end if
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
if defined GCC_GEARS
        movss   xmm1, [focal_x]
else
        movss   xmm1, [focal]
end if
        mulss   xmm1, xmm0
        movss   xmm2, [rsi]
        mulss   xmm2, xmm1
        cvtss2si eax, xmm2
if defined GCC_GEARS
        add     eax, [mid_x]
        movss   xmm1, [focal_y]
        mulss   xmm1, xmm0
else
        add     eax, VIEW_W/2
end if
        stosd
        mulss   xmm1, [rsi+4]
        cvtss2si eax, xmm1
        neg     eax
if defined GCC_GEARS
        add     eax, [mid_y]
else
        add     eax, VIEW_H/2
end if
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
if defined GCC_GEARS
centers dd -2.0,-2.0, 4.1,-2.0, -2.1,4.2
else
centers dd -3.0,-2.0, 3.1,-2.0, -3.1,4.2
end if
off_green dd 9.0
off_blue dd 25.0
if defined GCC_GEARS
camera_z dd 20.0
light_z dd 30.0
else
camera_z dd 40.0
end if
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
