; Arcanoid II by jj (Jacek Jerzy Malinowski). Native KolibriOS64 frontend.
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
include 'game.inc'

macro label_at left,top,style,string
        mov esi,(left shl 16)+top
        mov edx,style
        lea r10,[string]
        call text
end macro

start:
        cld
        and rsp,-16
        lea rsi,[seed_data]
        lea rdi,[state]
        mov ecx,seed_end-seed_data
        rep movsb
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,X_SIZE or (Y_SIZE shl 16)
        mov edx,100 or (100 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js quit
        call update_title
        call compose
        call move_ball
        call paint_ball
        call show
        label_at 115,150,0x82050505,VERSION
        label_at 125,180,0x80050505,AUTHOR
        label_at 90,210,0x81ee0800,PRESS_SPACE
        label_at 50,235,0x81ffa8ff,CHANGE_SPEED

wait_key:
        mov rsi,EVENT_FOREVER
        jmp wait_event

tick:
        call sample
        call compose
        cmp dword [l_end],1
        je next_level
        call move_ball
        cmp dword [mode],4
        je game_over
        cmp dword [b_y],Y_SIZE-10
        jae tick
        call paint_ball
        call show
        cmp dword [mode],1
        jne .ready
        call do_tests
        mov esi,[del]
        jmp wait_event
.ready:
        mov edi,EVENT_POINTER_MOVE or EVENT_KEY
        mov rsi,EVENT_FOREVER
        jmp wait_mask
wait_event:
        mov edi,EVENT_KEY
wait_mask:
        mov eax,SYS_WAIT_EVENT
        syscall
        test eax,EVENT_KEY
        jz tick
        mov eax,SYS_READ_KEY
        syscall
        test dl,128
        jnz resume
        cmp dl,1
        je quit
        cmp dword [mode],4
        je wait_key
        cmp dl,57
        je space
        ; Support the labelled keys and the original ASCII aliases.
        cmp dl,60
        je slower
        cmp al,'2'
        je slower
        cmp dl,61
        je faster
        cmp al,'3'
        jne resume
faster:
        cmp dword [del],0
        je resume
        dec dword [del]
        jmp resume
slower:
        cmp dword [del],0x7fffffff
        je resume
        inc dword [del]
resume:
        cmp dword [level],0
        je wait_key
        cmp dword [mode],2
        je wait_key
        cmp dword [mode],4
        je wait_key
        jmp tick
space:
        cmp dword [level],0
        je next_level
        cmp dword [mode],2
        jne .launch
        mov dword [mode],0
        jmp tick
.launch:
        mov dword [mode],1
        jmp tick
next_level:
        cmp dword [level],MAX_LEVEL
        jae game_over
        inc dword [level]
        mov dword [mode],2
        call sample
        call compose
        call move_ball
        call paint_ball
        call show
        label_at 179,210,0x810000ff,LEVEL
        label_at 100,250,0x81dd0800,PRESS_SPACE
        mov byte [number],'0'
        mov eax,[level]
        add al,'0'
        mov [number+1],al
        mov byte [number+2],0
        label_at 195,230,0x810000ff,number
        jmp wait_key
game_over:
        mov dword [mode],4
        mov eax,0x00ff00
        mov ebx,0xff01
        call gradient
        call show
        label_at 100,110,0x90050505,GAMEOVER
        label_at 140,160,0x80fff800,THANKS_FOR_PLAYING
        jmp wait_key
quit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
sample:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        cmp eax,-1
        je .end
        movzx eax,ax
        mov ecx,X_SIZE-1
        sub ecx,[s_x]
        cmp eax,ecx
        cmova eax,ecx
        mov [x],eax
.end:
        ret
update_title:
        lea rsi,[HEADER]
        lea rdi,[title]
        mov ecx,28
        rep movsb
        mov eax,[lives]
        add al,'0'
        stosb
        mov edi,SYSTEM_WINDOW_TITLE
        lea rsi,[title]
        mov edx,29
        mov eax,SYS_SYSTEM
        syscall
        ret
text:
        mov edi,SYSTEM_DRAW_TEXT
        mov eax,SYS_SYSTEM
        syscall
        ret
show:
        lea rdi,[frame]
        mov esi,CLIENT_X
        mov edx,CLIENT_Y
        mov r10d,X_SIZE
        mov r8d,Y_SIZE
        mov eax,SYS_BLIT
        syscall
        ret

; The original gradient advances its color on every second scanline.
gradient:
        lea rdi,[frame]
        mov edx,Y_SIZE/2
.rows:
        mov ecx,X_SIZE*2
        rep stosd
        add eax,ebx
        dec edx
        jnz .rows
        ret
compose:
        call background
        imul edi,[y],X_SIZE
        add edi,[x]
        lea r8,[frame]
        lea rdi,[r8+rdi*4]
        mov edx,15
        mov eax,0xff0000
.paddle:
        mov ecx,[s_x]
        mov rsi,rdi
        rep stosd
        lea rdi,[rsi+X_SIZE*4]
        add eax,0xf0000f
        dec edx
        jnz .paddle

        imul eax,[level],100
        lea r9,[levels]
        add r9,rax
        mov dword [l_end],1
        mov r10d,10
.row:
        mov r11d,10
.cell:
        movzx eax,byte [r9]
        inc r9
        test eax,eax
        jz .skip
        cmp eax,4
        je .fixed
        mov dword [l_end],0
.fixed:
        dec eax
        imul eax,40*20*4
        lea rsi,[bricks]
        add rsi,rax
        mov rdi,r8
        mov edx,20
        mov ebx,40
        call sprite
.skip:
        add r8,40*4
        dec r11d
        jnz .cell
        add r8,19*X_SIZE*4
        dec r10d
        jnz .row
        ret

paint_ball:
        imul eax,[b_y],X_SIZE
        add eax,[b_x]
        lea rdi,[frame]
        lea rdi,[rdi+rax*4]
        lea rsi,[ball]
        mov edx,10
        mov ebx,10
sprite:
        mov eax,X_SIZE
        sub eax,ebx
        shl eax,2
.row:
        mov ecx,ebx
        rep movsd
        add rdi,rax
        dec edx
        jnz .row
        ret

ball file 'sprites.raw'
bricks = ball+10*10*4
