; Generated native x86-64 assembly.
intervalTest:
        mov eax, dword[t]
        inc eax
        mov dword[t], eax
        cmp eax, 10
        jne cmm_LBB0_4
        mov eax, dword[timeID]
        lea ecx, [rax - 1001]
        cmp ecx, -1000
        jb cmm_LBB0_4
        dec eax
        imul rcx, rax, 24
        lea rax, [cmm_timers]
        cmp qword[rcx + rax], 0
        je cmm_LBB0_4
        add rax, rcx
        and qword[rax], 0
cmm_LBB0_4:
        push rbp
        mov rbp, rsp
        push 70
        pop rsi
        push 100
        pop rcx
        mov edi, ecx
        mov edx, ecx
        mov r8d, 14604238
        call DrawBar
        mov esi, dword[t]
        mov ecx, esi
        neg ecx
        cmovs ecx, esi
        lea rdi, [itoa.buf+10]
        push 10
        pop r8
cmm_LBB0_5:
        mov eax, ecx
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rdi], dl
        dec rdi
        cmp ecx, 9
        mov ecx, eax
        ja cmm_LBB0_5
        test esi, esi
        js cmm_LBB0_8
        inc rdi
        jmp cmm_LBB0_9
cmm_LBB0_8:
        mov byte[rdi], 45
cmm_LBB0_9:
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
        test rdi, rdi
        sete cl
        cmp dword[frame_h], 71
        setl dl
        mov eax, dword[frame_w]
        cmp eax, 101
        setl sil
        or sil, dl
        or sil, cl
        jne cmm_LBB2_13
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        push 100
        pop r12
        push 1
        pop r14
cmm_LBB2_2:
        movzx ecx, byte[rdi]
        mov qword[rbp - 48], rcx
        test rcx, rcx
        je cmm_LBB2_12
        cmp r12d, eax
        jge cmm_LBB2_12
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 56], rdi
cmm_LBB2_5:
        cmp rdx, 16
        je cmm_LBB2_14
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx ebx, byte[rcx + rax]
        mov qword[rbp - 64], rdx
        lea r15d, [rdx + 70]
        xor r13d, r13d
cmm_LBB2_7:
        cmp r13d, 8
        je cmm_LBB2_8
        bt ebx, r13d
        jae cmm_LBB2_11
        lea edi, [r12 + r13]
        mov esi, r15d
        mov edx, r14d
        mov ecx, r14d
        xor r8d, r8d
        call DrawBar
cmm_LBB2_11:
        inc r13d
        jmp cmm_LBB2_7
cmm_LBB2_8:
        mov rdx, qword[rbp - 64]
        inc rdx
        mov rdi, qword[rbp - 56]
        jmp cmm_LBB2_5
cmm_LBB2_14:
        inc rdi
        add r12d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB2_2
cmm_LBB2_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB2_13:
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
        push 1
        pop rbx
        xor r14d, r14d
        lea r15, [cmm_timers]
cmm_LBB3_1:
        cmp r14, 24000
        je cmm_LBB3_2
        cmp qword[r14 + r15], 0
        je cmm_LBB3_4
        inc ebx
        add r14, 24
        jmp cmm_LBB3_1
cmm_LBB3_2:
        xor ebx, ebx
        jmp cmm_LBB3_5
cmm_LBB3_4:
        call cmm_ticks
        add rax, 100
        lea rcx, [intervalTest]
        mov qword[r14 + r15], rcx
        mov qword[r14 + r15 + 8], rax
        mov qword[r14 + r15 + 16], 100
cmm_LBB3_5:
        mov dword[timeID], ebx
        push 13
        pop r13
        mov bl, 1
cmm_LBB3_6:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB3_7
        cmp byte[cmm_dirty], 1
        jne cmm_LBB3_19
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB3_19:
        mov esi, 2065
        push 15
        pop rdi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB3_36
        mov r12, rax
        test r12b, 16
        jne cmm_LBB3_36
        bt r12d, 11
        jb cmm_LBB3_8
        test r12b, 2
        je cmm_LBB3_24
        push 3
        pop rdi
        call cmm_read_input
cmm_LBB3_24:
        test r12b, 1
        je cmm_LBB3_26
        call cmm_box_event
        jmp cmm_LBB3_26
cmm_LBB3_7:
        mov byte[WaitEventTimeout.started], 1
        mov rdi, r13
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB3_8:
        cmp dword[cmm_frame_pixels], 299999
        jbe cmm_LBB3_36
        cmp dword[frame_w], 500
        jne cmm_LBB3_13
        cmp dword[frame_h], 600
        jne cmm_LBB3_13
        cmp byte[cmm_left], 1
        jne cmm_LBB3_13
        cmp byte[cmm_top], 0
        jne cmm_LBB3_15
cmm_LBB3_13:
        mov edx, 39322100
        mov ecx, 1966100
        mov rdi, r13
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB3_36
        mov byte[cmm_left], bl
        mov byte[cmm_top], bl
        mov dword[frame_w], 500
        mov dword[frame_h], 600
cmm_LBB3_15:
        mov rdi, r13
        push 35
        pop rsi
        lea rdx, [cmm_L_str]
        push 6
        pop rcx
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, 500
        mov ecx, 600
        mov r8d, 14604238
        call DrawBar
        cmp dword[t], 0
        jne cmm_LBB3_26
        lea rdi, [cmm_L_str_1]
        call WriteText
cmm_LBB3_26:
        call cmm_ticks
        mov r12, rax
        xor r14d, r14d
cmm_LBB3_27:
        cmp r14, 24000
        je cmm_LBB3_6
        mov rax, qword[r14 + r15]
        test rax, rax
        je cmm_LBB3_34
        cmp qword[r14 + r15 + 8], r12
        ja cmm_LBB3_34
        mov ecx, dword[r14 + r15 + 16]
        test rcx, rcx
        je cmm_LBB3_32
        add rcx, r12
        mov qword[r14 + r15 + 8], rcx
        jmp cmm_LBB3_33
cmm_LBB3_32:
        and qword[r14 + r15], 0
cmm_LBB3_33:
        call rax
cmm_LBB3_34:
        add r14, 24
        jmp cmm_LBB3_27
cmm_LBB3_36:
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
        db 87,105,110,100,111,119,0
cmm_L_str_1:
        db 83,116,97,114,116,33,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
win1:
        rb 40
        align 4
timeID:
        dd 0
        align 4
t:
        dd 0
        align 16
cmm_timers:
        rb 24000
        align 4
cmm_dirty:
        rb 1
        align 1
itoa.buf:
        rb 12
        align 4
WaitEventTimeout.started:
        rb 1
        align 4
cmm_left:
        rb 1
        align 4
cmm_top:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
