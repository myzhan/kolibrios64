; Native port of programs/demos/gears/main.c (GCC distribution).
WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 400
DEMO_X = 100
DEMO_Y = 100
GCC_GEARS = 1
MESH_BANDS = 1
TEXT6_WIDTH_R11 = 1
include '../common/rgb-demo.inc'
VIEW_W = CLIENT_W
VIEW_H = CLIENT_H
include 'layout.inc'
virtual at gear_data_end
render_width rd 1
render_height rd 1
band_top rd 1
band_rows rd 1
mid_x rd 1
mid_y rd 1
focal_x rd 1
focal_y rd 1
fullscreen_mode rd 1
assert $ <= 0x1007fc000
end virtual

main:
        fninit
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi, 1
        mov     eax, SYS_SYSTEM
        syscall
        mov     dword [degree_x], 20.0
        mov     dword [degree_y], 30.0
        mov     dword [scale], 1.0
        mov     dword [fps_text], '0'
.window:
        mov     dword [fullscreen_mode], 0
        mov     dword [render_width], CLIENT_W
        mov     dword [render_height], CLIENT_H
.reshape:
        ; gluPerspective uses the full aspect ratio, viewport excludes 20 rows.
        mov     eax, [render_width]
        shr     eax, 1
        mov     [mid_x], eax
        mov     eax, [render_height]
        cvtsi2ss xmm0, eax
        mulss   xmm0, [half_cot]
        movss   [focal_x], xmm0
        sub     eax, 20
        cvtsi2ss xmm0, eax
        mulss   xmm0, [half_cot]
        movss   [focal_y], xmm0
.paint:
        mov     dword [band_top], 0
.band:
        ; Reuse the window buffers for complete rows at native resolution.
        mov     eax, CLIENT_W*CLIENT_H
        xor     edx, edx
        div     dword [render_width]
        mov     ecx, [render_height]
        sub     ecx, [band_top]
        cmp     eax, ecx
        cmova   eax, ecx
        mov     [band_rows], eax
        mov     edx, [render_height]
        add     edx, 20
        shr     edx, 1
        sub     edx, [band_top]
        mov     [mid_y], edx
        imul    eax, [render_width]
        mov     edx, eax
        mov     ecx, eax
        xor     eax, eax
        lea     rdi, [depth_buffer]
        rep stosd
        lea     rdi, [frame]
        mov     ecx, edx
        rep stosd
include 'scene.inc'
        cmp     dword [band_top], 0
        jne     .upload
        mov     r11d, [render_width]
        mov     ecx, [band_rows]
        mov     eax, 20
        cmp     ecx, eax
        cmova   ecx, eax
        imul    ecx, r11d
        lea     rdi, [frame]
        xor     eax, eax
        rep stosd
        cmp     r11d, 390
        jb      .upload
        cmp     dword [band_rows], 17
        jb      .upload
        mov     ebx, 0xffffff
        lea     r8, [frame+300*4]
        mov     eax, r11d
        shl     eax, 5
        add     r8, rax
        lea     rsi, [fps_label]
        call    draw_text6
        add     r8, 6*4
        lea     rsi, [fps_text]
        call    draw_text6
        cmp     dword [fullscreen_mode], 0
        jne     .upload
        call    present_canvas
        jmp     .count
.upload:
        lea     rdx, [frame]
        mov     r10d, [band_top]
        mov     r8d, [band_rows]
        mov     esi, FULLSCREEN_UPLOAD
        call    screen_op
        test    rax, rax
        js      .restore
        mov     eax, [band_rows]
        add     [band_top], eax
        mov     eax, [band_top]
        cmp     eax, [render_height]
        jb      .band
        mov     edx, 1
        mov     esi, FULLSCREEN_PRESENT
        call    screen_op
        test    rax, rax
        js      .restore
.count:
        inc     dword [frames]
.wait:
        mov     edi, EVENT_KEY or EVENT_WINDOW_CLOSE
        mov     esi, 1
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     [clock_tick], rdx
        test    eax, EVENT_WINDOW_CLOSE
        jnz     .exit
        test    eax, EVENT_KEY
        jz      .advance
        mov     eax, SYS_READ_KEY
        syscall
        cmp     dl, 1
        je      .exit
        cmp     dl, 33
        jne     .advance
        cmp     dword [fullscreen_mode], 0
        jne     .restore
        call    acquire_screen
        test    eax, eax
        js      .advance
        movzx   edx, ax
        shr     eax, 16
        test    edx, edx
        jz      .restore
        cmp     edx, CLIENT_W*CLIENT_H/17
        ja      .restore
        cmp     eax, 20
        jbe     .restore
        mov     [render_width], edx
        mov     [render_height], eax
        mov     dword [fullscreen_mode], 1
        jmp     .reshape
.restore:
        mov     esi, FULLSCREEN_RELEASE
        call    screen_op
        jmp     .window
.exit:
        cmp     dword [fullscreen_mode], 0
        je      quit
        mov     esi, FULLSCREEN_RELEASE
        call    screen_op
        jmp     quit
include 'animate.inc'

screen_op:
        mov     edi, SYSTEM_FULLSCREEN
        mov     eax, SYS_SYSTEM
        syscall
        ret
include '../common/fullscreen-c.inc'
include '../common/text6.inc'
include 'render.inc'
half_cot dd 1.20710678
caption db 'Gears (F - full screen, ESC - exit)'
.end:
