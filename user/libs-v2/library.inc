; Generated native x86-64 assembly.
load_module:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4104
        xor ebx, ebx
        test rdi, rdi
        je v2_LBB0_40
        mov al, byte[rdi]
        test al, al
        je v2_LBB0_40
        xor esi, esi
        xor edx, edx
        cmp al, 47
        setne r8b
        je v2_LBB0_3
        xor r9d, r9d
        lea r10, [v2_L_str]
        push 5
        pop rcx
v2_LBB0_5:
        mov r11b, byte[r9 + r10]
        mov byte[rbp + r9 - 4144], r11b
        inc r9
        cmp r9, 5
        jne v2_LBB0_5
        jmp v2_LBB0_6
v2_LBB0_3:
        xor ecx, ecx
v2_LBB0_6:
        mov dl, r8b
        inc rdi
        mov r8d, eax
v2_LBB0_7:
        test r8b, r8b
        je v2_LBB0_11
        cmp al, 47
        setne r9b
        cmp r8b, 47
        sete r10b
        xor ebx, ebx
        cmp rcx, 4094
        ja v2_LBB0_40
        and r9b, r10b
        jne v2_LBB0_40
        cmp r8b, 46
        cmove edx, esi
        mov byte[rbp + rcx - 4144], r8b
        inc rcx
        mov r8b, byte[rdi]
        inc rdi
        jmp v2_LBB0_7
v2_LBB0_11:
        test edx, edx
        je v2_LBB0_17
        xor ebx, ebx
        cmp rcx, 4091
        ja v2_LBB0_40
        xor edx, edx
        lea rsi, [v2_L_str_1]
v2_LBB0_14:
        cmp rdx, 4
        je v2_LBB0_16
        mov dil, byte[rdx + rsi]
        lea r8, [rdx + rbp]
        add r8, -4144
        mov byte[rcx + r8], dil
        inc rdx
        jmp v2_LBB0_14
v2_LBB0_16:
        add rcx, rdx
v2_LBB0_17:
        mov ecx, ecx
        mov byte[rbp + rcx - 4144], 0
        xor ecx, ecx
v2_LBB0_18:
        mov ecx, ecx
        mov dl, byte[rbp + rcx - 4144]
        test dl, dl
        je v2_LBB0_20
        cmp al, 47
        je v2_LBB0_20
        lea esi, [rdx - 97]
        cmp sil, 25
        ja v2_LBB0_24
        add dl, -32
        mov byte[rbp + rcx - 4144], dl
v2_LBB0_24:
        inc ecx
        jmp v2_LBB0_18
v2_LBB0_20:
        lea rdi, [libraries]
        lea rsi, [rbp - 4144]
        call key_string_get
        push 1
        pop rcx
        test rax, rax
        je v2_LBB0_25
        mov ebx, ecx
        jmp v2_LBB0_40
v2_LBB0_25:
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        mov edx, 20504
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle v2_LBB0_40
        mov r14, rax
        and qword[rax + 8], 0
        add rax, 8
        mov qword[rbp - 48], rax
        lea r15, [r14 + 24]
        xor eax, eax
v2_LBB0_27:
        mov ecx, eax
        mov dl, byte[rbp + rcx - 4144]
        mov byte[r15 + rcx], dl
        inc eax
        test dl, dl
        jne v2_LBB0_27
        xor ebx, ebx
        push 10
        pop rdi
        push 23
        pop rsi
        lea rdx, [rbp - 4144]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[r14 + 16], rax
        test rax, rax
        jle v2_LBB0_39
        mov r13, r14
        add r13, 4120
        xor r12d, r12d
v2_LBB0_30:
        cmp r12, 256
        je v2_LBB0_37
        mov rdi, qword[r14 + 16]
        mov esi, r12d
        mov rdx, r13
        call export_name
        cmp rax, -3
        je v2_LBB0_37
        test rax, rax
        js v2_LBB0_39
        je v2_LBB0_36
        mov rdx, qword[r14 + 16]
        push 10
        pop rdi
        push 24
        pop rsi
        mov rcx, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        jle v2_LBB0_39
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov rdx, rax
        call key_string_set
        test rax, rax
        je v2_LBB0_39
v2_LBB0_36:
        inc r12
        add r13, 64
        jmp v2_LBB0_30
v2_LBB0_37:
        lea rdi, [libraries]
        mov rsi, r15
        mov rdx, r14
        call key_string_set
        test rax, rax
        je v2_LBB0_39
        mov rax, qword[head]
        mov qword[r14], rax
        mov qword[head], r14
        push 1
        pop rax
        mov ebx, eax
        jmp v2_LBB0_40
v2_LBB0_39:
        mov rdi, r14
        call drop
v2_LBB0_40:
        mov eax, ebx
        add rsp, 4104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drop:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdx, qword[rdi + 16]
        test rdx, rdx
        jle v2_LBB1_2
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
v2_LBB1_2:
        lea rdi, [rbx + 8]
        call array_free
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
get:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        lea r15, [head]
        xor ebx, ebx
v2_LBB2_1:
        mov r15, qword[r15]
        test r15, r15
        je v2_LBB2_4
        lea rdi, [r15 + 8]
        mov rsi, r14
        call key_string_get
        test rax, rax
        je v2_LBB2_1
        mov rbx, rax
v2_LBB2_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
close_all:
        push rbp
        mov rbp, rsp
        lea rdi, [libraries]
        call array_free
v2_LBB3_1:
        mov rdi, qword[head]
        test rdi, rdi
        je v2_LBB3_3
        mov rax, qword[rdi]
        mov qword[head], rax
        call drop
        jmp v2_LBB3_1
v2_LBB3_3:
        pop rbp
        ret
v2_L_str:
        db 47,76,73,66,47,0
v2_L_str_1:
        db 46,75,54,52,0
virtual at image_end
        align 8
libraries:
        rb 8
        align 8
head:
        rb 8
assert $ - image_end <= 4096
end virtual
