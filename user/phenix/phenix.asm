; Phoenix, Pavlushin Evgeni, 2004. AMD64 port of the ASCL game.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 650
WINDOW_CLIENT_HEIGHT = 464
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/canvas.inc'
include '../common/text6.inc'
include '../common/ascl-random.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
sprites file 'sprites.raw'
wtitle db 'Phoenix for KOS'
cl_White = 0xffffff
cl_Black = 0
cl_Grey = 0x888888
cl_Red = 0xff0000
cl_Lime = 0x00ff00
cl_Blue = 0x0000ff
cl_Yellow = 0xffff00
cl_Cyan = 0x00ffff
cl_Green = 0x00af00
key_Right = 77
key_Left = 75
key_Up = 72
key_Down = 80
key_Space = 57

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
seed1 rw 1
seed2 rw 1
digits rb 6
page rd 1
count_buttons rd 1
buttons rd 3*5
state = $
end virtual

macro array_processing list,procname
        local step
        lea rdi,[list]
        mov r12d,max_#list
step:
        push rdi
        call procname
        pop rdi
        add rdi,20
        dec r12d
        jnz step
end macro

macro find_free list
        local again,done
        lea rdi,[list]
        mov r10d,max_#list
again:
        cmp dword [rdi+8],0
        je done
        add rdi,20
        dec r10d
        jnz again
        stc
done:
end macro

macro random bound,dest
        push rcx
        push rdx
        push rbx
        push rsi
        push rdi
        mov ecx,bound
        ; Zero modulus in the original nuke loop returns zero.
        cmp ecx,1
        adc ecx,0
        call ascl_random
        pop rdi
        pop rsi
        pop rbx
        pop rdx
        pop rcx
        mov dest,eax
end macro

macro draw_sprite idx,px,py
        mov eax,idx
        mov ecx,px
        mov edx,py
        add ecx,5
        add edx,24
        call blit_sprite
end macro
macro icon px,py,idx
        mov eax,idx
        mov ecx,px
        mov edx,py
        call blit_sprite
end macro
macro draw_frect px,py,w,h,color
        canvas_box px,py,w,h,color
end macro
macro draw_number source,px,py,color,format
        mov eax,source
        mov ecx,(format) shr 16
        lea r8,[frame+(py)*STRIDE+(px)*4]
        mov ebx,color
        call number
end macro
macro banner px,py,t,color,scale
        local txt,paint
        jmp paint
txt db t,0
paint:
        lea rsi,[txt]
        lea r8,[frame+(py)*STRIDE+(px)*4]
        mov ebx,color
        mov r10d,scale
        call scaled_text
end macro
macro draw_button id,px,py,w,h,t,n,background,color
        lea rdx,[buttons]
        imul eax,[count_buttons],20
        inc dword [count_buttons]
        mov dword [rdx+rax],px
        mov dword [rdx+rax+4],py
        mov dword [rdx+rax+8],w
        mov dword [rdx+rax+12],h
        mov dword [rdx+rax+16],id
        draw_frect px,py,w,h,background
        banner (px)+((w)-6*(n))/2,(py)+((h)-7)/2,t,color,1
end macro

include 'game.inc'
assert state_end < 0x1007f0000

; Fixed 32 by 32 hit boxes. The original packs X and Y in each doubleword.
collide:
        movsx edx,ax
        movsx ebx,cx
        sub edx,ebx
        add edx,31
        cmp edx,63
        jae .done
        sar eax,16
        sar ecx,16
        sub eax,ecx
        add eax,31
        cmp eax,63
.done:
        ret

collide_all:
        lea rsi,[particles]
        mov r13d,max_particles
.next:
        cmp dword [rsi+8],0
        je .skip
        array_processing objects,objects_and_particles_hit_handling
.skip:
        add rsi,particle_size
        dec r13d
        jnz .next
        ret

clear_field:
        lea rdi,[frame+24*STRIDE]
        mov eax,0x070707
        mov ecx,440*CLIENT_W
        rep stosd
        ret

blit_sprite:
        cmp ecx,CLIENT_W-32
        ja .done
        cmp edx,CLIENT_H-32
        ja .done
        shl eax,12
        lea rsi,[sprites]
        add rsi,rax
        lea rdi,[frame]
        imul edx,STRIDE
        add rdi,rdx
        lea rdi,[rdi+rcx*4]
        mov edx,32
.row:
        mov ecx,32
.pixel:
        lodsd
        test eax,eax
        jz .skip
        mov [rdi],eax
.skip:
        add rdi,4
        loop .pixel
        add rdi,STRIDE-128
        dec edx
        jnz .row
.done:
        ret

number:
        lea rsi,[digits]
        mov byte [rsi+rcx],0
        mov edi,10
.next:
        xor edx,edx
        div edi
        add dl,'0'
        mov [rsi+rcx-1],dl
        loop .next
        jmp draw_text6

scaled_text:
        cmp r10d,1
        je draw_text6
.char:
        lodsb
        test al,al
        jz .done
        movzx eax,al
        imul eax,9
        lea r9,[font6]
        add r9,rax
        mov rdi,r8
        mov r11d,9
.row:
        mov ebp,r10d
.repeat:
        movzx edx,byte [r9]
        push rdi
        mov eax,ebx
        mov r14d,6
.bit:
        mov ecx,r10d
        shr edx,1
        jnc .skip
        rep stosd
        jmp .next
.skip:
        lea rdi,[rdi+rcx*4]
.next:
        dec r14d
        jnz .bit
        pop rdi
        add rdi,STRIDE
        dec ebp
        jnz .repeat
        inc r9
        dec r11d
        jnz .row
        imul eax,r10d,24
        add r8,rax
        jmp .char
.done:
        ret

draw_help:
        draw_frect 40,50,580,380,cl_Grey
        lea rsi,[helptext]
        lea r12,[frame+90*STRIDE+180*4]
        mov ebp,31
.line:
        mov r8,r12
        mov ebx,cl_White
        call draw_text6
        add r12,10*STRIDE
        dec ebp
        jnz .line
        lea r12,[img_offset]
        mov ebp,7
        mov r13d,90
.icon:
        mov eax,[r12+rbp*4-4]
        mov ecx,90
        mov edx,r13d
        call blit_sprite
        add r13d,40
        dec ebp
        jnz .icon
        draw_button 5,500,400,80,14,'< BACK',6,cl_DarkRed,cl_Black
        ret

start:
        cld
        and rsp,-16
        mov edi,SYSTEM_WINDOW_TITLE
        lea rsi,[wtitle]
        mov edx,15
        mov eax,SYS_SYSTEM
        syscall
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,CLIENT_W or (CLIENT_H shl 16)
        mov edx,100 or (50 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js close_app
        mov word [seed1],0x4321
        mov word [seed2],0x1234
menu:
        lea rdi,[state]
        xor eax,eax
        mov ecx,state_end-state
        rep stosb
        mov eax,1
        jmp switch
help:
        mov eax,2
        jmp switch
set_game_window:
        mov eax,3
        jmp switch
set_game_over_window_from_call:
        add rsp,8
        mov eax,4
        jmp switch
set_end_level_window_from_call:
        add rsp,8
        mov eax,5
        jmp switch
set_final_screen_window_from_call:
        add rsp,8
final:
        mov eax,6
switch:
        mov [page],eax
        lea rdi,[frame]
        xor eax,eax
        mov ecx,CLIENT_W*CLIENT_H
        rep stosd
render:
        mov dword [count_buttons],0
        mov eax,[page]
        lea rdx,[draw_table]
        call qword [rdx+rax*8-8]
        call present_canvas
wait_event:
        mov rsi,EVENT_FOREVER
        cmp dword [page],3
        jne .other
        cmp dword [pause_on],0
        jne .wait
        mov esi,2
        jmp .wait
.other:
        cmp dword [page],6
        jne .wait
        mov esi,1
.wait:
        mov edi,EVENT_MASK or EVENT_FOCUS_LOST
        mov eax,SYS_WAIT_EVENT
        syscall
        test eax,eax
        jz render
        test eax,EVENT_FOCUS_LOST
        jz .key
        call release_keys
        jmp wait_event
.key:
        test eax,EVENT_KEY
        jz pointer
        mov eax,SYS_READ_KEY
        syscall
        cmp dl,1
        je close_app
        cmp dword [page],3
        je .play
        cmp dl,28
        jne wait_event
        cmp dword [page],1
        je start_game
        cmp dword [page],4
        je restart_lev
        cmp dword [page],5
        je next_level
        jmp menu
.play:
        cmp dl,25+128
        jne .debug
        not dword [pause_on]
        jmp wait_event
.debug:
        cmp dl,17
        je final
        cmp dl,30
        jne .half
        mov dword [player_hp],10000
.half:
        cmp dl,18
        jne .update
        shr dword [player_hp],1
.update:
        movzx eax,dl
        and eax,127
        lea rdi,[keymap]
        test dl,128
        setz byte [rdi+rax]
        jz render
        jmp wait_event

pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        test edx,POLL_PRESS
        jz wait_event
        movzx ebx,ax
        shr eax,16
        mov ecx,[count_buttons]
        lea rdi,[buttons]
.next:
        test ecx,ecx
        jz wait_event
        mov edx,ebx
        sub edx,[rdi]
        cmp edx,[rdi+8]
        jae .skip
        mov edx,eax
        sub edx,[rdi+4]
        cmp edx,[rdi+12]
        jae .skip
        mov eax,[rdi+16]
        lea rdx,[actions]
        jmp qword [rdx+rax*8-16]
.skip:
        add rdi,20
        dec ecx
        jmp .next

release_keys:
        lea rdi,[keymap]
        mov ecx,32
        xor eax,eax
        rep stosd
        ret
close_app:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
victory:
        call draw_final_screen_window
        banner logo_x,logo_y,'YOU WON!',cl_White,5
        draw_button 5,(screen_w/2)-40+5,300,80,14,'BACK TO MENU',12,cl_DarkRed,cl_Black
        ret
actions dq close_app,start_game,help,menu,next_level,restart_lev
draw_table dq draw_main_window,draw_help,draw_game_window,draw_game_over_window,draw_end_level_window,victory
