; Generated native x86-64 assembly.
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
pe2kos_LBB0_1:
        cmp rdx, rcx
        je pe2kos_LBB0_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp pe2kos_LBB0_1
pe2kos_LBB0_2:
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
pe2kos_LBB1_1:
        cmp rdx, rcx
        je pe2kos_LBB1_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp pe2kos_LBB1_1
pe2kos_LBB1_2:
        pop rbp
        ret
_Znam:
        push rbp
        mov rbp, rsp
        mov rax, qword[_ZL7scratch]
        pop rbp
        ret
_ZdaPv:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
_ZN7classic12load_sectionEPhS0_P4FILE:
        push rbp
        mov rbp, rsp
        mov rax, rsi
        mov ecx, dword[rsi + 8]
        mov r8d, dword[rsi + 12]
        mov esi, dword[rsi + 16]
        cmp r8d, 16777217
        jb pe2kos_LBB4_2
        mov byte[_ZL3bad], 1
        jmp pe2kos_LBB4_3
pe2kos_LBB4_2:
        mov dword[rdx], r8d
pe2kos_LBB4_3:
        cmp ecx, esi
        cmova esi, ecx
        mov eax, dword[rax + 20]
        add rdi, rax
        pop rbp
        jmp _ZL6fwritePKvjiP4FILE
_ZL6fwritePKvjiP4FILE:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rax, [_ZL3out]
        cmp rdx, rax
        je pe2kos_LBB5_1
pe2kos_LBB5_3:
        mov byte[_ZL3bad], 1
pe2kos_LBB5_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
pe2kos_LBB5_1:
        mov ebx, esi
        mov rsi, rdi
        mov edi, dword[rdx]
        mov eax, dword[_ZL8capacity]
        sub eax, edi
        jb pe2kos_LBB5_3
        cmp eax, ebx
        jb pe2kos_LBB5_3
        test rdi, rdi
        je pe2kos_LBB5_9
        mov eax, dword[_ZL9nsections]
        imul rdx, rax, 20
        xor eax, eax
        lea rcx, [_ZL8sections]
pe2kos_LBB5_6:
        cmp rdx, rax
        je pe2kos_LBB5_3
        cmp dword[rax + rcx], edi
        je pe2kos_LBB5_11
        add rax, 20
        jmp pe2kos_LBB5_6
pe2kos_LBB5_9:
        cmp ebx, 36
        jne pe2kos_LBB5_3
        mov rdi, qword[_ZL6output]
        push 36
        pop rdx
        jmp pe2kos_LBB5_14
pe2kos_LBB5_11:
        cmp dword[rax + rcx + 12], ebx
        jne pe2kos_LBB5_3
        mov edx, dword[rax + rcx + 4]
        add rdx, qword[_ZL7scratch]
        cmp rdx, rsi
        jne pe2kos_LBB5_3
        add rdi, qword[_ZL6output]
        mov edx, dword[rax + rcx + 8]
pe2kos_LBB5_14:
        call memcpy
        add ebx, dword[_ZL3out]
        mov dword[_ZL3out], ebx
        cmp ebx, dword[_ZL3out+4]
        jbe pe2kos_LBB5_16
        mov dword[_ZL3out+4], ebx
        jmp pe2kos_LBB5_16
_ZN7classic4mainEiPPc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, edi
        lea rdi, [rbp - 76]
        call _ZN7classic10kos_HeaderC2Ev
        cmp ebx, 3
        jne pe2kos_LBB6_25
        mov eax, dword[_ZL2in+4]
        cmp eax, 16777217
        jb pe2kos_LBB6_3
        mov byte[_ZL3bad], 1
        mov eax, dword[_ZL2in]
pe2kos_LBB6_3:
        and dword[_ZL2in], 0
        mov esi, eax
        lea rdx, [_ZL2in]
        mov rbx, qword[_ZL7scratch]
        mov rdi, rbx
        call _ZL5freadPvliP4FILE
        mov r12d, dword[rbx + 60]
        lea r14, [rbx + r12]
        add r14, 248
        movzx r13d, word[r14 - 242]
        lea r15, [_ZL3out]
pe2kos_LBB6_4:
        sub r13w, 1
        jb pe2kos_LBB6_9
        movzx eax, byte[r14 + 36]
        cmp eax, 64
        je pe2kos_LBB6_7
        cmp eax, 32
        jne pe2kos_LBB6_8
pe2kos_LBB6_7:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call _ZN7classic12load_sectionEPhS0_P4FILE
pe2kos_LBB6_8:
        add r14, 40
        jmp pe2kos_LBB6_4
pe2kos_LBB6_9:
        mov r15d, dword[_ZL3out+4]
        cmp r15d, 16777217
        jb pe2kos_LBB6_11
        mov byte[_ZL3bad], 1
        mov r15d, dword[_ZL3out]
        jmp pe2kos_LBB6_12
pe2kos_LBB6_11:
        mov dword[_ZL3out], r15d
pe2kos_LBB6_12:
        lea r14, [_ZL3out]
        mov ecx, r15d
pe2kos_LBB6_13:
        mov eax, ecx
        dec rax
        cmp rax, 16777217
        jb pe2kos_LBB6_15
        mov byte[_ZL3bad], 1
        jmp pe2kos_LBB6_16
pe2kos_LBB6_15:
        mov dword[_ZL3out], eax
pe2kos_LBB6_16:
        mov rdi, r14
        call _ZL5fgetcP4FILE
        mov ecx, dword[_ZL3out]
        test eax, eax
        jne pe2kos_LBB6_20
        lea rax, [rcx - 1]
        cmp rax, 16777217
        jb pe2kos_LBB6_19
        mov byte[_ZL3bad], 1
        jmp pe2kos_LBB6_13
pe2kos_LBB6_19:
        mov dword[_ZL3out], eax
        mov ecx, eax
        jmp pe2kos_LBB6_13
pe2kos_LBB6_20:
        cmp dword[_ZL3out+4], ecx
        jb pe2kos_LBB6_22
        cmp dword[_ZL5entry], ecx
        jae pe2kos_LBB6_22
        mov dword[_ZL3out+4], ecx
        jmp pe2kos_LBB6_24
pe2kos_LBB6_22:
        mov byte[_ZL3bad], 1
pe2kos_LBB6_24:
        mov eax, dword[rbx + r12 + 40]
        lea rdi, [rbp - 76]
        mov dword[rdi + 12], eax
        mov dword[rdi + 16], ecx
        add r15d, 4096
        mov dword[rdi + 24], r15d
        mov dword[rdi + 20], r15d
        and dword[_ZL3out], 0
        lea rdx, [_ZL3out]
        push 36
        pop rsi
        call _ZL6fwritePKvjiP4FILE
pe2kos_LBB6_25:
        xor eax, eax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN7classic10kos_HeaderC2Ev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [pe2kos_L_str_14]
        push 8
        pop rdx
        call memcpy
        mov dword[rbx + 8], 1
        and qword[rbx + 28], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL5freadPvliP4FILE:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rax, [_ZL2in]
        cmp rdx, rax
        jne pe2kos_LBB8_3
        cmp dword[_ZL2in], 0
        jne pe2kos_LBB8_3
        mov rbx, rsi
        mov eax, dword[_ZL2in+4]
        cmp rax, rsi
        jne pe2kos_LBB8_3
        mov rsi, qword[_ZL6source]
        mov rdx, rbx
        call memcpy
        mov dword[_ZL2in], ebx
        jmp pe2kos_LBB8_5
pe2kos_LBB8_3:
        mov byte[_ZL3bad], 1
pe2kos_LBB8_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL5fgetcP4FILE:
        mov eax, dword[rdi]
        cmp rax, 36
        jb pe2kos_LBB9_3
        cmp eax, dword[rdi + 4]
        jae pe2kos_LBB9_3
        cmp byte[_ZL3bad], 1
        jne pe2kos_LBB9_5
pe2kos_LBB9_3:
        mov byte[_ZL3bad], 1
        push -1
        pop rax
        ret
pe2kos_LBB9_5:
        push rbp
        mov rbp, rsp
        mov rcx, qword[_ZL6output]
        lea edx, [rax + 1]
        mov dword[rdi], edx
        movzx eax, byte[rcx + rax]
        pop rbp
        ret
_ZN9with_path12load_sectionEPhS0_P4FILE:
        push rbp
        mov rbp, rsp
        mov rax, rsi
        mov ecx, dword[rsi + 8]
        mov r8d, dword[rsi + 12]
        mov esi, dword[rsi + 16]
        cmp r8d, 16777217
        jb pe2kos_LBB10_2
        mov byte[_ZL3bad], 1
        jmp pe2kos_LBB10_3
pe2kos_LBB10_2:
        mov dword[rdx], r8d
pe2kos_LBB10_3:
        cmp ecx, esi
        cmova esi, ecx
        mov eax, dword[rax + 20]
        add rdi, rax
        pop rbp
        jmp _ZL6fwritePKvjiP4FILE
_ZN9with_path4mainEiPPc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, edi
        lea rdi, [rbp - 76]
        call _ZN9with_path10kos_HeaderC2Ev
        cmp ebx, 3
        jne pe2kos_LBB11_25
        mov eax, dword[_ZL2in+4]
        cmp eax, 16777217
        jb pe2kos_LBB11_3
        mov byte[_ZL3bad], 1
        mov eax, dword[_ZL2in]
pe2kos_LBB11_3:
        and dword[_ZL2in], 0
        mov esi, eax
        lea rdx, [_ZL2in]
        mov rbx, qword[_ZL7scratch]
        mov rdi, rbx
        call _ZL5freadPvliP4FILE
        mov r12d, dword[rbx + 60]
        lea r14, [rbx + r12]
        add r14, 248
        movzx r13d, word[r14 - 242]
        lea r15, [_ZL3out]
pe2kos_LBB11_4:
        sub r13w, 1
        jb pe2kos_LBB11_9
        movzx eax, byte[r14 + 36]
        cmp eax, 64
        je pe2kos_LBB11_7
        cmp eax, 32
        jne pe2kos_LBB11_8
pe2kos_LBB11_7:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call _ZN9with_path12load_sectionEPhS0_P4FILE
pe2kos_LBB11_8:
        add r14, 40
        jmp pe2kos_LBB11_4
pe2kos_LBB11_9:
        mov r15d, dword[_ZL3out+4]
        cmp r15d, 16777217
        jb pe2kos_LBB11_11
        mov byte[_ZL3bad], 1
        mov r15d, dword[_ZL3out]
        jmp pe2kos_LBB11_12
pe2kos_LBB11_11:
        mov dword[_ZL3out], r15d
pe2kos_LBB11_12:
        lea r14, [_ZL3out]
        mov ecx, r15d
pe2kos_LBB11_13:
        mov eax, ecx
        dec rax
        cmp rax, 16777217
        jb pe2kos_LBB11_15
        mov byte[_ZL3bad], 1
        jmp pe2kos_LBB11_16
pe2kos_LBB11_15:
        mov dword[_ZL3out], eax
pe2kos_LBB11_16:
        mov rdi, r14
        call _ZL5fgetcP4FILE
        mov ecx, dword[_ZL3out]
        test eax, eax
        jne pe2kos_LBB11_20
        lea rax, [rcx - 1]
        cmp rax, 16777217
        jb pe2kos_LBB11_19
        mov byte[_ZL3bad], 1
        jmp pe2kos_LBB11_13
pe2kos_LBB11_19:
        mov dword[_ZL3out], eax
        mov ecx, eax
        jmp pe2kos_LBB11_13
pe2kos_LBB11_20:
        cmp dword[_ZL3out+4], ecx
        jb pe2kos_LBB11_22
        cmp dword[_ZL5entry], ecx
        jae pe2kos_LBB11_22
        mov dword[_ZL3out+4], ecx
        jmp pe2kos_LBB11_24
pe2kos_LBB11_22:
        mov byte[_ZL3bad], 1
pe2kos_LBB11_24:
        mov eax, dword[rbx + r12 + 40]
        lea rdi, [rbp - 76]
        mov dword[rdi + 12], eax
        mov dword[rdi + 16], ecx
        lea eax, [r15 + 4096]
        mov dword[rdi + 24], eax
        mov dword[rdi + 32], eax
        add r15d, 6144
        mov dword[rdi + 20], r15d
        and dword[_ZL3out], 0
        lea rdx, [_ZL3out]
        push 36
        pop rsi
        call _ZL6fwritePKvjiP4FILE
pe2kos_LBB11_25:
        xor eax, eax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9with_path10kos_HeaderC2Ev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [pe2kos_L_str_14]
        push 8
        pop rdx
        call memcpy
        mov dword[rbx + 8], 1
        and qword[rbx + 28], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        test rdi, rdi
        je pe2kos_LBB13_1
        xor ecx, ecx
        lea rdx, [_ZL9arguments]
        push -1
        pop r14
        lea rax, [_ZL5paths]
        xor esi, esi
pe2kos_LBB13_3:
        mov r9b, byte[rdi]
        test r9b, r9b
        je pe2kos_LBB13_23
        lea r8, [rdx + rsi]
        jmp pe2kos_LBB13_5
pe2kos_LBB13_151:
        mov r9b, byte[rdi + 1]
        inc rdi
pe2kos_LBB13_5:
        cmp r9b, 9
        je pe2kos_LBB13_151
        movzx r10d, r9b
        cmp r10d, 32
        je pe2kos_LBB13_151
        test r10d, r10d
        je pe2kos_LBB13_23
        xor r11d, r11d
        mov r10, rsi
pe2kos_LBB13_9:
        test r9b, r9b
        je pe2kos_LBB13_20
        test r11d, r11d
        je pe2kos_LBB13_11
        cmp r9b, 34
        jne pe2kos_LBB13_14
        jmp pe2kos_LBB13_18
pe2kos_LBB13_11:
        cmp r9b, 34
        je pe2kos_LBB13_18
        movzx ebx, r9b
        cmp ebx, 9
        je pe2kos_LBB13_20
        cmp ebx, 32
        je pe2kos_LBB13_20
pe2kos_LBB13_14:
        cmp r9b, 32
        jb pe2kos_LBB13_30
        cmp r10, 4094
        jg pe2kos_LBB13_30
        mov byte[r10 + rdx], r9b
        inc r10
        jmp pe2kos_LBB13_19
pe2kos_LBB13_18:
        xor r9d, r9d
        test r11d, r11d
        sete r9b
        mov r11d, r9d
pe2kos_LBB13_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp pe2kos_LBB13_9
pe2kos_LBB13_20:
        test r11d, r11d
        jne pe2kos_LBB13_30
        cmp r10, rsi
        je pe2kos_LBB13_30
        mov byte[r10 + rdx], 0
        inc r10
        mov qword[rax + 8*rcx], r8
        inc rcx
        mov rsi, r10
        jmp pe2kos_LBB13_3
pe2kos_LBB13_23:
        test ecx, ecx
        jle pe2kos_LBB13_24
        mov rsi, qword[_ZL5paths]
        xor edi, edi
        lea r8, [pe2kos_L_str_2]
pe2kos_LBB13_26:
        mov r9b, byte[rsi + rdi]
        xor edx, edx
        cmp r9b, byte[rdi + r8]
        sete r15b
        test r9b, r9b
        je pe2kos_LBB13_29
        test r15b, 1
        je pe2kos_LBB13_29
        inc rdi
        jmp pe2kos_LBB13_26
pe2kos_LBB13_1:
        xor r14d, r14d
        jmp pe2kos_LBB13_30
pe2kos_LBB13_29:
        mov dl, r15b
        and edx, 1
        lea esi, [rdx + 2]
        cmp esi, ecx
        jne pe2kos_LBB13_30
        mov r14, qword[rax + 8*rdx]
        mov rbx, qword[rax + 8*rdx + 8]
        push 11
        pop rdi
        push 38
        pop rsi
        lea rcx, [rbp - 192]
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        je pe2kos_LBB13_32
pe2kos_LBB13_35:
        lea rdi, [pe2kos_L_str_4]
pe2kos_LBB13_36:
        call _ZL4failPKc
        push 1
        pop rbx
        jmp pe2kos_LBB13_150
pe2kos_LBB13_24:
        mov r14d, ecx
pe2kos_LBB13_30:
        lea rdi, [pe2kos_L_str_3]
        call _ZL5printPKc
        xor ebx, ebx
        test r14d, r14d
        setne bl
pe2kos_LBB13_150:
        mov eax, ebx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pe2kos_LBB13_32:
        test byte[rbp - 184], 16
        jne pe2kos_LBB13_35
        mov rdi, qword[rbp - 192]
        test rdi, rdi
        je pe2kos_LBB13_35
        cmp rdi, 16777217
        jae pe2kos_LBB13_35
        mov dword[_ZL2in+4], edi
        call _ZL7reservej
        mov qword[_ZL6source], rax
        test rax, rax
        je pe2kos_LBB13_39
        mov edx, dword[_ZL2in+4]
        mov rdi, r14
        mov rsi, rax
        call load_bounded
        mov ecx, dword[_ZL2in+4]
        cmp rax, rcx
        jne pe2kos_LBB13_39
        cmp ecx, 64
        jb pe2kos_LBB13_56
        mov r9, qword[_ZL6source]
        cmp word[r9], 23117
        jne pe2kos_LBB13_56
        mov r10d, dword[r9 + 60]
        cmp r10, 64
        jb pe2kos_LBB13_56
        mov eax, r10d
        and eax, 3
        jne pe2kos_LBB13_56
        mov eax, ecx
        sub eax, r10d
        jb pe2kos_LBB13_56
        cmp eax, 24
        jb pe2kos_LBB13_56
        cmp dword[r9 + r10], 17744
        jne pe2kos_LBB13_56
        lea r8, [r9 + r10]
        movzx edi, word[r8 + 6]
        lea eax, [rdi - 97]
        cmp eax, -96
        jb pe2kos_LBB13_56
        movzx eax, word[r8 + 22]
        and eax, 8194
        cmp ax, 2
        jne pe2kos_LBB13_56
        movzx r11d, word[r8 + 20]
        cmp r11w, 96
        jb pe2kos_LBB13_56
        lea eax, [r10 + r11]
        imul edx, edi, 40
        add edx, eax
        add edx, 24
        cmp edx, ecx
        ja pe2kos_LBB13_56
        lea rsi, [r8 + 24]
        movzx eax, word[r8 + 4]
        cmp ax, -31132
        jne pe2kos_LBB13_57
        cmp word[rsi], 523
        sete al
        mov dword[rbp - 48], eax
        sete byte[_ZL6native]
        jne pe2kos_LBB13_56
        cmp r11w, 112
        jb pe2kos_LBB13_56
        cmp dword[r8 + 48], 4194304
        jne pe2kos_LBB13_56
        cmp dword[r8 + 52], 1
        je pe2kos_LBB13_62
        jmp pe2kos_LBB13_56
pe2kos_LBB13_39:
        lea rdi, [pe2kos_L_str_5]
        jmp pe2kos_LBB13_36
pe2kos_LBB13_57:
        mov byte[_ZL6native], 0
        cmp ax, 332
        jne pe2kos_LBB13_56
        cmp r11d, 224
        jne pe2kos_LBB13_56
        cmp word[rsi], 267
        jne pe2kos_LBB13_56
        cmp dword[r8 + 52], 0
        jne pe2kos_LBB13_56
        mov dword[rbp - 48], 0
pe2kos_LBB13_62:
        movzx r12d, byte[rbp - 48]
        shl r12d, 4
        or r12d, 96
        mov r14d, dword[rsi + r12 - 4]
        mov r13d, r11d
        sub r13d, r12d
        shr r13d, 3
        cmp r14d, r13d
        jbe pe2kos_LBB13_63
pe2kos_LBB13_56:
        lea rdi, [pe2kos_L_str_6]
        jmp pe2kos_LBB13_36
pe2kos_LBB13_63:
        add r10, r12
        add r9, r10
        add r9, 28
        xor r10d, r10d
pe2kos_LBB13_64:
        cmp r14, r10
        je pe2kos_LBB13_70
        mov r12d, r10d
        and r12d, 2147483639
        cmp r12d, 1
        je pe2kos_LBB13_67
        lea r12d, [r10 - 15]
        cmp r12d, -2
        jb pe2kos_LBB13_69
pe2kos_LBB13_67:
        cmp dword[r9 + 8*r10 - 4], 0
        jne pe2kos_LBB13_56
        cmp dword[r9 + 8*r10], 0
        jne pe2kos_LBB13_56
pe2kos_LBB13_69:
        inc r10
        jmp pe2kos_LBB13_64
pe2kos_LBB13_70:
        mov r8d, dword[r8 + 40]
        mov dword[rbp - 72], r8d
        mov dword[_ZL5entry], r8d
        mov r8d, dword[_ZL9nsections]
        mov dword[rbp - 64], r8d
        mov r8d, dword[_ZL5table]
        mov dword[rbp - 56], r8d
        mov r8d, dword[_ZL8rw_count]
        mov dword[rbp - 60], r8d
        add rsi, r11
        mov edi, edi
        mov qword[rbp - 120], rdi
        cmp byte[rbp - 48], 0
        mov edi, 160
        push 36
        pop r8
        cmovne r8d, edi
        mov dword[rbp - 92], r8d
        xor edi, edi
        mov qword[rbp - 88], rdi
        mov dword[rbp - 68], 0
        xor edi, edi
        mov qword[rbp - 104], rdi
pe2kos_LBB13_71:
        mov rdi, qword[rbp - 88]
        cmp rdi, qword[rbp - 120]
        setne al
        mov dword[rbp - 76], eax
        je pe2kos_LBB13_72
        imul r11, qword[rbp - 88], 40
        mov eax, dword[rsi + r11 + 36]
        mov dword[rbp - 52], eax
        cmp byte[rbp - 48], 0
        jne pe2kos_LBB13_82
        cmp byte[rbp - 52], 64
        je pe2kos_LBB13_82
        movzx edi, byte[rbp - 52]
        cmp edi, 32
        jne pe2kos_LBB13_110
pe2kos_LBB13_82:
        mov edi, dword[rsi + r11 + 8]
        mov r10d, dword[rsi + r11 + 16]
        cmp dword[rbp - 52], 0
        sets byte[rbp - 41]
        cmp edi, r10d
        cmovbe edi, r10d
        mov eax, dword[rsi + r11 + 20]
        mov r8d, ecx
        mov dword[rbp - 80], eax
        sub r8d, eax
        jb pe2kos_LBB13_56
        cmp r8d, r10d
        jb pe2kos_LBB13_56
        mov r11d, dword[rsi + r11 + 12]
        test r10d, r10d
        je pe2kos_LBB13_86
        cmp dword[rbp - 80], edx
        jb pe2kos_LBB13_56
pe2kos_LBB13_86:
        test edi, edi
        je pe2kos_LBB13_87
        cmp dword[rbp - 92], r11d
        ja pe2kos_LBB13_56
        mov r8d, r11d
        sub r8d, 16777216
        ja pe2kos_LBB13_56
        neg r8d
        cmp r8d, edi
        jb pe2kos_LBB13_56
        mov al, byte[rbp - 41]
        and al, byte[rbp - 48]
        mov byte[rbp - 41], al
        lea r14d, [rdi + r11]
        mov r8d, dword[rbp - 64]
        imul rax, r8, 20
        mov qword[rbp - 112], rax
        lea r8, [rax + 20]
        xor r12d, r12d
pe2kos_LBB13_92:
        mov r13, r12
        add r12, 20
        cmp r8, r12
        je pe2kos_LBB13_95
        lea rax, [_ZL8sections]
        mov r9d, dword[r13 + rax]
        cmp r9d, r14d
        jae pe2kos_LBB13_92
        lea rax, [_ZL8sections]
        add r9d, dword[r13 + rax + 12]
        cmp r11d, r9d
        jae pe2kos_LBB13_92
        jmp pe2kos_LBB13_56
pe2kos_LBB13_87:
        cmp byte[rbp - 48], 0
        jne pe2kos_LBB13_110
        jmp pe2kos_LBB13_56
pe2kos_LBB13_95:
        cmp byte[rbp - 41], 0
        je pe2kos_LBB13_100
        bt dword[rbp - 52], 29
        jb pe2kos_LBB13_73
        cmp r11d, 2097152
        jb pe2kos_LBB13_73
        cmp r14d, 4063232
        ja pe2kos_LBB13_73
        add dword[rbp - 68], r10d
        mov r8d, dword[rbp - 60]
        inc r8d
        mov dword[rbp - 60], r8d
        mov dword[_ZL8rw_count], r8d
        jmp pe2kos_LBB13_109
pe2kos_LBB13_100:
        cmp r14d, 2097153
        setae r8b
        test byte[rbp - 48], r8b
        jne pe2kos_LBB13_73
        cmp dword[rbp - 72], r11d
        jb pe2kos_LBB13_107
        lea r8d, [r10 + r11]
        cmp dword[rbp - 72], r8d
        jae pe2kos_LBB13_107
        cmp byte[rbp - 48], 0
        je pe2kos_LBB13_105
        bt dword[rbp - 52], 29
        jb pe2kos_LBB13_106
        jmp pe2kos_LBB13_107
pe2kos_LBB13_105:
        cmp byte[rbp - 52], 32
        jne pe2kos_LBB13_107
pe2kos_LBB13_106:
        mov r8b, 1
        mov qword[rbp - 104], r8
pe2kos_LBB13_107:
        cmp r14d, dword[rbp - 56]
        jbe pe2kos_LBB13_109
        mov dword[_ZL5table], r14d
        mov dword[rbp - 56], r14d
pe2kos_LBB13_109:
        mov r8d, dword[rbp - 64]
        inc r8d
        mov dword[rbp - 64], r8d
        mov dword[_ZL9nsections], r8d
        lea rax, [_ZL8sections]
        mov r9, qword[rbp - 112]
        mov dword[r9 + rax], r11d
        mov r8d, dword[rbp - 80]
        mov dword[r9 + rax + 4], r8d
        mov dword[r9 + rax + 8], r10d
        mov dword[r9 + rax + 12], edi
        mov dil, byte[rbp - 41]
        mov byte[r9 + rax + 16], dil
pe2kos_LBB13_110:
        inc qword[rbp - 88]
        jmp pe2kos_LBB13_71
pe2kos_LBB13_72:
        mov dword[rbp - 76], 0
pe2kos_LBB13_73:
        cmp byte[rbp - 76], 0
        jne pe2kos_LBB13_56
        mov rcx, qword[rbp - 104]
        and cl, 1
        je pe2kos_LBB13_56
        mov edx, dword[rbp - 60]
        shl edx, 4
        mov ecx, dword[rbp - 56]
        add ecx, dword[rbp - 68]
        add ecx, edx
        mov dword[_ZL8capacity], ecx
        mov edi, ecx
        cmp ecx, 2097153
        setae cl
        test byte[rbp - 48], cl
        jne pe2kos_LBB13_56
        mov eax, dword[rbp - 48]
        and al, r15b
        jne pe2kos_LBB13_56
        call _ZL7reservej
        mov qword[_ZL6output], rax
        test rax, rax
        je pe2kos_LBB13_78
        mov ecx, dword[_ZL8capacity]
        xor edx, edx
pe2kos_LBB13_112:
        cmp rcx, rdx
        je pe2kos_LBB13_114
        mov byte[rax + rdx], 0
        inc rdx
        jmp pe2kos_LBB13_112
pe2kos_LBB13_114:
        push 11
        pop rdi
        push 38
        pop rsi
        lea rcx, [rbp - 192]
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, -3
        je pe2kos_LBB13_117
        test rax, rax
        jne pe2kos_LBB13_116
pe2kos_LBB13_117:
        mov edi, dword[_ZL2in+4]
        mov rcx, qword[rbp - 192]
        xor rcx, rdi
        or rax, rcx
        sete r14b
        cmp byte[_ZL6native], 0
        je pe2kos_LBB13_119
        test r14b, r14b
        je pe2kos_LBB13_120
pe2kos_LBB13_119:
        call _ZL7reservej
        mov qword[_ZL7scratch], rax
        test rax, rax
        je pe2kos_LBB13_78
pe2kos_LBB13_120:
        test r14b, r14b
        je pe2kos_LBB13_128
        mov rsi, qword[_ZL7scratch]
        mov edx, dword[_ZL2in+4]
        mov rdi, rbx
        call load_bounded
        mov ecx, dword[_ZL2in+4]
        cmp rax, rcx
        jne pe2kos_LBB13_116
        mov rsi, qword[_ZL7scratch]
        mov rdi, qword[_ZL6source]
        xor edx, edx
pe2kos_LBB13_123:
        cmp rax, rdx
        je pe2kos_LBB13_127
        mov r8b, byte[rsi + rdx]
        cmp r8b, byte[rdi + rdx]
        jne pe2kos_LBB13_126
        inc rdx
        jmp pe2kos_LBB13_123
pe2kos_LBB13_78:
        lea rdi, [pe2kos_L_str_7]
        jmp pe2kos_LBB13_36
pe2kos_LBB13_116:
        lea rdi, [pe2kos_L_str_8]
        jmp pe2kos_LBB13_36
pe2kos_LBB13_126:
        cmp ecx, edx
        jne pe2kos_LBB13_128
pe2kos_LBB13_127:
        lea rdi, [pe2kos_L_str_9]
        jmp pe2kos_LBB13_36
pe2kos_LBB13_128:
        cmp byte[_ZL6native], 0
        je pe2kos_LBB13_135
        mov rdi, qword[_ZL6output]
        lea rsi, [pe_template]
        mov edx, 160
        call memcpy
        mov esi, dword[_ZL5entry]
        push 24
        pop rdi
        call _ZL3putjj
        mov esi, dword[_ZL5table]
        push 28
        pop rdi
        call _ZL3putjj
        mov esi, dword[_ZL8rw_count]
        push 32
        pop rdi
        call _ZL3putjj
        mov r14d, dword[_ZL5table]
        mov r15d, dword[_ZL8rw_count]
        shl r15d, 4
        add r15d, r14d
        lea r12, [_ZL8sections+16]
        xor r13d, r13d
        mov eax, dword[_ZL9nsections]
        mov dword[rbp - 48], eax
pe2kos_LBB13_130:
        mov eax, dword[rbp - 48]
        cmp r13, rax
        jae pe2kos_LBB13_141
        mov esi, dword[r12 - 16]
        cmp byte[r12], 0
        je pe2kos_LBB13_132
        mov edi, r14d
        call _ZL3putjj
        lea edi, [r14 + 4]
        mov esi, r15d
        call _ZL3putjj
        lea edi, [r14 + 8]
        mov esi, dword[r12 - 8]
        call _ZL3putjj
        lea edi, [r14 + 12]
        mov esi, dword[r12 - 4]
        call _ZL3putjj
        add r14d, 16
        mov eax, dword[r12 - 8]
        mov esi, r15d
        lea ecx, [rax + r15]
        mov edx, dword[_ZL9nsections]
        mov dword[rbp - 48], edx
        mov r15d, ecx
        jmp pe2kos_LBB13_134
pe2kos_LBB13_132:
        mov eax, dword[r12 - 8]
pe2kos_LBB13_134:
        mov edi, esi
        add rdi, qword[_ZL6output]
        mov esi, dword[r12 - 12]
        add rsi, qword[_ZL6source]
        mov edx, eax
        call memcpy
        inc r13
        add r12, 20
        jmp pe2kos_LBB13_130
pe2kos_LBB13_141:
        mov eax, dword[_ZL8capacity]
        mov dword[_ZL3out+4], eax
pe2kos_LBB13_142:
        xor r12d, r12d
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne pe2kos_LBB13_148
        mov r13d, 16384
        push 11
        pop rbx
        push 7
        pop r14
pe2kos_LBB13_144:
        mov r15d, dword[_ZL3out+4]
        sub r15d, r12d
        jbe pe2kos_LBB13_146
        cmp r15d, r13d
        cmovae r15d, r13d
        mov edx, r12d
        add rdx, qword[_ZL6output]
        mov rdi, rbx
        mov rsi, r14
        mov rcx, r15
        xor r8d, r8d
        call native_call
        add r15d, r12d
        mov r12d, r15d
        test rax, rax
        je pe2kos_LBB13_144
        jmp pe2kos_LBB13_147
pe2kos_LBB13_135:
        push 3
        pop rdi
        test r15b, 1
        je pe2kos_LBB13_137
        call _ZN9with_path4mainEiPPc
        jmp pe2kos_LBB13_138
pe2kos_LBB13_137:
        call _ZN7classic4mainEiPPc
pe2kos_LBB13_138:
        cmp byte[_ZL3bad], 0
        jne pe2kos_LBB13_140
        mov eax, dword[_ZL3out+4]
        cmp eax, dword[_ZL5entry]
        ja pe2kos_LBB13_142
pe2kos_LBB13_140:
        lea rdi, [pe2kos_L_str_10]
        jmp pe2kos_LBB13_36
pe2kos_LBB13_146:
        xor ebx, ebx
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je pe2kos_LBB13_149
pe2kos_LBB13_147:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
pe2kos_LBB13_148:
        lea rdi, [pe2kos_L_str_11]
        jmp pe2kos_LBB13_36
pe2kos_LBB13_149:
        cmp byte[_ZL6native], 0
        lea rax, [pe2kos_L_str_13]
        lea rdi, [pe2kos_L_str_12]
        cmove rdi, rax
        call _ZL5printPKc
        jmp pe2kos_LBB13_150
_ZL5printPKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
pe2kos_LBB14_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne pe2kos_LBB14_1
        jmp pe2kos_LBB14_2
pe2kos_LBB14_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle pe2kos_LBB14_4
pe2kos_LBB14_2:
        test r14, r14
        jne pe2kos_LBB14_3
pe2kos_LBB14_4:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL4failPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [pe2kos_L_str_15]
        call _ZL5printPKc
        mov rdi, rbx
        call _ZL5printPKc
        lea rdi, [pe2kos_L_str_16]
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL5printPKc
_ZL7reservej:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, edi
        xor ebx, ebx
        push 10
        pop rdi
        push 92
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL3putjj:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 4]
        mov dword[rax], esi
        mov edi, edi
        add rdi, qword[_ZL6output]
        push 4
        pop rdx
        mov rsi, rax
        call memcpy
        add rsp, 16
        pop rbp
        ret
pe2kos_L_str_2:
        db 45,45,112,97,116,104,0
pe2kos_L_str_3:
        db 112,101,50,107,111,115,32,91,45,45,112,97,116,104,93,32,60,105,110,112,117,116,46,101,120,101,62,32,60,111,117,116,112,117,116,62,13,10,0
pe2kos_L_str_4:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
pe2kos_L_str_5:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,0
pe2kos_L_str_6:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,80,69,32,105,109,97,103,101,0
pe2kos_L_str_7:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
pe2kos_L_str_8:
        db 99,97,110,110,111,116,32,105,110,115,112,101,99,116,32,111,117,116,112,117,116,0
pe2kos_L_str_9:
        db 105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,32,109,117,115,116,32,100,105,102,102,101,114,0
pe2kos_L_str_10:
        db 105,110,118,97,108,105,100,32,111,114,32,101,109,112,116,121,32,80,69,32,105,109,97,103,101,0
pe2kos_L_str_11:
        db 99,97,110,110,111,116,32,119,114,105,116,101,32,111,117,116,112,117,116,0
pe2kos_L_str_12:
        db 75,54,52,65,80,80,48,49,13,10,0
pe2kos_L_str_13:
        db 77,69,78,85,69,84,48,49,13,10,0
pe2kos_L_str_14:
        db 77,69,78,85,69,84,48,49,0
pe2kos_L_str_15:
        db 112,101,50,107,111,115,58,32,0
pe2kos_L_str_16:
        db 13,10,0
virtual at tool_bss
        align 8
_ZL7scratch:
        rb 8
        align 16
_ZL5paths:
        rb 16384
        align 4
_ZL2in:
        rb 8
        align 8
_ZL6source:
        rb 8
        align 1
_ZL6native:
        rb 1
        align 4
_ZL8capacity:
        rb 4
        align 8
_ZL6output:
        rb 8
        align 1
_ZL3bad:
        rb 1
        align 4
_ZL3out:
        rb 8
        align 4
_ZL5entry:
        rb 4
        align 16
_ZL8sections:
        rb 1920
        align 4
_ZL9nsections:
        rb 4
        align 16
_ZL9arguments:
        rb 4096
        align 4
_ZL8rw_count:
        rb 4
        align 4
_ZL5table:
        rb 4
end virtual
