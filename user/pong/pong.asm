; Mario Birkner's two-player PONG v1.1, with Oleksandr Bogomaz's controls.
WINDOW_CLIENT_WIDTH = 320
WINDOW_CLIENT_HEIGHT = 226
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
virtual at RGB_DATA_END
paddle_y rd 2
motion rd 2
ball_x rd 1
ball_y rd 1
speed_x rd 1
speed_y rd 1
score rd 2
active rd 1
end virtual

main:
        set_native_caption own_caption
        mov     dword [paddle_y], 96
        mov     dword [paddle_y+4], 96
        mov     dword [speed_x], 1
        mov     dword [speed_y], 1
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     esi, 1
        cmp     dword [active], 1
        je      .event
        mov     rsi, EVENT_FOREVER
.event:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .click
        cmp     dword [active], 1
        jne     .wait
        call    advance
        jmp     .paint
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     dword [active], 1
        jne     .wait
        mov     eax, edx
        and     eax, 0x7f
        mov     ecx, -4
        lea     rdi, [motion]
        cmp     eax, 16
        je      .set
        cmp     eax, 30
        je      .down
        add     rdi, 4
        cmp     eax, 72
        je      .set
        cmp     eax, 80
        jne     .wait
.down:
        neg     ecx
.set:
        test    edx, 0x80
        jz      .direction
        xor     ecx, ecx
.direction:
        mov     [rdi], ecx
        jmp     .wait
.click:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        sub     ecx, 20
        cmp     ecx, 80
        jae     .wait
        shr     eax, 16
        sub     eax, 196
        cmp     eax, 20
        jae     .wait
        mov     qword [score], 0
        mov     dword [active], 1
        call    serve
        jmp     .paint

serve:
        mov     dword [ball_x], 152
        mov     dword [ball_y], 119
        ret
advance:
        lea     rdi, [paddle_y]
        lea     rsi, [motion]
        mov     ecx, 2
.move:
        lodsd
        add     eax, [rdi]
        mov     edx, 52
        cmp     eax, edx
        cmovl   eax, edx
        mov     edx, 140
        cmp     eax, edx
        cmovg   eax, edx
        stosd
        loop    .move
        mov     eax, [speed_x]
        add     [ball_x], eax
        mov     eax, [speed_y]
        add     [ball_y], eax
        mov     ecx, [ball_x]
        mov     edx, [ball_y]
        lea     rdi, [score+4]
        cmp     ecx, 16
        je      .goal
        sub     rdi, 4
        cmp     ecx, 272
        je      .goal
        cmp     edx, 191
        je      .up
        cmp     edx, 48
        je      .down
        lea     rdi, [paddle_y+4]
        mov     esi, -1
        cmp     ecx, 247
        je      .overlap
        jg      .endcap
        sub     rdi, 4
        mov     esi, 1
        cmp     ecx, 55
        je      .overlap
        jg      .done
.endcap:
        mov     eax, [rdi]
        add     eax, 65
        cmp     edx, eax
        je      .down
        sub     eax, 82
        cmp     edx, eax
        je      .up
.done:
        ret
.overlap:
        mov     eax, [rdi]
        sub     eax, 17
        cmp     edx, eax
        jl      .done
        add     eax, 81
        cmp     edx, eax
        jg      .done
        mov     [speed_x], esi
        ret
.up:
        mov     dword [speed_y], -1
        ret
.down:
        mov     dword [speed_y], 1
        ret
.goal:
        inc     dword [rdi]
        cmp     dword [rdi], 20
        jb      serve
        mov     dword [active], 2
        mov     qword [motion], 0
        ret

macro small_text x,y,color,string
        lea     r8, [frame+(y*CLIENT_W+x)*4]
        mov     ebx, color
        lea     rsi, [string]
        call    draw_text6
end macro
paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0x4873a0
        canvas_box 20,196,80,20,0x900000
        small_text 38,203,0xffffff,new_game
        small_text 25,6,0xffdd00,welcome
        small_text 220,204,0xffdd00,score_text
        mov     eax, [score]
        lea     r8, [frame+(204*CLIENT_W+268)*4]
        call    two_digits
        mov     eax, [score+4]
        lea     r8, [frame+(204*CLIENT_W+285)*4]
        call    two_digits
        cmp     dword [active], 1
        je      .court
        cmp     dword [active], 2
        jne     present_canvas
        cmp     dword [score], 20
        jne     .second
        small_text 120,76,0xffdd00,win1
        jmp     present_canvas
.second:
        small_text 120,76,0xffdd00,win2
        jmp     present_canvas
.court:
        canvas_box 16,23,288,161,0
        mov     edi, 32
        mov     ebx, [paddle_y]
        call    bat
        mov     edi, 264
        mov     ebx, [paddle_y+4]
        call    bat
        lea     rsi, [ball]
        mov     edi, [ball_x]
        mov     ebx, [ball_y]
        sub     ebx, 24
        mov     ecx, 16
        mov     edx, ecx
        call    bgr_sprite
        jmp     present_canvas
bat:
        sub     ebx, 24
        mov     ecx, 24
        mov     edx, 64
        lea     rsi, [paddle]
        jmp     bgr_sprite
two_digits:
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        add     al, '0'
        add     dl, '0'
        push    0
        mov     [rsp], al
        mov     [rsp+1], dl
        mov     rsi, rsp
        mov     ebx, 0x00ddff
        call    draw_text6
        add     rsp, 8
        ret

include '../common/text6.inc'
include '../common/bgr-sprite.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
ball file 'ball.raw'
paddle file 'paddle.raw'
score_text db 'SCORE:    :',0
welcome db 'PLAYER1: Q , A            PLAYER2: ',24,' , ',25,0
new_game db 'NEW GAME',0
win1 db 'Player 1 wins!',0
win2 db 'Player 2 wins!',0

own_caption db 'PONG v1.1'
.end:
