; Generated native x86-64 assembly.
lib_init:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
buf2d_set_pixel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12, rdi
        call valid
        test eax, eax
        je buf2d_library_LBB1_1
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp put
buf2d_library_LBB1_1:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
valid:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call bytes
        test rax, rax
        je buf2d_library_LBB2_1
        xor eax, eax
        cmp qword[rbx], 0
        setne al
        jmp buf2d_library_LBB2_3
buf2d_library_LBB2_1:
        xor eax, eax
buf2d_library_LBB2_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
put:
        cmp esi, dword[rdi + 12]
        jae buf2d_library_LBB3_6
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdi
        cmp edx, dword[rdi + 16]
        jae buf2d_library_LBB3_5
        mov ebx, ecx
        mov rdi, r14
        call pixel
        mov byte[rax], bl
        cmp byte[r14 + 24], 24
        jb buf2d_library_LBB3_5
        mov byte[rax + 1], bh
        mov ecx, ebx
        shr ecx, 16
        mov byte[rax + 2], cl
        cmp byte[r14 + 24], 32
        jne buf2d_library_LBB3_5
        shr ebx, 24
        mov byte[rax + 3], bl
buf2d_library_LBB3_5:
        pop rbx
        pop r14
        pop rbp
buf2d_library_LBB3_6:
        ret
buf2d_get_pixel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        call valid
        test eax, eax
        je buf2d_library_LBB4_3
        cmp r14d, dword[r15 + 12]
        jae buf2d_library_LBB4_3
        cmp ebx, dword[r15 + 16]
        jae buf2d_library_LBB4_3
        mov rdi, r15
        mov esi, r14d
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp get
buf2d_library_LBB4_3:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
get:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call pixel
        mov rcx, rax
        movzx eax, byte[rax]
        mov dl, byte[rbx + 24]
        cmp dl, 24
        jb buf2d_library_LBB5_3
        movzx esi, word[rcx + 1]
        shl esi, 8
        or eax, esi
        cmp dl, 32
        jne buf2d_library_LBB5_3
        movzx ecx, byte[rcx + 3]
        shl ecx, 24
        or eax, ecx
buf2d_library_LBB5_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
buf2d_clear:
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
        call valid
        test eax, eax
        je buf2d_library_LBB6_1
        xor r12d, r12d
        push 1
        pop r15
buf2d_library_LBB6_4:
        cmp r12d, dword[r14 + 16]
        jge buf2d_library_LBB6_2
        xor r13d, r13d
buf2d_library_LBB6_6:
        cmp r13d, dword[r14 + 12]
        jge buf2d_library_LBB6_7
        mov rdi, r14
        mov esi, r13d
        mov edx, r12d
        mov ecx, ebx
        call put
        inc r13d
        jmp buf2d_library_LBB6_6
buf2d_library_LBB6_7:
        inc r12d
        jmp buf2d_library_LBB6_4
buf2d_library_LBB6_1:
        xor r15d, r15d
buf2d_library_LBB6_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_create_f_img:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call bytes
        xor r12d, r12d
        test rax, rax
        je buf2d_library_LBB7_6
        mov r15, rax
        mov rdi, rax
        call alloc
        mov qword[r14], rax
        test rax, rax
        je buf2d_library_LBB7_6
        test rbx, rbx
        je buf2d_library_LBB7_4
        mov rdi, rax
        mov rsi, rbx
        mov rdx, r15
        call memcpy
        jmp buf2d_library_LBB7_5
buf2d_library_LBB7_4:
        mov esi, dword[r14 + 20]
        mov rdi, r14
        call buf2d_clear
buf2d_library_LBB7_5:
        push 1
        pop r12
buf2d_library_LBB7_6:
        mov eax, r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
bytes:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je buf2d_library_LBB8_1
        mov edx, dword[rdi + 12]
        test edx, edx
        jle buf2d_library_LBB8_1
        mov ecx, dword[rdi + 16]
        cmp edx, 32769
        setae al
        lea esi, [rcx - 1]
        cmp esi, 32768
        setae sil
        or sil, al
        jne buf2d_library_LBB8_1
        movzx esi, byte[rdi + 24]
        xor eax, eax
        cmp rsi, 32
        ja buf2d_library_LBB8_7
        mov rdi, 4311744768
        bt rdi, rsi
        jae buf2d_library_LBB8_7
        imul ecx, edx
        shr esi, 3
        imul rsi, rcx
        mov rax, rsi
        jmp buf2d_library_LBB8_7
buf2d_library_LBB8_1:
        xor eax, eax
buf2d_library_LBB8_7:
        pop rbp
        ret
alloc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
buf2d_create:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp buf2d_create_f_img
buf2d_delete:
        test rdi, rdi
        je buf2d_library_LBB11_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi]
        call release
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
buf2d_library_LBB11_2:
        ret
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je buf2d_library_LBB12_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
buf2d_library_LBB12_1:
        pop rbp
        ret
buf2d_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        call valid
        xor r15d, r15d
        test eax, eax
        je buf2d_library_LBB13_6
        cmp byte[rbx + 24], 32
        jne buf2d_library_LBB13_7
        mov r14, qword[rbx]
        mov eax, dword[rbx + 16]
buf2d_library_LBB13_3:
        movsx edx, word[rbx + 8]
        lea rcx, [rbp - 88]
        mov dword[rcx], edx
        movsx edx, word[rbx + 10]
        mov dword[rcx + 4], edx
        mov edx, dword[rbx + 12]
        mov dword[rcx + 8], edx
        mov dword[rcx + 12], eax
        and qword[rcx + 16], 0
        mov dword[rcx + 24], edx
        mov dword[rcx + 28], eax
        mov qword[rcx + 32], r14
        shl edx, 2
        mov dword[rcx + 40], edx
        and dword[rcx + 44], 0
        push 13
        pop rdi
        mov esi, 155
        mov edx, 536870912
        xor r8d, r8d
        call native_call
        mov r12, rax
        cmp byte[rbx + 24], 32
        je buf2d_library_LBB13_5
        mov rdi, r14
        call release
buf2d_library_LBB13_5:
        xor r15d, r15d
        test r12, r12
        sete r15b
buf2d_library_LBB13_6:
        mov eax, r15d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_library_LBB13_7:
        movsxd rax, dword[rbx + 12]
        movsxd rdi, dword[rbx + 16]
        imul rdi, rax
        shl rdi, 2
        call alloc
        test rax, rax
        je buf2d_library_LBB13_6
        mov r14, rax
        xor r15d, r15d
buf2d_library_LBB13_9:
        mov eax, dword[rbx + 16]
        cmp r15d, eax
        jge buf2d_library_LBB13_3
        xor r12d, r12d
buf2d_library_LBB13_11:
        mov r13d, dword[rbx + 12]
        cmp r12d, r13d
        jge buf2d_library_LBB13_12
        mov rdi, rbx
        mov esi, r12d
        mov edx, r15d
        call get
        cmp byte[rbx + 24], 8
        push 1
        pop rcx
        mov edx, 65793
        cmove ecx, edx
        imul ecx, eax
        imul r13d, r15d
        add r13d, r12d
        movsxd rax, r13d
        mov dword[r14 + 4*rax], ecx
        inc r12d
        jmp buf2d_library_LBB13_11
buf2d_library_LBB13_12:
        inc r15d
        jmp buf2d_library_LBB13_9
buf2d_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 60], r9d
        mov dword[rbp - 48], r8d
        mov dword[rbp - 44], ecx
        mov r12d, edx
        mov r13d, esi
        mov qword[rbp - 80], rdi
        call valid
        test eax, eax
        je buf2d_library_LBB14_6
        mov edi, r13d
        mov esi, r12d
        mov edx, dword[rbp - 44]
        mov ecx, dword[rbp - 48]
        call bounds
        test eax, eax
        je buf2d_library_LBB14_6
        xor eax, eax
        mov ecx, dword[rbp - 44]
        sub ecx, r13d
        setg al
        lea edx, [2*rax - 1]
        xor eax, eax
        mov r15d, r12d
        sub r15d, dword[rbp - 48]
        setl al
        lea eax, [2*rax - 1]
        mov dword[rbp - 56], edx
        imul ecx, edx
        mov dword[rbp - 52], eax
        imul r15d, eax
        mov qword[rbp - 72], rcx
        lea ebx, [r15 + rcx]
        xor r14d, r14d
buf2d_library_LBB14_3:
        mov rdi, qword[rbp - 80]
        mov esi, r13d
        mov edx, r12d
        mov ecx, dword[rbp - 60]
        call put
        cmp r12d, dword[rbp - 48]
        jne buf2d_library_LBB14_5
        cmp r13d, dword[rbp - 44]
        je buf2d_library_LBB14_6
buf2d_library_LBB14_5:
        lea eax, [rbx + rbx]
        cmp eax, r15d
        mov ecx, r15d
        cmovl ecx, r14d
        mov edx, dword[rbp - 56]
        cmovl edx, r14d
        add ecx, ebx
        add r13d, edx
        mov rbx, qword[rbp - 72]
        cmp eax, ebx
        mov eax, dword[rbp - 52]
        cmovg eax, r14d
        cmovg ebx, r14d
        add r12d, eax
        add ebx, ecx
        jmp buf2d_library_LBB14_3
buf2d_library_LBB14_6:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bounds:
        push rbp
        mov rbp, rsp
        mov eax, 65536
        add edi, eax
        mov r8d, 131073
        cmp edi, r8d
        setb dil
        add esi, eax
        cmp esi, r8d
        setb sil
        and sil, dil
        add edx, eax
        cmp edx, r8d
        setb dl
        add ecx, eax
        cmp ecx, r8d
        setb al
        and al, dl
        and al, sil
        movzx eax, al
        pop rbp
        ret
buf2d_line_sm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 44], r9d
        mov r14d, r8d
        mov r13d, ecx
        mov r12d, edx
        mov ebx, esi
        mov qword[rbp - 72], rdi
        call valid
        test eax, eax
        je buf2d_library_LBB16_6
        mov edi, ebx
        mov esi, r12d
        mov edx, r13d
        mov ecx, r14d
        call bounds
        test eax, eax
        je buf2d_library_LBB16_6
        mov edx, r13d
        sub edx, ebx
        mov eax, ebx
        sub eax, r13d
        cmovge edx, eax
        neg eax
        mov esi, r14d
        sub esi, r12d
        mov ecx, r12d
        sub ecx, r14d
        cmovge esi, ecx
        neg ecx
        cmp esi, edx
        mov edi, eax
        cmova edi, ecx
        test edi, edi
        je buf2d_library_LBB16_7
        mov r8d, edi
        neg r8d
        mov dword[rbp - 52], edi
        cmovs r8d, edi
        mov dword[rbp - 60], edx
        mov dword[rbp - 56], esi
        cmp esi, edx
        mov edx, r12d
        cmova edx, ebx
        mov qword[rbp - 96], rdx
        cmova ecx, eax
        cmova ebx, r12d
        movsxd rax, ecx
        shl rax, 16
        mov qword[rbp - 88], rax
        mov qword[rbp - 104], r8
        lea rax, [r8 + 1]
        mov qword[rbp - 112], rax
        xor eax, eax
        xor r14d, r14d
        xor ecx, ecx
        mov dword[rbp - 64], ebx
        mov r12, qword[rbp - 72]
        mov r15d, dword[rbp - 44]
buf2d_library_LBB16_4:
        cmp qword[rbp - 112], rcx
        je buf2d_library_LBB16_6
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 80]
        cqo
        idiv qword[rbp - 104]
        mov r13, rax
        cmp dword[rbp - 52], 0
        mov dword[rbp - 48], r14d
        mov r14d, dword[rbp - 48]
        cmovg r14d, ecx
        add r14d, ebx
        shr rax, 16
        mov rdi, qword[rbp - 96]
        lea edx, [rdi + rax]
        shr r13d, 8
        mov qword[rbp - 120], rcx
        mov ecx, 255
        and r13d, ecx
        mov r8d, r13d
        xor r8d, ecx
        mov ecx, dword[rbp - 56]
        cmp ecx, dword[rbp - 60]
        mov esi, r14d
        cmova esi, edx
        cmova edx, r14d
        lea eax, [rdi + rax + 1]
        mov ebx, r14d
        cmova ebx, eax
        cmovbe r14d, eax
        mov rdi, r12
        mov ecx, r15d
        call blend
        mov rdi, r12
        mov esi, ebx
        mov ebx, dword[rbp - 64]
        mov edx, r14d
        mov r14d, dword[rbp - 48]
        mov ecx, r15d
        mov r8d, r13d
        call blend
        mov rcx, qword[rbp - 120]
        mov rax, qword[rbp - 80]
        inc rcx
        dec r14d
        add rax, qword[rbp - 88]
        jmp buf2d_library_LBB16_4
buf2d_library_LBB16_6:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_library_LBB16_7:
        mov rdi, qword[rbp - 72]
        mov esi, ebx
        mov edx, r12d
        mov ecx, dword[rbp - 44]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp put
blend:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp esi, dword[rdi + 12]
        jae buf2d_library_LBB17_6
        mov r14d, r8d
        test r8d, r8d
        je buf2d_library_LBB17_6
        mov ebx, edx
        mov r13, rdi
        cmp edx, dword[rdi + 16]
        jae buf2d_library_LBB17_6
        mov r12d, ecx
        mov r15d, esi
        mov rdi, r13
        mov edx, ebx
        call get
        mov esi, eax
        mov r8d, eax
        and r8d, -16777216
        mov edi, r14d
        xor edi, 255
        xor ecx, ecx
        mov r9d, 255
buf2d_library_LBB17_4:
        cmp ecx, 24
        jae buf2d_library_LBB17_7
        mov eax, esi
        shr eax, cl
        and eax, r9d
        mov edx, r12d
        shr edx, cl
        imul eax, edi
        and edx, r9d
        imul edx, r14d
        add eax, edx
        add eax, 127
        xor edx, edx
        div r9d
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp buf2d_library_LBB17_4
buf2d_library_LBB17_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_library_LBB17_7:
        mov rdi, r13
        mov esi, r15d
        mov edx, ebx
        mov ecx, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp put
buf2d_rect_by_size:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov r15d, r8d
        mov ebx, ecx
        mov r12d, edx
        mov r13d, esi
        mov r14, rdi
        mov edi, esi
        mov esi, edx
        mov edx, ecx
        mov ecx, r8d
        call bounds
        test r15d, r15d
        je buf2d_library_LBB18_3
        test ebx, ebx
        je buf2d_library_LBB18_3
        test eax, eax
        je buf2d_library_LBB18_3
        push -1
        pop rax
        cmp ebx, eax
        mov ecx, eax
        cmovl ecx, ebx
        mov edx, r13d
        add edx, ecx
        mov esi, ebx
        neg esi
        cmovs esi, ebx
        cmp r15d, eax
        cmovl eax, r15d
        add r13d, ecx
        inc r13d
        mov ecx, r12d
        add ecx, eax
        lea r8d, [r12 + rax]
        inc r8d
        mov eax, r15d
        neg eax
        cmovs eax, r15d
        lea r15d, [rsi + rdx]
        inc r15d
        dec r15d
        lea ebx, [rax + rcx]
        inc ebx
        dec ebx
        mov rdi, r14
        mov esi, r13d
        mov edx, r8d
        mov dword[rbp - 44], r8d
        mov ecx, r15d
        mov r12, r14
        mov r14d, dword[rbp - 48]
        mov r9d, r14d
        call buf2d_line
        mov rdi, r12
        mov esi, r13d
        mov edx, ebx
        mov ecx, r15d
        mov r8d, ebx
        mov r9d, r14d
        call buf2d_line
        mov rdi, r12
        mov ecx, r13d
        mov esi, r13d
        mov r13d, dword[rbp - 44]
        mov edx, r13d
        mov r8d, ebx
        mov r9d, r14d
        call buf2d_line
        mov rdi, r12
        mov esi, r15d
        mov edx, r13d
        mov ecx, r15d
        mov r8d, ebx
        mov r9d, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp buf2d_line
buf2d_library_LBB18_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_filled_rect_by_size:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, r9d
        mov r12d, r8d
        mov r13d, ecx
        mov qword[rbp - 48], rdx
        mov r15d, esi
        mov r14, rdi
        call valid
        test eax, eax
        je buf2d_library_LBB19_8
        mov edi, r15d
        mov rsi, qword[rbp - 48]
        mov edx, r13d
        mov ecx, r12d
        call bounds
        test eax, eax
        je buf2d_library_LBB19_8
        push -1
        pop rdx
        cmp r13d, edx
        mov esi, edx
        cmovl esi, r13d
        mov eax, r15d
        add eax, esi
        mov ecx, r13d
        neg ecx
        cmovs ecx, r13d
        add esi, r15d
        inc esi
        cmp r12d, edx
        cmovl edx, r12d
        mov r8, qword[rbp - 48]
        mov edi, r8d
        add edi, edx
        lea r15d, [r8 + rdx]
        inc r15d
        mov edx, r12d
        neg edx
        cmovs edx, r12d
        xor r8d, r8d
        test r15d, r15d
        cmovle r15d, r8d
        add edx, edi
        inc edx
        mov dword[rbp - 48], edx
        test esi, esi
        cmovg r8d, esi
        mov dword[rbp - 52], r8d
        lea r13d, [rcx + rax]
        inc r13d
buf2d_library_LBB19_3:
        mov eax, dword[r14 + 16]
        mov ecx, dword[rbp - 48]
        cmp ecx, eax
        cmovl eax, ecx
        cmp r15d, eax
        jge buf2d_library_LBB19_8
        mov r12d, dword[rbp - 52]
buf2d_library_LBB19_5:
        mov eax, dword[r14 + 12]
        cmp r13d, eax
        cmovl eax, r13d
        cmp r12d, eax
        jge buf2d_library_LBB19_6
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov ecx, ebx
        call put
        inc r12d
        jmp buf2d_library_LBB19_5
buf2d_library_LBB19_6:
        inc r15d
        jmp buf2d_library_LBB19_3
buf2d_library_LBB19_8:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_circle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 64], r8d
        mov ebx, ecx
        mov dword[rbp - 44], edx
        mov qword[rbp - 96], rsi
        mov qword[rbp - 120], rdi
        call valid
        test eax, eax
        je buf2d_library_LBB20_12
        mov eax, -65537
        lea ecx, [rbx + rax]
        cmp ecx, -131073
        jb buf2d_library_LBB20_12
        mov rcx, qword[rbp - 96]
        add ecx, eax
        cmp ecx, -131073
        jb buf2d_library_LBB20_12
        add eax, dword[rbp - 44]
        cmp eax, -131073
        jb buf2d_library_LBB20_12
        push 1
        pop rax
        sub eax, ebx
        mov qword[rbp - 88], rax
        mov dword[rbp - 52], 0
        mov eax, dword[rbp - 44]
        mov dword[rbp - 48], eax
        xor edi, edi
        mov r13, qword[rbp - 120]
        mov r14d, dword[rbp - 64]
buf2d_library_LBB20_5:
        cmp edi, ebx
        jg buf2d_library_LBB20_12
        mov eax, dword[rbp - 44]
        sub eax, ebx
        mov dword[rbp - 56], eax
        lea eax, [rbx + rbx]
        mov dword[rbp - 68], eax
        push -1
        pop rcx
        mov qword[rbp - 112], rbx
        mov qword[rbp - 104], rdi
buf2d_library_LBB20_7:
        cmp ecx, 1
        jg buf2d_library_LBB20_13
        mov edx, ecx
        imul edx, ebx
        mov rax, qword[rbp - 96]
        add edx, eax
        mov dword[rbp - 76], edx
        mov dword[rbp - 60], ecx
        imul ecx, edi
        add ecx, eax
        mov dword[rbp - 72], ecx
        mov r15d, dword[rbp - 56]
        mov ebx, dword[rbp - 48]
        push -1
        pop r12
buf2d_library_LBB20_9:
        cmp r12d, 2
        jge buf2d_library_LBB20_10
        mov rdi, r13
        mov esi, dword[rbp - 76]
        mov edx, ebx
        mov ecx, r14d
        call put
        mov rdi, r13
        mov esi, dword[rbp - 72]
        mov edx, r15d
        mov ecx, r14d
        call put
        add r12d, 2
        add ebx, dword[rbp - 52]
        add r15d, dword[rbp - 68]
        jmp buf2d_library_LBB20_9
buf2d_library_LBB20_10:
        mov ecx, dword[rbp - 60]
        add ecx, 2
        mov rbx, qword[rbp - 112]
        mov rdi, qword[rbp - 104]
        jmp buf2d_library_LBB20_7
buf2d_library_LBB20_13:
        lea eax, [rbx - 1]
        lea ecx, [2*rbx - 2]
        neg ecx
        mov rsi, qword[rbp - 88]
        test esi, esi
        cmovs eax, ebx
        mov edx, 0
        cmovs ecx, edx
        lea edx, [rsi + 2*rdi]
        add edx, 2
        mov esi, edi
        inc esi
        add ecx, edx
        inc ecx
        mov qword[rbp - 88], rcx
        dec dword[rbp - 48]
        add dword[rbp - 52], 2
        mov ebx, eax
        mov edi, esi
        jmp buf2d_library_LBB20_5
buf2d_library_LBB20_12:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_curve_bezier:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 68], r8d
        mov ebx, esi
        mov qword[rbp - 80], rdi
        movsx r15d, bx
        sar ebx, 16
        movsx eax, dx
        mov dword[rbp - 56], eax
        sar edx, 16
        mov dword[rbp - 52], edx
        movsx eax, cx
        mov dword[rbp - 48], eax
        sar ecx, 16
        mov dword[rbp - 44], ecx
        push 1
        pop r13
        mov dword[rbp - 64], r15d
        mov dword[rbp - 60], ebx
buf2d_library_LBB21_1:
        cmp r13d, 257
        je buf2d_library_LBB21_2
        mov edi, dword[rbp - 60]
        mov esi, dword[rbp - 52]
        mov edx, dword[rbp - 44]
        mov ecx, r13d
        call curve
        mov r14d, eax
        mov edi, dword[rbp - 64]
        mov esi, dword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov ecx, r13d
        call curve
        mov r12d, eax
        mov rdi, qword[rbp - 80]
        mov esi, ebx
        mov edx, r15d
        mov ecx, r14d
        mov r8d, eax
        mov r9d, dword[rbp - 68]
        call buf2d_line
        inc r13d
        mov r15d, r12d
        mov ebx, r14d
        jmp buf2d_library_LBB21_1
buf2d_library_LBB21_2:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
curve:
        push rbp
        mov rbp, rsp
        mov eax, 256
        sub eax, ecx
        movsxd rdi, edi
        imul rdi, rax
        movsxd rcx, ecx
        movsxd rsi, esi
        imul rsi, rcx
        movsxd rdx, edx
        imul rdx, rcx
        imul rdx, rcx
        lea rcx, [rdi + 2*rsi]
        imul rcx, rax
        lea rax, [rdx + rcx]
        add rax, 32768
        shr rax, 16
        pop rbp
        ret
buf2d_bit_blt:
        push rbp
        mov rbp, rsp
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp copy
copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 92], r9d
        mov dword[rbp - 60], r8d
        mov r15, rcx
        mov qword[rbp - 72], rdx
        mov dword[rbp - 44], esi
        mov qword[rbp - 56], rdi
        call valid
        test eax, eax
        je buf2d_library_LBB24_18
        mov rdi, r15
        call valid
        mov ecx, -65537
        mov rdx, qword[rbp - 72]
        add edx, ecx
        cmp edx, -131073
        jb buf2d_library_LBB24_18
        add ecx, dword[rbp - 44]
        cmp ecx, -131073
        jb buf2d_library_LBB24_18
        test eax, eax
        je buf2d_library_LBB24_18
        mov rax, qword[rbp - 56]
        mov esi, dword[rax + 12]
        mov edi, dword[rax + 16]
        mov edx, dword[rbp - 44]
        sub esi, edx
        mov eax, dword[r15 + 12]
        mov ecx, dword[r15 + 16]
        cmp eax, esi
        cmovl esi, eax
        mov rax, qword[rbp - 72]
        sub edi, eax
        cmp ecx, edi
        cmovl edi, ecx
        mov ecx, eax
        neg ecx
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        neg edx
        test edx, edx
        cmovle edx, eax
        mov dword[rbp - 80], edx
        not edx
        mov dword[rbp - 96], esi
        add edx, esi
        mov dword[rbp - 76], edx
        mov dword[rbp - 84], edi
buf2d_library_LBB24_5:
        cmp ecx, edi
        jge buf2d_library_LBB24_18
        mov rax, qword[rbp - 56]
        mov rax, qword[rax]
        mov ebx, ecx
        not ebx
        add ebx, edi
        cmp rax, qword[r15]
        cmovne ebx, ecx
        mov rax, qword[rbp - 72]
        test eax, eax
        mov dword[rbp - 88], ecx
        cmovle ebx, ecx
        add eax, ebx
        mov dword[rbp - 48], eax
        mov r13d, dword[rbp - 76]
        mov r12d, dword[rbp - 80]
buf2d_library_LBB24_7:
        cmp r12d, dword[rbp - 96]
        jge buf2d_library_LBB24_17
        mov rax, qword[rbp - 56]
        mov rax, qword[rax]
        cmp rax, qword[r15]
        mov r14d, r12d
        cmove r14d, r13d
        cmp dword[rbp - 44], 0
        cmovle r14d, r12d
        mov rdi, r15
        mov esi, r14d
        mov edx, ebx
        call get
        cmp dword[rbp - 60], 0
        je buf2d_library_LBB24_15
        cmp dword[rbp - 60], 1
        jne buf2d_library_LBB24_12
        mov cl, byte[r15 + 24]
        cmp cl, 32
        jne buf2d_library_LBB24_14
        add r14d, dword[rbp - 44]
        mov r8d, eax
        shr r8d, 24
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        mov edx, dword[rbp - 48]
        mov ecx, eax
        jmp buf2d_library_LBB24_13
buf2d_library_LBB24_12:
        add r14d, dword[rbp - 44]
        movzx r8d, al
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        mov edx, dword[rbp - 48]
        mov ecx, dword[rbp - 92]
buf2d_library_LBB24_13:
        call transparent
        jmp buf2d_library_LBB24_16
buf2d_library_LBB24_14:
        xor edx, edx
        cmp cl, 24
        setne dl
        neg edx
        or edx, 16777215
        cmp cl, 8
        mov ecx, 255
        cmove edx, ecx
        and edx, dword[r15 + 20]
        cmp eax, edx
        je buf2d_library_LBB24_16
buf2d_library_LBB24_15:
        add r14d, dword[rbp - 44]
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        mov edx, dword[rbp - 48]
        mov ecx, eax
        call put
buf2d_library_LBB24_16:
        inc r12d
        dec r13d
        jmp buf2d_library_LBB24_7
buf2d_library_LBB24_17:
        mov ecx, dword[rbp - 88]
        inc ecx
        mov edi, dword[rbp - 84]
        jmp buf2d_library_LBB24_5
buf2d_library_LBB24_18:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_bit_blt_transp:
        push rbp
        mov rbp, rsp
        push 1
        pop r8
        xor r9d, r9d
        pop rbp
        jmp copy
buf2d_bit_blt_alpha:
        push rbp
        mov rbp, rsp
        mov r9d, r8d
        push 2
        pop r8
        pop rbp
        jmp copy
buf2d_resize:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14d, ecx
        mov r15d, edx
        mov dword[rbp - 44], esi
        mov rbx, rdi
        call valid
        mov ecx, eax
        lea edx, [r14 - 4]
        xor eax, eax
        cmp edx, -3
        jb buf2d_library_LBB27_20
        test ecx, ecx
        je buf2d_library_LBB27_20
        cmp dword[rbp - 44], 0
        jne buf2d_library_LBB27_4
        mov eax, dword[rbx + 12]
        mov dword[rbp - 44], eax
buf2d_library_LBB27_4:
        test r15d, r15d
        jne buf2d_library_LBB27_6
        mov r15d, dword[rbx + 16]
buf2d_library_LBB27_6:
        mov al, byte[rbx + 24]
        lea rdi, [rbp - 88]
        and qword[rdi], 0
        mov ecx, dword[rbx + 8]
        mov dword[rdi + 8], ecx
        mov ecx, dword[rbp - 44]
        mov dword[rdi + 12], ecx
        mov dword[rdi + 16], r15d
        mov ecx, dword[rbx + 20]
        mov dword[rdi + 20], ecx
        mov byte[rdi + 24], al
        and dword[rdi + 25], 0
        and dword[rdi + 28], 0
        call buf2d_create
        test eax, eax
        je buf2d_library_LBB27_7
        cmp r14d, 2
        jae buf2d_library_LBB27_9
        lea rdi, [rbp - 88]
        xor esi, esi
        xor edx, edx
        mov rcx, rbx
        call buf2d_bit_blt
        jmp buf2d_library_LBB27_17
buf2d_library_LBB27_7:
        xor eax, eax
        jmp buf2d_library_LBB27_20
buf2d_library_LBB27_9:
        mov qword[rbp - 56], r14
        xor r13d, r13d
        mov ecx, dword[rbp - 44]
        test ecx, ecx
        mov eax, r15d
        mov r15d, 0
        cmovg r15d, ecx
        test eax, eax
        mov ecx, 0
        mov r12d, eax
        cmovg ecx, eax
        mov dword[rbp - 48], ecx
buf2d_library_LBB27_10:
        cmp r13d, dword[rbp - 48]
        je buf2d_library_LBB27_16
        xor r14d, r14d
buf2d_library_LBB27_12:
        cmp r15d, r14d
        je buf2d_library_LBB27_13
        mov eax, dword[rbx + 12]
        imul eax, r14d
        cdq
        idiv dword[rbp - 44]
        mov esi, eax
        mov eax, dword[rbx + 16]
        imul eax, r13d
        cdq
        idiv r12d
        mov rdi, rbx
        mov edx, eax
        call get
        lea rdi, [rbp - 88]
        mov esi, r14d
        mov edx, r13d
        mov ecx, eax
        call put
        inc r14d
        jmp buf2d_library_LBB27_12
buf2d_library_LBB27_13:
        inc r13d
        jmp buf2d_library_LBB27_10
buf2d_library_LBB27_16:
        test byte[rbp - 56], 1
        jne buf2d_library_LBB27_17
        lea r14, [rbp - 88]
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        mov rcx, r14
        call buf2d_bit_blt
        mov rdi, qword[r14]
        call release
        jmp buf2d_library_LBB27_19
buf2d_library_LBB27_17:
        mov rdi, rbx
        call buf2d_delete
        movups xmm0, dqword[rbp - 88]
        movups xmm1, dqword[rbp - 72]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
buf2d_library_LBB27_19:
        push 1
        pop rax
buf2d_library_LBB27_20:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_rotate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14d, esi
        mov rbx, rdi
        call valid
        test eax, eax
        je buf2d_library_LBB28_1
        mov r13d, 360
        mov eax, r14d
        cdq
        idiv r13d
        add r13d, edx
        test edx, edx
        cmovns r13d, edx
        xor ecx, ecx
        mov si, 90
        mov eax, r13d
        xor edx, edx
        div si
        test dx, dx
        jne buf2d_library_LBB28_18
        test r13d, r13d
        je buf2d_library_LBB28_17
        xor eax, eax
        xor ecx, ecx
        cmp r13d, 180
        sete al
        setne cl
        mov ecx, dword[rbx + 4*rcx + 12]
        mov eax, dword[rbx + 4*rax + 12]
        mov dl, byte[rbx + 24]
        lea rdi, [rbp - 88]
        and qword[rdi], 0
        mov esi, dword[rbx + 8]
        mov dword[rdi + 8], esi
        mov dword[rdi + 12], ecx
        mov dword[rdi + 16], eax
        mov eax, dword[rbx + 20]
        mov dword[rdi + 20], eax
        mov byte[rdi + 24], dl
        and dword[rdi + 25], 0
        and dword[rdi + 28], 0
        call buf2d_create
        test eax, eax
        je buf2d_library_LBB28_1
        xor eax, eax
        mov dword[rbp - 52], r13d
buf2d_library_LBB28_6:
        cmp eax, dword[rbx + 16]
        jge buf2d_library_LBB28_16
        mov dword[rbp - 48], eax
        not eax
        mov dword[rbp - 44], eax
        xor r14d, r14d
        push -1
        pop r12
buf2d_library_LBB28_8:
        mov r15d, dword[rbx + 12]
        cmp r14d, r15d
        jge buf2d_library_LBB28_9
        cmp r13d, 180
        mov edx, dword[rbp - 48]
        jne buf2d_library_LBB28_11
        add r15d, r12d
        mov r13d, dword[rbx + 16]
        add r13d, dword[rbp - 44]
        jmp buf2d_library_LBB28_15
buf2d_library_LBB28_11:
        cmp r13d, 90
        jne buf2d_library_LBB28_14
        mov r15d, dword[rbx + 16]
        add r15d, dword[rbp - 44]
        mov r13d, r14d
        jmp buf2d_library_LBB28_15
buf2d_library_LBB28_14:
        mov eax, r14d
        not eax
        mov r13d, r15d
        add r13d, eax
        mov r15d, edx
buf2d_library_LBB28_15:
        mov rdi, rbx
        mov esi, r14d
        call get
        lea rdi, [rbp - 88]
        mov esi, r15d
        mov edx, r13d
        mov ecx, eax
        call put
        inc r14d
        dec r12d
        mov r13d, dword[rbp - 52]
        jmp buf2d_library_LBB28_8
buf2d_library_LBB28_9:
        mov eax, dword[rbp - 48]
        inc eax
        jmp buf2d_library_LBB28_6
buf2d_library_LBB28_1:
        xor ecx, ecx
        jmp buf2d_library_LBB28_18
buf2d_library_LBB28_16:
        mov rdi, rbx
        call buf2d_delete
        movups xmm0, dqword[rbp - 88]
        movups xmm1, dqword[rbp - 72]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
buf2d_library_LBB28_17:
        push 1
        pop rcx
buf2d_library_LBB28_18:
        mov eax, ecx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_flip_h:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp flip
flip:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 48], esi
        mov rbx, rdi
        call valid
        test eax, eax
        je buf2d_library_LBB30_11
        xor esi, esi
buf2d_library_LBB30_2:
        mov ecx, dword[rbx + 16]
        mov eax, ecx
        cdq
        push 2
        pop rdi
        idiv edi
        cmp dword[rbp - 48], 0
        cmove eax, ecx
        cmp esi, eax
        jge buf2d_library_LBB30_11
        mov dword[rbp - 44], esi
        not esi
        mov dword[rbp - 52], esi
        xor r12d, r12d
buf2d_library_LBB30_4:
        mov r13d, dword[rbx + 12]
        cmp dword[rbp - 48], 0
        je buf2d_library_LBB30_5
        cmp r12d, r13d
        jge buf2d_library_LBB30_8
        mov r15d, dword[rbx + 16]
        add r15d, dword[rbp - 52]
        mov r13d, r12d
        mov r14d, dword[rbp - 44]
        jmp buf2d_library_LBB30_10
buf2d_library_LBB30_5:
        mov eax, r13d
        cdq
        push 2
        pop rcx
        idiv ecx
        cmp r12d, eax
        jge buf2d_library_LBB30_8
        mov eax, r12d
        not eax
        add r13d, eax
        mov r14d, dword[rbp - 44]
        mov r15d, r14d
buf2d_library_LBB30_10:
        mov rdi, rbx
        mov esi, r12d
        mov edx, r14d
        call get
        mov dword[rbp - 56], eax
        mov rdi, rbx
        mov esi, r13d
        mov edx, r15d
        call get
        mov rdi, rbx
        mov esi, r12d
        mov edx, r14d
        mov ecx, eax
        call put
        mov rdi, rbx
        mov esi, r13d
        mov edx, r15d
        mov ecx, dword[rbp - 56]
        call put
        inc r12d
        jmp buf2d_library_LBB30_4
buf2d_library_LBB30_8:
        mov esi, dword[rbp - 44]
        inc esi
        jmp buf2d_library_LBB30_2
buf2d_library_LBB30_11:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_flip_v:
        push rbp
        mov rbp, rsp
        push 1
        pop rsi
        pop rbp
        jmp flip
buf2d_img_hdiv2:
        push rbp
        mov rbp, rsp
        push 1
        pop rsi
        pop rbp
        jmp half
half:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, esi
        mov rbx, rdi
        call valid
        test eax, eax
        je buf2d_library_LBB33_1
        movzx r13d, byte[rbx + 24]
        shr r13d, 3
        mov eax, r13d
        test r12d, r12d
        je buf2d_library_LBB33_4
        mov eax, dword[rbx + 12]
        imul eax, r13d
buf2d_library_LBB33_4:
        mov r14, qword[rbx]
        mov edx, r12d
        xor edx, 1
        mov dword[rbp - 44], edx
        cdqe
        mov qword[rbp - 64], rax
        xor edi, edi
buf2d_library_LBB33_5:
        mov esi, dword[rbx + 16]
        mov eax, esi
        cdq
        push 2
        pop r8
        idiv r8d
        test r12d, r12d
        cmove eax, esi
        cmp edi, eax
        jge buf2d_library_LBB33_13
        mov qword[rbp - 56], rdi
        mov eax, edi
        mov ecx, r12d
        shl eax, cl
        mov dword[rbp - 48], eax
        xor r15d, r15d
buf2d_library_LBB33_7:
        mov esi, dword[rbx + 12]
        mov eax, esi
        cdq
        push 2
        pop rdi
        idiv edi
        test r12d, r12d
        cmovne eax, esi
        cmp r15d, eax
        jge buf2d_library_LBB33_8
        mov esi, r15d
        mov ecx, dword[rbp - 44]
        shl esi, cl
        mov rdi, rbx
        mov edx, dword[rbp - 48]
        call pixel
        mov rdx, rax
        add rdx, qword[rbp - 64]
        xor ecx, ecx
buf2d_library_LBB33_10:
        cmp r13, rcx
        je buf2d_library_LBB33_11
        mov sil, byte[rax + rcx]
        shr sil, 1
        mov dil, byte[rdx + rcx]
        shr dil, 1
        add dil, sil
        mov byte[r14 + rcx], dil
        inc rcx
        jmp buf2d_library_LBB33_10
buf2d_library_LBB33_11:
        inc r15d
        add r14, rcx
        jmp buf2d_library_LBB33_7
buf2d_library_LBB33_8:
        mov rdi, qword[rbp - 56]
        inc edi
        jmp buf2d_library_LBB33_5
buf2d_library_LBB33_13:
        xor eax, eax
        cmp r14, qword[rbx]
        setne al
        jmp buf2d_library_LBB33_14
buf2d_library_LBB33_1:
        xor eax, eax
buf2d_library_LBB33_14:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_img_wdiv2:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp half
buf2d_conv_24_to_8:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        call valid
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je buf2d_library_LBB35_5
        cmp byte[rbx + 24], 24
        jne buf2d_library_LBB35_5
        xor eax, eax
        cmp r14d, 3
        cmovae r14d, eax
buf2d_library_LBB35_3:
        movsxd rcx, dword[rbx + 12]
        movsxd rdx, dword[rbx + 16]
        imul rdx, rcx
        cmp rax, rdx
        jge buf2d_library_LBB35_4
        mov rcx, qword[rbx]
        mov dl, byte[rcx + r14]
        mov byte[rcx + rax], dl
        inc rax
        add r14, 3
        jmp buf2d_library_LBB35_3
buf2d_library_LBB35_4:
        mov byte[rbx + 24], 8
        push 1
        pop rax
buf2d_library_LBB35_5:
        pop rbx
        pop r14
        pop rbp
        ret
buf2d_conv_24_to_32:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov r14, rsi
        mov rbx, rdi
        call valid
        xor r15d, r15d
        test eax, eax
        je buf2d_library_LBB36_11
        cmp byte[rbx + 24], 24
        jne buf2d_library_LBB36_11
        mov rdi, r14
        call valid
        test eax, eax
        je buf2d_library_LBB36_11
        cmp byte[r14 + 24], 8
        jne buf2d_library_LBB36_11
        mov eax, dword[r14 + 12]
        cmp eax, dword[rbx + 12]
        jne buf2d_library_LBB36_11
        mov ecx, dword[r14 + 16]
        cmp ecx, dword[rbx + 16]
        jne buf2d_library_LBB36_11
        lea rdi, [rbp - 56]
        and qword[rdi], 0
        mov edx, dword[rbx + 8]
        mov dword[rdi + 8], edx
        mov dword[rdi + 12], eax
        mov dword[rdi + 16], ecx
        mov eax, dword[rbx + 20]
        mov dword[rdi + 20], eax
        mov byte[rdi + 24], 32
        and dword[rdi + 25], 0
        and dword[rdi + 28], 0
        call buf2d_create
        test eax, eax
        je buf2d_library_LBB36_7
        push 2
        pop rax
        mov rcx, qword[rbp - 56]
        xor edx, edx
buf2d_library_LBB36_9:
        movsxd rsi, dword[rbx + 12]
        movsxd rdi, dword[rbx + 16]
        imul rdi, rsi
        cmp rdx, rdi
        jge buf2d_library_LBB36_10
        mov rsi, qword[rbx]
        movzx edi, word[rsi + rax - 2]
        movzx esi, byte[rsi + rax]
        shl esi, 16
        or esi, edi
        mov rdi, qword[r14]
        movzx edi, byte[rdi + rdx]
        shl edi, 24
        or edi, esi
        mov dword[rcx + 4*rdx], edi
        inc rdx
        add rax, 3
        jmp buf2d_library_LBB36_9
buf2d_library_LBB36_10:
        mov rdi, rbx
        call buf2d_delete
        movups xmm0, dqword[rbp - 56]
        movups xmm1, dqword[rbp - 40]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        push 1
        pop r15
        jmp buf2d_library_LBB36_11
buf2d_library_LBB36_7:
        xor r15d, r15d
buf2d_library_LBB36_11:
        mov eax, r15d
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
buf2d_crop_color:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14d, edx
        mov dword[rbp - 68], esi
        mov rbx, rdi
        call valid
        test eax, eax
        je buf2d_library_LBB37_1
        mov dword[rbp - 60], r14d
        mov r15d, dword[rbx + 12]
        mov qword[rbp - 80], rbx
        mov ebx, dword[rbx + 16]
        xor r12d, r12d
        test r15d, r15d
        mov eax, 0
        cmovg eax, r15d
        mov dword[rbp - 72], eax
        test ebx, ebx
        mov eax, 0
        cmovg eax, ebx
        mov dword[rbp - 64], eax
        push -1
        pop rax
        mov dword[rbp - 56], r15d
        mov dword[rbp - 52], ebx
        mov dword[rbp - 48], eax
        mov dword[rbp - 44], eax
        mov r14, qword[rbp - 80]
buf2d_library_LBB37_4:
        cmp r12d, dword[rbp - 64]
        je buf2d_library_LBB37_8
        xor r13d, r13d
buf2d_library_LBB37_6:
        cmp dword[rbp - 72], r13d
        je buf2d_library_LBB37_7
        mov rdi, r14
        mov esi, r13d
        mov edx, r12d
        call get
        mov cl, byte[r14 + 24]
        xor edx, edx
        cmp cl, 24
        setne dl
        neg edx
        or edx, 16777215
        cmp cl, 8
        mov ecx, 255
        cmove edx, ecx
        and edx, dword[rbp - 68]
        cmp eax, edx
        je buf2d_library_LBB37_13
        cmp r15d, r13d
        cmovge r15d, r13d
        cmp ebx, r12d
        cmovge ebx, r12d
        mov eax, dword[rbp - 48]
        cmp eax, r13d
        cmovle eax, r13d
        mov dword[rbp - 48], eax
        mov eax, dword[rbp - 44]
        cmp eax, r12d
        cmovle eax, r12d
        mov dword[rbp - 44], eax
buf2d_library_LBB37_13:
        inc r13d
        jmp buf2d_library_LBB37_6
buf2d_library_LBB37_7:
        inc r12d
        jmp buf2d_library_LBB37_4
buf2d_library_LBB37_8:
        mov edx, dword[rbp - 48]
        test edx, edx
        js buf2d_library_LBB37_1
        mov eax, dword[rbp - 60]
        mov r13d, eax
        and r13d, 1
        neg r13d
        and r13d, ebx
        mov r12d, eax
        shl r12d, 30
        sar r12d, 31
        and r12d, r15d
        mov ecx, dword[rbp - 52]
        dec ecx
        test al, 4
        mov esi, dword[rbp - 44]
        cmove esi, ecx
        mov ecx, dword[rbp - 56]
        dec ecx
        test al, 8
        cmove edx, ecx
        sub edx, r12d
        inc edx
        mov rbx, qword[rbp - 80]
        mov al, byte[rbx + 24]
        lea rdi, [rbp - 112]
        and qword[rdi], 0
        sub esi, r13d
        inc esi
        mov ecx, dword[rbx + 8]
        mov dword[rdi + 8], ecx
        mov dword[rdi + 12], edx
        mov dword[rdi + 16], esi
        mov ecx, dword[rbx + 20]
        mov dword[rdi + 20], ecx
        mov byte[rdi + 24], al
        and dword[rdi + 25], 0
        and dword[rdi + 28], 0
        call buf2d_create
        test eax, eax
        je buf2d_library_LBB37_1
        neg r13d
        neg r12d
        lea r14, [rbp - 112]
        mov rdi, r14
        mov esi, r12d
        mov edx, r13d
        mov rcx, rbx
        call buf2d_bit_blt
        mov rdi, rbx
        call buf2d_delete
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        push 1
        pop rax
        jmp buf2d_library_LBB37_2
buf2d_library_LBB37_1:
        xor eax, eax
buf2d_library_LBB37_2:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_offset_h:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12, rdi
        call valid
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je buf2d_library_LBB38_8
        test r14d, r14d
        js buf2d_library_LBB38_8
        mov ecx, -65537
        lea edx, [rbx + rcx]
        cmp edx, -65536
        jb buf2d_library_LBB38_8
        lea edx, [r15 + rcx]
        cmp edx, -131073
        jb buf2d_library_LBB38_8
        add ecx, r14d
        cmp ecx, -131073
        jb buf2d_library_LBB38_8
        add r15d, r14d
        js buf2d_library_LBB38_8
        lea ecx, [rbx + r14]
        mov edx, dword[r12 + 16]
        cmp ecx, edx
        setg cl
        lea esi, [r15 + rbx]
        cmp esi, edx
        setg dl
        or dl, cl
        jne buf2d_library_LBB38_8
        movsxd rax, dword[r12 + 12]
        movzx ecx, byte[r12 + 24]
        shr ecx, 3
        imul rcx, rax
        mov rax, qword[r12]
        mov edi, r15d
        imul rdi, rcx
        add rdi, rax
        mov esi, r14d
        imul rsi, rcx
        add rsi, rax
        mov edx, ebx
        imul rdx, rcx
        call memmove
        push 1
        pop rax
buf2d_library_LBB38_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
buf2d_flood_fill:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, r9d
        mov ebx, r8d
        mov dword[rbp - 56], ecx
        mov dword[rbp - 48], edx
        mov r13d, esi
        mov r15, rdi
        call valid
        xor r14d, r14d
        test eax, eax
        je buf2d_library_LBB39_15
        mov esi, r12d
        movsxd r12, dword[r15 + 12]
        cmp r13d, r12d
        jae buf2d_library_LBB39_15
        mov r8d, ebx
        movsxd rbx, dword[r15 + 16]
        mov edx, dword[rbp - 48]
        cmp edx, ebx
        jae buf2d_library_LBB39_15
        mov al, byte[r15 + 24]
        xor ecx, ecx
        cmp al, 24
        setne cl
        neg ecx
        or ecx, 16777215
        cmp al, 8
        mov r9d, 255
        cmovne r9d, ecx
        and r8d, r9d
        and r9d, esi
        mov rdi, r15
        mov esi, r13d
        mov ecx, dword[rbp - 56]
        mov dword[rbp - 52], r8d
        mov dword[rbp - 68], r9d
        call paintable
        test eax, eax
        je buf2d_library_LBB39_14
        imul r12, rbx
        shl r12, 2
        mov rdi, r12
        call alloc
        test rax, rax
        je buf2d_library_LBB39_15
        mov ecx, dword[r15 + 12]
        mov edx, dword[rbp - 48]
        imul ecx, edx
        add ecx, r13d
        mov qword[rbp - 64], rax
        mov dword[rax], ecx
        mov rdi, r15
        mov esi, r13d
        mov ecx, dword[rbp - 52]
        call put
        push 1
        pop rcx
buf2d_library_LBB39_6:
        test ecx, ecx
        je buf2d_library_LBB39_13
        dec ecx
        mov rax, qword[rbp - 64]
        mov qword[rbp - 48], rcx
        mov eax, dword[rax + 4*rcx]
        xor edx, edx
        div dword[r15 + 12]
        mov dword[rbp - 76], eax
        mov dword[rbp - 72], edx
        push 2
        pop rax
buf2d_library_LBB39_8:
        cmp eax, -2
        je buf2d_library_LBB39_9
        xor r12d, r12d
        cmp eax, 2
        sete r12b
        add r12d, dword[rbp - 72]
        xor ecx, ecx
        mov r14d, eax
        sub r14d, 1
        sete cl
        mov r13d, dword[rbp - 76]
        adc r13d, 0
        sub r12d, ecx
        xor ecx, ecx
        cmp eax, -1
        sete cl
        sub r13d, ecx
        mov rdi, r15
        mov esi, r12d
        mov edx, r13d
        mov ecx, dword[rbp - 56]
        mov rbx, r15
        mov r15d, dword[rbp - 52]
        mov r8d, r15d
        mov r9d, dword[rbp - 68]
        call paintable
        test eax, eax
        je buf2d_library_LBB39_12
        mov rdi, rbx
        mov esi, r12d
        mov edx, r13d
        mov ecx, r15d
        call put
        imul r13d, dword[rbx + 12]
        add r13d, r12d
        mov rcx, qword[rbp - 48]
        mov eax, ecx
        inc ecx
        mov qword[rbp - 48], rcx
        mov rcx, qword[rbp - 64]
        mov dword[rcx + 4*rax], r13d
buf2d_library_LBB39_12:
        mov r15, rbx
        mov eax, r14d
        jmp buf2d_library_LBB39_8
buf2d_library_LBB39_9:
        mov rcx, qword[rbp - 48]
        jmp buf2d_library_LBB39_6
buf2d_library_LBB39_13:
        mov rdi, qword[rbp - 64]
        call release
buf2d_library_LBB39_14:
        push 1
        pop r14
buf2d_library_LBB39_15:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
paintable:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor ebx, ebx
        cmp esi, dword[rdi + 12]
        jae buf2d_library_LBB40_4
        cmp edx, dword[rdi + 16]
        jae buf2d_library_LBB40_4
        mov r14d, r9d
        mov r12d, r8d
        mov r15d, ecx
        call get
        cmp eax, r12d
        je buf2d_library_LBB40_4
        test r15d, r15d
        sete cl
        cmp eax, r14d
        sete al
        xor al, cl
        movzx ebx, al
buf2d_library_LBB40_4:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
buf2d_convert_text_matrix:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdi
        call valid
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je buf2d_library_LBB41_13
        cmp byte[rbx + 24], 8
        jne buf2d_library_LBB41_13
        mov r13d, dword[rbx + 12]
        test r13b, 15
        jne buf2d_library_LBB41_13
        mov r12d, dword[rbx + 16]
        test r12b, 15
        jne buf2d_library_LBB41_13
        sar r13d, 4
        lea rdi, [rbp - 128]
        and qword[rdi], 0
        mov eax, r12d
        shl eax, 4
        mov ecx, dword[rbx + 8]
        mov dword[rdi + 8], ecx
        mov dword[rdi + 12], r13d
        mov dword[rdi + 16], eax
        mov eax, dword[rbx + 20]
        mov dword[rdi + 20], eax
        mov byte[rdi + 24], 8
        and dword[rdi + 25], 0
        and dword[rdi + 28], 0
        call buf2d_create
        test eax, eax
        je buf2d_library_LBB41_5
        mov qword[rbp - 56], rbx
        sar r12d, 4
        mov rcx, qword[rbp - 128]
        movsxd rax, dword[rbp - 116]
        movzx edx, byte[rbp - 104]
        shr edx, 3
        xor esi, esi
        test r12d, r12d
        mov edi, 0
        cmovg edi, r12d
        mov qword[rbp - 72], rdi
        movsxd rdi, r13d
        mov qword[rbp - 96], rdi
        movsxd rdi, r12d
        imul rdx, rax
        mov r14, rdx
        imul rdi, rdx
        mov qword[rbp - 64], rdi
        mov dword[rbp - 48], r13d
        mov dword[rbp - 44], r12d
buf2d_library_LBB41_7:
        cmp rsi, 256
        je buf2d_library_LBB41_12
        mov r15d, esi
        shr r15d, 4
        imul r15d, r12d
        mov qword[rbp - 80], rsi
        mov r12d, esi
        and r12d, 15
        imul r12d, r13d
        mov qword[rbp - 88], rcx
        mov r13, rcx
        mov rbx, qword[rbp - 72]
buf2d_library_LBB41_9:
        sub rbx, 1
        jb buf2d_library_LBB41_10
        mov rdi, qword[rbp - 56]
        mov esi, r12d
        mov edx, r15d
        call pixel
        mov rdi, r13
        mov rsi, rax
        mov rdx, qword[rbp - 96]
        call memcpy
        inc r15d
        add r13, r14
        jmp buf2d_library_LBB41_9
buf2d_library_LBB41_10:
        mov rsi, qword[rbp - 80]
        inc rsi
        mov rcx, qword[rbp - 88]
        add rcx, qword[rbp - 64]
        mov r13d, dword[rbp - 48]
        mov r12d, dword[rbp - 44]
        jmp buf2d_library_LBB41_7
buf2d_library_LBB41_12:
        mov rbx, qword[rbp - 56]
        mov rdi, rbx
        call buf2d_delete
        movups xmm0, dqword[rbp - 128]
        movups xmm1, dqword[rbp - 112]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        push 1
        pop rax
        jmp buf2d_library_LBB41_13
buf2d_library_LBB41_5:
        xor eax, eax
buf2d_library_LBB41_13:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pixel:
        push rbp
        mov rbp, rsp
        movsxd rax, edx
        movsxd rcx, dword[rdi + 12]
        imul rcx, rax
        movsxd rdx, esi
        add rdx, rcx
        movzx eax, byte[rdi + 24]
        shr eax, 3
        imul rax, rdx
        add rax, qword[rdi]
        pop rbp
        ret
buf2d_draw_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15d, r9d
        mov r14d, r8d
        mov dword[rbp - 44], ecx
        mov r12, rdx
        mov r13, rsi
        mov rbx, rdi
        call valid
        test eax, eax
        je buf2d_library_LBB43_18
        mov rdi, r13
        call valid
        test eax, eax
        je buf2d_library_LBB43_18
        cmp byte[r13 + 24], 8
        jne buf2d_library_LBB43_18
        lea eax, [r14 - 65537]
        cmp eax, -131073
        jb buf2d_library_LBB43_18
        test r12, r12
        je buf2d_library_LBB43_18
        movzx eax, byte[r13 + 16]
        test eax, eax
        jne buf2d_library_LBB43_18
        mov dword[rbp - 56], r15d
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        lea rcx, [rbp - 96]
        movaps dqword[rcx + 16], xmm1
        movaps dqword[rcx], xmm0
        mov eax, dword[rcx + 16]
        mov esi, 256
        cdq
        idiv esi
        mov dword[rcx + 16], eax
        mov r8d, dword[rcx + 12]
        mov edx, dword[rbp - 44]
buf2d_library_LBB43_7:
        mov r15d, edx
buf2d_library_LBB43_8:
        lea edi, [r15 - 65537]
buf2d_library_LBB43_9:
        inc r12
        movzx esi, byte[r12 - 1]
        test esi, esi
        je buf2d_library_LBB43_18
        cmp r14d, dword[rbx + 16]
        jge buf2d_library_LBB43_18
        cmp esi, 10
        je buf2d_library_LBB43_14
        cmp esi, 13
        je buf2d_library_LBB43_13
        cmp edi, -131074
        jbe buf2d_library_LBB43_9
        cmp r15d, dword[rbx + 12]
        jge buf2d_library_LBB43_9
        imul esi, eax
        movsxd rdi, esi
        movsxd rsi, dword[r13 + 12]
        movzx edx, byte[r13 + 24]
        shr edx, 3
        imul rdx, rsi
        imul rdx, rdi
        add rdx, qword[r13]
        mov qword[rbp - 96], rdx
        mov dword[rbp - 52], eax
        mov rdi, rbx
        mov esi, r15d
        mov edx, r14d
        mov dword[rbp - 48], r8d
        mov r8d, dword[rbp - 56]
        call buf2d_bit_blt_alpha
        mov r8d, dword[rbp - 48]
        mov eax, dword[rbp - 52]
        lea rcx, [rbp - 96]
        mov edx, dword[rbp - 44]
        add r15d, r8d
        jmp buf2d_library_LBB43_8
buf2d_library_LBB43_13:
        lea rsi, [r12 + 1]
        cmp byte[r12], 10
        cmove r12, rsi
buf2d_library_LBB43_14:
        add r14d, eax
        jmp buf2d_library_LBB43_7
buf2d_library_LBB43_18:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_filter_dither:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 80], esi
        mov r14, rdi
        call valid
        mov dword[rbp - 68], 0
        test eax, eax
        je buf2d_library_LBB44_27
        cmp byte[r14 + 24], 24
        jne buf2d_library_LBB44_27
        xor edx, edx
        push 1
        pop rax
        mov dword[rbp - 68], eax
buf2d_library_LBB44_3:
        cmp edx, dword[r14 + 16]
        jge buf2d_library_LBB44_27
        lea eax, [rdx + 1]
        mov dword[rbp - 48], eax
        lea eax, [rdx + 2]
        mov dword[rbp - 76], eax
        xor r15d, r15d
        mov qword[rbp - 64], rdx
buf2d_library_LBB44_5:
        cmp r15d, dword[r14 + 12]
        jge buf2d_library_LBB44_6
        lea eax, [r15 + 1]
        mov dword[rbp - 44], eax
        lea eax, [r15 - 1]
        mov dword[rbp - 52], eax
        lea eax, [r15 + 2]
        mov dword[rbp - 72], eax
        xor ebx, ebx
buf2d_library_LBB44_8:
        cmp rbx, 3
        je buf2d_library_LBB44_9
        mov rdi, r14
        mov esi, r15d
        call pixel
        movzx r12d, byte[rax + rbx]
        test r12b, r12b
        mov ecx, 0
        mov edx, 255
        cmovs ecx, edx
        mov byte[rax + rbx], cl
        sub r12d, ecx
        je buf2d_library_LBB44_23
        mov eax, dword[rbp - 80]
        cmp eax, 3
        je buf2d_library_LBB44_20
        cmp eax, 1
        je buf2d_library_LBB44_16
        cmp eax, 2
        je buf2d_library_LBB44_17
        test eax, eax
        jne buf2d_library_LBB44_24
        mov r8d, r12d
        sar r8d, 1
        mov rdi, r14
        mov esi, dword[rbp - 44]
        mov rdx, qword[rbp - 64]
        mov ecx, ebx
        call diffuse
        sar r12d, 2
        jmp buf2d_library_LBB44_21
buf2d_library_LBB44_16:
        imul r8d, r12d, 7
        sar r8d, 4
        mov rdi, r14
        mov esi, dword[rbp - 44]
        mov rdx, qword[rbp - 64]
        mov ecx, ebx
        call diffuse
        lea r8d, [r12 + 2*r12]
        sar r8d, 4
        mov rdi, r14
        mov esi, dword[rbp - 52]
        mov r13d, dword[rbp - 48]
        mov edx, r13d
        mov ecx, ebx
        call diffuse
        lea r8d, [r12 + 4*r12]
        sar r8d, 4
        mov rdi, r14
        mov esi, r15d
        mov edx, r13d
        mov ecx, ebx
        call diffuse
        sar r12d, 4
        mov rdi, r14
        mov esi, dword[rbp - 44]
        jmp buf2d_library_LBB44_22
buf2d_library_LBB44_17:
        mov r8d, r12d
        sar r8d, 2
        mov rdi, r14
        mov esi, dword[rbp - 44]
        mov r13, qword[rbp - 64]
        mov edx, r13d
        mov ecx, ebx
        call diffuse
        mov r8d, r12d
        sar r8d, 3
        mov rdi, r14
        mov esi, dword[rbp - 72]
        mov edx, r13d
        mov ecx, ebx
        call diffuse
        push -2
        pop rax
        mov r13d, eax
buf2d_library_LBB44_18:
        cmp r13d, 3
        je buf2d_library_LBB44_23
        lea esi, [r15 + r13]
        mov ecx, r13d
        neg ecx
        cmovs ecx, r13d
        add cl, 2
        mov r8d, r12d
        sar r8d, cl
        mov rdi, r14
        mov edx, dword[rbp - 48]
        mov ecx, ebx
        call diffuse
        inc r13d
        jmp buf2d_library_LBB44_18
buf2d_library_LBB44_20:
        sar r12d, 2
        mov rdi, r14
        mov esi, dword[rbp - 44]
        mov rdx, qword[rbp - 64]
        mov ecx, ebx
        mov r8d, r12d
        call diffuse
buf2d_library_LBB44_21:
        mov rdi, r14
        mov esi, dword[rbp - 52]
        mov r13d, dword[rbp - 48]
        mov edx, r13d
        mov ecx, ebx
        mov r8d, r12d
        call diffuse
        mov rdi, r14
        mov esi, r15d
buf2d_library_LBB44_22:
        mov edx, r13d
        mov ecx, ebx
        mov r8d, r12d
        call diffuse
buf2d_library_LBB44_23:
        inc rbx
        mov rdx, qword[rbp - 64]
        jmp buf2d_library_LBB44_8
buf2d_library_LBB44_24:
        sar r12d, 3
        mov rdi, r14
        mov esi, dword[rbp - 44]
        mov r13, qword[rbp - 64]
        mov edx, r13d
        mov ecx, ebx
        mov r8d, r12d
        call diffuse
        mov rdi, r14
        mov esi, dword[rbp - 72]
        mov edx, r13d
        mov ecx, ebx
        mov r8d, r12d
        call diffuse
        mov rdi, r14
        mov esi, r15d
        mov edx, dword[rbp - 76]
        mov ecx, ebx
        mov r8d, r12d
        call diffuse
        push -1
        pop rax
        mov r13d, eax
buf2d_library_LBB44_25:
        cmp r13d, 2
        je buf2d_library_LBB44_23
        lea esi, [r15 + r13]
        mov rdi, r14
        mov edx, dword[rbp - 48]
        mov ecx, ebx
        mov r8d, r12d
        call diffuse
        inc r13d
        jmp buf2d_library_LBB44_25
buf2d_library_LBB44_9:
        mov eax, dword[rbp - 44]
        mov r15d, eax
        jmp buf2d_library_LBB44_5
buf2d_library_LBB44_6:
        mov eax, dword[rbp - 48]
        mov edx, eax
        jmp buf2d_library_LBB44_3
buf2d_library_LBB44_27:
        mov eax, dword[rbp - 68]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
diffuse:
        cmp esi, dword[rdi + 12]
        jae buf2d_library_LBB45_3
        cmp edx, dword[rdi + 16]
        jae buf2d_library_LBB45_3
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, r8d
        mov r14d, ecx
        call pixel
        movsxd rcx, r14d
        movzx edx, byte[rax + rcx]
        add ebx, edx
        xor edx, edx
        test ebx, ebx
        cmovg edx, ebx
        mov esi, 255
        cmp edx, esi
        cmovge edx, esi
        mov byte[rax + rcx], dl
        pop rbx
        pop r14
        pop rbp
buf2d_library_LBB45_3:
        ret
buf2d_vox_obj_get_img_w_3g:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        call vox_dimensions
        test eax, eax
        je buf2d_library_LBB46_1
        movzx eax, byte[r14]
        mov ecx, ebx
        shl eax, cl
        jmp buf2d_library_LBB46_3
buf2d_library_LBB46_1:
        xor eax, eax
buf2d_library_LBB46_3:
        pop rbx
        pop r14
        pop rbp
        ret
vox_dimensions:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test rdi, rdi
        je buf2d_library_LBB47_6
        cmp byte[rdi], 0
        je buf2d_library_LBB47_6
        mov cl, byte[rdi + 1]
        test cl, cl
        je buf2d_library_LBB47_6
        cmp byte[rdi + 2], cl
        ja buf2d_library_LBB47_6
        cmp byte[rdi + 3], 11
        ja buf2d_library_LBB47_6
        xor eax, eax
        cmp esi, 12
        setb al
buf2d_library_LBB47_6:
        pop rbp
        ret
buf2d_vox_obj_get_img_h_3g:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        call vox_dimensions
        test eax, eax
        je buf2d_library_LBB48_1
        movzx eax, byte[r14 + 1]
        mov ecx, ebx
        shl eax, cl
        jmp buf2d_library_LBB48_3
buf2d_library_LBB48_1:
        xor eax, eax
buf2d_library_LBB48_3:
        pop rbx
        pop r14
        pop rbp
        ret
buf2d_vox_brush_delete:
        test rdi, rdi
        je buf2d_library_LBB49_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        lea r14, [rdi + 40]
        push 1
        pop r15
buf2d_library_LBB49_2:
        movzx eax, byte[rbx + 3]
        cmp r15, rax
        ja buf2d_library_LBB49_4
        cmp r15, 12
        jae buf2d_library_LBB49_4
        mov rdi, r14
        call buf2d_delete
        inc r15
        add r14, 32
        jmp buf2d_library_LBB49_2
buf2d_library_LBB49_4:
        and qword[rbx + 8], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
buf2d_library_LBB49_5:
        ret
buf2d_vox_brush_create:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rsi
        xor r14d, r14d
        mov qword[rbp - 56], rdi
        xor esi, esi
        call vox_dimensions
        test rbx, rbx
        je buf2d_library_LBB50_22
        test eax, eax
        je buf2d_library_LBB50_22
        mov rdi, qword[rbp - 56]
        cmp qword[rdi + 8], 0
        jne buf2d_library_LBB50_22
        movzx eax, byte[rdi]
        mov cl, byte[rdi + 3]
        mov edx, eax
        shl edx, cl
        cmp edx, 4096
        jg buf2d_library_LBB50_22
        movzx edx, byte[rdi + 1]
        mov esi, edx
        shl esi, cl
        cmp esi, 4096
        jg buf2d_library_LBB50_22
        lea r15, [rdi + 8]
        mov qword[rdi + 8], rbx
        and dword[rdi + 16], 0
        mov dword[rdi + 20], eax
        mov dword[rdi + 24], edx
        and dword[rdi + 28], 0
        mov byte[rdi + 32], 32
        and dword[rdi + 33], 0
        and dword[rdi + 36], 0
        push 1
        pop rdx
        mov qword[rbp - 96], r15
buf2d_library_LBB50_6:
        movzx eax, cl
        cmp rdx, rax
        ja buf2d_library_LBB50_7
        mov r14, rdx
        shl r14, 5
        and qword[r15 + r14], 0
        and dword[r15 + r14 + 8], 0
        movq xmm0, qword[r15 + r14 - 20]
        paddd xmm0, xmm0
        movq qword[r15 + r14 + 12], xmm0
        and dword[r15 + r14 + 20], 0
        mov byte[r15 + r14 + 24], 32
        and dword[r15 + r14 + 25], 0
        mov r12, rdx
        lea rbx, [r15 + r14]
        and dword[r15 + r14 + 28], 0
        mov rdi, rbx
        call buf2d_create
        test eax, eax
        je buf2d_library_LBB50_21
        lea rax, [r15 + r14]
        add rax, -32
        mov qword[rbp - 120], rax
        mov qword[rbp - 88], r12
        lea ecx, [r12 - 1]
        push 1
        pop rax
        shl eax, cl
        mov dword[rbp - 60], eax
        xor esi, esi
buf2d_library_LBB50_10:
        mov rdi, qword[rbp - 56]
        cmp esi, 8
        je buf2d_library_LBB50_20
        mov dword[rbp - 64], esi
        mov edx, dword[rbp - 60]
        lea rcx, [rbp - 80]
        lea r8, [rbp - 76]
        lea r9, [rbp - 72]
        call vox_offset
        mov eax, dword[rbp - 72]
        mov dword[rbp - 68], eax
        mov eax, dword[rbp - 80]
        mov qword[rbp - 112], rax
        xor edx, edx
        mov eax, dword[rbp - 76]
        mov qword[rbp - 104], rax
buf2d_library_LBB50_12:
        cmp edx, dword[rbx - 16]
        jge buf2d_library_LBB50_23
        mov rax, qword[rbp - 104]
        add eax, edx
        mov dword[rbp - 44], eax
        xor r13d, r13d
buf2d_library_LBB50_14:
        cmp r13d, dword[rbx - 20]
        jge buf2d_library_LBB50_15
        mov rdi, qword[rbp - 120]
        mov esi, r13d
        mov r12, rdx
        call get
        test eax, eax
        je buf2d_library_LBB50_19
        mov r15d, eax
        add r15d, dword[rbp - 68]
        mov rax, qword[rbp - 112]
        lea r14d, [rax + r13]
        mov rdi, rbx
        mov esi, r14d
        mov edx, dword[rbp - 44]
        call get
        cmp r15d, eax
        jbe buf2d_library_LBB50_19
        mov rdi, rbx
        mov esi, r14d
        mov edx, dword[rbp - 44]
        mov ecx, r15d
        call put
buf2d_library_LBB50_19:
        inc r13d
        mov rdx, r12
        jmp buf2d_library_LBB50_14
buf2d_library_LBB50_15:
        inc edx
        mov r15, qword[rbp - 96]
        jmp buf2d_library_LBB50_12
buf2d_library_LBB50_23:
        mov esi, dword[rbp - 64]
        inc esi
        jmp buf2d_library_LBB50_10
buf2d_library_LBB50_20:
        mov rdx, qword[rbp - 88]
        inc rdx
        mov cl, byte[rdi + 3]
        jmp buf2d_library_LBB50_6
buf2d_library_LBB50_7:
        push 1
        pop r14
        jmp buf2d_library_LBB50_22
buf2d_library_LBB50_21:
        mov rdi, qword[rbp - 56]
        call buf2d_vox_brush_delete
        xor r14d, r14d
buf2d_library_LBB50_22:
        mov eax, r14d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vox_offset:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, esi
        and eax, 1
        mov r14d, esi
        shr r14d, 1
        and r14d, 1
        sar esi, 2
        movzx r11d, byte[rdi]
        mov r15d, r11d
        shr r15d, 1
        movzx r10d, byte[rdi + 2]
        mov ebx, r10d
        shr ebx, 1
        lea r12d, [r14 + rax]
        imul r12d, edx
        imul r12d, r15d
        mov dword[rcx], r12d
        movzx ecx, byte[rdi + 1]
        sub ecx, r10d
        push 1
        pop rdi
        sub edi, esi
        imul edi, ecx
        sub eax, r14d
        inc eax
        imul ebx, eax
        add ebx, edi
        imul ebx, edx
        cmp r10d, 2
        mov dword[r8], ebx
        cmovb r10d, r11d
        shr r10b, 1
        movzx ecx, r10b
        imul eax, edx
        imul eax, ecx
        mov dword[r9], eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
buf2d_vox_obj_draw_1g:
        test rsi, rsi
        je buf2d_library_LBB52_2
        push rbp
        mov rbp, rsp
        sub rsp, 112
        mov qword[rbp - 48], rdi
        mov qword[rbp - 40], rsi
        and qword[rbp - 32], 0
        mov dword[rbp - 24], ecx
        mov dword[rbp - 20], r8d
        and dword[rbp - 16], 0
        mov dword[rbp - 12], r9d
        and qword[rbp - 8], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups xmm2, dqword[rbp - 16]
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        and dword[rsp + 48], 0
        mov rdi, rdx
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call vox_render
        add rsp, 112
        pop rbp
        ret
buf2d_library_LBB52_2:
        xor eax, eax
        ret
vox_render:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14d, r9d
        mov qword[rbp - 112], r8
        mov ebx, ecx
        mov dword[rbp - 76], edx
        mov dword[rbp - 80], esi
        mov r12, rdi
        mov r13, qword[rbp + 16]
        mov rdi, r13
        call valid
        xor r15d, r15d
        test eax, eax
        je buf2d_library_LBB53_52
        cmp byte[r13 + 24], 24
        jne buf2d_library_LBB53_52
        mov rcx, qword[rbp - 112]
        cmp ecx, 11
        ja buf2d_library_LBB53_52
        lea rdx, [rbp + 16]
        mov eax, -65537
        mov esi, dword[rdx + 32]
        add esi, eax
        cmp esi, -131073
        jb buf2d_library_LBB53_52
        mov esi, dword[rdx + 24]
        mov qword[rbp - 104], rsi
        add esi, eax
        cmp esi, -131073
        jb buf2d_library_LBB53_52
        mov esi, dword[rdx + 28]
        mov qword[rbp - 128], rsi
        add eax, esi
        cmp eax, -131073
        jb buf2d_library_LBB53_52
        mov edi, dword[rdx + 36]
        cmp edi, 11
        ja buf2d_library_LBB53_52
        mov dword[rbp - 72], ebx
        push 1
        pop rbx
        shl ebx, cl
        test r12, r12
        je buf2d_library_LBB53_52
        cmp dword[rbp - 72], ebx
        jae buf2d_library_LBB53_52
        cmp dword[rbp - 80], ebx
        jae buf2d_library_LBB53_52
        cmp dword[rbp - 76], ebx
        jae buf2d_library_LBB53_52
        mov rax, qword[r12]
        test rax, rax
        je buf2d_library_LBB53_52
        mov r8d, dword[r12 + 8]
        lea ecx, [r8 - 16]
        cmp ecx, 2097149
        setae cl
        test r8b, 3
        setne dl
        or dl, cl
        jne buf2d_library_LBB53_52
        cmp byte[rax], 11
        ja buf2d_library_LBB53_52
        xor ecx, ecx
        xor edx, edx
buf2d_library_LBB53_15:
        cmp rcx, 8
        je buf2d_library_LBB53_19
        movzx esi, byte[rax + rcx + 4]
        cmp esi, 7
        ja buf2d_library_LBB53_17
        bts edx, esi
        inc rcx
        jmp buf2d_library_LBB53_15
buf2d_library_LBB53_19:
        cmp edx, 255
        jne buf2d_library_LBB53_17
        mov qword[rbp - 96], rdi
        push 12
        pop rsi
        xor r15d, r15d
        mov rdi, r12
        xor edx, edx
        mov qword[rbp - 56], r8
        call vox_next
        cmp eax, dword[rbp - 56]
        jne buf2d_library_LBB53_52
        push 1
        pop rax
        mov rdi, qword[rbp - 96]
        mov ecx, edi
        shl eax, cl
        lea rcx, [rbp + 16]
        mov rsi, qword[rcx + 8]
        test rsi, rsi
        mov qword[rbp - 120], r12
        je buf2d_library_LBB53_41
        mov rdi, r13
        call vox_buffers
        test eax, eax
        je buf2d_library_LBB53_52
        lea rax, [rbp + 16]
        mov rax, qword[rax + 16]
        test rax, rax
        je buf2d_library_LBB53_24
        mov qword[rbp - 48], rax
        mov rdi, qword[rbp - 48]
        mov r12, qword[rbp - 96]
        mov esi, r12d
        call vox_dimensions
        mov rcx, qword[rbp - 48]
        test eax, eax
        je buf2d_library_LBB53_52
        movzx eax, byte[rcx + 3]
        cmp r12d, eax
        cmovl eax, r12d
        inc eax
        mov qword[rbp - 64], rax
        lea r12, [rcx + 20]
        xor ecx, ecx
buf2d_library_LBB53_34:
        mov qword[rbp - 56], rcx
        cmp qword[rbp - 64], rcx
        je buf2d_library_LBB53_39
        lea rdi, [r12 - 12]
        call valid
        xor r15d, r15d
        test eax, eax
        je buf2d_library_LBB53_52
        cmp byte[r12 + 12], 32
        mov rdx, qword[rbp - 48]
        jne buf2d_library_LBB53_52
        movzx eax, byte[rdx]
        mov rcx, qword[rbp - 56]
        shl eax, cl
        cmp dword[r12], eax
        jne buf2d_library_LBB53_52
        movzx eax, byte[rdx + 1]
        shl eax, cl
        inc rcx
        cmp dword[r12 + 4], eax
        lea r12, [r12 + 32]
        je buf2d_library_LBB53_34
        jmp buf2d_library_LBB53_52
buf2d_library_LBB53_17:
        xor r15d, r15d
buf2d_library_LBB53_52:
        mov eax, r15d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_library_LBB53_41:
        mov qword[rbp - 64], rax
        mov r8d, dword[rcx + 40]
        test r8d, r8d
        setle al
        mov rsi, rcx
        mov edx, 32768
        mov ecx, edi
        shr edx, cl
        mov dword[rbp - 56], r8d
        cmp r8d, edx
        setg cl
        or cl, al
        jne buf2d_library_LBB53_52
        mov r10d, dword[rsi + 44]
        cmp r10d, dword[rbp - 64]
        jae buf2d_library_LBB53_52
        mov eax, dword[rbp - 56]
        mov ebx, eax
        mov ecx, edi
        shl ebx, cl
        mov rdi, r13
        mov r15, qword[rbp - 104]
        mov esi, r15d
        mov r12, qword[rbp - 128]
        mov edx, r12d
        mov ecx, ebx
        mov r8d, ebx
        mov r9, r14
        mov qword[rbp - 88], r14
        mov dword[rbp - 48], r10d
        call buf2d_rect_by_size
        lea edx, [rbx + r12]
        mov rdi, r13
        mov esi, r15d
        mov ecx, ebx
        mov ebx, dword[rbp - 56]
        mov r8d, ebx
        mov r9d, dword[rbp - 48]
        push qword[rbp - 88]
        push qword[rbp - 96]
        call vox_slider
        mov rax, qword[rbp - 64]
        add rsp, 16
        lea ecx, [rax - 1]
        mov dword[rbp - 68], ecx
        add r15d, ebx
        mov qword[rbp - 104], r15
        push 1
        pop r15
buf2d_library_LBB53_44:
        cmp r15d, eax
        je buf2d_library_LBB53_24
        mov dword[rbp - 48], r15d
        imul r15d, dword[rbp - 56]
        add r15d, dword[rbp - 128]
        mov rax, qword[rbp - 104]
        mov ebx, eax
        mov r12d, dword[rbp - 68]
buf2d_library_LBB53_46:
        sub r12d, 1
        jb buf2d_library_LBB53_47
        mov rdi, r13
        mov esi, ebx
        mov edx, r15d
        mov ecx, r14d
        call put
        add ebx, dword[rbp - 56]
        jmp buf2d_library_LBB53_46
buf2d_library_LBB53_47:
        mov r15d, dword[rbp - 48]
        inc r15d
        mov rax, qword[rbp - 64]
        jmp buf2d_library_LBB53_44
buf2d_library_LBB53_39:
        cmp dword[rbp + 64], 0
        mov rdx, qword[rbp - 48]
        je buf2d_library_LBB53_24
        movzx eax, byte[rdx]
        mov esi, eax
        mov rcx, qword[rbp - 96]
        shl esi, cl
        mov qword[rbp - 56], rsi
        movzx r15d, byte[rdx + 1]
        shl r15d, cl
        mov edi, r15d
        mov rcx, qword[rbp - 112]
        shr edi, cl
        mov dword[rbp - 68], edi
        mov rcx, qword[rbp - 104]
        add esi, ecx
        mov dword[rbp - 64], esi
        mov rdi, r13
        mov r12, qword[rbp - 128]
        mov edx, r12d
        mov ecx, eax
        mov r8d, r15d
        mov qword[rbp - 88], r14
        mov r9d, r14d
        call buf2d_rect_by_size
        mov eax, dword[rbp - 72]
        not eax
        add ebx, eax
        mov r8d, dword[rbp - 68]
        imul ebx, r8d
        add ebx, r12d
        mov r14, qword[rbp - 48]
        movzx ecx, byte[r14]
        mov rdi, r13
        mov esi, dword[rbp - 64]
        mov edx, ebx
        mov r9, qword[rbp - 88]
        call buf2d_filled_rect_by_size
        add r15d, r12d
        mov rbx, qword[rbp - 56]
        shr ebx, 1
        movzx r8d, byte[r14 + 1]
        mov rdi, r13
        mov r14, qword[rbp - 104]
        mov esi, r14d
        mov edx, r15d
        mov ecx, ebx
        mov r9d, dword[rbp - 80]
        push qword[rbp - 88]
        mov r12, qword[rbp - 112]
        push r12
        call vox_slider
        pop rax
        pop rcx
        add r14d, ebx
        mov rax, qword[rbp - 48]
        movzx r8d, byte[rax + 1]
        mov rdi, r13
        mov esi, r14d
        mov edx, r15d
        mov ecx, ebx
        mov r9d, dword[rbp - 76]
        push qword[rbp - 88]
        push r12
        call vox_slider
        pop rax
        pop rcx
buf2d_library_LBB53_24:
        push 1
        pop r8
        push 12
        pop rax
buf2d_library_LBB53_25:
        mov r9, qword[rbp - 112]
        test r9d, r9d
        jle buf2d_library_LBB53_51
        dec r9d
        xor r10d, r10d
        mov ecx, dword[rbp - 80]
        bt ecx, r9d
        setb dil
        mov ecx, dword[rbp - 76]
        mov esi, ecx
        mov ecx, r9d
        shr esi, cl
        mov ecx, dword[rbp - 72]
        mov edx, ecx
        mov ecx, r9d
        shr edx, cl
        mov rcx, qword[rbp - 120]
        mov r15, qword[rcx]
        lea ecx, [rax + 3]
        movzx r12d, byte[r15 + rcx]
        test r12d, r12d
        je buf2d_library_LBB53_51
        mov qword[rbp - 112], r9
        mov r10b, dil
        and esi, 1
        lea ecx, [r10 + 2*rsi]
        and edx, 1
        lea r13d, [rcx + 4*rdx]
        add eax, 4
        xor ebx, ebx
buf2d_library_LBB53_28:
        mov edx, r8d
        mov ecx, ebx
        shl edx, cl
        movzx ecx, byte[r15 + rbx + 4]
        and edx, r12d
        cmp r13d, ecx
        je buf2d_library_LBB53_49
        test edx, edx
        je buf2d_library_LBB53_31
        mov rdi, qword[rbp - 120]
        mov esi, eax
        xor edx, edx
        call vox_next
        push 1
        pop r8
buf2d_library_LBB53_31:
        inc rbx
        jmp buf2d_library_LBB53_28
buf2d_library_LBB53_49:
        test edx, edx
        jne buf2d_library_LBB53_25
        mov r15d, r8d
        jmp buf2d_library_LBB53_52
buf2d_library_LBB53_51:
        sub rsp, 8
        lea rdi, [rbp + 16]
        mov rsi, qword[rbp - 120]
        mov edx, eax
        xor ecx, ecx
        mov r15d, r8d
        xor r8d, r8d
        xor r9d, r9d
        push qword[rbp - 96]
        call vox_walk
        pop rcx
        pop rdx
        jmp buf2d_library_LBB53_52
buf2d_vox_obj_draw_3g:
        test rdx, rdx
        sete al
        test rsi, rsi
        sete r10b
        or r10b, al
        jne buf2d_library_LBB54_2
        push rbp
        mov rbp, rsp
        sub rsp, 112
        mov eax, dword[rbp + 24]
        mov r10d, dword[rbp + 16]
        mov qword[rbp - 48], rdi
        mov qword[rbp - 40], rsi
        mov qword[rbp - 32], rdx
        mov dword[rbp - 24], r8d
        mov dword[rbp - 20], r9d
        mov dword[rbp - 16], r10d
        mov dword[rbp - 12], eax
        and qword[rbp - 8], 0
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups xmm2, dqword[rbp - 16]
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        and dword[rsp + 48], 0
        mov rdi, rcx
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call vox_render
        add rsp, 112
        pop rbp
        ret
buf2d_library_LBB54_2:
        xor eax, eax
        ret
buf2d_vox_obj_draw_3g_scaled:
        mov eax, r9d
        test rdx, rdx
        sete r9b
        test rsi, rsi
        sete r10b
        or r10b, r9b
        jne buf2d_library_LBB55_2
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 112
        mov r9d, dword[rbp + 64]
        mov r10d, dword[rbp + 56]
        mov r11d, dword[rbp + 48]
        mov ebx, dword[rbp + 40]
        mov r14d, dword[rbp + 32]
        mov r15d, dword[rbp + 24]
        mov r12d, dword[rbp + 16]
        mov qword[rbp - 80], rdi
        mov qword[rbp - 72], rsi
        mov qword[rbp - 64], rdx
        mov dword[rbp - 56], r8d
        mov dword[rbp - 52], eax
        mov dword[rbp - 48], r12d
        mov dword[rbp - 44], r15d
        and qword[rbp - 40], 0
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups xmm2, dqword[rbp - 48]
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        mov dword[rsp + 48], 1
        mov rdi, rcx
        mov esi, r14d
        mov edx, ebx
        mov ecx, r11d
        mov r8d, r10d
        call vox_render
        add rsp, 112
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
buf2d_library_LBB55_2:
        xor eax, eax
        ret
buf2d_vox_obj_draw_pl:
        push rbp
        mov rbp, rsp
        sub rsp, 112
        mov eax, dword[rbp + 24]
        mov qword[rbp - 48], rdi
        xorps xmm0, xmm0
        movups dqword[rbp - 40], xmm0
        mov dword[rbp - 24], edx
        mov dword[rbp - 20], ecx
        and dword[rbp - 16], 0
        mov ecx, dword[rbp + 16]
        mov dword[rbp - 12], r9d
        mov dword[rbp - 8], r8d
        mov dword[rbp - 4], ecx
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups xmm2, dqword[rbp - 16]
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        and dword[rsp + 48], 0
        mov rdi, rsi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        mov r9d, eax
        call vox_render
        add rsp, 112
        pop rbp
        ret
buf2d_vox_obj_draw_pl_scaled:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 112
        mov rax, rsi
        mov esi, dword[rbp + 32]
        mov r10d, dword[rbp + 40]
        mov r11d, dword[rbp + 48]
        mov ebx, dword[rbp + 56]
        mov r14d, dword[rbp + 24]
        mov qword[rbp - 64], rdi
        xorps xmm0, xmm0
        movups dqword[rbp - 56], xmm0
        mov dword[rbp - 40], edx
        mov dword[rbp - 36], ecx
        and dword[rbp - 32], 0
        mov ecx, dword[rbp + 16]
        mov dword[rbp - 28], r9d
        mov dword[rbp - 24], r8d
        mov dword[rbp - 20], ecx
        movups xmm0, dqword[rbp - 64]
        movups xmm1, dqword[rbp - 48]
        movups xmm2, dqword[rbp - 32]
        movups dqword[rsp + 32], xmm2
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        and dword[rsp + 48], 0
        mov rdi, rax
        mov edx, r10d
        mov ecx, r11d
        mov r8d, ebx
        mov r9d, r14d
        call vox_render
        add rsp, 112
        pop rbx
        pop r14
        pop rbp
        ret
buf2d_vox_obj_draw_3g_shadows:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], r9d
        mov r14d, r8d
        mov r12d, ecx
        mov rbx, rdx
        mov qword[rbp - 64], rdi
        mov qword[rbp - 80], rsi
        call vox_buffers
        xor r15d, r15d
        test eax, eax
        je buf2d_library_LBB58_6
        mov r13d, dword[rbp + 16]
        mov rdi, rbx
        mov esi, r13d
        call vox_dimensions
        test eax, eax
        je buf2d_library_LBB58_6
        mov eax, dword[rbp + 24]
        mov ecx, -65537
        lea edx, [r12 + rcx]
        mov esi, -131073
        cmp edx, esi
        setb dl
        add ecx, r14d
        cmp ecx, esi
        setb cl
        or cl, dl
        cmp eax, 32
        setae dl
        or dl, cl
        jne buf2d_library_LBB58_6
        push 8
        pop r15
        sub r15d, eax
        sub r15d, r13d
        movzx esi, byte[rbx]
        mov ecx, r13d
        shl esi, cl
        add esi, r12d
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx + 12]
        mov edx, dword[rdx + 16]
        cmp ecx, esi
        cmovl esi, ecx
        mov dword[rbp - 56], esi
        movzx esi, byte[rbx + 1]
        mov ecx, r13d
        shl esi, cl
        add esi, r14d
        cmp edx, esi
        cmovl esi, edx
        mov dword[rbp - 44], esi
        xor ecx, ecx
        test r14d, r14d
        cmovle r14d, ecx
        test r12d, r12d
        cmovle r12d, ecx
        add eax, r13d
        add eax, -7
        mov dword[rbp - 48], eax
        mov qword[rbp - 72], r12
        mov r13, qword[rbp - 64]
buf2d_library_LBB58_4:
        cmp r14d, dword[rbp - 44]
        jge buf2d_library_LBB58_5
buf2d_library_LBB58_8:
        cmp r12d, dword[rbp - 56]
        jge buf2d_library_LBB58_9
        mov rdi, qword[rbp - 80]
        mov esi, r12d
        mov edx, r14d
        call get
        test eax, eax
        je buf2d_library_LBB58_12
        mov ebx, eax
        mov ecx, r15d
        shl eax, cl
        mov ecx, dword[rbp - 48]
        shr ebx, cl
        cmp r15d, -30
        mov ecx, 0
        cmovb ebx, ecx
        test r15d, r15d
        cmovns ebx, eax
        mov rdi, r13
        mov esi, r12d
        mov edx, r14d
        call get
        movzx edx, bl
        mov edi, eax
        mov esi, dword[rbp - 52]
        call vox_mix
        mov rdi, r13
        mov esi, r12d
        mov edx, r14d
        mov ecx, eax
        call put
buf2d_library_LBB58_12:
        inc r12d
        jmp buf2d_library_LBB58_8
buf2d_library_LBB58_9:
        inc r14d
        mov r12, qword[rbp - 72]
        jmp buf2d_library_LBB58_4
buf2d_library_LBB58_5:
        push 1
        pop r15
buf2d_library_LBB58_6:
        mov eax, r15d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
vox_buffers:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        call valid
        xor ebx, ebx
        test eax, eax
        je buf2d_library_LBB59_6
        mov rdi, r14
        call valid
        test eax, eax
        je buf2d_library_LBB59_6
        cmp byte[r15 + 24], 24
        jne buf2d_library_LBB59_6
        cmp byte[r14 + 24], 32
        jne buf2d_library_LBB59_6
        mov eax, dword[r15 + 12]
        cmp eax, dword[r14 + 12]
        jne buf2d_library_LBB59_6
        mov eax, dword[r15 + 16]
        xor ebx, ebx
        cmp eax, dword[r14 + 16]
        sete bl
buf2d_library_LBB59_6:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
vox_mix:
        push rbp
        mov rbp, rsp
        mov r8d, edx
        xor r8d, 255
        xor eax, eax
        mov r9d, 255
        xor ecx, ecx
buf2d_library_LBB60_1:
        cmp ecx, 24
        jae buf2d_library_LBB60_2
        mov r10d, edi
        shr r10d, cl
        and r10d, r9d
        imul r10d, r8d
        mov r11d, esi
        shr r11d, cl
        and r11d, r9d
        imul r11d, edx
        add r11d, r10d
        shr r11d, 8
        shl r11d, cl
        or eax, r11d
        add ecx, 8
        jmp buf2d_library_LBB60_1
buf2d_library_LBB60_2:
        pop rbp
        ret
transparent:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, r8d
        mov r12d, ecx
        mov ebx, edx
        mov r15d, esi
        mov r13, rdi
        test r14b, r14b
        je buf2d_library_LBB61_3
        cmp r14d, 255
        jne buf2d_library_LBB61_2
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_library_LBB61_2:
        inc r14d
buf2d_library_LBB61_3:
        mov rdi, r13
        mov esi, r15d
        mov edx, ebx
        call get
        mov r8d, eax
        and r8d, -16777216
        mov edx, 256
        sub edx, r14d
        xor ecx, ecx
        mov esi, 255
buf2d_library_LBB61_4:
        cmp ecx, 24
        jae buf2d_library_LBB61_7
        mov edi, eax
        shr edi, cl
        and edi, esi
        imul edi, r14d
        mov r9d, r12d
        shr r9d, cl
        and r9d, esi
        imul r9d, edx
        add r9d, edi
        shr r9d, 8
        shl r9d, cl
        or r8d, r9d
        add ecx, 8
        jmp buf2d_library_LBB61_4
buf2d_library_LBB61_7:
        mov rdi, r13
        mov esi, r15d
        mov edx, ebx
        mov ecx, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp put
vox_slider:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, r9d
        mov dword[rbp - 52], r8d
        mov r15d, ecx
        mov dword[rbp - 48], edx
        mov r13d, esi
        mov r14, rdi
        mov al, byte[rbp + 16]
        mov byte[rbp - 41], al
        mov r12d, dword[rbp + 24]
        mov r9d, r12d
        call buf2d_rect_by_size
        mov cl, byte[rbp - 41]
        sar r15d, cl
        imul ebx, r15d
        add ebx, r13d
        mov rdi, r14
        mov esi, ebx
        mov edx, dword[rbp - 48]
        mov ecx, r15d
        mov r8d, dword[rbp - 52]
        mov r9d, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp buf2d_filled_rect_by_size
vox_next:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor ebx, ebx
        cmp edx, 11
        ja buf2d_library_LBB63_5
        mov eax, esi
        mov r15, rdi
        mov ecx, dword[rdi + 8]
        add ecx, -4
        cmp esi, ecx
        ja buf2d_library_LBB63_5
        mov r14d, edx
        mov rcx, qword[r15]
        lea edx, [rax + 3]
        movzx r12d, byte[rcx + rdx]
        add eax, 4
        inc r14d
buf2d_library_LBB63_3:
        test r12d, r12d
        je buf2d_library_LBB63_4
        mov rdi, r15
        mov esi, eax
        mov edx, r14d
        call vox_next
        test eax, eax
        je buf2d_library_LBB63_5
        lea ecx, [r12 - 1]
        and ecx, r12d
        mov r12d, ecx
        jmp buf2d_library_LBB63_3
buf2d_library_LBB63_4:
        mov ebx, eax
buf2d_library_LBB63_5:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
vox_walk:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 48], r9d
        mov r12d, r8d
        mov r10d, ecx
        mov ebx, edx
        mov r11, rdi
        mov r13d, dword[rbp + 16]
        mov qword[rbp - 80], rsi
        mov r8, qword[rsi]
        mov r9d, edx
        test r13d, r13d
        setne al
        sete cl
        cmp byte[r8 + r9 + 3], 0
        sete dl
        or cl, dl
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], r9
        je buf2d_library_LBB64_15
        movzx esi, word[r8 + r9]
        movzx r14d, byte[r8 + r9 + 2]
        mov cl, byte[r11 + 36]
        push 1
        pop rdi
        mov r15d, edi
        shl r15d, cl
        mov ecx, r13d
        shl edi, cl
        shl r14d, 16
        or r14d, esi
        mov rcx, qword[r11 + 16]
        test rcx, rcx
        je buf2d_library_LBB64_3
        movzx eax, byte[rcx]
        mov edx, eax
        shr edx, 1
        lea esi, [r12 + r10]
        imul esi, edx
        sub r15d, edi
        sub r10d, r12d
        add r10d, r15d
        movzx edx, byte[rcx + 1]
        movzx ecx, byte[rcx + 2]
        sub edx, ecx
        sub r15d, dword[rbp - 48]
        imul r15d, edx
        mov edx, ecx
        shr edx, 1
        imul edx, r10d
        cmp ecx, 2
        cmovb ecx, eax
        shr cl, 1
        movzx ecx, cl
        add esi, dword[r11 + 24]
        add edx, dword[r11 + 28]
        imul ecx, r10d
        add edx, r15d
        add ecx, dword[r11 + 32]
        mov rdi, r11
        jmp buf2d_library_LBB64_5
buf2d_library_LBB64_15:
        add ebx, 4
        dec r13d
        xor r15d, r15d
buf2d_library_LBB64_16:
        cmp r15, 8
        je buf2d_library_LBB64_14
        movzx eax, byte[r8 + r9 + 3]
        bt eax, r15d
        jae buf2d_library_LBB64_19
        mov rsi, qword[rbp - 80]
        mov rax, qword[rsi]
        movzx r9d, byte[rax + r15 + 4]
        mov eax, r9d
        and eax, 1
        mov ecx, r13d
        shl eax, cl
        mov r8d, r9d
        shr r8d, 1
        and r8d, 1
        shl r8d, cl
        add eax, r10d
        add r8d, r12d
        shr r9d, 2
        shl r9d, cl
        add r9d, dword[rbp - 48]
        mov dword[rsp], r13d
        mov rdi, r11
        mov edx, ebx
        mov ecx, eax
        mov rbx, r10
        mov r14, r11
        call vox_walk
        mov r11, r14
        mov r10, rbx
        mov r9, qword[rbp - 56]
        mov r8, qword[rbp - 64]
        mov ebx, eax
buf2d_library_LBB64_19:
        inc r15
        jmp buf2d_library_LBB64_16
buf2d_library_LBB64_3:
        cmp qword[r11 + 8], 0
        je buf2d_library_LBB64_6
        add r10d, dword[r11 + 24]
        mov eax, dword[rbp - 48]
        add eax, edi
        mov edx, r15d
        sub edx, eax
        add edx, dword[r11 + 28]
        add r12d, edi
        sub r15d, r12d
        mov rdi, r11
        mov esi, r10d
        mov ecx, r15d
buf2d_library_LBB64_5:
        mov r8d, r13d
        mov r9d, r14d
        call vox_stamp
buf2d_library_LBB64_11:
        mov r9, qword[rbp - 56]
        mov r8, qword[rbp - 64]
buf2d_library_LBB64_12:
        cmp byte[r8 + r9 + 3], 0
        je buf2d_library_LBB64_13
        mov rdi, qword[rbp - 80]
        mov esi, ebx
        xor edx, edx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp vox_next
buf2d_library_LBB64_13:
        add ebx, 4
buf2d_library_LBB64_14:
        mov eax, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
buf2d_library_LBB64_6:
        mov ecx, dword[r11 + 44]
        cmp r12d, ecx
        setle sil
        add r12d, edi
        cmp ecx, r12d
        setl cl
        and cl, sil
        cmp cl, 1
        jne buf2d_library_LBB64_12
        mov r12d, dword[r11 + 40]
        imul r10d, r12d
        add r10d, dword[r11 + 24]
        or al, dl
        add edi, dword[rbp - 48]
        sub r15d, edi
        imul r15d, r12d
        mov ecx, r13d
        shl r12d, cl
        add r15d, dword[r11 + 28]
        mov rdi, qword[r11]
        test al, al
        je buf2d_library_LBB64_8
        mov esi, r10d
        mov dword[rbp - 68], r15d
        mov edx, r15d
        mov ecx, r12d
        mov r8d, r12d
        mov r9d, r14d
        mov qword[rbp - 48], r10
        mov r15, r11
        call buf2d_filled_rect_by_size
        mov rdx, r15
        mov r15, qword[rbp - 48]
        test r13d, r13d
        setne al
        cmp r12d, 3
        setge cl
        and cl, al
        cmp cl, 1
        mov r8, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        jne buf2d_library_LBB64_12
        mov rax, qword[rdx]
        mov qword[rbp - 88], rax
        inc r15d
        mov r13d, dword[rbp - 68]
        inc r13d
        add r12d, -2
        mov esi, dword[rax + 20]
        mov edi, r14d
        mov edx, 128
        call vox_mix
        mov rdi, qword[rbp - 88]
        mov esi, r15d
        mov edx, r13d
        mov ecx, r12d
        mov r8d, r12d
        mov r9d, eax
        call buf2d_rect_by_size
        jmp buf2d_library_LBB64_11
buf2d_library_LBB64_8:
        mov esi, r10d
        mov edx, r15d
        mov ecx, r12d
        mov r8d, r12d
        mov r9d, r14d
        call buf2d_rect_by_size
        mov r8, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        jmp buf2d_library_LBB64_12
vox_stamp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov dword[rbp - 60], r9d
        mov r9d, r8d
        mov dword[rbp - 44], ecx
        mov qword[rbp - 72], rdx
        mov qword[rbp - 56], rsi
        mov rbx, rdi
        mov rdi, qword[rdi + 16]
        mov rax, qword[rbx]
        mov qword[rbp - 80], rax
        test rdi, rdi
        je buf2d_library_LBB65_1
        movzx r15d, byte[rdi]
        movzx r8d, byte[rdi + 1]
        jmp buf2d_library_LBB65_3
buf2d_library_LBB65_1:
        push 1
        pop r15
        mov r8d, r15d
buf2d_library_LBB65_3:
        mov ecx, r9d
        shl r15d, cl
        shl r8d, cl
        mov rax, qword[rbp - 80]
        mov r12d, dword[rax + 12]
        cmp dword[rbp - 56], r12d
        mov rdx, qword[rbp - 72]
        jge buf2d_library_LBB65_23
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 16]
        cmp edx, eax
        jge buf2d_library_LBB65_23
        mov rcx, qword[rbp - 56]
        add ecx, r15d
        test ecx, ecx
        jle buf2d_library_LBB65_23
        lea ecx, [r8 + rdx]
        test ecx, ecx
        jle buf2d_library_LBB65_23
        mov rcx, qword[rbx + 8]
        mov qword[rbp - 120], rcx
        test rdi, rdi
        mov qword[rbp - 112], rdi
        mov ecx, r9d
        je buf2d_library_LBB65_12
        movzx edx, byte[rdi + 3]
        cmp ecx, edx
        jle buf2d_library_LBB65_12
        dec ecx
        push 1
        pop r14
        mov r13d, ecx
        shl r14d, cl
        xor r12d, r12d
        mov r15, qword[rbp - 72]
buf2d_library_LBB65_10:
        cmp r12d, 8
        je buf2d_library_LBB65_23
        mov rdi, qword[rbp - 112]
        mov esi, r12d
        mov edx, r14d
        lea rcx, [rbp - 96]
        lea r8, [rbp - 92]
        lea r9, [rbp - 88]
        call vox_offset
        mov esi, dword[rbp - 96]
        add esi, dword[rbp - 56]
        mov edx, dword[rbp - 92]
        add edx, r15d
        mov ecx, dword[rbp - 88]
        add ecx, dword[rbp - 44]
        mov rdi, rbx
        mov r8d, r13d
        mov r9d, dword[rbp - 60]
        call vox_stamp
        inc r12d
        jmp buf2d_library_LBB65_10
buf2d_library_LBB65_12:
        mov rdx, qword[rbp - 72]
        mov r9d, edx
        neg r9d
        xor r10d, r10d
        test r9d, r9d
        cmovle r9d, r10d
        mov rsi, qword[rbp - 56]
        neg esi
        test esi, esi
        cmovle esi, r10d
        mov dword[rbp - 84], esi
        movsxd rcx, ecx
        shl rcx, 5
        add rcx, rdi
        add rcx, 8
        mov qword[rbp - 144], rcx
        movsxd rcx, dword[rbp - 44]
        mov qword[rbp - 152], rcx
        mov qword[rbp - 128], r8
        mov qword[rbp - 136], r15
buf2d_library_LBB65_13:
        sub eax, edx
        cmp eax, r8d
        cmovge eax, r8d
        cmp r9d, eax
        jge buf2d_library_LBB65_23
        mov qword[rbp - 104], r9
        lea eax, [r9 + rdx]
        mov dword[rbp - 44], eax
        mov eax, dword[rbp - 84]
        mov r13d, eax
buf2d_library_LBB65_15:
        mov eax, r12d
        sub eax, dword[rbp - 56]
        cmp eax, r15d
        cmovge eax, r15d
        cmp r13d, eax
        jge buf2d_library_LBB65_16
        test rdi, rdi
        je buf2d_library_LBB65_18
        mov rdi, qword[rbp - 144]
        mov esi, r13d
        mov rdx, qword[rbp - 104]
        call get
        test eax, eax
        jne buf2d_library_LBB65_20
        jmp buf2d_library_LBB65_22
buf2d_library_LBB65_18:
        xor eax, eax
buf2d_library_LBB65_20:
        mov ebx, eax
        add rbx, qword[rbp - 152]
        mov rax, qword[rbp - 56]
        lea r14d, [rax + r13]
        mov rdi, qword[rbp - 120]
        mov esi, r14d
        mov edx, dword[rbp - 44]
        call get
        mov eax, eax
        cmp rbx, rax
        setle al
        mov ecx, 4294967295
        cmp rbx, rcx
        setg cl
        or cl, al
        jne buf2d_library_LBB65_22
        mov r15, qword[rbp - 80]
        mov rdi, r15
        mov esi, r14d
        mov r12d, dword[rbp - 44]
        mov edx, r12d
        mov ecx, dword[rbp - 60]
        call put
        mov rdi, qword[rbp - 120]
        mov esi, r14d
        mov edx, r12d
        mov ecx, ebx
        call put
        mov r12d, dword[r15 + 12]
        mov r15, qword[rbp - 136]
buf2d_library_LBB65_22:
        inc r13d
        mov rdi, qword[rbp - 112]
        jmp buf2d_library_LBB65_15
buf2d_library_LBB65_16:
        mov r9, qword[rbp - 104]
        inc r9d
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 16]
        mov rdx, qword[rbp - 72]
        mov r8, qword[rbp - 128]
        jmp buf2d_library_LBB65_13
buf2d_library_LBB65_23:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
virtual at image_end

assert $-image_end<=4096
end virtual
