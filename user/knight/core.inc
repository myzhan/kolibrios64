; Generated native x86-64 assembly.
legal:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        or ecx, edi
        xor eax, eax
        cmp ecx, 7
        ja cmm_LBB0_3
        mov ecx, edi
        sub ecx, dword[kx]
        mov edx, esi
        sub edx, dword[ky]
        imul ecx, ecx
        imul edx, edx
        add edx, ecx
        cmp edx, 5
        jne cmm_LBB0_3
        lea ecx, [rdi + 8*rsi]
        lea rdx, [seen]
        xor eax, eax
        cmp byte[rcx + rdx], 0
        sete al
cmm_LBB0_3:
        pop rbp
        ret
restart:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [seen]
cmm_LBB1_1:
        cmp rax, 64
        je cmm_LBB1_3
        mov byte[rax + rcx], 0
        inc rax
        jmp cmm_LBB1_1
cmm_LBB1_3:
        and dword[kx], 0
        and dword[ky], 0
        mov byte[seen], 1
        push 1
        pop rax
        mov dword[moves], eax
        mov dword[running], eax
        pop rbp
        ret
move_knight:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsxd rax, dword[kx]
        movsxd rbx, edi
        add rbx, rax
        movsxd rax, dword[ky]
        movsxd r14, esi
        add r14, rax
        mov edi, ebx
        mov esi, r14d
        call legal
        test eax, eax
        je cmm_LBB2_3
        mov dword[kx], ebx
        mov dword[ky], r14d
        lea rax, [rbx + 8*r14]
        lea rcx, [seen]
        mov byte[rcx + rax], 1
        mov eax, dword[moves]
        inc eax
        mov dword[moves], eax
        cmp eax, 64
        jne cmm_LBB2_3
        and dword[running], 0
cmm_LBB2_3:
        pop rbx
        pop r14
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
        sub rsp, 24
        xor edi, edi
        xor esi, esi
        mov edx, 320
        mov ecx, 360
        mov r8d, 2113568
        call DrawBar
        xor ecx, ecx
        mov r15d, dword[cmm_count]
cmm_LBB3_1:
        cmp rcx, 8
        je cmm_LBB3_15
        lea rax, [8*rcx]
        mov qword[rbp - 64], rax
        lea rax, [8*rcx + 1073742324]
        mov qword[rbp - 56], rax
        mov qword[rbp - 48], rcx
        imul ebx, ecx, 36
        xor r12d, r12d
cmm_LBB3_3:
        cmp r12, 8
        je cmm_LBB3_14
        mov edx, r15d
        mov r8, qword[rbp - 48]
        lea eax, [r12 + r8]
        test al, 1
        mov r13d, 7381072
        mov eax, 13689008
        cmove r13d, eax
        mov rax, r12
        or rax, qword[rbp - 64]
        lea rcx, [seen]
        cmp byte[rcx + rax], 0
        mov eax, 10518592
        cmovne r13d, eax
        imul r14, r12, 36
        mov rax, qword[rbp - 56]
        add rax, r12
        lea rsi, [cmm_buttons+16]
        xor ecx, ecx
cmm_LBB3_5:
        cmp rdx, rcx
        je cmm_LBB3_8
        mov edi, dword[rsi]
        cmp rax, rdi
        je cmm_LBB3_9
        inc rcx
        add rsi, 20
        jmp cmm_LBB3_5
cmm_LBB3_8:
        mov ecx, edx
cmm_LBB3_9:
        cmp ecx, 512
        je cmm_LBB3_13
        cmp ecx, r15d
        jne cmm_LBB3_12
        inc r15d
        mov dword[cmm_count], r15d
cmm_LBB3_12:
        mov ecx, ecx
        imul rcx, rcx, 20
        lea rdx, [cmm_buttons]
        mov dword[rcx + rdx], r14d
        mov dword[rcx + rdx + 4], ebx
        mov rsi, 154618822692
        mov qword[rcx + rdx + 8], rsi
        mov dword[rcx + rdx + 16], eax
cmm_LBB3_13:
        mov edi, r12d
        mov esi, r8d
        call legal
        test eax, eax
        mov eax, 8767999
        cmovne r13d, eax
        mov edi, r14d
        mov esi, ebx
        push 35
        pop rcx
        mov edx, ecx
        mov r8d, r13d
        call DrawBar
        inc r12
        jmp cmm_LBB3_3
cmm_LBB3_14:
        mov rcx, qword[rbp - 48]
        inc rcx
        jmp cmm_LBB3_1
cmm_LBB3_15:
        imul edi, dword[kx], 36
        add edi, 8
        imul esi, dword[ky], 36
        add esi, 8
        push 20
        pop rcx
        mov edx, ecx
        mov r8d, 3158224
        call DrawBar
        lea rdx, [cmm_L_str]
        push 8
        pop rdi
        mov esi, 300
        call WriteText
        cmp dword[running], 0
        je cmm_LBB3_17
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB3_17:
        lea rdx, [cmm_L_str_1]
        push 105
        pop rdi
        mov esi, 320
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp WriteText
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
cmm_LBB4_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB4_5
        jmp cmm_LBB4_2
cmm_LBB4_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB4_2:
        cmp r11, rdx
        jl cmm_LBB4_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB4_1
cmm_LBB4_5:
        mov byte[cmm_dirty], 1
        pop rbx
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
        jne cmm_LBB5_12
        push 1
        pop r12
cmm_LBB5_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB5_12
        cmp r15d, eax
        jge cmm_LBB5_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 56], rax
        xor esi, esi
        mov qword[rbp - 64], rdx
cmm_LBB5_5:
        cmp rsi, 9
        je cmm_LBB5_13
        mov rax, qword[rbp - 56]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 72], rsi
        lea r13d, [rax + rsi]
        xor r14d, r14d
cmm_LBB5_7:
        cmp r14d, 6
        je cmm_LBB5_8
        bt ebx, r14d
        jae cmm_LBB5_11
        lea edi, [r15 + r14]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 16777215
        call DrawBar
cmm_LBB5_11:
        inc r14d
        jmp cmm_LBB5_7
cmm_LBB5_8:
        mov rsi, qword[rbp - 72]
        inc rsi
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB5_5
cmm_LBB5_13:
        inc rdx
        add r15d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB5_2
cmm_LBB5_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        call restart
        lea rdx, [cmm_L_str_2]
        push 35
        pop rsi
        push 13
        pop rbx
        mov rdi, rbx
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 23593280
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB6_48
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r12
        lea r13, [cmm_buttons]
cmm_LBB6_2:
        call draw
cmm_LBB6_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB6_20
        cmp byte[cmm_dirty], 1
        jne cmm_LBB6_6
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB6_6:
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
        js cmm_LBB6_48
        mov r15, rax
        test r15b, 16
        jne cmm_LBB6_48
        bt r15d, 11
        jb cmm_LBB6_2
        test r15b, 2
        je cmm_LBB6_11
        mov edi, r12d
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB6_12
cmm_LBB6_11:
        test r15b, 1
        je cmm_LBB6_3
        jmp cmm_LBB6_21
cmm_LBB6_12:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[cmm_count]
        imul rdx, rdx, 20
cmm_LBB6_13:
        test rdx, rdx
        je cmm_LBB6_11
        mov esi, ecx
        sub esi, dword[rdx + r13 - 20]
        cmp esi, dword[rdx + r13 - 12]
        jae cmm_LBB6_16
        mov esi, eax
        sub esi, dword[rdx + r13 - 16]
        cmp esi, dword[rdx + r13 - 8]
        jb cmm_LBB6_17
cmm_LBB6_16:
        add rdx, -20
        jmp cmm_LBB6_13
cmm_LBB6_17:
        mov eax, dword[rdx + r13 - 4]
        cmp ax, 1
        je cmm_LBB6_48
        mov ecx, eax
        add ecx, -500
        cmp cx, 63
        ja cmm_LBB6_3
        movzx esi, ax
        add esi, -500
        mov edi, esi
        and edi, 7
        sub edi, dword[kx]
        shr esi, 3
        sub esi, dword[ky]
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_20:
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
cmm_LBB6_21:
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 16
        je cmm_LBB6_45
        cmp ecx, 18
        je cmm_LBB6_33
        cmp ecx, 19
        je cmm_LBB6_35
        cmp ecx, 44
        je cmm_LBB6_42
        cmp ecx, 46
        je cmm_LBB6_36
        cmp ecx, 72
        je cmm_LBB6_31
        cmp ecx, 75
        je cmm_LBB6_39
        cmp ecx, 77
        je cmm_LBB6_32
        cmp ecx, 80
        je cmm_LBB6_34
        cmp ecx, 1
        jne cmm_LBB6_2
        jmp cmm_LBB6_48
cmm_LBB6_31:
        push 1
        jmp cmm_LBB6_43
cmm_LBB6_32:
        push 2
        jmp cmm_LBB6_40
cmm_LBB6_33:
        push 2
        jmp cmm_LBB6_46
cmm_LBB6_34:
        push -1
        jmp cmm_LBB6_37
cmm_LBB6_35:
        call restart
        jmp cmm_LBB6_2
cmm_LBB6_36:
        push 1
cmm_LBB6_37:
        pop rdi
        push 2
        pop rsi
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_39:
        push -2
cmm_LBB6_40:
        pop rdi
        push 1
        pop rsi
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_42:
        push -1
cmm_LBB6_43:
        pop rdi
        push -2
        pop rsi
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_45:
        push -2
cmm_LBB6_46:
        pop rdi
        push -1
        pop rsi
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_48:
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
        db 67,108,105,99,107,32,98,108,117,101,32,99,101,108,108,115,32,111,114,32,117,115,101,32,97,114,114,111,119,115,47,81,47,69,47,90,47,67,32,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_1:
        db 84,111,117,114,32,99,111,109,112,108,101,116,101,33,0
cmm_L_str_2:
        db 75,110,105,103,104,116,39,115,32,84,111,117,114,0
align 16
cmm_initial:
        align 4
        moves = cmm_rw + ($ - cmm_initial)
        dd 1
        align 4
        running = cmm_rw + ($ - cmm_initial)
        dd 1
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
kx:
        dd 0
        align 4
ky:
        dd 0
        align 16
seen:
        rb 64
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
