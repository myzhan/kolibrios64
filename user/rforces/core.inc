; Generated native x86-64 assembly.
        align 16, 0x90
_Z3ppxiii:
        push rbp
        mov rbp, rsp
        cmp edi, 640
        setae al
        cmp esi, 480
        setae cl
        or cl, al
        jne rf_LBB0_2
        lea eax, [rsi + 4*rsi]
        shl eax, 7
        add eax, edi
        lea rcx, [frame]
        mov dword[rcx + 4*rax], edx
rf_LBB0_2:
        pop rbp
        ret
        align 16, 0x90
_Z5plineiiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4
        mov dword[rbp - 44], r8d
        xor r8d, r8d
        mov eax, edx
        sub eax, edi
        setg r8b
        lea r8d, [2*r8 - 1]
        xor r9d, r9d
        mov r10d, esi
        sub r10d, ecx
        setl r9b
        lea r11d, [2*r9 - 1]
        imul eax, r8d
        imul r10d, r11d
        lea r14d, [r10 + rax]
        jmp rf_LBB1_1
        align 16, 0x90
rf_LBB1_10:
        add r15d, r14d
        add r15d, r9d
        add edi, r13d
        add esi, r12d
        mov r14d, r15d
rf_LBB1_1:
        cmp esi, 479
        ja rf_LBB1_4
        cmp edi, 639
        ja rf_LBB1_4
        lea r9d, [rsi + 4*rsi]
        shl r9d, 7
        add r9d, edi
        mov ebx, dword[rbp - 44]
        lea r15, [frame]
        mov dword[r15 + 4*r9], ebx
rf_LBB1_4:
        cmp esi, ecx
        jne rf_LBB1_6
        cmp edi, edx
        je rf_LBB1_11
rf_LBB1_6:
        lea ebx, [r14 + r14]
        xor r12d, r12d
        mov r15d, 0
        mov r13d, 0
        cmp ebx, r10d
        jl rf_LBB1_8
        mov r15d, r10d
        mov r13d, r8d
rf_LBB1_8:
        mov r9d, 0
        cmp ebx, eax
        jg rf_LBB1_10
        mov r12d, r11d
        mov r9d, eax
        jmp rf_LBB1_10
rf_LBB1_11:
        add rsp, 4
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z5draw4iiiiiiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        xor eax, eax
        mov r14d, edx
        sub r14d, edi
        setg al
        lea r10d, [2*rax - 1]
        xor eax, eax
        mov r12d, esi
        sub r12d, ecx
        setl al
        lea eax, [2*rax - 1]
        mov dword[rbp - 56], r10d
        imul r14d, r10d
        mov dword[rbp - 52], eax
        imul r12d, eax
        lea ebx, [r12 + r14]
        mov dword[rbp - 48], esi
        mov eax, esi
        mov dword[rbp - 44], edi
        jmp rf_LBB2_1
        align 16, 0x90
rf_LBB2_10:
        add r15d, ebx
        add r15d, r10d
        add edi, esi
        add eax, r13d
        mov ebx, r15d
rf_LBB2_1:
        cmp eax, 479
        ja rf_LBB2_4
        cmp edi, 639
        ja rf_LBB2_4
        lea esi, [rax + 4*rax]
        shl esi, 7
        add esi, edi
        mov r10d, dword[rbp + 32]
        lea r11, [frame]
        mov dword[r11 + 4*rsi], r10d
rf_LBB2_4:
        cmp eax, ecx
        jne rf_LBB2_6
        cmp edi, edx
        je rf_LBB2_11
rf_LBB2_6:
        lea r11d, [rbx + rbx]
        xor r13d, r13d
        mov r15d, 0
        mov esi, 0
        cmp r11d, r12d
        jl rf_LBB2_8
        mov r15d, r12d
        mov esi, dword[rbp - 56]
rf_LBB2_8:
        mov r10d, 0
        cmp r11d, r14d
        jg rf_LBB2_10
        mov r13d, dword[rbp - 52]
        mov r10d, r14d
        jmp rf_LBB2_10
rf_LBB2_11:
        xor eax, eax
        mov r14d, r8d
        sub r14d, edx
        setg al
        lea r15d, [2*rax - 1]
        xor eax, eax
        mov r12d, ecx
        sub r12d, r9d
        setl al
        lea r13d, [2*rax - 1]
        imul r14d, r15d
        imul r12d, r13d
        lea eax, [r12 + r14]
        jmp rf_LBB2_12
        align 16, 0x90
rf_LBB2_21:
        add esi, eax
        add esi, r10d
        add edx, ebx
        add ecx, edi
        mov eax, esi
rf_LBB2_12:
        cmp ecx, 479
        ja rf_LBB2_15
        cmp edx, 639
        ja rf_LBB2_15
        lea esi, [rcx + 4*rcx]
        shl esi, 7
        add esi, edx
        mov edi, dword[rbp + 32]
        lea r10, [frame]
        mov dword[r10 + 4*rsi], edi
rf_LBB2_15:
        cmp ecx, r9d
        jne rf_LBB2_17
        cmp edx, r8d
        je rf_LBB2_22
rf_LBB2_17:
        lea r11d, [rax + rax]
        xor edi, edi
        mov esi, 0
        mov ebx, 0
        cmp r11d, r12d
        jl rf_LBB2_19
        mov esi, r12d
        mov ebx, r15d
rf_LBB2_19:
        mov r10d, 0
        cmp r11d, r14d
        jg rf_LBB2_21
        mov edi, r13d
        mov r10d, r14d
        jmp rf_LBB2_21
rf_LBB2_22:
        xor eax, eax
        mov ecx, dword[rbp + 16]
        sub ecx, r8d
        setg al
        lea edx, [2*rax - 1]
        xor eax, eax
        mov r14d, r9d
        mov r13d, dword[rbp + 24]
        sub r14d, r13d
        setl al
        lea r15d, [2*rax - 1]
        imul ecx, edx
        imul r14d, r15d
        lea eax, [r14 + rcx]
        mov r12d, dword[rbp - 44]
        jmp rf_LBB2_23
        align 16, 0x90
rf_LBB2_32:
        add esi, eax
        add esi, r10d
        add r8d, ebx
        add r9d, edi
        mov eax, esi
rf_LBB2_23:
        cmp r9d, 479
        ja rf_LBB2_26
        cmp r8d, 639
        ja rf_LBB2_26
        lea esi, [r9 + 4*r9]
        shl esi, 7
        add esi, r8d
        mov edi, dword[rbp + 32]
        lea r10, [frame]
        mov dword[r10 + 4*rsi], edi
rf_LBB2_26:
        cmp r9d, r13d
        jne rf_LBB2_28
        cmp r8d, dword[rbp + 16]
        je rf_LBB2_33
rf_LBB2_28:
        lea r11d, [rax + rax]
        xor edi, edi
        mov esi, 0
        mov ebx, 0
        cmp r11d, r14d
        jl rf_LBB2_30
        mov esi, r14d
        mov ebx, edx
rf_LBB2_30:
        mov r10d, 0
        cmp r11d, ecx
        jg rf_LBB2_32
        mov edi, r15d
        mov r10d, ecx
        jmp rf_LBB2_32
rf_LBB2_33:
        xor eax, eax
        mov ecx, r12d
        mov r15d, dword[rbp + 16]
        sub ecx, r15d
        setg al
        lea edx, [2*rax - 1]
        xor eax, eax
        mov r8d, r13d
        mov r14d, dword[rbp - 48]
        sub r8d, r14d
        setl al
        lea r9d, [2*rax - 1]
        imul ecx, edx
        imul r8d, r9d
        lea eax, [r8 + rcx]
        jmp rf_LBB2_34
        align 16, 0x90
rf_LBB2_43:
        add esi, eax
        add esi, r10d
        add r15d, ebx
        add r13d, edi
        mov eax, esi
rf_LBB2_34:
        cmp r13d, 479
        ja rf_LBB2_37
        cmp r15d, 639
        ja rf_LBB2_37
        lea esi, [r13 + 4*r13]
        shl esi, 7
        add esi, r15d
        mov edi, dword[rbp + 32]
        lea r10, [frame]
        mov dword[r10 + 4*rsi], edi
rf_LBB2_37:
        cmp r13d, r14d
        jne rf_LBB2_39
        cmp r15d, r12d
        je rf_LBB2_44
rf_LBB2_39:
        lea r11d, [rax + rax]
        xor edi, edi
        mov esi, 0
        mov ebx, 0
        cmp r11d, r8d
        jl rf_LBB2_41
        mov esi, r8d
        mov ebx, edx
rf_LBB2_41:
        mov r10d, 0
        cmp r11d, ecx
        jg rf_LBB2_43
        mov edi, r9d
        mov r10d, ecx
        jmp rf_LBB2_43
rf_LBB2_44:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z10DrawWindowv:
        mov eax, 28
        lea rcx, [frame]
        xorps xmm0, xmm0
        align 16, 0x90
rf_LBB3_1:
        movaps dqword[rax + rcx - 28], xmm0
        movaps dqword[rax + rcx - 12], xmm0
        add rax, 32
        cmp rax, 1228828
        jne rf_LBB3_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rdx, [rf_L_str]
        mov edi, 8
        mov esi, 10
        call _ZL19kos_WriteTextWithBgiiijiPKci
        lea rdx, [rf_L_str_5]
        mov edi, 98
        mov esi, 9
        call _ZL19kos_WriteTextWithBgiiijiPKci
        lea rdx, [rf_L_str_6]
        mov edi, 8
        mov esi, 22
        call _ZL19kos_WriteTextWithBgiiijiPKci
        mov edi, dword[health]
        mov esi, 3
        mov edx, 79
        mov ecx, 10
        call _ZL27kos_DisplayNumberToWindowBgjiiijiib
        mov edi, dword[score]
        mov esi, 4
        mov edx, 49
        mov ecx, 22
        call _ZL27kos_DisplayNumberToWindowBgjiiijiib
        cmp dword[health], 0
        jg rf_LBB3_4
        call _Z8GameOverv
rf_LBB3_4:
        mov ebx, 20
        align 16, 0x90
rf_LBB3_5:
        lea edx, [rbx + 10]
        lea r14d, [rbx + 20]
        sub rsp, 8
        mov edi, ebx
        mov esi, 467
        mov ecx, 462
        mov r8d, r14d
        mov r9d, 467
        push 12632256
        push 467
        push rbx
        call _Z5draw4iiiiiiiii
        add rsp, 24
        mov edi, ebx
        mov esi, 467
        mov edx, r14d
        mov ecx, 467
        mov r8d, r14d
        mov r9d, 478
        push 12632256
        push 478
        push rbx
        call _Z5draw4iiiiiiiii
        add rsp, 32
        lea edi, [rbx + 3]
        lea edx, [rbx + 8]
        sub rsp, 8
        mov esi, 470
        mov ecx, 470
        mov r8d, edx
        mov r9d, 475
        push 12632256
        push 475
        push rdi
        call _Z5draw4iiiiiiiii
        add rsp, 32
        lea edi, [rbx + 15]
        sub rsp, 8
        mov esi, 470
        mov edx, r14d
        mov ecx, 470
        mov r8d, r14d
        mov r9d, 478
        push 12632256
        push 478
        push rdi
        call _Z5draw4iiiiiiiii
        add rsp, 32
        cmp ebx, 200
        lea eax, [rbx + 50]
        mov ebx, eax
        jb rf_LBB3_5
        mov ebx, 400
        align 16, 0x90
rf_LBB3_7:
        lea edx, [rbx + 10]
        lea r14d, [rbx + 20]
        sub rsp, 8
        mov edi, ebx
        mov esi, 467
        mov ecx, 462
        mov r8d, r14d
        mov r9d, 467
        push 12632256
        push 467
        push rbx
        call _Z5draw4iiiiiiiii
        add rsp, 24
        mov edi, ebx
        mov esi, 467
        mov edx, r14d
        mov ecx, 467
        mov r8d, r14d
        mov r9d, 478
        push 12632256
        push 478
        push rbx
        call _Z5draw4iiiiiiiii
        add rsp, 32
        lea edi, [rbx + 3]
        lea edx, [rbx + 8]
        sub rsp, 8
        mov esi, 470
        mov ecx, 470
        mov r8d, edx
        mov r9d, 475
        push 12632256
        push 475
        push rdi
        call _Z5draw4iiiiiiiii
        add rsp, 32
        lea edi, [rbx + 15]
        sub rsp, 8
        mov esi, 470
        mov edx, r14d
        mov ecx, 470
        mov r8d, r14d
        mov r9d, 478
        push 12632256
        push 478
        push rdi
        call _Z5draw4iiiiiiiii
        add rsp, 32
        cmp ebx, 600
        lea eax, [rbx + 50]
        mov ebx, eax
        jb rf_LBB3_7
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
_Z9DrawStatsv:
        push rbp
        mov rbp, rsp
        lea rdx, [rf_L_str]
        mov edi, 8
        mov esi, 10
        call _ZL19kos_WriteTextWithBgiiijiPKci
        lea rdx, [rf_L_str_5]
        mov edi, 98
        mov esi, 9
        call _ZL19kos_WriteTextWithBgiiijiPKci
        lea rdx, [rf_L_str_6]
        mov edi, 8
        mov esi, 22
        call _ZL19kos_WriteTextWithBgiiijiPKci
        mov edi, dword[health]
        mov esi, 3
        mov edx, 79
        mov ecx, 10
        call _ZL27kos_DisplayNumberToWindowBgjiiijiib
        mov edi, dword[score]
        mov esi, 4
        mov edx, 49
        mov ecx, 22
        pop rbp
        jmp _ZL27kos_DisplayNumberToWindowBgjiiijiib
        align 16, 0x90
_Z8GameOverv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12b, 71
        lea rbx, [frame+513080]
        mov r14d, 270
        xor r15d, r15d
        call glyphs
        lea rcx, [rf_L_str_7]
        jmp rf_LBB5_1
        align 16, 0x90
rf_LBB5_8:
        movzx r12d, byte[r15 + rcx + 1]
        inc r15
        add rbx, 48
        add r14, 12
        cmp r15, 9
        je rf_LBB5_9
rf_LBB5_1:
        movzx edx, r12b
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rbx
        xor edi, edi
        jmp rf_LBB5_2
        align 16, 0x90
rf_LBB5_7:
        inc edi
        add rsi, 2560
        cmp edi, 18
        je rf_LBB5_8
rf_LBB5_2:
        mov r8d, edi
        shr r8d, 1
        xor r9d, r9d
        jmp rf_LBB5_3
        align 16, 0x90
rf_LBB5_6:
        inc r9
        cmp r9, 12
        je rf_LBB5_7
rf_LBB5_3:
        movzx r10d, byte[rdx + r8]
        mov r11d, r9d
        shr r11d, 1
        bt r10d, r11d
        jae rf_LBB5_6
        lea r10d, [r14 + r9]
        cmp r10d, 639
        ja rf_LBB5_6
        mov dword[rsi + 4*r9], 16777215
        jmp rf_LBB5_6
rf_LBB5_9:
        mov r15b, 91
        lea rbx, [frame+605288]
        xor r14d, r14d
        call glyphs
        lea rcx, [rf_L_str_8]
        jmp rf_LBB5_10
        align 16, 0x90
rf_LBB5_24:
        movzx r15d, byte[r14 + rcx + 1]
        inc r14
        add rbx, 24
        cmp r14, 15
        je rf_LBB5_25
rf_LBB5_10:
        movzx edx, r15b
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rbx
        xor edi, edi
        jmp rf_LBB5_11
        align 16, 0x90
rf_LBB5_23:
        inc rdi
        add rsi, 2560
        cmp rdi, 9
        je rf_LBB5_24
rf_LBB5_11:
        movzx r8d, byte[rdx + rdi]
        test r8b, 1
        jne rf_LBB5_12
        test r8b, 2
        jne rf_LBB5_14
rf_LBB5_15:
        test r8b, 4
        jne rf_LBB5_16
rf_LBB5_17:
        test r8b, 8
        jne rf_LBB5_18
rf_LBB5_19:
        test r8b, 16
        jne rf_LBB5_20
rf_LBB5_21:
        test r8b, 32
        je rf_LBB5_23
        jmp rf_LBB5_22
        align 16, 0x90
rf_LBB5_12:
        mov dword[rsi - 20], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 2
        je rf_LBB5_15
rf_LBB5_14:
        mov dword[rsi - 16], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 4
        je rf_LBB5_17
rf_LBB5_16:
        mov dword[rsi - 12], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 8
        je rf_LBB5_19
rf_LBB5_18:
        mov dword[rsi - 8], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 16
        je rf_LBB5_21
rf_LBB5_20:
        mov dword[rsi - 4], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 32
        je rf_LBB5_23
rf_LBB5_22:
        mov dword[rsi], 16777215
        jmp rf_LBB5_23
rf_LBB5_25:
        mov r15b, 91
        lea rbx, [frame+648808]
        xor r14d, r14d
        call glyphs
        lea rcx, [rf_L_str_9]
        jmp rf_LBB5_26
        align 16, 0x90
rf_LBB5_40:
        movzx r15d, byte[r14 + rcx + 1]
        inc r14
        add rbx, 24
        cmp r14, 12
        je rf_LBB5_41
rf_LBB5_26:
        movzx edx, r15b
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rbx
        xor edi, edi
        jmp rf_LBB5_27
        align 16, 0x90
rf_LBB5_39:
        inc rdi
        add rsi, 2560
        cmp rdi, 9
        je rf_LBB5_40
rf_LBB5_27:
        movzx r8d, byte[rdx + rdi]
        test r8b, 1
        jne rf_LBB5_28
        test r8b, 2
        jne rf_LBB5_30
rf_LBB5_31:
        test r8b, 4
        jne rf_LBB5_32
rf_LBB5_33:
        test r8b, 8
        jne rf_LBB5_34
rf_LBB5_35:
        test r8b, 16
        jne rf_LBB5_36
rf_LBB5_37:
        test r8b, 32
        je rf_LBB5_39
        jmp rf_LBB5_38
        align 16, 0x90
rf_LBB5_28:
        mov dword[rsi - 20], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 2
        je rf_LBB5_31
rf_LBB5_30:
        mov dword[rsi - 16], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 4
        je rf_LBB5_33
rf_LBB5_32:
        mov dword[rsi - 12], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 8
        je rf_LBB5_35
rf_LBB5_34:
        mov dword[rsi - 8], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 16
        je rf_LBB5_37
rf_LBB5_36:
        mov dword[rsi - 4], 16777215
        movzx r8d, byte[rdx + rdi]
        test r8b, 32
        je rf_LBB5_39
rf_LBB5_38:
        mov dword[rsi], 16777215
        jmp rf_LBB5_39
rf_LBB5_41:
        mov edi, 13
        mov esi, 87
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[game_over], 1
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z9DrawBombsv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r14d, r14d
        lea r15, [_ZL5bombs]
        mov r12d, 3546811703
        lea r13, [_ZL8explodes]
        jmp rf_LBB6_1
        align 16, 0x90
rf_LBB6_13:
        add eax, 4
        mov dword[rdi + 4], eax
        mov edx, 639
        mov ecx, 255
        call _ZN5cBomb9DrawAngleEiii
rf_LBB6_14:
        inc r14
        cmp r14, 5
        je rf_LBB6_15
rf_LBB6_1:
        mov rax, r14
        shl rax, 7
        lea rax, [rax + 8*r14]
        lea rdi, [r15 + rax]
        mov esi, dword[r15 + rax]
        mov eax, dword[r15 + rax + 4]
        mov ecx, esi
        and ecx, eax
        cmp ecx, -1
        jne rf_LBB6_8
        mov ecx, 32
        mov eax, dword[_ZL10RandomSeed]
        align 16, 0x90
rf_LBB6_3:
        mov edx, eax
        and edx, -2147481738
        mov esi, edx
        shr esi, 8
        mov r8d, edx
        shr r8d, 24
        or r8d, esi
        xor esi, esi
        xor dl, r8b
        setnp sil
        lea eax, [rsi + 2*rax]
        dec ecx
        jne rf_LBB6_3
        mov dword[_ZL10RandomSeed], eax
        imul ecx, eax, -1030792151
        add ecx, 1030792151
        ror ecx, 3
        cmp ecx, 21474836
        ja rf_LBB6_14
        mov ecx, 32
        align 16, 0x90
rf_LBB6_6:
        mov edx, eax
        and edx, -2147481738
        mov esi, edx
        shr esi, 8
        mov r8d, edx
        shr r8d, 24
        or r8d, esi
        xor esi, esi
        xor dl, r8b
        setnp sil
        lea eax, [rsi + 2*rax]
        dec ecx
        jne rf_LBB6_6
        mov dword[_ZL10RandomSeed], eax
        mov ecx, eax
        imul rcx, r12
        shr rcx, 41
        imul ecx, ecx, 620
        mov esi, eax
        sub esi, ecx
        add esi, 10
        neg ecx
        lea r9d, [rax + rcx]
        add r9d, 12
        mov dword[rsp], 0
        xor edx, edx
        mov ecx, 4
        mov r8d, 9
        call _ZN7cRocket6EnableEiiiiii
        jmp rf_LBB6_14
        align 16, 0x90
rf_LBB6_8:
        mov ecx, dword[_ZL6cannon+4]
        add ecx, 5
        cmp eax, ecx
        jle rf_LBB6_13
        add dword[health], -5
        lea rcx, [r14 + 2*r14]
        lea rbx, [4*rcx + 72]
        add rbx, r13
        cmp dword[r13 + 4*rcx + 72], -1
        jne rf_LBB6_11
        cmp dword[r13 + 4*rcx + 76], -1
        je rf_LBB6_12
rf_LBB6_11:
        mov esi, dword[rbx + 8]
        mov r12, rdi
        mov rdi, rbx
        xor edx, edx
        call _ZN8cExplode4DrawEii
        mov rdi, r12
        mov r12d, 3546811703
        mov esi, dword[rdi]
        mov eax, dword[rdi + 4]
rf_LBB6_12:
        mov dword[rbx + 8], 1
        mov dword[rbx], esi
        mov dword[rbx + 4], eax
        xor esi, esi
        call _ZN5cBomb7DisableEi
        jmp rf_LBB6_14
rf_LBB6_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
rf_LCPI7_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
_ZN7cRocket6EnableEiiiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, r9d
        mov rbx, rdi
        mov r15d, dword[rbp + 16]
        mov dword[rdi + 8], esi
        mov dword[rdi + 12], edx
        add ecx, esi
        mov dword[rdi + 16], ecx
        mov dword[rdi + 20], edx
        mov dword[rdi + 24], ecx
        add r8d, edx
        mov dword[rdi + 28], r8d
        mov dword[rdi + 32], esi
        mov dword[rdi + 36], r8d
        mov dword[rdi], r9d
        mov dword[rdi + 4], r15d
        sub esi, r9d
        imul esi, esi
        sub edx, r15d
        imul edx, edx
        add edx, esi
        cvtsi2sd xmm0, edx
        call sqrt
        movsd qword[rbx + 40], xmm0
        mov eax, dword[rbx + 8]
        sub eax, r14d
        cvtsi2sd xmm1, eax
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movsd qword[rbx + 72], xmm0
        cmp dword[rbx + 12], r15d
        jge rf_LBB7_2
        xorpd xmm0, dqword[rf_LCPI7_0]
        movlpd qword[rbx + 72], xmm0
rf_LBB7_2:
        mov qword[rbx + 104], -1
        mov eax, dword[rbx + 16]
        mov ecx, dword[rbx + 20]
        sub eax, r14d
        imul eax, eax
        sub ecx, r15d
        imul ecx, ecx
        add ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        call sqrt
        movsd qword[rbx + 48], xmm0
        mov eax, dword[rbx + 16]
        sub eax, r14d
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movsd qword[rbx + 80], xmm0
        cmp dword[rbx + 20], r15d
        jge rf_LBB7_4
        xorpd xmm0, dqword[rf_LCPI7_0]
        movlpd qword[rbx + 80], xmm0
rf_LBB7_4:
        mov qword[rbx + 112], -1
        mov eax, dword[rbx + 24]
        mov ecx, dword[rbx + 28]
        sub eax, r14d
        imul eax, eax
        sub ecx, r15d
        imul ecx, ecx
        add ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        call sqrt
        movsd qword[rbx + 56], xmm0
        mov eax, dword[rbx + 24]
        sub eax, r14d
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movsd qword[rbx + 88], xmm0
        cmp dword[rbx + 28], r15d
        jge rf_LBB7_6
        xorpd xmm0, dqword[rf_LCPI7_0]
        movlpd qword[rbx + 88], xmm0
rf_LBB7_6:
        mov qword[rbx + 120], -1
        mov eax, dword[rbx + 32]
        mov ecx, dword[rbx + 36]
        sub eax, r14d
        imul eax, eax
        sub ecx, r15d
        imul ecx, ecx
        add ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        call sqrt
        movsd qword[rbx + 64], xmm0
        mov eax, dword[rbx + 32]
        sub eax, r14d
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movsd qword[rbx + 96], xmm0
        cmp dword[rbx + 36], r15d
        jge rf_LBB7_8
        xorpd xmm0, dqword[rf_LCPI7_0]
        movlpd qword[rbx + 96], xmm0
rf_LBB7_8:
        mov qword[rbx + 128], -1
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZN5cBomb7DisableEi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 104]
        mov ecx, dword[rdi + 108]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae dil
        or dil, dl
        jne rf_LBB8_2
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
rf_LBB8_2:
        mov qword[rbx + 104], 0
        mov eax, dword[rbx + 112]
        mov ecx, dword[rbx + 116]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae dil
        or dil, dl
        jne rf_LBB8_4
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
rf_LBB8_4:
        mov qword[rbx + 112], 0
        mov eax, dword[rbx + 120]
        mov ecx, dword[rbx + 124]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae dil
        or dil, dl
        jne rf_LBB8_6
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
rf_LBB8_6:
        mov qword[rbx + 120], 0
        mov eax, dword[rbx + 128]
        mov ecx, dword[rbx + 132]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae dil
        or dil, dl
        jne rf_LBB8_8
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
rf_LBB8_8:
        mov qword[rbx + 128], 0
        mov rdi, rbx
        call _ZN5cBomb4DrawEi
        mov qword[rbx], -1
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_ZN5cBomb9DrawAngleEiii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, ecx
        mov rbx, rdi
        xor esi, esi
        call _ZN5cBomb4DrawEi
        mov edi, dword[rbx + 8]
        mov esi, dword[rbx + 12]
        add esi, 4
        mov dword[rbx + 12], esi
        mov ecx, dword[rbx + 20]
        add ecx, 4
        mov dword[rbx + 20], ecx
        mov r9d, dword[rbx + 28]
        add r9d, 4
        mov dword[rbx + 28], r9d
        mov eax, dword[rbx + 36]
        add eax, 4
        mov dword[rbx + 36], eax
        mov edx, dword[rbx + 16]
        mov r8d, dword[rbx + 24]
        mov r10d, dword[rbx + 32]
        sub rsp, 8
        push r14
        push rax
        push r10
        call _Z5draw4iiiiiiiii
        add rsp, 32
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 28]
        lea edx, [rax - 1]
        inc ecx
        cmp edx, 640
        setae sil
        cmp ecx, 480
        setae dil
        or dil, sil
        jne rf_LBB9_2
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], r14d
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 28]
        inc ecx
rf_LBB9_2:
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB9_4
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], r14d
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 28]
        inc ecx
rf_LBB9_4:
        lea edx, [rax + 1]
        cmp edx, 639
        ja rf_LBB9_7
        cmp ecx, 479
        ja rf_LBB9_7
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], r14d
        mov eax, dword[rbx]
rf_LBB9_7:
        movups xmm0, dqword[rbx + 112]
        movups dqword[rbx + 120], xmm0
        mov esi, dword[rbx + 4]
        mov ecx, dword[rbx + 104]
        mov dword[rbx + 112], ecx
        mov edx, dword[rbx + 108]
        mov dword[rbx + 116], edx
        mov dword[rbx + 104], eax
        mov dword[rbx + 108], esi
        cmp ecx, -1
        je rf_LBB9_8
        lea eax, [rcx - 1]
        cmp eax, 640
        setae sil
        cmp edx, 480
        setae dil
        or dil, sil
        jne rf_LBB9_11
        lea ecx, [rdx + 4*rdx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 12632256
        mov ecx, dword[rbx + 112]
        mov edx, dword[rbx + 116]
        jmp rf_LBB9_11
rf_LBB9_8:
        mov ecx, -1
        cmp edx, -1
        je rf_LBB9_13
rf_LBB9_11:
        inc ecx
        cmp ecx, 640
        setae al
        cmp edx, 480
        setae sil
        or sil, al
        jne rf_LBB9_13
        lea eax, [rdx + 4*rdx]
        shl eax, 7
        add eax, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], 12632256
rf_LBB9_13:
        mov eax, dword[rbx + 120]
        cmp eax, -1
        je rf_LBB9_16
        mov ecx, dword[rbx + 124]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB9_16
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 12632256
rf_LBB9_16:
        mov eax, dword[rbx + 128]
        cmp eax, -1
        je rf_LBB9_19
        mov ecx, dword[rbx + 132]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB9_19
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 12632256
rf_LBB9_19:
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
rf_LCPI10_0:
        dq 0x4014000000000000
rf_LCPI10_1:
        dq 0x3ff921fb54442d18
rf_LCPI10_2:
        dq 0x400921fb54442d18
rf_LCPI10_3:
        dq 0x4022000000000000
        align 16, 0x90
_Z21DrawRocketsAndCrossesv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rbx, [_ZL7rockets]
        xor r15d, r15d
        lea r12, [_ZL7crosses]
        lea r13, [_ZL8explodes]
        jmp rf_LBB10_1
        align 16, 0x90
rf_LBB10_10:
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        movsd qword[rbp - 48], xmm1
        movsd qword[rbp - 56], xmm0
        call cos
        movsd xmm1, qword[rf_LCPI10_3]
        mulsd xmm0, xmm1
        movsd xmm1, qword[rbp - 48]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call round_int
        mov dword[rbx], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 56]
        call sin
        mulsd xmm0, qword[rf_LCPI10_3]
        movsd xmm1, qword[rbp - 48]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call round_int
        mov dword[rbx + 4], eax
        mov esi, dword[r15 + r12]
        mov edx, dword[r15 + r12 + 4]
        mov rdi, rbx
        mov ecx, 65280
        call _ZN7cRocket9DrawAngleEiii
rf_LBB10_11:
        add r15, 12
        add rbx, 136
        cmp r15, 72
        je rf_LBB10_12
rf_LBB10_1:
        mov ecx, dword[r15 + r12]
        mov eax, dword[r15 + r12 + 4]
        mov edx, ecx
        and edx, eax
        cmp edx, -1
        je rf_LBB10_11
        lea r14, [r12 + r15]
        sub ecx, dword[rbx]
        movsxd rcx, ecx
        imul rcx, rcx
        sub eax, dword[rbx + 4]
        cdqe
        imul rax, rax
        add rax, rcx
        xorps xmm0, xmm0
        cvtsi2sd xmm0, rax
        call sqrt
        movsd xmm1, qword[rf_LCPI10_0]
        ucomisd xmm1, xmm0
        jbe rf_LBB10_7
        cmp dword[r15 + r13], -1
        jne rf_LBB10_5
        cmp dword[r15 + r13 + 4], -1
        je rf_LBB10_6
rf_LBB10_5:
        lea rdi, [r15 + r13]
        mov esi, dword[r15 + r13 + 8]
        xor edx, edx
        call _ZN8cExplode4DrawEii
rf_LBB10_6:
        mov rax, qword[r15 + r12]
        mov dword[r15 + r13 + 8], 1
        mov qword[r15 + r13], rax
        mov rdi, r14
        xor esi, esi
        call _ZN6cCross7DisableEi
        mov rdi, rbx
        xor esi, esi
        call _ZN7cRocket7DisableEi
        jmp rf_LBB10_11
        align 16, 0x90
rf_LBB10_7:
        mov rdi, r14
        mov esi, 16711680
        call _ZN6cCross4DrawEi
        mov eax, dword[rbx]
        mov ecx, eax
        movsd xmm0, qword[rf_LCPI10_1]
        sub ecx, dword[r14]
        je rf_LBB10_10
        mov eax, dword[rbx + 4]
        sub eax, dword[r15 + r12 + 4]
        xorps xmm0, xmm0
        cvtsi2sd xmm0, eax
        xorps xmm1, xmm1
        cvtsi2sd xmm1, ecx
        divsd xmm0, xmm1
        call atan
        mov eax, dword[rbx]
        cmp eax, dword[r15 + r12]
        jns rf_LBB10_10
        addsd xmm0, qword[rf_LCPI10_2]
        jmp rf_LBB10_10
rf_LBB10_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZN6cCross7DisableEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov ecx, dword[rdi + 8]
        mov eax, dword[rdi]
        mov edx, dword[rdi + 4]
        mov r8d, eax
        sub r8d, ecx
        add ecx, eax
        xor eax, eax
        mov r9d, ecx
        sub r9d, r8d
        setg al
        lea r10d, [2*rax - 1]
        imul r9d, r10d
        lea rax, [frame]
        xor r11d, r11d
        mov ebx, edx
        mov r14d, r9d
        jmp rf_LBB11_1
        align 16, 0x90
rf_LBB11_6:
        mov r15d, r14d
        add r15d, r14d
        mov r12d, r10d
        cmovs r12d, r11d
        add r8d, r12d
        xor r12d, r12d
        cmp r15d, r9d
        setle r12b
        mov r15d, 0
        cmovle r15d, r9d
        sub ebx, r12d
        add r14d, r15d
rf_LBB11_1:
        cmp ebx, 479
        ja rf_LBB11_4
        cmp r8d, 639
        ja rf_LBB11_4
        lea r15d, [rbx + 4*rbx]
        shl r15d, 7
        add r15d, r8d
        mov dword[rax + 4*r15], esi
rf_LBB11_4:
        cmp ebx, edx
        jne rf_LBB11_6
        cmp r8d, ecx
        jne rf_LBB11_6
        mov ecx, dword[rdi]
        mov r9d, dword[rdi + 4]
        mov edx, dword[rdi + 8]
        mov r8d, r9d
        sub r8d, edx
        add edx, r9d
        xor r10d, r10d
        mov r9d, r8d
        sub r9d, edx
        setl r10b
        lea r10d, [2*r10 - 1]
        imul r9d, r10d
        xor r11d, r11d
        mov r14d, r9d
        mov ebx, ecx
        jmp rf_LBB11_8
        align 16, 0x90
rf_LBB11_13:
        lea r15d, [r14 + r14]
        xor r12d, r12d
        cmp r15d, r9d
        setge r12b
        mov r13d, 0
        cmovge r13d, r9d
        add r13d, r14d
        sub ebx, r12d
        test r15d, r15d
        mov r14d, r10d
        cmovg r14d, r11d
        add r8d, r14d
        mov r14d, r13d
rf_LBB11_8:
        cmp r8d, 479
        ja rf_LBB11_11
        cmp ebx, 639
        ja rf_LBB11_11
        lea r15d, [r8 + 4*r8]
        shl r15d, 7
        add r15d, ebx
        mov dword[rax + 4*r15], esi
rf_LBB11_11:
        cmp r8d, edx
        jne rf_LBB11_13
        cmp ebx, ecx
        jne rf_LBB11_13
        mov qword[rdi], -1
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZN7cRocket7DisableEi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, esi
        mov rbx, rdi
        mov ecx, dword[rdi + 104]
        mov edx, dword[rdi + 108]
        cmp ecx, 640
        setb sil
        cmp edx, 480
        setb dil
        test sil, dil
        je rf_LBB12_2
        lea edx, [rdx + 4*rdx]
        shl edx, 7
        add edx, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rdx], eax
rf_LBB12_2:
        mov qword[rbx + 104], 0
        mov ecx, dword[rbx + 112]
        mov edx, dword[rbx + 116]
        cmp ecx, 640
        setae sil
        cmp edx, 480
        setae dil
        or dil, sil
        jne rf_LBB12_4
        lea edx, [rdx + 4*rdx]
        shl edx, 7
        add edx, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rdx], eax
rf_LBB12_4:
        mov qword[rbx + 112], 0
        mov ecx, dword[rbx + 120]
        mov edx, dword[rbx + 124]
        cmp ecx, 640
        setae sil
        cmp edx, 480
        setae dil
        or dil, sil
        jne rf_LBB12_6
        lea edx, [rdx + 4*rdx]
        shl edx, 7
        add edx, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rdx], eax
rf_LBB12_6:
        mov qword[rbx + 120], 0
        mov ecx, dword[rbx + 128]
        mov edx, dword[rbx + 132]
        cmp ecx, 640
        setae sil
        cmp edx, 480
        setae dil
        or dil, sil
        jne rf_LBB12_8
        lea edx, [rdx + 4*rdx]
        shl edx, 7
        add edx, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rdx], eax
rf_LBB12_8:
        mov qword[rbx + 128], 0
        mov edi, dword[rbx + 8]
        mov esi, dword[rbx + 12]
        mov edx, dword[rbx + 16]
        mov ecx, dword[rbx + 20]
        mov r8d, dword[rbx + 24]
        mov r9d, dword[rbx + 28]
        mov r10d, dword[rbx + 32]
        mov r11d, dword[rbx + 36]
        sub rsp, 8
        push rax
        push r11
        push r10
        call _Z5draw4iiiiiiiii
        add rsp, 32
        mov eax, dword[rbx + 128]
        mov ecx, dword[rbx + 132]
        mov edx, eax
        and edx, ecx
        cmp edx, -1
        je rf_LBB12_11
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB12_11
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 0
rf_LBB12_11:
        mov qword[rbx], -1
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_ZN6cCross4DrawEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov ecx, dword[rdi + 8]
        mov eax, dword[rdi]
        mov edx, dword[rdi + 4]
        mov r8d, eax
        sub r8d, ecx
        add ecx, eax
        xor eax, eax
        mov r9d, ecx
        sub r9d, r8d
        setg al
        lea r10d, [2*rax - 1]
        imul r9d, r10d
        lea rax, [frame]
        xor r11d, r11d
        mov ebx, edx
        mov r14d, r9d
        jmp rf_LBB13_1
        align 16, 0x90
rf_LBB13_6:
        mov r15d, r14d
        add r15d, r14d
        mov r12d, r10d
        cmovs r12d, r11d
        add r8d, r12d
        xor r12d, r12d
        cmp r15d, r9d
        setle r12b
        mov r15d, 0
        cmovle r15d, r9d
        sub ebx, r12d
        add r14d, r15d
rf_LBB13_1:
        cmp ebx, 479
        ja rf_LBB13_4
        cmp r8d, 639
        ja rf_LBB13_4
        lea r15d, [rbx + 4*rbx]
        shl r15d, 7
        add r15d, r8d
        mov dword[rax + 4*r15], esi
rf_LBB13_4:
        cmp ebx, edx
        jne rf_LBB13_6
        cmp r8d, ecx
        jne rf_LBB13_6
        mov ecx, dword[rdi]
        mov r9d, dword[rdi + 4]
        mov edx, dword[rdi + 8]
        mov r8d, r9d
        sub r8d, edx
        add edx, r9d
        xor r10d, r10d
        mov r9d, r8d
        sub r9d, edx
        setl r10b
        lea r10d, [2*r10 - 1]
        imul r9d, r10d
        xor r11d, r11d
        mov r14d, r9d
        mov ebx, ecx
        jmp rf_LBB13_8
        align 16, 0x90
rf_LBB13_13:
        lea r15d, [r14 + r14]
        xor r12d, r12d
        cmp r15d, r9d
        setge r12b
        mov r13d, 0
        cmovge r13d, r9d
        add r13d, r14d
        sub ebx, r12d
        test r15d, r15d
        mov r14d, r10d
        cmovg r14d, r11d
        add r8d, r14d
        mov r14d, r13d
rf_LBB13_8:
        cmp r8d, 479
        ja rf_LBB13_11
        cmp ebx, 639
        ja rf_LBB13_11
        lea r15d, [r8 + 4*r8]
        shl r15d, 7
        add r15d, ebx
        mov dword[rax + 4*r15], esi
rf_LBB13_11:
        cmp r8d, edx
        jne rf_LBB13_13
        cmp ebx, ecx
        jne rf_LBB13_13
        mov ecx, dword[rdi]
        mov edx, dword[rdi + 4]
        cmp ecx, 640
        setae sil
        cmp edx, 480
        setae dil
        or dil, sil
        jne rf_LBB13_16
        lea edx, [rdx + 4*rdx]
        shl edx, 7
        add edx, ecx
        mov dword[rax + 4*rdx], 0
rf_LBB13_16:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
rf_LCPI14_0:
        dq 0xbff921fb54442d18
        align 16, 0x90
_ZN7cRocket9DrawAngleEiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov r14d, ecx
        mov r12d, edx
        mov r15d, esi
        mov rbx, rdi
        mov edi, dword[rdi + 8]
        mov esi, dword[rbx + 12]
        mov edx, dword[rbx + 16]
        mov ecx, dword[rbx + 20]
        mov r8d, dword[rbx + 24]
        mov r9d, dword[rbx + 28]
        mov eax, dword[rbx + 32]
        mov r10d, dword[rbx + 36]
        sub rsp, 8
        push 0
        push r10
        push rax
        call _Z5draw4iiiiiiiii
        add rsp, 32
        mov eax, dword[rbx + 128]
        mov ecx, dword[rbx + 132]
        mov edx, eax
        and edx, ecx
        cmp edx, -1
        je rf_LBB14_3
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB14_3
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 0
rf_LBB14_3:
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 4]
        mov edx, eax
        xor edx, r15d
        mov esi, ecx
        xor esi, r12d
        or esi, edx
        jne rf_LBB14_5
        mov eax, dword[rbx + 36]
        jmp rf_LBB14_6
rf_LBB14_5:
        sub ecx, r12d
        movsxd rcx, ecx
        imul rcx, rcx
        sub eax, r15d
        cdqe
        cvtsi2sd xmm0, eax
        movsd qword[rbp - 56], xmm0
        imul rax, rax
        add rax, rcx
        xorps xmm0, xmm0
        cvtsi2sd xmm0, rax
        call sqrt
        movsd xmm1, qword[rbp - 56]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movapd xmm1, xmm0
        addsd xmm1, qword[rf_LCPI14_0]
        movsd qword[rbp - 56], xmm1
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbx + 40]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbx + 72]
        addsd xmm0, xmm1
        call cos
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[rbx + 8], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbx + 40]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbx + 72]
        addsd xmm0, qword[rbp - 56]
        call sin
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[rbx + 12], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbx + 48]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbx + 80]
        addsd xmm0, qword[rbp - 56]
        call cos
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[rbx + 16], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbx + 48]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbx + 80]
        addsd xmm0, qword[rbp - 56]
        call sin
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[rbx + 20], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbx + 56]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbx + 88]
        addsd xmm0, qword[rbp - 56]
        call cos
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[rbx + 24], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbx + 56]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbx + 88]
        addsd xmm0, qword[rbp - 56]
        call sin
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[rbx + 28], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbx + 64]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbx + 96]
        addsd xmm0, qword[rbp - 56]
        call cos
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[rbx + 32], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[rbx + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbx + 64]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[rbx + 96]
        call sin
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[rbx + 36], eax
rf_LBB14_6:
        mov edi, dword[rbx + 8]
        mov esi, dword[rbx + 12]
        mov edx, dword[rbx + 16]
        mov ecx, dword[rbx + 20]
        mov r8d, dword[rbx + 24]
        mov r9d, dword[rbx + 28]
        mov r10d, dword[rbx + 32]
        sub rsp, 8
        push r14
        push rax
        push r10
        call _Z5draw4iiiiiiiii
        add rsp, 32
        mov eax, dword[rbx + 124]
        mov dword[rbx + 132], eax
        mov eax, dword[rbx + 112]
        mov rcx, qword[rbx + 116]
        mov dword[rbx + 120], eax
        mov qword[rbx + 124], rcx
        mov ecx, dword[rbx + 104]
        mov dword[rbx + 112], ecx
        mov edx, dword[rbx + 108]
        mov dword[rbx + 116], edx
        mov rsi, qword[rbx]
        mov qword[rbx + 104], rsi
        cmp ecx, -1
        je rf_LBB14_9
        cmp ecx, 640
        setae sil
        cmp edx, 480
        setae dil
        or dil, sil
        jne rf_LBB14_9
        lea eax, [rdx + 4*rdx]
        shl eax, 7
        add eax, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], 12632256
        mov eax, dword[rbx + 120]
rf_LBB14_9:
        cmp eax, -1
        je rf_LBB14_12
        mov ecx, dword[rbx + 124]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB14_12
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 12632256
rf_LBB14_12:
        mov eax, dword[rbx + 128]
        cmp eax, -1
        je rf_LBB14_15
        mov ecx, dword[rbx + 132]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB14_15
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 12632256
rf_LBB14_15:
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z12DrawExplodesv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r15d, r15d
        lea r12, [_ZL8explodes]
        jmp rf_LBB15_1
        align 16, 0x90
rf_LBB15_17:
        inc r15
        cmp r15, 11
        je rf_LBB15_18
rf_LBB15_1:
        lea rax, [r15 + 2*r15]
        cmp dword[r12 + 4*rax], -1
        jne rf_LBB15_3
        cmp dword[r12 + 4*rax + 4], -1
        je rf_LBB15_17
rf_LBB15_3:
        lea rbx, [r12 + 4*rax]
        mov r14d, dword[rbx + 8]
        mov rdi, rbx
        mov esi, r14d
        xor edx, edx
        call _ZN8cExplode4DrawEii
        cmp r14d, 12
        jl rf_LBB15_5
        mov qword[rbx], -1
        jmp rf_LBB15_6
        align 16, 0x90
rf_LBB15_5:
        mov esi, dword[rbx + 8]
        inc esi
        mov dword[rbx + 8], esi
        mov rdi, rbx
        mov edx, 16776960
        call _ZN8cExplode4DrawEii
rf_LBB15_6:
        lea r14, [_ZL5bombs]
        xor r13d, r13d
        jmp rf_LBB15_7
rf_LBB15_14:
        lea rdi, [r12 + r13]
        add rdi, 72
        mov esi, dword[r13 + r12 + 80]
        xor edx, edx
        call _ZN8cExplode4DrawEii
        mov eax, dword[r14]
        mov ecx, dword[r14 + 4]
rf_LBB15_15:
        mov dword[r13 + r12 + 80], 1
        mov dword[r13 + r12 + 72], eax
        mov dword[r13 + r12 + 76], ecx
        mov rdi, r14
        xor esi, esi
        call _ZN5cBomb7DisableEi
        align 16, 0x90
rf_LBB15_16:
        add r13, 12
        add r14, 136
        cmp r13, 60
        je rf_LBB15_17
rf_LBB15_7:
        mov eax, dword[r14]
        mov ecx, dword[r14 + 4]
        mov edx, eax
        and edx, ecx
        cmp edx, -1
        je rf_LBB15_16
        mov edi, dword[rbx]
        mov edx, dword[rbx + 8]
        mov esi, edx
        not esi
        lea r8d, [rdi + rsi]
        cmp eax, r8d
        jle rf_LBB15_16
        add edi, edx
        inc edi
        cmp eax, edi
        jge rf_LBB15_16
        lea edi, [rcx + 5]
        mov r8d, dword[rbx + 4]
        add esi, r8d
        cmp edi, esi
        jle rf_LBB15_16
        inc edx
        add edx, r8d
        cmp edi, edx
        jge rf_LBB15_16
        add dword[score], 7
        cmp dword[r13 + r12 + 72], -1
        jne rf_LBB15_14
        cmp dword[r13 + r12 + 76], -1
        je rf_LBB15_15
        jmp rf_LBB15_14
rf_LBB15_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZL19kos_WriteTextWithBgiiijiPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r15d, esi
        mov r14d, edi
        call glyphs
        mov qword[rbp - 48], rax
        movzx edi, byte[rbx]
        test dil, dil
        je rf_LBB16_17
        lea ecx, [r15 + 4*r15]
        shl ecx, 7
        add ecx, r14d
        xor edx, edx
        lea rsi, [frame]
        jmp rf_LBB16_2
        align 16, 0x90
rf_LBB16_16:
        add r14d, 6
        mov rbx, rax
        movzx edi, byte[rax + 1]
        inc rbx
        add rcx, 6
        test dil, dil
        je rf_LBB16_17
rf_LBB16_2:
        mov rax, rbx
        movzx edi, dil
        lea rdi, [rdi + 8*rdi]
        add rdi, qword[rbp - 48]
        lea r8d, [r14 + 1]
        lea r9d, [r14 + 2]
        lea r10d, [r14 + 3]
        lea r11d, [r14 + 4]
        lea r15d, [r14 + 5]
        mov r12, -5760
        jmp rf_LBB16_3
        align 16, 0x90
rf_LBB16_15:
        inc rdi
        add r12, 640
        je rf_LBB16_16
rf_LBB16_3:
        cmp r14d, 640
        jb rf_LBB16_4
        cmp r8d, 639
        jbe rf_LBB16_6
rf_LBB16_7:
        cmp r9d, 639
        jbe rf_LBB16_8
rf_LBB16_9:
        cmp r10d, 639
        jbe rf_LBB16_10
rf_LBB16_11:
        cmp r11d, 639
        jbe rf_LBB16_12
rf_LBB16_13:
        cmp r15d, 639
        ja rf_LBB16_15
        jmp rf_LBB16_14
        align 16, 0x90
rf_LBB16_4:
        lea r13, [rcx + r12]
        add r13, 5760
        test byte[rdi], 1
        mov ebx, 16777215
        cmove ebx, edx
        mov r13d, r13d
        mov dword[rsi + 4*r13], ebx
        cmp r8d, 639
        ja rf_LBB16_7
rf_LBB16_6:
        test byte[rdi], 2
        mov ebx, 16777215
        cmove ebx, edx
        lea r13d, [rcx + r12]
        add r13d, 5761
        mov dword[rsi + 4*r13], ebx
        cmp r9d, 639
        ja rf_LBB16_9
rf_LBB16_8:
        test byte[rdi], 4
        mov ebx, 16777215
        cmove ebx, edx
        lea r13d, [rcx + r12]
        add r13d, 5762
        mov dword[rsi + 4*r13], ebx
        cmp r10d, 639
        ja rf_LBB16_11
rf_LBB16_10:
        test byte[rdi], 8
        mov ebx, 16777215
        cmove ebx, edx
        lea r13d, [rcx + r12]
        add r13d, 5763
        mov dword[rsi + 4*r13], ebx
        cmp r11d, 639
        ja rf_LBB16_13
rf_LBB16_12:
        test byte[rdi], 16
        mov ebx, 16777215
        cmove ebx, edx
        lea r13d, [rcx + r12]
        add r13d, 5764
        mov dword[rsi + 4*r13], ebx
        cmp r15d, 639
        ja rf_LBB16_15
rf_LBB16_14:
        test byte[rdi], 32
        mov ebx, 16777215
        cmove ebx, edx
        lea r13d, [rcx + r12]
        add r13d, 5765
        mov dword[rsi + 4*r13], ebx
        jmp rf_LBB16_15
rf_LBB16_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZL27kos_DisplayNumberToWindowBgjiiijiib:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, ecx
        mov ebx, edx
        mov byte[rbp - 44], 0
        mov dword[rbp - 48], 0
        mov eax, esi
        mov ecx, edi
        mov edx, 3435973837
        imul rdx, rcx
        shr rdx, 35
        lea esi, [rdx + rdx]
        lea esi, [rsi + 4*rsi]
        sub edi, esi
        or dil, 48
        mov rsi, rax
        mov byte[rbp + rax - 49], dil
        dec rsi
        je rf_LBB17_4
        mov esi, edx
        imul rsi, rsi, 429496730
        shr rsi, 32
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        or dl, 48
        mov rsi, rax
        mov byte[rbp + rax - 50], dl
        add rsi, -2
        je rf_LBB17_4
        imul rdx, rcx, 1374389535
        shr rdx, 37
        imul rsi, rdx, 429496730
        shr rsi, 32
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        or dl, 48
        mov rsi, rax
        mov byte[rbp + rax - 51], dl
        add rsi, -3
        je rf_LBB17_4
        imul rcx, rcx, 274877907
        shr rcx, 38
        imul rdx, rcx, 429496730
        shr rdx, 32
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        or cl, 48
        lea rdx, [rbp - 48]
        mov byte[rax + rdx - 4], cl
rf_LBB17_4:
        call glyphs
        mov qword[rbp - 56], rax
        movzx r8d, byte[rbp - 48]
        test r8b, r8b
        je rf_LBB17_21
        lea ecx, [r14 + 4*r14]
        shl ecx, 7
        add ecx, ebx
        lea rax, [rbp - 48]
        xor esi, esi
        lea rdi, [frame]
        jmp rf_LBB17_6
        align 16, 0x90
rf_LBB17_20:
        add ebx, 6
        movzx r8d, byte[rax + 1]
        inc rax
        add rcx, 6
        test r8b, r8b
        je rf_LBB17_21
rf_LBB17_6:
        movzx r8d, r8b
        lea r8, [r8 + 8*r8]
        add r8, qword[rbp - 56]
        lea r9d, [rbx + 1]
        lea r10d, [rbx + 2]
        lea r11d, [rbx + 3]
        lea r14d, [rbx + 4]
        lea r15d, [rbx + 5]
        mov r12, -5760
        jmp rf_LBB17_7
        align 16, 0x90
rf_LBB17_19:
        inc r8
        add r12, 640
        je rf_LBB17_20
rf_LBB17_7:
        cmp ebx, 640
        jb rf_LBB17_8
        cmp r9d, 639
        jbe rf_LBB17_10
rf_LBB17_11:
        cmp r10d, 639
        jbe rf_LBB17_12
rf_LBB17_13:
        cmp r11d, 639
        jbe rf_LBB17_14
rf_LBB17_15:
        cmp r14d, 639
        jbe rf_LBB17_16
rf_LBB17_17:
        cmp r15d, 639
        ja rf_LBB17_19
        jmp rf_LBB17_18
        align 16, 0x90
rf_LBB17_8:
        lea r13, [rcx + r12]
        add r13, 5760
        test byte[r8], 1
        mov edx, 16777215
        cmove edx, esi
        mov r13d, r13d
        mov dword[rdi + 4*r13], edx
        cmp r9d, 639
        ja rf_LBB17_11
rf_LBB17_10:
        test byte[r8], 2
        mov edx, 16777215
        cmove edx, esi
        lea r13d, [rcx + r12]
        add r13d, 5761
        mov dword[rdi + 4*r13], edx
        cmp r10d, 639
        ja rf_LBB17_13
rf_LBB17_12:
        test byte[r8], 4
        mov edx, 16777215
        cmove edx, esi
        lea r13d, [rcx + r12]
        add r13d, 5762
        mov dword[rdi + 4*r13], edx
        cmp r11d, 639
        ja rf_LBB17_15
rf_LBB17_14:
        test byte[r8], 8
        mov edx, 16777215
        cmove edx, esi
        lea r13d, [rcx + r12]
        add r13d, 5763
        mov dword[rdi + 4*r13], edx
        cmp r14d, 639
        ja rf_LBB17_17
rf_LBB17_16:
        test byte[r8], 16
        mov edx, 16777215
        cmove edx, esi
        lea r13d, [rcx + r12]
        add r13d, 5764
        mov dword[rdi + 4*r13], edx
        cmp r15d, 639
        ja rf_LBB17_19
rf_LBB17_18:
        test byte[r8], 32
        mov edx, 16777215
        cmove edx, esi
        lea r13d, [rcx + r12]
        add r13d, 5765
        mov dword[rdi + 4*r13], edx
        jmp rf_LBB17_19
rf_LBB17_21:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
rf_LCPI18_0:
        dq 0x3ff921fb54442d18
rf_LCPI18_1:
        dq 0x400921fb54442d18
rf_LCPI18_2:
        dq 0x402e000000000000
        align 16, 0x90
_Z10OnLMBClickv:
        mov ecx, dword[ms+4]
        mov edx, dword[_ZL6cannon+4]
        lea eax, [rdx - 10]
        cmp ecx, eax
        jge rf_LBB18_31
        mov eax, dword[ms]
        mov r8d, dword[_ZL7crosses]
        mov edi, dword[_ZL7crosses+4]
        mov r9d, r8d
        and r9d, edi
        xor esi, esi
        cmp r9d, -1
        je rf_LBB18_4
        lea esi, [r8 - 10]
        cmp eax, esi
        setle r9b
        add r8d, 10
        cmp eax, r8d
        setge r8b
        mov esi, -1
        or r8b, r9b
        jne rf_LBB18_4
        lea r8d, [rdi - 10]
        cmp ecx, r8d
        setg r8b
        add edi, 10
        cmp ecx, edi
        setl dil
        test r8b, dil
        jne rf_LBB18_31
rf_LBB18_4:
        mov r9d, dword[_ZL7crosses+12]
        mov r8d, dword[_ZL7crosses+16]
        mov r10d, r9d
        and r10d, r8d
        mov edi, 1
        cmp r10d, -1
        je rf_LBB18_8
        lea edi, [r9 - 10]
        cmp eax, edi
        setle dil
        add r9d, 10
        cmp eax, r9d
        setge r9b
        or r9b, dil
        jne rf_LBB18_6
        lea edi, [r8 - 10]
        cmp ecx, edi
        setg r9b
        add r8d, 10
        cmp ecx, r8d
        setl r8b
        mov edi, esi
        test r9b, r8b
        je rf_LBB18_8
rf_LBB18_31:
        ret
rf_LBB18_6:
        mov edi, esi
rf_LBB18_8:
        mov r9d, dword[_ZL7crosses+24]
        mov r8d, dword[_ZL7crosses+28]
        mov r10d, r9d
        and r10d, r8d
        mov esi, 2
        cmp r10d, -1
        je rf_LBB18_12
        lea esi, [r9 - 10]
        cmp eax, esi
        setle sil
        add r9d, 10
        cmp eax, r9d
        setge r9b
        or r9b, sil
        jne rf_LBB18_10
        lea esi, [r8 - 10]
        cmp ecx, esi
        setg r9b
        add r8d, 10
        cmp ecx, r8d
        setl r8b
        mov esi, edi
        test r9b, r8b
        jne rf_LBB18_31
        jmp rf_LBB18_12
rf_LBB18_10:
        mov esi, edi
rf_LBB18_12:
        mov r9d, dword[_ZL7crosses+36]
        mov r8d, dword[_ZL7crosses+40]
        mov r10d, r9d
        and r10d, r8d
        mov edi, 3
        cmp r10d, -1
        je rf_LBB18_16
        lea edi, [r9 - 10]
        cmp eax, edi
        setle dil
        add r9d, 10
        cmp eax, r9d
        setge r9b
        or r9b, dil
        jne rf_LBB18_14
        lea edi, [r8 - 10]
        cmp ecx, edi
        setg r9b
        add r8d, 10
        cmp ecx, r8d
        setl r8b
        mov edi, esi
        test r9b, r8b
        jne rf_LBB18_31
        jmp rf_LBB18_16
rf_LBB18_14:
        mov edi, esi
rf_LBB18_16:
        mov r9d, dword[_ZL7crosses+48]
        mov r8d, dword[_ZL7crosses+52]
        mov r10d, r9d
        and r10d, r8d
        mov esi, 4
        cmp r10d, -1
        je rf_LBB18_20
        lea esi, [r9 - 10]
        cmp eax, esi
        setle sil
        add r9d, 10
        cmp eax, r9d
        setge r9b
        or r9b, sil
        jne rf_LBB18_18
        lea esi, [r8 - 10]
        cmp ecx, esi
        setg r9b
        add r8d, 10
        cmp ecx, r8d
        setl r8b
        mov esi, edi
        test r9b, r8b
        jne rf_LBB18_31
        jmp rf_LBB18_20
rf_LBB18_18:
        mov esi, edi
rf_LBB18_20:
        mov r9d, dword[_ZL7crosses+60]
        mov edi, dword[_ZL7crosses+64]
        mov r10d, r9d
        and r10d, edi
        mov r8d, 5
        cmp r10d, -1
        je rf_LBB18_24
        lea r8d, [r9 - 10]
        cmp eax, r8d
        setle r8b
        add r9d, 10
        cmp eax, r9d
        setge r9b
        or r9b, r8b
        jne rf_LBB18_23
        lea r8d, [rdi - 10]
        cmp ecx, r8d
        setg r8b
        add edi, 10
        cmp ecx, edi
        setl dil
        test r8b, dil
        jne rf_LBB18_31
rf_LBB18_23:
        mov r8d, esi
        test esi, esi
        js rf_LBB18_31
rf_LBB18_24:
        mov esi, dword[score]
        test esi, esi
        jle rf_LBB18_26
        dec esi
        mov dword[score], esi
rf_LBB18_26:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov ebx, r8d
        lea rsi, [rbx + 2*rbx]
        lea rdi, [_ZL7crosses]
        mov dword[rdi + 4*rsi], eax
        mov dword[rdi + 4*rsi + 4], ecx
        mov dword[rdi + 4*rsi + 8], 2
        mov esi, dword[_ZL6cannon]
        sub esi, eax
        jne rf_LBB18_28
        movsd xmm0, qword[rf_LCPI18_0]
        jmp rf_LBB18_30
rf_LBB18_28:
        sub edx, ecx
        cvtsi2sd xmm0, edx
        cvtsi2sd xmm1, esi
        divsd xmm0, xmm1
        call atan
        mov eax, dword[_ZL6cannon]
        cmp eax, dword[ms]
        jns rf_LBB18_30
        addsd xmm0, qword[rf_LCPI18_1]
rf_LBB18_30:
        mov rcx, rbx
        shl rcx, 7
        lea rcx, [rcx + 8*rbx]
        lea rbx, [_ZL7rockets]
        add rbx, rcx
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        movsd qword[rbp - 40], xmm1
        movsd qword[rbp - 48], xmm0
        call cos
        mulsd xmm0, qword[rf_LCPI18_2]
        movsd xmm1, qword[rbp - 40]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call round_int
        lea r14d, [rax - 2]
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[_ZL6cannon+4]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbp - 48]
        call sin
        mulsd xmm0, qword[rf_LCPI18_2]
        movsd xmm1, qword[rbp - 40]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call round_int
        lea r15d, [rax - 5]
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[_ZL6cannon]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbp - 48]
        call cos
        mulsd xmm0, qword[rf_LCPI18_2]
        movsd xmm1, qword[rbp - 40]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call round_int
        mov r12d, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[_ZL6cannon+4]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbp - 48]
        call sin
        mulsd xmm0, qword[rf_LCPI18_2]
        movsd xmm1, qword[rbp - 40]
        subsd xmm1, xmm0
        movapd xmm0, xmm1
        call round_int
        mov dword[rsp], eax
        mov rdi, rbx
        mov esi, r14d
        mov edx, r15d
        mov ecx, 3
        mov r8d, 6
        mov r9d, r12d
        call _ZN7cRocket6EnableEiiiiii
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z4Menuv:
        push rbp
        mov rbp, rsp
        lea rdi, [_ZL6cannon]
        mov esi, 315
        mov edx, 460
        mov ecx, 16777215
        pop rbp
        jmp _ZN4cGun9DrawAngleEiii
        align 16, 0x90
_Z7NewGamev:
        push rbp
        mov rbp, rsp
        lea rdi, [_ZL6cannon]
        mov esi, 315
        mov edx, 460
        mov ecx, 16777215
        pop rbp
        jmp _ZN4cGun9DrawAngleEiii
        align 8
rf_LCPI21_0:
        dq 0xbff921fb54442d18
        align 16, 0x90
_ZN4cGun9DrawAngleEiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov ebx, ecx
        mov r12d, edx
        mov r15d, esi
        mov r14, rdi
        cmp dword[rdi + 136], esi
        jne rf_LBB21_2
        cmp dword[r14 + 140], r12d
        jne rf_LBB21_2
        add rsp, 32
        jmp rf_LBB21_10
rf_LBB21_2:
        mov dword[r14 + 136], r15d
        mov dword[r14 + 140], r12d
        mov edi, dword[r14 + 8]
        mov esi, dword[r14 + 12]
        mov edx, dword[r14 + 16]
        mov ecx, dword[r14 + 20]
        mov r8d, dword[r14 + 24]
        mov r9d, dword[r14 + 28]
        mov eax, dword[r14 + 32]
        mov r10d, dword[r14 + 36]
        sub rsp, 8
        push 0
        push r10
        push rax
        call _Z5draw4iiiiiiiii
        add rsp, 32
        mov eax, dword[r14 + 128]
        mov ecx, dword[r14 + 132]
        mov edx, eax
        and edx, ecx
        cmp edx, -1
        je rf_LBB21_5
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB21_5
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 0
rf_LBB21_5:
        mov ecx, dword[r14 + 4]
        mov eax, ecx
        sub eax, r12d
        jl rf_LBB21_8
        mov edx, dword[r14]
        mov esi, edx
        xor esi, r15d
        xor ecx, r12d
        or ecx, esi
        je rf_LBB21_8
        sub edx, r15d
        movsxd rcx, edx
        cvtsi2sd xmm0, ecx
        movsd qword[rbp - 56], xmm0
        imul rcx, rcx
        cdqe
        imul rax, rax
        add rax, rcx
        xorps xmm0, xmm0
        cvtsi2sd xmm0, rax
        call sqrt
        movsd xmm1, qword[rbp - 56]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movapd xmm1, xmm0
        addsd xmm1, qword[rf_LCPI21_0]
        movsd qword[rbp - 56], xmm1
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[r14]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[r14 + 40]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[r14 + 72]
        addsd xmm0, xmm1
        call cos
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[r14 + 8], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[r14 + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[r14 + 40]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[r14 + 72]
        addsd xmm0, qword[rbp - 56]
        call sin
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[r14 + 12], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[r14]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[r14 + 48]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[r14 + 80]
        addsd xmm0, qword[rbp - 56]
        call cos
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[r14 + 16], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[r14 + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[r14 + 48]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[r14 + 80]
        addsd xmm0, qword[rbp - 56]
        call sin
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[r14 + 20], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[r14]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[r14 + 56]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[r14 + 88]
        addsd xmm0, qword[rbp - 56]
        call cos
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[r14 + 24], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[r14 + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[r14 + 56]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[r14 + 88]
        addsd xmm0, qword[rbp - 56]
        call sin
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[r14 + 28], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[r14]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[r14 + 64]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[r14 + 96]
        addsd xmm0, qword[rbp - 56]
        call cos
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[r14 + 32], eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, dword[r14 + 4]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[r14 + 64]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[r14 + 96]
        call sin
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[rbp - 48]
        call round_int
        mov dword[r14 + 36], eax
rf_LBB21_8:
        mov edi, dword[r14 + 8]
        mov esi, dword[r14 + 12]
        mov edx, dword[r14 + 16]
        mov ecx, dword[r14 + 20]
        mov r8d, dword[r14 + 24]
        mov r9d, dword[r14 + 28]
        mov eax, dword[r14 + 32]
        mov r10d, dword[r14 + 36]
        sub rsp, 8
        push rbx
        push r10
        push rax
        call _Z5draw4iiiiiiiii
        add rsp, 32
        mov edx, dword[r14]
        mov r9d, dword[r14 + 4]
        lea edi, [rdx - 14]
        lea ecx, [r9 + 2]
        add edx, 14
        add r9d, 18
        sub rsp, 8
        mov esi, ecx
        mov r8d, edx
        push rbx
        push r9
        push rdi
        call _Z5draw4iiiiiiiii
        add rsp, 64
rf_LBB21_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z7OnStartv:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        call _Z13SetGameCursorv
        mov dword[rsp], 460
        lea rdi, [_ZL6cannon]
        mov esi, 310
        mov edx, 450
        mov ecx, 10
        mov r8d, 20
        mov r9d, 315
        call _ZN4cGun6EnableEiiiiii
        mov qword[_ZL7crosses], -1
        mov qword[_ZL7rockets], -1
        mov qword[_ZL7crosses+12], -1
        mov qword[_ZL7rockets+136], -1
        mov qword[_ZL7crosses+24], -1
        mov qword[_ZL7rockets+272], -1
        mov qword[_ZL7crosses+36], -1
        mov qword[_ZL7rockets+408], -1
        mov qword[_ZL7crosses+48], -1
        mov qword[_ZL7rockets+544], -1
        mov qword[_ZL7crosses+60], -1
        mov qword[_ZL7rockets+680], -1
        mov qword[_ZL5bombs], -1
        xorps xmm0, xmm0
        movups dqword[_ZL5bombs+8], xmm0
        movups dqword[_ZL5bombs+24], xmm0
        movups dqword[_ZL5bombs+40], xmm0
        movups dqword[_ZL5bombs+56], xmm0
        movups dqword[_ZL5bombs+72], xmm0
        movups dqword[_ZL5bombs+88], xmm0
        movups dqword[_ZL5bombs+104], xmm0
        movups dqword[_ZL5bombs+120], xmm0
        mov qword[_ZL5bombs+136], -1
        movaps dqword[_ZL5bombs+256], xmm0
        movaps dqword[_ZL5bombs+240], xmm0
        movaps dqword[_ZL5bombs+224], xmm0
        movaps dqword[_ZL5bombs+208], xmm0
        movaps dqword[_ZL5bombs+192], xmm0
        movaps dqword[_ZL5bombs+176], xmm0
        movaps dqword[_ZL5bombs+160], xmm0
        movaps dqword[_ZL5bombs+144], xmm0
        mov qword[_ZL5bombs+272], -1
        movups dqword[_ZL5bombs+392], xmm0
        movups dqword[_ZL5bombs+376], xmm0
        movups dqword[_ZL5bombs+360], xmm0
        movups dqword[_ZL5bombs+344], xmm0
        movups dqword[_ZL5bombs+328], xmm0
        movups dqword[_ZL5bombs+312], xmm0
        movups dqword[_ZL5bombs+296], xmm0
        movups dqword[_ZL5bombs+280], xmm0
        mov qword[_ZL5bombs+408], -1
        movaps dqword[_ZL5bombs+528], xmm0
        movaps dqword[_ZL5bombs+512], xmm0
        movaps dqword[_ZL5bombs+496], xmm0
        movaps dqword[_ZL5bombs+480], xmm0
        movaps dqword[_ZL5bombs+464], xmm0
        movaps dqword[_ZL5bombs+448], xmm0
        movaps dqword[_ZL5bombs+432], xmm0
        movaps dqword[_ZL5bombs+416], xmm0
        mov qword[_ZL5bombs+544], -1
        movups dqword[_ZL5bombs+664], xmm0
        movups dqword[_ZL5bombs+648], xmm0
        movups dqword[_ZL5bombs+632], xmm0
        movups dqword[_ZL5bombs+616], xmm0
        movups dqword[_ZL5bombs+600], xmm0
        movups dqword[_ZL5bombs+584], xmm0
        movups dqword[_ZL5bombs+568], xmm0
        movups dqword[_ZL5bombs+552], xmm0
        mov qword[_ZL8explodes], -1
        mov qword[_ZL8explodes+12], -1
        mov qword[_ZL8explodes+24], -1
        mov qword[_ZL8explodes+36], -1
        mov qword[_ZL8explodes+48], -1
        mov qword[_ZL8explodes+60], -1
        mov qword[_ZL8explodes+72], -1
        mov qword[_ZL8explodes+84], -1
        mov qword[_ZL8explodes+96], -1
        mov qword[_ZL8explodes+108], -1
        mov qword[_ZL8explodes+120], -1
        mov dword[health], 100
        mov dword[score], 0
        mov byte[game_over], 0
        call clock_ticks
        cmp eax, 1
        adc eax, 0
        mov dword[_ZL10RandomSeed], eax
        add rsp, 16
        pop rbp
        jmp _Z10DrawWindowv
        align 16, 0x90
_Z13SetGameCursorv:
        mov eax, 28
        lea rcx, [frame]
        xorps xmm0, xmm0
        align 16, 0x90
rf_LBB23_1:
        movaps dqword[rax + rcx - 28], xmm0
        movaps dqword[rax + rcx - 12], xmm0
        add rax, 32
        cmp rax, 1228828
        jne rf_LBB23_1
        push rbp
        mov rbp, rsp
        sub rsp, 496
        mov qword[rbp - 8], -1
        lea rdi, [rbp - 8]
        mov esi, 5
        mov edx, 5
        mov ecx, 65280
        call _ZN7cCursor4DrawEiii
        mov eax, 40
        lea rcx, [frame+40]
        mov edx, -16711936
        align 16, 0x90
rf_LBB23_3:
        cmp dword[rcx - 40], 65280
        mov esi, 0
        cmove esi, edx
        mov dword[rbp + rax - 536], esi
        cmp dword[rcx - 36], 65280
        mov esi, 0
        cmove esi, edx
        cmp dword[rcx - 32], 65280
        mov dword[rbp + rax - 532], esi
        mov esi, 0
        cmove esi, edx
        mov dword[rbp + rax - 528], esi
        cmp dword[rcx - 28], 65280
        mov esi, 0
        cmove esi, edx
        cmp dword[rcx - 24], 65280
        mov dword[rbp + rax - 524], esi
        mov esi, 0
        cmove esi, edx
        mov dword[rbp + rax - 520], esi
        cmp dword[rcx - 20], 65280
        mov esi, 0
        cmove esi, edx
        cmp dword[rcx - 16], 65280
        mov dword[rbp + rax - 516], esi
        mov esi, 0
        cmove esi, edx
        mov dword[rbp + rax - 512], esi
        cmp dword[rcx - 12], 65280
        mov esi, 0
        cmove esi, edx
        cmp dword[rcx - 8], 65280
        mov dword[rbp + rax - 508], esi
        mov esi, 0
        cmove esi, edx
        mov dword[rbp + rax - 504], esi
        cmp dword[rcx - 4], 65280
        mov esi, 0
        cmove esi, edx
        cmp dword[rcx], 65280
        mov dword[rbp + rax - 500], esi
        mov esi, 0
        cmove esi, edx
        mov dword[rbp + rax - 496], esi
        add rax, 44
        add rcx, 2560
        cmp rax, 524
        jne rf_LBB23_3
        lea rdx, [rbp - 496]
        mov rcx, 1407396359110667
        mov edi, 13
        mov esi, 87
        xor r8d, r8d
        call native_call
        add rsp, 496
        pop rbp
        ret
        align 16
rf_LCPI24_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 16, 0x90
_ZN4cGun6EnableEiiiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, r9d
        mov rbx, rdi
        mov r15d, dword[rbp + 16]
        mov qword[rdi + 136], -1
        mov dword[rdi + 8], esi
        mov dword[rdi + 12], edx
        add ecx, esi
        mov dword[rdi + 16], ecx
        mov dword[rdi + 20], edx
        mov dword[rdi + 24], ecx
        add r8d, edx
        mov dword[rdi + 28], r8d
        mov dword[rdi + 32], esi
        mov dword[rdi + 36], r8d
        mov dword[rdi], r9d
        mov dword[rdi + 4], r15d
        sub esi, r9d
        imul esi, esi
        sub edx, r15d
        imul edx, edx
        add edx, esi
        cvtsi2sd xmm0, edx
        call sqrt
        movsd qword[rbx + 40], xmm0
        mov eax, dword[rbx + 8]
        sub eax, r14d
        cvtsi2sd xmm1, eax
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movsd qword[rbx + 72], xmm0
        cmp dword[rbx + 12], r15d
        jge rf_LBB24_2
        xorpd xmm0, dqword[rf_LCPI24_0]
        movlpd qword[rbx + 72], xmm0
rf_LBB24_2:
        mov eax, dword[rbx + 16]
        mov ecx, dword[rbx + 20]
        sub eax, r14d
        imul eax, eax
        sub ecx, r15d
        imul ecx, ecx
        add ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        call sqrt
        movsd qword[rbx + 48], xmm0
        mov eax, dword[rbx + 16]
        sub eax, r14d
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movsd qword[rbx + 80], xmm0
        cmp dword[rbx + 20], r15d
        jge rf_LBB24_4
        xorpd xmm0, dqword[rf_LCPI24_0]
        movlpd qword[rbx + 80], xmm0
rf_LBB24_4:
        mov eax, dword[rbx + 24]
        mov ecx, dword[rbx + 28]
        sub eax, r14d
        imul eax, eax
        sub ecx, r15d
        imul ecx, ecx
        add ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        call sqrt
        movsd qword[rbx + 56], xmm0
        mov eax, dword[rbx + 24]
        sub eax, r14d
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movsd qword[rbx + 88], xmm0
        cmp dword[rbx + 28], r15d
        jge rf_LBB24_6
        xorpd xmm0, dqword[rf_LCPI24_0]
        movlpd qword[rbx + 88], xmm0
rf_LBB24_6:
        mov eax, dword[rbx + 32]
        mov ecx, dword[rbx + 36]
        sub eax, r14d
        imul eax, eax
        sub ecx, r15d
        imul ecx, ecx
        add ecx, eax
        xorps xmm0, xmm0
        cvtsi2sd xmm0, ecx
        call sqrt
        movsd qword[rbx + 64], xmm0
        mov eax, dword[rbx + 32]
        sub eax, r14d
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        call acos
        movsd qword[rbx + 96], xmm0
        cmp dword[rbx + 36], r15d
        jge rf_LBB24_8
        xorpd xmm0, dqword[rf_LCPI24_0]
        movlpd qword[rbx + 96], xmm0
rf_LBB24_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z19RestoreSystemCursorv:
        push rbp
        mov rbp, rsp
        mov edi, 13
        mov esi, 87
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
        align 16, 0x90
_ZN7cCursor4DrawEiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r12d, edx
        mov r15d, esi
        mov r14, rdi
        cmp dword[rdi], esi
        jne rf_LBB26_2
        cmp dword[r14 + 4], r12d
        je rf_LBB26_71
rf_LBB26_2:
        mov rdi, r14
        xor esi, esi
        call _ZN7cCursor6DeleteEi
        mov dword[r14], r15d
        mov dword[r14 + 4], r12d
        cmp r15d, 640
        setae al
        cmp r12d, 480
        setae cl
        or cl, al
        jne rf_LBB26_4
        lea eax, [r12 + 4*r12]
        shl eax, 7
        add eax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_4:
        lea eax, [r15 - 3]
        cmp eax, 640
        setae cl
        cmp r12d, 480
        setae dl
        or dl, cl
        jne rf_LBB26_6
        lea ecx, [r12 + 4*r12]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_6:
        lea eax, [r15 - 4]
        cmp eax, 640
        setae cl
        cmp r12d, 480
        setae dl
        or dl, cl
        jne rf_LBB26_8
        lea ecx, [r12 + 4*r12]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_8:
        lea eax, [r15 - 5]
        cmp eax, 639
        ja rf_LBB26_11
        cmp r12d, 479
        ja rf_LBB26_11
        lea ecx, [r12 + 4*r12]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_11:
        cmp r15d, 639
        ja rf_LBB26_14
        lea eax, [r12 - 3]
        cmp eax, 479
        ja rf_LBB26_14
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_14:
        cmp r15d, 639
        ja rf_LBB26_17
        lea eax, [r12 - 4]
        cmp eax, 479
        ja rf_LBB26_17
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_17:
        cmp r15d, 639
        ja rf_LBB26_20
        lea eax, [r12 - 5]
        cmp eax, 479
        ja rf_LBB26_20
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_20:
        lea ecx, [r15 - 1]
        lea eax, [r12 - 3]
        cmp ecx, 639
        ja rf_LBB26_23
        cmp eax, 479
        ja rf_LBB26_23
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
        lea eax, [r12 - 3]
rf_LBB26_23:
        lea ecx, [r15 - 2]
        cmp ecx, 639
        ja rf_LBB26_26
        cmp eax, 479
        ja rf_LBB26_26
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_26:
        lea eax, [r15 - 3]
        cmp eax, 639
        ja rf_LBB26_29
        lea ecx, [r12 - 2]
        cmp ecx, 479
        ja rf_LBB26_29
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
        lea eax, [r15 - 3]
rf_LBB26_29:
        cmp eax, 639
        ja rf_LBB26_32
        lea ecx, [r12 - 1]
        cmp ecx, 479
        ja rf_LBB26_32
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_32:
        lea eax, [r15 + 1]
        cmp eax, 639
        ja rf_LBB26_35
        lea ecx, [r12 - 3]
        cmp ecx, 479
        ja rf_LBB26_35
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_35:
        lea eax, [r15 + 3]
        cmp eax, 639
        ja rf_LBB26_38
        cmp r12d, 479
        ja rf_LBB26_38
        lea ecx, [r12 + 4*r12]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_38:
        lea eax, [r15 + 4]
        cmp eax, 639
        ja rf_LBB26_41
        cmp r12d, 479
        ja rf_LBB26_41
        lea ecx, [r12 + 4*r12]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_41:
        lea eax, [r15 + 5]
        cmp eax, 639
        ja rf_LBB26_44
        cmp r12d, 479
        ja rf_LBB26_44
        lea ecx, [r12 + 4*r12]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_44:
        cmp r15d, 639
        ja rf_LBB26_47
        lea eax, [r12 + 3]
        cmp eax, 479
        ja rf_LBB26_47
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_47:
        cmp r15d, 639
        ja rf_LBB26_50
        lea eax, [r12 + 4]
        cmp eax, 479
        ja rf_LBB26_50
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_50:
        cmp r15d, 639
        ja rf_LBB26_53
        lea eax, [r12 + 5]
        cmp eax, 479
        ja rf_LBB26_53
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_53:
        lea ecx, [r15 + 1]
        lea eax, [r12 + 3]
        cmp ecx, 639
        ja rf_LBB26_56
        cmp eax, 479
        ja rf_LBB26_56
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
        lea eax, [r12 + 3]
rf_LBB26_56:
        lea ecx, [r15 + 2]
        cmp ecx, 639
        ja rf_LBB26_59
        cmp eax, 479
        ja rf_LBB26_59
        lea eax, [rax + 4*rax]
        shl eax, 7
        add eax, ecx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_59:
        lea eax, [r15 + 3]
        cmp eax, 639
        ja rf_LBB26_62
        lea ecx, [r12 + 2]
        cmp ecx, 479
        ja rf_LBB26_62
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
        lea eax, [r15 + 3]
rf_LBB26_62:
        cmp eax, 639
        ja rf_LBB26_65
        lea ecx, [r12 + 1]
        cmp ecx, 479
        ja rf_LBB26_65
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_65:
        lea eax, [r15 + 1]
        cmp eax, 639
        ja rf_LBB26_68
        lea ecx, [r12 - 3]
        cmp ecx, 479
        ja rf_LBB26_68
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], ebx
        mov r15d, dword[r14]
        mov r12d, dword[r14 + 4]
rf_LBB26_68:
        dec r15d
        cmp r15d, 639
        ja rf_LBB26_71
        add r12d, 3
        cmp r12d, 479
        ja rf_LBB26_71
        lea eax, [r12 + 4*r12]
        shl eax, 7
        add eax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], ebx
rf_LBB26_71:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
rforces_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call _Z7OnStartv
        lea rdi, [_ZL6cannon]
        mov esi, 315
        mov edx, 460
        mov ecx, 16777215
        call _ZN4cGun9DrawAngleEiii
        mov edi, 640
        mov esi, 480
        call present
        call clock_ticks
        mov r13d, eax
        add r13d, 5
        call clock_ticks
        mov edx, r13d
        sub edx, eax
        xor r14d, r14d
        test edx, edx
        cmovle edx, r14d
        cmp byte[game_over], 0
        mov r15d, 1
        mov esi, 67108867
        cmovne rsi, r15
        mov r12, -1
        cmovne rdx, r12
        mov edi, 15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js rf_LBB27_16
        mov rbx, rax
        jmp rf_LBB27_2
        align 16, 0x90
rf_LBB27_14:
        mov edi, 640
        mov esi, 480
        call present
        add ebx, 5
        mov r13d, ebx
rf_LBB27_15:
        call clock_ticks
        mov edx, r13d
        sub edx, eax
        test edx, edx
        cmovle edx, r14d
        cmp byte[game_over], 0
        mov esi, 67108867
        cmovne rsi, r15
        cmovne rdx, r12
        mov edi, 15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test rax, rax
        js rf_LBB27_16
rf_LBB27_2:
        test bl, 1
        je rf_LBB27_6
        call key_event
        shr eax, 8
        cmp al, 60
        je rf_LBB27_5
        movzx eax, al
        cmp eax, 1
        je rf_LBB27_16
rf_LBB27_6:
        cmp byte[game_over], 0
        jne rf_LBB27_15
rf_LBB27_7:
        test ebx, 67108866
        je rf_LBB27_11
        call sample_pointer
        mov rbx, rax
        movzx esi, bx
        mov dword[ms], esi
        mov edx, ebx
        shr edx, 16
        mov dword[ms+4], edx
        cmp esi, 640
        setae al
        cmp ebx, 31457280
        setae cl
        or cl, al
        jne rf_LBB27_11
        lea rdi, [_ZL6cannon]
        mov ecx, 16777215
        call _ZN4cGun9DrawAngleEiii
        bt rbx, 40
        jae rf_LBB27_11
        call _Z10OnLMBClickv
        align 16, 0x90
rf_LBB27_11:
        call clock_ticks
        cmp eax, r13d
        js rf_LBB27_15
        mov ebx, eax
        call _Z9DrawBombsv
        call _Z21DrawRocketsAndCrossesv
        call _Z12DrawExplodesv
        mov edi, 8
        mov esi, 10
        lea rdx, [rf_L_str]
        call _ZL19kos_WriteTextWithBgiiijiPKci
        mov edi, 98
        mov esi, 9
        lea rdx, [rf_L_str_5]
        call _ZL19kos_WriteTextWithBgiiijiPKci
        mov edi, 8
        mov esi, 22
        lea rdx, [rf_L_str_6]
        call _ZL19kos_WriteTextWithBgiiijiPKci
        mov edi, dword[health]
        mov esi, 3
        mov edx, 79
        mov ecx, 10
        call _ZL27kos_DisplayNumberToWindowBgjiiijiib
        mov edi, dword[score]
        mov esi, 4
        mov edx, 49
        mov ecx, 22
        call _ZL27kos_DisplayNumberToWindowBgjiiijiib
        cmp dword[health], 0
        jg rf_LBB27_14
        call _Z8GameOverv
        jmp rf_LBB27_14
        align 16, 0x90
rf_LBB27_5:
        call _Z7OnStartv
        lea rdi, [_ZL6cannon]
        mov esi, 315
        mov edx, 460
        mov ecx, 16777215
        call _ZN4cGun9DrawAngleEiii
        mov edi, 640
        mov esi, 480
        call present
        call clock_ticks
        mov r13d, eax
        add r13d, 5
        cmp byte[game_over], 0
        jne rf_LBB27_15
        jmp rf_LBB27_7
rf_LBB27_16:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZN8cExplode4DrawEii:
        test esi, esi
        js rf_LBB28_29
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov eax, 3
        sub eax, esi
        sub eax, esi
        xor ecx, ecx
        mov r8d, 6
        lea r9, [frame]
        xor r10d, r10d
        jmp rf_LBB28_2
        align 16, 0x90
rf_LBB28_26:
        mov r11d, r10d
        sub r11d, esi
        lea r11d, [4*r11 + 10]
        dec esi
rf_LBB28_27:
        add eax, r11d
        dec ecx
        add r8d, 4
        cmp r10d, esi
        lea r10d, [r10 + 1]
        jge rf_LBB28_28
rf_LBB28_2:
        mov r11d, dword[rdi]
        mov ebx, dword[rdi + 4]
        lea r14d, [r11 + r10]
        lea r15d, [rbx + rsi]
        cmp r14d, 640
        setae r12b
        cmp r15d, 480
        setae r13b
        or r13b, r12b
        jne rf_LBB28_4
        lea ebx, [r15 + 4*r15]
        shl ebx, 7
        add r11d, r10d
        add r11d, ebx
        mov dword[r9 + 4*r11], edx
        mov r11d, dword[rdi]
        mov ebx, dword[rdi + 4]
        lea r14d, [r10 + r11]
rf_LBB28_4:
        mov r15d, ebx
        sub r15d, esi
        cmp r14d, 640
        setae r12b
        cmp r15d, 480
        setae r13b
        or r13b, r12b
        jne rf_LBB28_6
        lea r11d, [r15 + 4*r15]
        shl r11d, 7
        add r11d, r14d
        mov dword[r9 + 4*r11], edx
        mov r11d, dword[rdi]
        mov ebx, dword[rdi + 4]
rf_LBB28_6:
        mov r14d, r11d
        sub r14d, r10d
        lea r15d, [r11 + rcx]
        cmp r15d, 639
        ja rf_LBB28_9
        lea r12d, [rbx + rsi]
        cmp r12d, 479
        ja rf_LBB28_9
        lea r11d, [r12 + 4*r12]
        shl r11d, 7
        add r15d, r11d
        mov dword[r9 + 4*r15], edx
        mov r11d, dword[rdi]
        mov ebx, dword[rdi + 4]
        lea r14d, [rcx + r11]
rf_LBB28_9:
        cmp r14d, 639
        ja rf_LBB28_12
        mov r15d, ebx
        sub r15d, esi
        cmp r15d, 479
        ja rf_LBB28_12
        lea r11d, [r15 + 4*r15]
        shl r11d, 7
        add r11d, r14d
        mov dword[r9 + 4*r11], edx
        mov r11d, dword[rdi]
        mov ebx, dword[rdi + 4]
rf_LBB28_12:
        lea r14d, [r11 + rsi]
        cmp r14d, 639
        ja rf_LBB28_15
        lea r15d, [rbx + r10]
        cmp r15d, 479
        ja rf_LBB28_15
        lea r11d, [r15 + 4*r15]
        shl r11d, 7
        add r11d, r14d
        mov dword[r9 + 4*r11], edx
        mov r11d, dword[rdi]
        mov ebx, dword[rdi + 4]
        lea r14d, [r11 + rsi]
rf_LBB28_15:
        cmp r14d, 639
        ja rf_LBB28_18
        lea r15d, [rbx + rcx]
        cmp r15d, 479
        ja rf_LBB28_18
        lea r11d, [r15 + 4*r15]
        shl r11d, 7
        add r11d, r14d
        mov dword[r9 + 4*r11], edx
        mov r11d, dword[rdi]
        mov ebx, dword[rdi + 4]
rf_LBB28_18:
        sub r11d, esi
        cmp r11d, 639
        ja rf_LBB28_21
        lea r14d, [rbx + r10]
        cmp r14d, 479
        ja rf_LBB28_21
        lea ebx, [r14 + 4*r14]
        shl ebx, 7
        add ebx, r11d
        mov dword[r9 + 4*rbx], edx
        mov r11d, dword[rdi]
        mov ebx, dword[rdi + 4]
        sub r11d, esi
rf_LBB28_21:
        cmp r11d, 639
        ja rf_LBB28_24
        add ebx, ecx
        cmp ebx, 479
        ja rf_LBB28_24
        lea ebx, [rbx + 4*rbx]
        shl ebx, 7
        add ebx, r11d
        mov dword[r9 + 4*rbx], edx
rf_LBB28_24:
        test eax, eax
        jns rf_LBB28_26
        mov r11d, r8d
        jmp rf_LBB28_27
rf_LBB28_28:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
rf_LBB28_29:
        ret
        align 16, 0x90
_ZN5cBomb4DrawEi:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        mov edi, dword[rdi + 8]
        mov esi, dword[rbx + 12]
        mov edx, dword[rbx + 16]
        mov ecx, dword[rbx + 20]
        mov r8d, dword[rbx + 24]
        mov r9d, dword[rbx + 28]
        mov eax, dword[rbx + 32]
        mov r10d, dword[rbx + 36]
        sub rsp, 8
        push r14
        push r10
        push rax
        call _Z5draw4iiiiiiiii
        add rsp, 32
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 28]
        lea edx, [rax - 1]
        inc ecx
        cmp edx, 640
        setae sil
        cmp ecx, 480
        setae dil
        or dil, sil
        jne rf_LBB29_2
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], r14d
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 28]
        inc ecx
rf_LBB29_2:
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB29_4
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], r14d
        mov eax, dword[rbx]
        mov ecx, dword[rbx + 28]
        inc ecx
rf_LBB29_4:
        inc eax
        cmp eax, 639
        ja rf_LBB29_7
        cmp ecx, 479
        ja rf_LBB29_7
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], r14d
rf_LBB29_7:
        mov eax, dword[rbx + 112]
        cmp eax, -1
        je rf_LBB29_8
        lea edx, [rax - 1]
        mov ecx, dword[rbx + 116]
        cmp edx, 640
        setae sil
        cmp ecx, 480
        setae dil
        or dil, sil
        jne rf_LBB29_11
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], 0
        mov eax, dword[rbx + 112]
        mov ecx, dword[rbx + 116]
        jmp rf_LBB29_11
rf_LBB29_8:
        mov ecx, dword[rbx + 116]
        mov eax, -1
        cmp ecx, -1
        je rf_LBB29_13
rf_LBB29_11:
        inc eax
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB29_13
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 0
rf_LBB29_13:
        mov eax, dword[rbx + 120]
        cmp eax, -1
        je rf_LBB29_16
        mov ecx, dword[rbx + 124]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB29_16
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 0
rf_LBB29_16:
        mov eax, dword[rbx + 128]
        cmp eax, -1
        je rf_LBB29_19
        mov ecx, dword[rbx + 132]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae sil
        or sil, dl
        jne rf_LBB29_19
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], 0
rf_LBB29_19:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
_ZN7cCursor6DeleteEi:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        cmp eax, 640
        setae dl
        cmp ecx, 480
        setae r8b
        or r8b, dl
        jne rf_LBB30_2
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_2:
        lea edx, [rax - 3]
        cmp edx, 640
        setae r8b
        cmp ecx, 480
        setae r9b
        or r9b, r8b
        jne rf_LBB30_4
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_4:
        lea edx, [rax - 4]
        cmp edx, 639
        ja rf_LBB30_7
        cmp ecx, 479
        ja rf_LBB30_7
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_7:
        lea edx, [rax - 5]
        cmp edx, 639
        ja rf_LBB30_10
        cmp ecx, 479
        ja rf_LBB30_10
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_10:
        cmp eax, 639
        ja rf_LBB30_13
        lea edx, [rcx - 3]
        cmp edx, 479
        ja rf_LBB30_13
        lea ecx, [rdx + 4*rdx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_13:
        cmp eax, 639
        ja rf_LBB30_16
        lea edx, [rcx - 4]
        cmp edx, 479
        ja rf_LBB30_16
        lea ecx, [rdx + 4*rdx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_16:
        cmp eax, 639
        ja rf_LBB30_19
        lea edx, [rcx - 5]
        cmp edx, 479
        ja rf_LBB30_19
        lea ecx, [rdx + 4*rdx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_19:
        lea edx, [rax - 1]
        lea r8d, [rcx - 3]
        cmp edx, 639
        ja rf_LBB30_22
        cmp r8d, 479
        ja rf_LBB30_22
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        lea r8d, [rcx - 3]
rf_LBB30_22:
        lea edx, [rax - 2]
        cmp edx, 639
        ja rf_LBB30_25
        cmp r8d, 479
        ja rf_LBB30_25
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        lea r8d, [rcx - 3]
rf_LBB30_25:
        lea edx, [rax - 3]
        cmp edx, 639
        ja rf_LBB30_28
        cmp r8d, 479
        ja rf_LBB30_28
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        lea edx, [rax - 3]
rf_LBB30_28:
        cmp edx, 639
        ja rf_LBB30_31
        lea r8d, [rcx - 2]
        cmp r8d, 479
        ja rf_LBB30_31
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        lea edx, [rax - 3]
rf_LBB30_31:
        cmp edx, 639
        ja rf_LBB30_34
        lea r8d, [rcx - 1]
        cmp r8d, 479
        ja rf_LBB30_34
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_34:
        lea edx, [rax + 1]
        cmp edx, 639
        ja rf_LBB30_37
        lea r8d, [rcx - 3]
        cmp r8d, 479
        ja rf_LBB30_37
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_37:
        lea edx, [rax + 3]
        cmp edx, 639
        ja rf_LBB30_40
        cmp ecx, 479
        ja rf_LBB30_40
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_40:
        lea edx, [rax + 4]
        cmp edx, 639
        ja rf_LBB30_43
        cmp ecx, 479
        ja rf_LBB30_43
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_43:
        lea edx, [rax + 5]
        cmp edx, 639
        ja rf_LBB30_46
        cmp ecx, 479
        ja rf_LBB30_46
        lea eax, [rcx + 4*rcx]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_46:
        cmp eax, 639
        ja rf_LBB30_49
        lea edx, [rcx + 3]
        cmp edx, 479
        ja rf_LBB30_49
        lea ecx, [rdx + 4*rdx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_49:
        cmp eax, 639
        ja rf_LBB30_52
        lea edx, [rcx + 4]
        cmp edx, 479
        ja rf_LBB30_52
        lea ecx, [rdx + 4*rdx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_52:
        cmp eax, 639
        ja rf_LBB30_55
        lea edx, [rcx + 5]
        cmp edx, 479
        ja rf_LBB30_55
        lea ecx, [rdx + 4*rdx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_55:
        lea edx, [rax + 1]
        lea r8d, [rcx + 3]
        cmp edx, 639
        ja rf_LBB30_58
        cmp r8d, 479
        ja rf_LBB30_58
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        lea r8d, [rcx + 3]
rf_LBB30_58:
        lea edx, [rax + 2]
        cmp edx, 639
        ja rf_LBB30_61
        cmp r8d, 479
        ja rf_LBB30_61
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        lea r8d, [rcx + 3]
rf_LBB30_61:
        lea edx, [rax + 3]
        cmp edx, 639
        ja rf_LBB30_64
        cmp r8d, 479
        ja rf_LBB30_64
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        lea edx, [rax + 3]
rf_LBB30_64:
        cmp edx, 639
        ja rf_LBB30_67
        lea r8d, [rcx + 2]
        cmp r8d, 479
        ja rf_LBB30_67
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
        lea edx, [rax + 3]
rf_LBB30_67:
        cmp edx, 639
        ja rf_LBB30_70
        lea r8d, [rcx + 1]
        cmp r8d, 479
        ja rf_LBB30_70
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_70:
        lea edx, [rax + 1]
        cmp edx, 639
        ja rf_LBB30_73
        lea r8d, [rcx - 3]
        cmp r8d, 479
        ja rf_LBB30_73
        lea eax, [r8 + 4*r8]
        shl eax, 7
        add eax, edx
        lea rcx, [frame]
        mov dword[rcx + 4*rax], esi
        mov eax, dword[rdi]
        mov ecx, dword[rdi + 4]
rf_LBB30_73:
        dec eax
        cmp eax, 639
        ja rf_LBB30_76
        add ecx, 3
        cmp ecx, 479
        ja rf_LBB30_76
        lea ecx, [rcx + 4*rcx]
        shl ecx, 7
        add ecx, eax
        lea rax, [frame]
        mov dword[rax + 4*rcx], esi
rf_LBB30_76:
        pop rbp
        ret
rf_L_str:
        db 80,111,112,117,108,97,116,105,111,110,58,0
rf_L_str_5:
        db 37,0
rf_L_str_6:
        db 83,99,111,114,101,58,0
rf_L_str_7:
        db 71,97,109,101,32,79,118,101,114,0
rf_L_str_8:
        db 91,70,50,93,32,45,32,78,101,119,32,103,97,109,101,0
rf_L_str_9:
        db 91,69,115,99,93,32,45,32,69,120,105,116,0
align 16
rf_initial:
        align 8
        _ZL6cannon = rf_rw + ($ - rf_initial)
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 0
        dd 0
        align 16
        _ZL7crosses = rf_rw + ($ - rf_initial)
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        align 16
        _ZL7rockets = rf_rw + ($ - rf_initial)
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        align 16
        _ZL5bombs = rf_rw + ($ - rf_initial)
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        dd 4294967295
        dd 4294967295
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        db 32 dup 0
        align 16
        _ZL8explodes = rf_rw + ($ - rf_initial)
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 0
rf_initial_end:
align 8
rf_constructors:
rf_constructors_end:
virtual at 0x100600000
        align 16
frame:
        rb 1228800
        align 4
score:
        dd 0
        align 4
health:
        dd 0
game_over:
        db 0
        align 4
ms:
        rb 16
        align 4
_ZL10RandomSeed:
        rb 4
align 16
rf_rw:
        rb rf_initial_end - rf_initial
end virtual
