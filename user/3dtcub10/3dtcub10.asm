; SPDX-License-Identifier: NOASSERTION
; Pavlushin Evgeni, 23/8/2004, based on Mikolaj Felix's text3d.
; Native port of programs/demos/3dtcub10/3DTCUB10.ASM.
WINDOW_CLIENT_WIDTH = 800
WINDOW_CLIENT_HEIGHT = 600
DEMO_X = 0
DEMO_Y = 0
MAX_DEGS = 512
MAX_POINTS = 8
MAX_FACES = 6
include '../common/rgb-demo.inc'
include '../common/text6.inc'

main:
        call    initialize
.loop:
        call    animate
        call    present_canvas
        mov     edi, EVENT_KEY
        mov     esi, 2
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .loop
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .loop
        jmp     quit

initialize:
        fninit
        lea     rdi, [frame]
        xor     eax, eax
        mov     ecx, (scratch_end - frame) / 4
        rep     stosd
        call    init_sincos
        lea     rsi, [head_label]
        lea     r8, [frame + 8*STRIDE + 8*4]
        mov     ebx, 0xffffff
        jmp     draw_text6

animate:
        ; The original blit starts 40 rows below the static title.
        lea     rdi, [frame + 40*STRIDE]
        xor     eax, eax
        mov     ecx, (CLIENT_H-40)*CLIENT_W
        rep     stosd
        call    fade_texture
        lea     rsi, [cube]
        lea     rdi, [cube_rotated]
        mov     ecx, MAX_POINTS*3
.copy:
        fild    word [rsi]
        fstp    dword [rdi]
        add     rsi, 2
        add     rdi, 4
        loop    .copy
        lea     rsi, [angle_x]
        lea     rdi, [cube_rotated]
        mov     ecx, MAX_POINTS
        call    rotate_points
        lea     rsi, [cube_rotated]
        lea     rdi, [coord2d]
        mov     ecx, MAX_POINTS
        call    translate_points
        call    draw_textured_faces
        inc     [angle_x]
        add     [angle_y], 3
        inc     [angle_z]
        lea     rsi, [move_text]
        mov     eax, [step]
        add     rsi, rax
        lea     rdi, [ticker]
        mov     ecx, 130
        rep     movsb
        lea     rsi, [ticker]
        lea     r8, [frame + 580*STRIDE + 8*4]
        mov     eax, [n_step]
        shl     eax, 2
        sub     r8, rax
        mov     ebx, 0x00ff00
        call    draw_text6
        inc     [n_step]
        cmp     [n_step], 6
        jbe     .done
        mov     [n_step], 0
        inc     [step]
        cmp     [step], mt_end-move_text-130
        jbe     .done
        mov     [step], 0
.done:
        ret

fade_texture:
        ; Saturating RGB subtraction, triangular wave from 0 to 255.
        movzx   eax, [x_step]
        imul    eax, 0x01010101
        movd    xmm1, eax
        pshufd  xmm1, xmm1, 0
        lea     rsi, [file_texture]
        lea     rdi, [texture]
        mov     ecx, 128*128*3/16
.fade:
        movdqu  xmm0, [rsi]
        psubusb xmm0, xmm1
        movdqu  [rdi], xmm0
        add     rsi, 16
        add     rdi, 16
        loop    .fade
        test    al, al
        jnz     .nonzero
        mov     [x_num], 1
.nonzero:
        cmp     al, 255
        jne     .next
        mov     [x_num], -1
.next:
        mov     al, [x_num]
        add     [x_step], al
        ret

include 'cube.inc'

font6 file '../charsets/fonts/cp866-6x9.raw'
