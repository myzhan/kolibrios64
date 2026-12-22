; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        push 13
        pop rdi
        push 82
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[_ZL8cmm_bins+136]
        test rax, rax
        je cmm_LBB0_2
        mov qword[rbp - 48], rax
        mov rax, qword[rax]
        mov qword[_ZL8cmm_bins+136], rax
        jmp cmm_LBB0_7
cmm_LBB0_2:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rbx, [rdx + 2097168]
        cmp rbx, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB0_5
        add rdx, 2162703
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_30
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB0_6
cmm_LBB0_5:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB0_6:
        add rax, rdx
        add rax, 16
        mov qword[rbp - 48], rax
        mov dword[rax - 16], 17
        mov qword[_ZZL16cmm_try_allocatemE4used], rbx
cmm_LBB0_7:
        xor eax, eax
        push 13
        pop r14
        lea r15, [rbp - 240]
        xor r13d, r13d
cmm_LBB0_8:
        mov r12, rax
cmm_LBB0_9:
        mov ebx, r13d
        cmp r12, 65535
        jg cmm_LBB0_19
        mov esi, 136
        mov rdi, r14
        mov rdx, r15
        mov rcx, r12
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB0_19
        cmp rax, r12
        jle cmm_LBB0_21
        cmp rax, 65536
        jg cmm_LBB0_21
        movzx ecx, word[rbp - 240]
        lea rdx, [rcx + 1]
        cmp rax, rdx
        jne cmm_LBB0_21
        cmp byte[rbp - 238], 0
        jne cmm_LBB0_21
        mov dl, byte[rbp - 236]
        add dl, -9
        cmp dl, -8
        jb cmm_LBB0_21
        cmp byte[rbp - 233], 0
        mov r12, rax
        je cmm_LBB0_9
        test byte[rbp - 237], 4
        mov r12, rax
        je cmm_LBB0_9
        shl rbx, 4
        mov rdx, qword[rbp - 48]
        mov dword[rdx + rbx], ecx
        mov ecx, dword[rbp - 232]
        mov dword[rdx + rbx + 4], ecx
        movzx ecx, word[rbp - 218]
        mov dword[rdx + rbx + 8], ecx
        and dword[rdx + rbx + 12], 0
        inc r13d
        jmp cmm_LBB0_8
cmm_LBB0_19:
        test r13d, r13d
        je cmm_LBB0_22
        shl rbx, 4
        mov r14, qword[rbp - 48]
        or dword[r14 + rbx], -1
        mov r8d, r13d
        shl r8d, 4
        or r8d, 4
        lea rdx, [cmm_L_str_8]
        push 11
        pop rdi
        xor esi, esi
        mov rcx, r14
        xor r9d, r9d
        call cmm_call_at
        test eax, eax
        push -2
        pop rsi
        cmove esi, r13d
        jmp cmm_LBB0_23
cmm_LBB0_21:
        mov r14, qword[rbp - 48]
        push -1
        pop rsi
        jmp cmm_LBB0_23
cmm_LBB0_22:
        xor esi, esi
        mov r14, qword[rbp - 48]
cmm_LBB0_23:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        test esi, esi
        js cmm_LBB0_26
        je cmm_LBB0_27
        lea rsi, [cmm_L_str_5]
        push 10
        pop rdi
        call _ZL10cmm_noticejPKcS0_
        lea rdx, [cmm_L_str_6]
        lea rcx, [cmm_L_str_7]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB0_29
cmm_LBB0_26:
        cmp esi, -2
        lea rax, [cmm_L_str_2]
        lea rsi, [cmm_L_str_3]
        cmove rsi, rax
        push 2
        jmp cmm_LBB0_28
cmm_LBB0_27:
        lea rsi, [cmm_L_str_4]
        push 3
cmm_LBB0_28:
        pop rdi
        call _ZL10cmm_noticejPKcS0_
cmm_LBB0_29:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_30:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        lea rsi, [cmm_L_str_1]
        push 2
        pop rdi
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL10cmm_noticejPKcS0_
_ZL10cmm_noticejPKcS0_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 288
        mov rbx, rsi
        mov r15d, edi
        lea r14, [cmm_L_str]
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        mov r12d, eax
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        lea ecx, [r12 - 121]
        cmp ecx, -120
        setb cl
        lea edx, [rax - 121]
        cmp edx, -120
        setb dl
        or dl, cl
        jne cmm_LBB1_6
        mov edx, r12d
        lea rcx, [rdx + 1]
        lea esi, [rcx + rax]
        mov dword[rbp - 308], esi
        mov dword[rbp - 304], r15d
        mov qword[rbp - 300], 4
        mov dword[rbp - 292], 100
        xor esi, esi
cmm_LBB1_2:
        cmp rdx, rsi
        je cmm_LBB1_3
        mov dil, byte[rsi + r14]
        mov byte[rbp + rsi - 288], dil
        inc rsi
        jmp cmm_LBB1_2
cmm_LBB1_3:
        mov byte[rbp + rdx - 288], 10
        mov eax, eax
        lea rdx, [rbp - 308]
        add rcx, rdx
        add rcx, 20
        xor edx, edx
        push 32
        pop rsi
cmm_LBB1_4:
        cmp rax, rdx
        je cmm_LBB1_5
        movzx edi, byte[rbx + rdx]
        cmp dil, 33
        cmovb edi, esi
        mov byte[rcx + rdx], dil
        inc rdx
        jmp cmm_LBB1_4
cmm_LBB1_5:
        push 13
        pop rdi
        push 76
        pop rsi
        lea rdx, [rbp - 308]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB1_6:
        add rsp, 288
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB2_1
        push -1
        pop rax
cmm_LBB2_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB2_3
        jmp cmm_LBB2_4
cmm_LBB2_1:
        xor eax, eax
cmm_LBB2_4:
        pop rbp
        ret
cmm_L_str:
        db 65,67,80,73,47,65,80,73,67,0
cmm_L_str_1:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,116,104,101,32,80,67,73,32,114,111,117,116,105,110,103,32,116,97,98,108,101,46,0
cmm_L_str_2:
        db 67,97,110,110,111,116,32,115,97,118,101,32,47,83,89,83,47,68,82,73,86,69,82,83,47,68,69,86,73,67,69,83,46,68,65,84,0
cmm_L_str_3:
        db 80,67,73,32,114,101,115,111,117,114,99,101,32,115,99,97,110,32,102,97,105,108,101,100,46,0
cmm_L_str_4:
        db 78,111,32,65,67,80,73,32,80,67,73,32,105,110,116,101,114,114,117,112,116,32,114,111,117,116,101,115,32,97,118,97,105,108,97,98,108,101,46,32,78,111,32,102,105,108,101,32,119,97,115,32,119,114,105,116,116,101,110,46,0
cmm_L_str_5:
        db 69,120,112,111,114,116,101,100,32,80,67,73,32,105,110,116,101,114,114,117,112,116,32,114,111,117,116,101,115,32,116,111,32,47,83,89,83,47,68,82,73,86,69,82,83,47,68,69,86,73,67,69,83,46,68,65,84,0
cmm_L_str_6:
        db 47,83,89,83,47,64,79,80,69,78,0
cmm_L_str_7:
        db 47,75,79,76,73,66,82,73,79,83,47,68,82,73,86,69,82,83,47,65,67,80,73,47,82,69,65,68,77,69,46,84,88,84,0
cmm_L_str_8:
        db 47,83,89,83,47,68,82,73,86,69,82,83,47,68,69,86,73,67,69,83,46,68,65,84,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
