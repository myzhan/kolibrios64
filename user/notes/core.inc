; Generated native x86-64 assembly.
        align 2, 0x90
_ZN5llist9ClearListEv:
        push rbp
        mov rbp, rsp
        and qword[rdi + 40], 0
        and dword[rdi + 32], 0
        and qword[rdi + 24], 0
        pop rbp
        ret
        align 2, 0x90
_ZN5llist8SetSizesEiiiii:
        push rbp
        mov rbp, rsp
        mov dword[rdi], esi
        mov dword[rdi + 4], edx
        mov dword[rdi + 8], ecx
        mov dword[rdi + 12], r8d
        cmp r9d, 2
        push 1
        pop rcx
        cmovge ecx, r9d
        mov dword[rdi + 16], ecx
        movzx edx, byte[rdi + 53]
        mov eax, ecx
        sub eax, edx
        push 2
        pop rsi
        cdq
        idiv esi
        mov dword[rdi + 48], eax
        mov eax, r8d
        cdq
        idiv ecx
        mov dword[rdi + 28], eax
        mov byte[rdi + 55], 3
        pop rbp
        jmp _ZN5llist19CheckDoesValuesOkeyEv
        align 2, 0x90
_ZN5llist19CheckDoesValuesOkeyEv:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 24]
        mov edx, dword[rdi + 28]
        mov esi, dword[rdi + 32]
        lea r8d, [rsi + rdx]
        mov ecx, eax
        sub ecx, edx
        cmp r8d, eax
        cmovle ecx, esi
        jg cmm_LBB2_2
        test ecx, ecx
        jns cmm_LBB2_3
cmm_LBB2_2:
        xor edx, edx
        test ecx, ecx
        cmovg edx, ecx
        mov dword[rdi + 32], edx
cmm_LBB2_3:
        mov ecx, dword[rdi + 44]
        cmp ecx, eax
        jl cmm_LBB2_5
        dec eax
        mov dword[rdi + 44], eax
        mov ecx, eax
cmm_LBB2_5:
        mov edx, dword[rdi + 36]
        mov eax, dword[rdi + 40]
        cmp eax, edx
        jl cmm_LBB2_7
        mov dword[rdi + 40], edx
        mov eax, edx
cmm_LBB2_7:
        test ecx, ecx
        jns cmm_LBB2_9
        and dword[rdi + 44], 0
cmm_LBB2_9:
        test eax, eax
        jns cmm_LBB2_11
        and dword[rdi + 40], 0
cmm_LBB2_11:
        pop rbp
        ret
        align 2, 0x90
_ZN5llist7SetFontEjjj:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 52], sil
        mov byte[rdi + 53], dl
        mov byte[rdi + 54], cl
        pop rbp
        ret
        align 2, 0x90
_ZN5llist11MouseScrollEj:
        mov ecx, dword[rdi + 24]
        mov r8d, dword[rdi + 28]
        xor eax, eax
        mov edx, ecx
        sub edx, r8d
        jle cmm_LBB4_8
        cmp si, 1
        je cmm_LBB4_5
        movzx ecx, si
        cmp ecx, 65535
        jne cmm_LBB4_8
        mov ecx, dword[rdi + 32]
        test ecx, ecx
        je cmm_LBB4_8
        movzx eax, byte[rdi + 55]
        mov edx, ecx
        sub edx, eax
        inc eax
        xor esi, esi
        cmp ecx, eax
        cmovg esi, edx
        mov dword[rdi + 32], esi
        jmp cmm_LBB4_7
cmm_LBB4_5:
        mov esi, dword[rdi + 32]
        add r8d, esi
        cmp r8d, ecx
        je cmm_LBB4_8
        movzx eax, byte[rdi + 55]
        add r8d, eax
        add esi, eax
        cmp r8d, ecx
        cmovl edx, esi
        mov dword[rdi + 32], edx
cmm_LBB4_7:
        push rbp
        mov rbp, rsp
        call _ZN5llist19CheckDoesValuesOkeyEv
        push 1
        pop rax
        pop rbp
cmm_LBB4_8:
        ret
        align 2, 0x90
_ZN5llist9MouseOverEii:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        cmp eax, esi
        jge cmm_LBB5_5
        add eax, dword[rdi + 8]
        cmp eax, esi
        jle cmm_LBB5_5
        mov eax, dword[rdi + 4]
        cmp eax, edx
        jge cmm_LBB5_5
        add eax, dword[rdi + 12]
        cmp eax, edx
        jle cmm_LBB5_5
        push 1
        pop rax
        jmp cmm_LBB5_6
cmm_LBB5_5:
        xor eax, eax
cmm_LBB5_6:
        pop rbp
        ret
        align 2, 0x90
_ZN5llist12ProcessMouseEii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, dword[rdi + 16]
        xor ebx, ebx
        test r13d, r13d
        jle cmm_LBB6_10
        mov r12d, edx
        mov r15d, esi
        mov r14, rdi
        call _ZN5llist9MouseOverEii
        test eax, eax
        je cmm_LBB6_10
        sub r12d, dword[r14 + 4]
        mov eax, r12d
        cdq
        idiv r13d
        add eax, dword[r14 + 32]
        xor ebx, ebx
        cmp eax, dword[r14 + 44]
        je cmm_LBB6_5
        cmp eax, dword[r14 + 24]
        jge cmm_LBB6_5
        mov dword[r14 + 44], eax
        push 1
        pop rbx
cmm_LBB6_5:
        cmp byte[r14 + 58], 0
        je cmm_LBB6_10
        mov ecx, dword[r14 + 20]
        test ecx, ecx
        jle cmm_LBB6_10
        sub r15d, dword[r14]
        mov eax, r15d
        cdq
        idiv ecx
        cmp eax, dword[r14 + 40]
        je cmm_LBB6_10
        cmp eax, dword[r14 + 36]
        jge cmm_LBB6_10
        push 1
        pop rbx
        mov dword[r14 + 40], eax
cmm_LBB6_10:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN5llist10ProcessKeyEj:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[rdi + 58], 0
        je cmm_LBB7_25
        test byte[_ZL12key_modifier], 12
        je cmm_LBB7_13
        cmp esi, 81
        je cmm_LBB7_36
        cmp esi, 72
        je cmm_LBB7_32
        cmp esi, 73
        je cmm_LBB7_35
        cmp esi, 75
        je cmm_LBB7_21
        cmp esi, 77
        je cmm_LBB7_22
        cmp esi, 79
        je cmm_LBB7_23
        cmp esi, 80
        je cmm_LBB7_31
        xor eax, eax
        cmp esi, 71
        jne cmm_LBB7_38
        mov rdi, rbx
        call _ZN5llist7KeyHomeEv
        jmp cmm_LBB7_11
cmm_LBB7_25:
        cmp esi, 71
        je cmm_LBB7_33
        cmp esi, 72
        je cmm_LBB7_32
        cmp esi, 73
        je cmm_LBB7_35
        cmp esi, 79
        je cmm_LBB7_34
        cmp esi, 81
        je cmm_LBB7_36
        xor eax, eax
        cmp esi, 80
        je cmm_LBB7_31
        jmp cmm_LBB7_38
cmm_LBB7_13:
        cmp esi, 71
        je cmm_LBB7_11
        cmp esi, 72
        je cmm_LBB7_32
        cmp esi, 73
        je cmm_LBB7_35
        cmp esi, 81
        je cmm_LBB7_36
        cmp esi, 77
        je cmm_LBB7_22
        cmp esi, 79
        je cmm_LBB7_24
        cmp esi, 80
        je cmm_LBB7_31
        xor eax, eax
        cmp esi, 75
        jne cmm_LBB7_38
cmm_LBB7_21:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist7KeyLeftEv
cmm_LBB7_31:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist7KeyDownEv
cmm_LBB7_35:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist7KeyPgUpEv
cmm_LBB7_36:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist9KeyPgDownEv
cmm_LBB7_32:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist5KeyUpEv
cmm_LBB7_22:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist8KeyRightEv
cmm_LBB7_11:
        cmp dword[rbx + 40], 0
        je cmm_LBB7_12
        and dword[rbx + 40], 0
        push 1
        pop rax
        jmp cmm_LBB7_38
cmm_LBB7_34:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist6KeyEndEv
cmm_LBB7_33:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist7KeyHomeEv
cmm_LBB7_23:
        mov rdi, rbx
        call _ZN5llist6KeyEndEv
cmm_LBB7_24:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist9KeyEndHorEv
cmm_LBB7_12:
        xor eax, eax
cmm_LBB7_38:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN5llist7KeyHomeEv:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 44]
        xor eax, eax
        or ecx, dword[rdi + 32]
        je cmm_LBB8_2
        and dword[rdi + 32], 0
        and dword[rdi + 44], 0
        push 1
        pop rax
cmm_LBB8_2:
        pop rbp
        ret
        align 2, 0x90
_ZN5llist6KeyEndEv:
        mov ecx, dword[rdi + 24]
        lea edx, [rcx - 1]
        cmp dword[rdi + 44], edx
        jne cmm_LBB9_1
        sub ecx, dword[rdi + 28]
        xor eax, eax
        cmp dword[rdi + 32], ecx
        jne cmm_LBB9_3
        ret
cmm_LBB9_1:
        sub ecx, dword[rdi + 28]
cmm_LBB9_3:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 44], edx
        mov dword[rdi + 32], ecx
        call _ZN5llist19CheckDoesValuesOkeyEv
        push 1
        pop rax
        pop rbp
        ret
        align 2, 0x90
_ZN5llist7KeyLeftEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 40]
        test eax, eax
        jle cmm_LBB10_2
        dec eax
        jmp cmm_LBB10_5
cmm_LBB10_2:
        mov rdi, rbx
        call _ZN5llist5KeyUpEv
        test eax, eax
        je cmm_LBB10_3
        mov eax, dword[rbx + 36]
cmm_LBB10_5:
        mov dword[rbx + 40], eax
        push 1
        pop rax
cmm_LBB10_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB10_3:
        xor eax, eax
        jmp cmm_LBB10_6
        align 2, 0x90
_ZN5llist8KeyRightEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 40]
        cmp eax, dword[rdi + 36]
        jge cmm_LBB11_2
        inc eax
        jmp cmm_LBB11_3
cmm_LBB11_2:
        mov rdi, rbx
        call _ZN5llist7KeyDownEv
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je cmm_LBB11_4
cmm_LBB11_3:
        mov dword[rbx + 40], eax
        push 1
        pop rax
cmm_LBB11_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN5llist10KeyHomeHorEv:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 40], 0
        je cmm_LBB12_1
        and dword[rdi + 40], 0
        push 1
        pop rax
        jmp cmm_LBB12_3
cmm_LBB12_1:
        xor eax, eax
cmm_LBB12_3:
        pop rbp
        ret
        align 2, 0x90
_ZN5llist9KeyEndHorEv:
        mov ecx, dword[rdi + 36]
        xor eax, eax
        cmp dword[rdi + 40], ecx
        je cmm_LBB13_2
        push rbp
        mov rbp, rsp
        mov dword[rdi + 40], ecx
        call _ZN5llist19CheckDoesValuesOkeyEv
        push 1
        pop rax
        pop rbp
cmm_LBB13_2:
        ret
        align 2, 0x90
_ZN5llist7KeyDownEv:
        cmp byte[rdi + 57], 0
        mov ecx, dword[rdi + 32]
        je cmm_LBB14_3
        mov edx, dword[rdi + 28]
        add edx, ecx
        xor eax, eax
        cmp edx, dword[rdi + 24]
        jge cmm_LBB14_11
        inc ecx
        mov dword[rdi + 32], ecx
        push 1
        pop rax
        ret
cmm_LBB14_3:
        mov esi, dword[rdi + 28]
        mov edx, dword[rdi + 44]
        inc edx
        mov eax, edx
        sub eax, ecx
        cmp eax, esi
        jge cmm_LBB14_5
        xor eax, eax
        cmp edx, dword[rdi + 24]
        jl cmm_LBB14_7
cmm_LBB14_11:
        ret
cmm_LBB14_5:
        lea r8d, [rsi + rcx]
        xor eax, eax
        cmp r8d, dword[rdi + 24]
        jge cmm_LBB14_11
        inc ecx
        mov dword[rdi + 32], ecx
cmm_LBB14_7:
        mov dword[rdi + 44], edx
        cmp edx, ecx
        jl cmm_LBB14_9
        add ecx, esi
        cmp edx, ecx
        jl cmm_LBB14_10
cmm_LBB14_9:
        mov dword[rdi + 32], edx
cmm_LBB14_10:
        push rbp
        mov rbp, rsp
        call _ZN5llist19CheckDoesValuesOkeyEv
        push 1
        pop rax
        pop rbp
        ret
        align 2, 0x90
_ZN5llist5KeyUpEv:
        cmp byte[rdi + 57], 0
        je cmm_LBB15_4
        mov eax, dword[rdi + 32]
        test eax, eax
        je cmm_LBB15_2
        dec eax
        mov dword[rdi + 32], eax
cmm_LBB15_10:
        push 1
        pop rax
        ret
cmm_LBB15_4:
        mov ecx, dword[rdi + 32]
        mov eax, dword[rdi + 44]
        cmp eax, ecx
        jg cmm_LBB15_7
        test ecx, ecx
        je cmm_LBB15_2
        dec ecx
        mov dword[rdi + 32], ecx
        test eax, eax
        jle cmm_LBB15_8
cmm_LBB15_7:
        dec eax
        mov dword[rdi + 44], eax
cmm_LBB15_8:
        cmp eax, ecx
        jl cmm_LBB15_11
        add ecx, dword[rdi + 28]
        cmp eax, ecx
        jl cmm_LBB15_10
cmm_LBB15_11:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 32], eax
        call _ZN5llist19CheckDoesValuesOkeyEv
        push 1
        pop rax
        pop rbp
        ret
cmm_LBB15_2:
        xor eax, eax
        ret
        align 2, 0x90
_ZN5llist7KeyPgUpEv:
        mov eax, dword[rdi + 28]
        cmp dword[rdi + 24], eax
        jle _ZN5llist7KeyHomeEv
        mov ecx, dword[rdi + 32]
        test ecx, ecx
        je cmm_LBB16_2
        push rbp
        mov rbp, rsp
        sub ecx, eax
        mov dword[rdi + 32], ecx
        mov dword[rdi + 44], ecx
        call _ZN5llist19CheckDoesValuesOkeyEv
        push 1
        pop rax
        pop rbp
        ret
cmm_LBB16_2:
        xor eax, eax
        ret
        align 2, 0x90
_ZN5llist9KeyPgDownEv:
        mov esi, dword[rdi + 24]
        mov ecx, dword[rdi + 28]
        sub esi, ecx
        jle _ZN5llist6KeyEndEv
        mov edx, dword[rdi + 32]
        xor eax, eax
        cmp edx, esi
        je cmm_LBB17_3
        push rbp
        mov rbp, rsp
        add edx, ecx
        mov dword[rdi + 32], edx
        lea eax, [rcx + rdx]
        dec eax
        mov dword[rdi + 44], eax
        call _ZN5llist19CheckDoesValuesOkeyEv
        push 1
        pop rax
        pop rbp
cmm_LBB17_3:
        ret
_Z10llist_copymm:
        push rbp
        mov rbp, rsp
        push 60
        pop rdx
        pop rbp
        jmp _ZL6memmovmmj
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB19_1
        mov rdx, rcx
cmm_LBB19_5:
        sub rdx, 1
        jb cmm_LBB19_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB19_5
cmm_LBB19_1:
        xor edx, edx
cmm_LBB19_2:
        cmp rcx, rdx
        je cmm_LBB19_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB19_2
cmm_LBB19_7:
        pop rbp
        ret
_Z6EqualsmiPKc:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        test esi, esi
        mov eax, 0
        cmovg eax, esi
cmm_LBB20_1:
        cmp rax, rcx
        je cmm_LBB20_6
        movsx r8d, byte[rdx + rcx]
        test r8d, r8d
        je cmm_LBB20_5
        movzx r9d, byte[rdi + rcx]
        or r9d, 32
        or r8d, 32
        cmp r9d, r8d
        jne cmm_LBB20_5
        inc rcx
        jmp cmm_LBB20_1
cmm_LBB20_5:
        mov eax, ecx
cmm_LBB20_6:
        cmp eax, esi
        jne cmm_LBB20_7
        mov eax, esi
        cmp byte[rdx + rax], 0
        sete al
        jmp cmm_LBB20_9
cmm_LBB20_7:
        xor eax, eax
cmm_LBB20_9:
        pop rbp
        ret
_Z11ReplaceFilemmjb:
        push rbp
        mov rbp, rsp
        mov rax, rsi
        mov r9, rdi
        mov ecx, ecx
        lea rsi, [rcx + 4*rcx]
        mov r8d, edx
        push 11
        pop rdi
        mov rdx, r9
        mov rcx, rax
        call cmm_call
        test rax, rax
        setns al
        pop rbp
        ret
        align 2, 0x90
_ZN9NOTE_LINE6DeleteEv:
        push rbp
        mov rbp, rsp
        and word[rdi], 0
        pop rbp
        ret
        align 2, 0x90
_ZN5NOTES7OpenTxtEm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov dword[rdi + 24], 13
        mov qword[rdi + 64], rsi
        mov eax, 8273
cmm_LBB23_1:
        cmp rax, 9950
        je cmm_LBB23_2
        and word[rbx + rax - 1], 0
        add rax, 129
        jmp cmm_LBB23_1
cmm_LBB23_2:
        and dword[rbx + 9950], 0
        lea r12, [rbx + 72]
        mov rdi, rsi
        mov rsi, r12
        mov edx, 4096
        call load_bounded
        mov r14d, eax
        mov dword[rbx + 8268], eax
        cmp eax, -3
        je cmm_LBB23_4
        test r14d, r14d
        jne cmm_LBB23_5
cmm_LBB23_4:
        cmp r14d, -3
        sete byte[rbx + 9951]
        mov byte[rbx + 9949], 0
        mov rdi, rbx
        call _ZN5NOTES7SaveTxtEv
cmm_LBB23_45:
        push 1
        pop r13
cmm_LBB23_46:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB23_5:
        js cmm_LBB23_6
        mov byte[rbx + 9949], 1
        xor r13d, r13d
        cmp r14d, 5
        jb cmm_LBB23_46
        lea rdx, [cmm_L_str]
        push 5
        pop r15
        mov rdi, r12
        mov esi, r15d
        call _Z6EqualsmiPKc
        test al, al
        je cmm_LBB23_46
        cmp r14d, 7
        setae al
        mov cl, byte[rbx + 77]
        mov dl, byte[rbx + 78]
        xor cl, 13
        xor dl, 10
        or dl, cl
        sete cl
        and cl, al
        mov byte[rbx + 9953], cl
        movsxd rcx, dword[rbx + 24]
        mov eax, r14d
        lea rdx, [rbx + 8273]
        xor esi, esi
cmm_LBB23_10:
        movsxd rdi, r15d
        cmp r15d, r14d
        jge cmm_LBB23_16
        cmp rsi, rcx
        jge cmm_LBB23_16
        xor r8d, r8d
        cmp byte[rbx + rdi + 72], 13
        sete r8b
        add edi, r8d
        xor r13d, r13d
        cmp edi, r14d
        je cmm_LBB23_46
        movsxd r9, edi
        cmp byte[rbx + r9 + 72], 10
        jne cmm_LBB23_46
        lea r8, [r9 + 1]
        cmp r8d, r14d
        je cmm_LBB23_15
        lea rdi, [r9 + 3]
        cmp edi, r14d
        jg cmm_LBB23_46
        cmp byte[r9 + rbx + 74], 32
        jne cmm_LBB23_46
        movzx r8d, byte[rbx + r8 + 72]
        xor r13d, r13d
        mov r9d, 0
        cmp r8d, 45
        je cmm_LBB23_26
        cmp r8d, 43
        jne cmm_LBB23_46
        mov r9b, 1
cmm_LBB23_26:
        imul r8, rsi, 129
        mov byte[rbx + r8 + 8272], r9b
        cmp r14d, edi
        mov r15d, edi
        cmovg r15d, r14d
        lea r9, [r12 + rdi]
        xor r8d, r8d
cmm_LBB23_27:
        lea r10, [rdi + r8]
        cmp r10, rax
        jge cmm_LBB23_34
        movzx r10d, byte[r9 + r8]
        cmp r10d, 10
        je cmm_LBB23_33
        cmp r10d, 13
        je cmm_LBB23_33
        cmp r8, 126
        ja cmm_LBB23_46
        test r10b, r10b
        je cmm_LBB23_46
        mov byte[rdx + r8], r10b
        inc r8
        jmp cmm_LBB23_27
cmm_LBB23_33:
        lea r15d, [rdi + r8]
cmm_LBB23_34:
        mov byte[rdx + r8], 0
        inc rsi
        add rdx, 129
        jmp cmm_LBB23_10
cmm_LBB23_6:
        mov byte[rbx + 9951], 0
        mov byte[rbx + 9949], 1
        xor r13d, r13d
        jmp cmm_LBB23_46
cmm_LBB23_15:
        mov rdi, rax
        mov r15d, r14d
cmm_LBB23_16:
        mov rsi, 4294967296
        mov rcx, rdi
        shl rcx, 32
        add rcx, rsi
        push -2
        pop rdx
        mov r8, rdi
cmm_LBB23_17:
        cmp r8, rax
        jge cmm_LBB23_44
        movzx r9d, byte[rbx + r8 + 72]
        cmp r9d, 13
        je cmm_LBB23_20
        cmp r9d, 10
        jne cmm_LBB23_35
cmm_LBB23_20:
        inc r8
        dec edx
        add rcx, rsi
        jmp cmm_LBB23_17
cmm_LBB23_35:
        sub edi, edx
        xor r13d, r13d
        cmp edi, r14d
        jg cmm_LBB23_46
        cmp r9b, 45
        jne cmm_LBB23_46
        sar rcx, 32
        cmp byte[rbx + rcx + 72], 32
        jne cmm_LBB23_46
        sub r15d, edx
        movsxd rcx, r15d
cmm_LBB23_39:
        cmp rcx, rax
        jge cmm_LBB23_44
        movzx edx, byte[rbx + rcx + 72]
        cmp edx, 13
        je cmm_LBB23_42
        cmp edx, 10
        jne cmm_LBB23_43
cmm_LBB23_42:
        inc rcx
        dec r14d
        jmp cmm_LBB23_39
cmm_LBB23_43:
        cmp r15d, r14d
        jne cmm_LBB23_46
cmm_LBB23_44:
        mov byte[rbx + 9949], 0
        jmp cmm_LBB23_45
        align 2, 0x90
_ZN5NOTES7SaveTxtEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[rdi + 9949], 0
        je cmm_LBB24_1
cmm_LBB24_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB24_1:
        mov rcx, rdi
        cmp byte[rdi + 9951], 0
        mov qword[rbp - 48], rdi
        je cmm_LBB24_2
cmm_LBB24_9:
        lea r14, [rcx + 4169]
        lea rdx, [cmm_L_str]
        xor r13d, r13d
        mov esi, 4097
        mov rdi, r14
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rcx, qword[rbp - 48]
        lea rbx, [rcx + 8272]
        lea r15, [rcx + 8273]
        push 1
        pop r12
cmm_LBB24_10:
        movsxd rax, dword[rcx + 24]
        cmp r13, rax
        jge cmm_LBB24_16
        cmp byte[rcx + 9953], 0
        lea rdx, [cmm_L_str_2]
        je cmm_LBB24_13
        lea rdx, [cmm_L_str_1]
cmm_LBB24_13:
        mov esi, 4097
        mov rdi, r14
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
        cmp byte[rbx], 0
        lea rdx, [cmm_L_str_4]
        je cmm_LBB24_15
        lea rdx, [cmm_L_str_3]
cmm_LBB24_15:
        mov esi, 4097
        mov rdi, r14
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov esi, 4097
        mov rdi, r14
        mov rdx, r15
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
        inc r13
        mov eax, 129
        add rbx, rax
        add r15, rax
        mov rcx, qword[rbp - 48]
        jmp cmm_LBB24_10
cmm_LBB24_16:
        mov rdi, r14
        call _ZL6strlenm
        mov r15d, eax
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax + 64]
        mov rax, qword[rbp - 48]
        movzx ecx, byte[rax + 9951]
        mov rsi, r14
        mov edx, r15d
        call _Z11ReplaceFilemmjb
        mov rdi, qword[rbp - 48]
        xor al, 1
        mov byte[rdi + 9950], al
        jne cmm_LBB24_17
        mov byte[rdi + 9951], 0
        mov dword[rdi + 8268], r15d
        add rdi, 72
        mov rsi, r14
        mov edx, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL6memmovmmj
cmm_LBB24_2:
        mov rdi, qword[rcx + 64]
        lea r14, [rcx + 4169]
        mov rsi, r14
        mov edx, 4096
        call load_bounded
        test eax, eax
        js cmm_LBB24_3
cmm_LBB24_6:
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx + 8268]
        jne cmm_LBB24_8
        lea rdi, [rcx + 72]
        mov rsi, r14
        mov edx, eax
        call _ZL15cmm_str_comparePKhS0_ji
        mov rcx, qword[rbp - 48]
        test eax, eax
        je cmm_LBB24_9
cmm_LBB24_8:
        mov al, 1
        mov byte[rcx + 9952], al
        mov byte[rcx + 9949], al
        jmp cmm_LBB24_17
cmm_LBB24_3:
        cmp eax, -10
        je cmm_LBB24_6
        cmp eax, -3
        je cmm_LBB24_6
        mov rax, qword[rbp - 48]
        mov byte[rax + 9950], 1
        jmp cmm_LBB24_17
_ZL15cmm_str_comparePKhS0_ji:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor eax, eax
        xor edx, edx
cmm_LBB25_1:
        cmp ecx, edx
        je cmm_LBB25_5
        movzx r8d, byte[rsi + rdx]
        mov r9b, byte[rdi + rdx]
        cmp r9b, r8b
        jne cmm_LBB25_4
        inc rdx
        test r9b, r9b
        jne cmm_LBB25_1
cmm_LBB25_4:
        movzx eax, r9b
        sub eax, r8d
cmm_LBB25_5:
        pop rbp
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        je cmm_LBB26_13
        test rsi, rsi
        je cmm_LBB26_13
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB26_3
cmm_LBB26_7:
        cmp rsi, rbx
        je cmm_LBB26_12
        cmp byte[rdi + rbx], 0
        je cmm_LBB26_3
        inc rbx
        jmp cmm_LBB26_7
cmm_LBB26_3:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB26_4:
        cmp rsi, r14
        je cmm_LBB26_12
        cmp byte[rdx + r14], 0
        je cmm_LBB26_10
        inc r14
        jmp cmm_LBB26_4
cmm_LBB26_10:
        cmp rsi, r14
        je cmm_LBB26_12
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB26_12:
        pop rbx
        pop r14
        pop rbp
cmm_LBB26_13:
        ret
_ZL6strlenm:
        test rdi, rdi
        je cmm_LBB27_4
        push rbp
        mov rbp, rsp
        push -1
        pop rax
cmm_LBB27_2:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB27_2
        pop rbp
        ret
cmm_LBB27_4:
        xor eax, eax
        ret
        align 2, 0x90
_ZN5NOTES8DrawListEv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor r14d, r14d
cmm_LBB28_1:
        cmp r14d, dword[rbx + 28]
        jge cmm_LBB28_3
        mov edx, dword[rbx + 16]
        mov rdi, rbx
        mov esi, r14d
        call _ZN5NOTES8DrawLineEii
        inc r14d
        jmp cmm_LBB28_1
cmm_LBB28_3:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN5NOTES8DrawLineEii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r13d, edx
        mov dword[rbp - 44], esi
        mov r14, rdi
        mov eax, dword[rdi + 16]
        imul eax, esi
        mov ecx, dword[rdi + 4]
        lea r12d, [rax + rcx]
        add eax, ecx
        add eax, 5
        mov dword[rbp - 48], eax
        mov edi, dword[rdi]
        cmp dword[r14 + 44], esi
        mov r15d, 16773289
        mov eax, 16777215
        cmovne r15d, eax
        lea ebx, [r13 - 1]
        push 22
        pop rdx
        mov esi, r12d
        mov ecx, ebx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov edi, dword[r14]
        mov edx, dword[r14 + 8]
        add edi, 23
        add edx, -23
        mov esi, r12d
        mov ecx, ebx
        mov r8d, r15d
        call _ZL7DrawBariiiij
        lea esi, [r12 + r13]
        dec esi
        mov edi, dword[r14]
        mov edx, dword[r14 + 8]
        push 1
        pop rbx
        mov ecx, ebx
        mov r8d, 15265780
        call _ZL7DrawBariiiij
        mov edi, dword[r14]
        add edi, 22
        mov qword[rbp - 56], r12
        mov esi, r12d
        mov edx, ebx
        mov ecx, r13d
        mov r8d, 15976905
        call _ZL7DrawBariiiij
        mov edi, dword[r14]
        add edi, 16
        movsxd r12, dword[rbp - 44]
        imul rbx, r12, 129
        lea r15, [r14 + rbx]
        add r15, 8272
        movzx eax, byte[r15]
        imul rax, rax, 432
        lea r8, [_ZL8checkbox]
        add r8, rax
        push 12
        pop rcx
        mov esi, dword[rbp - 48]
        mov edx, ecx
        call _ZL8PutImageiiiim
        cmp dword[r14 + 44], r12d
        jne cmm_LBB29_3
        cmp byte[delete_active], 0
        jne cmm_LBB29_3
        movzx eax, byte[r15]
        imul eax, eax, 7829367
        mov dword[notebox+28], eax
        lea rbx, [notebox]
        call _ZL11edit_canvasm
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        call qword[_ZL7cmm_box+8]
        mov eax, dword[notebox+60]
        sub eax, dword[notebox+68]
        cmp eax, 39
        push 39
        pop r14
        cmovl r14d, eax
        mov r12, qword[rbp - 56]
        jmp cmm_LBB29_9
cmm_LBB29_3:
        lea rsi, [r14 + rbx]
        add rsi, 8273
        xor eax, eax
        push 39
        pop r14
        mov r12, qword[rbp - 56]
cmm_LBB29_4:
        cmp rax, 39
        je cmm_LBB29_8
        cmp byte[rsi + rax], 0
        je cmm_LBB29_7
        inc rax
        jmp cmm_LBB29_4
cmm_LBB29_7:
        mov r14d, eax
cmm_LBB29_8:
        lea rbx, [rbp - 96]
        mov rdi, rbx
        mov edx, r14d
        call _ZL6memmovmmj
        movsxd rax, r14d
        mov byte[rbp + rax - 96], 0
        lea esi, [r12 + 7]
        movzx eax, byte[r15]
        imul ecx, eax, 7829367
        push 31
        pop rdi
        mov edx, 128
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
cmm_LBB29_9:
        cmp byte[r15], 0
        je cmm_LBB29_11
        add r12d, 11
        imul edx, r14d, 6
        push 31
        pop rdi
        push 1
        pop rcx
        mov esi, r12d
        mov r8d, 4473924
        call _ZL7DrawBariiiij
cmm_LBB29_11:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        jle cmm_LBB30_9
        test ecx, ecx
        jle cmm_LBB30_9
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB30_3:
        cmp rsi, rcx
        jge cmm_LBB30_8
        mov r11, rax
cmm_LBB30_5:
        cmp r11, rdx
        jge cmm_LBB30_6
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB30_5
cmm_LBB30_6:
        inc rsi
        add rdi, r9
        jmp cmm_LBB30_3
cmm_LBB30_8:
        pop rbx
        pop rbp
cmm_LBB30_9:
        ret
_ZL8PutImageiiiim:
        test r8, r8
        je cmm_LBB31_12
        mov eax, edx
        neg eax
        cmp eax, edi
        jge cmm_LBB31_12
        mov eax, ecx
        neg eax
        cmp eax, esi
        jge cmm_LBB31_12
        mov eax, dword[frame_w]
        mov r10d, eax
        sub r10d, edi
        jle cmm_LBB31_12
        mov r11d, dword[frame_h]
        sub r11d, esi
        jle cmm_LBB31_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        lea r9d, [rdx + 2*rdx]
        movsxd r9, r9d
        cmp r10d, edx
        cmovl edx, r10d
        cmp r11d, ecx
        cmovl ecx, r11d
        mov r10d, esi
        neg r10d
        mov r11d, esi
        sar r11d, 31
        and r11d, r10d
        mov r10d, edi
        neg r10d
        mov ebx, edi
        sar ebx, 31
        and ebx, r10d
        movsxd r10, ebx
        movsxd rdx, edx
        movsxd r11, r11d
        movsxd rcx, ecx
        xor ebx, ebx
        test edi, edi
        cmovle edi, ebx
        test esi, esi
        cmovg ebx, esi
        imul ebx, eax
        add ebx, edi
        lea rsi, [r10 + 2*r10]
        add rsi, 2
        add r8, rsi
        lea rsi, [frame]
cmm_LBB31_6:
        cmp r11, rcx
        jge cmm_LBB31_11
        mov rdi, r11
        imul rdi, r9
        add rdi, r8
        mov r14d, ebx
        mov r15, r10
cmm_LBB31_8:
        cmp r15, rdx
        jge cmm_LBB31_9
        movzx r12d, word[rdi - 2]
        movzx r13d, byte[rdi]
        shl r13d, 16
        or r13d, r12d
        mov r12d, r14d
        mov dword[rsi + 4*r12], r13d
        inc r15
        inc r14d
        add rdi, 3
        jmp cmm_LBB31_8
cmm_LBB31_9:
        inc r11
        add ebx, eax
        jmp cmm_LBB31_6
cmm_LBB31_11:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB31_12:
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov dword[rbp - 92], ecx
        mov qword[rbp - 152], rsi
        mov dword[rbp - 52], edi
        test r8, r8
        je cmm_LBB32_49
        mov rax, qword[rbp - 152]
        cmp dword[frame_h], eax
        jle cmm_LBB32_49
        mov eax, dword[frame_w]
        cmp eax, dword[rbp - 52]
        jle cmm_LBB32_49
        mov rbx, r8
        mov r14d, edx
        and r14d, 15
        lea esi, [r14 + 1]
        and edx, 16
        mov edi, edx
        shr edi, 3
        add edi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        lea rcx, [cmm_font6]
        lea r8, [cmm_font8]
        cmove r8, rcx
        mov qword[rbp - 160], r8
        mov qword[rbp - 72], rdx
        mov ecx, edx
        imul ecx, esi
        mov dword[rbp - 144], ecx
        mov dword[rbp - 128], edi
        mov dword[rbp - 56], esi
        imul edi, esi
        mov dword[rbp - 124], edi
        mov qword[rbp - 184], r14
cmm_LBB32_4:
        movzx edx, byte[rbx]
        test edx, edx
        je cmm_LBB32_49
        cmp dword[rbp - 52], eax
        jge cmm_LBB32_49
        mov rcx, rdx
        imul ecx, dword[rbp - 72]
        add rcx, qword[rbp - 160]
        mov qword[rbp - 104], rcx
        xor eax, eax
        mov qword[rbp - 168], rbx
cmm_LBB32_7:
        cmp rax, qword[rbp - 72]
        je cmm_LBB32_50
        mov rcx, rax
        mov rax, qword[rbp - 104]
        movzx eax, byte[rax + rcx]
        mov dword[rbp - 76], eax
        mov eax, dword[rbp - 56]
        mov edx, eax
        mov qword[rbp - 112], rcx
        imul edx, ecx
        mov rax, qword[rbp - 152]
        mov rcx, rdx
        mov qword[rbp - 192], rdx
        add eax, edx
        mov dword[rbp - 96], eax
        xor r15d, r15d
cmm_LBB32_9:
        cmp r15d, dword[rbp - 128]
        je cmm_LBB32_10
        push 1
        pop rdx
        mov ecx, r15d
        shl edx, cl
        mov eax, dword[rbp - 76]
        bt eax, r15d
        jae cmm_LBB32_14
        mov edi, r15d
        mov ecx, dword[rbp - 56]
        imul edi, ecx
        add edi, dword[rbp - 52]
        mov esi, dword[rbp - 96]
        mov edx, ecx
        mov r8d, dword[rbp - 92]
        call _ZL7DrawBariiiij
cmm_LBB32_13:
        inc r15d
        jmp cmm_LBB32_9
cmm_LBB32_14:
        mov dword[rbp - 88], edx
        test r14d, r14d
        je cmm_LBB32_13
        mov eax, r15d
        imul eax, dword[rbp - 56]
        add eax, dword[rbp - 52]
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov qword[rbp - 176], r15
cmm_LBB32_16:
        cmp eax, 1
        jg cmm_LBB32_13
        mov qword[rbp - 120], rax
        add eax, r15d
        mov dword[rbp - 84], eax
        cmp eax, 7
        ja cmm_LBB32_48
        push 1
        pop rax
        mov ecx, dword[rbp - 84]
        shl eax, cl
        mov dword[rbp - 64], eax
        mov eax, dword[rbp - 76]
        bt eax, ecx
        jae cmm_LBB32_48
        mov ecx, r15d
        sub ecx, dword[rbp - 120]
        push 1
        pop rax
        mov dword[rbp - 60], ecx
        shl eax, cl
        mov dword[rbp - 80], eax
        push -1
        pop rax
        mov r12d, eax
cmm_LBB32_20:
        cmp r12d, 1
        jg cmm_LBB32_48
        cmp r15d, 7
        ja cmm_LBB32_33
        mov rax, qword[rbp - 112]
        add eax, r12d
        cmp eax, dword[rbp - 72]
        jae cmm_LBB32_33
        mov eax, eax
        mov rcx, qword[rbp - 104]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 88], eax
        je cmm_LBB32_33
        mov rcx, qword[rbp - 112]
        mov esi, ecx
        sub esi, r12d
        mov edx, eax
        mov ecx, dword[rbp - 84]
        shr edx, cl
        cmp esi, dword[rbp - 72]
        jae cmm_LBB32_29
        mov ecx, esi
        mov rsi, qword[rbp - 104]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB32_26
        mov dword[rbp - 48], 0
        test dword[rbp - 64], ecx
        mov edx, dword[rbp - 88]
        je cmm_LBB32_30
        push 1
        pop rax
        mov dword[rbp - 44], eax
        and ecx, edx
        jne cmm_LBB32_40
        mov rax, qword[rbp - 112]
        sub eax, r12d
        sub eax, r12d
        mov cl, 1
        mov dword[rbp - 48], ecx
        push 2
        pop rcx
        mov dword[rbp - 44], ecx
        cmp eax, dword[rbp - 72]
        jae cmm_LBB32_40
        mov eax, eax
        mov rcx, qword[rbp - 104]
        movzx eax, byte[rcx + rax]
        xor edx, edx
        mov ecx, dword[rbp - 64]
        test ecx, eax
        sete dl
        mov dword[rbp - 48], edx
        inc edx
        mov dword[rbp - 44], edx
        test ecx, eax
        jne cmm_LBB32_40
        cmp dword[rbp - 60], 7
        ja cmm_LBB32_40
        xor ecx, ecx
        and eax, dword[rbp - 80]
        sete cl
        mov dword[rbp - 48], ecx
        inc ecx
        mov dword[rbp - 44], ecx
        jmp cmm_LBB32_40
cmm_LBB32_29:
        mov dword[rbp - 48], 0
        test dl, 1
        je cmm_LBB32_30
        push 1
        pop rcx
        mov dword[rbp - 44], ecx
        cmp dword[rbp - 60], 8
        jae cmm_LBB32_40
cmm_LBB32_32:
        test dword[rbp - 80], eax
        jne cmm_LBB32_33
        jmp cmm_LBB32_28
cmm_LBB32_26:
        test dword[rbp - 64], ecx
        je cmm_LBB32_27
cmm_LBB32_33:
        add r12d, 2
        mov rbx, qword[rbp - 168]
        mov r15, qword[rbp - 176]
        jmp cmm_LBB32_20
cmm_LBB32_27:
        cmp dword[rbp - 60], 7
        jbe cmm_LBB32_32
cmm_LBB32_28:
        mov dword[rbp - 48], 0
cmm_LBB32_30:
        push 1
        pop rax
        mov dword[rbp - 44], eax
cmm_LBB32_40:
        xor ebx, ebx
cmm_LBB32_41:
        mov r13d, r14d
        sub r13d, ebx
        je cmm_LBB32_33
        mov dword[rbp - 136], ebx
        mov ecx, dword[rbp - 48]
        shl ebx, cl
        mov ecx, dword[rbp - 56]
        sub ecx, r13d
        cmp dword[rbp - 120], 0
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 132]
        mov dword[rbp - 140], ecx
        sub r14d, ebx
        mov r15d, dword[rbp - 44]
cmm_LBB32_43:
        sub r15d, 1
        jb cmm_LBB32_44
        test r12d, r12d
        mov esi, r14d
        cmovs esi, ebx
        mov rax, qword[rbp - 192]
        add eax, esi
        cmp eax, dword[rbp - 144]
        jae cmm_LBB32_47
        add esi, dword[rbp - 96]
        mov edi, dword[rbp - 140]
        mov edx, r13d
        push 1
        pop rcx
        mov r8d, dword[rbp - 92]
        call _ZL7DrawBariiiij
cmm_LBB32_47:
        inc ebx
        dec r14d
        jmp cmm_LBB32_43
cmm_LBB32_44:
        mov ebx, dword[rbp - 136]
        inc ebx
        mov r14, qword[rbp - 184]
        jmp cmm_LBB32_41
cmm_LBB32_48:
        mov rax, qword[rbp - 120]
        add eax, 2
        jmp cmm_LBB32_16
cmm_LBB32_10:
        mov rax, qword[rbp - 112]
        inc rax
        jmp cmm_LBB32_7
cmm_LBB32_50:
        inc rbx
        mov eax, dword[rbp - 124]
        add dword[rbp - 52], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB32_4
cmm_LBB32_49:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z14ReadCoordinateiii:
        push rbp
        mov rbp, rsp
        mov eax, edx
        cmp edi, esi
        je cmm_LBB33_6
        movsxd rcx, edi
        movsxd rsi, esi
        xor edx, edx
        lea rdi, [settings]
cmm_LBB33_2:
        cmp rcx, rsi
        jge cmm_LBB33_5
        movzx r8d, byte[rcx + rdi]
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB33_6
        inc rcx
        imul r9d, edx, 10
        add r8d, r9d
        add r8d, -48
        cmp edx, 3277
        mov edx, r8d
        jl cmm_LBB33_2
        jmp cmm_LBB33_6
cmm_LBB33_5:
        cmp edx, 32768
        cmovl eax, edx
cmm_LBB33_6:
        pop rbp
        ret
_Z15WriteCoordinateii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jl cmm_LBB34_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call _Z15WriteCoordinateii
        mov edi, eax
cmm_LBB34_2:
        mov eax, ebx
        cdq
        idiv r14d
        add dl, 48
        movsxd rax, edi
        inc edi
        lea rcx, [updated]
        mov byte[rax + rcx], dl
        mov eax, edi
        pop rbx
        pop r14
        pop rbp
        ret
_Z13WritePositionii:
        test edi, edi
        je cmm_LBB35_1
        movsxd rax, edi
        lea rcx, [updated]
        cmp byte[rax + rcx - 1], 10
        je cmm_LBB35_4
        inc edi
        mov byte[rax + rcx], 10
        jmp cmm_LBB35_4
cmm_LBB35_1:
        xor edi, edi
cmm_LBB35_4:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test esi, esi
        je cmm_LBB35_6
        movsxd rbx, edi
        mov esi, 8300
        sub rsi, rbx
        xor eax, eax
        cmp ebx, 8300
        mov rcx, rbx
        cmovae rcx, rax
        lea rdi, [updated]
        cmovae rsi, rax
        add rdi, rcx
        lea rdx, [cmm_L_str_5]
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea edi, [rbx + 8]
cmm_LBB35_6:
        movsxd r14, edi
        mov ebx, 8300
        mov esi, 8300
        sub rsi, r14
        xor r12d, r12d
        mov eax, 8300
        cmp r14d, eax
        mov rdi, r14
        cmovae rdi, r12
        lea r15, [updated]
        cmovae rsi, r12
        add rdi, r15
        lea rdx, [cmm_L_str_6]
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea edi, [r14 + 5]
        mov esi, dword[Form+4]
        call _Z15WriteCoordinateii
        movsxd r14, eax
        inc eax
        mov r13b, 10
        movsxd rdi, eax
        sub rbx, rdi
        mov eax, 8300
        cmp edi, eax
        cmovae rdi, r12
        mov byte[r14 + r15], r13b
        cmovae rbx, r12
        add rdi, r15
        lea rdx, [cmm_L_str_7]
        mov rsi, rbx
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        add r14d, 6
        mov esi, dword[Form+8]
        mov edi, r14d
        call _Z15WriteCoordinateii
        movsxd rcx, eax
        inc eax
        mov byte[rcx + r15], r13b
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z8Geometryi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 56], edi
        lea rdi, [cmm_L_str_8]
        lea r15, [settings]
        mov rsi, r15
        mov edx, 8192
        call load_bounded
        test eax, eax
        jns cmm_LBB36_2
        cmp eax, -3
        jne cmm_LBB36_37
cmm_LBB36_2:
        mov dword[rbp - 52], eax
        movsxd rbx, eax
        mov al, 1
        mov dword[rbp - 76], eax
        xor eax, eax
        mov qword[rbp - 64], rax
        mov dword[rbp - 48], 0
        xor edi, edi
        xor eax, eax
        mov qword[rbp - 96], rax
        mov qword[rbp - 112], rbx
cmm_LBB36_3:
        mov eax, dword[Form+8]
        mov dword[rbp - 80], eax
        mov eax, dword[Form+4]
        mov dword[rbp - 84], eax
cmm_LBB36_4:
        mov esi, dword[rbp - 52]
        mov r8d, dword[rbp - 48]
cmm_LBB36_5:
        cmp r8d, esi
        jge cmm_LBB36_32
        mov r12d, r8d
        movsxd r13, r8d
        mov eax, r8d
        neg eax
        mov rcx, r13
cmm_LBB36_7:
        cmp rbx, rcx
        je cmm_LBB36_8
        movzx edx, byte[rcx + r15]
        cmp edx, 10
        je cmm_LBB36_12
        cmp edx, 13
        je cmm_LBB36_12
        inc rcx
        dec eax
        jmp cmm_LBB36_7
cmm_LBB36_12:
        mov r9d, eax
        neg r9d
        xor ecx, ecx
        cmp dl, 13
        sete cl
        mov r8d, ecx
        sub r8d, eax
        cmp r8d, esi
        jge cmm_LBB36_14
        movsxd rdx, r8d
        xor r8d, r8d
        cmp byte[rdx + r15], 10
        sete r8b
        add r8d, ecx
        sub r8d, eax
        jmp cmm_LBB36_14
cmm_LBB36_8:
        mov r9d, esi
        mov r8d, esi
cmm_LBB36_14:
        cmp byte[r13 + r15], 91
        jne cmm_LBB36_16
        lea rdi, [r15 + r13]
        mov esi, r9d
        sub esi, r12d
        lea rdx, [cmm_L_str_9]
        mov r14d, r8d
        mov rbx, r12
        mov r12d, r9d
        call _Z6EqualsmiPKc
        mov r9d, r12d
        mov r12, rbx
        mov rbx, qword[rbp - 112]
        mov r8d, r14d
        mov esi, dword[rbp - 52]
        mov edi, eax
cmm_LBB36_16:
        movsxd rax, r9d
        xor r14d, r14d
cmm_LBB36_17:
        lea rcx, [r14 + r13]
        cmp rcx, rax
        jge cmm_LBB36_18
        cmp byte[r15 + rcx], 61
        je cmm_LBB36_24
        inc r14
        jmp cmm_LBB36_17
cmm_LBB36_18:
        test dil, 1
        sete dl
cmm_LBB36_19:
        cmp dword[rbp - 56], 0
        je cmm_LBB36_5
        jmp cmm_LBB36_20
cmm_LBB36_24:
        test dil, 1
        sete dl
        je cmm_LBB36_19
        cmp rcx, rax
        jge cmm_LBB36_19
        mov byte[rbp - 41], dl
        mov dword[rbp - 88], r9d
        mov dword[rbp - 48], r8d
        mov qword[rbp - 72], rdi
        lea rdi, [r15 + r13]
        mov qword[rbp - 104], rdi
        mov esi, r14d
        lea rdx, [cmm_L_str_10]
        call _Z6EqualsmiPKc
        test al, al
        je cmm_LBB36_29
        cmp dword[rbp - 56], 0
        mov esi, dword[rbp - 52]
        mov rdi, qword[rbp - 72]
        mov r8d, dword[rbp - 48]
        jne cmm_LBB36_5
        jmp cmm_LBB36_28
cmm_LBB36_29:
        mov rdi, qword[rbp - 104]
        mov esi, r14d
        lea rdx, [cmm_L_str_11]
        call _Z6EqualsmiPKc
        test al, al
        mov esi, dword[rbp - 52]
        mov rdi, qword[rbp - 72]
        mov r8d, dword[rbp - 48]
        mov dl, byte[rbp - 41]
        je cmm_LBB36_19
        cmp dword[rbp - 56], 0
        jne cmm_LBB36_5
        lea edi, [r12 + r14]
        inc edi
        mov esi, dword[rbp - 88]
        mov edx, dword[rbp - 80]
        call _Z14ReadCoordinateiii
        mov rdi, qword[rbp - 72]
        mov dword[rbp - 80], eax
        mov dword[Form+8], eax
        jmp cmm_LBB36_4
cmm_LBB36_28:
        lea edi, [r12 + r14]
        inc edi
        mov esi, dword[rbp - 88]
        mov edx, dword[rbp - 84]
        call _Z14ReadCoordinateiii
        mov rdi, qword[rbp - 72]
        mov dword[rbp - 84], eax
        mov dword[Form+4], eax
        jmp cmm_LBB36_4
cmm_LBB36_20:
        mov qword[rbp - 72], rdi
        movsxd rdi, dword[rbp - 64]
        lea rax, [updated]
        add rdi, rax
        add r13, r15
        mov dword[rbp - 48], r8d
        mov r14d, r8d
        sub r14d, r12d
        mov rsi, r13
        mov r12d, edx
        mov edx, r14d
        call _ZL6memmovmmj
        mov rdi, qword[rbp - 72]
        mov rax, qword[rbp - 64]
        add eax, r14d
        mov qword[rbp - 64], rax
        or r12b, byte[rbp - 96]
        test r12b, 1
        jne cmm_LBB36_3
        mov dword[rbp - 76], 0
        mov rdi, qword[rbp - 64]
        xor esi, esi
        call _Z13WritePositionii
        mov rdi, qword[rbp - 72]
        mov qword[rbp - 64], rax
        mov al, 1
        mov qword[rbp - 96], rax
        jmp cmm_LBB36_3
cmm_LBB36_32:
        cmp dword[rbp - 56], 0
        je cmm_LBB36_37
        test byte[rbp - 76], 1
        je cmm_LBB36_34
        push 1
        pop rsi
        mov rdi, qword[rbp - 64]
        call _Z13WritePositionii
        mov edx, eax
        jmp cmm_LBB36_36
cmm_LBB36_37:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB36_34:
        mov rdx, qword[rbp - 64]
cmm_LBB36_36:
        lea rdi, [cmm_L_str_8]
        lea rsi, [updated]
        xor ecx, ecx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11ReplaceFilemmjb
_Z15LoadIniSettingsv:
        push rbp
        mov rbp, rsp
        mov rax, 214748364950
        mov qword[Form+4], rax
        xor edi, edi
        pop rbp
        jmp _Z8Geometryi
_Z15SaveIniSettingsv:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        pop rbp
        jmp _Z8Geometryi
_Z17EventActivateLinei:
        test edi, edi
        js cmm_LBB39_5
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[notes+24], edi
        jle cmm_LBB39_4
        mov dword[notes+44], ebx
        lea rax, [notes]
        mov byte[delete_active], 0
        mov ecx, ebx
        imul rcx, rcx, 129
        lea rdi, [rcx + rax]
        add rdi, 8273
        mov qword[notebox+40], rdi
        call _ZL6strlenm
        mov dword[notebox+60], eax
        mov ecx, dword[notes+4]
        imul ebx, dword[notes+16]
        add ecx, ebx
        add ecx, 5
        mov dword[notebox+8], ecx
        and dword[notebox+56], -261
        and dword[notebox+76], 0
        and qword[notebox+68], 0
        cmp dword[notebox+64], eax
        jbe cmm_LBB39_4
        mov dword[notebox+64], eax
cmm_LBB39_4:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB39_5:
        ret
_Z12MoveReminderi:
        test edi, edi
        js cmm_LBB40_5
        cmp byte[notes+9949], 0
        jne cmm_LBB40_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov ebx, edi
        cmp dword[notes+24], edi
        jle cmm_LBB40_4
        lea r14, [notes]
        movsxd rax, dword[notes+44]
        imul rax, rax, 129
        lea r15, [rax + r14]
        add r15, 8272
        lea r12, [rbp - 169]
        mov rdi, r12
        mov rsi, r15
        mov edx, 129
        call _ZL6memmovmmj
        mov eax, ebx
        imul rax, rax, 129
        lea r13, [rax + r14]
        add r13, 8272
        mov rdi, r15
        mov rsi, r13
        mov edx, 129
        call _ZL6memmovmmj
        mov rdi, r13
        mov rsi, r12
        mov edx, 129
        call _ZL6memmovmmj
        mov edi, ebx
        call _Z17EventActivateLinei
        mov rdi, r14
        call _ZN5NOTES7SaveTxtEv
cmm_LBB40_4:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB40_5:
        ret
_Z22EventDeleteCurrentNodev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rdi, dword[notes+44]
        lea rbx, [notes]
        imul rax, rdi, 129
        and word[rax + rbx + 8272], 0
        call _Z17EventActivateLinei
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5NOTES7SaveTxtEv
_Z18EventCheckBoxClicki:
        push rbp
        mov rbp, rsp
        cmp byte[notes+9949], 0
        je cmm_LBB42_2
        pop rbp
        ret
cmm_LBB42_2:
        movsxd rax, edi
        imul rax, rax, 129
        lea rdi, [notes]
        xor byte[rax + rdi + 8272], 1
        pop rbp
        jmp _ZN5NOTES7SaveTxtEv
_Z21EventDrawDeleteButtonv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, dword[notes+16]
        mov ebx, dword[notes+44]
        imul ebx, ecx
        mov r14d, dword[notes+4]
        lea esi, [rbx + r14]
        dec ecx
        push 51
        pop rdx
        mov edi, 218
        mov r8d, 16711680
        call _ZL7DrawBariiiij
        lea esi, [rbx + r14]
        add esi, 7
        lea r8, [cmm_L_str_12]
        mov edi, 224
        mov edx, 128
        mov ecx, 16777215
        pop rbx
        pop r14
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z15DrawCloseButtonjjjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, ecx
        mov r15d, edx
        mov ebx, esi
        mov r14d, edi
        lea edx, [r15 - 1]
        lea ecx, [r12 - 1]
        mov r8d, 13199410
        mov r9d, 13199410
        call _ZL15DrawRectangle3Diiiijj
        lea edi, [r14 + 1]
        lea r13d, [rbx + 1]
        lea edx, [r15 - 3]
        add r12d, -3
        mov esi, r13d
        mov ecx, r12d
        mov r8d, 15115135
        mov r9d, 14517330
        call _ZL15DrawRectangle3Diiiijj
        lea edi, [r15 + r14]
        dec edi
        push 1
        pop rcx
        mov esi, r13d
        mov edx, ecx
        mov r8d, 14715998
        call _ZL7DrawBariiiij
        lea edi, [r14 + 5]
        add ebx, 4
        lea r15, [cmm_L_str_13]
        mov esi, ebx
        mov edx, 128
        mov ecx, 16777215
        mov r8, r15
        call _ZL9WriteTextiiijPKc
        add r14d, 6
        mov edi, r14d
        mov esi, ebx
        mov edx, 128
        mov ecx, 16777215
        mov r8, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL15DrawRectangle3Diiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov dword[rbp - 44], r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        lea edx, [r15 + 1]
        push 1
        pop rcx
        call _ZL7DrawBariiiij
        lea ebx, [r12 + 1]
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, ebx
        push 1
        pop rdx
        mov r8d, dword[rbp - 44]
        call _ZL7DrawBariiiij
        lea edi, [r15 + r13]
        mov esi, ebx
        push 1
        pop rdx
        mov ecx, r14d
        mov ebx, dword[rbp - 48]
        mov r8d, ebx
        call _ZL7DrawBariiiij
        add r14d, r12d
        mov edi, r13d
        mov esi, r14d
        mov edx, r15d
        push 1
        pop rcx
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_Z15EventListRedrawv:
        push rbp
        mov rbp, rsp
        lea rdi, [notes]
        call _ZN5NOTES8DrawListEv
        cmp byte[delete_active], 0
        je cmm_LBB46_2
        call _Z21EventDrawDeleteButtonv
cmm_LBB46_2:
        pop rbp
        jmp cmm_present
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor edi, edi
        xor esi, esi
        mov edx, 270
        mov ecx, 320
        mov r8d, 12303291
        call _ZL7DrawBariiiij
        push 23
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 269
        mov r8d, 12281141
        mov r9d, 13463355
        call _ZL15DrawRectangle3Diiiijj
        push 1
        pop rdi
        push 21
        pop rcx
        mov esi, edi
        mov edx, 267
        mov r8d, 15712164
        mov r9d, 14517330
        call _ZL15DrawRectangle3Diiiijj
        push 2
        pop rdi
        push 20
        pop rcx
        mov esi, edi
        mov edx, 266
        mov r8d, 14715998
        call _ZL7DrawBariiiij
        cmp byte[notes+9952], 0
        je cmm_LBB47_2
        lea rbx, [cmm_L_str_14]
        jmp cmm_LBB47_5
cmm_LBB47_2:
        cmp byte[notes+9949], 0
        je cmm_LBB47_4
        lea rbx, [cmm_L_str_15]
        jmp cmm_LBB47_5
cmm_LBB47_4:
        cmp byte[notes+9950], 0
        lea rax, [cmm_L_str_17]
        lea rbx, [cmm_L_str_16]
        cmove rbx, rax
cmm_LBB47_5:
        push 9
        pop rdi
        push 6
        pop r14
        mov esi, r14d
        mov edx, 144
        mov ecx, 11100474
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        push 7
        pop rdi
        push 5
        pop r15
        mov esi, r15d
        mov edx, 144
        mov ecx, 16777215
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        push 8
        pop rdi
        mov esi, r15d
        mov edx, 144
        mov ecx, 16777215
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        push 4
        pop rsi
        push 16
        pop rcx
        mov edi, 247
        mov edx, ecx
        call _Z15DrawCloseButtonjjjj
        lea r8, [_ZL4edge]
        push 1
        pop rbx
        push 24
        pop r15
        mov edi, ebx
        mov esi, r15d
        mov edx, 292
        mov ecx, r14d
        call _ZL8PutImageiiiim
        mov edi, 269
        mov esi, r15d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 12303291
        call _ZL7DrawBariiiij
        push 23
        pop rdi
        push 28
        pop rsi
        push 2
        pop rcx
        mov edx, ebx
        mov r8d, 15976905
        call _ZL7DrawBariiiij
        mov r14d, 319
        xor r15d, r15d
        lea r12, [cmm_L__const__Z11draw_windowv_lists]
cmm_LBB47_6:
        cmp r15, 16
        je cmm_LBB47_8
        mov r8d, dword[r15 + r12]
        mov edi, ebx
        mov esi, r14d
        mov edx, 269
        mov ecx, ebx
        call _ZL7DrawBariiiij
        dec r14d
        add r15, 4
        jmp cmm_LBB47_6
cmm_LBB47_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _Z15EventListRedrawv
_Z10EventMousev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, dword[_ZL5mouse.0]
        push 3
        pop rdi
        call cmm_read_input
        mov rcx, rax
        movsx r15d, cx
        mov dword[_ZL5mouse.0], r15d
        mov edx, ecx
        sar edx, 16
        mov dword[_ZL5mouse.1], edx
        shr rcx, 32
        mov dword[_ZL5mouse.2], ecx
        mov eax, dword[notebox+56]
        bt eax, 8
        jae cmm_LBB48_6
        mov esi, ecx
        and esi, 768
        jne cmm_LBB48_6
        test cl, 1
        jne cmm_LBB48_4
        and eax, -257
        mov dword[notebox+56], eax
        mov bl, 1
        jmp cmm_LBB48_38
cmm_LBB48_6:
        bt ecx, 8
        jae cmm_LBB48_15
        test edx, edx
        js cmm_LBB48_15
        cmp edx, 23
        jg cmm_LBB48_15
        lea eax, [r15 - 247]
        cmp eax, 15
        ja cmm_LBB48_13
        cmp edx, 4
        jb cmm_LBB48_13
        cmp edx, 20
        jae cmm_LBB48_13
        xor ebx, ebx
        jmp cmm_LBB48_38
cmm_LBB48_15:
        mov bl, 1
        test cx, 768
        je cmm_LBB48_38
        mov esi, dword[notes+4]
        mov eax, edx
        sub eax, esi
        jl cmm_LBB48_38
        add esi, dword[notes+12]
        cmp edx, esi
        jge cmm_LBB48_38
        cdq
        idiv dword[notes+16]
        mov r14d, eax
        cmp byte[notes+9949], 0
        mov al, byte[delete_active]
        jne cmm_LBB48_24
        test al, al
        je cmm_LBB48_24
        cmp r14d, dword[notes+44]
        jne cmm_LBB48_24
        cmp r15d, 218
        jl cmm_LBB48_24
        mov edx, ecx
        and edx, 256
        je cmm_LBB48_24
        call _Z22EventDeleteCurrentNodev
        jmp cmm_LBB48_37
cmm_LBB48_4:
        mov bl, 1
        cmp r14d, r15d
        je cmm_LBB48_38
        call _ZL14edit_box_mousem
        call _Z15EventListRedrawv
        jmp cmm_LBB48_38
cmm_LBB48_13:
        mov bl, 1
        cmp r15d, 230
        ja cmm_LBB48_38
        mov dword[grab_x], r15d
        add edx, 24
        mov dword[grab_y], edx
        mov byte[dragging], 1
        jmp cmm_LBB48_38
cmm_LBB48_24:
        bt ecx, 9
        jb cmm_LBB48_25
        lea ecx, [r15 - 17]
        cmp ecx, 11
        ja cmm_LBB48_29
        mov edi, r14d
        call _Z17EventActivateLinei
        mov edi, r14d
        call _Z18EventCheckBoxClicki
        jmp cmm_LBB48_37
cmm_LBB48_25:
        mov edi, r14d
        call _Z17EventActivateLinei
        cmp byte[notes+9949], 0
        jne cmm_LBB48_37
        mov byte[delete_active], 1
        jmp cmm_LBB48_37
cmm_LBB48_29:
        cmp r14d, dword[notes+44]
        jne cmm_LBB48_31
        test al, al
        je cmm_LBB48_32
cmm_LBB48_31:
        mov edi, r14d
        call _Z17EventActivateLinei
        and dword[notebox+64], 0
cmm_LBB48_32:
        mov eax, dword[notebox+8]
        mov dword[_ZL5mouse.1], eax
        mov eax, dword[notebox+4]
        cmp r15d, eax
        jge cmm_LBB48_34
        mov dword[_ZL5mouse.0], eax
cmm_LBB48_34:
        add eax, dword[notebox]
        cmp r15d, eax
        jle cmm_LBB48_36
        mov dword[_ZL5mouse.0], eax
cmm_LBB48_36:
        call _ZL14edit_box_mousem
cmm_LBB48_37:
        call _Z11draw_windowv
cmm_LBB48_38:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL14edit_box_mousem:
        push rbp
        mov rbp, rsp
        call _ZL11edit_canvasm
        mov rax, qword[_ZL7cmm_box+40]
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [notebox]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        pop rbp
        jmp rax
_Z8EditLinev:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 136
        mov rdx, qword[notebox+40]
        lea rbx, [rbp - 144]
        mov esi, 128
        mov rdi, rbx
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        call _ZL12edit_box_keym
        mov rsi, qword[notebox+40]
        mov rdi, rbx
        mov edx, 128
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB50_2
        lea rdi, [notes]
        call _ZN5NOTES7SaveTxtEv
cmm_LBB50_2:
        add rsp, 136
        pop rbx
        pop rbp
        ret
_ZL12edit_box_keym:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15d, dword[_ZL11key_editbox]
        mov r14d, r15d
        shr r14d, 16
        shr r15d, 8
        mov ebx, r15d
        and ebx, 255
        je cmm_LBB51_1
        movzx esi, r14b
        xor r12d, r12d
        xor edi, edi
        call _ZL17cmm_key_characterhh
        cmp al, r15b
        cmove ebx, r12d
        jmp cmm_LBB51_3
cmm_LBB51_1:
        xor ebx, ebx
cmm_LBB51_3:
        call _ZL11edit_canvasm
        mov rax, qword[_ZL7cmm_key]
        shr rax, 40
        mov ecx, eax
        and ecx, 12
        cmp ecx, 4
        jne cmm_LBB51_40
        mov rdx, qword[notebox+40]
        test rdx, rdx
        je cmm_LBB51_40
        mov ecx, dword[notebox+56]
        mov esi, ecx
        and esi, 2050
        cmp esi, 2
        jne cmm_LBB51_40
        movzx r15d, r14b
        lea esi, [r15 - 45]
        cmp esi, 1
        ja cmm_LBB51_15
        test cl, 4
        je cmm_LBB51_39
        mov eax, dword[notebox+64]
        movzx ecx, word[notebox+76]
        cmp eax, ecx
        je cmm_LBB51_39
        mov esi, dword[notebox+60]
        cmp esi, ecx
        jb cmm_LBB51_39
        cmp eax, esi
        ja cmm_LBB51_39
        cmp esi, dword[notebox+32]
        ja cmm_LBB51_39
        cmp eax, ecx
        mov esi, ecx
        cmovb ecx, eax
        add rdx, rcx
        mov eax, eax
        sub rax, rsi
        mov rcx, rax
        neg rcx
        cmovs rcx, rax
        mov ecx, ecx
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        call cmm_call
        cmp r15d, 45
        jne cmm_LBB51_39
        test rax, rax
        jne cmm_LBB51_39
        mov rax, qword[_ZL7cmm_box+24]
        lea rdi, [notebox]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        xor edx, edx
        xor ecx, ecx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB51_15:
        cmp r15d, 47
        jne cmm_LBB51_40
        lea rdi, [rbp - 56]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB51_39
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB51_39
        mov rcx, qword[rbp - 56]
        lea r8, [rbp - 48]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        test rax, rax
        jle cmm_LBB51_39
        mov r15, rax
        mov eax, dword[rbp - 48]
        cmp eax, 1
        mov ecx, 67108864
        mov edx, 8388608
        cmove rdx, rcx
        cmp r15, rdx
        ja cmm_LBB51_39
        cmp r15, 196605
        ja cmm_LBB51_39
        and eax, -5
        jne cmm_LBB51_39
        lea rdi, [r15 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB51_39
        mov rbx, rax
        mov r14, rax
        add r14, 12
        mov rcx, qword[rbp - 56]
        lea r8, [rbp - 48]
        mov edi, r12d
        mov rsi, r14
        mov rdx, r15
        call cmm_clip_read
        cmp rax, r15
        jne cmm_LBB51_38
        lea eax, [r15 + 12]
        mov dword[rbx], eax
        mov ecx, dword[rbp - 48]
        test ecx, ecx
        je cmm_LBB51_27
        cmp ecx, 4
        jne cmm_LBB51_28
        push 1
        pop rax
        jmp cmm_LBB51_29
cmm_LBB51_40:
        movzx r8d, al
        mov rax, qword[_ZL7cmm_box+32]
        movzx ecx, r14b
        lea rdi, [notebox]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov edx, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB51_27:
        xor eax, eax
        jmp cmm_LBB51_29
cmm_LBB51_28:
        xor eax, eax
        cmp ecx, 1
        sete al
        xor eax, 3
cmm_LBB51_29:
        mov dword[rbx + 4], eax
        mov eax, dword[rbp - 44]
        mov dword[rbx + 8], eax
        mov byte[rbx + r15 + 12], 0
        mov ecx, dword[rbx]
        mov eax, ecx
        add eax, -12
        je cmm_LBB51_30
        add ecx, -13
        cmp byte[r14 + rcx], 0
        cmove eax, ecx
        jmp cmm_LBB51_32
cmm_LBB51_30:
        xor eax, eax
cmm_LBB51_32:
        mov r15d, eax
        test eax, eax
        je cmm_LBB51_36
        mov r13d, dword[rbx + 8]
        cmp r13d, 1
        je cmm_LBB51_36
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB51_38
        mov r12, rax
        mov rdi, r14
        mov rsi, rax
        mov edx, r15d
        mov ecx, r13d
        call cmm_clip_convert
        mov r15, rax
        mov eax, dword[r12 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r12], rdx
        mov qword[rcx + 8*rax], r12
cmm_LBB51_36:
        test r15, r15
        jle cmm_LBB51_38
        lea rdi, [notebox]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdx, r14
        mov ecx, r15d
        call qword[_ZL7cmm_box+24]
cmm_LBB51_38:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
cmm_LBB51_39:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z8EventKeyv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call cmm_box_event
        mov rbx, rax
        shr rax, 40
        mov ecx, eax
        shr ecx, 8
        and ecx, 63
        mov edx, eax
        and edx, 112
        mov esi, eax
        shr esi, 5
        and esi, 1536
        mov edi, eax
        and edi, 3
        or edi, esi
        lea edx, [rdi + 4*rdx]
        or edx, ecx
        mov ecx, eax
        and ecx, 3076
        mov esi, edx
        or esi, 4
        cmp ecx, 4
        cmovne esi, edx
        mov r15d, esi
        or r15d, 16
        test sil, 48
        cmovne r15d, esi
        mov qword[_ZL7cmm_key], rbx
        test al, 8
        cmove r15d, esi
        mov dword[_ZL12key_modifier], r15d
        mov r13, rbx
        shr r13, 32
        mov r12d, 255
        mov r14d, r13d
        and r14d, r12d
        mov edi, ebx
        and edi, r12d
        mov esi, r14d
        call _ZL17cmm_key_characterhh
        shr rbx, 56
        cmp r14d, 28
        movzx eax, al
        push 13
        pop rcx
        cmovne ecx, eax
        test bl, 1
        cmove ecx, eax
        cmp r14d, 53
        push 47
        pop rax
        cmovne eax, ecx
        test bl, 1
        cmove eax, ecx
        mov ecx, r14d
        shl ecx, 16
        and r12d, eax
        shl r12d, 8
        or ecx, r12d
        mov dword[_ZL11key_editbox], ecx
        mov bl, 1
        test r13b, r13b
        js cmm_LBB52_32
        mov byte[delete_active], 0
        lea ecx, [r14 - 71]
        cmp ecx, 12
        ja cmm_LBB52_4
        add al, -32
        cmp al, 94
        ja cmm_LBB52_4
        mov dword[_ZL11key_editbox], r12d
        xor r14d, r14d
cmm_LBB52_4:
        cmp r14d, 57
        jne cmm_LBB52_7
        mov eax, r15d
        and eax, 12
        je cmm_LBB52_7
        mov edi, dword[notes+44]
        call _Z18EventCheckBoxClicki
        jmp cmm_LBB52_31
cmm_LBB52_7:
        lea eax, [r14 - 71]
        cmp eax, 9
        ja cmm_LBB52_8
        mov ecx, 337
        bt ecx, eax
        jae cmm_LBB52_11
cmm_LBB52_30:
        call _ZL12edit_box_keym
        jmp cmm_LBB52_31
cmm_LBB52_11:
        cmp eax, 1
        je cmm_LBB52_24
        cmp eax, 9
        jne cmm_LBB52_8
        mov edi, dword[notes+44]
        inc edi
        jmp cmm_LBB52_14
cmm_LBB52_8:
        cmp r14d, 1
        je cmm_LBB52_9
        cmp r14d, 28
        je cmm_LBB52_22
        cmp r14d, 63
        jne cmm_LBB52_25
        cmp byte[notes+9949], 0
        jne cmm_LBB52_20
        cmp byte[notes+9950], 0
        jne cmm_LBB52_31
cmm_LBB52_20:
        mov rsi, qword[notes+64]
        lea rdi, [notes]
        call _ZN5NOTES7OpenTxtEm
        mov edi, dword[notes+44]
        jmp cmm_LBB52_21
cmm_LBB52_24:
        mov edi, dword[notes+44]
        dec edi
cmm_LBB52_14:
        test r15b, 12
        je cmm_LBB52_21
        call _Z12MoveReminderi
        jmp cmm_LBB52_31
cmm_LBB52_21:
        call _Z17EventActivateLinei
        jmp cmm_LBB52_31
cmm_LBB52_22:
        mov edi, dword[notes+44]
        inc edi
        cmp edi, dword[notes+24]
        jge cmm_LBB52_31
        call _Z17EventActivateLinei
        and dword[notebox+64], 0
        jmp cmm_LBB52_31
cmm_LBB52_9:
        xor ebx, ebx
        jmp cmm_LBB52_32
cmm_LBB52_25:
        cmp byte[notes+9949], 0
        je cmm_LBB52_26
        test r15b, 12
        je cmm_LBB52_31
        cmp r14d, 46
        je cmm_LBB52_30
        cmp r14d, 30
        je cmm_LBB52_30
        jmp cmm_LBB52_31
cmm_LBB52_26:
        call _Z8EditLinev
cmm_LBB52_31:
        call _Z11draw_windowv
cmm_LBB52_32:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z13LimitPositionii:
        push rbp
        mov rbp, rsp
        cmp edi, esi
        mov ecx, esi
        cmovl ecx, edi
        xor eax, eax
        or esi, edi
        cmovns eax, ecx
        pop rbp
        ret
_Z15EventDragWindowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov edi, 20971790
        call NotesPointer
        test rax, rax
        js cmm_LBB54_1
        mov r14, rax
        mov r15, rax
        shr r15, 32
        jne cmm_LBB54_4
        mov byte[dragging], 0
cmm_LBB54_4:
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB54_17
        mov rbx, rax
        movzx ecx, bx
        shr rbx, 16
        add ebx, -24
        cmp byte[dragging], 0
        je cmm_LBB54_9
        mov r12d, r14d
        shr r12d, 16
        sub r12d, dword[grab_x]
        mov dword[rbp - 44], ecx
        call _ZL14GetScreenWidthv
        add eax, -269
        cmp r12d, eax
        mov r13d, eax
        cmovl r13d, r12d
        xor ecx, ecx
        or eax, r12d
        cmovs r13d, ecx
        movzx r12d, r14w
        sub r12d, dword[grab_y]
        call _ZL15GetScreenHeightv
        mov ecx, dword[rbp - 44]
        add eax, -343
        cmp r12d, eax
        mov r14d, eax
        cmovl r14d, r12d
        or eax, r12d
        mov eax, 0
        cmovs r14d, eax
        cmp ecx, r13d
        jne cmm_LBB54_8
        cmp ebx, r14d
        je cmm_LBB54_9
cmm_LBB54_8:
        mov eax, r14d
        shl eax, 16
        or eax, r13d
        movsxd rcx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 20971790
        xor r8d, r8d
        call cmm_call
        mov ebx, r14d
        mov ecx, r13d
        test rax, rax
        js cmm_LBB54_17
cmm_LBB54_9:
        test ebx, ebx
        js cmm_LBB54_13
        cmp dword[Form+4], ecx
        jne cmm_LBB54_12
        cmp dword[Form+8], ebx
        je cmm_LBB54_13
cmm_LBB54_12:
        mov dword[Form+4], ecx
        mov dword[Form+8], ebx
        mov byte[position_dirty], 1
cmm_LBB54_13:
        test r15, r15
        jne cmm_LBB54_17
        cmp byte[position_dirty], 0
        je cmm_LBB54_17
        call _Z15SaveIniSettingsv
        lea rax, [position_dirty]
        jmp cmm_LBB54_16
cmm_LBB54_1:
        lea rax, [dragging]
cmm_LBB54_16:
        mov byte[rax], 0
cmm_LBB54_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL14GetScreenWidthv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx eax, ax
        dec eax
        pop rbp
        ret
_ZL15GetScreenHeightv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        shr eax, 16
        dec eax
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test rdi, rdi
        je cmm_LBB57_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB57_2:
        cmp eax, 4095
        je cmm_LBB57_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB57_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB57_2
cmm_LBB57_3:
        mov eax, 4095
cmm_LBB57_4:
        mov byte[rax + rcx], 0
cmm_LBB57_5:
        movzx eax, byte[_ZL5param]
        test eax, eax
        je cmm_LBB57_13
        cmp eax, 34
        jne cmm_LBB57_7
        lea rbx, [_ZL5param]
        mov rdi, rbx
        call _ZL6strlenm
        dec eax
        cmp eax, 2
        jl cmm_LBB57_33
        mov eax, eax
        cmp byte[rax + rbx], 34
        jne cmm_LBB57_33
        mov byte[rax + rbx], 0
        lea rsi, [_ZL5param+1]
        jmp cmm_LBB57_14
cmm_LBB57_13:
        lea rsi, [cmm_L_str_18]
        jmp cmm_LBB57_14
cmm_LBB57_7:
        lea rsi, [_ZL5param]
cmm_LBB57_14:
        lea rdi, [notes]
        call _ZN5NOTES7OpenTxtEm
        call _Z15LoadIniSettingsv
        mov ebx, dword[Form+4]
        call _ZL14GetScreenWidthv
        add eax, -269
        cmp ebx, eax
        mov ecx, eax
        cmovl ecx, ebx
        xor r14d, r14d
        or eax, ebx
        cmovs ecx, r14d
        mov dword[Form+4], ecx
        mov ebx, dword[Form+8]
        call _ZL15GetScreenHeightv
        add eax, -343
        cmp ebx, eax
        mov ecx, eax
        cmovl ecx, ebx
        or eax, ebx
        cmovs ecx, r14d
        mov dword[Form+8], ecx
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp dword[cmm_frame_pixels], 86399
        jbe cmm_LBB57_34
        mov ebx, dword[Form+4]
        mov r14d, dword[Form+8]
        cmp dword[frame_w], 270
        jne cmm_LBB57_19
        cmp dword[frame_h], 320
        jne cmm_LBB57_19
        cmp dword[_ZL8cmm_left], ebx
        jne cmm_LBB57_19
        cmp dword[_ZL7cmm_top], r14d
        je cmm_LBB57_21
cmm_LBB57_19:
        movzx eax, bx
        mov ecx, r14d
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 20971790
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB57_34
        mov dword[_ZL8cmm_left], ebx
        mov dword[_ZL7cmm_top], r14d
        mov dword[frame_w], 270
        mov dword[frame_h], 320
cmm_LBB57_21:
        lea rdx, [cmm_L_str_17]
        push 13
        pop rdi
        push 35
        pop rsi
        push 19
        pop rcx
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, 270
        mov ecx, 320
        mov r8d, 12303291
        call _ZL7DrawBariiiij
        lea rdi, [notes]
        push 1
        pop rsi
        push 30
        pop rdx
        push 22
        pop r9
        mov ecx, 268
        mov r8d, 286
        call _ZN5llist8SetSizesEiiiii
        xor edi, edi
        call _Z17EventActivateLinei
        call _Z11draw_windowv
        push 2
        pop r14
        push 25
        pop r15
        push 15
        pop rbx
cmm_LBB57_22:
        cmp byte[dragging], 0
        setne al
        mov ecx, dword[notebox+56]
        shr ecx, 8
        and ecx, 1
        or cl, al
        mov rdx, r15
        cmovne rdx, r14
        movzx r12d, cl
        mov esi, r12d
        shl esi, 26
        or rsi, 2071
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB57_30
        add r12d, r12d
        test rax, rax
        cmovne r12, rax
        call _Z15EventDragWindowv
        test r12b, 16
        jne cmm_LBB57_30
        bt r12d, 11
        jae cmm_LBB57_26
        call _Z11draw_windowv
cmm_LBB57_26:
        test r12d, 67108870
        je cmm_LBB57_28
        call _Z10EventMousev
        test al, al
        je cmm_LBB57_30
cmm_LBB57_28:
        test r12b, 1
        je cmm_LBB57_22
        call _Z8EventKeyv
        test al, al
        jne cmm_LBB57_22
cmm_LBB57_30:
        cmp byte[position_dirty], 0
        je cmm_LBB57_32
        call _Z15SaveIniSettingsv
cmm_LBB57_32:
        mov al, byte[notes+9951]
        or al, byte[notes+9950]
        jne cmm_LBB57_35
cmm_LBB57_33:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB57_35:
        lea rdi, [notes]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZN5NOTES7SaveTxtEv
cmm_LBB57_34:
        call _ZL11ExitProcessv
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB58_10
        lea rdx, [cmm_L_str_19]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB58_12
        mov rbx, rax
        lea rcx, [cmm_L_str_20]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_21]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_22]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_23]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_24]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_25]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB58_11
        lea rsi, [cmm_L_str_26]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB58_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB58_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB58_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB58_12:
        call _ZL11ExitProcessv
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB60_2
        mov qword[rbx], rax
cmm_LBB60_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB61_1
cmm_LBB61_22:
        pop rbp
        ret
cmm_LBB61_1:
        cmp sil, 71
        je cmm_LBB61_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB61_13
        cmp eax, 73
        je cmm_LBB61_17
        cmp eax, 75
        je cmm_LBB61_5
        cmp eax, 83
        je cmm_LBB61_19
        cmp eax, 79
        je cmm_LBB61_16
        cmp eax, 80
        je cmm_LBB61_14
        cmp eax, 81
        je cmm_LBB61_18
        cmp eax, 82
        je cmm_LBB61_20
        cmp eax, 77
        jne cmm_LBB61_21
        mov al, -77
        jmp cmm_LBB61_22
cmm_LBB61_14:
        mov al, -79
        jmp cmm_LBB61_22
cmm_LBB61_13:
        mov al, -78
        jmp cmm_LBB61_22
cmm_LBB61_20:
        mov al, -71
        jmp cmm_LBB61_22
cmm_LBB61_18:
        mov al, -73
        jmp cmm_LBB61_22
cmm_LBB61_5:
        mov al, -80
        jmp cmm_LBB61_22
cmm_LBB61_21:
        xor eax, eax
        jmp cmm_LBB61_22
cmm_LBB61_16:
        mov al, -75
        jmp cmm_LBB61_22
cmm_LBB61_19:
        mov al, -74
        jmp cmm_LBB61_22
cmm_LBB61_15:
        mov al, -76
        jmp cmm_LBB61_22
cmm_LBB61_17:
        mov al, -72
        jmp cmm_LBB61_22
_ZL16cmm_try_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
        xor ebx, ebx
cmm_LBB62_1:
        cmp rcx, rdi
        jae cmm_LBB62_4
        cmp ebx, 22
        je cmm_LBB62_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB62_1
cmm_LBB62_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB62_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB62_11
cmm_LBB62_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB62_7
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB62_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB62_10
cmm_LBB62_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB62_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB62_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB62_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB62_11
cmm_L_str:
        db 110,111,116,101,115,0
cmm_L_str_1:
        db 13,10,0
cmm_L_str_2:
        db 10,0
cmm_L_str_3:
        db 43,32,0
cmm_L_str_4:
        db 45,32,0
        align 16
_ZL8checkbox:
        db 193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,234,234,234,234,234,234,245,245,245,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,234,234,234,234,234,234,245,245,245,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,172,172,172,0,0,0,234,234,234,234,234,234,245,245,245,225,225,225,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,172,172,172,0,0,0,91,91,91,234,234,234,234,234,234,245,245,245,0,0,0,172,172,172,255,255,255,255,255,255,255,255,255,172,172,172,0,0,0,91,91,91,225,225,225,234,234,234,234,234,234,245,245,245,91,91,91,0,0,0,172,172,172,255,255,255,172,172,172,0,0,0,91,91,91,225,225,225,255,255,255,234,234,234,234,234,234,245,245,245,225,225,225,91,91,91,0,0,0,172,172,172,0,0,0,91,91,91,225,225,225,255,255,255,255,255,255,234,234,234,234,234,234,245,245,245,255,255,255,225,225,225,91,91,91,0,0,0,91,91,91,225,225,225,255,255,255,255,255,255,255,255,255,234,234,234,234,234,234,245,245,245,255,255,255,255,255,255,225,225,225,91,91,91,225,225,225,255,255,255,255,255,255,255,255,255,255,255,255,234,234,234,234,234,234,245,245,245,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234
cmm_L_str_5:
        db 91,78,111,116,101,115,93,10,0
cmm_L_str_6:
        db 87,105,110,88,61,0
cmm_L_str_7:
        db 87,105,110,89,61,0
cmm_L_str_8:
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,46,73,78,73,0
cmm_L_str_9:
        db 91,78,111,116,101,115,93,0
cmm_L_str_10:
        db 87,105,110,88,0
cmm_L_str_11:
        db 87,105,110,89,0
cmm_L_str_12:
        db 68,101,108,101,116,101,0
cmm_L_str_13:
        db 120,0
cmm_L_str_14:
        db 70,105,108,101,32,99,104,97,110,103,101,100,32,45,32,70,53,32,114,101,108,111,97,100,0
cmm_L_str_15:
        db 73,110,118,97,108,105,100,32,110,111,116,101,115,32,102,105,108,101,0
cmm_L_str_16:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,110,111,116,101,115,0
cmm_L_str_17:
        db 78,111,116,101,115,32,97,110,100,32,114,101,109,105,110,100,101,114,115,0
        align 16
_ZL4edge:
        db 255,255,255,255,255,255,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,227,227,227,219,219,219,211,211,211,203,203,203,196,196,196,189,189,189,189,189,189,196,196,196,227,227,227,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,211,211,211,196,196,196,189,189,189,196,196,196,189,189,189,235,235,235,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,244,244,244,235,235,235,235,235,235,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,227,227,227,196,196,196,196,196,196,227,227,227,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,219,219,219,196,196,196,196,196,196,211,211,211,235,235,235,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,235,235,235,219,219,219,211,211,211,211,211,211,219,219,219,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,227,227,227,227,227,227,244,244,244,255,255,255,255,255,255,254,254,254,189,189,189,211,211,211,203,203,203,189,189,189,219,219,219,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,235,235,235,235,235,235,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,244,244,244,255,255,255,219,219,219,189,189,189,219,219,219,255,255,255,255,255,255,244,244,244,227,227,227,219,219,219,211,211,211,219,219,219,227,227,227,244,244,244,254,254,254,235,235,235,219,219,219,211,211,211,235,235,235,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,227,227,227,219,219,219,203,203,203,189,189,189,203,203,203,227,227,227,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,235,235,235,227,227,227,211,211,211,203,203,203,189,189,189,196,196,196,203,203,203,219,219,219,227,227,227,235,235,235,235,235,235,244,244,244,244,244,244,235,235,235,211,211,211,203,203,203,227,227,227,235,235,235,244,244,244,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,219,219,219,196,196,196,203,203,203,219,219,219,235,235,235,244,244,244,244,244,244,227,227,227,211,211,211,255,255,255,244,244,244,219,219,219,211,211,211,211,211,211,219,219,219,227,227,227,235,235,235,244,244,244,250,250,250,255,255,255,255,255,255,255,255,255,227,227,227,203,203,203,219,219,219,235,235,235,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,235,235,235,219,219,219,196,196,196,189,189,189,196,196,196,203,203,203,203,203,203,196,196,196,189,189,189,203,203,203,211,211,211,227,227,227,244,244,244,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,235,235,235,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,227,227,227,211,211,211,196,196,196,189,189,189,189,189,189,211,211,211,227,227,227,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,219,219,219,189,189,189,196,196,196,219,219,219,255,255,255,255,255,255,219,219,219,196,196,196,235,235,235,235,235,235,211,211,211,189,189,189,227,227,227,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,219,219,219,189,189,189,211,211,211,235,235,235,244,244,244,227,227,227,196,196,196,203,203,203,235,235,235,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,235,235,235,203,203,203,196,196,196,189,189,189,219,219,219,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,235,235,235,219,219,219,203,203,203,189,189,189,203,203,203,211,211,211,219,219,219,227,227,227,211,211,211,189,189,189,211,211,211,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,227,227,227,189,189,189,211,211,211,211,211,211,196,196,196,211,211,211,235,235,235,227,227,227,203,203,203,244,244,244,244,244,244,244,244,244,211,211,211,189,189,189,219,219,219,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,235,235,235,203,203,203,203,203,203,203,203,203,189,189,189,227,227,227,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,244,244,244,235,235,235,227,227,227,211,211,211,203,203,203,196,196,196,189,189,189,196,196,196,219,219,219,211,211,211,244,244,244,196,196,196,203,203,203,189,189,189,196,196,196,203,203,203,219,219,219,227,227,227,219,219,219,203,203,203,196,196,196,189,189,189,203,203,203,219,219,219,227,227,227,203,203,203,189,189,189,219,219,219,244,244,244,255,255,255,244,244,244,227,227,227,211,211,211,196,196,196,196,196,196,203,203,203,219,219,219,235,235,235,244,244,244,227,227,227,211,211,211,189,189,189,211,211,211,227,227,227,244,244,244,227,227,227,227,227,227,219,219,219,211,211,211,203,203,203,196,196,196,189,189,189,203,203,203,211,211,211,219,219,219,235,235,235,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,235,235,235,211,211,211,203,203,203,196,196,196,189,189,189,189,189,189,203,203,203,203,203,203,211,211,211,219,219,219,227,227,227,235,235,235,244,244,244,244,244,244,235,235,235,219,219,219,203,203,203,196,196,196,211,211,211,235,235,235,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,203,203,203,203,203,203,196,196,196,219,219,219,227,227,227,219,219,219,211,211,211,211,211,211,203,203,203,196,196,196,189,189,189,189,189,189,189,189,189,189,189,189,211,211,211,235,235,235,219,219,219,203,203,203,189,189,189,196,196,196,211,211,211,203,203,203,196,196,196,189,189,189,203,203,203,219,219,219,235,235,235,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,235,235,235,227,227,227,211,211,211,203,203,203,196,196,196,189,189,189,203,203,203,235,235,235,219,219,219,189,189,189,196,196,196,203,203,203,189,189,189,203,203,203,227,227,227,235,235,235,227,227,227,211,211,211,203,203,203,189,189,189,203,203,203,211,211,211,227,227,227,235,235,235,244,244,244,244,244,244,227,227,227,211,211,211,196,196,196,196,196,196,211,211,211,227,227,227,219,219,219,211,211,211,203,203,203,196,196,196,189,189,189,219,219,219,244,244,244,244,244,244,203,203,203,203,203,203,219,219,219,196,196,196,244,244,244,250,250,250,250,250,250,250,250,250,235,235,235,203,203,203,189,189,189,196,196,196,203,203,203,203,203,203,211,211,211,211,211,211,227,227,227,203,203,203,189,189,189,211,211,211,235,235,235,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,227,227,227,203,203,203,189,189,189,203,203,203,219,219,219,244,244,244,255,255,255,227,227,227,203,203,203,203,203,203,227,227,227,244,244,244,244,244,244,211,211,211,189,189,189,189,189,189,189,189,189,189,189,189,189,189,189,196,196,196,203,203,203,219,219,219,227,227,227,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,219,219,219,196,196,196,189,189,189,211,211,211,235,235,235,255,255,255,227,227,227,196,196,196,219,219,219,244,244,244,255,255,255,255,255,255,219,219,219,196,196,196,203,203,203,235,235,235,244,244,244,250,250,250,244,244,244,227,227,227,203,203,203,189,189,189,235,235,235,250,250,250,254,254,254,250,250,250,250,250,250,244,244,244,211,211,211,196,196,196,189,189,189,211,211,211,227,227,227,219,219,219,196,196,196,196,196,196,227,227,227,244,244,244,244,244,244,235,235,235,203,203,203,189,189,189,189,189,189,189,189,189,203,203,203,211,211,211,219,219,219,227,227,227,235,235,235,244,244,244,255,255,255,255,255,255,255,255,255,250,250,250,244,244,244,244,244,244,235,235,235,227,227,227,227,227,227,219,219,219,211,211,211,211,211,211,211,211,211,203,203,203,203,203,203,196,196,196,189,189,189,189,189,189,189,189,189,196,196,196,196,196,196,203,203,203,211,211,211,219,219,219,227,227,227,235,235,235,244,244,244,244,244,244,203,203,203,244,244,244,250,250,250,244,244,244,227,227,227,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,244,244,244,244,244,244,219,219,219,196,196,196,189,189,189,196,196,196,211,211,211,227,227,227,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,227,227,227,211,211,211,196,196,196,211,211,211,211,211,211,219,219,219,219,219,219,227,227,227,235,235,235,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,244,244,244,235,235,235,227,227,227,219,219,219,219,219,219,211,211,211,203,203,203,196,196,196,196,196,196,203,203,203,219,219,219,227,227,227,244,244,244,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,254,254,254,244,244,244,227,227,227,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,235,235,235,219,219,219,227,227,227,235,235,235,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,227,227,227,203,203,203,211,211,211,244,244,244,244,244,244,244,244,244,244,244,244,227,227,227,211,211,211,203,203,203,211,211,211,219,219,219,235,235,235,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,235,235,235,219,219,219,211,211,211,219,219,219,219,219,219,235,235,235,235,235,235,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,227,227,227,219,219,219,244,244,244,250,250,250,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,235,235,235,227,227,227,219,219,219,219,219,219,211,211,211,227,227,227,244,244,244,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,227,227,227,211,211,211,196,196,196,203,203,203,196,196,196,227,227,227,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,219,219,219,203,203,203,189,189,189,203,203,203,235,235,235,219,219,219,211,211,211,244,244,244,211,211,211,203,203,203,235,235,235,250,250,250,250,250,250,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,250,250,250,250,250,250,254,254,254,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,227,227,227,211,211,211,219,219,219,235,235,235,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,235,235,235,227,227,227,219,219,219,211,211,211,203,203,203,196,196,196,189,189,189,189,189,189,189,189,189,196,196,196,196,196,196,196,196,196,203,203,203,211,211,211,211,211,211,219,219,219,219,219,219,219,219,219,227,227,227,235,235,235,235,235,235,235,235,235,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,250,250,250,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,254,254,254,250,250,250,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,254,254,254,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,244,244,244,227,227,227,235,235,235,250,250,250,250,250,250,254,254,254,255,255,255,254,254,254,254,254,254,250,250,250,254,254,254,250,250,250,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,219,219,219,196,196,196,211,211,211,244,244,244,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,250,250,250,244,244,244,250,250,250,250,250,250,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254
        align 16
cmm_L__const__Z11draw_windowv_lists:
        dd 15395562
        dd 13487565
        dd 15790320
        dd 14211288
cmm_L_str_18:
        db 47,83,89,83,47,78,79,84,69,83,46,84,88,84,0
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_19:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_20:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_21:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_22:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_23:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_24:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_25:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_26:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
align 16
cmm_initial:
        align 8
        notebox = cmm_rw + ($ - cmm_initial)
        dd 238
        dd 29
        dd 0
        dd 16773289
        dd 9744078
        dd 16773289
        dd 16773289
        dd 0
        dd 127
        db 4 dup 0
        dq 0
        dq 0
        dd 16386
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
_ZL12key_modifier:
        rb 4
        align 4
Form:
        rb 20
delete_active:
        db 0
dragging:
        db 0
position_dirty:
        db 0
        align 4
grab_x:
        dd 0
        align 4
grab_y:
        dd 0
        align 8
notes:
        rb 9960
        align 16
settings:
        rb 8193
        align 16
updated:
        rb 8300
        align 4
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 4
_ZL5mouse.2:
        rb 4
        align 4
_ZL11key_editbox:
        rb 4
        align 16
_ZL5param:
        rb 4096
        align 8
_ZL7cmm_box:
        rb 64
        align 8
_ZL7cmm_key:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
