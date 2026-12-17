; Generated native x86-64 assembly.
lib_init:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
gfx_open:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        xor r14d, r14d
        push 10
        pop rdi
        push 48
        pop rdx
        mov rsi, rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle bgi_LBB1_2
        xor ecx, ecx
        test ebx, ebx
        sete cl
        mov dword[rax + 28], ecx
        mov dword[rax + 20], 16777215
        mov r14, rax
bgi_LBB1_2:
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
gfx_close:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je bgi_LBB2_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
bgi_LBB2_1:
        pop rbp
        ret
gfx_bind:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je bgi_LBB3_2
        mov eax, -65536
        lea r8d, [rdx + rax]
        mov r9d, -65535
        cmp r8d, r9d
        setb r8b
        add eax, ecx
        cmp eax, r9d
        setb r9b
        xor eax, eax
        or r9b, r8b
        jne bgi_LBB3_3
bgi_LBB3_2:
        mov qword[rdi + 32], rsi
        mov dword[rdi + 40], edx
        mov dword[rdi + 44], ecx
        push 1
        pop rax
bgi_LBB3_3:
        pop rbp
        ret
gfx_pen_color:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 16], esi
        pop rbp
        ret
gfx_brush_color:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 20], esi
        pop rbp
        ret
gfx_pixel:
        push rbp
        mov rbp, rsp
        cmp qword[rdi + 32], 0
        je bgi_LBB6_2
        pop rbp
        jmp dot
bgi_LBB6_2:
        movsxd rax, esi
        movsxd rcx, edx
        mov r8d, dword[rdi + 16]
        push 13
        pop rdi
        mov esi, 156
        mov rdx, rax
        pop rbp
        jmp native_call
dot:
        mov eax, dword[rdi + 40]
        cmp esi, eax
        jae bgi_LBB7_6
        cmp edx, dword[rdi + 44]
        jae bgi_LBB7_6
        push rbp
        mov rbp, rsp
        movsxd rcx, edx
        imul rax, rcx
        movsxd rcx, esi
        shl rax, 2
        add rax, qword[rdi + 32]
        mov edx, dword[rdi + 16]
        bt edx, 24
        jb bgi_LBB7_3
        and edx, 16777215
        jmp bgi_LBB7_5
bgi_LBB7_3:
        mov edx, 16777215
        xor edx, dword[rax + 4*rcx]
bgi_LBB7_5:
        mov dword[rax + 4*rcx], edx
        pop rbp
bgi_LBB7_6:
        ret
gfx_move_to:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 8], esi
        mov dword[rdi + 12], edx
        pop rbp
        ret
gfx_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r9d, r8d
        mov r12d, edx
        mov r15d, esi
        mov r13, rdi
        mov dword[rdi + 8], ecx
        mov dword[rdi + 12], r8d
        cmp qword[rdi + 32], 0
        je bgi_LBB9_7
        mov eax, -65536
        lea r8d, [r15 + rax]
        mov edx, -131071
        cmp r8d, edx
        setb r8b
        lea r10d, [r12 + rax]
        cmp r10d, edx
        setb r10b
        or r10b, r8b
        mov qword[rbp - 64], rcx
        add ecx, eax
        cmp ecx, edx
        setb cl
        add eax, r9d
        cmp eax, edx
        setb al
        or al, cl
        or al, r10b
        je bgi_LBB9_2
bgi_LBB9_6:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bgi_LBB9_7:
        shl r15d, 16
        mov eax, 65535
        and ecx, eax
        or ecx, r15d
        shl r12d, 16
        and r9d, eax
        or r9d, r12d
        mov r8d, dword[r13 + 16]
        push 13
        pop rdi
        mov esi, 158
        mov rdx, rcx
        mov rcx, r9
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
bgi_LBB9_2:
        xor eax, eax
        mov rdx, qword[rbp - 64]
        mov ecx, edx
        sub ecx, r15d
        setg al
        mov r8d, r15d
        sub r8d, edx
        cmovl r8d, ecx
        xor ecx, ecx
        mov edx, r9d
        sub edx, r12d
        setg cl
        lea ecx, [2*rcx - 1]
        mov dword[rbp - 52], ecx
        mov ecx, r12d
        mov qword[rbp - 72], r9
        sub ecx, r9d
        cmovl ecx, edx
        lea eax, [2*rax - 1]
        mov dword[rbp - 44], eax
        mov dword[rbp - 56], r8d
        mov r14d, r8d
        sub r14d, ecx
        neg ecx
        mov dword[rbp - 48], ecx
        xor ebx, ebx
bgi_LBB9_3:
        mov rdi, r13
        mov esi, r15d
        mov edx, r12d
        call dot
        cmp r12d, dword[rbp - 72]
        jne bgi_LBB9_5
        cmp r15d, dword[rbp - 64]
        je bgi_LBB9_6
bgi_LBB9_5:
        lea eax, [r14 + r14]
        mov ecx, dword[rbp - 48]
        cmp eax, ecx
        cmovl ecx, ebx
        mov edx, dword[rbp - 44]
        cmovl edx, ebx
        add ecx, r14d
        add r15d, edx
        mov edx, dword[rbp - 56]
        cmp eax, edx
        mov eax, dword[rbp - 52]
        cmovg eax, ebx
        mov r14d, edx
        cmovg r14d, ebx
        add r12d, eax
        add r14d, ecx
        jmp bgi_LBB9_3
gfx_line_to:
        push rbp
        mov rbp, rsp
        mov r8d, edx
        mov ecx, esi
        mov esi, dword[rdi + 8]
        mov edx, dword[rdi + 12]
        pop rbp
        jmp gfx_line
gfx_polyline_to:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov r15d, edx
        xor r12d, r12d
bgi_LBB11_1:
        cmp r15, r12
        je bgi_LBB11_2
        mov esi, dword[rbx + 8*r12]
        mov edx, dword[rbx + 8*r12 + 4]
        mov rdi, r14
        call gfx_line_to
        inc r12
        jmp bgi_LBB11_1
bgi_LBB11_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
gfx_polyline:
        push rbp
        mov rbp, rsp
        test edx, edx
        je bgi_LBB12_1
        mov rax, qword[rsi]
        mov qword[rdi + 8], rax
        add rsi, 8
        dec edx
        pop rbp
        jmp gfx_polyline_to
bgi_LBB12_1:
        pop rbp
        ret
gfx_fillrect:
        push rbp
        mov rbp, rsp
        push rbx
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        test edx, edx
        cmovg eax, edx
        mov r9, qword[rdi + 32]
        test r9, r9
        je bgi_LBB13_1
        mov r11d, dword[rdi + 40]
        mov r10d, dword[rdi + 44]
        dec r10d
        jmp bgi_LBB13_3
bgi_LBB13_1:
        mov r10d, 65534
        mov r11d, 65535
bgi_LBB13_3:
        lea ebx, [r11 - 1]
        cmp ecx, ebx
        cmovl ebx, ecx
        cmp r8d, r10d
        cmovl r10d, r8d
        mov edx, ebx
        sub edx, esi
        jl bgi_LBB13_12
        mov ecx, r10d
        sub ecx, eax
        jl bgi_LBB13_12
        test r9, r9
        je bgi_LBB13_13
        mov ecx, 16777215
        and ecx, dword[rdi + 20]
        movsxd rdx, r11d
        mov esi, esi
        mov r8d, ebx
        mov eax, eax
        mov r10d, r10d
        mov r11, rdx
        imul r11, rax
        lea r9, [r9 + 4*r11]
        shl rdx, 2
bgi_LBB13_7:
        cmp rax, r10
        ja bgi_LBB13_12
        mov r11, rsi
bgi_LBB13_9:
        cmp r11, r8
        ja bgi_LBB13_10
        mov dword[r9 + 4*r11], ecx
        inc r11
        jmp bgi_LBB13_9
bgi_LBB13_10:
        cmp dword[rdi + 20], 0
        sets r11b
        test cl, cl
        setne bl
        and bl, r11b
        movzx r11d, bl
        sub ecx, r11d
        inc rax
        add r9, rdx
        jmp bgi_LBB13_7
bgi_LBB13_12:
        pop rbx
        pop rbp
        ret
bgi_LBB13_13:
        inc edx
        shl esi, 16
        mov r8d, 65535
        and edx, r8d
        or edx, esi
        inc ecx
        shl eax, 16
        and ecx, r8d
        or ecx, eax
        mov r8d, dword[rdi + 20]
        push 13
        pop rdi
        mov esi, 157
        pop rbx
        pop rbp
        jmp native_call
gfx_framerect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13, rdi
        mov dword[rdi + 8], esi
        mov dword[rdi + 12], edx
        mov esi, ecx
        call gfx_line_to
        mov rdi, r13
        mov esi, r14d
        mov edx, ebx
        call gfx_line_to
        mov rdi, r13
        mov esi, r12d
        mov edx, ebx
        call gfx_line_to
        mov rdi, r13
        mov esi, r12d
        mov edx, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gfx_line_to
gfx_rectangle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13, rdi
        call gfx_framerect
        movsxd rax, r14d
        movsxd rcx, r12d
        sub rax, rcx
        cmp rax, 2
        jl bgi_LBB15_2
        movsxd rax, ebx
        movsxd rcx, r15d
        sub rax, rcx
        cmp rax, 2
        jl bgi_LBB15_2
        inc r12d
        inc r15d
        dec r14d
        dec ebx
        mov rdi, r13
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gfx_fillrect
bgi_LBB15_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gfx_fillrect_ex:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi]
        mov edx, dword[rsi + 4]
        mov ecx, dword[rsi + 8]
        mov r8d, dword[rsi + 12]
        mov esi, eax
        pop rbp
        jmp gfx_fillrect
gfx_framerect_ex:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi]
        mov edx, dword[rsi + 4]
        mov ecx, dword[rsi + 8]
        mov r8d, dword[rsi + 12]
        mov esi, eax
        pop rbp
        jmp gfx_framerect
gfx_rectangle_ex:
        push rbp
        mov rbp, rsp
        mov eax, dword[rsi]
        mov edx, dword[rsi + 4]
        mov ecx, dword[rsi + 8]
        mov r8d, dword[rsi + 12]
        mov esi, eax
        pop rbp
        jmp gfx_rectangle
virtual at image_end

assert $ - image_end <= 0
end virtual
