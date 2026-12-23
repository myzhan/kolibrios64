; Generated native x86-64 assembly.
examples_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 44], edx
        mov qword[rbp - 64], rsi
        mov qword[rbp - 56], rdi
        mov dword[mini], ecx
        mov dword[volume], 25
        test rdi, rdi
        setne al
        test ecx, ecx
        sete cl
        test al, cl
        jne ufmod_examples_LBB0_2
        lea rdi, [ufmod_examples_L_str]
        mov qword[rbp - 56], rdi
ufmod_examples_LBB0_2:
        xor ebx, ebx
        lea r12, [ufmod_examples_L_str_1]
        lea r13, [rbp - 56]
        push 8
        pop r15
        push 16
        pop r14
ufmod_examples_LBB0_3:
        cmp byte[rdi], 0
        je ufmod_examples_LBB0_7
        mov rdi, r13
        mov rsi, r12
        call option
        mov ecx, r15d
        test eax, eax
        jne ufmod_examples_LBB0_64
        mov rdi, r13
        lea rsi, [ufmod_examples_L_str_2]
        call option
        mov ecx, r14d
        test eax, eax
        je ufmod_examples_LBB0_6
ufmod_examples_LBB0_64:
        or ebx, ecx
        mov rdi, qword[rbp - 56]
        jmp ufmod_examples_LBB0_3
ufmod_examples_LBB0_6:
        mov rdi, qword[rbp - 56]
ufmod_examples_LBB0_7:
        mov eax, ebx
        shr eax, 4
        mov dword[paused], eax
        xor eax, eax
        cmp byte[rdi], 0
        setne al
        mov dword[details], eax
        mov cl, byte[rdi]
        test cl, cl
        je ufmod_examples_LBB0_14
        xor eax, eax
        cmp cl, 34
        sete al
        add rdi, rax
        mov qword[rbp - 56], rdi
        xor edx, edx
        xor cl, 34
        lea rax, [path]
ufmod_examples_LBB0_9:
        mov sil, byte[rdi + rdx]
        mov r8d, esi
        xor r8b, 34
        or r8b, cl
        sete r8b
        test sil, sil
        je ufmod_examples_LBB0_13
        cmp rdx, 4094
        ja ufmod_examples_LBB0_13
        test r8b, r8b
        jne ufmod_examples_LBB0_13
        mov byte[rdx + rax], sil
        inc rdx
        jmp ufmod_examples_LBB0_9
ufmod_examples_LBB0_13:
        mov byte[rdx + rax], 0
        or ebx, 2
        mov rdi, rax
        xor esi, esi
        jmp ufmod_examples_LBB0_15
ufmod_examples_LBB0_14:
        or ebx, 1
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 44]
ufmod_examples_LBB0_15:
        mov edx, ebx
        call uFMOD_LoadSong
        xor ecx, ecx
        test eax, eax
        sete cl
        mov dword[error], ecx
        call place
        push 1
        pop r15
        xor ebx, ebx
ufmod_examples_LBB0_16:
        cmp dword[error], 0
        jne ufmod_examples_LBB0_19
        call uFMOD_WaveOut
        test eax, eax
        je ufmod_examples_LBB0_19
        mov dword[error], 2
        call place
        push 1
        pop r15
ufmod_examples_LBB0_19:
        call uFMOD_GetTime
        mov r14d, eax
        cmp dword[details], 0
        sete al
        mov ecx, r14d
        sub ecx, ebx
        cmp ecx, 80
        setb cl
        test r15d, r15d
        jne ufmod_examples_LBB0_21
        or al, cl
        jne ufmod_examples_LBB0_28
ufmod_examples_LBB0_21:
        xor edi, edi
        xor esi, esi
        mov edx, 176
        push 120
        pop rcx
        mov r8d, 12632256
        call box
        mov eax, dword[error]
        mov ecx, dword[mini]
        or ecx, eax
        je ufmod_examples_LBB0_23
        test eax, eax
        lea rcx, [ufmod_examples_L_str_8]
        lea rdx, [ufmod_examples_L_str_7]
        cmovne rcx, rdx
        cmp eax, 2
        lea rax, [ufmod_examples_L_str_6]
        cmove rcx, rax
        push 10
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        call draw_text
        push 69
        pop rdi
        push 28
        pop rsi
        push 38
        pop rdx
        lea rcx, [ufmod_examples_L_str_9]
        xor r8d, r8d
        call button
        push 58
        pop rsi
        jmp ufmod_examples_LBB0_27
ufmod_examples_LBB0_23:
        xor r8d, r8d
        cmp dword[selected], 1
        sete r8b
        push 10
        pop r15
        mov edi, r15d
        mov esi, r15d
        mov dword[rbp - 64], r14d
        push 18
        pop r12
        mov edx, r12d
        lea rcx, [ufmod_examples_L_str_10]
        call button
        xor r8d, r8d
        cmp dword[selected], 2
        sete r8b
        push 40
        pop r13
        mov edi, r13d
        mov esi, r15d
        mov edx, r12d
        lea rcx, [ufmod_examples_L_str_11]
        call button
        xor r8d, r8d
        cmp dword[selected], 3
        sete r8b
        push 70
        pop rdi
        mov esi, r15d
        mov edx, r12d
        mov r14d, dword[rbp - 64]
        lea rcx, [ufmod_examples_L_str_12]
        call button
        cmp dword[paused], 0
        lea rcx, [ufmod_examples_L_str_13]
        lea rax, [ufmod_examples_L_str_14]
        cmove rcx, rax
        push 100
        pop rdi
        mov esi, r15d
        push 64
        pop rdx
        xor r8d, r8d
        call button
        cmp dword[details], 0
        mov esi, r13d
        je ufmod_examples_LBB0_27
        call uFMOD_GetTitle
        push 8
        pop rbx
        mov edi, ebx
        push 36
        pop rsi
        xor edx, edx
        mov rcx, rax
        call draw_text
        movaps xmm0, dqword[ufmod_examples_L__const_draw_pos]
        movaps dqword[rbp - 128], xmm0
        mov dword[rbp - 113], 3158064
        call uFMOD_GetRowOrder
        mov r12d, eax
        mov esi, eax
        shr esi, 16
        lea rdi, [rbp - 122]
        push 3
        pop r15
        mov edx, r15d
        call digits
        movzx esi, r12w
        lea rdi, [rbp - 113]
        mov edx, r15d
        call digits
        mov edi, ebx
        push 54
        pop rsi
        xor edx, edx
        lea rcx, [rbp - 128]
        call draw_text
        movaps xmm0, dqword[ufmod_examples_L__const_draw_level]
        movaps dqword[rbp - 96], xmm0
        mov dword[rbp - 81], 3486240
        call uFMOD_GetTime
        mov ecx, eax
        xor edx, edx
        mov esi, 1000
        div esi
        mov r12d, eax
        mov eax, ecx
        xor edx, edx
        mov ecx, 60000
        div ecx
        lea r15, [rbp - 96]
        mov rdi, r15
        mov esi, eax
        push 2
        pop r13
        mov edx, r13d
        call digits
        mov eax, r12d
        xor edx, edx
        push 60
        pop rcx
        div ecx
        lea rdi, [rbp - 93]
        mov esi, edx
        mov edx, r13d
        call digits
        mov esi, dword[volume]
        lea rdi, [rbp - 80]
        mov edx, r13d
        call digits
        mov edi, ebx
        push 72
        pop rsi
        xor edx, edx
        mov rcx, r15
        call draw_text
        call uFMOD_GetStats
        mov dword[rbp - 44], eax
        push 94
        pop r12
ufmod_examples_LBB0_25:
        cmp r12d, 112
        je ufmod_examples_LBB0_26
        cmp r12d, 94
        sete cl
        shl cl, 4
        mov r15d, dword[rbp - 44]
        shr r15d, cl
        mov ebx, 32767
        and r15d, ebx
        push 8
        pop r14
        mov edi, r14d
        mov esi, r12d
        mov edx, 160
        push 6
        pop r13
        mov ecx, r13d
        mov r8d, 4210752
        call box
        imul eax, r15d, 160
        xor edx, edx
        div ebx
        mov edi, r14d
        mov esi, r12d
        mov edx, eax
        mov ecx, r13d
        mov r8d, 60928
        call box
        add r12d, 9
        jmp ufmod_examples_LBB0_25
ufmod_examples_LBB0_26:
        cmp dword[details], 0
        push 120
        pop rsi
        push 40
        pop rax
        cmove esi, eax
        mov r14d, dword[rbp - 64]
ufmod_examples_LBB0_27:
        mov edi, 176
        call present
        mov ebx, r14d
ufmod_examples_LBB0_28:
        mov eax, dword[paused]
        xor ecx, ecx
        or eax, dword[error]
        sete cl
        lea rdx, [rcx + rcx - 1]
        mov esi, 2059
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ufmod_examples_LBB0_63
        mov r14, rax
        xor r15d, r15d
        test rax, rax
        je ufmod_examples_LBB0_16
        xor r12d, r12d
        mov r13d, 0
        test r14b, 1
        je ufmod_examples_LBB0_44
        call key_event
        mov esi, eax
        shr esi, 8
        movzx r15d, sil
        cmp r15d, 1
        je ufmod_examples_LBB0_63
        mov ecx, dword[error]
        mov edx, dword[mini]
        mov edi, ecx
        or edi, edx
        setne r8b
        cmp r15d, 28
        jne ufmod_examples_LBB0_34
        test r8b, r8b
        jne ufmod_examples_LBB0_63
ufmod_examples_LBB0_34:
        lea r12d, [r15 - 1]
        push 4
        pop r9
        cmp r12d, r9d
        mov r8d, 0
        cmovae r12d, r8d
        and eax, 57088
        cmp r15d, 19
        cmove r12d, r9d
        cmp eax, 6400
        cmove r12d, r9d
        mov eax, r15d
        xor eax, 15
        or eax, edi
        je ufmod_examples_LBB0_35
        cmp r15d, 72
        sete al
        cmp r15d, 13
        sete dil
        cmp sil, 80
        je ufmod_examples_LBB0_39
        movzx esi, sil
        cmp esi, 12
        jne ufmod_examples_LBB0_38
ufmod_examples_LBB0_39:
        push -1
        pop r13
        jmp ufmod_examples_LBB0_40
ufmod_examples_LBB0_35:
        xor eax, eax
        cmp dword[details], 0
        sete al
        mov dword[details], eax
        call place
        mov edx, dword[mini]
        xor r13d, r13d
        mov ecx, dword[error]
        jmp ufmod_examples_LBB0_40
ufmod_examples_LBB0_38:
        or al, dil
        movzx r13d, al
ufmod_examples_LBB0_40:
        lea eax, [r15 - 75]
        test eax, -3
        jne ufmod_examples_LBB0_44
        test edx, edx
        jne ufmod_examples_LBB0_44
        test ecx, ecx
        jne ufmod_examples_LBB0_44
        call uFMOD_GetRowOrder
        mov edi, eax
        shr edi, 16
        lea ecx, [rdi - 1]
        cmp eax, 65536
        mov eax, 0
        cmovb ecx, eax
        inc edi
        cmp r15d, 75
        cmove edi, ecx
        call uFMOD_Jump2Pattern
        and dword[selected], 0
ufmod_examples_LBB0_44:
        test r14b, 2
        je ufmod_examples_LBB0_47
        call click_event
        movzx ecx, ax
        mov edx, dword[error]
        or edx, dword[mini]
        je ufmod_examples_LBB0_54
        add ecx, -69
        cmp ecx, 38
        setb cl
        add eax, -1835008
        cmp eax, 1310720
        setb al
        test cl, al
        jne ufmod_examples_LBB0_63
        jmp ufmod_examples_LBB0_47
ufmod_examples_LBB0_54:
        add eax, -655360
        cmp eax, 1310719
        ja ufmod_examples_LBB0_47
        lea eax, [rcx - 100]
        cmp eax, 64
        push 4
        pop rax
        cmovb r12d, eax
        add ecx, -10
        push 1
        pop rax
ufmod_examples_LBB0_56:
        cmp eax, 4
        je ufmod_examples_LBB0_47
        cmp ecx, 18
        cmovb r12d, eax
        inc eax
        add ecx, -30
        jmp ufmod_examples_LBB0_56
ufmod_examples_LBB0_47:
        test r14b, 8
        je ufmod_examples_LBB0_49
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        test rax, rax
        sets cl
        lea r13d, [2*rcx - 1]
ufmod_examples_LBB0_49:
        mov eax, dword[error]
        or eax, dword[mini]
        push 1
        pop r15
        jne ufmod_examples_LBB0_16
        test r12d, r12d
        je ufmod_examples_LBB0_60
        cmp r12d, 4
        jne ufmod_examples_LBB0_59
        xor eax, eax
        cmp dword[paused], 0
        sete al
        mov dword[paused], eax
        je ufmod_examples_LBB0_53
        call uFMOD_Resume
        jmp ufmod_examples_LBB0_60
ufmod_examples_LBB0_59:
        mov dword[selected], r12d
        xor eax, eax
        cmp r12d, 2
        setne al
        cmp r12d, 1
        lea edi, [rax + 2*rax + 8]
        mov eax, 0
        cmove edi, eax
        call uFMOD_Jump2Pattern
        jmp ufmod_examples_LBB0_60
ufmod_examples_LBB0_53:
        call uFMOD_Pause
ufmod_examples_LBB0_60:
        test r13d, r13d
        je ufmod_examples_LBB0_16
        add r13d, dword[volume]
        cmp r13d, 25
        ja ufmod_examples_LBB0_16
        mov dword[volume], r13d
        mov edi, r13d
        call uFMOD_SetVolume
        jmp ufmod_examples_LBB0_16
ufmod_examples_LBB0_63:
        call uFMOD_StopSong
        mov eax, dword[error]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
option:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        dec rax
ufmod_examples_LBB1_1:
        mov cl, byte[rsi]
        test cl, cl
        je ufmod_examples_LBB1_4
        inc rsi
        cmp byte[rax + 1], cl
        lea rax, [rax + 1]
        je ufmod_examples_LBB1_1
        jmp ufmod_examples_LBB1_3
ufmod_examples_LBB1_4:
        movzx ecx, byte[rax + 1]
        test cl, -33
        jne ufmod_examples_LBB1_3
ufmod_examples_LBB1_5:
        cmp byte[rax + 1], 32
        lea rax, [rax + 1]
        je ufmod_examples_LBB1_5
        mov qword[rdi], rax
        push 1
        pop rax
        jmp ufmod_examples_LBB1_7
ufmod_examples_LBB1_3:
        xor eax, eax
ufmod_examples_LBB1_7:
        pop rbp
        ret
place:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, dword[error]
        cmp dword[details], 0
        push 40
        pop rcx
        push 120
        pop rdx
        cmove edx, ecx
        or eax, dword[mini]
        push 58
        pop r14
        cmove r14d, edx
        push 13
        pop rbx
        push 9
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        movzx eax, cx
        add eax, -176
        push 2
        pop rsi
        cdq
        idiv esi
        mov esi, eax
        sar rcx, 16
        sub rcx, r14
        add rcx, -24
        push 2
        pop rdi
        mov rax, rcx
        cqo
        idiv rdi
        shl r14d, 16
        or r14d, 176
        shl eax, 16
        add eax, esi
        movsxd rcx, eax
        push 31
        pop rsi
        mov rdi, rbx
        mov rdx, r14
        xor r8d, r8d
        call native_call
        xor eax, eax
        cmp dword[mini], 0
        lea rcx, [ufmod_examples_L_str_5]
        lea rsi, [ufmod_examples_L_str_4]
        cmove rsi, rcx
        sete al
        cmp dword[error], 0
        lea rax, [8*rax + 4]
        push 3
        pop rcx
        cmove rcx, rax
        lea rdx, [ufmod_examples_L_str_3]
        cmove rdx, rsi
        push 35
        pop rsi
        mov rdi, rbx
        xor r8d, r8d
        pop rbx
        pop r14
        pop rbp
        jmp native_call
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        mov esi, esi
        imul rdi, rsi, 704
        lea r9, [rdi + 4*rax]
        lea rdi, [frame]
        add rdi, r9
ufmod_examples_LBB3_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jae ufmod_examples_LBB3_5
        jmp ufmod_examples_LBB3_2
ufmod_examples_LBB3_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
ufmod_examples_LBB3_2:
        cmp r10, rdx
        jb ufmod_examples_LBB3_4
        inc rsi
        add rdi, 704
        jmp ufmod_examples_LBB3_1
ufmod_examples_LBB3_5:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rcx
        mov r15d, edx
        mov r14d, esi
        mov ebx, edi
        mov qword[rbp - 48], rbx
        test r8d, r8d
        mov r13d, 16777215
        mov eax, 5263440
        mov r8d, 5263440
        cmove r8d, r13d
        cmove r13d, eax
        push 20
        pop rcx
        call box
        inc ebx
        lea r12d, [r14 + 1]
        lea edx, [r15 - 1]
        push 19
        pop rcx
        mov edi, ebx
        mov esi, r12d
        mov r8d, r13d
        call box
        lea edx, [r15 - 2]
        push 18
        pop rcx
        mov edi, ebx
        mov esi, r12d
        mov r8d, 12632256
        call box
        mov rcx, qword[rbp - 56]
        shr r15d, 1
        mov rax, qword[rbp - 48]
        lea edi, [rax + r15]
        add edi, 4
        mov rax, rcx
ufmod_examples_LBB4_1:
        add edi, -4
        cmp byte[rax], 0
        lea rax, [rax + 1]
        jne ufmod_examples_LBB4_1
        add r14d, 2
        mov esi, r14d
        xor edx, edx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
digits:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov ecx, edx
        push 10
        pop rsi
        mov r8, rcx
ufmod_examples_LBB5_1:
        sub r8, 1
        jb ufmod_examples_LBB5_3
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rdi + rcx - 1], dl
        mov rcx, r8
        jmp ufmod_examples_LBB5_1
ufmod_examples_LBB5_3:
        pop rbp
        ret
ufmod_examples_L_str:
        db 1 dup 0
ufmod_examples_L_str_1:
        db 45,45,111,110,99,101,0
ufmod_examples_L_str_2:
        db 45,45,112,97,117,115,101,100,0
ufmod_examples_L_str_3:
        db 58,45,40,0
ufmod_examples_L_str_4:
        db 70,65,83,77,0
ufmod_examples_L_str_5:
        db 74,117,109,112,50,80,97,116,116,101,114,110,0
ufmod_examples_L_str_6:
        db 80,67,77,32,117,110,97,118,97,105,108,97,98,108,101,0
ufmod_examples_L_str_7:
        db 69,114,114,111,114,0
ufmod_examples_L_str_8:
        db 117,70,77,79,68,32,114,117,108,101,90,33,0
ufmod_examples_L_str_9:
        db 79,75,0
ufmod_examples_L_str_10:
        db 49,0
ufmod_examples_L_str_11:
        db 50,0
ufmod_examples_L_str_12:
        db 51,0
ufmod_examples_L_str_13:
        db 82,101,115,117,109,101,0
ufmod_examples_L_str_14:
        db 80,97,117,115,101,0
        align 16
ufmod_examples_L__const_draw_pos:
        db 79,114,100,101,114,32,48,48,48,32,32,82,111,119,32,48,48,48,0
        align 16
ufmod_examples_L__const_draw_level:
        db 48,48,58,48,48,32,32,32,32,32,32,32,86,111,108,32,50,53,0
virtual at example_bss
        align 4
mini:
        rb 4
        align 4
volume:
        rb 4
        align 4
paused:
        rb 4
        align 4
details:
        rb 4
        align 16
path:
        rb 4096
        align 4
error:
        rb 4
        align 4
selected:
        rb 4
assert $-example_bss<=16384
end virtual
