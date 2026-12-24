; Generated native x86-64 assembly.
draw:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 200
        mov ecx, 170
        mov r8d, 16777168
        call DrawBar
        lea rcx, [cmm_L_str]
        push 50
        pop rbx
        push 15
        pop rsi
        mov edi, ebx
        mov edx, 2109504
        call WriteText
        push 40
        pop rdi
        push 3
        pop rsi
        call DefineHiddenButton
        lea rcx, [cmm_L_str_1]
        push 46
        pop rsi
        mov edi, ebx
        xor edx, edx
        call WriteText
        push 70
        pop rdi
        push 4
        pop rsi
        call DefineHiddenButton
        lea rcx, [cmm_L_str_2]
        push 76
        pop rsi
        mov edi, ebx
        xor edx, edx
        call WriteText
        push 100
        pop rdi
        push 5
        pop rsi
        call DefineHiddenButton
        lea rcx, [cmm_L_str_3]
        push 106
        pop rsi
        mov edi, ebx
        xor edx, edx
        call WriteText
        mov eax, dword[message]
        test eax, eax
        je cmm_LBB0_5
        cmp eax, 1
        jne cmm_LBB0_3
        lea rcx, [cmm_L_str_4]
        jmp cmm_LBB0_4
cmm_LBB0_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB0_3:
        cmp eax, 2
        lea rax, [cmm_L_str_5]
        lea rcx, [cmm_L_str_6]
        cmove rcx, rax
cmm_LBB0_4:
        push 20
        pop rdi
        mov esi, 140
        mov edx, 2113664
        add rsp, 8
        pop rbx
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
cmm_LBB1_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB1_5
        jmp cmm_LBB1_2
cmm_LBB1_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB1_2:
        cmp r11, rdx
        jl cmm_LBB1_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB1_1
cmm_LBB1_5:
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
        jne cmm_LBB2_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB2_2:
        movzx edx, byte[rcx]
        test rdx, rdx
        je cmm_LBB2_12
        cmp r12d, eax
        jge cmm_LBB2_12
        lea rax, [rdx + 8*rdx]
        mov qword[rbp - 64], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB2_5:
        cmp rdx, 9
        je cmm_LBB2_13
        mov rax, qword[rbp - 64]
        add rax, rdx
        lea rcx, [cmm_font6]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB2_7:
        cmp r14d, 6
        je cmm_LBB2_8
        bt r15d, r14d
        jae cmm_LBB2_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 44]
        call DrawBar
cmm_LBB2_11:
        inc r14d
        jmp cmm_LBB2_7
cmm_LBB2_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB2_5
cmm_LBB2_13:
        inc rcx
        add r12d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB2_2
cmm_LBB2_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DefineHiddenButton:
        push rbp
        mov rbp, rsp
        or esi, 1073741824
        mov eax, dword[cmm_count]
        lea rdx, [cmm_buttons+16]
        xor ecx, ecx
cmm_LBB3_1:
        cmp rax, rcx
        je cmm_LBB3_4
        cmp dword[rdx], esi
        je cmm_LBB3_5
        inc rcx
        add rdx, 20
        jmp cmm_LBB3_1
cmm_LBB3_4:
        mov ecx, eax
cmm_LBB3_5:
        cmp ecx, 512
        je cmm_LBB3_9
        cmp ecx, eax
        jne cmm_LBB3_8
        inc eax
        mov dword[cmm_count], eax
cmm_LBB3_8:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [cmm_buttons]
        mov dword[rax + rcx], 30
        mov dword[rax + rcx + 4], edi
        mov rdx, 85899346060
        mov qword[rax + rcx + 8], rdx
        mov dword[rax + rcx + 16], esi
cmm_LBB3_9:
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
        lea rdx, [cmm_L_str_7]
        push 13
        pop rbx
        push 35
        pop rsi
        push 15
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 11141320
        mov ecx, 6553700
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB4_22
        push 15
        pop rbx
        push -1
        pop r14
        push 3
        pop r15
        lea r12, [cmm_buttons]
cmm_LBB4_2:
        call draw
cmm_LBB4_3:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB4_4
        cmp byte[cmm_dirty], 1
        jne cmm_LBB4_7
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB4_7:
        xor eax, eax
        cmp dword[cmm_count], 0
        setne al
        lea rsi, [2*rax + 2065]
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB4_22
        mov r13, rax
        test r13b, 16
        jne cmm_LBB4_22
        bt r13d, 11
        jb cmm_LBB4_2
        test r13b, 2
        je cmm_LBB4_20
        mov edi, r15d
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB4_12
cmm_LBB4_20:
        test r13b, 1
        je cmm_LBB4_3
        call cmm_box_event
        mov rcx, 1095216660480
        and rax, rcx
        mov rcx, 4294967296
        cmp rax, rcx
        jne cmm_LBB4_3
        jmp cmm_LBB4_22
cmm_LBB4_12:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[cmm_count]
        imul rdx, rdx, 20
cmm_LBB4_13:
        test rdx, rdx
        je cmm_LBB4_20
        mov esi, ecx
        sub esi, dword[rdx + r12 - 20]
        cmp esi, dword[rdx + r12 - 12]
        jae cmm_LBB4_16
        mov esi, eax
        sub esi, dword[rdx + r12 - 16]
        cmp esi, dword[rdx + r12 - 8]
        jb cmm_LBB4_17
cmm_LBB4_16:
        add rdx, -20
        jmp cmm_LBB4_13
cmm_LBB4_17:
        mov eax, dword[rdx + r12 - 4]
        cmp ax, 1
        je cmm_LBB4_22
        cmp ax, 3
        jb cmm_LBB4_3
        movzx eax, ax
        add eax, -2
        mov dword[message], eax
        jmp cmm_LBB4_2
cmm_LBB4_4:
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
        jmp cmm_LBB4_2
cmm_LBB4_22:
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
        db 77,101,115,115,97,103,101,32,98,111,120,101,115,0
cmm_L_str_1:
        db 83,105,109,112,108,101,0
cmm_L_str_2:
        db 84,104,114,101,101,32,98,117,116,116,111,110,115,0
cmm_L_str_3:
        db 67,117,115,116,111,109,32,109,101,115,115,97,103,101,0
cmm_L_str_4:
        db 72,101,108,108,111,33,0
cmm_L_str_5:
        db 79,110,101,32,32,84,119,111,32,32,84,104,114,101,101,0
cmm_L_str_6:
        db 78,97,116,105,118,101,32,100,105,97,108,111,103,0
cmm_L_str_7:
        db 77,101,115,115,97,103,101,66,111,120,32,100,101,109,111,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
message:
        dd 0
        align 4
cmm_dirty:
        rb 1
        align 4
cmm_count:
        rb 4
        align 16
cmm_buttons:
        rb 10240
        align 4
WaitEventTimeout.started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
