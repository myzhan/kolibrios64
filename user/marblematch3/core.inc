; Generated native x86-64 assembly.
seed_board:
        push rbp
        mov rbp, rsp
        mov cx, 3
        mov si, 5
        lea rdi, [board]
        xor r8d, r8d
        xor r9d, r9d
cmm_LBB0_1:
        mov eax, r8d
        shr eax, 3
        imul r10d, eax, 7
        lea eax, [rcx + r10]
        xor edx, edx
        div si
        cmp r9, 64
        je cmm_LBB0_3
        add r10b, cl
        lea eax, [rax + 4*rax]
        sub r10b, al
        mov byte[r9 + rdi], r10b
        inc r9
        add ecx, 17
        inc r8d
        jmp cmm_LBB0_1
cmm_LBB0_3:
        pop rbp
        ret
refill:
        push rbp
        mov rbp, rsp
        lea rsi, [board]
        mov edi, dword[score]
        xor r8d, r8d
        push 5
        pop r9
cmm_LBB1_1:
        cmp r8, 8
        je cmm_LBB1_8
        mov ecx, edi
        xor r10d, r10d
cmm_LBB1_3:
        cmp r10, 8
        je cmm_LBB1_7
        cmp byte[rsi + r10], 0
        jne cmm_LBB1_6
        mov eax, ecx
        cdq
        idiv r9d
        inc dl
        mov byte[rsi + r10], dl
cmm_LBB1_6:
        inc r10
        add ecx, 11
        jmp cmm_LBB1_3
cmm_LBB1_7:
        inc r8
        add edi, 13
        add rsi, 8
        jmp cmm_LBB1_1
cmm_LBB1_8:
        pop rbp
        ret
clear_matches:
        xor ecx, ecx
        lea rax, [matched]
cmm_LBB2_1:
        cmp rcx, 64
        je cmm_LBB2_2
        mov byte[rcx + rax], 0
        inc rcx
        jmp cmm_LBB2_1
cmm_LBB2_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor edx, edx
        lea rcx, [board]
        push 1
        pop rsi
        xor edi, edi
cmm_LBB2_3:
        cmp edi, 8
        je cmm_LBB2_4
        lea r8d, [8*rdi]
        xor r9d, r9d
cmm_LBB2_12:
        cmp r9d, 7
        ja cmm_LBB2_22
        mov ebx, r9d
        lea r10d, [rdx + r9]
        or r9d, r8d
        mov r14b, byte[r9 + rcx]
        mov r11, rsi
cmm_LBB2_14:
        lea r9, [rbx + r11]
        cmp r9, 7
        ja cmm_LBB2_18
        test r14b, r14b
        je cmm_LBB2_18
        lea r15, [r10 + r11]
        cmp byte[rcx + r15], r14b
        jne cmm_LBB2_18
        inc r11
        jmp cmm_LBB2_14
cmm_LBB2_18:
        test r14b, r14b
        setne bl
        cmp r11, 3
        setae r14b
        test bl, r14b
        je cmm_LBB2_12
        xor ebx, ebx
cmm_LBB2_20:
        cmp r11, rbx
        je cmm_LBB2_12
        lea r14, [r10 + rbx]
        mov byte[rax + r14], 1
        inc rbx
        jmp cmm_LBB2_20
cmm_LBB2_22:
        inc edi
        add edx, 8
        jmp cmm_LBB2_3
cmm_LBB2_4:
        lea rdx, [board+8]
        xor esi, esi
        push 1
        pop rdi
cmm_LBB2_5:
        cmp rsi, 8
        je cmm_LBB2_6
        xor r8d, r8d
cmm_LBB2_24:
        cmp r8d, 7
        ja cmm_LBB2_34
        lea r9d, [8*r8]
        lea r10d, [rsi + 8*r8]
        mov r11b, byte[r10 + rcx]
        mov ebx, r8d
        lea r14, [rdx + 8*rbx]
        mov r10, rdi
cmm_LBB2_26:
        lea r8, [rbx + r10]
        cmp r8, 7
        ja cmm_LBB2_30
        test r11b, r11b
        je cmm_LBB2_30
        cmp byte[r14 + 8*r10 - 8], r11b
        jne cmm_LBB2_30
        inc r10
        jmp cmm_LBB2_26
cmm_LBB2_30:
        test r11b, r11b
        setne r11b
        cmp r10, 3
        setae bl
        test r11b, bl
        je cmm_LBB2_24
        add r9d, esi
cmm_LBB2_32:
        sub r10, 1
        jb cmm_LBB2_24
        mov r11d, r9d
        mov byte[r11 + rax], 1
        add r9d, 8
        jmp cmm_LBB2_32
cmm_LBB2_34:
        inc rsi
        inc rdx
        jmp cmm_LBB2_5
cmm_LBB2_6:
        xor edx, edx
        xor ebx, ebx
cmm_LBB2_7:
        cmp rdx, 64
        je cmm_LBB2_35
        cmp byte[rdx + rax], 0
        je cmm_LBB2_10
        mov byte[rdx + rcx], 0
        inc ebx
cmm_LBB2_10:
        inc rdx
        jmp cmm_LBB2_7
cmm_LBB2_35:
        test ebx, ebx
        je cmm_LBB2_37
        imul eax, ebx, 10
        add dword[score], eax
        call refill
cmm_LBB2_37:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
swap_sel:
        mov eax, dword[sel]
        push 8
        pop rcx
        cdq
        idiv ecx
        add edi, edx
        add esi, eax
        cmp edi, 8
        setae cl
        cmp esi, 8
        setae r8b
        or r8b, cl
        jne cmm_LBB3_4
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        movsxd rbx, eax
        movsxd r15, edx
        lea rax, [r15 + 8*rbx]
        lea r14, [board]
        mov cl, byte[r14 + rax]
        lea r12d, [rdi + 8*rsi]
        mov dl, byte[r12 + r14]
        mov byte[r14 + rax], dl
        mov byte[r12 + r14], cl
        call clear_matches
        test eax, eax
        jne cmm_LBB3_3
        shl rbx, 3
        add rbx, r15
        mov al, byte[r14 + rbx]
        mov cl, byte[r12 + r14]
        mov byte[r14 + rbx], cl
        mov byte[r12 + r14], al
cmm_LBB3_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
cmm_LBB3_4:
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
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 320
        mov ecx, 360
        mov r8d, 1581104
        call DrawBar
        push 32
        pop rbx
        xor eax, eax
cmm_LBB4_1:
        cmp rax, 8
        je cmm_LBB4_16
        mov qword[rbp - 48], rax
        imul r12d, eax, 36
        lea r13d, [r12 + 2]
        inc r12d
        mov r15, -288
        mov qword[rbp - 56], r14
cmm_LBB4_3:
        test r15, r15
        je cmm_LBB4_15
        lea rax, [board]
        movzx eax, byte[r14 + rax]
        cmp eax, 1
        je cmm_LBB4_5
        cmp eax, 2
        je cmm_LBB4_10
        cmp eax, 3
        jne cmm_LBB4_8
        mov r8d, 5292128
        jmp cmm_LBB4_12
cmm_LBB4_10:
        mov r8d, 4235488
        jmp cmm_LBB4_12
cmm_LBB4_5:
        mov r8d, 14696512
        jmp cmm_LBB4_12
cmm_LBB4_8:
        mov r8d, 13672512
        cmp al, 4
        je cmm_LBB4_12
        mov r8d, 10510544
cmm_LBB4_12:
        lea edi, [r15 + 290]
        mov esi, r13d
        mov edx, ebx
        mov ecx, ebx
        call DrawBar
        mov eax, dword[sel]
        cmp r14, rax
        jne cmm_LBB4_14
        lea edi, [r15 + 289]
        mov esi, r12d
        push 34
        pop rdx
        push 2
        pop rcx
        mov r8d, 16777215
        call DrawBar
cmm_LBB4_14:
        add r15, 36
        inc r14
        jmp cmm_LBB4_3
cmm_LBB4_15:
        mov rax, qword[rbp - 48]
        inc rax
        mov r14, qword[rbp - 56]
        add r14, 8
        jmp cmm_LBB4_1
cmm_LBB4_16:
        lea rsi, [cmm_L_str]
        push 10
        pop rbx
        mov edi, ebx
        call WriteText
        lea rsi, [cmm_L_str_1]
        mov edi, 220
        call WriteText
        mov edi, dword[score]
        mov ecx, edi
        neg ecx
        cmovs ecx, edi
        lea rsi, [itoa.buf+10]
cmm_LBB4_17:
        mov eax, ecx
        xor edx, edx
        div ebx
        or dl, 48
        mov byte[rsi], dl
        dec rsi
        cmp ecx, 9
        mov ecx, eax
        ja cmm_LBB4_17
        test edi, edi
        js cmm_LBB4_20
        inc rsi
        jmp cmm_LBB4_21
cmm_LBB4_20:
        mov byte[rsi], 45
cmm_LBB4_21:
        mov edi, 265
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
        test rsi, rsi
        setne al
        cmp dword[frame_h], 301
        setge cl
        and cl, al
        mov eax, dword[frame_w]
        cmp edi, eax
        setl dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB6_13
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, edi
        push 1
        pop r15
cmm_LBB6_2:
        movzx ecx, byte[rsi]
        test rcx, rcx
        je cmm_LBB6_12
        cmp r14d, eax
        jge cmm_LBB6_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 56], rsi
cmm_LBB6_5:
        cmp rdx, 9
        je cmm_LBB6_14
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov qword[rbp - 64], rdx
        lea r12d, [rdx + 300]
        xor r13d, r13d
cmm_LBB6_7:
        cmp r13d, 6
        je cmm_LBB6_8
        bt ebx, r13d
        jae cmm_LBB6_11
        lea edi, [r14 + r13]
        mov esi, r12d
        mov edx, r15d
        mov ecx, r15d
        mov r8d, 16777215
        call DrawBar
cmm_LBB6_11:
        inc r13d
        jmp cmm_LBB6_7
cmm_LBB6_8:
        mov rdx, qword[rbp - 64]
        inc rdx
        mov rsi, qword[rbp - 56]
        jmp cmm_LBB6_5
cmm_LBB6_14:
        inc rsi
        add r14d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB6_2
cmm_LBB6_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB6_13:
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
        call seed_board
        lea rdx, [cmm_L_str_2]
        push 13
        pop rbx
        push 35
        pop rsi
        push 14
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
        jne cmm_LBB7_27
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r13
        push 1
        pop r12
cmm_LBB7_2:
        call draw
cmm_LBB7_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB7_19
        cmp byte[cmm_dirty], 1
        jne cmm_LBB7_6
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB7_6:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_27
        mov r15, rax
        test r15b, 16
        jne cmm_LBB7_27
        bt r15d, 11
        jb cmm_LBB7_2
        test r15b, 2
        je cmm_LBB7_11
        mov edi, r13d
        call cmm_read_input
cmm_LBB7_11:
        test r15b, 1
        je cmm_LBB7_3
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 19
        je cmm_LBB7_26
        cmp ecx, 57
        je cmm_LBB7_20
        cmp ecx, 72
        je cmm_LBB7_21
        cmp ecx, 75
        je cmm_LBB7_23
        cmp ecx, 77
        je cmm_LBB7_20
        cmp ecx, 80
        je cmm_LBB7_22
        cmp ecx, 1
        jne cmm_LBB7_2
        jmp cmm_LBB7_27
cmm_LBB7_19:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB7_2
cmm_LBB7_20:
        push 1
        jmp cmm_LBB7_24
cmm_LBB7_21:
        xor edi, edi
        push -1
        pop rsi
        call swap_sel
        jmp cmm_LBB7_2
cmm_LBB7_22:
        xor edi, edi
        push 1
        pop rsi
        call swap_sel
        jmp cmm_LBB7_2
cmm_LBB7_23:
        push -1
cmm_LBB7_24:
        pop rdi
        xor esi, esi
        call swap_sel
        jmp cmm_LBB7_2
cmm_LBB7_26:
        and dword[score], 0
        call seed_board
        jmp cmm_LBB7_2
cmm_LBB7_27:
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
        db 65,114,114,111,119,115,32,115,101,108,101,99,116,32,32,32,83,112,97,99,101,32,115,119,97,112,32,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_1:
        db 83,99,111,114,101,0
cmm_L_str_2:
        db 77,97,114,98,108,101,32,77,97,116,99,104,32,51,0
align 16
cmm_initial:
        align 4
        running = cmm_rw + ($ - cmm_initial)
        dd 1
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
sel:
        dd 0
        align 4
score:
        dd 0
        align 16
board:
        rb 64
        align 16
matched:
        rb 64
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
