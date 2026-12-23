; Soft landing. Original aircraft, city, explosion and gun routines from
; programs/games/bomber/bomber.asm, adapted to native AMD64 by gen-bomber.py.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/native-calls.inc'
include 'platform.inc'

; The game routines can call out with arbitrary stack alignment. Restore
; their packed coordinates and loop counters after each SysV call.
macro save_operands
        push rcx
        push rdx
        push rsi
        push rdi
        push r12
        mov r12,rsp
        and rsp,-16
end macro
macro restore_operands
        mov rsp,r12
        pop r12
        pop rdi
        pop rsi
        pop rdx
        pop rcx
end macro
macro play id,gain
        save_operands
        mov edi,id
        mov esi,gain
        mov edx,[r15+_set_volume]
        call play_sound
        restore_operands
end macro
macro stop slot
        push rax
        save_operands
        mov edi,slot
        call stop_sound
        restore_operands
        pop rax
end macro
paint:
        push rax
        save_operands
        mov edi,eax
        mov esi,ebx
        xchg edx,ecx
        mov r8,r15
        call draw
        restore_operands
        pop rax
        ret
clamp_column:
        test eax,eax
        jns .upper
        xor eax,eax
.upper:
        cmp eax,31
        jle .done
        mov eax,31
.done:  ret
memset:
        mov r8,rdi
        mov eax,esi
        mov ecx,edx
        rep stosb
        mov rax,r8
        ret

include 'game.inc'
virtual at voices+1024
state rb state_end-state_initial
if $ > 0x1007f0000
        err 'Bomber state overlaps user stack'
end if
end virtual

draw_window:
        lea rdi,[frame]
        mov ecx,WINDOW_WIDTH*WINDOW_HEIGHT
        mov eax,BACK_COLOR
        rep stosd
        ret

start:
        cld
        and rsp,-16
        lea r15,[state]
        mov rdi,r15
        lea rsi,[state_initial]
        mov ecx,state_end-state_initial
        rep movsb
        mov dword [r15+_flag_bomberdatabin_ok],1
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,WINDOW_WIDTH or (WINDOW_HEIGHT shl 16)
        mov edx,100 or (100 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js close_button
        set_native_caption caption
        call draw_window
        call draw_intro
        call clock_ticks
        mov r14d,eax
show_frame:
        mov edi,WINDOW_WIDTH
        mov esi,WINDOW_HEIGHT
        call present
wait_input:
        mov edi,EVENT_KEY
        mov rsi,EVENT_FOREVER
        cmp dword [r15+_game_state],1
        jne .wait
        call mix
        mov edi,EVENT_KEY
        mov esi,1
.wait:
        mov eax,SYS_WAIT_EVENT
        syscall
        mov r13d,edx
        test eax,EVENT_KEY
        jz .advance
        call key_event
        test ah,0x80
        jnz .advance
        call handle_key
        cmp dword [r15+_game_state],1
        jne show_frame
.advance:
        cmp dword [r15+_game_state],1
        jne wait_input
        mov eax,r13d
        sub eax,r14d
        cmp eax,[r15+_delay]
        jbe wait_input
        mov r14d,r13d
        call timer_x2
        call timer_x4
        cmp dword [r15+_plane_health],0
        jle .no_plane
        call flight_control_plane
        call plane_interaction
        call draw_plane
.no_plane:
        call draw_plane_health
        call bomb_proc
        call bang_proc
        call ground_draw
        call city_draw
        call ackack_draw
        call ackack_bullet_proc
        call game_over_timer
        jmp show_frame
close_button:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall

caption db 'Soft landing'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
align 4
samples file 'sounds.pcm'
if $ > 0x100600000
        err 'Bomber image overlaps writable memory'
end if
