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
        add edx, edi
        add ecx, esi
        mov eax, dword[frame_h]
        cmp ecx, eax
        cmovge ecx, eax
        mov eax, dword[frame_w]
        cmp edx, eax
        cmovge edx, eax
        mov edi, edi
        movsxd rdx, edx
        mov r8d, eax
        imul eax, esi
        lea r9, [frame]
cmm_LBB1_1:
        mov r10, rdi
        cmp esi, ecx
        jge cmm_LBB1_5
        jmp cmm_LBB1_2
cmm_LBB1_4:
        lea r11d, [rax + r10]
        mov dword[r9 + 4*r11], 14604238
        inc r10
cmm_LBB1_2:
        cmp r10, rdx
        jl cmm_LBB1_4
        inc esi
        add rax, r8
        jmp cmm_LBB1_1
cmm_LBB1_5:
        mov byte[cmm_dirty], 1
        pop rbp
        ret
WriteText:
        cmp dword[frame_w], 101
        jl cmm_LBB2_3
        cmp dword[frame_h], 86
        jl cmm_LBB2_3
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        push 100
        pop rdi
        push 70
        pop rsi
        xor edx, edx
        call cmm_text
        mov byte[cmm_dirty], 1
        pop rbp
cmm_LBB2_3:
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
        jne cmm_LBB3_18
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB3_18:
        mov esi, 2065
        push 15
        pop rdi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB3_33
        test al, 16
        jne cmm_LBB3_33
        bt eax, 11
        jb cmm_LBB3_8
        and eax, 3
        cmp eax, 1
        jne cmm_LBB3_23
        push 2
        pop rdi
        call cmm_read_input
        jmp cmm_LBB3_23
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
        cmp dword[frame_w], 500
        jne cmm_LBB3_12
        cmp dword[frame_h], 600
        jne cmm_LBB3_12
        cmp byte[cmm_left], 1
        jne cmm_LBB3_12
        cmp byte[cmm_top], 0
        jne cmm_LBB3_14
cmm_LBB3_12:
        mov edx, 39322100
        mov ecx, 1966100
        mov rdi, r13
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB3_33
        mov byte[cmm_left], bl
        mov byte[cmm_top], bl
        mov dword[frame_w], 500
        mov dword[frame_h], 600
cmm_LBB3_14:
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
        call DrawBar
        cmp dword[t], 0
        jne cmm_LBB3_23
        lea rdi, [cmm_L_str_1]
        call WriteText
cmm_LBB3_23:
        call cmm_ticks
        mov r12, rax
        xor r14d, r14d
cmm_LBB3_24:
        cmp r14, 24000
        je cmm_LBB3_6
        mov rax, qword[r14 + r15]
        test rax, rax
        je cmm_LBB3_31
        cmp qword[r14 + r15 + 8], r12
        ja cmm_LBB3_31
        mov ecx, dword[r14 + r15 + 16]
        test rcx, rcx
        je cmm_LBB3_29
        add rcx, r12
        mov qword[r14 + r15 + 8], rcx
        jmp cmm_LBB3_30
cmm_LBB3_29:
        and qword[r14 + r15], 0
cmm_LBB3_30:
        call rax
cmm_LBB3_31:
        add r14, 24
        jmp cmm_LBB3_24
cmm_LBB3_33:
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
