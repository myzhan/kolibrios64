; Generated native x86-64 assembly.
counterIndicator:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, r8d
        mov r15d, ecx
        mov r13d, edx
        mov ebx, esi
        mov r12d, edi
        mov dword[buttons+3200], edi
        mov dword[buttons+3204], esi
        mov dword[buttons+3208], edx
        mov dword[buttons+3212], ecx
        cmp byte[rbp + 16], 0
        cmove r8d, r9d
        mov dword[rbp - 44], r8d
        cmovne r14d, r9d
        call showRectangle
        lea edi, [r12 + 1]
        lea esi, [rbx + 1]
        lea edx, [r13 - 2]
        lea ecx, [r15 - 2]
        mov r8d, r14d
        call _ksys_draw_bar
        movsx r8d, byte[counter]
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        cmp r8d, 10
        lea edx, [rax + r12 - 24]
        lea edi, [rax + r12 - 12]
        cmovge edi, edx
        mov eax, r15d
        cdq
        idiv ecx
        lea esi, [rbx + rax]
        add esi, -28
        push 19
        pop rdx
        mov ecx, dword[rbp - 44]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp showNumber
_ksys_make_button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        movzx eax, r8b
        cmp eax, 200
        ja beat_LBB1_2
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        shl eax, 4
        lea rcx, [buttons]
        inc r14d
        inc ebx
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], esi
        mov dword[rax + rcx + 8], r14d
        mov dword[rax + rcx + 12], ebx
        cmp r8d, 1073741823
        ja beat_LBB1_2
        mov edi, r12d
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        mov r8d, r9d
        call _ksys_draw_bar
        mov edi, r12d
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 10132122
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp showRectangle
beat_LBB1_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
showRectangle:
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
        call _ksys_draw_bar
        lea esi, [r15 + r14]
        dec esi
        mov edi, r13d
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, ebx
        call _ksys_draw_bar
        mov edi, r13d
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        call _ksys_draw_bar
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
        jmp _ksys_draw_bar
_ksys_draw_bar:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        mov r9d, 0
        cmovg r9d, esi
        add ecx, esi
        mov esi, 176
        cmp ecx, esi
        cmovge ecx, esi
        test edi, edi
        cmovg eax, edi
        add edx, edi
        mov esi, 330
        cmp edx, esi
        cmovge edx, esi
        and r8d, 16777215
        movsxd rdx, edx
        movsxd rcx, ecx
        imul rdi, r9, 1320
        mov rsi, 4301258752
        add rsi, rdi
beat_LBB3_1:
        cmp r9, rcx
        jge beat_LBB3_6
        mov rdi, rax
beat_LBB3_3:
        cmp rdi, rdx
        jge beat_LBB3_4
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp beat_LBB3_3
beat_LBB3_4:
        inc r9
        add rsi, 1320
        jmp beat_LBB3_1
beat_LBB3_6:
        pop rbp
        ret
showNumber:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov r10d, r8d
        mov r8d, ecx
        mov r9d, edx
        mov byte[rbp - 1], 0
        xor ecx, ecx
        push 10
        pop r11
beat_LBB4_1:
        mov eax, r10d
        xor edx, edx
        div r11d
        or dl, 48
        mov byte[rbp + rcx - 2], dl
        dec rcx
        cmp r10d, 9
        mov r10d, eax
        ja beat_LBB4_1
        lea rdx, [rcx + rbp]
        dec rdx
        neg ecx
        and r9d, 3
        cmp r9d, 1
        adc r9d, 0
        call letters
        add rsp, 16
        pop rbp
        ret
meterIndicator:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 48], r9d
        mov dword[rbp - 44], r8d
        mov ebx, ecx
        mov r15d, edx
        mov r12d, edi
        mov r14b, byte[rbp + 16]
        lea edx, [r15 + 5]
        mov r8d, dword[sc+20]
        push 10
        pop rdi
        mov qword[rbp - 72], rsi
        call _ksys_draw_bar
        xor eax, eax
        lea rcx, [buttons]
beat_LBB5_1:
        cmp rax, 192
        je beat_LBB5_2
        and dword[rax + rcx + 1608], 0
        add rax, 16
        jmp beat_LBB5_1
beat_LBB5_2:
        movzx ecx, r14b
        xor r8d, r8d
        mov eax, r15d
        xor edx, edx
        div ecx
        mov esi, eax
        mov qword[rbp - 88], rcx
        cmp cl, 2
        adc esi, -1
        lea eax, [rsi - 1]
        mov dword[rbp - 60], eax
        lea eax, [rbx - 1]
        mov dword[rbp - 56], eax
        mov eax, esi
        shr eax, 1
        mov qword[rbp - 80], rax
        push 2
        pop rcx
        mov eax, ebx
        cdq
        idiv ecx
        mov rcx, qword[rbp - 72]
        add eax, ecx
        add eax, -6
        mov dword[rbp - 52], eax
        add esi, 2
        mov rbx, rsi
        push 1
        pop r13
beat_LBB5_3:
        cmp qword[rbp - 88], r8
        je beat_LBB5_8
        cmp r8, 9
        push 2
        pop rax
        cmovae r13d, eax
        mov rax, qword[rbp + 24]
        cmp byte[rax + r8], 0
        mov r9d, dword[rbp - 44]
        mov r15d, dword[rbp - 48]
        je beat_LBB5_6
        mov r9d, dword[rbp - 48]
        mov r15d, dword[rbp - 44]
beat_LBB5_6:
        lea r14, [r8 + 1]
        add r8d, 100
        mov edi, r12d
        mov rsi, qword[rbp - 72]
        mov edx, dword[rbp - 60]
        mov ecx, dword[rbp - 56]
        call _ksys_make_button
        mov rax, qword[rbp - 80]
        lea edi, [r12 + rax]
        lea eax, [4*r13]
        sub edi, eax
        mov esi, dword[rbp - 52]
        push 16
        pop rdx
        mov ecx, r15d
        mov r8d, r14d
        call showNumber
        add r12d, ebx
        mov r8, r14
        jmp beat_LBB5_3
beat_LBB5_8:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tempoBar1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], r9d
        mov ebx, ecx
        mov r13d, edx
        mov r14d, edi
        movzx r15d, byte[rbp + 24]
        lea edi, [r14 + 1]
        lea edx, [r13 - 2]
        mov r12, rsi
        call _ksys_draw_bar
        lea rax, [beat_L__const_tempoBar1_tempoIt]
        mov rdi, qword[rax + 8*r15]
        mov qword[rbp - 56], rdi
        call strlen
        mov r8d, eax
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        lea edi, [rax + r14]
        lea eax, [4*r8]
        sub edi, eax
        mov eax, ebx
        cdq
        idiv ecx
        lea esi, [r12 + rax]
        add esi, -8
        mov r15, r12
        mov r12d, dword[rbp - 44]
        mov edx, r12d
        or edx, 268435456
        mov rcx, qword[rbp - 56]
        call _ksys_write_text
        mov dword[rsp], r12d
        push 10
        pop r8
        mov edi, r14d
        mov esi, r15d
        mov edx, ebx
        mov ecx, ebx
        mov r9d, dword[rbp + 16]
        call showMinusButton
        add r13d, r14d
        sub r13d, ebx
        mov dword[rsp], r12d
        push 11
        pop r8
        mov edi, r13d
        mov esi, r15d
        mov edx, ebx
        mov ecx, ebx
        mov r9d, dword[rbp + 16]
        call showPlusButton
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
beat_LBB7_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne beat_LBB7_1
        pop rbp
        ret
_ksys_write_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rcx
        mov ebx, edx
        mov r15d, esi
        mov r12d, edi
        test r8d, r8d
        jne beat_LBB8_2
        mov rdi, r14
        call strlen
        mov r8d, eax
beat_LBB8_2:
        push 1
        pop r9
        mov edi, r12d
        mov esi, r15d
        mov rdx, r14
        mov ecx, r8d
        mov r8d, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp letters
showMinusButton:
        push rbp
        mov rbp, rsp
        mov eax, dword[rbp + 16]
        sub rsp, 8
        lea r10, [beat_L_str_15]
        push r10
        push 1
        push rax
        call showNamedButton
        add rsp, 32
        pop rbp
        ret
showPlusButton:
        push rbp
        mov rbp, rsp
        mov eax, dword[rbp + 16]
        sub rsp, 8
        lea r10, [beat_L_str_16]
        push r10
        push 1
        push rax
        call showNamedButton
        add rsp, 32
        pop rbp
        ret
tempoBar2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 48], r9d
        mov ebx, ecx
        mov r13d, edx
        mov r12d, esi
        mov r15d, edi
        movzx eax, word[rbp + 24]
        cmp ax, 10
        jae beat_LBB11_3
        push -4
        jmp beat_LBB11_2
beat_LBB11_3:
        cmp ax, 100
        jae beat_LBB11_5
        push -8
beat_LBB11_2:
        pop r14
        jmp beat_LBB11_6
beat_LBB11_5:
        xor ecx, ecx
        cmp ax, 321
        push -12
        pop r14
        cmovae r14d, ecx
beat_LBB11_6:
        movzx eax, ax
        mov dword[rbp - 44], eax
        lea edi, [r15 + 1]
        lea edx, [r13 - 2]
        mov esi, r12d
        mov ecx, ebx
        call _ksys_draw_bar
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        add r14d, r15d
        add r14d, eax
        mov eax, ebx
        cdq
        idiv ecx
        lea esi, [r12 + rax]
        add esi, -8
        push 16
        pop rdx
        mov edi, r14d
        mov r14d, dword[rbp - 48]
        mov ecx, r14d
        mov r8d, dword[rbp - 44]
        call showNumber
        mov dword[rsp], r14d
        push 12
        pop r8
        mov edi, r15d
        mov esi, r12d
        mov edx, ebx
        mov ecx, ebx
        mov r9d, dword[rbp + 16]
        call showMinusButton
        add r13d, r15d
        sub r13d, ebx
        mov dword[rsp], r14d
        push 13
        pop r8
        mov edi, r13d
        mov esi, r12d
        mov edx, ebx
        mov ecx, ebx
        mov r9d, dword[rbp + 16]
        call showPlusButton
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
meterBar:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], r9d
        mov r13d, edx
        mov qword[rbp - 64], rsi
        mov eax, edi
        movzx edx, byte[rbp + 24]
        mov dword[rbp - 48], edx
        cmp edx, 10
        push 3
        pop r15
        sbb r15d, -1
        lea edi, [rax + 1]
        mov r14, rax
        mov qword[rbp - 72], rax
        lea edx, [r13 - 2]
        mov ebx, ecx
        mov dword[rbp - 52], ecx
        call _ksys_draw_bar
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        mov r12d, eax
        lea eax, [4*r15]
        sub r12d, eax
        add r12d, r14d
        mov eax, ebx
        cdq
        idiv ecx
        mov rcx, qword[rbp - 64]
        lea r14d, [rcx + rax]
        add r14d, -8
        push 16
        pop rdx
        mov edi, r12d
        mov esi, r14d
        mov ebx, dword[rbp - 44]
        mov ecx, ebx
        mov r8d, dword[rbp - 48]
        call showNumber
        lea edi, [r12 + 8*r15]
        add edi, -16
        mov edx, ebx
        or edx, 268435456
        lea rcx, [beat_L_str_10]
        push 1
        pop r8
        mov esi, r14d
        call _ksys_write_text
        lea edi, [r12 + 8*r15]
        add edi, -8
        push 4
        pop r8
        mov esi, r14d
        push 16
        pop rdx
        mov ecx, ebx
        call showNumber
        mov dword[rsp], ebx
        push 14
        pop r8
        mov r15, qword[rbp - 72]
        mov edi, r15d
        mov r12, qword[rbp - 64]
        mov esi, r12d
        mov ebx, dword[rbp - 52]
        mov edx, ebx
        mov ecx, ebx
        mov r14d, dword[rbp + 16]
        mov r9d, r14d
        call showMinusButton
        add r13d, r15d
        sub r13d, ebx
        mov eax, dword[rbp - 44]
        mov dword[rsp], eax
        push 15
        pop r8
        mov edi, r13d
        mov esi, r12d
        mov edx, ebx
        mov ecx, ebx
        mov r9d, r14d
        call showPlusButton
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
showCounterIndicator:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov esi, dword[skin_height]
        add esi, 5
        mov r8d, dword[sc+24]
        mov r9d, dword[sc+28]
        movzx eax, byte[counterIndicatorFlag]
        mov dword[rsp], eax
        push 10
        pop rdi
        push 60
        pop rcx
        mov edx, 310
        call counterIndicator
        add rsp, 16
        pop rbp
        ret
showMeterIndicator:
        push rbp
        mov rbp, rsp
        mov esi, dword[skin_height]
        add esi, 70
        mov r8d, dword[sc+24]
        mov r9d, dword[sc+28]
        movzx eax, byte[meter]
        lea r10, [accentBeatFlags]
        push 10
        pop rdi
        push 21
        pop rcx
        mov edx, 310
        push r10
        push rax
        call meterIndicator
        pop rax
        pop rcx
        pop rbp
        ret
showTempoBar1:
        push rbp
        mov rbp, rsp
        mov esi, dword[skin_height]
        add esi, 96
        mov r8d, dword[sc+36]
        mov r9d, dword[sc+28]
        mov eax, dword[sc+24]
        movzx r10d, dil
        push 10
        pop rdi
        push 20
        pop rcx
        mov edx, 140
        push r10
        push rax
        call tempoBar1
        pop rax
        pop rcx
        pop rbp
        ret
showTempoBar2:
        push rbp
        mov rbp, rsp
        mov esi, dword[skin_height]
        add esi, 96
        mov r8d, dword[sc+36]
        mov r9d, dword[sc+28]
        mov eax, dword[sc+24]
        movzx r10d, di
        push 76
        pop rdx
        push 20
        pop rcx
        mov edi, 155
        push r10
        push rax
        call tempoBar2
        pop rax
        pop rcx
        pop rbp
        ret
showMeterBar:
        push rbp
        mov rbp, rsp
        mov esi, dword[skin_height]
        add esi, 96
        mov r8d, dword[sc+36]
        mov r9d, dword[sc+28]
        mov eax, dword[sc+24]
        sub rsp, 16
        movzx r10d, dil
        push 84
        pop rdx
        push 20
        pop rcx
        mov edi, 236
        push r10
        push rax
        call meterBar
        add rsp, 32
        pop rbp
        ret
showStartButton:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, dword[skin_height]
        add ebx, 121
        mov r14d, dword[sc+24]
        mov r12d, dword[sc+28]
        movzx r13d, byte[startButtonBit]
        lea rax, [beat_L__const_StartButton_btn_name]
        mov r15, qword[rax + 8*r13]
        mov rdi, r15
        call strlen
        sub rsp, 8
        push 10
        pop rdi
        push 25
        pop rcx
        push 7
        pop r8
        mov esi, ebx
        mov edx, 310
        mov r9d, r14d
        push r15
        push rax
        push r12
        call showNamedButton
        add rsp, 32
        cmp r13d, 1
        jne beat_LBB18_2
        mov byte[counter], 0
beat_LBB18_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
setTempoByTempoSelector:
        push rbp
        mov rbp, rsp
        test esi, esi
        je beat_LBB19_1
        cmp esi, 9
        je beat_LBB19_19
        cmp esi, 2
        je beat_LBB19_12
        cmp esi, 3
        je beat_LBB19_13
        cmp esi, 4
        je beat_LBB19_14
        cmp esi, 5
        je beat_LBB19_15
        cmp esi, 6
        je beat_LBB19_16
        cmp esi, 7
        je beat_LBB19_17
        cmp esi, 8
        je beat_LBB19_18
        cmp esi, 1
        jne beat_LBB19_21
        mov ax, 36
        jmp beat_LBB19_20
beat_LBB19_16:
        mov ax, 115
        jmp beat_LBB19_20
beat_LBB19_19:
        mov ax, 261
        jmp beat_LBB19_20
beat_LBB19_18:
        mov ax, 185
        jmp beat_LBB19_20
beat_LBB19_17:
        mov ax, 145
        jmp beat_LBB19_20
beat_LBB19_13:
        mov ax, 64
        jmp beat_LBB19_20
beat_LBB19_15:
        mov ax, 93
        jmp beat_LBB19_20
beat_LBB19_14:
        mov ax, 72
        jmp beat_LBB19_20
beat_LBB19_1:
        mov ax, 20
        jmp beat_LBB19_20
beat_LBB19_12:
        mov ax, 54
beat_LBB19_20:
        mov word[rdi], ax
beat_LBB19_21:
        pop rbp
        ret
setTempoSelectorByTempo:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi]
        lea ecx, [rax - 1]
        cmp cx, 23
        ja beat_LBB20_3
        cmp byte[rsi], 0
        je beat_LBB20_22
        xor eax, eax
        jmp beat_LBB20_19
beat_LBB20_3:
        lea ecx, [rax - 25]
        cmp cx, 20
        ja beat_LBB20_5
        mov al, 1
        cmp byte[rsi], 1
        je beat_LBB20_22
        jmp beat_LBB20_19
beat_LBB20_5:
        lea ecx, [rax - 46]
        cmp cx, 14
        ja beat_LBB20_7
        mov al, 2
        cmp byte[rsi], 2
        je beat_LBB20_22
        jmp beat_LBB20_19
beat_LBB20_7:
        lea ecx, [rax - 61]
        cmp cx, 5
        ja beat_LBB20_9
        mov al, 3
        cmp byte[rsi], 3
        je beat_LBB20_22
        jmp beat_LBB20_19
beat_LBB20_9:
        lea ecx, [rax - 67]
        cmp cx, 9
        ja beat_LBB20_11
        mov al, 4
        cmp byte[rsi], 4
        je beat_LBB20_22
        jmp beat_LBB20_19
beat_LBB20_11:
        lea ecx, [rax - 77]
        cmp cx, 31
        ja beat_LBB20_13
        mov al, 5
        cmp byte[rsi], 5
        je beat_LBB20_22
        jmp beat_LBB20_19
beat_LBB20_13:
        lea ecx, [rax - 109]
        cmp cx, 11
        ja beat_LBB20_15
        mov al, 6
        cmp byte[rsi], 6
        je beat_LBB20_22
        jmp beat_LBB20_19
beat_LBB20_15:
        lea ecx, [rax - 121]
        cmp cx, 47
        ja beat_LBB20_17
        mov al, 7
        cmp byte[rsi], 7
        je beat_LBB20_22
        jmp beat_LBB20_19
beat_LBB20_17:
        lea ecx, [rax - 169]
        cmp cx, 31
        ja beat_LBB20_20
        mov al, 8
        cmp byte[rsi], 8
        je beat_LBB20_22
        jmp beat_LBB20_19
beat_LBB20_20:
        add eax, -201
        cmp ax, 119
        ja beat_LBB20_22
        mov al, 9
        cmp byte[rsi], 9
        jne beat_LBB20_19
beat_LBB20_22:
        pop rbp
        ret
beat_LBB20_19:
        mov byte[rsi], al
        movzx edi, al
        pop rbp
        jmp showTempoBar1
        align 16
beat_LCPI21_0:
        dd 15132390
        dd 13421772
        dd 2236962
        dd 2236962
beat_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[sc+36], 16053492
        movaps xmm0, dqword[beat_LCPI21_0]
        movups dqword[sc+20], xmm0
        xor edi, edi
        xor esi, esi
        mov edx, 330
        mov ecx, 176
        mov r8d, 15132390
        call _ksys_draw_bar
        call showCounterIndicator
        call showMeterIndicator
        lea rdi, [tempo]
        lea rsi, [tempoSelector]
        call setTempoSelectorByTempo
        movsx edi, byte[tempoSelector]
        call showTempoBar1
        movsx edi, word[tempo]
        call showTempoBar2
        movsx edi, byte[meter]
        call showMeterBar
        call showStartButton
        mov edx, dword[sc+32]
        lea rcx, [beat_L_str_11]
        push 94
        pop rdi
        mov esi, 153
        xor r8d, r8d
        call _ksys_write_text
        push 3
        pop r12
        lea rbx, [buttons]
        lea r14, [accentBeatFlags]
        xor r15d, r15d
beat_LBB21_1:
        call clock_ticks
        cmp byte[startButtonBit], 0
        je beat_LBB21_2
        mov r13, rax
        test r15, r15
        setne al
        cmp r13, r15
        setb cl
        test al, cl
        jne beat_LBB21_10
        mov al, byte[counter]
        lea ecx, [rax + 1]
        cmp al, byte[meter]
        movzx eax, cl
        push 1
        pop rcx
        cmovge eax, ecx
        mov byte[counter], al
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test eax, eax
        js beat_LBB21_6
        movsx rax, byte[counter]
        cmp byte[rax + r14 - 1], 0
        lea rdi, [beat_L_str_12]
        lea rax, [beat_L_str_13]
        cmove rdi, rax
        call play_sample
beat_LBB21_6:
        cmp eax, -12
        je beat_LBB21_9
        test eax, eax
        je beat_LBB21_9
        mov r8d, dword[sc+20]
        push 8
        pop rdi
        mov esi, 150
        mov edx, 310
        push 22
        pop rcx
        call _ksys_draw_bar
        push 15
        pop rdi
        mov esi, 153
        mov edx, 11141120
        lea rcx, [beat_L_str_14]
        xor r8d, r8d
        call _ksys_write_text
beat_LBB21_9:
        call showCounterIndicator
        mov ax, 6000
        xor edx, edx
        div word[tempo]
        test r15, r15
        cmove r15, r13
        movzx eax, ax
        add r15, rax
        add rax, r13
        cmp r15, r13
        cmovbe r15, rax
        jmp beat_LBB21_10
beat_LBB21_2:
        xor r15d, r15d
beat_LBB21_10:
        call clock_ticks
        mov rcx, r15
        sub rcx, rax
        mov eax, 0
        cmovb rcx, rax
        cmp byte[startButtonBit], 1
        mov r13d, 0
        sbb r13, r13
        or r13, rcx
        mov edi, 330
        mov esi, 176
        call present
        push 15
        pop rdi
        mov rsi, r12
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        jne beat_LBB21_11
        test al, 2
        je beat_LBB21_1
        call click_event
        test eax, eax
        js beat_LBB21_1
        movzx edx, ax
        shr eax, 16
        push 28
        pop rsi
        push 1
        pop rcx
beat_LBB21_22:
        cmp rsi, 3228
        je beat_LBB21_1
        mov edi, dword[rsi + rbx - 12]
        cmp edx, edi
        jl beat_LBB21_27
        add edi, dword[rsi + rbx - 4]
        cmp edx, edi
        jge beat_LBB21_27
        mov edi, dword[rsi + rbx - 8]
        cmp eax, edi
        jl beat_LBB21_27
        add edi, dword[rsi + rbx]
        cmp eax, edi
        jl beat_LBB21_56
beat_LBB21_27:
        inc ecx
        add rsi, 16
        jmp beat_LBB21_22
beat_LBB21_11:
        call key_event
        test ax, ax
        js beat_LBB21_1
        mov ecx, eax
        sar eax, 8
        cmp eax, 1
        movzx ecx, cl
        push 27
        pop rdx
        cmove ecx, edx
        mov dword[pending_key], ecx
        cmp eax, 333
        je beat_LBB21_14
        cmp eax, 331
        jne beat_LBB21_16
beat_LBB21_14:
        xor ecx, ecx
        cmp eax, 331
        setne cl
        lea eax, [rcx + 2*rcx]
        add eax, 176
        mov dword[pending_key], eax
        call getControlKeysOnAKeyboard
        test eax, eax
        je beat_LBB21_16
        add dword[pending_key], -96
beat_LBB21_16:
        call getControlKeysOnAKeyboard
        mov word[ctrl_keys_state], ax
        mov eax, dword[pending_key]
        movzx eax, al
        mov dword[key], eax
        cmp al, 32
        je beat_LBB21_28
        cmp eax, 27
        je beat_LBB21_18
        jmp beat_LBB21_29
beat_LBB21_28:
        cmp byte[startButtonBit], 0
        sete byte[startButtonBit]
        call showStartButton
        mov eax, dword[key]
beat_LBB21_29:
        cmp eax, 176
        sete dl
        movzx ecx, word[tempo]
        cmp cx, 1
        setne sil
        and sil, dl
        cmp sil, 1
        jne beat_LBB21_31
        dec ecx
        mov word[tempo], cx
        movsx edi, cx
        call showTempoBar2
        lea rdi, [tempo]
        lea rsi, [tempoSelector]
        call setTempoSelectorByTempo
        mov eax, dword[key]
        movzx ecx, word[tempo]
beat_LBB21_31:
        cmp eax, 179
        sete dl
        cmp cx, 320
        setne sil
        and sil, dl
        cmp sil, 1
        jne beat_LBB21_33
        inc ecx
        mov word[tempo], cx
        movsx edi, cx
        call showTempoBar2
        lea rdi, [tempo]
        lea rsi, [tempoSelector]
        call setTempoSelectorByTempo
        mov eax, dword[key]
beat_LBB21_33:
        cmp eax, 80
        jne beat_LBB21_36
        movzx eax, word[ctrl_keys_state]
        add eax, -4
        test ax, -5
        sete al
        mov cl, byte[tempoSelector]
        test cl, cl
        setne dl
        and dl, al
        push 80
        pop rax
        cmp dl, 1
        jne beat_LBB21_39
        dec cl
        mov byte[tempoSelector], cl
        movsx edi, cl
        call showTempoBar1
        movzx esi, byte[tempoSelector]
        lea rdi, [tempo]
        call setTempoByTempoSelector
        movsx edi, word[tempo]
        call showTempoBar2
        mov eax, dword[key]
beat_LBB21_36:
        cmp eax, 83
        jne beat_LBB21_39
        movzx eax, word[ctrl_keys_state]
        add eax, -4
        test ax, -5
        sete al
        mov cl, byte[tempoSelector]
        cmp cl, 9
        setne dl
        and dl, al
        push 83
        pop rax
        cmp dl, 1
        jne beat_LBB21_39
        inc cl
        mov byte[tempoSelector], cl
        movsx edi, cl
        call showTempoBar1
        movzx esi, byte[tempoSelector]
        lea rdi, [tempo]
        call setTempoByTempoSelector
        movsx edi, word[tempo]
        call showTempoBar2
        mov eax, dword[key]
beat_LBB21_39:
        cmp eax, 44
        sete dl
        mov cl, byte[meter]
        cmp cl, 2
        setge sil
        and sil, dl
        cmp sil, 1
        jne beat_LBB21_41
        dec cl
        mov byte[meter], cl
        movsx edi, cl
        call showMeterBar
        call showMeterIndicator
        mov eax, dword[key]
        mov cl, byte[meter]
beat_LBB21_41:
        cmp eax, 46
        sete al
        cmp cl, 12
        setl dl
        and dl, al
        cmp dl, 1
        jne beat_LBB21_43
        inc cl
        mov byte[meter], cl
        movsx edi, cl
        call showMeterBar
        call showMeterIndicator
beat_LBB21_43:
        xor r13d, r13d
beat_LBB21_44:
        mov eax, dword[key]
        cmp r13, 9
        je beat_LBB21_45
        lea ecx, [r13 + 49]
        cmp ecx, eax
        jne beat_LBB21_55
        cmp byte[r13 + r14], 0
        sete byte[r13 + r14]
        call showMeterIndicator
beat_LBB21_55:
        inc r13
        jmp beat_LBB21_44
beat_LBB21_45:
        cmp eax, 48
        jne beat_LBB21_47
        cmp byte[accentBeatFlags+9], 0
        sete byte[accentBeatFlags+9]
        call showMeterIndicator
        mov eax, dword[key]
beat_LBB21_47:
        cmp eax, 45
        jne beat_LBB21_49
        cmp byte[accentBeatFlags+10], 0
        sete byte[accentBeatFlags+10]
        call showMeterIndicator
        mov eax, dword[key]
beat_LBB21_49:
        cmp eax, 61
        jne beat_LBB21_51
        cmp byte[accentBeatFlags+11], 0
        sete byte[accentBeatFlags+11]
        call showMeterIndicator
        mov eax, dword[key]
beat_LBB21_51:
        cmp eax, 47
        jne beat_LBB21_1
beat_LBB21_52:
        xor eax, eax
        cmp dword[counterIndicatorFlag], 0
        sete al
        mov dword[counterIndicatorFlag], eax
        call showCounterIndicator
        jmp beat_LBB21_1
beat_LBB21_56:
        mov dword[btn], ecx
        cmp ecx, 7
        je beat_LBB21_58
        cmp ecx, 1
        je beat_LBB21_18
        jmp beat_LBB21_59
beat_LBB21_58:
        cmp byte[startButtonBit], 0
        sete byte[startButtonBit]
        call showStartButton
        mov ecx, dword[btn]
beat_LBB21_59:
        cmp ecx, 10
        sete dl
        mov al, byte[tempoSelector]
        test al, al
        setne sil
        and sil, dl
        cmp sil, 1
        jne beat_LBB21_61
        dec al
        mov byte[tempoSelector], al
        movsx edi, al
        call showTempoBar1
        movzx esi, byte[tempoSelector]
        lea rdi, [tempo]
        call setTempoByTempoSelector
        movsx edi, word[tempo]
        call showTempoBar2
        mov ecx, dword[btn]
        mov al, byte[tempoSelector]
beat_LBB21_61:
        cmp ecx, 11
        sete dl
        cmp al, 9
        setne sil
        and sil, dl
        cmp sil, 1
        jne beat_LBB21_63
        inc al
        mov byte[tempoSelector], al
        movsx edi, al
        call showTempoBar1
        movzx esi, byte[tempoSelector]
        lea rdi, [tempo]
        call setTempoByTempoSelector
        movsx edi, word[tempo]
        call showTempoBar2
        mov ecx, dword[btn]
beat_LBB21_63:
        cmp ecx, 12
        sete dl
        movzx eax, word[tempo]
        cmp ax, 1
        setne sil
        and sil, dl
        cmp sil, 1
        jne beat_LBB21_65
        dec eax
        mov word[tempo], ax
        movsx edi, ax
        call showTempoBar2
        lea rdi, [tempo]
        lea rsi, [tempoSelector]
        call setTempoSelectorByTempo
        mov ecx, dword[btn]
        movzx eax, word[tempo]
beat_LBB21_65:
        cmp ecx, 13
        sete dl
        cmp ax, 320
        setb sil
        and sil, dl
        cmp sil, 1
        jne beat_LBB21_67
        inc eax
        mov word[tempo], ax
        movsx edi, ax
        call showTempoBar2
        lea rdi, [tempo]
        lea rsi, [tempoSelector]
        call setTempoSelectorByTempo
        mov ecx, dword[btn]
beat_LBB21_67:
        cmp ecx, 14
        sete dl
        mov al, byte[meter]
        cmp al, 2
        setge sil
        and sil, dl
        cmp sil, 1
        jne beat_LBB21_71
        dec al
        mov byte[meter], al
        movsx edi, al
        call showMeterBar
        movzx eax, byte[meter]
beat_LBB21_69:
        cmp rax, 11
        jae beat_LBB21_70
        mov byte[rax + r14], 0
        inc rax
        jmp beat_LBB21_69
beat_LBB21_70:
        call showMeterIndicator
        mov ecx, dword[btn]
        mov al, byte[meter]
beat_LBB21_71:
        cmp ecx, 15
        sete cl
        cmp al, 12
        setl dl
        test cl, dl
        je beat_LBB21_72
        inc al
        mov byte[meter], al
        movsx edi, al
        call showMeterBar
        movzx eax, byte[meter]
beat_LBB21_76:
        cmp rax, 11
        jae beat_LBB21_77
        mov byte[rax + r14], 0
        inc rax
        jmp beat_LBB21_76
beat_LBB21_77:
        call showMeterIndicator
beat_LBB21_72:
        xor r13d, r13d
beat_LBB21_73:
        mov eax, dword[btn]
        cmp r13, 12
        je beat_LBB21_74
        lea ecx, [r13 + 100]
        cmp ecx, eax
        jne beat_LBB21_81
        cmp byte[r13 + r14], 0
        sete byte[r13 + r14]
        call showMeterIndicator
beat_LBB21_81:
        inc r13
        jmp beat_LBB21_73
beat_LBB21_74:
        cmp eax, 200
        jne beat_LBB21_1
        jmp beat_LBB21_52
beat_LBB21_18:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
getControlKeysOnAKeyboard:
        push rbp
        mov rbp, rsp
        call beat_modifiers
        and eax, 12
        pop rbp
        ret
letters:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, r9d
        mov dword[rbp - 60], r8d
        mov r14d, ecx
        mov qword[rbp - 72], rdx
        mov dword[rbp - 56], esi
        mov dword[rbp - 44], edi
        call glyphs
        mov qword[rbp - 80], rax
        lea eax, [8*rbx]
        mov dword[rbp - 48], eax
beat_LBB23_1:
        sub r14d, 1
        jb beat_LBB23_11
        mov rax, qword[rbp - 72]
        movzx r15d, byte[rax]
        test r15, r15
        je beat_LBB23_11
        mov dword[rbp - 52], r14d
        shl r15d, 4
        add r15, qword[rbp - 80]
        xor r14d, r14d
beat_LBB23_4:
        cmp r14, 16
        je beat_LBB23_12
        mov eax, ebx
        imul eax, r14d
        add eax, dword[rbp - 56]
        mov dword[rbp - 64], eax
        xor r13d, r13d
        mov r12d, dword[rbp - 44]
beat_LBB23_6:
        cmp r13d, 8
        je beat_LBB23_7
        movzx eax, byte[r15 + r14]
        mov ecx, r13d
        shl eax, cl
        test al, al
        jns beat_LBB23_10
        mov edi, r12d
        mov esi, dword[rbp - 64]
        mov edx, ebx
        mov ecx, ebx
        mov r8d, dword[rbp - 60]
        call _ksys_draw_bar
beat_LBB23_10:
        inc r13d
        add r12d, ebx
        jmp beat_LBB23_6
beat_LBB23_7:
        inc r14
        jmp beat_LBB23_4
beat_LBB23_12:
        inc qword[rbp - 72]
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov r14d, dword[rbp - 52]
        jmp beat_LBB23_1
beat_LBB23_11:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
showNamedButton:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, ecx
        mov ebx, edx
        mov rax, qword[rbp + 32]
        mov qword[rbp - 48], rax
        mov r14d, dword[rbp + 24]
        mov eax, r8d
        shl rax, 4
        lea rcx, [buttons]
        and dword[rax + rcx + 8], 0
        mov r13d, esi
        mov r12d, edi
        lea edx, [rbx - 1]
        lea ecx, [r15 - 1]
        call _ksys_make_button
        push 2
        pop rcx
        mov eax, ebx
        cdq
        idiv ecx
        lea edx, [4*r14]
        and edx, 2147483644
        add r12d, eax
        sub r12d, edx
        mov eax, r15d
        cdq
        idiv ecx
        lea esi, [rax + r13]
        add esi, -7
        mov edx, 268435456
        or edx, dword[rbp + 16]
        mov edi, r12d
        mov rcx, qword[rbp - 48]
        mov r8d, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ksys_write_text
beat_L_str:
        db 76,97,114,103,104,105,115,115,105,109,111,0
beat_L_str_1:
        db 71,114,97,118,101,0
beat_L_str_2:
        db 76,101,110,116,111,0
beat_L_str_3:
        db 76,97,114,103,104,101,116,116,111,0
beat_L_str_4:
        db 65,100,97,103,105,111,0
beat_L_str_5:
        db 65,110,100,97,110,116,101,0
beat_L_str_6:
        db 77,111,100,101,114,97,116,111,0
beat_L_str_7:
        db 65,108,108,101,103,114,111,0
beat_L_str_8:
        db 80,114,101,115,116,111,0
beat_L_str_9:
        db 80,114,101,115,116,105,115,115,105,109,111,0
        align 16
beat_L__const_tempoBar1_tempoIt:
        dq beat_L_str
        dq beat_L_str_1
        dq beat_L_str_2
        dq beat_L_str_3
        dq beat_L_str_4
        dq beat_L_str_5
        dq beat_L_str_6
        dq beat_L_str_7
        dq beat_L_str_8
        dq beat_L_str_9
beat_L_str_10:
        db 47,0
beat_L_str_11:
        db 65,117,116,104,111,114,58,32,74,111,104,110,88,101,110,111,120,0
beat_L_str_12:
        db 47,83,79,85,78,68,47,66,69,69,80,49,46,82,65,87,0
beat_L_str_13:
        db 47,83,79,85,78,68,47,66,69,69,80,50,46,82,65,87,0
beat_L_str_14:
        db 65,117,100,105,111,32,117,110,97,118,97,105,108,97,98,108,101,0
beat_L_str_15:
        db 45,0
beat_L_str_16:
        db 43,0
beat_L_str_17:
        db 83,116,97,114,116,0
beat_L_str_18:
        db 83,116,111,112,0
        align 16
beat_L__const_StartButton_btn_name:
        dq beat_L_str_17
        dq beat_L_str_18
align 16
beat_initial:
        align 16
        header = beat_rw + ($ - beat_initial)
        db 66,101,97,116,32,50,48,50,48,46,48,53,46,49,55,0
        align 4
        thread_stack = beat_rw + ($ - beat_initial)
        dd 4096
        align 4
        stack_size = beat_rw + ($ - beat_initial)
        dd 256
        align 2
        tempo = beat_rw + ($ - beat_initial)
        dw 100
        meter = beat_rw + ($ - beat_initial)
        db 4
        counter = beat_rw + ($ - beat_initial)
        db 1
beat_initial_end:
align 8
beat_constructors:
beat_constructors_end:
virtual at beat_bss
        align 4
skin_height:
        dd 0
        align 4
key:
        dd 0
        align 4
btn:
        dd 0
        align 2
ctrl_keys_state:
        dw 0
startButtonBit:
        db 0
tempoSelector:
        db 0
accentBeatFlags:
        rb 12
        align 4
counterIndicatorFlag:
        dd 0
redraw_flag:
        db 0
        align 4
sc:
        rb 40
        align 16
buttons:
        rb 3216
        align 4
pending_key:
        rb 4
align 16
beat_rw:
        rb beat_initial_end - beat_initial
end virtual
