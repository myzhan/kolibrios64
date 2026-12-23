; Generated native x86-64 assembly.
example_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 6160512
        mov ecx, 6553700
        xor r8d, r8d
        call native_call
        test rax, rax
        js binclock_LBB0_1
        lea rdx, [binclock_L_str]
        push 13
        pop rbx
        push 35
        pop rsi
        push 8
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 20
        pop r13
        mov r12d, 255
        mov r15b, 10
binclock_LBB0_4:
        call paint
binclock_LBB0_5:
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js binclock_LBB0_7
        mov rbx, rax
        mov ecx, ebx
        shr ecx, 16
        movzx eax, cl
        and ecx, r12d
        div r15b
        movzx eax, al
        imul esi, eax, 6
        and esi, r12d
        add esi, ecx
        push 22
        pop rdi
        call draw_bcd_num
        mov ecx, ebx
        shr ecx, 8
        movzx eax, cl
        and ecx, r12d
        div r15b
        movzx eax, al
        imul esi, eax, 6
        and esi, r12d
        add esi, ecx
        push 48
        pop rdi
        call draw_bcd_num
        mov ecx, ebx
        and ecx, r12d
        movzx eax, bl
        div r15b
        movzx eax, al
        imul esi, eax, 6
        and esi, r12d
        add esi, ecx
        push 74
        pop rdi
        call draw_bcd_num
binclock_LBB0_7:
        mov edi, 128
        push 94
        pop rsi
        call present
        xor ebx, ebx
        mov esi, 2065
        push 15
        pop rdi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne binclock_LBB0_2
        test r14b, 1
        je binclock_LBB0_10
        call key_event
binclock_LBB0_10:
        bt r14d, 11
        jb binclock_LBB0_4
        jmp binclock_LBB0_5
binclock_LBB0_1:
        push 1
        pop rbx
binclock_LBB0_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
paint:
        push rbp
        mov rbp, rsp
        push 94
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 128
        mov r8d, 128
        call bar
        push 20
        pop rdi
        push 26
        pop rsi
        push 78
        pop rdx
        push 50
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp bar
bar:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        movsxd rsi, esi
        movsxd rcx, ecx
        mov rdi, rsi
        shl rdi, 9
        lea r9, [rdi + 4*rax]
        lea rdi, [frame]
        add rdi, r9
binclock_LBB2_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jge binclock_LBB2_5
        jmp binclock_LBB2_2
binclock_LBB2_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
binclock_LBB2_2:
        cmp r10, rdx
        jb binclock_LBB2_4
        inc rsi
        add rdi, 512
        jmp binclock_LBB2_1
binclock_LBB2_5:
        pop rbp
        ret
draw_bcd_num:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        shr esi, 4
        and esi, 15
        call draw_box_group
        add r14d, 12
        and ebx, 15
        mov edi, r14d
        mov esi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp draw_box_group
draw_box_group:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, esi
        mov dword[rbp - 48], edi
        mov r13d, r14d
        or r13b, 48
        mov byte[rbp - 41], 0
        push 28
        pop r15
        push 3
        pop rbx
        push 10
        pop r12
binclock_LBB4_1:
        cmp r15d, 76
        je binclock_LBB4_2
        bt r14d, ebx
        mov r8d, 16711680
        mov eax, 1060864
        cmovae r8d, eax
        mov edi, dword[rbp - 48]
        mov esi, r15d
        mov edx, r12d
        mov ecx, r12d
        call bar
        add r15d, 12
        dec ebx
        jmp binclock_LBB4_1
binclock_LBB4_2:
        push 76
        pop rsi
        push 10
        pop rcx
        mov ebx, dword[rbp - 48]
        mov edi, ebx
        mov edx, ecx
        mov r8d, 8388608
        call bar
        call glyphs
        mov ecx, ebx
        lea rdx, [frame]
        lea rcx, [rdx + 4*rcx]
        add rcx, 40456
        lea rdx, [rbp - 42]
binclock_LBB4_3:
        test r13b, r13b
        je binclock_LBB4_12
        movzx esi, r13b
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rcx
        xor r8d, r8d
binclock_LBB4_5:
        cmp r8, 9
        je binclock_LBB4_14
        xor r9d, r9d
binclock_LBB4_7:
        cmp r9, 6
        je binclock_LBB4_8
        movzx r10d, byte[rsi + r8]
        bt r10d, r9d
        jae binclock_LBB4_11
        mov dword[rdi + 4*r9], 16777215
binclock_LBB4_11:
        inc r9
        jmp binclock_LBB4_7
binclock_LBB4_8:
        inc r8
        add rdi, 512
        jmp binclock_LBB4_5
binclock_LBB4_14:
        mov r13b, byte[rdx + 1]
        inc rdx
        add rcx, 24
        jmp binclock_LBB4_3
binclock_LBB4_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
binclock_L_str:
        db 66,105,110,67,108,111,99,107,0
virtual at example_bss

end virtual
