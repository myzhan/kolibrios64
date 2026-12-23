; Generated native x86-64 assembly.
run_game:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[assets], rdi
        call clock_ticks
        mov rbx, rax
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ebx, eax
        lea rcx, [hang_order]
        xor esi, esi
cm_LBB0_1:
        cmp rsi, 114
        je cm_LBB0_3
        lea rdi, [rsi + 1]
        imul ebx, ebx, 214013
        add ebx, 2531011
        mov eax, ebx
        shr eax, 16
        and eax, 32767
        xor edx, edx
        div di
        movzx eax, dx
        mov dl, byte[rax + rcx]
        mov byte[rsi + rcx], dl
        mov byte[rax + rcx], sil
        mov rsi, rdi
        jmp cm_LBB0_1
cm_LBB0_3:
        and dword[hang_next], 0
        and dword[hang_scene], 0
        call clock_ticks
        xor r14d, r14d
        push 1
        pop r15
        push 15
        pop r13
        mov dword[rbp - 48], 0
        mov dword[rbp - 44], 0
cm_LBB0_4:
        test r15d, r15d
        je cm_LBB0_12
        xor edi, edi
        xor esi, esi
        xor edx, edx
        call image
        push 1
        pop rdi
        mov esi, 240
        push 32
        pop rdx
        mov ecx, 16777215
        xor r8d, r8d
        call tint
        mov eax, dword[hang_scene]
        cmp eax, 1
        je cm_LBB0_9
        test eax, eax
        jne cm_LBB0_10
        lea rdi, [cm_L_str]
        mov esi, 237
        push 100
        pop rdx
        call hang_text
        push 6
        pop rdi
        jmp cm_LBB0_8
cm_LBB0_9:
        call hang_message
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        call hang_alphabet
        mov edi, dword[hang_errors]
cm_LBB0_8:
        xor esi, esi
        jmp cm_LBB0_11
cm_LBB0_10:
        xor ebx, ebx
        cmp dword[hang_errors], 6
        setl bl
        lea rdi, [cm_L_str_2]
        lea rax, [cm_L_str_1]
        cmovl rdi, rax
        mov esi, 362
        mov edx, 308
        call hang_text
        call hang_message
        push 6
        pop rdi
        mov esi, ebx
cm_LBB0_11:
        call hang_figure
        push 2
        pop rdi
        mov esi, 663
        push 28
        pop rdx
        call image
        mov edi, 720
        mov esi, 512
        call present
cm_LBB0_12:
        xor eax, eax
        cmp r14d, 1
        setae al
        lea rdx, [rax + 2*rax - 1]
        mov rdi, r13
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cm_LBB0_20
        mov r12, rax
        xor ebx, ebx
        mov r15d, 0
        test r12b, 1
        je cm_LBB0_17
        call key_event
        mov r13d, eax
        sar r13d, 8
        cmp r13d, 1
        sete cl
        test ax, ax
        sets dl
        xor r15d, r15d
        or dl, cl
        jne cm_LBB0_16
        movzx edi, al
        mov esi, r13d
        mov edx, dword[rbp - 44]
        mov ecx, dword[rbp - 48]
        xor r8d, r8d
        mov r9d, r14d
        call input
        mov r15d, eax
cm_LBB0_16:
        cmp r13d, 1
        push 15
        pop r13
        je cm_LBB0_20
cm_LBB0_17:
        test r14d, r14d
        sete al
        test r12b, 2
        sete cl
        test al, cl
        jne cm_LBB0_19
        call pointer_state
        movsx edx, ax
        mov ecx, eax
        sar ecx, 16
        mov rbx, rax
        shr rbx, 32
        and ebx, 1
        shr rax, 40
        and eax, 1
        xor edi, edi
        xor esi, esi
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], ecx
        mov r8d, eax
        mov r9d, ebx
        call input
        or r15d, eax
cm_LBB0_19:
        mov r14d, ebx
        test r15d, r15d
        jns cm_LBB0_4
cm_LBB0_20:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
input:
        test r8d, r8d
        sete al
        cmp edx, 663
        setl r10b
        or r10b, al
        jne cm_LBB1_4
        cmp edx, 695
        setb al
        cmp ecx, 28
        setge r10b
        cmp ecx, 60
        setb r11b
        and r11b, al
        test r11b, r10b
        je cm_LBB1_4
        push -1
        pop rax
        ret
cm_LBB1_4:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[hang_scene]
        push 1
        pop rbx
        cmp eax, 1
        jne cm_LBB1_5
        test edi, edi
        jne cm_LBB1_19
        or r9d, r8d
        je cm_LBB1_17
        xor edi, edi
        mov esi, edx
        mov edx, ecx
        call hang_alphabet
        mov edi, eax
        jmp cm_LBB1_19
cm_LBB1_5:
        or esi, edi
        or esi, r8d
        je cm_LBB1_6
        xor ecx, ecx
        test eax, eax
        jne cm_LBB1_26
        movsxd rax, dword[hang_next]
        lea ecx, [rax + 1]
        mov dword[hang_next], ecx
        lea rdx, [hang_order]
        movzx eax, byte[rax + rdx]
        imul rdx, rax, 28
        lea rax, [hang_words]
        add rax, rdx
        mov qword[hang_word], rax
        cmp ecx, 114
        jne cm_LBB1_10
        and dword[hang_next], 0
cm_LBB1_10:
        and dword[hang_target], 0
        and dword[hang_used], 0
        and dword[hang_errors], 0
        xor ecx, ecx
cm_LBB1_11:
        movzx edx, byte[rax]
        cmp edx, 32
        je cm_LBB1_14
        test edx, edx
        je cm_LBB1_25
        add dl, -65
        bts ecx, edx
        mov dword[hang_target], ecx
cm_LBB1_14:
        inc rax
        jmp cm_LBB1_11
cm_LBB1_6:
        xor eax, eax
        jmp cm_LBB1_27
cm_LBB1_25:
        mov ecx, ebx
        jmp cm_LBB1_26
cm_LBB1_17:
        xor edi, edi
cm_LBB1_19:
        lea eax, [rdi - 97]
        lea ecx, [rdi - 32]
        cmp eax, 26
        cmovae ecx, edi
        lea edx, [rcx - 91]
        xor eax, eax
        cmp edx, -26
        jb cm_LBB1_27
        add cl, -65
        push 1
        pop rdx
        mov edi, edx
        shl edi, cl
        mov esi, dword[hang_used]
        movzx ecx, cl
        bt esi, ecx
        jb cm_LBB1_27
        or esi, edi
        mov dword[hang_used], esi
        mov eax, dword[hang_target]
        mov ecx, dword[hang_errors]
        test eax, edi
        jne cm_LBB1_23
        inc ecx
        mov dword[hang_errors], ecx
cm_LBB1_23:
        not esi
        test eax, esi
        sete al
        cmp ecx, 6
        sete cl
        or cl, al
        mov eax, edx
        je cm_LBB1_27
        push 2
        pop rcx
cm_LBB1_26:
        mov dword[hang_scene], ecx
        mov eax, ebx
cm_LBB1_27:
        add rsp, 8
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
        sub rsp, 56
        mov dword[rbp - 44], edi
        mov eax, edi
        imul rax, rax, 24
        lea rcx, [images]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 64], rax
        mov eax, dword[rax + 4]
        mov r12d, esi
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        mov qword[rbp - 72], rax
        mov ecx, edx
        mov qword[rbp - 56], rcx
        imul rax, rcx, 2880
        lea rcx, [rax + 4*r12]
        xor r14d, r14d
cm_LBB2_1:
        cmp r14, qword[rbp - 72]
        je cm_LBB2_8
        mov rax, qword[rbp - 64]
        mov r13d, dword[rax]
        test r13d, r13d
        mov eax, 0
        cmovle r13d, eax
        mov rax, qword[rbp - 56]
        lea rbx, [r14 + rax]
        mov rax, qword[pixels]
        mov qword[rbp - 80], rcx
        add rax, rcx
        mov qword[rbp - 88], rax
        xor r15d, r15d
cm_LBB2_3:
        cmp r13, r15
        je cm_LBB2_4
        cmp rbx, 512
        setae al
        lea rcx, [r12 + r15]
        cmp rcx, 720
        setae cl
        or cl, al
        jne cm_LBB2_7
        mov edi, dword[rbp - 44]
        mov esi, r15d
        mov edx, r14d
        call pixel
        mov rcx, qword[rbp - 88]
        mov dword[rcx + 4*r15], eax
cm_LBB2_7:
        inc r15
        jmp cm_LBB2_3
cm_LBB2_4:
        inc r14
        mov rcx, qword[rbp - 80]
        add rcx, 2880
        jmp cm_LBB2_1
cm_LBB2_8:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 52], r8d
        mov r14d, ecx
        mov dword[rbp - 48], edx
        mov dword[rbp - 64], edi
        movsxd rax, edi
        imul rax, rax, 24
        lea rcx, [images]
        lea rdx, [rcx + rax]
        mov qword[rbp - 80], rdx
        add rax, rcx
        add rax, 4
        mov qword[rbp - 88], rax
        mov eax, dword[rax + 4]
        movsxd rcx, esi
        mov qword[rbp - 96], rcx
        test eax, eax
        mov ecx, 0
        mov dword[rbp - 44], eax
        cmovg ecx, eax
        mov dword[rbp - 56], ecx
        mov r15d, 255
        xor r13d, r13d
cm_LBB3_1:
        cmp r13d, dword[rbp - 56]
        je cm_LBB3_16
        mov ecx, dword[rbp - 44]
        sub ecx, r13d
        cmp dword[rbp - 52], 0
        mov rax, qword[rbp - 88]
        mov r12d, dword[rax]
        cmove ecx, r13d
        add ecx, dword[rbp - 48]
        mov dword[rbp - 60], ecx
        imul eax, ecx, 720
        shl rax, 2
        add rax, qword[pixels]
        mov qword[rbp - 72], rax
        test r12d, r12d
        mov eax, 0
        cmovle r12d, eax
        xor ebx, ebx
cm_LBB3_3:
        cmp rbx, r12
        je cm_LBB3_4
        mov edi, dword[rbp - 64]
        mov esi, ebx
        mov edx, r13d
        call pixel
        and eax, 255
        je cm_LBB3_15
        mov rcx, qword[rbp - 96]
        lea rdx, [rbx + rcx]
        cmp rdx, 719
        ja cm_LBB3_15
        cmp dword[rbp - 60], 511
        ja cm_LBB3_15
        mov rcx, qword[rbp - 80]
        add eax, dword[rcx + 20]
        jle cm_LBB3_15
        cmp eax, r15d
        cmovae eax, r15d
        jb cm_LBB3_11
        mov rcx, qword[rbp - 80]
        cmp dword[rcx + 16], 3
        mov esi, r14d
        jne cm_LBB3_11
cm_LBB3_14:
        mov rax, qword[rbp - 72]
        mov dword[rax + 4*rdx], esi
cm_LBB3_15:
        inc rbx
        jmp cm_LBB3_3
cm_LBB3_11:
        mov rcx, qword[rbp - 72]
        mov edi, dword[rcx + 4*rdx]
        xor esi, esi
        xor ecx, ecx
cm_LBB3_12:
        cmp ecx, 16
        ja cm_LBB3_14
        mov r8d, r14d
        shr r8d, cl
        and r8d, r15d
        mov r9d, edi
        shr r9d, cl
        and r9d, r15d
        sub r8d, r9d
        imul r8d, eax
        sar r8d, 8
        add r8d, r9d
        shl r8d, cl
        or esi, r8d
        add ecx, 8
        jmp cm_LBB3_12
cm_LBB3_4:
        inc r13d
        jmp cm_LBB3_1
cm_LBB3_16:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hang_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        lea r12, [images]
cm_LBB4_1:
        movzx eax, byte[r15]
        cmp eax, 32
        je cm_LBB4_4
        test eax, eax
        je cm_LBB4_5
        movsx r13, al
        lea edi, [r13 - 51]
        mov esi, r14d
        mov edx, ebx
        mov ecx, 16777215
        xor r8d, r8d
        call tint
        imul rax, r13, 24
        add r14d, dword[rax + r12 - 1220]
cm_LBB4_4:
        add r14d, 4
        inc r15
        jmp cm_LBB4_1
cm_LBB4_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hang_figure:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14d, edi
        test esi, esi
        jne cm_LBB5_2
        push 3
        pop rdi
        push 40
        pop rsi
        push 62
        pop r15
        mov edx, r15d
        mov ecx, 16777215
        xor r8d, r8d
        call tint
        push 4
        pop rdi
        push 67
        pop rsi
        mov edx, r15d
        mov ecx, 16777215
        xor r8d, r8d
        call tint
cm_LBB5_2:
        test r14d, r14d
        jle cm_LBB5_9
        push 5
        pop rdi
        push 120
        pop rsi
        push 102
        pop rdx
        mov ecx, 16777215
        xor r8d, r8d
        call tint
        cmp r14d, 1
        je cm_LBB5_9
        push 6
        pop rdi
        mov r12d, 212
        mov esi, 135
        mov edx, 212
        mov ecx, 16777215
        xor r8d, r8d
        call tint
        cmp r14d, 3
        jb cm_LBB5_9
        xor eax, eax
        test ebx, ebx
        sete al
        lea esi, [rax + 2*rax + 107]
        mov r15d, 149
        cmove r15d, r12d
        push 7
        pop rdi
        mov edx, r15d
        mov ecx, 16777215
        mov r8d, ebx
        call tint
        cmp r14d, 3
        je cm_LBB5_9
        xor eax, eax
        test ebx, ebx
        setne al
        lea esi, [4*rax + 183]
        push 8
        pop rdi
        mov edx, r15d
        mov ecx, 16777215
        mov r8d, ebx
        call tint
        cmp r14d, 5
        jb cm_LBB5_9
        push 9
        pop rdi
        push 127
        pop rsi
        mov edx, 290
        mov ecx, 16777215
        xor r8d, r8d
        call tint
        cmp r14d, 5
        je cm_LBB5_9
        push 10
        pop rdi
        mov esi, 158
        mov edx, 290
        mov ecx, 16777215
        xor r8d, r8d
        call tint
cm_LBB5_9:
        test ebx, ebx
        je cm_LBB5_10
        push 11
        pop rbx
        mov edi, ebx
        mov esi, 547
        mov edx, 307
        mov ecx, 16777215
        xor r8d, r8d
        call tint
        mov edi, ebx
        mov esi, 310
        mov edx, 307
        mov ecx, 16777215
        xor r8d, r8d
        call tint
        push 12
        pop rdi
        mov esi, 547
        mov edx, 342
        mov ecx, 14548957
        xor r8d, r8d
        call tint
        push 13
        pop rdi
        mov esi, 367
        mov edx, 377
        mov ecx, 16777215
        xor r8d, r8d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp tint
cm_LBB5_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
hang_message:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14, qword[hang_word]
        push 80
        pop rax
        mov qword[rbp - 48], rax
        mov ecx, 92576
        mov eax, dword[hang_used]
        mov dword[rbp - 56], eax
cm_LBB6_1:
        mov al, byte[r14]
        test al, al
        je cm_LBB6_22
        mov r10d, ecx
        add r10, 31
cm_LBB6_3:
        cmp al, 32
        jne cm_LBB6_4
        mov al, byte[r14 + 1]
        inc r14
        jmp cm_LBB6_3
cm_LBB6_4:
        mov dword[rbp - 52], ecx
        mov r13d, 445
        mov ecx, 446
        xor r11d, r11d
cm_LBB6_5:
        test al, -33
        je cm_LBB6_7
        mov al, byte[r14 + r11 + 1]
        inc r11
        add r13d, -18
        add r10, -18
        add ecx, -18
        jmp cm_LBB6_5
cm_LBB6_7:
        mov rax, qword[rbp - 48]
        lea r12d, [rax + 48]
        mov ebx, ecx
        inc rbx
        xor r15d, r15d
cm_LBB6_8:
        cmp r11d, r15d
        je cm_LBB6_9
        movsx rax, byte[r14]
        lea ecx, [rax - 1]
        movzx ecx, cl
        mov edx, dword[rbp - 56]
        bt edx, ecx
        jae cm_LBB6_12
        lea edi, [rax - 51]
        imul rax, rax, 24
        lea rcx, [images]
        mov eax, dword[rax + rcx - 1220]
        cdq
        push -2
        pop rcx
        idiv ecx
        lea esi, [rax + r13]
        add esi, 18
        mov rdx, qword[rbp - 48]
        mov ecx, 16777215
        xor r8d, r8d
        mov dword[rbp - 60], r15d
        mov r15, r10
        mov qword[rbp - 72], r14
        mov r14, r11
        call tint
        mov r11, r14
        mov r14, qword[rbp - 72]
        mov r10, r15
        mov r15d, dword[rbp - 60]
cm_LBB6_12:
        xor eax, eax
        mov rcx, r10
cm_LBB6_13:
        cmp eax, 3
        je cm_LBB6_21
        lea edx, [r12 + rax]
        mov rsi, qword[pixels]
        xor edi, edi
cm_LBB6_15:
        cmp rdi, 32
        je cm_LBB6_16
        cmp edx, 511
        ja cm_LBB6_20
        lea r8d, [rbx + rdi]
        cmp r8d, 719
        ja cm_LBB6_20
        lea r8d, [rcx + rdi]
        mov dword[rsi + 4*r8], 16777215
cm_LBB6_20:
        inc rdi
        jmp cm_LBB6_15
cm_LBB6_16:
        inc eax
        add rcx, 720
        jmp cm_LBB6_13
cm_LBB6_21:
        inc r15d
        add r13d, 36
        inc r14
        add r10, 36
        add rbx, 36
        jmp cm_LBB6_8
cm_LBB6_9:
        mov rax, qword[rbp - 48]
        add eax, 70
        mov qword[rbp - 48], rax
        mov ecx, dword[rbp - 52]
        add ecx, 50400
        jmp cm_LBB6_1
cm_LBB6_22:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hang_alphabet:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], esi
        mov dword[rbp - 68], edi
        push 65
        pop rax
        lea r14, [images+340]
        mov ecx, dword[hang_used]
        mov dword[rbp - 64], ecx
        xor edx, edx
cm_LBB7_2:
        cmp edx, 2
        je cm_LBB7_3
        test edx, edx
        mov r13d, 248
        mov ecx, 255
        cmove r13d, ecx
        mov ebx, 370
        mov ecx, 308
        cmove ebx, ecx
        inc edx
        mov dword[rbp - 52], edx
        mov ecx, dword[rbp - 44]
        sub ecx, ebx
        mov dword[rbp - 60], ecx
        xor r12d, r12d
        mov dword[rbp - 56], eax
        mov r15d, eax
cm_LBB7_5:
        cmp r12, 312
        je cm_LBB7_1
        cmp dword[rbp - 68], 0
        je cm_LBB7_9
        lea eax, [r15 - 1]
        movzx eax, al
        mov ecx, dword[rbp - 64]
        bt ecx, eax
        mov ecx, 4231232
        mov eax, 16777215
        cmovae ecx, eax
        lea edi, [r15 - 51]
        mov esi, r13d
        mov edx, ebx
        xor r8d, r8d
        call tint
        jmp cm_LBB7_8
cm_LBB7_9:
        cmp dword[rbp - 48], r13d
        jl cm_LBB7_8
        cmp dword[rbp - 44], ebx
        jl cm_LBB7_8
        mov eax, dword[r14 + r12]
        add eax, r13d
        cmp dword[rbp - 48], eax
        jge cm_LBB7_8
        mov eax, dword[rbp - 60]
        cmp dword[r14 + r12 + 4], eax
        jg cm_LBB7_13
cm_LBB7_8:
        mov eax, dword[r14 + r12]
        add r13d, eax
        add r13d, 4
        inc r15d
        add r12, 24
        jmp cm_LBB7_5
cm_LBB7_1:
        mov eax, dword[rbp - 56]
        add eax, 13
        add r14, 312
        mov edx, dword[rbp - 52]
        jmp cm_LBB7_2
cm_LBB7_13:
        mov eax, r15d
        jmp cm_LBB7_14
cm_LBB7_3:
        xor eax, eax
cm_LBB7_14:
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
        movsxd rax, edi
        imul rcx, rax, 24
        lea rdi, [images]
        movsxd rax, dword[rcx + rdi]
        add rax, qword[assets]
        not edx
        add edx, dword[rcx + rdi + 8]
        movsxd r8, dword[rcx + rdi + 12]
        movsxd rdx, edx
        imul rdx, r8
        mov edi, dword[rcx + rdi + 16]
        imul esi, edi
        movsxd rcx, esi
        add rcx, rax
        add rcx, rdx
        cmp edi, 1
        jne cm_LBB8_2
        movzx ecx, byte[rcx]
        lea rcx, [rax + 4*rcx]
        add rcx, -1024
cm_LBB8_2:
        movzx edx, word[rcx]
        movzx eax, byte[rcx + 2]
        shl eax, 16
        or eax, edx
        pop rbp
        ret
cm_L_str:
        db 67,76,73,67,75,32,84,79,32,83,84,65,82,84,0
cm_L_str_1:
        db 87,73,78,78,69,82,0
cm_L_str_2:
        db 76,79,79,83,69,82,0
        align 16
images:
        dd 1078
        dd 720
        dd 512
        dd 720
        dd 1
        dd 0
        dd 370796
        dd 238
        dd 24
        dd 240
        dd 1
        dd 4294967232
        dd 376610
        dd 32
        dd 32
        dd 96
        dd 3
        dd 0
        dd 380760
        dd 148
        dd 383
        dd 148
        dd 1
        dd 4294967264
        dd 438522
        dd 121
        dd 94
        dd 124
        dd 1
        dd 4294967264
        dd 451256
        dd 83
        dd 130
        dd 84
        dd 1
        dd 4294967232
        dd 463254
        dd 53
        dd 81
        dd 56
        dd 1
        dd 4294967232
        dd 468868
        dd 29
        dd 96
        dd 32
        dd 1
        dd 4294967232
        dd 473018
        dd 29
        dd 96
        dd 32
        dd 1
        dd 4294967232
        dd 477168
        dd 35
        dd 89
        dd 36
        dd 1
        dd 4294967232
        dd 481450
        dd 35
        dd 89
        dd 36
        dd 1
        dd 4294967232
        dd 485732
        dd 38
        dd 43
        dd 40
        dd 1
        dd 64
        dd 488530
        dd 124
        dd 87
        dd 124
        dd 1
        dd 4294967264
        dd 500396
        dd 164
        dd 57
        dd 164
        dd 1
        dd 4294967264
        dd 510822
        dd 28
        dd 40
        dd 28
        dd 1
        dd 0
        dd 513020
        dd 27
        dd 40
        dd 28
        dd 1
        dd 0
        dd 515218
        dd 27
        dd 40
        dd 28
        dd 1
        dd 0
        dd 517416
        dd 27
        dd 40
        dd 28
        dd 1
        dd 0
        dd 519614
        dd 22
        dd 40
        dd 24
        dd 1
        dd 0
        dd 521652
        dd 22
        dd 40
        dd 24
        dd 1
        dd 0
        dd 523690
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 525888
        dd 27
        dd 40
        dd 28
        dd 1
        dd 0
        dd 528086
        dd 12
        dd 40
        dd 12
        dd 1
        dd 0
        dd 529644
        dd 16
        dd 40
        dd 16
        dd 1
        dd 0
        dd 531362
        dd 28
        dd 40
        dd 28
        dd 1
        dd 0
        dd 533560
        dd 22
        dd 40
        dd 24
        dd 1
        dd 0
        dd 535598
        dd 34
        dd 40
        dd 36
        dd 1
        dd 0
        dd 538116
        dd 28
        dd 40
        dd 28
        dd 1
        dd 0
        dd 540314
        dd 28
        dd 40
        dd 28
        dd 1
        dd 0
        dd 542512
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 544710
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 546908
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 549106
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 551304
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 553502
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 555700
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 557898
        dd 34
        dd 40
        dd 36
        dd 1
        dd 0
        dd 560416
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 562614
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        dd 564812
        dd 26
        dd 40
        dd 28
        dd 1
        dd 0
        align 16
hang_words:
        db 65,66,83,84,82,65,67,84,32,83,89,78,84,65,88,32,84,82,69,69,0,0,0,0,0,0,0,0
        db 65,67,67,85,77,85,76,65,84,79,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 65,68,68,82,69,83,83,32,83,73,90,69,32,79,86,69,82,82,73,68,69,0,0,0,0,0,0,0
        db 65,68,68,82,69,83,83,73,78,71,32,77,79,68,69,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 65,82,82,65,89,32,66,79,85,78,68,83,32,69,88,67,69,80,84,73,79,78,0,0,0,0,0,0
        db 65,82,73,84,72,77,69,84,73,67,32,76,79,71,73,67,65,76,32,85,78,73,84,0,0,0,0,0
        db 65,82,84,73,70,73,67,73,65,76,32,73,78,84,69,76,76,73,71,69,78,67,69,0,0,0,0,0
        db 65,83,83,69,77,66,76,69,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 66,65,82,82,69,76,32,83,72,73,70,84,69,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 66,73,78,65,82,89,32,84,82,69,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 66,73,78,65,82,89,32,65,82,73,84,72,77,69,84,73,67,0,0,0,0,0,0,0,0,0,0,0
        db 66,73,84,83,32,65,78,68,32,66,89,84,69,83,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 66,73,84,87,73,83,69,32,79,80,69,82,65,84,73,79,78,0,0,0,0,0,0,0,0,0,0,0
        db 66,82,69,65,75,80,79,73,78,84,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 67,65,76,76,73,78,71,32,67,79,78,86,69,78,84,73,79,78,0,0,0,0,0,0,0,0,0,0
        db 67,69,78,84,82,65,76,32,80,82,79,67,69,83,83,73,78,71,32,85,78,73,84,0,0,0,0,0
        db 67,80,85,32,67,76,79,67,75,32,67,89,67,76,69,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 67,79,77,80,82,69,83,83,73,79,78,32,83,67,72,69,77,69,0,0,0,0,0,0,0,0,0,0
        db 67,79,77,80,85,84,69,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 67,79,78,68,73,84,73,79,78,65,76,32,65,83,83,69,77,66,76,89,0,0,0,0,0,0,0,0
        db 67,79,83,73,78,69,32,79,70,32,65,78,71,76,69,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 68,65,84,65,32,65,76,73,71,78,77,69,78,84,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 68,73,82,69,67,84,32,77,69,77,79,82,89,32,65,67,67,69,83,83,0,0,0,0,0,0,0,0
        db 68,73,83,65,83,83,69,77,66,76,69,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 68,73,86,73,68,69,32,66,89,32,90,69,82,79,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 68,82,65,87,32,84,82,65,78,83,80,65,82,69,78,84,32,66,73,84,77,65,80,0,0,0,0,0
        db 68,89,78,65,77,73,67,32,65,82,82,65,89,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 68,89,78,65,77,73,67,32,66,73,78,65,82,89,32,84,82,65,78,83,76,65,84,73,79,78,0,0
        db 69,70,70,69,67,73,69,78,84,32,65,76,71,79,82,73,84,72,77,0,0,0,0,0,0,0,0,0
        db 69,78,67,82,89,80,84,73,79,78,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 69,88,80,82,69,83,83,73,79,78,32,80,65,82,83,69,82,0,0,0,0,0,0,0,0,0,0,0
        db 70,73,76,69,32,73,78,80,85,84,32,79,85,84,80,85,84,0,0,0,0,0,0,0,0,0,0,0
        db 70,73,88,69,68,32,80,79,73,78,84,32,68,73,86,73,83,73,79,78,0,0,0,0,0,0,0,0
        db 70,76,65,84,32,65,83,83,69,77,66,76,69,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 70,76,79,65,84,73,78,71,32,80,79,73,78,84,32,85,78,73,84,0,0,0,0,0,0,0,0,0
        db 70,76,79,80,80,89,32,68,73,83,75,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 70,79,85,82,32,66,73,84,32,77,85,76,84,73,80,76,73,69,82,0,0,0,0,0,0,0,0,0
        db 70,85,78,67,84,73,79,78,32,80,82,79,84,79,84,89,80,69,0,0,0,0,0,0,0,0,0,0
        db 70,85,78,67,84,73,79,78,32,69,80,73,76,79,71,85,69,32,83,69,81,85,69,78,67,69,0,0
        db 71,73,71,65,66,89,84,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 71,76,79,66,65,76,32,86,65,82,73,65,66,76,69,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 69,88,84,69,82,78,65,76,32,72,65,82,68,32,68,82,73,86,69,0,0,0,0,0,0,0,0,0
        db 72,65,82,68,87,65,82,69,32,73,78,84,69,82,82,85,80,84,0,0,0,0,0,0,0,0,0,0
        db 72,69,76,76,79,32,87,79,82,76,68,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 72,69,88,65,68,69,67,73,77,65,76,32,69,68,73,84,79,82,0,0,0,0,0,0,0,0,0,0
        db 72,73,71,72,32,76,69,86,69,76,32,65,83,83,69,77,66,76,69,82,0,0,0,0,0,0,0,0
        db 72,89,80,79,84,69,78,85,83,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 73,70,32,69,88,80,82,69,83,83,73,79,78,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 73,78,70,73,78,73,84,69,32,76,79,79,80,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 73,78,83,84,82,85,67,84,73,79,78,32,80,79,73,78,84,69,82,0,0,0,0,0,0,0,0,0
        db 73,78,84,69,71,82,65,84,69,68,32,67,73,82,67,85,73,84,0,0,0,0,0,0,0,0,0,0
        db 75,69,89,66,79,65,82,68,32,65,78,68,32,77,79,85,83,69,0,0,0,0,0,0,0,0,0,0
        db 75,79,76,73,66,82,73,32,79,83,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 76,73,78,75,69,68,32,76,73,83,84,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 76,79,67,65,76,32,86,65,82,73,65,66,76,69,83,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 76,79,67,65,76,32,68,69,83,67,82,73,80,84,79,82,32,84,65,66,76,69,0,0,0,0,0,0
        db 76,79,71,65,82,73,84,72,77,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 76,79,71,73,67,32,71,65,84,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 76,79,79,75,85,80,32,84,65,66,76,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 77,65,67,72,73,78,69,32,76,65,78,71,85,65,71,69,0,0,0,0,0,0,0,0,0,0,0,0
        db 77,65,67,82,79,32,73,78,83,84,82,85,67,84,73,79,78,0,0,0,0,0,0,0,0,0,0,0
        db 77,69,77,79,82,89,32,67,79,80,89,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 77,79,84,72,69,82,66,79,65,82,68,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 77,69,78,85,69,84,32,79,83,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 77,85,76,84,73,80,76,69,32,73,78,72,69,82,73,84,65,78,67,69,0,0,0,0,0,0,0,0
        db 78,65,84,85,82,65,76,32,76,79,71,65,82,73,84,72,77,0,0,0,0,0,0,0,0,0,0,0
        db 78,79,32,79,80,69,82,65,84,73,79,78,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 78,85,76,76,32,80,79,73,78,84,69,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 78,85,77,69,82,73,67,32,67,79,78,83,84,65,78,84,0,0,0,0,0,0,0,0,0,0,0,0
        db 79,66,74,69,67,84,32,79,82,73,69,78,84,69,68,32,80,82,79,71,82,65,77,77,73,78,71,0
        db 79,80,67,79,68,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 79,80,69,82,65,84,73,78,71,32,83,89,83,84,69,77,0,0,0,0,0,0,0,0,0,0,0,0
        db 79,80,84,73,77,73,90,65,84,73,79,78,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 83,84,65,67,75,32,79,86,69,82,70,76,79,87,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 80,65,82,65,77,69,84,69,82,83,32,65,78,68,32,76,79,67,65,76,83,0,0,0,0,0,0,0
        db 80,73,80,69,76,73,78,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 80,79,73,78,84,69,82,32,79,80,69,82,65,84,73,79,78,0,0,0,0,0,0,0,0,0,0,0
        db 80,79,82,84,65,66,76,69,32,69,88,69,67,85,84,65,66,76,69,0,0,0,0,0,0,0,0,0
        db 80,79,83,73,84,73,79,78,32,73,78,68,69,80,69,78,68,65,78,84,32,67,79,68,69,0,0,0
        db 80,79,87,69,82,83,32,79,70,32,84,87,79,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 80,82,69,67,69,68,69,78,67,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 80,82,69,80,82,79,67,69,83,83,79,82,32,68,73,82,69,67,84,73,86,69,0,0,0,0,0,0
        db 80,82,73,78,84,32,70,79,82,77,65,84,84,69,68,32,84,69,88,84,0,0,0,0,0,0,0,0
        db 80,82,79,67,69,68,85,82,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 80,82,79,84,69,67,84,69,68,32,77,79,68,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 82,65,78,68,79,77,32,65,67,67,69,83,83,32,77,69,77,79,82,89,0,0,0,0,0,0,0,0
        db 82,69,65,68,32,79,78,76,89,32,77,69,77,79,82,89,0,0,0,0,0,0,0,0,0,0,0,0
        db 82,69,67,85,82,83,73,86,69,32,70,85,78,67,84,73,79,78,0,0,0,0,0,0,0,0,0,0
        db 82,69,71,73,83,84,69,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 82,69,76,65,84,73,79,78,65,76,32,79,80,69,82,65,84,79,82,0,0,0,0,0,0,0,0,0
        db 82,69,76,65,84,73,86,69,32,79,70,70,83,69,84,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 82,69,84,85,82,78,32,86,65,76,85,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 82,69,86,69,82,83,69,32,69,78,71,73,78,69,69,82,73,78,71,0,0,0,0,0,0,0,0,0
        db 82,69,86,69,82,83,69,32,80,79,76,73,83,72,32,78,79,84,65,84,73,79,78,0,0,0,0,0
        db 83,67,65,76,69,68,32,73,78,68,69,88,32,66,89,84,69,0,0,0,0,0,0,0,0,0,0,0
        db 83,69,71,77,69,78,84,32,80,82,69,70,73,88,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 83,73,71,78,69,68,32,73,78,84,69,71,69,82,32,79,86,69,82,70,76,79,87,0,0,0,0,0
        db 83,73,76,73,67,79,78,32,67,72,73,80,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 83,79,70,84,87,65,82,69,32,73,78,84,69,82,82,85,80,84,0,0,0,0,0,0,0,0,0,0
        db 83,79,85,82,67,69,32,65,78,68,32,68,69,83,84,73,78,89,0,0,0,0,0,0,0,0,0,0
        db 83,80,82,73,84,69,32,65,78,73,77,65,84,73,79,78,0,0,0,0,0,0,0,0,0,0,0,0
        db 83,84,82,73,78,71,32,76,69,78,71,84,72,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 83,84,82,85,67,84,85,82,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 83,89,77,66,79,76,73,67,32,67,79,78,83,84,65,78,84,0,0,0,0,0,0,0,0,0,0,0
        db 84,79,77,65,83,90,32,71,82,89,83,90,84,65,82,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 84,82,65,78,83,73,83,84,79,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 84,82,85,84,72,32,84,65,66,76,69,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 84,87,79,32,66,73,84,32,65,68,68,69,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 85,78,83,73,71,78,69,68,32,73,78,84,69,71,69,82,0,0,0,0,0,0,0,0,0,0,0,0
        db 86,65,82,73,65,66,76,69,32,68,69,67,76,65,82,65,84,73,79,78,0,0,0,0,0,0,0,0
        db 86,73,68,69,79,32,67,65,82,68,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 86,73,68,69,79,32,71,82,65,80,72,73,67,83,32,65,82,82,65,89,0,0,0,0,0,0,0,0
        db 86,73,82,84,85,65,76,32,77,65,67,72,73,78,69,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 86,73,82,84,85,65,76,32,77,69,77,79,82,89,0,0,0,0,0,0,0,0,0,0,0,0,0,0
virtual at cm_bss
        align 8
assets:
        rb 8
        align 8
pixels:
        dq 0
        align 16
hang_order:
        rb 114
        align 4
hang_next:
        rb 4
        align 4
hang_scene:
        rb 4
        align 4
hang_errors:
        rb 4
        align 8
hang_word:
        rb 8
        align 4
hang_used:
        rb 4
        align 4
hang_target:
        rb 4
end virtual
