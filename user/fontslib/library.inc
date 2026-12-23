; Generated native x86-64 assembly.
initialization_font:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2056
        mov byte[selected], 0
        lea r14, [directory]
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ksf_LBB0_1
        mov rbx, rax
        push 13
        pop r15
        push 105
        pop r12
        lea r13, [rbp - 2096]
        mov qword[rbp - 48], rax
ksf_LBB0_3:
        mov r8d, 1024
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        mov rcx, r13
        call native_call
        cmp rax, 1024
        jne ksf_LBB0_34
        test byte[rbp - 2096], 16
        jne ksf_LBB0_3
        xor eax, eax
ksf_LBB0_6:
        cmp rax, 10
        je ksf_LBB0_8
        mov cl, byte[rax + r14]
        mov byte[rbp + rax - 1072], cl
        inc rax
        jmp ksf_LBB0_6
ksf_LBB0_8:
        mov rbx, r13
        mov r13, r12
        mov r12, r15
        mov byte[rbp - 1062], 47
        cmp byte[rbp - 2064], 0
        je ksf_LBB0_14
        xor r15d, r15d
ksf_LBB0_10:
        cmp r15, 984
        je ksf_LBB0_11
        mov al, byte[rbp + r15 - 2064]
        test al, al
        je ksf_LBB0_23
        mov byte[rbp + r15 - 1061], al
        inc r15
        jmp ksf_LBB0_10
ksf_LBB0_14:
        push 11
        pop r15
ksf_LBB0_15:
        cmp r15, 19
        je ksf_LBB0_16
        mov al, byte[rbp + r15 - 2091]
        cmp al, 32
        je ksf_LBB0_18
        mov byte[rbp + r15 - 1072], al
        inc r15
        jmp ksf_LBB0_15
ksf_LBB0_11:
        mov byte[rbp - 77], 0
        mov r15d, 995
        jmp ksf_LBB0_25
ksf_LBB0_23:
        add r15d, 11
        jmp ksf_LBB0_24
ksf_LBB0_16:
        push 19
        pop rax
        mov r15d, eax
ksf_LBB0_18:
        mov eax, r15d
        lea rcx, [rax + rbp]
        add rcx, -1071
        mov byte[rcx - 1], 46
        add r15d, 4
        xor edx, edx
ksf_LBB0_19:
        cmp rdx, 3
        je ksf_LBB0_24
        mov sil, byte[rbp + rdx - 2072]
        cmp sil, 32
        je ksf_LBB0_22
        mov byte[rcx + rdx], sil
        inc rdx
        jmp ksf_LBB0_19
ksf_LBB0_22:
        lea r15d, [rax + rdx]
        inc r15d
ksf_LBB0_24:
        mov eax, r15d
        mov byte[rbp + rax - 1072], 0
        cmp r15d, 16
        jb ksf_LBB0_33
ksf_LBB0_25:
        lea eax, [r15 - 4]
        cmp byte[rbp + rax - 1072], 46
        jne ksf_LBB0_33
        lea eax, [r15 - 3]
        mov al, byte[rbp + rax - 1072]
        and al, -33
        cmp al, 75
        jne ksf_LBB0_33
        lea eax, [r15 - 2]
        mov al, byte[rbp + rax - 1072]
        and al, -33
        cmp al, 83
        jne ksf_LBB0_33
        lea eax, [r15 - 1]
        mov al, byte[rbp + rax - 1072]
        and al, -33
        cmp al, 70
        jne ksf_LBB0_33
        lea rdi, [rbp - 1072]
        xor esi, esi
        call read_font
        test eax, eax
        je ksf_LBB0_30
ksf_LBB0_33:
        mov r15, r12
        mov r12, r13
        mov r13, rbx
        mov rbx, qword[rbp - 48]
        jmp ksf_LBB0_3
ksf_LBB0_1:
        push -1
        pop r14
        jmp ksf_LBB0_35
ksf_LBB0_30:
        inc r15d
        xor eax, eax
        lea rcx, [selected]
        mov rbx, qword[rbp - 48]
ksf_LBB0_31:
        cmp r15, rax
        je ksf_LBB0_34
        mov dl, byte[rbp + rax - 1072]
        mov byte[rax + rcx], dl
        inc rax
        jmp ksf_LBB0_31
ksf_LBB0_34:
        xor r14d, r14d
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp byte[selected], 1
        sbb r14d, r14d
ksf_LBB0_35:
        mov eax, r14d
        add rsp, 2056
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
read_font:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r14d, esi
        mov rsi, rdi
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ksf_LBB1_1
        mov rbx, rax
        lea rsi, [rbp - 48]
        push 16
        pop rdx
        mov rdi, rax
        call read_all
        push -1
        pop r12
        test eax, eax
        jne ksf_LBB1_3
        cmp dword[rbp - 48], 825255531
        jne ksf_LBB1_3
        cmp dword[rbp - 44], 524304
        jne ksf_LBB1_3
        mov eax, dword[rbp - 40]
        add eax, -16
        cmp eax, -4113
        ja ksf_LBB1_3
        xor r15d, r15d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rbx
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov edx, dword[rbp - 40]
        lea rcx, [rdx + 4096]
        cmp rax, rcx
        jge ksf_LBB1_8
ksf_LBB1_3:
        mov r15d, r12d
ksf_LBB1_11:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp ksf_LBB1_12
ksf_LBB1_1:
        push -1
        pop r15
ksf_LBB1_12:
        mov eax, r15d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ksf_LBB1_8:
        test r14d, r14d
        je ksf_LBB1_11
        push 7
        pop rdi
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[rbp - 40]
        mov r15d, r12d
        cmp rax, rcx
        jne ksf_LBB1_11
        lea rsi, [bitmap]
        mov rdi, rbx
        mov edx, 4096
        call read_all
        mov r15d, eax
        jmp ksf_LBB1_11
get_font:
        push -1
        pop rax
        cmp edi, 524304
        jne ksf_LBB2_3
        cmp byte[selected], 0
        je ksf_LBB2_3
        push rbp
        mov rbp, rsp
        lea rdi, [selected]
        push 1
        pop rsi
        call read_font
        mov ecx, eax
        xor eax, eax
        xor edx, edx
        test ecx, ecx
        setne al
        sete dl
        mov dword[loaded], edx
        neg eax
        pop rbp
ksf_LBB2_3:
        ret
free_fulder_info:
        push rbp
        mov rbp, rsp
        mov byte[selected], 0
        xor eax, eax
        pop rbp
        ret
free_font:
        push rbp
        mov rbp, rsp
        and dword[loaded], 0
        xor eax, eax
        pop rbp
        ret
font_draw_on_string:
        push -1
        pop rax
        test rcx, rcx
        je ksf_LBB5_10
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        test rsi, rsi
        je ksf_LBB5_9
        mov r15, rdi
        test rdi, rdi
        je ksf_LBB5_9
        cmp dword[loaded], 0
        je ksf_LBB5_9
        mov rbx, rcx
        mov r12d, edx
        shr r12d, 16
        movzx r13d, dx
ksf_LBB5_5:
        movzx ecx, byte[r15]
        xor eax, eax
        test ecx, ecx
        je ksf_LBB5_9
        cmp r12d, dword[rbx]
        jae ksf_LBB5_9
        cmp r13d, dword[rbx + 4]
        jae ksf_LBB5_9
        inc r15
        mov rdi, rbx
        mov esi, r12d
        mov edx, r13d
        mov r8, r14
        call glyph
        add r12d, 8
        jmp ksf_LBB5_5
ksf_LBB5_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
ksf_LBB5_10:
        ret
glyph:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r11d, ecx
        mov eax, esi
        mov qword[rbp - 48], rax
        mov ecx, edx
        lea rdx, [rdi + 8]
        lea rsi, [4*rcx]
        xor r9d, r9d
        shl r11, 4
        lea r10, [bitmap]
        add r10, r11
ksf_LBB6_1:
        cmp r9, 16
        je ksf_LBB6_8
        lea rbx, [r9 + rcx]
        mov r14d, dword[rdi + 4]
        cmp rbx, r14
        jae ksf_LBB6_8
        mov ebx, dword[rdi]
        lea r14, [r10 + r9]
        mov r15, rsi
        imul r15, rbx
        add r15, rdx
        mov r12, qword[rbp - 48]
        push 8
        pop r13
ksf_LBB6_4:
        test r13, r13
        je ksf_LBB6_6
        cmp r12, rbx
        jae ksf_LBB6_6
        movzx r11d, byte[r14]
        dec r13
        xor eax, eax
        bt r11d, r13d
        setb al
        mov eax, dword[r8 + 4*rax]
        mov dword[r15 + 4*r12], eax
        inc r12
        jmp ksf_LBB6_4
ksf_LBB6_6:
        inc r9
        add rsi, 4
        jmp ksf_LBB6_1
ksf_LBB6_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
show_all_glif:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push -1
        pop rbx
        test rsi, rsi
        je ksf_LBB7_6
        mov r15, rdi
        test rdi, rdi
        je ksf_LBB7_6
        cmp dword[loaded], 0
        je ksf_LBB7_6
        mov r14, rsi
        xor ebx, ebx
        xor r13d, r13d
        xor r12d, r12d
ksf_LBB7_4:
        cmp r12d, 256
        je ksf_LBB7_6
        mov esi, r13d
        and esi, 120
        add esi, 10
        mov edx, r12d
        and edx, 240
        add edx, 20
        mov rdi, r14
        mov ecx, r12d
        mov r8, r15
        call glyph
        inc r12d
        add r13d, 8
        jmp ksf_LBB7_4
ksf_LBB7_6:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
read_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov r15, rsi
        mov r12, rdi
        xor ebx, ebx
ksf_LBB8_1:
        test r14d, r14d
        je ksf_LBB8_4
        mov r13d, r14d
        push 5
        pop rdi
        mov rsi, r12
        mov rdx, r15
        mov rcx, r13
        xor r8d, r8d
        call native_call
        test rax, rax
        setg cl
        cmp rax, r13
        setle dl
        test cl, dl
        mov esi, eax
        cmove esi, ebx
        cmove rax, rbx
        sub r14d, esi
        add r15, rax
        test cl, dl
        jne ksf_LBB8_1
        push -1
        pop rax
        mov ebx, eax
ksf_LBB8_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
directory:
        db 47,83,89,83,47,70,79,78,84,83,0
virtual at image_end
        align 16
selected:
        rb 1024
        align 4
loaded:
        rb 4
        align 16
bitmap:
        rb 4096
assert $-image_end <= 8192
end virtual
