; Generated native x86-64 assembly.
restart:
        push rbp
        mov rbp, rsp
        mov dword[px], 30
        mov dword[py], 180
        and dword[vy], 0
        mov dword[block], 280
        and dword[score], 0
        mov dword[run], 1
        pop rbp
        ret
step:
        push rbp
        mov rbp, rsp
        cmp dword[run], 0
        je cmm_LBB1_10
        mov ecx, dword[vy]
        xor eax, eax
        test ecx, ecx
        je cmm_LBB1_4
        mov edx, dword[py]
        add edx, ecx
        mov dword[py], edx
        inc ecx
        mov dword[vy], ecx
        mov eax, ecx
        cmp edx, 180
        jl cmm_LBB1_4
        mov dword[py], 180
        and dword[vy], 0
        xor eax, eax
cmm_LBB1_4:
        mov edx, dword[block]
        lea ecx, [rdx - 3]
        mov dword[block], ecx
        cmp edx, 2
        jg cmm_LBB1_6
        mov dword[block], 320
        inc dword[score]
        mov ecx, 320
cmm_LBB1_6:
        test eax, eax
        js cmm_LBB1_10
        mov eax, dword[px]
        lea edx, [rax + 20]
        cmp ecx, edx
        setl dl
        add ecx, 20
        cmp ecx, eax
        setg al
        and al, dl
        cmp al, 1
        jne cmm_LBB1_10
        mov eax, -155
        add eax, dword[py]
        cmp eax, 25
        ja cmm_LBB1_10
        mov dword[vy], -12
        add dword[score], 5
cmm_LBB1_10:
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
        mov ecx, 240
        mov r8d, 12642559
        call DrawBar
        push 35
        pop rcx
        xor edi, edi
        mov esi, 205
        mov edx, 320
        mov r8d, 7381072
        call DrawBar
        mov edi, dword[block]
        push 20
        pop rbx
        push 25
        pop r14
        mov esi, 180
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 13652032
        call DrawBar
        mov edi, dword[px]
        mov esi, dword[py]
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 3166416
        call DrawBar
        lea rdx, [cmm_L_str]
        push 8
        pop rdi
        push 10
        pop rbx
        mov esi, ebx
        call WriteText
        lea rdx, [cmm_L_str_1]
        mov edi, 240
        mov esi, ebx
        call WriteText
        mov edi, dword[score]
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [itoa.buf+10]
cmm_LBB2_1:
        mov eax, esi
        xor edx, edx
        div ebx
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB2_1
        test edi, edi
        js cmm_LBB2_4
        inc rcx
        jmp cmm_LBB2_5
cmm_LBB2_4:
        mov byte[rcx], 45
cmm_LBB2_5:
        push 10
        pop rsi
        mov edi, 280
        mov rdx, rcx
        call WriteText
        cmp dword[run], 0
        je cmm_LBB2_7
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB2_7:
        lea rdx, [cmm_L_str_2]
        push 115
        pop rdi
        push 110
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
        jne cmm_LBB4_12
        push 1
        pop r12
cmm_LBB4_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB4_12
        cmp r15d, eax
        jge cmm_LBB4_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 56], rax
        xor esi, esi
        mov qword[rbp - 64], rdx
cmm_LBB4_5:
        cmp rsi, 9
        je cmm_LBB4_13
        mov rax, qword[rbp - 56]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 72], rsi
        lea r13d, [rax + rsi]
        xor r14d, r14d
cmm_LBB4_7:
        cmp r14d, 6
        je cmm_LBB4_8
        bt ebx, r14d
        jae cmm_LBB4_11
        lea edi, [r15 + r14]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 2109504
        call DrawBar
cmm_LBB4_11:
        inc r14d
        jmp cmm_LBB4_7
cmm_LBB4_8:
        mov rsi, qword[rbp - 72]
        inc rsi
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB4_5
cmm_LBB4_13:
        inc rdx
        add r15d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB4_2
cmm_LBB4_12:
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
        mov edx, 15728960
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB5_16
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
        js cmm_LBB5_16
        mov r12, rax
        test r12b, 16
        jne cmm_LBB5_16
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
        cmp dl, 19
        je cmm_LBB5_18
        cmp ecx, 57
        je cmm_LBB5_17
        cmp ecx, 1
        jne cmm_LBB5_2
        jmp cmm_LBB5_16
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
cmm_LBB5_17:
        cmp dword[run], 0
        je cmm_LBB5_18
        cmp dword[vy], 0
        jne cmm_LBB5_2
        mov dword[vy], -12
        jmp cmm_LBB5_2
cmm_LBB5_18:
        mov dword[px], 30
        mov dword[py], 180
        and dword[vy], 0
        mov dword[block], 280
        and dword[score], 0
        mov dword[run], 1
        jmp cmm_LBB5_2
cmm_LBB5_16:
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
        db 74,85,77,80,66,85,77,80,32,32,83,112,97,99,101,32,106,117,109,112,32,32,82,32,114,101,115,116,97,114,116,0
cmm_L_str_1:
        db 83,99,111,114,101,0
cmm_L_str_2:
        db 80,114,101,115,115,32,83,112,97,99,101,0
cmm_L_str_3:
        db 74,117,109,112,66,117,109,112,0
align 16
cmm_initial:
        align 4
        px = cmm_rw + ($ - cmm_initial)
        dd 30
        align 4
        py = cmm_rw + ($ - cmm_initial)
        dd 180
        align 4
        block = cmm_rw + ($ - cmm_initial)
        dd 280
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
run:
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
