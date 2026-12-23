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
        mov rax, 61924666694696970
        mov qword[rdi], rax
        mov dword[rdi + 12], 16777215
        mov word[rdi + 8], 52
        lea rax, [_ZL6header]
        mov qword[rdi + 32], rax
        mov al, 1
        pop rbp
        ret
_Z14KolibriOnPaintv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        push 2
        pop rdi
        push 10
        pop rsi
        call _ZN7KolibriL10DrawButtonEijiiii
        lea rdx, [bcc_L_str]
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
        call _ZN7KolibriL10DrawButtonEijiiii
        lea rdx, [bcc_L_str_1]
        push 80
        pop rdi
        mov esi, ebx
        call _ZN7KolibriL8DrawTextEiijPKc
        mov r15, qword[f_data]
        test r15, r15
        je bcc_LBB2_15
        push 45
        pop rsi
        mov r12d, 9217
        push 10
        pop rbx
        lea r14, [rbp - 352]
bcc_LBB2_2:
        mov al, byte[r15]
        test al, al
        je bcc_LBB2_15
        lea r13d, [rsi + 9]
        mov rcx, qword[_ZN7KolibriL6screenE]
        cmp r13d, dword[rcx + 4]
        ja bcc_LBB2_15
        xor ecx, ecx
bcc_LBB2_5:
        mov edx, ecx
        cmp al, 13
        ja bcc_LBB2_7
        movzx edi, al
        bt r12d, edi
        jb bcc_LBB2_10
bcc_LBB2_7:
        lea edi, [rcx + 1]
        cmp edi, 299
        ja bcc_LBB2_9
        mov byte[rbp + rdx - 352], al
        mov ecx, edi
bcc_LBB2_9:
        mov al, byte[r15 + 1]
        inc r15
        jmp bcc_LBB2_5
bcc_LBB2_10:
        mov byte[rbp + rdx - 352], 0
        mov edi, ebx
        mov rdx, r14
        call _ZN7KolibriL8DrawTextEiijPKc
bcc_LBB2_11:
        movzx eax, byte[r15]
        cmp eax, 13
        je bcc_LBB2_13
        cmp eax, 10
        jne bcc_LBB2_14
bcc_LBB2_13:
        inc r15
        jmp bcc_LBB2_11
bcc_LBB2_14:
        mov esi, r13d
        jmp bcc_LBB2_2
bcc_LBB2_15:
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZN7KolibriL10DrawButtonEijiiii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov eax, dword[_ZN7KolibriL5countE]
        cmp rax, 31
        ja bcc_LBB3_2
        lea ecx, [rax + 1]
        mov dword[_ZN7KolibriL5countE], ecx
        imul rax, rax, 20
        lea rcx, [_ZN7KolibriL7buttonsE]
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], ebx
        mov rdx, 214748364810
        mov qword[rax + rcx + 8], rdx
        mov dword[rax + rcx + 16], 20
bcc_LBB3_2:
        push 10
        pop r14
        push 50
        pop rdx
        push 20
        pop rcx
        mov edi, ebx
        mov esi, r14d
        mov r8d, 8947848
        call _ZN7KolibriL8DrawRectEiiiij
        push 49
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
        push 48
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
        mov rcx, rdx
        mov rax, qword[_ZN7KolibriL6screenE]
        shl edi, 16
        movzx esi, si
        or esi, edi
        mov rdi, rax
        mov edx, -2013265920
        pop rbp
        jmp text_to
_Z15KolibriOnButtonlPPv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rax, [rdi - 4]
        cmp rax, -2
        jae bcc_LBB5_1
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bcc_LBB5_1:
        mov r14, rdi
        cmp rdi, 2
        lea rax, [bcc_L_str_2]
        lea rsi, [bcc_L_str_3]
        cmove rsi, rax
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js bcc_LBB5_12
        mov rbx, rax
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        lea r15, [bcc_L_str_6]
        cmp rax, 1048576
        ja bcc_LBB5_10
        mov r12, rax
        lea rdx, [rax + 1]
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle bcc_LBB5_10
        mov r13, rax
        push 7
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne bcc_LBB5_9
        push 5
        pop rdi
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call native_call
        cmp rax, r12
        jne bcc_LBB5_9
        mov rdx, qword[f_data]
        test rdx, rdx
        je bcc_LBB5_8
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
bcc_LBB5_8:
        cmp r14, 2
        mov qword[f_data], r13
        mov byte[r13 + r12], 0
        lea rax, [bcc_L_str]
        lea r15, [bcc_L_str_1]
        cmove r15, rax
        jmp bcc_LBB5_10
bcc_LBB5_12:
        cmp r14, 2
        lea rax, [bcc_L_str_4]
        lea rdi, [bcc_L_str_5]
        cmove rdi, rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZN7KolibriL16SetWindowCaptionEPKc
bcc_LBB5_9:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
bcc_LBB5_10:
        mov rdi, r15
        call _ZN7KolibriL16SetWindowCaptionEPKc
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
_ZN7KolibriL16SetWindowCaptionEPKc:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor eax, eax
bcc_LBB6_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB6_1
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
_Z14KolibriOnClosePPv:
        mov rdx, qword[f_data]
        test rdx, rdx
        je bcc_LBB7_2
        push rbp
        mov rbp, rsp
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[f_data], 0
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
        mov edx, 14418220
        mov ecx, 2621450
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        js bcc_LBB8_23
        mov edi, 300
        mov esi, 220
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB8_23
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push -1
        pop r15
        lea r14, [_ZN7KolibriL7buttonsE]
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
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        jne bcc_LBB8_22
        bt ebx, 25
        jae bcc_LBB8_6
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB8_6:
        bt ebx, 12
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
        mov r12, rax
        movzx edi, r12w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB8_22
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
        jne bcc_LBB8_11
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB8_12
bcc_LBB8_11:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB8_12:
        test bl, 1
        je bcc_LBB8_14
        call keyboard_event
        and eax, 16711680
        cmp eax, 65536
        je bcc_LBB8_22
bcc_LBB8_14:
        test ebx, 67108870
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
        sub edi, dword[rsi + r14 + 4]
        cmp edi, dword[rsi + r14 + 12]
        jae bcc_LBB8_21
        mov edi, edx
        sub edi, dword[rsi + r14 + 8]
        cmp edi, dword[rsi + r14 + 16]
        jb bcc_LBB8_20
bcc_LBB8_21:
        add rsi, 20
        jmp bcc_LBB8_17
bcc_LBB8_20:
        movsxd rdi, dword[rsi + r14]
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
        db 70,105,108,101,32,111,112,101,110,0
bcc_L_str:
        db 49,46,116,120,116,0
bcc_L_str_1:
        db 50,46,116,120,116,0
bcc_L_str_2:
        db 47,83,89,83,47,66,67,67,51,50,47,70,73,76,69,95,79,80,69,78,47,49,46,84,88,84,0
bcc_L_str_3:
        db 47,83,89,83,47,66,67,67,51,50,47,70,73,76,69,95,79,80,69,78,47,50,46,84,88,84,0
bcc_L_str_4:
        db 69,114,114,111,114,32,111,112,101,110,32,102,105,108,101,32,39,49,46,116,120,116,39,0
bcc_L_str_5:
        db 69,114,114,111,114,32,111,112,101,110,32,102,105,108,101,32,39,50,46,116,120,116,39,0
bcc_L_str_6:
        db 69,114,114,111,114,32,114,101,97,100,105,110,103,32,102,105,108,101,0
align 16
bcc_initial:
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
        align 8
f_data:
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
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
