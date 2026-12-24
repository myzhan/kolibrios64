; Generated native x86-64 assembly.
abs_i:
        push rbp
        mov rbp, rsp
        mov eax, edi
        neg eax
        cmovs eax, edi
        pop rbp
        ret
clear_path:
        push rbp
        mov rbp, rsp
        cmp edx, edi
        setl al
        setg r9b
        sub r9b, al
        cmp ecx, esi
        setl al
        setg r8b
        sub r8b, al
        movsx r8d, r8b
        movsxd rdi, edi
        movsx r9, r9b
        movsxd rax, esi
        movsx rsi, r8b
        movsxd rdx, edx
        lea r10, [rsi + rax]
        add rdi, r9
        lea r11, [rdi + 8*r10]
        lea r10, [board]
        add r10, r11
        lea rsi, [r9 + 8*rsi]
        add eax, r8d
        sub ecx, eax
        push 1
        pop rax
cmm_LBB1_1:
        cmp rdx, rdi
        jne cmm_LBB1_3
        test ecx, ecx
        je cmm_LBB1_5
cmm_LBB1_3:
        sub ecx, r8d
        add rdi, r9
        cmp byte[r10], 0
        lea r10, [r10 + rsi]
        je cmm_LBB1_1
        xor eax, eax
cmm_LBB1_5:
        pop rbp
        ret
legal_move:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 12
        movsxd rax, edi
        lea rcx, [board]
        movzx r15d, byte[rax + rcx]
        push 8
        pop rbx
        cdq
        idiv ebx
        mov ecx, edx
        mov r12d, eax
        mov eax, esi
        cdq
        idiv ebx
        mov r8d, eax
        lea r11d, [r15 - 6]
        cmp r15d, 7
        cmovb r11d, r15d
        mov r14d, eax
        sub r14d, r12d
        mov eax, edx
        sub eax, ecx
        mov r10d, ecx
        sub r10d, edx
        cmovl r10d, eax
        mov r13d, r12d
        sub r13d, r8d
        cmovl r13d, r14d
        xor eax, eax
        test r15d, r15d
        je cmm_LBB2_24
        mov r9d, esi
        mov dword[rbp - 44], ecx
        cmp r15b, 7
        setb cl
        cmp dword[turn], 0
        sete sil
        cmp cl, sil
        je cmm_LBB2_24
        mov dword[rbp - 52], r12d
        movsxd rcx, r9d
        lea rsi, [board]
        mov cl, byte[rcx + rsi]
        cmp r15b, 7
        setb r12b
        test cl, cl
        setne sil
        mov byte[rbp - 45], cl
        cmp cl, 7
        setae cl
        cmp edi, r9d
        je cmm_LBB2_24
        xor r12b, cl
        and sil, r12b
        jne cmm_LBB2_24
        cmp r11d, 5
        je cmm_LBB2_19
        cmp r11d, 2
        mov esi, dword[rbp - 52]
        je cmm_LBB2_15
        cmp r11d, 3
        je cmm_LBB2_16
        cmp r11d, 4
        je cmm_LBB2_18
        cmp r11d, 1
        jne cmm_LBB2_21
        mov r9b, byte[rbp - 45]
        test r9b, r9b
        setne al
        xor ecx, ecx
        cmp r15b, 7
        setae cl
        lea r8d, [2*rcx - 1]
        cmp edx, dword[rbp - 44]
        setne dl
        or dl, al
        push 1
        pop rax
        jne cmm_LBB2_11
        cmp r14d, r8d
        je cmm_LBB2_24
cmm_LBB2_11:
        lea ecx, [r8 + r8]
        cmp r14d, ecx
        setne cl
        or dl, cl
        jne cmm_LBB2_14
        and edi, -8
        cmp r15b, 7
        push 48
        pop rcx
        cmovb ebx, ecx
        cmp edi, ebx
        jne cmm_LBB2_14
        add esi, r8d
        movsxd rcx, esi
        movsxd rdx, dword[rbp - 44]
        lea rcx, [rdx + 8*rcx]
        lea rdx, [board]
        cmp byte[rdx + rcx], 0
        je cmm_LBB2_24
cmm_LBB2_14:
        xor r14d, r8d
        test r9b, r9b
        setne al
        xor r10d, 1
        or r10d, r14d
        sete cl
        jmp cmm_LBB2_22
cmm_LBB2_15:
        mov eax, r10d
        xor eax, 1
        mov ecx, r13d
        xor ecx, 2
        or ecx, eax
        sete al
        xor r10d, 2
        xor r13d, 1
        or r13d, r10d
        sete cl
        or cl, al
        jmp cmm_LBB2_23
cmm_LBB2_18:
        cmp edx, dword[rbp - 44]
        setne cl
        cmp r8d, esi
        setne r9b
        test cl, r9b
        jne cmm_LBB2_24
        jmp cmm_LBB2_17
cmm_LBB2_21:
        cmp r10d, 2
        setb al
        cmp r13d, 2
        setb cl
cmm_LBB2_22:
        and cl, al
cmm_LBB2_23:
        movzx eax, cl
        jmp cmm_LBB2_24
cmm_LBB2_19:
        mov esi, dword[rbp - 52]
        cmp r8d, esi
        je cmm_LBB2_17
        cmp edx, dword[rbp - 44]
        je cmm_LBB2_17
cmm_LBB2_16:
        cmp r10d, r13d
        je cmm_LBB2_17
cmm_LBB2_24:
        add rsp, 12
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_17:
        mov edi, dword[rbp - 44]
        mov ecx, r8d
        add rsp, 12
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp clear_path
reset_board:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        lea rax, [board]
cmm_LBB3_1:
        cmp rcx, 64
        je cmm_LBB3_3
        mov byte[rcx + rax], 0
        inc rcx
        jmp cmm_LBB3_1
cmm_LBB3_3:
        mov rcx, 288796650493903364
        mov qword[board], rcx
        xor ecx, ecx
cmm_LBB3_4:
        cmp rcx, 8
        je cmm_LBB3_5
        mov byte[rcx + rax + 8], 1
        inc rcx
        jmp cmm_LBB3_4
cmm_LBB3_5:
        xor ecx, ecx
cmm_LBB3_6:
        cmp rcx, 8
        je cmm_LBB3_8
        mov byte[rcx + rax + 48], 7
        inc rcx
        jmp cmm_LBB3_6
cmm_LBB3_8:
        mov rax, 722837687522363402
        mov qword[board+56], rax
        and dword[sel], 0
        or dword[held], -1
        mov dword[turn], 1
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
        push 35
        pop rbx
        xor r12d, r12d
        xor r14d, r14d
cmm_LBB4_1:
        cmp r14, 8
        je cmm_LBB4_8
        imul r15d, r14d, 36
        lea eax, [r15 + 12]
        mov dword[rbp - 48], eax
        mov qword[rbp - 56], r14
        mov qword[rbp - 64], r12
        xor r13d, r13d
cmm_LBB4_3:
        cmp r13, 288
        je cmm_LBB4_7
        test r14b, 1
        mov r8d, 11896931
        mov eax, 15784373
        cmove r8d, eax
        mov eax, dword[sel]
        cmp r12, rax
        mov eax, 13684800
        cmove r8d, eax
        mov edi, r13d
        mov esi, r15d
        mov edx, ebx
        mov ecx, ebx
        call DrawBar
        lea rax, [board]
        mov al, byte[r12 + rax]
        test al, al
        je cmm_LBB4_6
        mov ecx, eax
        or cl, 80
        lea esi, [rax + 105]
        cmp al, 7
        mov edx, 16777215
        mov eax, 0
        cmovb edx, eax
        movzx eax, cl
        movzx ecx, sil
        cmovb ecx, eax
        mov byte[rbp - 42], cl
        mov byte[rbp - 41], 0
        lea edi, [r13 + 12]
        mov esi, dword[rbp - 48]
        lea rcx, [rbp - 42]
        call WriteText
cmm_LBB4_6:
        add r13, 36
        inc r12
        inc r14
        jmp cmm_LBB4_3
cmm_LBB4_7:
        mov r14, qword[rbp - 56]
        inc r14
        mov r12, qword[rbp - 64]
        add r12, 8
        jmp cmm_LBB4_1
cmm_LBB4_8:
        lea rcx, [cmm_L_str]
        push 8
        pop rdi
        mov esi, 300
        mov edx, 16777215
        call WriteText
        add rsp, 24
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
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 56], rsi
        cmp esi, dword[frame_h]
        setl dl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl sil
        and sil, dl
        and sil, r8b
        cmp sil, 1
        jne cmm_LBB6_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB6_2:
        movzx edx, byte[rcx]
        test rdx, rdx
        je cmm_LBB6_12
        cmp r12d, eax
        jge cmm_LBB6_12
        lea rax, [rdx + 8*rdx]
        mov qword[rbp - 64], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB6_5:
        cmp rdx, 9
        je cmm_LBB6_13
        mov rax, qword[rbp - 64]
        add rax, rdx
        lea rcx, [cmm_font6]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB6_7:
        cmp r14d, 6
        je cmm_LBB6_8
        bt r15d, r14d
        jae cmm_LBB6_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 44]
        call DrawBar
cmm_LBB6_11:
        inc r14d
        jmp cmm_LBB6_7
cmm_LBB6_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB6_5
cmm_LBB6_13:
        inc rcx
        add r12d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB6_2
cmm_LBB6_12:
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
        call reset_board
        lea rdx, [cmm_L_str_1]
        push 13
        pop rbx
        push 35
        pop rsi
        push 5
        pop rcx
        mov rdi, rbx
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
        jne cmm_LBB7_23
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r15
cmm_LBB7_2:
        call draw
cmm_LBB7_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB7_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB7_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB7_7:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_23
        mov r13, rax
        test r13b, 16
        jne cmm_LBB7_23
        bt r13d, 11
        jb cmm_LBB7_2
        test r13b, 2
        je cmm_LBB7_12
        mov edi, r15d
        call cmm_read_input
cmm_LBB7_12:
        test r13b, 1
        je cmm_LBB7_3
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx edi, cl
        cmp edi, 1
        je cmm_LBB7_23
        mov esi, dword[sel]
        mov eax, esi
        cdq
        push 8
        pop r8
        idiv r8d
        lea edx, [8*rax]
        mov r8d, esi
        sub r8d, edx
        cmp edi, 75
        sete dl
        test r8d, r8d
        setne r9b
        and r9b, dl
        movzx edx, r9b
        sub r8d, edx
        cmp edi, 77
        sete dl
        cmp r8d, 7
        setl r9b
        and r9b, dl
        movzx edx, r9b
        add edx, r8d
        cmp edi, 72
        sete r8b
        add esi, -8
        cmp esi, -15
        setb sil
        and sil, r8b
        movzx esi, sil
        sub eax, esi
        cmp edi, 80
        sete sil
        cmp eax, 7
        setl dil
        and dil, sil
        movzx esi, dil
        add esi, eax
        lea esi, [rdx + 8*rsi]
        mov dword[sel], esi
        cmp cl, 57
        je cmm_LBB7_17
        movzx eax, cl
        cmp eax, 19
        jne cmm_LBB7_2
        call reset_board
        jmp cmm_LBB7_2
cmm_LBB7_4:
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
        jmp cmm_LBB7_2
cmm_LBB7_17:
        movsxd r13, dword[held]
        movsxd r12, esi
        test r13, r13
        js cmm_LBB7_18
        mov edi, r13d
        call legal_move
        test eax, eax
        je cmm_LBB7_2
        lea rcx, [board]
        mov al, byte[r13 + rcx]
        mov byte[r13 + rcx], 0
        mov byte[r12 + rcx], al
        or dword[held], -1
        xor eax, eax
        cmp dword[turn], 0
        sete al
        mov dword[turn], eax
        jmp cmm_LBB7_2
cmm_LBB7_18:
        lea rax, [board]
        mov al, byte[r12 + rax]
        test al, al
        je cmm_LBB7_2
        cmp al, 7
        setb al
        cmp dword[turn], 0
        sete cl
        cmp al, cl
        je cmm_LBB7_2
        mov dword[held], esi
        jmp cmm_LBB7_2
cmm_LBB7_23:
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
        db 65,114,114,111,119,115,32,115,101,108,101,99,116,32,32,32,83,112,97,99,101,32,112,105,99,107,47,112,108,97,99,101,32,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_1:
        db 67,104,101,115,115,0
align 16
cmm_initial:
        align 4
        held = cmm_rw + ($ - cmm_initial)
        dd 4294967295
        align 4
        turn = cmm_rw + ($ - cmm_initial)
        dd 1
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
sel:
        dd 0
        align 16
board:
        rb 64
        align 4
cmm_dirty:
        rb 1
        align 4
WaitEventTimeout.started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
