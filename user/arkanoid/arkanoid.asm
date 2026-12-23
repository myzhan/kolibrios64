; SPDX-License-Identifier: GPL-2.0-only
; Arkanoid Infinite, Max, KolibriOS team (2026). Native AMD64 window and I/O.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/file-write.inc'
include '../common/fileio.inc'

virtual at 0x100600000
        paddle_x dd ?
        ball_active dd ?
        ball_x dd ?
        ball_y dd ?
        ball_dx dd ?
        ball_dy dd ?
        score dd ?
        lives dd ?
        current_level dd ?
        bricks_left dd ?
        random_seed dd ?
        ticks dd ?
        input_mode dd ?
        name_ptr dd ?
        active_map rb 32
        hs_data rb 60
        new_name rb 9
        digits rb 11
        align 16
        screen_buffer rb 380*500*4
end virtual

macro save_regs
        push rax
        push rbx
        push rcx
        push rdx
        push rbp
        push rsi
        push rdi
end macro
macro restore_regs
        pop rdi
        pop rsi
        pop rbp
        pop rdx
        pop rcx
        pop rbx
        pop rax
end macro
include 'game.inc'

start:
        cld
        and rsp,-16
        lea r15,[screen_buffer]
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,WIN_W or (WIN_H shl 16)
        mov edx,237 or (95 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js quit
        call load_highscores
        mov dword [random_seed],0x42069
        mov edi,EVENT_MASK
        xor esi,esi
        mov eax,SYS_WAIT_EVENT
        syscall
        mov [ticks],edx
reset_game:
        xor eax,eax
        mov [score],eax
        mov [ball_active],eax
        mov [input_mode],eax
        mov dword [lives],4
        mov dword [current_level],1
        mov dword [paddle_x],150
        call generate_random_level
        call dock_ball
        call draw_panel
render:
        call render_buffer
event_loop:
        mov edi,EVENT_MASK
        mov esi,1
        cmp dword [lives],0
        jne .wait
        mov rsi,EVENT_FOREVER
.wait:
        mov eax,SYS_WAIT_EVENT
        syscall
        mov [ticks],edx
        test eax,EVENT_KEY
        jnz on_key
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        cmp dword [lives],0
        je event_loop
        cmp eax,-1
        je .move
        movzx eax,ax
        sub eax,GAME_X+PADDLE_W/2
        mov ebx,0
        cmovs eax,ebx
        mov ebx,GAME_W-PADDLE_W
        cmp eax,ebx
        cmovg eax,ebx
        mov [paddle_x],eax
.move:
        cmp dword [ball_active],0
        jne .active
        call dock_ball
        test edx,POLL_PRESS
        jz render
        mov dword [ball_active],1
        mov dword [ball_dx],2
        mov dword [ball_dy],-4
        jmp render
.active:
        call move_ball
        call check_bricks
        cmp dword [bricks_left],0
        jne render
        call next_level
        call update_dynamic_stats
        jmp render

dock_ball:
        mov eax,[paddle_x]
        add eax,(PADDLE_W-BALL_SIZE)/2
        mov [ball_x],eax
        mov dword [ball_y],PADDLE_Y-BALL_SIZE-1
        ret

on_key:
        mov eax,SYS_READ_KEY
        syscall
        cmp edx,1
        je quit
        test dl,0x80
        jnz event_loop
        cmp dword [lives],0
        jne event_loop
        cmp dword [input_mode],0
        jne name_input
        or al,32
        cmp al,'y'
        je reset_game
        cmp al,'n'
        jne event_loop
quit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
name_input:
        cmp al,13
        je .save
        lea rdi,[new_name]
        mov ecx,[name_ptr]
        cmp al,8
        je .back
        cmp ecx,8
        jae event_loop
        cmp al,' '
        jb event_loop
        cmp al,'z'
        ja event_loop
        mov [rdi+rcx],al
        inc ecx
        jmp .display
.back:
        test ecx,ecx
        jz event_loop
        dec ecx
        mov byte [rdi+rcx],'-'
.display:
        mov [name_ptr],ecx
        call update_dynamic_stats
        jmp event_loop
.save:
        call insert_highscore
        mov dword [input_mode],0
        call draw_panel
        jmp render

load_highscores:
        lea rdi,[score_file]
        lea rsi,[hs_data]
        mov edx,60
        call load_bounded
        cmp rax,60
        je .done
        lea rdi,[hs_data]
        mov ecx,5
.default:
        mov rax,'PLAYER__'
        stosq
        xor eax,eax
        stosd
        loop .default
        jmp save_highscores
.done:
        ret
save_highscores:
        mov edi,MUTATE_WRITE_FILE
        lea rsi,[score_file]
        lea rdx,[hs_data]
        mov r10d,60
        mov eax,11
        syscall
        ret

present_field:
        mov rdi,r15
        mov esi,CLIENT_X+GAME_X
        mov edx,CLIENT_Y+GAME_Y
        mov r10d,GAME_W
        mov r8d,GAME_H
        mov eax,SYS_BLIT
        syscall
        ret

macro panel_text x,y,color,label
        mov esi,(x shl 16)+y
        mov edx,color
        lea r10,[label]
        call text
end macro
macro panel_value y,color,label
        mov esi,(420 shl 16)+y
        mov edx,color
        mov eax,[label]
        call number
end macro
draw_panel:
        mov edi,SYSTEM_DRAW_RECT
        mov esi,WIN_W
        mov edx,WIN_H
        mov r10d,CLR_WINDOW_BG
        mov eax,SYS_SYSTEM
        syscall
        panel_text 420,30,0xff,score_txt
        panel_text 420,90,0,lives_txt
        panel_text 420,140,0x555555,level_txt
        panel_text 420,300,0x8b0000,hs_title
        lea r12,[hs_data]
        mov r13d,340
.row:
        mov esi,420 shl 16
        add esi,r13d
        xor edx,edx
        mov r10,r12
        mov r8d,8
        call counted_text
        mov esi,495 shl 16
        add esi,r13d
        xor edx,edx
        mov eax,[r12+8]
        call number
        add r12,12
        add r13d,25
        cmp r13d,465
        jb .row

update_dynamic_stats:
        panel_value 55,0xff,score
        panel_value 165,0x555555,current_level
        cmp dword [lives],0
        je .over
        panel_value 110,0,lives
        ret
.over:
        panel_text 420,110,0xff0000,over_txt
        panel_text 420,250,0,again_txt
        panel_text 420,270,0,yn_txt
        cmp dword [input_mode],0
        je .done
        panel_text 420,190,0xff0000,new_hs_txt
        panel_text 420,215,0xff00ff,new_name
.done:
        ret

number:
        lea r10,[digits+10]
        mov byte [r10],0
        mov r9d,edx
        mov ecx,10
.divide:
        xor edx,edx
        div ecx
        add dl,'0'
        dec r10
        mov [r10],dl
        test eax,eax
        jnz .divide
        mov edx,r9d
text:
        or edx,DRAW_TEXT_TERMINATED
counted_text:
        or edx,DRAW_TEXT_8X16 or DRAW_TEXT_BACKGROUND
        mov r9d,CLR_WINDOW_BG
        mov edi,SYSTEM_DRAW_TEXT
        mov eax,SYS_SYSTEM
        syscall
        ret

caption db 'Arkanoid Infinite'
.end:
score_file db '/SYS/GAMES/ARKANOID.HS',0
score_txt db 'SCORE',0
lives_txt db 'LIVES',0
level_txt db 'LEVEL',0
hs_title db 'HIGH SCORES',0
over_txt db 'GAME OVER',0
again_txt db 'PLAY AGAIN?',0
yn_txt db 'Y/N',0
new_hs_txt db 'NEW HIGHSCORE!',0
