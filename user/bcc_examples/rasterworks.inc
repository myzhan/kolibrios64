; Generated native x86-64 assembly.
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
bcc_LBB0_1:
        cmp rdx, rcx
        je bcc_LBB0_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp bcc_LBB0_1
bcc_LBB0_2:
        pop rbp
        ret
_Z14KolibriOnStartRN7Kolibri10TStartDataEPPv:
        push rbp
        mov rbp, rsp
        mov rax, 84442664864317450
        mov qword[rdi], rax
        mov dword[rdi + 12], 13684944
        mov word[rdi + 8], 51
        lea rax, [_ZL6header]
        mov qword[rdi + 32], rax
        mov edi, 589832
        call _ZN7KolibriL5AllocEm
        mov qword[buffi], rax
        test rax, rax
        je bcc_LBB1_2
        mov rcx, 1099511628544
        mov qword[rax], rcx
bcc_LBB1_2:
        test rax, rax
        setne al
        pop rbp
        ret
_ZN7KolibriL5AllocEm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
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
_Z14KolibriOnPaintv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rdi, qword[_ZN7KolibriL6screenE]
        lea rcx, [bcc_L_str]
        mov esi, 655365
        mov edx, -1207959552
        call text_to
        cmp qword[buffi], 0
        je bcc_LBB3_12
        lea rdi, [bcc_L_str_1]
        push -1
        pop rsi
        call countUTF8Z
        mov ebx, eax
        push 8
        pop rax
        mov rcx, qword[buffi]
bcc_LBB3_2:
        cmp rax, 589832
        je bcc_LBB3_4
        mov byte[rcx + rax], -1
        inc rax
        jmp bcc_LBB3_2
bcc_LBB3_4:
        mov rdi, qword[buffi]
        mov dword[rsp], 199704
        lea r14, [bcc_L_str_1]
        xor r15d, r15d
        xor esi, esi
        xor edx, edx
        mov rcx, r14
        mov r8d, ebx
        mov r9d, -16777216
        call drawText
        mov rdi, qword[buffi]
        mov dword[rsp], 16976920
        push 32
        pop rdx
        xor esi, esi
        mov rcx, r14
        mov r8d, ebx
        mov r9d, -16777216
        call drawText
        mov rdi, qword[buffi]
        mov dword[rsp], 33754136
        push 64
        pop rdx
        xor esi, esi
        mov rcx, r14
        mov r8d, ebx
        mov r9d, -16777216
        call drawText
        mov rdi, qword[buffi]
        mov dword[rsp], 67308568
        push 96
        pop rdx
        xor esi, esi
        mov rcx, r14
        mov r8d, ebx
        mov r9d, -16777216
        call drawText
        mov rdi, qword[buffi]
        mov dword[rsp], 134417432
        xor esi, esi
        mov edx, 128
        mov rcx, r14
        mov r8d, ebx
        mov r9d, -16777216
        call drawText
        mov rdi, qword[buffi]
        mov dword[rsp], 251860008
        xor esi, esi
        mov edx, 160
        mov rcx, r14
        mov r8d, ebx
        mov r9d, -16777216
        call drawText
        mov rax, qword[buffi]
        push 25
        pop rcx
        mov rdx, qword[_ZN7KolibriL6screenE]
        push 10
        pop rsi
        push 5
        pop rdi
bcc_LBB3_5:
        cmp r15, 256
        je bcc_LBB3_12
        lea r8, [r15 + 25]
        movsxd r9, dword[rdx + 4]
        cmp r8, r9
        jge bcc_LBB3_12
        mov r8d, edi
        mov r9, rsi
        xor r10d, r10d
bcc_LBB3_8:
        cmp r9, 2314
        je bcc_LBB3_10
        lea rbx, [r10 + 5]
        movsxd r11, dword[rdx]
        cmp rbx, r11
        jge bcc_LBB3_10
        movzx ebx, word[rax + r9 - 2]
        movzx r14d, byte[rax + r9]
        shl r14d, 16
        or r14d, ebx
        imul r11d, ecx
        add r11d, r8d
        mov dword[rdx + 4*r11 + 8], r14d
        inc r10
        add r9, 3
        inc r8d
        jmp bcc_LBB3_8
bcc_LBB3_10:
        inc r15
        add rax, 2304
        inc ecx
        jmp bcc_LBB3_5
bcc_LBB3_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z14KolibriOnClosePPv:
        mov rdi, qword[buffi]
        test rdi, rdi
        je bcc_LBB4_2
        push rbp
        mov rbp, rsp
        call _ZN7KolibriL4FreeEPv
        and qword[buffi], 0
        pop rbp
bcc_LBB4_2:
        mov al, 1
        ret
_ZN7KolibriL4FreeEPv:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je bcc_LBB5_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
bcc_LBB5_1:
        pop rbp
        ret
bcc_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdi, [_ZN7KolibriL5startE]
        call _Z14KolibriOnStartRN7Kolibri10TStartDataEPPv
        push 1
        pop rbx
        test al, al
        je bcc_LBB6_28
        xor eax, eax
        mov rdx, qword[_ZN7KolibriL5startE+32]
bcc_LBB6_2:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB6_2
        push 13
        pop r14
        push 35
        pop rsi
        mov rdi, r14
        xor r8d, r8d
        call native_call
        movzx eax, word[_ZN7KolibriL5startE+2]
        movzx edx, word[_ZN7KolibriL5startE+6]
        shl edx, 16
        or rdx, rax
        movzx eax, word[_ZN7KolibriL5startE]
        mov ecx, dword[_ZN7KolibriL5startE+4]
        shl ecx, 16
        or rcx, rax
        push 31
        pop rsi
        mov rdi, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        js bcc_LBB6_28
        movzx edi, word[_ZN7KolibriL5startE+2]
        movzx esi, word[_ZN7KolibriL5startE+6]
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB6_28
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp word[_ZN7KolibriL5startE+8], 51
        jne bcc_LBB6_7
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 9502960
        xor ecx, ecx
        call native_call
bcc_LBB6_7:
        push 15
        pop rbx
        push -1
        pop r14
bcc_LBB6_8:
        mov rax, qword[_ZN7KolibriL6screenE]
        mov ecx, dword[rax]
        mov edx, dword[rax + 4]
        mov esi, dword[_ZN7KolibriL5startE+12]
        test ecx, ecx
        mov edi, 0
        cmovg edi, ecx
        test edx, edx
        mov r8d, 0
        cmovle edx, r8d
        xor r8d, r8d
        xor r9d, r9d
bcc_LBB6_9:
        cmp r9d, edx
        je bcc_LBB6_14
        mov r10, rdi
        mov r11d, r8d
bcc_LBB6_11:
        sub r10, 1
        jb bcc_LBB6_12
        mov r15d, r11d
        mov dword[rax + 4*r15 + 8], esi
        inc r11d
        jmp bcc_LBB6_11
bcc_LBB6_12:
        inc r9d
        add r8d, ecx
        jmp bcc_LBB6_9
bcc_LBB6_14:
        call _Z14KolibriOnPaintv
        mov rax, qword[_ZN7KolibriL6screenE]
        lea rdi, [rax + 8]
        mov esi, dword[rax]
        mov edx, dword[rax + 4]
        call blit
        mov esi, dword[_ZN7KolibriL2mbE]
        and esi, 1
        shl esi, 26
        or rsi, 33560599
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        mov rax, -9223372036854775792
        test r15, rax
        jne bcc_LBB6_27
        bt r15d, 25
        jae bcc_LBB6_17
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB6_17:
        bt r15d, 12
        jae bcc_LBB6_23
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle bcc_LBB6_23
        mov r12, rax
        movzx edi, r12w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB6_27
        mov r13, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r12
        call native_call
        cmp rax, r12
        jne bcc_LBB6_22
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB6_23
bcc_LBB6_22:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB6_23:
        test r15b, 1
        je bcc_LBB6_25
        call keyboard_event
        and eax, 16711680
        cmp eax, 65536
        je bcc_LBB6_27
bcc_LBB6_25:
        test r15d, 67108870
        je bcc_LBB6_8
        call pointer_event
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        jmp bcc_LBB6_8
bcc_LBB6_27:
        call _Z14KolibriOnClosePPv
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB6_28:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZN7KolibriL7surfaceEjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        lea eax, [4*r14]
        mov edi, esi
        imul rdi, rax
        add rdi, 8
        call _ZN7KolibriL5AllocEm
        test rax, rax
        je bcc_LBB7_2
        mov dword[rax], r14d
        mov dword[rax + 4], ebx
bcc_LBB7_2:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
_ZL6header:
        db 82,97,115,116,101,114,119,111,114,107,115,32,101,120,97,109,112,108,101,0
bcc_L_str:
        db 208,161,208,184,209,129,209,130,208,181,208,188,208,189,209,139,208,185,32,209,136,209,128,208,184,209,132,209,130,32,56,120,49,54,0
bcc_L_str_1:
        db 208,159,209,128,208,184,208,188,208,181,209,128,32,209,128,208,176,208,177,208,190,209,130,209,139,0
align 16
bcc_initial:
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
        align 8
buffi:
        dq 0
        align 8
_ZN7KolibriL5startE:
        rb 40
        align 8
_ZN7KolibriL6screenE:
        rb 8
        align 4
_ZN7KolibriL2mbE:
        rb 4
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
