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
        push r15
        push r14
        push r12
        push rbx
        mov rax, 90072164373626890
        mov qword[rdi], rax
        mov dword[rdi + 12], 16777215
        mov word[rdi + 8], 51
        lea rax, [_ZL6header]
        mov qword[rdi + 32], rax
        lea rdx, [bcc_L_str_5]
        xor ebx, ebx
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[_ZL7library], rax
        test rax, rax
        jle bcc_LBB1_6
        lea rcx, [bcc_L_str_6]
        xor ebx, ebx
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        jle bcc_LBB1_6
        call rax
        test eax, eax
        je bcc_LBB1_4
        xor ebx, ebx
        jmp bcc_LBB1_6
bcc_LBB1_4:
        mov rdx, qword[_ZL7library]
        lea rcx, [bcc_L_str]
        xor ebx, ebx
        push 10
        pop r15
        push 29
        pop r12
        mov rdi, r15
        mov rsi, r12
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rdx, qword[_ZL7library]
        lea rcx, [bcc_L_str_1]
        mov rdi, r15
        mov rsi, r12
        xor r8d, r8d
        call native_call
        mov qword[_ZL17ColorDialog_Start], rax
        test r14, r14
        setle cl
        test rax, rax
        setle al
        or al, cl
        jne bcc_LBB1_6
        lea rax, [_ZL10DrawWindowv]
        mov qword[_ZL4cold+64], rax
        lea rdi, [_ZL4cold]
        call r14
        mov eax, 16777215
        mov qword[_ZL6color3], rax
        mov qword[_ZL6color2], rax
        mov qword[_ZL6color1], rax
        mov bl, 1
bcc_LBB1_6:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL10DrawWindowv:
        push rbp
        mov rbp, rsp
        and dword[_ZN7KolibriL5countE], 0
        mov rax, qword[_ZN7KolibriL6screenE]
        mov edx, dword[rax]
        mov ecx, dword[rax + 4]
        mov r8d, dword[_ZN7KolibriL5startE+12]
        xor edi, edi
        xor esi, esi
        call _ZN7KolibriL8DrawRectEiiiij
        call _Z14KolibriOnPaintv
        mov rax, qword[_ZN7KolibriL6screenE]
        lea rdi, [rax + 8]
        mov esi, dword[rax]
        mov edx, dword[rax + 4]
        pop rbp
        jmp blit
_Z14KolibriOnPaintv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 2
        pop rdi
        push 10
        pop rbx
        mov esi, ebx
        call _ZN7KolibriL10DrawButtonEijiiii
        lea rsi, [bcc_L_str_2]
        push 20
        pop rdi
        call _ZN7KolibriL8DrawTextEiijPKc
        push 3
        pop rdi
        push 80
        pop r14
        mov esi, r14d
        call _ZN7KolibriL10DrawButtonEijiiii
        lea rsi, [bcc_L_str_3]
        push 90
        pop rdi
        call _ZN7KolibriL8DrawTextEiijPKc
        push 4
        pop rdi
        mov esi, 150
        call _ZN7KolibriL10DrawButtonEijiiii
        lea rsi, [bcc_L_str_4]
        mov edi, 160
        call _ZN7KolibriL8DrawTextEiijPKc
        mov r8d, dword[_ZL6color1]
        push 40
        pop r15
        push 61
        pop r12
        push 100
        pop r13
        mov edi, ebx
        mov esi, r15d
        mov edx, r12d
        mov ecx, r13d
        call _ZN7KolibriL8DrawRectEiiiij
        mov r8d, dword[_ZL6color2]
        mov edi, r14d
        mov esi, r15d
        mov edx, r12d
        mov ecx, r13d
        call _ZN7KolibriL8DrawRectEiiiij
        mov r8d, dword[_ZL6color3]
        mov edi, 150
        mov esi, r15d
        mov edx, r12d
        mov ecx, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN7KolibriL8DrawRectEiiiij
_ZN7KolibriL10DrawButtonEijiiii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov eax, dword[_ZN7KolibriL5countE]
        cmp rax, 31
        ja bcc_LBB4_2
        lea ecx, [rax + 1]
        mov dword[_ZN7KolibriL5countE], ecx
        imul rax, rax, 20
        lea rcx, [_ZN7KolibriL7buttonsE]
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], ebx
        mov rdx, 257698037770
        mov qword[rax + rcx + 8], rdx
        mov dword[rax + rcx + 16], 20
bcc_LBB4_2:
        push 10
        pop r14
        push 60
        pop rdx
        push 20
        pop rcx
        mov edi, ebx
        mov esi, r14d
        mov r8d, 8947848
        call _ZN7KolibriL8DrawRectEiiiij
        push 59
        pop rdx
        push 19
        pop rcx
        mov edi, ebx
        mov esi, r14d
        mov r8d, 16777215
        call _ZN7KolibriL8DrawRectEiiiij
        inc ebx
        push 11
        pop rsi
        push 58
        pop rdx
        push 18
        pop rcx
        mov edi, ebx
        mov r8d, 15790320
        pop rbx
        pop r14
        pop rbp
        jmp _ZN7KolibriL8DrawRectEiiiij
_ZN7KolibriL8DrawTextEiijPKc:
        push rbp
        mov rbp, rsp
        mov rcx, rsi
        mov rax, qword[_ZN7KolibriL6screenE]
        shl edi, 16
        lea esi, [rdi + 16]
        mov rdi, rax
        mov edx, -2013265920
        pop rbp
        jmp text_to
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
bcc_LBB6_1:
        cmp r9d, ecx
        je bcc_LBB6_7
        lea r14d, [r9 + rsi]
        mov r11d, edi
        mov ebx, edx
        cmp r14d, dword[rax + 4]
        jge bcc_LBB6_7
bcc_LBB6_3:
        sub ebx, 1
        jb bcc_LBB6_5
        mov r14d, dword[rax]
        cmp r11d, r14d
        jge bcc_LBB6_5
        imul r14d, r10d
        add r14d, r11d
        mov dword[rax + 4*r14 + 8], r8d
        inc r11d
        jmp bcc_LBB6_3
bcc_LBB6_5:
        inc r9d
        inc r10d
        jmp bcc_LBB6_1
bcc_LBB6_7:
        pop rbx
        pop r14
        pop rbp
        ret
_Z15KolibriOnButtonlPPv:
        push rbp
        mov rbp, rsp
        cmp rdi, 4
        je bcc_LBB7_7
        cmp rdi, 3
        je bcc_LBB7_5
        cmp rdi, 2
        jne bcc_LBB7_10
        lea rdi, [_ZL4cold]
        call qword[_ZL17ColorDialog_Start]
        cmp dword[_ZL4cold+4], 1
        jne bcc_LBB7_10
        lea rax, [_ZL6color1]
        jmp bcc_LBB7_9
bcc_LBB7_5:
        lea rdi, [_ZL4cold]
        call qword[_ZL17ColorDialog_Start]
        cmp dword[_ZL4cold+4], 1
        jne bcc_LBB7_10
        lea rax, [_ZL6color2]
        jmp bcc_LBB7_9
bcc_LBB7_7:
        lea rdi, [_ZL4cold]
        call qword[_ZL17ColorDialog_Start]
        cmp dword[_ZL4cold+4], 1
        jne bcc_LBB7_10
        lea rax, [_ZL6color3]
bcc_LBB7_9:
        mov ecx, dword[_ZL4cold+12]
        mov qword[rax], rcx
bcc_LBB7_10:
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
        je bcc_LBB8_28
        xor eax, eax
        mov rdx, qword[_ZN7KolibriL5startE+32]
bcc_LBB8_2:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB8_2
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
        js bcc_LBB8_28
        movzx edi, word[_ZN7KolibriL5startE+2]
        movzx esi, word[_ZN7KolibriL5startE+6]
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB8_28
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
        jne bcc_LBB8_7
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 9502960
        xor ecx, ecx
        call native_call
bcc_LBB8_7:
        push -1
        pop r14
        lea rbx, [_ZN7KolibriL7buttonsE]
bcc_LBB8_8:
        call _ZL10DrawWindowv
        mov esi, dword[_ZN7KolibriL2mbE]
        and esi, 1
        shl esi, 26
        or rsi, 33560599
        push 15
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        mov rax, -9223372036854775792
        test r15, rax
        jne bcc_LBB8_27
        bt r15d, 25
        jae bcc_LBB8_11
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB8_11:
        bt r15d, 12
        jae bcc_LBB8_17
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
        jle bcc_LBB8_17
        mov r12, rax
        movzx edi, r12w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB8_27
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
        jne bcc_LBB8_16
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB8_17
bcc_LBB8_16:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB8_17:
        test r15b, 1
        je bcc_LBB8_19
        call keyboard_event
        and eax, 16711680
        cmp eax, 65536
        je bcc_LBB8_27
bcc_LBB8_19:
        test r15d, 67108870
        je bcc_LBB8_8
        call pointer_event
        movsx ecx, ax
        mov edx, eax
        sar edx, 16
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        bt eax, 8
        jae bcc_LBB8_8
        mov eax, dword[_ZN7KolibriL5countE]
        imul rax, rax, 20
        xor esi, esi
bcc_LBB8_22:
        cmp rax, rsi
        je bcc_LBB8_8
        mov edi, ecx
        sub edi, dword[rsi + rbx + 4]
        cmp edi, dword[rsi + rbx + 12]
        jae bcc_LBB8_26
        mov edi, edx
        sub edi, dword[rsi + rbx + 8]
        cmp edi, dword[rsi + rbx + 16]
        jb bcc_LBB8_25
bcc_LBB8_26:
        add rsi, 20
        jmp bcc_LBB8_22
bcc_LBB8_25:
        movsxd rdi, dword[rsi + rbx]
        call _Z15KolibriOnButtonlPPv
        jmp bcc_LBB8_8
bcc_LBB8_27:
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB8_28:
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
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        lea eax, [4*r14]
        mov edx, esi
        imul rdx, rax
        add rdx, 8
        xor r15d, r15d
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovns r15, rax
        test r15, r15
        je bcc_LBB9_2
        mov dword[rax], r14d
        mov dword[rax + 4], ebx
bcc_LBB9_2:
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZN7KolibriL4FreeEPv:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je bcc_LBB10_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
bcc_LBB10_1:
        pop rbp
        ret
_ZL6header:
        db 67,111,108,111,114,32,68,105,97,108,111,103,0
bcc_L_str:
        db 67,111,108,111,114,68,105,97,108,111,103,95,105,110,105,116,0
bcc_L_str_1:
        db 67,111,108,111,114,68,105,97,108,111,103,95,115,116,97,114,116,0
bcc_L_str_2:
        db 67,111,108,111,114,32,49,0
bcc_L_str_3:
        db 67,111,108,111,114,32,50,0
bcc_L_str_4:
        db 67,111,108,111,114,32,51,0
bcc_L_str_5:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
bcc_L_str_6:
        db 108,105,98,95,105,110,105,116,0
align 16
bcc_initial:
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
        align 8
_ZL17ColorDialog_Start:
        rb 8
        align 8
_ZL4cold:
        rb 72
        align 8
_ZL6color3:
        rb 8
        align 8
_ZL6color2:
        rb 8
        align 8
_ZL6color1:
        rb 8
        align 8
_ZN7KolibriL5startE:
        rb 40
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
_ZL7library:
        rb 8
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
