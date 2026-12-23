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
        lea rdx, [bcc_L_str_7]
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
        lea rcx, [bcc_L_str_8]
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
        mov qword[_ZL16OpenDialog_Start], rax
        test r14, r14
        setle cl
        test rax, rax
        setle al
        or al, cl
        jne bcc_LBB1_6
        lea rax, [bcc_L_str_2]
        mov qword[_ZL3ofd+9224], rax
        lea rdi, [_ZL3ofd]
        lea rax, [_ZL10DrawWindowv]
        mov qword[_ZL3ofd+9240], rax
        lea rax, [_ZL7filter1]
        mov qword[_ZL3ofd+9232], rax
        call r14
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
        push r14
        push rbx
        push 2
        pop rdi
        push 10
        pop rsi
        push 50
        pop r14
        mov edx, r14d
        call _ZN7KolibriL10DrawButtonEijiiii
        lea rdx, [bcc_L_str_3]
        push 20
        pop rdi
        push 16
        pop rbx
        mov esi, ebx
        call _ZN7KolibriL8DrawTextEiijPKc
        push 3
        pop rdi
        push 70
        pop rsi
        mov edx, r14d
        call _ZN7KolibriL10DrawButtonEijiiii
        lea rdx, [bcc_L_str_4]
        push 80
        pop rdi
        mov esi, ebx
        call _ZN7KolibriL8DrawTextEiijPKc
        push 4
        pop rdi
        push 95
        pop rdx
        mov esi, 130
        call _ZN7KolibriL10DrawButtonEijiiii
        lea rdx, [bcc_L_str_5]
        mov edi, 140
        mov esi, ebx
        call _ZN7KolibriL8DrawTextEiijPKc
        cmp byte[_ZL3ofd+8], 0
        je bcc_LBB3_2
        lea rdx, [_ZL3ofd+8]
        push 10
        pop rdi
        push 40
        pop rsi
        call _ZN7KolibriL8DrawTextEiijPKc
bcc_LBB3_2:
        cmp byte[_ZL3ofd+4104], 0
        je bcc_LBB3_4
        lea rdx, [_ZL3ofd+4104]
        push 10
        pop rdi
        push 55
        pop rsi
        call _ZN7KolibriL8DrawTextEiijPKc
bcc_LBB3_4:
        cmp byte[_ZL3ofd+8200], 0
        je bcc_LBB3_5
        lea rdx, [_ZL3ofd+8200]
        push 10
        pop rdi
        push 70
        pop rsi
        pop rbx
        pop r14
        pop rbp
        jmp _ZN7KolibriL8DrawTextEiijPKc
bcc_LBB3_5:
        pop rbx
        pop r14
        pop rbp
        ret
_ZN7KolibriL10DrawButtonEijiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov eax, dword[_ZN7KolibriL5countE]
        cmp rax, 31
        ja bcc_LBB4_2
        lea ecx, [rax + 1]
        mov dword[_ZN7KolibriL5countE], ecx
        imul rax, rax, 20
        lea rcx, [_ZN7KolibriL7buttonsE]
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], r14d
        mov dword[rax + rcx + 8], 10
        mov dword[rax + rcx + 12], ebx
        mov dword[rax + rcx + 16], 20
bcc_LBB4_2:
        push 10
        pop r15
        push 20
        pop rcx
        mov edi, r14d
        mov esi, r15d
        mov edx, ebx
        mov r8d, 8947848
        call _ZN7KolibriL8DrawRectEiiiij
        lea edx, [rbx - 1]
        push 19
        pop rcx
        mov edi, r14d
        mov esi, r15d
        mov r8d, 16777215
        call _ZN7KolibriL8DrawRectEiiiij
        inc r14d
        add ebx, -2
        push 11
        pop rsi
        push 18
        pop rcx
        mov edi, r14d
        mov edx, ebx
        mov r8d, 15790320
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN7KolibriL8DrawRectEiiiij
_ZN7KolibriL8DrawTextEiijPKc:
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        mov rax, qword[_ZN7KolibriL6screenE]
        shl edi, 16
        or esi, edi
        mov rdi, rax
        mov edx, -2013265920
        pop rbp
        jmp text_to
_Z15KolibriOnButtonlPPv:
        lea rax, [rdi - 5]
        cmp rax, -3
        jae bcc_LBB6_2
        ret
bcc_LBB6_2:
        push rbp
        mov rbp, rsp
        add edi, -2
        mov dword[_ZL3ofd], edi
        lea rdi, [_ZL3ofd]
        call qword[_ZL16OpenDialog_Start]
        cmp eax, 2
        lea rax, [bcc_L_str_6]
        lea rdi, [_ZL6header]
        cmove rdi, rax
        pop rbp
        jmp _ZN7KolibriL16SetWindowCaptionEPKc
_ZN7KolibriL16SetWindowCaptionEPKc:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor eax, eax
bcc_LBB7_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB7_1
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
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
        je bcc_LBB8_26
        mov rdi, qword[_ZN7KolibriL5startE+32]
        call _ZN7KolibriL16SetWindowCaptionEPKc
        movzx eax, word[_ZN7KolibriL5startE+2]
        movzx edx, word[_ZN7KolibriL5startE+6]
        shl edx, 16
        or rdx, rax
        movzx eax, word[_ZN7KolibriL5startE]
        mov ecx, dword[_ZN7KolibriL5startE+4]
        shl ecx, 16
        or rcx, rax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js bcc_LBB8_26
        movzx edi, word[_ZN7KolibriL5startE+2]
        movzx esi, word[_ZN7KolibriL5startE+6]
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB8_26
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
        jne bcc_LBB8_5
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 9502960
        xor ecx, ecx
        call native_call
bcc_LBB8_5:
        push -1
        pop r14
        lea rbx, [_ZN7KolibriL7buttonsE]
bcc_LBB8_6:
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
        jne bcc_LBB8_25
        bt r15d, 25
        jae bcc_LBB8_9
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB8_9:
        bt r15d, 12
        jae bcc_LBB8_15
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
        jle bcc_LBB8_15
        mov r12, rax
        movzx edi, r12w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB8_25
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
        jne bcc_LBB8_14
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB8_15
bcc_LBB8_14:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB8_15:
        test r15b, 1
        je bcc_LBB8_17
        call keyboard_event
        and eax, 16711680
        cmp eax, 65536
        je bcc_LBB8_25
bcc_LBB8_17:
        test r15d, 67108870
        je bcc_LBB8_6
        call pointer_event
        movsx ecx, ax
        mov edx, eax
        sar edx, 16
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        bt eax, 8
        jae bcc_LBB8_6
        mov eax, dword[_ZN7KolibriL5countE]
        imul rax, rax, 20
        xor esi, esi
bcc_LBB8_20:
        cmp rax, rsi
        je bcc_LBB8_6
        mov edi, ecx
        sub edi, dword[rsi + rbx + 4]
        cmp edi, dword[rsi + rbx + 12]
        jae bcc_LBB8_24
        mov edi, edx
        sub edi, dword[rsi + rbx + 8]
        cmp edi, dword[rsi + rbx + 16]
        jb bcc_LBB8_23
bcc_LBB8_24:
        add rsi, 20
        jmp bcc_LBB8_20
bcc_LBB8_23:
        movsxd rdi, dword[rsi + rbx]
        call _Z15KolibriOnButtonlPPv
        jmp bcc_LBB8_6
bcc_LBB8_25:
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB8_26:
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
bcc_LBB11_1:
        cmp r9d, ecx
        je bcc_LBB11_7
        lea r14d, [r9 + rsi]
        mov r11d, edi
        mov ebx, edx
        cmp r14d, dword[rax + 4]
        jge bcc_LBB11_7
bcc_LBB11_3:
        sub ebx, 1
        jb bcc_LBB11_5
        mov r14d, dword[rax]
        cmp r11d, r14d
        jge bcc_LBB11_5
        imul r14d, r10d
        add r14d, r11d
        mov dword[rax + 4*r14 + 8], r8d
        inc r11d
        jmp bcc_LBB11_3
bcc_LBB11_5:
        inc r9d
        inc r10d
        jmp bcc_LBB11_1
bcc_LBB11_7:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL6header:
        db 79,112,101,110,32,68,105,97,108,111,103,0
bcc_L_str:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
bcc_L_str_1:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
bcc_L_str_2:
        db 47,115,121,115,0
        align 4
_ZL7filter1:
        dd 4
        db 84,88,84,0
bcc_L_str_3:
        db 79,112,101,110,0
bcc_L_str_4:
        db 83,97,118,101,0
bcc_L_str_5:
        db 83,101,108,101,99,116,32,102,111,108,100,101,114,0
bcc_L_str_6:
        db 79,112,101,110,32,68,105,97,108,111,103,32,117,110,97,118,97,105,108,97,98,108,101,0
bcc_L_str_7:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
bcc_L_str_8:
        db 108,105,98,95,105,110,105,116,0
align 16
bcc_initial:
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
        align 8
_ZL16OpenDialog_Start:
        rb 8
        align 8
_ZL3ofd:
        rb 9248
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
