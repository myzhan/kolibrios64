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
        mov rax, 56295167159173130
        mov qword[rdi], rax
        mov dword[rdi + 12], 16777215
        mov word[rdi + 8], 51
        lea rax, [_ZL6header]
        mov qword[rdi + 32], rax
        mov al, 1
        pop rbp
        ret
        align 16
bcc_LCPI2_0:
        dd 2
        dd 10
        dd 10
        dd 50
_Z14KolibriOnPaintv:
        mov eax, dword[_ZN7KolibriL5countE]
        cmp rax, 31
        ja bcc_LBB2_2
        lea ecx, [rax + 1]
        mov dword[_ZN7KolibriL5countE], ecx
        imul rax, rax, 20
        lea rcx, [_ZN7KolibriL7buttonsE]
        movaps xmm0, dqword[bcc_LCPI2_0]
        movups dqword[rax + rcx], xmm0
        mov dword[rax + rcx + 16], 20
bcc_LBB2_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 10
        pop rbx
        push 50
        pop rdx
        push 20
        pop rcx
        mov edi, ebx
        mov esi, ebx
        mov r8d, 8947848
        call _ZN7KolibriL8DrawRectEiiiij
        push 49
        pop rdx
        push 19
        pop rcx
        mov edi, ebx
        mov esi, ebx
        mov r8d, 16777215
        call _ZN7KolibriL8DrawRectEiiiij
        push 11
        pop rdi
        push 48
        pop rdx
        push 18
        pop rcx
        mov esi, edi
        mov r8d, 15790320
        call _ZN7KolibriL8DrawRectEiiiij
        mov rdi, qword[_ZN7KolibriL6screenE]
        lea rcx, [bcc_L_str]
        mov esi, 1310736
        mov edx, -2013265920
        call text_to
        mov rax, qword[img_d]
        test rax, rax
        je bcc_LBB2_11
        mov rdi, qword[img_w]
        mov ecx, dword[img_h]
        mov rdx, qword[_ZN7KolibriL6screenE]
        xor esi, esi
        test edi, edi
        mov r8d, 0
        cmovg r8d, edi
        movsxd rdi, edi
        test ecx, ecx
        cmovle ecx, esi
        add rax, 2
        lea rdi, [rdi + 2*rdi]
        lea r8, [r8 + 2*r8]
        push 40
        pop r9
bcc_LBB2_4:
        cmp rsi, rcx
        je bcc_LBB2_11
        lea r10, [rsi + 40]
        movsxd r11, dword[rdx + 4]
        cmp r10, r11
        jge bcc_LBB2_11
        mov r10d, ebx
        xor r11d, r11d
        xor r14d, r14d
bcc_LBB2_7:
        cmp r8, r11
        je bcc_LBB2_9
        lea r12, [r14 + 10]
        movsxd r15, dword[rdx]
        cmp r12, r15
        jge bcc_LBB2_9
        movzx r12d, word[rax + r11 - 2]
        movzx r13d, byte[rax + r11]
        shl r13d, 16
        or r13d, r12d
        imul r15d, r9d
        add r15d, r10d
        mov dword[rdx + 4*r15 + 8], r13d
        inc r14
        add r11, 3
        inc r10d
        jmp bcc_LBB2_7
bcc_LBB2_9:
        inc rsi
        add rax, rdi
        inc r9d
        jmp bcc_LBB2_4
bcc_LBB2_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z15KolibriOnButtonlPPv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        cmp rdi, 2
        jne bcc_LBB3_21
        lea rsi, [bcc_L_str_1]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[_ZZL8FileOpenPKcE1f.0], rax
        test rax, rax
        jns bcc_LBB3_3
        lea rsi, [bcc_L_str_4]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[_ZZL8FileOpenPKcE1f.0], rax
        test rax, rax
        js bcc_LBB3_22
bcc_LBB3_3:
        xor r14d, r14d
        push 7
        pop rbx
        push 2
        pop rcx
        mov rdi, rbx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rsi, qword[_ZZL8FileOpenPKcE1f.0]
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        neg rax
        mov r15d, 0
        sbb r15, r15
        or r15, r12
        mov ebx, 0
        jle bcc_LBB3_13
        mov rdi, r15
        call _ZN7KolibriL5AllocEm
        test rax, rax
        je bcc_LBB3_5
        mov r14, rax
        mov rsi, qword[_ZZL8FileOpenPKcE1f.0]
        xor ebx, ebx
        push 5
        pop rdi
        mov rdx, rax
        mov rcx, r15
        xor r8d, r8d
        call native_call
        cmp rax, r15
        jne bcc_LBB3_13
        lea r12, [rbp - 56]
        mov qword[r12], r14
        and qword[r12 + 8], 0
        mov dword[r12 + 16], 1
        mov dword[r12 + 20], r15d
        mov rdi, r12
        call START
        mov rbx, qword[r12 + 8]
        cmp dword[r12 + 16], 0
        sete al
        test rbx, rbx
        setne cl
        and cl, al
        cmp cl, 1
        jne bcc_LBB3_11
        cmp dword[rbx + 12], 24
        jne bcc_LBB3_11
        cmp dword[rbx + 24], 0
        jne bcc_LBB3_11
        mov eax, dword[rbx + 4]
        mov ecx, dword[rbx + 8]
        imul rcx, rax
        lea rax, [rcx + 2*rcx]
        mov ecx, dword[rbx + 32]
        cmp rax, rcx
        je bcc_LBB3_13
bcc_LBB3_11:
        mov rdi, rbx
        call _ZN7KolibriL4FreeEPv
        jmp bcc_LBB3_12
bcc_LBB3_5:
        xor r14d, r14d
bcc_LBB3_12:
        xor ebx, ebx
bcc_LBB3_13:
        mov rsi, qword[_ZZL8FileOpenPKcE1f.0]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r14
        call _ZN7KolibriL4FreeEPv
        test rbx, rbx
        je bcc_LBB3_14
        mov edi, dword[rbx + 32]
        call _ZN7KolibriL5AllocEm
        test rax, rax
        je bcc_LBB3_20
        mov r14, rax
        mov eax, dword[rbx + 28]
        add rax, rbx
        xor ecx, ecx
bcc_LBB3_17:
        mov edx, dword[rbx + 32]
        cmp rcx, rdx
        jae bcc_LBB3_19
        mov dl, byte[rax + rcx]
        mov byte[r14 + rcx], dl
        inc rcx
        jmp bcc_LBB3_17
bcc_LBB3_19:
        mov rdi, qword[img_d]
        call _ZN7KolibriL4FreeEPv
        mov qword[img_d], r14
        mov eax, dword[rbx + 4]
        mov qword[img_w], rax
        mov eax, dword[rbx + 8]
        mov qword[img_h], rax
        lea rdi, [bcc_L_str_1]
        call _ZN7KolibriL16SetWindowCaptionEPKc
bcc_LBB3_20:
        mov rdi, rbx
        call _ZN7KolibriL4FreeEPv
        jmp bcc_LBB3_21
bcc_LBB3_14:
        lea rdi, [bcc_L_str_3]
        call _ZN7KolibriL16SetWindowCaptionEPKc
bcc_LBB3_21:
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
bcc_LBB3_22:
        lea rdi, [bcc_L_str_2]
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZN7KolibriL16SetWindowCaptionEPKc
_ZN7KolibriL16SetWindowCaptionEPKc:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor eax, eax
bcc_LBB4_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB4_1
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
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
_ZN7KolibriL4FreeEPv:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je bcc_LBB6_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
bcc_LBB6_1:
        pop rbp
        ret
_Z14KolibriOnClosePPv:
        mov rdi, qword[img_d]
        test rdi, rdi
        je bcc_LBB7_2
        push rbp
        mov rbp, rsp
        call _ZN7KolibriL4FreeEPv
        and qword[img_d], 0
        pop rbp
bcc_LBB7_2:
        mov al, 1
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
        lea rdi, [_ZL6header]
        call _ZN7KolibriL16SetWindowCaptionEPKc
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 13107480
        mov ecx, 2621450
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        js bcc_LBB8_23
        mov edi, 280
        mov esi, 200
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB8_23
        push 13
        pop rbx
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 9502960
        mov rdi, rbx
        xor ecx, ecx
        call native_call
        push -1
        pop r12
        lea r15, [_ZN7KolibriL7buttonsE]
bcc_LBB8_3:
        and dword[_ZN7KolibriL5countE], 0
        mov rax, qword[_ZN7KolibriL6screenE]
        mov edx, dword[rax]
        mov ecx, dword[rax + 4]
        xor edi, edi
        xor esi, esi
        mov r8d, 16777215
        call _ZN7KolibriL8DrawRectEiiiij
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
        push 15
        pop rdi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne bcc_LBB8_22
        bt r14d, 25
        jae bcc_LBB8_6
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB8_6:
        bt r14d, 12
        jae bcc_LBB8_12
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
        jle bcc_LBB8_12
        mov r13, rax
        movzx edi, r13w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB8_22
        mov rbx, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r13
        call native_call
        cmp rax, r13
        jne bcc_LBB8_11
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], rbx
        jmp bcc_LBB8_12
bcc_LBB8_11:
        mov rdi, rbx
        call _ZN7KolibriL4FreeEPv
bcc_LBB8_12:
        test r14b, 1
        je bcc_LBB8_14
        call keyboard_event
        and eax, 16711680
        cmp eax, 65536
        je bcc_LBB8_22
bcc_LBB8_14:
        test r14d, 67108870
        je bcc_LBB8_3
        call pointer_event
        movsx ecx, ax
        mov edx, eax
        sar edx, 16
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        bt eax, 8
        jae bcc_LBB8_3
        mov eax, dword[_ZN7KolibriL5countE]
        imul rax, rax, 20
        xor esi, esi
bcc_LBB8_17:
        cmp rax, rsi
        je bcc_LBB8_3
        mov edi, ecx
        sub edi, dword[rsi + r15 + 4]
        cmp edi, dword[rsi + r15 + 12]
        jae bcc_LBB8_21
        mov edi, edx
        sub edi, dword[rsi + r15 + 8]
        cmp edi, dword[rsi + r15 + 16]
        jb bcc_LBB8_20
bcc_LBB8_21:
        add rsi, 20
        jmp bcc_LBB8_17
bcc_LBB8_20:
        movsxd rdi, dword[rsi + r15]
        call _Z15KolibriOnButtonlPPv
        jmp bcc_LBB8_3
bcc_LBB8_22:
        call _Z14KolibriOnClosePPv
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB8_23:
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
        je bcc_LBB9_2
        mov dword[rax], r14d
        mov dword[rax + 4], ebx
bcc_LBB9_2:
        pop rbx
        pop r14
        pop rbp
        ret
_ZN7KolibriL8DrawRectEiiiij:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, qword[_ZN7KolibriL6screenE]
        xor r9d, r9d
        test edx, edx
        cmovle edx, r9d
        test ecx, ecx
        cmovle ecx, r9d
        mov r10d, esi
bcc_LBB10_1:
        cmp r9d, ecx
        je bcc_LBB10_7
        lea r14d, [r9 + rsi]
        mov r11d, edi
        mov ebx, edx
        cmp r14d, dword[rax + 4]
        jge bcc_LBB10_7
bcc_LBB10_3:
        sub ebx, 1
        jb bcc_LBB10_5
        mov r14d, dword[rax]
        cmp r11d, r14d
        jge bcc_LBB10_5
        imul r14d, r10d
        add r14d, r11d
        mov dword[rax + 4*r14 + 8], r8d
        inc r11d
        jmp bcc_LBB10_3
bcc_LBB10_5:
        inc r9d
        inc r10d
        jmp bcc_LBB10_1
bcc_LBB10_7:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL6header:
        db 73,109,97,103,101,0
bcc_L_str:
        db 79,112,101,110,0
bcc_L_str_1:
        db 49,46,112,110,103,0
bcc_L_str_2:
        db 69,114,114,111,114,32,111,112,101,110,32,102,105,108,101,32,39,49,46,112,110,103,39,0
bcc_L_str_3:
        db 73,110,118,97,108,105,100,32,49,46,112,110,103,0
bcc_L_str_4:
        db 47,83,89,83,47,66,67,67,51,50,47,76,73,66,73,77,71,95,49,47,49,46,80,78,71,0
align 16
bcc_initial:
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
        align 8
img_d:
        dq 0
        align 8
img_w:
        dq 0
        align 8
img_h:
        dq 0
        align 8
_ZN7KolibriL6screenE:
        rb 8
        align 4
_ZN7KolibriL2mbE:
        rb 4
        align 4
_ZN7KolibriL5countE:
        rb 4
        align 16
_ZN7KolibriL7buttonsE:
        rb 640
        align 8
_ZZL8FileOpenPKcE1f.0:
        rb 8
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
