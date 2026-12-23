; Generated native x86-64 assembly.
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
checkers_LBB0_1:
        cmp rdx, rcx
        je checkers_LBB0_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp checkers_LBB0_1
checkers_LBB0_2:
        pop rbp
        ret
memmove:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp rdi, rsi
        jbe checkers_LBB1_4
        mov rax, rdx
checkers_LBB1_2:
        sub rax, 1
        jb checkers_LBB1_5
        mov cl, byte[rsi + rdx - 1]
        mov byte[rbx + rdx - 1], cl
        mov rdx, rax
        jmp checkers_LBB1_2
checkers_LBB1_4:
        mov rdi, rbx
        call memcpy
checkers_LBB1_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
checkers_LBB2_1:
        cmp rdx, rcx
        je checkers_LBB2_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp checkers_LBB2_1
checkers_LBB2_2:
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
checkers_LBB3_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne checkers_LBB3_1
        pop rbp
        ret
strcpy:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        lea rdx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
strrchr:
        push rbp
        mov rbp, rsp
        xor eax, eax
checkers_LBB5_1:
        movsx ecx, byte[rdi]
        cmp esi, ecx
        cmove rax, rdi
        inc rdi
        test ecx, ecx
        jne checkers_LBB5_1
        pop rbp
        ret
_Znwm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL8allocatem
_ZL8allocatem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp qword[_ZL4heap], 0
        jne checkers_LBB7_3
        push 13
        pop rdi
        push 36
        pop rsi
        mov edx, 1048576
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js checkers_LBB7_11
        mov qword[_ZL4heap], rax
        mov qword[rax], 1048544
checkers_LBB7_3:
        add rbx, 15
        and rbx, -16
        lea rax, [_ZL4heap]
checkers_LBB7_4:
        mov rax, qword[rax]
        test rax, rax
        je checkers_LBB7_11
        cmp byte[rax + 16], 0
        jne checkers_LBB7_10
        mov rdx, qword[rax]
        mov rcx, rdx
        sub rcx, rbx
        jae checkers_LBB7_7
checkers_LBB7_10:
        add rax, 8
        jmp checkers_LBB7_4
checkers_LBB7_7:
        lea rsi, [rbx + 48]
        cmp rdx, rsi
        jb checkers_LBB7_9
        lea rdx, [rax + rbx]
        add rdx, 32
        add rcx, -32
        mov qword[rdx], rcx
        mov byte[rdx + 16], 0
        mov rcx, qword[rax + 8]
        mov qword[rdx + 8], rcx
        mov qword[rax], rbx
        mov qword[rax + 8], rdx
checkers_LBB7_9:
        mov byte[rax + 16], 1
        add rax, 32
        add rsp, 8
        pop rbx
        pop rbp
        ret
checkers_LBB7_11:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
_Znam:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL8allocatem
_ZdlPv:
        test rdi, rdi
        je checkers_LBB9_9
        push rbp
        mov rbp, rsp
        mov byte[rdi - 16], 0
        mov rax, qword[_ZL4heap]
checkers_LBB9_2:
        test rax, rax
        je checkers_LBB9_8
        mov rcx, qword[rax + 8]
        test rcx, rcx
        je checkers_LBB9_8
        cmp byte[rax + 16], 0
        jne checkers_LBB9_5
        cmp byte[rcx + 16], 0
        jne checkers_LBB9_5
        mov rdx, qword[rcx]
        mov rsi, qword[rax]
        add rdx, rsi
        add rdx, 32
        mov qword[rax], rdx
        mov rcx, qword[rcx + 8]
        mov qword[rax + 8], rcx
        jmp checkers_LBB9_2
checkers_LBB9_5:
        mov rax, rcx
        jmp checkers_LBB9_2
checkers_LBB9_8:
        pop rbp
checkers_LBB9_9:
        ret
_ZdaPv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
_ZdlPvm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
atexit:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL10hook_count]
        cmp rax, 16
        jne checkers_LBB12_2
        push -1
        pop rax
        jmp checkers_LBB12_3
checkers_LBB12_2:
        lea ecx, [rax + 1]
        mov dword[_ZL10hook_count], ecx
        lea rcx, [_ZL10exit_hooks]
        mov qword[rcx + 8*rax], rdi
        xor eax, eax
checkers_LBB12_3:
        pop rbp
        ret
_ZdaPvm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
_Z4itoaPci:
        xor ecx, ecx
        test esi, esi
        jns checkers_LBB14_2
        mov byte[rdi], 45
        inc rdi
        neg esi
        push 1
        pop rcx
checkers_LBB14_2:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        xor r8d, r8d
        push 10
        pop r9
checkers_LBB14_3:
        mov eax, esi
        xor edx, edx
        div r9d
        mov byte[rbp + r8 - 16], dl
        inc r8
        cmp esi, 9
        mov esi, eax
        ja checkers_LBB14_3
        movsxd rdx, r8d
        mov rax, rdx
checkers_LBB14_5:
        sub rax, 1
        jb checkers_LBB14_7
        mov dl, byte[rbp + rdx - 17]
        add dl, 48
        mov byte[rdi], dl
        inc rdi
        mov rdx, rax
        jmp checkers_LBB14_5
checkers_LBB14_7:
        add ecx, r8d
        mov eax, ecx
        add rsp, 16
        pop rbp
        ret
        align 2, 0x90
_ZN8PositionC2ERKS_:
        push rbp
        mov rbp, rsp
        mov al, byte[rsi + 32]
        mov byte[rdi + 32], al
        xor eax, eax
checkers_LBB15_1:
        cmp rax, 32
        je checkers_LBB15_2
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        jmp checkers_LBB15_1
checkers_LBB15_2:
        pop rbp
        ret
        align 2, 0x90
_ZN8PositionaSERKS_:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov cl, byte[rsi + 32]
        mov byte[rdi + 32], cl
        xor ecx, ecx
checkers_LBB16_1:
        cmp rcx, 32
        je checkers_LBB16_2
        mov dl, byte[rsi + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        jmp checkers_LBB16_1
checkers_LBB16_2:
        pop rbp
        ret
        align 2, 0x90
_ZN8Position4InitEv:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 32], 0
        xor eax, eax
checkers_LBB17_1:
        cmp rax, 32
        je checkers_LBB17_2
        mov byte[rdi + rax], 0
        inc rax
        jmp checkers_LBB17_1
checkers_LBB17_2:
        pop rbp
        ret
        align 2, 0x90
_ZNK8Position6IsNullEv:
        push rbp
        mov rbp, rsp
        xor eax, eax
checkers_LBB18_1:
        mov rcx, rax
        cmp rax, 32
        je checkers_LBB18_3
        lea rax, [rcx + 1]
        cmp byte[rdi + rcx], 0
        je checkers_LBB18_1
checkers_LBB18_3:
        xor eax, eax
        cmp rcx, 32
        setae al
        pop rbp
        ret
        align 2, 0x90
_ZNK8Position5WriteEPci:
        push rbp
        mov rbp, rsp
        mov rax, rsi
        test edx, edx
        je checkers_LBB19_7
        cmp edx, 1
        jne checkers_LBB19_18
        push 31
        pop rcx
checkers_LBB19_3:
        test ecx, ecx
        js checkers_LBB19_4
        mov edx, ecx
        dec ecx
        cmp byte[rdi + rdx], 4
        jbe checkers_LBB19_3
        xor eax, eax
        jmp checkers_LBB19_18
checkers_LBB19_7:
        xor esi, esi
        push 32
        pop rcx
        mov rdx, rax
checkers_LBB19_8:
        cmp esi, 31
        jg checkers_LBB19_18
        movsxd r9, esi
        mov r8b, byte[rdi + r9]
        je checkers_LBB19_13
        movzx r8d, r8b
        lea r8d, [r8 + 4*r8]
        mov byte[rdx], r8b
        add r8b, byte[r9 + rdi + 1]
        cmp esi, 29
        jg checkers_LBB19_13
        movzx r8d, r8b
        lea r8d, [r8 + 4*r8]
        mov byte[rdx], r8b
        add r8b, byte[r9 + rdi + 2]
        cmp esi, 29
        je checkers_LBB19_13
        add esi, 3
        jmp checkers_LBB19_14
checkers_LBB19_13:
        add r8b, r8b
        mov byte[rdx], r8b
        add r8b, byte[rdi + 32]
        mov esi, ecx
checkers_LBB19_14:
        inc r8b
        mov byte[rdx], r8b
        inc rdx
        jmp checkers_LBB19_8
checkers_LBB19_4:
        lea rcx, [rdi + 31]
        xor edx, edx
        lea rsi, [checkers_L__const__ZNK8Position5WriteEPci_SYMBOL]
checkers_LBB19_5:
        cmp rdx, 32
        je checkers_LBB19_17
        movsx r8, byte[rcx]
        mov r8b, byte[r8 + rsi]
        mov byte[rax + rdx], r8b
        inc rdx
        dec rcx
        jmp checkers_LBB19_5
checkers_LBB19_17:
        mov byte[rax + 32], 58
        cmp byte[rdi + 32], 0
        sete cl
        shl cl, 4
        or cl, 98
        mov byte[rax + 33], cl
        mov byte[rax + 34], 0
checkers_LBB19_18:
        pop rbp
        ret
        align 2, 0x90
_ZN8Position4ReadEPKci:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp edx, 1
        je checkers_LBB20_10
        test edx, edx
        jne checkers_LBB20_42
        xor ecx, ecx
        push 31
        pop rdi
        push 5
        pop r8
        xor r9d, r9d
checkers_LBB20_3:
        cmp rcx, 11
        je checkers_LBB20_42
        movsx eax, byte[rsi + rcx]
        dec eax
        cmp r9, 29
        jb checkers_LBB20_6
        mov edx, eax
        and dl, 1
        mov byte[rbx + 32], dl
        shr eax, 1
        mov r10, rdi
        jmp checkers_LBB20_7
checkers_LBB20_6:
        lea r10, [r9 + 2]
        jmp checkers_LBB20_7
checkers_LBB20_8:
        xor edx, edx
        div r8d
        mov byte[rbx + r10], dl
        dec r10
checkers_LBB20_7:
        cmp r10, r9
        jge checkers_LBB20_8
        add r9, 3
        inc rcx
        jmp checkers_LBB20_3
checkers_LBB20_10:
        mov byte[rbx + 32], 0
        push 32
        pop rax
        mov rcx, rsi
checkers_LBB20_11:
        mov rdx, rax
        sub rax, 1
        jb checkers_LBB20_38
        movzx r8d, byte[rcx]
        xor edi, edi
        lea r9d, [r8 - 45]
        cmp r9d, 2
        jb checkers_LBB20_37
        lea r9d, [r8 - 87]
        cmp r9d, 2
        jb checkers_LBB20_33
        lea r9d, [r8 - 89]
        cmp r9d, 2
        jb checkers_LBB20_34
        lea r9d, [r8 - 119]
        cmp r9d, 2
        jb checkers_LBB20_33
        lea r9d, [r8 - 121]
        cmp r9d, 2
        jb checkers_LBB20_34
        cmp r8d, 48
        je checkers_LBB20_37
        cmp r8d, 49
        je checkers_LBB20_32
        cmp r8d, 50
        je checkers_LBB20_36
        cmp r8d, 51
        je checkers_LBB20_33
        cmp r8d, 52
        je checkers_LBB20_34
        cmp r8d, 65
        je checkers_LBB20_32
        cmp r8d, 66
        je checkers_LBB20_36
        cmp r8d, 70
        je checkers_LBB20_37
        cmp r8d, 82
        je checkers_LBB20_32
        cmp r8d, 83
        je checkers_LBB20_36
        cmp r8d, 97
        je checkers_LBB20_32
        cmp r8d, 98
        je checkers_LBB20_36
        cmp r8d, 102
        je checkers_LBB20_37
        cmp r8d, 115
        je checkers_LBB20_36
        cmp r8d, 114
        jne checkers_LBB20_35
checkers_LBB20_32:
        mov dil, 1
        jmp checkers_LBB20_37
checkers_LBB20_33:
        mov dil, 3
        jmp checkers_LBB20_37
checkers_LBB20_36:
        mov dil, 2
        jmp checkers_LBB20_37
checkers_LBB20_34:
        mov dil, 4
checkers_LBB20_37:
        mov byte[rbx + rdx - 1], dil
        inc rcx
        jmp checkers_LBB20_11
checkers_LBB20_38:
        cmp byte[rsi + 32], 58
        jne checkers_LBB20_42
        movzx eax, byte[rsi + 33]
        add eax, -66
        cmp eax, 56
        ja checkers_LBB20_42
        mov rcx, 108649345330577409
        bt rcx, rax
        jae checkers_LBB20_42
        mov byte[rbx + 32], 1
checkers_LBB20_42:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
checkers_LBB20_35:
        mov rdi, rbx
        call _ZN8Position4InitEv
        jmp checkers_LBB20_42
        align 2, 0x90
_ZN8Position7WriteMvEPKhPci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        test rdi, rdi
        je checkers_LBB21_1
        movzx eax, byte[r14]
        jmp checkers_LBB21_3
checkers_LBB21_1:
        xor eax, eax
checkers_LBB21_3:
        test edx, edx
        je checkers_LBB21_10
        cmp edx, 1
        jne checkers_LBB21_14
        mov r15d, eax
        lea rax, [r15 - 1]
        mov qword[rbp - 48], rax
        xor r13d, r13d
        xor eax, eax
checkers_LBB21_6:
        mov r12d, eax
        cmp r15, r13
        je checkers_LBB21_13
        movzx eax, byte[r14 + r13 + 1]
        lea ecx, [rax + rax]
        mov esi, eax
        shr esi, 2
        and cl, 6
        mov eax, esi
        and al, 1
        or al, cl
        xor al, -2
        add al, 105
        lea rdi, [rbx + r12]
        inc rdi
        mov byte[rdi - 1], al
        inc esi
        call _Z4itoaPci
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        add rax, r12
        inc rax
        cmp qword[rbp - 48], r13
        je checkers_LBB21_9
        mov byte[rbx + rax], 45
        inc eax
checkers_LBB21_9:
        inc r13
        jmp checkers_LBB21_6
checkers_LBB21_13:
        mov byte[rbx + r12], 0
checkers_LBB21_14:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB21_10:
        lea ecx, [rax + 1]
        mov byte[rbx], cl
        mov eax, eax
        xor ecx, ecx
checkers_LBB21_11:
        cmp rax, rcx
        je checkers_LBB21_14
        mov dl, byte[r14 + rcx + 1]
        inc dl
        mov byte[rbx + rcx + 1], dl
        inc rcx
        jmp checkers_LBB21_11
        align 2, 0x90
_ZN8Position6ReadMvEPhPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        cmp edx, 1
        je checkers_LBB22_5
        test edx, edx
        jne checkers_LBB22_25
        mov al, byte[r14]
        dec al
        mov byte[rbx], al
        movzx eax, al
        xor ecx, ecx
checkers_LBB22_3:
        cmp rax, rcx
        je checkers_LBB22_25
        mov dl, byte[r14 + rcx + 1]
        dec dl
        mov byte[rbx + rcx + 1], dl
        inc rcx
        jmp checkers_LBB22_3
checkers_LBB22_5:
        mov byte[rbx], 0
        push -1
        pop rax
        xor r13d, r13d
checkers_LBB22_6:
        mov r12d, eax
checkers_LBB22_7:
        movsxd rcx, r13d
        lea r15, [r14 + rcx]
        movsx ecx, byte[r14 + rcx]
        lea edx, [rcx - 48]
        cmp edx, 9
        ja checkers_LBB22_11
        mov rdi, r15
        call _ZL4atoiPKc
        dec r13d
checkers_LBB22_9:
        movsx ecx, byte[r15]
        add ecx, -48
        inc r13d
        inc r15
        cmp ecx, 10
        jb checkers_LBB22_9
        dec eax
        jmp checkers_LBB22_13
checkers_LBB22_11:
        lea edx, [rcx - 97]
        cmp edx, 25
        ja checkers_LBB22_15
        inc r13d
        push 104
        pop rdx
        mov r12d, edx
        sub r12d, ecx
checkers_LBB22_13:
        cmp r12d, 8
        setb cl
        cmp eax, 8
        setb dl
        and dl, cl
        cmp dl, 1
        jne checkers_LBB22_7
        shr r12d, 1
        lea eax, [r12 + 4*rax]
        mov cl, byte[rbx]
        inc cl
        mov byte[rbx], cl
        movzx ecx, cl
        mov byte[rbx + rcx], al
        jmp checkers_LBB22_24
checkers_LBB22_15:
        cmp r12d, 7
        ja checkers_LBB22_18
        cmp eax, 7
        ja checkers_LBB22_18
        shr r12d, 1
        lea ecx, [r12 + 4*rax]
        jmp checkers_LBB22_20
checkers_LBB22_18:
        cmp eax, 31
        ja checkers_LBB22_21
        mov cl, 31
        sub cl, al
checkers_LBB22_20:
        mov al, byte[rbx]
        inc al
        mov byte[rbx], al
        movzx eax, al
        mov byte[rbx + rax], cl
checkers_LBB22_21:
        movzx eax, byte[r15]
        cmp rax, 58
        ja checkers_LBB22_25
        mov rcx, 288269958570311680
        bt rcx, rax
        jae checkers_LBB22_25
        inc r13d
checkers_LBB22_24:
        push -1
        pop rax
        jmp checkers_LBB22_6
checkers_LBB22_25:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4atoiPKc:
        push rbp
        mov rbp, rsp
        xor eax, eax
checkers_LBB23_1:
        movsx ecx, byte[rdi]
        lea edx, [rcx - 48]
        cmp edx, 9
        ja checkers_LBB23_3
        imul eax, eax, 10
        inc rdi
        add eax, ecx
        add eax, -48
        jmp checkers_LBB23_1
checkers_LBB23_3:
        pop rbp
        ret
        align 2, 0x90
_ZN8Position8GetLenMvEPKhi:
        push rbp
        mov rbp, rsp
        cmp esi, 1
        je checkers_LBB24_4
        xor ecx, ecx
        test esi, esi
        jne checkers_LBB24_13
        test rdi, rdi
        je checkers_LBB24_3
        movzx ecx, byte[rdi]
checkers_LBB24_12:
        inc ecx
        jmp checkers_LBB24_13
checkers_LBB24_4:
        test rdi, rdi
        je checkers_LBB24_3
        movzx esi, byte[rdi]
        lea r8, [rsi + 1]
        xor ecx, ecx
        push 1
        pop r9
        push 10
        pop r10
checkers_LBB24_6:
        cmp r9, r8
        je checkers_LBB24_12
        movzx eax, byte[rdi + r9]
        shr eax, 2
        inc eax
        add ecx, 2
checkers_LBB24_8:
        test eax, eax
        je checkers_LBB24_10
        xor edx, edx
        div r10d
        inc ecx
        jmp checkers_LBB24_8
checkers_LBB24_10:
        lea eax, [rcx - 1]
        cmp r9, rsi
        cmovne eax, ecx
        inc r9
        mov ecx, eax
        jmp checkers_LBB24_6
checkers_LBB24_3:
        push 1
        pop rcx
checkers_LBB24_13:
        mov eax, ecx
        pop rbp
        ret
        align 2, 0x90
_ZN8Position9GetLenMwrEPKci:
        test esi, esi
        je checkers_LBB25_8
        xor eax, eax
        cmp esi, 1
        jne checkers_LBB25_9
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        mov rcx, 288269958570311680
checkers_LBB25_3:
        movzx edx, byte[rdi]
        cmp rdx, 58
        ja checkers_LBB25_5
        bt rcx, rdx
        jb checkers_LBB25_6
checkers_LBB25_5:
        lea edx, [rax - 49]
        cmp edx, 10
        setae dl
        lea esi, [rax - 98]
        cmp esi, 26
        setae sil
        test dl, sil
        jne checkers_LBB25_7
checkers_LBB25_6:
        inc eax
        inc rdi
        jmp checkers_LBB25_3
checkers_LBB25_7:
        pop rbp
checkers_LBB25_9:
        ret
checkers_LBB25_8:
        movzx eax, byte[rdi]
        ret
        align 2, 0x90
_ZNK8Position9WriteMvExEPKhPci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        cmp ecx, 11
        mov qword[rbp - 56], rsi
        jne checkers_LBB26_36
        mov rax, rdi
        lea rdi, [rbp - 97]
        mov rsi, rax
        mov qword[rbp - 64], rdx
        call _ZN8PositionC2ERKS_
        mov r11, qword[rbp - 56]
        mov r8, qword[rbp - 64]
        push 1
        pop r12
        xor edx, edx
        xor ecx, ecx
checkers_LBB26_2:
        movzx eax, byte[r11]
        cmp r12, rax
        ja checkers_LBB26_14
        test edx, edx
        jne checkers_LBB26_9
        movzx eax, byte[r11 + r12]
        cmp byte[rbp + rax - 97], 3
        jl checkers_LBB26_5
        test r8, r8
        je checkers_LBB26_8
        movsxd rax, ecx
        mov byte[r8 + rax], 42
checkers_LBB26_8:
        inc ecx
checkers_LBB26_9:
        push 1
        pop rax
        mov dword[rbp - 44], eax
checkers_LBB26_10:
        movzx eax, byte[r11 + r12]
        mov ebx, eax
        shr ebx, 2
        and eax, 3
        mov edx, ebx
        and edx, 1
        lea r15d, [rdx + 2*rax]
        mov r13d, r15d
        xor r13d, 1
        test r8, r8
        je checkers_LBB26_17
        mov al, 104
        sub al, r13b
        movsxd r14, ecx
        lea rdi, [r8 + r14]
        inc rdi
        mov byte[rdi - 1], al
        lea esi, [rbx + 1]
        call _Z4itoaPci
        mov r11, qword[rbp - 56]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        lea ecx, [r14 + rax]
        inc ecx
checkers_LBB26_12:
        movzx eax, byte[r11]
        cmp r12, rax
        jae checkers_LBB26_13
        movzx esi, byte[r11 + r12 + 1]
        mov edi, esi
        shr edi, 2
        mov eax, esi
        and eax, 3
        mov edx, edi
        and edx, 1
        lea edx, [rdx + 2*rax]
        mov r8d, edx
        xor r8d, 1
        mov eax, r13d
        sub eax, r8d
        mov r9d, r8d
        sub r9d, r13d
        cmovb r9d, eax
        mov al, 45
        cmp edx, r15d
        je checkers_LBB26_26
        mov edx, ebx
        sub edx, edi
        mov dword[rbp - 48], esi
        mov r10d, edi
        sub r10d, ebx
        cmovb r10d, edx
        cmp r9d, r10d
        mov esi, dword[rbp - 48]
        jne checkers_LBB26_26
        push -1
        pop r15
        mov r10d, r15d
        push 1
        pop r11
checkers_LBB26_23:
        cmp r11d, r9d
        jae checkers_LBB26_25
        cmp r8d, r13d
        mov eax, r10d
        cmova eax, r11d
        add eax, r13d
        cmp dil, bl
        mov r14d, r10d
        cmova r14d, r11d
        add r14d, ebx
        cdq
        push 2
        pop rsi
        idiv esi
        lea eax, [rax + 4*r14]
        cdqe
        cmp byte[rbp + rax - 97], 0
        mov byte[rbp + rax - 97], 0
        cmove eax, r15d
        inc r11d
        dec r10d
        mov r15d, eax
        jmp checkers_LBB26_23
checkers_LBB26_17:
        lea eax, [rbx + 1]
        inc ecx
        push 10
        pop rsi
checkers_LBB26_18:
        test eax, eax
        je checkers_LBB26_12
        xor edx, edx
        div esi
        inc ecx
        jmp checkers_LBB26_18
checkers_LBB26_25:
        test r15d, r15d
        push 45
        pop rax
        push 58
        pop rdx
        cmovns eax, edx
        mov r11, qword[rbp - 56]
        mov esi, dword[rbp - 48]
checkers_LBB26_26:
        mov r8, qword[rbp - 64]
        test r8, r8
        je checkers_LBB26_28
        movsxd rdx, ecx
        mov byte[r8 + rdx], al
checkers_LBB26_28:
        movzx eax, byte[r11 + r12]
        mov dl, byte[rbp + rax - 97]
        cmp dil, 7
        jne checkers_LBB26_30
        mov dil, 3
        cmp dl, 1
        je checkers_LBB26_32
checkers_LBB26_30:
        cmp sil, 3
        ja checkers_LBB26_33
        mov dil, 4
        cmp dl, 2
        jne checkers_LBB26_33
checkers_LBB26_32:
        mov byte[rbp + rax - 97], dil
        mov edx, edi
checkers_LBB26_33:
        movzx esi, byte[r11 + r12 + 1]
        cmp al, sil
        je checkers_LBB26_35
        mov byte[rbp + rsi - 97], dl
        mov byte[rbp + rax - 97], 0
checkers_LBB26_35:
        inc ecx
        inc r12
        mov edx, dword[rbp - 44]
        jmp checkers_LBB26_2
checkers_LBB26_5:
        mov dword[rbp - 44], 0
        jmp checkers_LBB26_10
checkers_LBB26_36:
        mov r15d, ecx
        test rdx, rdx
        je checkers_LBB26_38
        mov rdi, rsi
        mov rsi, rdx
        mov edx, r15d
        call _ZN8Position7WriteMvEPKhPci
        mov rsi, qword[rbp - 56]
checkers_LBB26_38:
        mov rdi, rsi
        mov esi, r15d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN8Position8GetLenMvEPKhi
checkers_LBB26_13:
        mov r8, qword[rbp - 64]
checkers_LBB26_14:
        test r8, r8
        je checkers_LBB26_16
        movsxd rax, ecx
        mov byte[r8 + rax], 0
checkers_LBB26_16:
        inc ecx
        mov eax, ecx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK8Position8ScanSideEiiiii:
        mov r11d, edx
        test r9d, r9d
        jns checkers_LBB27_2
        mov eax, esi
        cdq
        push 2
        pop r9
        idiv r9d
        lea eax, [rax + 4*r11]
        cdqe
        movsx r9d, byte[rdi + rax]
checkers_LBB27_2:
        lea eax, [r9 - 5]
        cmp eax, -4
        jae checkers_LBB27_5
        push -2
        pop r10
        jmp checkers_LBB27_4
checkers_LBB27_5:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        lea eax, [r9 - 2]
        cmp r9d, 2
        push 1
        pop rdx
        cmovb eax, edx
        push 7
        pop r14
        mov edx, r14d
        sub edx, esi
        test ecx, ecx
        cmovs edx, esi
        sub r14d, r11d
        test r8d, r8d
        cmovs r14d, r11d
        cmp edx, r14d
        cmovl r14d, edx
        push 3
        pop r15
        sub r15d, eax
        push 5
        pop r13
        sub r13d, eax
        xor r12d, r12d
        test r14d, r14d
        cmovle r14d, r12d
        add esi, ecx
        add r11d, r8d
        shl r11d, 2
        shl r8d, 2
        xor r9d, r9d
        xor r10d, r10d
        push 2
        pop rbx
checkers_LBB27_6:
        cmp r14d, r12d
        je checkers_LBB27_11
        mov eax, esi
        cdq
        idiv ebx
        add eax, r11d
        cdqe
        movsx eax, byte[rdi + rax]
        test eax, eax
        je checkers_LBB27_12
        test r9d, r9d
        jne checkers_LBB27_11
        push 1
        pop r9
        cmp r15d, eax
        je checkers_LBB27_15
        cmp r13d, eax
        jne checkers_LBB27_11
        jmp checkers_LBB27_15
checkers_LBB27_12:
        test r9d, r9d
        jne checkers_LBB27_13
        test r12d, r12d
        push 1
        pop rax
        cmove r10d, eax
        xor r9d, r9d
checkers_LBB27_15:
        inc r12d
        add esi, ecx
        add r11d, r8d
        jmp checkers_LBB27_6
checkers_LBB27_13:
        add r10d, 2
        cmp r12d, 1
        push 4
        pop rax
        cmove r10d, eax
checkers_LBB27_11:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
checkers_LBB27_4:
        mov eax, r10d
        ret
        align 2, 0x90
_ZNK8Position6CanEatEiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r11d, r8d
        mov ebx, edx
        test r8d, r8d
        jns checkers_LBB28_2
        movsxd rax, esi
        movsx r11d, byte[rdi + rax]
checkers_LBB28_2:
        lea edx, [r11 - 7]
        xor eax, eax
        cmp edx, -6
        jb checkers_LBB28_31
        push 4
        pop r8
        mov eax, esi
        cdq
        idiv r8d
        mov r8d, eax
        and eax, 1
        lea esi, [rax + 2*rdx]
        xor esi, 1
        cmp r11d, 4
        jbe checkers_LBB28_4
        mov eax, ebx
        neg eax
        mov dword[rbp - 96], eax
        push 7
        pop rdx
        mov eax, edx
        sub eax, esi
        test ebx, ebx
        cmovg eax, esi
        mov r10d, ecx
        neg r10d
        mov dword[rbp - 52], r10d
        mov r10d, edx
        sub r10d, r8d
        test ecx, ecx
        cmovg r10d, r8d
        cmp eax, r10d
        cmovl r10d, eax
        lea r9d, [r11 - 2]
        sub edx, r11d
        mov dword[rbp - 44], edx
        push 9
        pop rax
        sub eax, r11d
        mov dword[rbp - 72], eax
        sub esi, ebx
        lea r14d, [4*r8]
        lea r15d, [4*rcx]
        sub r14d, r15d
        sub r8d, ecx
        push 1
        pop r12
        push 2
        pop r13
        mov eax, r12d
        xor r11d, r11d
        mov dword[rbp - 48], r10d
        mov qword[rbp - 88], rcx
        mov dword[rbp - 80], r15d
checkers_LBB28_8:
        cmp eax, r10d
        jg checkers_LBB28_6
        mov dword[rbp - 64], eax
        mov eax, esi
        cdq
        idiv r13d
        add eax, r14d
        cdqe
        movsx eax, byte[rdi + rax]
        test eax, eax
        je checkers_LBB28_13
        test r11d, r11d
        jne checkers_LBB28_6
        mov r11d, r12d
        cmp dword[rbp - 44], eax
        je checkers_LBB28_17
        mov r11d, r12d
        cmp dword[rbp - 72], eax
        jne checkers_LBB28_6
        jmp checkers_LBB28_17
checkers_LBB28_13:
        test r11d, r11d
        jne checkers_LBB28_14
        mov dword[rbp - 104], r14d
        mov r13, rdi
        mov r15, rsi
        mov edx, r8d
        mov r12, r8
        mov r8d, dword[rbp - 96]
        mov r14d, r9d
        call _ZNK8Position8ScanSideEiiiii
        cmp eax, 1
        jg checkers_LBB28_30
        mov rdi, r13
        mov esi, r15d
        mov edx, r12d
        mov ecx, dword[rbp - 52]
        mov r8d, ebx
        mov r9d, r14d
        call _ZNK8Position8ScanSideEiiiii
        xor r11d, r11d
        cmp eax, 1
        mov rdi, r13
        mov r8, r12
        mov rsi, r15
        mov rcx, qword[rbp - 88]
        mov r10d, dword[rbp - 48]
        mov r9d, r14d
        mov r14d, dword[rbp - 104]
        mov r15d, dword[rbp - 80]
        push 1
        pop r12
        push 2
        pop r13
        jg checkers_LBB28_14
checkers_LBB28_17:
        mov eax, dword[rbp - 64]
        inc eax
        sub esi, ebx
        sub r14d, r15d
        sub r8d, ecx
        jmp checkers_LBB28_8
checkers_LBB28_4:
        push 3
        pop rax
        sub eax, r11d
        mov dword[rbp - 52], eax
        push 5
        pop rax
        sub eax, r11d
        mov dword[rbp - 48], eax
        movsxd rax, r8d
        movsxd rcx, ecx
        inc rcx
        mov qword[rbp - 80], rcx
        lea ecx, [rsi - 2]
        mov dword[rbp - 44], ecx
        lea rcx, [rdi + 4*rax]
        mov qword[rbp - 72], rcx
        add rax, -2
        mov qword[rbp - 88], rax
        push -1
        pop r14
        mov dword[rbp - 108], ebx
        mov qword[rbp - 128], r8
        mov qword[rbp - 120], rdi
        mov qword[rbp - 64], rsi
checkers_LBB28_5:
        cmp r14d, 1
        jg checkers_LBB28_6
        lea eax, [rsi + 2*r14]
        cmp eax, 7
        ja checkers_LBB28_32
        mov eax, dword[rbp - 44]
        shr eax, 1
        add rax, rdi
        mov qword[rbp - 104], rax
        lea eax, [r14 + rsi]
        cdq
        push 2
        pop rcx
        idiv ecx
        cdqe
        add rax, qword[rbp - 72]
        mov qword[rbp - 96], rax
        mov r15, qword[rbp - 88]
        mov r13, qword[rbp - 80]
        push -1
        pop r12
checkers_LBB28_20:
        cmp r12, 1
        jg checkers_LBB28_32
        cmp r14d, ebx
        jne checkers_LBB28_23
        test r13, r13
        je checkers_LBB28_28
checkers_LBB28_23:
        cmp r15, 7
        ja checkers_LBB28_28
        cmp r11d, 2
        ja checkers_LBB28_29
        mov rax, qword[rbp - 104]
        cmp byte[rax + 4*r15], 0
        jne checkers_LBB28_28
        mov rax, qword[rbp - 96]
        movsx eax, byte[rax + 4*r12]
        cmp dword[rbp - 52], eax
        je checkers_LBB28_30
        cmp dword[rbp - 48], eax
        je checkers_LBB28_30
        jmp checkers_LBB28_28
checkers_LBB28_29:
        mov rdi, qword[rbp - 120]
        mov rsi, qword[rbp - 64]
        mov edx, r8d
        mov ecx, r14d
        mov r8d, r12d
        mov rbx, r11
        mov r9d, ebx
        call _ZNK8Position8ScanSideEiiiii
        mov r11, rbx
        mov rsi, qword[rbp - 64]
        mov r8, qword[rbp - 128]
        mov rdi, qword[rbp - 120]
        mov ebx, dword[rbp - 108]
        cmp eax, 1
        jg checkers_LBB28_30
checkers_LBB28_28:
        add r12, 2
        add r13, -2
        add r15, 4
        jmp checkers_LBB28_20
checkers_LBB28_32:
        add r14d, 2
        add dword[rbp - 44], 4
        jmp checkers_LBB28_5
checkers_LBB28_6:
        xor eax, eax
        jmp checkers_LBB28_31
checkers_LBB28_30:
        push 1
        pop rax
checkers_LBB28_31:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB28_14:
        mov eax, r12d
        jmp checkers_LBB28_31
        align 2, 0x90
_ZNK8Position7CanMoveEi:
        push 4
        pop rcx
        mov eax, esi
        cdq
        idiv ecx
        mov ecx, eax
        movsxd rax, esi
        movzx esi, byte[rdi + rax]
        xor eax, eax
        lea r8d, [rsi - 3]
        cmp r8d, 2
        jb checkers_LBB29_4
        cmp esi, 2
        je checkers_LBB29_5
        cmp esi, 1
        jne checkers_LBB29_18
        lea esi, [rcx + 1]
        jmp checkers_LBB29_6
checkers_LBB29_4:
        lea esi, [rcx - 1]
        lea r8d, [rcx + 1]
        jmp checkers_LBB29_7
checkers_LBB29_5:
        lea esi, [rcx - 1]
checkers_LBB29_6:
        mov r8d, esi
checkers_LBB29_7:
        push rbp
        mov rbp, rsp
        push rbx
        and ecx, 1
        lea ecx, [rcx + 2*rdx]
        xor ecx, 1
        lea edx, [rcx - 1]
        inc ecx
        push 1
        pop r9
checkers_LBB29_8:
        cmp esi, r8d
        jg checkers_LBB29_17
        cmp esi, 7
        ja checkers_LBB29_15
        lea r10d, [4*rsi]
        mov r11d, edx
checkers_LBB29_11:
        cmp r11d, ecx
        jg checkers_LBB29_15
        cmp r11d, 7
        ja checkers_LBB29_14
        mov ebx, r11d
        shr ebx, 1
        or ebx, r10d
        cmp byte[rdi + rbx], 0
        je checkers_LBB29_16
checkers_LBB29_14:
        add r11d, 2
        jmp checkers_LBB29_11
checkers_LBB29_15:
        add esi, 2
        jmp checkers_LBB29_8
checkers_LBB29_16:
        mov eax, r9d
checkers_LBB29_17:
        pop rbx
        pop rbp
checkers_LBB29_18:
        ret
        align 2, 0x90
_ZN8Position7AChCellEi:
        cmp esi, 31
        jbe checkers_LBB30_2
        push -1
        pop rax
        ret
checkers_LBB30_2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov eax, esi
        movsx eax, byte[rdi + rax]
        test eax, eax
        je checkers_LBB30_6
        movsx ecx, byte[r14 + 32]
        lea edx, [rcx + 1]
        cmp edx, eax
        sete dl
        add ecx, 3
        cmp ecx, eax
        sete al
        or al, dl
        cmp al, 1
        jne checkers_LBB30_7
        push -1
        pop r8
        mov rdi, r14
        mov esi, ebx
        xor edx, edx
        xor ecx, ecx
        call _ZNK8Position6CanEatEiiii
        test eax, eax
        je checkers_LBB30_10
        push 1
        jmp checkers_LBB30_8
checkers_LBB30_6:
        push -3
        jmp checkers_LBB30_8
checkers_LBB30_7:
        push -2
checkers_LBB30_8:
        pop rax
checkers_LBB30_9:
        pop rbx
        pop r14
        pop rbp
        ret
checkers_LBB30_10:
        push -1
        pop rsi
        mov rdi, r14
        call _ZNK8Position9AllCanEatEi
        test eax, eax
        je checkers_LBB30_12
        push -6
        jmp checkers_LBB30_8
checkers_LBB30_12:
        mov rdi, r14
        mov esi, ebx
        call _ZNK8Position7CanMoveEi
        lea eax, [8*rax - 7]
        jmp checkers_LBB30_9
        align 2, 0x90
_ZNK8Position9AllCanEatEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        test esi, esi
        movsx r13d, byte[rdi + 32]
        cmovns r13d, esi
        lea r14d, [r13 + 1]
        add r13d, 3
        push -1
        pop r15
        xor r12d, r12d
checkers_LBB31_1:
        cmp r12, 32
        je checkers_LBB31_2
        movsx eax, byte[rbx + r12]
        cmp r14d, eax
        je checkers_LBB31_5
        cmp r13d, eax
        jne checkers_LBB31_8
checkers_LBB31_5:
        mov rdi, rbx
        mov esi, r12d
        xor edx, edx
        xor ecx, ecx
        mov r8d, r15d
        call _ZNK8Position6CanEatEiiii
        test eax, eax
        jne checkers_LBB31_6
checkers_LBB31_8:
        inc r12
        jmp checkers_LBB31_1
checkers_LBB31_2:
        xor eax, eax
        jmp checkers_LBB31_7
checkers_LBB31_6:
        push 1
        pop rax
checkers_LBB31_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8Position5AMoveEPKhiRi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        cmp edx, 31
        jle checkers_LBB32_3
        push -1
checkers_LBB32_2:
        pop r13
        jmp checkers_LBB32_67
checkers_LBB32_3:
        mov ebx, edx
        mov r12, rsi
        mov r8, rdi
        movzx r14d, byte[rsi]
        test r14d, r14d
        je checkers_LBB32_6
        cmp r14d, 1
        setne al
        test ebx, ebx
        setns dl
        movzx esi, byte[r12 + 1]
        or dl, al
        jne checkers_LBB32_9
        mov rdi, r8
        jmp checkers_LBB32_8
checkers_LBB32_6:
        test ebx, ebx
        js checkers_LBB32_51
        mov rdi, r8
        mov esi, ebx
checkers_LBB32_8:
        call _ZN8Position7AChCellEi
        test eax, eax
        push 32
        pop r13
        cmovs r13d, eax
checkers_LBB32_67:
        mov eax, r13d
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB32_9:
        mov eax, esi
        movsx eax, byte[r8 + rax]
        test eax, eax
        je checkers_LBB32_52
        mov dl, byte[r8 + 32]
        movsx r15d, dl
        lea edx, [r15 + 1]
        cmp edx, eax
        sete sil
        lea edx, [r15 + 3]
        cmp edx, eax
        sete al
        or al, sil
        cmp al, 1
        jne checkers_LBB32_53
        mov qword[rbp - 144], rcx
        mov r13d, ebx
        not r13d
        shr r13d, 31
        add r13d, r14d
        lea rdi, [rbp - 133]
        mov qword[rbp - 72], r8
        mov rsi, r8
        call _ZN8PositionC2ERKS_
        push 2
        pop rax
        sub eax, r15d
        mov dword[rbp - 100], eax
        push 4
        pop rax
        sub eax, r15d
        mov dword[rbp - 96], eax
        mov r8d, r14d
        mov rdi, r13
        mov dword[rbp - 48], 0
        push -1
        pop rax
        push 1
        pop r10
        push -4
        pop r13
        mov dword[rbp - 52], eax
        mov dword[rbp - 60], 0
        mov qword[rbp - 152], r15
        mov qword[rbp - 160], rdi
        mov qword[rbp - 184], r8
checkers_LBB32_12:
        cmp r10, rdi
        je checkers_LBB32_57
        cmp r10, r8
        jae checkers_LBB32_15
        movzx r9d, byte[r12 + r10 + 1]
        jmp checkers_LBB32_16
checkers_LBB32_15:
        mov r9d, ebx
        test ebx, ebx
        js checkers_LBB32_57
checkers_LBB32_16:
        mov eax, r9d
        cmp byte[rbp + rax - 133], 0
        jne checkers_LBB32_67
        mov qword[rbp - 192], rax
        mov r11, r10
        movzx edx, byte[r12 + r10]
        mov eax, edx
        shr eax, 2
        mov qword[rbp - 80], rdx
        and edx, 3
        mov ecx, eax
        and ecx, 1
        lea r10d, [rcx + 2*rdx]
        mov r15d, r10d
        xor r15d, 1
        mov r14d, r9d
        shr r14d, 2
        mov ecx, r9d
        and ecx, 3
        mov edx, r14d
        and edx, 1
        lea edx, [rdx + 2*rcx]
        mov ecx, edx
        xor ecx, 1
        mov edi, r15d
        sub edi, ecx
        mov esi, ecx
        mov qword[rbp - 88], r15
        sub esi, r15d
        cmovb esi, edi
        cmp edx, r10d
        je checkers_LBB32_56
        mov edi, eax
        sub edi, r14d
        mov edx, r14d
        sub edx, eax
        cmovb edx, edi
        cmp esi, edx
        jne checkers_LBB32_56
        mov edx, r14d
        mov rdi, rax
        mov dword[rbp - 64], r9d
        mov qword[rbp - 200], r11
        xor eax, eax
        cmp ecx, dword[rbp - 88]
        setbe al
        mov r14d, eax
        neg r14d
        or r14d, 1
        xor ecx, ecx
        cmp edx, edi
        setbe cl
        mov r8d, ecx
        neg r8d
        or r8d, 1
        cmp r14d, dword[rbp - 48]
        jne checkers_LBB32_21
        cmp r8d, dword[rbp - 60]
        je checkers_LBB32_62
checkers_LBB32_21:
        mov dword[rbp - 56], edx
        lea eax, [2*rax - 1]
        mov dword[rbp - 48], eax
        lea eax, [2*rcx - 1]
        mov dword[rbp - 60], eax
        mov rax, qword[rbp - 88]
        lea ecx, [r14 + rax]
        mov qword[rbp - 168], rdi
        add edi, r8d
        shl edi, 2
        mov qword[rbp - 176], r8
        lea r8d, [4*r8]
        push -1
        pop r15
        mov r11d, r15d
        push 1
        pop r9
checkers_LBB32_22:
        cmp r9d, esi
        jae checkers_LBB32_28
        mov eax, ecx
        cdq
        push 2
        pop r10
        idiv r10d
        add eax, edi
        movsxd rdx, eax
        movsx r10d, byte[rbp + rdx - 133]
        test r10d, r10d
        je checkers_LBB32_27
        test r11d, r11d
        jns checkers_LBB32_54
        cmp dword[rbp - 100], r10d
        sete r11b
        cmp dword[rbp - 96], r10d
        sete r10b
        or r10b, r11b
        cmp r10b, 1
        jne checkers_LBB32_55
        mov byte[rbp + rdx - 133], 0
        mov r15d, r9d
        mov r11d, eax
checkers_LBB32_27:
        inc r9d
        add ecx, r14d
        add edi, r8d
        jmp checkers_LBB32_22
checkers_LBB32_28:
        test r11d, r11d
        mov dword[rbp - 52], r11d
        js checkers_LBB32_31
        mov rax, qword[rbp - 80]
        mov r9b, byte[rbp + rax - 133]
        cmp esi, 2
        mov r10d, dword[rbp - 48]
        mov ecx, dword[rbp - 56]
        je checkers_LBB32_39
        cmp r9b, 3
        jge checkers_LBB32_39
        jmp checkers_LBB32_68
checkers_LBB32_31:
        cmp dword[rbp - 160], 2
        mov ecx, dword[rbp - 56]
        mov rdx, qword[rbp - 168]
        ja checkers_LBB32_69
        mov rax, qword[rbp - 80]
        mov r8b, byte[rbp + rax - 133]
        cmp r8b, 2
        jg checkers_LBB32_38
        cmp esi, 1
        jne checkers_LBB32_71
        mov rax, qword[rbp - 152]
        cmp al, 1
        je checkers_LBB32_37
        movzx eax, al
        test eax, eax
        jne checkers_LBB32_38
        cmp ecx, edx
        jae checkers_LBB32_38
        jmp checkers_LBB32_73
checkers_LBB32_37:
        cmp ecx, edx
        ja checkers_LBB32_73
checkers_LBB32_38:
        mov rdi, qword[rbp - 72]
        push -1
        pop rsi
        mov byte[rbp - 41], r8b
        call _ZNK8Position9AllCanEatEi
        mov r9b, byte[rbp - 41]
        mov ecx, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        test eax, eax
        jne checkers_LBB32_70
checkers_LBB32_39:
        test r15d, r15d
        js checkers_LBB32_43
        cmp r9b, 3
        jl checkers_LBB32_43
        movzx r8d, r9b
        lea rdi, [rbp - 133]
        mov esi, dword[rbp - 64]
        mov edx, r10d
        mov ecx, dword[rbp - 60]
        mov dword[rbp - 92], r8d
        mov byte[rbp - 41], r9b
        call _ZNK8Position6CanEatEiiii
        mov r9b, byte[rbp - 41]
        mov rdx, qword[rbp - 168]
        mov ecx, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        test eax, eax
        jne checkers_LBB32_43
        imul r14d, r15d
        add r14d, dword[rbp - 88]
        mov rsi, qword[rbp - 176]
        imul esi, r15d
        add esi, edx
        mov eax, r14d
        cdq
        push 2
        pop rcx
        idiv ecx
        lea esi, [rax + 4*rsi]
        mov r8d, dword[rbp - 92]
        add r8d, 2
        lea rdi, [rbp - 133]
        mov edx, r10d
        mov ecx, dword[rbp - 60]
        call _ZNK8Position6CanEatEiiii
        mov r9b, byte[rbp - 41]
        mov ecx, dword[rbp - 56]
        test eax, eax
        jne checkers_LBB32_72
checkers_LBB32_43:
        mov r15, qword[rbp - 152]
        test r15b, r15b
        mov rdi, qword[rbp - 160]
        mov r8, qword[rbp - 184]
        mov r10, qword[rbp - 200]
        mov esi, dword[rbp - 64]
        mov rdx, qword[rbp - 80]
        jne checkers_LBB32_45
        mov al, 3
        cmp ecx, 7
        je checkers_LBB32_47
checkers_LBB32_45:
        cmp r15b, 1
        jne checkers_LBB32_48
        mov al, 4
        cmp esi, 3
        ja checkers_LBB32_48
checkers_LBB32_47:
        mov ecx, edx
        mov byte[rbp + rcx - 133], al
        mov r9d, eax
checkers_LBB32_48:
        cmp esi, edx
        je checkers_LBB32_50
        mov rax, qword[rbp - 192]
        mov byte[rbp + rax - 133], r9b
        mov byte[rbp + rdx - 133], 0
checkers_LBB32_50:
        inc r10
        jmp checkers_LBB32_12
checkers_LBB32_51:
        push 32
        jmp checkers_LBB32_2
checkers_LBB32_52:
        push -3
        jmp checkers_LBB32_2
checkers_LBB32_53:
        push -2
        jmp checkers_LBB32_2
checkers_LBB32_54:
        push -12
        jmp checkers_LBB32_2
checkers_LBB32_55:
        push -11
        jmp checkers_LBB32_2
checkers_LBB32_56:
        push -10
        jmp checkers_LBB32_2
checkers_LBB32_57:
        cmp edi, 2
        jb checkers_LBB32_63
        mov edx, dword[rbp - 52]
        test edx, edx
        mov r14, qword[rbp - 144]
        js checkers_LBB32_64
        lea rdi, [rbp - 133]
        push -1
        pop r8
        mov edx, dword[rbp - 48]
        mov ecx, dword[rbp - 60]
        call _ZNK8Position6CanEatEiiii
        mov edx, dword[rbp - 52]
        test eax, eax
        mov r15, qword[rbp - 72]
        jne checkers_LBB32_61
        cmp dword[r14], 1
        je checkers_LBB32_65
checkers_LBB32_61:
        xor ecx, ecx
        test eax, eax
        sete cl
        lea eax, [rcx + 4*rcx]
        add eax, -5
        jmp checkers_LBB32_66
checkers_LBB32_62:
        push -15
        jmp checkers_LBB32_2
checkers_LBB32_63:
        push -1
        pop rax
        mov r14, qword[rbp - 144]
        mov edx, dword[rbp - 52]
        jmp checkers_LBB32_66
checkers_LBB32_64:
        xor eax, eax
        cmp dword[r14], 1
        mov r15, qword[rbp - 72]
        jne checkers_LBB32_66
checkers_LBB32_65:
        lea rsi, [rbp - 133]
        mov rdi, r15
        call _ZN8PositionaSERKS_
        mov edx, dword[rbp - 52]
        cmp byte[r15 + 32], 0
        sete byte[r15 + 32]
        xor eax, eax
checkers_LBB32_66:
        mov dword[r14], eax
        or ebx, edx
        push 32
        pop r13
        cmovns r13d, edx
        jmp checkers_LBB32_67
checkers_LBB32_68:
        push -13
        jmp checkers_LBB32_2
checkers_LBB32_69:
        push -5
        jmp checkers_LBB32_2
checkers_LBB32_70:
        push -6
        jmp checkers_LBB32_2
checkers_LBB32_71:
        push -9
        jmp checkers_LBB32_2
checkers_LBB32_72:
        push -14
        jmp checkers_LBB32_2
checkers_LBB32_73:
        push -8
        jmp checkers_LBB32_2
        align 2, 0x90
_ZNK8Position10AllCanMoveEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        test esi, esi
        movsx r12d, byte[rdi + 32]
        cmovns r12d, esi
        lea r13d, [r12 + 1]
        add r12d, 3
        xor r14d, r14d
        xor r15d, r15d
checkers_LBB33_1:
        cmp r15, 32
        je checkers_LBB33_6
        movsx eax, byte[rbx + r15]
        cmp r13d, eax
        je checkers_LBB33_4
        cmp r12d, eax
        jne checkers_LBB33_7
checkers_LBB33_4:
        mov rdi, rbx
        mov esi, r15d
        call _ZNK8Position7CanMoveEi
        test eax, eax
        jne checkers_LBB33_5
checkers_LBB33_7:
        inc r15
        jmp checkers_LBB33_1
checkers_LBB33_5:
        push 1
        pop rax
        mov r14d, eax
checkers_LBB33_6:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8Position7ReverseEv:
        push rbp
        mov rbp, rsp
        push 31
        pop rax
        push 3
        pop rcx
        mov rdx, rdi
checkers_LBB34_1:
        cmp rax, 15
        je checkers_LBB34_15
        movzx r9d, byte[rdx]
        mov r8b, 2
        mov sil, 2
        cmp r9d, 1
        je checkers_LBB34_8
        cmp r9d, 3
        je checkers_LBB34_6
        cmp r9d, 2
        jne checkers_LBB34_7
        mov sil, 1
        jmp checkers_LBB34_8
checkers_LBB34_6:
        mov sil, 4
        jmp checkers_LBB34_8
checkers_LBB34_7:
        cmp r9b, 4
        movzx esi, r9b
        cmove esi, ecx
checkers_LBB34_8:
        movzx r9d, byte[rdi + rax]
        cmp r9d, 1
        je checkers_LBB34_14
        cmp r9d, 3
        je checkers_LBB34_12
        cmp r9d, 2
        jne checkers_LBB34_13
        mov r8b, 1
        jmp checkers_LBB34_14
checkers_LBB34_12:
        mov r8b, 4
        jmp checkers_LBB34_14
checkers_LBB34_13:
        cmp r9d, 4
        cmove r9d, ecx
        mov r8d, r9d
checkers_LBB34_14:
        mov byte[rdx], r8b
        mov byte[rdi + rax], sil
        dec rax
        inc rdx
        jmp checkers_LBB34_1
checkers_LBB34_15:
        cmp byte[rdi + 32], 0
        sete byte[rdi + 32]
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite5ClearEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi]
        test rdi, rdi
        je checkers_LBB35_4
        mov eax, dword[rdi]
        test eax, eax
        jle checkers_LBB35_3
        dec eax
        mov dword[rdi], eax
        jmp checkers_LBB35_4
checkers_LBB35_3:
        call _ZdlPv
checkers_LBB35_4:
        and qword[rbx], 0
        and qword[rbx + 16], 0
        mov rdi, qword[rbx + 8]
        test rdi, rdi
        je checkers_LBB35_8
        mov eax, dword[rdi]
        test eax, eax
        jle checkers_LBB35_7
        dec eax
        mov dword[rdi], eax
        jmp checkers_LBB35_8
checkers_LBB35_7:
        call _ZdlPv
checkers_LBB35_8:
        and qword[rbx + 8], 0
        and qword[rbx + 24], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite5SplitEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi]
        test rax, rax
        je checkers_LBB36_3
        mov ecx, dword[rax]
        test ecx, ecx
        jle checkers_LBB36_3
        dec ecx
        mov dword[rax], ecx
        mov r14, qword[rbx]
        movsxd rdi, dword[rbx + 20]
        mov dword[rbx + 16], edi
        call _ZL8allocatem
        mov r15, rax
        mov qword[rbx], rax
        movsxd rdx, dword[rbx + 20]
        mov rdi, rax
        mov rsi, r14
        call memcpy
        and dword[r15], 0
checkers_LBB36_3:
        mov rax, qword[rbx + 8]
        test rax, rax
        je checkers_LBB36_6
        mov ecx, dword[rax]
        test ecx, ecx
        jle checkers_LBB36_6
        dec ecx
        mov dword[rax], ecx
        mov r14, qword[rbx + 8]
        movsxd rax, dword[rbx + 28]
        lea rcx, [4*rax]
        test rax, rax
        mov dword[rbx + 24], eax
        push -1
        pop rdi
        cmovns rdi, rcx
        call _ZL8allocatem
        mov r15, rax
        mov qword[rbx + 8], rax
        movsxd rdx, dword[rbx + 28]
        shl rdx, 2
        mov rdi, rax
        mov rsi, r14
        call memcpy
        and dword[r15], 0
checkers_LBB36_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite10SplitClearEv:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        test rax, rax
        je checkers_LBB37_3
        mov ecx, dword[rax]
        test ecx, ecx
        jle checkers_LBB37_3
        dec ecx
        mov dword[rax], ecx
        and qword[rdi], 0
        and qword[rdi + 16], 0
checkers_LBB37_3:
        mov rax, qword[rdi + 8]
        test rax, rax
        je checkers_LBB37_6
        mov ecx, dword[rax]
        test ecx, ecx
        jle checkers_LBB37_6
        dec ecx
        mov dword[rax], ecx
        and qword[rdi + 8], 0
        and qword[rdi + 24], 0
checkers_LBB37_6:
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWriteaSERKS_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp rsi, rdi
        je checkers_LBB38_6
        mov r14, rsi
        mov rdi, rbx
        call _ZN9PlayWrite5ClearEv
        mov rax, qword[r14]
        mov qword[rbx], rax
        test rax, rax
        je checkers_LBB38_3
        inc dword[rax]
checkers_LBB38_3:
        mov eax, dword[r14 + 20]
        mov dword[rbx + 20], eax
        mov eax, dword[r14 + 16]
        mov dword[rbx + 16], eax
        mov rax, qword[r14 + 8]
        mov qword[rbx + 8], rax
        test rax, rax
        je checkers_LBB38_5
        inc dword[rax]
checkers_LBB38_5:
        mov eax, dword[r14 + 28]
        mov dword[rbx + 28], eax
        mov eax, dword[r14 + 24]
        mov dword[rbx + 24], eax
checkers_LBB38_6:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite7IncPlayEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        movsxd r14, dword[rdi + 16]
        cmp r14d, esi
        jge checkers_LBB39_6
        mov r15, rdi
        mov rbx, qword[rdi]
        lea eax, [2*rsi + 10]
        mov dword[rdi + 16], eax
        movsxd rdi, eax
        call _ZL8allocatem
        mov r12, rax
        mov qword[r15], rax
        test r14d, r14d
        je checkers_LBB39_3
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r14
        call memcpy
checkers_LBB39_3:
        and dword[r12], 0
        test rbx, rbx
        je checkers_LBB39_6
        mov eax, dword[rbx]
        test eax, eax
        jle checkers_LBB39_7
        dec eax
        mov dword[rbx], eax
checkers_LBB39_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB39_7:
        mov rdi, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZdlPv
        align 2, 0x90
_ZN9PlayWrite8IncStartEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        movsxd r14, dword[rdi + 24]
        cmp r14d, esi
        jge checkers_LBB40_6
        mov r15, rdi
        mov rbx, qword[rdi + 8]
        lea eax, [rsi + rsi]
        lea ecx, [2*rsi + 10]
        mov dword[rdi + 24], ecx
        cdqe
        cmp esi, -5
        lea rax, [4*rax + 40]
        push -1
        pop rdi
        cmovge rdi, rax
        call _ZL8allocatem
        mov r12, rax
        mov qword[r15 + 8], rax
        test r14d, r14d
        je checkers_LBB40_3
        shl r14, 2
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r14
        call memcpy
checkers_LBB40_3:
        and dword[r12], 0
        test rbx, rbx
        je checkers_LBB40_6
        mov eax, dword[rbx]
        test eax, eax
        jle checkers_LBB40_7
        dec eax
        mov dword[rbx], eax
checkers_LBB40_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB40_7:
        mov rdi, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZdlPv
        align 2, 0x90
_ZN9PlayWrite3AddEPKhRK8Position:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        call _ZN9PlayWrite5SplitEv
        mov rdi, r15
        xor esi, esi
        call _ZN8Position8GetLenMvEPKhi
        mov r12d, eax
        cmp dword[rbx + 28], 0
        jg checkers_LBB41_2
        mov dword[rbx + 28], 1
checkers_LBB41_2:
        cmp dword[rbx + 20], 3
        ja checkers_LBB41_4
        mov dword[rbx + 20], 4
checkers_LBB41_4:
        mov rdi, rbx
        call _ZN9PlayWrite8AddStartEv
        mov eax, dword[rbx + 20]
        lea esi, [r12 + rax]
        add esi, 11
        mov rdi, rbx
        call _ZN9PlayWrite7IncPlayEi
        movsxd rsi, dword[rbx + 20]
        add rsi, qword[rbx]
        mov rdi, r15
        xor edx, edx
        call _ZN8Position7WriteMvEPKhPci
        movsxd rax, dword[rbx + 20]
        movsxd rsi, r12d
        add rsi, rax
        mov dword[rbx + 20], esi
        add rsi, qword[rbx]
        mov rdi, r14
        xor edx, edx
        call _ZNK8Position5WriteEPci
        add dword[rbx + 20], 11
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite8AddStartEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZN9PlayWrite8IncStartEv
        mov eax, dword[rbx + 20]
        mov rcx, qword[rbx + 8]
        movsxd rdx, dword[rbx + 28]
        lea esi, [rdx + 1]
        mov dword[rbx + 28], esi
        mov dword[rcx + 4*rdx], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite3AddEPKh:
        cmp dword[rdi + 28], 2
        jge checkers_LBB43_2
        push 1
        pop rax
        ret
checkers_LBB43_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 61]
        mov rdi, r15
        call _ZN8Position4InitEv
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        call _ZNK9PlayWrite7GetPosLER8Positioni
        lea rcx, [rbp - 28]
        mov dword[rcx], 1
        push -1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call _ZN8Position5AMoveEPKhiRi
        test eax, eax
        js checkers_LBB43_5
        mov eax, dword[rbp - 28]
        test eax, eax
        jne checkers_LBB43_5
        lea rdx, [rbp - 61]
        mov rdi, r14
        mov rsi, rbx
        call _ZN9PlayWrite3AddEPKhRK8Position
        xor eax, eax
checkers_LBB43_5:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK9PlayWrite7GetPosLER8Positioni:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 28]
        sub eax, edx
        add eax, -2
        mov edx, eax
        pop rbp
        jmp _ZNK9PlayWrite6GetPosER8Positioni
        align 2, 0x90
_ZNK9PlayWrite7GetMoveEPhi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rsi, qword[rdi]
        test rsi, rsi
        je checkers_LBB45_4
        mov rax, qword[rdi + 8]
        test rax, rax
        je checkers_LBB45_4
        test edx, edx
        js checkers_LBB45_4
        inc edx
        cmp edx, dword[rdi + 28]
        jge checkers_LBB45_4
        mov ecx, edx
        movsxd rax, dword[rax + 4*rcx]
        add rsi, rax
        mov rdi, rbx
        xor edx, edx
        call _ZN8Position6ReadMvEPhPKci
        mov rdi, rbx
        xor esi, esi
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN8Position8GetLenMvEPKhi
checkers_LBB45_4:
        push -1
        pop rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZNK9PlayWrite6GetPosER8Positioni:
        mov rcx, qword[rdi]
        push -1
        pop rax
        test rcx, rcx
        je checkers_LBB46_5
        mov r8, qword[rdi + 8]
        test r8, r8
        je checkers_LBB46_5
        test edx, edx
        js checkers_LBB46_5
        inc edx
        cmp edx, dword[rdi + 28]
        jge checkers_LBB46_5
        push rbp
        mov rbp, rsp
        mov eax, edx
        movsxd rax, dword[r8 + 4*rax]
        lea rdx, [rcx + rax]
        movzx eax, byte[rcx + rax]
        add rax, rdx
        mov rdi, rsi
        mov rsi, rax
        xor edx, edx
        call _ZN8Position4ReadEPKci
        push 11
        pop rax
        pop rbp
checkers_LBB46_5:
        ret
        align 2, 0x90
_ZNK9PlayWrite6GetPMvERNS_3PMvEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov rsi, qword[rdi]
        push -1
        pop rax
        test rsi, rsi
        je checkers_LBB47_5
        mov r14, rdi
        mov rcx, qword[rdi + 8]
        test rcx, rcx
        je checkers_LBB47_5
        test edx, edx
        js checkers_LBB47_5
        inc edx
        cmp edx, dword[r14 + 28]
        jge checkers_LBB47_5
        lea rdi, [rbx + 33]
        mov r15d, edx
        movsxd rax, dword[rcx + 4*r15]
        add rsi, rax
        xor edx, edx
        call _ZN8Position6ReadMvEPhPKci
        movzx r12d, byte[rbx + 33]
        mov rax, qword[r14 + 8]
        movsxd rax, dword[rax + 4*r15]
        add rax, qword[r14]
        lea rsi, [r12 + rax]
        inc rsi
        mov rdi, rbx
        xor edx, edx
        call _ZN8Position4ReadEPKci
        lea eax, [r12 + 12]
checkers_LBB47_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite9ClearFromEi:
        xor eax, eax
        cmp qword[rdi], 0
        je checkers_LBB48_6
        mov rcx, qword[rdi + 8]
        test rcx, rcx
        je checkers_LBB48_6
        lea edx, [rsi + 1]
        cmp edx, dword[rdi + 28]
        jge checkers_LBB48_6
        test esi, esi
        jle checkers_LBB48_4
        mov eax, edx
        mov eax, dword[rcx + 4*rax]
        mov dword[rdi + 20], eax
        mov dword[rdi + 28], edx
        push 1
        pop rax
checkers_LBB48_6:
        ret
checkers_LBB48_4:
        push rbp
        mov rbp, rsp
        call _ZN9PlayWrite5ClearEv
        push 2
        pop rax
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite6IsDrawEi:
        test esi, esi
        js checkers_LBB49_1
        mov r8d, dword[rdi + 28]
        cmp esi, r8d
        jge checkers_LBB49_4
        inc esi
        mov r8d, esi
        jmp checkers_LBB49_4
checkers_LBB49_1:
        mov r8d, dword[rdi + 28]
checkers_LBB49_4:
        mov rcx, qword[rdi + 8]
        test rcx, rcx
        sete dl
        cmp r8d, 4
        setl sil
        xor eax, eax
        or sil, dl
        jne checkers_LBB49_17
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rdx, qword[rdi]
        mov esi, r8d
        push 1
        pop r8
        push 1
        pop rdi
        xor eax, eax
        mov r9, r8
checkers_LBB49_6:
        cmp r9, rsi
        je checkers_LBB49_16
        movsxd r10, dword[rcx + 4*r9]
        lea r11, [rdx + r10]
        movzx r10d, byte[rdx + r10]
        add r10, r11
        mov rbx, r8
        mov r11d, edi
checkers_LBB49_8:
        cmp rbx, r9
        je checkers_LBB49_14
        movsxd r14, dword[rcx + 4*rbx]
        lea r15, [rdx + r14]
        movzx r14d, byte[rdx + r14]
        add r14, r15
        xor r15d, r15d
checkers_LBB49_10:
        cmp r15, 11
        je checkers_LBB49_11
        mov r12b, byte[r10 + r15]
        cmp r12b, byte[r14 + r15]
        lea r15, [r15 + 1]
        je checkers_LBB49_10
        jmp checkers_LBB49_13
checkers_LBB49_11:
        inc r11d
checkers_LBB49_13:
        inc rbx
        jmp checkers_LBB49_8
checkers_LBB49_14:
        inc r9
        cmp r11d, 3
        jl checkers_LBB49_6
        mov eax, edi
checkers_LBB49_16:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
checkers_LBB49_17:
        ret
        align 2, 0x90
_ZN9TChPlayer4MoveER8PositionPc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        lea r12, [rbp - 105]
        mov rdi, r12
        call _ZN8Position4InitEv
        mov rdi, r12
        mov rsi, r14
        call _ZN8PositionaSERKS_
        lea rdi, [rbp - 72]
        push 32
        pop r13
        mov rsi, rbx
        mov rdx, r13
        call memcpy
        mov rax, qword[r15]
        mov rdi, r15
        mov rsi, r12
        call qword[rax + 8]
        mov r15d, eax
        mov rdi, r14
        mov rsi, r12
        call _ZN8PositionaSERKS_
        mov rdi, rbx
        lea rsi, [rbp - 72]
        mov rdx, r13
        call memcpy
        mov eax, r15d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK8THistory5StartERK8Position:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
        align 2, 0x90
_ZNK8THistory4MoveERK8PositionPKhi:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
        align 2, 0x90
_ZNK8THistory4PlayERK9PlayWrite:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        xor r14d, r14d
        cmp dword[rsi + 28], 2
        jl checkers_LBB53_7
        mov rbx, rsi
        lea r15, [rbp - 73]
        mov rdi, r15
        call _ZN8Position4InitEv
        xor r14d, r14d
        mov rdi, rbx
        mov rsi, r15
        xor edx, edx
        call _ZNK9PlayWrite6GetPosER8Positioni
        test eax, eax
        js checkers_LBB53_7
        push 1
        pop rax
        lea r12, [rbp - 112]
        mov r13d, eax
checkers_LBB53_3:
        mov eax, dword[rbx + 28]
        dec eax
        cmp r13d, eax
        jge checkers_LBB53_4
        dec r13d
        mov rdi, rbx
        mov rsi, r15
        mov edx, r13d
        call _ZNK9PlayWrite6GetPosER8Positioni
        xor r14d, r14d
        test eax, eax
        js checkers_LBB53_7
        lea edx, [r13 + 1]
        mov rdi, rbx
        mov rsi, r12
        call _ZNK9PlayWrite7GetMoveEPhi
        add r13d, 2
        test eax, eax
        jns checkers_LBB53_3
        jmp checkers_LBB53_7
checkers_LBB53_4:
        push 1
        pop r14
checkers_LBB53_7:
        mov eax, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8THistory4TStraSEPKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        mov rdi, qword[rdi]
        test rdi, rdi
        je checkers_LBB54_2
        call _ZdlPv
checkers_LBB54_2:
        test r14, r14
        je checkers_LBB54_4
        mov rdi, r14
        call strlen
        lea rdi, [rax + 1]
        call _ZL8allocatem
        mov qword[rbx], rax
        mov rdi, rax
        mov rsi, r14
        call strcpy
        jmp checkers_LBB54_5
checkers_LBB54_4:
        and qword[rbx], 0
checkers_LBB54_5:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN8THistory4TStr6ExtendEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rdi
        test esi, esi
        jle checkers_LBB55_7
        mov r14d, esi
        mov rbx, qword[r15]
        lea edi, [r14 + 1]
        call _ZL8allocatem
        mov qword[r15], rax
        test rbx, rbx
        je checkers_LBB55_6
        mov ecx, r14d
        xor edx, edx
        mov rsi, rbx
checkers_LBB55_3:
        cmp rcx, rdx
        je checkers_LBB55_5
        mov dil, byte[rsi]
        cmp dil, 1
        sbb rsi, -1
        mov byte[rax + rdx], dil
        inc rdx
        jmp checkers_LBB55_3
checkers_LBB55_5:
        mov byte[rax + rcx], 0
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZdlPv
checkers_LBB55_7:
        mov rdi, r15
        xor esi, esi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN8THistory4TStraSEPKc
checkers_LBB55_6:
        mov byte[rax], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8THistory5THash4initEi:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        mov dword[rdi], esi
        push -1
        pop rax
        shl eax, cl
        not eax
        mov ecx, dword[_ZL4seed]
        xor edx, edx
        mov esi, 32767
        push 1
        pop r8
checkers_LBB56_1:
        cmp rdx, 16
        je checkers_LBB56_2
        imul ecx, ecx, 1103515245
        add ecx, 12345
        mov r9d, ecx
        shr r9d, 16
        and r9d, esi
        cmp r9d, esi
        lea r9d, [r9 + r9 + 1]
        cmove r9d, r8d
        and r9d, eax
        mov dword[rdi + 4*rdx + 4], r9d
        inc rdx
        jmp checkers_LBB56_1
checkers_LBB56_2:
        mov dword[_ZL4seed], ecx
        pop rbp
        ret
_Z6randomi:
        push rbp
        mov rbp, rsp
        imul eax, dword[_ZL4seed], 1103515245
        add eax, 12345
        mov dword[_ZL4seed], eax
        shr eax, 16
        and eax, 32767
        movsxd rcx, edi
        xor edx, edx
        div rcx
        mov rax, rdx
        pop rbp
        ret
        align 2, 0x90
_ZNK8THistory5THashclERKNS_4TStrE:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rsi]
        xor edx, edx
        xor eax, eax
checkers_LBB58_1:
        movsx esi, byte[rcx]
        test esi, esi
        je checkers_LBB58_3
        mov r8d, edx
        imul esi, dword[rdi + 4*r8 + 4]
        inc rcx
        add eax, esi
        inc edx
        and edx, 15
        jmp checkers_LBB58_1
checkers_LBB58_3:
        mov cl, byte[rdi]
        push -1
        pop rdx
        shl edx, cl
        not edx
        and eax, edx
        pop rbp
        ret
        align 2, 0x90
_ZNK16TProjectivePoint4rpntEv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        mov rdi, rsi
        call _ZNK16TProjectivePoint8IsFiniteEv
        xorpd xmm0, xmm0
        test eax, eax
        je checkers_LBB59_2
        movupd xmm0, dqword[r14]
        movsd xmm1, qword[r14 + 16]
        unpcklpd xmm1, xmm1
        divpd xmm0, xmm1
checkers_LBB59_2:
        movupd dqword[rbx], xmm0
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
checkers_LCPI60_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
checkers_LCPI60_1:
        dq 0x3d719799812dea11
checkers_LCPI60_2:
        dq 0x40c3880000000000
        align 2, 0x90
_ZNK16TProjectivePoint8IsFiniteEv:
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[rdi + 16]
        andpd xmm0, dqword[checkers_LCPI60_0]
        xor eax, eax
        ucomisd xmm0, qword[checkers_LCPI60_1]
        jbe checkers_LBB60_3
        movsd xmm1, qword[rdi]
        andpd xmm1, dqword[checkers_LCPI60_0]
        mulsd xmm0, qword[checkers_LCPI60_2]
        ucomisd xmm0, xmm1
        jbe checkers_LBB60_3
        movsd xmm1, qword[rdi + 8]
        andpd xmm1, dqword[checkers_LCPI60_0]
        xor eax, eax
        ucomisd xmm0, xmm1
        seta al
checkers_LBB60_3:
        pop rbp
        ret
        align 2, 0x90
_ZN16TProjectivePointaSERKS_:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movsd xmm0, qword[rsi]
        movsd qword[rdi], xmm0
        movsd xmm0, qword[rsi + 8]
        movsd qword[rdi + 8], xmm0
        movsd xmm0, qword[rsi + 16]
        movsd qword[rdi + 16], xmm0
        pop rbp
        ret
        align 2, 0x90
_ZNK14TProjectiveMapclERK16TProjectivePoint:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movsd xmm2, qword[rdx]
        movsd xmm0, qword[rdx + 8]
        movsd xmm1, qword[rdx + 16]
        movsd xmm3, qword[rsi + 16]
        mulsd xmm3, xmm2
        movsd xmm4, qword[rsi + 40]
        mulsd xmm4, xmm0
        addsd xmm4, xmm3
        movsd xmm3, qword[rsi + 64]
        mulsd xmm3, xmm1
        addsd xmm3, xmm4
        unpcklpd xmm2, xmm2
        movupd xmm4, dqword[rsi]
        mulpd xmm4, xmm2
        movupd xmm2, dqword[rsi + 24]
        movupd xmm5, dqword[rsi + 48]
        unpcklpd xmm0, xmm0
        mulpd xmm0, xmm2
        addpd xmm0, xmm4
        unpcklpd xmm1, xmm1
        mulpd xmm1, xmm5
        addpd xmm1, xmm0
        movupd dqword[rdi], xmm1
        movsd qword[rdi + 16], xmm3
        pop rbp
        ret
_ZmlRK14TProjectiveMapS1_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        lea rdi, [rbp - 64]
        call _ZNK14TProjectiveMapclERK16TProjectivePoint
        lea rdx, [r14 + 24]
        lea r13, [rbp - 128]
        mov rdi, r13
        mov rsi, r15
        call _ZNK14TProjectiveMapclERK16TProjectivePoint
        add r14, 48
        lea r12, [rbp - 96]
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        call _ZNK14TProjectiveMapclERK16TProjectivePoint
        lea rax, [rbp - 64]
        movaps xmm0, dqword[rax]
        movups dqword[rbx], xmm0
        movsd xmm0, qword[rax + 16]
        movsd qword[rbx + 16], xmm0
        movaps xmm0, dqword[r13]
        movups dqword[rbx + 24], xmm0
        movsd xmm0, qword[r13 + 16]
        movsd qword[rbx + 40], xmm0
        movaps xmm0, dqword[r12]
        movups dqword[rbx + 48], xmm0
        movsd xmm0, qword[r12 + 16]
        movsd qword[rbx + 64], xmm0
        mov rax, rbx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN14TProjectiveMapmLERKS_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14, rsi
        mov rbx, rdi
        lea r15, [rbp - 128]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call _ZNK14TProjectiveMapclERK16TProjectivePoint
        lea rdx, [r14 + 24]
        lea r12, [rbp - 96]
        mov rdi, r12
        mov rsi, rbx
        call _ZNK14TProjectiveMapclERK16TProjectivePoint
        add r14, 48
        lea r13, [rbp - 64]
        mov rdi, r13
        mov rsi, rbx
        mov rdx, r14
        call _ZNK14TProjectiveMapclERK16TProjectivePoint
        movaps xmm0, dqword[r15]
        movups dqword[rbx], xmm0
        movsd xmm0, qword[r15 + 16]
        movsd qword[rbx + 16], xmm0
        movaps xmm0, dqword[r12]
        movups dqword[rbx + 24], xmm0
        movsd xmm0, qword[r12 + 16]
        movsd qword[rbx + 40], xmm0
        movaps xmm0, dqword[r13]
        movups dqword[rbx + 48], xmm0
        movsd xmm0, qword[r13 + 16]
        movsd qword[rbx + 64], xmm0
        mov rax, rbx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK14TProjectiveMap8ReversedEv:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movsd xmm1, qword[rsi]
        movupd xmm0, dqword[rsi + 56]
        movupd xmm2, dqword[rsi + 32]
        movupd xmm6, dqword[rsi + 8]
        movapd xmm3, xmm0
        shufpd xmm3, xmm0, 1
        movapd xmm4, xmm6
        movsd xmm4, xmm2
        mulpd xmm4, xmm3
        movapd xmm3, xmm2
        shufpd xmm3, xmm6, 1
        mulpd xmm3, xmm0
        subpd xmm4, xmm3
        movapd xmm3, xmm2
        mulsd xmm3, xmm1
        movupd dqword[rdi], xmm4
        movupd xmm5, dqword[rsi + 16]
        movupd xmm4, dqword[rsi + 40]
        movapd xmm7, xmm0
        movsd xmm7, xmm2
        movapd xmm8, xmm5
        unpckhpd xmm8, xmm5
        mulsd xmm8, xmm6
        movapd xmm9, xmm0
        unpcklpd xmm2, xmm0
        unpcklpd xmm0, xmm6
        unpcklpd xmm6, xmm4
        mulpd xmm6, xmm4
        mulpd xmm7, xmm5
        subpd xmm6, xmm7
        subsd xmm3, xmm8
        movupd dqword[rdi + 16], xmm6
        shufpd xmm9, xmm5, 1
        movapd xmm6, xmm5
        movsd xmm6, xmm1
        mulpd xmm6, xmm9
        movapd xmm7, xmm5
        unpcklpd xmm7, xmm1
        movapd xmm8, xmm4
        shufpd xmm8, xmm4, 1
        mulpd xmm8, xmm7
        subpd xmm6, xmm8
        movupd dqword[rdi + 32], xmm6
        unpckhpd xmm5, xmm4
        shufpd xmm4, xmm1, 1
        mulpd xmm4, xmm2
        mulpd xmm0, xmm5
        subpd xmm0, xmm4
        movupd dqword[rdi + 48], xmm0
        movsd qword[rdi + 64], xmm3
        pop rbp
        ret
        align 2, 0x90
_ZNK14TProjectiveMap8ReversedERK16TProjectivePoint:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movsd xmm0, qword[rsi + 32]
        movsd xmm3, qword[rdx + 16]
        movupd xmm6, dqword[rsi + 48]
        movupd xmm1, dqword[rsi + 40]
        movupd xmm2, dqword[rsi + 16]
        movapd xmm7, xmm1
        unpcklpd xmm7, xmm2
        mulpd xmm7, xmm6
        movsd xmm5, qword[rsi + 64]
        unpcklpd xmm5, xmm5
        movupd xmm4, dqword[rsi]
        movapd xmm9, xmm5
        movapd xmm11, xmm0
        unpcklpd xmm11, xmm4
        mulpd xmm5, xmm11
        movapd xmm12, xmm6
        mulpd xmm11, xmm6
        movapd xmm13, xmm6
        shufpd xmm13, xmm6, 1
        movupd xmm6, dqword[rdx]
        movapd xmm14, xmm6
        shufpd xmm14, xmm6, 1
        movsd xmm10, qword[rsi + 24]
        movapd xmm8, xmm2
        unpckhpd xmm8, xmm4
        mulpd xmm9, xmm8
        subpd xmm7, xmm9
        movsd xmm9, qword[rsi + 8]
        mulpd xmm7, xmm14
        shufpd xmm12, xmm2, 1
        mulpd xmm12, xmm1
        subpd xmm5, xmm12
        mulpd xmm5, xmm6
        addpd xmm5, xmm7
        mulpd xmm8, xmm13
        subpd xmm8, xmm11
        movapd xmm7, xmm0
        mulsd xmm7, xmm2
        mulsd xmm2, xmm10
        mulsd xmm0, xmm4
        mulsd xmm10, xmm9
        subsd xmm0, xmm10
        mulsd xmm0, xmm3
        unpcklpd xmm3, xmm3
        mulpd xmm3, xmm8
        addpd xmm3, xmm5
        movapd xmm5, xmm1
        mulsd xmm5, xmm9
        subsd xmm5, xmm7
        mulsd xmm5, xmm6
        mulsd xmm1, xmm4
        subsd xmm2, xmm1
        unpckhpd xmm6, xmm6
        mulsd xmm6, xmm2
        addsd xmm6, xmm5
        addsd xmm0, xmm6
        movupd dqword[rdi], xmm3
        movsd qword[rdi + 16], xmm0
        pop rbp
        ret
        align 2, 0x90
_ZN14TProjectiveMap4Set4ERK16TProjectivePointS2_S2_S2_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov rbx, rdi
        movsd xmm0, qword[rsi]
        movsd qword[rdi], xmm0
        movsd xmm0, qword[rsi + 8]
        movsd qword[rdi + 8], xmm0
        movsd xmm0, qword[rsi + 16]
        movsd qword[rdi + 16], xmm0
        lea r14, [rdi + 24]
        movsd xmm0, qword[rdx]
        movsd qword[rdi + 24], xmm0
        movsd xmm0, qword[rdx + 8]
        movsd qword[rdi + 32], xmm0
        movsd xmm0, qword[rdx + 16]
        movsd qword[rdi + 40], xmm0
        lea r15, [rdi + 48]
        movsd xmm0, qword[rcx]
        movsd qword[rdi + 48], xmm0
        movsd xmm0, qword[rcx + 8]
        movsd qword[rdi + 56], xmm0
        movsd xmm0, qword[rcx + 16]
        movsd qword[rdi + 64], xmm0
        lea r12, [rbp - 56]
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r8
        call _ZNK14TProjectiveMap8ReversedERK16TProjectivePoint
        movsd xmm0, qword[r12]
        mov rdi, rbx
        call _ZN16TProjectivePointmLEd
        movsd xmm0, qword[r12 + 8]
        mov rdi, r14
        call _ZN16TProjectivePointmLEd
        movsd xmm0, qword[r12 + 16]
        mov rdi, r15
        call _ZN16TProjectivePointmLEd
        mov rax, rbx
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN16TProjectivePointmLEd:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        movupd xmm1, dqword[rdi]
        movapd xmm2, xmm0
        unpcklpd xmm2, xmm0
        mulpd xmm2, xmm1
        movupd dqword[rdi], xmm2
        mulsd xmm0, qword[rdi + 16]
        movsd qword[rdi + 16], xmm0
        pop rbp
        ret
        align 8
checkers_LCPI69_0:
        dq 0x400921fb54442d18
checkers_LCPI69_1:
        dq 0x4028000000000000
        align 8
checkers_LCPI69_2:
        dq 0x3fe999999999999a
        dq 0x3ff3333333333333
_Z13InitBoardDatav:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        xor ebx, ebx
        lea r14, [r_circle_pnt]
checkers_LBB69_1:
        cmp rbx, 24
        je checkers_LBB69_3
        cvtsi2sd xmm0, ebx
        mulsd xmm0, qword[checkers_LCPI69_0]
        divsd xmm0, qword[checkers_LCPI69_1]
        movsd qword[rbp - 40], xmm0
        call cos
        movsd qword[r14 + 8*rbx], xmm0
        movsd xmm0, qword[rbp - 40]
        call sin
        movsd qword[r14 + 8*rbx + 8], xmm0
        add rbx, 2
        jmp checkers_LBB69_1
checkers_LBB69_3:
        movapd xmm0, dqword[r_circle_pnt]
        movapd dqword[r_circle_pnt+192], xmm0
        xor ebx, ebx
        lea r14, [checkers_LCPI69_2]
        lea r15, [r_star_pnt]
        xor r12d, r12d
checkers_LBB69_4:
        cmp r12, 12
        je checkers_LBB69_6
        cvtsi2sd xmm0, ebx
        mulsd xmm0, qword[checkers_LCPI69_0]
        divsd xmm0, qword[checkers_LCPI69_1]
        movsd qword[rbp - 48], xmm0
        xor eax, eax
        test r12b, 1
        sete al
        movsd xmm1, qword[r14 + 8*rax]
        movsd qword[rbp - 40], xmm1
        call cos
        mulsd xmm0, qword[rbp - 40]
        movsd qword[r15 + 8*rbx], xmm0
        movsd xmm0, qword[rbp - 48]
        call sin
        mulsd xmm0, qword[rbp - 40]
        movsd qword[r15 + 8*rbx + 8], xmm0
        inc r12
        add rbx, 2
        jmp checkers_LBB69_4
checkers_LBB69_6:
        movaps xmm0, dqword[r_star_pnt]
        movaps dqword[r_star_pnt+192], xmm0
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard9MoveEraseEv:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov byte[rdi + 136], al
        mov byte[rdi + 168], al
        mov byte[rdi + 200], al
        pop rbp
        ret
        align 16
checkers_LCPI71_0:
        dq 0x3fd3333333333333
        dq 0x3ff0000000000000
        align 2, 0x90
_ZN8TChBoardC2Ei:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        add rdi, 96
        call _ZN8Position4InitEv
        xorps xmm0, xmm0
        movups dqword[rbx + 232], xmm0
        movups dqword[rbx + 248], xmm0
        test r14d, r14d
        js checkers_LBB71_2
        mov r14d, dword[_ZN8THistory4NHidE]
        lea eax, [r14 + 1]
        mov dword[_ZN8THistory4NHidE], eax
checkers_LBB71_2:
        mov dword[rbx + 304], r14d
        call _Z13InitBoardDatav
        xorps xmm0, xmm0
        movups dqword[rbx + 272], xmm0
        and qword[rbx + 264], 0
        movaps xmm0, dqword[checkers_LCPI71_0]
        movups dqword[rbx], xmm0
        and dword[rbx + 132], 0
        and qword[rbx + 216], 0
        and dword[rbx + 224], 0
        mov rax, 343597383760
        mov qword[rbx + 288], rax
        or qword[rbx + 16], -1
        mov rdi, rbx
        mov esi, 400
        mov edx, 400
        call _ZN8TChBoard6ResizeEii
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN8TChBoard7NewGameEv
        align 8
checkers_LCPI72_0:
        dq 0xc044000000000000
checkers_LCPI72_1:
        dq 0xc02c000000000000
checkers_LCPI72_2:
        dq 0x4034000000000000
checkers_LCPI72_3:
        dq 0x405e000000000000
checkers_LCPI72_4:
        dq 0x3fe0000000000000
checkers_LCPI72_5:
        dq 0x4008000000000000
        align 2, 0x90
_ZN8TChBoard6ResizeEii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 152
        mov ecx, edx
        mov edx, esi
        mov rbx, rdi
        mov dword[rdi + 16], esi
        mov dword[rdi + 20], ecx
        mov eax, dword[rdi + 288]
        cmp esi, eax
        jge checkers_LBB72_2
        mov dword[rbx + 16], eax
        mov edx, eax
checkers_LBB72_2:
        mov eax, dword[rbx + 292]
        cmp ecx, eax
        jge checkers_LBB72_4
        mov dword[rbx + 20], eax
        mov ecx, eax
checkers_LBB72_4:
        mov rsi, qword[rbx + 280]
        push 1
        pop r15
        lea r14, [rbp - 96]
checkers_LBB72_5:
        test rsi, rsi
        je checkers_LBB72_9
        mov rax, qword[rsi]
        mov rdi, r14
        call qword[rax + 16]
        mov eax, dword[rbp - 96]
        mov ecx, dword[rbp - 92]
        mov edx, eax
        or edx, ecx
        js checkers_LBB72_8
        mov dword[rbx + 220], eax
        mov dword[rbx + 224], ecx
checkers_LBB72_8:
        mov edx, dword[rbx + 16]
checkers_LBB72_9:
        mov eax, dword[rbx + 220]
        lea ecx, [rax + 70]
        xor esi, esi
        cmp edx, ecx
        jge checkers_LBB72_11
        mov dword[rbx + 16], ecx
        mov edx, ecx
        mov esi, r15d
checkers_LBB72_11:
        mov ecx, dword[rbx + 20]
        mov edi, dword[rbx + 224]
        lea r8d, [rdi + 84]
        cmp ecx, r8d
        jge checkers_LBB72_13
        mov dword[rbx + 20], r8d
        mov ecx, r8d
        mov esi, r15d
checkers_LBB72_13:
        test esi, esi
        je checkers_LBB72_15
        mov rsi, qword[rbx + 280]
        test rsi, rsi
        jne checkers_LBB72_5
checkers_LBB72_15:
        cvtsi2sd xmm0, edx
        movsd xmm1, qword[checkers_LCPI72_0]
        addsd xmm0, xmm1
        cvtsi2sd xmm2, eax
        subsd xmm0, xmm2
        cvtsi2sd xmm2, ecx
        cvtsi2sd xmm3, edi
        addsd xmm2, xmm1
        subsd xmm2, xmm3
        addsd xmm2, qword[checkers_LCPI72_1]
        movsd xmm1, qword[checkers_LCPI72_2]
        movsd xmm3, qword[checkers_LCPI72_3]
        ucomisd xmm3, xmm2
        jbe checkers_LBB72_16
        movapd xmm5, xmm3
        subsd xmm5, xmm2
        mulsd xmm5, qword[checkers_LCPI72_4]
        movsd xmm4, qword[checkers_LCPI72_2]
        movapd xmm6, xmm4
        minsd xmm6, xmm5
        subsd xmm4, xmm6
        addsd xmm6, xmm6
        addsd xmm2, xmm6
        jmp checkers_LBB72_18
checkers_LBB72_16:
        movapd xmm4, xmm1
checkers_LBB72_18:
        ucomisd xmm3, xmm0
        jbe checkers_LBB72_20
        subsd xmm3, xmm0
        mulsd xmm3, qword[checkers_LCPI72_4]
        movsd xmm1, qword[checkers_LCPI72_2]
        movapd xmm5, xmm1
        minsd xmm5, xmm3
        subsd xmm1, xmm5
        addsd xmm5, xmm5
        addsd xmm0, xmm5
checkers_LBB72_20:
        movapd xmm5, xmm2
        subsd xmm5, xmm0
        mulsd xmm5, qword[checkers_LCPI72_4]
        addsd xmm5, xmm4
        movapd xmm3, xmm0
        cmpltsd xmm3, xmm2
        andpd xmm5, xmm3
        andnpd xmm3, xmm4
        orpd xmm3, xmm5
        movapd xmm4, xmm0
        minsd xmm4, xmm2
        movapd xmm5, xmm4
        mulsd xmm5, xmm4
        divsd xmm5, xmm0
        movapd xmm2, xmm0
        subsd xmm2, xmm5
        divsd xmm2, qword[checkers_LCPI72_5]
        lea r14, [rbx + 24]
        addsd xmm4, xmm3
        mov eax, dword[ssf]
        imul ecx, eax, 70
        cvtsi2sd xmm5, ecx
        addsd xmm0, xmm1
        lea rdx, [rbp - 176]
        movsd qword[rdx], xmm0
        movsd qword[rdx + 8], xmm4
        subsd xmm4, xmm5
        lea rsi, [rbp - 96]
        movsd qword[rsi], xmm1
        movsd qword[rsi + 8], xmm4
        mov rdi, 4607182418800017408
        mov qword[rsi + 16], rdi
        mov qword[rdx + 16], rdi
        subsd xmm0, xmm2
        lea rcx, [rbp - 152]
        movsd qword[rcx], xmm0
        movlpd qword[rcx + 8], xmm3
        mov qword[rcx + 16], rdi
        imul eax, eax, 40
        cvtsi2sd xmm0, eax
        unpcklpd xmm1, xmm3
        unpcklpd xmm2, xmm0
        addpd xmm2, xmm1
        lea r8, [rbp - 128]
        movapd dqword[r8], xmm2
        mov qword[r8 + 16], rdi
        mov rdi, r14
        call _ZN14TProjectiveMap4Set4ERK16TProjectivePointS2_S2_S2_
        lea r15, [rbp - 96]
        mov rdi, r15
        mov rsi, rbx
        call _ZNK8TChBoard8Get4PMapEv
        mov rdi, r14
        mov rsi, r15
        call _ZN14TProjectiveMapdVERKS_
        add rsp, 152
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard7NewGameEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor eax, eax
        mov byte[rdi + 136], al
        mov byte[rdi + 168], al
        mov byte[rdi + 200], al
        lea r14, [rdi + 96]
        mov rdi, r14
        call _ZN8Position4InitEv
        lea r15, [rbx + 232]
        mov rdi, r15
        call _ZN9PlayWrite5ClearEv
        push -12
        pop rax
checkers_LBB73_1:
        test rax, rax
        je checkers_LBB73_2
        mov byte[r14 + rax + 12], 1
        inc rax
        jmp checkers_LBB73_1
checkers_LBB73_2:
        xor eax, eax
checkers_LBB73_3:
        cmp rax, -12
        je checkers_LBB73_5
        mov byte[rbx + rax + 127], 2
        dec rax
        jmp checkers_LBB73_3
checkers_LBB73_5:
        mov rdi, r15
        xor esi, esi
        mov rdx, r14
        call _ZN9PlayWrite3AddEPKhRK8Position
        and qword[rbx + 296], 0
        and dword[rbx + 228], 0
        and dword[rbx + 212], 0
        or qword[rbx + 204], -1
        and dword[rbx + 308], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
checkers_LCPI74_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
checkers_LCPI74_1:
        dq 0x4020000000000000
        align 2, 0x90
_ZNK8TChBoard8Get4PMapEv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 176
        mov rbx, rdi
        movq xmm0, qword[rsi]
        movdqa xmm1, dqword[checkers_LCPI74_0]
        pxor xmm1, xmm0
        pshufd xmm2, xmm1, 68
        lea rax, [rbp - 112]
        movdqu dqword[rax], xmm2
        mov rdi, 4607182418800017408
        mov qword[rax + 16], rdi
        movsd xmm2, qword[rsi + 8]
        mulsd xmm2, qword[checkers_LCPI74_1]
        addsd xmm2, xmm0
        lea rdx, [rbp - 88]
        movsd qword[rdx], xmm2
        movq qword[rdx + 8], xmm1
        mov qword[rdx + 16], rdi
        lea rcx, [rbp - 64]
        movsd qword[rcx], xmm2
        movsd qword[rcx + 8], xmm2
        mov qword[rcx + 16], rdi
        lea r8, [rbp - 40]
        movq qword[r8], xmm1
        movsd qword[r8 + 8], xmm2
        mov qword[r8 + 16], rdi
        lea r14, [rbp - 184]
        mov rdi, r14
        mov rsi, rax
        call _ZN14TProjectiveMap4Set4ERK16TProjectivePointS2_S2_S2_
        mov rdi, rbx
        mov rsi, r14
        call _ZN14TProjectiveMapC2ERKS_
        mov rax, rbx
        add rsp, 176
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN14TProjectiveMapC2ERKS_:
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[rsi]
        movsd qword[rdi], xmm0
        movsd xmm0, qword[rsi + 8]
        movsd qword[rdi + 8], xmm0
        movsd xmm0, qword[rsi + 16]
        movsd qword[rdi + 16], xmm0
        movsd xmm0, qword[rsi + 24]
        movsd qword[rdi + 24], xmm0
        movsd xmm0, qword[rsi + 32]
        movsd qword[rdi + 32], xmm0
        movsd xmm0, qword[rsi + 40]
        movsd qword[rdi + 40], xmm0
        movsd xmm0, qword[rsi + 48]
        movsd qword[rdi + 48], xmm0
        movsd xmm0, qword[rsi + 56]
        movsd qword[rdi + 56], xmm0
        movsd xmm0, qword[rsi + 64]
        movsd qword[rdi + 64], xmm0
        pop rbp
        ret
        align 2, 0x90
_ZN14TProjectiveMapdVERKS_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 80
        mov rbx, rdi
        lea r14, [rbp - 88]
        mov rdi, r14
        call _ZNK14TProjectiveMap8ReversedEv
        mov rdi, rbx
        mov rsi, r14
        call _ZN14TProjectiveMapmLERKS_
        mov rax, rbx
        add rsp, 80
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
checkers_LCPI77_0:
        dq 0x4020000000000000
checkers_LCPI77_1:
        dq 0x3fe3333333333333
checkers_LCPI77_2:
        dq 0x3ff0000000000000
        align 2, 0x90
_ZNK8TChBoard7PlToWinEdd:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        movapd xmm3, xmm0
        mov r14, rsi
        cmp dword[rsi + 132], 1
        mov rbx, rdi
        movsd xmm0, qword[rsi + 8]
        mulsd xmm0, qword[checkers_LCPI77_0]
        je checkers_LBB77_1
        subsd xmm0, xmm3
        movapd xmm3, xmm0
        jmp checkers_LBB77_3
checkers_LBB77_1:
        subsd xmm0, xmm1
        movapd xmm1, xmm0
checkers_LBB77_3:
        cmp dword[ssf], 0
        je checkers_LBB77_5
        movapd xmm0, xmm3
        movsd qword[rbp - 40], xmm1
        movsd qword[rbp - 32], xmm3
        call sin
        movsd xmm3, qword[rbp - 32]
        movsd xmm1, qword[rbp - 40]
        mulsd xmm0, qword[checkers_LCPI77_1]
        addsd xmm1, xmm0
checkers_LBB77_5:
        add r14, 24
        lea r15, [rbp - 64]
        movsd xmm2, qword[checkers_LCPI77_2]
        mov rdi, r15
        mov rsi, r14
        movapd xmm0, xmm3
        call _ZNK14TProjectiveMapclEddd
        mov rdi, rbx
        mov rsi, r15
        call _ZNK16TProjectivePoint3pntEv
        mov rax, rbx
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK14TProjectiveMapclEddd:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rbx, rdi
        lea rdx, [rbp - 32]
        movsd qword[rdx], xmm0
        movsd qword[rdx + 8], xmm1
        movsd qword[rdx + 16], xmm2
        call _ZNK14TProjectiveMapclERK16TProjectivePoint
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop rbp
        ret
        align 16
checkers_LCPI79_0:
        dd 2147483648
        dd 2147483648
        db 4 dup 0
        db 4 dup 0
checkers_LCPI79_1:
        dq 0x3fe0000000000000
        dq 0x3fe0000000000000
        align 2, 0x90
_ZNK16TProjectivePoint3pntEv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        mov rdi, rsi
        call _ZNK16TProjectivePoint8IsFiniteEv
        test eax, eax
        je checkers_LBB79_1
        movupd xmm0, dqword[r14]
        movsd xmm1, qword[r14 + 16]
        unpcklpd xmm1, xmm1
        divpd xmm0, xmm1
        addpd xmm0, dqword[checkers_LCPI79_1]
        cvttsd2si rax, xmm0
        movq xmm1, rax
        movapd xmm2, xmm0
        unpckhpd xmm2, xmm0
        cvttsd2si rcx, xmm2
        movq xmm2, rcx
        punpcklqdq xmm1, xmm2
        cvtsi2sd xmm2, rax
        cvtsi2sd xmm3, rcx
        unpcklpd xmm2, xmm3
        cmpltpd xmm0, xmm2
        paddq xmm0, xmm1
        pshufd xmm0, xmm0, 232
        jmp checkers_LBB79_3
checkers_LBB79_1:
        movdqa xmm0, dqword[checkers_LCPI79_0]
checkers_LBB79_3:
        movq qword[rbx], xmm0
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
checkers_LCPI80_0:
        dq 0x3ff0000000000000
checkers_LCPI80_1:
        dq 0xbfe3333333333333
checkers_LCPI80_2:
        dq 0x4020000000000000
        align 16
checkers_LCPI80_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 2, 0x90
_ZNK8TChBoard7WinToPlEii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov r14, rsi
        mov rbx, rdi
        add rsi, 24
        cvtsi2sd xmm0, edx
        cvtsi2sd xmm1, ecx
        lea r15, [rbp - 64]
        movsd xmm2, qword[checkers_LCPI80_0]
        mov rdi, r15
        call _ZNK14TProjectiveMap8ReversedEddd
        lea rsi, [rbp - 40]
        mov rdi, r15
        call _ZNK16TProjectivePoint4rpntER10TRealPoint
        test eax, eax
        je checkers_LBB80_6
        cmp dword[ssf], 0
        je checkers_LBB80_3
        movsd xmm0, qword[rbp - 40]
        call sin
        mulsd xmm0, qword[checkers_LCPI80_1]
        addsd xmm0, qword[rbp - 32]
        movsd qword[rbp - 32], xmm0
checkers_LBB80_3:
        cmp dword[r14 + 132], 1
        movsd xmm0, qword[r14 + 8]
        mulsd xmm0, qword[checkers_LCPI80_2]
        jne checkers_LBB80_5
        subsd xmm0, qword[rbp - 32]
        movsd xmm1, qword[rbp - 40]
        jmp checkers_LBB80_7
checkers_LBB80_6:
        movsd xmm1, qword[r14 + 8]
        xorpd xmm1, dqword[checkers_LCPI80_3]
        subsd xmm1, qword[r14]
        movapd xmm0, xmm1
        jmp checkers_LBB80_7
checkers_LBB80_5:
        subsd xmm0, qword[rbp - 40]
        movapd xmm1, xmm0
        movsd xmm0, qword[rbp - 32]
checkers_LBB80_7:
        movsd qword[rbx], xmm1
        movsd qword[rbx + 8], xmm0
        mov rax, rbx
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK14TProjectiveMap8ReversedEddd:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rbx, rdi
        lea rdx, [rbp - 32]
        movsd qword[rdx], xmm0
        movsd qword[rdx + 8], xmm1
        movsd qword[rdx + 16], xmm2
        call _ZNK14TProjectiveMap8ReversedERK16TProjectivePoint
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZNK16TProjectivePoint4rpntER10TRealPoint:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZNK16TProjectivePoint8IsFiniteEv
        test eax, eax
        je checkers_LBB82_1
        movsd xmm0, qword[r14]
        divsd xmm0, qword[r14 + 16]
        movsd qword[rbx], xmm0
        movsd xmm0, qword[r14 + 8]
        divsd xmm0, qword[r14 + 16]
        push 1
        pop rax
        jmp checkers_LBB82_3
checkers_LBB82_1:
        and qword[rbx], 0
        xor eax, eax
        xorpd xmm0, xmm0
checkers_LBB82_3:
        movsd qword[rbx + 8], xmm0
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZNK8TChBoard12GetTextLineYEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rdi
        mov ebx, dword[rdi + 20]
        sub ebx, dword[rdi + 224]
        add ebx, -34
        lea r12, [rbp - 112]
        xor ecx, ecx
checkers_LBB83_1:
        cmp ecx, 2
        je checkers_LBB83_6
        lea eax, [2*rcx - 1]
        cvtsi2sd xmm0, eax
        movapd dqword[rbp - 96], xmm0
        mov qword[rbp - 56], rcx
        lea eax, [8*rcx]
        cvtsi2sd xmm0, eax
        movapd dqword[rbp - 80], xmm0
        xor r13d, r13d
        push -1
        pop r15
checkers_LBB83_3:
        cmp r15d, 3
        je checkers_LBB83_5
        cvtsi2sd xmm0, r15d
        movapd xmm1, dqword[rbp - 80]
        unpcklpd xmm1, xmm0
        cvtsi2sd xmm0, r13d
        movupd xmm2, dqword[r14]
        movapd xmm3, dqword[rbp - 96]
        unpcklpd xmm3, xmm0
        mulpd xmm3, xmm2
        shufpd xmm2, xmm2, 1
        mulpd xmm2, xmm1
        addpd xmm3, xmm2
        movapd dqword[rbp - 112], xmm3
        lea rdi, [rbp - 48]
        mov rsi, r14
        mov rdx, r12
        call _ZNK8TChBoard7PlToWinE10TRealPoint
        mov eax, dword[rbp - 44]
        cmp ebx, eax
        mov ecx, eax
        cmovg ecx, ebx
        neg eax
        cmovo ecx, ebx
        xor eax, eax
        cmp eax, dword[rbp - 48]
        cmovno ebx, ecx
        add r15d, 2
        add r13d, 8
        jmp checkers_LBB83_3
checkers_LBB83_5:
        mov rcx, qword[rbp - 56]
        inc ecx
        jmp checkers_LBB83_1
checkers_LBB83_6:
        add ebx, -14
        mov eax, dword[r14 + 20]
        sub eax, dword[r14 + 224]
        lea ecx, [rax - 28]
        cmp ebx, ecx
        cmovge ebx, ecx
        add ebx, eax
        push 2
        pop rcx
        mov eax, ebx
        cdq
        idiv ecx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK8TChBoard7PlToWinE10TRealPoint:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movsd xmm0, qword[rdx]
        movsd xmm1, qword[rdx + 8]
        call _ZNK8TChBoard7PlToWinEdd
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZNK8TChBoard11GetTextLineEPc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r15, rdi
        mov byte[rsi], 0
        mov esi, dword[rdi + 212]
        mov ecx, dword[rdi + 228]
        lea eax, [rsi - 1]
        push 2
        pop rdi
        cdq
        idiv edi
        mov r14d, edx
        lea eax, [rcx - 5]
        cmp eax, 2
        jb checkers_LBB85_26
        cmp ecx, 20
        je checkers_LBB85_67
        cmp ecx, 1
        je checkers_LBB85_22
        cmp ecx, 2
        je checkers_LBB85_25
        cmp ecx, 3
        je checkers_LBB85_26
        cmp ecx, 4
        je checkers_LBB85_55
        cmp ecx, 7
        je checkers_LBB85_56
        cmp ecx, 8
        je checkers_LBB85_57
        cmp ecx, 9
        je checkers_LBB85_58
        cmp ecx, 10
        je checkers_LBB85_59
        cmp ecx, 11
        je checkers_LBB85_60
        cmp ecx, 12
        je checkers_LBB85_61
        cmp ecx, 13
        je checkers_LBB85_62
        cmp ecx, 14
        je checkers_LBB85_63
        cmp ecx, 15
        je checkers_LBB85_64
        cmp ecx, 16
        je checkers_LBB85_65
        cmp ecx, 17
        je checkers_LBB85_66
        cmp ecx, 18
        je checkers_LBB85_63
        cmp ecx, 19
        je checkers_LBB85_60
        test ecx, ecx
        jne checkers_LBB85_68
        lea rsi, [checkers_L_str]
        jmp checkers_LBB85_21
checkers_LBB85_26:
        test esi, esi
        je checkers_LBB85_68
        cmp ecx, 3
        jne checkers_LBB85_35
        cmp esi, 1
        je checkers_LBB85_29
        cmp esi, 5
        je checkers_LBB85_33
        cmp esi, 2
        jne checkers_LBB85_35
        lea rsi, [checkers_L_str_6]
        jmp checkers_LBB85_34
checkers_LBB85_63:
        lea rsi, [checkers_L_str_25]
        jmp checkers_LBB85_21
checkers_LBB85_60:
        lea rsi, [checkers_L_str_22]
        jmp checkers_LBB85_21
checkers_LBB85_56:
        lea rsi, [checkers_L_str_18]
        jmp checkers_LBB85_21
checkers_LBB85_59:
        lea rsi, [checkers_L_str_21]
        jmp checkers_LBB85_21
checkers_LBB85_66:
        lea rsi, [checkers_L_str_28]
        jmp checkers_LBB85_21
checkers_LBB85_58:
        lea rsi, [checkers_L_str_20]
        jmp checkers_LBB85_21
checkers_LBB85_61:
        lea rsi, [checkers_L_str_23]
        jmp checkers_LBB85_21
checkers_LBB85_55:
        lea rsi, [checkers_L_str_17]
        jmp checkers_LBB85_21
checkers_LBB85_25:
        lea rsi, [checkers_L_str_4]
        jmp checkers_LBB85_21
checkers_LBB85_65:
        lea rsi, [checkers_L_str_27]
        jmp checkers_LBB85_21
checkers_LBB85_57:
        lea rsi, [checkers_L_str_19]
        jmp checkers_LBB85_21
checkers_LBB85_64:
        lea rsi, [checkers_L_str_26]
        jmp checkers_LBB85_21
checkers_LBB85_22:
        cmp byte[r15 + 128], 0
        je checkers_LBB85_23
        lea rsi, [checkers_L_str_3]
        jmp checkers_LBB85_21
checkers_LBB85_62:
        lea rsi, [checkers_L_str_24]
        jmp checkers_LBB85_21
checkers_LBB85_67:
        lea rsi, [checkers_L_str_29]
        jmp checkers_LBB85_21
checkers_LBB85_23:
        lea rsi, [checkers_L_str_2]
checkers_LBB85_21:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp strcpy
checkers_LBB85_33:
        lea rsi, [checkers_L_str_7]
        jmp checkers_LBB85_34
checkers_LBB85_29:
        lea rsi, [checkers_L_str_5]
checkers_LBB85_34:
        mov rdi, rbx
        call strcpy
checkers_LBB85_35:
        cmp byte[rbx], 0
        jne checkers_LBB85_42
        mov eax, dword[r15 + 212]
        dec eax
        cmp eax, 3
        ja checkers_LBB85_41
        test r14d, r14d
        lea rax, [checkers_L_str_8]
        lea rsi, [checkers_L_str_9]
        cmove rsi, rax
        mov rdi, rbx
        call strcpy
        cmp dword[r15 + 228], 6
        jne checkers_LBB85_40
        lea rsi, [checkers_L_str_10]
        jmp checkers_LBB85_39
checkers_LBB85_41:
        lea rsi, [checkers_L_str_12]
        mov rdi, rbx
        call strcpy
checkers_LBB85_42:
        xor eax, eax
checkers_LBB85_43:
        mov ecx, dword[r15 + 212]
        dec ecx
        cmp ecx, 3
        ja checkers_LBB85_68
        cmp dword[r15 + 300], 0
        je checkers_LBB85_45
checkers_LBB85_51:
        test r14d, r14d
        sete cl
        and cl, al
        cmp cl, 1
        jne checkers_LBB85_53
        lea rsi, [checkers_L_str_15]
        jmp checkers_LBB85_48
checkers_LBB85_53:
        cmp r14d, 1
        sete cl
        and al, cl
        cmp al, 1
        jne checkers_LBB85_68
        lea rsi, [checkers_L_str_16]
        jmp checkers_LBB85_48
checkers_LBB85_68:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB85_45:
        push 1
        pop rcx
        sub ecx, r14d
        cmp qword[r15 + 8*rcx + 264], 0
        movsxd rcx, r14d
        mov rcx, qword[r15 + 8*rcx + 264]
        je checkers_LBB85_49
        test rcx, rcx
        jne checkers_LBB85_51
        lea rsi, [checkers_L_str_13]
        jmp checkers_LBB85_48
checkers_LBB85_40:
        lea rsi, [checkers_L_str_11]
checkers_LBB85_39:
        mov rdi, rbx
        call _ZL6strcatPcPKc
        mov al, 1
        jmp checkers_LBB85_43
checkers_LBB85_49:
        test rcx, rcx
        je checkers_LBB85_51
        lea rsi, [checkers_L_str_14]
checkers_LBB85_48:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL6strcatPcPKc
_ZL6strcatPcPKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call strlen
        lea rdi, [rax + r14]
        mov rsi, rbx
        call strcpy
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZNK8TChBoard12DrawTextLineEP14TKlbrGraphDraw:
        test rsi, rsi
        je checkers_LBB87_4
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 128]
        mov rsi, r15
        call _ZNK8TChBoard11GetTextLineEPc
        cmp byte[r15], 0
        je checkers_LBB87_3
        mov rdi, r14
        call _ZNK8TChBoard12GetTextLineYEv
        push 10
        pop rsi
        lea rcx, [rbp - 128]
        mov rdi, rbx
        mov edx, eax
        call _ZN14TKlbrGraphDraw8DrawTextEiiPKc
checkers_LBB87_3:
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
checkers_LBB87_4:
        ret
        align 2, 0x90
_ZN14TKlbrGraphDraw8DrawTextEiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rcx
        mov qword[rbp - 72], rdx
        mov qword[rbp - 48], rsi
        mov r15, rdi
        call glyphs
        mov qword[rbp - 56], rax
checkers_LBB88_1:
        movzx eax, byte[rbx]
        test rax, rax
        je checkers_LBB88_11
        mov rcx, qword[rbp - 48]
        cmp ecx, dword[r15 + 44]
        jge checkers_LBB88_11
        mov qword[rbp - 64], rbx
        lea rbx, [rax + 8*rax]
        add rbx, qword[rbp - 56]
        xor r14d, r14d
checkers_LBB88_4:
        cmp r14, 9
        je checkers_LBB88_12
        mov rax, qword[rbp - 72]
        lea r13d, [rax + r14]
        xor r12d, r12d
checkers_LBB88_6:
        cmp r12d, 6
        je checkers_LBB88_7
        movzx eax, byte[rbx + r14]
        bt eax, r12d
        mov ecx, 16777215
        jae checkers_LBB88_10
        mov ecx, dword[r15 + 40]
checkers_LBB88_10:
        mov rax, qword[rbp - 48]
        lea esi, [rax + r12]
        mov rdi, r15
        mov edx, r13d
        call _ZN14TKlbrGraphDraw5PointEiij
        inc r12d
        jmp checkers_LBB88_6
checkers_LBB88_7:
        inc r14
        jmp checkers_LBB88_4
checkers_LBB88_12:
        mov rbx, qword[rbp - 64]
        inc rbx
        mov rax, qword[rbp - 48]
        add eax, 6
        mov qword[rbp - 48], rax
        jmp checkers_LBB88_1
checkers_LBB88_11:
        mov byte[r15 + 56], 1
        push 1
        pop rax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard13ResetTextLineEP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 212], 0
        jne checkers_LBB89_2
        cmp dword[rdi + 228], 1
        je checkers_LBB89_2
        push 1
        pop rdx
        pop rbp
        jmp _ZN8TChBoard9ChangeTLTEP14TKlbrGraphDrawNS_12TextLineTypeE
checkers_LBB89_2:
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard9ChangeTLTEP14TKlbrGraphDrawNS_12TextLineTypeE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp dword[rdi + 228], edx
        je checkers_LBB90_3
        mov r15d, edx
        mov rbx, rsi
        mov r14, rdi
        test rsi, rsi
        je checkers_LBB90_2
        mov dword[rbx + 40], 16777215
        mov rdi, r14
        mov rsi, rbx
        call _ZNK8TChBoard12DrawTextLineEP14TKlbrGraphDraw
        mov dword[r14 + 228], r15d
        and dword[rbx + 40], 0
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZNK8TChBoard12DrawTextLineEP14TKlbrGraphDraw
checkers_LBB90_2:
        mov dword[r14 + 228], r15d
checkers_LBB90_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd:
        test rsi, rsi
        je checkers_LBB91_4
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 64]
        mov rdi, r15
        mov rsi, r14
        movsd qword[rbp - 48], xmm3
        movsd qword[rbp - 40], xmm2
        call _ZNK8TChBoard7PlToWinEdd
        lea r12, [rbp - 56]
        mov rdi, r12
        mov rsi, r14
        movsd xmm0, qword[rbp - 40]
        movsd xmm1, qword[rbp - 48]
        call _ZNK8TChBoard7PlToWinEdd
        mov esi, dword[r15]
        mov edx, dword[r15 + 4]
        mov eax, esi
        neg eax
        setno al
        mov ecx, edx
        neg ecx
        setno dil
        and dil, al
        mov ecx, dword[r12]
        mov r8d, dword[r12 + 4]
        mov eax, ecx
        neg eax
        setno al
        mov r9d, r8d
        neg r9d
        setno r9b
        and r9b, al
        and r9b, dil
        cmp r9b, 1
        jne checkers_LBB91_3
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
checkers_LBB91_3:
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
checkers_LBB91_4:
        ret
        align 2, 0x90
_ZN14TKlbrGraphDraw8DrawLineEiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, edx
        mov r13d, esi
        mov qword[rbp - 64], rdi
        xor eax, eax
        mov dword[rbp - 44], ecx
        sub ecx, esi
        setg al
        lea edx, [2*rax - 1]
        xor eax, eax
        mov ebx, r15d
        mov dword[rbp - 56], r8d
        sub ebx, r8d
        setl al
        lea eax, [2*rax - 1]
        mov dword[rbp - 52], edx
        imul ecx, edx
        mov dword[rbp - 48], eax
        imul ebx, eax
        mov qword[rbp - 72], rcx
        lea r14d, [rbx + rcx]
        xor r12d, r12d
checkers_LBB92_1:
        mov rdi, qword[rbp - 64]
        mov ecx, dword[rdi + 40]
        mov esi, r13d
        mov edx, r15d
        call _ZN14TKlbrGraphDraw5PointEiij
        cmp r15d, dword[rbp - 56]
        jne checkers_LBB92_3
        cmp r13d, dword[rbp - 44]
        je checkers_LBB92_4
checkers_LBB92_3:
        lea eax, [r14 + r14]
        cmp eax, ebx
        mov ecx, ebx
        cmovl ecx, r12d
        mov edx, dword[rbp - 52]
        cmovl edx, r12d
        add ecx, r14d
        add r13d, edx
        mov r14, qword[rbp - 72]
        cmp eax, r14d
        mov eax, dword[rbp - 48]
        cmovg eax, r12d
        cmovg r14d, r12d
        add r15d, eax
        add r14d, ecx
        jmp checkers_LBB92_1
checkers_LBB92_4:
        mov rax, qword[rbp - 64]
        mov byte[rax + 56], 1
        push 1
        pop rax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
checkers_LCPI93_0:
        dq 0x3fe0000000000000
        align 2, 0x90
_ZNK8TChBoard6DrawChEP14TKlbrGraphDrawddPK10TRealPointii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        movsd qword[rbp - 72], xmm1
        movsd qword[rbp - 64], xmm0
        mov qword[rbp - 56], rsi
        test rsi, rsi
        je checkers_LBB93_7
        mov r14d, ecx
        mov r15, rdx
        mov r13, rdi
        dec r14d
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
        test r8d, r8d
        cmovle r8d, ebx
        mov qword[rbp - 48], r8
        shl r14, 4
checkers_LBB93_2:
        cmp rbx, qword[rbp - 48]
        je checkers_LBB93_7
        xor r12d, r12d
checkers_LBB93_4:
        cmp r14, r12
        je checkers_LBB93_6
        movsd xmm3, qword[r13 + 8]
        movsd xmm0, qword[r15 + r12]
        mulsd xmm0, xmm3
        lea rax, [_ZL10r_ch_lines]
        movsd xmm4, qword[rax + 8*rbx]
        mulsd xmm0, xmm4
        movsd xmm7, qword[checkers_LCPI93_0]
        mulsd xmm0, xmm7
        movsd xmm6, qword[rbp - 64]
        addsd xmm0, xmm6
        movsd xmm1, qword[r15 + r12 + 8]
        mulsd xmm1, xmm3
        mulsd xmm1, xmm4
        mulsd xmm1, xmm7
        movsd xmm5, qword[rbp - 72]
        addsd xmm1, xmm5
        movsd xmm2, qword[r15 + r12 + 16]
        mulsd xmm2, xmm3
        mulsd xmm2, xmm4
        mulsd xmm2, xmm7
        mulsd xmm3, qword[r15 + r12 + 24]
        addsd xmm2, xmm6
        mulsd xmm3, xmm4
        mulsd xmm3, xmm7
        addsd xmm3, xmm5
        mov rdi, r13
        mov rsi, qword[rbp - 56]
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        add r12, 16
        jmp checkers_LBB93_4
checkers_LBB93_6:
        inc rbx
        jmp checkers_LBB93_2
checkers_LBB93_7:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
checkers_LCPI94_0:
        dq 0xbff0000000000000
checkers_LCPI94_1:
        dq 0x3fe0000000000000
checkers_LCPI94_2:
        dq 0x4000000000000000
        align 16
checkers_LCPI94_3:
        dq 0x3feeb851eb851eb8
        dq 0x3fec28f5c28f5c29
checkers_LCPI94_4:
        dq 0x3fe999999999999a
        dq 0x3fe851eb851eb852
checkers_LCPI94_5:
        dq 0x3fe70a3d70a3d70a
        dq 0x3fe5c28f5c28f5c3
        align 2, 0x90
_ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        movsd qword[rbp - 80], xmm1
        movsd qword[rbp - 72], xmm0
        test rsi, rsi
        je checkers_LBB94_15
        mov rbx, rsi
        mov r14, rdi
        cmp edx, 1
        ja checkers_LBB94_8
        xorpd xmm0, xmm0
        movapd dqword[rbp - 128], xmm0
        movaps xmm0, dqword[checkers_LCPI94_3]
        movaps dqword[rbp - 144], xmm0
        movaps xmm0, dqword[checkers_LCPI94_4]
        movaps dqword[rbp - 112], xmm0
        movapd xmm0, dqword[checkers_LCPI94_5]
        movapd dqword[rbp - 96], xmm0
        mov eax, edx
        lea rcx, [checkers_L__const__ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi_numDST]
        mov ecx, dword[rcx + 4*rax]
        xor r12d, r12d
        test ecx, ecx
        cmovle ecx, r12d
        mov qword[rbp - 56], rcx
        shl rax, 5
        add rax, rbp
        add rax, -144
        mov qword[rbp - 48], rax
        lea r13, [checkers_L__const__ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi_MULT]
checkers_LBB94_3:
        cmp r12, qword[rbp - 56]
        je checkers_LBB94_15
        mov rax, qword[rbp - 48]
        movsd xmm0, qword[rax + 8*r12]
        movsd qword[rbp - 64], xmm0
        xor r15d, r15d
checkers_LBB94_5:
        cmp r15, 64
        je checkers_LBB94_7
        movsd xmm4, qword[r14 + 8]
        mulsd xmm4, qword[rbp - 64]
        cvtsi2sd xmm0, dword[r15 + r13]
        mulsd xmm0, xmm4
        movsd xmm7, qword[checkers_LCPI94_1]
        mulsd xmm0, xmm7
        movsd xmm6, qword[rbp - 72]
        addsd xmm0, xmm6
        cvtsi2sd xmm1, dword[r15 + r13 + 4]
        mulsd xmm1, xmm4
        mulsd xmm1, xmm7
        movsd xmm5, qword[rbp - 80]
        addsd xmm1, xmm5
        cvtsi2sd xmm2, dword[r15 + r13 + 8]
        mulsd xmm2, xmm4
        mulsd xmm2, xmm7
        cvtsi2sd xmm3, dword[r15 + r13 + 12]
        addsd xmm2, xmm6
        mulsd xmm3, xmm4
        mulsd xmm3, xmm7
        addsd xmm3, xmm5
        mov rdi, r14
        mov rsi, rbx
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        add r15, 16
        jmp checkers_LBB94_5
checkers_LBB94_7:
        inc r12
        jmp checkers_LBB94_3
checkers_LBB94_8:
        cmp edx, 2
        jne checkers_LBB94_15
        xor r15d, r15d
        lea r12, [checkers_L__const__ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi_DP]
checkers_LBB94_10:
        cmp r15, 3
        je checkers_LBB94_15
        movsd xmm0, qword[r12 + 8*r15]
        movsd qword[rbp - 56], xmm0
        push 2
        pop rax
        sub eax, r15d
        shl eax, 3
        movsd xmm0, qword[rax + r12]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[checkers_LCPI94_0]
        push -1
        pop r13
checkers_LBB94_12:
        cmp r13d, 1
        jg checkers_LBB94_14
        movsd xmm3, qword[r14 + 8]
        movapd xmm2, xmm3
        mulsd xmm2, xmm0
        movapd xmm1, xmm2
        movsd xmm8, qword[rbp - 56]
        mulsd xmm1, xmm8
        movsd qword[rbp - 64], xmm0
        movsd xmm7, qword[checkers_LCPI94_1]
        mulsd xmm1, xmm7
        movsd xmm6, qword[rbp - 72]
        movapd xmm0, xmm6
        subsd xmm0, xmm1
        movapd xmm4, xmm3
        movsd xmm9, qword[rbp - 48]
        mulsd xmm4, xmm9
        mulsd xmm4, xmm7
        movsd xmm5, qword[rbp - 80]
        movapd xmm1, xmm5
        subsd xmm1, xmm4
        mulsd xmm2, xmm9
        mulsd xmm2, xmm7
        addsd xmm2, xmm6
        mulsd xmm3, xmm8
        mulsd xmm3, xmm7
        addsd xmm3, xmm5
        mov rdi, r14
        mov rsi, rbx
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm0, qword[rbp - 64]
        addsd xmm0, qword[checkers_LCPI94_2]
        add r13d, 2
        jmp checkers_LBB94_12
checkers_LBB94_14:
        inc r15
        jmp checkers_LBB94_10
checkers_LBB94_15:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
checkers_LCPI95_0:
        dq 0x4020000000000000
checkers_LCPI95_2:
        dq 0xbff0000000000000
checkers_LCPI95_3:
        dq 0x3fe0000000000000
checkers_LCPI95_4:
        dq 0x3fd51eb851eb851f
checkers_LCPI95_5:
        dq 0x3fe570a3d70a3d71
checkers_LCPI95_6:
        dq 0x4000000000000000
checkers_LCPI95_7:
        dq 0xc00c000000000000
checkers_LCPI95_8:
        dq 0x3fc999999999999a
checkers_LCPI95_9:
        dq 0xc004000000000000
checkers_LCPI95_10:
        dq 0x3fe999999999999a
        align 16
checkers_LCPI95_1:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 2, 0x90
_ZN8TChBoard4DrawEP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        test rsi, rsi
        je checkers_LBB95_92
        mov r14, rsi
        mov rbx, rdi
        call _ZN8TChBoard11CheckResizeEP14TKlbrGraphDraw
        test eax, eax
        je checkers_LBB95_3
        mov rdi, r14
        call _ZN14TKlbrGraphDraw9DrawClearEv
checkers_LBB95_3:
        and dword[r14 + 40], 0
        push -1
        pop r15
checkers_LBB95_4:
        cmp r15d, 10
        je checkers_LBB95_20
        cvtsi2sd xmm0, r15d
        movsd qword[rbp - 48], xmm0
        xor r12d, r12d
checkers_LBB95_6:
        cmp r12d, 10
        je checkers_LBB95_19
        lea eax, [r12 - 1]
        cmp r15d, 8
        ja checkers_LBB95_9
        test eax, eax
        sets cl
        cmp r12d, 9
        sete dl
        or dl, cl
        jne checkers_LBB95_17
checkers_LBB95_9:
        movsd xmm1, qword[rbx]
        movsd xmm2, qword[rbx + 8]
        movapd xmm3, xmm2
        mulsd xmm3, qword[checkers_LCPI95_0]
        addsd xmm3, xmm1
        test r15d, r15d
        js checkers_LBB95_12
        movapd xmm0, xmm3
        cmp r15d, 8
        ja checkers_LBB95_13
        movapd xmm0, xmm2
        mulsd xmm0, qword[rbp - 48]
        jmp checkers_LBB95_13
checkers_LBB95_12:
        movapd xmm0, xmm1
        xorpd xmm0, dqword[checkers_LCPI95_1]
checkers_LBB95_13:
        test eax, eax
        js checkers_LBB95_18
        cvtsi2sd xmm1, eax
        mulsd xmm1, xmm2
        cmp r12d, 9
        je checkers_LBB95_16
checkers_LBB95_15:
        cvtsi2sd xmm3, r12d
        mulsd xmm2, xmm3
        movapd xmm3, xmm2
checkers_LBB95_16:
        mov rdi, rbx
        mov rsi, r14
        movapd xmm2, xmm0
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
checkers_LBB95_17:
        inc r12d
        jmp checkers_LBB95_6
checkers_LBB95_18:
        xorpd xmm1, dqword[checkers_LCPI95_1]
        movapd xmm3, xmm1
        test r12d, r12d
        je checkers_LBB95_15
        jmp checkers_LBB95_16
checkers_LBB95_19:
        inc r15d
        jmp checkers_LBB95_4
checkers_LBB95_20:
        push -1
        pop r12
checkers_LBB95_21:
        cmp r12d, 9
        je checkers_LBB95_37
        cvtsi2sd xmm0, r12d
        movsd qword[rbp - 48], xmm0
        lea r13d, [r12 + 1]
        push -11
        pop rax
        mov r15d, eax
checkers_LBB95_23:
        lea eax, [r15 + 10]
        test r15d, r15d
        je checkers_LBB95_36
        cmp r12d, 8
        setae cl
        test eax, eax
        setns dl
        inc r15d
        setne sil
        and sil, cl
        test dl, sil
        jne checkers_LBB95_23
        movsd xmm4, qword[rbx]
        movsd xmm3, qword[rbx + 8]
        movapd xmm1, xmm3
        mulsd xmm1, qword[checkers_LCPI95_0]
        addsd xmm1, xmm4
        test r12d, r12d
        js checkers_LBB95_27
        movapd xmm0, xmm3
        mulsd xmm0, qword[rbp - 48]
        mov ecx, r13d
        movapd xmm2, xmm1
        cmp r12d, 8
        jne checkers_LBB95_30
        jmp checkers_LBB95_31
checkers_LBB95_27:
        movapd xmm0, xmm4
        xorpd xmm0, dqword[checkers_LCPI95_1]
        cmp r12d, -1
        je checkers_LBB95_29
        movapd xmm2, xmm0
        jmp checkers_LBB95_31
checkers_LBB95_29:
        xor ecx, ecx
checkers_LBB95_30:
        cvtsi2sd xmm2, ecx
        mulsd xmm2, xmm3
checkers_LBB95_31:
        test eax, eax
        js checkers_LBB95_34
        cmp eax, 8
        ja checkers_LBB95_35
        cvtsi2sd xmm1, eax
        mulsd xmm3, xmm1
        movapd xmm1, xmm3
        jmp checkers_LBB95_35
checkers_LBB95_34:
        xorpd xmm4, dqword[checkers_LCPI95_1]
        movapd xmm1, xmm4
checkers_LBB95_35:
        mov rdi, rbx
        mov rsi, r14
        movapd xmm3, xmm1
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        jmp checkers_LBB95_23
checkers_LBB95_36:
        mov r12d, r13d
        jmp checkers_LBB95_21
checkers_LBB95_37:
        push -1
        pop r12
        movsd xmm0, qword[checkers_LCPI95_2]
        movsd qword[rbp - 56], xmm0
        mov r13d, r12d
checkers_LBB95_38:
        cmp r13d, 2
        jge checkers_LBB95_43
        test r13d, r13d
        mov eax, 255
        mov ecx, 16711680
        cmovs eax, ecx
        mov dword[r14 + 40], eax
        movsd xmm2, qword[checkers_LCPI95_2]
        mov r15d, r12d
checkers_LBB95_40:
        cmp r15d, 1
        jg checkers_LBB95_42
        movsd xmm3, qword[rbx]
        movsd xmm0, qword[rbx + 8]
        movapd xmm5, xmm0
        mulsd xmm5, qword[checkers_LCPI95_0]
        movsd xmm1, qword[checkers_LCPI95_3]
        mulsd xmm5, xmm1
        movsd qword[rbp - 88], xmm5
        mulsd xmm0, xmm1
        minsd xmm3, xmm0
        movapd xmm0, xmm3
        movapd xmm6, xmm3
        movsd qword[rbp - 48], xmm3
        mulsd xmm0, xmm1
        movapd xmm1, xmm5
        addsd xmm1, xmm0
        mulsd xmm1, xmm2
        addsd xmm1, xmm5
        movapd xmm4, xmm1
        movapd xmm1, xmm5
        subsd xmm1, xmm0
        movsd xmm3, qword[rbp - 56]
        mulsd xmm1, xmm3
        addsd xmm1, xmm5
        movapd xmm0, xmm6
        mulsd xmm0, qword[checkers_LCPI95_7]
        addsd xmm0, xmm5
        mulsd xmm0, xmm3
        addsd xmm0, xmm5
        movapd xmm3, xmm0
        movsd qword[rbp - 104], xmm0
        mov rdi, rbx
        mov rsi, r14
        movapd xmm0, xmm4
        movsd qword[rbp - 80], xmm4
        movsd qword[rbp - 72], xmm2
        movapd xmm2, xmm4
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm0, qword[rbp - 48]
        movapd xmm1, xmm0
        mulsd xmm1, qword[checkers_LCPI95_8]
        movsd xmm3, qword[rbp - 88]
        addsd xmm1, xmm3
        mulsd xmm1, qword[rbp - 72]
        addsd xmm1, xmm3
        movapd xmm2, xmm1
        movsd qword[rbp - 64], xmm1
        movapd xmm1, xmm0
        mulsd xmm1, qword[checkers_LCPI95_9]
        addsd xmm1, xmm3
        mulsd xmm1, qword[rbp - 56]
        addsd xmm1, xmm3
        movapd xmm3, xmm1
        movsd qword[rbp - 96], xmm1
        mov rdi, rbx
        mov rsi, r14
        movsd xmm0, qword[rbp - 80]
        movsd xmm1, qword[rbp - 104]
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm2, qword[rbp - 48]
        mulsd xmm2, qword[checkers_LCPI95_10]
        movsd xmm0, qword[rbp - 88]
        addsd xmm2, xmm0
        mulsd xmm2, qword[rbp - 72]
        addsd xmm2, xmm0
        movsd qword[rbp - 48], xmm2
        mov rdi, rbx
        mov rsi, r14
        movsd xmm0, qword[rbp - 80]
        movsd xmm1, qword[rbp - 104]
        movsd xmm3, qword[rbp - 96]
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        mov rdi, rbx
        mov rsi, r14
        movsd xmm0, qword[rbp - 64]
        movsd xmm1, qword[rbp - 96]
        movsd xmm2, qword[rbp - 48]
        movaps xmm3, xmm1
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm2, qword[rbp - 72]
        addsd xmm2, qword[checkers_LCPI95_6]
        add r15d, 2
        jmp checkers_LBB95_40
checkers_LBB95_42:
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[checkers_LCPI95_6]
        movsd qword[rbp - 56], xmm0
        add r13d, 2
        jmp checkers_LBB95_38
checkers_LBB95_43:
        lea rax, [rbx + 96]
        mov qword[rbp - 112], rax
        xor r13d, r13d
checkers_LBB95_44:
        cmp r13, 8
        je checkers_LBB95_74
        mov r15, r13
        shr r15, 1
        mov rax, qword[rbp - 112]
        add rax, r15
        mov qword[rbp - 104], rax
        cvtsi2sd xmm0, r13d
        movapd xmm1, xmm0
        addsd xmm1, qword[checkers_LCPI95_3]
        movsd qword[rbp - 64], xmm1
        movapd xmm1, xmm0
        addsd xmm1, qword[checkers_LCPI95_4]
        movsd qword[rbp - 96], xmm1
        movsd qword[rbp - 72], xmm0
        addsd xmm0, qword[checkers_LCPI95_5]
        movsd qword[rbp - 88], xmm0
        lea rax, [r13 + 1]
        mov qword[rbp - 120], rax
        cvtsi2sd xmm0, eax
        movsd qword[rbp - 56], xmm0
        xor r12d, r12d
checkers_LBB95_46:
        cmp r12, 8
        je checkers_LBB95_73
        lea eax, [r12 + r13]
        test al, 1
        jne checkers_LBB95_49
        and dword[r14 + 40], 0
        movsd xmm3, qword[rbx + 8]
        movsd xmm0, qword[rbp - 96]
        mulsd xmm0, xmm3
        cvtsi2sd xmm2, r12d
        movsd qword[rbp - 48], xmm2
        movapd xmm1, xmm3
        mulsd xmm1, xmm2
        lea eax, [r12 + 1]
        cvtsi2sd xmm2, eax
        movsd qword[rbp - 80], xmm2
        mulsd xmm3, xmm2
        mov rdi, rbx
        mov rsi, r14
        movapd xmm2, xmm0
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm3, qword[rbx + 8]
        movsd xmm0, qword[rbp - 88]
        mulsd xmm0, xmm3
        movapd xmm1, xmm3
        mulsd xmm1, qword[rbp - 48]
        mulsd xmm3, qword[rbp - 80]
        mov rdi, rbx
        mov rsi, r14
        movapd xmm2, xmm0
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm2, qword[rbx + 8]
        movapd xmm0, xmm2
        mulsd xmm0, qword[rbp - 72]
        movsd xmm1, qword[rbp - 48]
        addsd xmm1, qword[checkers_LCPI95_4]
        mulsd xmm1, xmm2
        mulsd xmm2, qword[rbp - 56]
        mov rdi, rbx
        mov rsi, r14
        movapd xmm3, xmm1
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm2, qword[rbx + 8]
        movapd xmm0, xmm2
        mulsd xmm0, qword[rbp - 72]
        movsd xmm1, qword[rbp - 48]
        addsd xmm1, qword[checkers_LCPI95_5]
        mulsd xmm1, xmm2
        mulsd xmm2, qword[rbp - 56]
        mov rdi, rbx
        mov rsi, r14
        movapd xmm3, xmm1
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm3, qword[rbx + 8]
        movapd xmm0, xmm3
        mulsd xmm0, qword[rbp - 72]
        movapd xmm1, xmm3
        mulsd xmm1, qword[rbp - 48]
        movapd xmm2, xmm3
        mulsd xmm2, qword[rbp - 56]
        mulsd xmm3, qword[rbp - 80]
        mov rdi, rbx
        mov rsi, r14
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm3, qword[rbx + 8]
        movapd xmm0, xmm3
        mulsd xmm0, qword[rbp - 56]
        movsd xmm1, qword[rbp - 48]
        mulsd xmm1, xmm3
        movapd xmm2, xmm3
        mulsd xmm2, qword[rbp - 72]
        mulsd xmm3, qword[rbp - 80]
        mov rdi, rbx
        mov rsi, r14
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        jmp checkers_LBB95_72
checkers_LBB95_49:
        mov rax, qword[rbp - 104]
        movsx eax, byte[rax + 4*r12]
        movzx edx, byte[rbx + 136]
        movzx ecx, byte[rbx + 137]
        test rdx, rdx
        je checkers_LBB95_53
        cmp r15, rcx
        jne checkers_LBB95_53
        lea edi, [rax - 1]
        push 5
        pop rsi
        cmp dil, 2
        jb checkers_LBB95_54
        lea esi, [rax - 3]
        cmp sil, 2
        push 6
        pop rsi
        cmovb eax, esi
        mov esi, eax
        jmp checkers_LBB95_54
checkers_LBB95_53:
        mov esi, eax
        test rdx, rdx
        je checkers_LBB95_56
checkers_LBB95_54:
        movzx edx, byte[rbx + rdx + 136]
        mov eax, esi
        cmp r15, rdx
        jne checkers_LBB95_56
        movsx ecx, byte[rbx + rcx + 96]
        lea eax, [rcx + 2]
        cmp byte[rbx + 200], 0
        cmove eax, ecx
        cmp ecx, 3
        cmovge eax, ecx
checkers_LBB95_56:
        cmp eax, 6
        je checkers_LBB95_63
        cmp eax, 2
        je checkers_LBB95_67
        cmp eax, 3
        je checkers_LBB95_64
        cmp eax, 4
        je checkers_LBB95_65
        cmp eax, 5
        je checkers_LBB95_63
        cmp eax, 1
        jne checkers_LBB95_72
        mov dword[r14 + 40], 16711680
        jmp checkers_LBB95_68
checkers_LBB95_63:
        mov dword[r14 + 40], 48896
        movsd xmm2, qword[rbx + 8]
        movsd xmm0, qword[rbp - 64]
        mulsd xmm0, xmm2
        cvtsi2sd xmm1, r12d
        addsd xmm1, qword[checkers_LCPI95_3]
        mulsd xmm1, xmm2
        mov rdi, rbx
        mov rsi, r14
        lea rdx, [r_circle_pnt]
        push 13
        pop rcx
        push 2
        jmp checkers_LBB95_70
checkers_LBB95_64:
        mov dword[r14 + 40], 16711680
        jmp checkers_LBB95_66
checkers_LBB95_65:
        mov dword[r14 + 40], 255
checkers_LBB95_66:
        movsd xmm2, qword[rbx + 8]
        movsd xmm0, qword[rbp - 64]
        mulsd xmm0, xmm2
        cvtsi2sd xmm1, r12d
        addsd xmm1, qword[checkers_LCPI95_3]
        mulsd xmm1, xmm2
        mov rdi, rbx
        mov rsi, r14
        lea rdx, [r_star_pnt]
        jmp checkers_LBB95_69
checkers_LBB95_67:
        mov dword[r14 + 40], 255
checkers_LBB95_68:
        movsd xmm2, qword[rbx + 8]
        movsd xmm0, qword[rbp - 64]
        mulsd xmm0, xmm2
        cvtsi2sd xmm1, r12d
        addsd xmm1, qword[checkers_LCPI95_3]
        mulsd xmm1, xmm2
        mov rdi, rbx
        mov rsi, r14
        lea rdx, [r_circle_pnt]
checkers_LBB95_69:
        push 13
        pop rcx
        push 4
checkers_LBB95_70:
        pop r8
        call _ZNK8TChBoard6DrawChEP14TKlbrGraphDrawddPK10TRealPointii
checkers_LBB95_72:
        inc r12
        add r15, 4
        jmp checkers_LBB95_46
checkers_LBB95_73:
        mov r13, qword[rbp - 120]
        jmp checkers_LBB95_44
checkers_LBB95_74:
        mov r12d, 169
        push 2
        pop r15
checkers_LBB95_75:
        lea rax, [r12 - 168]
        movzx edx, byte[rbx + 168]
        movzx ecx, byte[rbx + 136]
        cmp rax, rdx
        ja checkers_LBB95_85
        movzx eax, byte[rbx + r12]
        test rcx, rcx
        je checkers_LBB95_78
        cmp al, byte[rbx + rcx + 136]
        je checkers_LBB95_84
checkers_LBB95_78:
        movzx ecx, byte[rbx + rax + 96]
        test ecx, ecx
        je checkers_LBB95_84
        mov esi, ecx
        and sil, -3
        mov edx, 255
        cmp sil, 1
        je checkers_LBB95_82
        mov edx, 16711680
        cmp ecx, 4
        je checkers_LBB95_82
        cmp ecx, 2
        jne checkers_LBB95_83
checkers_LBB95_82:
        mov dword[r14 + 40], edx
checkers_LBB95_83:
        mov ecx, eax
        shr cl, 2
        add al, al
        and al, 6
        movzx edx, cl
        and cl, 1
        or cl, al
        xor cl, 1
        movzx eax, cl
        cvtsi2sd xmm0, eax
        movsd xmm3, qword[checkers_LCPI95_3]
        addsd xmm0, xmm3
        movsd xmm2, qword[rbx + 8]
        mulsd xmm0, xmm2
        cvtsi2sd xmm1, edx
        addsd xmm1, xmm3
        mulsd xmm1, xmm2
        mov rdi, rbx
        mov rsi, r14
        mov edx, r15d
        call _ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi
checkers_LBB95_84:
        inc r12
        jmp checkers_LBB95_75
checkers_LBB95_85:
        test rcx, rcx
        je checkers_LBB95_87
        mov al, byte[rbx + rcx + 136]
        mov ecx, eax
        shr cl, 2
        add al, al
        and al, 6
        movzx edx, cl
        and cl, 1
        or cl, al
        xor cl, 1
        movzx eax, cl
        cvtsi2sd xmm0, eax
        mov dword[r14 + 40], 48896
        movsd xmm3, qword[checkers_LCPI95_3]
        addsd xmm0, xmm3
        movsd xmm2, qword[rbx + 8]
        mulsd xmm0, xmm2
        cvtsi2sd xmm1, edx
        addsd xmm1, xmm3
        mulsd xmm1, xmm2
        push 1
        pop rdx
        mov rdi, rbx
        mov rsi, r14
        call _ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi
checkers_LBB95_87:
        cmp dword[rbx + 204], 0
        js checkers_LBB95_90
        cmp dword[rbx + 208], 0
        js checkers_LBB95_90
        mov dword[r14 + 40], 48896
        cvtsi2sd xmm0, dword[rbx + 204]
        movsd xmm3, qword[checkers_LCPI95_3]
        addsd xmm0, xmm3
        movsd xmm2, qword[rbx + 8]
        mulsd xmm0, xmm2
        cvtsi2sd xmm1, dword[rbx + 208]
        addsd xmm1, xmm3
        mulsd xmm1, xmm2
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        call _ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi
checkers_LBB95_90:
        and dword[r14 + 40], 0
        mov rdi, rbx
        mov rsi, r14
        call _ZNK8TChBoard12DrawTextLineEP14TKlbrGraphDraw
        mov rdi, qword[rbx + 280]
        test rdi, rdi
        je checkers_LBB95_92
        mov rax, qword[rdi]
        mov rax, qword[rax + 8]
        mov rsi, r14
        mov rdx, rbx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
checkers_LBB95_92:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard11CheckResizeEP14TKlbrGraphDraw:
        xor eax, eax
        test rsi, rsi
        je checkers_LBB96_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[rdi + 216], 0
        je checkers_LBB96_4
        mov rcx, rsi
        mov esi, dword[rsi + 44]
        mov edx, dword[rcx + 48]
        mov ecx, esi
        or ecx, edx
        js checkers_LBB96_4
        mov r14d, dword[rbx + 16]
        mov r15d, dword[rbx + 20]
        mov rdi, rbx
        call _ZN8TChBoard6ResizeEii
        xor r14d, dword[rbx + 16]
        xor r15d, dword[rbx + 20]
        xor eax, eax
        or r15d, r14d
        setne al
checkers_LBB96_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
checkers_LBB96_5:
        ret
        align 2, 0x90
_ZN14TKlbrGraphDraw9DrawClearEv:
        push rbp
        mov rbp, rsp
        xor eax, eax
checkers_LBB97_1:
        movsxd rcx, dword[rdi + 44]
        movsxd rdx, dword[rdi + 48]
        imul rdx, rcx
        cmp rax, rdx
        jge checkers_LBB97_2
        mov rcx, qword[pixels]
        mov dword[rcx + 4*rax], 16777215
        inc rax
        jmp checkers_LBB97_1
checkers_LBB97_2:
        mov byte[rdi + 56], 1
        push 1
        pop rax
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard10ResizeDrawEP14TKlbrGraphDrawii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rsi
        mov r14, rdi
        movsd xmm0, qword[rdi + 16]
        movapd dqword[rbp - 32], xmm0
        mov esi, edx
        mov edx, ecx
        call _ZN8TChBoard6ResizeEii
        xor eax, eax
        test rbx, rbx
        je checkers_LBB98_3
        movq xmm0, qword[r14 + 16]
        pcmpeqd xmm0, dqword[rbp - 32]
        pshufd xmm0, xmm0, 80
        movmskpd ecx, xmm0
        cmp ecx, 3
        je checkers_LBB98_3
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
        push 1
        pop rax
checkers_LBB98_3:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
checkers_LCPI99_0:
        dq 0x3fe0000000000000
        align 2, 0x90
_ZNK8TChBoard13CurPointClearEP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je checkers_LBB99_1
        mov dword[rsi + 40], 16777215
        cvtsi2sd xmm0, dword[rdi + 204]
        movsd xmm2, qword[checkers_LCPI99_0]
        addsd xmm0, xmm2
        movsd xmm3, qword[rdi + 8]
        cvtsi2sd xmm1, dword[rdi + 208]
        mulsd xmm0, xmm3
        addsd xmm1, xmm2
        mulsd xmm1, xmm3
        xor edx, edx
        pop rbp
        jmp _ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi
checkers_LBB99_1:
        pop rbp
        ret
        align 16
checkers_LCPI100_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
checkers_LCPI100_1:
        dq 0x4020000000000000
        align 2, 0x90
_ZN8TChBoard10MouseClickEP14TKlbrGraphDrawii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 64]
        mov rdi, r15
        mov rsi, r14
        call _ZNK8TChBoard7WinToPlEii
        movsd xmm3, qword[r15]
        movsd xmm0, qword[r14]
        movapd xmm1, dqword[checkers_LCPI100_0]
        xorpd xmm1, xmm0
        push -1
        pop r15
        ucomisd xmm1, xmm3
        ja checkers_LBB100_14
        movsd xmm2, qword[rbp - 56]
        ucomisd xmm1, xmm2
        ja checkers_LBB100_14
        movsd xmm1, qword[r14 + 8]
        mulsd xmm1, qword[checkers_LCPI100_1]
        addsd xmm0, xmm1
        ucomisd xmm3, xmm0
        ja checkers_LBB100_14
        ucomisd xmm2, xmm0
        ja checkers_LBB100_14
        movsd qword[rbp - 40], xmm3
        movsd qword[rbp - 48], xmm2
        cmp dword[r14 + 204], 0
        js checkers_LBB100_7
        cmp dword[r14 + 208], 0
        js checkers_LBB100_7
        mov rdi, r14
        mov rsi, rbx
        call _ZNK8TChBoard13CurPointClearEP14TKlbrGraphDraw
        or qword[r14 + 204], -1
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB100_7:
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard13ResetTextLineEP14TKlbrGraphDraw
        xor r15d, r15d
        push 1
        pop r12
        mov rdi, r14
        mov rsi, rbx
        xor edx, edx
        mov ecx, r12d
        call _ZN8TChBoard8AutoMoveEP14TKlbrGraphDrawii
        test eax, eax
        je checkers_LBB100_9
        push 3
        pop r15
checkers_LBB100_14:
        mov eax, r15d
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB100_9:
        mov rdi, r14
        call _ZNK8TChBoard13CanPlayerMoveEv
        test eax, eax
        je checkers_LBB100_14
        movsd xmm0, qword[r14 + 8]
        movsd xmm2, qword[rbp - 40]
        divsd xmm2, xmm0
        cvttsd2si rdx, xmm2
        cvtsi2sd xmm1, rdx
        xor eax, eax
        ucomisd xmm1, xmm2
        seta al
        movsd xmm1, qword[rbp - 48]
        divsd xmm1, xmm0
        cvttsd2si rcx, xmm1
        cvtsi2sd xmm0, rcx
        sub edx, eax
        xor eax, eax
        ucomisd xmm0, xmm1
        seta sil
        cmp edx, 7
        ja checkers_LBB100_14
        mov al, sil
        sub ecx, eax
        cmp ecx, 7
        ja checkers_LBB100_14
        lea eax, [rcx + rdx]
        mov r15d, r12d
        test al, 1
        je checkers_LBB100_14
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard5CMoveEP14TKlbrGraphDrawii
        mov r15d, eax
        or r15d, 2
        jmp checkers_LBB100_14
        align 2, 0x90
_ZN8TChBoard8AutoMoveEP14TKlbrGraphDrawii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov dword[rbp - 44], ecx
        mov r15, rsi
        mov r14, rdi
        mov eax, dword[rdi + 300]
        or eax, dword[rdi + 212]
        jne checkers_LBB101_3
        mov eax, dword[r14 + 260]
        add eax, -2
        cmp dword[r14 + 296], eax
        jge checkers_LBB101_6
        mov dword[r14 + 296], eax
        mov rdi, r14
        call _ZN8TChBoard9RenewMPosEv
        push 1
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call _ZN8TChBoard9SetNoMoveEP14TKlbrGraphDrawi
        push 2
        pop rbx
        jmp checkers_LBB101_5
checkers_LBB101_3:
        xor ebx, ebx
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
checkers_LBB101_4:
        call _ZN8TChBoard9SetNoMoveEP14TKlbrGraphDrawi
checkers_LBB101_5:
        mov eax, ebx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB101_6:
        mov r12d, edx
        lea rbx, [r14 + 96]
        push -1
        pop rsi
        mov rdi, rbx
        call _ZNK8Position9AllCanEatEi
        test eax, eax
        jne checkers_LBB101_8
        push -1
        pop rsi
        mov rdi, rbx
        call _ZNK8Position10AllCanMoveEi
        test eax, eax
        je checkers_LBB101_27
checkers_LBB101_8:
        lea r13, [r14 + 232]
        cmp dword[rbp - 44], 0
        jle checkers_LBB101_11
        push -1
        pop rsi
        mov rdi, r13
        call _ZN9PlayWrite6IsDrawEi
        test eax, eax
        je checkers_LBB101_11
        mov dword[r14 + 212], 5
        jmp checkers_LBB101_28
checkers_LBB101_11:
        movsx rax, byte[r14 + 128]
        cmp qword[r14 + 8*rax + 264], 0
        je checkers_LBB101_26
        mov eax, dword[r14 + 204]
        mov ecx, dword[r14 + 208]
        mov dword[rbp - 52], eax
        mov dword[rbp - 48], ecx
        or eax, ecx
        js checkers_LBB101_16
        test r15, r15
        je checkers_LBB101_15
        mov rdi, r14
        mov rsi, r15
        call _ZNK8TChBoard13CurPointClearEP14TKlbrGraphDraw
checkers_LBB101_15:
        or qword[r14 + 204], -1
checkers_LBB101_16:
        mov qword[rbp - 72], r13
        mov qword[rbp - 80], rbx
        mov qword[rbp - 88], r15
        xor eax, eax
        mov byte[r14 + 136], al
        mov byte[r14 + 168], al
        mov byte[r14 + 200], al
        lea r13, [rbp - 120]
        xor esi, esi
        mov dword[rbp - 56], r12d
checkers_LBB101_17:
        test r12d, r12d
        sete al
        movsx rdx, byte[r14 + 128]
        cmp esi, r12d
        setl cl
        cmp qword[r14 + 8*rdx + 264], 0
        je checkers_LBB101_29
        or al, cl
        je checkers_LBB101_29
        mov dword[rbp - 60], esi
        lea rbx, [rbp - 153]
        mov rdi, rbx
        call _ZN8Position4InitEv
        mov rdi, rbx
        mov rsi, qword[rbp - 80]
        call _ZN8PositionaSERKS_
        mov byte[rbp - 120], 0
        mov r15, qword[rbp - 72]
        mov rdi, r15
        mov rsi, r13
        xor edx, edx
        call _ZNK9PlayWrite8GetMoveLEPhi
        mov dword[r14 + 228], 1
        movsx rax, byte[r14 + 128]
        mov rdi, qword[r14 + 8*rax + 264]
        mov rax, qword[rdi]
        mov rsi, rbx
        call qword[rax + 8]
        test eax, eax
        je checkers_LBB101_30
        mov rdi, r15
        mov rbx, r13
        mov rsi, r13
        call _ZN9PlayWrite3AddEPKh
        test eax, eax
        jne checkers_LBB101_31
        mov eax, dword[r14 + 260]
        add eax, -2
        mov dword[r14 + 296], eax
        xor eax, eax
        mov byte[r14 + 136], al
        mov byte[r14 + 168], al
        mov byte[r14 + 200], al
        mov rdi, r14
        call _ZN8TChBoard9RenewMPosEv
        mov rdi, r14
        call _ZN8TChBoard10PrintLMoveEv
        mov r13, qword[rbp - 80]
        mov rdi, r13
        push -1
        pop r15
        mov esi, r15d
        call _ZNK8Position9AllCanEatEi
        test eax, eax
        jne checkers_LBB101_23
        mov rdi, r13
        mov esi, r15d
        call _ZNK8Position10AllCanMoveEi
        test eax, eax
        je checkers_LBB101_34
checkers_LBB101_23:
        cmp dword[rbp - 44], 0
        js checkers_LBB101_25
        mov rdi, qword[rbp - 72]
        mov esi, r15d
        call _ZN9PlayWrite6IsDrawEi
        test eax, eax
        jne checkers_LBB101_33
checkers_LBB101_25:
        mov esi, dword[rbp - 60]
        inc esi
        mov r13, rbx
        mov r12d, dword[rbp - 56]
        jmp checkers_LBB101_17
checkers_LBB101_26:
        xor ebx, ebx
        jmp checkers_LBB101_5
checkers_LBB101_27:
        movsx eax, byte[r14 + 128]
        push 2
        pop rcx
        sub ecx, eax
        mov dword[r14 + 212], ecx
checkers_LBB101_28:
        push 3
        pop rbx
        mov rdi, r14
        mov rsi, r15
        mov edx, ebx
        call _ZN8TChBoard9ChangeTLTEP14TKlbrGraphDrawNS_12TextLineTypeE
        push 1
        pop rdx
        mov rdi, r14
        mov rsi, r15
        jmp checkers_LBB101_4
checkers_LBB101_29:
        mov eax, dword[r14 + 212]
        jmp checkers_LBB101_35
checkers_LBB101_30:
        mov dword[r14 + 228], 5
        jmp checkers_LBB101_32
checkers_LBB101_31:
        mov dword[r14 + 228], 6
checkers_LBB101_32:
        movsx ecx, byte[r14 + 128]
        push 4
        pop rax
        sub eax, ecx
        mov dword[r14 + 212], eax
        jmp checkers_LBB101_35
checkers_LBB101_33:
        mov dword[r14 + 212], 5
        mov dword[r14 + 228], 3
        push 5
        pop rax
        jmp checkers_LBB101_35
checkers_LBB101_34:
        movsx ecx, byte[r14 + 128]
        push 2
        pop rax
        sub eax, ecx
        mov dword[r14 + 212], eax
        mov dword[r14 + 228], 3
checkers_LBB101_35:
        test eax, eax
        mov r15, qword[rbp - 88]
        jne checkers_LBB101_37
        mov dword[r14 + 228], 1
        mov eax, dword[rbp - 52]
        mov dword[r14 + 204], eax
        mov eax, dword[rbp - 48]
        mov dword[r14 + 208], eax
checkers_LBB101_37:
        push 1
        pop rbx
        test r15, r15
        je checkers_LBB101_5
        mov rdi, r15
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, r15
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
        jmp checkers_LBB101_5
        align 2, 0x90
_ZNK8TChBoard13CanPlayerMoveEv:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 212]
        xor eax, eax
        or ecx, dword[rdi + 300]
        jne checkers_LBB102_2
        movsx rcx, byte[rdi + 128]
        xor eax, eax
        cmp qword[rdi + 8*rcx + 264], 0
        sete al
checkers_LBB102_2:
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard5CMoveEP14TKlbrGraphDrawii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, ecx
        mov r12d, edx
        mov rbx, rsi
        mov r14, rdi
        push 1
        pop r15
        xor edx, edx
        mov ecx, r15d
        call _ZN8TChBoard8AutoMoveEP14TKlbrGraphDrawii
        test eax, eax
        jne checkers_LBB103_28
        mov rdi, r14
        call _ZNK8TChBoard13CanPlayerMoveEv
        test eax, eax
        je checkers_LBB103_2
        cmp dword[r14 + 212], 0
        jne checkers_LBB103_6
        cmp dword[r14 + 228], 1
        je checkers_LBB103_6
        push 1
        pop rdx
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard9ChangeTLTEP14TKlbrGraphDrawNS_12TextLineTypeE
checkers_LBB103_6:
        push 2
        pop rcx
        mov eax, r12d
        cdq
        idiv ecx
        lea edx, [rax + 4*r13]
        movzx eax, byte[r14 + 136]
        add r13d, r12d
        test rax, rax
        je checkers_LBB103_25
        test r13b, 1
        je checkers_LBB103_9
        lea r13, [r14 + 136]
        movzx eax, byte[r13 + rax]
        cmp edx, eax
        jne checkers_LBB103_10
checkers_LBB103_9:
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard6UnMoveEP14TKlbrGraphDraw
        jmp checkers_LBB103_28
checkers_LBB103_25:
        test r13b, 1
        je checkers_LBB103_2
        lea rdi, [r14 + 96]
        mov esi, edx
        mov r12d, edx
        call _ZN8Position7AChCellEi
        cmp eax, 1
        jne checkers_LBB103_11
        mov byte[r14 + 136], 1
        mov byte[r14 + 137], r12b
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
        jmp checkers_LBB103_28
checkers_LBB103_10:
        lea rcx, [rbp - 44]
        mov dword[rcx], 1
        lea rdi, [r14 + 96]
        mov rsi, r13
        mov r15d, edx
        call _ZN8Position5AMoveEPKhiRi
        test eax, eax
        js checkers_LBB103_11
        cmp eax, 31
        ja checkers_LBB103_14
        mov cl, byte[r14 + 168]
        inc cl
        mov byte[r14 + 168], cl
        movzx ecx, cl
        mov byte[r14 + rcx + 168], al
checkers_LBB103_14:
        mov al, byte[r14 + 136]
        inc al
        mov byte[r14 + 136], al
        movzx eax, al
        mov edi, r15d
        mov byte[r14 + rax + 136], dil
        mov al, 1
        cmp byte[r14 + 200], 0
        jne checkers_LBB103_16
        movzx eax, byte[r14 + 137]
        movsx esi, byte[r14 + rax + 96]
        call _ZN8Position7BecameDEic
        test eax, eax
        setne al
checkers_LBB103_16:
        mov byte[r14 + 200], al
        cmp dword[rbp - 44], 0
        je checkers_LBB103_17
        test rbx, rbx
        je checkers_LBB103_24
checkers_LBB103_23:
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB103_24:
        push 1
        pop r15
        jmp checkers_LBB103_28
checkers_LBB103_11:
        mov esi, eax
        call _ZNK8TChBoard11GetTLTfromAEi
        mov rdi, r14
        mov rsi, rbx
        mov edx, eax
checkers_LBB103_19:
        call _ZN8TChBoard9ChangeTLTEP14TKlbrGraphDrawNS_12TextLineTypeE
checkers_LBB103_2:
        xor r15d, r15d
checkers_LBB103_28:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB103_17:
        lea rdi, [r14 + 232]
        mov rsi, r13
        call _ZN9PlayWrite3AddEPKh
        test eax, eax
        je checkers_LBB103_20
        push 4
        pop rdx
        mov rdi, r14
        mov rsi, rbx
        jmp checkers_LBB103_19
checkers_LBB103_20:
        mov eax, dword[r14 + 260]
        add eax, -2
        mov dword[r14 + 296], eax
        xor eax, eax
        mov byte[r14 + 136], al
        mov byte[r14 + 168], al
        mov byte[r14 + 200], al
        mov rdi, r14
        call _ZN8TChBoard9RenewMPosEv
        mov rdi, r14
        call _ZN8TChBoard10PrintLMoveEv
        push 1
        pop r15
        mov rdi, r14
        mov rsi, rbx
        xor edx, edx
        mov ecx, r15d
        call _ZN8TChBoard8AutoMoveEP14TKlbrGraphDrawii
        test rbx, rbx
        je checkers_LBB103_28
        test eax, eax
        je checkers_LBB103_23
        jmp checkers_LBB103_28
        align 8
checkers_LCPI104_0:
        dq 0x4010000000000000
checkers_LCPI104_1:
        dq 0x4020000000000000
checkers_LCPI104_3:
        dq 0x3fe0000000000000
checkers_LCPI104_4:
        dq 0x3ff0000000000000
        align 16
checkers_LCPI104_2:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 2, 0x90
_ZN8TChBoard10GetKeySideENS_4PKeyE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, esi
        lea eax, [rbx - 6]
        cmp eax, -4
        jae checkers_LBB104_1
checkers_LBB104_28:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB104_1:
        mov r14, rdi
        movsd xmm0, qword[rdi + 8]
        mulsd xmm0, qword[checkers_LCPI104_0]
        lea rdi, [rbp - 48]
        xorps xmm1, xmm1
        mov rsi, r14
        call _ZNK8TChBoard7PlToWinEdd
        movsd xmm1, qword[r14 + 8]
        movapd xmm0, xmm1
        mulsd xmm0, qword[checkers_LCPI104_0]
        mulsd xmm1, qword[checkers_LCPI104_1]
        lea r12, [rbp - 72]
        mov rdi, r12
        mov rsi, r14
        call _ZNK8TChBoard7PlToWinEdd
        movsd xmm1, qword[r14 + 8]
        mulsd xmm1, qword[checkers_LCPI104_0]
        lea r13, [rbp - 64]
        xorpd xmm0, xmm0
        mov rdi, r13
        mov rsi, r14
        call _ZNK8TChBoard7PlToWinEdd
        movsd xmm1, qword[r14 + 8]
        movsd xmm0, qword[checkers_LCPI104_1]
        mulsd xmm0, xmm1
        mulsd xmm1, qword[checkers_LCPI104_0]
        lea r15, [rbp - 56]
        mov rdi, r15
        mov rsi, r14
        call _ZNK8TChBoard7PlToWinEdd
        lea rax, [rbp - 48]
        mov edi, dword[rax]
        mov r9d, dword[rax + 4]
        mov r8d, dword[r12]
        mov r10d, dword[r12 + 4]
        mov eax, dword[r13]
        mov ecx, dword[r13 + 4]
        mov esi, dword[r15]
        mov edx, dword[r15 + 4]
        mov r11d, edi
        neg r11d
        seto r11b
        mov r14d, r9d
        neg r14d
        seto r14b
        or r14b, r11b
        mov r11d, r8d
        neg r11d
        seto r11b
        mov r15d, r10d
        neg r15d
        seto r15b
        or r15b, r11b
        or r15b, r14b
        jne checkers_LBB104_4
        sub r9d, r10d
        cvtsi2sd xmm1, r9d
        sub edi, r8d
        cvtsi2sd xmm0, edi
        movapd xmm2, dqword[checkers_LCPI104_2]
        movapd xmm4, xmm0
        andpd xmm4, xmm2
        movsd xmm3, qword[checkers_LCPI104_3]
        ucomisd xmm3, xmm4
        jbe checkers_LBB104_5
        andpd xmm2, xmm1
        ucomisd xmm3, xmm2
        jbe checkers_LBB104_5
checkers_LBB104_4:
        movsd xmm1, qword[checkers_LCPI104_4]
        xorpd xmm0, xmm0
checkers_LBB104_5:
        mov edi, eax
        neg edi
        seto dil
        mov r8d, ecx
        neg r8d
        seto r8b
        or r8b, dil
        mov edi, esi
        neg edi
        seto dil
        mov r9d, edx
        neg r9d
        seto r9b
        or r9b, dil
        or r9b, r8b
        jne checkers_LBB104_8
        sub eax, esi
        sub ecx, edx
        cvtsi2sd xmm3, eax
        cvtsi2sd xmm2, ecx
        movapd xmm4, dqword[checkers_LCPI104_2]
        movapd xmm6, xmm3
        andpd xmm6, xmm4
        movsd xmm5, qword[checkers_LCPI104_3]
        ucomisd xmm5, xmm6
        jbe checkers_LBB104_9
        andpd xmm4, xmm2
        ucomisd xmm5, xmm4
        jbe checkers_LBB104_9
checkers_LBB104_8:
        xorpd xmm2, xmm2
        movsd xmm3, qword[checkers_LCPI104_4]
checkers_LBB104_9:
        unpcklpd xmm0, xmm3
        movapd xmm4, dqword[checkers_LCPI104_2]
        movapd xmm5, xmm0
        andpd xmm5, xmm4
        movapd xmm3, xmm1
        unpcklpd xmm3, xmm2
        andpd xmm3, xmm4
        addpd xmm3, xmm5
        divpd xmm0, xmm3
        andpd xmm4, xmm0
        pshufd xmm5, xmm4, 238
        ucomisd xmm5, xmm4
        jae checkers_LBB104_10
        unpckhpd xmm3, xmm3
        divsd xmm2, xmm3
        cmp ebx, 5
        je checkers_LBB104_26
        cmp ebx, 3
        je checkers_LBB104_23
        cmp ebx, 4
        jne checkers_LBB104_22
        xorpd xmm0, xmm0
        xor ebx, ebx
        ucomisd xmm2, xmm0
        jmp checkers_LBB104_25
checkers_LBB104_10:
        divsd xmm1, xmm3
        cmp ebx, 5
        je checkers_LBB104_17
        cmp ebx, 3
        je checkers_LBB104_14
        cmp ebx, 4
        jne checkers_LBB104_13
        xorpd xmm0, xmm0
        xor ebx, ebx
        ucomisd xmm1, xmm0
        jmp checkers_LBB104_16
checkers_LBB104_23:
        xorpd xmm1, xmm1
        xor ebx, ebx
        ucomisd xmm0, xmm1
        jmp checkers_LBB104_18
checkers_LBB104_14:
        unpckhpd xmm0, xmm0
        xorpd xmm1, xmm1
        xor ebx, ebx
        ucomisd xmm0, xmm1
        jmp checkers_LBB104_27
checkers_LBB104_26:
        xorpd xmm0, xmm0
        xor ebx, ebx
        ucomisd xmm2, xmm0
checkers_LBB104_27:
        seta bl
        xor ebx, 3
        jmp checkers_LBB104_28
checkers_LBB104_17:
        xorpd xmm0, xmm0
        xor ebx, ebx
        ucomisd xmm1, xmm0
checkers_LBB104_18:
        seta bl
        xor ebx, 5
        jmp checkers_LBB104_28
checkers_LBB104_22:
        xorpd xmm1, xmm1
        xor ebx, ebx
        ucomisd xmm0, xmm1
checkers_LBB104_16:
        seta bl
        or ebx, 4
        jmp checkers_LBB104_28
checkers_LBB104_13:
        unpckhpd xmm0, xmm0
        xorpd xmm1, xmm1
        xor ebx, ebx
        ucomisd xmm0, xmm1
checkers_LBB104_25:
        seta bl
        or ebx, 2
        jmp checkers_LBB104_28
        align 2, 0x90
_ZN8TChBoard9PKeyEventEP14TKlbrGraphDrawNS_4PKeyE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, edx
        mov r14, rsi
        mov r15, rdi
        call _ZN8TChBoard13ResetTextLineEP14TKlbrGraphDraw
        xor r12d, r12d
        push 1
        pop rbx
        mov rdi, r15
        mov rsi, r14
        xor edx, edx
        mov ecx, ebx
        call _ZN8TChBoard8AutoMoveEP14TKlbrGraphDrawii
        test eax, eax
        je checkers_LBB105_2
        push 3
        pop r12
        jmp checkers_LBB105_24
checkers_LBB105_2:
        mov rdi, r15
        call _ZNK8TChBoard13CanPlayerMoveEv
        test eax, eax
        je checkers_LBB105_24
        mov rdi, r15
        mov esi, r13d
        call _ZN8TChBoard10GetKeySideENS_4PKeyE
        mov edx, dword[r15 + 204]
        test edx, edx
        js checkers_LBB105_5
        mov r13d, eax
        mov ecx, dword[r15 + 208]
        mov eax, ecx
        or eax, edx
        cmp eax, 8
        jae checkers_LBB105_5
        cmp r13d, 1
        jne checkers_LBB105_8
        mov rdi, r15
        mov rsi, r14
        call _ZN8TChBoard5CMoveEP14TKlbrGraphDrawii
        mov r12d, eax
        or r12d, 2
        jmp checkers_LBB105_24
checkers_LBB105_5:
        mov rax, 17179869188
        mov qword[r15 + 204], rax
checkers_LBB105_23:
        mov rdi, r15
        mov rsi, r14
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
        mov r12d, ebx
checkers_LBB105_24:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB105_8:
        test r14, r14
        je checkers_LBB105_11
        mov rdi, r15
        mov rsi, r14
        call _ZN8TChBoard11CheckResizeEP14TKlbrGraphDraw
        test eax, eax
        je checkers_LBB105_11
        mov rdi, r14
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r15
        mov rsi, r14
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB105_11:
        cmp r13d, 5
        je checkers_LBB105_21
        cmp r13d, 3
        je checkers_LBB105_17
        cmp r13d, 4
        je checkers_LBB105_19
        cmp r13d, 2
        jne checkers_LBB105_24
        cmp dword[r15 + 204], 0
        je checkers_LBB105_24
        mov rdi, r15
        mov rsi, r14
        call _ZNK8TChBoard13CurPointClearEP14TKlbrGraphDraw
        dec dword[r15 + 204]
        jmp checkers_LBB105_23
checkers_LBB105_17:
        cmp dword[r15 + 204], 7
        je checkers_LBB105_24
        mov rdi, r15
        mov rsi, r14
        call _ZNK8TChBoard13CurPointClearEP14TKlbrGraphDraw
        inc dword[r15 + 204]
        jmp checkers_LBB105_23
checkers_LBB105_19:
        cmp dword[r15 + 208], 0
        je checkers_LBB105_24
        mov rdi, r15
        mov rsi, r14
        call _ZNK8TChBoard13CurPointClearEP14TKlbrGraphDraw
        dec dword[r15 + 208]
        jmp checkers_LBB105_23
checkers_LBB105_21:
        cmp dword[r15 + 208], 7
        je checkers_LBB105_24
        mov rdi, r15
        mov rsi, r14
        call _ZNK8TChBoard13CurPointClearEP14TKlbrGraphDraw
        inc dword[r15 + 208]
        jmp checkers_LBB105_23
        align 2, 0x90
_ZN8TChBoard6UnMoveEP14TKlbrGraphDraw:
        xor eax, eax
        mov byte[rdi + 136], al
        mov byte[rdi + 168], al
        mov byte[rdi + 200], al
        test rsi, rsi
        je checkers_LBB106_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB106_1:
        ret
        align 2, 0x90
_ZNK8TChBoard11GetTLTfromAEi:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        jns checkers_LBB107_1
        cmp esi, -15
        je checkers_LBB107_24
        cmp esi, -14
        je checkers_LBB107_18
        cmp esi, -13
        je checkers_LBB107_30
        cmp esi, -12
        je checkers_LBB107_29
        cmp esi, -11
        je checkers_LBB107_23
        cmp esi, -10
        je checkers_LBB107_20
        cmp esi, -9
        je checkers_LBB107_17
        cmp esi, -8
        je checkers_LBB107_19
        cmp esi, -7
        je checkers_LBB107_28
        cmp esi, -6
        je checkers_LBB107_25
        cmp esi, -5
        je checkers_LBB107_22
        cmp esi, -4
        je checkers_LBB107_21
        cmp esi, -2
        je checkers_LBB107_26
        cmp esi, -3
        jne checkers_LBB107_31
        push 8
        jmp checkers_LBB107_27
checkers_LBB107_17:
        push 14
        jmp checkers_LBB107_27
checkers_LBB107_18:
        push 19
        jmp checkers_LBB107_27
checkers_LBB107_19:
        push 13
        jmp checkers_LBB107_27
checkers_LBB107_20:
        push 15
        jmp checkers_LBB107_27
checkers_LBB107_21:
        push 9
        jmp checkers_LBB107_27
checkers_LBB107_22:
        push 11
        jmp checkers_LBB107_27
checkers_LBB107_23:
        push 16
        jmp checkers_LBB107_27
checkers_LBB107_24:
        push 20
        jmp checkers_LBB107_27
checkers_LBB107_25:
        push 10
        jmp checkers_LBB107_27
checkers_LBB107_26:
        push 7
        jmp checkers_LBB107_27
checkers_LBB107_28:
        push 12
        jmp checkers_LBB107_27
checkers_LBB107_29:
        push 17
        jmp checkers_LBB107_27
checkers_LBB107_30:
        push 18
        jmp checkers_LBB107_27
checkers_LBB107_31:
        push 4
checkers_LBB107_27:
        pop rax
checkers_LBB107_1:
        pop rbp
        ret
        align 2, 0x90
_ZNK8TChBoard12GetSimpleTLTEv:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 212], 0
        je checkers_LBB108_2
        mov eax, dword[rdi + 260]
        add eax, -2
        cmp dword[rdi + 296], eax
        jge checkers_LBB108_3
checkers_LBB108_2:
        push 1
        jmp checkers_LBB108_4
checkers_LBB108_3:
        push 3
checkers_LBB108_4:
        pop rax
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard10PrintLMoveEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdi
        lea rdi, [rbp - 105]
        call _ZN8Position4InitEv
        lea r15, [rbx + 232]
        lea r14, [rbp - 72]
        mov rdi, r15
        mov rsi, r14
        xor edx, edx
        call _ZNK9PlayWrite8GetMoveLEPhi
        test eax, eax
        js checkers_LBB109_3
        lea r12, [rbp - 105]
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, r12
        call _ZNK9PlayWrite7GetPosLER8Positioni
        push 11
        pop r15
        mov rdi, r12
        mov rsi, r14
        mov edx, r15d
        call _ZNK8Position10GetLenMvExEPKhi
        movsxd rdi, eax
        call _ZL8allocatem
        mov r13, rax
        mov rdi, r12
        mov rsi, r14
        mov rdx, rax
        mov ecx, r15d
        call _ZNK8Position9WriteMvExEPKhPci
        mov rdi, r13
        call _ZdlPv
        cmp dword[rbx + 308], 0
        jne checkers_LBB109_3
        mov rdi, rbx
        call _ZN8TChBoard13ReinitHistoryEv
checkers_LBB109_3:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK9PlayWrite8GetMoveLEPhi:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 28]
        sub eax, edx
        add eax, -2
        mov edx, eax
        pop rbp
        jmp _ZNK9PlayWrite7GetMoveEPhi
        align 2, 0x90
_ZNK8Position10GetLenMvExEPKhi:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor edx, edx
        pop rbp
        jmp _ZNK8Position9WriteMvExEPKhPci
        align 2, 0x90
_ZN8TChBoard13ReinitHistoryEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [rdi + 232]
        call _ZNK8THistory4PlayERK9PlayWrite
        mov dword[rbx + 308], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN8Position7BecameDEic:
        push rbp
        mov rbp, rsp
        cmp sil, 1
        sete al
        mov ecx, edi
        and ecx, -4
        cmp ecx, 28
        sete cl
        and cl, al
        cmp sil, 2
        sete al
        add edi, 3
        cmp edi, 7
        setb dl
        and dl, al
        or dl, cl
        movzx eax, dl
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard9RenewMPosEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        add rdi, 232
        mov edx, dword[rbx + 296]
        add rbx, 96
        mov rsi, rbx
        call _ZNK9PlayWrite6GetPosER8Positioni
        test eax, eax
        js checkers_LBB114_2
        add rsp, 8
        pop rbx
        pop rbp
        ret
checkers_LBB114_2:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN8Position4InitEv
        align 2, 0x90
_ZN8TChBoard9SetNoMoveEP14TKlbrGraphDrawi:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        test edx, edx
        jne checkers_LBB115_5
        cmp dword[r14 + 204], 0
        jns checkers_LBB115_5
        cmp dword[r14 + 208], 0
        jns checkers_LBB115_5
        cmp byte[r14 + 136], 0
        jne checkers_LBB115_5
        cmp byte[r14 + 168], 0
        je checkers_LBB115_6
checkers_LBB115_5:
        or qword[r14 + 204], -1
        xor eax, eax
        mov byte[r14 + 136], al
        mov byte[r14 + 168], al
        mov byte[r14 + 200], al
        test rbx, rbx
        je checkers_LBB115_6
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB115_6:
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
checkers_LCPI116_0:
        dq 0x3fd999999999999a
checkers_LCPI116_1:
        dq 0x3fdccccccccccccd
checkers_LCPI116_2:
        dq 0x4020000000000000
        align 16
checkers_LCPI116_3:
        dq 0xbfe0000000000000
        dq 0x4020000000000000
checkers_LCPI116_4:
        dq 0x8000000000000000
        dq 0x8000000000000000
checkers_LCPI116_5:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 2, 0x90
_ZNK8TChBoard9DrawTimerEP14TKlbrGraphDrawdi:
        test rsi, rsi
        je checkers_LBB116_25
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r15d, edx
        mov rbx, rsi
        mov r14, rdi
        test edx, edx
        mov eax, 16777215
        cmove eax, edx
        mov dword[rsi + 40], eax
        cmp byte[rdi + 128], 1
        movupd xmm2, dqword[rdi]
        movsd xmm7, qword[checkers_LCPI116_0]
        mulsd xmm7, xmm2
        movsd xmm4, qword[checkers_LCPI116_1]
        mulsd xmm4, xmm2
        movapd xmm1, xmm2
        unpckhpd xmm1, xmm2
        mulsd xmm0, xmm1
        movapd xmm3, xmm0
        mulsd xmm3, qword[checkers_LCPI116_2]
        mulpd xmm2, dqword[checkers_LCPI116_3]
        je checkers_LBB116_2
        movapd xmm5, xmm2
        jmp checkers_LBB116_4
checkers_LBB116_2:
        movapd xmm5, xmm2
        unpckhpd xmm5, xmm2
        movapd xmm1, xmm5
        subsd xmm1, xmm3
        subsd xmm5, xmm2
        movapd xmm3, xmm1
checkers_LBB116_4:
        movapd dqword[rbp - 64], xmm5
        movsd qword[rbp - 96], xmm3
        movapd xmm0, xmm3
        subsd xmm0, xmm7
        movsd qword[rbp - 120], xmm0
        movapd xmm1, xmm5
        subsd xmm1, xmm4
        movsd qword[rbp - 88], xmm1
        movapd xmm2, xmm4
        addsd xmm2, xmm3
        movsd qword[rbp - 112], xmm2
        movapd xmm3, xmm7
        addsd xmm3, xmm5
        movsd qword[rbp - 128], xmm3
        mov rdi, r14
        mov rsi, rbx
        movsd qword[rbp - 80], xmm7
        movsd qword[rbp - 48], xmm4
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        movsd xmm4, qword[rbp - 96]
        movapd xmm0, xmm4
        movsd xmm2, qword[rbp - 48]
        subsd xmm0, xmm2
        movsd qword[rbp - 104], xmm0
        movapd xmm1, dqword[rbp - 64]
        addsd xmm2, xmm1
        movapd xmm3, xmm2
        movsd qword[rbp - 48], xmm2
        movsd xmm2, qword[rbp - 80]
        subsd xmm1, xmm2
        movapd dqword[rbp - 64], xmm1
        addsd xmm2, xmm4
        movsd qword[rbp - 80], xmm2
        mov rdi, r14
        mov rsi, rbx
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 120]
        movsd xmm1, qword[rbp - 48]
        movsd xmm2, qword[rbp - 112]
        movaps xmm3, dqword[rbp - 64]
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        mov rdi, r14
        mov rsi, rbx
        movsd xmm0, qword[rbp - 104]
        movsd xmm1, qword[rbp - 128]
        movsd xmm2, qword[rbp - 80]
        movsd xmm3, qword[rbp - 88]
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
        test r15d, r15d
        je checkers_LBB116_24
        and dword[rbx + 40], 0
        push -1
        pop rcx
checkers_LBB116_6:
        cmp ecx, 9
        je checkers_LBB116_24
        mov eax, ecx
        movsd xmm0, qword[r14]
        movsd xmm1, qword[r14 + 8]
        movapd xmm2, xmm1
        mulsd xmm2, qword[checkers_LCPI116_2]
        test ecx, ecx
        js checkers_LBB116_8
        cvtsi2sd xmm3, eax
        mulsd xmm3, xmm1
        jmp checkers_LBB116_10
checkers_LBB116_8:
        movapd xmm3, xmm0
        xorpd xmm3, dqword[checkers_LCPI116_4]
checkers_LBB116_10:
        movapd dqword[rbp - 80], xmm3
        addsd xmm2, xmm0
        lea ecx, [rax + 1]
        movsd qword[rbp - 48], xmm2
        movsd qword[rbp - 64], xmm2
        cmp eax, 8
        je checkers_LBB116_12
        cvtsi2sd xmm2, ecx
        mulsd xmm1, xmm2
        movsd qword[rbp - 64], xmm1
checkers_LBB116_12:
        movapd xmm1, dqword[rbp - 80]
        subsd xmm1, qword[rbp - 96]
        andpd xmm1, dqword[checkers_LCPI116_5]
        ucomisd xmm0, xmm1
        ja checkers_LBB116_14
        movsd xmm1, qword[rbp - 64]
        subsd xmm1, qword[rbp - 96]
        andpd xmm1, dqword[checkers_LCPI116_5]
        ucomisd xmm0, xmm1
        jbe checkers_LBB116_6
checkers_LBB116_14:
        mov dword[rbp - 88], ecx
        test eax, eax
        setns cl
        cmp eax, 8
        setne r12b
        and r12b, cl
        xor r13d, r13d
        xor r15d, r15d
checkers_LBB116_15:
        cmp r13d, -2
        je checkers_LBB116_16
        mov eax, r15d
        or eax, 8
        cmp byte[r14 + 128], 1
        cmovne eax, r13d
        cmp eax, 8
        jbe checkers_LBB116_18
        movsd xmm1, qword[rbp - 48]
        test eax, eax
        jns checkers_LBB116_22
        movsd xmm1, qword[r14]
        xorpd xmm1, dqword[checkers_LCPI116_4]
        jmp checkers_LBB116_22
checkers_LBB116_18:
        test r12b, r12b
        je checkers_LBB116_23
        cvtsi2sd xmm1, eax
        mulsd xmm1, qword[r14 + 8]
checkers_LBB116_22:
        mov rdi, r14
        mov rsi, rbx
        movapd xmm0, dqword[rbp - 80]
        movsd xmm2, qword[rbp - 64]
        movapd xmm3, xmm1
        call _ZNK8TChBoard5LineBEP14TKlbrGraphDrawdddd
checkers_LBB116_23:
        inc r15d
        dec r13d
        jmp checkers_LBB116_15
checkers_LBB116_16:
        mov ecx, dword[rbp - 88]
        jmp checkers_LBB116_6
checkers_LBB116_24:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
checkers_LBB116_25:
        ret
        align 2, 0x90
_ZN8TChBoard11SetCurMoveNEiP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, esi
        mov r13d, dword[rdi + 260]
        lea eax, [r13 - 1]
        add r13d, -2
        cmp esi, eax
        cmovge r12d, r13d
        xor r15d, r15d
        test r12d, r12d
        cmovle r12d, r15d
        cmp dword[rdi + 296], r12d
        je checkers_LBB117_5
        mov rbx, rdx
        mov r14, rdi
        mov dword[rdi + 296], r12d
        call _ZN8TChBoard9RenewMPosEv
        cmp r12d, r13d
        jge checkers_LBB117_3
        xor eax, eax
        mov byte[r14 + 136], al
        mov byte[r14 + 168], al
        mov byte[r14 + 200], al
        or qword[r14 + 204], -1
checkers_LBB117_3:
        mov rdi, r14
        call _ZNK8TChBoard12GetSimpleTLTEv
        mov dword[r14 + 228], eax
        push 1
        pop r15
        test rbx, rbx
        je checkers_LBB117_5
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB117_5:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard7SetPlayERK9PlayWrite:
        xor eax, eax
        cmp dword[rsi + 28], 2
        jl checkers_LBB118_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rsi
        mov rbx, rdi
        lea r14, [rdi + 232]
        mov rdi, r14
        call _ZN9PlayWriteaSERKS_
        xor eax, eax
        mov byte[rbx + 136], al
        mov byte[rbx + 168], al
        mov byte[rbx + 200], al
        or qword[rbx + 204], -1
        mov dword[rbx + 296], -2147483648
        mov esi, dword[r15 + 28]
        dec esi
        mov rdi, rbx
        xor edx, edx
        call _ZN8TChBoard11SetCurMoveNEiP14TKlbrGraphDraw
        lea r15, [rbx + 96]
        push -1
        pop rsi
        mov rdi, r15
        call _ZNK8Position9AllCanEatEi
        test eax, eax
        jne checkers_LBB118_4
        push -1
        pop rsi
        mov rdi, r15
        call _ZNK8Position10AllCanMoveEi
        test eax, eax
        je checkers_LBB118_3
checkers_LBB118_4:
        push -1
        pop rsi
        mov rdi, r14
        call _ZN9PlayWrite6IsDrawEi
        test eax, eax
        je checkers_LBB118_6
        mov dword[rbx + 212], 5
        jmp checkers_LBB118_7
checkers_LBB118_6:
        and dword[rbx + 212], 0
        jmp checkers_LBB118_7
checkers_LBB118_3:
        movsx eax, byte[rbx + 128]
        push 2
        pop rcx
        sub ecx, eax
        mov dword[rbx + 212], ecx
checkers_LBB118_7:
        mov rdi, rbx
        call _ZNK8TChBoard12GetSimpleTLTEv
        mov dword[rbx + 228], eax
        mov dword[rbx + 300], 1
        and dword[rbx + 308], 0
        push 1
        pop rax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
checkers_LBB118_8:
        ret
        align 2, 0x90
_ZN8TChBoard11GoToCurMoveEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        lea r14, [rdi + 96]
        push -1
        pop rsi
        mov rdi, r14
        call _ZNK8Position9AllCanEatEi
        test eax, eax
        jne checkers_LBB119_2
        push -1
        pop rsi
        mov rdi, r14
        call _ZNK8Position10AllCanMoveEi
        test eax, eax
        je checkers_LBB119_4
checkers_LBB119_2:
        lea r14, [rbx + 232]
        mov r15d, dword[rbx + 296]
        inc r15d
        mov rdi, r14
        mov esi, r15d
        call _ZN9PlayWrite6IsDrawEi
        test eax, eax
        jne checkers_LBB119_4
        mov rdi, r14
        mov esi, r15d
        call _ZN9PlayWrite9ClearFromEi
        xor eax, eax
        mov byte[rbx + 136], al
        mov byte[rbx + 168], al
        mov byte[rbx + 200], al
        and dword[rbx + 212], 0
        mov rdi, rbx
        call _ZNK8TChBoard12GetSimpleTLTEv
        mov dword[rbx + 228], eax
        and dword[rbx + 300], 0
checkers_LBB119_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8TXButton4DrawEP14TKlbrGraphDrawiimmmi:
        test rsi, rsi
        je checkers_LBB120_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14d, edx
        mov r15, rsi
        mov r12, rdi
        mov dword[rsi + 40], r8d
        mov ecx, dword[rdi + 12]
        add ecx, edx
        mov rdi, rsi
        mov esi, edx
        mov edx, ebx
        mov r8d, ebx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov r8d, dword[r12 + 16]
        add r8d, ebx
        mov rdi, r15
        mov esi, r14d
        mov edx, ebx
        mov ecx, r14d
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov ecx, dword[r12 + 12]
        add ecx, r14d
        mov r8d, dword[r12 + 16]
        add r8d, ebx
        mov rdi, r15
        mov esi, ecx
        mov edx, ebx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        add ebx, dword[r12 + 16]
        mov ecx, dword[r12 + 12]
        add ecx, r14d
        mov rdi, r15
        mov esi, r14d
        mov edx, ebx
        mov r8d, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZN14TKlbrGraphDraw8DrawLineEiiii
checkers_LBB120_1:
        ret
        align 2, 0x90
_ZN8TXButton9ButtonPntEiiRii:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        mov dword[rcx], eax
        cmp edx, dword[rdi + 16]
        mov ecx, -2147483648
        push 1
        pop rax
        cmovg eax, ecx
        cmp esi, dword[rdi + 12]
        cmovg eax, ecx
        or edx, esi
        cmovs eax, ecx
        pop rbp
        ret
        align 2, 0x90
_ZN10TextButton4DrawEP14TKlbrGraphDrawiimmmi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 64], rcx
        mov qword[rbp - 56], rdx
        mov qword[rbp - 72], rsi
        test rsi, rsi
        je checkers_LBB122_11
        mov r10, rdi
        mov rax, qword[rbp + 16]
        mov qword[rbp - 96], rax
        mov eax, dword[rdi + 24]
        cmp eax, -5
        mov qword[rbp - 48], rdi
        jb checkers_LBB122_5
        mov rax, qword[rbp - 72]
        mov dword[rax + 40], r8d
        xor ecx, ecx
        mov rax, qword[rbp - 56]
        mov r12d, eax
        mov rax, qword[rbp - 64]
        mov r14d, eax
        mov r15, qword[rbp - 72]
checkers_LBB122_3:
        xor eax, eax
        sub eax, dword[r10 + 24]
        cmp ecx, eax
        jge checkers_LBB122_10
        mov rax, qword[rbp - 56]
        lea r13d, [rax + rcx]
        mov rax, qword[rbp - 64]
        lea ebx, [rax + rcx]
        mov qword[rbp - 80], rcx
        mov ecx, dword[r10 + 12]
        add ecx, r12d
        mov rdi, r15
        mov esi, r13d
        mov edx, ebx
        mov r8d, ebx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov rax, qword[rbp - 48]
        mov r8d, dword[rax + 16]
        add r8d, r14d
        mov rdi, r15
        mov esi, r13d
        mov edx, ebx
        mov ecx, r13d
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 12]
        add ecx, r12d
        mov rax, qword[rbp - 48]
        mov r8d, dword[rax + 16]
        add r8d, r14d
        mov rdi, r15
        mov esi, ecx
        mov edx, ebx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 16]
        add edx, r14d
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 12]
        add ecx, r12d
        mov rdi, r15
        mov esi, r13d
        mov r8d, edx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov r10, qword[rbp - 48]
        mov rcx, qword[rbp - 80]
        inc ecx
        dec r14d
        dec r12d
        jmp checkers_LBB122_3
checkers_LBB122_5:
        test eax, eax
        jle checkers_LBB122_9
        cmp dword[rbp + 24], 0
        mov ecx, r8d
        cmove ecx, r9d
        mov dword[rbp - 84], ecx
        cmove r9d, r8d
        mov qword[rbp - 104], r9
        xor edx, edx
        mov rcx, qword[rbp - 56]
        mov r14d, ecx
        mov rcx, qword[rbp - 64]
        mov r13d, ecx
        mov r15, qword[rbp - 72]
checkers_LBB122_7:
        cmp edx, eax
        jge checkers_LBB122_10
        mov eax, dword[rbp - 84]
        mov dword[r15 + 40], eax
        mov rax, qword[rbp - 56]
        lea r12d, [rax + rdx]
        mov rax, qword[rbp - 64]
        lea ebx, [rax + rdx]
        mov ecx, dword[r10 + 12]
        add ecx, r14d
        mov rdi, r15
        mov esi, r12d
        mov qword[rbp - 80], rdx
        mov edx, ebx
        mov r8d, ebx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov rax, qword[rbp - 48]
        mov r8d, dword[rax + 16]
        add r8d, r13d
        mov rdi, r15
        mov esi, r12d
        mov edx, ebx
        mov ecx, r12d
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov rax, qword[rbp - 104]
        mov dword[r15 + 40], eax
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 12]
        add ecx, r14d
        mov rax, qword[rbp - 48]
        mov r8d, dword[rax + 16]
        add r8d, r13d
        mov rdi, r15
        mov esi, ecx
        mov edx, ebx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 16]
        add edx, r13d
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 12]
        add ecx, r14d
        mov rdi, r15
        mov esi, r12d
        mov r8d, edx
        call _ZN14TKlbrGraphDraw8DrawLineEiiii
        mov r10, qword[rbp - 48]
        mov rdx, qword[rbp - 80]
        inc edx
        mov eax, dword[r10 + 24]
        dec r13d
        dec r14d
        jmp checkers_LBB122_7
checkers_LBB122_9:
        mov rdi, r10
        mov rsi, qword[rbp - 72]
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rbp - 64]
        call _ZN8TXButton4DrawEP14TKlbrGraphDrawiimmmi
        mov r10, qword[rbp - 48]
checkers_LBB122_10:
        cmp qword[r10 + 32], 0
        je checkers_LBB122_11
        mov rdi, qword[rbp - 72]
        mov rax, qword[rbp - 96]
        mov dword[rdi + 40], eax
        mov rsi, qword[rbp - 56]
        add esi, 7
        mov eax, dword[r10 + 16]
        add eax, -10
        push 2
        pop rcx
        cdq
        idiv ecx
        mov rdx, qword[rbp - 64]
        add edx, eax
        mov rcx, qword[r10 + 32]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN14TKlbrGraphDraw8DrawTextEiiPKc
checkers_LBB122_11:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN13TXButtonArray5ClearEv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp qword[rdi], 0
        je checkers_LBB123_8
        xor r14d, r14d
checkers_LBB123_2:
        movsxd rax, dword[rbx + 8]
        mov rdi, qword[rbx]
        cmp r14, rax
        jge checkers_LBB123_6
        mov rdi, qword[rdi + 8*r14]
        test rdi, rdi
        je checkers_LBB123_5
        mov rax, qword[rdi]
        call qword[rax + 8]
checkers_LBB123_5:
        inc r14
        jmp checkers_LBB123_2
checkers_LBB123_6:
        test rdi, rdi
        je checkers_LBB123_8
        call _ZdlPv
checkers_LBB123_8:
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN13TXButtonArray6ExtendEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov eax, dword[rdi + 8]
        mov r15d, dword[rdi + 12]
        inc eax
        test esi, esi
        cmovns eax, esi
        cmp r15d, eax
        jge checkers_LBB124_8
        mov rbx, rdi
        mov r14, qword[rdi]
        lea ecx, [rax + rax]
        mov dword[rdi + 12], ecx
        movsxd rcx, ecx
        shl rcx, 3
        test eax, eax
        push -1
        pop rdi
        cmovns rdi, rcx
        call _ZL8allocatem
        mov qword[rbx], rax
        xor eax, eax
checkers_LBB124_2:
        movsxd rcx, dword[rbx + 12]
        cmp rax, rcx
        jge checkers_LBB124_3
        mov rcx, qword[rbx]
        and qword[rcx + 8*rax], 0
        inc rax
        jmp checkers_LBB124_2
checkers_LBB124_3:
        test r14, r14
        je checkers_LBB124_8
        xor eax, eax
        test r15d, r15d
        cmovle r15d, eax
checkers_LBB124_5:
        cmp r15, rax
        je checkers_LBB124_7
        mov rcx, qword[r14 + 8*rax]
        mov rdx, qword[rbx]
        mov qword[rdx + 8*rax], rcx
        inc rax
        jmp checkers_LBB124_5
checkers_LBB124_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB124_7:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZdlPv
        align 2, 0x90
_ZN13TXButtonArray3AddEP8TXButton:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        push -1
        pop rsi
        call _ZN13TXButtonArray6ExtendEi
        mov rax, qword[rbx]
        movsxd rcx, dword[rbx + 8]
        mov rdi, qword[rax + 8*rcx]
        test rdi, rdi
        je checkers_LBB125_2
        mov rax, qword[rdi]
        call qword[rax + 8]
        mov rax, qword[rbx]
        movsxd rcx, dword[rbx + 8]
checkers_LBB125_2:
        mov qword[rax + 8*rcx], r14
        inc dword[rbx + 8]
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN13TXButtonArray3AddEiiiPci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], ecx
        mov r15d, edx
        mov r12d, esi
        mov qword[rbp - 56], rdi
        test r9d, r9d
        setns al
        test r8, r8
        setne cl
        or cl, al
        je checkers_LBB126_1
        mov r13d, r9d
        mov rbx, r8
        push 40
        pop rdi
        call _ZL8allocatem
        mov r14, rax
        mov rdi, rax
        mov esi, r12d
        mov edx, r15d
        mov ecx, dword[rbp - 44]
        mov r8, rbx
        mov r9d, r13d
        call _ZN10TextButtonC2EiiiPci
        jmp checkers_LBB126_3
checkers_LBB126_1:
        push 24
        pop rdi
        call _ZL8allocatem
        mov r14, rax
        lea rax, [_ZTV8TXButton+16]
        mov qword[r14], rax
        mov dword[r14 + 8], r12d
        mov dword[r14 + 12], r15d
        mov eax, dword[rbp - 44]
        mov dword[r14 + 16], eax
        mov dword[r14 + 20], 1
checkers_LBB126_3:
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN13TXButtonArray3AddEP8TXButton
        align 2, 0x90
_ZN10TextButtonC2EiiiPci:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 8], esi
        mov dword[rdi + 12], edx
        mov dword[rdi + 16], ecx
        mov dword[rdi + 20], 1
        lea rax, [_ZTV10TextButton+16]
        mov qword[rdi], rax
        mov dword[rdi + 24], r9d
        mov qword[rdi + 32], r8
        pop rbp
        jmp _ZN10TextButton9CheckDefWEv
        align 2, 0x90
_ZN13TXButtonArray9GetButtonEi:
        push rbp
        mov rbp, rsp
        movsxd rcx, dword[rdi + 8]
        mov rdx, qword[rdi]
        xor edi, edi
checkers_LBB128_1:
        cmp rdi, rcx
        jge checkers_LBB128_2
        mov rax, qword[rdx + 8*rdi]
        test rax, rax
        je checkers_LBB128_6
        cmp dword[rax + 8], esi
        je checkers_LBB128_3
checkers_LBB128_6:
        inc rdi
        jmp checkers_LBB128_1
checkers_LBB128_2:
        xor eax, eax
checkers_LBB128_3:
        pop rbp
        ret
        align 2, 0x90
_ZNK13TXButtonArray9GetFWidthEv:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        mov rdx, qword[rdi]
        mov ecx, dword[rdi + 16]
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        xor edi, edi
checkers_LBB129_1:
        cmp rax, rsi
        je checkers_LBB129_6
        mov r8, qword[rdx + 8*rsi]
        test r8, r8
        je checkers_LBB129_5
        cmp dword[r8 + 20], 0
        jle checkers_LBB129_5
        add edi, dword[r8 + 12]
        add edi, ecx
checkers_LBB129_5:
        inc rsi
        jmp checkers_LBB129_1
checkers_LBB129_6:
        mov eax, edi
        sub eax, ecx
        test edi, edi
        cmove eax, edi
        pop rbp
        ret
        align 2, 0x90
_ZNK13TXButtonArray8GetParamEii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r8d, dword[rdi + 8]
        mov r9, qword[rdi]
        mov edi, dword[rdi + 16]
        xor r10d, r10d
        test r8d, r8d
        cmovle r8d, r10d
        xor eax, eax
        xor ebx, ebx
        xor r11d, r11d
        xor ecx, ecx
checkers_LBB130_1:
        cmp r8, r10
        je checkers_LBB130_8
        mov r14, qword[r9 + 8*r10]
        test r14, r14
        je checkers_LBB130_7
        cmp dword[r14 + 20], 0
        jle checkers_LBB130_7
        mov r12d, dword[r14 + 12]
        lea r15d, [r12 + rbx]
        test ebx, ebx
        setne bl
        cmp r15d, esi
        setg r13b
        and r13b, bl
        cmp r13b, 1
        jne checkers_LBB130_6
        inc eax
        add ecx, r11d
        add ecx, edi
        mov r11d, ecx
        xor ecx, ecx
        mov r15d, r12d
checkers_LBB130_6:
        add r15d, edi
        mov ebx, dword[r14 + 16]
        cmp ecx, ebx
        cmovle ecx, ebx
        mov ebx, r15d
checkers_LBB130_7:
        inc r10
        jmp checkers_LBB130_1
checkers_LBB130_8:
        test ebx, ebx
        je checkers_LBB130_10
        inc eax
        add ecx, r11d
        jmp checkers_LBB130_11
checkers_LBB130_10:
        mov ecx, r11d
        sub ecx, edi
        test r11d, r11d
        cmove ecx, r11d
checkers_LBB130_11:
        test edx, edx
        je checkers_LBB130_14
        mov eax, ecx
        cmp edx, 1
        je checkers_LBB130_14
        push -1
        pop rax
checkers_LBB130_14:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN13TXButtonArray4DrawEP14TKlbrGraphDrawiii:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        and qword[rsp + 8], 0
        mov dword[rsp + 16], 1
        mov qword[rsp], 12632256
        xor r9d, r9d
        call _ZN13TXButtonArray4DrawEP14TKlbrGraphDrawiiimmmi
        add rsp, 32
        pop rbp
        ret
        align 2, 0x90
_ZN13TXButtonArray4DrawEP14TKlbrGraphDrawiiimmmi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 72], r9
        mov dword[rbp - 44], r8d
        mov qword[rbp - 64], rcx
        mov dword[rbp - 48], edx
        mov qword[rbp - 56], rsi
        mov r14, rdi
        cmp dword[rbp + 32], 0
        jne checkers_LBB132_3
        cmp dword[r14 + 20], 0
        js checkers_LBB132_3
        mov dword[r14 + 24], 2
checkers_LBB132_3:
        xor ebx, ebx
        xor edx, edx
        xor r12d, r12d
        xor r15d, r15d
checkers_LBB132_4:
        movsxd rax, dword[r14 + 8]
        cmp rbx, rax
        jge checkers_LBB132_13
        mov rax, qword[r14]
        mov rdi, qword[rax + 8*rbx]
        test rdi, rdi
        je checkers_LBB132_12
        cmp dword[rdi + 20], 0
        jle checkers_LBB132_12
        mov ecx, dword[rdi + 12]
        lea r13d, [rcx + rdx]
        mov eax, dword[r14 + 16]
        test edx, edx
        je checkers_LBB132_8
        cmp r13d, dword[rbp - 44]
        jle checkers_LBB132_11
        add r15d, r12d
        add r15d, eax
        xor edx, edx
        mov r12d, r15d
        xor r15d, r15d
        mov r13d, ecx
        jmp checkers_LBB132_11
checkers_LBB132_8:
        xor edx, edx
checkers_LBB132_11:
        add r13d, eax
        add edx, dword[rbp - 48]
        cmp dword[r14 + 24], 1
        mov rax, qword[rbp - 64]
        lea ecx, [r12 + rax]
        sete al
        mov esi, dword[r14 + 20]
        cmp rbx, rsi
        sete sil
        and sil, al
        movzx eax, sil
        mov r10, qword[rdi]
        mov rsi, qword[rbp - 56]
        mov r8, qword[rbp - 72]
        mov r9, qword[rbp + 16]
        push rax
        push qword[rbp + 24]
        call qword[r10 + 16]
        add rsp, 16
        mov rax, qword[r14]
        mov rax, qword[rax + 8*rbx]
        mov eax, dword[rax + 16]
        cmp r15d, eax
        cmovle r15d, eax
        mov edx, r13d
checkers_LBB132_12:
        inc rbx
        jmp checkers_LBB132_4
checkers_LBB132_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN13TXButtonArray9ButtonPntEiiiRii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 60], ecx
        mov dword[rbp - 56], edx
        mov dword[rbp - 52], esi
        mov rbx, rdi
        mov ecx, dword[rdi + 20]
        test ecx, ecx
        sets dl
        mov edi, r9d
        and edi, -2
        cmp edi, 2
        sete sil
        mov eax, -2147483648
        test sil, dl
        jne checkers_LBB133_18
        mov r14, r8
        mov dword[rbp - 48], edi
        xor r12d, r12d
        xor eax, eax
        xor r10d, r10d
        xor r13d, r13d
        mov dword[rbp - 44], r9d
checkers_LBB133_2:
        movsxd rdx, dword[rbx + 8]
        cmp r12, rdx
        jge checkers_LBB133_17
        mov rdx, qword[rbx]
        mov rdi, qword[rdx + 8*r12]
        test rdi, rdi
        je checkers_LBB133_16
        cmp dword[rdi + 20], 0
        jle checkers_LBB133_16
        mov edx, dword[rdi + 12]
        lea r15d, [rdx + rax]
        mov r11d, dword[rbx + 16]
        test eax, eax
        je checkers_LBB133_8
        cmp r15d, dword[rbp - 60]
        jle checkers_LBB133_9
        add r13d, r10d
        add r13d, r11d
        xor eax, eax
        mov r10d, r13d
        xor r13d, r13d
        mov r15d, edx
        jmp checkers_LBB133_9
checkers_LBB133_8:
        xor eax, eax
checkers_LBB133_9:
        test ecx, ecx
        setns dl
        mov esi, ecx
        cmp r12, rsi
        setne sil
        test dl, sil
        jne checkers_LBB133_15
        mov dword[rbp - 64], r11d
        mov esi, dword[rbp - 52]
        sub esi, eax
        mov edx, dword[rbp - 56]
        mov dword[rbp - 68], r10d
        sub edx, r10d
        mov rax, qword[rdi]
        mov rcx, r14
        mov r8d, r9d
        call qword[rax + 24]
        mov edx, dword[r14]
        cmp edx, -1
        jne checkers_LBB133_12
        mov dword[r14], r12d
        mov edx, r12d
checkers_LBB133_12:
        mov ecx, dword[rbx + 20]
        cmp r12, rcx
        je checkers_LBB133_19
        mov edx, eax
        neg edx
        mov r9d, dword[rbp - 44]
        jno checkers_LBB133_24
        mov rax, qword[rbx]
        mov rdi, qword[rax + 8*r12]
        mov r10d, dword[rbp - 68]
        mov r11d, dword[rbp - 64]
checkers_LBB133_15:
        add r15d, r11d
        mov eax, dword[rdi + 16]
        cmp r13d, eax
        cmovle r13d, eax
        mov eax, r15d
checkers_LBB133_16:
        inc r12
        jmp checkers_LBB133_2
checkers_LBB133_17:
        mov dword[r14], -10
        mov eax, -2147483648
checkers_LBB133_18:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB133_19:
        mov ecx, dword[rbp - 44]
        cmp ecx, 3
        je checkers_LBB133_27
        cmp ecx, 2
        jne checkers_LBB133_18
        mov ecx, eax
        neg ecx
        seto cl
        test edx, edx
        sets dl
        or dl, cl
        mov ecx, dword[rbx + 24]
        cmp dl, 1
        jne checkers_LBB133_30
        cmp ecx, 2
        je checkers_LBB133_18
        mov dword[rbx + 24], 2
        mov dword[r14], -10
        jmp checkers_LBB133_32
checkers_LBB133_24:
        cmp r9d, 1
        jne checkers_LBB133_26
        mov dword[rbx + 20], r12d
        mov dword[rbx + 24], 1
        jmp checkers_LBB133_18
checkers_LBB133_26:
        cmp dword[rbp - 48], 2
        mov ecx, -2147483648
        cmove eax, ecx
        jmp checkers_LBB133_18
checkers_LBB133_27:
        mov ecx, eax
        neg ecx
        jno checkers_LBB133_29
        mov dword[r14], -10
        cmp dword[rbx + 24], 1
        mov ecx, 1000
        mov eax, -2147483648
        cmove eax, ecx
checkers_LBB133_29:
        mov ecx, 4294967295
        mov qword[rbx + 20], rcx
        jmp checkers_LBB133_18
checkers_LBB133_30:
        cmp ecx, 1
        je checkers_LBB133_18
        mov dword[rbx + 24], 1
checkers_LBB133_32:
        mov eax, 1000
        jmp checkers_LBB133_18
        align 2, 0x90
_ZN12TMultiButton4DrawEP14TKlbrGraphDrawiimmmi:
        push rbp
        mov rbp, rsp
        mov rax, r9
        mov r9, r8
        mov r10d, dword[rbp + 24]
        mov r8d, dword[rdi + 12]
        add rdi, 24
        sub rsp, 8
        push r10
        push qword[rbp + 16]
        push rax
        call _ZN13TXButtonArray4DrawEP14TKlbrGraphDrawiiimmmi
        add rsp, 32
        pop rbp
        ret
        align 2, 0x90
_ZN12TMultiButton9ButtonPntEiiRii:
        push rbp
        mov rbp, rsp
        mov r9d, r8d
        mov r8, rcx
        cmp dword[rdi + 44], 0
        js checkers_LBB135_3
        mov ecx, dword[rdi + 12]
        jmp checkers_LBB135_2
checkers_LBB135_3:
        mov eax, edx
        or eax, esi
        js checkers_LBB135_6
        mov ecx, dword[rdi + 12]
        cmp esi, ecx
        jg checkers_LBB135_6
        cmp edx, dword[rdi + 16]
        jg checkers_LBB135_6
checkers_LBB135_2:
        add rdi, 24
        pop rbp
        jmp _ZN13TXButtonArray9ButtonPntEiiiRii
checkers_LBB135_6:
        mov eax, -2147483648
        pop rbp
        ret
        align 2, 0x90
_ZN12TMultiButton7SetDefWEv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        lea r14, [rdi + 24]
        mov rdi, r14
        call _ZNK13TXButtonArray9GetFWidthEv
        xor esi, esi
        test eax, eax
        cmovg esi, eax
        mov dword[rbx + 12], esi
        mov rdi, r14
        call _ZNK13TXButtonArray9GetHeightEi
        mov dword[rbx + 16], eax
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZNK13TXButtonArray9GetHeightEi:
        push rbp
        mov rbp, rsp
        push 1
        pop rdx
        pop rbp
        jmp _ZNK13TXButtonArray8GetParamEii
_Z10strskiprefPcS_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        movsxd r15, eax
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r15
        call _ZL7strncmpPKcS0_m
        add r14, r15
        xor ecx, ecx
        test eax, eax
        cmove rcx, r14
        mov rax, rcx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL7strncmpPKcS0_m:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
checkers_LBB139_1:
        cmp rdx, rcx
        je checkers_LBB139_6
        movzx r8d, byte[rdi + rcx]
        mov r9b, byte[rsi + rcx]
        test r8d, r8d
        je checkers_LBB139_5
        cmp r8b, r9b
        jne checkers_LBB139_5
        inc rcx
        jmp checkers_LBB139_1
checkers_LBB139_5:
        movzx eax, r9b
        sub r8d, eax
        mov eax, r8d
checkers_LBB139_6:
        pop rbp
        ret
        align 2, 0x90
_ZN10TPlayArray5ClearEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r15, qword[rdi]
        test r15, r15
        je checkers_LBB140_5
        lea r14, [r15 - 8]
        mov r12, qword[r15 - 8]
        test r12, r12
        je checkers_LBB140_4
        shl r12, 5
        add r15, -32
checkers_LBB140_3:
        lea rdi, [r15 + r12]
        call _ZN9PlayWrite5ClearEv
        add r12, -32
        jne checkers_LBB140_3
checkers_LBB140_4:
        mov rdi, r14
        call _ZdlPv
checkers_LBB140_5:
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN10TPlayArray6ExtendEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, dword[rdi + 8]
        mov r15d, dword[rdi + 12]
        inc r13d
        test esi, esi
        cmovns r13d, esi
        cmp r15d, r13d
        jge checkers_LBB141_12
        mov rbx, rdi
        mov r14, qword[rdi]
        lea eax, [2*r13]
        mov dword[rdi + 12], eax
        movsxd r12, eax
        mov qword[rbp - 48], r12
        shl r12, 5
        lea rax, [r12 + 8]
        test r13d, r13d
        push -1
        pop rdi
        cmovns rdi, rax
        call _ZL8allocatem
        lea rcx, [rax + 8]
        mov rdx, qword[rbp - 48]
        mov qword[rax], rdx
        test r13d, r13d
        je checkers_LBB141_4
        add r12, rcx
        xorps xmm0, xmm0
        mov rax, rcx
checkers_LBB141_3:
        movups dqword[rax], xmm0
        movups dqword[rax + 16], xmm0
        add rax, 32
        cmp rax, r12
        jne checkers_LBB141_3
checkers_LBB141_4:
        mov qword[rbx], rcx
        test r14, r14
        je checkers_LBB141_12
        xor r12d, r12d
        test r15d, r15d
        cmovle r15d, r12d
        shl r15, 5
checkers_LBB141_6:
        cmp r15, r12
        je checkers_LBB141_8
        lea rsi, [r14 + r12]
        mov rdi, qword[rbx]
        add rdi, r12
        call _ZN9PlayWriteaSERKS_
        add r12, 32
        jmp checkers_LBB141_6
checkers_LBB141_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB141_8:
        lea rbx, [r14 - 8]
        mov r15, qword[r14 - 8]
        test r15, r15
        je checkers_LBB141_11
        shl r15, 5
        add r14, -32
checkers_LBB141_10:
        lea rdi, [r14 + r15]
        call _ZN9PlayWrite5ClearEv
        add r15, -32
        jne checkers_LBB141_10
checkers_LBB141_11:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZdlPv
        align 2, 0x90
_ZN10TPlayArray3AddERK9PlayWrite:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        push -1
        pop rsi
        call _ZN10TPlayArray6ExtendEi
        movsxd rdi, dword[r14 + 8]
        shl rdi, 5
        add rdi, qword[r14]
        mov rsi, rbx
        call _ZN9PlayWriteaSERKS_
        inc dword[r14 + 8]
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN10TPlayArray3DelEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        test esi, esi
        js checkers_LBB143_8
        mov rbx, rdi
        cmp qword[rdi], 0
        je checkers_LBB143_8
        mov r14d, esi
        mov eax, dword[rbx + 8]
        cmp esi, eax
        jge checkers_LBB143_8
        cmp eax, 2
        jae checkers_LBB143_4
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN10TPlayArray5ClearEv
checkers_LBB143_4:
        mov r15d, r14d
        shl r15, 5
checkers_LBB143_5:
        dec eax
        mov rdi, qword[rbx]
        cmp eax, r14d
        jle checkers_LBB143_7
        lea rsi, [rdi + r15]
        add rsi, 32
        add rdi, r15
        call _ZN9PlayWriteaSERKS_
        mov eax, dword[rbx + 8]
        add r15, 32
        inc r14d
        jmp checkers_LBB143_5
checkers_LBB143_7:
        cdqe
        shl rax, 5
        add rdi, rax
        call _ZN9PlayWrite5ClearEv
        dec dword[rbx + 8]
checkers_LBB143_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z15SetPlayerStringPciP9TChPlayer:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov r14, rdi
        test esi, esi
        lea rax, [checkers_L_str_31]
        lea rsi, [checkers_L_str_30]
        cmove rsi, rax
        call strcpy
        test rbx, rbx
        lea rax, [checkers_L_str_32]
        lea rsi, [checkers_L_str_33]
        cmove rsi, rax
        mov rdi, r14
        pop rbx
        pop r14
        pop rbp
        jmp _ZL6strcatPcPKc
        align 16
checkers_LCPI145_0:
        dd 20
        dd 100
        dd 20
        dd 1
checkers_LCPI145_1:
        dd 0
        dd 0
        dd 2
        dd 4294967295
checkers_LCPI145_2:
        dd 10
        dd 100
        dd 20
        dd 1
        align 2, 0x90
_ZN9TMainDraw10InitButtonEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12, rdi
        lea rbx, [rdi + 8]
        lea r8, [_ZZN9TMainDraw10InitButtonEvE15newgame_literal]
        push 1
        pop rsi
        push 80
        pop rdx
        push 22
        pop r15
        push 3
        pop r14
        mov rdi, rbx
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        lea r8, [_ZZN9TMainDraw10InitButtonEvE12list_literal]
        push 6
        pop rsi
        push 60
        pop r13
        mov rdi, rbx
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        lea r8, [_ZZN9TMainDraw10InitButtonEvE14delete_literal]
        push 7
        pop rsi
        mov rdi, rbx
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        push 56
        pop rdi
        call _ZL8allocatem
        movaps xmm0, dqword[checkers_LCPI145_0]
        movups dqword[rax + 8], xmm0
        lea rcx, [_ZTV12TMultiButton+16]
        mov qword[rax], rcx
        and qword[rax + 24], 0
        lea rdi, [rax + 24]
        movaps xmm0, dqword[checkers_LCPI145_1]
        movups dqword[rax + 32], xmm0
        and dword[rax + 48], 0
        mov qword[r12 + 48], rax
        lea r8, [_ZZN9TMainDraw10InitButtonEvE11one_literal]
        push 26
        pop rsi
        push 20
        pop r13
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 48]
        add rdi, 24
        lea r8, [_ZZN9TMainDraw10InitButtonEvE12dash_literal]
        push 21
        pop rsi
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 48]
        add rdi, 24
        lea r8, [r12 + 156]
        push 23
        pop rsi
        push 37
        pop rdx
        push -2
        pop r9
        mov ecx, r15d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 48]
        add rdi, 24
        lea r8, [_ZZN9TMainDraw10InitButtonEvE12plus_literal]
        mov esi, r15d
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 48]
        add rdi, 24
        lea r8, [r12 + 166]
        push 27
        pop rsi
        push 37
        pop rdx
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 48]
        call _ZN12TMultiButton7SetDefWEv
        mov rsi, qword[r12 + 48]
        mov rdi, rbx
        call _ZN13TXButtonArray3AddEP8TXButton
        lea r8, [_ZZN9TMainDraw10InitButtonEvE13clear_literal]
        push 24
        pop rsi
        push 50
        pop rdx
        mov rdi, rbx
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        lea r8, [r12 + 56]
        push 2
        pop rsi
        push 120
        pop r13
        mov rdi, rbx
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        lea r8, [r12 + 106]
        mov rdi, rbx
        mov esi, r14d
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        lea r8, [_ZZN9TMainDraw10InitButtonEvE19rotateboard_literal]
        push 4
        pop rsi
        push 110
        pop rdx
        mov rdi, rbx
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        push 56
        pop rdi
        call _ZL8allocatem
        movaps xmm0, dqword[checkers_LCPI145_2]
        movups dqword[rax + 8], xmm0
        lea rcx, [_ZTV12TMultiButton+16]
        mov qword[rax], rcx
        lea rdi, [rax + 24]
        and qword[rax + 24], 0
        movaps xmm0, dqword[checkers_LCPI145_1]
        movups dqword[rax + 32], xmm0
        and dword[rax + 48], 0
        mov qword[r12 + 40], rax
        lea r8, [_ZZN9TMainDraw10InitButtonEvE17leftshift_literal]
        push 11
        pop rsi
        push 27
        pop rdx
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 40]
        add rdi, 24
        lea r8, [_ZZN9TMainDraw10InitButtonEvE16lessthan_literal]
        push 12
        pop rsi
        push 20
        pop r13
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 40]
        add rdi, 24
        lea r8, [_ZZN9TMainDraw10InitButtonEvE11xor_literal]
        push 15
        pop rsi
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 40]
        add rdi, 24
        lea r8, [_ZZN9TMainDraw10InitButtonEvE19greaterthan_literal]
        push 13
        pop rsi
        mov edx, r13d
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 40]
        add rdi, 24
        lea r8, [_ZZN9TMainDraw10InitButtonEvE18rightshift_literal]
        push 14
        pop rsi
        push 27
        pop rdx
        mov ecx, r15d
        mov r9d, r14d
        call _ZN13TXButtonArray3AddEiiiPci
        mov rdi, qword[r12 + 40]
        call _ZN12TMultiButton7SetDefWEv
        mov rsi, qword[r12 + 40]
        mov rdi, rbx
        call _ZN13TXButtonArray3AddEP8TXButton
        lea r8, [_ZZN9TMainDraw10InitButtonEvE12exit_literal]
        push 5
        pop rsi
        mov rdi, rbx
        push 60
        pop rdx
        mov ecx, r15d
        mov r9d, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN13TXButtonArray3AddEiiiPci
        align 2, 0x90
_ZN9TMainDraw13SetButtonKindERK8TChBoard:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        and dword[rdi + 212], 0
        mov r15, rsi
        add rdi, 56
        mov rdx, qword[rsi + 264]
        xor esi, esi
        call _Z15SetPlayerStringPciP9TChPlayer
        lea rdi, [rbx + 106]
        mov rdx, qword[r15 + 272]
        push 1
        pop rsi
        call _Z15SetPlayerStringPciP9TChPlayer
        xor r12d, r12d
        cmp dword[r15 + 300], 0
        sete r12b
        lea r13, [rbx + 8]
        push 2
        pop rsi
        mov rdi, r13
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_2
        mov dword[rax + 20], r12d
checkers_LBB146_2:
        push 3
        pop r14
        mov qword[rbp - 48], r13
        mov rdi, r13
        mov esi, r14d
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_4
        mov dword[rax + 20], r12d
checkers_LBB146_4:
        cmp dword[r15 + 296], 0
        mov r13d, r14d
        jg checkers_LBB146_6
        inc dword[rbx + 212]
        xor r13d, r13d
checkers_LBB146_6:
        mov rdi, qword[rbx + 40]
        add rdi, 24
        push 11
        pop rsi
        call _ZN13TXButtonArray9GetButtonEi
        mov dword[rax + 24], r13d
        mov rdi, qword[rbx + 40]
        add rdi, 24
        push 12
        pop rsi
        call _ZN13TXButtonArray9GetButtonEi
        mov dword[rax + 24], r13d
        mov eax, dword[r15 + 260]
        add eax, -2
        mov r13d, r14d
        cmp dword[r15 + 296], eax
        jl checkers_LBB146_8
        add dword[rbx + 212], 2
        xor r13d, r13d
checkers_LBB146_8:
        mov rdi, qword[rbx + 40]
        add rdi, 24
        push 13
        pop rsi
        call _ZN13TXButtonArray9GetButtonEi
        mov dword[rax + 24], r13d
        mov rdi, qword[rbx + 40]
        add rdi, 24
        push 14
        pop rsi
        call _ZN13TXButtonArray9GetButtonEi
        mov dword[rax + 24], r13d
        mov eax, dword[r15 + 260]
        add eax, -2
        cmp dword[r15 + 296], eax
        jl checkers_LBB146_10
        cmp dword[r15 + 300], 0
        setne al
        cmp dword[r15 + 212], 0
        setle cl
        and cl, al
        movzx eax, cl
        lea r14d, [rax + 2*rax]
checkers_LBB146_10:
        mov rdi, qword[rbx + 40]
        add rdi, 24
        push 15
        pop rsi
        call _ZN13TXButtonArray9GetButtonEi
        mov dword[rax + 24], r14d
        cmp dword[rbx + 184], 0
        push 1
        pop rax
        cmove r12d, eax
        push 6
        pop rsi
        mov r14, qword[rbp - 48]
        mov rdi, r14
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_12
        mov dword[rax + 20], r12d
checkers_LBB146_12:
        push 7
        pop rsi
        mov rdi, r14
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_14
        xor r12d, 1
        mov dword[rax + 20], r12d
checkers_LBB146_14:
        cmp dword[r15 + 300], 0
        setne al
        cmp dword[rbx + 184], 2
        setge cl
        and cl, al
        movzx r15d, cl
        push 20
        pop rsi
        mov rdi, r14
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_16
        mov dword[rax + 20], r15d
checkers_LBB146_16:
        push 24
        pop rsi
        mov rdi, r14
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_18
        mov dword[rax + 20], r15d
checkers_LBB146_18:
        test r15d, r15d
        je checkers_LBB146_29
        xor eax, eax
        mov byte[rbx + 156], al
        lea r14, [rbx + 166]
        mov byte[rbx + 166], al
        mov esi, dword[rbx + 192]
        test esi, esi
        js checkers_LBB146_21
        lea rdi, [rbx + 156]
        inc esi
        call _Z4itoaPci
checkers_LBB146_21:
        mov esi, dword[rbx + 184]
        mov rdi, r14
        call _Z4itoaPci
        xor eax, eax
        cmp dword[rbx + 192], 0
        setg al
        lea r15d, [rax + 2*rax]
        mov r14, qword[rbx + 48]
        lea rdi, [r14 + 24]
        push 21
        pop rsi
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_23
        mov dword[rax + 24], r15d
        mov r14, qword[rbx + 48]
checkers_LBB146_23:
        lea rdi, [r14 + 24]
        push 26
        pop rsi
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_25
        mov dword[rax + 24], r15d
        mov r14, qword[rbx + 48]
checkers_LBB146_25:
        mov eax, dword[rbx + 184]
        dec eax
        xor ecx, ecx
        cmp dword[rbx + 192], eax
        setl cl
        lea r15d, [rcx + 2*rcx]
        lea rdi, [r14 + 24]
        push 22
        pop rsi
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_27
        mov dword[rax + 24], r15d
        mov r14, qword[rbx + 48]
checkers_LBB146_27:
        add r14, 24
        push 27
        pop rsi
        mov rdi, r14
        call _ZN13TXButtonArray9GetButtonEi
        test rax, rax
        je checkers_LBB146_29
        mov dword[rax + 24], r15d
checkers_LBB146_29:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9TMainDraw7PressUREiR8TChBoardP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rcx
        mov r14, rdx
        mov r15, rdi
        cmp esi, 11
        je checkers_LBB147_1
        cmp esi, 13
        je checkers_LBB147_5
        cmp esi, 12
        jne checkers_LBB147_6
        mov esi, dword[r14 + 296]
        dec esi
        jmp checkers_LBB147_7
checkers_LBB147_5:
        mov esi, dword[r14 + 296]
        inc esi
        jmp checkers_LBB147_7
checkers_LBB147_1:
        xor esi, esi
        jmp checkers_LBB147_7
checkers_LBB147_6:
        mov esi, dword[r14 + 260]
        add esi, -2
checkers_LBB147_7:
        mov rdi, r14
        xor edx, edx
        call _ZN8TChBoard11SetCurMoveNEiP14TKlbrGraphDraw
        test eax, eax
        je checkers_LBB147_10
        mov rdi, r15
        mov rsi, r14
        call _ZN9TMainDraw13SetButtonKindERK8TChBoard
        test rbx, rbx
        je checkers_LBB147_11
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB147_10:
        mov edx, dword[r14 + 16]
        mov ecx, dword[r14 + 20]
        mov rax, qword[r15]
        mov rax, qword[rax]
        mov rdi, r15
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
checkers_LBB147_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9TMainDraw7PressLSEiR8TChBoardP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rcx
        mov r14, rdx
        mov r15, rdi
        cmp esi, 27
        je checkers_LBB148_25
        cmp esi, 7
        je checkers_LBB148_12
        cmp esi, 21
        je checkers_LBB148_19
        cmp esi, 22
        je checkers_LBB148_21
        cmp esi, 24
        je checkers_LBB148_27
        cmp esi, 26
        je checkers_LBB148_23
        cmp esi, 6
        jne checkers_LBB148_31
        cmp dword[r14 + 300], 0
        je checkers_LBB148_9
        cmp dword[r15 + 184], 0
        jne checkers_LBB148_31
checkers_LBB148_9:
        lea r12, [r14 + 232]
        lea r13, [rbp - 104]
        mov rdi, r13
        mov rsi, r12
        call _ZN9PlayWriteC2ERKS_
        cmp dword[r13 + 28], 4
        setge cl
        mov eax, dword[r15 + 184]
        test eax, eax
        sete dl
        or dl, cl
        cmp dl, 1
        jne checkers_LBB148_11
        lea r13, [r15 + 176]
        lea rdi, [rbp - 72]
        mov rsi, r12
        call _ZN9PlayWriteC2ERKS_
        mov rdi, r13
        lea r12, [rbp - 72]
        mov rsi, r12
        call _ZN10TPlayArray3AddERK9PlayWrite
        mov rdi, r12
        call _ZN9PlayWrite5ClearEv
        mov eax, dword[r15 + 184]
checkers_LBB148_11:
        cdqe
        mov rcx, rax
        shl rcx, 5
        dec eax
        mov dword[r15 + 192], eax
        mov rax, qword[r15 + 176]
        lea rsi, [rcx + rax]
        add rsi, -32
        mov rdi, r14
        call _ZN8TChBoard7SetPlayERK9PlayWrite
        lea rdi, [rbp - 104]
        call _ZN9PlayWrite5ClearEv
        jmp checkers_LBB148_28
checkers_LBB148_21:
        movsxd rsi, dword[r15 + 192]
        mov eax, dword[r15 + 184]
        dec eax
        cmp esi, eax
        jge checkers_LBB148_31
        inc rsi
        jmp checkers_LBB148_26
checkers_LBB148_23:
        cmp dword[r15 + 192], 0
        jle checkers_LBB148_31
        and dword[r15 + 192], 0
        mov rsi, qword[r15 + 176]
        jmp checkers_LBB148_18
checkers_LBB148_27:
        lea rdi, [r15 + 176]
        call _ZN10TPlayArray5ClearEv
        and dword[r15 + 192], 0
        jmp checkers_LBB148_28
checkers_LBB148_25:
        movsxd rsi, dword[r15 + 184]
        dec rsi
        cmp dword[r15 + 192], esi
        jl checkers_LBB148_26
        jmp checkers_LBB148_31
checkers_LBB148_19:
        mov esi, dword[r15 + 192]
        test esi, esi
        jle checkers_LBB148_31
        dec esi
checkers_LBB148_26:
        mov dword[r15 + 192], esi
        shl rsi, 5
        add rsi, qword[r15 + 176]
checkers_LBB148_18:
        mov rdi, r14
        call _ZN8TChBoard7SetPlayERK9PlayWrite
checkers_LBB148_28:
        mov rdi, r15
        mov rsi, r14
        call _ZN9TMainDraw13SetButtonKindERK8TChBoard
        test rbx, rbx
        je checkers_LBB148_30
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB148_30:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB148_12:
        cmp dword[r14 + 300], 0
        je checkers_LBB148_31
        cmp dword[r15 + 184], 0
        je checkers_LBB148_31
        lea r12, [r15 + 176]
        mov esi, dword[r15 + 192]
        mov rdi, r12
        call _ZN10TPlayArray3DelEi
        mov ecx, dword[r15 + 184]
        test ecx, ecx
        jle checkers_LBB148_28
        mov eax, dword[r15 + 192]
        cmp eax, ecx
        jl checkers_LBB148_17
        dec eax
        mov dword[r15 + 192], eax
checkers_LBB148_17:
        movsxd rsi, eax
        shl rsi, 5
        add rsi, qword[r12]
        jmp checkers_LBB148_18
checkers_LBB148_31:
        mov edx, dword[r14 + 16]
        mov ecx, dword[r14 + 20]
        mov rax, qword[r15]
        mov rax, qword[rax]
        mov rdi, r15
        mov rsi, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
        align 8
checkers_LCPI149_0:
        dq 0x4059000000000000
checkers_LCPI149_1:
        dq 0x3ff0000000000000
checkers_LCPI149_2:
        dq 0x3fe0000000000000
        align 2, 0x90
_ZN10TTimerDraw4drawEPvi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, esi
        mov rbx, rdi
        call clock_ticks
        mov r14, rax
        test r15d, r15d
        je checkers_LBB149_1
        jle checkers_LBB149_2
        mov qword[rbx + 8], r14
        mov rdi, qword[rbx + 40]
        test rdi, rdi
        je checkers_LBB149_13
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 40]
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
        mov qword[rbx + 24], r14
        movsd xmm0, qword[rbx + 32]
        jmp checkers_LBB149_7
checkers_LBB149_1:
        cmp r14, qword[rbx + 16]
        jle checkers_LBB149_13
checkers_LBB149_2:
        cmp qword[rbx + 40], 0
        je checkers_LBB149_13
        movsd xmm0, qword[rbx + 32]
        test r15d, r15d
        js checkers_LBB149_11
checkers_LBB149_7:
        movsd qword[rbp - 32], xmm0
        mov rax, r14
        sub rax, qword[rbx + 8]
        cvtsi2sd xmm0, rax
        addsd xmm0, xmm0
        divsd xmm0, qword[checkers_LCPI149_0]
        call cos
        movsd xmm1, qword[checkers_LCPI149_1]
        subsd xmm1, xmm0
        mulsd xmm1, qword[checkers_LCPI149_2]
        movsd qword[rbx + 32], xmm1
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 40]
        movapd xmm0, xmm1
        xor edx, edx
        call _ZNK8TChBoard9DrawTimerEP14TKlbrGraphDrawdi
        mov qword[rbx + 16], r14
        test r15d, r15d
        jne checkers_LBB149_12
        mov rax, r14
        sub rax, qword[rbx + 24]
        cmp rax, 51
        jl checkers_LBB149_10
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 40]
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
        mov qword[rbx + 24], r14
checkers_LBB149_10:
        movsd xmm0, qword[rbp - 32]
checkers_LBB149_11:
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 40]
        push 1
        pop rdx
        call _ZNK8TChBoard9DrawTimerEP14TKlbrGraphDrawdi
checkers_LBB149_12:
        mov rdi, qword[rbx + 40]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN14TKlbrGraphDraw9CloseDrawEv
checkers_LBB149_13:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN14TKlbrGraphDraw9CloseDrawEv:
        cmp byte[rdi + 56], 1
        jne checkers_LBB150_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov edi, dword[rdi + 44]
        mov esi, dword[rbx + 48]
        call present
        mov byte[rbx + 56], 0
        add rsp, 8
        pop rbx
        pop rbp
checkers_LBB150_2:
        ret
        align 2, 0x90
_ZN9TMainDataC2Ei:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        call _ZN8TChBoardC2Ei
        lea r15, [rbx + 312]
        lea rax, [_ZTV15TBaseCompPlayerIlE+16]
        mov qword[rbx + 312], rax
        xorps xmm0, xmm0
        movups dqword[rbx + 320], xmm0
        lea r14, [rbx + 336]
        mov rdi, r14
        call _ZN9TMainDrawC2Ev
        mov dword[rbx + 216], 1
        mov qword[rbx + 272], r15
        and dword[rbx + 132], 0
        mov qword[rbx + 280], r14
        push 90
        pop rsi
        mov rdi, rbx
        mov edx, 140
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN8TChBoard11SetMinWSizeEii
        align 16
checkers_LCPI152_0:
        dd 0
        dd 0
        dd 10
        dd 4294967295
        align 2, 0x90
_ZN9TMainDrawC2Ev:
        push rbp
        mov rbp, rsp
        lea rax, [_ZTV9TMainDraw+16]
        mov qword[rdi], rax
        and qword[rdi + 8], 0
        movaps xmm0, dqword[checkers_LCPI152_0]
        movups dqword[rdi + 16], xmm0
        and dword[rdi + 32], 0
        and qword[rdi + 40], 0
        xorps xmm0, xmm0
        movups dqword[rdi + 176], xmm0
        and dword[rdi + 192], 0
        lea rax, [checkers_L_str_34]
        mov qword[rdi + 200], rax
        mov rax, -4294967294
        mov qword[rdi + 208], rax
        pop rbp
        jmp _ZN9TMainDraw10InitButtonEv
        align 2, 0x90
_ZN8TChBoard11SetMinWSizeEii:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 8]
        mov dword[rax], esi
        mov dword[rax + 4], edx
        mov rsi, rax
        call _ZN8TChBoard11SetMinWSizeE9TIntPoint
        add rsp, 16
        pop rbp
        ret
        align 2, 0x90
_ZN9TMainData7InitDefEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov ecx, dword[rdi + 520]
        test ecx, ecx
        jle checkers_LBB154_4
        mov eax, dword[rbx + 528]
        cmp eax, ecx
        jb checkers_LBB154_3
        and dword[rbx + 528], 0
        xor eax, eax
checkers_LBB154_3:
        mov esi, eax
        shl rsi, 5
        add rsi, qword[rbx + 512]
        mov rdi, rbx
        call _ZN8TChBoard7SetPlayERK9PlayWrite
checkers_LBB154_4:
        lea rdi, [rbx + 336]
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN9TMainDraw13SetButtonKindERK8TChBoard
        align 2, 0x90
_ZN9TMainData7NewGameEP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZN8TChBoard7NewGameEv
        lea rdi, [r14 + 336]
        mov rsi, r14
        call _ZN9TMainDraw13SetButtonKindERK8TChBoard
        test rbx, rbx
        je checkers_LBB155_1
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB155_1:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN9TMainData11RotateBoardEP14TKlbrGraphDraw:
        mov eax, dword[rdi + 132]
        not eax
        and eax, 1
        mov dword[rdi + 132], eax
        test rsi, rsi
        je checkers_LBB156_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB156_1:
        ret
        align 2, 0x90
_ZN9TMainData11PlayerPressEiP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp esi, 1
        ja checkers_LBB157_7
        mov rbx, rdx
        mov r14, rdi
        mov ecx, esi
        lea rdx, [rdi + 312]
        xor eax, eax
        cmp qword[rdi + 8*rcx + 264], 0
        cmovne rdx, rax
        mov qword[rdi + 8*rcx + 264], rdx
        cmp qword[rdi + 264], 0
        mov rcx, qword[rdi + 272]
        je checkers_LBB157_4
        test rcx, rcx
        jne checkers_LBB157_6
        push 1
        pop rax
        jmp checkers_LBB157_5
checkers_LBB157_4:
        test rcx, rcx
        je checkers_LBB157_6
checkers_LBB157_5:
        mov dword[r14 + 132], eax
checkers_LBB157_6:
        lea rdi, [r14 + 336]
        mov rsi, r14
        call _ZN9TMainDraw13SetButtonKindERK8TChBoard
        test rbx, rbx
        je checkers_LBB157_7
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB157_7:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN9TMainData11GoToCurMoveEP14TKlbrGraphDraw:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZN8TChBoard11GoToCurMoveEv
        lea rdi, [r14 + 336]
        mov rsi, r14
        call _ZN9TMainDraw13SetButtonKindERK8TChBoard
        test rbx, rbx
        je checkers_LBB158_1
        mov rdi, rbx
        call _ZN14TKlbrGraphDraw9DrawClearEv
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN8TChBoard4DrawEP14TKlbrGraphDraw
checkers_LBB158_1:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN9TMainData13EventFunctionERKN14TBaseGraphDrawI14TKlbrGraphDrawE5eventE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rcx, qword[rdi + 8]
        mov r15, qword[rcx + 32]
        test r15, r15
        je checkers_LBB159_10
        mov r14, rdi
        mov eax, dword[rdi]
        xor ebx, ebx
        cmp eax, 1
        je checkers_LBB159_55
        cmp eax, 8
        je checkers_LBB159_54
        cmp eax, 3
        je checkers_LBB159_12
        cmp eax, 4
        je checkers_LBB159_51
        cmp eax, 5
        je checkers_LBB159_17
        cmp eax, 2
        jne checkers_LBB159_93
        cmp dword[r14 + 24], 1
        jne checkers_LBB159_93
        lea rbx, [r15 + 336]
        mov esi, dword[r14 + 16]
        mov edx, dword[r14 + 20]
        mov ecx, dword[r15 + 16]
        mov r8d, dword[r15 + 20]
        mov dword[rsp], 1
        lea r9, [rbp - 36]
        mov rdi, rbx
        call _ZN9TMainDraw9ButtonPntEiiiiRii
        mov rsi, qword[r14 + 8]
        test eax, eax
        jle checkers_LBB159_56
        mov edx, dword[r15 + 16]
        mov ecx, dword[r15 + 20]
        mov rdi, rbx
        call _ZN9TMainDraw4DrawEP14TKlbrGraphDrawii
        push 16
        pop rbx
        jmp checkers_LBB159_92
checkers_LBB159_10:
        push -100
checkers_LBB159_11:
        pop rbx
        jmp checkers_LBB159_93
checkers_LBB159_12:
        cmp dword[r14 + 24], 1
        jne checkers_LBB159_93
        lea r12, [r15 + 336]
        mov esi, dword[r14 + 16]
        mov edx, dword[r14 + 20]
        mov ecx, dword[r15 + 16]
        mov r8d, dword[r15 + 20]
        mov dword[rsp], 3
        lea r9, [rbp - 36]
        mov rdi, r12
        call _ZN9TMainDraw9ButtonPntEiiiiRii
        test eax, eax
        jle checkers_LBB159_92
        mov esi, dword[rbp - 36]
        cmp esi, 27
        ja checkers_LBB159_97
        mov eax, 266338496
        bt eax, esi
        jae checkers_LBB159_57
        mov rcx, qword[r14 + 8]
        mov rdi, r12
        jmp checkers_LBB159_91
checkers_LBB159_17:
        mov rax, qword[r14 + 16]
        cmp rax, 13
        je checkers_LBB159_72
        cmp rax, 27
        je checkers_LBB159_94
        cmp rax, 32
        je checkers_LBB159_72
        cmp rax, 43
        je checkers_LBB159_89
        cmp rax, 44
        je checkers_LBB159_73
        cmp rax, 45
        je checkers_LBB159_74
        cmp rax, 46
        je checkers_LBB159_77
        cmp rax, 47
        je checkers_LBB159_60
        cmp rax, 60
        je checkers_LBB159_85
        cmp rax, 61
        je checkers_LBB159_88
        cmp rax, 62
        je checkers_LBB159_75
        cmp rax, 63
        je checkers_LBB159_60
        cmp rax, 66
        je checkers_LBB159_59
        cmp rax, 70
        je checkers_LBB159_66
        cmp rax, 76
        je checkers_LBB159_65
        cmp rax, 78
        je checkers_LBB159_67
        cmp rax, 82
        je checkers_LBB159_62
        cmp rax, 83
        je checkers_LBB159_71
        cmp rax, 84
        je checkers_LBB159_69
        cmp rax, 95
        je checkers_LBB159_76
        cmp rax, 98
        je checkers_LBB159_59
        cmp rax, 102
        je checkers_LBB159_66
        cmp rax, 108
        je checkers_LBB159_65
        cmp rax, 110
        je checkers_LBB159_67
        cmp rax, 114
        je checkers_LBB159_62
        cmp rax, 115
        je checkers_LBB159_71
        cmp rax, 116
        je checkers_LBB159_69
        cmp rax, 261
        je checkers_LBB159_78
        cmp rax, 257
        je checkers_LBB159_80
        cmp rax, 258
        je checkers_LBB159_82
        cmp rax, 259
        je checkers_LBB159_81
        cmp rax, 260
        je checkers_LBB159_79
        cmp rax, 256
        jne checkers_LBB159_92
        push 2
        jmp checkers_LBB159_83
checkers_LBB159_51:
        mov eax, dword[r14 + 24]
        test eax, eax
        setns cl
        cmp eax, 1
        setne al
        test cl, al
        jne checkers_LBB159_93
        lea r12, [r15 + 336]
        mov esi, dword[r14 + 16]
        mov edx, dword[r14 + 20]
        mov ecx, dword[r15 + 16]
        mov r8d, dword[r15 + 20]
        mov dword[rsp], 2
        lea r9, [rbp - 36]
        mov rdi, r12
        call _ZN9TMainDraw9ButtonPntEiiiiRii
        cmp eax, 1000
        jl checkers_LBB159_92
checkers_LBB159_53:
        mov rsi, qword[r14 + 8]
        mov edx, dword[r15 + 16]
        mov ecx, dword[r15 + 20]
        mov rdi, r12
        call _ZN9TMainDraw4DrawEP14TKlbrGraphDrawii
        jmp checkers_LBB159_92
checkers_LBB159_54:
        push 1
        jmp checkers_LBB159_11
checkers_LBB159_55:
        mov rdi, r15
        mov rsi, rcx
        call _ZN8TChBoard4DrawEP14TKlbrGraphDraw
        jmp checkers_LBB159_92
checkers_LBB159_56:
        mov edx, dword[r14 + 16]
        mov ecx, dword[r14 + 20]
        mov rdi, r15
        call _ZN8TChBoard10MouseClickEP14TKlbrGraphDrawii
        xor ebx, ebx
        jmp checkers_LBB159_92
checkers_LBB159_57:
        mov eax, 30720
        bt eax, esi
        jae checkers_LBB159_95
        mov rcx, qword[r14 + 8]
        mov rdi, r12
        jmp checkers_LBB159_87
checkers_LBB159_59:
        push 1
        pop rsi
        mov rdi, r15
        jmp checkers_LBB159_63
checkers_LBB159_60:
        mov rdi, r15
        mov rsi, rcx
        jmp checkers_LBB159_61
checkers_LBB159_62:
        mov rdi, r15
        xor esi, esi
checkers_LBB159_63:
        mov rdx, rcx
        jmp checkers_LBB159_64
checkers_LBB159_65:
        lea rdi, [r15 + 336]
        push 6
        jmp checkers_LBB159_90
checkers_LBB159_66:
        mov rdi, rcx
        call _ZN14TKlbrGraphDraw9CloseDrawEv
        jmp checkers_LBB159_92
checkers_LBB159_67:
        mov rdi, r15
        mov rsi, rcx
        jmp checkers_LBB159_68
checkers_LBB159_69:
        mov rdi, r15
        mov rsi, rcx
        jmp checkers_LBB159_70
checkers_LBB159_71:
        lea rdi, [r15 + 336]
        push 28
        jmp checkers_LBB159_90
checkers_LBB159_72:
        push 1
        jmp checkers_LBB159_83
checkers_LBB159_73:
        lea rdi, [r15 + 336]
        push 12
        jmp checkers_LBB159_86
checkers_LBB159_74:
        lea rdi, [r15 + 336]
        push 21
        jmp checkers_LBB159_90
checkers_LBB159_75:
        lea rdi, [r15 + 336]
        push 14
        jmp checkers_LBB159_86
checkers_LBB159_76:
        lea rdi, [r15 + 336]
        push 26
        jmp checkers_LBB159_90
checkers_LBB159_77:
        lea rdi, [r15 + 336]
        push 13
        jmp checkers_LBB159_86
checkers_LBB159_78:
        lea rdi, [r15 + 336]
        push 24
        jmp checkers_LBB159_90
checkers_LBB159_79:
        lea rdi, [r15 + 336]
        push 7
        jmp checkers_LBB159_90
checkers_LBB159_80:
        push 3
        jmp checkers_LBB159_83
checkers_LBB159_81:
        push 5
        jmp checkers_LBB159_83
checkers_LBB159_82:
        push 4
checkers_LBB159_83:
        pop rdx
        mov rdi, r15
        mov rsi, rcx
        call _ZN8TChBoard9PKeyEventEP14TKlbrGraphDrawNS_4PKeyE
        jmp checkers_LBB159_92
checkers_LBB159_85:
        lea rdi, [r15 + 336]
        push 11
checkers_LBB159_86:
        pop rsi
checkers_LBB159_87:
        mov rdx, r15
        call _ZN9TMainDraw7PressUREiR8TChBoardP14TKlbrGraphDraw
        jmp checkers_LBB159_92
checkers_LBB159_88:
        lea rdi, [r15 + 336]
        push 22
        jmp checkers_LBB159_90
checkers_LBB159_89:
        lea rdi, [r15 + 336]
        push 27
checkers_LBB159_90:
        pop rsi
checkers_LBB159_91:
        mov rdx, r15
        call _ZN9TMainDraw7PressLSEiR8TChBoardP14TKlbrGraphDraw
        jmp checkers_LBB159_92
checkers_LBB159_94:
        mov dword[rcx + 52], 1
        jmp checkers_LBB159_92
checkers_LBB159_95:
        cmp esi, 15
        jne checkers_LBB159_97
        mov rsi, qword[r14 + 8]
        mov rdi, r15
checkers_LBB159_61:
        call _ZN9TMainData11GoToCurMoveEP14TKlbrGraphDraw
        jmp checkers_LBB159_92
checkers_LBB159_97:
        lea eax, [rsi - 2]
        cmp eax, 2
        jb checkers_LBB159_102
        cmp esi, 5
        je checkers_LBB159_104
        cmp esi, 4
        je checkers_LBB159_103
        cmp esi, 1
        jne checkers_LBB159_53
        mov rsi, qword[r14 + 8]
        mov rdi, r15
checkers_LBB159_68:
        call _ZN9TMainData7NewGameEP14TKlbrGraphDraw
        jmp checkers_LBB159_92
checkers_LBB159_102:
        mov rdx, qword[r14 + 8]
        mov rdi, r15
        mov esi, eax
checkers_LBB159_64:
        call _ZN9TMainData11PlayerPressEiP14TKlbrGraphDraw
        jmp checkers_LBB159_92
checkers_LBB159_103:
        mov rsi, qword[r14 + 8]
        mov rdi, r15
checkers_LBB159_70:
        call _ZN9TMainData11RotateBoardEP14TKlbrGraphDraw
checkers_LBB159_92:
        mov rdi, qword[r14 + 8]
        call _ZN14TKlbrGraphDraw9CloseDrawEv
checkers_LBB159_93:
        mov eax, ebx
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB159_104:
        mov rsi, qword[r14 + 8]
        mov edx, dword[r15 + 16]
        mov ecx, dword[r15 + 20]
        mov rdi, r12
        call _ZN9TMainDraw4DrawEP14TKlbrGraphDrawii
        mov rax, qword[r14 + 8]
        mov dword[rax + 52], 1
        jmp checkers_LBB159_92
        align 2, 0x90
_ZN9TMainDraw9ButtonPntEiiiiRii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], r9
        mov dword[rbp - 44], r8d
        mov r14d, ecx
        mov r12d, edx
        mov r13d, esi
        mov r15, rdi
        mov eax, dword[rbp + 16]
        mov dword[rbp - 48], eax
        mov ebx, dword[rdi + 24]
        add r15, 8
        sub r14d, ebx
        sub r14d, ebx
        mov rdi, r15
        mov esi, r14d
        call _ZNK13TXButtonArray9GetHeightEi
        lea ecx, [rax + rbx]
        test eax, eax
        cmove ecx, eax
        sub r13d, ebx
        sub r12d, dword[rbp - 44]
        add r12d, ecx
        mov rdi, r15
        mov esi, r13d
        mov edx, r12d
        mov ecx, r14d
        mov r8, qword[rbp - 56]
        mov r9d, dword[rbp - 48]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN13TXButtonArray9ButtonPntEiiiRii
        align 2, 0x90
_ZN9TMainDraw4DrawEP14TKlbrGraphDrawii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, ecx
        mov ebx, edx
        mov r15, rsi
        mov r12, rdi
        mov r13d, dword[rdi + 24]
        add r12, 8
        sub ebx, r13d
        sub ebx, r13d
        mov rdi, r12
        mov esi, ebx
        call _ZNK13TXButtonArray9GetHeightEi
        lea ecx, [rax + r13]
        test eax, eax
        cmove ecx, eax
        and dword[r15 + 40], 0
        sub r14d, ecx
        mov rdi, r12
        mov rsi, r15
        mov edx, r13d
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN13TXButtonArray4DrawEP14TKlbrGraphDrawiii
checkers_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 680
        test rdi, rdi
        je checkers_LBB162_21
        mov rbx, rdi
        mov r14b, byte[rdi]
        call _Z9randomizev
        lea rdi, [rbp - 720]
        push -1
        pop rsi
        call _ZN9TMainDataC2Ei
        test r14b, r14b
        je checkers_LBB162_22
        lea rax, [rbx + 1]
        mov qword[rbp - 56], rax
        lea rax, [rbx + 5]
        mov qword[rbp - 48], rax
        push 1
        pop r13
        mov r14b, 1
        lea r15, [checkers_L_str_35]
checkers_LBB162_3:
        mov ecx, r13d
checkers_LBB162_4:
        test r14b, 1
        je checkers_LBB162_22
        xor r14d, r14d
        test ecx, ecx
        je checkers_LBB162_4
        xor r14d, r14d
        cmp byte[rbx], 45
        mov ecx, r13d
        jne checkers_LBB162_4
        mov rdi, rbx
        mov rsi, r15
        call _ZL6strcmpPKcS0_
        mov ecx, 0
        test eax, eax
        je checkers_LBB162_4
        mov rdi, rbx
        lea rsi, [checkers_L_str_36]
        call _ZL6strcmpPKcS0_
        test eax, eax
        je checkers_LBB162_9
        mov rdi, rbx
        lea rsi, [checkers_L_str_37]
        push 5
        pop rdx
        call _ZL7strncmpPKcS0_m
        xor r14d, r14d
        mov ecx, r13d
        test eax, eax
        jne checkers_LBB162_4
        mov rax, qword[rbp - 48]
        movzx r12d, byte[rax]
        xor r14d, r14d
        mov ecx, r13d
        test r12d, r12d
        je checkers_LBB162_4
        cmp r12d, 61
        jne checkers_LBB162_14
        cmp byte[rbx + 6], 0
        push 5
        pop rax
        jne checkers_LBB162_19
checkers_LBB162_14:
        mov rdi, qword[rbp - 48]
        call _ZL4atoiPKc
        mov dword[rbp - 176], eax
        push 5
        pop rax
checkers_LBB162_15:
        test r12b, r12b
        je checkers_LBB162_20
        movzx ecx, r12b
        cmp ecx, 61
        je checkers_LBB162_18
        mov r12b, byte[rbx + rax + 1]
        inc rax
        jmp checkers_LBB162_15
checkers_LBB162_18:
        xor r14d, r14d
        cmp byte[rbx + rax + 1], 0
        mov ecx, r13d
        je checkers_LBB162_4
checkers_LBB162_19:
        mov eax, eax
        add rax, qword[rbp - 56]
        mov qword[rbp - 184], rax
        jmp checkers_LBB162_20
checkers_LBB162_9:
        mov dword[ssf], 1
checkers_LBB162_20:
        xor r14d, r14d
        jmp checkers_LBB162_3
checkers_LBB162_21:
        call _Z9randomizev
        lea rdi, [rbp - 720]
        push -1
        pop rsi
        call _ZN9TMainDataC2Ei
checkers_LBB162_22:
        lea rbx, [rbp - 720]
        mov rdi, rbx
        call _ZN9TMainData7InitDefEv
        lea rsi, [checkers_L_str_38]
        lea r14, [rbp - 168]
        mov rdi, r14
        call _ZN14TKlbrGraphDrawC2EPKc
        lea rax, [rbp - 104]
        mov qword[rax], rbx
        xorps xmm0, xmm0
        movups dqword[rax + 8], xmm0
        movups dqword[rax + 24], xmm0
        mov qword[rax + 40], r14
        lea rcx, [_ZN10TTimerDraw4drawEPvi]
        mov qword[rbx + 320], rcx
        mov qword[rbx + 328], rax
        lea rax, [_ZN9TMainData13EventFunctionERKN14TBaseGraphDrawI14TKlbrGraphDrawE5eventE]
        mov qword[r14 + 16], rax
        mov qword[r14 + 32], rbx
        mov dword[r14 + 8], 1
        imul edx, dword[ssf], 100
        add edx, 450
        push 39
        pop rsi
        mov rdi, r14
        mov ecx, 528
        call _ZN14TKlbrGraphDraw3RunEiii
        mov rdi, r14
        call _ZN14TBaseGraphDrawI14TKlbrGraphDrawE9FreeTitleEv
        mov rdi, rbx
        call _ZN9TMainDataD2Ev
        lea rbx, [_ZL10exit_hooks]
checkers_LBB162_23:
        movsxd rax, dword[_ZL10hook_count]
        test rax, rax
        je checkers_LBB162_25
        lea rcx, [rax - 1]
        mov dword[_ZL10hook_count], ecx
        call qword[rbx + 8*rax - 8]
        jmp checkers_LBB162_23
checkers_LBB162_25:
        add rsp, 680
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN8TXButtonD0Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
        align 2, 0x90
_ZN8TXButtonD2Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 2, 0x90
_ZN10TextButtonD0Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
        align 2, 0x90
_ZN12TMultiButtonD2Ev:
        push rbp
        mov rbp, rsp
        lea rax, [_ZTV12TMultiButton+16]
        mov qword[rdi], rax
        add rdi, 24
        pop rbp
        jmp _ZN13TXButtonArray5ClearEv
        align 2, 0x90
_ZN12TMultiButtonD0Ev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZN12TMultiButtonD2Ev
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZdlPv
        align 2, 0x90
_ZN9PlayWrite8IncStartEv:
        push rbp
        mov rbp, rsp
        mov esi, dword[rdi + 28]
        inc esi
        pop rbp
        jmp _ZN9PlayWrite8IncStartEi
        align 2, 0x90
_ZN14TKlbrGraphDraw5PointEiij:
        mov eax, dword[rdi + 44]
        cmp esi, eax
        jae checkers_LBB169_3
        cmp edx, dword[rdi + 48]
        jae checkers_LBB169_3
        push rbp
        mov rbp, rsp
        mov rdi, qword[pixels]
        imul eax, edx
        add eax, esi
        cdqe
        mov dword[rdi + 4*rax], ecx
        pop rbp
checkers_LBB169_3:
        ret
        align 2, 0x90
_ZN10TextButton9CheckDefWEv:
        cmp dword[rdi + 12], 0
        js checkers_LBB170_1
        ret
checkers_LBB170_1:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 32]
        test rdi, rdi
        je checkers_LBB170_3
        call strlen
        lea eax, [8*rax + 15]
        mov dword[rbx + 12], eax
checkers_LBB170_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWriteC2ERKS_:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi], xmm0
        movups dqword[rdi + 16], xmm0
        pop rbp
        jmp _ZN9PlayWriteaSERKS_
        align 2, 0x90
_ZN9TMainDraw5DrawBEP14TKlbrGraphDrawR8TChBoard:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rdx
        mov rbx, rsi
        mov r14, rdi
        mov eax, dword[rdx + 260]
        mov ecx, dword[rdx + 296]
        add eax, -2
        xor edx, edx
        cmp ecx, eax
        setge dl
        xor eax, eax
        test ecx, ecx
        setle al
        lea eax, [rax + 2*rdx]
        cmp dword[rdi + 212], eax
        je checkers_LBB172_2
        mov rdi, r14
        mov rsi, r15
        call _ZN9TMainDraw13SetButtonKindERK8TChBoard
checkers_LBB172_2:
        mov edx, dword[r15 + 16]
        mov ecx, dword[r15 + 20]
        mov rax, qword[r14]
        mov rax, qword[rax]
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
        align 2, 0x90
_ZN9TMainDraw8GetDSizeEii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14d, dword[rsi + 24]
        lea rdi, [rsi + 8]
        sub edx, r14d
        sub edx, r14d
        mov esi, edx
        call _ZNK13TXButtonArray9GetHeightEi
        add r14d, eax
        test eax, eax
        cmove r14d, eax
        and dword[rbx], 0
        mov dword[rbx + 4], r14d
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN8TChBoard11SetMinWSizeE9TIntPoint:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi]
        mov dword[rdi + 288], eax
        mov eax, dword[rsi + 4]
        mov dword[rdi + 292], eax
        mov esi, dword[rdi + 16]
        mov edx, dword[rdi + 20]
        pop rbp
        jmp _ZN8TChBoard6ResizeEii
_Z9randomizev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call clock_ticks
        mov rbx, rax
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ebx, eax
        mov dword[_ZL4seed], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL6strcmpPKcS0_:
        push rbp
        mov rbp, rsp
        push -1
        pop rdx
        pop rbp
        jmp _ZL7strncmpPKcS0_m
        align 16
checkers_LCPI177_0:
        dd 0
        dd 450
        dd 528
        dd 0
        align 2, 0x90
_ZN14TKlbrGraphDrawC2EPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZN14TBaseGraphDrawI14TKlbrGraphDrawEC2EPKc
        movaps xmm0, dqword[checkers_LCPI177_0]
        movups dqword[rbx + 40], xmm0
        mov byte[rbx + 56], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN14TKlbrGraphDraw3RunEiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r15d, esi
        mov r14, rdi
        mov eax, edx
        neg eax
        jo checkers_LBB178_2
        mov dword[r14 + 44], edx
checkers_LBB178_2:
        mov eax, ecx
        neg eax
        jo checkers_LBB178_4
        mov dword[r14 + 48], ecx
checkers_LBB178_4:
        mov eax, dword[r14 + 44]
        lea ecx, [rax - 913]
        push -1
        pop r13
        cmp ecx, -912
        jb checkers_LBB178_14
        mov edx, dword[r14 + 48]
        lea ecx, [rdx - 669]
        cmp ecx, -668
        jb checkers_LBB178_14
        shl edx, 16
        or edx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 4980848
        xor r8d, r8d
        call native_call
        test rax, rax
        js checkers_LBB178_14
        mov eax, dword[r14 + 44]
        imul eax, dword[r14 + 48]
        shl eax, 2
        movsxd rdx, eax
        xor ebx, ebx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js checkers_LBB178_14
        mov dword[rbp - 96], r15d
        mov qword[pixels], rax
        mov rdi, r14
        call _ZN14TKlbrGraphDraw9DrawClearEv
        xorps xmm0, xmm0
        lea rdi, [rbp - 128]
        movaps dqword[rdi], xmm0
        movaps dqword[rdi + 16], xmm0
        mov dword[rdi], 1
        mov qword[rdi + 8], r14
        call qword[r14 + 16]
        mov rdi, r14
        call _ZN14TKlbrGraphDraw9CloseDrawEv
        push 15
        pop r15
        push 3
        pop r12
        xor ecx, ecx
        xor r13d, r13d
checkers_LBB178_9:
        mov dword[rbp - 92], r13d
        mov dword[rbp - 88], ebx
        mov eax, ecx
checkers_LBB178_10:
        mov dword[rbp - 44], eax
        movzx ebx, al
        dec rbx
        or rbx, 2
checkers_LBB178_11:
        mov r13d, dword[r14 + 52]
        test r13d, r13d
        jne checkers_LBB178_14
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js checkers_LBB178_13
        mov r13, rax
        test r13b, 1
        je checkers_LBB178_18
        call key_event
        mov edi, eax
        call _ZN14TKlbrGraphDraw9TranslateEi
        test eax, eax
        je checkers_LBB178_18
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 64], xmm0
        mov dword[rbp - 80], 5
        mov qword[rbp - 72], r14
        cdqe
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 80]
        call qword[r14 + 16]
checkers_LBB178_18:
        cmp dword[r14 + 52], 0
        jne checkers_LBB178_11
        test r13b, 2
        mov ecx, dword[rbp - 44]
        jne checkers_LBB178_21
        xor eax, eax
        test cl, 1
        je checkers_LBB178_10
checkers_LBB178_21:
        call pointer_state
        mov rsi, rax
        movsx r13d, si
        mov ebx, esi
        sar ebx, 16
        bt rax, 40
        jb checkers_LBB178_22
        bt rsi, 32
        setae al
        mov ecx, dword[rbp - 44]
        not cl
        test byte[rbp - 96], 32
        sete dl
        or dl, cl
        or dl, al
        test dl, 1
        jne checkers_LBB178_30
        mov edx, dword[rbp - 92]
        xor edx, r13d
        mov ecx, dword[rbp - 88]
        xor ecx, ebx
        mov al, 1
        mov dword[rbp - 44], eax
        or ecx, edx
        je checkers_LBB178_30
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 64], xmm0
        mov dword[rbp - 80], 4
        jmp checkers_LBB178_29
checkers_LBB178_22:
        test byte[rbp - 44], 1
        je checkers_LBB178_24
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 64], xmm0
        mov dword[rbp - 80], 3
        mov qword[rbp - 72], r14
        mov dword[rbp - 56], 1
        mov eax, dword[rbp - 92]
        mov dword[rbp - 64], eax
        mov eax, dword[rbp - 88]
        mov dword[rbp - 60], eax
        lea rdi, [rbp - 80]
        mov qword[rbp - 88], rsi
        call qword[r14 + 16]
        mov rsi, qword[rbp - 88]
checkers_LBB178_24:
        mov al, 1
        mov dword[rbp - 44], eax
        cmp dword[r14 + 52], 0
        jne checkers_LBB178_30
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 64], xmm0
        mov dword[rbp - 80], 2
checkers_LBB178_29:
        mov qword[rbp - 72], r14
        mov dword[rbp - 56], 1
        mov dword[rbp - 64], r13d
        mov dword[rbp - 60], ebx
        lea rdi, [rbp - 80]
        mov qword[rbp - 88], rsi
        call qword[r14 + 16]
        mov rsi, qword[rbp - 88]
checkers_LBB178_30:
        bt rsi, 32
        mov eax, dword[r14 + 52]
        mov ecx, dword[rbp - 44]
        jb checkers_LBB178_9
        test eax, eax
        jne checkers_LBB178_9
        test cl, 1
        je checkers_LBB178_9
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 64], xmm0
        mov dword[rbp - 80], 3
        mov qword[rbp - 72], r14
        mov dword[rbp - 56], 1
        mov dword[rbp - 64], r13d
        mov dword[rbp - 60], ebx
        lea rdi, [rbp - 80]
        call qword[r14 + 16]
        xor ecx, ecx
        jmp checkers_LBB178_9
checkers_LBB178_13:
        push -1
        pop r13
checkers_LBB178_14:
        mov eax, r13d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9TMainDataD2Ev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        add rdi, 336
        call _ZN9TMainDrawD2Ev
        add rbx, 232
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN9PlayWrite5ClearEv
        align 2, 0x90
_ZN14TBaseGraphDrawI14TKlbrGraphDrawEC2EPKc:
        push rbp
        mov rbp, rsp
        and qword[rdi], 0
        and dword[rdi + 8], 0
        and qword[rdi + 16], 0
        and dword[rdi + 24], 0
        and qword[rdi + 32], 0
        pop rbp
        jmp _ZN14TBaseGraphDrawI14TKlbrGraphDrawE9CopyTitleEPKc
        align 2, 0x90
_ZN14TBaseGraphDrawI14TKlbrGraphDrawE9CopyTitleEPKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZN14TBaseGraphDrawI14TKlbrGraphDrawE9FreeTitleEv
        test rbx, rbx
        je checkers_LBB181_1
        mov rdi, rbx
        call strlen
        lea rdi, [rax + 1]
        call _ZL8allocatem
        mov qword[r14], rax
        mov rdi, rax
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp strcpy
checkers_LBB181_1:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN14TBaseGraphDrawI14TKlbrGraphDrawE9FreeTitleEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi]
        test rdi, rdi
        je checkers_LBB182_2
        call _ZdlPv
        and qword[rbx], 0
checkers_LBB182_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN14TKlbrGraphDraw9TranslateEi:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test di, di
        js checkers_LBB183_21
        mov eax, edi
        shr eax, 8
        and eax, 127
        cmp eax, 1
        je checkers_LBB183_14
        cmp eax, 28
        je checkers_LBB183_18
        cmp eax, 60
        je checkers_LBB183_17
        cmp eax, 66
        je checkers_LBB183_11
        cmp eax, 72
        je checkers_LBB183_13
        cmp eax, 75
        je checkers_LBB183_16
        cmp eax, 83
        je checkers_LBB183_15
        cmp eax, 80
        je checkers_LBB183_12
        cmp eax, 77
        jne checkers_LBB183_20
        mov eax, 257
        jmp checkers_LBB183_21
checkers_LBB183_11:
        mov eax, 261
        jmp checkers_LBB183_21
checkers_LBB183_12:
        mov eax, 259
        jmp checkers_LBB183_21
checkers_LBB183_13:
        mov eax, 258
        jmp checkers_LBB183_21
checkers_LBB183_14:
        push 27
        jmp checkers_LBB183_19
checkers_LBB183_15:
        mov eax, 260
        jmp checkers_LBB183_21
checkers_LBB183_16:
        mov eax, 256
        jmp checkers_LBB183_21
checkers_LBB183_17:
        mov eax, 262
        jmp checkers_LBB183_21
checkers_LBB183_18:
        push 13
checkers_LBB183_19:
        pop rax
        jmp checkers_LBB183_21
checkers_LBB183_20:
        movzx eax, dil
checkers_LBB183_21:
        pop rbp
        ret
        align 2, 0x90
_ZN9TMainDrawD2Ev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rax, [_ZTV9TMainDraw+16]
        mov qword[rdi], rax
        add rdi, 176
        call _ZN10TPlayArray5ClearEv
        add rbx, 8
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN13TXButtonArray5ClearEv
        align 2, 0x90
_ZN15TBaseCompPlayerIlE8PlayerIDEv:
        push rbp
        mov rbp, rsp
        mov eax, 8192
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE4MoveERN9PlayWrite3PMvE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        mov rbx, rsi
        mov r14, rdi
        lea rdi, [rbp - 40]
        mov esi, 400
        call _ZN15TBaseCompPlayerIlE1ZC2Ei
        lea r15, [rbp - 120]
        mov rdi, r15
        call _ZN8Position4InitEv
        mov rdi, r15
        mov rsi, rbx
        call _ZN9PlayWrite3PMvaSERKS0_
        mov rax, qword[r14 + 8]
        test rax, rax
        je checkers_LBB186_2
        mov rdi, qword[r14 + 16]
        push 1
        pop rsi
        call rax
checkers_LBB186_2:
        mov qword[rsp], 20000000
        lea rsi, [rbp - 40]
        push 6
        pop rdx
        lea rcx, [rbp - 120]
        push -1
        pop r8
        mov rdi, r14
        mov r9, -20000000
        call _ZN15TBaseCompPlayerIlE9FindBMoveERNS0_1ZEiPNS0_4PMvvEill
        mov rax, qword[r14 + 8]
        test rax, rax
        je checkers_LBB186_4
        mov rdi, qword[r14 + 16]
        push -1
        pop rsi
        call rax
checkers_LBB186_4:
        cmp byte[rbp - 87], 0
        je checkers_LBB186_5
        push 1
        pop r14
        lea rsi, [rbp - 120]
        mov rdi, rbx
        call _ZN9PlayWrite3PMvaSERKS0_
        jmp checkers_LBB186_7
checkers_LBB186_5:
        xor r14d, r14d
checkers_LBB186_7:
        lea rdi, [rbp - 40]
        call _ZN15TBaseCompPlayerIlE1Z5ClearEv
        mov eax, r14d
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE8GetValueERK8Positioni:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r10d, edx
        xor ecx, ecx
        test edx, edx
        je checkers_LBB187_89
        mov qword[rbp - 56], 0
checkers_LBB187_2:
        cmp r10d, 1
        jne checkers_LBB187_126
        mov dword[rbp - 44], r10d
        movsx r8d, byte[rsi + 32]
        lea eax, [r8 + 1]
        push 2
        pop rdx
        sub edx, r8d
        push 4
        pop rcx
        sub ecx, r8d
        mov r9d, r8d
        add r9d, 3
        xor edi, edi
        xor r11d, r11d
        xor r14d, r14d
        xor ebx, ebx
        xor r10d, r10d
checkers_LBB187_4:
        cmp rdi, 32
        je checkers_LBB187_13
        movsx r15d, byte[rsi + rdi]
        cmp eax, r15d
        jne checkers_LBB187_7
        inc r10b
        jmp checkers_LBB187_12
checkers_LBB187_7:
        cmp edx, r15d
        jne checkers_LBB187_9
        inc bl
        jmp checkers_LBB187_12
checkers_LBB187_9:
        cmp r9d, r15d
        jne checkers_LBB187_11
        inc r11b
        jmp checkers_LBB187_12
checkers_LBB187_11:
        cmp ecx, r15d
        sete r15b
        add r14b, r15b
checkers_LBB187_12:
        inc rdi
        jmp checkers_LBB187_4
checkers_LBB187_13:
        test r11b, r11b
        jle checkers_LBB187_26
        test r14b, r14b
        jle checkers_LBB187_26
        movsx edi, r10b
        movsx r15d, bl
        add r15d, edi
        cmp r15d, 2
        jg checkers_LBB187_26
        mov dword[rbp - 64], ecx
        mov r15b, 1
        xor r13d, r13d
        push 28
        pop rdi
        xor ecx, ecx
        mov r12b, 1
checkers_LBB187_17:
        cmp r13d, 8
        je checkers_LBB187_103
        mov r8d, r13d
        shr r8d, 1
        add r8d, edi
        mov r8d, r8d
        movsx r8d, byte[rsi + r8]
        cmp eax, r8d
        jne checkers_LBB187_20
        inc r12b
        jmp checkers_LBB187_25
checkers_LBB187_20:
        cmp edx, r8d
        jne checkers_LBB187_22
        inc r15b
        jmp checkers_LBB187_25
checkers_LBB187_22:
        cmp r9d, r8d
        jne checkers_LBB187_24
        or cl, 2
        jmp checkers_LBB187_25
checkers_LBB187_24:
        cmp dword[rbp - 64], r8d
        sete r8b
        or cl, r8b
checkers_LBB187_25:
        inc r13d
        add edi, -4
        jmp checkers_LBB187_17
checkers_LBB187_26:
        movsx eax, r11b
        movsx ecx, r14b
        lea r9d, [rax + rcx]
        inc r9d
        push 31
        pop r10
        xor r11d, r11d
checkers_LBB187_27:
        cmp r11, 32
        je checkers_LBB187_125
        mov dil, byte[rsi + r11]
        lea edx, [rdi - 1]
        cmp dl, 1
        ja checkers_LBB187_61
        test dl, dl
        mov ecx, r10d
        cmove ecx, r11d
        cmp dl, r8b
        setne al
        mov ebx, ecx
        and ebx, 24
        cmp ebx, 8
        jne checkers_LBB187_61
        xor ebx, ebx
        test dl, dl
        setne bl
        mov r15, rbx
        neg r15
        shl r15, 3
        or r15, 8
        add r15, rsi
        mov r14b, 3
        sub r14b, dil
        cmp r14b, byte[r11 + r15]
        je checkers_LBB187_61
        neg al
        or al, 1
        neg ebx
        or ebx, 1
        mov edi, ecx
        and edi, 12
        movsxd r12, ebx
        movsx eax, al
        cmp edi, 8
        jne checkers_LBB187_34
        lea edi, [4*rbx]
        movsxd rdi, edi
        mov r13, rsi
        sub r13, rdi
        mov r15b, 2
        cmp r14b, byte[r13 + r11]
        jne checkers_LBB187_36
checkers_LBB187_33:
        cmp ecx, 11
        jne checkers_LBB187_38
        jmp checkers_LBB187_41
checkers_LBB187_34:
        imul edi, ebx, -12
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_44
        cmp dl, r8b
        sete dil
        mov r15b, 12
        sub r15b, dil
        jmp checkers_LBB187_45
checkers_LBB187_36:
        cmp ecx, 8
        jne checkers_LBB187_49
        xor r15d, r15d
checkers_LBB187_38:
        lea edi, [r11 + rbx]
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        je checkers_LBB187_41
        imul edi, ebx, -3
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        je checkers_LBB187_41
        imul edi, ebx, -7
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_68
checkers_LBB187_41:
        add r15b, 2
checkers_LBB187_42:
        cmp r15b, 2
        ja checkers_LBB187_47
checkers_LBB187_43:
        imul eax, eax, 176
        jmp checkers_LBB187_60
checkers_LBB187_44:
        lea edi, [4*rbx]
        movsxd rdi, edi
        mov r13, rsi
        sub r13, rdi
        mov r15b, 11
        cmp r14b, byte[r13 + r11]
        jne checkers_LBB187_52
checkers_LBB187_45:
        cmp ecx, 12
        jne checkers_LBB187_53
checkers_LBB187_46:
        add r15b, 7
        jmp checkers_LBB187_58
checkers_LBB187_47:
        add ecx, -9
        cmp ecx, 1
        ja checkers_LBB187_61
        shl eax, 7
        jmp checkers_LBB187_60
checkers_LBB187_49:
        mov rdi, rsi
        sub rdi, r12
        cmp r14b, byte[rdi + r11]
        je checkers_LBB187_33
        cmp dl, r8b
        sete dil
        imul r15d, ebx, -9
        add r15d, r11d
        movsxd r15, r15d
        cmp r14b, byte[rsi + r15]
        sete r15b
        or dil, r15b
        je checkers_LBB187_73
        add r15b, r15b
        jmp checkers_LBB187_33
checkers_LBB187_52:
        mov r15b, 5
        cmp ecx, 15
        jne checkers_LBB187_64
checkers_LBB187_53:
        imul edi, ebx, -13
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_56
        cmp dl, r8b
        je checkers_LBB187_57
        add r15b, 12
        jmp checkers_LBB187_58
checkers_LBB187_56:
        imul edi, ebx, -5
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_62
checkers_LBB187_57:
        add r15b, 11
checkers_LBB187_58:
        xor ecx, ecx
        cmp dl, r8b
        sete cl
        movzx edx, r15b
        lea ecx, [2*rcx + 12]
        cmp ecx, edx
        jbe checkers_LBB187_61
        imul eax, eax, 160
checkers_LBB187_60:
        cdq
        idiv r9d
        cdqe
        add qword[rbp - 56], rax
checkers_LBB187_61:
        inc r11
        dec r10d
        jmp checkers_LBB187_27
checkers_LBB187_62:
        imul edi, ebx, -9
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_71
        add r15b, 9
        jmp checkers_LBB187_58
checkers_LBB187_64:
        imul edi, ebx, -7
        add edi, r11d
        movsxd rdi, edi
        mov r15b, 9
        cmp r14b, byte[rsi + rdi]
        je checkers_LBB187_45
        lea edi, [r11 + rbx]
        movsxd rdi, edi
        mov r15b, 8
        cmp r14b, byte[rsi + rdi]
        je checkers_LBB187_45
        imul edi, ebx, -11
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_77
        cmp dl, r8b
        setne r15b
        add r15b, r15b
        or r15b, 5
        jmp checkers_LBB187_45
checkers_LBB187_68:
        cmp dl, r8b
        sete dl
        cmp ecx, 10
        sete dil
        or dil, dl
        jne checkers_LBB187_43
        add ebx, ebx
        movsxd rdx, ebx
        mov rdi, rsi
        sub rdi, rdx
        cmp byte[rdi + r11], r14b
        jne checkers_LBB187_43
        inc r15b
        jmp checkers_LBB187_42
checkers_LBB187_71:
        mov rdi, rsi
        sub rdi, r12
        cmp r14b, byte[rdi + r11]
        jne checkers_LBB187_74
        add r15b, 8
        jmp checkers_LBB187_58
checkers_LBB187_73:
        imul edi, ebx, -5
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        sete r15b
        jmp checkers_LBB187_33
checkers_LBB187_74:
        cmp ecx, 13
        je checkers_LBB187_58
        imul edi, ebx, -14
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_80
        cmp dl, r8b
        jne checkers_LBB187_46
        jmp checkers_LBB187_81
checkers_LBB187_77:
        imul edi, ebx, -3
        add edi, r11d
        movsxd rdi, edi
        mov r15b, 5
        cmp r14b, byte[rsi + rdi]
        je checkers_LBB187_45
        cmp ecx, 14
        jne checkers_LBB187_84
        xor r15d, r15d
        jmp checkers_LBB187_53
checkers_LBB187_80:
        imul edi, ebx, -6
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_82
checkers_LBB187_81:
        add r15b, 5
        jmp checkers_LBB187_58
checkers_LBB187_82:
        imul edi, ebx, -10
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        jne checkers_LBB187_86
        add r15b, 3
        jmp checkers_LBB187_58
checkers_LBB187_84:
        cmp dl, r8b
        sete r13b
        imul edi, ebx, -6
        add edi, r11d
        movsxd r15, edi
        xor edi, edi
        cmp r14b, byte[rsi + r15]
        sete r15b
        or r13b, r15b
        je checkers_LBB187_88
        mov dil, r15b
        lea r15d, [rdi + 2*rdi]
        jmp checkers_LBB187_45
checkers_LBB187_86:
        cmp dl, r8b
        sete dil
        cmp ecx, 14
        sete cl
        or cl, dil
        jne checkers_LBB187_58
        imul ecx, ebx, -15
        add ecx, r11d
        movsxd rcx, ecx
        cmp r14b, byte[rsi + rcx]
        sete cl
        add r15b, cl
        jmp checkers_LBB187_58
checkers_LBB187_88:
        imul edi, ebx, -10
        add edi, r11d
        movsxd rdi, edi
        cmp r14b, byte[rsi + rdi]
        sete r15b
        jmp checkers_LBB187_45
checkers_LBB187_89:
        mov r13d, r10d
        movsx edx, byte[rsi + 32]
        lea r8d, [rdx + 1]
        push 2
        pop r9
        sub r9d, edx
        push 4
        pop r10
        sub r10d, edx
        mov r11d, edx
        add r11d, 3
        push 31
        pop rbx
        lea r14, [checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_PreimSHPos]
        xor r15d, r15d
        xor eax, eax
        mov qword[rbp - 56], 0
checkers_LBB187_90:
        cmp rbx, -1
        je checkers_LBB187_99
        movsx edi, byte[rsi + r15]
        cmp r8d, edi
        jne checkers_LBB187_93
        test dl, dl
        mov rdi, rbx
        cmove rdi, r15
        mov edi, edi
        movsx rdi, word[r14 + 2*rdi]
        add qword[rbp - 56], rdi
        jmp checkers_LBB187_98
checkers_LBB187_93:
        cmp r9d, edi
        jne checkers_LBB187_95
        test dl, dl
        mov rdi, r15
        cmove rdi, rbx
        mov edi, edi
        movsx rdi, word[r14 + 2*rdi]
        sub qword[rbp - 56], rdi
        jmp checkers_LBB187_98
checkers_LBB187_95:
        cmp r11d, edi
        jne checkers_LBB187_97
        inc ecx
        jmp checkers_LBB187_98
checkers_LBB187_97:
        xor r12d, r12d
        cmp r10d, edi
        sete r12b
        add eax, r12d
checkers_LBB187_98:
        inc r15
        dec rbx
        jmp checkers_LBB187_90
checkers_LBB187_99:
        test ecx, ecx
        jle checkers_LBB187_102
        cmp ecx, 1
        mov r10d, r13d
        jne checkers_LBB187_105
        add qword[rbp - 56], 560
        jmp checkers_LBB187_106
checkers_LBB187_102:
        mov r10d, r13d
        jmp checkers_LBB187_106
checkers_LBB187_103:
        cmp cl, 2
        jne checkers_LBB187_110
        movsx r8d, r15b
        xor edi, edi
        mov ax, 128
        xor edx, edx
        idiv r8w
        movsx rax, ax
        add qword[rbp - 56], rax
        jmp checkers_LBB187_113
checkers_LBB187_105:
        imul ecx, ecx, 384
        add ecx, -768
        mov rdx, qword[rbp - 56]
        add rdx, rcx
        add rdx, 992
        mov qword[rbp - 56], rdx
checkers_LBB187_106:
        test eax, eax
        jle checkers_LBB187_2
        cmp eax, 1
        jne checkers_LBB187_109
        add qword[rbp - 56], -560
        jmp checkers_LBB187_2
checkers_LBB187_109:
        imul eax, eax, 384
        add eax, -768
        mov rcx, qword[rbp - 56]
        sub rcx, rax
        add rcx, -992
        mov qword[rbp - 56], rcx
        jmp checkers_LBB187_2
checkers_LBB187_110:
        cmp cl, 1
        jne checkers_LBB187_112
        movsx edi, r12b
        mov ax, 128
        xor edx, edx
        idiv di
        movsx rax, ax
        sub qword[rbp - 56], rax
        mov dil, 1
        jmp checkers_LBB187_113
checkers_LBB187_112:
        xor edi, edi
checkers_LBB187_113:
        cmp r11b, 3
        setge al
        mov edx, r14d
        xor dl, 1
        or dl, r10b
        or dl, bl
        sete dl
        and al, dil
        and al, dl
        cmp al, 1
        jne checkers_LBB187_117
        xor ecx, ecx
        lea rdx, [checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_Best4P_41]
        xor eax, eax
        mov r10d, dword[rbp - 44]
checkers_LBB187_115:
        cmp rcx, 4
        je checkers_LBB187_209
        movsx rdi, byte[rdx + 2*rcx]
        movsx edi, byte[rsi + rdi]
        xor r8d, r8d
        cmp r9d, edi
        sete r8b
        lea edi, [r8 + 2*r8]
        movsx r8, byte[rdx + 2*rcx + 1]
        movsx r8d, byte[rsi + r8]
        cmp r9d, r8d
        sete r8b
        add r8b, dil
        or al, r8b
        inc rcx
        jmp checkers_LBB187_115
checkers_LBB187_117:
        cmp r14b, 3
        jl checkers_LBB187_125
        cmp r11b, 1
        jne checkers_LBB187_125
        test bl, bl
        jne checkers_LBB187_125
        test r10b, r10b
        jne checkers_LBB187_125
        cmp cl, 2
        mov r10d, dword[rbp - 44]
        jne checkers_LBB187_126
        xor edx, edx
        lea rdi, [checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_Best4P_41]
        xor eax, eax
        mov ecx, dword[rbp - 64]
checkers_LBB187_123:
        cmp rdx, 4
        je checkers_LBB187_223
        movsx r8, byte[rdi + 2*rdx]
        movsx r8d, byte[rsi + r8]
        xor r9d, r9d
        cmp ecx, r8d
        sete r9b
        lea r8d, [r9 + 2*r9]
        movsx r9, byte[rdi + 2*rdx + 1]
        movsx r9d, byte[rsi + r9]
        cmp ecx, r9d
        sete r9b
        add r9b, r8b
        or al, r9b
        inc rdx
        jmp checkers_LBB187_123
checkers_LBB187_125:
        mov r10d, dword[rbp - 44]
checkers_LBB187_126:
        cmp r10d, 2
        jne checkers_LBB187_258
        push 2
        pop rdi
        push 4
        pop r14
        movsx eax, byte[rsi + 32]
        lea ecx, [rax + 1]
        sub edi, eax
        lea ebx, [rax + 3]
        mov r11d, r14d
        sub r11d, eax
        xor r9d, r9d
        xor r8d, r8d
        xor edx, edx
        mov qword[rbp - 104], 0
        xor r15d, r15d
checkers_LBB187_128:
        cmp r9, 32
        je checkers_LBB187_137
        movsx r10d, byte[rsi + r9]
        cmp ecx, r10d
        jne checkers_LBB187_131
        inc r8b
        jmp checkers_LBB187_136
checkers_LBB187_131:
        cmp edi, r10d
        jne checkers_LBB187_133
        inc dl
        jmp checkers_LBB187_136
checkers_LBB187_133:
        cmp ebx, r10d
        jne checkers_LBB187_135
        mov r10, qword[rbp - 104]
        inc r10b
        mov qword[rbp - 104], r10
        jmp checkers_LBB187_136
checkers_LBB187_135:
        cmp r11d, r10d
        sete r10b
        add r15b, r10b
checkers_LBB187_136:
        inc r9
        jmp checkers_LBB187_128
checkers_LBB187_137:
        mov r9, qword[rbp - 104]
        test r9b, r9b
        setg cl
        test r15b, r15b
        setg dil
        and dil, cl
        test r8b, r8b
        sete cl
        and cl, dil
        test dl, dl
        sete dl
        test cl, dl
        je checkers_LBB187_258
        mov ecx, r9d
        xor cl, 3
        mov edx, r15d
        xor dl, 1
        or dl, cl
        sete byte[rbp - 68]
        mov dword[rbp - 72], r11d
        mov dword[rbp - 76], ebx
        jne checkers_LBB187_140
        push 1
        pop rdx
        mov cx, 160
        jmp checkers_LBB187_143
checkers_LBB187_140:
        cmp r9b, 1
        jne checkers_LBB187_187
        cmp r15b, 3
        jne checkers_LBB187_187
        xor edx, edx
        mov cx, -160
checkers_LBB187_143:
        mov dword[rbp - 84], ecx
        cmp al, 1
        push 4
        pop r8
        mov r9d, r8d
        sbb r9d, 0
        xor r10d, r10d
        cmp al, 1
        setne r10b
        xor ecx, ecx
        cmp edx, eax
        sete cl
        lea r14d, [rcx + 3]
        movsx eax, byte[rsi + 1]
        add r10d, 3
        cmp r10d, eax
        sete al
        movsx edx, byte[rsi + 12]
        cmp r10d, edx
        sete dl
        or dl, al
        movsx eax, byte[rsi + 19]
        cmp r10d, eax
        sete al
        movsx edi, byte[rsi + 30]
        cmp r10d, edi
        sete dil
        or dil, al
        or dil, dl
        mov byte[rbp - 79], dil
        sub r8d, ecx
        mov dword[rbp - 116], r8d
        movsx eax, byte[rsi]
        cmp r10d, eax
        sete al
        movsx ecx, byte[rsi + 4]
        cmp r10d, ecx
        sete cl
        or cl, al
        movsx eax, byte[rsi + 27]
        cmp r10d, eax
        sete al
        movsx edx, byte[rsi + 31]
        cmp r10d, edx
        sete dl
        or dl, al
        or dl, cl
        mov byte[rbp - 78], dl
        mov qword[rbp - 64], 0
        mov bl, 4
        mov cl, 8
        xor r8d, r8d
        mov qword[rbp - 128], r15
        mov dword[rbp - 44], r9d
        mov dword[rbp - 112], r10d
checkers_LBB187_144:
        cmp r8d, 2
        je checkers_LBB187_185
        cmp r8d, 1
        push 6
        pop rax
        push 16
        pop rdx
        cmove eax, edx
        push 2
        pop rdi
        push 20
        pop rdx
        cmove edi, edx
        cmp byte[rbp - 68], 0
        cmovne edi, eax
        mov dword[rbp - 108], edi
        mov eax, edi
        xor al, 31
        mov byte[rbp - 77], al
        xor r15d, r15d
checkers_LBB187_146:
        cmp r15d, 2
        je checkers_LBB187_184
        xor eax, eax
        cmp r15d, r8d
        sete al
        lea edi, [4*rax]
        mov qword[rbp - 192], rdi
        lea rdx, [rdi + 27]
        mov qword[rbp - 136], rdx
        xor edx, edx
        xor edi, edi
        cmp r15d, 1
        setne dl
        sete dil
        lea r9, [rdi + 8*rdi + 6]
        mov qword[rbp - 184], r9
        lea r9, [rdi + 8*rdi + 16]
        mov qword[rbp - 168], r9
        movzx r9d, byte[rbp - 77]
        movzx r10d, byte[rbp - 108]
        cmove r10d, r9d
        movzx r9d, r10b
        mov qword[rbp - 96], r9
        lea r9, [rax + 2*rax + 5]
        mov qword[rbp - 160], r9
        lea rax, [rax + 2*rax + 23]
        mov qword[rbp - 144], rax
        push 2
        pop r9
        push 29
        pop rax
        cmove r9, rax
        mov qword[rbp - 176], r9
        lea r11d, [8*rdi + 20]
        lea rax, [rdx + 8*rdx]
        add rax, 11
        mov qword[rbp - 152], rax
        lea r13, [checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_PosSH]
        xor r12d, r12d
checkers_LBB187_148:
        cmp r12, 7
        je checkers_LBB187_183
        mov r10b, 1
        xor r9d, r9d
checkers_LBB187_150:
        cmp r9, 3
        je checkers_LBB187_154
        movzx edx, byte[r13 + r9]
        mov al, 31
        sub al, dl
        cmp r15d, 1
        movzx eax, al
        cmovne eax, edx
        cmp r8d, 1
        jne checkers_LBB187_153
        movsx edx, al
        mov eax, edx
        idiv bl
        mov edi, eax
        movsx eax, ah
        shl al, 3
        shl dil, 2
        and dil, 4
        or dil, al
        xor dil, 4
        mov eax, edx
        idiv cl
        add al, dil
checkers_LBB187_153:
        movsx rax, al
        movsx eax, byte[rsi + rax]
        cmp r14d, eax
        sete al
        and r10b, al
        inc r9
        jmp checkers_LBB187_150
checkers_LBB187_154:
        test r10b, 1
        je checkers_LBB187_182
        cmp r12b, 6
        je checkers_LBB187_165
        cmp r12d, 4
        je checkers_LBB187_162
        cmp r12d, 5
        je checkers_LBB187_164
        cmp r12d, 3
        jne checkers_LBB187_167
        cmp byte[rbp - 68], 0
        je checkers_LBB187_172
        mov rax, qword[rbp - 176]
        movsx eax, byte[rsi + rax]
        mov edx, dword[rbp - 112]
        cmp edx, eax
        je checkers_LBB187_182
        mov rax, qword[rbp - 152]
        movsx eax, byte[rsi + rax]
        cmp edx, eax
        mov rax, qword[rbp - 64]
        mov edx, 216
        jmp checkers_LBB187_177
checkers_LBB187_162:
        cmp byte[rbp - 68], 0
        je checkers_LBB187_168
        cmp byte[rbp - 78], 0
        mov rax, qword[rbp - 64]
        mov edx, 216
        cmove eax, edx
        jmp checkers_LBB187_181
checkers_LBB187_164:
        mov rax, qword[rbp - 96]
        movsx eax, byte[rsi + rax]
        cmp dword[rbp - 116], eax
        mov rax, qword[rbp - 64]
        cmove eax, dword[rbp - 84]
        jmp checkers_LBB187_181
checkers_LBB187_165:
        cmp byte[rbp - 68], 0
        je checkers_LBB187_178
        cmp byte[rbp - 79], 0
        mov rax, qword[rbp - 64]
        mov edx, 168
        jmp checkers_LBB187_177
checkers_LBB187_167:
        xor edx, edx
        test r12, r12
        setne dl
        lea eax, [8*rdx + 200]
        shl edx, 3
        xor edx, -200
        cmp byte[rbp - 68], 0
        cmovne edx, eax
        mov qword[rbp - 64], rdx
        jmp checkers_LBB187_182
checkers_LBB187_168:
        mov rax, qword[rbp - 192]
        movsx eax, byte[rsi + rax]
        mov edx, dword[rbp - 44]
        cmp edx, eax
        je checkers_LBB187_182
        mov rax, qword[rbp - 160]
        movsx eax, byte[rsi + rax]
        cmp edx, eax
        je checkers_LBB187_182
        mov rax, qword[rbp - 144]
        movsx eax, byte[rsi + rax]
        cmp edx, eax
        je checkers_LBB187_182
        mov rax, qword[rbp - 136]
        movsx eax, byte[rsi + rax]
        cmp edx, eax
        jmp checkers_LBB187_176
checkers_LBB187_172:
        mov al, 1
        xor edx, edx
        xor edi, edi
checkers_LBB187_173:
        cmp edx, -24
        je checkers_LBB187_175
        lea r9d, [rdi + 2]
        cmp r15d, 1
        cmovne r9d, edi
        shr r9d, 1
        add r9d, r11d
        add r9d, edx
        movsx r9d, byte[rsi + r9]
        cmp dword[rbp - 44], r9d
        setne r9b
        and al, r9b
        inc edi
        add edx, -4
        jmp checkers_LBB187_173
checkers_LBB187_175:
        test al, 1
checkers_LBB187_176:
        mov rax, qword[rbp - 64]
        mov edx, 65320
checkers_LBB187_177:
        cmovne eax, edx
        jmp checkers_LBB187_181
checkers_LBB187_178:
        mov rax, qword[rbp - 184]
        movsx eax, byte[rsi + rax]
        cmp dword[rbp - 44], eax
        je checkers_LBB187_180
        mov rax, qword[rbp - 168]
        movsx eax, byte[rsi + rax]
        cmp dword[rbp - 44], eax
        jne checkers_LBB187_182
checkers_LBB187_180:
        mov ax, -168
checkers_LBB187_181:
        mov qword[rbp - 64], rax
checkers_LBB187_182:
        inc r12
        add r13, 3
        jmp checkers_LBB187_148
checkers_LBB187_183:
        inc r15d
        jmp checkers_LBB187_146
checkers_LBB187_184:
        inc r8d
        mov r15, qword[rbp - 128]
        jmp checkers_LBB187_144
checkers_LBB187_185:
        mov rax, qword[rbp - 64]
        test ax, ax
        mov r11d, dword[rbp - 72]
        mov ebx, dword[rbp - 76]
        push 4
        pop r14
        je checkers_LBB187_187
        movsx rax, ax
        mov rsi, qword[rbp - 56]
        add rsi, rax
        jmp checkers_LBB187_259
checkers_LBB187_187:
        push 20
        pop r10
        xor edx, edx
        xor ecx, ecx
        xor edi, edi
        push 28
        pop rax
checkers_LBB187_188:
        cmp edi, 8
        je checkers_LBB187_195
        mov r8d, edi
        shr r8d, 1
        add r8d, eax
        mov r8d, r8d
        movsx r8d, byte[rsi + r8]
        cmp ebx, r8d
        jne checkers_LBB187_191
        or dl, 2
        jmp checkers_LBB187_193
checkers_LBB187_191:
        cmp r11d, r8d
        jne checkers_LBB187_194
        or dl, 1
checkers_LBB187_193:
        inc cl
checkers_LBB187_194:
        inc edi
        add eax, -4
        jmp checkers_LBB187_188
checkers_LBB187_195:
        cmp r15b, 1
        sete r8b
        mov rax, qword[rbp - 104]
        cmp al, 3
        setge dil
        and dil, r8b
        cmp dl, 2
        sete r8b
        test dil, r8b
        je checkers_LBB187_199
        movsx eax, byte[rsi + 3]
        mov dword[rbp - 96], eax
        movsx eax, byte[rsi + 28]
        mov dword[rbp - 68], eax
        push 1
        pop r14
        xor edx, edx
        push 4
        pop r15
        mov dword[rbp - 44], 0
        xor eax, eax
        xor r8d, r8d
        mov dword[rbp - 64], 0
        push 1
        pop rbx
        mov r10d, dword[rbp - 76]
checkers_LBB187_197:
        cmp r14d, 8
        je checkers_LBB187_203
        mov r12d, r14d
        shr r12d, 1
        add r12d, edx
        mov r9d, dword[rbp - 64]
        mov r13d, r9d
        shr r13d, 1
        add r13d, r15d
        inc r9d
        mov dword[rbp - 64], r9d
        mov r13d, r13d
        movsx r13d, byte[rsi + r13]
        mov r9d, dword[rbp - 72]
        cmp r9d, r13d
        movzx r8d, r8b
        mov edi, r8d
        cmove edi, ebx
        cmp r10d, r13d
        sete r13b
        cmove edi, r8d
        mov r11d, dword[rbp - 44]
        add r11b, r13b
        or al, r13b
        mov r8d, r12d
        movsx r12d, byte[rsi + r8]
        movzx r13d, al
        or al, 2
        cmp r9d, r12d
        mov r8d, edi
        cmove r8d, ebx
        cmp r10d, r12d
        movzx eax, al
        cmovne eax, r13d
        cmove r8d, edi
        sete dil
        add r11b, dil
        mov dword[rbp - 44], r11d
        inc r14d
        add edx, 4
        add r15d, 4
        jmp checkers_LBB187_197
checkers_LBB187_199:
        cmp r15b, 3
        setge r9b
        cmp al, 1
        sete r8b
        and r8b, r9b
        cmp dl, 1
        sete r9b
        and r9b, r8b
        cmp r9b, 1
        jne checkers_LBB187_211
        mov dword[rbp - 68], r10d
        mov r11d, r14d
        movsx eax, byte[rsi + 3]
        mov dword[rbp - 84], eax
        movsx eax, byte[rsi + 28]
        mov dword[rbp - 96], eax
        push 1
        pop r14
        xor r15d, r15d
        mov dword[rbp - 44], 0
        xor edx, edx
        xor r9d, r9d
        mov dword[rbp - 64], 0
        mov eax, dword[rbp - 76]
        mov r10d, dword[rbp - 72]
checkers_LBB187_201:
        cmp r14d, 8
        je checkers_LBB187_215
        mov r12d, r14d
        shr r12d, 1
        add r12d, r15d
        mov edi, dword[rbp - 64]
        mov r13d, edi
        shr r13d, 1
        add r13d, r11d
        inc edi
        mov dword[rbp - 64], edi
        mov r13d, r13d
        movsx r13d, byte[rsi + r13]
        cmp eax, r13d
        movzx r9d, r9b
        mov r8d, r9d
        push 1
        pop rdi
        cmove r8d, edi
        cmp r10d, r13d
        sete r13b
        cmove r8d, r9d
        mov ebx, dword[rbp - 44]
        add bl, r13b
        or dl, r13b
        mov r9d, r12d
        movsx r12d, byte[rsi + r9]
        movzx r13d, dl
        or dl, 2
        cmp eax, r12d
        mov r9d, r8d
        cmove r9d, edi
        cmp r10d, r12d
        movzx edx, dl
        cmovne edx, r13d
        cmove r9d, r8d
        sete r8b
        add bl, r8b
        mov dword[rbp - 44], ebx
        inc r14d
        add r15d, 4
        add r11d, 4
        jmp checkers_LBB187_201
checkers_LBB187_203:
        mov r10d, 4294967295
        movzx r11d, cl
        add r11d, r10d
        xor r10d, r10d
        test cl, cl
        cmovg r10, r11
        mov rdi, qword[rbp - 56]
        sub rdi, r10
        xor ecx, ecx
        mov r11d, dword[rbp - 76]
        cmp r11d, dword[rbp - 96]
        sete cl
        sub rdi, rcx
        xor ecx, ecx
        cmp r11d, dword[rbp - 68]
        sete cl
        sub rdi, rcx
        mov r10, rdi
        movsx ecx, byte[rsi]
        cmp r11d, ecx
        je checkers_LBB187_207
        movsx ecx, byte[rsi + 4]
        cmp r11d, ecx
        je checkers_LBB187_207
        movsx ecx, byte[rsi + 27]
        cmp r11d, ecx
        je checkers_LBB187_207
        movsx ecx, byte[rsi + 31]
        cmp r11d, ecx
        jne checkers_LBB187_226
checkers_LBB187_207:
        test r8b, 1
        je checkers_LBB187_225
        add r10, 4
        jmp checkers_LBB187_226
checkers_LBB187_209:
        cmp al, 4
        jb checkers_LBB187_220
        add qword[rbp - 56], 32
        jmp checkers_LBB187_126
checkers_LBB187_211:
        cmp dl, 1
        sete al
        and dil, al
        cmp dil, 1
        jne checkers_LBB187_236
        xor ecx, ecx
        lea rdx, [checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_Best4P_41]
        xor eax, eax
checkers_LBB187_213:
        cmp rcx, 4
        je checkers_LBB187_240
        movsx rdi, byte[rdx + 2*rcx]
        movsx edi, byte[rsi + rdi]
        xor r8d, r8d
        cmp ebx, edi
        sete r8b
        lea edi, [r8 + 2*r8]
        movsx r8, byte[rdx + 2*rcx + 1]
        movsx r8d, byte[rsi + r8]
        cmp ebx, r8d
        sete r8b
        add r8b, dil
        or al, r8b
        inc rcx
        jmp checkers_LBB187_213
checkers_LBB187_215:
        mov r11d, 4294967295
        movzx ebx, cl
        add ebx, r11d
        xor r11d, r11d
        test cl, cl
        cmovg r11, rbx
        xor ecx, ecx
        mov ebx, dword[rbp - 72]
        cmp ebx, dword[rbp - 84]
        sete cl
        mov r8, qword[rbp - 56]
        add r8, rcx
        mov rcx, r8
        add rcx, r11
        xor r11d, r11d
        cmp ebx, dword[rbp - 96]
        sete r11b
        add r11, rcx
        movsx ecx, byte[rsi]
        cmp ebx, ecx
        je checkers_LBB187_234
        movsx ecx, byte[rsi + 4]
        cmp ebx, ecx
        je checkers_LBB187_234
        movsx ecx, byte[rsi + 27]
        cmp ebx, ecx
        je checkers_LBB187_234
        movsx ecx, byte[rsi + 31]
        cmp ebx, ecx
        je checkers_LBB187_234
        push 2
        pop r12
        jmp checkers_LBB187_248
checkers_LBB187_220:
        test al, al
        je checkers_LBB187_126
        movzx eax, al
        cmp eax, 3
        jne checkers_LBB187_246
        add qword[rbp - 56], 24
        jmp checkers_LBB187_126
checkers_LBB187_223:
        cmp al, 4
        jb checkers_LBB187_243
        add qword[rbp - 56], -32
        jmp checkers_LBB187_126
checkers_LBB187_225:
        dec r10
checkers_LBB187_226:
        movsx ecx, byte[rsi + 14]
        cmp r11d, ecx
        sete dil
        movsx r9d, byte[rsi + 17]
        cmp r11d, r9d
        setne r9b
        cmp dil, r9b
        je checkers_LBB187_228
        mov rsi, r10
        lea rax, [r10 + 2]
        jmp checkers_LBB187_250
checkers_LBB187_228:
        cmp byte[rbp - 44], 2
        jl checkers_LBB187_242
        setne dl
        movzx edx, dl
        sub r10, rdx
        lea rdx, [r10 + 4]
        cmp al, 3
        cmovne rdx, r10
        lea rdi, [rdx + 4]
        add rdx, 16
        test r8b, 1
        cmovne rdx, rdi
        mov qword[rbp - 56], rdx
        jne checkers_LBB187_258
        test al, al
        je checkers_LBB187_258
        mov dword[rbp - 44], ecx
        xor eax, eax
        push 2
        pop r8
        push 28
        pop r9
        push 20
        pop r10
        xor edx, edx
        xor edi, edi
        xor r11d, r11d
        mov r13d, dword[rbp - 72]
        mov ecx, dword[rbp - 76]
checkers_LBB187_232:
        cmp r8d, 8
        je checkers_LBB187_260
        mov ebx, r8d
        shr ebx, 1
        add ebx, r9d
        mov r14d, r11d
        shr r14d, 1
        add r14d, r10d
        mov r14d, r14d
        movsx r14d, byte[rsi + r14]
        cmp r13d, r14d
        sete r15b
        or r15b, dil
        cmp ecx, r14d
        sete r14b
        movzx r15d, r15b
        movzx r12d, dil
        cmovne r12d, r15d
        add al, r14b
        or dl, r14b
        mov edi, ebx
        movsx edi, byte[rsi + rdi]
        movzx ebx, dl
        or dl, 2
        cmp r13d, edi
        sete r14b
        or r14b, r12b
        cmp ecx, edi
        sete r15b
        movzx edx, dl
        cmovne edx, ebx
        movzx edi, r14b
        cmove edi, r12d
        add al, r15b
        inc r11d
        inc r8d
        add r9d, -4
        add r10d, -4
        jmp checkers_LBB187_232
checkers_LBB187_234:
        test r9b, 1
        push 2
        pop r12
        je checkers_LBB187_247
        add r11, -4
        jmp checkers_LBB187_248
checkers_LBB187_236:
        cmp dl, 2
        sete al
        and r8b, al
        cmp r8b, 1
        jne checkers_LBB187_258
        xor ecx, ecx
        lea rdx, [checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_Best4P_41]
        xor eax, eax
checkers_LBB187_238:
        cmp rcx, 4
        je checkers_LBB187_263
        movsx rdi, byte[rdx + 2*rcx]
        movsx edi, byte[rsi + rdi]
        xor r8d, r8d
        cmp r11d, edi
        sete r8b
        lea edi, [r8 + 2*r8]
        movsx r8, byte[rdx + 2*rcx + 1]
        movsx r8d, byte[rsi + r8]
        cmp r11d, r8d
        sete r8b
        add r8b, dil
        or al, r8b
        inc rcx
        jmp checkers_LBB187_238
checkers_LBB187_240:
        cmp al, 3
        jbe checkers_LBB187_265
        mov rsi, qword[rbp - 56]
        add rsi, 3
        jmp checkers_LBB187_259
checkers_LBB187_242:
        mov rsi, r10
        jmp checkers_LBB187_259
checkers_LBB187_243:
        test al, al
        je checkers_LBB187_126
        movzx eax, al
        cmp eax, 3
        jne checkers_LBB187_269
        add qword[rbp - 56], -24
        jmp checkers_LBB187_126
checkers_LBB187_246:
        add qword[rbp - 56], 16
        jmp checkers_LBB187_126
checkers_LBB187_247:
        inc r11
checkers_LBB187_248:
        movsx eax, byte[rsi + 14]
        cmp ebx, eax
        sete r8b
        movsx r10d, byte[rsi + 17]
        cmp ebx, r10d
        setne r10b
        cmp r8b, r10b
        je checkers_LBB187_252
        mov rsi, r11
        lea rax, [r11 - 2]
checkers_LBB187_250:
        cmp byte[rbp - 44], 1
checkers_LBB187_251:
        cmove rsi, rax
        jmp checkers_LBB187_259
checkers_LBB187_252:
        cmp byte[rbp - 44], 2
        jl checkers_LBB187_268
        setne dil
        movzx edi, dil
        lea r8, [r11 + rdi]
        cmp dl, 3
        lea r11, [r11 + rdi - 4]
        cmovne r11, r8
        lea rdi, [r11 - 4]
        add r11, -16
        test r9b, 1
        cmovne r11, rdi
        mov qword[rbp - 56], r11
        jne checkers_LBB187_258
        test dl, dl
        je checkers_LBB187_258
        mov dword[rbp - 44], eax
        xor edx, edx
        push 28
        pop r9
        xor edi, edi
        xor r8d, r8d
        xor r10d, r10d
        mov eax, dword[rbp - 76]
        mov r13d, dword[rbp - 72]
checkers_LBB187_256:
        cmp r12d, 8
        je checkers_LBB187_270
        mov r11d, r12d
        shr r11d, 1
        add r11d, r9d
        mov ebx, r10d
        shr ebx, 1
        mov ecx, dword[rbp - 68]
        add ebx, ecx
        mov ebx, ebx
        movsx ebx, byte[rsi + rbx]
        cmp eax, ebx
        sete r14b
        or r14b, r8b
        cmp r13d, ebx
        sete bl
        movzx r14d, r14b
        movzx r15d, r8b
        cmovne r15d, r14d
        add dl, bl
        or dil, bl
        mov r8d, r11d
        movsx r8d, byte[rsi + r8]
        movzx r11d, dil
        or dil, 2
        cmp eax, r8d
        sete bl
        or bl, r15b
        cmp r13d, r8d
        sete r14b
        movzx edi, dil
        cmovne edi, r11d
        movzx r8d, bl
        cmove r8d, r15d
        add dl, r14b
        inc r10d
        inc r12d
        add r9d, -4
        add ecx, -4
        mov dword[rbp - 68], ecx
        jmp checkers_LBB187_256
checkers_LBB187_258:
        mov rsi, qword[rbp - 56]
checkers_LBB187_259:
        mov rax, rsi
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB187_260:
        movsx r8d, byte[rsi + 2]
        movsx r9d, byte[rsi + 29]
        mov r13, qword[rbp - 56]
        lea r10, [r13 + 4]
        mov r11d, dword[rbp - 76]
        cmp r11d, r9d
        cmove r13, r10
        movsx r9d, byte[rsi + 20]
        cmp r11d, r9d
        cmove r13, r10
        movsx r9d, byte[rsi + 11]
        cmp r11d, r9d
        cmove r13, r10
        cmp r11d, r8d
        cmove r13, r10
        mov r8, r13
        cmp r11d, dword[rbp - 44]
        jne checkers_LBB187_273
        movsx ecx, byte[rsi + 13]
        cmp r11d, ecx
        je checkers_LBB187_280
        movsx ecx, byte[rsi + 22]
        jmp checkers_LBB187_275
checkers_LBB187_263:
        cmp al, 3
        jbe checkers_LBB187_277
        mov rsi, qword[rbp - 56]
        add rsi, -3
        jmp checkers_LBB187_259
checkers_LBB187_265:
        test al, al
        mov rsi, qword[rbp - 56]
        je checkers_LBB187_259
        movzx eax, al
        cmp eax, 3
        jne checkers_LBB187_283
        add rsi, 2
        jmp checkers_LBB187_259
checkers_LBB187_268:
        mov rsi, r11
        jmp checkers_LBB187_259
checkers_LBB187_269:
        add qword[rbp - 56], -16
        jmp checkers_LBB187_126
checkers_LBB187_270:
        movsx eax, byte[rsi + 2]
        movsx r9d, byte[rsi + 29]
        mov r12, qword[rbp - 56]
        lea r10, [r12 - 4]
        mov r11d, dword[rbp - 72]
        cmp r11d, r9d
        cmove r12, r10
        movsx r9d, byte[rsi + 20]
        cmp r11d, r9d
        cmove r12, r10
        movsx r9d, byte[rsi + 11]
        cmp r11d, r9d
        cmove r12, r10
        cmp r11d, eax
        cmove r12, r10
        mov r9, r12
        cmp r11d, dword[rbp - 44]
        jne checkers_LBB187_284
        movsx eax, byte[rsi + 13]
        cmp r11d, eax
        je checkers_LBB187_289
        movsx eax, byte[rsi + 22]
        jmp checkers_LBB187_286
checkers_LBB187_273:
        movsx ecx, byte[rsi + 9]
        cmp r11d, ecx
        je checkers_LBB187_280
        movsx ecx, byte[rsi + 18]
checkers_LBB187_275:
        cmp r11d, ecx
        je checkers_LBB187_280
        mov rsi, r8
        lea rcx, [r8 + 2]
        cmp al, 1
        cmove rsi, rcx
        jmp checkers_LBB187_259
checkers_LBB187_277:
        test al, al
        mov rsi, qword[rbp - 56]
        je checkers_LBB187_259
        movzx eax, al
        cmp eax, 3
        jne checkers_LBB187_292
        add rsi, -2
        jmp checkers_LBB187_259
checkers_LBB187_280:
        cmp al, 2
        jl checkers_LBB187_288
        lea rsi, [r8 + 4]
        cmp dl, 3
        cmovne rsi, r8
        test dil, 1
        je checkers_LBB187_293
        add rsi, 4
        jmp checkers_LBB187_259
checkers_LBB187_283:
        inc rsi
        jmp checkers_LBB187_259
checkers_LBB187_284:
        movsx eax, byte[rsi + 9]
        cmp r11d, eax
        je checkers_LBB187_289
        movsx eax, byte[rsi + 18]
checkers_LBB187_286:
        cmp r11d, eax
        je checkers_LBB187_289
        mov rsi, r9
        lea rax, [r9 - 2]
        cmp dl, 1
        jmp checkers_LBB187_251
checkers_LBB187_288:
        xor ecx, ecx
        cmp al, 1
        sete cl
        mov rsi, r8
        add rsi, rcx
        jmp checkers_LBB187_259
checkers_LBB187_289:
        cmp dl, 2
        jl checkers_LBB187_294
        lea rsi, [r9 - 4]
        cmp dil, 3
        cmovne rsi, r9
        test r8b, 1
        je checkers_LBB187_295
        add rsi, -4
        jmp checkers_LBB187_259
checkers_LBB187_292:
        dec rsi
        jmp checkers_LBB187_259
checkers_LBB187_293:
        add rsi, 16
        jmp checkers_LBB187_259
checkers_LBB187_294:
        xor eax, eax
        cmp dl, 1
        sete al
        mov rsi, r9
        sub rsi, rax
        jmp checkers_LBB187_259
checkers_LBB187_295:
        add rsi, -16
        jmp checkers_LBB187_259
        align 2, 0x90
_ZN15TBaseCompPlayerIlE1ZC2Ei:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov dword[rdi], esi
        and dword[rdi + 4], 0
        movsxd r15, esi
        push 80
        pop rcx
        mov rax, r15
        mul rcx
        push -1
        pop rdi
        cmovno rdi, rax
        call _ZL8allocatem
        mov r14, rax
        test r15d, r15d
        je checkers_LBB188_3
        imul r12, r15, 80
        mov r15, r14
checkers_LBB188_2:
        mov rdi, r15
        call _ZN8Position4InitEv
        add r15, 80
        add r12, -80
        jne checkers_LBB188_2
checkers_LBB188_3:
        mov qword[rbx + 8], r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN9PlayWrite3PMvaSERKS0_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZN8PositionaSERKS_
        movups xmm0, dqword[rbx + 33]
        movups xmm1, dqword[rbx + 49]
        movups dqword[r14 + 33], xmm0
        movups dqword[r14 + 49], xmm1
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE9FindBMoveERNS0_1ZEiPNS0_4PMvvEill:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov qword[rbp - 120], r9
        mov r14d, r8d
        mov rbx, rcx
        mov r12, rsi
        mov r15, rdi
        mov qword[rbp - 80], rdx
        cmp edx, 3
        jl checkers_LBB190_3
        mov rax, qword[r15 + 8]
        test rax, rax
        je checkers_LBB190_3
        mov rdi, qword[r15 + 16]
        xor esi, esi
        call rax
checkers_LBB190_3:
        mov eax, dword[r12 + 4]
        mov dword[rbp - 64], eax
        test r14d, r14d
        mov qword[rbp - 88], r15
        mov qword[rbp - 128], rbx
        js checkers_LBB190_6
        test rbx, rbx
        jne checkers_LBB190_7
        mov al, 1
        mov dword[rbp - 60], eax
        mov eax, dword[rbp - 64]
        mov r15d, eax
        jmp checkers_LBB190_8
checkers_LBB190_6:
        mov rdi, r12
        call _ZN15TBaseCompPlayerIlE1Z6AddPosEv
        movsxd r14, dword[r12 + 4]
        lea eax, [r14 + 1]
        mov dword[r12 + 4], eax
        imul rdi, r14, 80
        add rdi, qword[r12 + 8]
        mov rsi, rbx
        call _ZN15TBaseCompPlayerIlE4PMvvaSERKS1_
checkers_LBB190_7:
        mov byte[rbx + 33], 0
        mov r15d, dword[r12 + 4]
        mov dword[rbp - 60], 0
checkers_LBB190_8:
        movsxd rax, r14d
        imul r13, rax, 80
        mov rsi, qword[r12 + 8]
        add rsi, r13
        lea rbx, [rbp - 224]
        mov rdi, rbx
        call _ZN9PlayWrite3PMvC2ERKS0_
        xor edx, edx
        mov r14, qword[rbp - 80]
        test r14d, r14d
        setle dl
        mov rdi, r12
        mov rsi, rbx
        call _ZN15TBaseCompPlayerIlE1Z12FindAllMovesEN9PlayWrite3PMvEi
        movsxd rdx, dword[r12 + 4]
        cmp edx, r15d
        jne checkers_LBB190_12
        mov r15, r13
        mov rbx, qword[r12 + 8]
        test r14d, r14d
        jg checkers_LBB190_15
        lea r14, [rbx + r15]
        push -1
        pop rsi
        mov rdi, r14
        call _ZNK8Position10AllCanMoveEi
        test eax, eax
        je checkers_LBB190_15
        mov rdi, qword[rbp - 88]
        mov rax, qword[rdi]
        mov rsi, r14
        xor edx, edx
        call qword[rax + 16]
        jmp checkers_LBB190_16
checkers_LBB190_12:
        mov r8, r15
        mov r14, r13
        mov qword[rbp - 112], rax
        mov eax, dword[rbp - 60]
        mov ecx, eax
        not cl
        lea eax, [r15 + 1]
        mov qword[rbp - 48], rdx
        cmp edx, eax
        sete dl
        cmp dword[rbp - 64], r8d
        setl sil
        and sil, cl
        and sil, dl
        cmp sil, 1
        jne checkers_LBB190_17
        movsxd rax, r8d
        imul rbx, rax, 80
        mov rsi, qword[r12 + 8]
        add rsi, rbx
        mov rdi, qword[rbp - 128]
        call _ZN15TBaseCompPlayerIlE4PMvvaSERKS1_
        add rbx, qword[r12 + 8]
        push -1
        pop rsi
        mov rdi, rbx
        call _ZNK8Position10AllCanMoveEi
        test eax, eax
        mov rdi, qword[rbp - 88]
        je checkers_LBB190_25
        mov rax, qword[rdi]
        mov rsi, rbx
        xor edx, edx
        call qword[rax + 16]
        mov r13, rax
        neg r13
        jmp checkers_LBB190_26
checkers_LBB190_15:
        add rbx, r15
        mov rdi, rbx
        call _ZN15TBaseCompPlayerIlE12GetLossValueERK8Position
checkers_LBB190_16:
        mov r13, rax
        jmp checkers_LBB190_54
checkers_LBB190_17:
        mov qword[rbp - 96], r14
        cmp dword[rbp - 80], 2
        mov r13, qword[rbp - 88]
        mov qword[rbp - 56], r8
        jl checkers_LBB190_23
        mov qword[rbp - 136], r12
        cmp dword[rbp - 48], eax
        setle al
        or al, byte[rbp - 60]
        je checkers_LBB190_32
checkers_LBB190_19:
        mov rsi, qword[rbp - 56]
        movsxd rbx, esi
        imul r14, rbx, 80
        mov r12, qword[rbp - 136]
checkers_LBB190_20:
        mov rdx, qword[rbp - 48]
        cmp rbx, rdx
        jge checkers_LBB190_22
        mov rsi, qword[r12 + 8]
        add rsi, r14
        mov rdi, r13
        xor edx, edx
        call _ZN15TBaseCompPlayerIlE12GetFullValueERK8Positioni
        mov rsi, qword[rbp - 56]
        mov rcx, qword[r12 + 8]
        mov qword[rcx + r14 + 72], rax
        inc rbx
        add r14, 80
        jmp checkers_LBB190_20
checkers_LBB190_22:
        mov rdi, r12
        call _ZN15TBaseCompPlayerIlE1Z4SortEii
        mov r8, qword[rbp - 56]
checkers_LBB190_23:
        mov r15, qword[rbp + 16]
        mov rdx, qword[rbp - 112]
        test edx, edx
        mov rcx, qword[rbp - 120]
        je checkers_LBB190_27
        xor eax, eax
        mov rbx, qword[rbp - 80]
        jmp checkers_LBB190_28
checkers_LBB190_25:
        mov rdi, rbx
        call _ZN15TBaseCompPlayerIlE12GetLossValueERK8Position
        mov r13, rax
        not r13
checkers_LBB190_26:
        mov r15, r14
        jmp checkers_LBB190_54
checkers_LBB190_27:
        mov rsi, qword[r12 + 8]
        add rsi, qword[rbp - 96]
        mov rax, qword[r13]
        mov rdi, r13
        mov rbx, qword[rbp - 80]
        mov edx, ebx
        call qword[rax + 16]
        mov r8, qword[rbp - 56]
        mov rdx, qword[rbp - 112]
        mov rcx, qword[rbp - 120]
checkers_LBB190_28:
        push 1
        pop rdi
        cmp r15, 10000001
        mov rsi, qword[rbp - 48]
        jl checkers_LBB190_30
        not r15
        jmp checkers_LBB190_37
checkers_LBB190_30:
        cmp r15, -10000001
        jg checkers_LBB190_35
        mov rsi, rdi
        jmp checkers_LBB190_36
checkers_LBB190_32:
        mov rax, qword[rbp - 48]
        sub eax, dword[rbp - 56]
        lea r15d, [rax + rax]
        mov qword[rbp - 144], rax
        dec eax
        mov dword[rbp - 100], eax
checkers_LBB190_33:
        sub r15d, 1
        jb checkers_LBB190_19
        mov rdi, qword[rbp - 144]
        mov dword[rbp - 68], r15d
        call _Z6randomi
        mov ebx, eax
        mov r14, qword[rbp - 56]
        lea r15d, [rbx + r14]
        mov edi, dword[rbp - 100]
        call _Z6randomi
        lea ecx, [rax + r14]
        xor r14d, r14d
        cmp eax, ebx
        setge r14b
        add r14d, ecx
        movsxd rax, r15d
        imul r12, rax, 80
        mov r13, qword[rbp - 136]
        mov rsi, qword[r13 + 8]
        add rsi, r12
        lea r15, [rbp - 224]
        mov rdi, r15
        call _ZN15TBaseCompPlayerIlE4PMvvC2ERKS1_
        mov rdi, qword[r13 + 8]
        movsxd rax, r14d
        imul rbx, rax, 80
        lea rsi, [rdi + rbx]
        add rdi, r12
        call _ZN15TBaseCompPlayerIlE4PMvvaSERKS1_
        add rbx, qword[r13 + 8]
        mov r13, qword[rbp - 88]
        mov rdi, rbx
        mov rsi, r15
        call _ZN15TBaseCompPlayerIlE4PMvvaSERKS1_
        mov r15d, dword[rbp - 68]
        jmp checkers_LBB190_33
checkers_LBB190_35:
        mov rsi, rax
checkers_LBB190_36:
        sub rsi, r15
        mov r15, rsi
        mov rsi, qword[rbp - 48]
checkers_LBB190_37:
        cmp rcx, 10000001
        mov qword[rbp - 80], rax
        jl checkers_LBB190_39
        not rcx
        jmp checkers_LBB190_42
checkers_LBB190_39:
        cmp rcx, -10000001
        jg checkers_LBB190_41
        mov rax, rdi
checkers_LBB190_41:
        sub rax, rcx
        mov rcx, rax
        mov rsi, qword[rbp - 48]
checkers_LBB190_42:
        lea eax, [rbx + rdx]
        dec eax
        mov dword[rbp - 68], eax
        mov r13d, 20000000
checkers_LBB190_43:
        cmp r8d, esi
        jge checkers_LBB190_46
        cmp rcx, r15
        jle checkers_LBB190_46
        mov qword[rsp], rcx
        mov rdi, qword[rbp - 88]
        mov rsi, r12
        mov edx, dword[rbp - 68]
        mov r14, r12
        mov r12, rcx
        xor ecx, ecx
        mov rbx, r8
        mov r9, r15
        call _ZN15TBaseCompPlayerIlE9FindBMoveERNS0_1ZEiPNS0_4PMvvEill
        mov r8, rbx
        cmp r12, rax
        mov rcx, rax
        cmovl rcx, r12
        cmp rax, r13
        mov edx, dword[rbp - 56]
        cmovl edx, r8d
        mov dword[rbp - 56], edx
        cmovl r13, rax
        mov rsi, qword[rbp - 48]
        cmovl r12, rcx
        mov rcx, r12
        mov r12, r14
        inc r8d
        jmp checkers_LBB190_43
checkers_LBB190_46:
        cmp r13, -10000001
        jg checkers_LBB190_48
        not r13
        mov r15, qword[rbp - 96]
        jmp checkers_LBB190_52
checkers_LBB190_48:
        cmp r13, 10000001
        mov r15, qword[rbp - 96]
        jl checkers_LBB190_50
        push 1
        pop rax
        jmp checkers_LBB190_51
checkers_LBB190_50:
        mov rax, qword[rbp - 80]
checkers_LBB190_51:
        sub rax, r13
        mov r13, rax
checkers_LBB190_52:
        cmp byte[rbp - 60], 0
        mov eax, dword[rbp - 56]
        jne checkers_LBB190_54
        cdqe
        imul rsi, rax, 80
        add rsi, qword[r12 + 8]
        mov rdi, qword[rbp - 128]
        call _ZN15TBaseCompPlayerIlE4PMvvaSERKS1_
checkers_LBB190_54:
        mov rax, qword[r12 + 8]
        mov qword[rax + r15 + 72], r13
        mov eax, dword[rbp - 64]
        mov dword[r12 + 4], eax
        mov rax, r13
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE1Z6AddPosEv:
        push rbp
        mov rbp, rsp
        mov esi, dword[rdi + 4]
        inc esi
        pop rbp
        jmp _ZN15TBaseCompPlayerIlE1Z6AddPosEi
        align 2, 0x90
_ZN15TBaseCompPlayerIlE4PMvvaSERKS1_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZN9PlayWrite3PMvaSERKS0_
        mov rax, qword[rbx + 72]
        mov qword[r14 + 72], rax
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE1Z12FindAllMovesEN9PlayWrite3PMvEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov r12d, edx
        mov ebx, dword[rdi + 4]
        mov byte[rsi + 33], 1
        xor r13d, r13d
        push 1
        pop r14
        mov qword[rbp - 64], rsi
        mov qword[rbp - 56], rdi
        push -1
        pop r15
checkers_LBB193_1:
        cmp r13, 32
        je checkers_LBB193_5
        movsx eax, byte[rsi + r13]
        movsx ecx, byte[rsi + 32]
        lea edx, [rcx + 1]
        cmp edx, eax
        sete dl
        add ecx, 3
        cmp ecx, eax
        sete al
        or al, dl
        cmp al, 1
        jne checkers_LBB193_4
        mov byte[rsi + 34], r13b
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov edx, r13d
        mov ecx, r14d
        mov r8d, r14d
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov edx, r13d
        mov ecx, r14d
        mov r8d, r15d
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov edx, r13d
        mov ecx, r15d
        mov r8d, r14d
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        mov edx, r13d
        mov ecx, r15d
        mov r8d, r15d
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
checkers_LBB193_4:
        inc r13
        jmp checkers_LBB193_1
checkers_LBB193_5:
        cmp dword[rdi + 4], ebx
        jne checkers_LBB193_33
        xor r14d, r14d
        test r12d, r12d
        je checkers_LBB193_7
checkers_LBB193_33:
        mov byte[rsi + 33], 0
        mov eax, r14d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB193_7:
        mov byte[rsi + 33], 2
        xor r14d, r14d
        xor edi, edi
checkers_LBB193_8:
        cmp rdi, 32
        je checkers_LBB193_33
        movsx eax, byte[rsi + rdi]
        movsx ecx, byte[rsi + 32]
        lea edx, [rcx + 1]
        cmp edx, eax
        mov qword[rbp - 72], rdi
        jne checkers_LBB193_17
        mov byte[rsi + 34], dil
        mov eax, edi
        shr eax, 2
        xor edx, edx
        cmp cl, 1
        setne dl
        lea r15d, [rax + 2*rdx]
        dec r15d
        cmp r15d, 7
        ja checkers_LBB193_32
        mov rcx, qword[rbp - 72]
        and ecx, 3
        and eax, 1
        lea r12d, [rax + 2*rcx]
        xor r12d, 1
        lea ebx, [r12 - 1]
        inc r12d
        lea r13d, [4*r15]
checkers_LBB193_12:
        cmp ebx, r12d
        jg checkers_LBB193_32
        cmp ebx, 7
        ja checkers_LBB193_16
        mov r14d, ebx
        shr r14d, 1
        or r14d, r13d
        cmp byte[rsi + r14], 0
        jne checkers_LBB193_16
        mov rdi, qword[rbp - 56]
        call _ZN15TBaseCompPlayerIlE1Z6AddPosEv
        mov rax, qword[rbp - 56]
        movsxd rax, dword[rax + 4]
        imul rdi, rax, 80
        mov rax, qword[rbp - 56]
        add rdi, qword[rax + 8]
        mov rsi, qword[rbp - 64]
        call _ZN9PlayWrite3PMvaSERKS0_
        mov rdi, qword[rbp - 56]
        movsxd rax, dword[rdi + 4]
        imul rax, rax, 80
        add rax, qword[rdi + 8]
        mov rcx, qword[rbp - 72]
        mov byte[rcx + rax], 0
        mov rax, qword[rbp - 64]
        mov al, byte[rax + 32]
        cmp al, 1
        sete cl
        movsxd rdx, dword[rdi + 4]
        imul rdx, rdx, 80
        add rdx, qword[rdi + 8]
        add cl, cl
        inc cl
        test r15d, r15d
        movzx ecx, cl
        push 1
        pop rsi
        cmovne ecx, esi
        test al, al
        mov esi, ecx
        push 3
        pop r8
        cmove esi, r8d
        cmp r15d, 7
        cmovne esi, ecx
        add sil, al
        mov byte[r14 + rdx], sil
        mov rsi, qword[rbp - 64]
        mov rax, qword[rdi + 8]
        movsxd rcx, dword[rdi + 4]
        imul rcx, rcx, 80
        mov byte[rax + rcx + 35], r14b
        movsxd rax, dword[rdi + 4]
        imul rax, rax, 80
        cmp byte[rsi + 32], 0
        mov rcx, qword[rdi + 8]
        sete byte[rcx + rax + 32]
        inc dword[rdi + 4]
checkers_LBB193_16:
        add ebx, 2
        jmp checkers_LBB193_12
checkers_LBB193_17:
        add ecx, 3
        cmp ecx, eax
        jne checkers_LBB193_32
        mov rax, qword[rbp - 72]
        mov ecx, eax
        and ecx, -4
        add ecx, -4
        mov dword[rbp - 92], ecx
        mov byte[rsi + 34], al
        mov edx, eax
        shr edx, 2
        and eax, 3
        mov ecx, edx
        and ecx, 1
        lea eax, [rcx + 2*rax]
        mov ecx, eax
        xor ecx, 1
        xor eax, 6
        mov dword[rbp - 88], eax
        push 7
        pop rdi
        mov qword[rbp - 128], rdx
        sub edi, edx
        mov dword[rbp - 96], edi
        mov qword[rbp - 120], rcx
        lea eax, [rcx - 1]
        mov dword[rbp - 76], eax
        push -1
        pop rax
        mov edi, eax
checkers_LBB193_19:
        cmp edi, 1
        jg checkers_LBB193_32
        mov rax, qword[rbp - 120]
        add eax, edi
        cmp eax, 7
        ja checkers_LBB193_31
        test edi, edi
        mov eax, dword[rbp - 88]
        cmovs eax, dword[rbp - 120]
        mov dword[rbp - 100], eax
        mov byte[rbp - 41], -8
        push -4
        pop rax
        mov dword[rbp - 84], eax
        mov eax, dword[rbp - 92]
        mov dword[rbp - 80], eax
        push -1
        pop rax
        mov ecx, eax
        mov qword[rbp - 144], rdi
checkers_LBB193_22:
        cmp ecx, 1
        jg checkers_LBB193_31
        mov rax, qword[rbp - 128]
        mov qword[rbp - 136], rcx
        add eax, ecx
        cmp eax, 7
        ja checkers_LBB193_30
        movzx eax, byte[rbp - 41]
        add eax, 4
        mov dword[rbp - 104], eax
        cmp dword[rbp - 136], 0
        mov r15d, dword[rbp - 96]
        cmovs r15d, dword[rbp - 128]
        mov eax, dword[rbp - 100]
        cmp eax, r15d
        cmovb r15d, eax
        mov eax, dword[rbp - 80]
        mov r13d, eax
        mov r8d, eax
        mov r9d, dword[rbp - 76]
checkers_LBB193_25:
        sub r15d, 1
        jb checkers_LBB193_30
        mov eax, r9d
        cdq
        push 2
        pop rcx
        idiv ecx
        mov r12d, eax
        lea r14d, [r8 + r12]
        movsxd rbx, r14d
        cmp byte[rsi + rbx], 0
        jne checkers_LBB193_30
        mov dword[rbp - 108], r9d
        mov qword[rbp - 152], r8
        mov rdi, qword[rbp - 56]
        call _ZN15TBaseCompPlayerIlE1Z6AddPosEv
        mov rax, qword[rbp - 56]
        movsxd rax, dword[rax + 4]
        imul rdi, rax, 80
        mov rax, qword[rbp - 56]
        add rdi, qword[rax + 8]
        mov rsi, qword[rbp - 64]
        call _ZN9PlayWrite3PMvaSERKS0_
        mov rdx, qword[rbp - 56]
        mov eax, r14d
        mov rsi, qword[rbp - 72]
        cmp rsi, rax
        je checkers_LBB193_29
        movsxd rax, dword[rdx + 4]
        imul rax, rax, 80
        add rax, qword[rdx + 8]
        mov cl, byte[rsi + rax]
        mov byte[rbx + rax], cl
        mov byte[rsi + rax], 0
checkers_LBB193_29:
        add r12d, r13d
        mov rax, qword[rdx + 8]
        movsxd rcx, dword[rdx + 4]
        imul rcx, rcx, 80
        mov byte[rax + rcx + 35], r12b
        movsxd rax, dword[rdx + 4]
        imul rax, rax, 80
        mov rsi, qword[rbp - 64]
        cmp byte[rsi + 32], 0
        mov rcx, qword[rdx + 8]
        sete byte[rcx + rax + 32]
        inc dword[rdx + 4]
        mov rdi, qword[rbp - 144]
        mov r9d, dword[rbp - 108]
        add r9d, edi
        mov r8, qword[rbp - 152]
        add r8d, dword[rbp - 84]
        add r13d, dword[rbp - 104]
        jmp checkers_LBB193_25
checkers_LBB193_30:
        mov rcx, qword[rbp - 136]
        add ecx, 2
        add dword[rbp - 80], 8
        add dword[rbp - 84], 8
        add byte[rbp - 41], 8
        jmp checkers_LBB193_22
checkers_LBB193_31:
        add edi, 2
        add dword[rbp - 76], 2
        jmp checkers_LBB193_19
checkers_LBB193_32:
        mov rdi, qword[rbp - 72]
        inc rdi
        xor r14d, r14d
        jmp checkers_LBB193_8
        align 2, 0x90
_ZN9PlayWrite3PMvC2ERKS0_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZN8PositionC2ERKS_
        movups xmm0, dqword[rbx + 33]
        movups xmm1, dqword[rbx + 49]
        movups dqword[r14 + 49], xmm1
        movups dqword[r14 + 33], xmm0
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE12GetLossValueERK8Position:
        push rbp
        mov rbp, rsp
        movsx ecx, byte[rdi + 32]
        lea edx, [rcx + 1]
        push 2
        pop rsi
        sub esi, ecx
        push 4
        pop r8
        sub r8d, ecx
        add ecx, 3
        mov rax, -11000021
        xor r9d, r9d
checkers_LBB195_1:
        cmp r9, 32
        je checkers_LBB195_10
        movsx r10d, byte[rdi + r9]
        cmp edx, r10d
        jne checkers_LBB195_4
        add rax, -10000
        jmp checkers_LBB195_9
checkers_LBB195_4:
        cmp esi, r10d
        jne checkers_LBB195_6
        add rax, -100
        jmp checkers_LBB195_9
checkers_LBB195_6:
        cmp ecx, r10d
        jne checkers_LBB195_8
        add rax, -80000
        jmp checkers_LBB195_9
checkers_LBB195_8:
        lea r11, [rax - 100]
        cmp r8d, r10d
        cmove rax, r11
checkers_LBB195_9:
        inc r9
        jmp checkers_LBB195_1
checkers_LBB195_10:
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE4PMvvC2ERKS1_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZN9PlayWrite3PMvC2ERKS0_
        mov rax, qword[rbx + 72]
        mov qword[r14 + 72], rax
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE12GetFullValueERK8Positioni:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        push -1
        pop rsi
        mov rdi, r14
        call _ZNK8Position10AllCanMoveEi
        test eax, eax
        jne checkers_LBB197_3
        push -1
        pop rsi
        mov rdi, r14
        call _ZNK8Position9AllCanEatEi
        test eax, eax
        je checkers_LBB197_2
checkers_LBB197_3:
        mov rax, qword[r15]
        mov rax, qword[rax + 16]
        mov rdi, r15
        mov rsi, r14
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
checkers_LBB197_2:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN15TBaseCompPlayerIlE12GetLossValueERK8Position
        align 2, 0x90
_ZN15TBaseCompPlayerIlE1Z4SortEii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov rbx, rdi
        mov rax, 4294967296
        movsxd r12, esi
        movsxd rcx, edx
        mov qword[rbp - 48], rcx
        mov r13, r12
        shl r13, 32
        add r13, rax
        imul r14, r12, 80
        add r14, 80
        lea r15, [rbp - 152]
        mov rax, r12
checkers_LBB198_1:
        inc rax
        cmp rax, qword[rbp - 48]
        jge checkers_LBB198_7
        imul rsi, rax, 80
        add rsi, qword[rbx + 8]
        mov rdi, r15
        mov r15, rax
        call _ZN15TBaseCompPlayerIlE4PMvvC2ERKS1_
        mov qword[rbp - 64], r14
        mov qword[rbp - 72], r13
        mov qword[rbp - 56], r15
checkers_LBB198_3:
        mov rdi, qword[rbx + 8]
        cmp r15, r12
        jle checkers_LBB198_6
        mov rax, qword[rdi + r14 - 8]
        cmp rax, qword[rbp - 80]
        jle checkers_LBB198_6
        lea rsi, [r14 + rdi]
        add rsi, -80
        add rdi, r14
        call _ZN15TBaseCompPlayerIlE4PMvvaSERKS1_
        dec r15
        mov rax, -4294967296
        add r13, rax
        add r14, -80
        jmp checkers_LBB198_3
checkers_LBB198_6:
        sar r13, 32
        imul rax, r13, 80
        add rdi, rax
        lea r15, [rbp - 152]
        mov rsi, r15
        call _ZN15TBaseCompPlayerIlE4PMvvaSERKS1_
        mov rax, 4294967296
        mov r13, qword[rbp - 72]
        add r13, rax
        mov r14, qword[rbp - 64]
        add r14, 80
        mov rax, qword[rbp - 56]
        jmp checkers_LBB198_1
checkers_LBB198_7:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE1Z6AddPosEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, dword[rdi]
        cmp r13d, esi
        jge checkers_LBB199_9
        mov rbx, rdi
        mov r14, qword[rdi + 8]
        lea eax, [2*rsi + 10]
        mov dword[rdi], eax
        movsxd r12, eax
        push 80
        pop rcx
        mov rax, r12
        mul rcx
        push -1
        pop rdi
        cmovno rdi, rax
        call _ZL8allocatem
        mov qword[rbp - 48], rax
        test r12d, r12d
        je checkers_LBB199_4
        imul r15, r12, 80
        mov r12, qword[rbp - 48]
checkers_LBB199_3:
        mov rdi, r12
        call _ZN8Position4InitEv
        add r12, 80
        add r15, -80
        jne checkers_LBB199_3
checkers_LBB199_4:
        mov rax, qword[rbp - 48]
        mov qword[rbx + 8], rax
        test r14, r14
        je checkers_LBB199_9
        xor r15d, r15d
        test r13d, r13d
        cmovle r13d, r15d
        imul r12, r13, 80
checkers_LBB199_6:
        cmp r12, r15
        je checkers_LBB199_8
        lea rsi, [r14 + r15]
        mov rdi, qword[rbx + 8]
        add rdi, r15
        call _ZN15TBaseCompPlayerIlE4PMvvaSERKS1_
        add r15, 80
        jmp checkers_LBB199_6
checkers_LBB199_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
checkers_LBB199_8:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZdlPv
        align 2, 0x90
_ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r10d, edx
        mov r14, rsi
        push 4
        pop rsi
        mov eax, edx
        cdq
        idiv esi
        mov r15d, eax
        and eax, 1
        lea ebx, [rax + 2*rdx]
        xor ebx, 1
        movsxd rax, r10d
        mov qword[rbp - 96], rax
        movsx eax, byte[r14 + rax]
        movsx r9d, byte[r14 + 32]
        lea edx, [r9 + 1]
        cmp edx, eax
        mov qword[rbp - 56], rdi
        jne checkers_LBB200_12
        lea eax, [rbx + 2*rcx]
        lea esi, [r15 + 2*r8]
        cmp eax, 8
        setb dl
        cmp esi, 8
        setb r11b
        and r11b, dl
        cmp r11b, 1
        jne checkers_LBB200_34
        shr eax, 1
        lea r12d, [rax + 4*rsi]
        cmp byte[r14 + r12], 0
        jne checkers_LBB200_34
        add ebx, ecx
        add r15d, r8d
        push 2
        pop r11
        mov eax, ebx
        cdq
        idiv r11d
        lea eax, [rax + 4*r15]
        movsxd r15, eax
        mov bl, byte[r14 + r15]
        movsx eax, bl
        sub r11d, r9d
        cmp r11d, eax
        sete dl
        push 4
        pop r11
        sub r11d, r9d
        cmp r11d, eax
        sete al
        or al, dl
        cmp al, 1
        jne checkers_LBB200_34
        mov byte[r14 + r15], 0
        cmp r10d, r12d
        je checkers_LBB200_6
        mov rdx, qword[rbp - 96]
        mov al, byte[r14 + rdx]
        mov byte[r14 + r12], al
        mov byte[r14 + rdx], 0
checkers_LBB200_6:
        mov byte[rbp - 112], bl
        mov al, byte[r14 + 32]
        test al, al
        sete r9b
        cmp esi, 7
        sete dl
        test r9b, dl
        jne checkers_LBB200_8
        cmp al, 1
        sete al
        test esi, esi
        sete dl
        and dl, al
        cmp dl, 1
        jne checkers_LBB200_9
checkers_LBB200_8:
        add byte[r14 + r12], 2
checkers_LBB200_9:
        mov al, byte[r14 + 33]
        inc al
        mov byte[r14 + 33], al
        movzx eax, al
        mov byte[r14 + rax + 33], r12b
        mov eax, dword[rdi + 4]
        mov dword[rbp - 72], eax
        mov rsi, r14
        mov edx, r12d
        mov rbx, rcx
        mov r13, r8
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov r8d, ebx
        neg r8d
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        mov edx, r12d
        mov ecx, r13d
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        neg r13d
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        mov edx, r12d
        mov ecx, r13d
        mov r8d, ebx
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov rdi, qword[rbp - 56]
        mov eax, dword[rbp - 72]
        cmp dword[rdi + 4], eax
        jne checkers_LBB200_11
        mov rbx, rdi
        call _ZN15TBaseCompPlayerIlE1Z6AddPosEv
        movsxd rax, dword[rbx + 4]
        imul rdi, rax, 80
        add rdi, qword[rbx + 8]
        mov rsi, r14
        call _ZN9PlayWrite3PMvaSERKS0_
        movsxd rax, dword[rbx + 4]
        imul rax, rax, 80
        cmp byte[r14 + 32], 0
        mov rcx, qword[rbx + 8]
        sete byte[rcx + rax + 32]
        inc dword[rbx + 4]
checkers_LBB200_11:
        dec byte[r14 + 33]
        mov al, byte[rbp - 112]
        mov byte[r14 + r15], al
        mov byte[r14 + r12], 0
        mov al, byte[r14 + 32]
        inc al
        mov rcx, qword[rbp - 96]
        mov byte[r14 + rcx], al
        jmp checkers_LBB200_34
checkers_LBB200_12:
        add r9d, 3
        cmp r9d, eax
        jne checkers_LBB200_34
        push 7
        pop rdx
        mov eax, edx
        sub eax, ebx
        test ecx, ecx
        cmovs eax, ebx
        sub edx, r15d
        test r8d, r8d
        cmovs edx, r15d
        cmp eax, edx
        cmovl edx, eax
        cmp edx, 2
        jl checkers_LBB200_34
        mov rax, qword[rbp - 96]
        mov byte[r14 + rax], 0
        inc byte[r14 + 33]
        mov eax, dword[rdi + 4]
        mov dword[rbp - 60], eax
        mov eax, ecx
        neg eax
        mov dword[rbp - 128], eax
        mov eax, r8d
        neg eax
        mov dword[rbp - 124], eax
        lea eax, [rdx + 1]
        mov qword[rbp - 160], rax
        neg edx
        mov qword[rbp - 72], rbx
        lea esi, [rbx + rcx]
        mov qword[rbp - 168], r15
        lea r9d, [r15 + r8]
        lea r13d, [4*r9]
        lea eax, [4*r8]
        mov dword[rbp - 88], eax
        and r9d, 63
        shl r9d, 2
        mov qword[rbp - 80], r9
        mov eax, r8d
        and eax, 63
        shl eax, 2
        mov dword[rbp - 132], eax
        push 1
        pop r12
        push -1
        pop r11
        mov qword[rbp - 144], r8
        push 4
        pop r10
        mov qword[rbp - 152], r14
        mov qword[rbp - 104], rcx
        mov qword[rbp - 120], rdx
checkers_LBB200_15:
        lea eax, [rdx + r12]
        cmp eax, 1
        mov qword[rbp - 112], r11
        je checkers_LBB200_16
        mov dword[rbp - 64], esi
        mov eax, esi
        cdq
        push 2
        pop rsi
        idiv esi
        lea r15d, [rax + r13]
        movsxd rbx, r15d
        movsx r9d, byte[r14 + rbx]
        test r9d, r9d
        je checkers_LBB200_26
        test r11d, r11d
        jns checkers_LBB200_24
        movsx eax, byte[r14 + 32]
        push 2
        pop rdx
        sub edx, eax
        cmp edx, r9d
        sete dl
        mov esi, r10d
        sub esi, eax
        cmp esi, r9d
        sete al
        or al, dl
        mov eax, r12d
        je checkers_LBB200_24
        jmp checkers_LBB200_30
checkers_LBB200_26:
        test r11d, r11d
        js checkers_LBB200_31
        mov cl, byte[r14 + 32]
        add cl, 3
        mov byte[r14 + rbx], cl
        add eax, dword[rbp - 80]
        movzx ecx, byte[r14 + 33]
        mov byte[r14 + rcx + 33], al
        lea eax, [r11 + 1]
        cmp r12d, eax
        jne checkers_LBB200_29
        mov rsi, r14
        mov edx, r15d
        mov rcx, qword[rbp - 104]
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov r8, qword[rbp - 144]
        mov rdi, qword[rbp - 56]
checkers_LBB200_29:
        mov rsi, r14
        mov edx, r15d
        mov ecx, r8d
        mov r8d, dword[rbp - 128]
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov rdi, qword[rbp - 56]
        mov rsi, r14
        mov edx, r15d
        mov ecx, dword[rbp - 124]
        mov r15, qword[rbp - 104]
        mov r8d, r15d
        call _ZN15TBaseCompPlayerIlE1Z12FindSideEatsERN9PlayWrite3PMvEiii
        mov r8, qword[rbp - 144]
        mov rcx, r15
        mov rdi, qword[rbp - 56]
        mov rax, qword[rbp - 112]
        mov r15d, dword[rbp - 84]
        mov dl, byte[rbp - 41]
        mov r9d, edx
        push 4
        pop r10
checkers_LBB200_30:
        mov byte[r14 + rbx], 0
        mov r11d, eax
        mov dword[rbp - 84], r15d
        mov byte[rbp - 41], r9b
checkers_LBB200_31:
        inc r12d
        mov esi, dword[rbp - 64]
        add esi, ecx
        add r13d, dword[rbp - 88]
        mov rax, qword[rbp - 80]
        add eax, dword[rbp - 132]
        mov qword[rbp - 80], rax
        mov rdx, qword[rbp - 120]
        jmp checkers_LBB200_15
checkers_LBB200_24:
        jmp checkers_LBB200_17
checkers_LBB200_16:
        mov r12, qword[rbp - 160]
checkers_LBB200_17:
        mov eax, dword[rbp - 60]
        cmp dword[rdi + 4], eax
        mov rdx, qword[rbp - 168]
        jne checkers_LBB200_32
        test r11d, r11d
        js checkers_LBB200_32
        lea ebx, [r12 - 1]
        mov rax, qword[rbp - 104]
        imul eax, ebx
        mov rcx, qword[rbp - 72]
        add ecx, eax
        mov qword[rbp - 72], rcx
        mov eax, r8d
        imul eax, ebx
        mov ecx, edx
        shl ecx, 2
        lea r14d, [rcx + 4*rax]
        dec r12b
        mov eax, r12d
        mul r8b
        shl al, 2
        lea ecx, [4*rdx]
        add cl, al
        movzx edx, cl
        shl r8b, 2
        neg r8b
        movzx eax, r8b
        mov dword[rbp - 120], eax
        mov r12, qword[rbp - 152]
checkers_LBB200_20:
        cmp ebx, r11d
        jle checkers_LBB200_32
        mov r13, qword[rbp - 72]
        mov eax, r13d
        mov dword[rbp - 80], edx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov r15d, eax
        lea eax, [r14 + r15]
        mov dword[rbp - 64], eax
        call _ZN15TBaseCompPlayerIlE1Z6AddPosEv
        mov rax, qword[rbp - 56]
        movsxd rax, dword[rax + 4]
        imul rdi, rax, 80
        mov rax, qword[rbp - 56]
        add rdi, qword[rax + 8]
        mov rsi, r12
        call _ZN9PlayWrite3PMvaSERKS0_
        mov r11, qword[rbp - 112]
        mov rdi, qword[rbp - 56]
        mov al, byte[r12 + 32]
        add al, 3
        movsxd rcx, dword[rdi + 4]
        imul rcx, rcx, 80
        add rcx, qword[rdi + 8]
        movsxd rdx, dword[rbp - 64]
        mov byte[rdx + rcx], al
        mov edx, dword[rbp - 80]
        add r15d, edx
        movsxd rax, dword[rdi + 4]
        movzx ecx, byte[r12 + 33]
        imul rax, rax, 80
        add rax, qword[rdi + 8]
        mov byte[rcx + rax + 33], r15b
        movsxd rax, dword[rdi + 4]
        imul rax, rax, 80
        cmp byte[r12 + 32], 0
        mov rcx, qword[rdi + 8]
        sete byte[rcx + rax + 32]
        inc dword[rdi + 4]
        sub r13d, dword[rbp - 104]
        mov qword[rbp - 72], r13
        sub r14d, dword[rbp - 88]
        add edx, dword[rbp - 120]
        dec ebx
        jmp checkers_LBB200_20
checkers_LBB200_32:
        mov rcx, qword[rbp - 152]
        dec byte[rcx + 33]
        mov al, byte[rcx + 32]
        add al, 3
        mov rdx, qword[rbp - 96]
        mov byte[rcx + rdx], al
        test r11d, r11d
        js checkers_LBB200_34
        movsxd rax, dword[rbp - 84]
        mov dl, byte[rbp - 41]
        mov byte[rcx + rax], dl
checkers_LBB200_34:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN15TBaseCompPlayerIlE1Z5ClearEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je checkers_LBB201_2
        call _ZdlPv
        and qword[rbx + 8], 0
checkers_LBB201_2:
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
checkers_L__const__ZNK8Position5WriteEPci_SYMBOL:
        db 48,82,66,88,90
        align 8
_ZN16TProjectivePoint3EpsE:
        dq 0x3d719799812dea11
        align 8
_ZN16TProjectivePoint2FRE:
        dq 0x40c3880000000000
checkers_L_str:
        db 84,104,101,32,99,104,101,99,107,101,114,115,32,103,97,109,101,46,0
checkers_L_str_2:
        db 82,101,100,32,109,111,118,101,115,46,0
checkers_L_str_3:
        db 66,108,117,101,32,109,111,118,101,115,46,0
checkers_L_str_4:
        db 80,108,101,97,115,101,32,119,97,105,116,46,0
checkers_L_str_5:
        db 82,101,100,32,119,105,110,115,46,0
checkers_L_str_6:
        db 66,108,117,101,32,119,105,110,115,46,0
checkers_L_str_7:
        db 68,114,97,119,46,0
checkers_L_str_8:
        db 82,101,100,32,0
checkers_L_str_9:
        db 66,108,117,101,32,0
checkers_L_str_10:
        db 109,97,107,101,32,97,32,119,114,111,110,103,32,109,111,118,101,46,0
checkers_L_str_11:
        db 99,111,117,108,100,32,110,111,116,32,109,97,107,101,32,97,32,109,111,118,101,46,0
checkers_L_str_12:
        db 69,110,100,32,111,102,32,116,104,101,32,103,97,109,101,46,0
checkers_L_str_13:
        db 32,40,89,111,117,32,119,105,110,41,0
checkers_L_str_14:
        db 32,40,89,111,117,32,108,111,115,101,41,0
checkers_L_str_15:
        db 32,40,82,101,100,32,119,105,110,41,0
checkers_L_str_16:
        db 32,40,66,108,117,101,32,119,105,110,41,0
checkers_L_str_17:
        db 87,114,111,110,103,32,109,111,118,101,46,0
checkers_L_str_18:
        db 73,116,32,105,115,110,39,116,32,121,111,117,114,32,99,104,101,99,107,101,114,46,0
checkers_L_str_19:
        db 84,104,101,32,99,101,108,108,32,105,115,32,102,114,101,101,46,0
checkers_L_str_20:
        db 67,104,101,99,107,101,114,115,32,109,97,121,32,98,101,32,109,111,118,101,100,32,111,110,108,121,32,111,110,32,97,32,102,114,101,101,32,99,101,108,108,46,0
checkers_L_str_21:
        db 89,111,117,32,109,117,115,116,32,101,97,116,32,97,32,99,104,101,99,107,101,114,46,0
checkers_L_str_22:
        db 89,111,117,32,109,117,115,116,32,101,97,116,32,109,111,114,101,32,99,104,101,99,107,101,114,115,46,0
checkers_L_str_23:
        db 84,104,101,32,99,104,101,99,107,101,114,32,104,97,118,101,32,110,111,32,109,111,118,101,115,46,0
checkers_L_str_24:
        db 67,104,101,99,107,101,114,115,32,109,97,121,32,110,111,116,32,98,101,32,109,111,118,101,100,32,98,97,99,107,46,0
checkers_L_str_25:
        db 73,116,32,105,115,32,110,111,116,32,97,32,100,97,109,107,97,46,0
checkers_L_str_26:
        db 67,104,101,99,107,101,114,115,32,109,97,121,32,98,101,32,109,111,118,101,100,32,111,110,108,121,32,97,108,111,110,103,32,100,105,97,103,111,110,97,108,46,0
checkers_L_str_27:
        db 89,111,117,32,109,97,121,32,110,111,116,32,101,97,116,32,121,111,117,114,32,99,104,101,99,107,101,114,115,46,0
checkers_L_str_28:
        db 89,111,117,32,109,97,121,32,110,111,116,32,101,97,116,32,109,111,114,101,32,116,104,97,110,32,111,110,101,32,99,104,101,99,107,101,114,32,97,116,32,97,32,116,105,109,101,46,0
checkers_L_str_29:
        db 67,104,101,99,107,101,114,115,32,109,97,121,32,110,111,116,32,116,117,114,110,32,98,97,99,107,32,119,104,101,110,32,101,97,116,105,110,103,46,0
        align 16
_ZL10r_ch_lines:
        dq 0x3fe999999999999a
        dq 0x3fe6666666666666
        dq 0x3fe3333333333333
        dq 0x3fe0000000000000
        align 4
checkers_L__const__ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi_numDST:
        dd 2
        dd 4
        align 16
checkers_L__const__ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi_MULT:
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 1
        dd 4294967295
        dd 1
        dd 1
        dd 1
        dd 4294967295
        dd 4294967295
        dd 1
        dd 4294967295
        dd 1
        dd 4294967295
        dd 1
        dd 1
        align 16
checkers_L__const__ZNK8TChBoard6DrawILEP14TKlbrGraphDrawddi_DP:
        dq 0x3feb333333333333
        dq 0x3feccccccccccccd
        dq 0x3fee666666666666
checkers_L_str_30:
        db 98,108,117,101,58,32,0
checkers_L_str_31:
        db 114,101,100,58,32,0
checkers_L_str_32:
        db 105,110,112,117,116,0
checkers_L_str_33:
        db 99,111,109,112,117,116,101,114,0
        align 8
_ZTV8TXButton:
        dq 0
        dq 0
        dq _ZN8TXButtonD2Ev
        dq _ZN8TXButtonD0Ev
        dq _ZN8TXButton4DrawEP14TKlbrGraphDrawiimmmi
        dq _ZN8TXButton9ButtonPntEiiRii
        align 8
_ZTV10TextButton:
        dq 0
        dq 0
        dq _ZN8TXButtonD2Ev
        dq _ZN10TextButtonD0Ev
        dq _ZN10TextButton4DrawEP14TKlbrGraphDrawiimmmi
        dq _ZN8TXButton9ButtonPntEiiRii
        align 8
_ZTV12TMultiButton:
        dq 0
        dq 0
        dq _ZN12TMultiButtonD2Ev
        dq _ZN12TMultiButtonD0Ev
        dq _ZN12TMultiButton4DrawEP14TKlbrGraphDrawiimmmi
        dq _ZN12TMultiButton9ButtonPntEiiRii
        align 8
_ZTV9TMainDraw:
        dq 0
        dq 0
        dq _ZN9TMainDraw4DrawEP14TKlbrGraphDrawii
        dq _ZN9TMainDraw5DrawBEP14TKlbrGraphDrawR8TChBoard
        dq _ZN9TMainDraw8GetDSizeEii
        dq _ZN9TMainDraw9ButtonPntEiiiiRii
checkers_L_str_34:
        db 115,97,118,101,46,99,104,101,0
checkers_L_str_35:
        db 45,45,0
checkers_L_str_36:
        db 45,115,115,102,0
checkers_L_str_37:
        db 45,115,97,118,101,0
checkers_L_str_38:
        db 67,104,101,99,107,101,114,115,0
        align 8
_ZTV15TBaseCompPlayerIlE:
        dq 0
        dq 0
        dq _ZN15TBaseCompPlayerIlE8PlayerIDEv
        dq _ZN15TBaseCompPlayerIlE4MoveERN9PlayWrite3PMvE
        dq _ZN15TBaseCompPlayerIlE8GetValueERK8Positioni
        align 16
checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_PreimSHPos:
        dw 243
        dw 243
        dw 243
        dw 245
        dw 240
        dw 240
        dw 240
        dw 240
        dw 244
        dw 244
        dw 244
        dw 244
        dw 245
        dw 248
        dw 248
        dw 245
        dw 249
        dw 250
        dw 250
        dw 248
        dw 256
        dw 260
        dw 260
        dw 256
        dw 280
        dw 280
        dw 280
        dw 260
        dw 280
        dw 280
        dw 280
        dw 280
        align 16
checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_PosSH:
        db 13,17,18
        db 6,17,18
        db 9,21,22
        db 17,18,19
        db 9,10,15
        db 11,14,18
        db 2,14,18
checkers_L__const__ZN15TBaseCompPlayerIlE8GetValueERK8Positioni_Best4P_41:
        db 0,9
        db 4,13
        db 31,22
        db 27,18
        _ZN8PositionC1ERKS_ = _ZN8PositionC2ERKS_
        _ZN8TChBoardC1Ei = _ZN8TChBoardC2Ei
        _ZN9TMainDataC1Ei = _ZN9TMainDataC2Ei
align 16
checkers_initial:
        _ZZN9TMainDraw10InitButtonEvE15newgame_literal = checkers_rw + ($ - checkers_initial)
        db 110,101,119,32,103,97,109,101,0
        _ZZN9TMainDraw10InitButtonEvE12list_literal = checkers_rw + ($ - checkers_initial)
        db 108,105,115,116,0
        _ZZN9TMainDraw10InitButtonEvE14delete_literal = checkers_rw + ($ - checkers_initial)
        db 100,101,108,101,116,101,0
        _ZZN9TMainDraw10InitButtonEvE13clear_literal = checkers_rw + ($ - checkers_initial)
        db 99,108,101,97,114,0
        _ZZN9TMainDraw10InitButtonEvE19rotateboard_literal = checkers_rw + ($ - checkers_initial)
        db 114,111,116,97,116,101,32,98,111,97,114,100,0
        _ZZN9TMainDraw10InitButtonEvE12exit_literal = checkers_rw + ($ - checkers_initial)
        db 101,120,105,116,0
        _ZZN9TMainDraw10InitButtonEvE11one_literal = checkers_rw + ($ - checkers_initial)
        db 49,0
        _ZZN9TMainDraw10InitButtonEvE12dash_literal = checkers_rw + ($ - checkers_initial)
        db 45,0
        _ZZN9TMainDraw10InitButtonEvE12plus_literal = checkers_rw + ($ - checkers_initial)
        db 43,0
        _ZZN9TMainDraw10InitButtonEvE17leftshift_literal = checkers_rw + ($ - checkers_initial)
        db 60,60,0
        _ZZN9TMainDraw10InitButtonEvE18rightshift_literal = checkers_rw + ($ - checkers_initial)
        db 62,62,0
        _ZZN9TMainDraw10InitButtonEvE16lessthan_literal = checkers_rw + ($ - checkers_initial)
        db 60,0
        _ZZN9TMainDraw10InitButtonEvE19greaterthan_literal = checkers_rw + ($ - checkers_initial)
        db 62,0
        _ZZN9TMainDraw10InitButtonEvE11xor_literal = checkers_rw + ($ - checkers_initial)
        db 94,0
checkers_initial_end:
align 8
checkers_constructors:
checkers_constructors_end:
virtual at checkers_bss
        align 8
pixels:
        dq 0
        align 8
_ZL4heap:
        rb 8
        align 4
_ZL10hook_count:
        rb 4
        align 16
_ZL10exit_hooks:
        rb 128
        align 4
_ZN8THistory4NHidE:
        dd 0
        align 4
ssf:
        dd 0
        align 16
r_circle_pnt:
        rb 208
        align 16
r_star_pnt:
        rb 208
        align 4
_ZL4seed:
        rb 4
align 16
checkers_rw:
        rb checkers_initial_end - checkers_initial
end virtual
