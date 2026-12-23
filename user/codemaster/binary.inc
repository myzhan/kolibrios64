; Generated native x86-64 assembly.
run_game:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[assets], rdi
        call clock_ticks
        mov rbx, rax
        xor r15d, r15d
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
        call init
        call clock_ticks
        mov r14, rax
        add r14, 400
        push 1
        pop rsi
        push 4
        pop r13
        push 48
        pop rbx
        mov dword[rbp - 48], 0
        mov dword[rbp - 44], 0
cm_LBB0_1:
        test esi, esi
        sete al
        mov r12d, r15d
cm_LBB0_2:
        mov dword[rbp - 60], r12d
cm_LBB0_3:
        test al, 1
        jne cm_LBB0_12
        xor edi, edi
        xor esi, esi
        mov edx, 360
        mov ecx, 492
        xor r8d, r8d
        call rect
        mov edi, r13d
        mov esi, r13d
        lea rdx, [cm_L_str]
        call text
        mov r15d, dword[bm_score]
        mov edi, 184
        mov esi, r13d
        mov edx, r15d
        push 16
        pop rcx
        call bm_number
        mov edi, eax
        mov esi, r13d
        lea rdx, [cm_L_str_1]
        call text
        mov edi, r13d
        mov esi, 324
        mov edx, r13d
        call image
        xor edi, edi
        xor esi, esi
        mov edx, 359
        mov ecx, 491
        mov r8d, 8421504
        call outline
        mov eax, dword[bm_scene]
        cmp eax, 2
        mov qword[rbp - 80], r14
        je cm_LBB0_8
        cmp eax, 1
        je cm_LBB0_19
        test eax, eax
        jne cm_LBB0_9
        push 16
        pop rdi
        mov esi, 130
        lea rdx, [cm_L_str_2]
        jmp cm_LBB0_10
cm_LBB0_19:
        push 2
        pop r14
        mov edi, r14d
        mov esi, r13d
        push 35
        pop rdx
        call image
        mov edi, r14d
        mov esi, r13d
        mov edx, 457
        call image
        movsxd rcx, dword[bm_rows]
        lea eax, [rcx - 8]
        mov qword[rbp - 88], rax
        push 7
        pop rax
        mov qword[rbp - 72], rcx
        sub rax, rcx
        mov qword[rbp - 56], rax
        xor r12d, r12d
cm_LBB0_20:
        cmp r12, 8
        je cm_LBB0_21
        imul r15d, r12d, 48
        lea r14d, [r15 + 70]
cm_LBB0_25:
        cmp r13d, 260
        jae cm_LBB0_26
        mov edi, r13d
        mov esi, r14d
        push 32
        pop rdx
        mov ecx, ebx
        mov r8d, 8421504
        call outline
        add r13d, 32
        jmp cm_LBB0_25
cm_LBB0_26:
        mov edi, 260
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, 16777215
        call outline
        mov edi, 308
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, 16711680
        call outline
        cmp r12, qword[rbp - 56]
        jle cm_LBB0_28
        mov rax, qword[rbp - 88]
        lea r14d, [rax + r12]
        lea rax, [bm_values]
        movzx edx, byte[r14 + rax]
        add r15d, 81
        mov edi, 268
        mov esi, r15d
        push 10
        pop r13
        mov ecx, r13d
        call bm_number
        lea rax, [bm_targets]
        movzx edx, byte[r14 + rax]
        mov edi, 312
        mov esi, r15d
        mov ecx, r13d
        call bm_number
cm_LBB0_28:
        inc r12
        push 4
        pop r13
        jmp cm_LBB0_20
cm_LBB0_21:
        mov rcx, qword[rbp - 72]
        test ecx, ecx
        mov eax, 0
        cmovg eax, ecx
        lea r14d, [rcx - 1]
        imul r15, rax, 48
        xor r12d, r12d
cm_LBB0_22:
        mov rax, r15
        add rax, r12
        je cm_LBB0_11
        lea esi, [r12 + 404]
        movsxd r14, r14d
        lea rax, [bm_values]
        movzx edx, byte[r14 + rax]
        mov edi, r13d
        call bm_byte
        dec r14d
        add r12, -48
        jmp cm_LBB0_22
cm_LBB0_8:
        push 16
        pop rdi
        mov esi, 130
        lea rdx, [cm_L_str_3]
        jmp cm_LBB0_10
cm_LBB0_9:
        push 44
        pop r14
        mov edi, r14d
        mov esi, 170
        lea rdx, [cm_L_str_4]
        call text
        mov edi, 260
        mov esi, 170
        mov edx, r15d
        push 16
        pop rcx
        call bm_number
        mov edi, eax
        mov esi, 170
        lea rdx, [cm_L_str_5]
        call text
        mov edi, r14d
        mov esi, 192
        lea rdx, [cm_L_str_6]
cm_LBB0_10:
        call text
        push 50
        pop rdi
        mov esi, 300
        mov edx, 173
        call bm_byte
cm_LBB0_11:
        mov edi, 360
        mov esi, 492
        call present
        mov r14, qword[rbp - 80]
        mov r12d, dword[rbp - 60]
cm_LBB0_12:
        call clock_ticks
        mov rdx, r14
        sub rdx, rax
        jg cm_LBB0_30
        call clock_ticks
        mov r14, rax
        add r14, 400
        mov edx, dword[bm_scene]
        mov al, 1
        mov cl, byte[bm_pending]
        test r12d, r12d
        jne cm_LBB0_3
        cmp edx, 1
        jne cm_LBB0_3
        test cl, 1
        jne cm_LBB0_3
        mov eax, dword[bm_rows]
        cmp eax, 8
        jne cm_LBB0_29
        mov dword[bm_scene], 3
        jmp cm_LBB0_18
cm_LBB0_29:
        inc eax
        mov dword[bm_rows], eax
cm_LBB0_18:
        xor eax, eax
        xor r12d, r12d
        jmp cm_LBB0_2
cm_LBB0_30:
        test r12d, r12d
        push 2
        pop rax
        cmovne rdx, rax
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cm_LBB0_39
        xor r15d, r15d
        mov esi, 0
        test al, 1
        je cm_LBB0_35
        mov qword[rbp - 56], rax
        call key_event
        mov r15d, eax
        sar r15d, 8
        cmp r15d, 1
        sete cl
        test ax, ax
        sets dl
        xor esi, esi
        or dl, cl
        jne cm_LBB0_34
        movzx edi, al
        and dword[rsp], 0
        mov esi, r15d
        mov edx, dword[rbp - 44]
        mov ecx, dword[rbp - 48]
        xor r8d, r8d
        mov r9d, r12d
        call input
        mov esi, eax
cm_LBB0_34:
        cmp r15d, 1
        mov r15d, 0
        mov rax, qword[rbp - 56]
        je cm_LBB0_39
cm_LBB0_35:
        test r12d, r12d
        jne cm_LBB0_37
        and eax, 2
        je cm_LBB0_38
cm_LBB0_37:
        mov r12d, esi
        call pointer_state
        movsx edx, ax
        mov ecx, eax
        sar ecx, 16
        mov r15, rax
        shr r15, 32
        and r15d, 1
        shr rax, 40
        and eax, 1
        and dword[rsp], 0
        xor edi, edi
        xor esi, esi
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], ecx
        mov r8d, eax
        mov r9d, r15d
        call input
        mov esi, r12d
        or esi, eax
cm_LBB0_38:
        test esi, esi
        jns cm_LBB0_1
cm_LBB0_39:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
init:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[bm_scene], 0
        mov dword[bm_rows], 1
        mov byte[bm_pending], 0
        and dword[bm_score], 0
        xor eax, eax
        lea rbx, [bm_targets]
        lea rcx, [bm_values]
        xor edx, edx
cm_LBB1_1:
        cmp rdx, 8
        je cm_LBB1_2
        mov byte[rdx + rbx], al
        mov byte[rdx + rcx], al
        inc rdx
        jmp cm_LBB1_1
cm_LBB1_2:
        xor r14d, r14d
cm_LBB1_3:
        cmp r14, 8
        je cm_LBB1_6
        call bm_target
        mov byte[r14 + rbx], al
        inc r14
        jmp cm_LBB1_3
cm_LBB1_6:
        pop rbx
        pop r14
        pop rbp
        ret
input:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp esi, 1
        sete al
        cmp edi, 27
        sete r10b
        or r10b, al
        push -1
        pop rbx
        jne cm_LBB2_27
        or esi, edi
        je cm_LBB2_5
        mov eax, dword[bm_scene]
        test eax, eax
        je cm_LBB2_25
        cmp eax, 3
        setne cl
        cmp edi, 114
        setne dl
        test dl, cl
        jne cm_LBB2_11
        call init
        jmp cm_LBB2_26
cm_LBB2_5:
        cmp dword[rbp + 16], 0
        je cm_LBB2_13
        xor ebx, ebx
        test r9d, r9d
        jne cm_LBB2_27
        cmp dword[bm_scene], 1
        jne cm_LBB2_27
        test byte[bm_pending], 1
        jne cm_LBB2_27
        mov eax, dword[bm_rows]
        cmp eax, 8
        jne cm_LBB2_20
        mov dword[bm_scene], 3
        jmp cm_LBB2_26
cm_LBB2_11:
        xor ebx, ebx
        cmp edi, 112
        jne cm_LBB2_27
        xor ecx, ecx
        cmp eax, 2
        setne cl
        inc ecx
        mov dword[bm_scene], ecx
        jmp cm_LBB2_26
cm_LBB2_13:
        test r8d, r8d
        je cm_LBB2_21
        lea eax, [rdx - 324]
        lea esi, [rcx - 4]
        or esi, eax
        cmp esi, 32
        jb cm_LBB2_27
        cmp dword[bm_scene], 1
        jne cm_LBB2_24
        lea eax, [rdx - 260]
        xor ebx, ebx
        cmp eax, -256
        jb cm_LBB2_27
        push 8
        pop rax
        sub eax, dword[bm_rows]
        imul esi, eax, 48
        add esi, 70
        mov eax, ecx
        sub eax, esi
        setl sil
        cmp ecx, 454
        setge cl
        or cl, sil
        jne cm_LBB2_27
        add edx, -4
        shr edx, 5
        mov esi, 128
        mov ecx, edx
        shr esi, cl
        push 48
        pop rcx
        xor edx, edx
        div ecx
        lea rcx, [bm_values]
        xor byte[rax + rcx], sil
        mov byte[bm_pending], 1
        push 1
        pop rbx
        test r9d, r9d
        jne cm_LBB2_27
        call bm_release
        jmp cm_LBB2_27
cm_LBB2_20:
        inc eax
        mov dword[bm_rows], eax
        jmp cm_LBB2_26
cm_LBB2_21:
        xor ebx, ebx
        test r9d, r9d
        jne cm_LBB2_27
        test byte[bm_pending], 1
        je cm_LBB2_27
        add rsp, 8
        pop rbx
        pop rbp
        jmp bm_release
cm_LBB2_24:
        call init
cm_LBB2_25:
        mov dword[bm_scene], 1
cm_LBB2_26:
        push 1
        pop rbx
cm_LBB2_27:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
bm_target:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push 4
        pop rbx
        mov r14d, 129
        push 17
        pop r15
        lea r12, [bm_targets]
cm_LBB3_1:
        mov edi, ebx
        call rnd
        cmp eax, 2
        mov edi, 256
        cmove edi, r14d
        cmovb edi, r15d
        call rnd
        cmp eax, 1
        adc eax, 0
        xor ecx, ecx
cm_LBB3_2:
        cmp rcx, 8
        je cm_LBB3_4
        movzx edx, byte[rcx + r12]
        inc rcx
        cmp eax, edx
        je cm_LBB3_1
        jmp cm_LBB3_2
cm_LBB3_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
rnd:
        push rbp
        mov rbp, rsp
        imul eax, dword[seed], 214013
        add eax, 2531011
        mov dword[seed], eax
        shr eax, 16
        and eax, 32767
        xor edx, edx
        div di
        movzx eax, dx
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
        imul edx, esi, 360
        xor r9d, r9d
cm_LBB5_1:
        cmp r9d, ecx
        je cm_LBB5_8
        lea r10d, [r9 + rsi]
        mov r11, qword[pixels]
        mov rbx, rax
        mov r14d, edi
cm_LBB5_3:
        sub rbx, 1
        jb cm_LBB5_4
        cmp r10d, 492
        setae r15b
        cmp r14d, 360
        setae r12b
        or r12b, r15b
        jne cm_LBB5_7
        lea r15d, [rdx + r14]
        mov dword[r11 + 4*r15], r8d
cm_LBB5_7:
        inc r14d
        jmp cm_LBB5_3
cm_LBB5_4:
        inc r9d
        add edx, 360
        jmp cm_LBB5_1
cm_LBB5_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 56], rsi
        mov dword[rbp - 60], edi
cm_LBB6_1:
        movzx eax, byte[rdx]
        cmp eax, 10
        je cm_LBB6_17
        mov dword[rbp - 44], edi
        mov qword[rbp - 80], rdx
        cmp eax, 32
        je cm_LBB6_14
        cmp eax, 127
        je cm_LBB6_14
        test eax, eax
        je cm_LBB6_16
        movsx rax, al
        lea rcx, [text.index]
        movzx eax, byte[rax + rcx - 32]
        imul rax, rax, 12
        mov qword[rbp - 88], rax
        imul ecx, dword[rbp - 56], 360
        mov eax, dword[rbp - 44]
        add ecx, eax
        mov qword[rbp - 72], rcx
        mov r14d, eax
        xor r13d, r13d
cm_LBB6_6:
        cmp r13d, 22
        je cm_LBB6_14
        mov rax, qword[rbp - 56]
        lea r12d, [rax + r13]
        mov r15, qword[pixels]
        xor ebx, ebx
cm_LBB6_8:
        cmp rbx, 12
        je cm_LBB6_9
        cmp r12d, 491
        ja cm_LBB6_13
        lea eax, [r14 + rbx]
        cmp eax, 359
        ja cm_LBB6_13
        mov rax, qword[rbp - 88]
        lea esi, [rax + rbx]
        push 3
        pop rdi
        mov edx, r13d
        call pixel
        mov rcx, qword[rbp - 72]
        add ecx, ebx
        mov dword[r15 + 4*rcx], eax
cm_LBB6_13:
        inc rbx
        jmp cm_LBB6_8
cm_LBB6_9:
        inc r13d
        add qword[rbp - 72], 360
        jmp cm_LBB6_6
cm_LBB6_14:
        mov edi, dword[rbp - 44]
        add edi, 12
        mov rdx, qword[rbp - 80]
        jmp cm_LBB6_15
cm_LBB6_17:
        mov rax, qword[rbp - 56]
        add eax, 22
        mov qword[rbp - 56], rax
        mov edi, dword[rbp - 60]
cm_LBB6_15:
        inc rdx
        jmp cm_LBB6_1
cm_LBB6_16:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bm_number:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov r9d, edx
        lea r8, [rbp - 9]
        mov byte[r8], 0
        lea r10, [cm_L_str_7]
        mov ebx, edi
cm_LBB7_1:
        mov eax, r9d
        xor edx, edx
        div ecx
        mov dl, byte[rdx + r10]
        mov byte[r8 - 1], dl
        dec r8
        add ebx, 12
        cmp ecx, r9d
        mov r9d, eax
        jbe cm_LBB7_1
        mov rdx, r8
        call text
        mov eax, ebx
        add rsp, 24
        pop rbx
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
        sub rsp, 40
        mov dword[rbp - 48], edi
        mov eax, edi
        imul rax, rax, 24
        lea rcx, [images]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 64], rax
        mov eax, dword[rax + 4]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], rdx
        imul eax, edx, 360
        add eax, esi
        mov qword[rbp - 56], rax
        mov ebx, esi
        xor r15d, r15d
cm_LBB8_1:
        cmp r15d, dword[rbp - 44]
        je cm_LBB8_8
        mov rax, qword[rbp - 64]
        mov r14d, dword[rax]
        mov rax, qword[rbp - 72]
        lea r13d, [r15 + rax]
        mov rax, qword[pixels]
        mov qword[rbp - 80], rax
        test r14d, r14d
        mov eax, 0
        cmovle r14d, eax
        xor r12d, r12d
cm_LBB8_3:
        cmp r14, r12
        je cm_LBB8_4
        cmp r13d, 492
        setae al
        lea ecx, [rbx + r12]
        cmp ecx, 360
        setae cl
        or cl, al
        jne cm_LBB8_7
        mov edi, dword[rbp - 48]
        mov esi, r12d
        mov edx, r15d
        call pixel
        mov rcx, qword[rbp - 56]
        add ecx, r12d
        mov rdx, qword[rbp - 80]
        mov dword[rdx + 4*rcx], eax
cm_LBB8_7:
        inc r12
        jmp cm_LBB8_3
cm_LBB8_4:
        inc r15d
        add qword[rbp - 56], 360
        jmp cm_LBB8_1
cm_LBB8_8:
        add rsp, 40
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
        mov ebx, r8d
        mov r14d, ecx
        mov r12d, edx
        mov r15d, esi
        mov r13d, edi
        push 1
        pop rcx
        call rect
        lea esi, [r15 + r14]
        dec esi
        mov edi, r13d
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, ebx
        call rect
        mov edi, r13d
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        call rect
        lea edi, [r12 + r13]
        dec edi
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rect
bm_byte:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        xor r12d, r12d
cm_LBB10_1:
        cmp r12d, 8
        je cm_LBB10_2
        mov eax, ebx
        mov ecx, r12d
        shl eax, cl
        shr al, 7
        movzx edi, al
        mov esi, r15d
        mov edx, r14d
        call image
        inc r12d
        add r15d, 32
        jmp cm_LBB10_1
cm_LBB10_2:
        pop rbx
        pop r12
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
bm_release:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov byte[bm_pending], 0
        movsxd rbx, dword[bm_rows]
        xor r14d, r14d
        test ebx, ebx
        mov edx, 0
        cmovg edx, ebx
        lea rax, [bm_values]
        lea rcx, [bm_targets]
cm_LBB12_1:
        cmp rdx, r14
        je cm_LBB12_7
        movzx esi, byte[r14 + rax]
        cmp sil, byte[r14 + rcx]
        je cm_LBB12_3
        inc r14
        jmp cm_LBB12_1
cm_LBB12_3:
        add dword[bm_score], esi
        mov rdx, r14
cm_LBB12_4:
        cmp rdx, 7
        jae cm_LBB12_5
        mov sil, byte[rdx + rax + 1]
        mov byte[rdx + rax], sil
        mov sil, byte[rdx + rcx + 1]
        mov byte[rdx + rcx], sil
        inc rdx
        jmp cm_LBB12_4
cm_LBB12_5:
        mov byte[bm_values+7], 0
        call bm_target
        mov byte[bm_targets+7], al
        cmp ebx, 1
        jle cm_LBB12_7
        lea eax, [rbx - 1]
        mov dword[bm_rows], eax
cm_LBB12_7:
        xor eax, eax
        cmp r14, rbx
        setl al
        pop rbx
        pop r14
        pop rbp
        ret
cm_L_str:
        db 66,105,110,97,114,121,32,77,97,115,116,101,114,58,32,0
cm_L_str_1:
        db 104,0
cm_L_str_2:
        db 70,117,110,32,71,97,109,101,32,102,111,114,32,80,114,111,103,114,97,109,109,101,114,115,46,10,67,108,105,99,107,32,66,73,84,115,46,32,67,111,117,110,116,32,105,110,32,98,105,110,97,114,121,46,10,77,97,116,99,104,32,116,104,101,32,100,101,99,105,109,97,108,32,110,117,109,98,101,114,10,105,110,32,116,104,101,32,114,101,100,32,98,111,120,32,116,111,32,109,97,107,101,32,114,111,119,115,10,100,105,115,97,112,112,101,97,114,46,32,80,114,101,115,115,32,97,110,121,32,107,101,121,46,10,114,61,82,101,115,101,116,46,32,112,61,80,97,117,115,101,46,32,69,115,99,61,101,120,105,116,0
cm_L_str_3:
        db 80,97,117,115,101,100,46,32,80,114,101,115,115,32,112,32,116,111,32,99,111,110,116,105,110,117,101,10,111,114,32,114,61,82,101,115,101,116,46,32,69,115,99,61,101,120,105,116,0
cm_L_str_4:
        db 71,97,109,101,32,111,118,101,114,46,32,83,99,111,114,101,58,32,0
cm_L_str_5:
        db 104,46,0
cm_L_str_6:
        db 80,114,101,115,115,32,97,110,121,32,107,101,121,0
        align 16
text.index:
        db 63,72,69,74,75,76,78,68,80,81,79,87,70,88,64,91,0,1,2,3,4,5,6,7,8,9,67,66,89,86,90,65,73,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,82,92,83,77,62,94,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,84,93,85,71,63
        align 16
images:
        dd 54
        dd 32
        dd 48
        dd 96
        dd 3
        dd 0
        dd 4716
        dd 32
        dd 48
        dd 96
        dd 3
        dd 0
        dd 9378
        dd 256
        dd 32
        dd 768
        dd 3
        dd 0
        dd 34008
        dd 1140
        dd 22
        dd 3420
        dd 3
        dd 0
        dd 109302
        dd 32
        dd 32
        dd 96
        dd 3
        dd 0
cm_L_str_7:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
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
bm_scene:
        rb 4
        align 4
bm_rows:
        rb 4
        align 4
bm_pending:
        rb 1
        align 4
bm_score:
        rb 4
        align 1
bm_targets:
        rb 8
        align 1
bm_values:
        rb 8
end virtual
