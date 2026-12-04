; Native port of Pavlushin Evgeni's Pong Gaem 3Ver Mini Sample for ASCL.
WINDOW_CLIENT_WIDTH = 640
WINDOW_CLIENT_HEIGHT = 480
DEMO_X = 10
DEMO_Y = 32
include '../common/rgb-demo.inc'
virtual at RGB_DATA_END
player_x rd 1
player_y rd 1
target_x rd 1
target_y rd 1
enemy_x rd 1
ball_x rd 1
ball_y rd 1
velocity_x rd 1
velocity_y rd 1
gravity_ticks rd 1
blue rd 1
red rd 1
seed1 rw 1
seed2 rw 1
score_text rb 4
end virtual

main:
        set_native_caption own_caption
        mov     dword [player_x], 200
        mov     dword [target_x], 200
        mov     dword [player_y], 40
        mov     dword [target_y], 40
        mov     dword [enemy_x], 200
        mov     dword [ball_x], 200
        mov     dword [ball_y], 200
        mov     dword [velocity_x], 3
        mov     dword [velocity_y], 3
        mov     dword [gravity_ticks], 10
        mov     word [seed1], 0x4321
        mov     word [seed2], 0x1234
.draw:
        call    paint
.wait:
        mov     edi, EVENT_KEY
        mov     esi, 1
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .step
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        and     edx, 0x7f
        cmp     edx, 0x39
        jne     .arrows
        mov     dword [gravity_ticks], 100
        jmp     .draw
.arrows:
        mov     eax, [target_x]
        cmp     edx, 75
        je      .left
        cmp     edx, 77
        je      .right
        mov     eax, [target_y]
        cmp     edx, 72
        je      .up
        cmp     edx, 80
        jne     .wait
        add     eax, 16
        mov     ecx, 430
        cmp     eax, ecx
        cmovg   eax, ecx
        jmp     .new_y
.up:
        sub     eax, 16
        xor     ecx, ecx
        test    eax, eax
        cmovs   eax, ecx
.new_y:
        mov     [target_y], eax
        jmp     .wait
.left:
        sub     eax, 32
        test    eax, eax
        jns     .new_x
        mov     eax, 4
        jmp     .new_x
.right:
        add     eax, 32
        mov     ecx, 560
        cmp     eax, ecx
        cmovg   eax, ecx
.new_x:
        mov     [target_x], eax
        jmp     .wait
.step:
        call    update
        jmp     .draw

update:
        macro approach current,target,step
                local lower,done
                mov     eax, [current]
                cmp     eax, [target]
                je      done
                jg      lower
                add     eax, step
                cmp     eax, [target]
                cmovg   eax, [target]
                jmp     done
        lower:  sub     eax, step
                cmp     eax, [target]
                cmovl   eax, [target]
        done:   mov     [current], eax
        end macro
        approach player_x,target_x,4
        approach player_y,target_y,2
        mov     eax, [velocity_x]
        add     [ball_x], eax
        mov     eax, [velocity_y]
        add     [ball_y], eax
        cmp     dword [velocity_x], 2
        jle     .left_vel
        dec     dword [velocity_x]
.left_vel:
        cmp     dword [velocity_x], -2
        jge     .vertical
        inc     dword [velocity_x]
.vertical:
        cmp     dword [velocity_y], 2
        jle     .walls
        dec     dword [velocity_y]
.walls:
        mov     eax, [ball_x]
        cmp     eax, 628
        jg      .reflect
        cmp     eax, 6
        jge     .goals
.reflect:
        neg     dword [velocity_x]
.goals:
        cmp     dword [ball_y], 450
        jle     .top
        inc     dword [blue]
        jmp     .serve
.top:
        cmp     dword [ball_y], 0
        jge     .moving
        inc     dword [red]
.serve:
        mov     dword [ball_x], 310
        mov     dword [ball_y], 240
        mov     dword [velocity_y], 2
        mov     dword [velocity_x], 0
.moving:
        cmp     dword [velocity_x], 0
        jne     .paddles
        mov     ecx, 5
        call    ascl_random
        sub     eax, 2
        mov     [velocity_x], eax
        jmp     .moving
.paddles:
        mov     eax, [player_x]
        mov     edx, [player_y]
        mov     ecx, 4
        call    collides
        jnc     .enemy
        neg     dword [velocity_y]
        add     dword [ball_y], 4
.enemy:
        mov     eax, [enemy_x]
        mov     edx, 400
        mov     ecx, 4
        call    collides
        jnc     .boost
        neg     dword [velocity_y]
        sub     dword [ball_y], 4
.boost:
        cmp     dword [gravity_ticks], 0
        je      .computer
        mov     eax, [player_x]
        mov     edx, [player_y]
        add     edx, 10
        mov     ecx, 20
        call    collides
        jnc     .count
        mov     eax, [velocity_y]
        neg     eax
        mov     edx, 25
        test    eax, eax
        jns     .speed_y
        neg     edx
.speed_y:
        add     eax, edx
        mov     [velocity_y], eax
        mov     eax, 8
        cmp     dword [velocity_x], 0
        jge     .speed_x
        neg     eax
.speed_x:
        add     [velocity_x], eax
.count:
        dec     dword [gravity_ticks]
.computer:
        cmp     dword [ball_y], 160
        jle     .done
        mov     eax, [enemy_x]
        mov     edx, [ball_x]
        sub     edx, 30
        cmp     eax, edx
        je      .done
        jg      .move_left
        add     eax, 3
        mov     edx, 560
        cmp     eax, edx
        cmovg   eax, edx
        jmp     .store
.move_left:
        sub     eax, 3
        xor     edx, edx
        test    eax, eax
        cmovs   eax, edx
.store:
        mov     [enemy_x], eax
.done:
        ret

; ASCL collimg uses overlapping open ranges on both axes.
collides:
        mov     edi, [ball_x]
        lea     esi, [rdi+15]
        cmp     esi, eax
        jle     .no
        add     eax, 80
        cmp     edi, eax
        jge     .no
        mov     edi, [ball_y]
        lea     esi, [rdi+15]
        cmp     esi, edx
        jle     .no
        add     edx, ecx
        cmp     edi, edx
        jge     .no
        stc
        ret
.no:
        clc
        ret

include '../common/ascl-random.inc'

paint:
        lea     rdi, [frame]
        xor     eax, eax
        mov     ecx, CLIENT_W*CLIENT_H
        rep stosd
        lea     rsi, [player_sprite]
        mov     edi, [player_x]
        mov     ebx, [player_y]
        mov     ecx, 80
        mov     edx, 4
        call    bgr_sprite
        lea     rsi, [enemy_sprite]
        mov     edi, [enemy_x]
        mov     ebx, 400
        mov     ecx, 80
        mov     edx, 4
        call    bgr_sprite
        lea     rsi, [ball_sprite]
        mov     edi, [ball_x]
        mov     ebx, [ball_y]
        mov     ecx, 15
        mov     edx, ecx
        call    bgr_sprite
        cmp     dword [gravity_ticks], 0
        je      .score
        lea     rsi, [gravity_sprite]
        mov     edi, [player_x]
        mov     ebx, [player_y]
        add     ebx, 10
        mov     ecx, 80
        mov     edx, 20
        call    bgr_sprite
.score:
        mov     eax, [blue]
        mov     edi, 10
        mov     ebx, 0x0000ff
        call    digits
        mov     eax, [red]
        mov     edi, 50
        mov     ebx, 0xff0000
        call    digits
        jmp     present_canvas
digits:
        lea     rsi, [score_text+2]
        mov     ecx, 3
        mov     ebp, 10
.loop:
        xor     edx, edx
        div     ebp
        add     dl, '0'
        mov     [rsi], dl
        dec     rsi
        loop    .loop
        lea     rsi, [score_text]
        lea     r8, [frame+463*STRIDE]
        lea     r8, [r8+rdi*4]
        jmp     draw_text6

include '../common/text6.inc'
include '../common/bgr-sprite.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
; Extract the four sprite rectangles from the original bottom-up 4bpp BMP.
virtual at 0
bmp:: file 'pong.bmp'
end virtual
macro sprite x,y,w,h
        repeat h, row:0
                repeat w, col:0
                        load nibble:byte from bmp:118+(59-y-row)*40+(x+col)/2
                        if (x+col) and 1
                                colour = nibble and 15
                        else
                                colour = nibble shr 4
                        end if
                        load pixel:3 from bmp:54+colour*4
                        db pixel and 255,(pixel shr 8) and 255,pixel shr 16
                end repeat
        end repeat
end macro
player_sprite: sprite 0,0,80,4
enemy_sprite: sprite 0,4,80,4
ball_sprite: sprite 5,38,15,15
gravity_sprite: sprite 0,10,80,20

own_caption db 'PONG: use Arrow Keys and Space'
.end:
