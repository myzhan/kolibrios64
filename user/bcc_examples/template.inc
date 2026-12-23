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
        mov rax, 140737660186787850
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
        pop rbp
        ret
_Z15KolibriOnButtonlPPv:
        push rbp
        mov rbp, rsp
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
        lea rdx, [_ZL6header]
        push 13
        pop rbx
        push 35
        pop rsi
        push 22
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 31
        pop rsi
        mov edx, 32768500
        mov ecx, 2621450
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        js bcc_LBB4_23
        mov edi, 500
        mov esi, 500
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB4_23
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 15
        pop r14
        push -1
        pop r15
bcc_LBB4_3:
        mov rdi, qword[_ZN7KolibriL6screenE]
        mov esi, dword[rdi]
        mov edx, dword[rdi + 4]
        add rdi, 8
        test esi, esi
        mov eax, 0
        cmovg eax, esi
        test edx, edx
        mov ecx, 0
        cmovg ecx, edx
        xor r8d, r8d
        xor r9d, r9d
bcc_LBB4_4:
        cmp r9d, ecx
        je bcc_LBB4_9
        mov r10, rax
        mov r11d, r8d
bcc_LBB4_6:
        sub r10, 1
        jb bcc_LBB4_7
        mov ebx, r11d
        mov dword[rdi + 4*rbx], 16777215
        inc r11d
        jmp bcc_LBB4_6
bcc_LBB4_7:
        inc r9d
        add r8d, esi
        jmp bcc_LBB4_4
bcc_LBB4_9:
        call blit
        mov esi, dword[_ZN7KolibriL2mbE]
        and esi, 1
        shl esi, 26
        or rsi, 33560599
        mov rdi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        jne bcc_LBB4_22
        bt r12d, 25
        jae bcc_LBB4_12
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB4_12:
        bt r12d, 12
        jae bcc_LBB4_18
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
        jle bcc_LBB4_18
        mov rbx, rax
        movzx edi, bx
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB4_22
        mov r13, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, rbx
        call native_call
        cmp rax, rbx
        jne bcc_LBB4_17
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB4_18
bcc_LBB4_17:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB4_18:
        test r12b, 1
        je bcc_LBB4_20
        call keyboard_event
        and eax, 16711680
        cmp eax, 65536
        je bcc_LBB4_22
bcc_LBB4_20:
        test r12d, 67108870
        je bcc_LBB4_3
        call pointer_event
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        jmp bcc_LBB4_3
bcc_LBB4_22:
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB4_23:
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
        je bcc_LBB5_2
        mov dword[rax], r14d
        mov dword[rax + 4], ebx
bcc_LBB5_2:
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
        align 16
_ZL6header:
        db 98,99,99,51,50,32,112,114,111,103,114,97,109,32,116,101,109,112,108,97,116,101,0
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
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
