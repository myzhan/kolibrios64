; Generated native x86-64 assembly.
ataka_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor edi, edi
        call menu_screen
        push 3
        pop r14
        lea r12, [distances]
        xor r13d, r13d
        mov dword[rbp - 44], 0
ataka_LBB0_1:
        xor ecx, ecx
ataka_LBB0_2:
        mov ebx, ecx
        call clock_ticks
        mov rcx, r13
        sub rcx, rax
        mov eax, 0
        cmovle rcx, rax
        cmp ebx, 1
        mov edx, 0
        sbb rdx, rdx
        or rdx, rcx
        push 15
        pop rdi
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15b, 2
        je ataka_LBB0_4
        mov esi, 1129074260
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ataka_LBB0_4:
        test r15b, 1
        jne ataka_LBB0_5
        xor ecx, ecx
        test ebx, ebx
        je ataka_LBB0_2
        jmp ataka_LBB0_23
ataka_LBB0_5:
        call key_event
        mov ecx, eax
        sar ecx, 8
        cmp ecx, 1
        je ataka_LBB0_48
        movzx edx, al
        test ebx, ebx
        je ataka_LBB0_7
        mov esi, eax
        and esi, 223
        cmp esi, 80
        je ataka_LBB0_14
        test ax, ax
        push 1
        pop rbx
        js ataka_LBB0_23
        and ecx, 127
        cmp edx, 52
        sete sil
        cmp ecx, 75
        sete dil
        xor eax, eax
        or dil, sil
        jne ataka_LBB0_20
        cmp edx, 49
        sete al
        cmp ecx, 79
        sete sil
        or sil, al
        mov eax, ebx
        jne ataka_LBB0_20
        cmp edx, 54
        sete al
        cmp ecx, 77
        sete sil
        or sil, al
        push 2
        pop rax
        jne ataka_LBB0_20
        cmp edx, 51
        setne dl
        cmp ecx, 81
        setne cl
        push 3
        pop rax
        test dl, cl
        jne ataka_LBB0_21
ataka_LBB0_20:
        mov dword[shield], eax
        jmp ataka_LBB0_21
ataka_LBB0_7:
        cmp edx, 49
        je ataka_LBB0_10
        cmp dword[rbp - 44], 0
        setne al
        cmp edx, 50
        sete dl
        xor ecx, ecx
        test dl, al
        je ataka_LBB0_2
ataka_LBB0_9:
        call clock_ticks
        movsxd rcx, dword[level]
        lea rdx, [speed]
        movsxd r13, dword[rdx + 4*rcx]
        add r13, rax
        push 1
        pop rbx
        mov dword[rbp - 44], ebx
ataka_LBB0_21:
        call field_screen
ataka_LBB0_23:
        call clock_ticks
        mov ecx, ebx
        cmp rax, r13
        jl ataka_LBB0_2
        movsxd rax, dword[side_counter]
        lea ecx, [rax + 1]
        mov dword[side_counter], ecx
        cmp rax, 9
        jl ataka_LBB0_26
        mov dword[side_counter], 1
        push 2
        pop rax
        jmp ataka_LBB0_27
ataka_LBB0_26:
        lea rcx, [advance.sequence]
        movzx eax, byte[rax + rcx]
ataka_LBB0_27:
        mov dword[next_side], eax
        mov eax, dword[phase]
        lea ecx, [rax + 1]
        mov dword[phase], ecx
        cmp eax, 9
        jge ataka_LBB0_28
ataka_LBB0_38:
        mov esi, dword[health]
        test esi, esi
        js ataka_LBB0_40
        cmp esi, 298
        setae cl
        mov eax, dword[level]
        cmp eax, 6
        sete dl
        and dl, cl
        cmp dl, 1
        je ataka_LBB0_40
        cmp esi, 298
        jb ataka_LBB0_47
        inc eax
        mov dword[level], eax
        mov dword[health], 24
ataka_LBB0_47:
        call field_screen
        call clock_ticks
        movsxd rcx, dword[level]
        lea rdx, [speed]
        movsxd r13, dword[rdx + 4*rcx]
        add r13, rax
        push 1
        pop rcx
        jmp ataka_LBB0_2
ataka_LBB0_28:
        and dword[phase], 0
        xor ebx, ebx
ataka_LBB0_29:
        cmp rbx, 4
        je ataka_LBB0_30
        mov al, byte[rbx + r12]
        inc al
        mov byte[rbx + r12], al
        cmp al, 5
        jne ataka_LBB0_37
        push 99
        pop rdi
        call tone
        mov byte[rbx + r12], 0
        mov al, byte[next_side]
        lea rcx, [sides]
        mov byte[rbx + rcx], al
ataka_LBB0_37:
        inc rbx
        jmp ataka_LBB0_29
ataka_LBB0_30:
        xor ebx, ebx
ataka_LBB0_31:
        cmp rbx, 4
        je ataka_LBB0_38
        cmp byte[rbx + r12], 4
        jne ataka_LBB0_34
        lea rax, [sides]
        movzx eax, byte[rbx + rax]
        cmp dword[shield], eax
        push -12
        pop rax
        push 3
        pop rcx
        cmove eax, ecx
        push 49
        pop rdi
        push 99
        pop rcx
        cmove edi, ecx
        add dword[health], eax
        call tone
ataka_LBB0_34:
        inc rbx
        jmp ataka_LBB0_31
ataka_LBB0_10:
        mov dword[health], 24
        push 3
        pop rax
        mov dword[shield], eax
        and dword[level], 0
        mov dword[phase], 1
        mov dword[side_counter], eax
        mov dword[next_side], eax
        xor eax, eax
ataka_LBB0_11:
        cmp rax, 4
        je ataka_LBB0_9
        lea rcx, [sides]
        mov byte[rax + rcx], al
        mov byte[rax + r12], al
        inc rax
        jmp ataka_LBB0_11
ataka_LBB0_14:
        push 1
        pop rdi
        call menu_screen
        jmp ataka_LBB0_1
ataka_LBB0_40:
        xor eax, eax
        mov dword[rbp - 44], esi
        cmp esi, 298
        setge al
        lea r15, [rax + 2*rax]
        lea rax, [finish_round.tune]
        add r15, rax
        push -3
        pop rbx
ataka_LBB0_41:
        test rbx, rbx
        je ataka_LBB0_42
        push 10
        pop rdi
        call wait_ticks
        movzx edi, byte[r15 + rbx + 3]
        call tone
        inc rbx
        jmp ataka_LBB0_41
ataka_LBB0_42:
        push 100
        pop r15
        lea rdx, [msg_you_lost]
        cmp dword[rbp - 44], 297
        jle ataka_LBB0_44
        push 10
        pop rdi
        call wait_ticks
        mov r15d, 200
        lea rdx, [msg_you_won]
ataka_LBB0_44:
        mov dword[rbp - 44], 0
        push 105
        pop rdi
        push 100
        pop rsi
        xor ecx, ecx
        mov r8d, 16711680
        call lettering
        mov edi, 300
        mov esi, 200
        call present
        mov edi, r15d
        call wait_ticks
        xor edi, edi
        call menu_screen
        jmp ataka_LBB0_1
ataka_LBB0_48:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
menu_screen:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], edi
        xor eax, eax
        mov rcx, 4301258752
ataka_LBB1_1:
        cmp rax, 60000
        je ataka_LBB1_2
        and dword[rcx + 4*rax], 0
        inc rax
        jmp ataka_LBB1_1
ataka_LBB1_2:
        xor r12d, r12d
        lea r14, [ataka_L_str]
        push 1
        pop r15
ataka_LBB1_3:
        cmp r12d, 2
        je ataka_LBB1_8
        mov dword[rbp - 48], r12d
        or r12d, 140
        xor ebx, ebx
        push 2
        pop r13
ataka_LBB1_5:
        sub r13d, 1
        jb ataka_LBB1_6
        mov esi, ebx
        or esi, 60
        mov edi, r12d
        mov rdx, r14
        mov ecx, r15d
        mov r8d, 12303291
        call lettering
        inc ebx
        jmp ataka_LBB1_5
ataka_LBB1_6:
        mov r12d, dword[rbp - 48]
        inc r12d
        jmp ataka_LBB1_3
ataka_LBB1_8:
        lea rdx, [msg_new_game]
        push 110
        pop rdi
        push 95
        pop rsi
        push 1
        pop rcx
        mov r8d, 10066329
        call lettering
        cmp dword[rbp - 44], 0
        je ataka_LBB1_10
        lea rdx, [msg_continue]
        push 110
        pop rdi
        push 1
        pop rcx
        mov esi, edi
        mov r8d, 10066329
        call lettering
ataka_LBB1_10:
        lea rdx, [msg_control_by_numpad]
        push 34
        pop rbx
        mov edi, ebx
        mov esi, 160
        xor ecx, ecx
        mov r8d, 8947848
        call lettering
        lea rdx, [msg_controls]
        mov edi, ebx
        mov esi, 170
        xor ecx, ecx
        mov r8d, 8947848
        call lettering
        lea rdx, [ataka_L_str_1]
        push 55
        pop rdi
        push 1
        pop rcx
        mov esi, 190
        mov r8d, 4473924
        call lettering
        mov edi, 300
        mov esi, 200
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
field_screen:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rdi, 4301258752
        xor ecx, ecx
        lea rax, [artwork]
        mov edx, 16777215
ataka_LBB2_1:
        cmp rcx, 60000
        je ataka_LBB2_2
        movzx esi, byte[rcx + rax + 1024]
        mov esi, dword[rax + 4*rsi]
        and esi, edx
        mov dword[rdi + 4*rcx], esi
        inc rcx
        jmp ataka_LBB2_1
ataka_LBB2_2:
        movsxd rcx, dword[shield]
        cmp rcx, 2
        push 90
        pop rdx
        mov edi, 200
        cmovl edi, edx
        test cl, 1
        push 70
        pop rdx
        push 105
        pop rsi
        cmove esi, edx
        imul rcx, rcx, 1200
        add rcx, rax
        add rcx, 61024
        push 20
        pop rdx
        call sprite
        lea r12, [shot_xy+3]
        xor r13d, r13d
        lea rbx, [artwork+65824]
        push 7
        pop r14
ataka_LBB2_3:
        cmp r13, 4
        je ataka_LBB2_8
        xor r15d, r15d
ataka_LBB2_5:
        cmp r15, 3
        je ataka_LBB2_6
        movzx edi, byte[r12 + 2*r15 - 1]
        movzx esi, byte[r12 + 2*r15]
        mov edx, r14d
        mov rcx, rbx
        call sprite
        inc r15
        jmp ataka_LBB2_5
ataka_LBB2_6:
        inc r13
        add r12, 8
        jmp ataka_LBB2_3
ataka_LBB2_8:
        xor r12d, r12d
        lea r13, [distances]
        lea r15, [sides]
        lea rbx, [artwork+65971]
        push 7
        pop r14
ataka_LBB2_9:
        cmp r12, 4
        je ataka_LBB2_10
        movzx eax, byte[r12 + r13]
        cmp rax, 3
        ja ataka_LBB2_15
        movzx ecx, byte[r12 + r15]
        lea rdx, [shot_xy]
        lea rcx, [rdx + 8*rcx]
        movzx edi, byte[rcx + 2*rax]
        movzx esi, byte[rcx + 2*rax + 1]
        mov edx, r14d
        mov rcx, rbx
        call sprite
ataka_LBB2_15:
        inc r12
        jmp ataka_LBB2_9
ataka_LBB2_10:
        xor eax, eax
        mov ecx, 255
        mov rsi, 4301258752
ataka_LBB2_11:
        cmp rax, 300
        je ataka_LBB2_12
        movsxd rdx, dword[health]
        cmp rax, rdx
        mov edx, 16711680
        cmovl edx, ecx
        mov dword[rsi + 4*rax], edx
        inc rax
        jmp ataka_LBB2_11
ataka_LBB2_12:
        mov edi, 300
        mov esi, 200
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
lettering:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, r8d
        mov r14d, ecx
        mov r8, rdx
        mov r15d, edi
        xor eax, eax
        test ecx, ecx
        setne al
        lea r12, [rax + rax + 6]
        push 9
        pop rax
        push 16
        pop r13
        cmove r13d, eax
        je ataka_LBB3_1
        mov qword[rbp - 56], r8
        mov dword[rbp - 48], esi
        call glyphs
        mov esi, dword[rbp - 48]
        mov r8, qword[rbp - 56]
        jmp ataka_LBB3_3
ataka_LBB3_1:
        lea rax, [small_font]
ataka_LBB3_3:
        mov qword[rbp - 64], rax
        mov edx, r13d
        mov esi, esi
        mov ecx, r15d
        imul rax, rsi, 1200
        lea rax, [rax + 4*rcx]
        mov r13, 4301258752
        add r13, rax
        lea eax, [4*r12]
        mov qword[rbp - 72], rax
        push 1
        pop r15
ataka_LBB3_4:
        movzx r11d, byte[r8]
        test r11, r11
        je ataka_LBB3_15
        add rcx, r12
        cmp rcx, 300
        ja ataka_LBB3_15
        mov qword[rbp - 56], rcx
        mov rdi, r8
        imul r11, rdx
        add r11, qword[rbp - 64]
        mov qword[rbp - 48], r13
        xor r9d, r9d
ataka_LBB3_7:
        cmp r9, rdx
        jae ataka_LBB3_16
        lea rcx, [r9 + rsi]
        cmp rcx, 199
        ja ataka_LBB3_16
        xor ecx, ecx
ataka_LBB3_10:
        cmp r12, rcx
        je ataka_LBB3_11
        mov eax, 128
        shr eax, cl
        mov r10d, r15d
        shl r10d, cl
        test r14d, r14d
        movzx r8d, byte[r11 + r9]
        cmovne r10d, eax
        test r10d, r8d
        je ataka_LBB3_14
        mov dword[r13 + 4*rcx], ebx
ataka_LBB3_14:
        inc rcx
        jmp ataka_LBB3_10
ataka_LBB3_11:
        inc r9
        add r13, 1200
        jmp ataka_LBB3_7
ataka_LBB3_16:
        mov r8, rdi
        inc r8
        mov r13, qword[rbp - 48]
        add r13, qword[rbp - 72]
        mov rcx, qword[rbp - 56]
        jmp ataka_LBB3_4
ataka_LBB3_15:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sprite:
        push rbp
        mov rbp, rsp
        mov esi, esi
        mov edi, edi
        mov eax, edx
        imul rdx, rsi, 1200
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        xor esi, esi
ataka_LBB4_1:
        cmp rsi, rax
        je ataka_LBB4_6
        xor edi, edi
ataka_LBB4_3:
        cmp rax, rdi
        je ataka_LBB4_4
        movzx r8d, word[rcx]
        movzx r9d, byte[rcx + 2]
        shl r9d, 16
        or r9d, r8d
        mov dword[rdx + 4*rdi], r9d
        inc rdi
        add rcx, 3
        jmp ataka_LBB4_3
ataka_LBB4_4:
        inc rsi
        add rdx, 1200
        jmp ataka_LBB4_1
ataka_LBB4_6:
        pop rbp
        ret
tone:
        push rbp
        mov rbp, rsp
        mov edx, edi
        push 13
        pop rdi
        push 42
        pop rsi
        push 15
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp native_call
wait_ticks:
        push rbp
        mov rbp, rsp
        mov edx, edi
        push 15
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
        align 16
speed:
        dd 10
        dd 8
        dd 7
        dd 6
        dd 5
        dd 4
        dd 3
ataka_L_str:
        db 65,84,65,75,65,0
ataka_L_str_1:
        db 40,99,41,32,50,48,48,57,32,67,72,64,89,75,73,78,32,69,86,71,69,78,89,0
        align 16
shot_xy:
        db 44,33
        db 59,46
        db 75,58
        db 90,70
        db 42,156
        db 56,144
        db 74,129
        db 89,117
        db 250,34
        db 236,46
        db 224,57
        db 211,68
        db 251,156
        db 237,143
        db 223,131
        db 210,119
advance.sequence:
        db 0,3,2,3,0,1,0,1,2
finish_round.tune:
        db 17,9,28
        db 54,53,49
virtual at ataka_bss
        align 4
level:
        rb 4
        align 4
shield:
        rb 4
        align 4
health:
        rb 4
        align 4
phase:
        rb 4
        align 4
side_counter:
        rb 4
        align 4
next_side:
        rb 4
        align 1
sides:
        rb 4
        align 1
distances:
        rb 4
end virtual
