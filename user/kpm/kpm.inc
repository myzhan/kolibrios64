; Generated native x86-64 assembly.
catalog_alloc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, qword[used]
        mov ecx, 33554432
        sub rcx, rax
        cmp rcx, rdi
        jae kpm_LBB0_1
kpm_LBB0_8:
        lea rax, [kpm_L_str]
        mov qword[catalog_error], rax
        xor eax, eax
        jmp kpm_LBB0_9
kpm_LBB0_1:
        mov rbx, rdi
        add rbx, 7
        and rbx, -8
        add rbx, rax
        cmp rbx, qword[capacity]
        jbe kpm_LBB0_2
        lea r14, [rbx + 65535]
        and r14, -65536
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kpm_LBB0_8
        mov rcx, rax
        mov rax, qword[arena]
        test rax, rax
        je kpm_LBB0_6
        cmp rax, rcx
        jne kpm_LBB0_8
kpm_LBB0_6:
        mov qword[arena], rcx
        mov qword[capacity], r14
        mov rax, qword[used]
        jmp kpm_LBB0_7
kpm_LBB0_2:
        mov rcx, qword[arena]
kpm_LBB0_7:
        add rax, rcx
        mov qword[used], rbx
kpm_LBB0_9:
        pop rbx
        pop r14
        pop rbp
        ret
build_server_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        mov rdi, rsi
        call load_collection_file
        mov rdx, rax
        push -1
        pop rax
        test rdx, rdx
        je kpm_LBB1_47
        mov rdi, qword[rdx]
        xor esi, esi
kpm_LBB1_2:
        cmp rdi, rdx
        je kpm_LBB1_3
        mov r12, qword[rdi + 40]
        test r12, r12
        je kpm_LBB1_47
        mov r15b, byte[r12]
        test r15b, r15b
        je kpm_LBB1_47
        mov r14, qword[rdi + 48]
        test r14, r14
        je kpm_LBB1_47
        cmp byte[r14], 0
        je kpm_LBB1_47
        mov r13, qword[rdi + 56]
        test r13, r13
        je kpm_LBB1_47
        cmp byte[r13], 0
        je kpm_LBB1_47
        mov rcx, qword[rdi + 64]
        test rcx, rcx
        je kpm_LBB1_47
        cmp byte[rcx], 0
        je kpm_LBB1_47
        mov qword[rbp - 80], rbx
        mov rbx, qword[rdi + 72]
        test rbx, rbx
        je kpm_LBB1_47
        mov dword[rbp - 52], esi
        mov qword[rbp - 72], rdx
        mov qword[rbp - 48], rdi
        mov rax, qword[rdi]
        mov qword[rbp - 64], rax
        mov rdi, r12
        call length
        cmp eax, 255
        jg kpm_LBB1_46
        mov rdi, r14
        call length
        cmp eax, 127
        jg kpm_LBB1_46
        mov rdi, r13
        call length
        cmp eax, 255
        jg kpm_LBB1_46
        mov rdi, rbx
        call length
        cmp eax, 1024
        jg kpm_LBB1_46
        inc r12
        mov rsi, qword[rbp - 48]
        mov rdx, 35184372090881
kpm_LBB1_18:
        movzx eax, r15b
        lea ecx, [rax - 47]
        cmp ecx, 45
        ja kpm_LBB1_19
        bt rdx, rcx
        jb kpm_LBB1_46
kpm_LBB1_19:
        test eax, eax
        je kpm_LBB1_21
        mov r15b, byte[r12]
        inc r12
        jmp kpm_LBB1_18
kpm_LBB1_21:
        mov r12, qword[rsi + 80]
        test r12, r12
        push 1
        pop rbx
        je kpm_LBB1_38
        cmp byte[r12], 47
        jne kpm_LBB1_46
        mov rdi, r12
        call length
        mov rsi, qword[rbp - 48]
        cmp eax, 4095
        jg kpm_LBB1_46
        mov al, 47
kpm_LBB1_25:
        test al, al
        je kpm_LBB1_38
        mov rcx, r12
        mov rdx, rbx
kpm_LBB1_27:
        movzx eax, byte[rcx + rdx]
        test eax, eax
        je kpm_LBB1_32
        cmp eax, 47
        je kpm_LBB1_32
        cmp eax, 58
        je kpm_LBB1_46
        cmp eax, 92
        je kpm_LBB1_46
        inc rdx
        jmp kpm_LBB1_27
kpm_LBB1_32:
        lea r12, [rcx + rdx]
        cmp rdx, 2
        je kpm_LBB1_35
        cmp rdx, 3
        je kpm_LBB1_36
        cmp rdx, 1
        jne kpm_LBB1_25
        jmp kpm_LBB1_46
kpm_LBB1_36:
        cmp byte[rcx + 1], 46
        jne kpm_LBB1_25
        cmp byte[rcx + 2], 46
        jne kpm_LBB1_25
        jmp kpm_LBB1_46
kpm_LBB1_35:
        cmp byte[rcx + 1], 46
        jne kpm_LBB1_25
        jmp kpm_LBB1_46
kpm_LBB1_38:
        mov rdi, qword[rsi + 88]
        test rdi, rdi
        je kpm_LBB1_40
        push 10
        pop rsi
        lea rdx, [rbp - 56]
        call parse_number
        mov rsi, qword[rbp - 48]
        test eax, eax
        je kpm_LBB1_46
kpm_LBB1_40:
        mov rbx, qword[rsi + 96]
        test rbx, rbx
        je kpm_LBB1_41
        mov rdi, rbx
        call length
        cmp eax, 8
        jne kpm_LBB1_46
        mov rdi, rbx
        push 16
        pop rsi
        lea rdx, [rbp - 56]
        call parse_number
        mov rsi, qword[rbp - 48]
        test eax, eax
        push -1
        pop rax
        jne kpm_LBB1_44
        jmp kpm_LBB1_47
kpm_LBB1_41:
        push -1
        pop rax
kpm_LBB1_44:
        mov rcx, qword[rsi + 8]
        mov rdi, qword[rbp - 64]
        mov qword[rdi + 8], rcx
        mov qword[rcx], rdi
        mov rbx, qword[rbp - 80]
        mov rcx, qword[rbx + 8]
        mov qword[rbx + 8], rsi
        mov qword[rsi], rbx
        mov qword[rsi + 8], rcx
        mov qword[rcx], rsi
        mov esi, dword[rbp - 52]
        inc esi
        mov rdx, qword[rbp - 72]
        jmp kpm_LBB1_2
kpm_LBB1_46:
        push -1
        pop rax
kpm_LBB1_47:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kpm_LBB1_3:
        mov eax, esi
        jmp kpm_LBB1_47
        align 16
kpm_LCPI2_0:
        db 16 dup 0
kpm_read_catalog:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1128
        mov rsi, rdi
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kpm_LBB2_4
        mov r15, rax
        mov rdi, rax
        call file_length
        mov rbx, rax
        lea rax, [kpm_L_str_2]
        mov qword[catalog_error], rax
        cmp rbx, 2097152
        jle kpm_LBB2_5
        lea rax, [kpm_L_str_3]
kpm_LBB2_3:
        mov qword[catalog_error], rax
        jmp kpm_LBB2_9
kpm_LBB2_4:
        lea rax, [kpm_L_str_1]
        mov qword[catalog_error], rax
        jmp kpm_LBB2_90
kpm_LBB2_5:
        test rbx, rbx
        jle kpm_LBB2_9
        lea rdi, [rbx + 1]
        call catalog_alloc
        test rax, rax
        je kpm_LBB2_9
        mov r12, rax
        mov byte[rax + rbx], 0
        mov rdi, r15
        mov rsi, rax
        mov edx, ebx
        call read_bytes
        test eax, eax
        jne kpm_LBB2_10
        lea rax, [kpm_L_str_4]
        jmp kpm_LBB2_3
kpm_LBB2_9:
        xor r12d, r12d
kpm_LBB2_10:
        xor r14d, r14d
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r12, r12
        je kpm_LBB2_91
        mov rdi, r12
        call length
        cdqe
        cmp rbx, rax
        jne kpm_LBB2_90
        lea rsi, [kpm_L_str_13]
        mov rdi, r12
        call prefix
        xor ecx, ecx
        test eax, eax
        setne cl
        lea r15, [rcx + 2*rcx]
        add r15, r12
        lea r12, [kpm_L_str_14]
        mov dword[rbp - 84], 0
        xor r13d, r13d
        xor eax, eax
kpm_LBB2_13:
        mov qword[rbp - 112], rax
        movsxd r13, r13d
kpm_LBB2_14:
        mov rdi, r15
        call skip
        mov r15, rax
        movzx eax, byte[rax]
        cmp eax, 60
        je kpm_LBB2_20
        test eax, eax
        je kpm_LBB2_92
        test r13, r13
        je kpm_LBB2_90
kpm_LBB2_17:
        movzx eax, al
        test al, al
        je kpm_LBB2_14
        cmp eax, 60
        je kpm_LBB2_14
        mov al, byte[r15 + 1]
        inc r15
        jmp kpm_LBB2_17
kpm_LBB2_20:
        lea r14, [r15 + 1]
        mov rdi, r14
        mov rbx, r12
        mov rsi, r12
        call prefix
        movzx r12d, byte[r15 + 1]
        test eax, eax
        jne kpm_LBB2_22
        cmp r12d, 63
        jne kpm_LBB2_27
kpm_LBB2_22:
        xor eax, eax
        cmp r12d, 33
        sete al
        lea r14, [r14 + 2*rax + 1]
        lea r15, [kpm_L_str_16]
        lea rax, [kpm_L_str_15]
        cmove r15, rax
kpm_LBB2_23:
        cmp byte[r14], 0
        je kpm_LBB2_90
        mov rdi, r14
        mov rsi, r15
        call prefix
        test eax, eax
        jne kpm_LBB2_26
        inc r14
        jmp kpm_LBB2_23
kpm_LBB2_26:
        xor eax, eax
        cmp r12d, 33
        sete al
        lea r15, [r14 + rax]
        add r15, 2
        mov r12, rbx
        jmp kpm_LBB2_14
kpm_LBB2_27:
        cmp r12d, 47
        jne kpm_LBB2_31
        add r15, 2
        mov qword[rbp - 56], r15
        lea rdi, [rbp - 56]
        call xml_word
        sub r13, 1
        jb kpm_LBB2_90
        mov ecx, edx
        mov r12, rbx
        mov rdx, qword[rbp + 8*r13 - 400]
        mov rdi, qword[rdx]
        mov esi, dword[rdx + 8]
        mov rdx, rax
        call same
        test eax, eax
        je kpm_LBB2_90
        mov rdi, qword[rbp - 56]
        call skip
        lea r15, [rax + 1]
        mov qword[rbp - 56], r15
        cmp byte[rax], 62
        je kpm_LBB2_14
        jmp kpm_LBB2_90
kpm_LBB2_31:
        mov qword[rbp - 56], r14
        lea rdi, [rbp - 56]
        call xml_word
        mov qword[rbp - 104], rax
        mov dword[rbp - 60], edx
        test edx, edx
        je kpm_LBB2_90
        mov r14d, 0
        cmp r13d, 16
        je kpm_LBB2_91
        mov r12, rbx
        test r13d, r13d
        je kpm_LBB2_38
        cmp r13d, 1
        jne kpm_LBB2_40
        mov rdi, qword[rbp - 104]
        mov esi, dword[rbp - 60]
        lea rdx, [kpm_L_str_18]
        call is
        test eax, eax
        je kpm_LBB2_40
        mov eax, dword[rbp - 84]
        cmp eax, 4095
        jg kpm_LBB2_90
        inc eax
        mov dword[rbp - 84], eax
        jmp kpm_LBB2_40
kpm_LBB2_38:
        cmp qword[rbp - 112], 0
        jne kpm_LBB2_90
        mov rdi, qword[rbp - 104]
        mov esi, dword[rbp - 60]
        lea rdx, [kpm_L_str_17]
        call is
        test eax, eax
        je kpm_LBB2_90
kpm_LBB2_40:
        mov r14, qword[rbp - 56]
        push 24
        pop rax
        mov qword[rbp - 96], rax
        xor eax, eax
        mov qword[rbp - 80], rax
kpm_LBB2_41:
        mov rdi, r14
        call skip
        mov r15, rax
        mov qword[rbp - 56], rax
        movzx eax, byte[rax]
        cmp eax, 47
        je kpm_LBB2_83
        cmp eax, 62
        je kpm_LBB2_83
        cmp r14, r15
        je kpm_LBB2_90
        mov r14d, 0
        cmp qword[rbp - 80], 32
        je kpm_LBB2_91
        lea rdi, [rbp - 56]
        call xml_word
        mov qword[rbp - 128], rax
        test edx, edx
        je kpm_LBB2_90
        mov r15d, edx
        xor ecx, ecx
kpm_LBB2_47:
        lea r14, [rcx + 24]
        cmp qword[rbp - 96], r14
        je kpm_LBB2_49
        mov rdi, qword[rbp + rcx - 1168]
        mov esi, dword[rbp + rcx - 1160]
        mov rdx, qword[rbp - 128]
        mov ecx, r15d
        call same
        mov rcx, r14
        mov r14d, 0
        test eax, eax
        je kpm_LBB2_47
        jmp kpm_LBB2_91
kpm_LBB2_49:
        mov rdi, qword[rbp - 56]
        call skip
        cmp byte[rax], 61
        jne kpm_LBB2_90
        inc rax
        mov rdi, rax
        call skip
        mov qword[rbp - 56], rax
        movzx esi, byte[rax]
        cmp esi, 39
        je kpm_LBB2_52
        cmp esi, 34
        jne kpm_LBB2_90
kpm_LBB2_52:
        inc rax
        mov rdx, rax
        mov qword[rbp - 144], rax
        mov r14, rax
        mov dword[rbp - 44], esi
kpm_LBB2_53:
        mov al, byte[r14]
        cmp al, sil
        je kpm_LBB2_82
        cmp al, 32
        jb kpm_LBB2_90
        cmp al, 38
        je kpm_LBB2_59
        movzx ecx, al
        cmp ecx, 60
        je kpm_LBB2_90
        mov rdi, rdx
        mov rdx, r14
        mov r14d, 0
        cmp ecx, 127
        je kpm_LBB2_91
        mov r14, rdx
        inc r14
        mov rdx, rdi
        mov byte[rdi], al
        jmp kpm_LBB2_67
kpm_LBB2_59:
        mov qword[rbp - 72], rdx
        mov rdi, r14
        lea rsi, [kpm_L_str_19]
        call prefix
        test eax, eax
        je kpm_LBB2_61
        mov rdx, qword[rbp - 72]
        mov byte[rdx], 38
        add r14, 5
        jmp kpm_LBB2_66
kpm_LBB2_61:
        mov rdi, r14
        lea rsi, [kpm_L_str_20]
        call prefix
        test eax, eax
        je kpm_LBB2_63
        mov rdx, qword[rbp - 72]
        mov byte[rdx], 60
        jmp kpm_LBB2_65
kpm_LBB2_63:
        mov rdi, r14
        lea rsi, [kpm_L_str_21]
        call prefix
        test eax, eax
        je kpm_LBB2_68
        mov rdx, qword[rbp - 72]
        mov byte[rdx], 62
kpm_LBB2_65:
        add r14, 4
kpm_LBB2_66:
        mov esi, dword[rbp - 44]
kpm_LBB2_67:
        inc rdx
        jmp kpm_LBB2_53
kpm_LBB2_68:
        mov rdi, r14
        lea rsi, [kpm_L_str_22]
        call prefix
        test eax, eax
        je kpm_LBB2_70
        mov rdx, qword[rbp - 72]
        mov byte[rdx], 39
        jmp kpm_LBB2_72
kpm_LBB2_70:
        mov rdi, r14
        lea rsi, [kpm_L_str_23]
        call prefix
        test eax, eax
        je kpm_LBB2_73
        mov rdx, qword[rbp - 72]
        mov byte[rdx], 34
kpm_LBB2_72:
        add r14, 6
        jmp kpm_LBB2_66
kpm_LBB2_73:
        cmp byte[r14 + 1], 35
        jne kpm_LBB2_90
        mov al, byte[r14 + 2]
        xor ecx, ecx
        cmp al, 120
        sete cl
        lea rdi, [r14 + rcx]
        add rdi, 2
        add r14, rcx
        add r14, 3
kpm_LBB2_75:
        movzx ecx, byte[r14 - 1]
        test ecx, ecx
        je kpm_LBB2_90
        cmp ecx, 59
        je kpm_LBB2_78
        inc r14
        jmp kpm_LBB2_75
kpm_LBB2_78:
        cmp al, 120
        mov qword[rbp - 136], r14
        mov byte[r14 - 1], 0
        push 10
        pop rsi
        push 16
        pop rax
        cmove esi, eax
        lea rdx, [rbp - 116]
        call parse_number
        test eax, eax
        je kpm_LBB2_90
        mov eax, dword[rbp - 116]
        cmp eax, 32
        jb kpm_LBB2_90
        cmp eax, 126
        ja kpm_LBB2_90
        mov rdx, qword[rbp - 72]
        mov byte[rdx], al
        mov r12, rbx
        mov r14, qword[rbp - 136]
        jmp kpm_LBB2_66
kpm_LBB2_82:
        mov byte[rdx], 0
        inc r14
        mov qword[rbp - 56], r14
        mov rcx, qword[rbp - 80]
        imul rax, rcx, 24
        inc rcx
        mov qword[rbp - 80], rcx
        mov rcx, qword[rbp - 128]
        mov qword[rbp + rax - 1168], rcx
        mov dword[rbp + rax - 1160], r15d
        mov rcx, qword[rbp - 144]
        mov qword[rbp + rax - 1152], rcx
        add qword[rbp - 96], 24
        jmp kpm_LBB2_41
kpm_LBB2_83:
        mov eax, dword[rbp - 80]
        imul rax, rax, 24
        mov rbx, rax
        lea rdi, [rax + 48]
        call catalog_alloc
        test rax, rax
        je kpm_LBB2_90
        mov r14, rax
        lea rdi, [rax + 48]
        mov qword[rbp - 96], rdi
        lea rsi, [rbp - 1168]
        mov rdx, rbx
        call memcpy
        mov rax, qword[rbp - 104]
        mov qword[r14], rax
        mov eax, dword[rbp - 60]
        mov dword[r14 + 8], eax
        mov rax, qword[rbp - 96]
        mov qword[r14 + 16], rax
        mov rax, qword[rbp - 80]
        mov dword[r14 + 24], eax
        xorps xmm0, xmm0
        movups dqword[r14 + 32], xmm0
        mov rax, r14
        test r13d, r13d
        je kpm_LBB2_86
        lea rax, [r14 + 40]
        mov rcx, r13
        shl rcx, 32
        mov rdx, -4294967296
        add rcx, rdx
        sar rcx, 29
        mov rdx, qword[rbp + rcx - 272]
        mov qword[rdx], r14
        mov qword[rbp + rcx - 272], rax
        mov rax, qword[rbp - 112]
kpm_LBB2_86:
        mov cl, byte[r15]
        cmp cl, 47
        jne kpm_LBB2_88
        mov cl, byte[r15 + 1]
        inc r15
        jmp kpm_LBB2_89
kpm_LBB2_88:
        mov rdx, r14
        add rdx, 32
        movsxd rsi, r13d
        mov qword[rbp + 8*rsi - 400], r14
        inc r13
        mov qword[rbp + 8*rsi - 272], rdx
kpm_LBB2_89:
        inc r15
        mov qword[rbp - 56], r15
        cmp cl, 62
        je kpm_LBB2_13
kpm_LBB2_90:
        xor r14d, r14d
kpm_LBB2_91:
        mov rax, r14
        add rsp, 1128
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kpm_LBB2_92:
        xor r14d, r14d
        test r13d, r13d
        cmove r14, qword[rbp - 112]
        jmp kpm_LBB2_91
file_length:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        xor r14d, r14d
        push 7
        pop r15
        push 2
        pop rcx
        mov rdi, r15
        mov rsi, rbx
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rdi, r15
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        neg rax
        sbb r14, r14
        or r14, r12
        mov rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
read_bytes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        push 5
        pop r12
kpm_LBB4_1:
        test ebx, ebx
        je kpm_LBB4_2
        mov eax, 16384
        cmp ebx, eax
        mov ecx, 16384
        cmovb ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg kpm_LBB4_1
        jmp kpm_LBB4_4
kpm_LBB4_2:
        push 1
        pop rax
        mov r13d, eax
kpm_LBB4_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
kpm_LBB5_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne kpm_LBB5_1
        pop rbp
        ret
kpm_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        test rdi, rdi
        lea rbx, [kpm_L_str_5]
        cmovne rbx, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r14
        cmp rax, 1
        jne kpm_LBB6_1
        mov rdi, rbx
        call length
        cmp eax, 4096
        jl kpm_LBB6_5
kpm_LBB6_4:
        lea rdi, [kpm_L_str_24]
        call write
        jmp kpm_LBB6_124
kpm_LBB6_1:
        lea r12, [launch]
        lea rsi, [kpm_L_str_6]
        mov rdi, r12
        call text
        mov r15, rax
        mov rdi, rbx
        call length
        cdqe
        sub r12, r15
        add r12, 4096
        cmp r12, rax
        jle kpm_LBB6_124
        mov rdi, r15
        mov rsi, rbx
        call text
        lea rdx, [kpm_L_str_7]
        lea rcx, [launch]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        mov r14, rax
        shr r14, 63
        jmp kpm_LBB6_124
kpm_LBB6_5:
        lea r14, [args]
        mov rdi, r14
        mov rsi, rbx
        call text
        mov rdi, r14
        call skip
        mov r14, rax
        xor eax, eax
        mov qword[rbp - 56], rax
        push 1
        pop r15
        mov r8, 4294976000
        xor eax, eax
        mov qword[rbp - 48], rax
        xor r13d, r13d
kpm_LBB6_6:
        mov al, 1
        xor ecx, ecx
kpm_LBB6_7:
        mov ebx, eax
        mov al, byte[r14]
        test al, al
        mov qword[rbp - 96], r13
        je kpm_LBB6_44
        xor ecx, ecx
        cmp al, 34
        sete cl
        mov r13, r14
        add r13, rcx
        xor ecx, ecx
        mov rdi, r13
kpm_LBB6_9:
        movzx edx, byte[rdi]
        test edx, edx
        je kpm_LBB6_18
        cmp al, 34
        jne kpm_LBB6_12
        xor esi, esi
        cmp edx, 34
        setne sil
        jmp kpm_LBB6_16
kpm_LBB6_12:
        cmp edx, 32
        ja kpm_LBB6_14
        mov esi, edx
        bt r8, rsi
        mov esi, r15d
        jb kpm_LBB6_15
kpm_LBB6_14:
        xor esi, esi
        cmp edx, 10
        sete sil
kpm_LBB6_15:
        xor esi, 1
kpm_LBB6_16:
        test esi, esi
        je kpm_LBB6_18
        inc rdi
        dec rcx
        jmp kpm_LBB6_9
kpm_LBB6_18:
        test rcx, rcx
        je kpm_LBB6_23
        cmp al, 34
        jne kpm_LBB6_25
        test edx, edx
        je kpm_LBB6_23
        movzx eax, byte[rdi + 1]
        cmp rax, 32
        ja kpm_LBB6_23
        mov rcx, 4294977025
        bt rcx, rax
        jb kpm_LBB6_26
        jmp kpm_LBB6_23
kpm_LBB6_25:
        test edx, edx
        je kpm_LBB6_27
kpm_LBB6_26:
        mov byte[rdi], 0
        inc rdi
kpm_LBB6_27:
        call skip
        mov r14, rax
        test bl, 1
        je kpm_LBB6_35
        cmp byte[r13], 45
        jne kpm_LBB6_29
        lea r12, [r13 + 1]
        lea rax, [r13 + 2]
        cmp byte[r13 + 1], 45
        cmove r12, rax
        mov rdi, r12
        lea rsi, [kpm_L_str_8]
        call equal
        test eax, eax
        jne kpm_LBB6_31
        mov rdi, r12
        lea rsi, [kpm_L_str_9]
        call equal
        test eax, eax
        mov r13, qword[rbp - 96]
        je kpm_LBB6_36
        test r13, r13
        jne kpm_LBB6_36
        xor r13d, r13d
kpm_LBB6_35:
        mov eax, ebx
        xor al, 1
        mov ecx, ebx
        mov r8, 4294976000
        jmp kpm_LBB6_7
kpm_LBB6_29:
        cmp qword[rbp - 48], 0
        mov qword[rbp - 48], r13
        mov r13, qword[rbp - 96]
        mov r8, 4294976000
        je kpm_LBB6_6
        jmp kpm_LBB6_23
kpm_LBB6_36:
        cmp dword[rbp - 56], 0
        jne kpm_LBB6_23
        mov rdi, r12
        lea rsi, [kpm_L_str_10]
        call equal
        mov ecx, 154
        mov qword[rbp - 56], rcx
        test eax, eax
        mov r8, 4294976000
        jne kpm_LBB6_6
        mov rdi, r12
        lea rsi, [kpm_L_str_11]
        call equal
        mov r8, 4294976000
        mov ecx, 153
        mov qword[rbp - 56], rcx
        test eax, eax
        jne kpm_LBB6_6
        lea rbx, [longopts]
kpm_LBB6_40:
        mov rsi, qword[rbx]
        test rsi, rsi
        je kpm_LBB6_23
        mov rdi, r12
        call equal
        test eax, eax
        jne kpm_LBB6_43
        add rbx, 32
        jmp kpm_LBB6_40
kpm_LBB6_43:
        mov eax, dword[rbx + 24]
        mov qword[rbp - 56], rax
        mov r8, 4294976000
        jmp kpm_LBB6_6
kpm_LBB6_23:
        lea rdi, [kpm_L_str_24]
kpm_LBB6_24:
        call write
        push 1
        pop r14
kpm_LBB6_124:
        mov eax, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kpm_LBB6_44:
        mov r14, qword[rbp - 56]
        test r14d, r14d
        setne al
        test bl, al
        je kpm_LBB6_45
        cmp r14d, 153
        jne kpm_LBB6_48
        lea rdi, [kpm_L_str_12]
        jmp kpm_LBB6_24
kpm_LBB6_45:
        cmp qword[rbp - 48], 0
        setne al
        or cl, al
        test r13, r13
        setne al
        or al, cl
        movzx r14d, al
        and r14d, 1
        jmp kpm_LBB6_4
kpm_LBB6_31:
        lea rdi, [kpm_L_str_24]
        call write
        xor r14d, r14d
        jmp kpm_LBB6_124
kpm_LBB6_48:
        mov rax, qword[rbp - 48]
        test rax, rax
        lea rsi, [default_path]
        cmovne rsi, rax
        lea r12, [rbp - 112]
        mov qword[r12], r12
        mov qword[r12 + 8], r12
        mov rdi, r12
        call build_server_list
        test eax, eax
        js kpm_LBB6_49
        cmp r14d, 152
        lea rax, [kpm_L_str_30]
        lea rcx, [kpm_L_str_31]
        cmove rcx, rax
        cmp r14d, 151
        lea rdi, [kpm_L_str_29]
        cmovne rdi, rcx
        call write
        xor eax, eax
        mov qword[rbp - 88], rax
        push 1
        pop r14
        mov r15, r12
        xor ebx, ebx
kpm_LBB6_51:
        mov dword[rbp - 68], ebx
kpm_LBB6_52:
        mov r15, qword[r15]
        cmp r15, r12
        je kpm_LBB6_118
        mov rdi, qword[r15 + 40]
        mov rsi, r13
        call matches
        test eax, eax
        jne kpm_LBB6_56
        mov rdi, qword[r15 + 56]
        mov rsi, r13
        call matches
        test eax, eax
        jne kpm_LBB6_56
        mov rdi, qword[r15 + 72]
        mov rsi, r13
        call matches
        test eax, eax
        je kpm_LBB6_52
kpm_LBB6_56:
        cmp dword[rbp - 56], 151
        je kpm_LBB6_57
        mov rsi, qword[r15 + 80]
        test rsi, rsi
        jne kpm_LBB6_60
        lea rbx, [fallback]
        mov rdi, rbx
        lea rsi, [kpm_L_str_41]
        call text
        mov rsi, qword[r15 + 40]
        mov rdi, rax
        call text
        mov rdi, rax
        lea rsi, [kpm_L_str_42]
        call text
        mov rsi, rbx
kpm_LBB6_60:
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ebx, r14d
        test rax, rax
        js kpm_LBB6_103
        mov r12, rax
        mov rdi, rax
        call file_length
        push 5
        pop rbx
        test rax, rax
        js kpm_LBB6_102
        push 2
        pop rbx
        cmp rax, 24
        jb kpm_LBB6_102
        mov rdi, r12
        lea rsi, [block]
        push 24
        pop rdx
        mov qword[rbp - 80], rax
        call read_bytes
        push 5
        pop rbx
        test eax, eax
        je kpm_LBB6_102
        push 8
        pop rdi
        call little32
        mov dword[rbp - 48], eax
        push 12
        pop rdi
        call little32
        mov dword[rbp - 72], eax
        push 16
        pop rdi
        call little32
        xor r13d, r13d
        test al, 10
        setne r13b
        shl r13d, 4
        add r13d, 24
        mov dword[rbp - 60], eax
        test al, 4
        push 48
        pop rax
        cmovne r13d, eax
        lea rdi, [block]
        lea rsi, [kpm_L_str_43]
        call prefix
        push 2
        pop rbx
        test eax, eax
        je kpm_LBB6_102
        cmp dword[rbp - 48], r13d
        jne kpm_LBB6_102
        cmp dword[rbp - 60], 15
        ja kpm_LBB6_102
        push 20
        pop rdi
        call little32
        mov rcx, qword[rbp - 80]
        test eax, eax
        jne kpm_LBB6_102
        mov eax, dword[rbp - 48]
        cmp dword[rbp - 72], eax
        jb kpm_LBB6_102
        mov eax, dword[rbp - 72]
        cmp rcx, rax
        jbe kpm_LBB6_102
        cmp dword[rbp - 48], 25
        jb kpm_LBB6_79
        mov edx, dword[rbp - 48]
        add edx, -24
        mov rdi, r12
        lea rsi, [block+24]
        call read_bytes
        push 5
        pop rbx
        test eax, eax
        je kpm_LBB6_102
        test byte[rbp - 60], 2
        jne kpm_LBB6_74
        push 24
        pop rdi
        call little32
        mov r13d, eax
        push 28
        pop rdi
        call little32
        mov ebx, eax
        or ebx, r13d
        push 32
        pop rdi
        call little32
        or eax, ebx
        push 2
        pop rbx
        jne kpm_LBB6_102
kpm_LBB6_74:
        push 36
        pop rdi
        call little32
        cmp dword[rbp - 60], 8
        jae kpm_LBB6_75
        push 2
        pop rbx
        test eax, eax
        jne kpm_LBB6_102
        jmp kpm_LBB6_79
kpm_LBB6_75:
        push 2
        pop rbx
        test eax, eax
        je kpm_LBB6_102
        cmp eax, 134217728
        ja kpm_LBB6_102
        and eax, 4095
        jne kpm_LBB6_102
kpm_LBB6_79:
        test byte[rbp - 60], 4
        jne kpm_LBB6_80
kpm_LBB6_85:
        and dword[rbp - 64], 0
        mov rdi, qword[r15 + 88]
        test rdi, rdi
        je kpm_LBB6_87
        push 10
        pop rsi
        lea rdx, [rbp - 64]
        call parse_number
        mov eax, dword[rbp - 64]
        push 3
        pop rbx
        cmp qword[rbp - 80], rax
        jne kpm_LBB6_102
kpm_LBB6_87:
        mov rdi, qword[r15 + 96]
        test rdi, rdi
        je kpm_LBB6_101
        push 16
        pop rsi
        lea rdx, [rbp - 64]
        call parse_number
        push 7
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, qword[rbp - 80]
        push 5
        pop rbx
        test rax, rax
        jne kpm_LBB6_102
        push -1
        pop r13
        lea rsi, [block]
kpm_LBB6_90:
        test rcx, rcx
        je kpm_LBB6_100
        mov eax, 16384
        cmp rcx, rax
        mov ebx, 16384
        mov qword[rbp - 80], rcx
        cmovl rbx, rcx
        mov rdi, r12
        mov edx, ebx
        call read_bytes
        test eax, eax
        je kpm_LBB6_92
        test rbx, rbx
        mov eax, 0
        cmovg rax, rbx
        xor ecx, ecx
        lea rsi, [block]
        push 8
        pop r8
kpm_LBB6_94:
        cmp rcx, rax
        je kpm_LBB6_99
        movzx edx, byte[rcx + rsi]
        xor r13d, edx
        mov edx, r8d
kpm_LBB6_96:
        sub edx, 1
        jb kpm_LBB6_97
        mov edi, r13d
        shr edi, 1
        and r13d, 1
        neg r13d
        and r13d, -306674912
        xor r13d, edi
        jmp kpm_LBB6_96
kpm_LBB6_97:
        inc rcx
        jmp kpm_LBB6_94
kpm_LBB6_99:
        mov rcx, qword[rbp - 80]
        sub rcx, rbx
        jmp kpm_LBB6_90
kpm_LBB6_80:
        push 40
        pop rdi
        call little32
        mov r13d, eax
        push 44
        pop rdi
        call little32
        mov rcx, qword[rbp - 80]
        test r13w, 4095
        jne kpm_LBB6_102
        cmp dword[rbp - 72], r13d
        jae kpm_LBB6_102
        mov edx, r13d
        sub rcx, rdx
        jb kpm_LBB6_102
        cmp eax, 268435456
        ja kpm_LBB6_102
        mov eax, eax
        cmp rcx, rax
        jle kpm_LBB6_85
        jmp kpm_LBB6_102
kpm_LBB6_100:
        xor r13d, dword[rbp - 64]
        push 4
        pop rbx
        cmp r13d, -1
        jne kpm_LBB6_102
kpm_LBB6_101:
        xor ebx, ebx
        jmp kpm_LBB6_102
kpm_LBB6_92:
        push 5
        pop rbx
kpm_LBB6_102:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, qword[rbp - 96]
kpm_LBB6_103:
        cmp dword[rbp - 56], 152
        lea r12, [rbp - 112]
        jne kpm_LBB6_105
        test ebx, ebx
        jne kpm_LBB6_52
kpm_LBB6_105:
        cmp ebx, 1
        mov rax, qword[rbp - 88]
        sbb eax, -1
        mov qword[rbp - 88], rax
        cmp dword[rbp - 56], 154
        jne kpm_LBB6_57
        lea rsi, [kpm_L_str_32]
        test ebx, ebx
        je kpm_LBB6_114
        cmp ebx, 1
        je kpm_LBB6_111
        cmp ebx, 2
        je kpm_LBB6_112
        cmp ebx, 3
        jne kpm_LBB6_110
        lea rsi, [kpm_L_str_35]
        jmp kpm_LBB6_114
kpm_LBB6_57:
        lea rdi, [launch]
        jmp kpm_LBB6_115
kpm_LBB6_111:
        lea rsi, [kpm_L_str_33]
        jmp kpm_LBB6_114
kpm_LBB6_112:
        lea rsi, [kpm_L_str_34]
        jmp kpm_LBB6_114
kpm_LBB6_110:
        cmp ebx, 4
        lea rsi, [kpm_L_str_37]
        lea rax, [kpm_L_str_36]
        cmove rsi, rax
kpm_LBB6_114:
        lea rdi, [launch]
        call text
        mov rdi, rax
kpm_LBB6_115:
        mov rsi, qword[r15 + 40]
        call text
        mov bl, 45
        mov byte[rax], bl
        lea rdi, [rax + 1]
        mov rsi, qword[r15 + 48]
        call text
        mov byte[rax], bl
        lea rdi, [rax + 1]
        mov rsi, qword[r15 + 56]
        call text
        test r13, r13
        je kpm_LBB6_117
        mov rdi, rax
        lea rsi, [kpm_L_str_38]
        call text
        mov rsi, qword[r15 + 72]
        mov rdi, rax
        call text
kpm_LBB6_117:
        mov ebx, dword[rbp - 68]
        inc ebx
        mov rdi, rax
        lea rsi, [kpm_L_str_28]
        call text
        lea rdi, [launch]
        call write
        test eax, eax
        jne kpm_LBB6_51
        jmp kpm_LBB6_122
kpm_LBB6_118:
        lea rdi, [line]
        lea rsi, [kpm_L_str_39]
        call text
        mov esi, dword[rbp - 68]
        mov rdi, rax
        call number
        cmp dword[rbp - 56], 154
        jne kpm_LBB6_119
        lea rsi, [kpm_L_str_40]
        mov rdi, rax
        call text
        mov rbx, qword[rbp - 88]
        mov esi, ebx
        mov rdi, rax
        call number
        jmp kpm_LBB6_121
kpm_LBB6_49:
        mov rdi, qword[catalog_error]
        call write
        lea rdi, [kpm_L_str_28]
        call write
        push 1
        pop r14
        jmp kpm_LBB6_122
kpm_LBB6_119:
        mov rbx, qword[rbp - 88]
kpm_LBB6_121:
        lea rsi, [kpm_L_str_28]
        mov rdi, rax
        call text
        lea rdi, [line]
        call write
        xor r14d, r14d
        test ebx, ebx
        setne r14b
kpm_LBB6_122:
        cmp qword[arena], 0
        je kpm_LBB6_124
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp kpm_LBB6_124
text:
        push rbp
        mov rbp, rsp
        mov rax, rdi
kpm_LBB7_1:
        mov cl, byte[rsi]
        test cl, cl
        je kpm_LBB7_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp kpm_LBB7_1
kpm_LBB7_3:
        mov byte[rax], 0
        pop rbp
        ret
skip:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rcx, 4294977024
kpm_LBB8_1:
        movzx edx, byte[rax]
        cmp rdx, 32
        ja kpm_LBB8_4
        bt rcx, rdx
        jae kpm_LBB8_4
        inc rax
        jmp kpm_LBB8_1
kpm_LBB8_4:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
kpm_LBB9_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je kpm_LBB9_4
        cmp cl, dl
        jne kpm_LBB9_4
        inc rax
        jmp kpm_LBB9_1
kpm_LBB9_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call length
        mov r14d, eax
        push 14
        pop r15
        push 1
        pop r12
kpm_LBB10_1:
        test r14d, r14d
        je kpm_LBB10_2
        movsxd rcx, r14d
        xor r13d, r13d
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        sub r14d, eax
        add rbx, rax
        test rax, rax
        jg kpm_LBB10_1
        jmp kpm_LBB10_4
kpm_LBB10_2:
        push 1
        pop rax
        mov r13d, eax
kpm_LBB10_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
parse_number:
        mov al, byte[rdi]
        test al, al
        je kpm_LBB11_1
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        inc rdi
        xor r9d, r9d
        push 99
        pop r10
        xor r8d, r8d
kpm_LBB11_5:
        test al, al
        je kpm_LBB11_11
        movsx r11d, al
        add al, -48
        cmp al, 9
        ja kpm_LBB11_8
        add r11d, -48
        jmp kpm_LBB11_9
kpm_LBB11_8:
        lea eax, [r11 - 65]
        lea edx, [r11 + 32]
        cmp eax, 26
        cmovae edx, r11d
        lea eax, [rdx - 97]
        add edx, -87
        cmp eax, 6
        cmovae edx, r10d
        mov r11d, edx
kpm_LBB11_9:
        cmp r11d, esi
        jae kpm_LBB11_10
        mov eax, r11d
        not eax
        xor edx, edx
        div esi
        cmp r9d, eax
        ja kpm_LBB11_13
        imul r9d, esi
        add r9d, r11d
        mov al, byte[rdi]
        inc rdi
        jmp kpm_LBB11_5
kpm_LBB11_1:
        xor r8d, r8d
        jmp kpm_LBB11_2
kpm_LBB11_11:
        mov dword[rcx], r9d
        push 1
        pop r8
        jmp kpm_LBB11_13
kpm_LBB11_10:
        xor r8d, r8d
kpm_LBB11_13:
        pop rbp
kpm_LBB11_2:
        mov eax, r8d
        ret
prefix:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
kpm_LBB12_1:
        mov dl, byte[rsi + rcx]
        test dl, dl
        je kpm_LBB12_4
        lea r8, [rcx + 1]
        cmp byte[rdi + rcx], dl
        mov rcx, r8
        je kpm_LBB12_1
        xor eax, eax
kpm_LBB12_4:
        pop rbp
        ret
xml_word:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        xor edx, edx
        mov rcx, rax
kpm_LBB13_1:
        movsx esi, byte[rcx]
        movzx r8d, sil
        lea r10d, [rsi - 65]
        lea r9d, [rsi + 32]
        cmp r10d, 26
        cmovae r9d, esi
        cmp r9d, 97
        jl kpm_LBB13_3
        cmp r9d, 123
        jb kpm_LBB13_8
kpm_LBB13_3:
        cmp r8d, 58
        je kpm_LBB13_8
        cmp r8d, 95
        je kpm_LBB13_8
        cmp rcx, rax
        jbe kpm_LBB13_9
        lea r8d, [rsi - 45]
        cmp r8b, 2
        jb kpm_LBB13_8
        add esi, -48
        cmp sil, 9
        ja kpm_LBB13_9
kpm_LBB13_8:
        inc rcx
        mov qword[rdi], rcx
        inc edx
        jmp kpm_LBB13_1
kpm_LBB13_9:
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp esi, ecx
        jne kpm_LBB14_5
        movsxd rcx, esi
        xor eax, eax
        test esi, esi
        cmovle esi, eax
kpm_LBB14_2:
        mov r8, rax
        cmp rsi, rax
        je kpm_LBB14_4
        mov r9b, byte[rdi + r8]
        lea rax, [r8 + 1]
        cmp r9b, byte[rdx + r8]
        je kpm_LBB14_2
kpm_LBB14_4:
        xor eax, eax
        cmp r8, rcx
        setge al
kpm_LBB14_5:
        pop rbp
        ret
is:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r15d, esi
        mov r14, rdi
        mov rdi, rdx
        call length
        cmp eax, r15d
        jne kpm_LBB15_1
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp prefix
kpm_LBB15_1:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
matches:
        push 1
        pop rax
        test rsi, rsi
        je kpm_LBB16_5
        push rbp
        mov rbp, rsp
kpm_LBB16_2:
        cmp byte[rdi], 0
        je kpm_LBB16_3
        xor ecx, ecx
kpm_LBB16_7:
        movsx edx, byte[rsi + rcx]
        test edx, edx
        je kpm_LBB16_4
        movsx r8d, byte[rdi + rcx]
        lea r9d, [r8 - 65]
        lea r10d, [r8 + 32]
        cmp r9d, 26
        cmovae r10d, r8d
        lea r8d, [rdx - 65]
        lea r9d, [rdx + 32]
        cmp r8d, 26
        cmovae r9d, edx
        inc rcx
        cmp r10d, r9d
        je kpm_LBB16_7
        inc rdi
        jmp kpm_LBB16_2
kpm_LBB16_3:
        xor eax, eax
kpm_LBB16_4:
        pop rbp
kpm_LBB16_5:
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
kpm_LBB17_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov byte[rbp + rcx - 32], dl
        inc rcx
        cmp rsi, 9
        mov rsi, rax
        ja kpm_LBB17_1
        movsxd rcx, ecx
        mov rax, rcx
kpm_LBB17_3:
        sub rax, 1
        jb kpm_LBB17_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp kpm_LBB17_3
kpm_LBB17_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
little32:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [block]
        mov eax, dword[rax + rcx]
        pop rbp
        ret
kpm_L_str:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
kpm_L_str_1:
        db 67,111,108,108,101,99,116,105,111,110,32,109,105,115,115,105,110,103,0
kpm_L_str_2:
        db 73,110,118,97,108,105,100,32,99,111,108,108,101,99,116,105,111,110,0
kpm_L_str_3:
        db 67,111,108,108,101,99,116,105,111,110,32,116,111,111,32,108,97,114,103,101,0
kpm_L_str_4:
        db 82,101,97,100,32,102,97,105,108,101,100,0
kpm_L_str_5:
        db 1 dup 0
kpm_L_str_6:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,75,80,77,46,66,73,78,32,0
kpm_L_str_7:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
kpm_L_str_8:
        db 104,101,108,112,0
kpm_L_str_9:
        db 102,105,108,116,101,114,0
kpm_L_str_10:
        db 118,101,114,105,102,121,0
kpm_L_str_11:
        db 105,110,115,116,97,108,108,0
        align 16
longopts:
        dq kpm_L_str_25
        dd 0
        db 4 dup 0
        dq 0
        dd 151
        db 4 dup 0
        dq kpm_L_str_26
        dd 0
        db 4 dup 0
        dq 0
        dd 152
        db 4 dup 0
        dq kpm_L_str_27
        dd 0
        db 4 dup 0
        dq 0
        dd 153
        db 4 dup 0
        db 32 dup 0
kpm_L_str_12:
        db 82,101,97,100,45,111,110,108,121,32,109,111,100,101,46,32,78,111,32,112,97,99,107,97,103,101,115,32,105,110,115,116,97,108,108,101,100,46,10,0
        align 16
default_path:
        db 47,75,79,76,73,66,82,73,79,83,47,75,80,77,47,80,65,67,75,65,71,69,83,46,88,77,76,0
kpm_L_str_13:
        db 239,187,191,0
kpm_L_str_14:
        db 33,45,45,0
kpm_L_str_15:
        db 45,45,62,0
kpm_L_str_16:
        db 63,62,0
kpm_L_str_17:
        db 99,111,108,108,101,99,116,105,111,110,0
kpm_L_str_18:
        db 112,97,99,107,97,103,101,0
kpm_L_str_19:
        db 38,97,109,112,59,0
kpm_L_str_20:
        db 38,108,116,59,0
kpm_L_str_21:
        db 38,103,116,59,0
kpm_L_str_22:
        db 38,97,112,111,115,59,0
kpm_L_str_23:
        db 38,113,117,111,116,59,0
kpm_L_str_24:
        db 85,115,97,103,101,58,32,107,112,109,32,91,111,112,116,105,111,110,93,32,91,112,97,99,107,97,103,101,115,46,120,109,108,93,32,91,45,45,102,105,108,116,101,114,32,116,101,120,116,93,10,32,32,45,45,108,105,115,116,45,112,97,99,107,97,103,101,115,32,32,32,115,104,111,119,32,97,118,97,105,108,97,98,108,101,32,112,97,99,107,97,103,101,115,10,32,32,45,45,108,105,115,116,45,105,110,115,116,97,108,108,101,100,32,32,115,104,111,119,32,118,101,114,105,102,105,101,100,32,110,97,116,105,118,101,32,97,112,112,108,105,99,97,116,105,111,110,115,10,32,32,45,45,118,101,114,105,102,121,32,32,32,32,32,32,32,32,32,32,99,104,101,99,107,32,112,97,116,104,115,44,32,104,101,97,100,101,114,115,32,97,110,100,32,111,112,116,105,111,110,97,108,32,115,105,122,101,47,67,82,67,51,50,10,32,32,45,45,105,110,115,116,97,108,108,45,97,108,108,32,32,32,32,32,117,110,97,118,97,105,108,97,98,108,101,32,105,110,32,114,101,97,100,45,111,110,108,121,32,109,111,100,101,10,32,32,45,45,102,105,108,116,101,114,32,116,101,120,116,32,32,32,32,32,109,97,116,99,104,32,110,97,109,101,44,32,103,114,111,117,112,32,111,114,32,100,101,115,99,114,105,112,116,105,111,110,10,0
kpm_L_str_25:
        db 108,105,115,116,45,112,97,99,107,97,103,101,115,0
kpm_L_str_26:
        db 108,105,115,116,45,105,110,115,116,97,108,108,101,100,0
kpm_L_str_27:
        db 105,110,115,116,97,108,108,45,97,108,108,0
kpm_L_str_28:
        db 10,0
kpm_L_str_29:
        db 97,118,97,105,108,97,98,108,101,32,112,97,99,107,97,103,101,115,58,10,10,0
kpm_L_str_30:
        db 105,110,115,116,97,108,108,101,100,32,112,97,99,107,97,103,101,115,58,10,10,0
kpm_L_str_31:
        db 112,97,99,107,97,103,101,32,118,101,114,105,102,105,99,97,116,105,111,110,58,10,10,0
kpm_L_str_32:
        db 79,75,32,0
kpm_L_str_33:
        db 77,73,83,83,73,78,71,32,0
kpm_L_str_34:
        db 78,79,84,45,75,54,52,32,0
kpm_L_str_35:
        db 83,73,90,69,32,0
kpm_L_str_36:
        db 67,82,67,51,50,32,0
kpm_L_str_37:
        db 73,79,32,0
kpm_L_str_38:
        db 32,32,0
kpm_L_str_39:
        db 80,97,99,107,97,103,101,115,32,0
kpm_L_str_40:
        db 44,32,102,97,105,108,101,100,32,0
kpm_L_str_41:
        db 47,80,82,79,71,82,65,77,83,47,0
kpm_L_str_42:
        db 46,66,73,78,0
kpm_L_str_43:
        db 75,54,52,65,80,80,48,49,0
virtual at kpm_bss
        align 8
used:
        rb 8
        align 8
capacity:
        rb 8
        align 8
arena:
        rb 8
        align 8
catalog_error:
        rb 8
        align 16
launch:
        rb 4096
        align 16
args:
        rb 4096
        align 16
line:
        rb 80
        align 16
fallback:
        rb 4096
        align 16
block:
        rb 16384
kpm_cpp_bss = $
end virtual
