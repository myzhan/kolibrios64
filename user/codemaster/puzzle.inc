; Generated native x86-64 assembly.
run_game:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[assets], rdi
        call clock_ticks
        mov rbx, rax
        xor r14d, r14d
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ebx, eax
        mov dword[seed], ebx
        and dword[puzzle_scene], 0
        lea rax, [rotations]
cm_LBB0_1:
        cmp r14, 64
        je cm_LBB0_3
        mov byte[r14 + rax], 0
        inc r14
        jmp cm_LBB0_1
cm_LBB0_3:
        call clock_ticks
        xor ebx, ebx
        xor r14d, r14d
cm_LBB0_4:
        test bl, 1
        jne cm_LBB0_24
        mov qword[rbp - 56], r14
        xor r15d, r15d
        push 2
        pop rbx
        mov edi, ebx
        xor esi, esi
        xor edx, edx
        call image
        mov edi, ebx
        xor esi, esi
        mov edx, 576
        call image
        push 3
        pop rbx
        mov edi, ebx
        xor esi, esi
        push 64
        pop r14
        mov edx, r14d
        call image
        mov edi, ebx
        mov esi, 576
        mov edx, r14d
        call image
        push 4
        pop rdi
        mov esi, 600
        push 8
        pop rdx
        call image
        xor edx, edx
cm_LBB0_6:
        cmp rdx, 64
        je cm_LBB0_7
        mov qword[rbp - 72], r15
        mov eax, r15d
        shr eax, 6
        and eax, 7
        imul rax, rax, 163840
        mov ecx, edx
        and ecx, 7
        shl ecx, 8
        add rcx, rax
        add rcx, 164096
        mov eax, edx
        and eax, 7
        shl eax, 6
        mov dword[rbp - 48], eax
        mov eax, edx
        and eax, 56
        shl eax, 3
        mov dword[rbp - 44], eax
        lea rax, [rotations]
        mov qword[rbp - 64], rdx
        mov r13b, byte[rdx + rax]
        lea r15d, [r13 - 1]
        xor r12d, r12d
cm_LBB0_14:
        cmp r12, 64
        je cm_LBB0_19
        mov r14, qword[pixels]
        mov qword[rbp - 80], rcx
        add r14, rcx
        xor ebx, ebx
cm_LBB0_16:
        cmp rbx, 64
        je cm_LBB0_17
        test r13b, 1
        mov eax, r12d
        cmove eax, ebx
        mov ecx, ebx
        cmove ecx, r12d
        push 63
        pop rdx
        mov esi, edx
        sub esi, eax
        cmp r13b, 2
        cmovb esi, eax
        or esi, dword[rbp - 48]
        sub edx, ecx
        cmp r15b, 2
        cmovae edx, ecx
        or edx, dword[rbp - 44]
        xor edi, edi
        call pixel
        mov dword[r14 + 4*rbx], eax
        inc rbx
        jmp cm_LBB0_16
cm_LBB0_17:
        inc r12
        mov rcx, qword[rbp - 80]
        add rcx, 2560
        jmp cm_LBB0_14
cm_LBB0_19:
        mov rdx, qword[rbp - 64]
        inc rdx
        mov r15, qword[rbp - 72]
        add r15d, 8
        jmp cm_LBB0_6
cm_LBB0_7:
        mov eax, dword[puzzle_scene]
        test eax, eax
        mov r14, qword[rbp - 56]
        je cm_LBB0_21
        cmp eax, 2
        je cm_LBB0_20
        cmp eax, 1
        jne cm_LBB0_22
        xor ebx, ebx
        xor r14d, r14d
cm_LBB0_11:
        cmp r14d, 512
        je cm_LBB0_22
        mov edi, ebx
        mov eax, 448
        and edi, eax
        add edi, 64
        mov esi, r14d
        and esi, eax
        add esi, 64
        push 64
        pop rcx
        mov edx, ecx
        call outline
        add r14d, 8
        add ebx, 64
        jmp cm_LBB0_11
cm_LBB0_20:
        push 5
        pop rdi
        mov esi, 132
        call tint
        jmp cm_LBB0_23
cm_LBB0_21:
        push 64
        pop rdi
        mov esi, edi
        mov edx, 512
        mov ecx, 512
        call outline
cm_LBB0_22:
        push 1
        pop rdi
        mov esi, 180
        call tint
        mov r14, qword[rbp - 56]
cm_LBB0_23:
        mov edi, 640
        mov esi, 640
        call present
cm_LBB0_24:
        xor eax, eax
        cmp r14d, 1
        setae al
        lea rdx, [rax + 2*rax - 1]
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cm_LBB0_43
        mov rbx, rax
        test bl, 1
        je cm_LBB0_27
        call key_event
        and eax, -256
        cmp eax, 256
        je cm_LBB0_43
cm_LBB0_27:
        test r14d, r14d
        sete al
        test bl, 2
        sete cl
        mov bl, 1
        mov r14d, 0
        test al, cl
        jne cm_LBB0_4
        call pointer_state
        movsx ecx, ax
        mov edx, eax
        sar edx, 16
        mov r14, rax
        shr r14, 32
        and r14d, 1
        bt rax, 40
        jae cm_LBB0_4
        lea eax, [rcx - 600]
        cmp eax, 32
        setb al
        lea esi, [rdx - 8]
        cmp esi, 32
        setb sil
        test al, sil
        jne cm_LBB0_43
        mov esi, dword[puzzle_scene]
        cmp esi, 1
        jne cm_LBB0_31
        add ecx, -64
        cmp ecx, 511
        ja cm_LBB0_4
        add edx, -64
        cmp edx, 511
        ja cm_LBB0_4
        shr edx, 3
        and edx, 56
        shr ecx, 6
        or ecx, edx
        lea rdx, [rotations]
        mov al, byte[rcx + rdx]
        inc al
        and al, 3
        mov byte[rcx + rdx], al
        xor eax, eax
cm_LBB0_39:
        cmp rax, 64
        je cm_LBB0_40
        lea rcx, [rotations]
        cmp byte[rax + rcx], 0
        lea rax, [rax + 1]
        je cm_LBB0_39
        jmp cm_LBB0_42
cm_LBB0_31:
        mov ecx, dword[seed]
        xor edi, edi
        mov r8w, 3
cm_LBB0_32:
        cmp rdi, 64
        je cm_LBB0_33
        imul ecx, ecx, 214013
        add ecx, 2531011
        mov eax, ecx
        shr eax, 16
        and eax, 32767
        xor edx, edx
        div r8w
        inc dl
        lea rax, [rotations]
        mov byte[rdi + rax], dl
        inc rdi
        jmp cm_LBB0_32
cm_LBB0_33:
        mov dword[seed], ecx
        xor eax, eax
        test esi, esi
        sete al
cm_LBB0_34:
        mov dword[puzzle_scene], eax
cm_LBB0_42:
        xor ebx, ebx
        jmp cm_LBB0_4
cm_LBB0_40:
        push 2
        pop rax
        jmp cm_LBB0_34
cm_LBB0_43:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
image:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], edi
        mov eax, edi
        imul rax, rax, 24
        lea rcx, [images]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 64], rax
        mov eax, dword[rax + 4]
        mov r13d, esi
        mov ecx, edx
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        mov qword[rbp - 72], rax
        mov qword[rbp - 56], rcx
        imul rax, rcx, 2560
        lea rcx, [rax + 4*r13]
        mov edx, 640
        xor r12d, r12d
cm_LBB1_1:
        cmp r12, qword[rbp - 72]
        je cm_LBB1_8
        mov rax, qword[rbp - 64]
        mov ebx, dword[rax]
        test ebx, ebx
        mov eax, 0
        cmovle ebx, eax
        mov rax, qword[rbp - 56]
        lea r14, [r12 + rax]
        mov rax, qword[pixels]
        mov qword[rbp - 80], rcx
        add rax, rcx
        mov qword[rbp - 88], rax
        xor r15d, r15d
cm_LBB1_3:
        cmp rbx, r15
        je cm_LBB1_4
        cmp r14, rdx
        setae al
        lea rcx, [r15 + r13]
        cmp rcx, rdx
        setae cl
        or cl, al
        jne cm_LBB1_7
        mov edi, dword[rbp - 44]
        mov esi, r15d
        mov edx, r12d
        call pixel
        mov edx, 640
        mov rcx, qword[rbp - 88]
        mov dword[rcx + 4*r15], eax
cm_LBB1_7:
        inc r15
        jmp cm_LBB1_3
cm_LBB1_4:
        inc r12
        mov rcx, qword[rbp - 80]
        add rcx, 2560
        jmp cm_LBB1_1
cm_LBB1_8:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
outline:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r15d, edx
        mov r14d, esi
        mov r13d, edi
        push 1
        pop r12
        mov ecx, r12d
        call rect
        lea esi, [r14 + rbx]
        dec esi
        mov edi, r13d
        mov edx, r15d
        mov ecx, r12d
        call rect
        mov edi, r13d
        mov esi, r14d
        mov edx, r12d
        mov ecx, ebx
        call rect
        lea edi, [r15 + r13]
        dec edi
        mov esi, r14d
        mov edx, r12d
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rect
tint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], edi
        mov eax, edi
        imul rax, rax, 24
        lea rcx, [images]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 64], rax
        mov eax, dword[rax + 4]
        mov ecx, esi
        mov qword[rbp - 80], rcx
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        mov qword[rbp - 72], rax
        mov r13d, 255
        xor r14d, r14d
cm_LBB3_1:
        cmp r14, qword[rbp - 72]
        je cm_LBB3_12
        mov rax, qword[rbp - 64]
        mov ebx, dword[rax]
        mov rax, qword[pixels]
        imul rcx, r14, 2560
        add rax, rcx
        add rax, 33280
        mov qword[rbp - 56], rax
        test ebx, ebx
        mov eax, 0
        cmovle ebx, eax
        xor r15d, r15d
cm_LBB3_3:
        cmp r15, rbx
        je cm_LBB3_4
        cmp r14, 627
        setae r12b
        mov edi, dword[rbp - 44]
        mov esi, r15d
        mov edx, r14d
        call pixel
        mov rcx, qword[rbp - 80]
        lea rdx, [r15 + rcx]
        and eax, 255
        sete cl
        cmp rdx, 640
        setae sil
        or sil, r12b
        or sil, cl
        jne cm_LBB3_11
        mov esi, 16777215
        cmp eax, 255
        jne cm_LBB3_7
cm_LBB3_10:
        mov rax, qword[rbp - 56]
        mov dword[rax + 4*rdx], esi
cm_LBB3_11:
        inc r15
        jmp cm_LBB3_3
cm_LBB3_7:
        mov rcx, qword[rbp - 56]
        mov edi, dword[rcx + 4*rdx]
        xor esi, esi
        xor ecx, ecx
cm_LBB3_8:
        cmp ecx, 16
        ja cm_LBB3_10
        mov r8d, 16777215
        shr r8d, cl
        and r8d, r13d
        mov r9d, edi
        shr r9d, cl
        and r9d, r13d
        sub r8d, r9d
        imul r8d, eax
        sar r8d, 8
        add r8d, r9d
        shl r8d, cl
        or esi, r8d
        add ecx, 8
        jmp cm_LBB3_8
cm_LBB3_4:
        inc r14
        jmp cm_LBB3_1
cm_LBB3_12:
        add rsp, 40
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
        mov eax, edi
        imul rax, rax, 24
        lea rcx, [images]
        movsxd rdi, dword[rax + rcx]
        add rdi, qword[assets]
        not edx
        add edx, dword[rax + rcx + 8]
        movsxd rax, dword[rax + rcx + 12]
        movsxd rcx, edx
        imul rcx, rax
        add rcx, rdi
        movsxd rax, esi
        lea rax, [rax + 2*rax]
        movzx edx, word[rcx + rax]
        movzx eax, byte[rcx + rax + 2]
        shl eax, 16
        or eax, edx
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, edx
        imul edx, esi, 640
        xor r8d, r8d
        mov r9d, 640
cm_LBB5_1:
        cmp r8d, ecx
        je cm_LBB5_8
        lea r10d, [r8 + rsi]
        mov r11, qword[pixels]
        mov rbx, rax
        mov r14d, edi
cm_LBB5_3:
        sub rbx, 1
        jb cm_LBB5_4
        cmp r10d, r9d
        setae r15b
        cmp r14d, r9d
        setae r12b
        or r12b, r15b
        jne cm_LBB5_7
        lea r15d, [rdx + r14]
        mov dword[r11 + 4*r15], 16777215
cm_LBB5_7:
        inc r14d
        jmp cm_LBB5_3
cm_LBB5_4:
        inc r8d
        add edx, 640
        jmp cm_LBB5_1
cm_LBB5_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16
images:
        dd 54
        dd 512
        dd 512
        dd 1536
        dd 3
        dd 0
        dd 786540
        dd 286
        dd 38
        dd 860
        dd 3
        dd 0
        dd 819274
        dd 640
        dd 64
        dd 1920
        dd 3
        dd 0
        dd 942208
        dd 64
        dd 512
        dd 192
        dd 3
        dd 0
        dd 1040566
        dd 32
        dd 32
        dd 96
        dd 3
        dd 0
        dd 1043692
        dd 358
        dd 38
        dd 1076
        dd 3
        dd 0
virtual at cm_bss
        align 8
assets:
        rb 8
        align 4
seed:
        rb 4
        align 8
pixels:
        dq 0
        align 4
puzzle_scene:
        rb 4
        align 16
rotations:
        rb 64
end virtual
