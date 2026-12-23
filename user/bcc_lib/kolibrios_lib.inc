; Generated native x86-64 assembly.
example_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 13
        pop r12
        push 9
        pop rsi
        mov rdi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        rol r15d, 16
        mov ecx, 196608
        mov eax, r15d
        xor edx, edx
        div ecx
        mov ecx, eax
        movzx r13d, r15w
        mov si, 3
        mov eax, r13d
        xor edx, edx
        div si
        movzx eax, ax
        cmp r15d, 33030144
        mov r14d, 168
        cmovae r14d, ecx
        cmp r13d, 123
        push 41
        pop rbx
        cmovae rbx, rax
        mov dword[frame_w], r14d
        lea edx, [4*r14]
        imul rdx, rbx
        push 57
        pop rsi
        mov rdi, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r12
        test rax, rax
        jle kolibrios_lib_LBB0_6
        mov rcx, rax
        sub r13d, ebx
        push 2
        pop rdi
        mov eax, r13d
        cdq
        idiv edi
        mov esi, eax
        shr r15d, 16
        sub r15d, r14d
        mov eax, r15d
        cdq
        idiv edi
        mov qword[frame], rcx
        mov edx, ebx
        shl edx, 16
        or edx, r14d
        shl esi, 16
        or esi, eax
        movsxd rcx, esi
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js kolibrios_lib_LBB0_6
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rax, rbx
        mov ebx, r14d
        mov qword[rbp - 48], rax
        imul ebx, eax
        push 1
        pop rcx
        push 25
        pop r12
        push -1
        pop r13
        push 3
        pop r15
kolibrios_lib_LBB0_3:
        cmp ecx, 1
        je kolibrios_lib_LBB0_8
        cmp ecx, 2
        jne kolibrios_lib_LBB0_5
        call key_event
        and eax, 33023
        cmp eax, 13
        je kolibrios_lib_LBB0_5
        jmp kolibrios_lib_LBB0_20
kolibrios_lib_LBB0_8:
        push 13
        pop rdi
        push 35
        pop rsi
        lea rdx, [kolibrios_lib_L_str]
        push 20
        pop rcx
        xor r8d, r8d
        call native_call
        mov rax, qword[frame]
        xor ecx, ecx
kolibrios_lib_LBB0_9:
        cmp rbx, rcx
        je kolibrios_lib_LBB0_11
        mov dword[rax + 4*rcx], 12639726
        inc rcx
        jmp kolibrios_lib_LBB0_9
kolibrios_lib_LBB0_11:
        xor eax, eax
        mov rcx, qword[frame]
        push 8
        pop rdx
kolibrios_lib_LBB0_12:
        cmp eax, 19
        je kolibrios_lib_LBB0_19
        xor esi, esi
        mov edi, r12d
kolibrios_lib_LBB0_14:
        cmp esi, 16
        je kolibrios_lib_LBB0_21
        xor r8d, r8d
kolibrios_lib_LBB0_16:
        cmp r8d, 8
        je kolibrios_lib_LBB0_17
        mov r9d, dword[frame_w]
        imul r9d, edi
        add r9d, edx
        add r9d, r8d
        mov dword[rcx + 4*r9], 16777215
        inc r8d
        jmp kolibrios_lib_LBB0_16
kolibrios_lib_LBB0_17:
        inc esi
        inc edi
        jmp kolibrios_lib_LBB0_14
kolibrios_lib_LBB0_21:
        inc eax
        add edx, 8
        jmp kolibrios_lib_LBB0_12
kolibrios_lib_LBB0_19:
        push 8
        pop rdi
        mov esi, r12d
        xor edx, edx
        lea rcx, [kolibrios_lib_L_str_1]
        call draw_text
        mov edi, r14d
        mov rsi, qword[rbp - 48]
        call present
kolibrios_lib_LBB0_20:
        mov esi, 2065
        push 15
        pop rdi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, eax
        and ecx, 1
        inc ecx
        mov rdx, -9223372036854775792
        test rax, rdx
        cmovne ecx, r15d
        jmp kolibrios_lib_LBB0_3
kolibrios_lib_LBB0_5:
        xor r12d, r12d
kolibrios_lib_LBB0_6:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kolibrios_lib_L_str:
        db 67,32,119,105,116,104,32,75,111,108,105,98,114,105,79,83,46,108,105,98,0
kolibrios_lib_L_str_1:
        db 80,114,101,115,115,32,69,110,116,101,114,32,116,111,32,113,117,105,116,0
virtual at example_bss

end virtual
