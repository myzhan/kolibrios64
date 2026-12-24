; Generated native x86-64 assembly.
reset_game:
        push rbp
        mov rbp, rsp
        and dword[vy], 0
        and dword[score], 0
        mov dword[py], 140
        mov dword[enemy], 300
        mov dword[lives], 3
        mov dword[running], 1
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor edi, edi
        xor esi, esi
        mov edx, 320
        mov ecx, 200
        mov r8d, 8440048
        call DrawBar
        push 30
        pop rcx
        xor edi, edi
        mov esi, 170
        mov edx, 320
        mov r8d, 5283920
        call DrawBar
        mov esi, dword[py]
        push 35
        pop rdi
        push 25
        pop r14
        mov edx, r14d
        mov ecx, r14d
        mov r8d, 15769664
        call DrawBar
        mov esi, dword[py]
        add esi, -8
        push 42
        pop rdi
        push 12
        pop rdx
        push 10
        pop rbx
        mov ecx, ebx
        mov r8d, 15769664
        call DrawBar
        mov edi, dword[enemy]
        push 20
        pop rdx
        mov esi, 145
        mov ecx, r14d
        mov r8d, 11546672
        call DrawBar
        lea rdx, [cmm_L_str]
        push 8
        pop rdi
        mov esi, ebx
        call WriteText
        lea rdx, [cmm_L_str_1]
        mov edi, 190
        mov esi, ebx
        call WriteText
        mov edi, dword[score]
        call itoa
        mov edi, 240
        mov esi, ebx
        mov rdx, rax
        call WriteText
        lea rdx, [cmm_L_str_2]
        push 28
        pop rbx
        mov edi, 190
        mov esi, ebx
        call WriteText
        mov edi, dword[lives]
        call itoa
        mov edi, 240
        mov esi, ebx
        mov rdx, rax
        call WriteText
        cmp dword[running], 0
        je cmm_LBB1_2
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB1_2:
        lea rdx, [cmm_L_str_3]
        push 105
        pop rdi
        push 90
        pop rsi
        pop rbx
        pop r14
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
        mov r8d, 2109504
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
itoa:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [itoa.buf+10]
        push 10
        pop r8
cmm_LBB4_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB4_1
        test edi, edi
        js cmm_LBB4_4
        inc rcx
        jmp cmm_LBB4_5
cmm_LBB4_4:
        mov byte[rcx], 45
cmm_LBB4_5:
        mov rax, rcx
        pop rbp
        ret
step:
        push rbp
        mov rbp, rsp
        cmp dword[running], 0
        je cmm_LBB5_11
        mov eax, dword[vy]
        test eax, eax
        je cmm_LBB5_4
        mov ecx, dword[py]
        add ecx, eax
        mov dword[py], ecx
        inc eax
        mov dword[vy], eax
        cmp ecx, 140
        jl cmm_LBB5_4
        mov dword[py], 140
        and dword[vy], 0
cmm_LBB5_4:
        mov ecx, dword[enemy]
        lea eax, [rcx - 4]
        mov dword[enemy], eax
        cmp ecx, 3
        jg cmm_LBB5_6
        mov dword[enemy], 320
        inc dword[score]
        jmp cmm_LBB5_11
cmm_LBB5_6:
        cmp eax, 59
        ja cmm_LBB5_11
        cmp eax, 16
        jb cmm_LBB5_11
        cmp dword[py], 116
        jl cmm_LBB5_11
        mov eax, dword[lives]
        lea ecx, [rax - 1]
        mov dword[lives], ecx
        mov dword[enemy], 320
        cmp eax, 1
        jg cmm_LBB5_11
        and dword[running], 0
cmm_LBB5_11:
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
        lea rdx, [cmm_L_str_4]
        push 13
        pop rbx
        push 35
        pop rsi
        push 10
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 13107520
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB6_16
        push 15
        pop rbx
        push 1
        pop r14
        push 3
        pop r15
        push 72
        pop r13
cmm_LBB6_2:
        call draw
cmm_LBB6_3:
        call step
        call draw
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB6_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB6_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB6_7:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_16
        mov r12, rax
        test r12b, 16
        jne cmm_LBB6_16
        bt r12d, 11
        jb cmm_LBB6_2
        test r12b, 2
        je cmm_LBB6_12
        mov edi, r15d
        call cmm_read_input
cmm_LBB6_12:
        test r12b, 1
        je cmm_LBB6_3
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 19
        je cmm_LBB6_18
        cmp ecx, 57
        je cmm_LBB6_17
        cmp ecx, 1
        jne cmm_LBB6_2
        jmp cmm_LBB6_16
cmm_LBB6_4:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        mov rsi, r13
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB6_2
cmm_LBB6_17:
        cmp dword[running], 0
        je cmm_LBB6_18
        cmp dword[vy], 0
        jne cmm_LBB6_2
        mov dword[vy], -12
        jmp cmm_LBB6_2
cmm_LBB6_18:
        and dword[vy], 0
        and dword[score], 0
        mov dword[py], 140
        mov dword[enemy], 300
        mov dword[lives], 3
        mov dword[running], 1
        jmp cmm_LBB6_2
cmm_LBB6_16:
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
        db 80,73,71,32,82,85,78,0
cmm_L_str_1:
        db 83,99,111,114,101,0
cmm_L_str_2:
        db 76,105,118,101,115,0
cmm_L_str_3:
        db 83,112,97,99,101,58,32,115,116,97,114,116,32,47,32,106,117,109,112,0
cmm_L_str_4:
        db 80,105,103,32,82,117,110,110,101,114,0
align 16
cmm_initial:
        align 4
        py = cmm_rw + ($ - cmm_initial)
        dd 140
        align 4
        enemy = cmm_rw + ($ - cmm_initial)
        dd 300
        align 4
        lives = cmm_rw + ($ - cmm_initial)
        dd 3
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
vy:
        dd 0
        align 4
score:
        dd 0
        align 4
running:
        dd 0
        align 4
cmm_dirty:
        rb 1
        align 1
itoa.buf:
        rb 12
        align 4
WaitEventTimeout.started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
