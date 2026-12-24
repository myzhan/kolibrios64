; Generated native x86-64 assembly.
reset_level:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [map]
cmm_LBB0_1:
        cmp rax, 60
        je cmm_LBB0_3
        mov byte[rax + rcx], 1
        inc rax
        jmp cmm_LBB0_1
cmm_LBB0_3:
        mov dword[bricks], 60
        mov dword[ball_x], 196
        mov dword[ball_y], 430
        mov dword[vx], 2
        mov dword[vy], -3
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
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 400
        mov ecx, 480
        mov r8d, 1054760
        call DrawBar
        lea rbx, [map]
cmm_LBB1_1:
        cmp r14, 6
        je cmm_LBB1_8
        imul r15d, r14d, 20
        add r15d, 25
        mov qword[rbp - 48], r14
        imul r12d, r14d, 6144
        add r12d, 3174608
        push 10
        pop r13
        xor r14d, r14d
cmm_LBB1_3:
        cmp r14, 10
        je cmm_LBB1_7
        cmp byte[rbx + r14], 0
        je cmm_LBB1_6
        mov edi, r13d
        mov esi, r15d
        push 35
        pop rdx
        push 16
        pop rcx
        mov r8d, r12d
        call DrawBar
cmm_LBB1_6:
        inc r14
        add r13d, 38
        jmp cmm_LBB1_3
cmm_LBB1_7:
        mov r14, qword[rbp - 48]
        inc r14
        add rbx, 10
        jmp cmm_LBB1_1
cmm_LBB1_8:
        mov edi, dword[paddle]
        push 60
        pop rdx
        push 8
        pop rbx
        mov esi, 455
        mov ecx, ebx
        mov r8d, 14737632
        call DrawBar
        mov edi, dword[ball_x]
        mov esi, dword[ball_y]
        mov edx, ebx
        mov ecx, ebx
        mov r8d, 16777024
        call DrawBar
        lea rdx, [cmm_L_str]
        push 10
        pop rdi
        mov esi, 470
        call WriteText
        cmp dword[running], 0
        je cmm_LBB1_10
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB1_10:
        lea rdx, [cmm_L_str_1]
        mov edi, 150
        mov esi, 250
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
cmm_LBB2_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB2_5
        jmp cmm_LBB2_2
cmm_LBB2_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB2_2:
        cmp r11, rdx
        jl cmm_LBB2_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB2_1
cmm_LBB2_5:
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
        jne cmm_LBB3_12
        push 1
        pop r12
cmm_LBB3_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB3_12
        cmp r15d, eax
        jge cmm_LBB3_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 56], rax
        xor esi, esi
        mov qword[rbp - 64], rdx
cmm_LBB3_5:
        cmp rsi, 9
        je cmm_LBB3_13
        mov rax, qword[rbp - 56]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 72], rsi
        lea r13d, [rax + rsi]
        xor r14d, r14d
cmm_LBB3_7:
        cmp r14d, 6
        je cmm_LBB3_8
        bt ebx, r14d
        jae cmm_LBB3_11
        lea edi, [r15 + r14]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 16777215
        call DrawBar
cmm_LBB3_11:
        inc r14d
        jmp cmm_LBB3_7
cmm_LBB3_8:
        mov rsi, qword[rbp - 72]
        inc rsi
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB3_5
cmm_LBB3_13:
        inc rdx
        add r15d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB3_2
cmm_LBB3_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
step:
        cmp dword[running], 0
        je cmm_LBB4_17
        mov edi, dword[vx]
        mov esi, dword[ball_x]
        lea eax, [rsi + rdi]
        mov dword[ball_x], eax
        mov ecx, dword[vy]
        mov edx, dword[ball_y]
        lea r8d, [rdx + rcx]
        mov dword[ball_y], r8d
        lea r9d, [rsi + rdi]
        add r9d, -390
        cmp r9d, -388
        ja cmm_LBB4_3
        neg edi
        mov dword[vx], edi
        mov dword[ball_x], esi
        mov eax, esi
cmm_LBB4_3:
        cmp r8d, 17
        jg cmm_LBB4_4
        neg ecx
        mov dword[vy], ecx
        mov dword[ball_y], edx
        jmp cmm_LBB4_6
cmm_LBB4_4:
        mov edx, r8d
cmm_LBB4_6:
        lea esi, [rdx - 447]
        cmp esi, 16
        ja cmm_LBB4_9
        lea edx, [rax + 8]
        mov ecx, dword[paddle]
        cmp edx, ecx
        setl dl
        lea esi, [rcx + 60]
        cmp eax, esi
        setg sil
        or sil, dl
        jne cmm_LBB4_16
        mov dword[vy], -3
        sub eax, ecx
        push 15
        pop rcx
        cdq
        idiv ecx
        lea ecx, [rax - 2]
        cmp ecx, 1
        adc eax, -2
        mov dword[vx], eax
        jmp cmm_LBB4_16
cmm_LBB4_9:
        lea esi, [rdx - 25]
        cmp esi, 124
        ja cmm_LBB4_13
        cmp esi, 120
        setae dl
        lea edi, [rax + 27]
        cmp edi, 417
        setae dil
        or dil, dl
        jne cmm_LBB4_16
        add eax, -10
        mov di, 38
        cwd
        idiv di
        movzx edx, ax
        movzx eax, sil
        mov sil, 20
        div sil
        movzx eax, al
        imul rax, rax, 10
        add rax, rdx
        lea rdx, [map]
        cmp byte[rdx + rax], 0
        je cmm_LBB4_16
        dec dword[bricks]
        add dword[score], 10
        mov byte[rdx + rax], 0
        neg ecx
        mov dword[vy], ecx
        jmp cmm_LBB4_16
cmm_LBB4_13:
        cmp edx, 481
        jl cmm_LBB4_16
        mov eax, dword[lives]
        lea ecx, [rax - 1]
        mov dword[lives], ecx
        mov dword[ball_x], 196
        mov dword[ball_y], 430
        mov dword[vx], 2
        mov dword[vy], -3
        cmp eax, 1
        jg cmm_LBB4_16
        push rbp
        mov rbp, rsp
        and dword[running], 0
        mov dword[lives], 3
        and dword[score], 0
        call reset_level
        pop rbp
cmm_LBB4_16:
        cmp dword[bricks], 0
        je reset_level
cmm_LBB4_17:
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
        call reset_level
        lea rdx, [cmm_L_str_2]
        push 13
        pop rbx
        push 35
        pop rsi
        push 8
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 31457680
        mov ecx, 5242980
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB5_17
        push 15
        pop rbx
        push 1
        pop r14
        push 3
        pop r15
        push 72
        pop r13
cmm_LBB5_2:
        call draw
cmm_LBB5_3:
        call step
        call draw
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB5_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB5_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB5_7:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB5_17
        mov r12, rax
        test r12b, 16
        jne cmm_LBB5_17
        bt r12d, 11
        jb cmm_LBB5_2
        test r12b, 2
        je cmm_LBB5_12
        mov edi, r15d
        call cmm_read_input
cmm_LBB5_12:
        test r12b, 1
        je cmm_LBB5_3
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 57
        je cmm_LBB5_18
        cmp ecx, 75
        je cmm_LBB5_19
        cmp ecx, 77
        je cmm_LBB5_20
        cmp ecx, 1
        jne cmm_LBB5_2
        jmp cmm_LBB5_17
cmm_LBB5_4:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        mov rsi, r13
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB5_2
cmm_LBB5_20:
        mov eax, dword[paddle]
        mov ecx, 325
        cmp eax, ecx
        cmovge eax, ecx
        add eax, 15
        mov dword[paddle], eax
        jmp cmm_LBB5_2
cmm_LBB5_18:
        mov dword[running], 1
        jmp cmm_LBB5_2
cmm_LBB5_19:
        mov eax, dword[paddle]
        cmp eax, 16
        push 15
        pop rcx
        cmovl eax, ecx
        add eax, -15
        mov dword[paddle], eax
        jmp cmm_LBB5_2
cmm_LBB5_17:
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
        db 65,114,114,111,119,115,32,109,111,118,101,32,32,32,83,112,97,99,101,32,108,97,117,110,99,104,32,32,32,69,115,99,32,101,120,105,116,0
cmm_L_str_1:
        db 80,114,101,115,115,32,83,112,97,99,101,32,116,111,32,115,116,97,114,116,0
cmm_L_str_2:
        db 65,114,107,97,110,111,105,100,0
align 16
cmm_initial:
        align 4
        paddle = cmm_rw + ($ - cmm_initial)
        dd 170
        align 4
        ball_x = cmm_rw + ($ - cmm_initial)
        dd 196
        align 4
        ball_y = cmm_rw + ($ - cmm_initial)
        dd 430
        align 4
        vx = cmm_rw + ($ - cmm_initial)
        dd 2
        align 4
        vy = cmm_rw + ($ - cmm_initial)
        dd 4294967293
        align 4
        lives = cmm_rw + ($ - cmm_initial)
        dd 3
        align 4
        bricks = cmm_rw + ($ - cmm_initial)
        dd 60
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
running:
        dd 0
        align 4
score:
        dd 0
        align 16
map:
        rb 60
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
