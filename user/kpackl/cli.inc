; Generated native x86-64 assembly.
kpackl_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        test rdi, rdi
        je kp_cli_LBB0_98
kp_cli_LBB0_1:
        movzx esi, byte[rdi]
        cmp esi, 32
        je kp_cli_LBB0_3
        cmp esi, 9
        jne kp_cli_LBB0_4
kp_cli_LBB0_3:
        inc rdi
        jmp kp_cli_LBB0_1
kp_cli_LBB0_4:
        xor edx, edx
        cmp sil, 34
        sete dl
        xor ecx, ecx
        lea rax, [path]
kp_cli_LBB0_5:
        lea r8, [rdx + rcx]
        movzx r8d, byte[rdi + r8]
        test r8d, r8d
        je kp_cli_LBB0_97
        cmp sil, 34
        jne kp_cli_LBB0_20
        cmp r8b, 34
        je kp_cli_LBB0_8
        jmp kp_cli_LBB0_22
kp_cli_LBB0_20:
        cmp r8d, 9
        je kp_cli_LBB0_97
        cmp r8d, 32
        je kp_cli_LBB0_97
kp_cli_LBB0_22:
        cmp rcx, 4095
        je kp_cli_LBB0_98
        mov byte[rcx + rax], r8b
        inc rcx
        jmp kp_cli_LBB0_5
kp_cli_LBB0_97:
        cmp sil, 34
        sete sil
        test rcx, rcx
        sete r8b
        or r8b, sil
        je kp_cli_LBB0_9
        jmp kp_cli_LBB0_98
kp_cli_LBB0_8:
        test rcx, rcx
        je kp_cli_LBB0_98
kp_cli_LBB0_9:
        lea rdx, [rdi + 2*rdx]
        add rdx, rcx
kp_cli_LBB0_10:
        movzx esi, byte[rdx]
        cmp esi, 9
        je kp_cli_LBB0_24
        cmp esi, 32
        jne kp_cli_LBB0_12
kp_cli_LBB0_24:
        inc rdx
        jmp kp_cli_LBB0_10
kp_cli_LBB0_12:
        test esi, esi
        jne kp_cli_LBB0_98
        mov byte[rcx + rax], 0
        lea rcx, [path+1]
kp_cli_LBB0_14:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je kp_cli_LBB0_25
        test edx, edx
        je kp_cli_LBB0_16
        jmp kp_cli_LBB0_26
kp_cli_LBB0_25:
        mov rax, rcx
kp_cli_LBB0_26:
        inc rcx
        jmp kp_cli_LBB0_14
kp_cli_LBB0_16:
        xor ecx, ecx
        lea rdx, [kp_cli_L_str]
kp_cli_LBB0_17:
        cmp rcx, 10
        je kp_cli_LBB0_27
        movsx esi, byte[rcx + rdx]
        movzx edi, byte[rax + rcx]
        lea r8d, [rdi - 65]
        mov r9d, edi
        or r9d, 32
        cmp r8b, 26
        cmovae r9d, edi
        cmp r9d, esi
        jne kp_cli_LBB0_28
        inc rcx
        jmp kp_cli_LBB0_17
kp_cli_LBB0_27:
        cmp byte[rax + 10], 0
        je kp_cli_LBB0_98
kp_cli_LBB0_28:
        lea rsi, [path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kp_cli_LBB0_98
        mov r15, rax
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r14, rax
        dec rax
        cmp rax, 268435455
        ja kp_cli_LBB0_96
        push 7
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je kp_cli_LBB0_31
kp_cli_LBB0_96:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
kp_cli_LBB0_31:
        xor r13d, r13d
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kp_cli_LBB0_96
        mov rbx, rax
kp_cli_LBB0_33:
        mov r12d, r13d
        cmp r14d, r13d
        jbe kp_cli_LBB0_35
        mov ecx, r14d
        sub ecx, r12d
        lea rdx, [rbx + r12]
        mov eax, 32768
        cmp ecx, eax
        cmovae ecx, eax
        push 5
        pop rdi
        mov rsi, r15
        xor r8d, r8d
        call native_call
        lea r13d, [rax + r12]
        test rax, rax
        jg kp_cli_LBB0_33
kp_cli_LBB0_35:
        cmp r14, r12
        jne kp_cli_LBB0_91
        push 5
        pop rdi
        lea rdx, [rbp - 57]
        push 1
        pop rcx
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov r12, rax
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp r14, 17
        jb kp_cli_LBB0_93
        test r12, r12
        jne kp_cli_LBB0_93
        mov ecx, 1048576
        cmp r14d, ecx
        cmovb ecx, r14d
        mov eax, 4096
        push 12
        pop r12
kp_cli_LBB0_39:
        cmp eax, ecx
        jae kp_cli_LBB0_41
        add eax, eax
        inc r12d
        jmp kp_cli_LBB0_39
kp_cli_LBB0_91:
        push 6
        pop rdi
        mov rsi, r15
kp_cli_LBB0_92:
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_cli_LBB0_93:
        mov rdx, qword[scratch]
        test rdx, rdx
        je kp_cli_LBB0_95
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_cli_LBB0_95:
        and qword[scratch], 0
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kp_cli_LBB0_98:
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kp_cli_LBB0_41:
        lea r15d, [r14 + 15]
        and r15d, 1073741808
        mov ecx, r14d
        shr ecx, 3
        lea r13d, [r14 + rcx]
        add r13d, 1039
        and r13d, 2147483632
        mov eax, eax
        imul rax, rax, 19
        shr rax, 1
        lea rcx, [r15 + 2*r13]
        lea rdx, [rax + rcx]
        add rdx, 5279744
        mov qword[rbp - 80], 0
        push 10
        pop rdi
        push 92
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        mov ecx, 0
        mov qword[rbp - 112], rax
        cmovns rcx, rax
        mov qword[scratch], rcx
        test rcx, rcx
        je kp_cli_LBB0_95
        add r15, rcx
        mov qword[rbp - 56], r15
        lea rax, [r15 + r13]
        mov qword[rbp - 104], rax
        add r13, rax
        mov edi, r12d
        mov qword[rbp - 96], rcx
        call lzma_set_dict_size
        mov r9, qword[rbp - 96]
        mov dword[rbp - 64], 0
        xor r15d, r15d
        mov qword[rbp - 88], r13
        mov r8, r13
kp_cli_LBB0_43:
        cmp r15d, 3
        je kp_cli_LBB0_44
        xor r12d, r12d
        test r15d, r15d
        je kp_cli_LBB0_50
        xor eax, eax
        push 64
        pop rcx
        lea rdi, [rbp - 384]
        rep stosd
        mov dword[rbp - 44], 0
        xor r13d, r13d
kp_cli_LBB0_54:
        cmp r13d, 2
        je kp_cli_LBB0_83
        test r13d, r13d
        je kp_cli_LBB0_57
        mov rdi, qword[rbp - 112]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r9, qword[rbp - 96]
kp_cli_LBB0_57:
        xor r8d, r8d
kp_cli_LBB0_58:
        mov eax, r8d
kp_cli_LBB0_59:
        cmp eax, r14d
        jae kp_cli_LBB0_75
kp_cli_LBB0_60:
        cmp eax, r14d
        jae kp_cli_LBB0_61
        mov edx, eax
        movzx ecx, byte[rbx + rdx]
        cmp r15d, 2
        jne kp_cli_LBB0_63
        inc rdx
        mov rax, rdx
kp_cli_LBB0_66:
        cmp ecx, 15
        jne kp_cli_LBB0_64
        cmp rax, r14
        jae kp_cli_LBB0_64
        movzx ecx, byte[rbx + rax]
        inc rax
        cmp cl, -112
        jge kp_cli_LBB0_66
        jmp kp_cli_LBB0_69
kp_cli_LBB0_63:
        inc eax
kp_cli_LBB0_64:
        and ecx, -2
        cmp ecx, 232
        jne kp_cli_LBB0_60
        jmp kp_cli_LBB0_69
kp_cli_LBB0_61:
        mov eax, r14d
kp_cli_LBB0_69:
        mov ecx, r14d
        sub ecx, eax
        cmp ecx, 4
        jb kp_cli_LBB0_75
        mov esi, eax
        mov ecx, dword[rbx + rsi]
        lea edx, [rcx + rax]
        add edx, 4
        cmp edx, r14d
        setb dil
        cmp edx, 16777216
        setb r8b
        test dil, r8b
        jne kp_cli_LBB0_72
        movzx ecx, cl
        mov byte[rbp + rcx - 384], 1
        jmp kp_cli_LBB0_59
kp_cli_LBB0_72:
        lea r8d, [rax + 4]
        test r13d, r13d
        je kp_cli_LBB0_74
        mov rcx, qword[rbp - 112]
        mov byte[rcx + rsi], r12b
        mov esi, edx
        shr esi, 16
        lea edi, [rax + 1]
        mov byte[rcx + rdi], sil
        lea esi, [rax + 2]
        mov byte[rcx + rsi], dh
        add eax, 3
        mov byte[rcx + rax], dl
        jmp kp_cli_LBB0_58
kp_cli_LBB0_74:
        inc dword[rbp - 44]
        jmp kp_cli_LBB0_58
kp_cli_LBB0_75:
        test r13d, r13d
        jne kp_cli_LBB0_81
        xor r12d, r12d
kp_cli_LBB0_77:
        cmp r12, 256
        je kp_cli_LBB0_82
        cmp byte[rbp + r12 - 384], 0
        je kp_cli_LBB0_80
        inc r12
        jmp kp_cli_LBB0_77
kp_cli_LBB0_80:
        cmp dword[rbp - 44], 0
        je kp_cli_LBB0_82
kp_cli_LBB0_81:
        inc r13d
        jmp kp_cli_LBB0_54
kp_cli_LBB0_82:
        mov r13, qword[rbp - 56]
        mov r8, qword[rbp - 88]
        jmp kp_cli_LBB0_88
kp_cli_LBB0_50:
        mov rdi, rbx
        mov dword[rbp - 44], 0
kp_cli_LBB0_51:
        mov r13, qword[rbp - 104]
        lea rsi, [r13 + 11]
        mov edx, r14d
        mov rcx, r8
        call lzma_compress
        mov qword[rbp - 120], rax
        add eax, 11
        mov dword[rbp - 68], eax
        lea rdi, [r13 + 12]
        mov esi, dword[r13 + 12]
        bswap esi
        call store32
        test r15d, r15d
        je kp_cli_LBB0_52
        mov edi, dword[rbp - 68]
        add rdi, r13
        mov esi, dword[rbp - 44]
        call store32
        mov rcx, qword[rbp - 120]
        lea eax, [rcx + 15]
        mov byte[r13 + rax], r12b
        add ecx, 16
        mov edx, ecx
        jmp kp_cli_LBB0_86
kp_cli_LBB0_52:
        mov edx, dword[rbp - 68]
kp_cli_LBB0_86:
        mov rax, qword[rbp - 80]
        dec eax
        cmp eax, edx
        mov r8, qword[rbp - 88]
        mov r9, qword[rbp - 96]
        jae kp_cli_LBB0_87
kp_cli_LBB0_84:
        mov r13, qword[rbp - 56]
        jmp kp_cli_LBB0_88
kp_cli_LBB0_87:
        xor eax, eax
        cmp r15d, 2
        sete al
        shl eax, 7
        inc eax
        cmp r15d, 1
        push 65
        pop rcx
        cmove eax, ecx
        mov dword[rbp - 64], eax
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 104], rcx
        mov ecx, edx
        mov qword[rbp - 80], rcx
kp_cli_LBB0_88:
        inc r15d
        mov qword[rbp - 56], r13
        jmp kp_cli_LBB0_43
kp_cli_LBB0_83:
        mov rdi, r9
        cmp dword[rbp - 44], 0
        mov r8, qword[rbp - 88]
        jne kp_cli_LBB0_51
        jmp kp_cli_LBB0_84
kp_cli_LBB0_44:
        cmp dword[rbp - 80], r14d
        jae kp_cli_LBB0_93
        mov r15, qword[rbp - 56]
        mov rdi, r15
        mov esi, 1262702667
        call store32
        lea rdi, [r15 + 4]
        mov esi, r14d
        call store32
        lea rdi, [r15 + 8]
        mov r14, qword[rbp - 80]
        mov esi, dword[rbp - 64]
        call store32
        lea rdx, [path]
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kp_cli_LBB0_93
        push 7
        pop r12
kp_cli_LBB0_47:
        test r14d, r14d
        je kp_cli_LBB0_89
        mov eax, 32768
        cmp r14d, eax
        mov r13d, 32768
        cmovb r13d, r14d
        push 11
        pop rdi
        mov rsi, r12
        mov r15, qword[rbp - 56]
        mov rdx, r15
        mov rcx, r13
        xor r8d, r8d
        call native_call
        add r15, r13
        mov qword[rbp - 56], r15
        sub r14d, r13d
        test rax, rax
        jns kp_cli_LBB0_47
        jmp kp_cli_LBB0_90
kp_cli_LBB0_89:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je kp_cli_LBB0_93
kp_cli_LBB0_90:
        push 11
        pop rdi
        push 9
        pop rsi
        jmp kp_cli_LBB0_92
store32:
        push rbp
        mov rbp, rsp
        xor eax, eax
kp_cli_LBB1_1:
        cmp rax, 4
        je kp_cli_LBB1_2
        mov byte[rdi + rax], sil
        shr esi, 8
        inc rax
        jmp kp_cli_LBB1_1
kp_cli_LBB1_2:
        pop rbp
        ret
kp_cli_L_str:
        db 107,101,114,110,101,108,46,109,110,116,0
align 16
kp_cli_initial:
kp_cli_initial_end:
align 8
kp_cli_constructors:
kp_cli_constructors_end:
virtual at kp_encode_end
        align 16
path:
        rb 4096
        align 8
scratch:
        rb 8
align 16
kp_cli_rw:
        rb kp_cli_initial_end - kp_cli_initial
kp_cli_end = $
end virtual
