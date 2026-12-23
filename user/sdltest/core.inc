; Generated native x86-64 assembly.
SDL_GetError:
        push rbp
        mov rbp, rsp
        mov rcx, qword[video+2344]
        test rcx, rcx
        lea rax, [sdl_L_str]
        cmovne rax, rcx
        pop rbp
        ret
SDL_GetTicks:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        mov esi, 164
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        imul eax, edx, 10
        sub eax, dword[video+2192]
        pop rbp
        ret
SDL_Delay:
        push rbp
        mov rbp, rsp
        mov eax, edi
        add rax, 9
        push 10
        pop rdi
        xor edx, edx
        div rdi
        push 4
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
SDL_MixAudio:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rsi
        test ecx, ecx
        jle sdl_LBB3_5
        mov eax, ecx
        mov ecx, 128
        cmp eax, ecx
        cmovae eax, ecx
        mov dword[rbp - 48], eax
        movzx eax, word[device+4]
        mov ecx, eax
        shr ecx, 3
        and ecx, 31
        je sdl_LBB3_5
        mov r14d, edx
        mov r12, rdi
        movzx eax, ax
        mov dword[rbp - 44], eax
        mov qword[rbp - 64], rcx
        mov r13d, dword[rbp - 44]
sdl_LBB3_3:
        sub r14d, ecx
        jb sdl_LBB3_5
        mov rdi, r12
        mov esi, r13d
        call sample_read
        mov ebx, eax
        mov r15, qword[rbp - 56]
        mov rdi, r15
        mov esi, r13d
        call sample_read
        imul eax, dword[rbp - 48]
        cdq
        mov ecx, 128
        idiv ecx
        add ebx, eax
        mov rdi, r12
        mov esi, r13d
        mov edx, ebx
        call sample_write
        mov rcx, qword[rbp - 64]
        add r12, rcx
        add r15, rcx
        mov qword[rbp - 56], r15
        jmp sdl_LBB3_3
sdl_LBB3_5:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sample_write:
        push rbp
        mov rbp, rsp
        cmp edx, -32767
        mov eax, -32768
        cmovge eax, edx
        mov ecx, 32767
        cmp eax, ecx
        cmovge eax, ecx
        mov ecx, 32768
        lea edx, [rax + rcx]
        and ecx, esi
        xor ecx, edx
        cmp sil, 8
        jne sdl_LBB4_2
        mov byte[rdi], ch
        jmp sdl_LBB4_5
sdl_LBB4_2:
        bt esi, 12
        jb sdl_LBB4_3
        mov byte[rdi], al
        mov byte[rdi + 1], ch
        jmp sdl_LBB4_5
sdl_LBB4_3:
        mov byte[rdi], ch
        mov byte[rdi + 1], al
sdl_LBB4_5:
        pop rbp
        ret
sample_read:
        push rbp
        mov rbp, rsp
        mov eax, esi
        movzx ecx, byte[rdi]
        cmp al, 8
        jne sdl_LBB5_2
        shl ecx, 8
        jmp sdl_LBB5_6
sdl_LBB5_2:
        bt eax, 12
        jb sdl_LBB5_3
        movzx edx, byte[rdi + 1]
        shl edx, 8
        jmp sdl_LBB5_5
sdl_LBB5_3:
        shl ecx, 8
        movzx edx, byte[rdi + 1]
sdl_LBB5_5:
        or ecx, edx
sdl_LBB5_6:
        and eax, 32768
        xor eax, ecx
        add eax, -32768
        pop rbp
        ret
SDL_GetAudioStatus:
        push rbp
        mov rbp, rsp
        mov eax, dword[device+56]
        pop rbp
        ret
SDL_LockAudio:
        cmp qword[device+32], 0
        je sdl_LBB7_5
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        push 1
        pop r14
        push 10
        pop rbx
sdl_LBB7_2:
        mov eax, r14d
        xchg dword[device+52], eax
        test eax, eax
        je sdl_LBB7_4
        mov edi, ebx
        call SDL_Delay
        jmp sdl_LBB7_2
sdl_LBB7_4:
        pop rbx
        pop r14
        pop rbp
sdl_LBB7_5:
        ret
SDL_UnlockAudio:
        push rbp
        mov rbp, rsp
        mov dword[device+52], 0
        pop rbp
        ret
sdl_audio_worker:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        push 1
        pop r14
        push 13
        pop r12
        push 62
        pop r13
        lea rbx, [device]
        mov r15d, 48000
sdl_LBB9_1:
        mov eax, dword[device+56]
        test eax, eax
        je sdl_LBB9_21
        mov eax, dword[device+56]
        cmp eax, 1
        jne sdl_LBB9_4
        mov eax, r14d
        xchg dword[device+52], eax
        test eax, eax
        je sdl_LBB9_5
sdl_LBB9_4:
        push 10
        pop rdi
        call SDL_Delay
        jmp sdl_LBB9_1
sdl_LBB9_5:
        mov rdi, r12
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        mov ecx, dword[device+56]
        cmp ecx, 1
        sete dl
        cmp rax, 2
        setb cl
        and cl, dl
        cmp cl, 1
        jne sdl_LBB9_17
        mov qword[rbp - 48], rax
        movzx r13d, byte[device+6]
        cmp dword[device+76], -1
        jne sdl_LBB9_8
        lea rdi, [device+80]
        call audio_frame
        lea rdi, [device+88]
        call audio_frame
        and dword[device+76], 0
sdl_LBB9_8:
        lea r8d, [2*r13]
        lea r12, [device+96]
        xor r14d, r14d
        mov qword[rbp - 56], r8
sdl_LBB9_9:
        cmp r14, 1024
        je sdl_LBB9_19
        mov ecx, dword[device+76]
        xor esi, esi
sdl_LBB9_11:
        cmp r13, rsi
        je sdl_LBB9_12
        movsxd rdi, dword[rbx + 4*rsi + 80]
        movsxd rax, dword[rbx + 4*rsi + 88]
        sub rax, rdi
        imul rax, rcx
        cqo
        idiv r15
        add eax, edi
        mov word[r12 + 2*rsi], ax
        inc rsi
        jmp sdl_LBB9_11
sdl_LBB9_12:
        add ecx, dword[device]
        mov dword[device+76], ecx
        cmp ecx, 47999
        jbe sdl_LBB9_16
        add ecx, -48000
        mov dword[device+76], ecx
        xor eax, eax
sdl_LBB9_14:
        cmp r13, rax
        je sdl_LBB9_15
        mov ecx, dword[rbx + 4*rax + 88]
        mov dword[rbx + 4*rax + 80], ecx
        inc rax
        jmp sdl_LBB9_14
sdl_LBB9_15:
        lea rdi, [device+88]
        call audio_frame
        mov r8, qword[rbp - 56]
sdl_LBB9_16:
        inc r14
        add r12, r8
        jmp sdl_LBB9_9
sdl_LBB9_17:
        test rax, rax
        js sdl_LBB9_18
sdl_LBB9_20:
        mov dword[device+52], 0
        test rax, rax
        je sdl_LBB9_1
        jmp sdl_LBB9_4
sdl_LBB9_19:
        movzx r8d, byte[device+6]
        mov r13d, r8d
        shl r13d, 11
        push 13
        pop r12
        mov rdi, r12
        push 61
        pop rsi
        lea rdx, [device+96]
        mov rcx, r13
        xor r9d, r9d
        call sdl_sys
        cmp rax, r13
        push 1
        pop r14
        push 62
        pop r13
        mov rax, qword[rbp - 48]
        je sdl_LBB9_20
sdl_LBB9_18:
        mov dword[device+56], 0
        mov dword[device+52], 0
        jmp sdl_LBB9_1
sdl_LBB9_21:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SDL_AudioInit:
        push rbp
        mov rbp, rsp
        mov dword[device+48], 1
        xor eax, eax
        pop rbp
        ret
SDL_AudioDriverName:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        jle sdl_LBB11_8
        test rdi, rdi
        je sdl_LBB11_8
        cmp dword[device+48], 0
        je sdl_LBB11_8
        dec esi
        xor eax, eax
        lea rcx, [sdl_L_str_1]
sdl_LBB11_4:
        cmp rsi, rax
        je sdl_LBB11_7
        cmp rax, 12
        je sdl_LBB11_7
        mov dl, byte[rax + rcx]
        mov byte[rdi + rax], dl
        inc rax
        jmp sdl_LBB11_4
sdl_LBB11_7:
        mov byte[rdi + rax], 0
        mov rax, rdi
sdl_LBB11_8:
        pop rbp
        ret
SDL_OpenAudio:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp dword[device+48], 0
        je sdl_LBB12_1
        cmp qword[device+32], 0
        je sdl_LBB12_5
        lea rax, [sdl_L_str_3]
        jmp sdl_LBB12_2
sdl_LBB12_1:
        lea rax, [sdl_L_str_2]
        jmp sdl_LBB12_2
sdl_LBB12_5:
        mov r14, rdi
        test rdi, rdi
        je sdl_LBB12_8
        cmp qword[r14 + 16], 0
        je sdl_LBB12_8
        mov rbx, rsi
        mov rdi, r14
        call audio_valid
        test eax, eax
        je sdl_LBB12_8
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB12_10
        movups xmm0, dqword[r14]
        movups xmm1, dqword[r14 + 16]
        movups dqword[device], xmm0
        movups dqword[device+16], xmm1
        cmp word[device+8], 0
        jne sdl_LBB12_13
        mov word[device+8], 1024
sdl_LBB12_13:
        lea rdi, [device]
        call audio_size
        mov edx, dword[device+12]
        mov dword[device+72], edx
        or dword[device+76], -1
        add edx, 65536
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        jle sdl_LBB12_14
        mov r15, rax
        mov qword[device+64], rax
        mov qword[device+40], rax
        and dword[device+52], 0
        mov dword[device+56], 2
        lea rdx, [sdl_audio_entry]
        xor r14d, r14d
        push 10
        pop rdi
        push 55
        pop rsi
        xor ecx, ecx
        mov r8, rax
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        jle sdl_LBB12_16
        mov qword[device+32], rax
        test rbx, rbx
        je sdl_LBB12_19
        movups xmm0, dqword[device+16]
        movups dqword[rbx + 16], xmm0
        movups xmm0, dqword[device]
        movups dqword[rbx], xmm0
        jmp sdl_LBB12_19
sdl_LBB12_8:
        lea rax, [sdl_L_str_4]
sdl_LBB12_2:
        mov qword[video+2344], rax
        push -1
        pop r14
sdl_LBB12_19:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB12_10:
        lea rax, [sdl_L_str_5]
        jmp sdl_LBB12_2
sdl_LBB12_14:
        lea rax, [sdl_L_str_6]
        jmp sdl_LBB12_2
sdl_LBB12_16:
        mov dword[device+56], 0
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        lea rax, [sdl_L_str_7]
        jmp sdl_LBB12_2
audio_valid:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi + 6]
        dec cl
        xor eax, eax
        cmp cl, 1
        ja sdl_LBB13_8
        movzx ecx, word[rdi + 4]
        cmp ecx, 8
        je sdl_LBB13_7
        cmp ecx, 16
        je sdl_LBB13_7
        cmp ecx, 4112
        je sdl_LBB13_7
        cmp ecx, 32776
        je sdl_LBB13_7
        cmp ecx, 36880
        je sdl_LBB13_7
        cmp ecx, 32784
        jne sdl_LBB13_8
sdl_LBB13_7:
        mov ecx, -8000
        add ecx, dword[rdi]
        xor eax, eax
        cmp ecx, 40001
        setb al
sdl_LBB13_8:
        pop rbp
        ret
audio_size:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4]
        cmp ax, 8
        sete cl
        shl cl, 7
        mov byte[rdi + 7], cl
        movzx ecx, word[rdi + 8]
        movzx edx, byte[rdi + 6]
        imul edx, ecx
        shr eax, 3
        and eax, 31
        imul eax, edx
        mov dword[rdi + 12], eax
        pop rbp
        ret
SDL_PauseAudio:
        cmp qword[device+32], 0
        je sdl_LBB15_5
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call SDL_LockAudio
        mov eax, dword[device+56]
        test eax, eax
        je sdl_LBB15_4
        xor eax, eax
        test ebx, ebx
        setne al
        inc eax
        mov dword[device+56], eax
        test ebx, ebx
        je sdl_LBB15_4
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
sdl_LBB15_4:
        mov dword[device+52], 0
        add rsp, 8
        pop rbx
        pop rbp
sdl_LBB15_5:
        ret
SDL_CloseAudio:
        mov rdx, qword[device+32]
        test rdx, rdx
        je sdl_LBB16_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov dword[device+56], 0
        push 10
        pop rbx
        push 36
        pop r14
        push 10
        pop r15
sdl_LBB16_2:
        mov rdi, rbx
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB16_4
        mov edi, r15d
        call SDL_Delay
        mov rdx, qword[device+32]
        jmp sdl_LBB16_2
sdl_LBB16_4:
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        mov rdx, qword[device+40]
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        and qword[device+32], 0
        and word[device+4], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
sdl_LBB16_5:
        ret
SDL_AudioQuit:
        push rbp
        mov rbp, rsp
        call SDL_CloseAudio
        and dword[device+48], 0
        pop rbp
        ret
SDL_LoadWAV:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov rbx, rsi
        movq xmm0, rsi
        movq xmm1, rdi
        punpcklqdq xmm1, xmm0
        movq xmm0, rcx
        movq xmm2, rdx
        punpcklqdq xmm2, xmm0
        pxor xmm0, xmm0
        pcmpeqd xmm2, xmm0
        pcmpeqd xmm1, xmm0
        movdqa xmm0, xmm1
        shufps xmm0, xmm2, 221
        shufps xmm1, xmm2, 136
        andps xmm1, xmm0
        movmskps eax, xmm1
        test eax, eax
        je sdl_LBB18_3
        lea rax, [sdl_L_str_8]
sdl_LBB18_2:
        mov qword[video+2344], rax
        xor ebx, ebx
        jmp sdl_LBB18_34
sdl_LBB18_3:
        mov r14, rcx
        mov r15, rdx
        mov rsi, rdi
        and qword[rdx], 0
        and dword[rcx], 0
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB18_4
        xorps xmm0, xmm0
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 144], xmm0
        push 7
        pop rdi
        push 2
        pop rcx
        mov qword[rbp - 80], rax
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        cmp rax, 12
        jge sdl_LBB18_6
sdl_LBB18_32:
        xor ebx, ebx
        push 6
        pop rdi
        mov rsi, qword[rbp - 80]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        lea rax, [sdl_L_str_10]
        mov qword[video+2344], rax
sdl_LBB18_34:
        mov rax, rbx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB18_4:
        lea rax, [sdl_L_str_9]
        jmp sdl_LBB18_2
sdl_LBB18_6:
        mov r13, rax
        lea rdx, [rbp - 64]
        push 12
        pop r12
        mov rdi, qword[rbp - 80]
        xor esi, esi
        mov rcx, r12
        call wav_read
        test eax, eax
        je sdl_LBB18_32
        cmp dword[rbp - 64], 1179011410
        jne sdl_LBB18_32
        cmp dword[rbp - 56], 1163280727
        jne sdl_LBB18_32
        mov eax, dword[rbp - 60]
        mov qword[rbp - 104], rax
        add rax, 8
        cmp rax, r13
        ja sdl_LBB18_32
        mov qword[rbp - 96], 0
        mov dword[rbp - 84], 0
        mov qword[rbp - 72], 0
sdl_LBB18_11:
        mov r13, qword[rbp - 104]
        sub r13, r12
        jl sdl_LBB18_32
        mov rdi, qword[rbp - 80]
        mov rsi, r12
        lea rdx, [rbp - 64]
        push 8
        pop rcx
        call wav_read
        test eax, eax
        je sdl_LBB18_32
        mov r8d, dword[rbp - 60]
        cmp r13, r8
        jl sdl_LBB18_32
        add r12, 8
        mov eax, dword[rbp - 64]
        cmp eax, 544501094
        jne sdl_LBB18_25
        cmp r8d, 16
        jb sdl_LBB18_32
        mov rdi, qword[rbp - 80]
        mov rsi, r12
        lea rdx, [rbp - 64]
        mov qword[rbp - 152], r12
        push 16
        pop rcx
        mov r12, r8
        call wav_read
        test eax, eax
        je sdl_LBB18_32
        cmp word[rbp - 64], 1
        jne sdl_LBB18_32
        movzx eax, word[rbp - 62]
        mov qword[rbp - 96], rax
        cmp ax, 2
        ja sdl_LBB18_32
        movzx eax, word[rbp - 50]
        cmp eax, 16
        je sdl_LBB18_21
        cmp eax, 8
        jne sdl_LBB18_32
sdl_LBB18_21:
        cmp ax, 8
        movsxd r13, dword[rbp - 60]
        mov dword[rbp - 144], r13d
        mov dword[rbp - 72], eax
        mov rax, qword[rbp - 96]
        mov byte[rbp - 138], al
        mov eax, 32784
        push 8
        pop rcx
        cmove eax, ecx
        mov dword[rbp - 84], eax
        mov word[rbp - 140], ax
        lea rdi, [rbp - 144]
        call audio_valid
        mov r8, r12
        mov r12, qword[rbp - 152]
        test eax, eax
        mov eax, dword[rbp - 72]
        je sdl_LBB18_32
        movzx eax, ax
        shr eax, 3
        imul eax, dword[rbp - 96]
        cmp ax, word[rbp - 52]
        jne sdl_LBB18_32
        movzx edx, ax
        mov eax, dword[rbp - 56]
        mov qword[rbp - 72], rdx
        imul r13, rdx
        cmp r13, rax
        jne sdl_LBB18_32
        jmp sdl_LBB18_24
sdl_LBB18_25:
        cmp eax, 1635017060
        jne sdl_LBB18_24
        cmp qword[rbp - 72], 0
        jne sdl_LBB18_27
sdl_LBB18_24:
        mov eax, r8d
        and eax, 1
        add r12, r8
        add r12, rax
        jmp sdl_LBB18_11
sdl_LBB18_27:
        test r8d, r8d
        je sdl_LBB18_32
        mov rax, r8
        xor edx, edx
        div qword[rbp - 72]
        test rdx, rdx
        jne sdl_LBB18_32
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, r8
        xor ecx, ecx
        mov r13, r8
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        jle sdl_LBB18_32
        mov rcx, r13
        mov rsi, r12
        mov r12, qword[rbp - 80]
        mov rdi, r12
        mov r13, rax
        mov rdx, rax
        mov qword[rbp - 104], rcx
        call wav_read
        test eax, eax
        je sdl_LBB18_31
        mov word[rbp - 136], 4096
        mov ecx, dword[rbp - 84]
        cmp cx, 8
        sete al
        shl al, 7
        mov byte[rbp - 137], al
        movzx eax, byte[rbp - 96]
        shl ecx, 9
        movzx ecx, cx
        imul ecx, eax
        mov dword[rbp - 132], ecx
        mov qword[r15], r13
        mov rax, qword[rbp - 104]
        mov dword[r14], eax
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        movaps xmm0, dqword[rbp - 144]
        movaps xmm1, dqword[rbp - 128]
        movups dqword[rbx], xmm0
        movups dqword[rbx + 16], xmm1
        jmp sdl_LBB18_34
sdl_LBB18_31:
        mov rdi, r13
        call SDL_FreeWAV
        jmp sdl_LBB18_32
SDL_FreeWAV:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB19_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
sdl_LBB19_1:
        pop rbp
        ret
SDL_WM_SetCaption:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        test rdi, rdi
        je sdl_LBB20_5
        lea rax, [video]
sdl_LBB20_2:
        cmp rcx, 127
        je sdl_LBB20_5
        mov dl, byte[rdi + rcx]
        test dl, dl
        je sdl_LBB20_5
        mov byte[rcx + rax + 2212], dl
        inc rcx
        jmp sdl_LBB20_2
sdl_LBB20_5:
        lea rdx, [video+2212]
        lea rax, [video]
        mov byte[rcx + rax + 2212], 0
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
SDL_Init:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test edi, -49
        je sdl_LBB21_2
        lea rax, [sdl_L_str_11]
        mov qword[video+2344], rax
        push -1
        pop rbx
        jmp sdl_LBB21_7
sdl_LBB21_2:
        test dil, 16
        je sdl_LBB21_4
        mov dword[device+48], 1
sdl_LBB21_4:
        cmp dword[video+2188], 0
        jne sdl_LBB21_6
        push 13
        pop rdi
        mov esi, 164
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        imul eax, edx, 10
        mov dword[video+2192], eax
sdl_LBB21_6:
        mov dword[video+2188], 1
        and qword[video+2344], 0
        xor ebx, ebx
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
sdl_LBB21_7:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
SDL_Quit:
        push rbp
        mov rbp, rsp
        call SDL_AudioQuit
        call release_video
        and dword[video+2188], 0
        push 13
        pop rdi
        push 72
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
release_video:
        push rbp
        mov rbp, rsp
        cmp dword[video+2184], 0
        je sdl_LBB23_2
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
sdl_LBB23_2:
        and dword[video+2184], 0
        mov rdx, qword[video+32]
        test rdx, rdx
        je sdl_LBB23_4
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
sdl_LBB23_4:
        and qword[video+32], 0
        and qword[input+16], 0
        xorps xmm0, xmm0
        movaps dqword[input], xmm0
        push 24
        pop rax
        lea rcx, [input]
sdl_LBB23_5:
        cmp rax, 347
        je sdl_LBB23_7
        mov byte[rax + rcx], 0
        inc rax
        jmp sdl_LBB23_5
sdl_LBB23_7:
        pop rbp
        ret
SDL_GetVideoSurface:
        push rbp
        mov rbp, rsp
        lea rax, [video]
        mov rcx, qword[video+32]
        test rcx, rcx
        cmove rax, rcx
        pop rbp
        ret
SDL_MapRGB:
        mov r8d, ecx
        mov rcx, qword[rdi]
        test rcx, rcx
        je sdl_LBB25_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        mov edi, dword[rcx]
        movzx esi, sil
        movzx edx, dl
        movzx r8d, r8b
        xor r9d, r9d
        test edi, edi
        cmovle edi, r9d
        push -1
        pop r10
        xor eax, eax
sdl_LBB25_2:
        cmp rdi, r9
        je sdl_LBB25_7
        mov rbx, qword[rcx + 8]
        movzx r11d, byte[rbx + 4*r9]
        mov r14d, esi
        sub r14d, r11d
        movzx r15d, byte[rbx + 4*r9 + 1]
        mov r11d, edx
        sub r11d, r15d
        movzx r15d, byte[rbx + 4*r9 + 2]
        mov ebx, r8d
        sub ebx, r15d
        imul r14d, r14d
        imul r11d, r11d
        add r11d, r14d
        imul ebx, ebx
        lea r15d, [r11 + rbx]
        mov r14d, r9d
        cmp r15d, r10d
        jb sdl_LBB25_5
        mov r14d, eax
sdl_LBB25_5:
        add r11d, ebx
        je sdl_LBB25_6
        cmp r11d, r10d
        cmovb r10d, r11d
        inc r9
        mov eax, r14d
        jmp sdl_LBB25_2
sdl_LBB25_8:
        lea rax, [video+56]
        movzx esi, sil
        cmp rdi, rax
        je sdl_LBB25_9
        mov cl, byte[rdi + 10]
        shr esi, cl
        mov cl, byte[rdi + 14]
        shl esi, cl
        mov cl, byte[rdi + 11]
        movzx eax, dl
        shr eax, cl
        mov cl, byte[rdi + 15]
        shl eax, cl
        movzx edx, r8b
        mov cl, byte[rdi + 12]
        shr edx, cl
        mov cl, byte[rdi + 16]
        shl edx, cl
        or eax, esi
        or eax, dword[rdi + 32]
        or eax, edx
        ret
sdl_LBB25_6:
        mov eax, r14d
sdl_LBB25_7:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB25_9:
        shl esi, 16
        movzx ecx, dl
        shl ecx, 8
        or ecx, esi
        movzx eax, r8b
        or eax, ecx
        ret
        align 16
sdl_LCPI26_0:
        dd 16711680
        dd 65280
        dd 255
        dd 0
SDL_SetVideoMode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        test edx, edx
        push 32
        pop r15
        cmovne r15d, edx
        lea r12, [sdl_L_str_12]
        cmp esi, 8192
        jg sdl_LBB26_35
        mov r14d, edi
        cmp edi, 8192
        jg sdl_LBB26_35
        mov ebx, esi
        test esi, esi
        jle sdl_LBB26_35
        test r14d, r14d
        jle sdl_LBB26_35
        cmp dword[video+2188], 0
        je sdl_LBB26_35
        mov r13d, ecx
        cmp r15d, 32
        je sdl_LBB26_7
        cmp r15d, 8
        jne sdl_LBB26_35
sdl_LBB26_7:
        mov ecx, r14d
        mov edx, ebx
        mov rax, rdx
        imul rax, rcx
        cmp rax, 16777216
        ja sdl_LBB26_35
        mov r12, rdx
        mov qword[rbp - 56], rcx
        call release_video
        and r13d, -2147483648
        jne sdl_LBB26_9
        mov edx, ebx
        shl edx, 16
        or edx, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 14680256
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB26_16
        mov dword[rbp - 48], r13d
        cmp byte[video+2212], 0
        mov rcx, r12
        mov r9, r12
        mov r10, qword[rbp - 56]
        mov r8d, ebx
        mov esi, r14d
        jne sdl_LBB26_19
        lea rdi, [sdl_L_str_15]
        call SDL_WM_SetCaption
        mov rcx, r12
        mov r9, r12
        mov r10, qword[rbp - 56]
        mov r8d, ebx
        mov esi, r14d
        jmp sdl_LBB26_19
sdl_LBB26_9:
        push 13
        pop rdi
        push 28
        pop rsi
        push 6
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB26_10
        mov r8, rdx
        movzx esi, r8w
        shr r8d, 16
        jmp sdl_LBB26_14
sdl_LBB26_16:
        lea r12, [sdl_L_str_14]
        jmp sdl_LBB26_34
sdl_LBB26_10:
        push 13
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB26_12
        mov esi, 1024
        mov r8d, 768
sdl_LBB26_14:
        mov dword[rbp - 48], r13d
        mov dword[video+2184], 1
        mov r10d, esi
        mov r9d, r8d
        mov rcx, r12
sdl_LBB26_19:
        mov qword[rbp - 72], rcx
        mov eax, r15d
        shr eax, 3
        mov dword[rbp - 60], eax
        imul eax, r14d
        add eax, 3
        and eax, -4
        mov qword[rbp - 104], rax
        mov rdi, rax
        imul rdi, rcx
        cmp dword[video+2184], 0
        sete al
        cmp r15d, 8
        sete cl
        cmp esi, r14d
        setne dl
        or dl, cl
        cmp r8d, ebx
        setne cl
        or cl, dl
        or cl, al
        mov qword[rbp - 88], r9
        mov rdx, r9
        mov qword[rbp - 80], r10
        imul rdx, r10
        shl rdx, 2
        xor eax, eax
        mov byte[rbp - 41], cl
        test cl, cl
        cmove rdx, rax
        mov qword[rbp - 96], rdi
        add rdx, rdi
        mov r13d, esi
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        mov r12, r8
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        jle sdl_LBB26_20
        mov rcx, rax
        mov dword[video+2176], r13d
        mov dword[video+2180], r12d
        mov dword[video+2204], r13d
        mov dword[video+2208], r12d
        mov rdx, qword[rbp - 80]
        imul rdx, qword[rbp - 72]
        mov rax, qword[rbp - 88]
        imul rax, qword[rbp - 56]
        cmp rdx, rax
        jbe sdl_LBB26_23
        xor edx, edx
        div ebx
        mov dword[video+2204], eax
        mov esi, r12d
        jmp sdl_LBB26_24
sdl_LBB26_20:
        lea r12, [sdl_L_str_16]
        jmp sdl_LBB26_34
sdl_LBB26_23:
        mov eax, edx
        xor edx, edx
        div r14d
        mov esi, eax
        mov dword[video+2208], eax
        mov eax, r13d
sdl_LBB26_24:
        test eax, eax
        jne sdl_LBB26_26
        mov dword[video+2204], 1
        push 1
        pop rax
sdl_LBB26_26:
        test esi, esi
        jne sdl_LBB26_28
        push 1
        pop rsi
        mov dword[video+2208], 1
sdl_LBB26_28:
        sub r13d, eax
        mov eax, r13d
        cdq
        push 2
        pop rdi
        idiv edi
        mov dword[video+2196], eax
        sub r12d, esi
        mov eax, r12d
        cdq
        idiv edi
        mov dword[video+2200], eax
        xor eax, eax
        cmp byte[rbp - 41], 0
        cmovne rax, qword[rbp - 96]
        add rax, rcx
        mov qword[video+2168], rax
        mov eax, dword[rbp - 48]
        mov dword[video], eax
        and dword[video+4], 0
        lea rax, [video+56]
        mov qword[video+8], rax
        mov dword[video+16], r14d
        mov dword[video+20], ebx
        mov rax, qword[rbp - 104]
        mov word[video+24], ax
        and dword[video+26], 0
        and word[video+30], 0
        mov qword[video+32], rcx
        and dword[video+40], 0
        mov word[video+44], r14w
        mov word[video+46], bx
        xorps xmm0, xmm0
        movups dqword[video+48], xmm0
        mov byte[video+64], r15b
        mov eax, dword[rbp - 60]
        mov byte[video+65], al
        mov rax, 8864946716672
        mov qword[video+66], rax
        and word[video+74], 0
        movaps xmm0, dqword[sdl_LCPI26_0]
        movups dqword[video+76], xmm0
        and dword[video+92], 0
        mov byte[video+96], -1
        and dword[video+97], 0
        and dword[video+100], 0
        cmp r15d, 8
        jne sdl_LBB26_32
        mov qword[video+104], 256
        lea rax, [video+104]
        lea rcx, [video+120]
        mov qword[video+112], rcx
        mov qword[video+56], rax
        and dword[video+84], 0
        and qword[video+76], 0
        mov si, 7
        lea rdi, [video]
        mov r8d, 255
        xor r9d, r9d
sdl_LBB26_30:
        cmp r9, 256
        je sdl_LBB26_32
        mov eax, r9d
        shr eax, 5
        imul eax, eax, 255
        xor edx, edx
        div si
        mov ecx, eax
        mov eax, r9d
        shr eax, 2
        and eax, 7
        imul eax, eax, 255
        xor edx, edx
        div si
        mov edx, r9d
        and dl, 3
        movzx edx, dl
        imul edx, edx, 85
        mov byte[rdi + 4*r9 + 120], cl
        mov byte[rdi + 4*r9 + 121], al
        mov byte[rdi + 4*r9 + 122], dl
        mov byte[rdi + 4*r9 + 123], 0
        and ecx, r8d
        shl ecx, 16
        shl eax, 8
        movzx eax, ax
        or eax, ecx
        and edx, r8d
        or edx, eax
        mov dword[rdi + 4*r9 + 1144], edx
        inc r9
        jmp sdl_LBB26_30
sdl_LBB26_32:
        lea rbx, [video]
        mov rdi, rbx
        call SDL_Flip
        test eax, eax
        jns sdl_LBB26_36
        lea r12, [sdl_L_str_17]
        jmp sdl_LBB26_34
sdl_LBB26_12:
        lea r12, [sdl_L_str_13]
sdl_LBB26_34:
        call release_video
sdl_LBB26_35:
        mov qword[video+2344], r12
        xor ebx, ebx
sdl_LBB26_36:
        mov rax, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SDL_Flip:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea r14, [sdl_L_str_21]
        test rdi, rdi
        je sdl_LBB27_18
        lea rcx, [video]
        mov rax, qword[video+32]
        test rax, rax
        cmovne rax, rcx
        cmp rdi, rax
        jne sdl_LBB27_18
        cmp dword[rdi + 48], 0
        je sdl_LBB27_3
sdl_LBB27_18:
        mov qword[video+2344], r14
        push -1
        pop rbx
sdl_LBB27_19:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
sdl_LBB27_3:
        mov r10, qword[video+2168]
        mov rsi, qword[rdi + 32]
        cmp r10, rsi
        je sdl_LBB27_13
        xor r8d, r8d
sdl_LBB27_5:
        mov r9d, dword[video+2208]
        cmp r8d, r9d
        jge sdl_LBB27_13
        movsxd r11, dword[video+2196]
        mov eax, dword[rdi + 20]
        imul eax, r8d
        cdq
        idiv r9d
        movzx edx, word[rdi + 24]
        movsxd r9, eax
        imul r9, rdx
        add r9, rsi
        mov eax, dword[video+2200]
        add eax, r8d
        imul eax, dword[video+2176]
        cdqe
        shl rax, 2
        lea r11, [rax + 4*r11]
        add r11, r10
        xor ebx, ebx
sdl_LBB27_7:
        movsxd r14, dword[video+2204]
        cmp rbx, r14
        jge sdl_LBB27_8
        mov eax, dword[rdi + 16]
        imul eax, ebx
        cdq
        idiv r14d
        mov rdx, qword[rdi + 8]
        cmp qword[rdx], 0
        cdqe
        je sdl_LBB27_11
        movzx eax, byte[r9 + rax]
        lea rax, [rcx + 4*rax]
        add rax, 1144
        jmp sdl_LBB27_12
sdl_LBB27_11:
        lea rax, [r9 + 4*rax]
sdl_LBB27_12:
        mov eax, dword[rax]
        mov dword[r11 + 4*rbx], eax
        inc rbx
        jmp sdl_LBB27_7
sdl_LBB27_8:
        inc r8d
        jmp sdl_LBB27_5
sdl_LBB27_13:
        cmp dword[video+2184], 0
        je sdl_LBB27_16
        movsxd r9, dword[video+2180]
        xor ebx, ebx
        push 13
        pop rdi
        push 28
        pop rsi
        push 1
        pop rdx
        mov rcx, r10
        xor r8d, r8d
        call sdl_sys
        lea r14, [sdl_L_str_22]
        test rax, rax
        js sdl_LBB27_18
        push 13
        pop rdi
        push 28
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB27_18
        jmp sdl_LBB27_19
sdl_LBB27_16:
        movsxd r8, dword[rdi + 16]
        movsxd r9, dword[rdi + 20]
        push 1
        pop rdi
        mov edx, 192
        mov ecx, 224
        mov rsi, r10
        call sdl_sys
        xor ebx, ebx
        test rax, rax
        jns sdl_LBB27_19
        lea r14, [sdl_L_str_23]
        jmp sdl_LBB27_18
SDL_LockSurface:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB28_2
        cmp qword[rdi + 32], 0
        je sdl_LBB28_2
        inc dword[rdi + 48]
        xor eax, eax
        jmp sdl_LBB28_4
sdl_LBB28_2:
        lea rax, [sdl_L_str_18]
        mov qword[video+2344], rax
        push -1
        pop rax
sdl_LBB28_4:
        pop rbp
        ret
SDL_UnlockSurface:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB29_3
        mov eax, dword[rdi + 48]
        test eax, eax
        je sdl_LBB29_3
        dec eax
        mov dword[rdi + 48], eax
sdl_LBB29_3:
        pop rbp
        ret
SDL_CreateRGBSurface:
        push rbp
        mov rbp, rsp
        mov eax, r9d
        mov r9d, r8d
        mov r10d, dword[rbp + 16]
        mov r11d, dword[rbp + 24]
        sub rsp, 8
        xor edi, edi
        xor r8d, r8d
        push r11
        push r10
        push rax
        call new_surface
        add rsp, 32
        pop rbp
        ret
new_surface:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r13d, ecx
        mov r14d, esi
        mov eax, -32768
        lea ecx, [r14 + rax]
        mov esi, -32767
        cmp ecx, esi
        setb cl
        add eax, edx
        cmp eax, esi
        setb al
        or al, cl
        je sdl_LBB31_1
sdl_LBB31_3:
        lea rax, [sdl_L_str_28]
        jmp sdl_LBB31_4
sdl_LBB31_1:
        cmp r13d, 32
        ja sdl_LBB31_3
        mov eax, r13d
        mov rcx, 4311843074
        bt rcx, rax
        jae sdl_LBB31_3
        mov r15d, r8d
        lea esi, [r13 + 7]
        mov ebx, esi
        shr ebx, 3
        lea eax, [r14 + 7]
        shr eax, 3
        mov ecx, ebx
        imul ecx, r14d
        cmp r13d, 1
        cmove ecx, eax
        lea eax, [rcx + 3]
        and eax, 2147483644
        test rdi, rdi
        cmove r15d, eax
        cmp r15d, ecx
        setge al
        cmp r15d, 65536
        setl cl
        test al, cl
        jne sdl_LBB31_7
        lea rax, [sdl_L_str_29]
        jmp sdl_LBB31_4
sdl_LBB31_7:
        mov dword[rbp - 60], esi
        xor r8d, r8d
        mov ecx, 0
        mov r10d, 0
        mov r11d, 0
        cmp r13d, 9
        jb sdl_LBB31_11
        mov r8d, dword[rbp + 32]
        mov ecx, dword[rbp + 24]
        mov r10d, dword[rbp + 16]
        mov eax, r10d
        or eax, r9d
        or eax, ecx
        je sdl_LBB31_10
        mov r11d, r9d
        jmp sdl_LBB31_11
sdl_LBB31_10:
        cmp r13d, 16
        mov eax, 63488
        mov ecx, 16711680
        cmove ecx, eax
        mov eax, 2016
        mov esi, 65280
        cmove esi, eax
        cmp r13d, 15
        mov r11d, 31744
        cmovne r11d, ecx
        mov r10d, 992
        cmovne r10d, esi
        cmp r13d, 17
        push 31
        pop rax
        mov ecx, 255
        cmovb ecx, eax
sdl_LBB31_11:
        mov dword[rbp - 64], r11d
        mov dword[rbp - 52], r10d
        mov dword[rbp - 48], ecx
        mov dword[rbp - 44], r8d
        mov eax, r15d
        mov dword[rbp - 56], edx
        mov edx, edx
        imul rdx, rax
        mov eax, 1144
        add rdx, rax
        mov qword[rbp - 72], rdi
        test rdi, rdi
        cmovne rdx, rax
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        jle sdl_LBB31_12
        mov r12, rax
        mov byte[rax + 64], r13b
        mov byte[rax + 65], bl
        mov edi, dword[rbp - 64]
        mov dword[rax + 76], edi
        mov r8d, dword[rbp - 52]
        mov dword[rax + 80], r8d
        mov edx, dword[rbp - 48]
        mov dword[rax + 84], edx
        mov esi, dword[rbp - 44]
        mov dword[rax + 88], esi
        mov byte[rax + 96], -1
        mov ecx, edx
        or ecx, esi
        mov eax, ecx
        or eax, r8d
        test eax, edi
        jne sdl_LBB31_20
        and ecx, r8d
        and edx, esi
        or edx, ecx
        jne sdl_LBB31_20
        or eax, edi
        mov ecx, dword[rbp - 60]
        and cl, 120
        shr rax, cl
        test rax, rax
        je sdl_LBB31_16
sdl_LBB31_20:
        xor ebx, ebx
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        lea rax, [sdl_L_str_31]
        mov qword[video+2344], rax
        jmp sdl_LBB31_25
sdl_LBB31_12:
        lea rax, [sdl_L_str_30]
sdl_LBB31_4:
        mov qword[video+2344], rax
        xor ebx, ebx
sdl_LBB31_25:
        mov rax, rbx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB31_16:
        lea rsi, [r12 + 70]
        lea rdx, [r12 + 66]
        call channel
        mov edi, dword[rbp - 52]
        test eax, eax
        je sdl_LBB31_20
        lea rsi, [r12 + 71]
        lea rdx, [r12 + 67]
        call channel
        mov edi, dword[rbp - 48]
        test eax, eax
        je sdl_LBB31_20
        lea rsi, [r12 + 72]
        lea rdx, [r12 + 68]
        call channel
        mov edi, dword[rbp - 44]
        test eax, eax
        je sdl_LBB31_20
        lea rsi, [r12 + 73]
        lea rdx, [r12 + 69]
        call channel
        mov edi, dword[rbp - 44]
        test eax, eax
        je sdl_LBB31_20
        lea rax, [r12 + 56]
        cmp r13d, 8
        ja sdl_LBB31_24
        lea rdx, [r12 + 104]
        push 1
        pop rsi
        mov ecx, r13d
        shl esi, cl
        lea rcx, [r12 + 120]
        and dword[r12 + 108], 0
        mov qword[r12 + 56], rdx
        mov dword[r12 + 104], esi
        mov qword[r12 + 112], rcx
        cmp r13d, 1
        jne sdl_LBB31_24
        mov dword[rcx], 16777215
sdl_LBB31_24:
        xor ecx, ecx
        test edi, edi
        setne cl
        shl ecx, 16
        mov rdx, r12
        add rdx, 1144
        mov rsi, qword[rbp - 72]
        test rsi, rsi
        cmovne rdx, rsi
        mov dword[r12], ecx
        and dword[r12 + 4], 0
        mov qword[r12 + 8], rax
        mov dword[r12 + 16], r14d
        mov eax, dword[rbp - 56]
        mov dword[r12 + 20], eax
        mov word[r12 + 24], r15w
        and dword[r12 + 26], 0
        and word[r12 + 30], 0
        mov qword[r12 + 32], rdx
        and dword[r12 + 40], 0
        mov word[r12 + 44], r14w
        mov word[r12 + 46], ax
        and qword[r12 + 48], 0
        mov rbx, r12
        jmp sdl_LBB31_25
SDL_CreateRGBSurfaceFrom:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB32_1
        pop rbp
        jmp new_surface
sdl_LBB32_1:
        lea rax, [sdl_L_str_19]
        mov qword[video+2344], rax
        xor eax, eax
        pop rbp
        ret
SDL_FreeSurface:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        lea rcx, [video]
        cmp rdi, rcx
        sete cl
        or cl, al
        jne sdl_LBB33_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        pop rbp
        jmp sdl_sys
sdl_LBB33_1:
        pop rbp
        ret
SDL_MapRGBA:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, r8d
        mov r14, rdi
        call SDL_MapRGB
        mov cl, byte[r14 + 13]
        mov dl, byte[r14 + 17]
        mov esi, dword[r14 + 32]
        shr ebx, cl
        mov ecx, edx
        shl ebx, cl
        not esi
        and eax, esi
        or eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
SDL_GetRGB:
        mov r9, rcx
        mov r10, rdx
        mov rax, qword[rsi]
        test rax, rax
        je sdl_LBB35_2
        push rbp
        mov rbp, rsp
        mov rcx, qword[rax + 8]
        mov eax, dword[rax]
        dec eax
        and eax, edi
        mov dl, byte[rcx + 4*rax]
        mov sil, byte[rcx + 4*rax + 1]
        mov al, byte[rcx + 4*rax + 2]
        mov byte[r10], dl
        mov byte[r9], sil
        pop rbp
        jmp sdl_LBB35_11
sdl_LBB35_2:
        mov r11d, dword[rsi + 20]
        test r11d, r11d
        je sdl_LBB35_3
        mov cl, byte[rsi + 14]
        mov eax, r11d
        and eax, edi
        shr eax, cl
        imul eax, eax, 255
        shr r11d, cl
        xor edx, edx
        div r11d
        jmp sdl_LBB35_5
sdl_LBB35_3:
        xor eax, eax
sdl_LBB35_5:
        mov byte[r10], al
        mov r10d, dword[rsi + 24]
        test r10d, r10d
        je sdl_LBB35_6
        mov cl, byte[rsi + 15]
        mov eax, r10d
        and eax, edi
        shr eax, cl
        imul eax, eax, 255
        shr r10d, cl
        xor edx, edx
        div r10d
        jmp sdl_LBB35_8
sdl_LBB35_6:
        xor eax, eax
sdl_LBB35_8:
        mov byte[r9], al
        mov r9d, dword[rsi + 28]
        test r9d, r9d
        je sdl_LBB35_9
        mov cl, byte[rsi + 16]
        and edi, r9d
        shr edi, cl
        imul eax, edi, 255
        shr r9d, cl
        xor edx, edx
        div r9d
        jmp sdl_LBB35_11
sdl_LBB35_9:
        xor eax, eax
sdl_LBB35_11:
        mov byte[r8], al
        ret
SDL_GetRGBA:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, r9
        mov r15, rsi
        mov r14d, edi
        call SDL_GetRGB
        mov esi, dword[r15 + 32]
        test esi, esi
        je sdl_LBB36_1
        mov cl, byte[r15 + 17]
        and r14d, esi
        shr r14d, cl
        imul eax, r14d, 255
        shr esi, cl
        xor edx, edx
        div esi
        jmp sdl_LBB36_3
sdl_LBB36_1:
        mov al, -1
sdl_LBB36_3:
        mov byte[rbx], al
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
SDL_SetClipRect:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test rdi, rdi
        je sdl_LBB37_6
        mov rcx, rsi
        mov r14, rdi
        movzx esi, word[rdi + 16]
        movzx eax, word[rdi + 20]
        test rcx, rcx
        je sdl_LBB37_3
        mov rdi, qword[rcx]
        shl rax, 48
        shl rsi, 32
        or rsi, rax
        call intersect
        mov qword[r14 + 40], rax
        mov rsi, rax
        shr rsi, 32
        shr rax, 48
        jmp sdl_LBB37_4
sdl_LBB37_3:
        and dword[r14 + 40], 0
        mov word[r14 + 44], si
        mov word[r14 + 46], ax
sdl_LBB37_4:
        test si, si
        je sdl_LBB37_6
        xor ebx, ebx
        test ax, ax
        setne bl
sdl_LBB37_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
intersect:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        shr rdx, 32
        mov r9, rsi
        shr r9, 32
        movsx r8d, di
        movsx eax, si
        mov ecx, 65535
        and edx, ecx
        add edx, r8d
        and r9d, ecx
        add r9d, eax
        cmp edx, r9d
        cmovl r9d, edx
        cmp r8d, eax
        cmovg eax, r8d
        mov edx, r9d
        sub edx, eax
        and edx, ecx
        xor r8d, r8d
        cmp r9d, eax
        cmovle edx, r8d
        mov r9, rdi
        shr r9, 48
        mov r10, rsi
        shr r10, 48
        sar edi, 16
        sar esi, 16
        add r9d, edi
        add r10d, esi
        cmp r9d, r10d
        cmovl r10d, r9d
        cmp edi, esi
        cmovg esi, edi
        sub r10d, esi
        cmovle r10d, r8d
        shl r10, 48
        shl rdx, 32
        or rdx, r10
        shl esi, 16
        or rsi, rdx
        and eax, ecx
        or rax, rsi
        pop rbp
        ret
SDL_GetClipRect:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne sdl_LBB39_2
        mov rax, qword[rdi + 40]
        mov qword[rsi], rax
sdl_LBB39_2:
        pop rbp
        ret
SDL_SetColorKey:
        test rdi, rdi
        je sdl_LBB40_1
        push rbp
        mov rbp, rsp
        mov eax, -4097
        and eax, dword[rdi]
        and esi, 4096
        or esi, eax
        mov dword[rdi], esi
        mov rax, qword[rdi + 8]
        mov dword[rax + 36], edx
        xor eax, eax
        pop rbp
        ret
sdl_LBB40_1:
        lea rax, [sdl_L_str_18]
        mov qword[video+2344], rax
        push -1
        pop rax
        ret
SDL_SetAlpha:
        test rdi, rdi
        je sdl_LBB41_1
        push rbp
        mov rbp, rsp
        mov eax, -65537
        and eax, dword[rdi]
        and esi, 65536
        or esi, eax
        mov dword[rdi], esi
        mov rax, qword[rdi + 8]
        mov byte[rax + 40], dl
        xor eax, eax
        pop rbp
        ret
sdl_LBB41_1:
        lea rax, [sdl_L_str_18]
        mov qword[video+2344], rax
        push -1
        pop rax
        ret
SDL_FillRect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je sdl_LBB42_2
        mov r14, rdi
        cmp qword[rdi + 32], 0
        je sdl_LBB42_2
        mov ebx, edx
        mov r15, rsi
        test rsi, rsi
        je sdl_LBB42_5
        mov rdi, qword[r15]
        mov rsi, qword[r14 + 40]
        call intersect
        mov edx, eax
        shr edx, 16
        mov rcx, rax
        shr rcx, 32
        mov qword[r15], rax
        mov rsi, rax
        shr rsi, 48
        jmp sdl_LBB42_7
sdl_LBB42_2:
        lea rax, [sdl_L_str_18]
        mov qword[video+2344], rax
        push -1
        pop rax
        jmp sdl_LBB42_3
sdl_LBB42_5:
        movzx eax, word[r14 + 40]
        movzx edx, word[r14 + 42]
        movzx ecx, word[r14 + 44]
        movzx esi, word[r14 + 46]
sdl_LBB42_7:
        movsx r15d, dx
        movzx edx, si
        add edx, r15d
        mov dword[rbp - 48], edx
        cwde
        movzx r13d, cx
        mov dword[rbp - 44], eax
        add r13d, eax
sdl_LBB42_8:
        cmp r15d, dword[rbp - 48]
        jge sdl_LBB42_9
        mov r12d, dword[rbp - 44]
sdl_LBB42_11:
        cmp r12d, r13d
        jge sdl_LBB42_12
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov ecx, ebx
        call write_pixel
        inc r12d
        jmp sdl_LBB42_11
sdl_LBB42_12:
        inc r15d
        jmp sdl_LBB42_8
sdl_LBB42_9:
        xor eax, eax
sdl_LBB42_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
write_pixel:
        push rbp
        mov rbp, rsp
        mov eax, ecx
        mov ecx, esi
        movzx esi, word[rdi + 24]
        imul esi, edx
        movsxd rdx, esi
        add rdx, qword[rdi + 32]
        mov rsi, qword[rdi + 8]
        cmp byte[rsi + 8], 1
        jne sdl_LBB43_3
        mov esi, ecx
        sar esi, 3
        movsxd rsi, esi
        mov dil, byte[rdx + rsi]
        and cl, 7
        mov r8d, 128
        shr r8d, cl
        mov r9d, -129
        sar r9d, cl
        or r8b, dil
        and r9b, dil
        test al, 1
        movzx eax, r9b
        movzx ecx, r8b
        cmove ecx, eax
        mov byte[rdx + rsi], cl
sdl_LBB43_2:
        pop rbp
        ret
sdl_LBB43_3:
        movzx esi, byte[rsi + 9]
        imul ecx, esi
        movsxd rcx, ecx
        add rdx, rcx
        shl esi, 3
        xor ecx, ecx
sdl_LBB43_4:
        cmp rsi, rcx
        je sdl_LBB43_2
        mov edi, eax
        shr edi, cl
        mov byte[rdx], dil
        inc rdx
        add rcx, 8
        jmp sdl_LBB43_4
SDL_BlitSurface:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r12, rcx
        test rdi, rdi
        sete al
        mov qword[rbp - 64], rdx
        test rdx, rdx
        sete cl
        or cl, al
        jne sdl_LBB44_5
        cmp qword[rdi + 32], 0
        je sdl_LBB44_5
        mov rax, qword[rbp - 64]
        cmp qword[rax + 32], 0
        je sdl_LBB44_5
        cmp dword[rdi + 48], 0
        jne sdl_LBB44_5
        mov rax, qword[rbp - 64]
        cmp dword[rax + 48], 0
        je sdl_LBB44_7
sdl_LBB44_5:
        lea rax, [sdl_L_str_20]
        mov qword[video+2344], rax
        push -1
        pop rsi
sdl_LBB44_6:
        mov eax, esi
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB44_7:
        test rsi, rsi
        je sdl_LBB44_9
        movzx eax, word[rsi]
        movzx r14d, word[rsi + 2]
        movzx ecx, word[rsi + 4]
        movzx edx, word[rsi + 6]
        jmp sdl_LBB44_10
sdl_LBB44_9:
        movzx ecx, word[rdi + 16]
        movzx edx, word[rdi + 20]
        xor eax, eax
        xor r14d, r14d
sdl_LBB44_10:
        test r12, r12
        je sdl_LBB44_11
        movsx r13d, word[r12]
        movsx esi, word[r12 + 2]
        mov dword[rbp - 68], esi
        jmp sdl_LBB44_13
sdl_LBB44_11:
        xor r13d, r13d
        mov dword[rbp - 68], 0
sdl_LBB44_13:
        movzx esi, word[rdi + 16]
        mov qword[rbp - 112], rdi
        mov r8d, dword[rdi + 20]
        movzx edx, dx
        shl rdx, 48
        movzx ecx, cx
        shl rcx, 32
        or rcx, rdx
        mov edx, r14d
        shl edx, 16
        or rdx, rcx
        movzx r15d, ax
        lea rdi, [r15 + rdx]
        shl r8, 48
        shl rsi, 32
        or rsi, r8
        call intersect
        movsx ebx, ax
        movsx ecx, r15w
        mov r15d, ebx
        sub r15d, ecx
        add r15d, r13d
        mov rcx, qword[rbp - 64]
        cmp r15d, dword[rcx + 16]
        jge sdl_LBB44_17
        mov rcx, rax
        shr rcx, 48
        je sdl_LBB44_17
        mov rcx, 281470681743360
        and rcx, rax
        je sdl_LBB44_17
        mov r13d, eax
        sar r13d, 16
        movsx ecx, r14w
        mov r14d, r13d
        sub r14d, ecx
        add r14d, dword[rbp - 68]
        mov rcx, qword[rbp - 64]
        cmp r14d, dword[rcx + 20]
        jge sdl_LBB44_17
        mov rcx, -4294967296
        and rax, rcx
        mov ecx, r14d
        shl ecx, 16
        or rcx, rax
        movzx edi, r15w
        or rdi, rcx
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax + 40]
        call intersect
        mov edx, eax
        shr edx, 16
        mov rcx, rax
        shr rcx, 32
        mov rsi, rax
        shr rsi, 48
        test r12, r12
        je sdl_LBB44_22
        mov word[r12], ax
        mov word[r12 + 2], dx
        mov word[r12 + 4], cx
        mov word[r12 + 6], si
sdl_LBB44_22:
        mov qword[rbp - 136], rsi
        test cx, cx
        setne sil
        mov rdi, 281474976710655
        cmp rax, rdi
        seta dil
        and dil, sil
        xor esi, esi
        cmp dil, 1
        jne sdl_LBB44_6
        cwde
        sub ebx, r15d
        mov qword[rbp - 96], rax
        add eax, ebx
        mov qword[rbp - 144], rax
        movsx eax, dx
        sub r13d, r14d
        mov qword[rbp - 128], rax
        add eax, r13d
        mov qword[rbp - 120], rax
        mov rdx, qword[rbp - 112]
        cmp rdx, qword[rbp - 64]
        sete al
        test r13d, r13d
        sets sil
        and sil, al
        mov byte[rbp - 44], sil
        movzx ecx, cx
        test ebx, ebx
        mov rbx, rdx
        sets dl
        and dl, al
        mov byte[rbp - 45], dl
        dec ecx
        mov dword[rbp - 76], ecx
        xor esi, esi
        xor ecx, ecx
sdl_LBB44_24:
        mov rax, qword[rbp - 136]
        cmp ecx, eax
        je sdl_LBB44_6
        mov edx, ecx
        not edx
        add edx, eax
        cmp byte[rbp - 44], 0
        mov dword[rbp - 80], ecx
        cmove edx, ecx
        mov rax, qword[rbp - 120]
        lea r12d, [rdx + rax]
        add edx, dword[rbp - 128]
        mov qword[rbp - 104], rdx
        xor eax, eax
        mov r14d, dword[rbp - 76]
        mov dword[rbp - 72], r12d
sdl_LBB44_26:
        cmp r14d, -1
        je sdl_LBB44_27
        cmp byte[rbp - 45], 0
        mov dword[rbp - 68], eax
        mov r15d, eax
        cmovne r15d, r14d
        mov rax, qword[rbp - 144]
        lea esi, [r15 + rax]
        mov rdi, rbx
        mov edx, r12d
        call read_pixel
        mov r13d, dword[rbx]
        bt r13d, 12
        mov rbx, qword[rbx + 8]
        jae sdl_LBB44_30
        cmp eax, dword[rbx + 36]
        je sdl_LBB44_37
sdl_LBB44_30:
        mov rcx, qword[rbp - 64]
        mov rsi, qword[rcx + 8]
        cmp rbx, rsi
        sete cl
        bt r13d, 16
        setae dl
        test dl, cl
        jne sdl_LBB44_36
        mov qword[rbp - 88], rsi
        mov edi, eax
        mov rsi, rbx
        lea rdx, [rbp - 43]
        lea rcx, [rbp - 42]
        lea r8, [rbp - 41]
        lea r12, [rbp - 49]
        mov r9, r12
        call SDL_GetRGBA
        bt r13d, 16
        jb sdl_LBB44_33
        mov cl, byte[rbp - 43]
        mov dil, byte[rbp - 42]
        mov al, byte[rbp - 41]
        mov r13, qword[rbp - 88]
        jmp sdl_LBB44_35
sdl_LBB44_33:
        lea rax, [rbx + 40]
        cmp dword[rbx + 32], 0
        cmovne rax, r12
        movzx ebx, byte[rax]
        test ebx, ebx
        je sdl_LBB44_38
        mov rax, qword[rbp - 96]
        lea esi, [r15 + rax]
        mov rdi, qword[rbp - 64]
        mov rdx, qword[rbp - 104]
        call read_pixel
        mov edi, eax
        mov r13, qword[rbp - 88]
        mov rsi, r13
        lea rdx, [rbp - 48]
        lea rcx, [rbp - 47]
        lea r8, [rbp - 46]
        mov r9, r12
        call SDL_GetRGBA
        movzx eax, byte[rbp - 43]
        movzx ecx, byte[rbp - 48]
        imul eax, ebx
        mov esi, ebx
        mov r8d, 255
        xor esi, r8d
        imul ecx, esi
        add eax, ecx
        add eax, 127
        xor edx, edx
        div r8d
        mov ecx, eax
        movzx eax, byte[rbp - 42]
        movzx edx, byte[rbp - 47]
        imul eax, ebx
        imul edx, esi
        add eax, edx
        add eax, 127
        xor edx, edx
        div r8d
        mov edi, eax
        movzx eax, byte[rbp - 41]
        movzx edx, byte[rbp - 46]
        imul eax, ebx
        imul edx, esi
        add eax, edx
        add eax, 127
        xor edx, edx
        div r8d
sdl_LBB44_35:
        movzx r8d, byte[rbp - 49]
        movzx esi, cl
        movzx edx, dil
        movzx ecx, al
        mov rdi, r13
        call SDL_MapRGBA
        mov r12d, dword[rbp - 72]
sdl_LBB44_36:
        add r15d, dword[rbp - 96]
        mov rdi, qword[rbp - 64]
        mov esi, r15d
        mov rdx, qword[rbp - 104]
        mov ecx, eax
        call write_pixel
sdl_LBB44_37:
        mov eax, dword[rbp - 68]
        inc eax
        dec r14d
        mov rbx, qword[rbp - 112]
        jmp sdl_LBB44_26
sdl_LBB44_38:
        mov r12d, dword[rbp - 72]
        jmp sdl_LBB44_37
sdl_LBB44_27:
        mov ecx, dword[rbp - 80]
        inc ecx
        xor esi, esi
        jmp sdl_LBB44_24
sdl_LBB44_17:
        test r12, r12
        je sdl_LBB44_18
        and dword[r12 + 4], 0
sdl_LBB44_18:
        xor esi, esi
        jmp sdl_LBB44_6
read_pixel:
        movzx eax, word[rdi + 24]
        imul eax, edx
        movsxd rdx, eax
        add rdx, qword[rdi + 32]
        mov rax, qword[rdi + 8]
        cmp byte[rax + 8], 1
        jne sdl_LBB45_2
        mov eax, esi
        sar eax, 3
        cdqe
        movzx ecx, byte[rdx + rax]
        not sil
        movzx edx, sil
        and edx, 7
        xor eax, eax
        bt ecx, edx
        setb al
        ret
sdl_LBB45_2:
        push rbp
        mov rbp, rsp
        movzx edi, byte[rax + 9]
        imul esi, edi
        movsxd rax, esi
        add rdx, rax
        shl edi, 3
        xor ecx, ecx
        xor eax, eax
sdl_LBB45_3:
        cmp rdi, rcx
        je sdl_LBB45_4
        movzx esi, byte[rdx]
        shl esi, cl
        or eax, esi
        inc rdx
        add rcx, 8
        jmp sdl_LBB45_3
sdl_LBB45_4:
        pop rbp
        ret
SDL_UpdateRects:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je sdl_LBB46_10
        lea r15, [video]
        mov rax, qword[video+32]
        test rax, rax
        cmovne rax, r15
        test esi, esi
        jle sdl_LBB46_10
        test rdx, rdx
        je sdl_LBB46_10
        mov rbx, rdi
        cmp rdi, rax
        jne sdl_LBB46_10
        cmp dword[rbx + 48], 0
        je sdl_LBB46_5
sdl_LBB46_10:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB46_5:
        cmp dword[video+2184], 0
        je sdl_LBB46_6
        mov rdi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp SDL_Flip
sdl_LBB46_6:
        mov eax, esi
        mov qword[rbp - 56], rax
        xor r13d, r13d
        mov qword[rbp - 48], rdx
sdl_LBB46_7:
        cmp r13, qword[rbp - 56]
        je sdl_LBB46_8
        movzx esi, word[rbx + 16]
        mov eax, dword[rbx + 20]
        mov rdi, qword[rdx + 8*r13]
        shl rax, 48
        shl rsi, 32
        or rsi, rax
        call intersect
        mov rcx, rax
        mov edx, eax
        movsx esi, ax
        movsx r12, ax
        mov rdi, rax
        shr rdi, 32
        shr rcx, 48
        sar edx, 16
        add ecx, edx
        mov rax, qword[video+2168]
        movzx edi, di
        add edi, esi
        movsxd rdi, edi
        lea r8, [4*r12]
sdl_LBB46_12:
        cmp edx, ecx
        je sdl_LBB46_13
        movzx esi, word[rbx + 24]
        imul esi, edx
        movsxd r9, esi
        add r9, qword[rbx + 32]
        mov esi, dword[rbx + 16]
        imul esi, edx
        movsxd rsi, esi
        lea r10, [rax + 4*rsi]
        mov r11, r8
        mov rsi, r12
sdl_LBB46_15:
        cmp rsi, rdi
        jge sdl_LBB46_16
        mov r14, qword[rbx + 8]
        cmp qword[r14], 0
        je sdl_LBB46_19
        movzx r14d, byte[r9 + rsi]
        lea r14, [r15 + 4*r14]
        add r14, 1144
        jmp sdl_LBB46_20
sdl_LBB46_19:
        lea r14, [r9 + r11]
sdl_LBB46_20:
        mov r14d, dword[r14]
        mov dword[r10 + 4*rsi], r14d
        inc rsi
        add r11, 4
        jmp sdl_LBB46_15
sdl_LBB46_16:
        inc edx
        jmp sdl_LBB46_12
sdl_LBB46_13:
        inc r13
        mov rdx, qword[rbp - 48]
        jmp sdl_LBB46_7
sdl_LBB46_8:
        mov rsi, qword[video+2168]
        movsxd r8, dword[rbx + 16]
        movsxd r9, dword[rbx + 20]
        push 1
        pop rdi
        mov edx, 192
        mov ecx, 224
        call sdl_sys
        test rax, rax
        jns sdl_LBB46_10
        lea rax, [sdl_L_str_23]
        mov qword[video+2344], rax
        jmp sdl_LBB46_10
SDL_UpdateRect:
        test rdi, rdi
        sete r9b
        mov eax, edx
        or eax, esi
        sets r10b
        or r10b, r9b
        jne sdl_LBB47_5
        mov r9d, dword[rdi + 16]
        sub r9d, esi
        jle sdl_LBB47_5
        mov r10d, dword[rdi + 20]
        sub r10d, edx
        jle sdl_LBB47_5
        or eax, ecx
        or eax, r8d
        je SDL_Flip
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea eax, [rcx - 1]
        lea r11d, [r8 - 1]
        cmp eax, r9d
        cmovb r9d, ecx
        cmp r11d, r10d
        lea rax, [rbp - 8]
        mov word[rax], si
        mov word[rax + 2], dx
        mov word[rax + 4], r9w
        cmovb r10d, r8d
        mov word[rax + 6], r10w
        push 1
        pop rsi
        mov rdx, rax
        call SDL_UpdateRects
        add rsp, 16
        pop rbp
sdl_LBB47_5:
        ret
SDL_SetPalette:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        sete al
        test rdx, rdx
        sete r9b
        xor ebx, ebx
        or r9b, al
        jne sdl_LBB48_15
        mov rax, qword[rdi + 8]
        mov rax, qword[rax]
        test rax, rax
        sete r9b
        mov r10d, r8d
        or r10d, ecx
        sets r10b
        or r10b, r9b
        jne sdl_LBB48_15
        mov eax, dword[rax]
        sub eax, ecx
        jle sdl_LBB48_15
        cmp r8d, eax
        mov r10d, eax
        cmovl r10d, r8d
        lea r11, [video]
        mov r9d, esi
        and r9d, -3
        cmp rdi, r11
        cmove r9d, esi
        movsxd rbx, ecx
        xor ecx, ecx
        test r10d, r10d
        cmovle r10d, ecx
        lea rsi, [4*rbx + 3]
        lea r11, [r11 + 4*rbx]
        add r11, 1144
sdl_LBB48_4:
        cmp r10, rcx
        je sdl_LBB48_5
        mov bl, byte[rdx + 4*rcx]
        mov r14b, byte[rdx + 4*rcx + 1]
        mov r15b, byte[rdx + 4*rcx + 2]
        test r9b, 1
        je sdl_LBB48_11
        mov r12b, byte[rdx + 4*rcx + 3]
        mov r13, qword[rdi + 8]
        mov r13, qword[r13]
        mov r13, qword[r13 + 8]
        add r13, rsi
        mov byte[r13 + 4*rcx - 3], bl
        mov byte[r13 + 4*rcx - 2], r14b
        mov byte[r13 + 4*rcx - 1], r15b
        mov byte[r13 + 4*rcx], r12b
sdl_LBB48_11:
        test r9b, 2
        je sdl_LBB48_13
        movzx ebx, bl
        movzx r14d, r14b
        movzx r15d, r15b
        shl ebx, 16
        shl r14d, 8
        or r14d, ebx
        or r14d, r15d
        mov dword[r11 + 4*rcx], r14d
sdl_LBB48_13:
        inc rcx
        jmp sdl_LBB48_4
sdl_LBB48_5:
        xor ebx, ebx
        cmp r8d, eax
        setle r14b
        test r9b, 2
        je sdl_LBB48_14
        cmp dword[rdi + 48], 0
        jne sdl_LBB48_14
        call SDL_Flip
        test eax, eax
        js sdl_LBB48_8
sdl_LBB48_14:
        mov bl, r14b
sdl_LBB48_15:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB48_8:
        xor ebx, ebx
        jmp sdl_LBB48_15
SDL_SetColors:
        push rbp
        mov rbp, rsp
        mov r8d, ecx
        mov ecx, edx
        mov rdx, rsi
        push 3
        pop rsi
        pop rbp
        jmp SDL_SetPalette
SDL_GetKeyState:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB50_2
        mov dword[rdi], 323
sdl_LBB50_2:
        lea rax, [input+24]
        pop rbp
        ret
SDL_GetModState:
        push rbp
        mov rbp, rsp
        mov eax, dword[input+20]
        pop rbp
        ret
SDL_GetMouseState:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je sdl_LBB52_2
        mov eax, dword[input]
        mov dword[rdi], eax
sdl_LBB52_2:
        test rsi, rsi
        je sdl_LBB52_4
        mov eax, dword[input+4]
        mov dword[rsi], eax
sdl_LBB52_4:
        mov al, byte[input+8]
        pop rbp
        ret
SDL_PollEvent:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp next_event
next_event:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp dword[video+2188], 0
        je sdl_LBB54_1
        mov r13d, esi
        mov qword[rbp - 56], rdi
        mov eax, dword[input+16]
        push 15
        pop r15
        lea r12, [input]
        push 1
        pop rbx
        mov dword[rbp - 44], esi
sdl_LBB54_3:
        movsxd rcx, dword[input+12]
        cmp ecx, eax
        jne sdl_LBB54_60
        and qword[input+12], 0
        xor eax, eax
        cmp dword[input+8], 1
        setae al
        test r13d, r13d
        lea rdx, [rax + rax - 1]
        mov eax, 0
        cmove rdx, rax
        mov esi, 67110943
        mov rdi, r15
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        test rax, rax
        js sdl_LBB54_5
        mov r14, rax
        test r14b, 16
        je sdl_LBB54_8
        movsxd rax, dword[input+16]
        lea ecx, [rax + 1]
        mov dword[input+16], ecx
        imul rax, rax, 20
        mov byte[rax + r12 + 348], 12
sdl_LBB54_8:
        test r14b, 1
        je sdl_LBB54_34
        call sdl_keyboard
        mov rsi, rdx
        shr rsi, 16
        mov ecx, esi
        and ecx, 3
        mov edi, esi
        shr edi, 4
        and edi, 960
        lea r8d, [rdi + rcx]
        mov r9d, esi
        and r9d, 3076
        cmp r9d, 4
        lea edi, [rdi + rcx + 64]
        cmovne edi, r8d
        mov ecx, edi
        mov r8d, 256
        or ecx, r8d
        cmp edi, r8d
        cmovae ecx, edi
        test sil, 8
        cmove ecx, edi
        test dx, 511
        setne sil
        test rax, rax
        setne dil
        or dil, sil
        cmp dil, 1
        jne sdl_LBB54_34
        mov edi, edx
        and edi, 128
        mov esi, edi
        shr esi, 7
        xor esi, 1
        mov r8d, edx
        and r8d, 383
        cmp r8d, 285
        je sdl_LBB54_11
        cmp r8d, 312
        jne sdl_LBB54_14
        mov r8d, 307
        jmp sdl_LBB54_32
sdl_LBB54_11:
        mov r8d, 305
sdl_LBB54_32:
        movsxd r9, r8d
        mov byte[r9 + r12 + 24], sil
sdl_LBB54_33:
        movsxd r9, dword[input+16]
        lea r10d, [r9 + 1]
        imul r9, r9, 20
        cmp rax, 65536
        mov r11d, 0
        cmovl r11d, eax
        test edi, edi
        sete al
        mov dword[input+20], ecx
        mov dword[input+16], r10d
        mov edi, 0
        cmovne r11d, edi
        xor al, 3
        and dl, 127
        mov byte[r9 + r12 + 348], al
        mov byte[r9 + r12 + 349], dil
        mov byte[r9 + r12 + 350], sil
        mov byte[r9 + r12 + 351], dil
        mov byte[r9 + r12 + 352], dl
        and word[r9 + r12 + 353], 0
        mov byte[r9 + r12 + 355], dil
        mov dword[r9 + r12 + 356], r8d
        mov dword[r9 + r12 + 360], ecx
        mov word[r9 + r12 + 364], r11w
        and word[r9 + r12 + 366], 0
sdl_LBB54_34:
        bt r14d, 11
        jae sdl_LBB54_36
        movsxd rax, dword[input+16]
        lea ecx, [rax + 1]
        mov dword[input+16], ecx
        imul rax, rax, 20
        mov byte[rax + r12 + 348], 17
sdl_LBB54_36:
        test r14d, 67108870
        jne sdl_LBB54_38
        cmp dword[input+8], 0
        je sdl_LBB54_57
sdl_LBB54_38:
        cmp dword[video+2184], 0
        mov esi, 0
        mov eax, 1129074260
        cmove rsi, rax
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        mov rdi, rax
        mov rbx, rdx
        shr rbx, 8
        or ebx, edx
        mov eax, ebx
        and eax, 1
        mov ecx, ebx
        and ecx, 2
        lea eax, [rax + 2*rcx]
        shr ebx, 1
        and ebx, 2
        or ebx, eax
        cmp rdi, -1
        je sdl_LBB54_51
        movzx eax, di
        shr edi, 16
        sub edi, dword[video+2200]
        xor ecx, ecx
        sub eax, dword[video+2196]
        mov esi, 0
        js sdl_LBB54_43
        mov r8d, dword[video+2204]
        mov esi, dword[video+16]
        cmp eax, r8d
        jge sdl_LBB54_41
        imul esi, eax
        mov eax, esi
        cdq
        idiv r8d
        mov esi, eax
        jmp sdl_LBB54_43
sdl_LBB54_41:
        dec esi
sdl_LBB54_43:
        test edi, edi
        js sdl_LBB54_47
        mov r8d, dword[video+2208]
        mov ecx, dword[video+20]
        cmp edi, r8d
        jge sdl_LBB54_45
        imul ecx, edi
        mov eax, ecx
        cdq
        idiv r8d
        mov ecx, eax
        jmp sdl_LBB54_47
sdl_LBB54_45:
        dec ecx
sdl_LBB54_47:
        mov eax, esi
        mov edx, dword[input+4]
        sub eax, dword[input]
        jne sdl_LBB54_49
        cmp ecx, edx
        je sdl_LBB54_50
sdl_LBB54_49:
        movsxd rdi, dword[input+16]
        lea r8d, [rdi + 1]
        mov dword[input+16], r8d
        imul rdi, rdi, 20
        mov r8d, ecx
        sub r8d, edx
        mov word[rdi + r12 + 348], 4
        mov byte[rdi + r12 + 350], bl
        mov byte[rdi + r12 + 351], 0
        mov word[rdi + r12 + 352], si
        mov word[rdi + r12 + 354], cx
        mov word[rdi + r12 + 356], ax
        mov word[rdi + r12 + 358], r8w
sdl_LBB54_50:
        mov dword[input], esi
        mov dword[input+4], ecx
sdl_LBB54_51:
        xor eax, eax
sdl_LBB54_52:
        cmp eax, 3
        je sdl_LBB54_56
        mov ecx, dword[input+8]
        xor ecx, ebx
        lea r13d, [rax + 1]
        bt ecx, eax
        jae sdl_LBB54_55
        xor esi, esi
        bt ebx, eax
        setb sil
        mov edi, r13d
        call button
sdl_LBB54_55:
        mov eax, r13d
        jmp sdl_LBB54_52
sdl_LBB54_56:
        mov dword[input+8], ebx
        push 1
        pop rbx
        mov r13d, dword[rbp - 44]
sdl_LBB54_57:
        test r14b, 8
        je sdl_LBB54_59
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        xor r14d, r14d
        test rax, rax
        setg r14b
        xor r14d, 5
        mov edi, r14d
        mov esi, ebx
        call button
        mov edi, r14d
        xor esi, esi
        call button
sdl_LBB54_59:
        mov eax, dword[input+16]
        mov ecx, eax
        or ecx, r13d
        je sdl_LBB54_1
        jmp sdl_LBB54_3
sdl_LBB54_14:
        mov r8d, edx
        and r8d, 127
        cmp r8d, 29
        je sdl_LBB54_15
        cmp r8d, 56
        je sdl_LBB54_20
        cmp r8d, 54
        je sdl_LBB54_31
        cmp r8d, 42
        jne sdl_LBB54_21
        mov r8d, 304
        jmp sdl_LBB54_32
sdl_LBB54_20:
        mov r8d, 308
        jmp sdl_LBB54_32
sdl_LBB54_31:
        mov r8d, 303
        jmp sdl_LBB54_32
sdl_LBB54_15:
        mov r8d, 306
        jmp sdl_LBB54_32
sdl_LBB54_21:
        lea r9d, [r8 - 59]
        cmp r9d, 9
        ja sdl_LBB54_23
        add r8d, 223
        jmp sdl_LBB54_32
sdl_LBB54_23:
        lea r9d, [r8 - 71]
        cmp r9d, 12
        ja sdl_LBB54_25
        mov r8d, r9d
        lea r9, [key_symbol.arrows]
        mov r8d, dword[r9 + 4*r8]
sdl_LBB54_30:
        test r8d, r8d
        jne sdl_LBB54_32
        jmp sdl_LBB54_28
sdl_LBB54_25:
        lea r9d, [r8 - 87]
        cmp r9d, 1
        ja sdl_LBB54_27
        add r8d, 205
        jmp sdl_LBB54_32
sdl_LBB54_27:
        cmp r8d, 58
        ja sdl_LBB54_28
        mov r8d, edx
        and r8d, 127
        lea r9, [key_symbol.ascii]
        movsx r8d, byte[r8 + r9]
        jmp sdl_LBB54_30
sdl_LBB54_28:
        xor r8d, r8d
        jmp sdl_LBB54_33
sdl_LBB54_60:
        mov rax, qword[rbp - 56]
        test rax, rax
        je sdl_LBB54_62
        mov rdx, rax
        lea eax, [rcx + 1]
        mov dword[input+12], eax
        imul rax, rcx, 20
        mov ecx, dword[rax + r12 + 364]
        mov dword[rdx + 16], ecx
        movups xmm0, dqword[rax + r12 + 348]
        movups dqword[rdx], xmm0
        jmp sdl_LBB54_62
sdl_LBB54_5:
        lea rax, [sdl_L_str_32]
        mov qword[video+2344], rax
sdl_LBB54_1:
        xor ebx, ebx
sdl_LBB54_62:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SDL_WaitEvent:
        push rbp
        mov rbp, rsp
        push 1
        pop rsi
        pop rbp
        jmp next_event
test_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        push 32
        pop rdi
        call SDL_Init
        push 1
        pop rbx
        test eax, eax
        js sdl_LBB56_10
        push 8
        pop rdx
        mov edi, 320
        mov esi, 200
        xor ecx, ecx
        call SDL_SetVideoMode
        mov qword[screen], rax
        test rax, rax
        je sdl_LBB56_10
        lea r14, [rbp - 44]
        push 10
        pop r15
        xor ebx, ebx
sdl_LBB56_3:
        cmp byte[done], 0
        jne sdl_LBB56_10
        jmp sdl_LBB56_4
sdl_LBB56_5:
        movzx eax, byte[rbp - 44]
        cmp eax, 12
        je sdl_LBB56_7
        cmp eax, 2
        jne sdl_LBB56_4
sdl_LBB56_7:
        mov byte[done], 1
sdl_LBB56_4:
        mov rdi, r14
        call SDL_PollEvent
        test eax, eax
        jne sdl_LBB56_5
        cmp byte[done], 0
        jne sdl_LBB56_10
        mov edi, r15d
        call SDL_Delay
        jmp sdl_LBB56_3
sdl_LBB56_10:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
setpixel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        mov rdi, qword[rdi + 8]
        mov esi, ecx
        mov edx, r8d
        mov ecx, r9d
        call SDL_MapRGB
        movsxd rcx, ebx
        shl rcx, 2
        add rcx, qword[r15 + 32]
        movsxd rdx, r14d
        mov dword[rcx + 4*rdx], eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
DrawScreen:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        push 1
        pop rax
        xor ecx, ecx
        mov dword[rbp - 44], esi
        movzx edx, sil
        mov dword[rbp - 56], edx
        xor edx, edx
sdl_LBB58_1:
        cmp edx, dword[rbx + 20]
        jge sdl_LBB58_6
        mov dword[rbp - 52], eax
        mov dword[rbp - 48], ecx
        mov r14d, ecx
        shr r14d, 8
        mov eax, dword[rbp - 44]
        add r14d, eax
        movzx r12d, word[rbx + 24]
        imul r12d, edx
        shr r12d, 2
        mov qword[rbp - 64], rdx
        lea r15d, [rdx + 2*rdx]
        add r15d, eax
        xor r13d, r13d
sdl_LBB58_3:
        cmp r13d, dword[rbx + 16]
        jge sdl_LBB58_5
        mov ecx, r13d
        imul ecx, r13d
        shr ecx, 8
        add ecx, r15d
        lea r8d, [r14 + r13]
        mov eax, 255
        and r8d, eax
        and ecx, eax
        mov rdi, rbx
        mov esi, r13d
        mov edx, r12d
        mov r9d, dword[rbp - 56]
        call setpixel
        inc r13d
        jmp sdl_LBB58_3
sdl_LBB58_5:
        mov rdx, qword[rbp - 64]
        inc edx
        mov eax, dword[rbp - 52]
        mov ecx, dword[rbp - 48]
        add ecx, eax
        add eax, 2
        jmp sdl_LBB58_1
sdl_LBB58_6:
        mov rdi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp SDL_Flip
test_gradient:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        push 32
        pop rdi
        call SDL_Init
        push 1
        pop r14
        test eax, eax
        js sdl_LBB59_12
        push 32
        pop rdx
        mov edi, 640
        mov esi, 480
        mov ecx, -2147483647
        call SDL_SetVideoMode
        test rax, rax
        je sdl_LBB59_3
        mov rbx, rax
        xor r13d, r13d
        lea r14, [rbp - 60]
        push 1
        pop r12
        xor r15d, r15d
sdl_LBB59_5:
        test r13d, r13d
        jne sdl_LBB59_11
        mov rdi, rbx
        mov esi, r15d
        call DrawScreen
        xor r13d, r13d
sdl_LBB59_7:
        mov rdi, r14
        call SDL_PollEvent
        test eax, eax
        je sdl_LBB59_4
        movzx eax, byte[rbp - 60]
        cmp eax, 12
        je sdl_LBB59_10
        cmp eax, 2
        jne sdl_LBB59_7
sdl_LBB59_10:
        mov r13d, r12d
        jmp sdl_LBB59_7
sdl_LBB59_4:
        inc r15d
        jmp sdl_LBB59_5
sdl_LBB59_11:
        call SDL_Quit
        xor r14d, r14d
        jmp sdl_LBB59_12
sdl_LBB59_3:
        call SDL_Quit
sdl_LBB59_12:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1048
        mov rbx, rdi
        lea rdi, [sdl_L_str_24]
        call SDL_WM_SetCaption
        cmp byte[rbx], 119
        jne sdl_LBB60_5
        cmp byte[rbx + 1], 97
        jne sdl_LBB60_5
        cmp byte[rbx + 2], 118
        jne sdl_LBB60_5
        cmp byte[rbx + 3], 32
        jne sdl_LBB60_5
        add rbx, 4
        mov rdi, rbx
        jmp sdl_LBB60_7
sdl_LBB60_5:
        lea rsi, [sdl_L_str_25]
        mov rdi, rbx
        call equal
        test eax, eax
        je sdl_LBB60_8
        lea rdi, [sdl_L_str]
sdl_LBB60_7:
        call sound_demo
        jmp sdl_LBB60_31
sdl_LBB60_8:
        lea rsi, [sdl_L_str_26]
        mov rdi, rbx
        call equal
        test eax, eax
        je sdl_LBB60_10
        call test_gradient
sdl_LBB60_31:
        mov r14d, eax
sdl_LBB60_32:
        call SDL_Quit
        mov eax, r14d
        add rsp, 1048
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_LBB60_10:
        lea rsi, [sdl_L_str_27]
        mov rdi, rbx
        call equal
        test eax, eax
        je sdl_LBB60_30
        push 32
        pop rdi
        call SDL_Init
        push 1
        pop r14
        test eax, eax
        js sdl_LBB60_32
        lea rdi, [sdl_L_str_35]
        call SDL_WM_SetCaption
        push 8
        pop rdx
        mov edi, 320
        mov esi, 200
        xor ecx, ecx
        call SDL_SetVideoMode
        test rax, rax
        je sdl_LBB60_32
        mov rbx, rax
        mov al, -1
        xor ecx, ecx
sdl_LBB60_14:
        cmp rcx, 256
        je sdl_LBB60_15
        mov edx, ecx
        and dl, 15
        movzx edx, dl
        imul edx, edx, 17
        mov esi, ecx
        shr esi, 4
        imul esi, esi, 17
        mov byte[rbp + 4*rcx - 1088], dl
        mov byte[rbp + 4*rcx - 1087], sil
        mov byte[rbp + 4*rcx - 1086], al
        mov byte[rbp + 4*rcx - 1085], 0
        inc rcx
        dec al
        jmp sdl_LBB60_14
sdl_LBB60_30:
        call test_window
        jmp sdl_LBB60_31
sdl_LBB60_15:
        lea rsi, [rbp - 1088]
        mov rdi, rbx
        xor edx, edx
        mov ecx, 256
        call SDL_SetColors
        test eax, eax
        je sdl_LBB60_16
        xor r15d, r15d
        lea r14, [rbp - 60]
sdl_LBB60_19:
        cmp r15, 256
        je sdl_LBB60_20
        mov eax, r15d
        and eax, 15
        imul eax, eax, 20
        mov word[rbp - 60], ax
        mov eax, r15d
        shr eax, 4
        imul ecx, eax, 200
        shr ecx, 4
        mov word[rbp - 58], cx
        mov word[rbp - 56], 20
        and eax, 1
        or eax, 12
        mov word[rbp - 54], ax
        movzx esi, byte[rbp + 4*r15 - 1088]
        movzx edx, byte[rbp + 4*r15 - 1087]
        movzx ecx, byte[rbp + 4*r15 - 1086]
        mov rdi, qword[rbx + 8]
        call SDL_MapRGB
        mov rdi, rbx
        mov rsi, r14
        mov edx, eax
        call SDL_FillRect
        inc r15
        jmp sdl_LBB60_19
sdl_LBB60_20:
        mov rdi, rbx
        call SDL_Flip
        xor r14d, r14d
        lea r12, [rbp - 60]
sdl_LBB60_21:
        mov rdi, r12
        call SDL_WaitEvent
        test eax, eax
        je sdl_LBB60_29
        mov r15b, byte[rbp - 60]
        cmp r15b, 12
        je sdl_LBB60_29
        cmp r15b, 2
        jne sdl_LBB60_26
        cmp dword[rbp - 52], 32
        jne sdl_LBB60_29
        inc r14d
        movzx r14d, r14b
        lea rdx, [4*r14 - 1088]
        add rdx, rbp
        mov r13d, 256
        sub r13d, r14d
        mov rdi, rbx
        push 2
        pop rsi
        xor ecx, ecx
        mov r8d, r13d
        call SDL_SetPalette
        mov rdi, rbx
        push 2
        pop rsi
        lea rdx, [rbp - 1088]
        mov ecx, r13d
        mov r8d, r14d
        call SDL_SetPalette
sdl_LBB60_26:
        cmp r15b, 5
        jne sdl_LBB60_21
        cmp byte[rbp - 58], 1
        jne sdl_LBB60_21
        movzx eax, word[rbp - 54]
        movzx ecx, word[rbx + 24]
        imul rcx, rax
        movzx eax, word[rbp - 56]
        add rcx, qword[rbx + 32]
        movzx ecx, byte[rax + rcx]
        mov dword[rbp - 64], 16777215
        mov rdi, rbx
        push 2
        pop rsi
        lea rdx, [rbp - 64]
        push 1
        pop r8
        call SDL_SetPalette
        jmp sdl_LBB60_21
sdl_LBB60_29:
        xor r14d, r14d
        jmp sdl_LBB60_32
sdl_LBB60_16:
        push 1
        pop r14
        jmp sdl_LBB60_32
sound_demo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 5288
        mov r12, rdi
        lea r14, [rbp - 2768]
        mov ecx, 656
        xor eax, eax
        mov rdi, r14
        rep stosd
        mov dword[r14 + 24], 128
        push 48
        pop rdi
        call SDL_Init
        push 1
        pop r15
        test eax, eax
        js sdl_LBB61_43
        push 32
        pop rdx
        mov edi, 320
        mov esi, 164
        xor ecx, ecx
        call SDL_SetVideoMode
        mov qword[rbp - 72], rax
        test rax, rax
        je sdl_LBB61_43
        movups xmm0, dqword[sdl_L__const_sound_demo_spec]
        movaps dqword[rbp - 144], xmm0
        cmp byte[r12], 0
        je sdl_LBB61_9
        lea rcx, [rbp - 2760]
        lea rsi, [rbp - 144]
        lea rdx, [rbp - 2768]
        mov rdi, r12
        call SDL_LoadWAV
        test rax, rax
        je sdl_LBB61_4
sdl_LBB61_9:
        lea rdi, [rbp - 144]
        mov word[rdi + 8], 512
        lea rax, [sound_callback]
        mov qword[rdi + 16], rax
        mov qword[rdi + 24], r14
        lea rsi, [rbp - 2736]
        call SDL_OpenAudio
        test eax, eax
        mov r15, qword[rbp - 72]
        js sdl_LBB61_10
        lea rdi, [sdl_L_str_34]
        call SDL_WM_SetCaption
        mov qword[rbp - 64], 0
        xor edi, edi
        call SDL_PauseAudio
sdl_LBB61_12:
        lea r14, [rbp - 100]
        lea r12, [rbp - 5328]
        mov r13d, 1280
        mov rcx, qword[rbp - 64]
        test ecx, ecx
        jne sdl_LBB61_41
        mov eax, dword[device+56]
        test eax, eax
        je sdl_LBB61_41
sdl_LBB61_14:
        mov rdi, r14
        call SDL_PollEvent
        test eax, eax
        je sdl_LBB61_15
        movzx eax, byte[rbp - 100]
        cmp eax, 2
        je sdl_LBB61_24
        cmp eax, 12
        jne sdl_LBB61_14
        jmp sdl_LBB61_23
sdl_LBB61_24:
        mov ebx, dword[rbp - 92]
        cmp ebx, 32
        je sdl_LBB61_26
        cmp ebx, 27
        je sdl_LBB61_23
        jmp sdl_LBB61_27
sdl_LBB61_26:
        mov eax, dword[device+56]
        xor edi, edi
        cmp eax, 1
        sete dil
        call SDL_PauseAudio
sdl_LBB61_27:
        call SDL_LockAudio
        cmp ebx, 273
        sete dl
        mov eax, dword[rbp - 2744]
        cmp eax, 128
        setb sil
        push 16
        pop rcx
        test dl, sil
        jne sdl_LBB61_29
        cmp ebx, 274
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        push -16
        pop rcx
        cmp dl, 1
        jne sdl_LBB61_30
sdl_LBB61_29:
        add eax, ecx
        mov dword[rbp - 2744], eax
sdl_LBB61_30:
        mov dword[device+52], 0
        jmp sdl_LBB61_14
sdl_LBB61_15:
        mov qword[rbp - 64], 0
        jmp sdl_LBB61_16
sdl_LBB61_23:
        push 1
        pop rax
        mov qword[rbp - 64], rax
sdl_LBB61_16:
        call SDL_LockAudio
        lea rax, [rbp - 2704]
        mov rcx, r12
        xor edx, edx
sdl_LBB61_17:
        cmp rdx, 2
        je sdl_LBB61_32
        xor esi, esi
sdl_LBB61_19:
        cmp rsi, 320
        je sdl_LBB61_20
        mov edi, dword[rax + 4*rsi]
        mov dword[rcx + 4*rsi], edi
        inc rsi
        jmp sdl_LBB61_19
sdl_LBB61_20:
        inc rdx
        add rcx, r13
        add rax, r13
        jmp sdl_LBB61_17
sdl_LBB61_32:
        mov dword[device+52], 0
        mov rdi, r15
        xor esi, esi
        mov edx, 1056816
        call SDL_FillRect
        mov eax, dword[device+56]
        mov dword[rbp - 52], eax
        xor r13d, r13d
sdl_LBB61_33:
        cmp r13, 2
        je sdl_LBB61_34
        and word[rbp - 48], 0
        imul r14d, r13d, 80
        add r14d, 40
        mov word[rbp - 46], r14w
        mov dword[rbp - 44], 65856
        mov rdi, r15
        lea rsi, [rbp - 48]
        mov edx, 3691370
        call SDL_FillRect
        test r13, r13
        mov r15d, 16036940
        mov eax, 5036222
        cmove r15d, eax
        cmp dword[rbp - 52], 2
        mov eax, 12369084
        cmove r15d, eax
        xor ebx, ebx
sdl_LBB61_38:
        cmp rbx, 1
        push 1
        pop rax
        cmovb rax, rbx
        cmp rbx, 320
        je sdl_LBB61_39
        mov ecx, 4294967295
        imul rax, rcx
        add eax, ebx
        imul rcx, r13, 1280
        add rcx, rbp
        add rcx, -5328
        mov eax, dword[rcx + 4*rax]
        mov ecx, dword[r12 + 4*rbx]
        mov edx, eax
        sub edx, ecx
        mov esi, ecx
        cmovg esi, eax
        mov word[rbp - 80], bx
        mov edi, r14d
        sub edi, esi
        mov word[rbp - 78], di
        mov word[rbp - 76], 1
        sub ecx, eax
        cmovl ecx, edx
        inc ecx
        mov word[rbp - 74], cx
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 80]
        mov edx, r15d
        call SDL_FillRect
        inc rbx
        jmp sdl_LBB61_38
sdl_LBB61_39:
        inc r13
        add r12, 1280
        mov r15, qword[rbp - 72]
        jmp sdl_LBB61_33
sdl_LBB61_34:
        mov dword[rbp - 48], 10485760
        imul eax, dword[rbp - 2744], 320
        shr eax, 7
        mov word[rbp - 44], ax
        mov word[rbp - 42], 4
        test ax, ax
        je sdl_LBB61_36
        cmp dword[rbp - 52], 2
        mov edx, 6466303
        mov eax, 12369084
        cmove edx, eax
        mov rdi, r15
        lea rsi, [rbp - 48]
        call SDL_FillRect
sdl_LBB61_36:
        mov rdi, r15
        call SDL_Flip
        push 20
        pop rdi
        call SDL_Delay
        jmp sdl_LBB61_12
sdl_LBB61_41:
        xor r15d, r15d
        test ecx, ecx
        sete r15b
        call SDL_CloseAudio
        jmp sdl_LBB61_42
sdl_LBB61_10:
        push 1
        pop r15
sdl_LBB61_42:
        mov rdi, qword[rbp - 2768]
        call SDL_FreeWAV
        jmp sdl_LBB61_43
sdl_LBB61_4:
        lea rdi, [sdl_L_str_33]
        call SDL_WM_SetCaption
        mov rbx, qword[rbp - 72]
        mov rdi, rbx
        xor esi, esi
        mov edx, 8392720
        call SDL_FillRect
        mov rdi, rbx
        call SDL_Flip
        lea rbx, [rbp - 5328]
sdl_LBB61_5:
        mov rdi, rbx
        call SDL_WaitEvent
        test eax, eax
        je sdl_LBB61_8
        mov al, byte[rbp - 5328]
        cmp al, 12
        je sdl_LBB61_8
        cmp al, 2
        jne sdl_LBB61_5
sdl_LBB61_8:
        push 1
        pop r15
sdl_LBB61_43:
        mov eax, r15d
        add rsp, 5288
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
sdl_LBB62_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je sdl_LBB62_4
        cmp cl, dl
        jne sdl_LBB62_4
        inc rax
        jmp sdl_LBB62_1
sdl_LBB62_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
audio_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rdi
        mov eax, dword[device+4]
        mov r15d, eax
        shr r15d, 3
        and r15d, 31
        mov edx, dword[device+72]
        cmp edx, dword[device+12]
        jne sdl_LBB63_4
        xor ebx, ebx
sdl_LBB63_2:
        cmp ebx, edx
        jae sdl_LBB63_3
        mov edi, ebx
        add rdi, qword[device+64]
        movzx esi, word[device+4]
        xor edx, edx
        call sample_write
        add ebx, r15d
        mov edx, dword[device+12]
        jmp sdl_LBB63_2
sdl_LBB63_3:
        mov rdi, qword[device+24]
        mov rsi, qword[device+64]
        call qword[device+16]
        and dword[device+72], 0
        xor edx, edx
        movzx eax, word[device+4]
sdl_LBB63_4:
        movzx r12d, byte[device+6]
        mov r13, qword[device+64]
        xor ebx, ebx
        movzx r14d, ax
sdl_LBB63_5:
        cmp r12, rbx
        je sdl_LBB63_8
        mov edi, edx
        add rdi, r13
        mov esi, r14d
        call sample_read
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4*rbx], eax
        inc rbx
        mov edx, dword[device+72]
        add edx, r15d
        mov dword[device+72], edx
        jmp sdl_LBB63_5
sdl_LBB63_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wav_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r14, rdx
        mov r13, rsi
        mov r15, rdi
        xor r12d, r12d
        push 7
        pop rdi
        mov rsi, r15
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        cmp rax, r13
        jne sdl_LBB64_2
        push 5
        pop rdi
        mov rsi, r15
        mov rdx, r14
        mov rcx, rbx
        xor r8d, r8d
        xor r9d, r9d
        call sdl_sys
        xor r12d, r12d
        cmp rax, rbx
        sete r12b
sdl_LBB64_2:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
channel:
        push rbp
        mov rbp, rsp
        mov byte[rsi], 0
        mov byte[rdx], 8
        test edi, edi
        jne sdl_LBB65_2
        push 1
        pop rax
        jmp sdl_LBB65_8
sdl_LBB65_3:
        inc byte[rsi]
        shr edi, 1
sdl_LBB65_2:
        test dil, 1
        jne sdl_LBB65_4
        jmp sdl_LBB65_3
sdl_LBB65_5:
        mov al, byte[rdx]
        test al, al
        je sdl_LBB65_7
        dec al
        mov byte[rdx], al
        shr edi, 1
sdl_LBB65_4:
        test dil, 1
        jne sdl_LBB65_5
sdl_LBB65_7:
        xor eax, eax
        test edi, edi
        sete al
sdl_LBB65_8:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[input+16]
        lea ecx, [rax + 1]
        mov dword[input+16], ecx
        imul rax, rax, 20
        xor ecx, ecx
        cmp esi, 1
        adc cl, 5
        lea rdx, [input]
        mov byte[rax + rdx + 348], cl
        mov byte[rax + rdx + 349], 0
        mov byte[rax + rdx + 350], dil
        mov byte[rax + rdx + 351], sil
        movq xmm0, qword[input]
        pshuflw xmm0, xmm0, 232
        movd dword[rax + rdx + 352], xmm0
        pop rbp
        ret
sound_callback:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, edx
        mov qword[rbp - 56], rsi
        mov qword[rbp - 48], rdi
        cmp qword[rdi], 0
        je sdl_LBB67_4
        xor ebx, ebx
        mov r14, qword[rbp - 48]
sdl_LBB67_2:
        mov eax, r15d
        sub eax, ebx
        jbe sdl_LBB67_7
        mov r12d, dword[r14 + 8]
        mov esi, dword[r14 + 12]
        sub r12d, esi
        cmp r12d, eax
        cmovae r12d, eax
        mov edi, ebx
        add rdi, qword[rbp - 56]
        add rsi, qword[r14]
        mov ecx, dword[r14 + 24]
        mov edx, r12d
        call SDL_MixAudio
        mov eax, dword[r14 + 12]
        add eax, r12d
        xor edx, edx
        div dword[r14 + 8]
        mov dword[r14 + 12], edx
        add ebx, r12d
        jmp sdl_LBB67_2
sdl_LBB67_4:
        push 2
        pop rcx
        mov eax, r15d
        cdq
        idiv ecx
        movsxd rcx, eax
        xor esi, esi
        mov edi, 440
        mov r8d, 44100
        mov r9d, 22050
        mov r10d, -11025
        mov r11d, 128
        mov r15d, 660
        mov r12, qword[rbp - 48]
        mov r14, qword[rbp - 56]
sdl_LBB67_5:
        cmp rsi, rcx
        jge sdl_LBB67_7
        mov eax, dword[r12 + 16]
        add eax, edi
        xor edx, edx
        div r8d
        mov dword[r12 + 16], edx
        mov eax, 44100
        sub eax, edx
        cmp edx, r9d
        cmovb eax, edx
        add eax, r10d
        mov ebx, dword[r12 + 24]
        imul eax, ebx
        cdq
        idiv r11d
        mov word[r14 + 2*rsi], ax
        mov eax, dword[r12 + 20]
        add eax, r15d
        xor edx, edx
        div r8d
        mov dword[r12 + 20], edx
        mov eax, 44100
        sub eax, edx
        cmp edx, r9d
        cmovb eax, edx
        add eax, r10d
        imul eax, ebx
        cdq
        idiv r11d
        mov word[r14 + 2*rsi + 2], ax
        add rsi, 2
        jmp sdl_LBB67_5
sdl_LBB67_7:
        mov rcx, qword[rbp - 48]
        movzx eax, word[rcx + 36]
        movzx edx, ax
        mov dword[rbp - 60], edx
        mov r12d, eax
        shr r12d, 3
        and r12d, 31
        movzx r13d, byte[rcx + 38]
        mov rax, r13
        imul rax, r12
        mov qword[rbp - 72], rax
        xor r14d, r14d
sdl_LBB67_8:
        cmp r14, 320
        je sdl_LBB67_13
        mov qword[rbp - 80], r14
        imul r14, qword[rbp - 72]
        add r14, qword[rbp - 56]
        xor ebx, ebx
        push 64
        pop r15
sdl_LBB67_10:
        cmp r15, 2624
        je sdl_LBB67_11
        cmp r13b, 2
        mov edi, 0
        cmove rdi, rbx
        add rdi, r14
        mov esi, dword[rbp - 60]
        call sample_read
        cwd
        mov cx, 1024
        idiv cx
        cwde
        mov rcx, qword[rbp - 48]
        mov dword[rcx + r15], eax
        add r15, 1280
        add rbx, r12
        jmp sdl_LBB67_10
sdl_LBB67_11:
        mov r14, qword[rbp - 80]
        inc r14
        add qword[rbp - 48], 4
        jmp sdl_LBB67_8
sdl_LBB67_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sdl_L_str:
        db 1 dup 0
sdl_L_str_1:
        db 75,111,108,105,98,114,105,65,117,100,105,111,0
sdl_L_str_2:
        db 65,117,100,105,111,32,105,115,32,110,111,116,32,105,110,105,116,105,97,108,105,122,101,100,0
sdl_L_str_3:
        db 65,117,100,105,111,32,105,115,32,97,108,114,101,97,100,121,32,111,112,101,110,0
sdl_L_str_4:
        db 73,110,118,97,108,105,100,32,97,117,100,105,111,32,99,97,108,108,98,97,99,107,32,111,114,32,102,111,114,109,97,116,0
sdl_L_str_5:
        db 80,67,77,32,117,110,97,118,97,105,108,97,98,108,101,0
sdl_L_str_6:
        db 65,117,100,105,111,32,98,117,102,102,101,114,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,0
sdl_L_str_7:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,97,117,100,105,111,32,116,104,114,101,97,100,0
sdl_L_str_8:
        db 77,105,115,115,105,110,103,32,87,65,86,32,97,114,103,117,109,101,110,116,0
sdl_L_str_9:
        db 67,97,110,110,111,116,32,111,112,101,110,32,87,65,86,32,102,105,108,101,0
sdl_L_str_10:
        db 67,97,110,110,111,116,32,108,111,97,100,32,80,67,77,32,87,65,86,0
sdl_L_str_11:
        db 85,110,115,117,112,112,111,114,116,101,100,32,83,68,76,32,115,117,98,115,121,115,116,101,109,0
sdl_L_str_12:
        db 73,110,118,97,108,105,100,32,118,105,100,101,111,32,109,111,100,101,0
sdl_L_str_13:
        db 70,117,108,108,115,99,114,101,101,110,32,110,111,116,32,97,118,97,105,108,97,98,108,101,0
sdl_L_str_14:
        db 87,105,110,100,111,119,32,115,105,122,101,32,114,101,106,101,99,116,101,100,0
sdl_L_str_15:
        db 83,68,76,0
sdl_L_str_16:
        db 67,111,117,108,100,32,110,111,116,32,97,108,108,111,99,97,116,101,32,118,105,100,101,111,32,109,101,109,111,114,121,0
sdl_L_str_17:
        db 73,110,105,116,105,97,108,32,100,105,115,112,108,97,121,32,102,97,105,108,101,100,0
sdl_L_str_18:
        db 73,110,118,97,108,105,100,32,115,117,114,102,97,99,101,0
sdl_L_str_19:
        db 78,111,32,112,105,120,101,108,32,100,97,116,97,0
sdl_L_str_20:
        db 73,110,118,97,108,105,100,32,111,114,32,108,111,99,107,101,100,32,115,117,114,102,97,99,101,0
sdl_L_str_21:
        db 67,97,110,110,111,116,32,112,114,101,115,101,110,116,32,115,117,114,102,97,99,101,0
sdl_L_str_22:
        db 70,117,108,108,115,99,114,101,101,110,32,117,112,100,97,116,101,32,102,97,105,108,101,100,0
sdl_L_str_23:
        db 87,105,110,100,111,119,32,117,112,100,97,116,101,32,102,97,105,108,101,100,0
sdl_L_str_24:
        db 83,68,76,84,101,115,116,0
sdl_L_str_25:
        db 97,117,100,105,111,0
sdl_L_str_26:
        db 111,108,100,0
sdl_L_str_27:
        db 112,97,108,101,116,116,101,0
sdl_L_str_28:
        db 73,110,118,97,108,105,100,32,115,111,102,116,119,97,114,101,32,115,117,114,102,97,99,101,0
sdl_L_str_29:
        db 73,110,118,97,108,105,100,32,115,117,114,102,97,99,101,32,112,105,116,99,104,0
sdl_L_str_30:
        db 67,111,117,108,100,32,110,111,116,32,97,108,108,111,99,97,116,101,32,115,111,102,116,119,97,114,101,32,115,117,114,102,97,99,101,0
sdl_L_str_31:
        db 73,110,118,97,108,105,100,32,82,71,66,32,109,97,115,107,115,0
sdl_L_str_32:
        db 73,110,112,117,116,32,119,97,105,116,32,102,97,105,108,101,100,0
        align 16
key_symbol.ascii:
        db 0,27,49,50,51,52,53,54,55,56,57,48,45,61,8,9,113,119,101,114,116,121,117,105,111,112,91,93,13,0,97,115,100,102,103,104,106,107,108,59,39,96,0,92,122,120,99,118,98,110,109,44,46,47,0,42,0,32,0
        align 16
key_symbol.arrows:
        dd 278
        dd 273
        dd 280
        dd 45
        dd 276
        dd 53
        dd 275
        dd 43
        dd 279
        dd 274
        dd 281
        dd 277
        dd 127
        align 8
sdl_L__const_sound_demo_spec:
        dd 44100
        dw 32784
        db 2
        db 0
        dw 0
        dw 0
        dd 0
        dq 0
        dq 0
sdl_L_str_33:
        db 73,110,118,97,108,105,100,32,80,67,77,32,87,65,86,32,45,32,69,115,99,0
sdl_L_str_34:
        db 83,68,76,32,65,117,100,105,111,32,45,32,83,112,97,99,101,32,112,97,117,115,101,44,32,85,112,47,68,111,119,110,32,118,111,108,117,109,101,0
sdl_L_str_35:
        db 83,68,76,32,49,46,50,32,45,32,50,53,54,32,99,111,108,111,114,115,0
virtual at 0x100600000
        align 8
video:
        rb 2352
        align 8
device:
        rb 4192
        align 16
input:
        rb 528
        align 8
screen:
        dq 0
        align 4
done:
        rb 1
assert $ <= 0x1007ef000
end virtual
