; Mega Maze. Original game offsets live in the arena at r15.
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

XFOFS = 10
YFOFS = 55
MSGXO = 32
LEVNUM = 0
MAX_PIXELS = 480000
virtual at 0x100600000
state rb 65536
width rd 1
height rd 1
help_open rb 1
dragging rb 1
digits rb 2
frame rd MAX_PIXELS
assert $ < 0x1007f0000
end virtual

virtual at 32768
drag_flag rb 1
win_flag rb 1
sq_size rd 1
mouse_processed rd 1
mpress_flag rd 1
mouse_x rd 1
mouse_y rd 1
Ces rd 1
pack rd 1
fx rd 1
fy rd 1
lx rd 1
ly rd 1
generator rd 1
cell_count rd 1
levptr rd 1
score rd 1
player rd 1
finish rd 1
stepptr rd 1
cur_step rd 1
jump rd 1
pause_time rd 1
levcount rd 1
area rb 1024
field rb 16384
assert $ < 65536
end virtual
minotaur = finish
teseus = player

macro pusha
        push rax
        push rbx
        push rcx
        push rdx
        push rsi
        push rdi
        push rbp
end macro
macro popa
        pop rbp
        pop rdi
        pop rsi
        pop rdx
        pop rcx
        pop rbx
        pop rax
end macro
macro long_loop target
        local done
        lea ecx,[rcx-1]
        jrcxz done
        jmp target
done:
end macro
macro zero_count target
        local taken,done
        jrcxz taken
        jmp done
taken:  jmp target
done:
end macro

include 'game.inc'
font:   file '../../kernel/desktop/assets/classic-font.raw'
sprites: file 'orient.raw'
hint db 'H Help'
help_title db 'Mega Maze Help - '

start:
        cld
        and rsp,-16
        lea r15,[state]
        mov r14,r15
        neg r14
        mov rdi,r15
        lea rsi,[initial]
        mov ecx,initial_end-initial
        rep movsb
        mov edi,SYSTEM_WINDOW_TITLE
        lea rsi,[r15+header]
        mov edx,9
        mov eax,SYS_SYSTEM
        syscall
        xor edi,edi
        xor esi,esi
        mov eax,SYS_WAIT_EVENT
        syscall
        mov [r15+generator],edx
        mov dword [r15+Ces],40
        xor ebp,ebp
select_game:
        mov dword [r15+levnum],0
        mov esi,[r15+levels+rbp*4]
        xor ecx,ecx
.count:
        movzx eax,byte [r15+rsi]
        test eax,eax
        jz .done
        add esi,eax
        inc ecx
        jmp .count
.done:
        mov [r15+levcount],ecx
restart:
        mov esi,[r15+levels+rbp*4]
        mov ecx,[r15+levnum]
.skip:
        jrcxz .ready
        movzx eax,byte [r15+rsi]
        add esi,eax
        loop .skip
.ready:
        mov byte [dragging],0
        mov word [r15+drag_flag],0
        mov dword [r15+pause_time],40
        xor eax,eax
        lea rdi,[r15+fx]
        mov ecx,(generator-fx)/4
        rep stosd
        lea rdi,[r15+cell_count]
        mov ecx,(pause_time-cell_count)/4
        rep stosd
        call prepare_level
        cmp ebp,11
        jne place
        mov dword [r15+Ces],40
place:
        call resize
        mov eax,[r15+Ces]
        shr eax,2
        sub eax,2
        mov [r15+sq_size],eax
        mov esi,[r15+fx]
        imul esi,[r15+Ces]
        add esi,XFOFS*2+1
        mov eax,180
        cmp esi,eax
        cmovb esi,eax
        mov edx,[r15+fy]
        imul edx,[r15+Ces]
        add edx,YFOFS+11
        cmp byte [help_open],0
        je .game
        mov esi,360
        mov edx,280
.game:
        mov eax,esi
        imul eax,edx
        cmp eax,MAX_PIXELS
        ja .smaller
        cmp edx,712
        ja .smaller
        cmp esi,950
        ja .smaller
        cmp esi,[width]
        jne .place
        cmp edx,[height]
        je redraw
.place:
        mov [width],esi
        mov [height],edx
        shl edx,16
        or esi,edx
        mov edi,SYSTEM_WINDOW_PLACE
        mov edx,50 or (10 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        jns redraw
        mov dword [width],0
.smaller:
        cmp dword [r15+Ces],20
        jbe quit
        sub dword [r15+Ces],5
        jmp place
redraw:
        cmp byte [help_open],0
        jne show_help
        call drwfld
wait_event:
        mov edi,EVENT_KEY or EVENT_POINTER
        mov rsi,EVENT_FOREVER
        cmp byte [dragging],0
        je .wait
        mov esi,2
.wait:
        mov eax,SYS_WAIT_EVENT
        syscall
        test eax,EVENT_KEY
        jz pointer
        mov eax,SYS_READ_KEY
        syscall
        test dl,128
        jnz wait_event
        cmp byte [help_open],0
        jne toggle_help
        cmp dl,1
        je quit
        cmp dl,35
        je toggle_help
        cmp dl,59
        je toggle_help
        cmp dl,15
        je .tab
        cmp dl,73
        je previous
        cmp dl,81
        je next_level
        cmp dl,60
        je next_game
        cmp dl,28
        je restart
        cmp dl,12
        je smaller
        cmp dl,13
        je larger
        movzx eax,al
        cmp dl,14
        jne .arrow
        mov eax,8
        jmp .send
.tab:   mov eax,9
        jmp .send
.arrow:
        mov ebx,176
        cmp dl,75
        je .dir
        inc ebx
        cmp dl,80
        je .dir
        inc ebx
        cmp dl,72
        je .dir
        inc ebx
        cmp dl,77
        jne .send
.dir:   mov eax,ebx
.send:
        mov cl,[r15+win_flag]
        cmp cl,1
        je next_level
        cmp cl,10
        je next_level
        cmp cl,2
        je restart
        jmp send_action
smaller:
        cmp dword [r15+Ces],40
        jbe wait_event
        sub dword [r15+Ces],5
        jmp place
larger:
        cmp ebp,10
        je wait_event
        cmp ebp,11
        je wait_event
        cmp dword [r15+Ces],80
        jae wait_event
        add dword [r15+Ces],5
        jmp place

pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        movzx ebx,ax
        shr eax,16
        test edx,POLL_PRESS
        jz .drag
        cmp byte [help_open],0
        jne toggle_help
        cmp ebx,XFOFS
        jb wait_event
        cmp eax,25
        jb wait_event
        cmp eax,38
        jb next_game
        cmp eax,40
        jb wait_event
        cmp eax,53
        jae .field
        cmp ebx,21
        jb previous
        cmp ebx,34
        jb next_level
        add ebx,48
        cmp ebx,[width]
        jae toggle_help
        jmp wait_event
.drag:
        cmp byte [dragging],0
        je wait_event
        test dl,1
        jnz .field
        mov byte [dragging],0
        mov dword [r15+mpress_flag],0
        mov eax,-2
        jmp send_action
.field:
        sub eax,YFOFS
        jb wait_event
        sub ebx,XFOFS
        jb wait_event
        xor edx,edx
        div dword [r15+Ces]
        cmp eax,[r15+fy]
        jae wait_event
        mov ecx,eax
        mov eax,ebx
        xor edx,edx
        div dword [r15+Ces]
        cmp eax,[r15+fx]
        jae wait_event
        mov edx,-1
        cmp byte [dragging],0
        je .press
        cmp [r15+mouse_y],ecx
        jne .move
        cmp [r15+mouse_x],eax
        je wait_event
        jmp .move
.press:
        cmp byte [r15+drag_flag],0
        je .move
        mov byte [dragging],1
        dec edx
.move:
        mov [r15+mouse_y],ecx
        mov [r15+mouse_x],eax
        mov dword [r15+mpress_flag],1
        mov eax,edx
send_action:
        mov dword [r15+jump],1
        cmp ebp,4
        jne .dispatch
        cmp eax,-1
        je .dispatch
        cmp eax,176
        jb .dispatch
        cmp dword [r15+player],-1
        je wait_event
.dispatch:
        call key_handler
        cmp dword [r15+jump],2
        je restart
        cmp dword [r15+jump],0
        je wait_event
        jmp redraw

toggle_help:
        xor byte [help_open],1
        jmp place
next_game:
        inc ebp
        cmp ebp,13
        jb select_game
        xor ebp,ebp
        jmp select_game
previous:
        cmp dword [r15+levcount],0
        je restart
        dec dword [r15+levnum]
        jns restart
        mov eax,[r15+levcount]
        dec eax
        mov [r15+levnum],eax
        jmp restart
next_level:
        inc dword [r15+levnum]
        mov eax,[r15+levnum]
        cmp eax,[r15+levcount]
        jb restart
        mov dword [r15+levnum],0
        jmp restart
quit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall

delay:
        pusha
        mov esi,[r15+pause_time]
        xor edi,edi
        mov eax,SYS_WAIT_EVENT
        syscall
        popa
        ret

clear:
        lea rdi,[frame]
        mov ecx,[width]
        imul ecx,[height]
        mov eax,0xc0c0c0
        rep stosd
        ret

present:
        lea rdi,[frame]
        mov esi,CLIENT_X
        mov edx,CLIENT_Y
        mov r10d,[width]
        mov r8d,[height]
        mov eax,SYS_BLIT
        syscall
        ret

show_help:
        call clear
        mov ebx,8 shl 16+8
        mov ecx,0xffffff
        lea rdx,[help_title]
        mov esi,17
        call text
        mov ecx,ebp
        mov edx,game_names+4
        call get_mstr
        sub esi,2
        lea rdx,[r15+rdx]
        mov ebx,110 shl 16+8
        mov ecx,0xffffff
        call text
        mov edx,[r15+help_msg+rbp*4]
        lea rdx,[r15+rdx]
        mov ebx,10 shl 16+30
        mov ecx,0xff
.next:
        mov esi,[rdx]
        cmp esi,-1
        je .end
        add rdx,4
        call text
        add rdx,rsi
        add ebx,12
        jmp .next
.end:
        call present
        jmp wait_event

drwfld:
        pusha
        call clear
        mov ebx,XFOFS shl 16
        add ebx,[width]
        sub ebx,2*XFOFS
        mov ecx,25 shl 16+13
        mov edx,0xe0e0e0
        mov eax,13
        call primitive
        mov ebx,XFOFS shl 16+11
        mov ecx,40 shl 16+13
        call primitive
        add ebx,13 shl 16
        call primitive
        mov ecx,ebp
        mov edx,game_names+4
        call get_mstr
        lea rdx,[r15+rdx]
        mov ebx,(XFOFS+2) shl 16+28
        mov ecx,0x8000
        call text
        imul esi,6
        add esi,XFOFS+15
        shl esi,16
        lea edx,[rsi+28]
        mov eax,47
        mov ebx,0x20000
        mov ecx,[r15+levnum]
        mov esi,0x8000
        call primitive
        mov ebx,(XFOFS+3) shl 16+43
        mov ecx,0x108000
        lea rdx,[r15+next_msg]
        mov esi,3
        call text
        mov ebx,[width]
        sub ebx,46
        shl ebx,16
        add ebx,43
        lea rdx,[hint]
        mov esi,6
        call text
        call draw_field
        call draw_more
        movzx ecx,byte [r15+win_flag]
        test ecx,ecx
        jz .end
        mov edx,msgs+4
        call get_mstr
        lea rdx,[r15+rdx]
        mov ebx,(XFOFS+MSGXO) shl 16+42
        mov ecx,0xff
        call text
.end:
        call present
        popa
        ret

; The game engines submit packed rectangle, line and decimal commands.
; Compose them into one BGRX frame, including the original 6x9 font.
primitive:
        pusha
        cmp eax,47
        je .number
        mov r8d,ebx
        shr r8d,16
        mov r9d,ecx
        shr r9d,16
        movzx ebx,bx
        movzx ecx,cx
        cmp eax,38
        jne .rect
        cmp ebx,r8d
        jae .x
        xchg ebx,r8d
.x:
        cmp ecx,r9d
        jae .y
        xchg ecx,r9d
.y:
        sub ebx,r8d
        inc ebx
        sub ecx,r9d
        inc ecx
.rect:
        lea eax,[r8+rbx]
        cmp eax,[width]
        ja .end
        lea eax,[r9+rcx]
        cmp eax,[height]
        ja .end
        test ecx,ecx
        jz .end
        mov esi,[width]
        imul r9d,esi
        add r9d,r8d
        lea rdi,[frame]
        lea rdi,[rdi+r9*4]
        sub esi,ebx
        mov eax,edx
        and eax,0xffffff
        mov edx,ecx
.row:
        mov ecx,ebx
        rep stosd
        lea rdi,[rdi+rsi*4]
        dec edx
        jnz .row
.end:
        popa
        ret
.number:
        mov eax,ecx
        mov r8d,esi
        mov esi,ebx
        shr esi,16
        mov ebx,edx
        mov ecx,esi
        lea rdi,[digits]
        mov r9d,10
.divide:
        xor edx,edx
        div r9d
        add dl,'0'
        mov [rdi+rcx-1],dl
        loop .divide
        mov rdx,rdi
        mov ecx,r8d
        and ecx,0xffffff
        call text
        jmp .end

text:
        pusha
        test esi,esi
        jz .end
        movzx eax,bx
        shr ebx,16
        lea edi,[rax+9]
        cmp edi,[height]
        ja .end
        imul eax,[width]
        lea rdi,[frame]
        lea rdi,[rdi+rax*4]
        lea r10,[font]
.char:
        lea eax,[rbx+6]
        cmp eax,[width]
        ja .end
        movzx eax,byte [rdx]
        inc rdx
        imul eax,9
        lea r8,[r10+rax]
        lea r9,[rdi+rbx*4]
        mov r11d,9
.row:
        movzx eax,byte [r8]
        inc r8
        xor r12d,r12d
.bit:
        shr eax,1
        jnc .skip
        mov [r9+r12*4],ecx
.skip:
        inc r12d
        cmp r12d,6
        jb .bit
        mov eax,[width]
        lea r9,[r9+rax*4]
        dec r11d
        jnz .row
        add ebx,6
        dec esi
        jnz .char
.end:
        popa
        ret

out_image:
        pusha
        call get_xy
        movzx eax,word [r15+lx+2]
        movzx ecx,word [r15+ly+2]
        inc eax
        inc ecx
        lea edx,[rax+38]
        cmp edx,[width]
        ja .end
        lea edx,[rcx+38]
        cmp edx,[height]
        ja .end
        cmp ebx,12
        jae .end
        imul ecx,[width]
        add eax,ecx
        lea rdi,[frame]
        lea rdi,[rdi+rax*4]
        imul ebx,38*38*4
        lea rsi,[sprites]
        add rsi,rbx
        mov edx,[width]
        sub edx,38
        mov eax,38
.row:
        mov ecx,38
        rep movsd
        lea rdi,[rdi+rdx*4]
        dec eax
        jnz .row
.end:
        popa
        ret
