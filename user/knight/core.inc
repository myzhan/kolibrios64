; Generated native x86-64 assembly.
legal:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        or ecx, edi
        xor eax, eax
        cmp ecx, 7
        ja cmm_LBB0_2
        lea ecx, [rdi + 8*rsi]
        lea rdx, [seen]
        xor eax, eax
        cmp byte[rcx + rdx], 0
        sete al
cmm_LBB0_2:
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
        add edi, dword[kx]
        add esi, dword[ky]
        mov eax, esi
        or eax, edi
        cmp eax, 7
        ja cmm_LBB2_4
        lea eax, [rdi + 8*rsi]
        lea rcx, [seen]
        cmp byte[rax + rcx], 0
        jne cmm_LBB2_4
        mov dword[kx], edi
        mov dword[ky], esi
        mov byte[rax + rcx], 1
        mov eax, dword[moves]
        inc eax
        mov dword[moves], eax
        cmp eax, 64
        jne cmm_LBB2_4
        and dword[running], 0
cmm_LBB2_4:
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
        mov edx, 320
        mov ecx, 360
        mov r8d, 2113568
        call DrawBar
        xor eax, eax
        lea r13, [seen]
cmm_LBB3_1:
        cmp rax, 8
        je cmm_LBB3_8
        imul r14d, eax, 36
        xor r15d, r15d
        xor r12d, r12d
cmm_LBB3_3:
        cmp r12, 8
        je cmm_LBB3_7
        mov rbx, rax
        add eax, r12d
        mov r8d, 13689008
        test al, 1
        je cmm_LBB3_6
        mov r8d, 7381072
cmm_LBB3_6:
        cmp byte[r13 + r12], 0
        mov eax, 10518592
        cmovne r8d, eax
        mov edi, r15d
        mov esi, r14d
        push 35
        pop rcx
        mov edx, ecx
        call DrawBar
        inc r12
        add r15d, 36
        mov rax, rbx
        jmp cmm_LBB3_3
cmm_LBB3_7:
        inc rax
        add r13, 8
        jmp cmm_LBB3_1
cmm_LBB3_8:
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
        je cmm_LBB3_10
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB3_10:
        lea rdx, [cmm_L_str_1]
        push 105
        pop rdi
        mov esi, 320
        add rsp, 8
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
        push 13
        pop rbx
        push 35
        pop rsi
        push 12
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
        jne cmm_LBB6_40
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r12
        push 1
        pop r13
cmm_LBB6_2:
        call draw
cmm_LBB6_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB6_22
        cmp byte[cmm_dirty], 1
        jne cmm_LBB6_6
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB6_6:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_40
        mov r15, rax
        test r15b, 16
        jne cmm_LBB6_40
        bt r15d, 11
        jb cmm_LBB6_2
        test r15b, 2
        je cmm_LBB6_11
        mov edi, r12d
        call cmm_read_input
cmm_LBB6_11:
        test r15b, 1
        je cmm_LBB6_3
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 16
        je cmm_LBB6_34
        cmp ecx, 18
        je cmm_LBB6_31
        cmp ecx, 19
        je cmm_LBB6_32
        cmp ecx, 44
        je cmm_LBB6_33
        cmp ecx, 46
        je cmm_LBB6_37
        cmp ecx, 72
        je cmm_LBB6_23
        cmp ecx, 75
        je cmm_LBB6_27
        cmp ecx, 77
        je cmm_LBB6_28
        cmp ecx, 80
        je cmm_LBB6_24
        cmp ecx, 1
        jne cmm_LBB6_2
        jmp cmm_LBB6_40
cmm_LBB6_22:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB6_2
cmm_LBB6_23:
        push 1
        jmp cmm_LBB6_25
cmm_LBB6_24:
        push -1
cmm_LBB6_25:
        pop rdi
        push 2
        pop rsi
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_27:
        push -2
        jmp cmm_LBB6_29
cmm_LBB6_28:
        push 2
cmm_LBB6_29:
        pop rdi
        push 1
        pop rsi
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_31:
        push 2
        jmp cmm_LBB6_35
cmm_LBB6_32:
        call restart
        jmp cmm_LBB6_2
cmm_LBB6_33:
        push -1
        jmp cmm_LBB6_38
cmm_LBB6_34:
        push -2
cmm_LBB6_35:
        pop rdi
        push -1
        pop rsi
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_37:
        push 1
cmm_LBB6_38:
        pop rdi
        push -2
        pop rsi
        call move_knight
        jmp cmm_LBB6_2
cmm_LBB6_40:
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
        db 65,114,114,111,119,115,32,112,108,117,115,32,81,47,69,47,90,47,67,32,109,111,118,101,32,32,32,82,32,114,101,115,116,97,114,116,0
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
WaitEventTimeout.started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
