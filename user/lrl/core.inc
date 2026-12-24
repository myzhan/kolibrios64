; Generated native x86-64 assembly.
restart:
        push rbp
        mov rbp, rsp
        and dword[vx], 0
        mov dword[px], 20
        and dword[vy], 0
        mov dword[py], 180
        and dword[score], 0
        mov dword[goal], 280
        push 1
        pop rax
        mov dword[level], eax
        mov dword[run], eax
        pop rbp
        ret
step:
        push rbp
        mov rbp, rsp
        cmp dword[run], 0
        je cmm_LBB1_9
        mov eax, dword[px]
        add eax, dword[vx]
        mov dword[px], eax
        mov ecx, dword[vy]
        mov edx, dword[py]
        add edx, ecx
        mov dword[py], edx
        inc ecx
        mov dword[vy], ecx
        cmp edx, 181
        jl cmm_LBB1_3
        mov dword[py], 180
        and dword[vy], 0
cmm_LBB1_3:
        test eax, eax
        js cmm_LBB1_4
        mov ecx, 300
        cmp eax, 301
        jae cmm_LBB1_6
        jmp cmm_LBB1_7
cmm_LBB1_4:
        xor ecx, ecx
cmm_LBB1_6:
        mov dword[px], ecx
        mov eax, ecx
cmm_LBB1_7:
        cmp eax, dword[goal]
        jl cmm_LBB1_9
        mov eax, dword[level]
        imul ecx, eax, 100
        add dword[score], ecx
        inc eax
        mov dword[level], eax
        push 4
        pop rcx
        cdq
        idiv ecx
        imul eax, edx, -40
        add eax, 280
        mov dword[goal], eax
        mov dword[px], 20
cmm_LBB1_9:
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
        mov ecx, 240
        mov r8d, 1581112
        call DrawBar
        push 35
        pop rcx
        xor edi, edi
        mov esi, 205
        mov edx, 320
        mov r8d, 3162208
        call DrawBar
        mov edi, dword[goal]
        push 20
        pop rbx
        push 25
        pop r14
        mov esi, 180
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 13676592
        call DrawBar
        mov edi, dword[px]
        mov esi, dword[py]
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 13647936
        call DrawBar
        cmp dword[frame_h], 11
        setl cl
        mov eax, dword[frame_w]
        cmp eax, 9
        setl dl
        or dl, cl
        je cmm_LBB2_1
cmm_LBB2_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_1:
        push 8
        pop r15
        lea rdx, [cmm_L_str]
        push 1
        pop rbx
cmm_LBB2_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB2_12
        cmp r15d, eax
        jge cmm_LBB2_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 48], rax
        xor esi, esi
        mov qword[rbp - 56], rdx
cmm_LBB2_5:
        cmp rsi, 9
        je cmm_LBB2_13
        mov rax, qword[rbp - 48]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx r12d, byte[rcx + rax]
        mov qword[rbp - 64], rsi
        lea r14d, [rsi + 10]
        xor r13d, r13d
cmm_LBB2_7:
        cmp r13d, 6
        je cmm_LBB2_8
        bt r12d, r13d
        jae cmm_LBB2_11
        lea edi, [r15 + r13]
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, 16777215
        call DrawBar
cmm_LBB2_11:
        inc r13d
        jmp cmm_LBB2_7
cmm_LBB2_8:
        mov rsi, qword[rbp - 64]
        inc rsi
        mov rdx, qword[rbp - 56]
        jmp cmm_LBB2_5
cmm_LBB2_13:
        inc rdx
        add r15d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB2_2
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
cmm_LBB3_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB3_5
        jmp cmm_LBB3_2
cmm_LBB3_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB3_2:
        cmp r11, rdx
        jl cmm_LBB3_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB3_1
cmm_LBB3_5:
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
        lea rdx, [cmm_L_str_1]
        push 13
        pop rbx
        push 35
        pop rsi
        push 3
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 15728960
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB4_21
        push 15
        pop rbx
        push 1
        pop r14
        push 3
        pop r15
        push 72
        pop r13
cmm_LBB4_2:
        call draw
cmm_LBB4_3:
        call step
        call draw
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB4_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB4_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB4_7:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB4_21
        mov r12, rax
        test r12b, 16
        jne cmm_LBB4_21
        bt r12d, 11
        jb cmm_LBB4_2
        test r12b, 2
        je cmm_LBB4_12
        mov edi, r15d
        call cmm_read_input
cmm_LBB4_12:
        test r12b, 1
        je cmm_LBB4_3
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx edx, cl
        test al, al
        push -3
        pop rax
        cmp cl, 75
        je cmm_LBB4_16
        cmp edx, 77
        je cmm_LBB4_15
        cmp edx, 1
        je cmm_LBB4_21
        jmp cmm_LBB4_17
cmm_LBB4_4:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        mov rsi, r13
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB4_2
cmm_LBB4_15:
        mov eax, r15d
cmm_LBB4_16:
        mov dword[vx], eax
cmm_LBB4_17:
        movzx eax, cl
        cmp eax, 72
        jne cmm_LBB4_22
        cmp dword[vy], 0
        jne cmm_LBB4_22
        mov dword[vy], -12
        jmp cmm_LBB4_2
cmm_LBB4_22:
        cmp eax, 19
        jne cmm_LBB4_2
        call restart
        jmp cmm_LBB4_2
cmm_LBB4_21:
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
        db 76,82,76,32,32,97,114,114,111,119,115,32,109,111,118,101,32,32,83,112,97,99,101,32,106,117,109,112,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_1:
        db 76,82,76,0
align 16
cmm_initial:
        align 4
        px = cmm_rw + ($ - cmm_initial)
        dd 20
        align 4
        py = cmm_rw + ($ - cmm_initial)
        dd 180
        align 4
        goal = cmm_rw + ($ - cmm_initial)
        dd 280
        align 4
        level = cmm_rw + ($ - cmm_initial)
        dd 1
        align 4
        run = cmm_rw + ($ - cmm_initial)
        dd 1
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
vx:
        dd 0
        align 4
vy:
        dd 0
        align 4
score:
        dd 0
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
