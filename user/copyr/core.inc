; Generated native x86-64 assembly.
media_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov rbx, rdi
        mov edi, 4325791
        mov esi, 10485920
        call place
        test rax, rax
        js demo_LBB0_51
        lea rax, [canvas]
        mov qword[frame], rax
        xor r12d, r12d
        test rbx, rbx
        je demo_LBB0_19
        movzx ecx, byte[rbx]
demo_LBB0_3:
        mov eax, r12d
        inc r12d
        cmp byte[rbx + rax], 0
        jne demo_LBB0_3
        test rcx, rcx
        je demo_LBB0_16
        lea edx, [rcx + 2]
        lea esi, [r12 - 1]
        cmp edx, esi
        jae demo_LBB0_16
        movzx edx, byte[rbx + rcx + 1]
        add edx, ecx
        add edx, 3
        cmp edx, r12d
        jne demo_LBB0_16
        cmp byte[rbx + 1], 47
        sete dl
        cmp cl, 32
        setb sil
        or sil, dl
        cmp sil, 1
        jne demo_LBB0_16
        cmp ecx, 34
        je demo_LBB0_16
        cmp ecx, 47
        jne demo_LBB0_10
demo_LBB0_16:
        lea rsi, [source]
        mov rdi, rbx
        call path_arg
        mov r12b, 1
        test rax, rax
        je demo_LBB0_19
        lea rsi, [target]
        mov rdi, rax
        call path_arg
        test rax, rax
        je demo_LBB0_19
        cmp byte[rax], 0
        setne r12b
demo_LBB0_19:
        push 66
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 415
        mov r8d, 14540253
        call rect
        push 12
        pop rax
        push 105
        pop r14
        mov r13d, eax
        mov ebx, eax
demo_LBB0_20:
        cmp ebx, 44
        je demo_LBB0_21
        lea r15d, [rbx - 3]
        mov edi, r14d
        mov esi, r15d
        mov edx, 290
        mov ecx, r13d
        mov r8d, 7829367
        call rect
        mov edi, r14d
        mov esi, r15d
        mov edx, 289
        push 11
        pop rcx
        mov r8d, 16777215
        call rect
        lea esi, [rbx - 2]
        push 106
        pop rdi
        mov edx, 288
        push 10
        pop rcx
        mov r8d, 15461355
        call rect
        cmp ebx, 12
        lea rdx, [demo_L_str]
        lea rax, [demo_L_str_1]
        cmove rdx, rax
        lea r15, [target]
        lea rax, [source]
        cmove r15, rax
        push 25
        pop rdi
        mov esi, ebx
        xor ecx, ecx
        push 13
        pop r8
        call draw_text
        push 109
        pop rdi
        mov esi, ebx
        mov rdx, r15
        xor ecx, ecx
        push 47
        pop r8
        call draw_text
        add ebx, 16
        jmp demo_LBB0_20
demo_LBB0_21:
        push 66
        pop rsi
        mov edi, 415
        call present
        test r12b, r12b
        je demo_LBB0_23
        lea rdx, [demo_L_str_2]
        jmp demo_LBB0_44
demo_LBB0_23:
        cmp byte[source], 0
        je demo_LBB0_24
        cmp byte[target], 0
        je demo_LBB0_26
        lea rsi, [source]
        push 8
        pop rdi
        lea rdx, [rbp - 176]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -3
        jne demo_LBB0_29
        lea rdx, [demo_L_str_5]
        jmp demo_LBB0_44
demo_LBB0_24:
        lea rdx, [demo_L_str_3]
        jmp demo_LBB0_44
demo_LBB0_26:
        lea rdx, [demo_L_str_4]
        jmp demo_LBB0_44
demo_LBB0_29:
        test rax, rax
        js demo_LBB0_30
        test byte[rbp - 168], 16
        jne demo_LBB0_32
        lea rdx, [source]
        lea rcx, [target]
        push 11
        pop rdi
        push 22
        pop rsi
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je demo_LBB0_42
        cmp rax, -5
        je demo_LBB0_41
        cmp rax, -3
        je demo_LBB0_40
        test rax, rax
        je demo_LBB0_37
        cmp rax, -2
        jne demo_LBB0_43
        lea rdx, [demo_L_str_9]
        jmp demo_LBB0_44
demo_LBB0_30:
        lea rdx, [demo_L_str_6]
        jmp demo_LBB0_44
demo_LBB0_32:
        lea rdx, [demo_L_str_7]
demo_LBB0_44:
        push 20
        pop rdi
        push 46
        pop rsi
        push 60
        pop r8
        mov ecx, 16711680
        call draw_text
        push 66
        pop rsi
        mov edi, 415
        call present
        push 15
        pop rbx
        push 3
        pop r14
        push -1
        pop r15
demo_LBB0_45:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        test r12b, 1
        je demo_LBB0_47
        call key_event
        test ax, ax
        jns demo_LBB0_51
demo_LBB0_47:
        test r12b, 2
        je demo_LBB0_45
        call click_event
        movzx ecx, ax
        add ecx, -105
        cmp ecx, 289
        ja demo_LBB0_45
        shr eax, 16
        lea ecx, [rax - 9]
        cmp ecx, 12
        jb demo_LBB0_51
        add eax, -25
        cmp eax, 11
        ja demo_LBB0_45
demo_LBB0_51:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB0_10:
        xor edx, edx
        lea rsi, [source]
demo_LBB0_11:
        cmp rcx, rdx
        je demo_LBB0_12
        mov dil, byte[rbx + rdx + 1]
        mov byte[rdx + rsi], dil
        inc rdx
        jmp demo_LBB0_11
demo_LBB0_12:
        lea rdx, [rbx + rcx]
        add rdx, 2
        add rcx, 2
        xor esi, esi
        lea rdi, [target]
demo_LBB0_13:
        lea r8, [rcx + rsi]
        cmp r8, rax
        jae demo_LBB0_14
        mov r8b, byte[rdx + rsi]
        mov byte[rsi + rdi], r8b
        inc rsi
        jmp demo_LBB0_13
demo_LBB0_14:
        xor r12d, r12d
        jmp demo_LBB0_19
demo_LBB0_41:
        lea rdx, [demo_L_str_11]
        jmp demo_LBB0_44
demo_LBB0_37:
        lea rdx, [demo_L_str_8]
        jmp demo_LBB0_44
demo_LBB0_40:
        lea rdx, [demo_L_str_10]
        jmp demo_LBB0_44
demo_LBB0_43:
        lea rdx, [demo_L_str_13]
        jmp demo_LBB0_44
demo_LBB0_42:
        lea rdx, [demo_L_str_12]
        jmp demo_LBB0_44
rect:
        push rbp
        mov rbp, rsp
        mov esi, esi
        mov edi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1660
        lea rdx, [rdx + 4*rdi]
        add rdx, qword[frame]
        xor esi, esi
demo_LBB1_1:
        cmp rsi, rax
        je demo_LBB1_6
        xor edi, edi
demo_LBB1_3:
        cmp rcx, rdi
        je demo_LBB1_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp demo_LBB1_3
demo_LBB1_4:
        inc rsi
        add rdx, 1660
        jmp demo_LBB1_1
demo_LBB1_6:
        pop rbp
        ret
draw_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15, rdx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        mov ecx, r12d
        mov edx, r13d
        imul rcx, rcx, 1660
        lea rcx, [rcx + 4*rdx]
demo_LBB2_1:
        cmp byte[r15], 0
        je demo_LBB2_11
        sub ebx, 1
        jb demo_LBB2_11
        mov rdx, rcx
        xor esi, esi
demo_LBB2_4:
        cmp rsi, 9
        je demo_LBB2_12
        lea rdi, [rax + rsi]
        mov r8, qword[frame]
        add r8, rdx
        xor r9d, r9d
demo_LBB2_6:
        cmp r9, 6
        je demo_LBB2_7
        movzx r10d, byte[r15]
        lea r10, [r10 + 8*r10]
        movzx r10d, byte[rdi + r10]
        bt r10d, r9d
        jae demo_LBB2_10
        mov dword[r8 + 4*r9], r14d
demo_LBB2_10:
        inc r9
        jmp demo_LBB2_6
demo_LBB2_7:
        inc rsi
        add rdx, 1660
        jmp demo_LBB2_4
demo_LBB2_12:
        inc r15
        add rcx, 24
        jmp demo_LBB2_1
demo_LBB2_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
path_arg:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        call skip_space
        xor ecx, ecx
demo_LBB3_1:
        movzx edx, byte[rax]
        cmp edx, 34
        je demo_LBB3_12
        test edx, edx
        je demo_LBB3_10
        test ecx, ecx
        jne demo_LBB3_6
        cmp edx, 9
        je demo_LBB3_8
        cmp edx, 32
        je demo_LBB3_8
demo_LBB3_6:
        mov byte[rbx], dl
        inc rbx
        jmp demo_LBB3_7
demo_LBB3_12:
        xor ecx, 1
demo_LBB3_7:
        inc rax
        jmp demo_LBB3_1
demo_LBB3_10:
        mov byte[rbx], 0
        test ecx, ecx
        je demo_LBB3_9
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
demo_LBB3_8:
        mov byte[rbx], 0
demo_LBB3_9:
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp skip_space
skip_space:
        push rbp
        mov rbp, rsp
        mov rax, rdi
demo_LBB4_1:
        movzx ecx, byte[rax]
        cmp ecx, 32
        je demo_LBB4_3
        cmp ecx, 9
        jne demo_LBB4_4
demo_LBB4_3:
        inc rax
        jmp demo_LBB4_1
demo_LBB4_4:
        pop rbp
        ret
demo_L_str:
        db 68,69,83,84,73,78,65,84,73,79,78,58,0
demo_L_str_1:
        db 83,79,85,82,67,69,58,0
demo_L_str_2:
        db 73,110,118,97,108,105,100,32,112,97,116,104,32,97,114,103,117,109,101,110,116,115,0
demo_L_str_3:
        db 80,97,116,104,32,116,111,32,115,111,117,114,99,101,32,105,115,32,110,111,116,32,103,105,118,101,110,33,33,33,0
demo_L_str_4:
        db 80,97,116,104,32,116,111,32,100,101,115,116,105,110,97,116,105,111,110,32,105,115,32,110,111,116,32,103,105,118,101,110,33,33,33,0
demo_L_str_5:
        db 40,114,101,97,100,41,32,102,105,108,101,32,110,111,116,32,102,111,117,110,100,0
demo_L_str_6:
        db 40,114,101,97,100,41,32,117,110,107,110,111,119,110,32,101,114,114,111,114,0
demo_L_str_7:
        db 40,114,101,97,100,41,32,115,111,117,114,99,101,32,105,115,32,97,32,100,105,114,101,99,116,111,114,121,0
demo_L_str_8:
        db 83,117,99,99,101,115,115,33,0
demo_L_str_9:
        db 40,119,114,105,116,101,41,32,110,111,32,115,112,97,99,101,32,111,114,32,109,101,109,111,114,121,0
demo_L_str_10:
        db 40,119,114,105,116,101,41,32,102,105,108,101,32,110,111,116,32,102,111,117,110,100,0
demo_L_str_11:
        db 40,119,114,105,116,101,41,32,97,99,99,101,115,115,32,100,101,110,105,101,100,0
demo_L_str_12:
        db 40,119,114,105,116,101,41,32,102,105,108,101,32,98,117,115,121,0
demo_L_str_13:
        db 40,119,114,105,116,101,41,32,99,111,112,121,32,102,97,105,108,101,100,0
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 16
canvas:
        rb 109560
        align 8
frame:
        dq 0
        align 16
target:
        rb 4096
        align 16
source:
        rb 4096
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
