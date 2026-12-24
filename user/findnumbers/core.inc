; Generated native x86-64 assembly.
next_random:
        push rbp
        mov rbp, rsp
        imul eax, dword[rng], 1103515245
        add eax, 12345
        mov dword[rng], eax
        shr eax, 16
        and eax, 32767
        xor edx, edx
        idiv edi
        mov eax, edx
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, edx
        push 100
        pop r8
        mov eax, edx
        cdq
        idiv r8d
        add al, 48
        mov byte[rbp - 4], al
        push 10
        pop r9
        mov eax, ecx
        cdq
        idiv r9d
        mov r8d, edx
        cdq
        idiv r9d
        add dl, 48
        mov byte[rbp - 3], dl
        add r8b, 48
        mov byte[rbp - 2], r8b
        mov byte[rbp - 1], 0
        cmp ecx, 99
        jg cmm_LBB1_2
        mov byte[rbp - 4], dl
        mov byte[rbp - 3], r8b
        mov byte[rbp - 2], 0
cmm_LBB1_2:
        lea rdx, [rbp - 4]
        call WriteText
        add rsp, 16
        pop rbp
        ret
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test rdx, rdx
        setne cl
        mov qword[rbp - 48], rsi
        cmp esi, dword[frame_h]
        mov r15d, edi
        setl dil
        mov eax, dword[frame_w]
        cmp r15d, eax
        setl sil
        and sil, dil
        and sil, cl
        cmp sil, 1
        jne cmm_LBB2_12
        push 1
        pop r12
cmm_LBB2_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB2_12
        cmp r15d, eax
        jge cmm_LBB2_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 56], rax
        xor esi, esi
        mov qword[rbp - 64], rdx
cmm_LBB2_5:
        cmp rsi, 9
        je cmm_LBB2_13
        mov rax, qword[rbp - 56]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 72], rsi
        lea r13d, [rax + rsi]
        xor r14d, r14d
cmm_LBB2_7:
        cmp r14d, 6
        je cmm_LBB2_8
        bt ebx, r14d
        jae cmm_LBB2_11
        lea edi, [r15 + r14]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        xor r8d, r8d
        call DrawBar
cmm_LBB2_11:
        inc r14d
        jmp cmm_LBB2_7
cmm_LBB2_8:
        mov rsi, qword[rbp - 72]
        inc rsi
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB2_5
cmm_LBB2_13:
        inc rdx
        add r15d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB2_2
cmm_LBB2_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
new_game:
        push rbp
        mov rbp, rsp
        push rbx
        mov dword[find], 10
        mov ecx, dword[rng]
        xor esi, esi
        mov di, 81
        push 1
        pop r8
        lea r9, [values]
        xor r10d, r10d
        xor r11d, r11d
cmm_LBB3_1:
        cmp r11, 81
        je cmm_LBB3_7
cmm_LBB3_2:
        imul ecx, ecx, 1103515245
        add ecx, 12345
        mov eax, ecx
        shr eax, 16
        and eax, 32767
        xor edx, edx
        div di
        add edx, 10
        movzx eax, dx
        xor ebx, ebx
        mov edx, r8d
cmm_LBB3_3:
        cmp r10, rbx
        je cmm_LBB3_5
        cmp dword[rbx + r9], eax
        cmove edx, esi
        add rbx, 4
        jmp cmm_LBB3_3
cmm_LBB3_5:
        test edx, edx
        je cmm_LBB3_2
        mov dword[r9 + 4*r11], eax
        inc r11
        add r10, 4
        jmp cmm_LBB3_1
cmm_LBB3_7:
        mov dword[rng], ecx
        pop rbx
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 280
        mov ecx, 343
        mov r8d, 14483420
        call DrawBar
        push 13
        pop rsi
        push 1
        pop rbx
        xor edi, edi
        mov edx, 271
        mov ecx, ebx
        mov r8d, 851724
        call DrawBar
        xor edi, edi
        mov esi, 285
        mov edx, 271
        mov ecx, ebx
        mov r8d, 851724
        call DrawBar
        xor edi, edi
        mov esi, 299
        mov edx, 271
        mov ecx, ebx
        mov r8d, 851724
        call DrawBar
        cmp dword[find], 90
        jg cmm_LBB4_2
        lea rdx, [cmm_L_str]
        push 2
        pop rbx
        push 4
        pop rsi
        mov edi, ebx
        call WriteText
        lea rdx, [cmm_L_str_1]
        mov edi, ebx
        mov esi, 289
        call WriteText
        mov edx, dword[find]
        push 116
        pop rdi
        mov esi, 289
        call number
        lea rdx, [cmm_L_str_2]
        mov edi, 156
        mov esi, 289
        call WriteText
        push 91
        pop rdx
        sub edx, dword[find]
        mov edi, 252
        mov esi, 289
        call number
        jmp cmm_LBB4_3
cmm_LBB4_2:
        lea rdx, [cmm_L_str_3]
        push 70
        pop rdi
        push 100
        pop rsi
        call WriteText
cmm_LBB4_3:
        mov ebx, dword[cmm_count]
        xor r14d, r14d
        lea r15, [values]
        lea r12, [cmm_buttons]
cmm_LBB4_4:
        cmp r14, 81
        je cmm_LBB4_17
        mov edx, dword[r15 + 4*r14]
        cmp edx, dword[find]
        jl cmm_LBB4_16
        movzx eax, r14b
        mov cl, 9
        div cl
        mov r10d, ebx
        movzx ecx, ah
        imul edi, ecx, 30
        lea ecx, [rdi + 1]
        movzx eax, al
        imul esi, eax, 30
        lea r8d, [rsi + 15]
        lea rax, [r14 + 1073742324]
        lea r11, [cmm_buttons+16]
        xor r9d, r9d
cmm_LBB4_7:
        cmp r10, r9
        je cmm_LBB4_10
        mov r13d, dword[r11]
        cmp rax, r13
        je cmm_LBB4_11
        inc r9
        add r11, 20
        jmp cmm_LBB4_7
cmm_LBB4_10:
        mov r9d, r10d
cmm_LBB4_11:
        cmp r9d, 512
        je cmm_LBB4_15
        cmp r9d, ebx
        jne cmm_LBB4_14
        inc ebx
        mov dword[cmm_count], ebx
cmm_LBB4_14:
        mov r9d, r9d
        imul r9, r9, 20
        mov dword[r9 + r12], ecx
        mov dword[r9 + r12 + 4], r8d
        mov rcx, 124554051613
        mov qword[r9 + r12 + 8], rcx
        mov dword[r9 + r12 + 16], eax
cmm_LBB4_15:
        add edi, 12
        add esi, 26
        call number
cmm_LBB4_16:
        inc r14
        jmp cmm_LBB4_4
cmm_LBB4_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawBar:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB5_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB5_5
        jmp cmm_LBB5_2
cmm_LBB5_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB5_2:
        cmp r11, rdx
        jl cmm_LBB5_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB5_1
cmm_LBB5_5:
        mov byte[cmm_dirty], 1
        pop rbx
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call new_game
        lea rdx, [cmm_L_str_4]
        push 13
        pop rbx
        push 35
        pop rsi
        push 11
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 22479128
        mov ecx, 11534636
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB6_24
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r15
        lea r12, [cmm_buttons]
cmm_LBB6_2:
        call draw
cmm_LBB6_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB6_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB6_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB6_7:
        xor eax, eax
        cmp dword[cmm_count], 0
        setne al
        lea rsi, [2*rax + 2065]
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_24
        mov r13, rax
        test r13b, 16
        jne cmm_LBB6_24
        bt r13d, 11
        jb cmm_LBB6_2
        test r13b, 2
        je cmm_LBB6_21
        mov edi, r15d
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB6_12
cmm_LBB6_21:
        test r13b, 1
        je cmm_LBB6_3
        call cmm_box_event
        mov rcx, 1095216660480
        and rax, rcx
        mov rcx, 257698037760
        cmp rax, rcx
        jne cmm_LBB6_3
        jmp cmm_LBB6_23
cmm_LBB6_12:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[cmm_count]
        imul rdx, rdx, 20
cmm_LBB6_13:
        test rdx, rdx
        je cmm_LBB6_21
        mov esi, ecx
        sub esi, dword[rdx + r12 - 20]
        cmp esi, dword[rdx + r12 - 12]
        jae cmm_LBB6_16
        mov esi, eax
        sub esi, dword[rdx + r12 - 16]
        cmp esi, dword[rdx + r12 - 8]
        jb cmm_LBB6_17
cmm_LBB6_16:
        add rdx, -20
        jmp cmm_LBB6_13
cmm_LBB6_17:
        mov eax, dword[rdx + r12 - 4]
        cmp ax, 1
        je cmm_LBB6_24
        mov ecx, eax
        add ecx, -501
        cmp cx, 79
        ja cmm_LBB6_3
        movzx eax, ax
        add eax, -500
        lea rcx, [values]
        mov eax, dword[rcx + 4*rax]
        cmp eax, dword[find]
        jne cmm_LBB6_3
        inc eax
        mov dword[find], eax
        jmp cmm_LBB6_2
cmm_LBB6_4:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB6_2
cmm_LBB6_23:
        call new_game
        jmp cmm_LBB6_2
cmm_LBB6_24:
        call ExitProcess
ExitProcess:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_L_str:
        db 67,111,108,108,101,99,116,32,97,108,108,32,110,117,109,98,101,114,115,32,102,114,111,109,32,49,48,32,116,111,32,57,48,32,105,110,32,111,114,100,101,114,46,46,46,0
cmm_L_str_1:
        db 76,111,111,107,105,110,103,32,102,111,114,32,110,117,109,98,101,114,58,0
cmm_L_str_2:
        db 82,101,109,97,105,110,115,32,116,111,32,102,105,110,100,58,0
cmm_L_str_3:
        db 89,111,117,32,104,97,118,101,32,102,111,117,110,100,32,97,108,108,32,110,117,109,98,101,114,115,33,32,58,41,0
cmm_L_str_4:
        db 70,105,110,100,78,117,109,98,101,114,115,0
align 16
cmm_initial:
        align 4
        find = cmm_rw + ($ - cmm_initial)
        dd 10
        align 4
        rng = cmm_rw + ($ - cmm_initial)
        dd 79225
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
values:
        rb 324
        align 4
cmm_dirty:
        rb 1
        align 4
cmm_count:
        rb 4
        align 16
cmm_buttons:
        rb 10240
        align 4
WaitEventTimeout.started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
