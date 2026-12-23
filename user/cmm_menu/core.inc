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
        cmp rdi, rsi
        jbe cmm_LBB18_1
        push 59
        pop rax
cmm_LBB18_5:
        cmp rax, -1
        je cmm_LBB18_7
        mov ecx, eax
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        dec rax
        jmp cmm_LBB18_5
cmm_LBB18_1:
        xor eax, eax
cmm_LBB18_2:
        cmp rax, 60
        je cmm_LBB18_7
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        jmp cmm_LBB18_2
cmm_LBB18_7:
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        test rdi, rdi
        je cmm_LBB19_7
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB19_2:
        cmp eax, 4095
        je cmm_LBB19_5
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB19_6
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB19_2
cmm_LBB19_5:
        mov eax, 4095
cmm_LBB19_6:
        mov byte[rax + rcx], 0
cmm_LBB19_7:
        mov bl, 3
        mov qword[rbp - 64], 0
        push 16
        pop r15
        push 15
        pop r12
        push -1
        pop r13
        mov byte[rbp - 41], 1
cmm_LBB19_8:
        mov byte[rbp - 42], bl
        movzx eax, bl
        mov dword[rbp - 52], eax
        movzx eax, byte[rbp - 41]
        mov dword[rbp - 48], eax
cmm_LBB19_9:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB19_51
        mov eax, dword[_ZL9cmm_popup+7184]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB19_25
        test eax, eax
        je cmm_LBB19_24
        mov r14d, dword[_ZL9cmm_popup+7168]
        mov r12d, dword[_ZL9cmm_popup+7172]
        mov r15d, dword[_ZL9cmm_popup+7176]
        mov ebx, dword[_ZL9cmm_popup+7180]
        xor r13d, r13d
        mov edi, r14d
        mov esi, r12d
        mov edx, r15d
        mov ecx, ebx
        xor r8d, r8d
        call _ZL7DrawBariiiij
        lea edx, [r15 - 1]
        lea ecx, [rbx - 1]
        mov edi, r14d
        mov esi, r12d
        xor r8d, r8d
        xor r9d, r9d
        call _ZL15DrawRectangle3Diiiijj
        lea eax, [r12 + 2]
        mov qword[rbp - 104], rax
        mov eax, r12d
        add eax, 6
        mov dword[rbp - 92], eax
        lea eax, [r12 + rbx]
        add eax, -2
        mov dword[rbp - 56], eax
        lea eax, [r14 + 4]
        mov dword[rbp - 88], eax
        lea eax, [r15 - 8]
        mov dword[rbp - 84], eax
        lea eax, [r14 + 2]
        mov dword[rbp - 72], eax
        mov eax, r15d
        add eax, -4
        mov dword[rbp - 68], eax
        mov eax, r14d
        add eax, 13
        mov dword[rbp - 80], eax
        lea eax, [r14 + r15]
        add eax, -13
        mov dword[rbp - 76], eax
        lea rbx, [_ZL9cmm_popup+4112]
        xor eax, eax
cmm_LBB19_13:
        movsxd rcx, dword[_ZL9cmm_popup+7184]
        cmp r13, rcx
        jge cmm_LBB19_24
        mov rcx, qword[rbx - 16]
        mov qword[rbp - 112], rcx
        mov r15, qword[rbx - 8]
        mov r12d, dword[rbx]
        mov rcx, qword[rbp - 104]
        lea r14d, [r12 + rcx]
        sub r14d, dword[_ZL9cmm_popup+7192]
        cmp r12d, eax
        jle cmm_LBB19_18
        cmp r14d, dword[rbp - 92]
        jl cmm_LBB19_18
        cmp r14d, dword[rbp - 56]
        jge cmm_LBB19_18
        lea esi, [r14 - 2]
        mov edi, dword[rbp - 88]
        mov edx, dword[rbp - 84]
        push 1
        pop rcx
        xor r8d, r8d
        call _ZL7DrawBariiiij
cmm_LBB19_18:
        cmp r14d, dword[rbp - 104]
        setl al
        lea ecx, [r14 + 24]
        cmp ecx, dword[rbp - 56]
        setg cl
        or cl, al
        jne cmm_LBB19_23
        mov eax, dword[_ZL9cmm_popup+7188]
        cmp r13, rax
        jne cmm_LBB19_21
        mov edi, dword[rbp - 72]
        mov esi, r14d
        mov edx, dword[rbp - 68]
        push 24
        pop rcx
        xor r8d, r8d
        call _ZL7DrawBariiiij
cmm_LBB19_21:
        add r14d, 4
        mov edi, dword[rbp - 80]
        mov esi, r14d
        mov edx, 144
        xor ecx, ecx
        mov r8, qword[rbp - 112]
        call _ZL9WriteTextiiijPKc
        test r15, r15
        je cmm_LBB19_23
        mov rdi, r15
        call _ZL10cmm_lengthPKc
        shl eax, 3
        mov edi, dword[rbp - 76]
        sub edi, eax
        mov esi, r14d
        mov edx, 144
        xor ecx, ecx
        mov r8, r15
        call _ZL9WriteTextiiijPKc
cmm_LBB19_23:
        add r12d, 24
        inc r13
        add rbx, 24
        mov eax, r12d
        jmp cmm_LBB19_13
cmm_LBB19_24:
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
        mov eax, dword[_ZL9cmm_popup+7184]
        push 16
        pop r15
        push 15
        pop r12
        push -1
        pop r13
cmm_LBB19_25:
        test eax, eax
        mov eax, 67108895
        cmove eax, r15d
        mov r14, qword[_ZL15menu_process_id]
        lea ecx, [rax + 256]
        test r14, r14
        cmove ecx, eax
        xor esi, esi
        cmp dword[_ZL9cmm_count], 0
        setne sil
        add esi, esi
        or esi, ecx
        or esi, 33556481
        mov rdi, r12
        mov rdx, r13
        xor ecx, ecx
        mov r8, r14
        call cmm_call
        mov rbx, rax
        test r14, r14
        je cmm_LBB19_30
        xor eax, eax
        cmp rbx, -3
        je cmm_LBB19_29
        mov rax, -9223372036854775792
        add rax, 240
        and rax, rbx
        cmp rax, 256
        jne cmm_LBB19_30
        mov rdi, r14
        call cmm_menu_result
cmm_LBB19_29:
        and qword[_ZL15menu_process_id], 0
        mov dword[_ZL9cmm_popup+7196], eax
        mov rcx, rbx
        mov rdx, -9223372036854775792
        and rcx, rdx
        cmp rcx, 16
        jne cmm_LBB19_56
        jmp cmm_LBB19_31
cmm_LBB19_30:
        test rbx, rbx
        js cmm_LBB19_67
cmm_LBB19_31:
        test bl, 16
        jne cmm_LBB19_67
        bt ebx, 25
        mov eax, dword[_ZL9cmm_popup+7184]
        jae cmm_LBB19_34
        and dword[_ZL5mouse.2], 0
        test eax, eax
        jne cmm_LBB19_53
cmm_LBB19_34:
        test eax, eax
        je cmm_LBB19_36
        mov eax, ebx
        and eax, 67108879
        jne cmm_LBB19_52
cmm_LBB19_36:
        mov r14, rbx
        or r14, 2
        test ebx, 67108868
        cmove r14, rbx
        bt r14d, 11
        jb cmm_LBB19_55
        test r14b, 2
        lea rbx, [_ZL11cmm_buttons]
        je cmm_LBB19_39
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        jne cmm_LBB19_41
cmm_LBB19_39:
        test r14b, 1
        je cmm_LBB19_9
        call _ZL6GetKeyv
        jmp cmm_LBB19_9
cmm_LBB19_41:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB19_42:
        test rcx, rcx
        je cmm_LBB19_39
        mov esi, eax
        sub esi, dword[rcx + rbx - 20]
        cmp esi, dword[rcx + rbx - 12]
        jae cmm_LBB19_45
        mov esi, edx
        sub esi, dword[rcx + rbx - 16]
        cmp esi, dword[rcx + rbx - 8]
        jb cmm_LBB19_46
cmm_LBB19_45:
        add rcx, -20
        jmp cmm_LBB19_42
cmm_LBB19_46:
        movzx ebx, word[rcx + rbx - 4]
        cmp ebx, 1
        je cmm_LBB19_67
        cmp dword[butv+16], ebx
        jne cmm_LBB19_49
        mov edi, dword[butv]
        mov esi, dword[butv+12]
        add esi, dword[butv+4]
        xor edx, edx
        mov ecx, dword[rbp - 52]
        lea r8, [vegetables]
        call _ZL16cmm_launch_lmenuiiiiPKc
        mov eax, ebx
        mov qword[rbp - 64], rax
cmm_LBB19_49:
        cmp dword[buta+16], ebx
        jne cmm_LBB19_9
        mov edi, dword[buta+8]
        add edi, dword[buta]
        mov esi, dword[buta+12]
        add esi, dword[buta+4]
        push 1
        pop rdx
        mov ecx, dword[rbp - 48]
        lea r8, [animals]
        call _ZL16cmm_launch_lmenuiiiiPKc
        mov eax, ebx
        mov qword[rbp - 64], rax
        jmp cmm_LBB19_9
cmm_LBB19_51:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB19_55
cmm_LBB19_52:
        mov rdi, rbx
        jmp cmm_LBB19_54
cmm_LBB19_53:
        mov edi, 33554432
cmm_LBB19_54:
        call _ZL14cmm_menu_eventl
cmm_LBB19_55:
        mov eax, dword[_ZL9cmm_popup+7196]
cmm_LBB19_56:
        and dword[_ZL9cmm_popup+7196], 0
        test eax, eax
        je cmm_LBB19_58
        mov rcx, qword[rbp - 64]
        cmp ecx, dword[butv+16]
        mov edx, dword[rbp - 52]
        cmove edx, eax
        cmp ecx, dword[buta+16]
        mov ecx, dword[rbp - 48]
        cmove ecx, eax
        mov qword[rbp - 64], 0
        mov byte[rbp - 41], cl
        mov ebx, edx
        jmp cmm_LBB19_59
cmm_LBB19_58:
        mov bl, byte[rbp - 42]
cmm_LBB19_59:
        cmp dword[cmm_frame_pixels], 104999
        jbe cmm_LBB19_67
        cmp dword[frame_w], 350
        jne cmm_LBB19_64
        cmp dword[frame_h], 300
        jne cmm_LBB19_64
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB19_64
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB19_66
cmm_LBB19_64:
        mov edx, 19661150
        mov ecx, 6553815
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB19_67
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 350
        mov dword[frame_h], 300
cmm_LBB19_66:
        push 13
        pop rcx
        mov rdi, rcx
        push 35
        pop rsi
        lea rdx, [cmm_L_str]
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 350
        mov ecx, 300
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp byte[_ZL8cmm_left], 0
        mov ecx, 0
        mov edx, 215
        cmovne ecx, edx
        mov dword[Form], eax
        mov dword[Form+4], ecx
        cmp byte[_ZL7cmm_top], 0
        mov eax, 0
        push 100
        pop rcx
        cmovne eax, ecx
        mov dword[Form+8], eax
        mov eax, dword[frame_w]
        mov dword[Form+12], eax
        mov eax, dword[frame_h]
        mov dword[Form+16], eax
        push 10
        pop rdi
        push 110
        pop rsi
        mov edx, 128
        xor ecx, ecx
        lea r8, [_ZL5param]
        call _ZL9WriteTextiiijPKc
        mov edi, dword[butv]
        mov esi, dword[butv+4]
        mov edx, dword[butv+8]
        mov ecx, dword[butv+12]
        mov r8d, dword[butv+16]
        lea r9, [cmm_L_str_1]
        call _ZL14DrawCaptButtoniiiijjjPKc
        mov edi, dword[buta]
        mov esi, dword[buta+4]
        mov edx, dword[buta+8]
        mov ecx, dword[buta+12]
        mov r8d, dword[buta+16]
        lea r9, [cmm_L_str_2]
        call _ZL14DrawCaptButtoniiiijjjPKc
        jmp cmm_LBB19_8
cmm_LBB19_67:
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
_ZL16cmm_launch_lmenuiiiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test r8, r8
        je cmm_LBB21_14
        cmp qword[_ZL15menu_process_id], 0
        jne cmm_LBB21_14
        mov r13, r8
        cmp byte[r8], 0
        je cmm_LBB21_14
        cmp dword[frame_w], 0
        je cmm_LBB21_14
        cmp dword[frame_h], 0
        je cmm_LBB21_14
        and dword[_ZL9cmm_popup+7196], 0
        xor r14d, r14d
        lea rbx, [_ZZL16cmm_launch_lmenuiiiiPKcE4args]
cmm_LBB21_6:
        cmp r14, 4084
        je cmm_LBB21_9
        mov al, byte[r13 + r14]
        test al, al
        je cmm_LBB21_9
        mov byte[r14 + rbx + 12], al
        inc r14
        jmp cmm_LBB21_6
cmm_LBB21_9:
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], edi
        mov dword[rbp - 52], esi
        mov dword[rbp - 56], ecx
        cmp r14, 4084
        setae r15b
        call cmm_menu_geometry
        mov rcx, rax
        test rax, rax
        sete al
        or al, r15b
        jne cmm_LBB21_15
        movsxd rsi, dword[frame_w]
        mov rax, rcx
        shr rax, 32
        movzx edx, ax
        movzx r8d, cx
        xor edi, edi
        mov r9d, dword[rbp - 48]
        test r9d, r9d
        mov eax, 0
        cmovg eax, r9d
        cmp eax, esi
        cmovge eax, esi
        cdqe
        imul rax, rdx
        cqo
        idiv rsi
        mov rsi, rax
        add esi, r8d
        mov rdx, rcx
        shr rdx, 48
        shr ecx, 16
        mov eax, dword[rbp - 52]
        test eax, eax
        cmovg edi, eax
        movsxd r8, dword[frame_h]
        cmp edi, r8d
        cmovge edi, r8d
        movsxd rax, edi
        imul rax, rdx
        cqo
        idiv r8
        add eax, ecx
        movsxd rcx, esi
        shl rcx, 28
        movsxd rdx, eax
        shl rdx, 12
        mov eax, dword[rbp - 44]
        shl eax, 8
        or eax, dword[rbp - 56]
        or rax, rcx
        or rax, rdx
        mov byte[_ZZL16cmm_launch_lmenuiiiiPKcE4args], 64
        push 11
        pop rdx
        lea rcx, [cmm_L_str_3]
        mov rsi, rdx
cmm_LBB21_11:
        sub rsi, 1
        jb cmm_LBB21_12
        mov edi, eax
        and edi, 15
        mov dil, byte[rdi + rcx]
        mov byte[rdx + rbx], dil
        shr rax, 4
        mov rdx, rsi
        jmp cmm_LBB21_11
cmm_LBB21_12:
        mov byte[r14 + rbx + 12], 0
        lea rdx, [cmm_L_str_4]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_15
        mov qword[_ZL15menu_process_id], rax
        jmp cmm_LBB21_14
cmm_LBB21_15:
        and qword[_ZL9cmm_popup+7192], 0
        and dword[_ZL9cmm_popup+7184], 0
        cmp dword[frame_w], 32
        mov r8d, dword[rbp - 52]
        mov r9d, dword[rbp - 48]
        mov r10d, dword[rbp - 44]
        jb cmm_LBB21_14
        cmp dword[frame_h], 28
        jl cmm_LBB21_14
        xor eax, eax
        lea r12, [_ZL9cmm_popup]
cmm_LBB21_18:
        mov cl, byte[r13 + rax]
        test cl, cl
        je cmm_LBB21_21
        cmp rax, 4095
        je cmm_LBB21_14
        mov byte[rax + r12], cl
        inc rax
        jmp cmm_LBB21_18
cmm_LBB21_21:
        mov byte[rax + r12], 0
        xor edx, edx
        mov r14d, 9217
        mov rbx, r12
        xor esi, esi
        xor r11d, r11d
        xor r13d, r13d
cmm_LBB21_22:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB21_39
        mov rdi, rbx
        inc rbx
        xor r15d, r15d
cmm_LBB21_24:
        cmp al, 13
        ja cmm_LBB21_30
        movzx ecx, al
        bt r14d, ecx
        jb cmm_LBB21_26
cmm_LBB21_30:
        cmp al, 124
        setne al
        test r15, r15
        setne cl
        or cl, al
        jne cmm_LBB21_32
        mov byte[rbx - 1], 0
        mov r15, rbx
cmm_LBB21_32:
        mov al, byte[rbx]
        inc rbx
        jmp cmm_LBB21_24
cmm_LBB21_26:
        dec rbx
cmm_LBB21_27:
        cmp al, 13
        je cmm_LBB21_29
        movzx eax, al
        cmp eax, 10
        jne cmm_LBB21_33
cmm_LBB21_29:
        mov byte[rbx], 0
        mov al, byte[rbx + 1]
        inc rbx
        jmp cmm_LBB21_27
cmm_LBB21_33:
        movzx eax, byte[rdi]
        test eax, eax
        je cmm_LBB21_22
        cmp eax, 45
        jne cmm_LBB21_37
        cmp byte[rdi + 1], 0
        jne cmm_LBB21_37
        add r11d, 4
        jmp cmm_LBB21_22
cmm_LBB21_37:
        cmp r13d, 128
        je cmm_LBB21_14
        mov eax, r13d
        inc r13d
        mov dword[rbp - 68], r13d
        imul rax, rax, 24
        mov qword[rax + r12 + 4096], rdi
        mov qword[rax + r12 + 4104], r15
        mov dword[rax + r12 + 4112], r11d
        add r11d, 24
        mov dword[rbp - 64], r11d
        mov qword[rbp - 80], rdx
        mov dword[rbp - 60], esi
        call _ZL10cmm_lengthPKc
        mov r13d, eax
        mov rdi, r15
        call _ZL10cmm_lengthPKc
        mov esi, dword[rbp - 60]
        mov rdx, qword[rbp - 80]
        mov r11d, dword[rbp - 64]
        mov r10d, dword[rbp - 44]
        mov r9d, dword[rbp - 48]
        mov r8d, dword[rbp - 52]
        cmp r13d, esi
        cmovg esi, r13d
        mov r13d, dword[rbp - 68]
        cmp eax, edx
        cmovg edx, eax
        jmp cmm_LBB21_22
cmm_LBB21_39:
        test r13d, r13d
        je cmm_LBB21_14
        lea eax, [rdx + 2]
        test edx, edx
        cmove eax, edx
        add eax, esi
        lea edx, [8*rax + 30]
        mov ecx, dword[frame_w]
        cmp edx, ecx
        cmovge edx, ecx
        mov dword[_ZL9cmm_popup+7176], edx
        add r11d, 4
        mov eax, dword[frame_h]
        cmp r11d, eax
        cmovge r11d, eax
        mov dword[_ZL9cmm_popup+7180], r11d
        xor ebx, ebx
        mov esi, 0
        test r9d, r9d
        jle cmm_LBB21_43
        test r10d, r10d
        cmovne r10d, edx
        sub r9d, r10d
        js cmm_LBB21_43
        sub ecx, edx
        cmp r9d, ecx
        cmovl ecx, r9d
        mov esi, ecx
cmm_LBB21_43:
        mov dword[_ZL9cmm_popup+7168], esi
        sub eax, r11d
        cmp r8d, eax
        cmovl eax, r8d
        test r8d, r8d
        cmovle eax, ebx
        mov dword[_ZL9cmm_popup+7172], eax
        push 15
        pop rdi
        mov esi, 67108864
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL9cmm_popup+7184], r13d
        mov edi, dword[rbp - 56]
        dec edi
        cmp edi, r13d
        cmovae edi, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL15cmm_menu_selecti
cmm_LBB21_14:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL14DrawCaptButtoniiiijjjPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r9
        mov r13d, r8d
        mov r12d, edx
        mov r14d, esi
        mov r15d, edi
        test r8d, r8d
        js cmm_LBB22_1
        test r12d, r12d
        setle al
        test ecx, ecx
        setle dl
        or dl, al
        jne cmm_LBB22_19
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor esi, esi
cmm_LBB22_9:
        cmp rax, rsi
        je cmm_LBB22_12
        cmp dword[rdx], r13d
        je cmm_LBB22_13
        inc rsi
        add rdx, 20
        jmp cmm_LBB22_9
cmm_LBB22_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor r10d, r10d
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB22_2:
        cmp rax, r10
        je cmm_LBB22_6
        mov edi, dword[r10 + rdx + 16]
        xor edi, r13d
        test edi, 16777215
        je cmm_LBB22_5
        lea rdi, [rdx + r10]
        mov r8d, esi
        inc esi
        imul r8, r8, 20
        mov r9d, dword[rdi + 16]
        mov dword[r8 + rdx + 16], r9d
        mov r9, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov qword[r8 + rdx + 8], rdi
        mov qword[r8 + rdx], r9
cmm_LBB22_5:
        add r10, 20
        jmp cmm_LBB22_2
cmm_LBB22_6:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB22_19
cmm_LBB22_12:
        mov esi, eax
cmm_LBB22_13:
        cmp esi, 512
        je cmm_LBB22_19
        cmp esi, eax
        jne cmm_LBB22_16
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB22_16:
        mov eax, esi
        imul rax, rax, 20
        lea rdx, [_ZL11cmm_buttons]
        mov dword[rax + rdx], r15d
        mov dword[rax + rdx + 4], r14d
        mov dword[rax + rdx + 8], r12d
        mov dword[rax + rdx + 12], ecx
        mov dword[rax + rdx + 16], r13d
        cmp r13d, 1073741823
        ja cmm_LBB22_19
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        mov r8d, 13421772
        mov qword[rbp - 48], rcx
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 48]
        cmp r13d, 536870911
        ja cmm_LBB22_19
        lea edx, [r12 - 1]
        dec ecx
        mov edi, r15d
        mov esi, r14d
        mov r8d, 16777215
        mov r9d, 8421504
        call _ZL15DrawRectangle3Diiiijj
        mov rcx, qword[rbp - 48]
cmm_LBB22_19:
        mov rdi, rbx
        mov r13, rcx
        call _ZL10cmm_lengthPKc
        mov ecx, eax
        push 2
        pop rdi
        mov eax, r13d
        cdq
        idiv edi
        mov esi, eax
        lea r13d, [r14 + rsi]
        add r13d, -6
        shl ecx, 3
        sub r12d, ecx
        mov eax, r12d
        cdq
        idiv edi
        lea r12d, [r15 + rax]
        inc r12d
        lea edi, [r15 + rax + 2]
        lea esi, [r14 + rsi - 5]
        mov edx, 144
        mov ecx, 12105912
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        mov edi, r12d
        mov esi, r13d
        mov edx, 144
        xor ecx, ecx
        mov r8, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL13cmm_mouse_getv:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call cmm_read_input
        movsx ecx, ax
        mov dword[_ZL5mouse.0], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZL5mouse.1], ecx
        shr rax, 32
        mov dword[_ZL5mouse.2], eax
        pop rbp
        ret
_ZL14cmm_menu_eventl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rdi
        bt r15d, 25
        jb cmm_LBB24_1
        mov ebx, dword[_ZL9cmm_popup+7184]
        test r15d, 67108870
        je cmm_LBB24_23
        call _ZL13cmm_mouse_getv
        mov r14d, dword[_ZL5mouse.2]
        test r14w, 1792
        sete al
        bt r15d, 26
        setae cl
        test cl, al
        jne cmm_LBB24_41
        mov ecx, dword[_ZL5mouse.0]
        sub ecx, dword[_ZL9cmm_popup+7168]
        mov eax, dword[_ZL5mouse.1]
        sub eax, dword[_ZL9cmm_popup+7172]
        test r14w, 1792
        je cmm_LBB24_6
        mov edx, r14d
        shr edx, 8
        cmp ecx, 2
        setge sil
        test dl, sil
        je cmm_LBB24_40
        jmp cmm_LBB24_7
cmm_LBB24_1:
        and dword[_ZL9cmm_popup+7196], 0
cmm_LBB24_40:
        and dword[_ZL9cmm_popup+7184], 0
cmm_LBB24_41:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB24_23:
        mov r14d, dword[_ZL9cmm_popup+7188]
        test r15b, 8
        jne cmm_LBB24_24
        call _ZL6GetKeyv
        mov eax, dword[_ZL12key_scancode]
        cmp al, 1
        je cmm_LBB24_40
        cmp eax, 80
        je cmm_LBB24_37
        cmp eax, 71
        je cmm_LBB24_32
        cmp eax, 72
        je cmm_LBB24_35
        cmp eax, 79
        je cmm_LBB24_34
        cmp eax, 28
        jne cmm_LBB24_41
        inc r14d
        mov dword[_ZL9cmm_popup+7196], r14d
        jmp cmm_LBB24_40
cmm_LBB24_24:
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        add r14d, ebx
        cdq
        idiv ebx
        add r14d, edx
cmm_LBB24_38:
        mov eax, r14d
cmm_LBB24_36:
        cdq
        idiv ebx
        mov edi, edx
cmm_LBB24_33:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL15cmm_menu_selecti
cmm_LBB24_6:
        cmp ecx, 2
        jl cmm_LBB24_41
cmm_LBB24_7:
        mov edx, dword[_ZL9cmm_popup+7176]
        add edx, -2
        cmp ecx, edx
        setl cl
        cmp eax, 2
        setge dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB24_39
        mov ecx, dword[_ZL9cmm_popup+7180]
        lea edx, [rcx - 2]
        cmp eax, edx
        jge cmm_LBB24_39
        add eax, -2
        mov edx, dword[_ZL9cmm_popup+7192]
        add ecx, -4
        xor edi, edi
        test ebx, ebx
        cmovle ebx, edi
        lea rsi, [_ZL9cmm_popup+4112]
cmm_LBB24_10:
        cmp rbx, rdi
        je cmm_LBB24_11
        mov r8d, dword[rsi]
        sub r8d, edx
        js cmm_LBB24_22
        lea r9d, [r8 + 24]
        cmp r9d, ecx
        jg cmm_LBB24_22
        cmp eax, r8d
        jl cmm_LBB24_22
        cmp eax, r9d
        jl cmm_LBB24_16
cmm_LBB24_22:
        inc rdi
        add rsi, 24
        jmp cmm_LBB24_10
cmm_LBB24_39:
        test r14w, 1792
        jne cmm_LBB24_40
        jmp cmm_LBB24_41
cmm_LBB24_32:
        xor edi, edi
        jmp cmm_LBB24_33
cmm_LBB24_34:
        dec ebx
        mov edi, ebx
        jmp cmm_LBB24_33
cmm_LBB24_35:
        lea eax, [rbx + r14]
        dec eax
        jmp cmm_LBB24_36
cmm_LBB24_37:
        inc r14d
        jmp cmm_LBB24_38
cmm_LBB24_16:
        test r14w, 1792
        je cmm_LBB24_17
        inc edi
        mov dword[_ZL9cmm_popup+7196], edi
cmm_LBB24_11:
        xor eax, eax
cmm_LBB24_18:
        test r14w, 1792
        je cmm_LBB24_41
        test al, al
        jne cmm_LBB24_41
        cmp dword[_ZL9cmm_popup+7196], 0
        jne cmm_LBB24_40
        jmp cmm_LBB24_41
cmm_LBB24_17:
        call _ZL15cmm_menu_selecti
        mov al, 1
        jmp cmm_LBB24_18
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB25_4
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
cmm_LBB25_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB25_6
        jmp cmm_LBB25_3
cmm_LBB25_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB25_6:
        cmp r11, rdx
        jl cmm_LBB25_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB25_2
cmm_LBB25_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB25_4:
        ret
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
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov dword[rbp - 80], ecx
        test r8, r8
        setne cl
        mov qword[rbp - 176], rsi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB27_43
        mov ecx, edx
        and ecx, 15
        mov qword[rbp - 120], rcx
        lea esi, [rcx + 1]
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
        lea r9, [cmm_font8]
        cmove r9, rcx
        mov qword[rbp - 168], r9
        mov rcx, r8
        mov qword[rbp - 64], rdx
        imul edx, esi
        mov dword[rbp - 160], edx
        mov dword[rbp - 128], edi
        mov dword[rbp - 48], esi
        imul edi, esi
        mov dword[rbp - 124], edi
cmm_LBB27_2:
        movzx esi, byte[rcx]
        test esi, esi
        je cmm_LBB27_43
        cmp dword[rbp - 44], eax
        jge cmm_LBB27_43
        mov rdx, rsi
        imul edx, dword[rbp - 64]
        add rdx, qword[rbp - 168]
        mov qword[rbp - 96], rdx
        xor eax, eax
        mov qword[rbp - 112], rcx
cmm_LBB27_5:
        cmp rax, qword[rbp - 64]
        je cmm_LBB27_44
        mov rdx, rax
        mov rax, qword[rbp - 96]
        movzx eax, byte[rax + rdx]
        mov dword[rbp - 68], eax
        mov eax, dword[rbp - 48]
        mov esi, eax
        mov qword[rbp - 104], rdx
        imul esi, edx
        mov rax, qword[rbp - 176]
        mov qword[rbp - 200], rsi
        add eax, esi
        mov dword[rbp - 84], eax
        xor ebx, ebx
cmm_LBB27_7:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB27_8
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 68]
        bt eax, ebx
        jae cmm_LBB27_12
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 84]
        mov edx, ecx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
        mov rcx, qword[rbp - 112]
cmm_LBB27_11:
        inc ebx
        jmp cmm_LBB27_7
cmm_LBB27_12:
        mov dword[rbp - 76], ecx
        cmp dword[rbp - 120], 0
        mov rcx, qword[rbp - 112]
        je cmm_LBB27_11
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
cmm_LBB27_14:
        cmp edi, 1
        jg cmm_LBB27_11
        lea eax, [rdi + rbx]
        mov dword[rbp - 72], eax
        cmp eax, 7
        ja cmm_LBB27_42
        push 1
        pop rax
        mov ecx, dword[rbp - 72]
        shl eax, cl
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 68]
        bt eax, ecx
        jae cmm_LBB27_42
        mov ecx, ebx
        sub ecx, edi
        push 1
        pop rax
        mov dword[rbp - 56], ecx
        shl eax, cl
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov r13d, eax
        mov qword[rbp - 192], rdi
cmm_LBB27_18:
        cmp r13d, 1
        jg cmm_LBB27_42
        cmp ebx, 7
        ja cmm_LBB27_27
        mov rax, qword[rbp - 104]
        add eax, r13d
        cmp eax, dword[rbp - 64]
        jae cmm_LBB27_27
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 76], eax
        je cmm_LBB27_27
        mov rcx, qword[rbp - 104]
        mov esi, ecx
        sub esi, r13d
        mov edx, eax
        mov ecx, dword[rbp - 72]
        shr edx, cl
        cmp esi, dword[rbp - 64]
        jae cmm_LBB27_45
        mov ecx, esi
        mov rsi, qword[rbp - 96]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB27_24
        push 1
        pop rbx
        test dword[rbp - 52], ecx
        je cmm_LBB27_34
        and ecx, dword[rbp - 76]
        jne cmm_LBB27_34
        mov rax, qword[rbp - 104]
        sub eax, r13d
        sub eax, r13d
        push 2
        pop rbx
        cmp eax, dword[rbp - 64]
        jae cmm_LBB27_34
        mov esi, dword[rbp - 56]
        cmp esi, 8
        setb dl
        mov eax, eax
        mov rcx, qword[rbp - 96]
        movzx eax, byte[rcx + rax]
        xor ebx, ebx
        test dword[rbp - 52], eax
        sete cl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB27_32
        bt eax, esi
        push 2
        pop rbx
        sbb ebx, 0
        jmp cmm_LBB27_34
cmm_LBB27_45:
        cmp dword[rbp - 56], 8
        setb cl
        push 1
        pop rbx
        test dl, cl
        je cmm_LBB27_34
cmm_LBB27_26:
        test dword[rbp - 132], eax
        jne cmm_LBB27_27
        jmp cmm_LBB27_34
cmm_LBB27_24:
        test dword[rbp - 52], ecx
        je cmm_LBB27_25
cmm_LBB27_27:
        add r13d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB27_18
cmm_LBB27_25:
        push 1
        pop rbx
        cmp dword[rbp - 56], 7
        jbe cmm_LBB27_26
        jmp cmm_LBB27_34
cmm_LBB27_32:
        mov bl, cl
        inc ebx
cmm_LBB27_34:
        xor r15d, r15d
        mov rax, qword[rbp - 120]
        mov r14d, eax
        xor ecx, ecx
        mov dword[rbp - 140], ebx
cmm_LBB27_35:
        mov rax, qword[rbp - 120]
        mov r12d, eax
        sub r12d, ecx
        je cmm_LBB27_27
        mov dword[rbp - 144], ecx
        mov ecx, dword[rbp - 48]
        sub ecx, r12d
        test edi, edi
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 136]
        mov dword[rbp - 156], ecx
        mov dword[rbp - 148], r14d
        mov dword[rbp - 152], r15d
cmm_LBB27_37:
        sub ebx, 1
        jb cmm_LBB27_38
        test r13d, r13d
        mov esi, r14d
        cmovs esi, r15d
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 160]
        jae cmm_LBB27_41
        add esi, dword[rbp - 84]
        mov edi, dword[rbp - 156]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        call _ZL7DrawBariiiij
cmm_LBB27_41:
        inc r15d
        dec r14d
        jmp cmm_LBB27_37
cmm_LBB27_38:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov ebx, dword[rbp - 140]
        mov r15d, dword[rbp - 152]
        add r15d, ebx
        mov r14d, dword[rbp - 148]
        sub r14d, ebx
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB27_35
cmm_LBB27_42:
        add edi, 2
        mov rcx, qword[rbp - 112]
        jmp cmm_LBB27_14
cmm_LBB27_8:
        mov rax, qword[rbp - 104]
        inc rax
        jmp cmm_LBB27_5
cmm_LBB27_44:
        inc rcx
        mov eax, dword[rbp - 124]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB27_2
cmm_LBB27_43:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB28_1
        push -1
        pop rax
cmm_LBB28_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB28_3
        jmp cmm_LBB28_4
cmm_LBB28_1:
        xor eax, eax
cmm_LBB28_4:
        pop rbp
        ret
_ZL15cmm_menu_selecti:
        push rbp
        mov rbp, rsp
        mov dword[_ZL9cmm_popup+7188], edi
        lea rax, [_ZL9cmm_popup]
        movsxd rcx, edi
        imul rcx, rcx, 24
        mov eax, dword[rcx + rax + 4112]
        mov ecx, dword[_ZL9cmm_popup+7192]
        cmp eax, ecx
        jge cmm_LBB29_2
        mov dword[_ZL9cmm_popup+7192], eax
        mov ecx, eax
cmm_LBB29_2:
        lea esi, [rax + 24]
        mov edx, dword[_ZL9cmm_popup+7180]
        add ecx, edx
        add ecx, -4
        cmp esi, ecx
        jle cmm_LBB29_4
        sub eax, edx
        add eax, 28
        mov dword[_ZL9cmm_popup+7192], eax
cmm_LBB29_4:
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
        ret
_ZL6GetKeyv:
        push rbp
        mov rbp, rsp
        call cmm_box_event
        mov rcx, rax
        shr rcx, 40
        mov edx, ecx
        shr edx, 8
        and edx, 63
        mov esi, ecx
        and esi, 112
        mov edi, ecx
        shr edi, 5
        and edi, 1536
        mov r8d, ecx
        and r8d, 3
        or r8d, edi
        lea esi, [r8 + 4*rsi]
        or esi, edx
        mov edx, ecx
        and edx, 3076
        mov edi, esi
        or edi, 4
        cmp edx, 4
        cmovne edi, esi
        mov edx, edi
        or edx, 16
        test dil, 48
        cmovne edx, edi
        test cl, 8
        cmove edx, edi
        mov dword[_ZL12key_modifier], edx
        shr rax, 32
        movzx eax, al
        mov dword[_ZL12key_scancode], eax
        pop rbp
        ret
cmm_L_str:
        db 87,105,110,100,111,119,32,104,101,97,100,101,114,0
cmm_L_str_1:
        db 86,101,103,101,116,97,98,108,101,115,0
cmm_L_str_2:
        db 65,109,105,110,97,108,0
cmm_L_str_3:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
cmm_L_str_4:
        db 47,83,89,83,47,68,69,86,69,76,79,80,47,77,69,78,85,0
align 16
cmm_initial:
        align 4
        butv = cmm_rw + ($ - cmm_initial)
        dd 20
        dd 20
        dd 100
        dd 20
        dd 10
        align 4
        buta = cmm_rw + ($ - cmm_initial)
        dd 150
        dd 20
        dd 100
        dd 20
        dd 20
        align 16
        vegetables = cmm_rw + ($ - cmm_initial)
        db 79,110,105,111,110,32,32,32,32,10,77,101,108,111,110,10,84,111,109,97,116,111,10,83,113,117,97,115,104,10,83,97,108,97,100,0
        align 16
        animals = cmm_rw + ($ - cmm_initial)
        db 67,97,116,32,32,32,32,10,68,111,103,10,80,105,103,10,67,111,119,10,71,111,97,116,10,82,97,98,98,105,116,0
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
        align 16
_ZL5param:
        rb 4096
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL9cmm_dirty:
        rb 1
        align 8
_ZL9cmm_popup:
        rb 7200
        align 8
_ZL15menu_process_id:
        rb 8
        align 4
_ZL9cmm_count:
        rb 4
        align 4
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 4
_ZL5mouse.2:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL12key_scancode:
        rb 4
        align 16
_ZZL16cmm_launch_lmenuiiiiPKcE4args:
        rb 4096
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
