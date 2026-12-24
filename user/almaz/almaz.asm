; DUNGEON (Almaz) by RU095@YANDEX.RU. Native window, input and rasterizer.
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
state rb 4096
seed rw 2
frame rd 512*512
assert $ < 0x1007f0000
end virtual

img_area = 19
img_area2 = 20
img_area3 = 21
img_lestniza = 22
img_water1 = 23
img_water2 = 24
img_door1 = 25
img_door2 = 26
macro tile index
        mov r12d,index
        mov edx,[rbp+perem1]
        mov ecx,[rbp+perem2]
        call paint
end macro
include 'game.inc'

start:
        cld
        and rsp,-16
        lea rbp,[state]
        call reset_game
        mov edi,SYSTEM_WINDOW_TITLE
        lea rsi,[title]
        mov edx,title_end-title
        mov eax,SYS_SYSTEM
        syscall
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,512 or (512 shl 16)
        mov edx,100 or (50 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js quit
        call timer
.next:
        call draw_subimage
.wait:
        mov edi,EVENT_KEY
        mov esi,2
        mov eax,SYS_WAIT_EVENT
        syscall
        test eax,EVENT_KEY
        jz .next
        mov eax,SYS_READ_KEY
        syscall
        test dl,128
        jnz .wait
        cmp dl,1
        je quit
        mov ah,120
        cmp dl,45
        je .shoot
        mov ah,122
        cmp dl,44
        je .shoot
        mov eax,1
        cmp dl,75
        je .move
        inc eax
        cmp dl,80
        je .move
        inc eax
        cmp dl,72
        je .move
        inc eax
        cmp dl,77
        jne .wait
.move:
        mov [rbp+v_mov2],eax
        jmp .next
.shoot:
        call fire
        jmp .next
quit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall

; Restore the opening map and its fixed enemy after completing the last
; level. The first reload map differs from the original opening layout.
reset_game:
        mov rdi,rbp
        lea rsi,[initial]
        mov ecx,initial_end-initial
        rep movsb
        mov dword [rbp+hiro_lab],225
        mov dword [seed],0x12344321
        ret

check_gems:
        cmp dword [rbp+numer_level],9
        je .last
        cmp ax,11
        ret
.last:
        cmp ax,10
        ret

; Copy exactly one of the ten 256-byte maps. The old loop used the
; absolute source end as a destination count, overwriting later levels.
copy_map:
        lea rsi,[rbp+Dangeon2]
        mov eax,[rbp+delta_level]
        add rsi,rax
        lea rdi,[rbp+Dangeon]
        mov ecx,32
        rep movsq
        ret

; Same two-word PRNG as ASCL.INC.
random:
        push rbx
        push rcx
        push rdx
        push rsi
        push rdi
        mov cx,ax
        mov ax,[seed]
        mov bx,[seed+2]
        mov si,ax
        mov di,bx
        mov dl,ah
        mov ah,al
        mov al,bh
        mov bh,bl
        xor bl,bl
        rcr dl,1
        rcr ax,1
        rcr bx,1
        add bx,di
        adc ax,si
        add bx,0x62e9
        adc ax,0x3619
        mov [seed],bx
        mov [seed+2],ax
        xor dx,dx
        div cx
        movzx eax,dx
        pop rdi
        pop rsi
        pop rdx
        pop rcx
        pop rbx
        ret

shot_note:
        mov esi,9
        mov edx,15
        jmp note
gem_note:
        mov esi,3
        mov edx,9
note:
        mov edi,SYSTEM_SPEAKER_NOTE
        mov eax,SYS_SYSTEM
        syscall
        ret
delay:
        xor edi,edi
        mov eax,SYS_WAIT_EVENT
        syscall
        ret

animashka:
        mov edx,[rbp+X_anime]
        mov ecx,[rbp+Y_anime]
paint:
        cmp edx,480
        ja .done
        cmp ecx,480
        ja .done
        lea rdi,[frame]
        shl ecx,9
        add ecx,edx
        lea rdi,[rdi+rcx*4]
        lea rsi,[sprites]
        mov eax,r12d
        shl eax,12
        add rsi,rax
        mov edx,32
        cmp r12d,19
        jb .masked
.row:
        mov ecx,16
        rep movsq
        add rdi,480*4
        dec edx
        jnz .row
        ret
.masked:
        mov ecx,32
.pixel:
        lodsd
        and eax,0xffffff
        cmp eax,0xffffff
        je .skip
        mov [rdi],eax
.skip:
        add rdi,4
        dec ecx
        jnz .pixel
        add rdi,480*4
        dec edx
        jnz .masked
.done:
        ret

draw_shot:
        mov edx,[rbp+X_bul]
        mov ecx,[rbp+Y_bul]
        cmp edx,504
        ja .done
        cmp ecx,508
        ja .done
        lea rdi,[frame]
        shl ecx,9
        add ecx,edx
        lea rdi,[rdi+rcx*4]
        lea rsi,[sprites+27*4096]
        mov edx,4
.row:
        mov ecx,4
        rep movsq
        add rdi,504*4
        dec edx
        jnz .row
.done:
        ret

splash:
        lea rdi,[frame+(32*512+32)*4]
        lea r8,[sprites+27*4096+128]
        lea rsi,[r8+1024]
        mov edx,448
.row:
        mov ecx,448
.pixel:
        movzx eax,byte [rsi]
        inc rsi
        mov eax,[r8+rax*4]
        stosd
        dec ecx
        jnz .pixel
        add rdi,64*4
        dec edx
        jnz .row
        ret
present:
        lea rdi,[frame]
        mov esi,CLIENT_X
        mov edx,CLIENT_Y
        mov r10d,512
        mov r8d,512
        mov eax,SYS_BLIT
        syscall
        ret

title db 'DUNGEON for KolibriOS RU095@YANDEX.RU z/x - shoot'
title_end:
sprites:
        file 'sprites.raw'
