; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 13
        pop rbx
        push 1
        pop r15
        lea r14, [frame]
cmm_LBB0_1:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB0_2
        cmp byte[cmm_dirty], 1
        jne cmm_LBB0_17
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB0_17:
        mov byte[cmm_pending_mouse], 0
        mov eax, dword[mouse.2]
        mov dword[rbp - 44], eax
        and eax, 7
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea r13, [2*rcx - 1]
cmm_LBB0_18:
        mov esi, 2067
        push 15
        pop rdi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test byte[rbp - 44], 7
        je cmm_LBB0_24
        test rax, rax
        jne cmm_LBB0_24
        mov r12d, dword[mouse.0]
        mov ebx, dword[mouse.1]
        mov r15d, dword[mouse.2]
        mov byte[cmm_pending_mouse], 0
        call cmm_mouse_get
        cmp r12d, dword[mouse.0]
        jne cmm_LBB0_23
        cmp ebx, dword[mouse.1]
        jne cmm_LBB0_23
        mov eax, dword[mouse.2]
        xor r15d, eax
        and r15d, 7
        and eax, 1792
        or eax, r15d
        je cmm_LBB0_18
cmm_LBB0_23:
        mov byte[cmm_pending_mouse], 1
        push 13
        pop rbx
        push 1
        pop r15
cmm_LBB0_28:
        call cmm_mouse_get
        mov byte[cmm_pending_mouse], 1
        call cmm_mouse_get
        jmp cmm_LBB0_1
cmm_LBB0_2:
        mov byte[WaitEventTimeout.started], 1
        mov rdi, rbx
        push 72
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB0_3:
        mov rdi, rbx
        push 120
        pop rsi
        lea rdx, [sc]
        push 40
        pop rcx
        xor r8d, r8d
        call cmm_call
        cmp dword[cmm_frame_pixels], 74999
        jbe cmm_LBB0_31
        mov r13d, dword[sc+20]
        cmp dword[frame_w], 300
        jne cmm_LBB0_8
        cmp dword[frame_h], 250
        jne cmm_LBB0_8
        cmp byte[cmm_left], 1
        jne cmm_LBB0_8
        cmp byte[cmm_top], 0
        jne cmm_LBB0_10
cmm_LBB0_8:
        mov edx, 16384300
        mov ecx, 6553700
        mov rdi, rbx
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_31
        mov al, 1
        mov byte[cmm_left], al
        mov byte[cmm_top], al
        mov dword[frame_w], 300
        mov dword[frame_h], 250
cmm_LBB0_10:
        xor r12d, r12d
        mov rdi, rbx
        push 35
        pop rsi
        lea rdx, [cmm_L_str]
        push 12
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov eax, dword[frame_w]
        test eax, eax
        mov ecx, 0
        cmovg ecx, eax
        mov edx, 300
        cmp ecx, edx
        cmovge ecx, edx
        mov edx, dword[frame_h]
        test edx, edx
        cmovle edx, r12d
        mov esi, 250
        cmp edx, esi
        cmovge edx, esi
        xor esi, esi
cmm_LBB0_11:
        cmp esi, edx
        je cmm_LBB0_33
        mov rdi, rcx
        mov r8d, r12d
cmm_LBB0_13:
        sub rdi, 1
        jb cmm_LBB0_14
        mov r9d, r8d
        mov dword[r14 + 4*r9], r13d
        inc r8d
        jmp cmm_LBB0_13
cmm_LBB0_14:
        inc esi
        add r12d, eax
        jmp cmm_LBB0_11
cmm_LBB0_33:
        mov byte[cmm_dirty], 1
        push 10
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB0_1
cmm_LBB0_24:
        test rax, rax
        js cmm_LBB0_31
        test al, 16
        push 13
        pop rbx
        push 1
        pop r15
        jne cmm_LBB0_1
        bt eax, 11
        jb cmm_LBB0_3
        test al, 2
        jne cmm_LBB0_28
        test al, 1
        je cmm_LBB0_1
        call cmm_box_event
        mov rcx, 1095216660480
        and rax, rcx
        mov rcx, 4294967296
        cmp rax, rcx
        jne cmm_LBB0_1
cmm_LBB0_31:
        call ExitProcess
cmm_mouse_get:
        cmp byte[cmm_pending_mouse], 1
        jne cmm_LBB1_2
        mov byte[cmm_pending_mouse], 0
        ret
cmm_LBB1_2:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call cmm_read_input
        movsx ecx, ax
        mov dword[mouse.0], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[mouse.1], ecx
        shr rax, 32
        mov dword[mouse.2], eax
        pop rbp
        ret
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
        db 84,101,109,112,108,97,116,101,32,97,112,112,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
sc:
        rb 40
        align 4
WaitEventTimeout.started:
        rb 1
        align 4
cmm_dirty:
        rb 1
        align 4
cmm_pending_mouse:
        rb 1
        align 4
mouse.0:
        rb 4
        align 4
mouse.1:
        rb 4
        align 4
mouse.2:
        rb 4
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
