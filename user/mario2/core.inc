; Generated native x86-64 assembly.
draw_mario:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        lea r13d, [r14 + 12]
        lea esi, [rbx + 2]
        push 26
        pop rdx
        push 10
        pop rcx
        mov edi, r13d
        mov r8d, 14170912
        call DrawBar
        lea r15d, [r14 + 7]
        lea esi, [rbx + 12]
        push 37
        pop rdx
        push 16
        pop rcx
        mov edi, r15d
        mov r8d, 14170912
        call DrawBar
        lea esi, [rbx + 28]
        push 28
        pop rdx
        push 20
        pop r12
        mov edi, r13d
        mov ecx, r12d
        mov r8d, 15773824
        call DrawBar
        lea esi, [rbx + 47]
        push 13
        pop rcx
        mov edi, r15d
        push 37
        pop rdx
        mov r8d, 2642096
        call DrawBar
        lea edi, [r14 + 2]
        add ebx, 60
        mov esi, ebx
        mov edx, r12d
        push 10
        pop r15
        mov ecx, r15d
        mov r8d, 2642096
        call DrawBar
        add r14d, 28
        mov edi, r14d
        mov esi, ebx
        mov edx, r12d
        mov ecx, r15d
        mov r8d, 2642096
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawBar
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
draw_window:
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
        mov edx, 481
        mov ecx, 360
        mov r8d, 20495
        call DrawBar
        lea r12, [field]
        mov r13d, 11823928
        push 39
        pop rbx
cmm_LBB2_1:
        cmp r14, 9
        je cmm_LBB2_8
        mov qword[rbp - 56], r14
        imul r14d, r14d, 40
        mov qword[rbp - 48], r12
        xor r15d, r15d
cmm_LBB2_3:
        cmp r15, 480
        je cmm_LBB2_7
        mov al, byte[r12]
        mov r8d, 3896017
        cmp al, 50
        je cmm_LBB2_6
        mov r8d, 20495
cmm_LBB2_6:
        cmp al, 49
        cmove r8d, r13d
        mov edi, r15d
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        call DrawBar
        add r15, 40
        inc r12
        jmp cmm_LBB2_3
cmm_LBB2_7:
        mov r14, qword[rbp - 56]
        inc r14
        mov r12, qword[rbp - 48]
        add r12, 12
        jmp cmm_LBB2_1
cmm_LBB2_8:
        mov edi, dword[mario_x]
        mov esi, dword[mario_y]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_mario
cell_at:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 460]
        cmp eax, -519
        setb al
        lea ecx, [rsi - 320]
        cmp ecx, -399
        setb cl
        or cl, al
        je cmm_LBB3_2
        push 49
        pop rax
        jmp cmm_LBB3_3
cmm_LBB3_2:
        add esi, 40
        mov r8w, 40
        mov eax, esi
        cwd
        idiv r8w
        mov ecx, eax
        add edi, 20
        mov eax, edi
        cwd
        idiv r8w
        movzx eax, ax
        movzx ecx, cx
        imul rcx, rcx, 12
        add rcx, rax
        lea rax, [field]
        movsx eax, byte[rax + rcx]
cmm_LBB3_3:
        pop rbp
        ret
advance_mario:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov eax, dword[direction]
        cmp eax, 4
        je cmm_LBB4_5
        cmp eax, 1
        jne cmm_LBB4_8
        mov ebx, dword[mario_x]
        add ebx, -6
        mov esi, dword[mario_y]
        mov edi, ebx
        call cell_at
        cmp eax, 32
        jne cmm_LBB4_4
        mov dword[mario_x], ebx
        jmp cmm_LBB4_8
cmm_LBB4_5:
        mov ebx, dword[mario_x]
        lea edi, [rbx + 36]
        mov esi, dword[mario_y]
        call cell_at
        cmp eax, 32
        jne cmm_LBB4_7
        add ebx, 6
        mov dword[mario_x], ebx
        jmp cmm_LBB4_8
cmm_LBB4_4:
        mov dword[direction], 2
        jmp cmm_LBB4_8
cmm_LBB4_7:
        mov dword[direction], 3
cmm_LBB4_8:
        mov r15d, dword[velocity]
        cmp r15d, 257
        jl cmm_LBB4_10
        lea eax, [r15 - 1]
        mov dword[velocity], eax
        mov eax, dword[mario_y]
        add eax, r15d
        add eax, -258
        mov dword[mario_y], eax
        mov ebx, dword[mario_x]
        jmp cmm_LBB4_14
cmm_LBB4_10:
        mov r14d, dword[mario_y]
        mov ebx, dword[mario_x]
        lea esi, [r14 + 70]
        mov edi, ebx
        call cell_at
        cmp eax, 32
        jne cmm_LBB4_11
        dec r15d
        mov dword[velocity], r15d
        inc r14d
        jmp cmm_LBB4_13
cmm_LBB4_11:
        lea eax, [r14 + 40]
        push 40
        pop rcx
        cdq
        idiv ecx
        sub r14d, edx
        mov dword[velocity], 255
cmm_LBB4_13:
        mov dword[mario_y], r14d
cmm_LBB4_14:
        cmp ebx, 4
        jge cmm_LBB4_16
        push 4
        pop rax
        jmp cmm_LBB4_17
cmm_LBB4_16:
        mov eax, 431
        cmp ebx, 432
        jb cmm_LBB4_18
cmm_LBB4_17:
        mov dword[mario_x], eax
cmm_LBB4_18:
        add rsp, 8
        pop rbx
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
        lea rdx, [cmm_L_str]
        push 13
        pop rbx
        push 35
        pop rsi
        push 28
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 31
        pop rsi
        mov edx, 23593441
        mov ecx, 1310800
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB5_24
        push 15
        pop rbx
        push 1
        pop r14
        push 13
        pop r12
        push 72
        pop r13
cmm_LBB5_2:
        call draw_window
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB5_3
        cmp byte[cmm_dirty], 1
        jne cmm_LBB5_8
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB5_8:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB5_24
        mov r15, rax
        test r15b, 16
        jne cmm_LBB5_24
        bt r15d, 11
        jb cmm_LBB5_4
        test r15b, 2
        je cmm_LBB5_13
        push 3
        pop rdi
        call cmm_read_input
cmm_LBB5_13:
        test r15b, 1
        je cmm_LBB5_5
        call cmm_box_event
        mov rsi, rax
        shr rsi, 32
        movzx ecx, sil
        push 1
        pop rdx
        test al, al
        cmp sil, 75
        je cmm_LBB5_18
        cmp ecx, 77
        je cmm_LBB5_22
        cmp ecx, 80
        je cmm_LBB5_17
        cmp ecx, 1
        je cmm_LBB5_24
        jmp cmm_LBB5_19
cmm_LBB5_3:
        mov byte[WaitEventTimeout.started], 1
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB5_4:
        call draw_window
cmm_LBB5_5:
        call advance_mario
        jmp cmm_LBB5_2
cmm_LBB5_17:
        mov ecx, dword[direction]
        cmp ecx, 4
        mov edx, ecx
        push 3
        pop rsi
        cmove edx, esi
        cmp ecx, 1
        push 2
        pop rcx
        cmove edx, ecx
        jmp cmm_LBB5_18
cmm_LBB5_22:
        push 4
        pop rdx
cmm_LBB5_18:
        mov dword[direction], edx
cmm_LBB5_19:
        mov rcx, 1095216660480
        and rax, rcx
        mov rcx, 309237645312
        cmp rax, rcx
        jne cmm_LBB5_5
        cmp dword[velocity], 255
        jne cmm_LBB5_5
        mov dword[velocity], 272
        jmp cmm_LBB5_5
cmm_LBB5_24:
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
        db 83,85,80,69,82,32,77,65,82,73,79,32,45,32,85,83,69,32,65,82,82,79,87,32,75,69,89,83,0
align 16
cmm_initial:
        align 4
        mario_x = cmm_rw + ($ - cmm_initial)
        dd 300
        align 4
        mario_y = cmm_rw + ($ - cmm_initial)
        dd 270
        align 4
        velocity = cmm_rw + ($ - cmm_initial)
        dd 255
        align 4
        direction = cmm_rw + ($ - cmm_initial)
        dd 1
        align 4
        mario_below = cmm_rw + ($ - cmm_initial)
        dd 5
        align 16
        field = cmm_rw + ($ - cmm_initial)
        db 49,32,32,32,32,32,32,32,32,32,32,49,49,32,32,32,32,32,32,32,32,32,32,49,49,49,49,32,32,32,32,32,32,49,49,49,49,32,32,32,32,32,32,32,32,32,32,49,49,32,32,32,32,32,32,32,32,32,32,49,49,32,49,49,49,49,49,49,32,32,32,49,49,32,32,32,32,32,32,32,32,32,32,49,49,32,32,32,32,32,32,32,32,32,32,49,50,50,50,50,50,50,50,50,50,50,50,50
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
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
