; Generated native x86-64 assembly.
k64_xbm_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r14, rcx
        mov rbx, rdx
        mov r15, rsi
        call k64_read_image_file
        mov rcx, rax
        push -1
        pop rax
        test rcx, rcx
        je xbm_LBB0_54
        mov qword[rbp - 152], r14
        mov qword[rbp - 104], rbx
        mov qword[rbp - 128], rcx
        lea rax, [rcx + rbx]
        lea rcx, [rbp - 64]
        mov qword[rcx], rax
        mov qword[rbp - 88], r15
        add rax, r15
        mov qword[rcx + 8], rax
        mov qword[rbp - 96], 0
        mov qword[rbp - 72], 0
        xor r12d, r12d
        mov qword[rbp - 48], 0
xbm_LBB0_2:
        mov ecx, r12d
xbm_LBB0_3:
        mov r12d, ecx
xbm_LBB0_4:
        lea r15, [rbp - 64]
        mov rdi, r15
        call next
        mov rbx, rax
        mov r14d, edx
        mov rdi, rax
        mov esi, edx
        lea rdx, [xbm_L_str]
        call equal
        test eax, eax
        je xbm_LBB0_19
        mov rdi, r15
        call next
        mov rdi, rax
        mov esi, edx
        lea rdx, [xbm_L_str_1]
        call equal
        test eax, eax
        je xbm_LBB0_52
        mov rdi, r15
        call next
        mov r14, rax
        mov r13d, edx
        mov rdi, r15
        call next
        mov r15, rax
        mov ebx, edx
        test r12d, r12d
        jne xbm_LBB0_15
        xor r12d, r12d
        cmp r13d, 7
        jb xbm_LBB0_4
        mov r12d, r13d
        lea rdi, [r14 + r12]
        add rdi, -6
        push 6
        pop rsi
        lea rdx, [xbm_L_str_2]
        call equal
        test eax, eax
        jne xbm_LBB0_12
        mov rdi, r14
        add rdi, r12
        cmp r13d, 7
        mov r12d, 0
        je xbm_LBB0_4
        add rdi, -7
        push 7
        pop rsi
        lea rdx, [xbm_L_str_3]
        call equal
        test eax, eax
        je xbm_LBB0_4
        push -7
        jmp xbm_LBB0_13
xbm_LBB0_12:
        push -6
xbm_LBB0_13:
        pop r12
        xor ecx, ecx
        mov qword[rbp - 48], r14
        add r12d, r13d
        je xbm_LBB0_3
xbm_LBB0_15:
        mov rdi, r14
        mov esi, r13d
        mov rdx, qword[rbp - 48]
        mov qword[rbp - 48], rdx
        mov ecx, r12d
        lea r8, [xbm_L_str_2]
        call field
        test eax, eax
        jne xbm_LBB0_18
        mov rdi, r14
        mov esi, r13d
        mov rdx, qword[rbp - 48]
        mov ecx, r12d
        lea r8, [xbm_L_str_3]
        call field
        mov ecx, r12d
        test eax, eax
        je xbm_LBB0_3
        mov rdi, r15
        mov esi, ebx
        mov edx, 8192
        call number
        mov qword[rbp - 96], rax
        jmp xbm_LBB0_2
xbm_LBB0_18:
        mov rdi, r15
        mov esi, ebx
        mov edx, 8192
        call number
        mov qword[rbp - 72], rax
        jmp xbm_LBB0_2
xbm_LBB0_19:
        mov eax, -8193
        mov rcx, qword[rbp - 72]
        add ecx, eax
        cmp ecx, -8192
        jb xbm_LBB0_52
        add eax, dword[rbp - 96]
        cmp eax, -8192
        jb xbm_LBB0_52
        lea rdx, [xbm_L_str_4]
        mov rdi, rbx
        mov esi, r14d
        call equal
        test eax, eax
        je xbm_LBB0_52
        lea rdi, [rbp - 64]
        call next
        mov r14, rax
        mov r15d, edx
        lea rdx, [xbm_L_str_5]
        mov rdi, rax
        mov esi, r15d
        call equal
        test eax, eax
        je xbm_LBB0_24
        lea rdi, [rbp - 64]
        call next
        mov r14, rax
        mov r15d, edx
xbm_LBB0_24:
        lea rdx, [xbm_L_str_6]
        mov rdi, r14
        mov esi, r15d
        call equal
        test eax, eax
        je xbm_LBB0_26
        lea rdi, [rbp - 64]
        call next
        mov r14, rax
        mov r15d, edx
xbm_LBB0_26:
        lea rdx, [xbm_L_str_7]
        mov rdi, r14
        mov esi, r15d
        call equal
        mov ebx, eax
        test eax, eax
        jne xbm_LBB0_28
        lea rdx, [xbm_L_str_8]
        mov rdi, r14
        mov esi, r15d
        call equal
        test eax, eax
        je xbm_LBB0_52
xbm_LBB0_28:
        lea rdi, [rbp - 64]
        call next
        lea r8, [xbm_L_str_9]
        mov rdi, rax
        mov esi, edx
        mov rdx, qword[rbp - 48]
        mov ecx, r12d
        call field
        test eax, eax
        je xbm_LBB0_52
        lea rdi, [rbp - 64]
        call next
        lea rcx, [xbm_L_str_10]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call equal
        test eax, eax
        je xbm_LBB0_52
        lea rdi, [rbp - 64]
        call next
        mov r14, rax
        test edx, edx
        je xbm_LBB0_33
        mov r15d, edx
        movzx edi, byte[r14]
        call is_name
        test eax, eax
        je xbm_LBB0_34
        lea rdi, [rbp - 64]
        call next
        mov r14, rax
        mov r15d, edx
        jmp xbm_LBB0_34
xbm_LBB0_33:
        xor r15d, r15d
xbm_LBB0_34:
        lea rdx, [xbm_L_str_11]
        mov rdi, r14
        mov esi, r15d
        call equal
        test eax, eax
        je xbm_LBB0_52
        lea rdi, [rbp - 64]
        call next
        lea rcx, [xbm_L_str_12]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call equal
        test eax, eax
        je xbm_LBB0_52
        lea rdi, [rbp - 64]
        call next
        lea rcx, [xbm_L_str_13]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call equal
        test eax, eax
        je xbm_LBB0_52
        movups xmm0, dqword[rbp - 64]
        movaps dqword[rbp - 176], xmm0
        mov r15d, dword[rbp - 72]
        mov ecx, dword[rbp - 96]
        mov r12, qword[rbp - 104]
        mov rax, qword[rbp - 88]
        lea r14, [rax + r12]
        add r14, 3
        and r14, -4
        mov qword[rbp - 120], rcx
        mov rax, rcx
        imul rax, r15
        lea rdi, [r14 + 4*rax]
        cmp rdi, 67108864
        ja xbm_LBB0_53
        call k64_image_resize
        test rax, rax
        js xbm_LBB0_53
        lea ebx, [8*rbx + 8]
        mov r12, qword[rbp - 128]
        add r12, r14
        movaps xmm0, dqword[rbp - 176]
        push -1
        pop rax
        mov ecx, ebx
        shl eax, cl
        lea rcx, [rbp - 64]
        movaps dqword[rcx], xmm0
        not eax
        mov dword[rbp - 48], eax
        lea rax, [4*r15]
        mov qword[rbp - 144], rax
        xor eax, eax
        mov r13d, 16777215
        mov qword[rbp - 136], r12
xbm_LBB0_40:
        cmp rax, qword[rbp - 120]
        je xbm_LBB0_55
        inc rax
        mov qword[rbp - 112], rax
        xor r14d, r14d
xbm_LBB0_42:
        cmp r14d, dword[rbp - 72]
        jae xbm_LBB0_51
        lea rdi, [rbp - 64]
        call next
        mov rdi, rax
        mov esi, edx
        mov edx, dword[rbp - 48]
        call number
        cmp eax, dword[rbp - 48]
        ja xbm_LBB0_52
        mov r14d, r14d
        xor ecx, ecx
xbm_LBB0_45:
        cmp ecx, ebx
        jae xbm_LBB0_48
        cmp r14, r15
        jae xbm_LBB0_48
        bt eax, ecx
        mov edx, 0
        cmovae edx, r13d
        mov dword[r12 + 4*r14], edx
        inc ecx
        inc r14
        jmp xbm_LBB0_45
xbm_LBB0_48:
        lea rdi, [rbp - 64]
        call next
        mov rcx, rax
        mov esi, edx
        mov rax, qword[rbp - 112]
        cmp rax, qword[rbp - 120]
        jb xbm_LBB0_50
        cmp r14, r15
        jae xbm_LBB0_42
xbm_LBB0_50:
        mov qword[rbp - 88], rcx
        mov rdi, qword[rbp - 88]
        mov dword[rbp - 76], esi
        mov esi, dword[rbp - 76]
        lea rdx, [xbm_L_str_14]
        call equal
        mov esi, dword[rbp - 76]
        mov rcx, qword[rbp - 88]
        test eax, eax
        jne xbm_LBB0_42
        jmp xbm_LBB0_52
xbm_LBB0_51:
        add r12, qword[rbp - 144]
        mov rax, qword[rbp - 112]
        jmp xbm_LBB0_40
xbm_LBB0_52:
        mov r12, qword[rbp - 104]
xbm_LBB0_53:
        mov rdi, r12
        call k64_image_resize
        push -1
        pop rax
xbm_LBB0_54:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xbm_LBB0_55:
        lea rdx, [xbm_L_str_14]
        mov rbx, rcx
        mov rdi, rcx
        mov r14d, esi
        call equal
        test eax, eax
        je xbm_LBB0_57
        lea rdi, [rbp - 64]
        call next
        mov rbx, rax
        mov r14d, edx
xbm_LBB0_57:
        lea rdx, [xbm_L_str_15]
        mov rdi, rbx
        mov esi, r14d
        call equal
        test eax, eax
        mov r12, qword[rbp - 104]
        je xbm_LBB0_53
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 128]
        mov qword[rax], rcx
        mov rcx, qword[rbp - 136]
        mov qword[rax + 8], rcx
        mov rcx, qword[rbp - 72]
        mov dword[rax + 16], ecx
        mov rcx, qword[rbp - 96]
        mov dword[rax + 20], ecx
        mov qword[rax + 24], 1
        xor eax, eax
        jmp xbm_LBB0_54
next:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r14, qword[rdi]
        mov r12, qword[rdi + 8]
        lea rax, [r12 - 2]
        mov rcx, 4294983168
xbm_LBB1_1:
        cmp r14, r12
        jae xbm_LBB1_24
        movzx edi, byte[r14]
        cmp rdi, 32
        ja xbm_LBB1_5
        bt rcx, rdi
        jae xbm_LBB1_5
        inc r14
        jmp xbm_LBB1_1
xbm_LBB1_5:
        mov rdx, r12
        sub rdx, r14
        cmp rdx, 2
        jl xbm_LBB1_20
        cmp dil, 47
        jne xbm_LBB1_20
        movzx edx, byte[r14 + 1]
        cmp edx, 47
        je xbm_LBB1_15
        cmp edx, 42
        jne xbm_LBB1_20
        mov rdx, rax
        sub rdx, r14
        add r14, 4
xbm_LBB1_10:
        cmp rdx, 2
        jl xbm_LBB1_14
        cmp byte[r14 - 2], 42
        jne xbm_LBB1_13
        cmp byte[r14 - 1], 47
        je xbm_LBB1_14
xbm_LBB1_13:
        inc r14
        dec rdx
        jmp xbm_LBB1_10
xbm_LBB1_15:
        inc r14
xbm_LBB1_16:
        cmp r14, r12
        jae xbm_LBB1_17
        lea rdx, [r14 + 1]
        cmp byte[r14], 10
        mov r14, rdx
        jne xbm_LBB1_16
        dec rdx
        mov r14, rdx
        jmp xbm_LBB1_1
xbm_LBB1_14:
        cmp rdx, 2
        cmovl r14, r12
        jmp xbm_LBB1_1
xbm_LBB1_17:
        mov r14, r12
        jmp xbm_LBB1_1
xbm_LBB1_20:
        call is_name
        test eax, eax
        je xbm_LBB1_24
        lea rcx, [r14 + 1]
xbm_LBB1_22:
        mov r15, rcx
        cmp rcx, r12
        jae xbm_LBB1_25
        movzx edi, byte[r15]
        call is_name
        lea rcx, [r15 + 1]
        test eax, eax
        jne xbm_LBB1_22
        jmp xbm_LBB1_25
xbm_LBB1_24:
        cmp r14, r12
        mov r15, r14
        adc r15, 0
xbm_LBB1_25:
        mov qword[rbx], r15
        sub r15d, r14d
        mov rax, r14
        mov edx, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor esi, esi
xbm_LBB2_1:
        cmp rcx, rsi
        je xbm_LBB2_6
        mov al, byte[rdx + rsi]
        test al, al
        je xbm_LBB2_5
        cmp byte[rdi + rsi], al
        jne xbm_LBB2_5
        inc rsi
        jmp xbm_LBB2_1
xbm_LBB2_5:
        xor eax, eax
        cmp ecx, esi
        jne xbm_LBB2_7
xbm_LBB2_6:
        xor eax, eax
        cmp byte[rdx + rcx], 0
        sete al
xbm_LBB2_7:
        pop rbp
        ret
field:
        push rbp
        mov rbp, rsp
        sub esi, ecx
        jbe xbm_LBB3_4
        mov eax, ecx
        xor ecx, ecx
xbm_LBB3_2:
        cmp rax, rcx
        je xbm_LBB3_5
        mov r9b, byte[rdi + rcx]
        cmp r9b, byte[rdx + rcx]
        lea rcx, [rcx + 1]
        je xbm_LBB3_2
xbm_LBB3_4:
        xor eax, eax
        pop rbp
        ret
xbm_LBB3_5:
        add rdi, rax
        mov rdx, r8
        pop rbp
        jmp equal
number:
        mov ecx, edx
        mov r8d, esi
        add r8, rdi
        push 10
        pop r9
        cmp esi, 2
        jb xbm_LBB4_3
        cmp byte[rdi], 48
        jne xbm_LBB4_3
        mov al, byte[rdi + 1]
        and al, -33
        xor edx, edx
        cmp al, 88
        sete dl
        lea r9d, [8*rdx + 8]
        lea rdi, [rdi + 2*rdx]
xbm_LBB4_3:
        cmp rdi, r8
        je xbm_LBB4_11
        push rbp
        mov rbp, rsp
        xor esi, esi
xbm_LBB4_5:
        cmp rdi, r8
        jae xbm_LBB4_9
        movzx r10d, byte[rdi]
        lea eax, [r10 - 48]
        lea edx, [r10 - 48]
        or r10d, 32
        add r10d, -87
        cmp al, 10
        cmovb r10d, edx
        cmp r10d, r9d
        jae xbm_LBB4_8
        mov eax, ecx
        xor edx, edx
        div r9d
        cmp esi, eax
        ja xbm_LBB4_8
        inc rdi
        imul esi, r9d
        add r10d, esi
        mov esi, r10d
        jmp xbm_LBB4_5
xbm_LBB4_8:
        inc ecx
        mov esi, ecx
xbm_LBB4_9:
        pop rbp
        jmp xbm_LBB4_12
xbm_LBB4_11:
        inc ecx
        mov esi, ecx
xbm_LBB4_12:
        mov eax, esi
        ret
is_name:
        push rbp
        mov rbp, rsp
        cmp edi, 95
        sete al
        lea ecx, [rdi - 48]
        cmp ecx, 10
        setb cl
        or edi, 32
        add edi, -97
        cmp edi, 26
        setb dl
        or cl, al
        or cl, dl
        movzx eax, cl
        pop rbp
        ret
xbm_L_str:
        db 35,0
xbm_L_str_1:
        db 100,101,102,105,110,101,0
xbm_L_str_2:
        db 95,119,105,100,116,104,0
xbm_L_str_3:
        db 95,104,101,105,103,104,116,0
xbm_L_str_4:
        db 115,116,97,116,105,99,0
xbm_L_str_5:
        db 99,111,110,115,116,0
xbm_L_str_6:
        db 117,110,115,105,103,110,101,100,0
xbm_L_str_7:
        db 115,104,111,114,116,0
xbm_L_str_8:
        db 99,104,97,114,0
xbm_L_str_9:
        db 95,98,105,116,115,0
xbm_L_str_10:
        db 91,0
xbm_L_str_11:
        db 93,0
xbm_L_str_12:
        db 61,0
xbm_L_str_13:
        db 123,0
xbm_L_str_14:
        db 44,0
xbm_L_str_15:
        db 125,0
