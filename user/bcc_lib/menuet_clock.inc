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
        js menuet_clock_LBB0_1
        lea rdx, [menuet_clock_L_str]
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
        mov r13, -9223372036854775792
        mov ebx, 255
        mov r14b, 10
menuet_clock_LBB0_4:
        call paint
menuet_clock_LBB0_5:
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js menuet_clock_LBB0_7
        mov r15, rax
        mov ecx, r15d
        shr ecx, 16
        movzx eax, cl
        and ecx, ebx
        div r14b
        movzx eax, al
        imul esi, eax, 6
        and esi, ebx
        add esi, ecx
        push 22
        pop rdi
        call draw_bcd_num
        mov ecx, r15d
        shr ecx, 8
        movzx eax, cl
        and ecx, ebx
        div r14b
        movzx eax, al
        imul esi, eax, 6
        and esi, ebx
        add esi, ecx
        push 48
        pop rdi
        call draw_bcd_num
        mov ecx, r15d
        and ecx, ebx
        movzx eax, r15b
        div r14b
        movzx eax, al
        imul esi, eax, 6
        and esi, ebx
        add esi, ecx
        push 74
        pop rdi
        call draw_bcd_num
menuet_clock_LBB0_7:
        mov edi, 128
        push 94
        pop rsi
        call present
        xor r15d, r15d
        push 10
        pop rdi
        push 4
        pop rsi
        push 20
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov esi, 2065
        push 15
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, r13
        jne menuet_clock_LBB0_2
        mov r12, rax
        test r12b, 1
        je menuet_clock_LBB0_10
        call key_event
menuet_clock_LBB0_10:
        bt r12d, 11
        jb menuet_clock_LBB0_4
        jmp menuet_clock_LBB0_5
menuet_clock_LBB0_1:
        push 1
        pop r15
menuet_clock_LBB0_2:
        mov eax, r15d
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
        lea rdx, [menuet_clock_L_str]
        push 3
        pop rdi
        mov esi, edi
        call write_text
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
menuet_clock_LBB2_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jge menuet_clock_LBB2_5
        jmp menuet_clock_LBB2_2
menuet_clock_LBB2_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
menuet_clock_LBB2_2:
        cmp r10, rdx
        jb menuet_clock_LBB2_4
        inc rsi
        add rdi, 512
        jmp menuet_clock_LBB2_1
menuet_clock_LBB2_5:
        pop rbp
        ret
write_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14d, esi
        mov r15d, edi
        call glyphs
        mov ecx, r14d
        mov edx, r15d
        shl rcx, 9
        lea rdx, [rcx + 4*rdx]
        lea rcx, [frame]
        add rcx, rdx
menuet_clock_LBB3_1:
        movzx edx, byte[rbx]
        test rdx, rdx
        je menuet_clock_LBB3_10
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rcx
        xor edi, edi
menuet_clock_LBB3_3:
        cmp rdi, 9
        je menuet_clock_LBB3_11
        xor r8d, r8d
menuet_clock_LBB3_5:
        cmp r8, 6
        je menuet_clock_LBB3_6
        movzx r9d, byte[rdx + rdi]
        bt r9d, r8d
        jae menuet_clock_LBB3_9
        mov dword[rsi + 4*r8], 16777215
menuet_clock_LBB3_9:
        inc r8
        jmp menuet_clock_LBB3_5
menuet_clock_LBB3_6:
        inc rdi
        add rsi, 512
        jmp menuet_clock_LBB3_3
menuet_clock_LBB3_11:
        inc rbx
        add rcx, 24
        jmp menuet_clock_LBB3_1
menuet_clock_LBB3_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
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
        mov ebx, edi
        mov eax, r14d
        or al, 48
        mov byte[rbp - 42], al
        mov byte[rbp - 41], 0
        push 28
        pop r15
        push 3
        pop r13
        push 10
        pop r12
menuet_clock_LBB5_1:
        cmp r15d, 76
        je menuet_clock_LBB5_2
        bt r14d, r13d
        mov r8d, 16711680
        mov eax, 1060864
        cmovae r8d, eax
        mov edi, ebx
        mov esi, r15d
        mov edx, r12d
        mov ecx, r12d
        call bar
        add r15d, 12
        dec r13d
        jmp menuet_clock_LBB5_1
menuet_clock_LBB5_2:
        push 76
        pop rsi
        push 10
        pop rcx
        mov edi, ebx
        mov edx, ecx
        mov r8d, 8388608
        call bar
        add ebx, 2
        push 79
        pop rsi
        lea rdx, [rbp - 42]
        mov edi, ebx
        call write_text
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
menuet_clock_L_str:
        db 66,105,110,67,108,111,99,107,0
virtual at example_bss

end virtual
