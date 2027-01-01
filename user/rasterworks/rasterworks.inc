; Generated native x86-64 assembly.
exit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call unload_rasterworks
        mov edi, ebx
        call native_exit
unload_rasterworks:
        mov rdx, qword[rw_handle]
        test rdx, rdx
        jle rw_LBB1_2
        push rbp
        mov rbp, rsp
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        pop rbp
rw_LBB1_2:
        and qword[rw_handle], 0
        ret
malloc:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle rw_LBB2_2
        pop rbp
        ret
rw_LBB2_2:
        push 1
        pop rdi
        call exit
countUTF8Z:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        lea rdx, [rw_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rw_handle], rax
        test rax, rax
        jle rw_LBB3_6
        lea rdi, [rw_L_str_1]
        call symbol
        mov qword[rw_draw], rax
        lea rdi, [rw_L_str_2]
        call symbol
        mov r13, rax
        lea rdi, [rw_L_str_3]
        call symbol
        mov r12, rax
        lea rdi, [rw_L_str_4]
        call symbol
        mov r15, rax
        lea rdi, [rw_L_str_5]
        call symbol
        cmp rax, r13
        jne rw_LBB3_6
        mov rdi, r14
        mov esi, ebx
        call r13
        cmp eax, 14
        jne rw_LBB3_6
        mov edi, dword[x_size]
        push 24
        pop rsi
        call r12
        cmp eax, 14
        jb rw_LBB3_6
        push 14
        pop rdi
        push 24
        pop rsi
        call r15
        cmp eax, 168
        jne rw_LBB3_6
        push 14
        pop rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rw_LBB3_6:
        push 1
        pop rdi
        call exit
symbol:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        mov rdx, qword[rw_handle]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle rw_LBB4_2
        pop rbp
        ret
rw_LBB4_2:
        push 1
        pop rdi
        call exit
drawText:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov ebx, esi
        mov eax, dword[rbp + 16]
        mov r14d, eax
        mov dword[rsp], eax
        call qword[rw_draw]
        mov ecx, ebx
        cmp rdx, rcx
        jne rw_LBB5_3
        mov ecx, r14d
        movzx ecx, ch
        cmp rax, rcx
        jne rw_LBB5_3
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
rw_LBB5_3:
        push 1
        pop rdi
        call exit
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
rw_LBB6_1:
        cmp rdx, rcx
        je rw_LBB6_3
        mov byte[rax + rcx], sil
        inc rcx
        jmp rw_LBB6_1
rw_LBB6_3:
        pop rbp
        ret
demo_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rdi, qword[rw_sample_text]
        push -1
        pop rsi
        call countUTF8Z
        mov eax, dword[x_size]
        imul eax, dword[y_size]
        lea eax, [rax + 2*rax]
        movsxd rdi, eax
        add rdi, 8
        call malloc
        mov r14, rax
        mov eax, dword[x_size]
        mov dword[r14], eax
        mov ecx, dword[y_size]
        mov dword[r14 + 4], ecx
        mov rbx, r14
        add rbx, 8
        imul ecx, eax
        lea eax, [rcx + 2*rcx]
        cdqe
        xor ecx, ecx
rw_LBB7_1:
        cmp rax, rcx
        je rw_LBB7_3
        mov byte[r14 + rcx + 8], -1
        inc rcx
        jmp rw_LBB7_1
rw_LBB7_3:
        mov rcx, qword[rw_sample_text]
        mov dword[rsp], 199704
        push 5
        pop r12
        push 14
        pop r15
        mov rdi, r14
        mov esi, r12d
        xor edx, edx
        mov r8d, r15d
        mov r9d, -16777216
        call drawText
        mov rcx, qword[rw_sample_text]
        mov dword[rsp], 16976920
        push 32
        pop rdx
        mov rdi, r14
        mov esi, r12d
        mov r8d, r15d
        mov r9d, -16777216
        call drawText
        mov rcx, qword[rw_sample_text]
        mov dword[rsp], 33754136
        push 64
        pop rdx
        mov rdi, r14
        mov esi, r12d
        mov r8d, r15d
        mov r9d, -16777216
        call drawText
        mov rcx, qword[rw_sample_text]
        mov dword[rsp], 67308568
        push 96
        pop rdx
        mov rdi, r14
        mov esi, r12d
        mov r8d, r15d
        mov r9d, -16777216
        call drawText
        mov rcx, qword[rw_sample_text]
        mov dword[rsp], 134417432
        mov rdi, r14
        mov esi, r12d
        mov edx, 128
        mov r8d, r15d
        mov r9d, -16777216
        call drawText
        mov rcx, qword[rw_sample_text]
        mov dword[rsp], 251860008
        mov rdi, r14
        mov esi, r12d
        mov edx, 160
        mov r8d, r15d
        mov r9d, -16777216
        call drawText
rw_LBB7_4:
        call _ksys_get_event
        cmp eax, 1
        je rw_LBB7_7
        cmp eax, 3
        jne rw_LBB7_4
        jmp rw_LBB7_6
rw_LBB7_7:
        call _ksys_create_window
        mov rdi, rbx
        mov esi, 50331904
        mov edx, 655370
        call put_image24
        test rax, rax
        jns rw_LBB7_4
        push 1
        pop rdi
        call exit
rw_LBB7_6:
        xor edi, edi
        call exit
_ksys_get_event:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[placed], 0
        je rw_LBB8_1
        push 15
        pop rdi
        push -1
        pop rdx
        mov esi, 2065
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js rw_LBB8_10
        push 3
        pop rbx
        test al, 16
        jne rw_LBB8_9
        bt eax, 11
        jb rw_LBB8_5
        test al, 1
        je rw_LBB8_8
        call read_key_scan
        cmp eax, 1
        je rw_LBB8_9
rw_LBB8_8:
        xor ebx, ebx
        jmp rw_LBB8_9
rw_LBB8_1:
        call unload_rasterworks
rw_LBB8_5:
        push 1
        pop rbx
rw_LBB8_9:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
rw_LBB8_10:
        push 1
        pop rdi
        call exit
_ksys_create_window:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[placed], 0
        jne rw_LBB9_3
        lea rdx, [rw_L_str_7]
        push 13
        pop rbx
        push 35
        pop rsi
        push 19
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 31
        pop rsi
        mov edx, 19661600
        mov ecx, 3276850
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        js rw_LBB9_4
        mov byte[placed], 1
rw_LBB9_3:
        push 13
        pop rdi
        mov esi, 157
        mov edx, 800
        mov ecx, 300
        mov r8d, 10066329
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
rw_LBB9_4:
        push 1
        pop rdi
        call exit
rw_L_str:
        db 47,76,73,66,47,82,65,83,84,69,82,87,79,82,75,83,46,75,54,52,0
rw_L_str_1:
        db 100,114,97,119,84,101,120,116,0
rw_L_str_2:
        db 99,110,116,85,84,70,45,56,0
rw_L_str_3:
        db 99,104,97,114,115,70,105,116,0
rw_L_str_4:
        db 115,116,114,87,105,100,116,104,0
rw_L_str_5:
        db 99,111,117,110,116,85,84,70,56,90,0
rw_L_str_6:
        db 208,159,209,128,208,184,208,188,208,181,209,128,47,69,120,97,109,112,108,101,0
rw_L_str_7:
        db 82,97,115,116,101,114,119,111,114,107,115,32,69,120,97,109,112,108,101,0
align 16
rw_initial:
        align 4
        x_size = rw_rw + ($ - rw_initial)
        dd 768
        align 4
        y_size = rw_rw + ($ - rw_initial)
        dd 256
        align 8
        rw_sample_text = rw_rw + ($ - rw_initial)
        dq rw_L_str_6
rw_initial_end:
align 8
rw_constructors:
rw_constructors_end:
virtual at demo_bss
        align 8
rw_handle:
        rb 8
        align 8
rw_draw:
        rb 8
        align 4
placed:
        rb 1
align 16
rw_rw:
        rb rw_initial_end - rw_initial
assert $ - demo_bss <= 65536
end virtual
