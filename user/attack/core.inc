; Generated native x86-64 assembly.
draw_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], ecx
        test rdx, rdx
        setne cl
        mov qword[rbp - 56], rsi
        cmp esi, dword[frame_h]
        mov r12d, edi
        setl dil
        mov eax, dword[frame_w]
        cmp r12d, eax
        setl sil
        and sil, dil
        and sil, cl
        cmp sil, 1
        jne cmm_LBB0_12
        push 1
        pop r13
cmm_LBB0_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB0_12
        cmp r12d, eax
        jge cmm_LBB0_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 64], rax
        xor esi, esi
        mov qword[rbp - 72], rdx
cmm_LBB0_5:
        cmp rsi, 9
        je cmm_LBB0_13
        mov rax, qword[rbp - 64]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rsi
        lea r14d, [rax + rsi]
        xor ebx, ebx
cmm_LBB0_7:
        cmp ebx, 6
        je cmm_LBB0_8
        bt r15d, ebx
        jae cmm_LBB0_11
        lea edi, [r12 + rbx]
        mov esi, r14d
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 44]
        call DrawBar
cmm_LBB0_11:
        inc ebx
        jmp cmm_LBB0_7
cmm_LBB0_8:
        mov rsi, qword[rbp - 80]
        inc rsi
        mov rdx, qword[rbp - 72]
        jmp cmm_LBB0_5
cmm_LBB0_13:
        inc rdx
        add r12d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB0_2
cmm_LBB0_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_shield:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea eax, [rdi - 1]
        cmp eax, 2
        push 38
        pop rax
        mov ebx, 242
        cmovb ebx, eax
        and edi, -3
        cmp edi, 1
        push 42
        pop rax
        mov r14d, 142
        cmove r14d, eax
        push 20
        pop rcx
        mov edi, ebx
        mov esi, r14d
        mov edx, ecx
        mov r8d, 4247807
        call DrawBar
        add ebx, 3
        add r14d, 3
        push 14
        pop rcx
        mov edi, ebx
        mov esi, r14d
        mov edx, ecx
        mov r8d, 1073280
        pop rbx
        pop r14
        pop rbp
        jmp DrawBar
DrawBar:
        test edx, edx
        jle cmm_LBB2_4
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
cmm_LBB2_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB2_6
        jmp cmm_LBB2_3
cmm_LBB2_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB2_6:
        cmp r11, rdx
        jl cmm_LBB2_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB2_2
cmm_LBB2_3:
        mov byte[cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB2_4:
        ret
draw_bullet:
        push rbp
        mov rbp, rsp
        mov eax, esi
        lea esi, [8*rax]
        cmp edi, 3
        je cmm_LBB3_6
        cmp edi, 2
        je cmm_LBB3_5
        cmp edi, 1
        jne cmm_LBB3_7
        imul edi, eax, 13
        add edi, 20
        jmp cmm_LBB3_4
cmm_LBB3_5:
        imul edi, eax, 13
        add edi, 20
        jmp cmm_LBB3_8
cmm_LBB3_6:
        imul edi, eax, -13
        add edi, 260
cmm_LBB3_4:
        add esi, 25
        jmp cmm_LBB3_9
cmm_LBB3_7:
        imul edi, eax, -13
        add edi, 260
cmm_LBB3_8:
        mov eax, 155
        sub eax, esi
        mov esi, eax
cmm_LBB3_9:
        push 7
        pop rcx
        mov edx, ecx
        mov r8d, 15781920
        pop rbp
        jmp DrawBar
draw_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor r14d, r14d
        mov ebx, 300
        xor edi, edi
        xor esi, esi
        mov edx, 300
        mov ecx, 200
        mov r8d, 2105376
        call DrawBar
        push 1
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 300
        mov r8d, 16711680
        call DrawBar
        imul eax, dword[health], 300
        push 24
        pop rcx
        cdq
        idiv ecx
        cmp eax, ebx
        cmovl ebx, eax
        push 2
        pop rsi
        push 4
        pop rcx
        xor edi, edi
        mov edx, ebx
        mov r8d, 16639
        call DrawBar
        push 95
        pop rsi
        push 10
        pop rcx
        mov edi, 145
        mov edx, ecx
        mov r8d, 10526880
        call DrawBar
        lea rbx, [bullet_side]
        lea r15, [bullet_pos]
cmm_LBB4_1:
        cmp r14, 16
        je cmm_LBB4_3
        mov edi, dword[r14 + rbx]
        mov esi, dword[r14 + r15]
        call draw_bullet
        add r14, 4
        jmp cmm_LBB4_1
cmm_LBB4_3:
        mov edi, dword[shield]
        call draw_shield
        lea rdx, [cmm_L_str]
        push 8
        pop rdi
        push 12
        pop rsi
        mov ecx, 13421772
        call draw_text
        cmp dword[running], 0
        je cmm_LBB4_5
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB4_5:
        lea rdx, [cmm_L_str_1]
        push 105
        pop rdi
        push 88
        pop rsi
        mov ecx, 16777215
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
reset_game:
        push rbp
        mov rbp, rsp
        mov dword[running], 1
        mov dword[health], 24
        and dword[tick], 0
        mov dword[level_delay], 10
        mov dword[shield], 4
        mov rax, 8589934593
        mov qword[bullet_pos], rax
        mov rcx, 17179869187
        mov qword[bullet_pos+8], rcx
        mov qword[bullet_side], rax
        mov qword[bullet_side+8], rcx
        pop rbp
        ret
step_game:
        push rbp
        mov rbp, rsp
        cmp dword[running], 0
        je cmm_LBB6_11
        mov ecx, dword[tick]
        inc ecx
        mov dword[tick], ecx
        mov eax, dword[health]
        mov edx, dword[shield]
        xor esi, esi
        lea rdi, [bullet_pos]
        lea r8, [bullet_side]
cmm_LBB6_2:
        cmp rsi, 16
        je cmm_LBB6_6
        mov r9d, dword[rsi + rdi]
        lea r10d, [r9 + 1]
        mov dword[rsi + rdi], r10d
        cmp r9d, 8
        jl cmm_LBB6_5
        mov r9d, dword[rsi + r8]
        lea r10d, [rax - 12]
        add eax, 3
        cmp r9d, edx
        cmovne eax, r10d
        mov dword[health], eax
        mov dword[rsi + rdi], 1
        add r9d, ecx
        and r9d, 3
        inc r9d
        mov dword[rsi + r8], r9d
cmm_LBB6_5:
        add rsi, 4
        inc ecx
        jmp cmm_LBB6_2
cmm_LBB6_6:
        cmp eax, 297
        jl cmm_LBB6_9
        mov dword[health], 24
        mov eax, dword[level_delay]
        cmp eax, 4
        jl cmm_LBB6_11
        dec eax
        mov dword[level_delay], eax
        jmp cmm_LBB6_11
cmm_LBB6_9:
        test eax, eax
        jg cmm_LBB6_11
        and dword[running], 0
cmm_LBB6_11:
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
        lea rdx, [cmm_L_str_2]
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
        mov edx, 13107500
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB7_15
        push 5
        pop rbx
        push 15
        pop r14
        push -1
        pop r15
        push 3
        pop r12
cmm_LBB7_2:
        call draw_window
cmm_LBB7_3:
        movsxd rsi, dword[level_delay]
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call step_game
        call draw_window
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB7_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB7_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB7_7:
        mov esi, 2065
        mov rdi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_15
        mov r13, rax
        test r13b, 16
        jne cmm_LBB7_15
        bt r13d, 11
        jb cmm_LBB7_2
        test r13b, 2
        je cmm_LBB7_12
        mov edi, r12d
        call cmm_read_input
cmm_LBB7_12:
        test r13b, 1
        je cmm_LBB7_3
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx edx, cl
        movzx esi, cl
        lea edi, [rsi - 72]
        test al, al
        cmp edi, 9
        ja cmm_LBB7_14
        mov eax, 416
        bt eax, edi
        jb cmm_LBB7_19
        mov eax, 513
        bt eax, edi
        jae cmm_LBB7_18
        push 4
        pop rax
        jmp cmm_LBB7_21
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
cmm_LBB7_19:
        xor eax, eax
        cmp edx, 77
        sete al
        or eax, 2
        jmp cmm_LBB7_21
cmm_LBB7_18:
        push 1
        pop rax
        cmp edi, 3
        jne cmm_LBB7_14
cmm_LBB7_21:
        mov dword[shield], eax
cmm_LBB7_22:
        cmp edx, 49
        setne al
        and ecx, 223
        cmp ecx, 78
        setne cl
        test al, cl
        jne cmm_LBB7_2
        call reset_game
        jmp cmm_LBB7_2
cmm_LBB7_14:
        cmp esi, 1
        jne cmm_LBB7_22
cmm_LBB7_15:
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
        db 78,117,109,112,97,100,32,52,47,49,47,54,47,51,32,111,114,32,97,114,114,111,119,115,32,109,111,118,101,32,115,104,105,101,108,100,0
cmm_L_str_1:
        db 80,114,101,115,115,32,78,32,116,111,32,115,116,97,114,116,0
cmm_L_str_2:
        db 65,116,97,107,97,0
align 16
cmm_initial:
        align 4
        health = cmm_rw + ($ - cmm_initial)
        dd 24
        align 4
        level_delay = cmm_rw + ($ - cmm_initial)
        dd 10
        align 4
        shield = cmm_rw + ($ - cmm_initial)
        dd 4
        align 16
        bullet_pos = cmm_rw + ($ - cmm_initial)
        dd 1
        dd 2
        dd 3
        dd 4
        align 16
        bullet_side = cmm_rw + ($ - cmm_initial)
        dd 1
        dd 2
        dd 3
        dd 4
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
running:
        dd 0
        align 4
tick:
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
