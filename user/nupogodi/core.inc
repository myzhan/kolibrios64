; Generated native x86-64 assembly.
new_egg:
        push rbp
        mov rbp, rsp
        mov eax, dword[egg_lane]
        inc eax
        push 4
        pop rcx
        cdq
        idiv ecx
        mov dword[egg_lane], edx
        imul eax, edx, 80
        add eax, 35
        mov dword[egg_x], eax
        mov dword[egg_y], 35
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor r15d, r15d
        xor edi, edi
        xor esi, esi
        mov edx, 320
        mov ecx, 360
        mov r8d, 12118271
        call DrawBar
        push 60
        pop rcx
        xor edi, edi
        mov esi, 300
        mov edx, 320
        mov r8d, 7381056
        call DrawBar
        push 2
        pop rcx
        xor edi, edi
        mov esi, 300
        mov edx, 320
        mov r8d, 4218912
        call DrawBar
        mov edi, dword[wolf]
        push 50
        pop rdx
        push 30
        pop rcx
        mov esi, 270
        mov r8d, 13664320
        call DrawBar
        mov edi, dword[wolf]
        add edi, 8
        push 34
        pop rdx
        push 18
        pop rcx
        mov esi, 260
        mov r8d, 11558960
        call DrawBar
        mov edi, dword[egg_x]
        mov esi, dword[egg_y]
        push 12
        pop rdx
        push 16
        pop rcx
        mov r8d, 16777215
        call DrawBar
        push 10
        pop rbx
        mov r14d, ebx
cmm_LBB1_1:
        cmp r15d, dword[lives]
        jge cmm_LBB1_3
        mov edi, r14d
        mov esi, ebx
        mov edx, ebx
        mov ecx, ebx
        mov r8d, 13639712
        call DrawBar
        inc r15d
        add r14d, 14
        jmp cmm_LBB1_1
cmm_LBB1_3:
        lea rdx, [cmm_L_str]
        push 12
        pop rsi
        mov edi, 220
        call WriteText
        lea rdx, [cmm_L_str_1]
        push 30
        pop rsi
        mov edi, 220
        call WriteText
        mov edi, dword[score]
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [itoa.buf+10]
        push 10
        pop r8
cmm_LBB1_4:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB1_4
        test edi, edi
        js cmm_LBB1_7
        inc rcx
        jmp cmm_LBB1_8
cmm_LBB1_7:
        mov byte[rcx], 45
cmm_LBB1_8:
        push 30
        pop rsi
        mov edi, 265
        mov rdx, rcx
        call WriteText
        cmp dword[running], 0
        je cmm_LBB1_10
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB1_10:
        lea rdx, [cmm_L_str_2]
        push 105
        pop rdi
        mov esi, 180
        add rsp, 8
        pop rbx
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
step:
        cmp dword[running], 0
        je cmm_LBB4_4
        inc dword[tick]
        mov eax, dword[egg_y]
        lea ecx, [rax + 3]
        mov dword[egg_y], ecx
        cmp eax, 257
        jl cmm_LBB4_4
        push rbp
        mov rbp, rsp
        mov eax, dword[egg_x]
        lea ecx, [rax + 12]
        mov edx, dword[wolf]
        cmp ecx, edx
        setl cl
        add edx, 50
        cmp eax, edx
        setg al
        or al, cl
        lea rcx, [lives]
        lea rdx, [score]
        cmovne rdx, rcx
        movzx eax, al
        neg eax
        or eax, 1
        add dword[rdx], eax
        call new_egg
        cmp dword[lives], 0
        pop rbp
        jle cmm_LBB4_3
cmm_LBB4_4:
        ret
cmm_LBB4_3:
        and dword[running], 0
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
        lea rdx, [cmm_L_str_3]
        push 13
        pop rbx
        push 35
        pop rsi
        push 9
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
        mov eax, dword[wolf]
        mov ecx, 258
        cmp eax, ecx
        cmovge eax, ecx
        add eax, 12
        mov dword[wolf], eax
        jmp cmm_LBB5_2
cmm_LBB5_18:
        mov dword[running], 1
        mov dword[lives], 3
        and dword[score], 0
        call new_egg
        jmp cmm_LBB5_2
cmm_LBB5_19:
        mov eax, dword[wolf]
        cmp eax, 13
        push 12
        pop rcx
        cmovl eax, ecx
        add eax, -12
        mov dword[wolf], eax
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
        db 78,85,32,80,79,71,79,68,73,0
cmm_L_str_1:
        db 83,99,111,114,101,0
cmm_L_str_2:
        db 83,112,97,99,101,58,32,115,116,97,114,116,0
cmm_L_str_3:
        db 78,117,32,80,111,103,111,100,105,0
align 16
cmm_initial:
        align 4
        wolf = cmm_rw + ($ - cmm_initial)
        dd 135
        align 4
        egg_x = cmm_rw + ($ - cmm_initial)
        dd 40
        align 4
        egg_y = cmm_rw + ($ - cmm_initial)
        dd 35
        align 4
        lives = cmm_rw + ($ - cmm_initial)
        dd 3
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
egg_lane:
        dd 0
        align 4
score:
        dd 0
        align 4
running:
        dd 0
        align 4
tick:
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
