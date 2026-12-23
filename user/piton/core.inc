; Generated native x86-64 assembly.
az_puts:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        xor r12d, r12d
piton_LBB0_1:
        mov eax, r12d
        mov al, byte[r15 + rax]
        test al, al
        je piton_LBB0_3
        movzx edi, al
        mov esi, r14d
        mov edx, ebx
        call az_putc
        inc r12d
        add r14d, 9
        jmp piton_LBB0_1
piton_LBB0_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
az_putc:
        push rbp
        mov rbp, rsp
        mov edi, edi
        movsxd rax, edx
        movsxd rcx, esi
        shl rax, 10
        lea rcx, [rax + 4*rcx]
        lea rax, [frame]
        add rax, rcx
        xor ecx, ecx
        imul rsi, rdi, 14
        lea rdx, [glyphs]
        add rdx, rsi
piton_LBB1_1:
        cmp rcx, 14
        je piton_LBB1_8
        movzx esi, byte[rcx + rdx]
        xor edi, edi
piton_LBB1_3:
        cmp rdi, 8
        je piton_LBB1_4
        bt esi, edi
        jae piton_LBB1_7
        mov dword[rax + 4*rdi], 16777215
piton_LBB1_7:
        inc rdi
        jmp piton_LBB1_3
piton_LBB1_4:
        inc rcx
        add rax, 1024
        jmp piton_LBB1_1
piton_LBB1_8:
        pop rbp
        ret
az_puti:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        push 10
        pop r12
piton_LBB2_1:
        mov eax, r15d
        cdq
        idiv r12d
        add dl, 48
        movzx edi, dl
        mov esi, r14d
        mov edx, ebx
        call az_putc
        mov eax, r15d
        xor edx, edx
        div r12d
        add r14d, -9
        cmp r15d, 9
        mov r15d, eax
        jg piton_LBB2_1
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
clear:
        xor ecx, ecx
        lea rax, [M]
piton_LBB3_1:
        cmp rcx, 32
        je piton_LBB3_6
        xor edx, edx
piton_LBB3_3:
        cmp rdx, 1024
        je piton_LBB3_5
        lea rsi, [rcx + rdx]
        mov byte[rax + rsi], 0
        add rdx, 32
        jmp piton_LBB3_3
piton_LBB3_5:
        inc rcx
        jmp piton_LBB3_1
piton_LBB3_6:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        mov dl, 1
        mov rsi, rax
piton_LBB3_7:
        cmp rcx, 32
        je piton_LBB3_9
        mov byte[rcx + rax], dl
        mov byte[rcx + rax + 992], dl
        mov byte[rsi], dl
        mov byte[rsi + 31], dl
        inc rcx
        add rsi, 32
        jmp piton_LBB3_7
piton_LBB3_9:
        pop rbp
        ret
put_z:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[len]
        xor ecx, ecx
        lea rdx, [z]
        lea rsi, [M]
piton_LBB4_1:
        cmp rcx, rax
        jge piton_LBB4_3
        movsx rdi, byte[rdx + 2*rcx]
        movsx r8, byte[rdx + 2*rcx + 1]
        shl rdi, 5
        add rdi, rsi
        mov byte[r8 + rdi], 2
        inc rcx
        jmp piton_LBB4_1
piton_LBB4_3:
        pop rbp
        ret
put_r:
        push rbp
        mov rbp, rsp
        movsx rax, byte[r.0]
        movsx rcx, byte[r.1]
        shl rax, 5
        lea rdx, [M]
        add rdx, rax
        mov byte[rcx + rdx], 3
        pop rbp
        ret
rabbit_new:
        mov edi, 1025
        mov esi, dword[seed]
        mov r8w, 29
        lea r9, [M]
piton_LBB6_1:
        dec edi
        je piton_LBB6_2
        imul eax, esi, 22695477
        inc eax
        shr eax, 16
        xor edx, edx
        div r8w
        mov ecx, edx
        inc cl
        imul esi, esi, 2133350137
        add esi, 22695478
        mov eax, esi
        shr eax, 16
        xor edx, edx
        div r8w
        lea eax, [rdx + 1]
        movzx edx, dx
        movzx r10d, cl
        shl r10d, 5
        add r10, r9
        cmp byte[rdx + r10 + 1], 0
        jne piton_LBB6_1
        mov dword[seed], esi
        mov byte[r.0], cl
        mov byte[r.1], al
        ret
piton_LBB6_2:
        push rbp
        mov rbp, rsp
        mov dword[seed], esi
        mov byte[r.0], cl
        mov byte[r.1], al
        push 1
        pop rax
        lea rcx, [M+33]
        push -30
        pop rdx
piton_LBB6_3:
        cmp rax, 31
        je piton_LBB6_9
        mov rsi, rdx
piton_LBB6_5:
        test rsi, rsi
        je piton_LBB6_8
        cmp byte[rcx + rsi + 30], 0
        je piton_LBB6_13
        inc rsi
        jmp piton_LBB6_5
piton_LBB6_8:
        inc rax
        add rcx, 32
        jmp piton_LBB6_3
piton_LBB6_13:
        mov byte[r.0], al
        add sil, 31
        mov byte[r.1], sil
piton_LBB6_14:
        pop rbp
        ret
piton_LBB6_9:
        mov dword[mode], 3
        jmp piton_LBB6_14
game_start:
        push rbp
        mov rbp, rsp
        call clear
        mov byte[v.0], 1
        mov byte[v.1], 0
        mov dword[len], 2
        mov dword[z], 269422608
        call put_z
        call rabbit_new
        movsx rax, byte[r.0]
        movsx rcx, byte[r.1]
        shl rax, 5
        lea rdx, [M]
        add rdx, rax
        mov byte[rcx + rdx], 3
        pop rbp
        ret
press_space:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdi, [piton_L_str]
        push 10
        pop rbx
        mov esi, ebx
        mov edx, 180
        call az_puts
        lea rdi, [piton_L_str_1]
        mov esi, ebx
        mov edx, 195
        add rsp, 8
        pop rbx
        pop rbp
        jmp az_puts
screen_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov eax, dword[mode]
        cmp eax, 3
        je piton_LBB9_12
        cmp eax, 1
        je piton_LBB9_4
        xor edi, edi
        xor esi, esi
        mov edx, 256
        mov ecx, 272
        cmp eax, 2
        jne piton_LBB9_3
        mov r8d, 12255232
        call bar
        lea rdi, [piton_L_str_6]
        push 10
        pop rsi
        push 60
        pop rdx
        jmp piton_LBB9_11
piton_LBB9_4:
        xor r14d, r14d
        push 16
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 256
        mov r8d, 187
        call bar
        lea rdi, [piton_L_str_5]
        push 10
        pop rsi
        xor edx, edx
        call az_puts
        mov edi, dword[len]
        add edi, -2
        push 120
        pop rsi
        xor edx, edx
        call az_puti
        lea r13, [M]
        lea r12, [color]
        push 8
        pop rbx
piton_LBB9_5:
        cmp r14, 32
        je piton_LBB9_13
        mov qword[rbp - 48], r14
        lea r14d, [8*r14 + 16]
        xor r15d, r15d
piton_LBB9_7:
        cmp r15, 256
        je piton_LBB9_9
        movzx eax, byte[r13 + 4*r15]
        mov r8d, dword[r12 + 4*rax]
        mov edi, r15d
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        call bar
        add r15, 8
        jmp piton_LBB9_7
piton_LBB9_9:
        mov r14, qword[rbp - 48]
        inc r14
        inc r13
        jmp piton_LBB9_5
piton_LBB9_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
piton_LBB9_12:
        xor edi, edi
        xor esi, esi
        mov edx, 256
        mov ecx, 272
        mov r8d, 15597568
        call bar
        lea rdi, [piton_L_str_7]
        push 10
        pop rsi
        push 60
        pop rdx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp az_puts
piton_LBB9_3:
        mov r8d, 187
        call bar
        lea rdi, [piton_L_str_2]
        push 10
        pop rbx
        push 60
        pop rdx
        mov esi, ebx
        call az_puts
        lea rdi, [piton_L_str_3]
        push 120
        pop rdx
        mov esi, ebx
        call az_puts
        lea rdi, [piton_L_str_4]
        mov esi, ebx
        mov edx, 135
piton_LBB9_11:
        call az_puts
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp press_space
bar:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        shl rsi, 10
        lea rsi, [rsi + 4*rdi]
        lea rdx, [frame]
        add rdx, rsi
        xor esi, esi
piton_LBB10_1:
        cmp rsi, rax
        je piton_LBB10_6
        xor edi, edi
piton_LBB10_3:
        cmp rcx, rdi
        je piton_LBB10_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp piton_LBB10_3
piton_LBB10_4:
        inc rsi
        add rdx, 1024
        jmp piton_LBB10_1
piton_LBB10_6:
        pop rbp
        ret
piton_move:
        mov eax, dword[len]
        movsxd rcx, eax
        lea rdx, [z]
        movzx esi, word[rdx + 2*rcx - 2]
        mov rdi, rax
piton_LBB11_1:
        cmp edi, 2
        jl piton_LBB11_3
        movzx r8d, word[rdx + 2*rdi - 4]
        mov word[rdx + 2*rdi - 2], r8w
        dec rdi
        jmp piton_LBB11_1
piton_LBB11_3:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dil, byte[z]
        add dil, byte[v.0]
        mov byte[z], dil
        mov r8b, byte[z+1]
        add r8b, byte[v.1]
        mov byte[z+1], r8b
        movsx rdi, dil
        movsx r8, r8b
        shl rdi, 5
        lea rbx, [M]
        add rdi, rbx
        movzx edi, byte[r8 + rdi]
        lea r8d, [rdi - 1]
        cmp r8d, 2
        jae piton_LBB11_5
        push -1
        pop rax
        jmp piton_LBB11_9
piton_LBB11_5:
        cmp edi, 3
        jne piton_LBB11_8
        inc eax
        mov dword[len], eax
        mov word[rdx + 2*rcx], si
        call clear
        call put_z
        call rabbit_new
        push 1
        pop rax
        cmp dword[mode], 1
        jne piton_LBB11_9
        movsx rcx, byte[r.0]
        movsx rdx, byte[r.1]
        shl rcx, 5
        add rbx, rcx
        mov byte[rdx + rbx], 3
        jmp piton_LBB11_9
piton_LBB11_8:
        call clear
        movsx rax, byte[r.0]
        movsx rcx, byte[r.1]
        shl rax, 5
        add rbx, rax
        mov byte[rcx + rbx], 3
        call put_z
        xor eax, eax
piton_LBB11_9:
        add rsp, 8
        pop rbx
        pop rbp
        ret
key_event:
        push rbp
        mov rbp, rsp
        mov eax, dword[mode]
        cmp eax, 2
        je piton_LBB12_12
        cmp eax, 1
        je piton_LBB12_5
        test eax, eax
        jne piton_LBB12_24
        cmp edi, 32
        jne piton_LBB12_24
        mov dword[mode], 1
        pop rbp
        jmp game_start
piton_LBB12_5:
        cmp edi, 179
        je piton_LBB12_21
        cmp edi, 32
        je piton_LBB12_20
        cmp edi, 176
        je piton_LBB12_14
        cmp edi, 177
        je piton_LBB12_18
        cmp edi, 178
        je piton_LBB12_16
        cmp edi, 27
        jne piton_LBB12_24
        and dword[mode], 0
        jmp piton_LBB12_24
piton_LBB12_12:
        cmp edi, 32
        jne piton_LBB12_24
        mov dword[mode], 1
        jmp piton_LBB12_24
piton_LBB12_14:
        cmp byte[v.0], 0
        jne piton_LBB12_24
        mov byte[v.0], -1
        jmp piton_LBB12_23
piton_LBB12_16:
        cmp byte[v.1], 0
        jne piton_LBB12_24
        mov byte[v.0], 0
        mov byte[v.1], -1
        jmp piton_LBB12_24
piton_LBB12_18:
        cmp byte[v.1], 0
        jne piton_LBB12_24
        mov byte[v.0], 0
        mov byte[v.1], 1
        jmp piton_LBB12_24
piton_LBB12_20:
        mov dword[mode], 2
        jmp piton_LBB12_24
piton_LBB12_21:
        cmp byte[v.0], 0
        jne piton_LBB12_24
        mov byte[v.0], 1
piton_LBB12_23:
        mov byte[v.1], 0
piton_LBB12_24:
        pop rbp
        ret
piton_init:
        push rbp
        mov rbp, rsp
        shl edi, 8
        mov dword[seed], edi
        and dword[mode], 0
        pop rbp
        jmp screen_draw
piton_tick:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        mov r14d, dword[mode]
        cmp r14d, 1
        je piton_LBB14_3
        cmp r14d, 3
        jne piton_LBB14_6
        and dword[mode], 0
        xor r14d, r14d
        jmp piton_LBB14_6
piton_LBB14_3:
        call piton_move
        test eax, eax
        js piton_LBB14_5
        mov r14d, dword[mode]
        jmp piton_LBB14_6
piton_LBB14_5:
        mov dword[mode], 3
        push 3
        pop r14
piton_LBB14_6:
        mov r15d, r14d
        test ebx, ebx
        je piton_LBB14_8
        mov edi, ebx
        call key_event
        mov r15d, dword[mode]
piton_LBB14_8:
        call screen_draw
        test r14d, r14d
        push 37
        pop rax
        push 7
        pop rcx
        cmove ecx, eax
        cmp r15d, 1
        push -1
        pop rdx
        cmove edx, ecx
        cmp r15d, 3
        mov eax, 170
        cmovne eax, edx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
piton_L_str:
        db 237,224,230,236,232,242,229,32,207,240,238,225,229,235,0
piton_L_str_1:
        db 247,242,238,225,251,32,239,240,238,228,238,235,230,232,242,252,0
piton_L_str_2:
        db 207,32,200,32,210,32,206,32,205,32,32,32,48,46,51,46,49,0
piton_L_str_3:
        db 240,229,236,229,233,234,32,228,235,255,32,206,209,32,202,238,235,232,225,240,232,0
piton_L_str_4:
        db 224,226,242,238,240,58,32,192,46,32,193,238,227,238,236,224,231,0
piton_L_str_5:
        db 206,215,202,200,58,0
        align 16
color:
        dd 13421772
        dd 11149858
        dd 17595
        dd 7833770
piton_L_str_6:
        db 207,32,192,32,211,32,199,32,192,0
piton_L_str_7:
        db 202,32,206,32,205,32,197,32,214,32,32,32,32,200,32,195,32,208,32,219,0
        align 16
glyphs:
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 0,0,24,60,60,60,24,24,0,24,24,0,0,0
        db 0
        db 0
        db 102
        db 102
        db 102
        db 9 dup 0
        db 0,0,108,108,254,108,108,108,254,108,108,0,0,0
        db 24,24,60,102,6,12,24,48,96,102,60,24,24,0
        db 0,14,27,91,110,48,24,12,118,218,216,112,0,0
        db 0,0,28,54,54,28,6,246,102,102,220,0,0,0
        db 0
        db 0
        db 24
        db 24
        db 24
        db 9 dup 0
        db 0,0,48,24,24,12,12,12,12,12,24,24,48,0
        db 0,0,12,24,24,48,48,48,48,48,24,24,12,0
        db 0,0,0,0,108,56,254,56,108,0,0,0,0,0
        db 0,0,0,0,24,24,126,24,24,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,56,56,48,24,0
        db 0,0,0,0,0,0,126,0,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,56,56,0,0,0
        db 0,0,96,96,48,48,24,24,12,12,6,6,0,0
        db 0,0,120,204,236,236,204,220,220,204,120,0,0,0
        db 0,0,48,56,62,48,48,48,48,48,48,0,0,0
        db 0,0,60,102,102,96,48,24,12,6,126,0,0,0
        db 0,0,60,102,102,96,56,96,102,102,60,0,0,0
        db 0,0,12,12,108,108,108,102,254,96,96,0,0,0
        db 0,0,126,6,6,6,62,96,96,48,30,0,0,0
        db 0,0,56,24,12,62,102,102,102,102,60,0,0,0
        db 0,0,126,96,48,48,24,24,12,12,12,0,0,0
        db 0,0,60,102,102,110,60,118,102,102,60,0,0,0
        db 0,0,60,102,102,102,102,124,48,24,28,0,0,0
        db 0,0,0,0,56,56,0,0,0,56,56,0,0,0
        db 0,0,0,0,56,56,0,0,0,56,56,48,24,0
        db 0,0,96,48,24,12,6,12,24,48,96,0,0,0
        db 0,0,0,0,0,126,0,126,0,0,0,0,0,0
        db 0,0,6,12,24,48,96,48,24,12,6,0,0,0
        db 0,0,60,102,102,48,24,24,0,24,24,0,0,0
        db 0,0,126,195,195,243,219,219,243,3,254,0,0,0
        db 0,0,24,60,102,102,102,126,102,102,102,0,0,0
        db 0,0,62,102,102,102,62,102,102,102,62,0,0,0
        db 0,0,60,102,102,6,6,6,102,102,60,0,0,0
        db 0,0,30,54,102,102,102,102,102,54,30,0,0,0
        db 0,0,126,6,6,6,62,6,6,6,126,0,0,0
        db 0,0,126,6,6,6,62,6,6,6,6,0,0,0
        db 0,0,60,102,102,6,6,118,102,102,124,0,0,0
        db 0,0,102,102,102,102,126,102,102,102,102,0,0,0
        db 0,0,60,24,24,24,24,24,24,24,60,0,0,0
        db 0,0,96,96,96,96,96,96,102,102,60,0,0,0
        db 0,0,102,102,54,54,30,54,54,102,102,0,0,0
        db 0,0,6,6,6,6,6,6,6,6,126,0,0,0
        db 0,0,198,198,238,214,214,214,198,198,198,0,0,0
        db 0,0,198,198,206,222,246,230,198,198,198,0,0,0
        db 0,0,60,102,102,102,102,102,102,102,60,0,0,0
        db 0,0,62,102,102,102,62,6,6,6,6,0,0,0
        db 0,0,60,102,102,102,102,102,102,102,60,48,96,0
        db 0,0,62,102,102,102,62,54,102,102,102,0,0,0
        db 0,0,60,102,6,12,24,48,96,102,60,0,0,0
        db 0,0,126,24,24,24,24,24,24,24,24,0,0,0
        db 0,0,102,102,102,102,102,102,102,102,60,0,0,0
        db 0,0,102,102,102,102,102,102,102,60,24,0,0,0
        db 0,0,198,198,198,214,214,214,108,108,108,0,0,0
        db 0,0,102,102,44,24,24,52,102,102,102,0,0,0
        db 0,0,102,102,102,102,60,24,24,24,24,0,0,0
        db 0,0,126,96,96,48,24,12,6,6,126,0,0,0
        db 0,0,60,12,12,12,12,12,12,12,12,12,12,60
        db 0,0,6,6,12,12,24,24,48,48,96,96,0,0
        db 0,0,60,48,48,48,48,48,48,48,48,48,48,60
        db 24
        db 60
        db 102
        db 11 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,255
        db 28
        db 24
        db 48
        db 11 dup 0
        db 0,0,0,0,60,96,96,124,102,102,124,0,0,0
        db 0,0,6,6,62,102,102,102,102,102,62,0,0,0
        db 0,0,0,0,60,102,6,6,6,102,60,0,0,0
        db 0,0,96,96,124,102,102,102,102,102,124,0,0,0
        db 0,0,0,0,60,102,102,126,6,6,60,0,0,0
        db 0,0,120,12,12,12,126,12,12,12,12,0,0,0
        db 0,0,0,0,124,102,102,102,102,102,124,96,96,62
        db 0,0,6,6,62,102,102,102,102,102,102,0,0,0
        db 0,24,24,0,30,24,24,24,24,24,126,0,0,0
        db 0,48,48,0,60,48,48,48,48,48,48,48,48,30
        db 0,0,6,6,102,102,54,30,54,102,102,0,0,0
        db 0,0,30,24,24,24,24,24,24,24,126,0,0,0
        db 0,0,0,0,126,214,214,214,214,214,198,0,0,0
        db 0,0,0,0,62,102,102,102,102,102,102,0,0,0
        db 0,0,0,0,60,102,102,102,102,102,60,0,0,0
        db 0,0,0,0,62,102,102,102,102,102,62,6,6,6
        db 0,0,0,0,124,102,102,102,102,102,124,96,96,96
        db 0,0,0,0,102,118,14,6,6,6,6,0,0,0
        db 0,0,0,0,124,6,6,60,96,96,62,0,0,0
        db 0,0,12,12,126,12,12,12,12,12,120,0,0,0
        db 0,0,0,0,102,102,102,102,102,102,124,0,0,0
        db 0,0,0,0,102,102,102,102,102,60,24,0,0,0
        db 0,0,0,0,198,214,214,214,214,108,108,0,0,0
        db 0,0,0,0,102,102,60,24,60,102,102,0,0,0
        db 0,0,0,0,102,102,102,102,102,102,60,48,24,15
        db 0,0,0,0,126,96,48,24,12,6,126,0,0,0
        db 0,0,48,24,24,24,12,6,12,24,24,24,48,0
        db 0,0,12,24,24,24,48,96,48,24,24,24,12,0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 14 dup 0
        db 0,0,24,60,102,102,102,126,102,102,102,0,0,0
        db 0,0,126,70,6,62,102,102,102,102,62,0,0,0
        db 0,0,62,102,102,102,62,102,102,102,62,0,0,0
        db 0,0,126,70,6,6,6,6,6,6,6,0,0,0
        db 0,0,124,102,102,102,102,102,102,102,255,195,0,0
        db 0,0,126,6,6,6,62,6,6,6,126,0,0,0
        db 0,0,219,90,126,60,126,90,90,219,153,0,0,0
        db 0,0,60,102,98,56,56,96,98,102,60,0,0,0
        db 0,0,198,198,198,230,246,222,206,198,198,0,0,0
        db 32,48,214,198,198,230,246,222,206,198,198,0,0,0
        db 0,0,102,102,54,54,30,54,54,102,102,0,0,0
        db 0,0,124,102,102,102,102,102,102,102,99,0,0,0
        db 0,0,198,198,238,214,214,214,198,198,198,0,0,0
        db 0,0,198,198,198,198,254,198,198,198,198,0,0,0
        db 0,0,60,102,102,102,102,102,102,102,60,0,0,0
        db 0,0,254,198,198,198,198,198,198,198,198,0,0,0
        db 0,0,62,102,102,102,62,6,6,6,6,0,0,0
        db 0,0,60,102,70,6,6,6,70,102,60,0,0,0
        db 0,0,126,24,24,24,24,24,24,24,24,0,0,0
        db 0,0,102,102,102,102,102,124,96,102,60,0,0,0
        db 0,0,24,126,219,219,219,219,126,24,24,0,0,0
        db 0,0,102,102,44,24,24,52,36,102,102,0,0,0
        db 0,0,102,102,102,102,102,102,102,102,254,192,0,0
        db 0,0,102,102,102,102,102,124,96,96,96,0,0,0
        db 0,0,214,214,214,214,214,214,214,214,254,0,0,0
        db 0,0,214,214,214,214,214,214,214,214,254,192,0,0
        db 0,0,7,7,6,6,62,102,102,102,62,0,0,0
        db 0,0,198,198,198,198,222,246,246,246,222,0,0,0
        db 0,0,6,6,6,6,126,230,230,230,126,0,0,0
        db 0,0,60,102,98,96,120,96,98,102,60,0,0,0
        db 0,0,115,219,219,223,223,223,219,219,115,0,0,0
        db 0,0,124,102,102,102,124,120,108,102,102,0,0,0
        db 0,0,0,0,60,96,96,124,102,102,220,0,0,0
        db 0,0,0,64,124,6,62,102,102,102,60,0,0,0
        db 0,0,0,0,62,102,102,62,102,102,62,0,0,0
        db 0,0,0,0,126,6,6,6,6,6,6,0,0,0
        db 0,0,0,0,124,108,108,108,108,108,254,198,0,0
        db 0,0,0,0,60,102,102,126,6,6,124,0,0,0
        db 0,0,0,0,146,214,124,56,124,214,146,0,0,0
        db 0,0,0,0,60,102,96,56,96,102,60,0,0,0
        db 0,0,0,0,102,118,118,126,110,110,102,0,0,0
        db 0,32,48,24,102,118,118,126,110,110,102,0,0,0
        db 0,0,0,0,70,102,54,30,54,102,70,0,0,0
        db 0,0,0,0,112,120,104,104,108,100,102,0,0,0
        db 0,0,0,0,198,238,238,214,214,198,198,0,0,0
        db 0,0,0,0,102,102,102,126,102,102,102,0,0,0
        db 0,0,0,0,60,102,102,102,102,102,60,0,0,0
        db 0,0,0,0,126,102,102,102,102,102,102,0,0,0
        db 0,0,0,0,62,102,102,102,102,102,62,6,6,6
        db 0,0,0,0,60,102,6,6,6,102,60,0,0,0
        db 0,0,0,0,126,24,24,24,24,24,24,0,0,0
        db 0,0,0,0,102,102,102,102,102,124,96,96,102,60
        db 0,0,0,16,124,214,214,214,214,124,16,16,0,0
        db 0,0,0,0,102,102,60,24,60,102,102,0,0,0
        db 0,0,0,0,102,102,102,102,102,102,254,192,0,0
        db 0,0,0,0,102,102,102,102,124,96,96,0,0,0
        db 0,0,0,0,214,214,214,214,214,214,254,0,0,0
        db 0,0,0,0,214,214,214,214,214,214,254,192,0,0
        db 0,0,0,0,14,14,12,124,204,204,124,0,0,0
        db 0,0,0,0,198,198,198,222,246,246,222,0,0,0
        db 0,0,0,0,6,6,6,62,102,102,62,0,0,0
        db 0,0,0,0,60,102,96,120,96,102,60,0,0,0
        db 0,0,0,0,118,214,222,222,222,214,118,0,0,0
        db 0,0,0,0,124,102,102,124,120,108,102,0,0,0
virtual at RGB_DATA_END
        align 16
M:
        rb 1024
        align 4
len:
        rb 4
        align 16
z:
        rb 2048
        align 1
r.0:
        rb 1
        align 1
r.1:
        rb 1
        align 4
mode:
        rb 4
        align 1
v.0:
        rb 1
        align 1
v.1:
        rb 1
        align 4
seed:
        rb 4
end virtual
