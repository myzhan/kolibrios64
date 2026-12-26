; Generated native x86-64 assembly.
mb_create_with_callbacks:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rcx
        test rsi, rsi
        sete al
        cmp r8d, 9
        setae cl
        or cl, al
        push -1
        pop r12
        jne mb_LBB0_8
        mov r15d, r8d
        test r14, r14
        sete al
        test r8d, r8d
        setne cl
        test al, cl
        jne mb_LBB0_8
        mov rbx, rsi
        mov r13, rdi
        mov dword[rbp - 44], edx
        call acquire
        call live
        test eax, eax
        jne mb_LBB0_7
        lea rdi, [state+8]
        mov rsi, r13
        mov edx, dword[rbp - 44]
        call layout
        test eax, eax
        je mb_LBB0_7
        mov eax, r15d
        xor ecx, ecx
        lea rdx, [state]
mb_LBB0_5:
        cmp rcx, 8
        je mb_LBB0_6
        cmp rcx, rax
        jae mb_LBB0_10
        mov rsi, qword[r14 + 8*rcx]
        jmp mb_LBB0_12
mb_LBB0_10:
        xor esi, esi
mb_LBB0_12:
        mov qword[rdx + 8*rcx + 120], rsi
        inc rcx
        jmp mb_LBB0_5
mb_LBB0_6:
        and dword[state+200], 0
        lea rcx, [state]
        mov dword[state+184], 1
        lea rax, [worker]
        mov qword[state], rax
        push 10
        pop rdi
        push 55
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov qword[state+192], rax
mb_LBB0_7:
        mov dword[state+204], 0
mb_LBB0_8:
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
acquire:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        push 1
        pop r15
        push 15
        pop rbx
        push 1
        pop r14
mb_LBB1_1:
        mov eax, r15d
        xchg dword[state+204], eax
        test eax, eax
        je mb_LBB1_3
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp mb_LBB1_1
mb_LBB1_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
live:
        mov rdx, qword[state+192]
        test rdx, rdx
        jle mb_LBB2_1
        push rbp
        mov rbp, rsp
        push 10
        pop rdi
        push 36
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        setns al
        pop rbp
        ret
mb_LBB2_1:
        xor eax, eax
        ret
layout:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rsi, rsi
        sete al
        lea ecx, [rdx - 65537]
        cmp ecx, -65534
        setb cl
        xor r15d, r15d
        or cl, al
        jne mb_LBB3_21
        mov rbx, rdi
        lea rax, [rsi + 2]
        lea r15, [rbp - 56]
        mov qword[r15], rax
        add edx, -2
        lea r12, [rbp - 44]
        mov dword[r12], edx
        mov qword[rbp - 64], rsi
        mov qword[rdi], rsi
        mov rdi, r15
        mov rsi, r12
        call take
        mov r13, rax
        mov qword[rbx + 8], rax
        mov rdi, r15
        mov rsi, r12
        call take
        mov qword[rbx + 16], rax
        test r13, r13
        sete cl
        test rax, rax
        sete dl
        xor r15d, r15d
        or dl, cl
        je mb_LBB3_2
mb_LBB3_21:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mb_LBB3_2:
        mov rcx, 1288490188820
        mov qword[rbx + 96], rcx
        push 18
        pop rdx
        push 20
        pop rcx
        mov r12d, 300
        mov esi, edx
mb_LBB3_3:
        movzx edi, byte[rax]
        cmp edi, 13
        je mb_LBB3_11
        test edi, edi
        je mb_LBB3_5
        add esi, 6
        jmp mb_LBB3_13
mb_LBB3_11:
        add ecx, 10
        mov dword[rbx + 96], ecx
        mov esi, edx
mb_LBB3_13:
        cmp esi, r12d
        jbe mb_LBB3_15
        mov dword[rbx + 100], esi
        mov r12d, esi
mb_LBB3_15:
        inc rax
        jmp mb_LBB3_3
mb_LBB3_5:
        add ecx, 30
        mov dword[rbx + 104], ecx
        and dword[rbx + 108], 0
        and dword[rbx + 88], 0
        xor r15d, r15d
        xor r13d, r13d
        xor r14d, r14d
mb_LBB3_6:
        cmp dword[rbp - 44], 0
        je mb_LBB3_21
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        je mb_LBB3_16
        cmp r13d, 8
        je mb_LBB3_21
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 44]
        call take
        test rax, rax
        je mb_LBB3_21
        lea rcx, [r13 + 1]
        mov dword[rbx + 88], ecx
        mov qword[rbx + 8*r13 + 24], rax
        not eax
        add eax, dword[rbp - 56]
        imul eax, eax, 6
        add r14d, eax
        add r14d, 15
        mov dword[rbx + 108], r14d
        mov r13, rcx
        jmp mb_LBB3_6
mb_LBB3_16:
        test r13d, r13d
        je mb_LBB3_21
        lea eax, [r14 - 5]
        mov dword[rbx + 108], eax
        add r14d, 5
        cmp r14d, r12d
        jbe mb_LBB3_19
        mov dword[rbx + 100], r14d
mb_LBB3_19:
        mov rax, qword[rbp - 64]
        movzx eax, byte[rax]
        xor r15d, r15d
        cmp r13d, eax
        cmovb eax, r15d
        mov dword[rbx + 92], eax
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        movzx ecx, ax
        cmp dword[rbx + 100], ecx
        ja mb_LBB3_21
        mov ecx, dword[rbx + 104]
        add ecx, 24
        shr eax, 16
        xor r15d, r15d
        cmp ecx, eax
        setbe r15b
        jmp mb_LBB3_21
worker:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor r15d, r15d
        push 13
        pop rdi
        push 99
        pop rsi
        push 14
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor r13d, r13d
        test rax, rax
        setns bl
        js mb_LBB4_2
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
mb_LBB4_2:
        mov r13b, bl
mb_LBB4_3:
        call acquire
        test r13d, r13d
        je mb_LBB4_4
        mov r14d, dword[state+184]
        cmp r15d, r14d
        je mb_LBB4_10
        mov al, 1
        mov qword[rbp - 48], rax
        xor r12d, r12d
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov r13d, ebx
        mov eax, 65535
        and r13d, eax
        sub r13d, dword[state+108]
        shr r13d, 1
        shr ebx, 16
        sub ebx, dword[state+112]
        mov r15, qword[state+16]
        mov rdi, r15
        mov esi, 255
        call ft_length
        mov ecx, eax
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r15
        xor r8d, r8d
        call native_call
        movzx eax, word[state+108]
        mov edx, dword[state+112]
        shl edx, 16
        or edx, eax
        and ebx, -2
        shl ebx, 15
        mov eax, 65535
        and r13d, eax
        lea ecx, [rbx + r13]
        add ecx, -786432
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js mb_LBB4_5
        call draw
        mov r15d, r14d
        push 1
        pop r13
mb_LBB4_10:
        mov dword[state+204], 0
        mov esi, 2067
        push 15
        pop rdi
        push 5
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        call acquire
        cmp r15d, dword[state+184]
        setne al
        test r12b, 16
        sete cl
        test al, cl
        jne mb_LBB4_36
        mov rax, -9223372036854775792
        test r12, rax
        jne mb_LBB4_12
        test r12b, 1
        mov qword[rbp - 64], r15
        mov dword[rbp - 52], r13d
        jne mb_LBB4_15
        mov eax, r12d
        and eax, 2048
        jmp mb_LBB4_28
mb_LBB4_15:
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov eax, edx
        and eax, -257
        cmp eax, 28
        jne mb_LBB4_19
        mov r12d, dword[state+100]
        jmp mb_LBB4_17
mb_LBB4_19:
        cmp edx, 15
        je mb_LBB4_26
        cmp edx, 331
        je mb_LBB4_23
        cmp edx, 333
        je mb_LBB4_26
        push 1
        pop rax
        cmp edx, 1
        je mb_LBB4_12
        jmp mb_LBB4_28
mb_LBB4_26:
        mov eax, dword[state+100]
        xor edx, edx
        div dword[state+96]
        inc edx
mb_LBB4_27:
        mov dword[state+100], edx
        push 1
        pop rax
mb_LBB4_28:
        mov dword[rbp - 56], eax
        test r12b, 2
        jne mb_LBB4_29
mb_LBB4_34:
        cmp dword[rbp - 56], 0
        mov r15, qword[rbp - 64]
        mov r13d, dword[rbp - 52]
        je mb_LBB4_36
        call draw
        jmp mb_LBB4_36
mb_LBB4_29:
        xor r12d, r12d
        mov esi, 1129074260
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rdx
        mov r14d, dword[state+108]
        sub r14d, dword[state+116]
        shr r14d, 1
        mov r13d, dword[state+96]
        movzx r15d, ax
        shr rax, 16
        sub eax, dword[state+104]
        mov qword[rbp - 48], rax
mb_LBB4_30:
        cmp r13d, r12d
        je mb_LBB4_34
        mov edi, r12d
        call button_width
        mov ecx, r15d
        sub ecx, r14d
        inc r12d
        bt ebx, 8
        lea r14d, [r14 + rax + 5]
        jae mb_LBB4_30
        cmp ecx, eax
        jae mb_LBB4_30
        cmp dword[rbp - 48], 19
        ja mb_LBB4_30
mb_LBB4_17:
        test r12d, r12d
        mov r15, qword[rbp - 64]
        mov r13d, dword[rbp - 52]
        jns mb_LBB4_18
mb_LBB4_36:
        mov dword[state+204], 0
        jmp mb_LBB4_3
mb_LBB4_23:
        mov edx, dword[state+100]
        cmp edx, 2
        jae mb_LBB4_24
        mov edx, dword[state+96]
        jmp mb_LBB4_27
mb_LBB4_24:
        dec edx
        jmp mb_LBB4_27
mb_LBB4_4:
        mov al, 1
        mov qword[rbp - 48], rax
        xor r12d, r12d
        jmp mb_LBB4_5
mb_LBB4_12:
        xor r12d, r12d
mb_LBB4_18:
        mov qword[rbp - 48], 0
mb_LBB4_5:
        mov rax, qword[state+8]
        mov byte[rax], r12b
        mov dword[state+200], 1
        test r12d, r12d
        je mb_LBB4_6
        dec r12d
        lea rax, [state]
        mov rcx, qword[rax + 8*r12 + 120]
        jmp mb_LBB4_38
mb_LBB4_6:
        xor ecx, ecx
mb_LBB4_38:
        mov rax, qword[rbp - 48]
        mov dword[state+204], 0
        test al, al
        jne mb_LBB4_40
        push 13
        pop rdi
        push 99
        pop rsi
        push 15
        pop rdx
        mov rbx, rcx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rbx
mb_LBB4_40:
        add rsp, 24
        test rcx, rcx
        je mb_LBB4_41
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rcx
mb_LBB4_41:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mb_create:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp mb_create_with_callbacks
mb_setfunctions:
        push -1
        pop rax
        cmp esi, 8
        ja mb_LBB6_12
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        test rdi, rdi
        sete cl
        test esi, esi
        setne dl
        test cl, dl
        jne mb_LBB6_11
        call acquire
        call live
        mov ecx, eax
        push -1
        pop rax
        test ecx, ecx
        je mb_LBB6_10
        cmp dword[state+200], 0
        jne mb_LBB6_10
        mov ecx, r14d
        xor eax, eax
        lea rdx, [state]
        xor esi, esi
mb_LBB6_5:
        cmp rsi, 8
        je mb_LBB6_10
        cmp rsi, rcx
        jae mb_LBB6_7
        mov rdi, qword[rbx + 8*rsi]
        jmp mb_LBB6_9
mb_LBB6_7:
        xor edi, edi
mb_LBB6_9:
        mov qword[rdx + 8*rsi + 120], rdi
        inc rsi
        jmp mb_LBB6_5
mb_LBB6_10:
        mov dword[state+204], 0
mb_LBB6_11:
        pop rbx
        pop r14
        pop rbp
mb_LBB6_12:
        ret
mb_reinit:
        push rbp
        mov rbp, rsp
        sub rsp, 112
        mov edx, esi
        mov rsi, rdi
        lea rdi, [rbp - 112]
        call layout
        test eax, eax
        je mb_LBB7_1
        call acquire
        call live
        mov ecx, eax
        push -1
        pop rax
        test ecx, ecx
        je mb_LBB7_5
        cmp dword[state+200], 0
        jne mb_LBB7_5
        lea rdi, [state+8]
        push 112
        pop rcx
        lea rsi, [rbp - 112]
        rep movsb
        inc dword[state+184]
        xor eax, eax
mb_LBB7_5:
        mov dword[state+204], 0
        jmp mb_LBB7_6
mb_LBB7_1:
        push -1
        pop rax
mb_LBB7_6:
        add rsp, 112
        pop rbp
        ret
take:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, rsi
        mov r14, rdi
        mov rbx, qword[rdi]
        mov r12d, dword[rsi]
        mov rdi, rbx
        mov esi, r12d
        call ft_length
        cmp eax, r12d
        jne mb_LBB8_2
        xor ebx, ebx
        jmp mb_LBB8_3
mb_LBB8_2:
        inc eax
        sub r12d, eax
        mov dword[r15], r12d
        add rax, rbx
        mov qword[r14], rax
mb_LBB8_3:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
mb_LBB9_1:
        cmp rcx, rax
        je mb_LBB9_4
        cmp byte[rdi + rax], 0
        je mb_LBB9_5
        inc rax
        jmp mb_LBB9_1
mb_LBB9_4:
        mov eax, ecx
mb_LBB9_5:
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        cmp rax, 40
        jne mb_LBB10_15
        mov edx, dword[state+108]
        mov ecx, dword[state+112]
        mov r8d, dword[rbp - 60]
        xor edi, edi
        xor esi, esi
        call rect
        push 5
        pop r12
        mov r13, qword[state+24]
        lea rbx, [rbp - 352]
        mov r14d, r12d
mb_LBB10_2:
        mov cl, byte[r13]
        test cl, cl
        je mb_LBB10_12
        xor eax, eax
        mov r15d, r12d
mb_LBB10_4:
        mov edx, eax
        test cl, cl
        je mb_LBB10_9
        movzx esi, cl
        cmp esi, 13
        je mb_LBB10_9
        inc eax
        mov byte[rbp + rdx - 352], cl
        cmp eax, 256
        jne mb_LBB10_8
        mov byte[rbp - 96], 0
        mov ecx, dword[rbp - 48]
        mov edi, r15d
        mov esi, r14d
        mov rdx, rbx
        call mb_text
        add r15d, 1536
        xor eax, eax
mb_LBB10_8:
        inc r13
        mov cl, byte[r13]
        jmp mb_LBB10_4
mb_LBB10_9:
        mov byte[rbp + rdx - 352], 0
        test eax, eax
        je mb_LBB10_11
        mov ecx, dword[rbp - 48]
        mov edi, r15d
        mov esi, r14d
        mov rdx, rbx
        call mb_text
mb_LBB10_11:
        cmp byte[r13], 1
        sbb r13, -1
        add r14d, 10
        jmp mb_LBB10_2
mb_LBB10_12:
        mov ebx, dword[state+108]
        sub ebx, dword[state+116]
        shr ebx, 1
        xor r13d, r13d
mb_LBB10_13:
        mov eax, dword[state+96]
        cmp r13, rax
        jae mb_LBB10_15
        mov r12d, dword[state+100]
        lea r14, [r13 + 1]
        lea edi, [r14 - 1]
        call button_width
        mov r15d, eax
        cmp r14, r12
        mov esi, dword[state+104]
        lea rcx, [rbp - 56]
        mov rax, rcx
        lea r12, [rbp - 52]
        cmove rax, r12
        mov r8d, dword[rax]
        cmove r12, rcx
        mov edi, ebx
        mov edx, r15d
        push 20
        pop rcx
        call rect
        mov esi, dword[state+104]
        lea rax, [state]
        mov rdx, qword[rax + 8*r13 + 32]
        lea edi, [rbx + 5]
        add esi, 5
        mov ecx, dword[r12]
        call mb_text
        add ebx, r15d
        add ebx, 5
        mov r13, r14
        jmp mb_LBB10_13
mb_LBB10_15:
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne mb_LBB11_1
        shl edi, 16
        mov eax, 65535
        and edx, eax
        or edx, edi
        shl esi, 16
        and ecx, eax
        or ecx, esi
        movsxd r8, r8d
        push 13
        pop rdi
        mov esi, 157
        pop rbp
        jmp native_call
mb_LBB11_1:
        pop rbp
        ret
mb_text:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        shl edi, 16
        movzx edx, si
        or edx, edi
        and ecx, 16777215
        or ecx, -2147483648
        push 13
        pop rdi
        mov esi, 159
        pop rbp
        jmp native_call
button_width:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [state]
        mov rdi, qword[rcx + 8*rax + 32]
        mov esi, 65536
        call ft_length
        imul eax, eax, 6
        add eax, 10
        pop rbp
        ret
virtual at image_end
        align 8
state:
        rb 208
assert $ - image_end <= 4096
end virtual
