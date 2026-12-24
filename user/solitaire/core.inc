; Generated native x86-64 assembly.
num:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, edx
        push 10
        pop r8
        mov eax, edx
        cdq
        idiv r8d
        add al, 48
        mov byte[rbp - 3], al
        add dl, 48
        mov byte[rbp - 2], dl
        mov byte[rbp - 1], 0
        cmp ecx, 9
        jg cmm_LBB0_2
        mov byte[rbp - 3], dl
        mov byte[rbp - 2], 0
cmm_LBB0_2:
        lea rcx, [rbp - 3]
        xor edx, edx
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
        jne cmm_LBB1_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB1_2:
        movzx edx, byte[rcx]
        test rdx, rdx
        je cmm_LBB1_12
        cmp r12d, eax
        jge cmm_LBB1_12
        lea rax, [rdx + 8*rdx]
        mov qword[rbp - 64], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB1_5:
        cmp rdx, 9
        je cmm_LBB1_13
        mov rax, qword[rbp - 64]
        add rax, rdx
        lea rcx, [cmm_font6]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB1_7:
        cmp r14d, 6
        je cmm_LBB1_8
        bt r15d, r14d
        jae cmm_LBB1_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 44]
        call DrawBar
cmm_LBB1_11:
        inc r14d
        jmp cmm_LBB1_7
cmm_LBB1_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB1_5
cmm_LBB1_13:
        inc rcx
        add r12d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB1_2
cmm_LBB1_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
restart:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov sil, 1
        xor edi, edi
        lea r8, [counts]
        push 13
        pop r9
        lea r10, [piles]
        lea r11, [colors]
        xor ebx, ebx
        xor r14d, r14d
cmm_LBB2_2:
        cmp r14, 7
        je cmm_LBB2_6
        lea r15, [r14 + 1]
        mov dword[r8 + 4*r14], r15d
        mov ecx, edi
        xor r12d, r12d
cmm_LBB2_4:
        mov eax, ecx
        xor edx, edx
        div r9d
        cmp r15, r12
        je cmm_LBB2_1
        imul eax, eax, 13
        mov edx, esi
        sub dl, al
        movzx eax, dl
        add eax, r12d
        lea rdx, [rbx + r12]
        mov byte[r10 + rdx], al
        lea eax, [r14 + r12]
        and al, 1
        mov byte[r11 + rdx], al
        inc r12
        inc ecx
        jmp cmm_LBB2_4
cmm_LBB2_1:
        add rbx, 6
        add sil, 3
        add edi, 3
        mov r14, r15
        jmp cmm_LBB2_2
cmm_LBB2_6:
        and dword[sel], 0
        and dword[held], 0
        or dword[held_source], -1
        and dword[score], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
move_card:
        push rbp
        mov rbp, rsp
        mov eax, dword[sel]
        push 7
        pop rcx
        cdq
        idiv ecx
        mov esi, dword[held]
        test esi, esi
        je cmm_LBB3_1
        movsxd rdi, dword[held_source]
        cmp edx, edi
        je cmm_LBB3_12
        movsxd rax, edx
        lea rcx, [counts]
        movsxd r8, dword[rcx + 4*rax]
        test r8, r8
        je cmm_LBB3_8
        imul r10, rax, 6
        lea rdx, [piles]
        add rdx, r10
        movzx r9d, byte[r8 + rdx - 1]
        lea r11d, [rsi + 1]
        cmp r11d, r9d
        jne cmm_LBB3_12
        dec r8
        lea r9, [colors]
        add r9, r10
        movzx r10d, byte[r8 + r9]
        mov r8d, dword[held_color]
        cmp r8d, r10d
        je cmm_LBB3_12
        dec dword[rcx + 4*rdi]
        movsxd rdi, dword[rcx + 4*rax]
        mov byte[rdi + rdx], sil
        lea edx, [rdi + 1]
        mov dword[rcx + 4*rax], edx
        mov byte[rdi + r9], r8b
        jmp cmm_LBB3_10
cmm_LBB3_1:
        movsxd rax, edx
        lea rcx, [counts]
        movsxd rcx, dword[rcx + 4*rax]
        test rcx, rcx
        je cmm_LBB3_12
        imul rdx, rax, 6
        lea rsi, [piles]
        add rsi, rdx
        movzx esi, byte[rcx + rsi - 1]
        mov dword[held], esi
        lea rsi, [colors]
        add rsi, rdx
        movzx ecx, byte[rcx + rsi - 1]
        mov dword[held_color], ecx
        jmp cmm_LBB3_11
cmm_LBB3_8:
        cmp esi, 13
        jne cmm_LBB3_12
        dec dword[rcx + 4*rdi]
        movsxd rdx, dword[rcx + 4*rax]
        imul rsi, rax, 6
        lea rdi, [piles]
        add rdi, rsi
        mov byte[rdx + rdi], 13
        mov dil, byte[held_color]
        lea r8d, [rdx + 1]
        mov dword[rcx + 4*rax], r8d
        lea rax, [colors]
        add rax, rsi
        mov byte[rdx + rax], dil
cmm_LBB3_10:
        add dword[score], 5
        and dword[held], 0
        push -1
        pop rax
cmm_LBB3_11:
        mov dword[held_source], eax
cmm_LBB3_12:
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
        mov edx, 420
        mov ecx, 360
        mov r8d, 2121760
        call DrawBar
        lea rax, [piles]
        mov qword[rbp - 48], rax
cmm_LBB4_1:
        cmp r14, 7
        je cmm_LBB4_8
        imul r12d, r14d, 58
        lea r13d, [r12 + 10]
        mov edi, r13d
        push 20
        pop rsi
        push 50
        pop rdx
        push 70
        pop rcx
        mov r8d, 1589272
        call DrawBar
        add r12d, 30
        push 100
        pop rax
        mov ebx, eax
        xor r15d, r15d
cmm_LBB4_3:
        lea rax, [counts]
        movsxd rcx, dword[rax + 4*r14]
        cmp r15, rcx
        jge cmm_LBB4_7
        mov eax, dword[sel]
        cdq
        push 7
        pop rsi
        idiv esi
        xor rdx, r14
        dec ecx
        xor rcx, r15
        or rcx, rdx
        mov r8d, 13684800
        je cmm_LBB4_6
        mov r8d, 16777215
cmm_LBB4_6:
        mov edi, r13d
        mov esi, ebx
        push 50
        pop rdx
        push 70
        pop rcx
        call DrawBar
        mov rax, qword[rbp - 48]
        movzx edx, byte[rax + r15]
        lea esi, [rbx + 28]
        mov edi, r12d
        call num
        inc r15
        add ebx, 30
        jmp cmm_LBB4_3
cmm_LBB4_7:
        inc r14
        add qword[rbp - 48], 6
        jmp cmm_LBB4_1
cmm_LBB4_8:
        lea rcx, [cmm_L_str]
        push 10
        pop rdi
        mov esi, 330
        mov edx, 16777215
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
        call restart
        lea rdx, [cmm_L_str_1]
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
        mov edx, 23593380
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB6_18
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r15
        push 1
        pop r12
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
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_18
        mov r13, rax
        test r13b, 16
        jne cmm_LBB6_18
        bt r13d, 11
        jb cmm_LBB6_2
        test r13b, 2
        je cmm_LBB6_12
        mov edi, r15d
        call cmm_read_input
cmm_LBB6_12:
        test r13b, 1
        je cmm_LBB6_3
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 19
        je cmm_LBB6_19
        cmp ecx, 57
        je cmm_LBB6_20
        cmp ecx, 75
        je cmm_LBB6_21
        cmp ecx, 77
        je cmm_LBB6_23
        cmp ecx, 1
        jne cmm_LBB6_2
        jmp cmm_LBB6_18
cmm_LBB6_4:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB6_2
cmm_LBB6_20:
        call move_card
        jmp cmm_LBB6_2
cmm_LBB6_19:
        call restart
        jmp cmm_LBB6_2
cmm_LBB6_21:
        mov ecx, dword[sel]
        mov eax, ecx
        cdq
        push 7
        pop rsi
        idiv esi
        test edx, edx
        je cmm_LBB6_2
        dec ecx
        mov dword[sel], ecx
        jmp cmm_LBB6_2
cmm_LBB6_23:
        mov ecx, dword[sel]
        mov eax, ecx
        cdq
        push 7
        pop rsi
        idiv esi
        cmp edx, 5
        jg cmm_LBB6_2
        inc ecx
        mov dword[sel], ecx
        jmp cmm_LBB6_2
cmm_LBB6_18:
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
        db 65,114,114,111,119,115,32,115,101,108,101,99,116,32,99,111,108,117,109,110,32,32,83,112,97,99,101,32,109,111,118,101,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_1:
        db 83,111,108,105,116,97,105,114,101,0
align 16
cmm_initial:
        align 4
        held_source = cmm_rw + ($ - cmm_initial)
        dd 4294967295
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
sel:
        dd 0
        align 4
held:
        dd 0
        align 4
held_color:
        dd 0
        align 4
score:
        dd 0
        align 16
counts:
        rb 28
        align 16
piles:
        rb 42
        align 16
colors:
        rb 42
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
