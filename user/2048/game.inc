; Generated native x86-64 assembly.
config_load:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        xor edi, edi
        call storage
        test eax, eax
        sete al
        pop rbp
        ret
storage:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 80
        mov rbx, rsi
        push 1
        pop r14
        cmp edi, 2
        je tiles_LBB1_15
        test edi, edi
        jne tiles_LBB1_22
        lea rsi, [path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        test rax, rax
        js tiles_LBB1_22
        mov r15, rax
        xor r12d, r12d
        push 5
        pop rdi
        lea rdx, [rbp - 112]
        push 73
        pop rcx
        mov rsi, rax
        xor r8d, r8d
        call k64_call
        mov r14, rax
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        cmp r14, 72
        jne tiles_LBB1_4
        lea rsi, [rbp - 112]
        push 72
        pop rdx
        mov rdi, rbx
        call memcpy
        push 2
        pop rax
        mov ecx, 858993459
        push 1
        pop r14
tiles_LBB1_6:
        cmp rax, 18
        je tiles_LBB1_11
        mov edx, dword[rbx + 4*rax]
        test edx, edx
        je tiles_LBB1_10
        cmp edx, 1
        je tiles_LBB1_22
        mov esi, edx
        shr esi, 1
        and esi, 1431655765
        sub edx, esi
        mov esi, edx
        and esi, ecx
        shr edx, 2
        and edx, ecx
        add edx, esi
        mov esi, edx
        shr esi, 4
        add esi, edx
        and esi, 252645135
        imul edx, esi, 16843009
        shr edx, 24
        mov r12d, r14d
        cmp edx, 1
        ja tiles_LBB1_22
tiles_LBB1_10:
        inc rax
        jmp tiles_LBB1_6
tiles_LBB1_15:
        cmp byte[have_previous], 1
        jne tiles_LBB1_17
        lea rsi, [previous]
        push 72
        pop rdx
        mov rdi, rbx
        call memcmp
        test eax, eax
        je tiles_LBB1_21
tiles_LBB1_17:
        lea rdx, [path]
        push 11
        pop rdi
        push 72
        pop r8
        xor esi, esi
        mov rcx, rbx
        call k64_call
        cmp rax, -3
        jne tiles_LBB1_19
        lea rdx, [tiles_L_str_4]
        push 11
        pop r15
        push 1
        pop r12
        mov rdi, r15
        mov rsi, r12
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        lea rdx, [tiles_L_str_5]
        mov rdi, r15
        mov rsi, r12
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        lea rdx, [path]
        push 72
        pop r8
        mov rdi, r15
        xor esi, esi
        mov rcx, rbx
        call k64_call
tiles_LBB1_19:
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[save_failed], ecx
        jne tiles_LBB1_22
        lea rdi, [previous]
        push 18
        pop rcx
        mov rsi, rbx
        rep movsd
        mov byte[have_previous], 1
tiles_LBB1_21:
        xor r14d, r14d
        jmp tiles_LBB1_22
tiles_LBB1_4:
        push 1
        pop r14
tiles_LBB1_22:
        mov eax, r14d
        add rsp, 80
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
tiles_LBB1_11:
        lea rdi, [previous]
        push 18
        pop rcx
        mov rsi, rbx
        rep movsd
        mov byte[have_previous], 1
        test r12d, r12d
        je tiles_LBB1_12
        mov eax, dword[rbx]
        xor r14d, r14d
        cmp dword[rbx + 4], eax
        jae tiles_LBB1_22
        mov dword[rbx + 4], eax
        jmp tiles_LBB1_22
tiles_LBB1_12:
        and dword[rbx], 0
        jmp tiles_LBB1_21
config_save:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        push 2
        pop rdi
        call storage
        test eax, eax
        sete al
        pop rbp
        ret
rect_draw:
        push rbp
        mov rbp, rsp
        mov r8d, esi
        movsx eax, word[rdi]
        movsx esi, word[rdi + 2]
        movsx edx, word[rdi + 4]
        movsx ecx, word[rdi + 6]
        mov edi, eax
        pop rbp
        jmp __menuet__bar
__menuet__bar:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, edi
        movsxd rdx, edx
        movsxd rsi, esi
        movsxd rcx, ecx
        imul rdi, rsi, 1600
        lea r9, [rdi + 4*rax]
        lea rdi, [frame]
        add rdi, r9
tiles_LBB4_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jl tiles_LBB4_2
        jmp tiles_LBB4_5
tiles_LBB4_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
tiles_LBB4_2:
        cmp r10, rdx
        jl tiles_LBB4_4
        inc rsi
        add rdi, 1600
        jmp tiles_LBB4_1
tiles_LBB4_5:
        mov byte[dirty], 1
        pop rbp
        ret
rect_transform:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 4]
        cmp ax, word[rsi + 4]
        jge tiles_LBB5_2
        lea ecx, [rax + 2*rdx]
        mov word[rdi + 4], cx
        movzx eax, word[rsi + 4]
        cmp cx, ax
        cmovl eax, ecx
        jmp tiles_LBB5_4
tiles_LBB5_2:
        jle tiles_LBB5_5
        sub eax, edx
        sub eax, edx
        mov word[rdi + 4], ax
        movzx ecx, word[rsi + 4]
        cmp ax, cx
        cmovle eax, ecx
tiles_LBB5_4:
        mov word[rdi + 4], ax
tiles_LBB5_5:
        movzx ecx, word[rdi + 6]
        cmp cx, word[rsi + 6]
        jge tiles_LBB5_7
        lea r8d, [rcx + 2*rdx]
        mov word[rdi + 6], r8w
        movzx ecx, word[rsi + 6]
        cmp r8w, cx
        cmovl ecx, r8d
        jmp tiles_LBB5_9
tiles_LBB5_7:
        jle tiles_LBB5_10
        sub ecx, edx
        sub ecx, edx
        mov word[rdi + 6], cx
        movzx r8d, word[rsi + 6]
        cmp cx, r8w
        cmovle ecx, r8d
tiles_LBB5_9:
        mov word[rdi + 6], cx
tiles_LBB5_10:
        movzx r8d, word[rdi]
        cmp r8w, word[rsi]
        jge tiles_LBB5_12
        add r8d, edx
        mov word[rdi], r8w
        movzx r9d, word[rsi]
        cmp r8w, r9w
        cmovge r8d, r9d
        jmp tiles_LBB5_14
tiles_LBB5_12:
        jle tiles_LBB5_15
        sub r8d, edx
        mov word[rdi], r8w
        movzx r9d, word[rsi]
        cmp r8w, r9w
        cmovle r8d, r9d
tiles_LBB5_14:
        mov word[rdi], r8w
tiles_LBB5_15:
        movzx r9d, word[rdi + 2]
        cmp r9w, word[rsi + 2]
        jge tiles_LBB5_17
        add r9d, edx
        mov word[rdi + 2], r9w
        movzx edx, word[rsi + 2]
        cmp r9w, dx
        cmovge r9d, edx
        jmp tiles_LBB5_19
tiles_LBB5_17:
        jle tiles_LBB5_20
        sub r9d, edx
        mov word[rdi + 2], r9w
        movzx edx, word[rsi + 2]
        cmp r9w, dx
        cmovle r9d, edx
tiles_LBB5_19:
        mov word[rdi + 2], r9w
tiles_LBB5_20:
        cmp r8w, word[rsi]
        jne tiles_LBB5_21
        cmp r9w, word[rsi + 2]
        jne tiles_LBB5_21
        cmp ax, word[rsi + 4]
        jne tiles_LBB5_21
        cmp cx, word[rsi + 6]
        sete al
        jmp tiles_LBB5_25
tiles_LBB5_21:
        xor eax, eax
tiles_LBB5_25:
        pop rbp
        ret
rect_draw_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, r8d
        mov dword[rbp - 44], ecx
        mov ebx, edx
        mov r15, rsi
        mov r12, rdi
        movsx eax, word[rdi]
        movsx ecx, word[rdi + 4]
        imul r14d, edx, 6
        sub ecx, r14d
        shr ecx, 1
        lea edi, [rax + rcx]
        inc edi
        movsx ecx, word[r12 + 2]
        movsx eax, word[r12 + 6]
        add eax, -9
        push 2
        pop rsi
        cdq
        idiv esi
        lea esi, [rcx + rax]
        inc esi
        mov edx, r8d
        mov rcx, r15
        mov r8d, ebx
        call __menuet__write_text
        movsx eax, word[r12]
        movsx ecx, word[r12 + 4]
        sub ecx, r14d
        shr ecx, 1
        lea edi, [rax + rcx]
        inc edi
        movsx esi, word[r12 + 2]
        movsx eax, word[r12 + 6]
        add eax, -9
        cdq
        push 2
        pop rcx
        idiv ecx
        add esi, eax
        mov edx, r13d
        mov rcx, r15
        mov r8d, ebx
        call __menuet__write_text
        movsx eax, word[r12]
        movsx edi, word[r12 + 4]
        sub edi, r14d
        shr edi, 1
        add edi, eax
        movsx ecx, word[r12 + 2]
        movsx eax, word[r12 + 6]
        add eax, -9
        cdq
        push 2
        pop rsi
        idiv esi
        lea esi, [rcx + rax]
        inc esi
        mov edx, r13d
        mov rcx, r15
        mov r8d, ebx
        call __menuet__write_text
        movsx eax, word[r12]
        movsx edi, word[r12 + 4]
        sub edi, r14d
        shr edi, 1
        add edi, eax
        movsx esi, word[r12 + 2]
        movsx eax, word[r12 + 6]
        add eax, -9
        cdq
        push 2
        pop rcx
        idiv ecx
        add esi, eax
        mov edx, dword[rbp - 44]
        mov rcx, r15
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp __menuet__write_text
__menuet__write_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rax, rcx
        movsxd rsi, esi
        mov ecx, r8d
        mov qword[rbp - 48], rcx
        mov edi, edi
        xor r9d, r9d
        push 1
        pop r10
        lea rbx, [frame]
tiles_LBB7_1:
        cmp r9, qword[rbp - 48]
        je tiles_LBB7_13
        xor r14d, r14d
tiles_LBB7_3:
        cmp r14, 9
        je tiles_LBB7_4
        movzx ecx, byte[rax + r9]
        lea rcx, [rcx + 8*rcx]
        lea r8, [game_font]
        add rcx, r8
        movzx r15d, byte[r14 + rcx - 288]
        lea r12, [r14 + rsi]
        imul r13, r12, 1600
        add r13, rbx
        xor ecx, ecx
tiles_LBB7_6:
        cmp rcx, 6
        je tiles_LBB7_7
        lea r8, [rdi + rcx]
        mov r11d, r10d
        shl r11d, cl
        cmp r8d, 399
        ja tiles_LBB7_12
        and r11d, r15d
        je tiles_LBB7_12
        cmp r12d, 375
        ja tiles_LBB7_12
        mov r8d, r8d
        mov dword[r13 + 4*r8], edx
tiles_LBB7_12:
        inc rcx
        jmp tiles_LBB7_6
tiles_LBB7_7:
        inc r14
        jmp tiles_LBB7_3
tiles_LBB7_4:
        inc r9
        add rdi, 6
        jmp tiles_LBB7_1
tiles_LBB7_13:
        mov byte[dirty], 1
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rect_draw_value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, ecx
        mov r14d, edx
        mov r15, rdi
        xorps xmm0, xmm0
        lea r12, [rbp - 48]
        movaps dqword[r12], xmm0
        mov edi, esi
        mov rsi, r12
        xor edx, edx
        call decimal
        mov rdi, r12
        call strlen
        mov rdi, r15
        mov rsi, r12
        mov edx, eax
        mov ecx, r14d
        mov r8d, ebx
        call rect_draw_text
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
decimal:
        cmp edi, 100000
        jb tiles_LBB9_1
        test edx, edx
        je tiles_LBB9_1
        xor ecx, ecx
tiles_LBB9_4:
        cmp edi, 2
        jb tiles_LBB9_6
        inc ecx
        shr edi, 1
        jmp tiles_LBB9_4
tiles_LBB9_1:
        mov r8, rsi
        mov ecx, edi
        jmp tiles_LBB9_7
tiles_LBB9_6:
        mov word[rsi], 24114
        lea r8, [rsi + 2]
tiles_LBB9_7:
        push rbp
        mov rbp, rsp
        lea rdi, [r8 - 1]
        push 10
        pop r9
tiles_LBB9_8:
        mov eax, ecx
        xor edx, edx
        div r9d
        or dl, 48
        mov byte[rdi + 1], dl
        inc rdi
        cmp ecx, 9
        mov ecx, eax
        ja tiles_LBB9_8
        mov byte[rdi + 1], 0
tiles_LBB9_10:
        cmp r8, rdi
        jae tiles_LBB9_11
        mov al, byte[r8]
        mov cl, byte[rdi]
        mov byte[r8], cl
        mov byte[rdi], al
        inc r8
        dec rdi
        jmp tiles_LBB9_10
tiles_LBB9_11:
        mov rax, rsi
        pop rbp
        ret
canvas_index:
        push rbp
        mov rbp, rsp
        movsx eax, word[canvas+4]
        imul eax, edi
        add eax, esi
        pop rbp
        ret
canvas_position:
        push rbp
        mov rbp, rsp
        mov eax, edi
        movsx ecx, word[canvas+4]
        xor edx, edx
        div ecx
        shl eax, 16
        movzx ecx, dx
        or eax, ecx
        pop rbp
        ret
canvas_init:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov qword[canvas], rax
        movsx eax, word[rdi + 4]
        movsx ecx, word[rdi + 6]
        imul ecx, eax
        lea eax, [rcx + 2*rcx]
        cmp eax, 2169
        lea rax, [mask]
        lea rcx, [bitmap]
        cmovb rcx, rax
        mov qword[canvas+8], rcx
        pop rbp
        ret
canvas_delete:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
canvas_fill:
        cmp qword[canvas+8], 0
        je tiles_LBB14_5
        push rbp
        mov rbp, rsp
        movsx eax, word[canvas+4]
        movsx ecx, word[canvas+6]
        imul ecx, eax
        lea rax, [rcx + 2*rcx]
        xor ecx, ecx
        mov edx, edi
        shr edx, 16
tiles_LBB14_2:
        cmp rax, rcx
        je tiles_LBB14_4
        mov rsi, qword[canvas+8]
        mov word[rsi + rcx], di
        mov byte[rsi + rcx + 2], dl
        add rcx, 3
        jmp tiles_LBB14_2
tiles_LBB14_4:
        pop rbp
tiles_LBB14_5:
        ret
canvas_draw_rect:
        cmp qword[canvas+8], 0
        je tiles_LBB15_8
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov ecx, esi
        shr ecx, 16
tiles_LBB15_2:
        movsx edx, word[rdi + 6]
        cmp eax, edx
        jae tiles_LBB15_7
        xor edx, edx
tiles_LBB15_4:
        movsx r8d, word[rdi + 4]
        cmp edx, r8d
        jae tiles_LBB15_6
        mov r8, qword[canvas+8]
        movzx r9d, word[rdi + 2]
        add r9w, ax
        sub r9w, word[canvas+2]
        movzx r10d, word[rdi]
        sub r10w, word[canvas]
        add r10d, edx
        movsx r11d, word[canvas+4]
        movzx r9d, r9w
        imul r9d, r11d
        movzx r10d, r10w
        add r10d, r9d
        lea r9, [r10 + 2*r10]
        mov byte[r8 + r9 + 2], cl
        mov word[r8 + r9], si
        inc edx
        jmp tiles_LBB15_4
tiles_LBB15_6:
        inc eax
        jmp tiles_LBB15_2
tiles_LBB15_7:
        pop rbp
tiles_LBB15_8:
        ret
canvas_draw_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r13d, ecx
        mov rbx, rsi
        mov qword[rbp - 56], rdi
        mov dword[rbp - 44], edx
        imul r14d, edx, 6
        imul eax, edx, 54
        lea rdx, [4*rax + 8]
        cmp edx, 2169
        lea rax, [mask]
        lea rdi, [bitmap]
        cmovb rdi, rax
        mov qword[rbp - 64], rdi
        lea rax, [mask+8]
        lea r15, [bitmap+8]
        cmovb r15, rax
        xor r12d, r12d
        xor esi, esi
        mov qword[rbp - 72], rdx
        call memset
        mov r11d, dword[rbp - 44]
        mov rax, qword[rbp - 64]
        mov dword[rax], r14d
        mov dword[rax + 4], 9
        or r13d, -16777216
        mov eax, r11d
        lea rcx, [game_font]
        xor edx, edx
tiles_LBB16_1:
        cmp rdx, rax
        je tiles_LBB16_11
        mov rsi, r12
        xor edi, edi
tiles_LBB16_3:
        cmp rdi, 9
        je tiles_LBB16_4
        movzx r8d, byte[rbx + rdx]
        lea r8, [r8 + 8*r8]
        add r8, rcx
        movzx r8d, byte[rdi + r8 - 288]
        xor r9d, r9d
tiles_LBB16_6:
        cmp r9, 6
        je tiles_LBB16_7
        bt r8d, r9d
        jae tiles_LBB16_10
        lea r10d, [rsi + r9]
        mov dword[r15 + 4*r10], r13d
tiles_LBB16_10:
        inc r9
        jmp tiles_LBB16_6
tiles_LBB16_7:
        inc rdi
        add rsi, r14
        jmp tiles_LBB16_3
tiles_LBB16_4:
        inc rdx
        add r12, 6
        jmp tiles_LBB16_1
tiles_LBB16_11:
        mov rdx, qword[rbp - 56]
        movsx eax, word[rdx + 4]
        imul ecx, r11d, 131060
        add ecx, eax
        shr ecx, 1
        movzx eax, word[rdx]
        sub ax, word[canvas]
        movzx esi, word[rdx + 2]
        add eax, ecx
        mov dword[rbp - 44], eax
        movsx eax, word[rdx + 6]
        add eax, -18
        push 2
        pop rcx
        cdq
        idiv ecx
        sub si, word[canvas+2]
        lea ecx, [rsi + rax]
        mov qword[rbp - 88], rcx
        add eax, esi
        inc eax
        mov qword[rbp - 80], rax
        xor r11d, r11d
        xor r8d, r8d
tiles_LBB16_12:
        cmp r8d, 9
        je tiles_LBB16_19
        mov rax, qword[rbp - 88]
        lea r9d, [rax + 2*r8]
        mov ecx, 65535
        and r9d, ecx
        mov rax, qword[rbp - 80]
        lea r10d, [rax + 2*r8]
        and r10d, ecx
        mov dword[rbp - 56], r11d
        mov rbx, r14
        mov eax, dword[rbp - 44]
        mov r12d, eax
tiles_LBB16_14:
        sub rbx, 1
        jb tiles_LBB16_18
        mov ecx, r11d
        mov r13d, dword[r15 + 4*rcx]
        cmp r13d, 16777216
        jb tiles_LBB16_17
        mov rax, qword[canvas+8]
        movzx edx, r12w
        movsx ecx, word[canvas+4]
        imul ecx, r9d
        add ecx, edx
        lea rdi, [rcx + 2*rcx]
        mov ecx, r13d
        shr ecx, 16
        mov byte[rax + rdi + 2], cl
        mov word[rax + rdi], r13w
        mov rax, qword[canvas+8]
        lea edi, [r12 + 1]
        movzx edi, di
        movsx esi, word[canvas+4]
        imul esi, r9d
        add esi, edi
        lea rsi, [rsi + 2*rsi]
        mov byte[rax + rsi + 2], cl
        mov word[rax + rsi], r13w
        mov rax, qword[canvas+8]
        movsx esi, word[canvas+4]
        imul esi, r10d
        add esi, edx
        lea rdx, [rsi + 2*rsi]
        mov byte[rax + rdx + 2], cl
        mov word[rax + rdx], r13w
        mov rax, qword[canvas+8]
        movsx edx, word[canvas+4]
        imul edx, r10d
        add edx, edi
        lea rdx, [rdx + 2*rdx]
        mov byte[rax + rdx + 2], cl
        mov word[rax + rdx], r13w
tiles_LBB16_17:
        add r12d, 2
        inc r11d
        jmp tiles_LBB16_14
tiles_LBB16_18:
        inc r8d
        mov r11d, dword[rbp - 56]
        add r11d, r14d
        jmp tiles_LBB16_12
tiles_LBB16_19:
        mov rdi, qword[rbp - 64]
        xor esi, esi
        mov rdx, qword[rbp - 72]
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp memset
canvas_draw_value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov ebx, edx
        mov r14, rdi
        xorps xmm0, xmm0
        lea r15, [rbp - 48]
        movaps dqword[r15], xmm0
        push 1
        pop rdx
        mov edi, esi
        mov rsi, r15
        call decimal
        mov rdi, r15
        call strlen
        mov rdi, r14
        mov rsi, r15
        mov edx, eax
        mov ecx, ebx
        call canvas_draw_text
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
canvas_paint:
        mov rax, qword[canvas+8]
        test rax, rax
        je tiles_LBB18_8
        push rbp
        mov rbp, rsp
        push rbx
        movsx rcx, word[canvas]
        movsx rdx, word[canvas+2]
        movsx rsi, word[canvas+4]
        movsx rdi, word[canvas+6]
        add rdi, rdx
        add rsi, rcx
        imul r8, rdx, 1600
        lea r9, [r8 + 4*rcx]
        lea r8, [frame]
        add r8, r9
tiles_LBB18_2:
        cmp rdx, rdi
        jge tiles_LBB18_7
        mov r9, r8
        mov r10, rcx
tiles_LBB18_4:
        cmp r10, rsi
        jge tiles_LBB18_5
        movzx r11d, word[rax]
        movzx ebx, byte[rax + 2]
        shl ebx, 16
        or ebx, r11d
        mov dword[r9], ebx
        inc r10
        add rax, 3
        add r9, 4
        jmp tiles_LBB18_4
tiles_LBB18_5:
        inc rdx
        add r8, 1600
        jmp tiles_LBB18_2
tiles_LBB18_7:
        mov byte[dirty], 1
        pop rbx
        pop rbp
tiles_LBB18_8:
        ret
tile_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 8]
        test eax, eax
        je tiles_LBB19_32
        mov r14d, 7827045
        cmp eax, 2
        je tiles_LBB19_2
        cmp eax, 2048
        je tiles_LBB19_22
        cmp eax, 8
        je tiles_LBB19_14
        cmp eax, 16
        je tiles_LBB19_15
        cmp eax, 32
        je tiles_LBB19_16
        cmp eax, 64
        je tiles_LBB19_17
        cmp eax, 128
        je tiles_LBB19_18
        cmp eax, 256
        je tiles_LBB19_19
        cmp eax, 512
        je tiles_LBB19_20
        cmp eax, 1024
        je tiles_LBB19_21
        cmp eax, 4
        jne tiles_LBB19_23
        mov r15d, 15589576
        jmp tiles_LBB19_25
tiles_LBB19_15:
        mov r15d, 16094563
        jmp tiles_LBB19_24
tiles_LBB19_19:
        mov r15d, 15584353
        jmp tiles_LBB19_24
tiles_LBB19_2:
        mov r15d, 15656154
        jmp tiles_LBB19_25
tiles_LBB19_17:
        mov r15d, 16145979
        jmp tiles_LBB19_24
tiles_LBB19_20:
        mov r15d, 15583312
        jmp tiles_LBB19_24
tiles_LBB19_21:
        mov r15d, 15582527
        jmp tiles_LBB19_24
tiles_LBB19_18:
        mov r15d, 15585138
        jmp tiles_LBB19_24
tiles_LBB19_14:
        mov r15d, 15905145
        jmp tiles_LBB19_24
tiles_LBB19_16:
        mov r15d, 16153695
        jmp tiles_LBB19_24
tiles_LBB19_22:
        mov r15d, 15581742
        jmp tiles_LBB19_24
tiles_LBB19_23:
        mov r15d, 3947058
tiles_LBB19_24:
        mov r14d, 16381682
tiles_LBB19_25:
        lea r12, [rbx + 16]
        movzx edx, word[rbx + 14]
        mov rdi, rbx
        mov rsi, r12
        call rect_transform
        test al, al
        je tiles_LBB19_27
        mov byte[rbx + 12], 0
tiles_LBB19_27:
        mov rdi, rbx
        mov esi, r15d
        call canvas_draw_rect
        mov esi, dword[rbx + 8]
        mov rdi, rbx
        mov edx, r14d
        call canvas_draw_value
        cmp byte[rbx + 24], 0
        je tiles_LBB19_32
        lea r13, [rbx + 26]
        movzx edx, word[rbx + 14]
        mov rdi, r13
        mov rsi, r12
        call rect_transform
        test al, al
        je tiles_LBB19_31
        cmp byte[rbx + 12], 0
        jne tiles_LBB19_31
        mov byte[rbx + 12], 1
        mov byte[rbx + 24], 0
        shl dword[rbx + 8], 1
tiles_LBB19_31:
        mov rdi, r13
        mov esi, r15d
        call canvas_draw_rect
        mov esi, dword[rbx + 8]
        mov rdi, r13
        mov edx, r14d
        call canvas_draw_value
tiles_LBB19_32:
        mov al, byte[rbx + 12]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tile_mergeable:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je tiles_LBB20_1
        xor eax, eax
        test rsi, rsi
        je tiles_LBB20_6
        cmp byte[rdi + 24], 0
        jne tiles_LBB20_6
        cmp byte[rsi + 24], 0
        je tiles_LBB20_5
tiles_LBB20_1:
        xor eax, eax
tiles_LBB20_6:
        pop rbp
        ret
tiles_LBB20_5:
        mov eax, dword[rdi + 8]
        cmp eax, dword[rsi + 8]
        sete al
        jmp tiles_LBB20_6
board_index:
        push rbp
        mov rbp, rsp
        lea eax, [rsi + 4*rdi]
        pop rbp
        ret
board_position:
        push rbp
        mov rbp, rsp
        mov eax, edi
        shl eax, 14
        or eax, edi
        and eax, 1073676291
        pop rbp
        ret
position2cell:
        push rbp
        mov rbp, rsp
        mov eax, dword[board]
        movzx ecx, word[base_cell+4]
        lea edx, [rcx + 10]
        imul edx, edi
        add eax, edx
        add eax, 10
        movzx edx, word[board+2]
        shr edi, 16
        movzx esi, word[base_cell+6]
        lea r8d, [rsi + 10]
        imul r8d, edi
        add r8d, edx
        shl r8d, 16
        shl rsi, 48
        shl rcx, 32
        or rcx, rsi
        add r8d, 655360
        movzx eax, ax
        or rax, rcx
        or rax, r8
        pop rbp
        ret
board_init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov rbx, rdi
        xor r14d, r14d
        push 13
        pop rdi
        mov esi, 164
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov dword[random_state], eax
        movsx eax, word[rbx + 4]
        add eax, -50
        push 4
        pop rcx
        cdq
        idiv ecx
        mov word[base_cell+4], ax
        mov word[base_cell+6], ax
        and dword[null_tile+8], 0
        mov byte[null_tile+12], r14b
        and dword[board+748], 0
        mov word[null_tile+14], 15
        mov byte[null_tile+24], r14b
        mov rax, qword[rbx]
        mov qword[board], rax
        mov rdi, rbx
        call canvas_init
        mov edi, 12299680
        call canvas_fill
        lea rbx, [board+136]
        lea r15, [board]
tiles_LBB24_1:
        cmp r14, 16
        je tiles_LBB24_3
        mov eax, r14d
        shl eax, 14
        and eax, 1073676288
        mov edi, r14d
        and edi, 3
        or edi, eax
        call position2cell
        mov qword[r15 + 8*r14 + 8], rax
        movups xmm0, dqword[null_tile]
        movups dqword[rbx], xmm0
        movups xmm0, dqword[null_tile+16]
        movups dqword[rbx + 16], xmm0
        mov eax, dword[null_tile+32]
        mov dword[rbx + 32], eax
        inc r14
        add rbx, 36
        jmp tiles_LBB24_1
tiles_LBB24_3:
        cmp byte[board_need_config], 0
        je tiles_LBB24_11
        mov byte[board_need_config], 0
        xorps xmm0, xmm0
        lea rdi, [rbp - 96]
        movaps dqword[rdi + 48], xmm0
        movaps dqword[rdi + 32], xmm0
        movaps dqword[rdi + 16], xmm0
        movaps dqword[rdi], xmm0
        and qword[rdi + 64], 0
        call config_load
        test al, al
        je tiles_LBB24_11
        mov rax, qword[rbp - 96]
        mov qword[board+748], rax
        mov al, 1
        xor ebx, ebx
tiles_LBB24_6:
        cmp rbx, 16
        je tiles_LBB24_10
        mov edi, dword[rbp + 4*rbx - 88]
        test edi, edi
        je tiles_LBB24_9
        movzx esi, bx
        call board_add_tile
        xor eax, eax
tiles_LBB24_9:
        inc rbx
        jmp tiles_LBB24_6
tiles_LBB24_10:
        test al, al
        je tiles_LBB24_14
tiles_LBB24_11:
        mov bx, 2
tiles_LBB24_12:
        sub bx, 1
        jb tiles_LBB24_14
        call board_add_random_tile
        jmp tiles_LBB24_12
tiles_LBB24_14:
        call board_redraw
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
board_add_tile:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, esi
        imul rbx, rax, 36
        lea r14, [board]
        mov dword[rbx + r14 + 144], edi
        mov byte[rbx + r14 + 148], 1
        mov word[rbx + r14 + 150], 15
        mov edi, esi
        shl edi, 14
        or edi, esi
        and edi, 1073676291
        call position2cell
        mov qword[rbx + r14 + 152], rax
        movd xmm0, dword[base_cell+4]
        movdqa xmm1, xmm0
        psrlw xmm1, 15
        paddw xmm1, xmm0
        psraw xmm1, 1
        movd xmm0, eax
        pinsrw xmm0, word[rbx + r14 + 154], 1
        paddw xmm0, xmm1
        movd dword[rbx + r14 + 136], xmm0
        and dword[rbx + r14 + 140], 0
        pop rbx
        pop r14
        pop rbp
        ret
board_delete:
        push rbp
        mov rbp, rsp
        sub rsp, 80
        xorps xmm0, xmm0
        movups dqword[rbp - 16], xmm0
        movups dqword[rbp - 32], xmm0
        movups dqword[rbp - 48], xmm0
        movups dqword[rbp - 64], xmm0
        mov rax, qword[board+748]
        mov qword[rbp - 72], rax
        push 2
        pop rax
        lea rcx, [board+144]
tiles_LBB26_1:
        cmp rax, 18
        je tiles_LBB26_3
        mov edx, dword[rcx]
        mov dword[rbp + 4*rax - 72], edx
        inc rax
        add rcx, 36
        jmp tiles_LBB26_1
tiles_LBB26_3:
        lea rdi, [rbp - 72]
        call config_save
        add rsp, 80
        pop rbp
        ret
board_redraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 15
        pop rbx
        push 2
        pop r14
        lea r15, [board]
tiles_LBB27_1:
        mov edi, 12299680
        call canvas_fill
        xor r12d, r12d
tiles_LBB27_2:
        cmp r12, 128
        je tiles_LBB27_3
        lea rdi, [r12 + r15]
        add rdi, 8
        mov esi, 13484212
        call canvas_draw_rect
        add r12, 8
        jmp tiles_LBB27_2
tiles_LBB27_3:
        mov r13d, 136
        xor r12d, r12d
tiles_LBB27_4:
        cmp r13, 712
        je tiles_LBB27_6
        lea rdi, [r15 + r13]
        call tile_draw
        test al, al
        movzx eax, al
        movzx r12d, r12b
        cmovne r12d, eax
        add r13, 36
        jmp tiles_LBB27_4
tiles_LBB27_6:
        call canvas_paint
        test r12b, r12b
        je tiles_LBB27_8
        call present
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        jmp tiles_LBB27_1
tiles_LBB27_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
board_up:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        xorps xmm0, xmm0
        lea rdi, [rbp - 176]
        movaps dqword[rdi + 112], xmm0
        movaps dqword[rdi + 96], xmm0
        movaps dqword[rdi + 80], xmm0
        movaps dqword[rdi + 64], xmm0
        movaps dqword[rdi + 48], xmm0
        movaps dqword[rdi + 32], xmm0
        movaps dqword[rdi + 16], xmm0
        movaps dqword[rdi], xmm0
        call board_to_tempboard
        mov dword[rbp - 44], 0
        xor ebx, ebx
tiles_LBB28_1:
        cmp bx, 4
        je tiles_LBB28_16
        xor r14d, r14d
tiles_LBB28_3:
        cmp r14w, 3
        ja tiles_LBB28_15
        test r14w, r14w
        je tiles_LBB28_13
        lea eax, [4*r14]
        mov ecx, eax
        or ecx, ebx
        movzx r15d, cx
        mov r13, qword[rbp + 8*r15 - 176]
        test r13, r13
        je tiles_LBB28_14
        add eax, ebx
        add eax, -4
        movzx r12d, ax
        mov rsi, qword[rbp + 8*r12 - 176]
        test rsi, rsi
        je tiles_LBB28_7
        mov rdi, r13
        call tile_mergeable
        test al, al
        je tiles_LBB28_14
        mov eax, dword[r13 + 8]
        add eax, eax
        add eax, dword[board+748]
        mov dword[board+748], eax
        cmp eax, dword[board+752]
        jbe tiles_LBB28_11
        mov dword[board+752], eax
tiles_LBB28_11:
        lea rdi, [rbp - 176]
        mov esi, r15d
        mov edx, r12d
        call tempboard_merge_tile
        jmp tiles_LBB28_12
tiles_LBB28_7:
        mov qword[rbp + 8*r12 - 176], r13
        mov byte[r13 + 12], 1
        mov word[r13 + 14], 25
        and qword[rbp + 8*r15 - 176], 0
tiles_LBB28_12:
        mov al, 1
        mov dword[rbp - 44], eax
tiles_LBB28_13:
        xor r14d, r14d
tiles_LBB28_14:
        inc r14d
        jmp tiles_LBB28_3
tiles_LBB28_15:
        inc ebx
        jmp tiles_LBB28_1
tiles_LBB28_16:
        lea rdi, [rbp - 176]
        push 1
        pop rsi
        call board_from_tempboard
        mov eax, dword[rbp - 44]
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
board_to_tempboard:
        push rbp
        mov rbp, rsp
        lea rax, [board+136]
        xor ecx, ecx
tiles_LBB29_1:
        cmp rcx, 16
        je tiles_LBB29_5
        cmp dword[rax + 8], 0
        je tiles_LBB29_4
        mov qword[rdi + 8*rcx], rax
tiles_LBB29_4:
        inc rcx
        add rax, 36
        jmp tiles_LBB29_1
tiles_LBB29_5:
        pop rbp
        ret
tempboard_move_tile:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov rcx, qword[rdi + 8*rax]
        mov edx, edx
        mov qword[rdi + 8*rdx], rcx
        mov byte[rcx + 12], 1
        mov rcx, qword[rdi + 8*rdx]
        mov word[rcx + 14], 25
        and qword[rdi + 8*rax], 0
        pop rbp
        ret
tempboard_merge_tile:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov rcx, qword[rdi + 8*rax]
        mov sil, 1
        mov byte[rcx + 24], sil
        mov rcx, qword[rdi + 8*rax]
        mov edx, edx
        mov r8, qword[rdi + 8*rdx]
        mov r8, qword[r8]
        mov qword[rcx + 26], r8
        mov rcx, qword[rdi + 8*rax]
        mov qword[rdi + 8*rdx], rcx
        mov byte[rcx + 12], sil
        mov rcx, qword[rdi + 8*rdx]
        mov word[rcx + 14], 25
        and qword[rdi + 8*rax], 0
        pop rbp
        ret
board_from_tempboard:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        test esi, esi
        je tiles_LBB32_7
        lea r14, [board+136]
        xor r15d, r15d
tiles_LBB32_2:
        cmp r15, 16
        je tiles_LBB32_13
        mov rax, qword[rbx + 8*r15]
        test rax, rax
        je tiles_LBB32_5
        mov ecx, dword[rax + 32]
        mov dword[r14 + 32], ecx
        movups xmm0, dqword[rax]
        movups xmm1, dqword[rax + 16]
        movups dqword[r14 + 16], xmm1
        movups dqword[r14], xmm0
        mov eax, r15d
        shl eax, 14
        and eax, 1073676288
        mov edi, r15d
        and edi, 3
        or edi, eax
        call position2cell
        mov qword[r14 + 16], rax
        jmp tiles_LBB32_6
tiles_LBB32_5:
        mov eax, dword[null_tile+32]
        mov dword[r14 + 32], eax
        movups xmm0, dqword[null_tile+16]
        movups dqword[r14 + 16], xmm0
        movups xmm0, dqword[null_tile]
        movups dqword[r14], xmm0
tiles_LBB32_6:
        inc r15
        add r14, 36
        jmp tiles_LBB32_2
tiles_LBB32_7:
        push 15
        pop r14
        lea r15, [board]
tiles_LBB32_8:
        cmp r14, -1
        je tiles_LBB32_13
        movzx ecx, r14w
        imul r12, rcx, 36
        lea rax, [r12 + r15]
        add rax, 136
        mov ecx, ecx
        mov rcx, qword[rbx + 8*rcx]
        test rcx, rcx
        je tiles_LBB32_11
        mov edx, dword[rcx + 32]
        mov dword[rax + 32], edx
        movups xmm0, dqword[rcx]
        movups xmm1, dqword[rcx + 16]
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
        mov eax, r14d
        shl eax, 14
        and eax, 1073676288
        mov edi, r14d
        and edi, 3
        or edi, eax
        call position2cell
        mov qword[r12 + r15 + 152], rax
        jmp tiles_LBB32_12
tiles_LBB32_11:
        mov ecx, dword[null_tile+32]
        mov dword[rax + 32], ecx
        movups xmm0, dqword[null_tile+16]
        movups dqword[rax + 16], xmm0
        movups xmm0, dqword[null_tile]
        movups dqword[rax], xmm0
tiles_LBB32_12:
        dec r14
        jmp tiles_LBB32_8
tiles_LBB32_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
board_down:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        xorps xmm0, xmm0
        lea rdi, [rbp - 208]
        movaps dqword[rdi + 112], xmm0
        movaps dqword[rdi + 96], xmm0
        movaps dqword[rdi + 80], xmm0
        movaps dqword[rdi + 64], xmm0
        movaps dqword[rdi + 48], xmm0
        movaps dqword[rdi + 32], xmm0
        movaps dqword[rdi + 16], xmm0
        movaps dqword[rdi], xmm0
        call board_to_tempboard
        mov eax, 65520
        lea r13, [rbp - 80]
        xor ebx, ebx
        xor ecx, ecx
        mov qword[rbp - 48], rcx
        xor ecx, ecx
tiles_LBB33_1:
        cmp cx, 4
        je tiles_LBB33_16
        mov dword[rbp - 52], ecx
        mov qword[rbp - 72], rax
        neg rax
        mov qword[rbp - 64], rax
tiles_LBB33_3:
        mov r12w, 4
        xor r14d, r14d
tiles_LBB33_4:
        cmp r14w, -16
        je tiles_LBB33_15
        cmp r12w, 3
        ja tiles_LBB33_7
        lea eax, [rbx + r14]
        add eax, 12
        movzx eax, ax
        mov r15, qword[rbp + 8*rax - 208]
        test r15, r15
        je tiles_LBB33_7
        mov rsi, qword[r13 + 8*r14]
        test rsi, rsi
        je tiles_LBB33_9
        mov rdi, r15
        call tile_mergeable
        test al, al
        jne tiles_LBB33_12
tiles_LBB33_7:
        add r14, -4
        dec r12d
        jmp tiles_LBB33_4
tiles_LBB33_9:
        mov qword[r13 + 8*r14], r15
        mov byte[r15 + 12], 1
        mov word[r15 + 14], 25
        and qword[rbp + 8*rax - 208], 0
        jmp tiles_LBB33_10
tiles_LBB33_12:
        mov eax, dword[r15 + 8]
        add eax, eax
        add eax, dword[board+748]
        mov dword[board+748], eax
        cmp eax, dword[board+752]
        jbe tiles_LBB33_14
        mov dword[board+752], eax
tiles_LBB33_14:
        mov rax, qword[rbp - 64]
        lea rdx, [rax + r14]
        lea rsi, [rbx + r14]
        add rsi, 12
        mov eax, 65535
        and esi, eax
        and edx, eax
        lea rdi, [rbp - 208]
        call tempboard_merge_tile
tiles_LBB33_10:
        mov al, 1
        mov qword[rbp - 48], rax
        jmp tiles_LBB33_3
tiles_LBB33_15:
        mov ecx, dword[rbp - 52]
        inc ecx
        mov rax, qword[rbp - 72]
        dec rax
        add r13, 8
        inc rbx
        jmp tiles_LBB33_1
tiles_LBB33_16:
        lea rdi, [rbp - 208]
        xor esi, esi
        call board_from_tempboard
        mov rax, qword[rbp - 48]
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
board_left:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        xorps xmm0, xmm0
        lea rdi, [rbp - 192]
        movaps dqword[rdi + 112], xmm0
        movaps dqword[rdi + 96], xmm0
        movaps dqword[rdi + 80], xmm0
        movaps dqword[rdi + 64], xmm0
        movaps dqword[rdi + 48], xmm0
        movaps dqword[rdi + 32], xmm0
        movaps dqword[rdi + 16], xmm0
        movaps dqword[rdi], xmm0
        call board_to_tempboard
        mov dword[rbp - 44], 0
        xor eax, eax
tiles_LBB34_1:
        cmp ax, 4
        je tiles_LBB34_16
        lea ebx, [4*rax]
        mov qword[rbp - 56], rax
        lea eax, [4*rax - 1]
        mov qword[rbp - 64], rax
        xor r14d, r14d
tiles_LBB34_3:
        cmp r14w, 3
        ja tiles_LBB34_15
        test r14w, r14w
        je tiles_LBB34_13
        mov eax, r14d
        or eax, ebx
        movzx r15d, ax
        mov r13, qword[rbp + 8*r15 - 192]
        test r13, r13
        je tiles_LBB34_14
        mov rax, qword[rbp - 64]
        add eax, r14d
        movzx r12d, ax
        mov rsi, qword[rbp + 8*r12 - 192]
        test rsi, rsi
        je tiles_LBB34_7
        mov rdi, r13
        call tile_mergeable
        test al, al
        je tiles_LBB34_14
        mov eax, dword[r13 + 8]
        add eax, eax
        add eax, dword[board+748]
        mov dword[board+748], eax
        cmp eax, dword[board+752]
        jbe tiles_LBB34_11
        mov dword[board+752], eax
tiles_LBB34_11:
        lea rdi, [rbp - 192]
        mov esi, r15d
        mov edx, r12d
        call tempboard_merge_tile
        jmp tiles_LBB34_12
tiles_LBB34_7:
        mov qword[rbp + 8*r12 - 192], r13
        mov byte[r13 + 12], 1
        mov word[r13 + 14], 25
        and qword[rbp + 8*r15 - 192], 0
tiles_LBB34_12:
        mov al, 1
        mov dword[rbp - 44], eax
tiles_LBB34_13:
        xor r14d, r14d
tiles_LBB34_14:
        inc r14d
        jmp tiles_LBB34_3
tiles_LBB34_15:
        mov rax, qword[rbp - 56]
        inc eax
        jmp tiles_LBB34_1
tiles_LBB34_16:
        lea rdi, [rbp - 192]
        push 1
        pop rsi
        call board_from_tempboard
        mov eax, dword[rbp - 44]
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
board_right:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        xorps xmm0, xmm0
        lea r12, [rbp - 160]
        movaps dqword[r12 + 80], xmm0
        movaps dqword[r12 + 64], xmm0
        movaps dqword[r12 + 48], xmm0
        movaps dqword[r12 + 32], xmm0
        movaps dqword[r12 + 16], xmm0
        movaps dqword[r12], xmm0
        movaps dqword[r12 - 16], xmm0
        movaps dqword[r12 - 32], xmm0
        lea rdi, [rbp - 192]
        call board_to_tempboard
        mov r13d, 65532
        xor ebx, ebx
        xor eax, eax
        mov qword[rbp - 48], rax
        xor eax, eax
tiles_LBB35_1:
        cmp ax, 4
        je tiles_LBB35_16
        mov dword[rbp - 52], eax
        mov qword[rbp - 64], r13
        neg r13
tiles_LBB35_3:
        xor r14d, r14d
tiles_LBB35_4:
        cmp r14w, -4
        je tiles_LBB35_15
        lea rax, [r14 + 4]
        cmp ax, 3
        ja tiles_LBB35_7
        lea eax, [rbx + r14]
        add eax, 3
        movzx eax, ax
        mov r15, qword[rbp + 8*rax - 192]
        test r15, r15
        je tiles_LBB35_7
        mov rsi, qword[r12 + 8*r14]
        test rsi, rsi
        je tiles_LBB35_9
        mov rdi, r15
        call tile_mergeable
        test al, al
        jne tiles_LBB35_12
tiles_LBB35_7:
        dec r14
        jmp tiles_LBB35_4
tiles_LBB35_9:
        mov qword[r12 + 8*r14], r15
        mov byte[r15 + 12], 1
        mov word[r15 + 14], 25
        and qword[rbp + 8*rax - 192], 0
        jmp tiles_LBB35_10
tiles_LBB35_12:
        mov eax, dword[r15 + 8]
        add eax, eax
        add eax, dword[board+748]
        mov dword[board+748], eax
        cmp eax, dword[board+752]
        jbe tiles_LBB35_14
        mov dword[board+752], eax
tiles_LBB35_14:
        lea rdx, [r14 + r13]
        lea rsi, [rbx + r14]
        add rsi, 3
        mov eax, 65535
        and esi, eax
        and edx, eax
        lea rdi, [rbp - 192]
        call tempboard_merge_tile
tiles_LBB35_10:
        mov al, 1
        mov qword[rbp - 48], rax
        jmp tiles_LBB35_3
tiles_LBB35_15:
        mov eax, dword[rbp - 52]
        inc eax
        mov r13, qword[rbp - 64]
        add r13, -4
        add r12, 32
        add rbx, 4
        jmp tiles_LBB35_1
tiles_LBB35_16:
        lea rdi, [rbp - 192]
        xor esi, esi
        call board_from_tempboard
        mov rax, qword[rbp - 48]
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
board_add_random_tile:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call board_update_empty_info
        movzx edi, word[board+744]
        test edi, edi
        je tiles_LBB36_1
        call random_u32
        movzx eax, ax
        lea rcx, [board]
        movzx ebx, word[rcx + 2*rax + 712]
        push 10
        pop rdi
        call random_u32
        xor ecx, ecx
        cmp eax, 9
        setae cl
        lea edi, [2*rcx + 2]
        mov esi, ebx
        call board_add_tile
        mov al, byte[board+744]
        jmp tiles_LBB36_3
tiles_LBB36_1:
        xor eax, eax
tiles_LBB36_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 8
tiles_LCPI37_0:
        dq 0x41dfffffffc00000
random_u32:
        push rbp
        mov rbp, rsp
        imul eax, dword[random_state], 1664525
        add eax, 1013904223
        mov dword[random_state], eax
        shr eax, 1
        xor ecx, ecx
        cmp eax, 2147483647
        cmovne ecx, eax
        cvtsi2sd xmm0, ecx
        divsd xmm0, qword[tiles_LCPI37_0]
        mov eax, edi
        cvtsi2sd xmm1, rax
        mulsd xmm1, xmm0
        cvttsd2si rax, xmm1
        pop rbp
        ret
board_has_moves:
        push rbp
        mov rbp, rsp
        lea rcx, [board+180]
        lea rdx, [board+288]
        xor esi, esi
tiles_LBB38_1:
        cmp rsi, 4
        je tiles_LBB38_2
        xor edi, edi
tiles_LBB38_5:
        cmp rdi, 144
        je tiles_LBB38_15
        mov r8d, dword[rcx + rdi - 36]
        mov al, 1
        test r8d, r8d
        je tiles_LBB38_3
        cmp rdi, 108
        je tiles_LBB38_10
        mov r9d, dword[rcx + rdi]
        test r9d, r9d
        je tiles_LBB38_3
        cmp r8d, r9d
        je tiles_LBB38_3
tiles_LBB38_10:
        mov r8d, dword[rdx + 4*rdi - 144]
        test r8d, r8d
        je tiles_LBB38_3
        cmp rdi, 108
        je tiles_LBB38_14
        mov r9d, dword[rdx + 4*rdi]
        test r9d, r9d
        je tiles_LBB38_3
        cmp r8d, r9d
        je tiles_LBB38_3
tiles_LBB38_14:
        add rdi, 36
        jmp tiles_LBB38_5
tiles_LBB38_15:
        inc rsi
        add rcx, 144
        add rdx, 36
        jmp tiles_LBB38_1
tiles_LBB38_2:
        xor eax, eax
tiles_LBB38_3:
        pop rbp
        ret
board_score:
        push rbp
        mov rbp, rsp
        mov eax, dword[board+748]
        pop rbp
        ret
board_highscore:
        push rbp
        mov rbp, rsp
        mov eax, dword[board+752]
        pop rbp
        ret
board_update_empty_info:
        push rbp
        mov rbp, rsp
        and word[board+744], 0
        lea rax, [board+144]
        xor edx, edx
        lea rcx, [board]
        xor esi, esi
tiles_LBB41_1:
        cmp rsi, 16
        je tiles_LBB41_5
        cmp dword[rax], 0
        jne tiles_LBB41_4
        movzx edx, dx
        mov word[rcx + 2*rdx + 712], si
        mov edx, dword[board+744]
        inc edx
        mov word[board+744], dx
tiles_LBB41_4:
        inc rsi
        add rax, 36
        jmp tiles_LBB41_1
tiles_LBB41_5:
        pop rbp
        ret
game_draw_ui:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        lea rbx, [game]
        movsx edi, word[game]
        movsx esi, word[game+2]
        movsx edx, word[game+4]
        movsx ecx, word[game+6]
        mov r8d, 12299680
        call __menuet__bar
        lea rsi, [tiles_L_str]
        push 7
        pop rdx
        mov rdi, rbx
        mov ecx, 16447727
        xor r8d, r8d
        call rect_draw_text
        lea rbx, [game+8]
        mov rdi, rbx
        mov esi, 12299680
        call rect_draw
        mov esi, dword[board+752]
        mov rdi, rbx
        mov edx, 16447727
        xor ecx, ecx
        call rect_draw_value
        lea rbx, [game+16]
        mov rdi, rbx
        mov esi, 12299680
        call rect_draw
        mov esi, dword[board+748]
        mov rdi, rbx
        mov edx, 16447727
        xor ecx, ecx
        call rect_draw_value
        cmp byte[game+32], 0
        je tiles_LBB42_2
        lea rdi, [game+24]
        mov esi, 12299680
        call rect_draw
        movzx eax, word[game+24]
        lea rbx, [rbp - 24]
        mov word[rbx], ax
        movzx r14d, word[game+26]
        lea eax, [r14 + 18]
        mov word[rbx + 2], ax
        movzx eax, word[game+28]
        mov word[rbx + 4], ax
        mov word[rbx + 6], 18
        lea rsi, [tiles_L_str_1]
        push 22
        pop rdx
        mov rdi, rbx
        mov ecx, 16777215
        xor r8d, r8d
        call rect_draw_text
        lea eax, [r14 + 36]
        mov word[rbx + 2], ax
        lea rsi, [tiles_L_str_2]
        push 13
        pop rdx
        mov rdi, rbx
        mov ecx, 16777215
        xor r8d, r8d
        call rect_draw_text
        add r14d, 54
        mov word[rbx + 2], r14w
        lea rsi, [tiles_L_str_3]
        push 9
        pop rdx
        mov rdi, rbx
        mov ecx, 16777215
        xor r8d, r8d
        call rect_draw_text
tiles_LBB42_2:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
tiles_LCPI43_0:
        dw 42
        dw 4
        dw 98
        dw 21
        dw 150
        dw 4
        dw 98
        dw 21
game_init:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov byte[game+32], 0
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        movzx ecx, ax
        mov esi, eax
        shr esi, 16
        mov r8d, -400
        add ecx, r8d
        push 2
        pop r9
        mov eax, ecx
        cdq
        idiv r9d
        mov edi, eax
        add esi, r8d
        mov eax, esi
        cdq
        idiv r9d
        mov esi, eax
        call define_window
        mov rax, 88947449852198954
        lea rbx, [rbp - 16]
        mov qword[rbx], rax
        mov rdi, rbx
        call board_init
        movaps xmm0, dqword[tiles_LCPI43_0]
        movaps dqword[game], xmm0
        mov rax, 5911395417981186
        mov qword[game+16], rax
        mov rax, 44473724932259961
        mov qword[rbx], rax
        mov qword[game+24], rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_draw_ui
define_window:
        cmp byte[placed], 0
        jne tiles_LBB44_2
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14d, edi
        lea r15, [header]
        mov rdi, r15
        call strlen
        push 13
        pop r12
        push 35
        pop rsi
        mov rdi, r12
        mov rdx, r15
        mov rcx, rax
        xor r8d, r8d
        call k64_call
        shl ebx, 16
        or ebx, r14d
        movsxd rcx, ebx
        push 31
        pop rsi
        mov edx, 24641936
        mov rdi, r12
        xor r8d, r8d
        call k64_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r12
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov byte[placed], 1
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
tiles_LBB44_2:
        xor edi, edi
        xor esi, esi
        mov edx, 400
        mov ecx, 376
        mov r8d, 16447727
        jmp __menuet__bar
game_exit:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp board_delete
game_redraw:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        call define_window
        call game_draw_ui
        pop rbp
        jmp board_redraw
game_move_up:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call board_up
        test al, al
        je tiles_LBB47_5
        call board_redraw
        call board_add_random_tile
        mov ebx, eax
        call board_redraw
        test bl, bl
        je tiles_LBB47_2
        call board_has_moves
        xor al, 1
        jmp tiles_LBB47_4
tiles_LBB47_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
tiles_LBB47_2:
        mov al, 1
tiles_LBB47_4:
        mov byte[game+32], al
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_draw_ui
game_move_down:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call board_down
        test al, al
        je tiles_LBB48_5
        call board_redraw
        call board_add_random_tile
        mov ebx, eax
        call board_redraw
        test bl, bl
        je tiles_LBB48_2
        call board_has_moves
        xor al, 1
        jmp tiles_LBB48_4
tiles_LBB48_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
tiles_LBB48_2:
        mov al, 1
tiles_LBB48_4:
        mov byte[game+32], al
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_draw_ui
game_move_left:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call board_left
        test al, al
        je tiles_LBB49_5
        call board_redraw
        call board_add_random_tile
        mov ebx, eax
        call board_redraw
        test bl, bl
        je tiles_LBB49_2
        call board_has_moves
        xor al, 1
        jmp tiles_LBB49_4
tiles_LBB49_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
tiles_LBB49_2:
        mov al, 1
tiles_LBB49_4:
        mov byte[game+32], al
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_draw_ui
game_move_right:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call board_right
        test al, al
        je tiles_LBB50_5
        call board_redraw
        call board_add_random_tile
        mov ebx, eax
        call board_redraw
        test bl, bl
        je tiles_LBB50_2
        call board_has_moves
        xor al, 1
        jmp tiles_LBB50_4
tiles_LBB50_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
tiles_LBB50_2:
        mov al, 1
tiles_LBB50_4:
        mov byte[game+32], al
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_draw_ui
game_loop:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        call game_init
        push 2
        pop rbx
        push 15
        pop r13
        push -1
        pop r14
        mov r15, -9223372036854775792
tiles_LBB51_1:
        cmp byte[dirty], 1
        jne tiles_LBB51_9
        call board_has_moves
        test al, al
        jne tiles_LBB51_4
        mov byte[game+32], 1
        call game_draw_ui
tiles_LBB51_4:
        mov rax, qword[board+748]
        mov qword[rbp - 112], rax
        lea rax, [board+144]
        mov rcx, rbx
tiles_LBB51_5:
        cmp rcx, 18
        je tiles_LBB51_6
        mov edx, dword[rax]
        mov dword[rbp + 4*rcx - 112], edx
        inc rcx
        add rax, 36
        jmp tiles_LBB51_5
tiles_LBB51_6:
        lea rdi, [rbp - 112]
        call config_save
        xor edi, edi
        mov esi, 348
        mov edx, 400
        push 28
        pop rcx
        mov r8d, 16447727
        call __menuet__bar
        cmp dword[save_failed], 0
        je tiles_LBB51_8
        lea r12, [tiles_L_str_6]
        mov rdi, r12
        call strlen
        push 65
        pop rdi
        mov esi, 352
        mov edx, 7827045
        mov rcx, r12
        mov r8d, eax
        call __menuet__write_text
tiles_LBB51_8:
        call present
tiles_LBB51_9:
        mov esi, 2067
        mov rdi, r13
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov dword[pending_button], 1
        test rax, r15
        jne tiles_LBB51_34
        mov r12, rax
        test r12b, 1
        je tiles_LBB51_15
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        cmp dl, 1
        je tiles_LBB51_33
        movzx eax, dl
        cmp eax, 19
        je tiles_LBB51_31
        test dl, dl
        jns tiles_LBB51_15
        cmp byte[game+32], 0
        je tiles_LBB51_23
tiles_LBB51_15:
        test r12b, 2
        je tiles_LBB51_21
        mov esi, 1129074260
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        bt edx, 8
        jb tiles_LBB51_17
tiles_LBB51_21:
        bt r12d, 11
        jae tiles_LBB51_9
        jmp tiles_LBB51_22
tiles_LBB51_17:
        movzx ecx, ax
        movsx edx, word[game]
        cmp ecx, edx
        jl tiles_LBB51_21
        movsx esi, word[game+4]
        add edx, esi
        cmp ecx, edx
        jge tiles_LBB51_21
        shr eax, 16
        movsx ecx, word[game+2]
        cmp eax, ecx
        jl tiles_LBB51_21
        movsx edx, word[game+6]
        add edx, ecx
        cmp eax, edx
        jge tiles_LBB51_21
tiles_LBB51_31:
        mov dword[pending_button], 255
        jmp tiles_LBB51_32
tiles_LBB51_22:
        call game_redraw
        jmp tiles_LBB51_1
tiles_LBB51_33:
        cmp dword[pending_button], 255
        jne tiles_LBB51_34
tiles_LBB51_32:
        call game_init
        jmp tiles_LBB51_1
tiles_LBB51_23:
        cmp dl, -48
        je tiles_LBB51_28
        movzx eax, dl
        cmp eax, 203
        je tiles_LBB51_29
        cmp eax, 205
        je tiles_LBB51_30
        cmp eax, 200
        jne tiles_LBB51_1
        call game_move_up
        jmp tiles_LBB51_1
tiles_LBB51_29:
        call game_move_left
        jmp tiles_LBB51_1
tiles_LBB51_30:
        call game_move_right
        jmp tiles_LBB51_1
tiles_LBB51_28:
        call game_move_down
        jmp tiles_LBB51_1
tiles_LBB51_34:
        call board_delete
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
main:
        push rbp
        mov rbp, rsp
        call game_loop
        xor eax, eax
        pop rbp
        ret
present:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        and qword[rsp], 0
        lea rsi, [frame]
        push 1
        pop rdi
        mov edx, 192
        mov ecx, 224
        mov r8d, 400
        mov r9d, 376
        call k64_call6
        mov byte[dirty], 0
        add rsp, 16
        pop rbp
        ret
tiles_L_str:
        db 82,101,115,116,97,114,116,0
tiles_L_str_1:
        db 73,116,32,108,111,111,107,115,32,108,105,107,101,32,116,104,101,114,101,32,105,115,0
tiles_L_str_2:
        db 110,111,32,109,111,114,101,32,109,111,118,101,115,0
tiles_L_str_3:
        db 97,118,97,105,108,97,98,108,101,0
header:
        db 50,48,52,56,0
tiles_L_str_4:
        db 47,83,89,83,0
tiles_L_str_5:
        db 47,83,89,83,47,71,65,77,69,83,0
        align 16
game_font:
        db 9 dup 0
        db 4,4,4,4,4,0,4,0,0
        db 10,10,0,0,0,0,0,0,0
        db 10,10,31,10,31,10,10,0,0
        db 4,4,30,5,14,20,15,4,4
        db 0,3,19,8,4,2,25,24,0
        db 6,9,5,2,21,9,22,0,0
        db 4,4,0,0,0,0,0,0,0
        db 8,4,4,4,4,4,8,0,0
        db 2,4,4,4,4,4,2,0,0
        db 0,4,21,14,21,4,0,0,0
        db 0,4,4,31,4,4,0,0,0
        db 0,0,0,0,0,6,4,2,0
        db 0,0,0,31,0,0,0,0,0
        db 0,0,0,0,0,6,6,0,0
        db 16,16,8,8,4,4,2,2,0
        db 14,17,25,21,19,17,14,0,0
        db 4,6,4,4,4,4,4,0,0
        db 14,17,16,14,1,1,31,0,0
        db 14,17,16,12,16,17,14,0,0
        db 16,24,20,18,30,16,16,0,0
        db 31,1,1,15,16,17,14,0,0
        db 14,17,1,15,17,17,14,0,0
        db 31,16,8,4,2,2,2,0,0
        db 14,17,17,14,17,17,14,0,0
        db 14,17,17,30,16,17,14,0,0
        db 0,6,6,0,0,6,6,0,0
        db 0,6,6,0,0,6,4,2,0
        db 16,8,4,2,4,8,16,0,0
        db 0,0,31,0,31,0,0,0,0
        db 1,2,4,8,4,2,1,0,0
        db 14,17,8,4,4,0,4,0,0
        db 14,17,25,21,25,1,14,0,0
        db 4,10,17,17,31,17,17,0,0
        db 15,17,17,15,17,17,15,0,0
        db 14,17,1,1,1,17,14,0,0
        db 7,9,17,17,17,9,7,0,0
        db 31,1,1,15,1,1,31,0,0
        db 31,1,1,15,1,1,1,0,0
        db 14,17,1,25,17,25,22,0,0
        db 17,17,17,31,17,17,17,0,0
        db 14,4,4,4,4,4,14,0,0
        db 24,16,16,16,17,17,14,0,0
        db 17,9,5,3,5,9,17,0,0
        db 1,1,1,1,1,1,31,0,0
        db 17,27,21,21,17,17,17,0,0
        db 17,19,19,21,25,25,17,0,0
        db 14,17,17,17,17,17,14,0,0
        db 15,17,17,15,1,1,1,0,0
        db 14,17,17,17,17,17,14,16,0
        db 15,17,17,15,5,9,17,0,0
        db 14,17,1,14,16,17,14,0,0
        db 31,4,4,4,4,4,4,0,0
        db 17,17,17,17,17,17,14,0,0
        db 17,17,17,10,10,4,4,0,0
        db 17,17,17,21,21,27,17,0,0
        db 17,17,10,4,10,17,17,0,0
        db 17,17,10,4,4,4,4,0,0
        db 31,16,8,4,2,1,31,0,0
        db 14,2,2,2,2,2,14,0,0
        db 2,2,4,4,8,8,16,16,0
        db 14,8,8,8,8,8,14,0,0
        db 4,10,17,0,0,0,0,0,0
        db 0,0,0,0,0,0,0,31,0
        db 4,8,0,0,0,0,0,0,0
        db 0,0,14,16,30,17,30,0,0
        db 1,1,15,17,17,17,15,0,0
        db 0,0,30,1,1,1,30,0,0
        db 16,16,30,17,17,17,30,0,0
        db 0,0,14,17,31,1,14,0,0
        db 24,4,4,14,4,4,4,0,0
        db 0,0,30,17,17,17,30,16,14
        db 2,2,14,18,18,18,18,0,0
        db 4,0,6,4,4,4,14,0,0
        db 8,0,12,8,8,8,8,8,6
        db 2,2,18,10,6,10,18,0,0
        db 6,4,4,4,4,4,14,0,0
        db 0,0,11,21,21,21,17,0,0
        db 0,0,13,19,17,17,17,0,0
        db 0,0,14,17,17,17,14,0,0
        db 0,0,15,17,17,17,15,1,1
        db 0,0,30,17,17,17,30,16,16
        db 0,0,26,6,2,2,2,0,0
        db 0,0,30,1,14,16,15,0,0
        db 4,4,14,4,4,4,24,0,0
        db 0,0,17,17,17,25,22,0,0
        db 0,0,17,17,10,10,4,0,0
        db 0,0,17,21,21,21,10,0,0
        db 0,0,17,10,4,10,17,0,0
        db 0,0,17,17,17,30,16,8,6
        db 0,0,31,8,4,2,31,0,0
        db 8,4,4,2,4,4,8,0,0
        db 4,4,4,4,4,4,4,0,0
        db 2,4,4,8,4,4,2,0,0
        db 0,0,2,21,8,0,0,0,0
tiles_L_str_6:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,47,83,89,83,47,71,65,77,69,83,47,50,48,52,56,46,68,65,84,0
align 16
tiles_initial:
        align 16
        path = tiles_rw + ($ - tiles_initial)
        db 47,115,121,115,47,103,97,109,101,115,47,50,48,52,56,46,100,97,116,0
        board_need_config = tiles_rw + ($ - tiles_initial)
        db 1
tiles_initial_end:
align 8
tiles_constructors:
tiles_constructors_end:
virtual at game_bss
        align 8
canvas:
        rb 16
        align 2
base_cell:
        rb 8
        align 4
null_tile:
        rb 36
        align 8
board:
        rb 756
        align 4
random_state:
        rb 4
        align 16
game:
        rb 34
        align 16
mask:
        rb 2168
        align 16
bitmap:
        rb 451200
        align 4
previous:
        rb 72
        align 4
have_previous:
        rb 1
        align 4
save_failed:
        rb 4
        align 16
frame:
        rb 601600
        align 4
dirty:
        rb 1
        align 4
placed:
        rb 1
        align 4
pending_button:
        rb 4
align 16
tiles_rw:
        rb tiles_initial_end - tiles_initial
end virtual
