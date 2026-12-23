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
        setle dl
        test ecx, ecx
        setns sil
        test dl, sil
        jne cmm_LBB2_2
        xor edx, edx
        test ecx, ecx
        cmovg edx, ecx
        mov dword[rdi + 32], edx
cmm_LBB2_2:
        mov ecx, dword[rdi + 44]
        cmp ecx, eax
        jl cmm_LBB2_4
        dec eax
        mov dword[rdi + 44], eax
        mov ecx, eax
cmm_LBB2_4:
        mov edx, dword[rdi + 36]
        mov eax, dword[rdi + 40]
        cmp eax, edx
        jl cmm_LBB2_6
        mov dword[rdi + 40], edx
        mov eax, edx
cmm_LBB2_6:
        test ecx, ecx
        jns cmm_LBB2_8
        and dword[rdi + 44], 0
cmm_LBB2_8:
        test eax, eax
        jns cmm_LBB2_10
        and dword[rdi + 40], 0
cmm_LBB2_10:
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
        cmp esi, eax
        jle cmm_LBB5_5
        add eax, dword[rdi + 8]
        cmp esi, eax
        jge cmm_LBB5_5
        mov eax, dword[rdi + 4]
        cmp edx, eax
        jle cmm_LBB5_5
        add eax, dword[rdi + 12]
        cmp edx, eax
        jge cmm_LBB5_5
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
        je cmm_LBB7_27
        test byte[_ZL12key_modifier], 12
        je cmm_LBB7_11
        cmp esi, 81
        je cmm_LBB7_38
        cmp esi, 72
        je cmm_LBB7_34
        cmp esi, 73
        je cmm_LBB7_37
        cmp esi, 75
        je cmm_LBB7_19
        cmp esi, 77
        je cmm_LBB7_20
        cmp esi, 79
        je cmm_LBB7_25
        cmp esi, 80
        je cmm_LBB7_33
        cmp esi, 71
        jne cmm_LBB7_10
        mov rdi, rbx
        call _ZN5llist7KeyHomeEv
        jmp cmm_LBB7_22
cmm_LBB7_27:
        cmp esi, 71
        je cmm_LBB7_35
        cmp esi, 72
        je cmm_LBB7_34
        cmp esi, 73
        je cmm_LBB7_37
        cmp esi, 79
        je cmm_LBB7_36
        cmp esi, 81
        je cmm_LBB7_38
        cmp esi, 80
        je cmm_LBB7_33
        jmp cmm_LBB7_10
cmm_LBB7_11:
        cmp esi, 71
        je cmm_LBB7_22
        cmp esi, 72
        je cmm_LBB7_34
        cmp esi, 73
        je cmm_LBB7_37
        cmp esi, 81
        je cmm_LBB7_38
        cmp esi, 77
        je cmm_LBB7_20
        cmp esi, 79
        je cmm_LBB7_26
        cmp esi, 80
        je cmm_LBB7_33
        cmp esi, 75
        jne cmm_LBB7_10
cmm_LBB7_19:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist7KeyLeftEv
cmm_LBB7_33:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist7KeyDownEv
cmm_LBB7_37:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist7KeyPgUpEv
cmm_LBB7_38:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist9KeyPgDownEv
cmm_LBB7_34:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist5KeyUpEv
cmm_LBB7_20:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist8KeyRightEv
cmm_LBB7_22:
        cmp dword[rbx + 40], 0
        je cmm_LBB7_10
        and dword[rbx + 40], 0
        push 1
        pop rax
        jmp cmm_LBB7_24
cmm_LBB7_10:
        xor eax, eax
cmm_LBB7_24:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB7_36:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist6KeyEndEv
cmm_LBB7_35:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist7KeyHomeEv
cmm_LBB7_25:
        mov rdi, rbx
        call _ZN5llist6KeyEndEv
cmm_LBB7_26:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5llist9KeyEndHorEv
        align 2, 0x90
_ZN5llist7KeyHomeEv:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 32]
        xor eax, eax
        or ecx, dword[rdi + 44]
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
        mov eax, dword[rdi + 32]
        je cmm_LBB14_4
        mov ecx, dword[rdi + 28]
        add ecx, eax
        cmp ecx, dword[rdi + 24]
        jge cmm_LBB14_2
        inc eax
        mov dword[rdi + 32], eax
        push 1
        pop rax
        ret
cmm_LBB14_4:
        mov edx, dword[rdi + 28]
        mov ecx, dword[rdi + 44]
        inc ecx
        mov esi, ecx
        sub esi, eax
        cmp esi, edx
        jge cmm_LBB14_6
        cmp ecx, dword[rdi + 24]
        jl cmm_LBB14_8
        jmp cmm_LBB14_2
cmm_LBB14_6:
        lea esi, [rdx + rax]
        cmp esi, dword[rdi + 24]
        jge cmm_LBB14_2
        inc eax
        mov dword[rdi + 32], eax
cmm_LBB14_8:
        mov dword[rdi + 44], ecx
        cmp ecx, eax
        setge sil
        add edx, eax
        cmp ecx, edx
        setl al
        test sil, al
        jne cmm_LBB14_10
        mov dword[rdi + 32], ecx
cmm_LBB14_10:
        push rbp
        mov rbp, rsp
        call _ZN5llist19CheckDoesValuesOkeyEv
        push 1
        pop rax
        pop rbp
        ret
cmm_LBB14_2:
        xor eax, eax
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
_Z11ReplaceFilemmj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, edx
        mov r14, rsi
        mov rdx, rdi
        xor ebx, ebx
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB21_4
        mov ecx, r15d
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB21_3
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov bl, 1
        test rax, rax
        jns cmm_LBB21_4
cmm_LBB21_3:
        xor ebx, ebx
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB21_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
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
        lea r14, [rdi + 72]
        mov rdi, rsi
        mov rsi, r14
        mov edx, 4096
        call load_bounded
        xor r12d, r12d
        cmp eax, -3
        je cmm_LBB23_34
        mov r15d, eax
        mov byte[rbx + 5846], 1
        cmp eax, 5
        jl cmm_LBB23_34
        lea rdx, [cmm_L_str]
        push 5
        pop r13
        mov rdi, r14
        mov esi, r13d
        call _Z6EqualsmiPKc
        test al, al
        je cmm_LBB23_34
        movsxd rcx, dword[rbx + 24]
        lea rdx, [rbx + 4169]
        lea rsi, [rbx + 4170]
        mov eax, r15d
        xor edi, edi
cmm_LBB23_4:
        movsxd r8, r13d
        cmp r13d, r15d
        jge cmm_LBB23_6
        cmp rdi, rcx
        jge cmm_LBB23_6
        xor r9d, r9d
        cmp byte[r14 + r8], 13
        sete r9b
        add r8d, r9d
        xor r12d, r12d
        cmp r8d, r15d
        je cmm_LBB23_34
        movsxd r10, r8d
        cmp byte[r14 + r10], 10
        jne cmm_LBB23_34
        lea r9, [r10 + 1]
        cmp r9d, r15d
        je cmm_LBB23_14
        lea r8, [r10 + 3]
        cmp r8d, r15d
        jg cmm_LBB23_34
        cmp byte[r10 + r14 + 2], 32
        jne cmm_LBB23_34
        movzx r9d, byte[r14 + r9]
        xor r12d, r12d
        mov r10d, 0
        cmp r9d, 45
        je cmm_LBB23_20
        cmp r9d, 43
        jne cmm_LBB23_34
        mov r10b, 1
cmm_LBB23_20:
        imul r9, rdi, 129
        mov byte[rdx + r9], r10b
        lea r10, [r14 + r8]
        xor r9d, r9d
cmm_LBB23_21:
        lea r11, [r8 + r9]
        cmp r11, rax
        jge cmm_LBB23_22
        movzx r11d, byte[r10 + r9]
        cmp r11d, 10
        je cmm_LBB23_28
        cmp r11d, 13
        je cmm_LBB23_28
        cmp r9, 126
        ja cmm_LBB23_34
        test r11b, r11b
        je cmm_LBB23_34
        mov byte[rsi + r9], r11b
        inc r9
        jmp cmm_LBB23_21
cmm_LBB23_28:
        lea r13d, [r8 + r9]
        jmp cmm_LBB23_29
cmm_LBB23_22:
        mov r13d, r15d
cmm_LBB23_29:
        mov byte[rsi + r9], 0
        inc rdi
        add rsi, 129
        jmp cmm_LBB23_4
cmm_LBB23_14:
        mov r8, rax
cmm_LBB23_6:
        mov rdx, 4294967296
        mov rcx, r8
        shl rcx, 32
cmm_LBB23_7:
        add rcx, rdx
        cmp r8, rax
        jge cmm_LBB23_33
        movzx esi, byte[r14 + r8]
        cmp esi, 13
        je cmm_LBB23_10
        cmp esi, 10
        jne cmm_LBB23_30
cmm_LBB23_10:
        inc r8
        jmp cmm_LBB23_7
cmm_LBB23_30:
        add r15d, -2
        xor r12d, r12d
        cmp r15d, r8d
        jne cmm_LBB23_34
        cmp sil, 45
        jne cmm_LBB23_34
        sar rcx, 32
        cmp byte[r14 + rcx], 32
        jne cmm_LBB23_34
cmm_LBB23_33:
        mov byte[rbx + 5846], 0
        push 1
        pop r12
cmm_LBB23_34:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN5NOTES7SaveTxtEv:
        cmp byte[rdi + 5846], 0
        jne cmm_LBB24_7
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r14, [rdi + 72]
        lea rdx, [cmm_L_str]
        xor r13d, r13d
        mov esi, 4097
        mov qword[rbp - 48], rdi
        mov rdi, r14
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rcx, qword[rbp - 48]
        lea rbx, [rcx + 4169]
        lea r15, [rcx + 4170]
        push 1
        pop r12
cmm_LBB24_2:
        movsxd rax, dword[rcx + 24]
        cmp r13, rax
        jge cmm_LBB24_6
        cmp byte[rbx], 0
        lea rdx, [cmm_L_str_1]
        je cmm_LBB24_5
        lea rdx, [cmm_L_str_2]
cmm_LBB24_5:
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
        add r15, rax
        add rbx, rax
        mov rcx, qword[rbp - 48]
        jmp cmm_LBB24_2
cmm_LBB24_6:
        mov r15, qword[rcx + 64]
        mov rbx, rcx
        mov rdi, r14
        call _ZL6strlenm
        mov rdi, r15
        mov rsi, r14
        mov edx, eax
        call _Z11ReplaceFilemmj
        xor al, 1
        mov byte[rbx + 5847], al
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB24_7:
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB25_11
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB25_2
cmm_LBB25_6:
        cmp rsi, rbx
        je cmm_LBB25_10
        cmp byte[rdi + rbx], 0
        je cmm_LBB25_2
        inc rbx
        jmp cmm_LBB25_6
cmm_LBB25_2:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB25_3:
        cmp rsi, r14
        je cmm_LBB25_10
        cmp byte[rdx + r14], 0
        je cmm_LBB25_9
        inc r14
        jmp cmm_LBB25_3
cmm_LBB25_9:
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB25_10:
        pop rbx
        pop r14
        pop rbp
cmm_LBB25_11:
        ret
_ZL6strlenm:
        test rdi, rdi
        je cmm_LBB26_4
        push rbp
        mov rbp, rsp
        push -1
        pop rax
cmm_LBB26_2:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB26_2
        pop rbp
        ret
cmm_LBB26_4:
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
cmm_LBB27_1:
        cmp r14d, dword[rbx + 28]
        jge cmm_LBB27_3
        mov edx, dword[rbx + 16]
        mov rdi, rbx
        mov esi, r14d
        call _ZN5NOTES8DrawLineEii
        inc r14d
        jmp cmm_LBB27_1
cmm_LBB27_3:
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
        mov r14, rdi
        mov eax, dword[rdi + 16]
        mov dword[rbp - 44], esi
        imul eax, esi
        mov ecx, dword[rdi + 4]
        lea r12d, [rax + rcx]
        add eax, ecx
        add eax, 5
        mov dword[rbp - 48], eax
        cmp esi, dword[rdi + 44]
        mov r15d, 16773289
        mov eax, 16777215
        cmovne r15d, eax
        mov edi, dword[rdi]
        lea ebx, [r13 - 1]
        push 22
        pop rdx
        mov esi, r12d
        mov ecx, ebx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov edi, dword[r14]
        mov edx, dword[r14 + 8]
        add edi, 22
        add edx, -22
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
        add edi, 21
        mov qword[rbp - 56], r12
        mov esi, r12d
        mov edx, ebx
        mov ecx, r13d
        mov r8d, 15976905
        call _ZL7DrawBariiiij
        mov edi, dword[r14]
        add edi, 16
        movsxd rbx, dword[rbp - 44]
        imul rax, rbx, 129
        lea r15, [r14 + rax]
        add r15, 4169
        movzx eax, byte[r15]
        imul rax, rax, 432
        lea r8, [_ZL8checkbox]
        add r8, rax
        push 12
        pop rcx
        mov esi, dword[rbp - 48]
        mov edx, ecx
        call _ZL8PutImageiiiim
        cmp ebx, dword[r14 + 44]
        jne cmm_LBB28_3
        cmp byte[delete_active], 0
        jne cmm_LBB28_3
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
        jmp cmm_LBB28_9
cmm_LBB28_3:
        lea rsi, [r15 + 1]
        xor eax, eax
        push 39
        pop r14
        mov r12, qword[rbp - 56]
cmm_LBB28_4:
        cmp rax, 39
        je cmm_LBB28_8
        cmp byte[rsi + rax], 0
        je cmm_LBB28_7
        inc rax
        jmp cmm_LBB28_4
cmm_LBB28_7:
        mov r14d, eax
cmm_LBB28_8:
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
cmm_LBB28_9:
        cmp byte[r15], 1
        jne cmm_LBB28_11
        add r12d, 11
        imul edx, r14d, 6
        push 31
        pop rdi
        push 1
        pop rcx
        mov esi, r12d
        mov r8d, 4473924
        call _ZL7DrawBariiiij
cmm_LBB28_11:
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
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB29_8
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
cmm_LBB29_2:
        cmp rsi, rcx
        jge cmm_LBB29_7
        mov r11, rax
cmm_LBB29_4:
        cmp r11, rdx
        jge cmm_LBB29_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB29_4
cmm_LBB29_5:
        inc rsi
        add rdi, r9
        jmp cmm_LBB29_2
cmm_LBB29_7:
        pop rbx
        pop rbp
cmm_LBB29_8:
        ret
_ZL8PutImageiiiim:
        test r8, r8
        je cmm_LBB30_10
        mov eax, edx
        neg eax
        cmp edi, eax
        setg al
        mov r9d, ecx
        neg r9d
        cmp esi, r9d
        setg r9b
        and r9b, al
        cmp r9b, 1
        jne cmm_LBB30_10
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov eax, dword[frame_w]
        mov r9d, eax
        sub r9d, edi
        setg r11b
        mov r10d, dword[frame_h]
        sub r10d, esi
        setg bl
        and bl, r11b
        cmp bl, 1
        jne cmm_LBB30_9
        cmp edx, r9d
        cmovl r9d, edx
        lea edx, [rdx + 2*rdx]
        cmp ecx, r10d
        cmovl r10d, ecx
        mov ecx, esi
        neg ecx
        mov r11d, esi
        sar r11d, 31
        and r11d, ecx
        mov ecx, edi
        neg ecx
        mov ebx, edi
        sar ebx, 31
        and ebx, ecx
        movsxd rcx, ebx
        movsxd r11, r11d
        xor ebx, ebx
        test edi, edi
        cmovle edi, ebx
        test esi, esi
        cmovg ebx, esi
        imul ebx, eax
        add ebx, edi
        lea rsi, [rcx + 2*rcx]
        add rsi, 2
        add r8, rsi
        lea rsi, [frame]
cmm_LBB30_4:
        cmp r11, r10
        jge cmm_LBB30_9
        mov rdi, r11
        imul rdi, rdx
        add rdi, r8
        mov r14d, ebx
        mov r15, rcx
cmm_LBB30_6:
        cmp r15, r9
        jge cmm_LBB30_7
        movzx r12d, word[rdi - 2]
        movzx r13d, byte[rdi]
        shl r13d, 16
        or r13d, r12d
        mov r12d, r14d
        mov dword[rsi + 4*r12], r13d
        inc r15
        inc r14d
        add rdi, 3
        jmp cmm_LBB30_6
cmm_LBB30_7:
        inc r11
        add ebx, eax
        jmp cmm_LBB30_4
cmm_LBB30_9:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB30_10:
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 56], ecx
        test r8, r8
        setne cl
        mov dword[rbp - 52], esi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB31_12
        mov r13d, edx
        and r13d, 15
        inc r13d
        and edx, 16
        mov esi, edx
        shr esi, 3
        add esi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        mov qword[rbp - 72], rdx
        lea rcx, [cmm_font6]
        lea rdx, [cmm_font8]
        cmove rdx, rcx
        mov qword[rbp - 80], rdx
        mov dword[rbp - 60], esi
        imul esi, r13d
        mov dword[rbp - 48], esi
cmm_LBB31_2:
        movzx edx, byte[r8]
        test rdx, rdx
        je cmm_LBB31_12
        cmp dword[rbp - 44], eax
        jge cmm_LBB31_12
        mov rcx, rdx
        imul rcx, qword[rbp - 72]
        add rcx, qword[rbp - 80]
        mov qword[rbp - 88], rcx
        xor ecx, ecx
        mov qword[rbp - 96], r8
cmm_LBB31_5:
        cmp rcx, qword[rbp - 72]
        je cmm_LBB31_13
        mov rax, qword[rbp - 88]
        movzx r14d, byte[rax + rcx]
        mov ebx, r13d
        mov qword[rbp - 104], rcx
        imul ebx, ecx
        add ebx, dword[rbp - 52]
        xor r15d, r15d
        mov r12d, dword[rbp - 44]
cmm_LBB31_7:
        cmp dword[rbp - 60], r15d
        je cmm_LBB31_8
        bt r14d, r15d
        jae cmm_LBB31_11
        mov edi, r12d
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 56]
        call _ZL7DrawBariiiij
cmm_LBB31_11:
        inc r15d
        add r12d, r13d
        jmp cmm_LBB31_7
cmm_LBB31_8:
        mov rcx, qword[rbp - 104]
        inc rcx
        mov r8, qword[rbp - 96]
        jmp cmm_LBB31_5
cmm_LBB31_13:
        inc r8
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB31_2
cmm_LBB31_12:
        add rsp, 72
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
        je cmm_LBB32_6
        movsxd rcx, edi
        movsxd rdx, esi
        xor esi, esi
        lea rdi, [settings]
cmm_LBB32_2:
        cmp rcx, rdx
        jge cmm_LBB32_5
        movzx r8d, byte[rcx + rdi]
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB32_6
        inc rcx
        imul r9d, esi, 10
        cmp esi, 3277
        lea esi, [r9 + r8 - 48]
        jl cmm_LBB32_2
        jmp cmm_LBB32_6
cmm_LBB32_5:
        cmp esi, 32768
        cmovl eax, esi
cmm_LBB32_6:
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
        jl cmm_LBB33_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call _Z15WriteCoordinateii
        mov edi, eax
cmm_LBB33_2:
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
        je cmm_LBB34_1
        movsxd rax, edi
        lea rcx, [updated]
        cmp byte[rax + rcx - 1], 10
        je cmm_LBB34_4
        inc edi
        mov byte[rax + rcx], 10
        jmp cmm_LBB34_4
cmm_LBB34_1:
        xor edi, edi
cmm_LBB34_4:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test esi, esi
        je cmm_LBB34_6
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
        lea rdx, [cmm_L_str_3]
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea edi, [rbx + 8]
cmm_LBB34_6:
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
        lea rdx, [cmm_L_str_4]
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
        lea rdx, [cmm_L_str_5]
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
        mov dword[rbp - 52], edi
        lea rdi, [cmm_L_str_6]
        lea r15, [settings]
        mov rsi, r15
        mov edx, 8192
        call load_bounded
        test eax, eax
        sets dl
        cmp eax, -3
        setne cl
        test dl, cl
        jne cmm_LBB35_36
        mov dword[rbp - 48], eax
        movsxd rbx, eax
        mov qword[rbp - 64], 0
        mov dword[rbp - 44], 0
        xor edi, edi
        mov qword[rbp - 96], 0
        mov qword[rbp - 112], rbx
cmm_LBB35_2:
        mov eax, dword[Form+8]
        mov dword[rbp - 68], eax
        mov eax, dword[Form+4]
        mov dword[rbp - 72], eax
cmm_LBB35_3:
        mov esi, dword[rbp - 48]
        mov r8d, dword[rbp - 44]
cmm_LBB35_4:
        cmp r8d, esi
        jge cmm_LBB35_31
        mov r12d, r8d
        movsxd r13, r8d
        mov eax, r8d
        neg eax
        mov rcx, r13
cmm_LBB35_6:
        cmp rbx, rcx
        je cmm_LBB35_7
        movzx edx, byte[rcx + r15]
        cmp edx, 10
        je cmm_LBB35_11
        cmp edx, 13
        je cmm_LBB35_11
        inc rcx
        dec eax
        jmp cmm_LBB35_6
cmm_LBB35_11:
        mov r9d, eax
        neg r9d
        xor ecx, ecx
        cmp dl, 13
        sete cl
        mov r8d, ecx
        sub r8d, eax
        cmp r8d, esi
        jge cmm_LBB35_13
        movsxd rdx, r8d
        xor r8d, r8d
        cmp byte[rdx + r15], 10
        sete r8b
        add r8d, ecx
        sub r8d, eax
        jmp cmm_LBB35_13
cmm_LBB35_7:
        mov r9d, esi
        mov r8d, esi
cmm_LBB35_13:
        cmp byte[r13 + r15], 91
        jne cmm_LBB35_15
        lea rdi, [r15 + r13]
        mov esi, r9d
        sub esi, r12d
        lea rdx, [cmm_L_str_7]
        mov r14d, r8d
        mov ebx, r9d
        call _Z6EqualsmiPKc
        mov r9d, ebx
        mov rbx, qword[rbp - 112]
        mov r8d, r14d
        mov esi, dword[rbp - 48]
        mov edi, eax
cmm_LBB35_15:
        movsxd rax, r9d
        xor r14d, r14d
        mov qword[rbp - 104], r12
cmm_LBB35_16:
        lea rcx, [r14 + r13]
        cmp rcx, rax
        jge cmm_LBB35_17
        cmp byte[r15 + rcx], 61
        je cmm_LBB35_23
        inc r14
        jmp cmm_LBB35_16
cmm_LBB35_17:
        mov r12d, edi
        xor r12b, 1
        jmp cmm_LBB35_18
cmm_LBB35_23:
        mov r12b, 1
        test dil, 1
        je cmm_LBB35_18
        mov dword[rbp - 76], r9d
        mov dword[rbp - 44], r8d
        mov qword[rbp - 88], rdi
        lea rdi, [r15 + r13]
        mov r12, rdi
        mov esi, r14d
        lea rdx, [cmm_L_str_8]
        call _Z6EqualsmiPKc
        test al, al
        je cmm_LBB35_27
        mov dil, 1
        cmp dword[rbp - 52], 0
        mov esi, dword[rbp - 48]
        mov r8d, dword[rbp - 44]
        jne cmm_LBB35_4
        jmp cmm_LBB35_26
cmm_LBB35_27:
        mov rdi, r12
        mov esi, r14d
        lea rdx, [cmm_L_str_9]
        call _Z6EqualsmiPKc
        test al, al
        je cmm_LBB35_28
        mov dil, 1
        cmp dword[rbp - 52], 0
        mov esi, dword[rbp - 48]
        mov r8d, dword[rbp - 44]
        jne cmm_LBB35_4
        jmp cmm_LBB35_30
cmm_LBB35_28:
        xor r12d, r12d
        mov esi, dword[rbp - 48]
        mov rdi, qword[rbp - 88]
        mov r8d, dword[rbp - 44]
cmm_LBB35_18:
        cmp dword[rbp - 52], 0
        je cmm_LBB35_4
        jmp cmm_LBB35_19
cmm_LBB35_26:
        mov rax, qword[rbp - 104]
        lea edi, [rax + r14]
        inc edi
        mov esi, dword[rbp - 76]
        mov edx, dword[rbp - 72]
        call _Z14ReadCoordinateiii
        mov dword[rbp - 72], eax
        mov dword[Form+4], eax
        mov dil, 1
        jmp cmm_LBB35_3
cmm_LBB35_30:
        mov rax, qword[rbp - 104]
        lea edi, [rax + r14]
        inc edi
        mov esi, dword[rbp - 76]
        mov edx, dword[rbp - 68]
        call _Z14ReadCoordinateiii
        mov dword[rbp - 68], eax
        mov dword[Form+8], eax
        mov dil, 1
        jmp cmm_LBB35_3
cmm_LBB35_19:
        mov qword[rbp - 88], rdi
        movsxd rdi, dword[rbp - 64]
        lea rax, [updated]
        add rdi, rax
        add r13, r15
        mov dword[rbp - 44], r8d
        mov r14d, r8d
        sub r14d, dword[rbp - 104]
        mov rsi, r13
        mov edx, r14d
        call _ZL6memmovmmj
        mov rdi, qword[rbp - 88]
        mov rax, qword[rbp - 64]
        add eax, r14d
        mov qword[rbp - 64], rax
        or r12b, byte[rbp - 96]
        test r12b, 1
        jne cmm_LBB35_2
        mov rdi, qword[rbp - 64]
        xor esi, esi
        call _Z13WritePositionii
        mov rdi, qword[rbp - 88]
        mov qword[rbp - 64], rax
        mov al, 1
        mov qword[rbp - 96], rax
        jmp cmm_LBB35_2
cmm_LBB35_31:
        cmp dword[rbp - 52], 0
        je cmm_LBB35_36
        test byte[rbp - 96], 1
        je cmm_LBB35_34
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB35_35
cmm_LBB35_36:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB35_34:
        push 1
        pop rsi
        mov rdi, qword[rbp - 64]
        call _Z13WritePositionii
        mov edx, eax
cmm_LBB35_35:
        lea rdi, [cmm_L_str_6]
        lea rsi, [updated]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11ReplaceFilemmj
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
        js cmm_LBB38_5
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp edi, dword[notes+24]
        jge cmm_LBB38_4
        mov dword[notes+44], ebx
        lea rax, [notes]
        mov byte[delete_active], 0
        mov ecx, ebx
        imul rcx, rcx, 129
        lea rdi, [rcx + rax]
        add rdi, 4170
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
        jbe cmm_LBB38_4
        mov dword[notebox+64], eax
cmm_LBB38_4:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB38_5:
        ret
_Z22EventDeleteCurrentNodev:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rdi, dword[notes+44]
        lea rbx, [notes]
        imul rax, rdi, 129
        and word[rax + rbx + 4169], 0
        call _Z17EventActivateLinei
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN5NOTES7SaveTxtEv
_Z18EventCheckBoxClicki:
        push rbp
        mov rbp, rsp
        cmp byte[notes+5846], 0
        je cmm_LBB40_2
        pop rbp
        ret
cmm_LBB40_2:
        movsxd rax, edi
        imul rax, rax, 129
        lea rdi, [notes]
        xor byte[rax + rdi + 4169], 1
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
        lea r8, [cmm_L_str_10]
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
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        mov r8d, 13199410
        call _ZL7DrawBariiiij
        add r14d, 5
        add ebx, 4
        lea r8, [cmm_L_str_11]
        mov edi, r14d
        mov esi, ebx
        mov edx, 128
        mov ecx, 16777215
        pop rbx
        pop r14
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z15EventListRedrawv:
        push rbp
        mov rbp, rsp
        lea rdi, [notes]
        call _ZN5NOTES8DrawListEv
        cmp byte[delete_active], 1
        jne cmm_LBB43_2
        call _Z21EventDrawDeleteButtonv
cmm_LBB43_2:
        pop rbp
        jmp cmm_present
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 270
        mov ecx, 320
        mov r8d, 12303291
        call _ZL7DrawBariiiij
        push 1
        pop rbx
        push 22
        pop rcx
        mov edi, ebx
        mov esi, ebx
        mov edx, 268
        mov r8d, 14715998
        call _ZL7DrawBariiiij
        lea rax, [cmm_L_str_13]
        cmp byte[notes+5847], 0
        lea rcx, [cmm_L_str_14]
        cmovne rcx, rax
        lea r8, [cmm_L_str_12]
        cmp byte[notes+5846], 0
        cmove r8, rcx
        push 8
        pop rdi
        mov esi, edi
        mov edx, 128
        mov ecx, 16777215
        call _ZL9WriteTextiiijPKc
        push 4
        pop rsi
        push 16
        pop rcx
        mov edi, 247
        mov edx, ecx
        call _Z15DrawCloseButtonjjjj
        lea r8, [_ZL4edge]
        push 24
        pop r14
        push 6
        pop r15
        mov edi, ebx
        mov esi, r14d
        mov edx, 292
        mov ecx, r15d
        call _ZL8PutImageiiiim
        mov edi, 269
        mov esi, r14d
        mov edx, ebx
        mov ecx, r15d
        mov r8d, 12303291
        call _ZL7DrawBariiiij
        add rsp, 8
        pop rbx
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
        mov esi, eax
        shr esi, 8
        test cx, 768
        sete dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB45_5
        test cl, 1
        jne cmm_LBB45_3
        and eax, -257
        mov dword[notebox+56], eax
        mov bl, 1
        jmp cmm_LBB45_27
cmm_LBB45_5:
        test cx, 768
        sete al
        mov esi, ecx
        shr esi, 8
        and esi, 1
        cmp edx, 22
        setb bl
        lea edi, [r15 - 247]
        cmp edi, 16
        setb dil
        and bl, sil
        and bl, dil
        or al, bl
        je cmm_LBB45_7
        xor bl, 1
        jmp cmm_LBB45_27
cmm_LBB45_3:
        mov bl, 1
        cmp r14d, r15d
        je cmm_LBB45_27
        call _ZL14edit_box_mousem
        call _Z15EventListRedrawv
        jmp cmm_LBB45_27
cmm_LBB45_7:
        mov esi, dword[notes+4]
        mov bl, 1
        mov eax, edx
        sub eax, esi
        jl cmm_LBB45_27
        add esi, dword[notes+12]
        cmp edx, esi
        jge cmm_LBB45_27
        cdq
        idiv dword[notes+16]
        mov r14d, eax
        mov dl, byte[notes+5846]
        xor dl, 1
        mov al, byte[delete_active]
        and dl, al
        cmp dl, 1
        jne cmm_LBB45_14
        bt ecx, 8
        jae cmm_LBB45_14
        cmp r14d, dword[notes+44]
        jne cmm_LBB45_14
        cmp r15d, 218
        jl cmm_LBB45_14
        call _Z22EventDeleteCurrentNodev
        jmp cmm_LBB45_26
cmm_LBB45_14:
        bt ecx, 9
        jb cmm_LBB45_15
        lea ecx, [r15 - 17]
        cmp ecx, 11
        ja cmm_LBB45_19
        mov edi, r14d
        call _Z17EventActivateLinei
        mov edi, r14d
        call _Z18EventCheckBoxClicki
        jmp cmm_LBB45_26
cmm_LBB45_15:
        mov edi, r14d
        call _Z17EventActivateLinei
        cmp byte[notes+5846], 0
        jne cmm_LBB45_26
        mov byte[delete_active], 1
        jmp cmm_LBB45_26
cmm_LBB45_19:
        cmp r14d, dword[notes+44]
        setne cl
        or cl, al
        test cl, 1
        je cmm_LBB45_21
        mov edi, r14d
        call _Z17EventActivateLinei
        and dword[notebox+64], 0
cmm_LBB45_21:
        mov eax, dword[notebox+8]
        mov dword[_ZL5mouse.1], eax
        mov eax, dword[notebox+4]
        cmp r15d, eax
        jge cmm_LBB45_23
        mov dword[_ZL5mouse.0], eax
cmm_LBB45_23:
        add eax, dword[notebox]
        cmp r15d, eax
        jle cmm_LBB45_25
        mov dword[_ZL5mouse.0], eax
cmm_LBB45_25:
        call _ZL14edit_box_mousem
cmm_LBB45_26:
        call _Z11draw_windowv
cmm_LBB45_27:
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
        lea rdi, [rbp - 144]
        xor ebx, ebx
        mov esi, 128
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        call _ZL12edit_box_keym
        mov rax, qword[notebox+40]
cmm_LBB47_1:
        cmp ebx, 128
        je cmm_LBB47_6
        mov cl, byte[rax + rbx]
        mov dl, byte[rbp + rbx - 144]
        cmp dl, cl
        jne cmm_LBB47_4
        inc rbx
        test dl, dl
        jne cmm_LBB47_1
cmm_LBB47_4:
        cmp dl, cl
        je cmm_LBB47_6
        lea rdi, [notes]
        call _ZN5NOTES7SaveTxtEv
cmm_LBB47_6:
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
        mov ebx, r15d
        shr ebx, 16
        shr r15d, 8
        mov r14d, r15d
        and r14d, 255
        je cmm_LBB48_1
        xor r12d, r12d
        xor edi, edi
        mov esi, ebx
        call _ZL17cmm_key_characterhh
        cmp al, r15b
        cmove r14d, r12d
        jmp cmm_LBB48_3
cmm_LBB48_1:
        xor r14d, r14d
cmm_LBB48_3:
        call _ZL11edit_canvasm
        mov rax, qword[_ZL7cmm_key]
        shr rax, 40
        mov ecx, eax
        and ecx, 12
        cmp ecx, 4
        setne cl
        mov rdx, qword[notebox+40]
        test rdx, rdx
        sete sil
        or sil, cl
        jne cmm_LBB48_35
        mov ecx, dword[notebox+56]
        mov esi, ecx
        and esi, 2050
        cmp esi, 2
        jne cmm_LBB48_35
        lea esi, [rbx - 45]
        cmp esi, 1
        ja cmm_LBB48_14
        test cl, 4
        je cmm_LBB48_34
        mov eax, dword[notebox+64]
        movzx ecx, word[notebox+76]
        cmp eax, ecx
        je cmm_LBB48_34
        mov esi, dword[notebox+60]
        cmp esi, ecx
        jb cmm_LBB48_34
        cmp eax, esi
        ja cmm_LBB48_34
        cmp esi, dword[notebox+32]
        ja cmm_LBB48_34
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        call cmm_call
        cmp ebx, 45
        jne cmm_LBB48_34
        test rax, rax
        jne cmm_LBB48_34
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
cmm_LBB48_14:
        cmp ebx, 47
        jne cmm_LBB48_35
        lea rdi, [rbp - 56]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB48_34
        mov r12, rax
        sub r12d, 1
        jb cmm_LBB48_34
        mov rcx, qword[rbp - 56]
        lea r8, [rbp - 48]
        mov edi, r12d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r15, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB48_34
        cmp r15, 196605
        ja cmm_LBB48_34
        cmp dword[rbp - 48], 0
        jne cmm_LBB48_34
        lea rdi, [r15 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB48_34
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
        jne cmm_LBB48_33
        lea eax, [r15 + 12]
        mov dword[rbx], eax
        mov eax, dword[rbp - 48]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        xor ecx, 3
        test eax, eax
        cmove ecx, eax
        mov dword[rbx + 4], ecx
        jne cmm_LBB48_24
        mov eax, dword[rbp - 44]
        mov dword[rbx + 8], eax
cmm_LBB48_24:
        mov byte[rbx + r15 + 12], 0
        mov ecx, dword[rbx]
        mov eax, ecx
        add eax, -12
        je cmm_LBB48_25
        add ecx, -13
        cmp byte[r14 + rcx], 0
        cmove eax, ecx
        jmp cmm_LBB48_27
cmm_LBB48_35:
        movzx r8d, al
        mov rax, qword[_ZL7cmm_box+32]
        lea rdi, [notebox]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov edx, r14d
        mov ecx, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rax
cmm_LBB48_25:
        xor eax, eax
cmm_LBB48_27:
        mov r15d, eax
        test eax, eax
        je cmm_LBB48_31
        mov r13d, dword[rbx + 8]
        cmp r13d, 1
        je cmm_LBB48_31
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB48_33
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
cmm_LBB48_31:
        test r15, r15
        jle cmm_LBB48_33
        lea rdi, [notebox]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdx, r14
        mov ecx, r15d
        call qword[_ZL7cmm_box+24]
cmm_LBB48_33:
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
cmm_LBB48_34:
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
        js cmm_LBB49_11
        mov byte[delete_active], 0
        lea ecx, [r14 - 71]
        cmp ecx, 12
        ja cmm_LBB49_4
        add al, -32
        cmp al, 94
        ja cmm_LBB49_4
        mov dword[_ZL11key_editbox], r12d
        xor r14d, r14d
cmm_LBB49_4:
        cmp r14d, 57
        jne cmm_LBB49_7
        mov eax, r15d
        and eax, 12
        je cmm_LBB49_7
        mov edi, dword[notes+44]
        call _Z18EventCheckBoxClicki
        jmp cmm_LBB49_10
cmm_LBB49_7:
        lea eax, [r14 - 71]
        cmp eax, 9
        ja cmm_LBB49_16
        mov ecx, 337
        bt ecx, eax
        jae cmm_LBB49_12
cmm_LBB49_9:
        call _ZL12edit_box_keym
        jmp cmm_LBB49_10
cmm_LBB49_12:
        cmp eax, 1
        je cmm_LBB49_22
        cmp eax, 9
        jne cmm_LBB49_16
        mov edi, dword[notes+44]
        inc edi
        jmp cmm_LBB49_15
cmm_LBB49_16:
        cmp r14d, 1
        jne cmm_LBB49_18
        xor ebx, ebx
        jmp cmm_LBB49_11
cmm_LBB49_18:
        cmp byte[notes+5846], 0
        je cmm_LBB49_23
        test r15b, 12
        je cmm_LBB49_10
        cmp r14b, 46
        je cmm_LBB49_9
        movzx eax, r14b
        cmp eax, 30
        je cmm_LBB49_9
        jmp cmm_LBB49_10
cmm_LBB49_22:
        mov edi, dword[notes+44]
        dec edi
cmm_LBB49_15:
        call _Z17EventActivateLinei
cmm_LBB49_10:
        call _Z11draw_windowv
cmm_LBB49_11:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB49_23:
        call _Z8EditLinev
        jmp cmm_LBB49_10
_Z15EventDragWindowv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB50_4
        mov rcx, rax
        shr rcx, 16
        cmp ecx, 24
        jl cmm_LBB50_4
        movzx eax, ax
        add ecx, -24
        cmp dword[Form+4], eax
        jne cmm_LBB50_5
        cmp dword[Form+8], ecx
        jne cmm_LBB50_5
cmm_LBB50_4:
        pop rbp
        ret
cmm_LBB50_5:
        mov dword[Form+4], eax
        mov dword[Form+8], ecx
        pop rbp
        jmp _Z15SaveIniSettingsv
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test rdi, rdi
        je cmm_LBB51_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB51_2:
        cmp eax, 4095
        je cmm_LBB51_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB51_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB51_2
cmm_LBB51_3:
        mov eax, 4095
cmm_LBB51_4:
        mov byte[rax + rcx], 0
cmm_LBB51_5:
        cmp byte[_ZL5param], 0
        lea rax, [_ZL5param]
        lea rsi, [cmm_L_str_15]
        cmovne rsi, rax
        lea rdi, [notes]
        call _ZN5NOTES7OpenTxtEm
        call _Z15LoadIniSettingsv
        cmp dword[cmm_frame_pixels], 86399
        jbe cmm_LBB51_6
        mov ebx, dword[Form+4]
        mov r14d, dword[Form+8]
        cmp dword[frame_w], 270
        jne cmm_LBB51_13
        cmp dword[frame_h], 320
        jne cmm_LBB51_13
        cmp dword[_ZL8cmm_left], ebx
        jne cmm_LBB51_13
        cmp dword[_ZL7cmm_top], r14d
        je cmm_LBB51_15
cmm_LBB51_13:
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
        js cmm_LBB51_6
        mov dword[_ZL8cmm_left], ebx
        mov dword[_ZL7cmm_top], r14d
        mov dword[frame_w], 270
        mov dword[frame_h], 320
cmm_LBB51_15:
        lea rdx, [cmm_L_str_14]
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
cmm_LBB51_16:
        mov r12d, dword[notebox+56]
        shr r12d, 8
        and r12d, 1
        mov rdx, r15
        cmovne rdx, r14
        mov esi, r12d
        shl esi, 26
        or rsi, 7
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r12d, r12d
        mov r12, rax
        cmovne r12, r14
        test rax, rax
        cmovne r12, rax
        call _Z15EventDragWindowv
        test r12d, 67108870
        je cmm_LBB51_18
        call _Z10EventMousev
        test al, al
        je cmm_LBB51_20
cmm_LBB51_18:
        test r12b, 1
        je cmm_LBB51_16
        call _Z8EventKeyv
        test al, al
        jne cmm_LBB51_16
cmm_LBB51_20:
        cmp byte[notes+5847], 1
        jne cmm_LBB51_21
        lea rdi, [notes]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZN5NOTES7SaveTxtEv
cmm_LBB51_21:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB51_6:
        call _ZL11ExitProcessv
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB52_10
        lea rdx, [cmm_L_str_16]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB52_12
        mov rbx, rax
        lea rcx, [cmm_L_str_17]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB52_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_18]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB52_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_19]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB52_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_20]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB52_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_21]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB52_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_22]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB52_11
        lea rsi, [cmm_L_str_23]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB52_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB52_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB52_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB52_12:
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
        jle cmm_LBB54_2
        mov qword[rbx], rax
cmm_LBB54_2:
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
        je cmm_LBB55_1
cmm_LBB55_22:
        pop rbp
        ret
cmm_LBB55_1:
        cmp sil, 71
        je cmm_LBB55_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB55_13
        cmp eax, 73
        je cmm_LBB55_17
        cmp eax, 75
        je cmm_LBB55_5
        cmp eax, 83
        je cmm_LBB55_19
        cmp eax, 79
        je cmm_LBB55_16
        cmp eax, 80
        je cmm_LBB55_14
        cmp eax, 81
        je cmm_LBB55_18
        cmp eax, 82
        je cmm_LBB55_20
        cmp eax, 77
        jne cmm_LBB55_21
        mov al, -77
        jmp cmm_LBB55_22
cmm_LBB55_14:
        mov al, -79
        jmp cmm_LBB55_22
cmm_LBB55_13:
        mov al, -78
        jmp cmm_LBB55_22
cmm_LBB55_20:
        mov al, -71
        jmp cmm_LBB55_22
cmm_LBB55_18:
        mov al, -73
        jmp cmm_LBB55_22
cmm_LBB55_5:
        mov al, -80
        jmp cmm_LBB55_22
cmm_LBB55_21:
        xor eax, eax
        jmp cmm_LBB55_22
cmm_LBB55_16:
        mov al, -75
        jmp cmm_LBB55_22
cmm_LBB55_19:
        mov al, -74
        jmp cmm_LBB55_22
cmm_LBB55_15:
        mov al, -76
        jmp cmm_LBB55_22
cmm_LBB55_17:
        mov al, -72
        jmp cmm_LBB55_22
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
cmm_LBB56_1:
        cmp rcx, rdi
        jae cmm_LBB56_4
        cmp ebx, 22
        je cmm_LBB56_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB56_1
cmm_LBB56_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB56_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB56_11
cmm_LBB56_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB56_7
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
        js cmm_LBB56_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB56_10
cmm_LBB56_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB56_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB56_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB56_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB56_11
cmm_L_str:
        db 110,111,116,101,115,0
cmm_L_str_1:
        db 10,45,32,0
cmm_L_str_2:
        db 10,43,32,0
        align 16
_ZL8checkbox:
        db 193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,225,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,193,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,245,234,234,234,234,234,234,245,245,245,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,234,234,234,234,234,234,245,245,245,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,172,172,172,0,0,0,234,234,234,234,234,234,245,245,245,225,225,225,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,172,172,172,0,0,0,91,91,91,234,234,234,234,234,234,245,245,245,0,0,0,172,172,172,255,255,255,255,255,255,255,255,255,172,172,172,0,0,0,91,91,91,225,225,225,234,234,234,234,234,234,245,245,245,91,91,91,0,0,0,172,172,172,255,255,255,172,172,172,0,0,0,91,91,91,225,225,225,255,255,255,234,234,234,234,234,234,245,245,245,225,225,225,91,91,91,0,0,0,172,172,172,0,0,0,91,91,91,225,225,225,255,255,255,255,255,255,234,234,234,234,234,234,245,245,245,255,255,255,225,225,225,91,91,91,0,0,0,91,91,91,225,225,225,255,255,255,255,255,255,255,255,255,234,234,234,234,234,234,245,245,245,255,255,255,255,255,255,225,225,225,91,91,91,225,225,225,255,255,255,255,255,255,255,255,255,255,255,255,234,234,234,234,234,234,245,245,245,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234,234
cmm_L_str_3:
        db 91,78,111,116,101,115,93,10,0
cmm_L_str_4:
        db 87,105,110,88,61,0
cmm_L_str_5:
        db 87,105,110,89,61,0
cmm_L_str_6:
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,46,73,78,73,0
cmm_L_str_7:
        db 91,78,111,116,101,115,93,0
cmm_L_str_8:
        db 87,105,110,88,0
cmm_L_str_9:
        db 87,105,110,89,0
cmm_L_str_10:
        db 68,101,108,101,116,101,0
cmm_L_str_11:
        db 120,0
cmm_L_str_12:
        db 73,110,118,97,108,105,100,32,110,111,116,101,115,32,102,105,108,101,0
cmm_L_str_13:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,110,111,116,101,115,0
cmm_L_str_14:
        db 78,111,116,101,115,32,97,110,100,32,114,101,109,105,110,100,101,114,115,0
        align 16
_ZL4edge:
        db 255,255,255,255,255,255,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,227,227,227,219,219,219,211,211,211,203,203,203,196,196,196,189,189,189,189,189,189,196,196,196,227,227,227,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,211,211,211,196,196,196,189,189,189,196,196,196,189,189,189,235,235,235,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,244,244,244,235,235,235,235,235,235,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,227,227,227,196,196,196,196,196,196,227,227,227,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,219,219,219,196,196,196,196,196,196,211,211,211,235,235,235,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,235,235,235,219,219,219,211,211,211,211,211,211,219,219,219,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,227,227,227,227,227,227,244,244,244,255,255,255,255,255,255,254,254,254,189,189,189,211,211,211,203,203,203,189,189,189,219,219,219,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,235,235,235,235,235,235,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,244,244,244,255,255,255,219,219,219,189,189,189,219,219,219,255,255,255,255,255,255,244,244,244,227,227,227,219,219,219,211,211,211,219,219,219,227,227,227,244,244,244,254,254,254,235,235,235,219,219,219,211,211,211,235,235,235,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,227,227,227,219,219,219,203,203,203,189,189,189,203,203,203,227,227,227,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,235,235,235,227,227,227,211,211,211,203,203,203,189,189,189,196,196,196,203,203,203,219,219,219,227,227,227,235,235,235,235,235,235,244,244,244,244,244,244,235,235,235,211,211,211,203,203,203,227,227,227,235,235,235,244,244,244,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,219,219,219,196,196,196,203,203,203,219,219,219,235,235,235,244,244,244,244,244,244,227,227,227,211,211,211,255,255,255,244,244,244,219,219,219,211,211,211,211,211,211,219,219,219,227,227,227,235,235,235,244,244,244,250,250,250,255,255,255,255,255,255,255,255,255,227,227,227,203,203,203,219,219,219,235,235,235,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,235,235,235,219,219,219,196,196,196,189,189,189,196,196,196,203,203,203,203,203,203,196,196,196,189,189,189,203,203,203,211,211,211,227,227,227,244,244,244,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,235,235,235,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,227,227,227,211,211,211,196,196,196,189,189,189,189,189,189,211,211,211,227,227,227,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,219,219,219,189,189,189,196,196,196,219,219,219,255,255,255,255,255,255,219,219,219,196,196,196,235,235,235,235,235,235,211,211,211,189,189,189,227,227,227,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,250,250,250,219,219,219,189,189,189,211,211,211,235,235,235,244,244,244,227,227,227,196,196,196,203,203,203,235,235,235,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,235,235,235,203,203,203,196,196,196,189,189,189,219,219,219,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,235,235,235,219,219,219,203,203,203,189,189,189,203,203,203,211,211,211,219,219,219,227,227,227,211,211,211,189,189,189,211,211,211,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,227,227,227,189,189,189,211,211,211,211,211,211,196,196,196,211,211,211,235,235,235,227,227,227,203,203,203,244,244,244,244,244,244,244,244,244,211,211,211,189,189,189,219,219,219,244,244,244,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,235,235,235,203,203,203,203,203,203,203,203,203,189,189,189,227,227,227,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,244,244,244,244,244,244,235,235,235,227,227,227,211,211,211,203,203,203,196,196,196,189,189,189,196,196,196,219,219,219,211,211,211,244,244,244,196,196,196,203,203,203,189,189,189,196,196,196,203,203,203,219,219,219,227,227,227,219,219,219,203,203,203,196,196,196,189,189,189,203,203,203,219,219,219,227,227,227,203,203,203,189,189,189,219,219,219,244,244,244,255,255,255,244,244,244,227,227,227,211,211,211,196,196,196,196,196,196,203,203,203,219,219,219,235,235,235,244,244,244,227,227,227,211,211,211,189,189,189,211,211,211,227,227,227,244,244,244,227,227,227,227,227,227,219,219,219,211,211,211,203,203,203,196,196,196,189,189,189,203,203,203,211,211,211,219,219,219,235,235,235,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,235,235,235,211,211,211,203,203,203,196,196,196,189,189,189,189,189,189,203,203,203,203,203,203,211,211,211,219,219,219,227,227,227,235,235,235,244,244,244,244,244,244,235,235,235,219,219,219,203,203,203,196,196,196,211,211,211,235,235,235,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,203,203,203,203,203,203,196,196,196,219,219,219,227,227,227,219,219,219,211,211,211,211,211,211,203,203,203,196,196,196,189,189,189,189,189,189,189,189,189,189,189,189,211,211,211,235,235,235,219,219,219,203,203,203,189,189,189,196,196,196,211,211,211,203,203,203,196,196,196,189,189,189,203,203,203,219,219,219,235,235,235,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,235,235,235,227,227,227,211,211,211,203,203,203,196,196,196,189,189,189,203,203,203,235,235,235,219,219,219,189,189,189,196,196,196,203,203,203,189,189,189,203,203,203,227,227,227,235,235,235,227,227,227,211,211,211,203,203,203,189,189,189,203,203,203,211,211,211,227,227,227,235,235,235,244,244,244,244,244,244,227,227,227,211,211,211,196,196,196,196,196,196,211,211,211,227,227,227,219,219,219,211,211,211,203,203,203,196,196,196,189,189,189,219,219,219,244,244,244,244,244,244,203,203,203,203,203,203,219,219,219,196,196,196,244,244,244,250,250,250,250,250,250,250,250,250,235,235,235,203,203,203,189,189,189,196,196,196,203,203,203,203,203,203,211,211,211,211,211,211,227,227,227,203,203,203,189,189,189,211,211,211,235,235,235,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,227,227,227,203,203,203,189,189,189,203,203,203,219,219,219,244,244,244,255,255,255,227,227,227,203,203,203,203,203,203,227,227,227,244,244,244,244,244,244,211,211,211,189,189,189,189,189,189,189,189,189,189,189,189,189,189,189,196,196,196,203,203,203,219,219,219,227,227,227,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,219,219,219,196,196,196,189,189,189,211,211,211,235,235,235,255,255,255,227,227,227,196,196,196,219,219,219,244,244,244,255,255,255,255,255,255,219,219,219,196,196,196,203,203,203,235,235,235,244,244,244,250,250,250,244,244,244,227,227,227,203,203,203,189,189,189,235,235,235,250,250,250,254,254,254,250,250,250,250,250,250,244,244,244,211,211,211,196,196,196,189,189,189,211,211,211,227,227,227,219,219,219,196,196,196,196,196,196,227,227,227,244,244,244,244,244,244,235,235,235,203,203,203,189,189,189,189,189,189,189,189,189,203,203,203,211,211,211,219,219,219,227,227,227,235,235,235,244,244,244,255,255,255,255,255,255,255,255,255,250,250,250,244,244,244,244,244,244,235,235,235,227,227,227,227,227,227,219,219,219,211,211,211,211,211,211,211,211,211,203,203,203,203,203,203,196,196,196,189,189,189,189,189,189,189,189,189,196,196,196,196,196,196,203,203,203,211,211,211,219,219,219,227,227,227,235,235,235,244,244,244,244,244,244,203,203,203,244,244,244,250,250,250,244,244,244,227,227,227,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,244,244,244,244,244,244,219,219,219,196,196,196,189,189,189,196,196,196,211,211,211,227,227,227,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,227,227,227,211,211,211,196,196,196,211,211,211,211,211,211,219,219,219,219,219,219,227,227,227,235,235,235,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,244,244,244,235,235,235,227,227,227,219,219,219,219,219,219,211,211,211,203,203,203,196,196,196,196,196,196,203,203,203,219,219,219,227,227,227,244,244,244,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,254,254,254,244,244,244,227,227,227,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,235,235,235,219,219,219,227,227,227,235,235,235,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,227,227,227,203,203,203,211,211,211,244,244,244,244,244,244,244,244,244,244,244,244,227,227,227,211,211,211,203,203,203,211,211,211,219,219,219,235,235,235,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,235,235,235,219,219,219,211,211,211,219,219,219,219,219,219,235,235,235,235,235,235,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,227,227,227,219,219,219,244,244,244,250,250,250,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,235,235,235,227,227,227,219,219,219,219,219,219,211,211,211,227,227,227,244,244,244,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,227,227,227,211,211,211,196,196,196,203,203,203,196,196,196,227,227,227,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,219,219,219,203,203,203,189,189,189,203,203,203,235,235,235,219,219,219,211,211,211,244,244,244,211,211,211,203,203,203,235,235,235,250,250,250,250,250,250,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,250,250,250,250,250,250,254,254,254,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,227,227,227,211,211,211,219,219,219,235,235,235,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,235,235,235,227,227,227,219,219,219,211,211,211,203,203,203,196,196,196,189,189,189,189,189,189,189,189,189,196,196,196,196,196,196,196,196,196,203,203,203,211,211,211,211,211,211,219,219,219,219,219,219,219,219,219,227,227,227,235,235,235,235,235,235,235,235,235,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,250,250,250,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,254,254,254,250,250,250,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,254,254,254,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,244,244,244,227,227,227,235,235,235,250,250,250,250,250,250,254,254,254,255,255,255,254,254,254,254,254,254,250,250,250,254,254,254,250,250,250,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,219,219,219,196,196,196,211,211,211,244,244,244,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,244,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,250,250,250,244,244,244,250,250,250,250,250,250,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,250,250,250,250,250,250,250,250,250,250,250,250,254,254,254,250,250,250,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,254,254,254,254,254,254,254,254,254,254,254,254
cmm_L_str_15:
        db 47,83,89,83,47,78,79,84,69,83,46,84,88,84,0
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_16:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_17:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_18:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_19:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_20:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_21:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_22:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_23:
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
        align 8
notes:
        rb 5848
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
