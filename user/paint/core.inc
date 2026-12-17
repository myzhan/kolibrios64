; Generated native x86-64 assembly.
media_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov edi, 18022800
        mov esi, 6553700
        call place
        test rax, rax
        js demo_LBB0_83
        and qword[client_prefix], 0
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 440000
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_83
        mov rbx, rax
        mov rax, qword[client_prefix]
        add rax, rbx
        mov qword[frame], rax
        mov dword[client_width], 400
        mov dword[client_height], 275
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 4194504
        xor ecx, ecx
        call native_call
        mov qword[paper], rbx
        push 1
        pop rax
        mov r12d, eax
demo_LBB0_3:
        test r12d, r12d
        je demo_LBB0_22
        mov eax, dword[client_width]
        mov qword[rbp - 48], rax
        movsxd rcx, eax
        mov r8d, dword[client_height]
        mov edi, ecx
        xor esi, esi
        xor edx, edx
        mov qword[rbp - 56], rcx
        mov qword[rbp - 64], r8
        mov r9d, 14211288
        call rect
        xor r13d, r13d
        push 10
        pop rax
        mov r12d, eax
demo_LBB0_5:
        cmp r13, 36
        je demo_LBB0_6
        lea rax, [swatches]
        mov r14d, dword[r13 + rax]
        mov rbx, qword[rbp - 48]
        mov edi, ebx
        mov esi, r12d
        push 7
        pop r15
        mov edx, r15d
        push 15
        pop rcx
        mov r8d, ecx
        mov r9d, 7829367
        call rect
        mov edi, ebx
        mov esi, r12d
        mov edx, r15d
        push 14
        pop rcx
        mov r8d, ecx
        mov r9d, 16777215
        call rect
        lea esi, [r12 + 1]
        mov edi, ebx
        push 8
        pop rdx
        push 13
        pop rcx
        mov r8d, ecx
        mov r9d, r14d
        call rect
        add r12d, 18
        add r13, 4
        jmp demo_LBB0_5
demo_LBB0_6:
        mov rax, qword[rbp - 48]
        add eax, -20
        movsxd rcx, dword[pitch]
        movsxd rdx, dword[rows]
        mov rsi, qword[paper]
        test eax, eax
        mov edi, 0
        cmovle eax, edi
        mov r15, qword[rbp - 64]
        cmp r15d, 39
        push 38
        pop rdi
        cmovge edi, r15d
        add edi, -38
        mov r13, qword[rbp - 56]
        imul r8, r13, 120
        add r8, 20
        shl r13, 2
        xor r9d, r9d
        lea r12, [ink]
        mov rbx, 33924950251325647
demo_LBB0_7:
        cmp r9, rdi
        je demo_LBB0_11
        mov r10, qword[frame]
        add r10, r8
        xor r11d, r11d
demo_LBB0_9:
        cmp rax, r11
        je demo_LBB0_10
        mov r14d, 16777215
        cmp r11, rcx
        jge demo_LBB0_20
        cmp r9, rdx
        jge demo_LBB0_20
        movzx r14d, byte[rsi + r11]
        mov r14d, dword[r12 + 4*r14]
demo_LBB0_20:
        mov dword[r10 + 4*r11], r14d
        inc r11
        jmp demo_LBB0_9
demo_LBB0_10:
        inc r9
        add rsi, rcx
        add r8, r13
        jmp demo_LBB0_7
demo_LBB0_11:
        lea eax, [r15 - 2]
        mov rcx, qword[rbp - 48]
        imul eax, ecx
        add eax, -3
        lea ecx, [rcx + 2*rcx]
        xor edx, edx
        push 3
        pop rsi
demo_LBB0_12:
        cmp edx, 3
        je demo_LBB0_21
        mov rdi, qword[frame]
        mov r8, rsi
        mov r9d, eax
demo_LBB0_14:
        sub r8, 1
        jb demo_LBB0_15
        movsxd r9, r9d
        mov qword[rdi + 4*r9 - 4], rbx
        add r9d, -3
        jmp demo_LBB0_14
demo_LBB0_15:
        inc edx
        dec rsi
        sub eax, ecx
        jmp demo_LBB0_12
demo_LBB0_21:
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        call present
demo_LBB0_22:
        movzx edx, byte[retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        or rsi, 7
        dec rdx
        or rdx, 25
        cmp dword[drag], 0
        push 1
        pop rax
        cmovne rdx, rax
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_83
        mov r15, rax
        test r15b, 1
        je demo_LBB0_25
        call key_event
        and eax, 65280
        cmp eax, 256
        je demo_LBB0_83
demo_LBB0_25:
        bt r15d, 12
        jb demo_LBB0_27
        xor r12d, r12d
        test byte[retry_resize], 1
        je demo_LBB0_37
demo_LBB0_27:
        xor r12d, r12d
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[retry_resize], 0
        test rax, rax
        jle demo_LBB0_37
        mov r14, rax
        movzx ecx, r14w
        mov r13d, r14d
        shr r13d, 16
        mov rsi, qword[client_prefix]
        mov eax, dword[client_width]
        mov edx, dword[client_height]
        imul rdx, rax
        mov qword[rbp - 56], rdx
        lea rdi, [4*rdx]
        mov qword[rbp - 64], rcx
        lea eax, [4*rcx]
        mov r12, r13
        imul r12, rax
        mov qword[rbp - 80], rsi
        lea rbx, [rsi + r12]
        mov qword[rbp - 48], rdi
        cmp r12, rdi
        jbe demo_LBB0_31
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_30
demo_LBB0_31:
        mov qword[rbp - 72], rbx
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r14
        call native_call
        cmp rax, r14
        jne demo_LBB0_32
        mov rax, qword[rbp - 64]
        mov dword[client_width], eax
        mov dword[client_height], r13d
        cmp r12, qword[rbp - 48]
        jae demo_LBB0_36
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 72]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_36:
        and dword[drag], 0
        push 1
        pop rax
        mov r12d, eax
        jmp demo_LBB0_37
demo_LBB0_32:
        cmp r12, qword[rbp - 48]
        jbe demo_LBB0_30
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 80]
        lea rdx, [rcx + 4*rax]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_30:
        mov byte[retry_resize], 1
        xor r12d, r12d
demo_LBB0_37:
        test r15b, 6
        jne demo_LBB0_39
        cmp dword[drag], 0
        je demo_LBB0_3
demo_LBB0_39:
        call block_pointer
        movzx r8d, ax
        mov r15, rax
        shr r15, 32
        bt r15d, 8
        mov qword[rbp - 48], r12
        jb demo_LBB0_40
        cmp eax, 2031616
        jb demo_LBB0_43
        mov ecx, r15d
        and ecx, 1
        je demo_LBB0_43
        mov rdi, r8
        cmp edi, 6
        jae demo_LBB0_50
        jmp demo_LBB0_43
demo_LBB0_40:
        and dword[drag], 0
        lea ecx, [rax - 458752]
        cmp ecx, 983040
        setb cl
        lea esi, [r8 - 10]
        cmp esi, 162
        setb dl
        and dl, cl
        cmp dl, 1
        jne demo_LBB0_49
        movzx eax, sil
        mov cl, 18
        div cl
        movzx ecx, ah
        cmp cl, 14
        ja demo_LBB0_43
        movzx eax, al
        mov dword[pen], eax
        jmp demo_LBB0_43
demo_LBB0_49:
        mov rdi, r8
        cmp r8d, 6
        setb dl
        cmp eax, 2031616
        setb cl
        or cl, dl
        jne demo_LBB0_43
demo_LBB0_50:
        mov r9d, dword[client_width]
        lea ecx, [r9 - 15]
        cmp edi, ecx
        jge demo_LBB0_43
        shr eax, 16
        mov esi, dword[client_height]
        lea ecx, [rsi - 8]
        cmp eax, ecx
        jge demo_LBB0_43
        add edi, -5
        add eax, -30
        cmp dword[drag], 0
        mov qword[rbp - 80], rdi
        je demo_LBB0_53
        mov ecx, dword[last_x]
        xor edi, ecx
        mov ebx, dword[last_y]
        mov r8d, ebx
        xor r8d, eax
        xor edx, edx
        or r8d, edi
        mov r8, qword[rbp - 48]
        jne demo_LBB0_55
        jmp demo_LBB0_45
demo_LBB0_53:
        mov dword[last_x], edi
        mov dword[last_y], eax
        mov ebx, eax
        mov ecx, edi
demo_LBB0_55:
        mov r13d, dword[pitch]
        cmp r9d, r13d
        setg dl
        mov r14d, dword[rows]
        cmp esi, r14d
        setg dil
        or dil, dl
        mov qword[rbp - 64], rax
        je demo_LBB0_56
        cmp r9d, r13d
        cmovg r13d, r9d
        cmp esi, r14d
        cmovg r14d, esi
        mov r12, r14
        imul r12, r13
        lea rbx, [r12 + 15]
        mov rcx, 9223372036854775792
        and rbx, rcx
        imul r9, rsi
        lea rdx, [rbx + 4*r9]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_43
        mov rax, r13
        mov qword[rbp - 56], rbx
        movsxd rcx, dword[rows]
        movsxd rdx, dword[pitch]
        mov r10, r14
        mov r14, qword[paper]
        lea rsi, [r14 + r12]
        dec rsi
        mov rbx, r13
        neg rbx
        lea rdi, [r10 - 1]
        imul rdi, rdx
        lea r8, [r14 + rdi]
        dec r8
        mov r9, rdx
        neg r9
        mov qword[rbp - 72], r10
demo_LBB0_60:
        test r10, r10
        jle demo_LBB0_67
        lea r11, [r10 - 1]
        mov r13, rsi
        mov r12, rax
demo_LBB0_62:
        test r12, r12
        jle demo_LBB0_59
        xor edi, edi
        cmp r10, rcx
        jg demo_LBB0_66
        cmp r12, rdx
        jg demo_LBB0_66
        mov dil, byte[r8 + r12]
demo_LBB0_66:
        mov byte[r13], dil
        dec r13
        dec r12
        jmp demo_LBB0_62
demo_LBB0_59:
        add rsi, rbx
        add r8, r9
        mov r10, r11
        jmp demo_LBB0_60
demo_LBB0_43:
        and dword[drag], 0
        xor edx, edx
demo_LBB0_44:
        mov r8, qword[rbp - 48]
demo_LBB0_45:
        or edx, r8d
        mov r12d, edx
        jmp demo_LBB0_3
demo_LBB0_56:
        mov r14, qword[paper]
        jmp demo_LBB0_68
demo_LBB0_67:
        mov dword[pitch], eax
        mov rcx, qword[rbp - 72]
        mov dword[rows], ecx
        mov rcx, qword[rbp - 56]
        mov qword[client_prefix], rcx
        add rcx, r14
        mov qword[frame], rcx
        mov ecx, dword[last_x]
        mov r13, rax
        mov ebx, dword[last_y]
        mov rax, qword[rbp - 64]
demo_LBB0_68:
        and r15d, 1
        mov dword[drag], r15d
        mov rdi, qword[rbp - 80]
        mov edx, edi
        sub edx, ecx
        mov esi, ecx
        sub esi, edi
        cmovl esi, edx
        mov edx, eax
        sub edx, ebx
        mov r10d, ebx
        sub r10d, eax
        mov rax, rdi
        cmovl r10d, edx
        mov r8d, r10d
        neg r8d
        mov r9d, esi
        mov dword[rbp - 56], r10d
        sub r9d, r10d
        mov r10b, byte[pen]
        mov r11d, r13d
demo_LBB0_69:
        lea r15d, [rbx - 1]
        imul r15d, r11d
        dec r15d
demo_LBB0_70:
        lea r12d, [r15 + rcx]
        push -1
        pop r13
demo_LBB0_71:
        cmp r13d, 2
        je demo_LBB0_75
        xor edx, edx
demo_LBB0_73:
        cmp rdx, 3
        je demo_LBB0_74
        lea edi, [r12 + rdx]
        movsxd rdi, edi
        mov byte[r14 + rdi], r10b
        inc rdx
        jmp demo_LBB0_73
demo_LBB0_74:
        inc r13d
        add r12, r11
        jmp demo_LBB0_71
demo_LBB0_75:
        cmp eax, ecx
        jne demo_LBB0_79
        cmp dword[rbp - 64], ebx
        je demo_LBB0_77
demo_LBB0_79:
        lea r12d, [r9 + r9]
        cmp r12d, r8d
        jl demo_LBB0_81
        sub r9d, dword[rbp - 56]
        xor edx, edx
        cmp ecx, eax
        setl dl
        lea ecx, [rcx + 2*rdx]
        dec ecx
        mov dword[last_x], ecx
demo_LBB0_81:
        cmp r12d, esi
        jg demo_LBB0_70
        add r9d, esi
        xor edx, edx
        cmp ebx, dword[rbp - 64]
        setl dl
        lea ebx, [rbx + 2*rdx]
        dec ebx
        mov dword[last_y], ebx
        jmp demo_LBB0_69
demo_LBB0_77:
        push 1
        pop rdx
        jmp demo_LBB0_44
demo_LBB0_83:
        add rsp, 40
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
        mov r10d, edx
        mov eax, edi
        movsxd rsi, esi
        mov edx, r8d
        mov ecx, ecx
        imul r10, rax
        shl rsi, 2
        lea rsi, [rsi + 4*r10]
        shl rax, 2
        xor edi, edi
demo_LBB1_1:
        cmp rdi, rdx
        je demo_LBB1_6
        mov r8, qword[frame]
        add r8, rsi
        xor r10d, r10d
demo_LBB1_3:
        cmp rcx, r10
        je demo_LBB1_4
        mov dword[r8 + 4*r10], r9d
        inc r10
        jmp demo_LBB1_3
demo_LBB1_4:
        inc rdi
        add rsi, rax
        jmp demo_LBB1_1
demo_LBB1_6:
        pop rbp
        ret
        align 16
swatches:
        dd 14540253
        dd 4473924
        dd 56576
        dd 221
        dd 14483456
        dd 14483677
        dd 14540032
        dd 56797
        dd 5609813
        align 16
ink:
        dd 16777215
        dd 0
        dd 65280
        dd 255
        dd 16711680
        dd 16711935
        dd 16776960
        dd 65535
        dd 7846775
align 16
demo_initial:
        align 4
        pen = demo_rw + ($ - demo_initial)
        dd 1
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
paper:
        rb 8
        align 4
retry_resize:
        rb 1
        align 4
drag:
        rb 4
        align 8
frame:
        dq 0
        align 8
client_prefix:
        rb 8
        align 4
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 4
pitch:
        rb 4
        align 4
rows:
        rb 4
        align 4
last_x:
        rb 4
        align 4
last_y:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
