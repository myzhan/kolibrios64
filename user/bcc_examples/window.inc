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
        mov rax, 22518169944391690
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
        push rbx
        push rax
        push 2
        pop rdi
        push 10
        pop rbx
        push 40
        pop r14
        mov esi, 16711680
        mov edx, ebx
        mov ecx, r14d
        call _ZN7KolibriL10DrawButtonEijiiii
        push 3
        pop rdi
        push 70
        pop r15
        mov esi, 65280
        mov edx, r15d
        mov ecx, ebx
        call _ZN7KolibriL10DrawButtonEijiiii
        push 4
        pop rdi
        mov esi, 255
        mov edx, r15d
        mov ecx, r14d
        call _ZN7KolibriL10DrawButtonEijiiii
        push 5
        pop rdi
        mov esi, 16776704
        mov edx, ebx
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN7KolibriL10DrawButtonEijiiii
_ZN7KolibriL10DrawButtonEijiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, ecx
        mov r15d, edx
        mov ebx, esi
        mov eax, dword[_ZN7KolibriL5countE]
        cmp rax, 31
        ja bcc_LBB3_2
        lea ecx, [rax + 1]
        mov dword[_ZN7KolibriL5countE], ecx
        imul rax, rax, 20
        lea rcx, [_ZN7KolibriL7buttonsE]
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], r15d
        mov dword[rax + rcx + 8], r14d
        mov rdx, 85899345970
        mov qword[rax + rcx + 12], rdx
bcc_LBB3_2:
        push 50
        pop rdx
        push 20
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov r8d, 8947848
        call _ZN7KolibriL8DrawRectEiiiij
        push 49
        pop rdx
        push 19
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov r8d, 16777215
        call _ZN7KolibriL8DrawRectEiiiij
        inc r15d
        inc r14d
        push 48
        pop rdx
        push 18
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZN7KolibriL8DrawRectEiiiij
_Z15KolibriOnButtonlPPv:
        push rbp
        mov rbp, rsp
        cmp rdi, 2
        je bcc_LBB4_1
        cmp rdi, 5
        je bcc_LBB4_7
        cmp rdi, 4
        je bcc_LBB4_6
        cmp rdi, 3
        jne bcc_LBB4_9
        lea rdi, [bcc_L_str_1]
        jmp bcc_LBB4_8
bcc_LBB4_7:
        lea rdi, [bcc_L_str_3]
        jmp bcc_LBB4_8
bcc_LBB4_6:
        lea rdi, [bcc_L_str_2]
        jmp bcc_LBB4_8
bcc_LBB4_1:
        lea rdi, [bcc_L_str]
bcc_LBB4_8:
        pop rbp
        jmp _ZN7KolibriL16SetWindowCaptionEPKc
bcc_LBB4_9:
        pop rbp
        ret
_ZN7KolibriL16SetWindowCaptionEPKc:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor eax, eax
bcc_LBB5_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB5_1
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
        lea rdi, [_ZL6header]
        call _ZN7KolibriL16SetWindowCaptionEPKc
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 5243015
        mov ecx, 2621450
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        js bcc_LBB6_23
        push 80
        pop rsi
        mov edi, 135
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB6_23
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
bcc_LBB6_3:
        and dword[_ZN7KolibriL5countE], 0
        mov rbx, qword[_ZN7KolibriL6screenE]
        mov edx, dword[rbx]
        mov ecx, dword[rbx + 4]
        xor edi, edi
        xor esi, esi
        mov r8d, 16777215
        call _ZN7KolibriL8DrawRectEiiiij
        call _Z14KolibriOnPaintv
        lea rdi, [rbx + 8]
        mov esi, dword[rbx]
        mov edx, dword[rbx + 4]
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
        jne bcc_LBB6_22
        bt ebx, 25
        jae bcc_LBB6_6
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB6_6:
        bt ebx, 12
        jae bcc_LBB6_12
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
        jle bcc_LBB6_12
        mov r12, rax
        movzx edi, r12w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB6_22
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
        jne bcc_LBB6_11
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB6_12
bcc_LBB6_11:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB6_12:
        test bl, 1
        je bcc_LBB6_14
        call keyboard_event
        and eax, 16711680
        cmp eax, 65536
        je bcc_LBB6_22
bcc_LBB6_14:
        test ebx, 67108870
        je bcc_LBB6_3
        call pointer_event
        movsx ecx, ax
        mov edx, eax
        sar edx, 16
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        bt eax, 8
        jae bcc_LBB6_3
        mov eax, dword[_ZN7KolibriL5countE]
        imul rax, rax, 20
        xor esi, esi
bcc_LBB6_17:
        cmp rax, rsi
        je bcc_LBB6_3
        mov edi, ecx
        sub edi, dword[rsi + r14 + 4]
        cmp edi, dword[rsi + r14 + 12]
        jae bcc_LBB6_21
        mov edi, edx
        sub edi, dword[rsi + r14 + 8]
        cmp edi, dword[rsi + r14 + 16]
        jb bcc_LBB6_20
bcc_LBB6_21:
        add rsi, 20
        jmp bcc_LBB6_17
bcc_LBB6_20:
        movsxd rdi, dword[rsi + r14]
        call _Z15KolibriOnButtonlPPv
        jmp bcc_LBB6_3
bcc_LBB6_22:
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB6_23:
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
        je bcc_LBB7_2
        mov dword[rax], r14d
        mov dword[rax + 4], ebx
bcc_LBB7_2:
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
        je bcc_LBB8_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
bcc_LBB8_1:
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
bcc_LBB9_1:
        cmp r9d, ecx
        je bcc_LBB9_7
        lea r14d, [r9 + rsi]
        mov r11d, edi
        mov ebx, edx
        cmp r14d, dword[rax + 4]
        jge bcc_LBB9_7
bcc_LBB9_3:
        sub ebx, 1
        jb bcc_LBB9_5
        mov r14d, dword[rax]
        cmp r11d, r14d
        jge bcc_LBB9_5
        imul r14d, r10d
        add r14d, r11d
        mov dword[rax + 4*r14 + 8], r8d
        inc r11d
        jmp bcc_LBB9_3
bcc_LBB9_5:
        inc r9d
        inc r10d
        jmp bcc_LBB9_1
bcc_LBB9_7:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL6header:
        db 67,111,108,111,114,115,0
bcc_L_str:
        db 82,101,100,0
bcc_L_str_1:
        db 71,114,101,101,110,0
bcc_L_str_2:
        db 66,108,117,101,0
bcc_L_str_3:
        db 89,101,108,108,111,119,0
align 16
bcc_initial:
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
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
