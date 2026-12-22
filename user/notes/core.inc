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
        cmp byte[rdi + 58], 0
        je cmm_LBB7_15
        xor eax, eax
        cmp esi, 71
        je cmm_LBB7_11
        cmp esi, 72
        je cmm_LBB7_22
        cmp esi, 73
        je cmm_LBB7_25
        cmp esi, 81
        je cmm_LBB7_26
        cmp esi, 77
        je cmm_LBB7_10
        cmp esi, 79
        je cmm_LBB7_14
        cmp esi, 80
        je cmm_LBB7_21
        cmp esi, 75
        jne cmm_LBB7_13
        pop rbp
        jmp _ZN5llist7KeyLeftEv
cmm_LBB7_15:
        cmp esi, 71
        je cmm_LBB7_23
        cmp esi, 72
        je cmm_LBB7_22
        cmp esi, 73
        je cmm_LBB7_25
        cmp esi, 79
        je cmm_LBB7_24
        cmp esi, 81
        je cmm_LBB7_26
        xor eax, eax
        cmp esi, 80
        jne cmm_LBB7_13
cmm_LBB7_21:
        pop rbp
        jmp _ZN5llist7KeyDownEv
cmm_LBB7_25:
        pop rbp
        jmp _ZN5llist7KeyPgUpEv
cmm_LBB7_26:
        pop rbp
        jmp _ZN5llist9KeyPgDownEv
cmm_LBB7_22:
        pop rbp
        jmp _ZN5llist5KeyUpEv
cmm_LBB7_10:
        pop rbp
        jmp _ZN5llist8KeyRightEv
cmm_LBB7_14:
        pop rbp
        jmp _ZN5llist9KeyEndHorEv
cmm_LBB7_11:
        cmp dword[rdi + 40], 0
        je cmm_LBB7_13
        and dword[rdi + 40], 0
        push 1
        pop rax
cmm_LBB7_13:
        pop rbp
        ret
cmm_LBB7_24:
        pop rbp
        jmp _ZN5llist6KeyEndEv
cmm_LBB7_23:
        pop rbp
        jmp _ZN5llist7KeyHomeEv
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
        sub rsp, 88
        mov qword[rbp - 56], rdx
        mov r12d, esi
        mov r15, rdi
        mov eax, dword[rdi + 16]
        imul eax, esi
        mov qword[rbp - 72], rax
        mov ecx, dword[rdi + 4]
        mov qword[rbp - 80], rcx
        lea r13d, [rax + rcx]
        add eax, ecx
        add eax, 5
        mov dword[rbp - 44], eax
        cmp esi, dword[rdi + 44]
        mov ebx, 16773289
        mov eax, 16777215
        cmovne ebx, eax
        mov edi, dword[rdi]
        lea r14d, [rdx - 1]
        push 22
        pop rdx
        mov esi, r13d
        mov ecx, r14d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov edi, dword[r15]
        mov edx, dword[r15 + 8]
        add edi, 22
        add edx, -22
        mov esi, r13d
        mov ecx, r14d
        mov r8d, ebx
        call _ZL7DrawBariiiij
        mov r14, qword[rbp - 56]
        lea esi, [r14 + r13]
        dec esi
        mov edi, dword[r15]
        mov edx, dword[r15 + 8]
        push 1
        pop rbx
        mov ecx, ebx
        mov r8d, 15265780
        call _ZL7DrawBariiiij
        mov edi, dword[r15]
        add edi, 21
        mov qword[rbp - 64], r13
        mov esi, r13d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 15976905
        call _ZL7DrawBariiiij
        mov edi, dword[r15]
        add edi, 16
        mov dword[rbp - 56], r12d
        movsxd rbx, r12d
        imul r12, rbx, 129
        lea r13, [r15 + r12]
        movzx eax, byte[r15 + r12 + 4169]
        imul rax, rax, 432
        lea r8, [_ZL8checkbox]
        add r8, rax
        push 12
        pop rcx
        mov esi, dword[rbp - 44]
        mov edx, ecx
        call _ZL8PutImageiiiim
        mov eax, dword[notebox]
        lea r14d, [rax - 38]
        xor ecx, ecx
        cmp eax, 39
        cmovl r14d, ecx
        cmp ebx, dword[r15 + 44]
        cmovne r14d, ecx
        lea rbx, [r14 + r13]
        add rbx, 4170
        mov rdi, rbx
        call _ZL6strlenm
        cmp eax, 39
        push 39
        pop r13
        cmovl r13d, eax
        lea rdi, [rbp - 128]
        mov rsi, rbx
        mov edx, r13d
        call _ZL6memmovmmj
        movsxd rax, r13d
        mov byte[rbp + rax - 128], 0
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 72]
        lea esi, [rcx + rax]
        add esi, 7
        movzx eax, byte[r15 + r12 + 4169]
        imul edx, eax, 7829367
        push 30
        pop rdi
        lea rcx, [rbp - 128]
        call _ZL9WriteTextiiijPKc
        cmp byte[r15 + r12 + 4169], 1
        jne cmm_LBB28_2
        mov rsi, qword[rbp - 64]
        add esi, 11
        imul edx, r13d, 6
        push 30
        pop rdi
        push 1
        pop rcx
        mov r8d, 4473924
        call _ZL7DrawBariiiij
cmm_LBB28_2:
        mov eax, dword[rbp - 56]
        cmp eax, dword[r15 + 44]
        jne cmm_LBB28_5
        cmp byte[delete_active], 0
        jne cmm_LBB28_5
        mov eax, dword[notebox]
        sub eax, r14d
        imul edi, eax, 6
        add edi, 30
        push 1
        pop rdx
        push 13
        pop rcx
        mov esi, dword[rbp - 44]
        mov r8d, 4473924
        call _ZL7DrawBariiiij
cmm_LBB28_5:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN5NOTES10TextOffsetEi:
        push rbp
        mov rbp, rsp
        mov ecx, dword[notebox]
        lea eax, [rcx - 38]
        xor edx, edx
        cmp ecx, 39
        cmovl eax, edx
        cmp esi, dword[rdi + 44]
        cmovne eax, edx
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB30_8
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
cmm_LBB30_2:
        cmp rsi, rcx
        jge cmm_LBB30_7
        mov r11, rax
cmm_LBB30_4:
        cmp r11, rdx
        jge cmm_LBB30_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB30_4
cmm_LBB30_5:
        inc rsi
        add rdi, r9
        jmp cmm_LBB30_2
cmm_LBB30_7:
        pop rbx
        pop rbp
cmm_LBB30_8:
        ret
_ZL8PutImageiiiim:
        test r8, r8
        je cmm_LBB31_10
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
        jne cmm_LBB31_10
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
        jne cmm_LBB31_9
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
cmm_LBB31_4:
        cmp r11, r10
        jge cmm_LBB31_9
        mov rdi, r11
        imul rdi, rdx
        add rdi, r8
        mov r14d, ebx
        mov r15, rcx
cmm_LBB31_6:
        cmp r15, r9
        jge cmm_LBB31_7
        movzx r12d, word[rdi - 2]
        movzx r13d, byte[rdi]
        shl r13d, 16
        or r13d, r12d
        mov r12d, r14d
        mov dword[rsi + 4*r12], r13d
        inc r15
        inc r14d
        add rdi, 3
        jmp cmm_LBB31_6
cmm_LBB31_7:
        inc r11
        add ebx, eax
        jmp cmm_LBB31_4
cmm_LBB31_9:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB31_10:
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 56], rsi
        cmp esi, dword[frame_h]
        setl dl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl sil
        and sil, dl
        and sil, r8b
        cmp sil, 1
        jne cmm_LBB32_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB32_2:
        movzx edx, byte[rcx]
        test rdx, rdx
        je cmm_LBB32_12
        cmp r12d, eax
        jge cmm_LBB32_12
        lea rax, [rdx + 8*rdx]
        mov qword[rbp - 64], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB32_5:
        cmp rdx, 9
        je cmm_LBB32_13
        mov rax, qword[rbp - 64]
        add rax, rdx
        lea rcx, [cmm_font6]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB32_7:
        cmp r14d, 6
        je cmm_LBB32_8
        bt r15d, r14d
        jae cmm_LBB32_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 44]
        call _ZL7DrawBariiiij
cmm_LBB32_11:
        inc r14d
        jmp cmm_LBB32_7
cmm_LBB32_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB32_5
cmm_LBB32_13:
        inc rcx
        add r12d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB32_2
cmm_LBB32_12:
        add rsp, 40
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
        movsxd rdx, esi
        xor esi, esi
        lea rdi, [settings]
cmm_LBB33_2:
        cmp rcx, rdx
        jge cmm_LBB33_5
        movzx r8d, byte[rcx + rdi]
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB33_6
        inc rcx
        imul r9d, esi, 10
        cmp esi, 3277
        lea esi, [r9 + r8 - 48]
        jl cmm_LBB33_2
        jmp cmm_LBB33_6
cmm_LBB33_5:
        cmp esi, 32768
        cmovl eax, esi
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
        lea rdx, [cmm_L_str_3]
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
        jne cmm_LBB36_36
        mov dword[rbp - 48], eax
        movsxd rbx, eax
        mov qword[rbp - 64], 0
        mov dword[rbp - 44], 0
        xor edi, edi
        mov qword[rbp - 96], 0
        mov qword[rbp - 112], rbx
cmm_LBB36_2:
        mov eax, dword[Form+8]
        mov dword[rbp - 68], eax
        mov eax, dword[Form+4]
        mov dword[rbp - 72], eax
cmm_LBB36_3:
        mov esi, dword[rbp - 48]
        mov r8d, dword[rbp - 44]
cmm_LBB36_4:
        cmp r8d, esi
        jge cmm_LBB36_31
        mov r12d, r8d
        movsxd r13, r8d
        mov eax, r8d
        neg eax
        mov rcx, r13
cmm_LBB36_6:
        cmp rbx, rcx
        je cmm_LBB36_7
        movzx edx, byte[rcx + r15]
        cmp edx, 10
        je cmm_LBB36_11
        cmp edx, 13
        je cmm_LBB36_11
        inc rcx
        dec eax
        jmp cmm_LBB36_6
cmm_LBB36_11:
        mov r9d, eax
        neg r9d
        xor ecx, ecx
        cmp dl, 13
        sete cl
        mov r8d, ecx
        sub r8d, eax
        cmp r8d, esi
        jge cmm_LBB36_13
        movsxd rdx, r8d
        xor r8d, r8d
        cmp byte[rdx + r15], 10
        sete r8b
        add r8d, ecx
        sub r8d, eax
        jmp cmm_LBB36_13
cmm_LBB36_7:
        mov r9d, esi
        mov r8d, esi
cmm_LBB36_13:
        cmp byte[r13 + r15], 91
        jne cmm_LBB36_15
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
cmm_LBB36_15:
        movsxd rax, r9d
        xor r14d, r14d
        mov qword[rbp - 104], r12
cmm_LBB36_16:
        lea rcx, [r14 + r13]
        cmp rcx, rax
        jge cmm_LBB36_17
        cmp byte[r15 + rcx], 61
        je cmm_LBB36_23
        inc r14
        jmp cmm_LBB36_16
cmm_LBB36_17:
        mov r12d, edi
        xor r12b, 1
        jmp cmm_LBB36_18
cmm_LBB36_23:
        mov r12b, 1
        test dil, 1
        je cmm_LBB36_18
        mov dword[rbp - 76], r9d
        mov dword[rbp - 44], r8d
        mov qword[rbp - 88], rdi
        lea rdi, [r15 + r13]
        mov r12, rdi
        mov esi, r14d
        lea rdx, [cmm_L_str_8]
        call _Z6EqualsmiPKc
        test al, al
        je cmm_LBB36_27
        mov dil, 1
        cmp dword[rbp - 52], 0
        mov esi, dword[rbp - 48]
        mov r8d, dword[rbp - 44]
        jne cmm_LBB36_4
        jmp cmm_LBB36_26
cmm_LBB36_27:
        mov rdi, r12
        mov esi, r14d
        lea rdx, [cmm_L_str_9]
        call _Z6EqualsmiPKc
        test al, al
        je cmm_LBB36_28
        mov dil, 1
        cmp dword[rbp - 52], 0
        mov esi, dword[rbp - 48]
        mov r8d, dword[rbp - 44]
        jne cmm_LBB36_4
        jmp cmm_LBB36_30
cmm_LBB36_28:
        xor r12d, r12d
        mov esi, dword[rbp - 48]
        mov rdi, qword[rbp - 88]
        mov r8d, dword[rbp - 44]
cmm_LBB36_18:
        cmp dword[rbp - 52], 0
        je cmm_LBB36_4
        jmp cmm_LBB36_19
cmm_LBB36_26:
        mov rax, qword[rbp - 104]
        lea edi, [rax + r14]
        inc edi
        mov esi, dword[rbp - 76]
        mov edx, dword[rbp - 72]
        call _Z14ReadCoordinateiii
        mov dword[rbp - 72], eax
        mov dword[Form+4], eax
        mov dil, 1
        jmp cmm_LBB36_3
cmm_LBB36_30:
        mov rax, qword[rbp - 104]
        lea edi, [rax + r14]
        inc edi
        mov esi, dword[rbp - 76]
        mov edx, dword[rbp - 68]
        call _Z14ReadCoordinateiii
        mov dword[rbp - 68], eax
        mov dword[Form+8], eax
        mov dil, 1
        jmp cmm_LBB36_3
cmm_LBB36_19:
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
        jne cmm_LBB36_2
        mov rdi, qword[rbp - 64]
        xor esi, esi
        call _Z13WritePositionii
        mov rdi, qword[rbp - 88]
        mov qword[rbp - 64], rax
        mov al, 1
        mov qword[rbp - 96], rax
        jmp cmm_LBB36_2
cmm_LBB36_31:
        cmp dword[rbp - 52], 0
        je cmm_LBB36_36
        test byte[rbp - 96], 1
        je cmm_LBB36_34
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB36_35
cmm_LBB36_36:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB36_34:
        push 1
        pop rsi
        mov rdi, qword[rbp - 64]
        call _Z13WritePositionii
        mov edx, eax
cmm_LBB36_35:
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
        js cmm_LBB39_4
        cmp edi, dword[notes+24]
        jge cmm_LBB39_4
        push rbp
        mov rbp, rsp
        mov dword[notes+44], edi
        lea rax, [notes]
        mov byte[delete_active], 0
        mov ecx, edi
        imul rcx, rcx, 129
        lea rdi, [rcx + rax]
        add rdi, 4170
        mov qword[notebox+8], rdi
        call _ZL6strlenm
        mov dword[notebox+4], eax
        cmp dword[notebox], eax
        pop rbp
        jle cmm_LBB39_4
        mov dword[notebox], eax
cmm_LBB39_4:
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
        je cmm_LBB41_2
        pop rbp
        ret
cmm_LBB41_2:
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
        lea rcx, [cmm_L_str_10]
        mov edi, 224
        mov edx, 16777215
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
        lea rcx, [cmm_L_str_11]
        mov edi, r14d
        mov esi, ebx
        mov edx, 16777215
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
        jne cmm_LBB44_2
        call _Z21EventDrawDeleteButtonv
cmm_LBB44_2:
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
        lea rdx, [cmm_L_str_14]
        cmovne rdx, rax
        lea rcx, [cmm_L_str_12]
        cmp byte[notes+5846], 0
        cmove rcx, rdx
        push 8
        pop rdi
        mov esi, edi
        mov edx, 16777215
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
        push r13
        push r12
        push rbx
        push rax
        push 3
        pop rdi
        call cmm_read_input
        mov r14, rax
        mov ecx, r14d
        movzx r12d, cx
        mov r13, rax
        shr r13, 32
        shr rax, 40
        and eax, 1
        cmp r14d, 1441792
        setb bl
        lea edx, [r12 - 247]
        cmp edx, 16
        setb dl
        and bl, al
        and bl, dl
        test r13w, 768
        je cmm_LBB46_18
        test bl, bl
        jne cmm_LBB46_18
        shr ecx, 16
        mov edx, dword[notes+4]
        mov eax, ecx
        sub eax, edx
        jl cmm_LBB46_18
        add edx, dword[notes+12]
        cmp ecx, edx
        jge cmm_LBB46_18
        cdq
        idiv dword[notes+16]
        mov esi, dword[notes+44]
        cmp byte[notes+5846], 0
        jne cmm_LBB46_10
        cmp byte[delete_active], 0
        je cmm_LBB46_10
        bt r13d, 8
        jae cmm_LBB46_10
        cmp eax, esi
        jne cmm_LBB46_10
        cmp r12d, 218
        jb cmm_LBB46_10
        call _Z22EventDeleteCurrentNodev
        jmp cmm_LBB46_17
cmm_LBB46_10:
        mov ecx, dword[notebox]
        lea r15d, [rcx - 38]
        xor edx, edx
        cmp ecx, 39
        cmovl r15d, edx
        cmp eax, esi
        cmovne r15d, edx
        mov dword[rbp - 44], eax
        mov edi, eax
        call _Z17EventActivateLinei
        bt r13d, 9
        jb cmm_LBB46_11
        lea eax, [r12 - 29]
        cmp eax, -12
        setb al
        or al, byte[notes+5846]
        je cmm_LBB46_13
        cmp r12d, 30
        mov edi, dword[rbp - 44]
        jb cmm_LBB46_16
        add r14d, -30
        mov cx, 6
        mov eax, r14d
        xor edx, edx
        div cx
        movzx eax, ax
        add r15d, eax
cmm_LBB46_16:
        mov dword[notebox], r15d
        call _Z17EventActivateLinei
        jmp cmm_LBB46_17
cmm_LBB46_11:
        mov byte[delete_active], 1
        jmp cmm_LBB46_17
cmm_LBB46_13:
        mov edi, dword[rbp - 44]
        call _Z18EventCheckBoxClicki
cmm_LBB46_17:
        call _Z11draw_windowv
cmm_LBB46_18:
        xor bl, 1
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z8EditLineih:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, dword[notebox+4]
        cmp edi, 335
        je cmm_LBB47_18
        cmp edi, 327
        jne cmm_LBB47_3
        and dword[notebox], 0
        jmp cmm_LBB47_19
cmm_LBB47_18:
        mov dword[notebox], ebx
        jmp cmm_LBB47_19
cmm_LBB47_3:
        movsxd r13, dword[notebox]
        cmp edi, 331
        sete al
        test r13d, r13d
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB47_5
        lea eax, [r13 - 1]
        mov dword[notebox], eax
        jmp cmm_LBB47_19
cmm_LBB47_5:
        cmp edi, 333
        sete al
        cmp r13d, ebx
        setl cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB47_7
        inc r13d
        mov dword[notebox], r13d
        jmp cmm_LBB47_19
cmm_LBB47_7:
        cmp byte[notes+5846], 0
        je cmm_LBB47_8
cmm_LBB47_19:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB47_8:
        mov r14d, esi
        mov r15, qword[notebox+8]
        cmp edi, 57
        jne cmm_LBB47_11
        call notes_modifiers
        test al, 12
        je cmm_LBB47_15
        mov edi, dword[notes+44]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z18EventCheckBoxClicki
cmm_LBB47_11:
        test r13d, r13d
        setne al
        cmp edi, 14
        sete cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB47_13
        lea rsi, [r15 + r13]
        lea rdi, [r15 + r13]
        dec rdi
        sub ebx, r13d
        inc ebx
        mov edx, ebx
        call _ZL6memmovmmj
        dec dword[notebox]
        jmp cmm_LBB47_17
cmm_LBB47_13:
        cmp r13d, ebx
        setl al
        cmp edi, 339
        sete cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB47_15
        lea rdi, [r15 + r13]
        lea rsi, [r15 + r13]
        inc rsi
        sub ebx, r13d
        mov edx, ebx
        call _ZL6memmovmmj
        jmp cmm_LBB47_17
cmm_LBB47_15:
        cmp r14b, 32
        setae al
        cmp r14b, 127
        setne cl
        and cl, al
        cmp ebx, 127
        setl al
        and al, cl
        cmp al, 1
        jne cmm_LBB47_19
        lea rsi, [r15 + r13]
        lea r12, [r15 + r13]
        inc r12
        sub ebx, r13d
        inc ebx
        mov rdi, r12
        mov edx, ebx
        call _ZL6memmovmmj
        mov byte[r12 - 1], r14b
        inc dword[notebox]
cmm_LBB47_17:
        mov rdi, r15
        call _ZL6strlenm
        mov dword[notebox+4], eax
        lea rdi, [notes]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN5NOTES7SaveTxtEv
_Z8EventKeyv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 2
        pop rdi
        call cmm_read_input
        mov rdi, rax
        shr rdi, 32
        mov bl, 1
        test dil, dil
        js cmm_LBB48_10
        mov byte[delete_active], 0
        cmp edi, 1
        je cmm_LBB48_7
        cmp edi, 328
        je cmm_LBB48_6
        cmp edi, 336
        jne cmm_LBB48_8
        mov edi, dword[notes+44]
        inc edi
        jmp cmm_LBB48_5
cmm_LBB48_6:
        mov edi, dword[notes+44]
        dec edi
cmm_LBB48_5:
        call _Z17EventActivateLinei
        jmp cmm_LBB48_9
cmm_LBB48_7:
        xor ebx, ebx
        jmp cmm_LBB48_10
cmm_LBB48_8:
        movzx esi, al
        call _Z8EditLineih
cmm_LBB48_9:
        call _Z11draw_windowv
cmm_LBB48_10:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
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
        js cmm_LBB49_4
        mov rcx, rax
        shr rcx, 16
        cmp ecx, 24
        jl cmm_LBB49_4
        movzx eax, ax
        add ecx, -24
        cmp dword[Form+4], eax
        jne cmm_LBB49_5
        cmp dword[Form+8], ecx
        jne cmm_LBB49_5
cmm_LBB49_4:
        pop rbp
        ret
cmm_LBB49_5:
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
        je cmm_LBB50_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB50_2:
        cmp eax, 4095
        je cmm_LBB50_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB50_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB50_2
cmm_LBB50_3:
        mov eax, 4095
cmm_LBB50_4:
        mov byte[rax + rcx], 0
cmm_LBB50_5:
        cmp byte[_ZL5param], 0
        lea rax, [_ZL5param]
        lea rsi, [cmm_L_str_15]
        cmovne rsi, rax
        lea rdi, [notes]
        call _ZN5NOTES7OpenTxtEm
        call _Z15LoadIniSettingsv
        cmp dword[cmm_frame_pixels], 86399
        jbe cmm_LBB50_6
        mov ebx, dword[Form+4]
        mov r14d, dword[Form+8]
        cmp dword[frame_w], 270
        jne cmm_LBB50_13
        cmp dword[frame_h], 320
        jne cmm_LBB50_13
        cmp dword[_ZL8cmm_left], ebx
        jne cmm_LBB50_13
        cmp dword[_ZL7cmm_top], r14d
        je cmm_LBB50_15
cmm_LBB50_13:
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
        js cmm_LBB50_6
        mov dword[_ZL8cmm_left], ebx
        mov dword[_ZL7cmm_top], r14d
        mov dword[frame_w], 270
        mov dword[frame_h], 320
cmm_LBB50_15:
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
        push 15
        pop rbx
        push 7
        pop r14
        push 25
        pop r15
cmm_LBB50_16:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r12, rax
        call _Z15EventDragWindowv
        test r12b, 6
        je cmm_LBB50_18
        call _Z10EventMousev
        test al, al
        je cmm_LBB50_20
cmm_LBB50_18:
        test r12b, 1
        je cmm_LBB50_16
        call _Z8EventKeyv
        test al, al
        jne cmm_LBB50_16
cmm_LBB50_20:
        cmp byte[notes+5847], 1
        jne cmm_LBB50_21
        lea rdi, [notes]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZN5NOTES7SaveTxtEv
cmm_LBB50_21:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB50_6:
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
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
Form:
        rb 20
delete_active:
        db 0
        align 8
notebox:
        rb 16
        align 8
notes:
        rb 5848
        align 16
settings:
        rb 8193
        align 16
updated:
        rb 8300
        align 16
_ZL5param:
        rb 4096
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
