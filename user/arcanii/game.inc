; Generated from Arcanoid II by jj (Jacek Jerzy Malinowski).
; tools/gen-arcanii.py preserves the game tables, physics and artwork.
X_SIZE equ 400
Y_SIZE equ 300
MAX_LEVEL equ 5
BACK_CL equ 0x00EFEF
background:
        cmp dword [level],0
        jne .no_0
        mov eax,0xFF
        mov ebx,0xFEFF
        jmp .g_ok
.no_0:
        cmp dword [level],1
        jne .no_1
        mov eax,BACK_CL
        mov ebx,0xFFFF
        jmp .g_ok
.no_1:
        cmp dword [level],2
        jne .no_2
        mov eax,0xFF0000
        mov ebx,0xFF00FF
        jmp .g_ok
.no_2:
        mov eax,BACK_CL
        mov ebx,0xFFFF
.g_ok:
        jmp gradient
move_ball:
        cmp dword [mode],1
        jne .no_go
        mov eax,[v_x]
        add dword [b_x],eax
        mov eax,[v_y]
        add dword [b_y],eax
        jmp .go
.no_go:
        mov eax,[x]
        mov ebx,[s_x]
        shr ebx,1
        add eax,ebx
        mov dword [b_x],eax
        mov eax,[y]
        sub eax,10
        mov dword [b_y],eax
        mov dword [v_x],1
        mov dword [v_y],-1
.go:
        cmp dword [b_x],0x7FFFFFFF
        jb .b_ok2
        mov dword [b_x],0
        mov eax,0
        sub eax,[v_x]
        mov [v_x],eax
.b_ok2:
        cmp dword [b_x],X_SIZE-10
        jb .b_ok1
        mov dword [b_x],X_SIZE-11
        mov eax,0
        sub eax,[v_x]
        mov [v_x],eax
.b_ok1:
        cmp dword [b_y],0x7FFFFFFF
        jb .b_ok3
        mov dword [b_y],0
        mov eax,0
        sub eax,[v_y]
        mov [v_y],eax
.b_ok3:
        cmp dword [b_y],Y_SIZE-10
        jb .b_ok4
        mov dword [mode],0
        cmp dword [lives],0
        jne .end_if5
        mov dword [mode],4
        ret
.end_if5:
        dec dword [lives]
.end_else4:
        call update_title
.b_ok4:
        ret
MAX_SPEED equ 3
do_tests:
        mov eax,[b_x]
        add eax,10
        cmp eax,[x]
        jb .skip
        mov eax,[b_x]
        mov ebx,[s_x]
        add ebx,[x]
        cmp eax,ebx
        ja .skip
        mov eax,[b_y]
        add eax,10
        cmp eax,[y]
        jb .skip
        sub eax,15
        cmp eax,[y]
        ja .skip
        cmp dword [v_y],0x7FFFFF
        ja .skip
        cmp dword [v_y],MAX_SPEED
        ja .skip_s
        inc dword [speed_t]
        cmp dword [speed_t],5
        jb .skip_s
        inc dword [v_y]
        mov dword [speed_t],0
.skip_s:
        inc dword [speed_t]
        mov eax,0
        sub eax,[v_y]
        mov [v_y],eax
        mov eax,[b_x]
        sub eax,[x]
        sub eax,5
        mov ecx,eax
        cmp eax,100
        jbe .end_if3
        mov eax,0
        sub eax,[v_x]
        mov [v_x],eax
        jmp .skip
.end_if3:
        cmp eax,20
        jbe .end_if2
        sub eax,20
        shr eax,2
        mov [v_x],eax
        jmp .skip
.end_if2:
        mov ebx,20
        sub ebx,ecx
        shr ebx,2
        mov dword [v_x],0
        sub dword [v_x],ebx
.skip:
        mov dword [coliz],0
        call colision
        cmp dword [coliz],1
        jne .end_if6
        ret
.end_if6:
        add dword [b_x],10
        call colision
        sub dword [b_x],10
        cmp dword [coliz],1
        jne .end_if7
        ret
.end_if7:
        add dword [b_y],10
        call colision
        sub dword [b_y],10
        cmp dword [coliz],1
        jne .end_if8
        ret
.end_if8:
        add dword [b_x],10
        add dword [b_y],10
        call colision
        sub dword [b_x],10
        sub dword [b_y],10
        cmp dword [coliz],1
        jne .end_if9
        ret
.end_if9:
        ret
colision:
        lea rsi,[levels]
        mov eax,[level]
        mov bx,100
        mul bx
        add rsi,rax
        xor edx,edx
        mov eax,[b_x]
        mov ebx,40
        div ebx
        mov ecx,eax
        push rdx
        xor edx,edx
        mov eax,[b_y]
        mov ebx,20
        div ebx
        push rdx
        cmp eax,9
        ja .ok2
        mov ebx,10
        mul ebx
        add eax,ecx
        add rsi,rax
        cmp byte [rsi],0
        je .ok2
        cmp byte [rsi],4
        je .end_if1
        dec byte [rsi]
.end_if1:
        mov dword [coliz],1
        pop rbx
        pop rax
        cmp ecx,8
        jb .inv
        cmp ecx,33
        ja .inv
        jmp .no_inv
.inv:
        mov eax,0
        sub eax,[v_x]
        mov [v_x],eax
.no_inv:
        cmp ebx,6
        jb .inv_y
        cmp ebx,14
        ja .inv_y
        jmp .no_ok
.inv_y:
        mov eax,0
        sub eax,[v_y]
        mov [v_y],eax
.no_ok:
        jmp .ok
.ok2:
        pop rax
        pop rax
.ok:
        ret
GAMEOVER db 'G  A  M  E    O  V  E  R', 0
HEADER  db 'ARCANOID II          LIVES: ?    ', 0
VERSION db 'ARCANOID II',0
AUTHOR db 'by jj (jacek jerzy malinowski)',0
CHANGE_SPEED db 'F2 dec speed   F3 inc speed',0
THANKS_FOR_PLAYING db 'Thanks for playing', 0
PRESS_SPACE db 'press SPACE to start',0
LEVEL db 'LEVEL',0
seed_data:
lives = state + ($ - seed_data)
        dd 5
mode = state + ($ - seed_data)
        dd 0
l_end = state + ($ - seed_data)
        dd 0
x = state + ($ - seed_data)
        dd 20
y = state + ($ - seed_data)
        dd Y_SIZE-20
s_x = state + ($ - seed_data)
        dd 40
b_x = state + ($ - seed_data)
        dd 100
b_y = state + ($ - seed_data)
        dd 250
v_y = state + ($ - seed_data)
        dd 0
v_x = state + ($ - seed_data)
        dd 3
speed_t = state + ($ - seed_data)
        dd 0
del = state + ($ - seed_data)
        dd 1
coliz = state + ($ - seed_data)
        dd 0
level = state + ($ - seed_data)
        dd 0
levels = state + ($ - seed_data)
        db 0,0,0,0,0,0,0,0,0,0
        db 0,4,0,0,4,4,0,0,0,4
        db 4,0,4,0,4,0,4,0,4,0
        db 4,0,4,0,4,0,4,0,4,0
        db 4,4,4,0,4,4,0,0,4,0
        db 4,0,4,0,4,0,4,0,4,0
        db 4,0,4,0,4,0,4,0,0,4
        db 0,0,0,0,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,0
        db 1,1,1,1,1,1,1,1,1,1
        db 0,3,0,0,3,3,0,0,0,3
        db 3,0,3,0,3,0,3,0,3,0
        db 3,0,3,0,3,0,3,0,3,0
        db 3,3,3,0,3,3,0,0,3,0
        db 3,0,3,0,3,0,3,0,3,0
        db 3,0,3,0,3,0,3,0,0,3
        db 2,2,2,2,2,2,2,2,2,2
        db 1,1,1,1,1,1,1,1,1,1
        db 1,1,1,1,1,1,1,1,1,1
        db 3,3,3,3,0,0,3,3,3,3
        db 3,1,1,1,0,0,1,1,1,3
        db 3,1,2,1,3,3,1,2,1,3
        db 0,1,0,1,3,3,1,0,1,0
        db 2,1,2,1,1,1,1,2,1,2
        db 0,1,0,1,2,2,1,0,1,0
        db 2,1,2,1,1,1,1,2,1,2
        db 0,1,0,1,1,1,1,0,1,0
        db 0,0,0,1,0,0,1,0,0,0
        db 0,0,0,1,0,0,1,0,0,0
        db 1,2,3,1,2,3,1,3,2,1
        db 2,3,1,2,3,1,3,3,1,2
        db 3,1,2,3,1,2,3,1,2,3
        db 1,2,3,1,2,3,1,3,2,1
        db 2,3,1,2,3,1,3,3,1,2
        db 3,1,2,3,1,2,3,1,2,3
        db 1,2,1,2,1,2,1,2,1,2
        db 1,0,1,0,1,0,1,0,1,0
        db 0,0,3,0,0,0,0,3,0,0
        db 0,0,3,0,0,0,0,3,0,0
        db 0,0,0,1,1,1,1,0,0,0
        db 0,0,1,2,2,2,2,1,0,0
        db 1,1,1,2,2,2,2,1,1,1
        db 1,0,1,0,2,2,0,1,0,1
        db 0,1,1,2,2,2,2,1,1,0
        db 0,0,1,2,2,2,2,1,0,0
        db 0,0,1,2,2,2,2,1,0,0
        db 0,0,1,2,3,3,2,1,0,0
        db 0,0,1,2,2,2,2,1,0,0
        db 0,0,0,1,1,1,1,0,0,0
        db 1,1,1,1,1,1,1,1,1,1
        db 1,2,0,0,3,2,0,0,2,1
        db 1,2,0,0,2,3,0,0,2,1
        db 2,2,0,0,3,2,0,0,2,2
        db 0,0,0,0,2,3,0,0,0,0
        db 0,0,0,1,1,1,1,0,0,0
        db 0,0,1,1,0,0,1,1,0,0
        db 0,0,1,1,0,0,1,1,0,0
        db 2,1,2,1,2,1,2,1,2,1
        db 1,2,1,2,1,2,1,2,1,2
seed_end:
virtual at 0x100600000
state rb seed_end-seed_data
title rb 32
number rb 3
align 16
frame rd X_SIZE*Y_SIZE
end virtual
