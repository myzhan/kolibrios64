; Generated native x86-64 assembly.
speak_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 1
        pop r13
        test rdi, rdi
        je speech_LBB0_20
        mov r14, rdi
        cmp byte[rdi], 0
        je speech_LBB0_20
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 5308417
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 2
        pop r13
        test rax, rax
        js speech_LBB0_20
        mov rbx, rax
        lea r15, [rax + 5242880]
        mov edx, 65536
        mov rdi, r14
        mov rsi, r15
        call load_bounded
        test rax, rax
        jle speech_LBB0_20
        mov byte[rbx + rax + 5242880], 0
        lea rdi, [speech_L_str]
        mov edx, 5242880
        mov rsi, rbx
        call load_bounded
        test rax, rax
        jle speech_LBB0_20
        mov qword[voice], rbx
        mov dword[voice+24], eax
        mov qword[voice+16], r15
        xorps xmm0, xmm0
        movups dqword[voice+28], xmm0
speech_LBB0_6:
        mov rax, qword[voice+16]
        cmp byte[rax], 0
        je speech_LBB0_20
        call voice_select
        test eax, eax
        je speech_LBB0_6
        jle speech_LBB0_20
        xor r13d, r13d
        push 15
        pop r14
        push 1
        pop r15
        lea r12, [voice]
speech_LBB0_10:
        cmp r13d, 8
        je speech_LBB0_36
        mov ebx, dword[voice+40]
        test ebx, ebx
        jne speech_LBB0_32
        xor ebx, ebx
speech_LBB0_13:
        cmp ebx, 1023
        jg speech_LBB0_31
        mov eax, dword[voice+36]
        movsxd rdi, ebx
        test eax, eax
        je speech_LBB0_16
        and word[r12 + 2*rdi + 44], 0
        inc ebx
        dec eax
speech_LBB0_25:
        mov dword[voice+36], eax
        jmp speech_LBB0_13
speech_LBB0_16:
        mov ecx, dword[voice+32]
        mov eax, ecx
        xor edx, edx
        mov esi, 320
        div esi
        mov r9d, dword[voice+28]
        cmp eax, r9d
        jae speech_LBB0_17
        mov r10, qword[voice+8]
        mov r11d, eax
        movsx r8d, word[r10 + 2*r11]
        inc eax
        mov esi, r8d
        cmp eax, r9d
        jae speech_LBB0_28
        movsx esi, word[r10 + 2*r11 + 2]
speech_LBB0_28:
        mov eax, 320
        sub eax, edx
        imul eax, r8d
        imul esi, edx
        add esi, eax
        mov eax, esi
        cdq
        mov esi, 320
        idiv esi
        inc ebx
        mov word[r12 + 2*rdi + 44], ax
        add ecx, 147
        mov dword[voice+32], ecx
        jmp speech_LBB0_13
speech_LBB0_17:
        mov rax, qword[voice+16]
        movzx r14d, byte[rax]
        test r14d, r14d
        je speech_LBB0_29
        call voice_select
        test eax, eax
        js speech_LBB0_19
        jne speech_LBB0_13
        cmp r14d, 59
        ja speech_LBB0_24
        mov eax, 7200
        mov ecx, r14d
        mov rdx, 576548713233645568
        bt rdx, rcx
        jb speech_LBB0_25
speech_LBB0_24:
        cmp r14d, 32
        mov eax, 0
        mov ecx, 1800
        cmove eax, ecx
        jmp speech_LBB0_25
speech_LBB0_29:
        test ebx, ebx
        js speech_LBB0_19
        je speech_LBB0_35
speech_LBB0_31:
        add ebx, ebx
        mov dword[voice+40], ebx
        push 15
        pop r14
speech_LBB0_32:
        mov ecx, ebx
        push 13
        pop rdi
        push 61
        pop rsi
        lea rdx, [voice+44]
        mov r8, r15
        call native_call
        cmp rax, -12
        jne speech_LBB0_33
speech_LBB0_36:
        xor r13d, r13d
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp speech_LBB0_10
speech_LBB0_33:
        mov ecx, dword[voice+40]
        cmp rax, rcx
        jne speech_LBB0_19
        and dword[voice+40], 0
        inc r13d
        jmp speech_LBB0_10
speech_LBB0_35:
        xor r13d, r13d
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        push 15
        pop r14
        jle speech_LBB0_20
        jmp speech_LBB0_36
speech_LBB0_19:
        push 3
        pop rax
        mov r13d, eax
speech_LBB0_20:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
voice_select:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, dword[voice+24]
        lea ecx, [r12 - 5242881]
        push -1
        pop rax
        cmp ecx, -5242869
        jb speech_LBB1_31
        mov r15, qword[voice]
        mov rax, qword[voice+16]
        mov qword[rbp - 64], rax
        lea ebx, [r12 - 8]
        mov qword[rbp - 72], 0
        push 1
        pop rax
        mov qword[rbp - 56], rax
        xor r13d, r13d
speech_LBB1_2:
        cmp r13, rbx
        ja speech_LBB1_30
        cmp r13, 2047
        ja speech_LBB1_30
        mov eax, dword[r15 + r13]
        test rax, rax
        je speech_LBB1_30
        cmp eax, r12d
        jae speech_LBB1_6
        mov r14b, byte[r15 + rax]
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax]
        call cp_lower
        add r13, 8
        cmp r14b, al
        jne speech_LBB1_2
        mov r13d, dword[r15 + r13 - 4]
        test r13, r13
        je speech_LBB1_30
        lea eax, [r12 - 3]
        mov dword[rbp - 56], eax
        xor esi, esi
speech_LBB1_10:
        cmp esi, 255
        ja speech_LBB1_6
        cmp r13, rbx
        ja speech_LBB1_6
        movsxd rax, dword[r15 + r13]
        lea ecx, [rax - 1]
        cmp ecx, dword[rbp - 56]
        jae speech_LBB1_6
        mov r14b, byte[r15 + rax + 1]
        cmp r14b, 1
        push 2
        pop rcx
        mov edx, ecx
        sbb edx, 0
        mov ecx, eax
        mov qword[rbp - 72], rdx
        add rcx, rdx
        cmp byte[r15 + rcx], 0
        jne speech_LBB1_32
        mov al, byte[r15 + rax]
        mov byte[rbp - 41], al
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax]
        mov dword[rbp - 48], esi
        call cp_lower
        mov esi, dword[rbp - 48]
        cmp byte[rbp - 41], al
        jne speech_LBB1_32
        test r14b, r14b
        je speech_LBB1_17
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax + 1]
        call cp_lower
        mov esi, dword[rbp - 48]
        cmp r14b, al
        je speech_LBB1_17
speech_LBB1_32:
        inc esi
        add r13, 8
        jmp speech_LBB1_10
speech_LBB1_17:
        mov esi, dword[r15 + r13 + 4]
        sub r12d, esi
        setb cl
        cmp r12d, 46
        setb dl
        or dl, cl
        je speech_LBB1_18
speech_LBB1_6:
        push -1
        pop rax
        jmp speech_LBB1_31
speech_LBB1_18:
        cmp dword[r15 + rsi], 1179011410
        push -1
        pop rax
        jne speech_LBB1_31
        add r15, rsi
        cmp dword[r15 + 8], 1163280727
        jne speech_LBB1_31
        cmp dword[r15 + 12], 544501094
        jne speech_LBB1_31
        cmp dword[r15 + 16], 18
        jne speech_LBB1_31
        cmp dword[r15 + 20], 65537
        jne speech_LBB1_31
        cmp dword[r15 + 24], 22050
        jne speech_LBB1_31
        cmp byte[r15 + 34], 16
        jne speech_LBB1_31
        cmp byte[r15 + 35], 0
        jne speech_LBB1_31
        cmp dword[r15 + 38], 1635017060
        jne speech_LBB1_31
        mov edx, dword[r15 + 42]
        add r12d, -46
        lea ecx, [rdx - 1]
        cmp ecx, r12d
        jae speech_LBB1_31
        cmp edx, 2000001
        setae cl
        or cl, dl
        test cl, 1
        jne speech_LBB1_31
        add r15, 46
        mov qword[voice+8], r15
        shr edx, 1
        mov dword[voice+28], edx
        and dword[voice+32], 0
        mov eax, dword[rbp - 72]
        mov qword[rbp - 56], rax
speech_LBB1_30:
        mov rax, qword[rbp - 64]
        add rax, qword[rbp - 56]
        mov qword[voice+16], rax
        mov rax, qword[rbp - 72]
speech_LBB1_31:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cp_lower:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 65]
        cmp cl, 26
        setae cl
        cmp al, -112
        setge dl
        test dl, cl
        jne speech_LBB2_2
        or al, 32
        jmp speech_LBB2_5
speech_LBB2_2:
        mov ecx, eax
        and cl, -16
        cmp cl, -112
        jne speech_LBB2_4
        add al, 80
        jmp speech_LBB2_5
speech_LBB2_4:
        cmp al, -16
        movzx ecx, al
        mov eax, 241
        cmovne eax, ecx
speech_LBB2_5:
        pop rbp
        ret
speech_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,83,80,69,69,67,72,47,77,65,82,65,84,46,83,77,80,0
virtual at speech_bss
        align 8
voice:
        rb 2096
assert $ <= 0x1007fc000
end virtual
