; Tanks 1.15, Andrey Ignatyev (Andrew_Programmer), 2005.
; Original revisions by Leency, dunkaist and Mario79 (2011).
; Native 64-bit startup, window, input and status display.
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

virtual at 0x100600000
frame rd 640*400
state rb 0x4000+640*400*3+50*1200+512+641+24*1200
digits rb 3
assert $ < 0x1007f0000
end virtual

macro check_position
        cmp esi,620
        ja skip_sprite
        cmp edi,380
        ja skip_sprite
end macro
include 'game.inc'
skip_sprite:
        ret
outside:
        mov ecx,1
        xor edx,edx
        ret

start:
        cld
        and rsp,-16
        lea r15,[state]
        mov rdi,r15
        lea rsi,[initial]
        mov ecx,initial_end-initial
        rep movsb
        lea rsi,[r15+name]
        mov edx,11
        mov edi,SYSTEM_WINDOW_TITLE
        mov eax,SYS_SYSTEM
        syscall
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,640 or (420 shl 16)
        mov edx,100 or (50 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        jns game_start
quit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall

reset_actors:
        lea rsi,[initial+LifesTanks]
        lea rdi,[r15+LifesTanks]
        mov ecx,TANKS_script-LifesTanks
        rep movsb
        xor eax,eax
        mov [r15+end_bum],al
        mov [r15+_dx],eax
        mov [r15+_dy],eax
        mov [r15+time_frame_old],eax
        ret

clock:
        xor edi,edi
        xor esi,esi
        mov eax,SYS_WAIT_EVENT
        syscall
        mov [r15+time],edx
        ret
game_event:
        mov edi,EVENT_KEY
        mov esi,3
        mov eax,SYS_WAIT_EVENT
        syscall
        and eax,EVENT_KEY
        shl eax,1
        ret
read_key:
        mov eax,SYS_READ_KEY
        syscall
        test dl,128
        jnz .ignore
        cmp dl,1
        jne .arrow
        mov ah,27
        ret
.arrow:
        mov ah,176
        cmp dl,75
        je .done
        inc ah
        cmp dl,80
        je .done
        inc ah
        cmp dl,72
        je .done
        inc ah
        cmp dl,77
        je .done
        mov ah,al
.done:
        ret
.ignore:
        xor eax,eax
        ret

present_field:
        lea rsi,[r15+0x4000]
        lea rdi,[frame]
        mov ecx,640*400
.pixel:
        mov eax,[rsi]
        and eax,0xffffff
        stosd
        add rsi,3
        loop .pixel
        lea rdi,[frame]
        mov esi,CLIENT_X
        mov edx,CLIENT_Y+20
        mov r10d,640
        mov r8d,400
        mov eax,SYS_BLIT
        syscall
        ret

macro bar px,py,w,h,ink
        mov esi,(px shl 16)+w
        mov edx,(py shl 16)+h
        mov r10d,ink
        mov edi,SYSTEM_DRAW_RECT
        mov eax,SYS_SYSTEM
        syscall
end macro
macro label_text px,py,ink,source,count
        mov esi,(px shl 16)+py
        mov edx,ink
        lea r10,[r15+source]
        mov r8d,count
        call put_text
end macro
macro value_text px,py,ink
        mov esi,(px shl 16)+py
        mov ebx,ink
        call put_number
end macro
put_number:
        lea r10,[digits]
        mov ecx,3
        mov edi,10
.divide:
        xor edx,edx
        div edi
        add dl,'0'
        mov [r10+rcx-1],dl
        loop .divide
        mov edx,ebx
        mov r8d,3
put_text:
        mov edi,SYSTEM_DRAW_TEXT
        mov eax,SYS_SYSTEM
        syscall
        ret

drawwin:
paint_area:
        bar 0,0,640,20,0
        ret
show_status:
        bar 190,5,196,9,0
        label_text 190,5,0x1ded00,Level,5
        label_text 260,5,0x3558ff,Lifes,5
        label_text 330,5,0xf93500,Score,5
        mov eax,[r15+number_level]
        value_text 225,5,0x1ded00
        movzx eax,byte [r15+LifesPlayer]
        shr eax,2
        value_text 295,5,0x3558ff
        movzx eax,byte [r15+score]
        value_text 365,5,0xf93500
        ret

menu:
        label_text 465,5,0x888888,description,25
.draw:
        bar 238,229,141,20,0xed16
        label_text 255,235,0xff0200,start_menu,11
        mov eax,[r15+number_level]
        value_text 345,235,0xff0200
.wait:
        mov edi,EVENT_KEY
        mov rsi,EVENT_FOREVER
        mov eax,SYS_WAIT_EVENT
        syscall
        call read_key
        cmp ah,27
        je quit
        cmp ah,13
        je .start
        cmp ah,32
        je .start
        cmp ah,176
        jne .right
        dec dword [r15+number_level]
        jmp .wrap
.right:
        cmp ah,179
        jne .wait
        inc dword [r15+number_level]
.wrap:
        and dword [r15+number_level],15
        jmp .draw
.start:
        ret

you_won:
        bar 0,20,640,400,0xc6e9
        label_text 255,190,0xffffff,won1,29
        label_text 255,200,0xffffff,won2,29
        label_text 255,210,0xffffff,won3,29
        mov esi,400
        jmp delay
end_game:
        bar 0,20,640,400,0
        label_text 280,200,0xffffff,game_over,9
        mov esi,350
delay:
        xor edi,edi
        mov eax,SYS_WAIT_EVENT
        syscall
        ret
