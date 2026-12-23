; Generated native x86-64 assembly.
        align 16, 0x90
_Z6mallocj:
        push rbp
        mov rbp, rsp
        mov edx, edi
        mov rdi, qword[_ZL4heap]
        test rdi, rdi
        je fara_LBB0_11
        add edx, 15
        and edx, -16
        jmp fara_LBB0_2
        align 16, 0x90
fara_LBB0_6:
        xor eax, eax
fara_LBB0_7:
        mov ecx, dword[rdi + 8]
        cmp ecx, edx
        jae fara_LBB0_8
fara_LBB0_10:
        mov rdi, rax
        test rax, rax
        je fara_LBB0_11
fara_LBB0_2:
        cmp dword[rdi + 12], 0
        mov rax, qword[rdi]
        jne fara_LBB0_10
        jmp fara_LBB0_3
        align 16, 0x90
fara_LBB0_5:
        mov ecx, dword[rax + 8]
        mov esi, dword[rdi + 8]
        add ecx, esi
        add ecx, 16
        mov dword[rdi + 8], ecx
        mov rax, qword[rax]
        mov qword[rdi], rax
fara_LBB0_3:
        test rax, rax
        je fara_LBB0_6
        cmp dword[rax + 12], 0
        je fara_LBB0_5
        jmp fara_LBB0_7
fara_LBB0_8:
        lea rsi, [rdx + 16]
        cmp rsi, rcx
        jae fara_LBB0_9
        lea rsi, [rdi + rdx]
        add rsi, 16
        sub ecx, edx
        add ecx, -16
        mov qword[rdi + rdx + 16], rax
        mov dword[rdi + rdx + 24], ecx
        mov dword[rdi + rdx + 28], 0
        mov qword[rdi], rsi
        mov dword[rdi + 8], edx
        jmp fara_LBB0_13
fara_LBB0_9:
        mov rdx, rcx
fara_LBB0_13:
        mov dword[rdi + 12], 1
        add rdi, 16
        xor esi, esi
        pop rbp
        jmp memset
fara_LBB0_11:
        call _ZL4stopv
        align 16, 0x90
_ZL4stopv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        align 16, 0x90
_Z4freePv:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je fara_LBB2_2
        mov dword[rdi - 4], 0
fara_LBB2_2:
        pop rbp
        ret
        align 16, 0x90
_Znwm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _Z6mallocj
        align 16, 0x90
_Znam:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _Z6mallocj
        align 16, 0x90
_ZdlPv:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je fara_LBB5_2
        mov dword[rdi - 4], 0
fara_LBB5_2:
        pop rbp
        ret
        align 16, 0x90
_ZdaPv:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je fara_LBB6_2
        mov dword[rdi - 4], 0
fara_LBB6_2:
        pop rbp
        ret
        align 16, 0x90
_Z18kos_GetSystemClockv:
        push rbp
        mov rbp, rsp
        call clock_ticks
        inc eax
        pop rbp
        ret
        align 16, 0x90
_Z8rtlSrandj:
        push rbp
        mov rbp, rsp
        cmp edi, 1
        adc edi, 0
        mov dword[_ZL4seed], edi
        pop rbp
        ret
        align 16, 0x90
_Z7rtlRandv:
        push rbp
        mov rbp, rsp
        mov ecx, 32
        mov eax, dword[_ZL4seed]
        align 16, 0x90
fara_LBB9_1:
        mov edx, eax
        and edx, -2147481738
        mov esi, edx
        shr esi, 8
        mov edi, edx
        shr edi, 24
        or edi, esi
        xor esi, esi
        xor dl, dil
        setnp sil
        lea eax, [rsi + 2*rax]
        dec ecx
        jne fara_LBB9_1
        mov dword[_ZL4seed], eax
        pop rbp
        ret
        align 16, 0x90
_Z20kos_FileSystemAccessP11kosFileInfo:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[rdi], 0
        mov rcx, qword[rdi + 16]
        je fara_LBB10_1
        mov r8d, dword[rdi + 12]
        lea rdx, [_ZL10score_path]
        mov edi, 11
        xor esi, esi
        call native_call
        shr rax, 63
        jmp fara_LBB10_3
fara_LBB10_1:
        mov edx, dword[rdi + 12]
        lea rax, [_ZL10score_path]
        mov rbx, rdi
        mov rdi, rax
        mov rsi, rcx
        call load_bounded
        mov rcx, rax
        mov edx, dword[rbx + 12]
        xor eax, eax
        cmp rcx, rdx
        setne al
fara_LBB10_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_Z9kos_Pausej:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp byte[_ZL5dirty], 1
        jne fara_LBB11_2
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB11_2:
        mov byte[_ZL5dirty], 0
        mov edx, ebx
        mov edi, 15
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
        align 16, 0x90
_Z16kos_ChangeWindowiiii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, ecx
        mov ebx, edx
        xor ecx, ecx
        xor eax, eax
        cmp edx, 176
        setne al
        mov edx, 21
        cmove edx, ecx
        mov dword[_ZL11left_offset], eax
        mov dword[_ZL10top_offset], edx
        cmp dword[_ZL5width], 0
        je fara_LBB12_1
        mov edi, 13
        mov esi, 40
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea edx, [rax - 1572864]
        cmp eax, 1572864
        mov ecx, 4194368
        cmovge rcx, rdx
        mov eax, dword[_ZL11left_offset]
        jmp fara_LBB12_3
fara_LBB12_1:
        mov ecx, 4194368
fara_LBB12_3:
        xor edx, edx
        cmp ebx, 176
        setne dl
        sub ebx, eax
        mov dword[_ZL5width], ebx
        lea edx, [rdx + 2*rdx]
        lea eax, [r14 + rdx]
        add eax, -24
        mov dword[_ZL6height], eax
        add edx, r14d
        add edx, -431
        cmp edx, -406
        jb fara_LBB12_7
        lea edx, [rbx - 506]
        cmp edx, -506
        jbe fara_LBB12_7
        shl eax, 16
        or ebx, eax
        mov edi, 13
        mov esi, 31
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        js fara_LBB12_7
        mov eax, dword[_ZL5width]
        imul eax, dword[_ZL6height]
        shl eax, 2
        movsxd rdx, eax
        lea rdi, [frame]
        xor esi, esi
        call memset
        lea rdi, [_ZL7buttons]
        mov edx, 176
        xor esi, esi
        call memset
        mov byte[_ZL7pending], 1
        pop rbx
        pop r14
        pop rbp
        ret
fara_LBB12_7:
        call _ZL4stopv
        align 16, 0x90
_Z23kos_ChangeWindowCaptionPKc:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor eax, eax
        align 16, 0x90
fara_LBB13_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne fara_LBB13_1
        mov edi, 13
        mov esi, 35
        xor r8d, r8d
        pop rbp
        jmp native_call
        align 16, 0x90
_Z11kos_DrawBariiiij:
        test ecx, ecx
        jle fara_LBB14_15
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, dword[_ZL11left_offset]
        mov r14d, edi
        sub r14d, eax
        mov r11, rsi
        sub r11d, dword[_ZL10top_offset]
        mov r9d, dword[_ZL5width]
        mov r10d, dword[_ZL6height]
        mov ebx, edx
        mov qword[rbp - 56], rbx
        and ebx, 2147483646
        mov qword[rbp - 48], r14
        mov r14d, r14d
        mov r15d, r9d
        mov qword[rbp - 64], r11
        imul r15d, r11d
        add r15d, edi
        sub r15d, eax
        xor edi, edi
        lea r12, [frame]
        jmp fara_LBB14_2
        align 16, 0x90
fara_LBB14_13:
        inc edi
        add r15, r9
        cmp edi, ecx
        je fara_LBB14_14
fara_LBB14_2:
        test edx, edx
        jle fara_LBB14_13
        mov rax, qword[rbp - 64]
        lea r13d, [rdi + rax]
        xor eax, eax
        cmp edx, 1
        jne fara_LBB14_4
fara_LBB14_10:
        test byte[rbp - 56], 1
        je fara_LBB14_13
        cmp r13d, r10d
        setae sil
        mov r11, qword[rbp - 48]
        add r11d, eax
        cmp r11d, r9d
        setae r11b
        or r11b, sil
        jne fara_LBB14_13
        imul r13d, r9d
        add r13d, dword[rbp - 48]
        add r13d, eax
        movsxd rax, r13d
        mov dword[r12 + 4*rax], r8d
        jmp fara_LBB14_13
        align 16, 0x90
fara_LBB14_4:
        xor eax, eax
        jmp fara_LBB14_5
        align 16, 0x90
fara_LBB14_9:
        add rax, 2
        cmp rbx, rax
        je fara_LBB14_10
fara_LBB14_5:
        cmp r13d, r10d
        setae sil
        lea r11d, [r14 + rax]
        cmp r11d, r9d
        setae r11b
        or r11b, sil
        jne fara_LBB14_7
        lea esi, [r15 + rax]
        movsxd rsi, esi
        mov dword[r12 + 4*rsi], r8d
fara_LBB14_7:
        cmp r13d, r10d
        setae sil
        lea r11d, [r14 + rax]
        inc r11d
        cmp r11d, r9d
        setae r11b
        or r11b, sil
        jne fara_LBB14_9
        lea esi, [r15 + rax]
        inc esi
        movsxd rsi, esi
        mov dword[r12 + 4*rsi], r8d
        jmp fara_LBB14_9
fara_LBB14_14:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
fara_LBB14_15:
        mov byte[_ZL5dirty], 1
        ret
        align 16, 0x90
_Z12kos_PutImageP3RGBiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        mov dword[rbp - 44], ecx
        test edx, edx
        jle fara_LBB15_9
        mov eax, dword[rbp - 44]
        sub eax, dword[_ZL11left_offset]
        mov dword[rbp - 44], eax
        sub r8d, dword[_ZL10top_offset]
        mov eax, dword[_ZL5width]
        mov r9d, dword[_ZL6height]
        mov ecx, esi
        mov qword[rbp - 56], rcx
        mov r11d, eax
        imul r11d, r8d
        xor ebx, ebx
        lea r14, [frame]
        jmp fara_LBB15_2
        align 16, 0x90
fara_LBB15_8:
        inc ebx
        add r11d, eax
        cmp ebx, edx
        je fara_LBB15_9
fara_LBB15_2:
        test esi, esi
        jle fara_LBB15_8
        lea r15d, [rbx + r8]
        mov r12, qword[rbp - 56]
        mov ecx, dword[rbp - 44]
        mov r13d, ecx
        jmp fara_LBB15_4
        align 16, 0x90
fara_LBB15_7:
        add rdi, 3
        inc r13d
        dec r12
        je fara_LBB15_8
fara_LBB15_4:
        cmp r13d, eax
        jae fara_LBB15_7
        cmp r15d, r9d
        jae fara_LBB15_7
        movzx r10d, byte[rdi + 2]
        movzx ecx, word[rdi]
        shl r10d, 16
        or r10d, ecx
        lea ecx, [r11 + r13]
        movsxd rcx, ecx
        mov dword[r14 + 4*rcx], r10d
        jmp fara_LBB15_7
fara_LBB15_9:
        mov byte[_ZL5dirty], 1
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z21kos_WriteTextToWindowiiijPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r13d, r9d
        mov qword[rbp - 88], r8
        mov r14d, ecx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        mov qword[rbp - 80], rax
        test r13d, r13d
        jle fara_LBB16_35
        mov eax, dword[_ZL11left_offset]
        mov ecx, r12d
        sub ecx, eax
        mov qword[rbp - 72], rcx
        sub r15d, dword[_ZL10top_offset]
        mov edx, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        mov ecx, r13d
        mov qword[rbp - 64], rcx
        mov r9d, edx
        imul r9d, r15d
        add r9d, r12d
        sub r9d, eax
        add r9d, 5
        xor ecx, ecx
        lea r10, [frame]
        jmp fara_LBB16_2
        align 16, 0x90
fara_LBB16_34:
        mov rcx, qword[rbp - 96]
        inc rcx
        mov r9d, dword[rbp - 44]
        add r9d, 6
        cmp rcx, qword[rbp - 64]
        je fara_LBB16_35
fara_LBB16_2:
        mov rax, qword[rbp - 88]
        movzx eax, byte[rax + rcx]
        lea r11, [rax + 8*rax]
        add r11, qword[rbp - 80]
        mov qword[rbp - 96], rcx
        lea ecx, [rcx + 2*rcx]
        mov r8, qword[rbp - 72]
        lea eax, [r8 + 2*rcx]
        mov dword[rbp - 52], eax
        lea eax, [r8 + 2*rcx + 1]
        mov dword[rbp - 48], eax
        lea ebx, [r8 + 2*rcx + 2]
        lea edi, [r8 + 2*rcx + 3]
        lea eax, [r8 + 2*rcx + 4]
        lea ecx, [r8 + 2*rcx]
        add ecx, 5
        mov dword[rbp - 44], r9d
        mov r8d, r9d
        xor r9d, r9d
        jmp fara_LBB16_3
        align 16, 0x90
fara_LBB16_32:
        mov byte[_ZL5dirty], 1
fara_LBB16_33:
        inc r9
        add r8d, edx
        cmp r9, 9
        je fara_LBB16_34
fara_LBB16_3:
        lea r12, [r15 + r9]
        movzx r13d, byte[r11 + r9]
        test r13b, 1
        jne fara_LBB16_4
        test r13b, 2
        jne fara_LBB16_9
fara_LBB16_13:
        test r13b, 4
        jne fara_LBB16_14
fara_LBB16_18:
        test r13b, 8
        jne fara_LBB16_19
fara_LBB16_23:
        test r13b, 16
        jne fara_LBB16_24
fara_LBB16_28:
        test r13b, 32
        je fara_LBB16_33
        jmp fara_LBB16_29
        align 16, 0x90
fara_LBB16_4:
        cmp dword[rbp - 52], edx
        jae fara_LBB16_7
        cmp r12d, esi
        jae fara_LBB16_7
        lea r13d, [r8 - 5]
        movsxd r13, r13d
        mov dword[r10 + 4*r13], r14d
        movzx r13d, byte[r11 + r9]
fara_LBB16_7:
        mov byte[_ZL5dirty], 1
        test r13b, 2
        je fara_LBB16_13
fara_LBB16_9:
        cmp dword[rbp - 48], edx
        jae fara_LBB16_12
        cmp r12d, esi
        jae fara_LBB16_12
        lea r13d, [r8 - 4]
        movsxd r13, r13d
        mov dword[r10 + 4*r13], r14d
        movzx r13d, byte[r11 + r9]
fara_LBB16_12:
        mov byte[_ZL5dirty], 1
        test r13b, 4
        je fara_LBB16_18
fara_LBB16_14:
        cmp ebx, edx
        jae fara_LBB16_17
        cmp r12d, esi
        jae fara_LBB16_17
        lea r13d, [r8 - 3]
        movsxd r13, r13d
        mov dword[r10 + 4*r13], r14d
        movzx r13d, byte[r11 + r9]
fara_LBB16_17:
        mov byte[_ZL5dirty], 1
        test r13b, 8
        je fara_LBB16_23
fara_LBB16_19:
        cmp edi, edx
        jae fara_LBB16_22
        cmp r12d, esi
        jae fara_LBB16_22
        lea r13d, [r8 - 2]
        movsxd r13, r13d
        mov dword[r10 + 4*r13], r14d
        movzx r13d, byte[r11 + r9]
fara_LBB16_22:
        mov byte[_ZL5dirty], 1
        test r13b, 16
        je fara_LBB16_28
fara_LBB16_24:
        cmp eax, edx
        jae fara_LBB16_27
        cmp r12d, esi
        jae fara_LBB16_27
        lea r13d, [r8 - 1]
        movsxd r13, r13d
        mov dword[r10 + 4*r13], r14d
        movzx r13d, byte[r11 + r9]
fara_LBB16_27:
        mov byte[_ZL5dirty], 1
        test r13b, 32
        je fara_LBB16_33
fara_LBB16_29:
        cmp ecx, edx
        jae fara_LBB16_32
        cmp r12d, esi
        jae fara_LBB16_32
        movsxd r12, r8d
        mov dword[r10 + 4*r12], r14d
        jmp fara_LBB16_32
fara_LBB16_35:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z25kos_DisplayNumberToWindowjiiijib:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov eax, r8d
        mov r9d, esi
        test esi, esi
        jle fara_LBB17_6
        mov esi, r9d
        test sil, 1
        je fara_LBB17_3
        mov r8d, edi
        mov r10d, 3435973837
        imul r10, r8
        shr r10, 35
        lea r8d, [r10 + r10]
        lea r8d, [r8 + 4*r8]
        sub edi, r8d
        or dil, 48
        mov byte[rbp + rsi - 21], dil
        dec rsi
        mov edi, r10d
fara_LBB17_3:
        cmp r9d, 1
        je fara_LBB17_6
        inc rsi
        mov r8d, 3435973837
        align 16, 0x90
fara_LBB17_5:
        mov r10d, edi
        mov r11, r10
        imul r11, r8
        shr r11, 35
        lea ebx, [r11 + r11]
        lea ebx, [rbx + 4*rbx]
        sub edi, ebx
        or dil, 48
        mov byte[rbp + rsi - 22], dil
        imul rdi, r11, 429496730
        shr rdi, 32
        add edi, edi
        lea edi, [rdi + 4*rdi]
        sub r11d, edi
        or r11b, 48
        mov byte[rbp + rsi - 23], r11b
        imul rdi, r10, 1374389535
        shr rdi, 37
        add rsi, -2
        cmp rsi, 1
        ja fara_LBB17_5
fara_LBB17_6:
        lea r8, [rbp - 20]
        mov edi, edx
        mov esi, ecx
        mov ecx, eax
        call _Z21kos_WriteTextToWindowiiijPKci
        add rsp, 24
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_Z16kos_DefineButtoniiiijj:
        movzx eax, r8b
        cmp eax, 10
        ja fara_LBB18_73
        mov r10d, ecx
        shl eax, 4
        lea rcx, [_ZL7buttons]
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], esi
        mov dword[rax + rcx + 8], edx
        mov dword[rax + rcx + 12], r10d
        cmp r8d, 536870911
        ja fara_LBB18_73
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 48
        mov ebx, dword[_ZL11left_offset]
        mov ecx, edi
        sub ecx, ebx
        mov eax, dword[_ZL10top_offset]
        mov dword[rbp - 84], esi
        mov r15d, esi
        mov dword[rbp - 88], eax
        sub r15d, eax
        mov r14d, dword[_ZL5width]
        mov r11d, dword[_ZL6height]
        mov r13d, edx
        test r10d, r10d
        mov qword[rbp - 48], rcx
        mov qword[rbp - 72], rdi
        mov dword[rbp - 64], r10d
        mov rax, rdx
        mov qword[rbp - 56], rdx
        mov dword[rbp - 60], ebx
        jle fara_LBB18_18
        mov rdx, r13
        mov r12d, r13d
        and r12d, 2147483646
        mov r13d, ecx
        mov r8d, r14d
        imul r8d, r15d
        add r8d, edi
        sub r8d, ebx
        xor ebx, ebx
        lea rsi, [frame]
        jmp fara_LBB18_4
        align 16, 0x90
fara_LBB18_16:
        inc ebx
        add r8, r14
        mov r10d, dword[rbp - 64]
        cmp ebx, r10d
        je fara_LBB18_17
fara_LBB18_4:
        test eax, eax
        jle fara_LBB18_16
        lea r10d, [rbx + r15]
        xor edi, edi
        cmp eax, 1
        je fara_LBB18_13
        xor edi, edi
        jmp fara_LBB18_7
        align 16, 0x90
fara_LBB18_11:
        add rdi, 2
        cmp r12, rdi
        je fara_LBB18_12
fara_LBB18_7:
        cmp r10d, r11d
        setae al
        lea ecx, [rdi + r13]
        cmp ecx, r14d
        setae cl
        or cl, al
        jne fara_LBB18_9
        lea eax, [r8 + rdi]
        cdqe
        mov dword[rsi + 4*rax], r9d
fara_LBB18_9:
        cmp r10d, r11d
        setae al
        lea ecx, [rdi + r13]
        inc ecx
        cmp ecx, r14d
        setae cl
        or cl, al
        jne fara_LBB18_11
        lea eax, [r8 + rdi]
        inc eax
        cdqe
        mov dword[rsi + 4*rax], r9d
        jmp fara_LBB18_11
        align 16, 0x90
fara_LBB18_12:
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 56]
fara_LBB18_13:
        test dl, 1
        je fara_LBB18_16
        cmp r10d, r11d
        setae al
        mov rcx, qword[rbp - 48]
        add ecx, edi
        cmp ecx, r14d
        setae cl
        or cl, al
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        jne fara_LBB18_16
        imul r10d, r14d
        add r10d, ecx
        add r10d, edi
        movsxd rax, r10d
        mov dword[rsi + 4*rax], r9d
        mov rax, qword[rbp - 56]
        jmp fara_LBB18_16
fara_LBB18_17:
        mov rdi, qword[rbp - 72]
        mov r13, rdx
fara_LBB18_18:
        test eax, eax
        jle fara_LBB18_30
        mov esi, r15d
        imul esi, r14d
        xor r8d, r8d
        cmp r13d, 1
        je fara_LBB18_27
        mov r12d, r13d
        and r12d, -2
        mov r9d, ecx
        lea r10d, [rdi + rsi]
        sub r10d, dword[rbp - 60]
        xor r8d, r8d
        lea rbx, [frame]
        jmp fara_LBB18_21
        align 16, 0x90
fara_LBB18_25:
        add r8, 2
        cmp r12, r8
        je fara_LBB18_26
fara_LBB18_21:
        cmp r15d, r11d
        setae al
        lea ecx, [r9 + r8]
        cmp ecx, r14d
        setae cl
        or cl, al
        jne fara_LBB18_23
        lea eax, [r10 + r8]
        cdqe
        mov dword[rbx + 4*rax], 16777215
fara_LBB18_23:
        cmp r15d, r11d
        setae al
        lea ecx, [r9 + r8]
        inc ecx
        cmp ecx, r14d
        setae cl
        or cl, al
        jne fara_LBB18_25
        lea eax, [r10 + r8]
        inc eax
        cdqe
        mov dword[rbx + 4*rax], 16777215
        jmp fara_LBB18_25
fara_LBB18_26:
        mov rcx, qword[rbp - 48]
        mov rdi, qword[rbp - 72]
        mov r10d, dword[rbp - 64]
        mov rax, qword[rbp - 56]
fara_LBB18_27:
        test r13b, 1
        je fara_LBB18_30
        cmp r15d, r11d
        setae al
        mov rcx, qword[rbp - 48]
        add ecx, r8d
        cmp ecx, r14d
        setae cl
        or cl, al
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        jne fara_LBB18_30
        add esi, ecx
        add esi, r8d
        movsxd rax, esi
        lea rcx, [frame]
        mov dword[rcx + 4*rax], 16777215
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
fara_LBB18_30:
        test r10d, r10d
        jle fara_LBB18_61
        mov r8d, r10d
        mov r12, r8
        dec r12
        je fara_LBB18_32
        mov rdx, r13
        mov qword[rbp - 80], r8
        mov r9d, r8d
        and r9d, 2147483646
        lea r8d, [r15 + 1]
        imul r8d, r14d
        add r8d, edi
        mov eax, dword[rbp - 60]
        sub r8d, eax
        lea r10d, [r14 + r14]
        mov ebx, r14d
        imul ebx, r15d
        add ebx, edi
        sub ebx, eax
        xor esi, esi
        lea r13, [frame]
        jmp fara_LBB18_34
        align 16, 0x90
fara_LBB18_40:
        add rsi, 2
        add r8d, r10d
        add ebx, r10d
        cmp r9, rsi
        je fara_LBB18_41
fara_LBB18_34:
        cmp ecx, r14d
        jae fara_LBB18_37
        lea eax, [r15 + rsi]
        cmp eax, r11d
        jae fara_LBB18_37
        movsxd rax, ebx
        mov dword[r13 + 4*rax], 16777215
fara_LBB18_37:
        cmp ecx, r14d
        jae fara_LBB18_40
        lea eax, [r15 + rsi]
        inc eax
        cmp eax, r11d
        jae fara_LBB18_40
        movsxd rax, r8d
        mov dword[r13 + 4*rax], 16777215
        jmp fara_LBB18_40
fara_LBB18_41:
        mov rdi, qword[rbp - 72]
        mov r13, rdx
        mov r10d, dword[rbp - 64]
        mov rax, qword[rbp - 56]
        mov r8, qword[rbp - 80]
        test r8b, 1
        jne fara_LBB18_43
        jmp fara_LBB18_46
fara_LBB18_32:
        xor esi, esi
        test r8b, 1
        je fara_LBB18_46
fara_LBB18_43:
        cmp ecx, r14d
        jae fara_LBB18_46
        add esi, r15d
        cmp esi, r11d
        jae fara_LBB18_46
        imul esi, r14d
        add esi, ecx
        movsxd rax, esi
        lea rcx, [frame]
        mov dword[rcx + 4*rax], 16777215
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
fara_LBB18_46:
        add eax, edi
        mov esi, dword[rbp - 60]
        not esi
        add esi, eax
        test r12, r12
        je fara_LBB18_47
        mov qword[rbp - 80], r13
        mov rdx, r8
        and r8d, 2147483646
        lea r10d, [r15 + 1]
        imul r10d, r14d
        add r10d, esi
        lea ebx, [r14 + r14]
        mov r12d, r14d
        imul r12d, r15d
        add r12d, esi
        xor r9d, r9d
        lea r13, [frame]
        jmp fara_LBB18_49
        align 16, 0x90
fara_LBB18_55:
        add r9, 2
        add r10d, ebx
        add r12d, ebx
        cmp r8, r9
        je fara_LBB18_56
fara_LBB18_49:
        cmp esi, r14d
        jae fara_LBB18_52
        lea eax, [r15 + r9]
        cmp eax, r11d
        jae fara_LBB18_52
        movsxd rax, r12d
        mov dword[r13 + 4*rax], 8421504
fara_LBB18_52:
        cmp esi, r14d
        jae fara_LBB18_55
        lea eax, [r15 + r9]
        inc eax
        cmp eax, r11d
        jae fara_LBB18_55
        movsxd rax, r10d
        mov dword[r13 + 4*rax], 8421504
        jmp fara_LBB18_55
fara_LBB18_56:
        mov rdi, qword[rbp - 72]
        mov r13, qword[rbp - 80]
        mov r10d, dword[rbp - 64]
        mov r8, rdx
        jmp fara_LBB18_57
fara_LBB18_47:
        xor r9d, r9d
fara_LBB18_57:
        test r8b, 1
        mov rax, qword[rbp - 56]
        je fara_LBB18_61
        cmp esi, r14d
        jae fara_LBB18_61
        add r15d, r9d
        cmp r15d, r11d
        jae fara_LBB18_61
        imul r15d, r14d
        add r15d, esi
        movsxd rax, r15d
        lea rcx, [frame]
        mov dword[rcx + 4*rax], 8421504
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
fara_LBB18_61:
        test eax, eax
        mov ebx, dword[rbp - 88]
        jle fara_LBB18_72
        add r10d, dword[rbp - 84]
        not ebx
        add ebx, r10d
        mov eax, ebx
        imul eax, r14d
        xor edx, edx
        cmp r13d, 1
        jne fara_LBB18_63
fara_LBB18_69:
        test r13b, 1
        je fara_LBB18_72
        cmp ebx, r11d
        setae cl
        mov rsi, qword[rbp - 48]
        add esi, edx
        cmp esi, r14d
        setae sil
        or sil, cl
        mov rcx, qword[rbp - 48]
        jne fara_LBB18_72
        add eax, ecx
        add eax, edx
        cdqe
        lea rcx, [frame]
        mov dword[rcx + 4*rax], 8421504
fara_LBB18_72:
        mov byte[_ZL5dirty], 1
        add rsp, 48
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
fara_LBB18_73:
        ret
fara_LBB18_63:
        mov esi, r13d
        and esi, -2
        mov r10d, ecx
        add edi, eax
        sub edi, dword[rbp - 60]
        xor edx, edx
        lea r8, [frame]
        jmp fara_LBB18_64
        align 16, 0x90
fara_LBB18_68:
        add rdx, 2
        cmp rsi, rdx
        je fara_LBB18_69
fara_LBB18_64:
        cmp ebx, r11d
        setae cl
        lea r9d, [r10 + rdx]
        cmp r9d, r14d
        setae r9b
        or r9b, cl
        jne fara_LBB18_66
        lea ecx, [rdi + rdx]
        movsxd rcx, ecx
        mov dword[r8 + 4*rcx], 8421504
fara_LBB18_66:
        cmp ebx, r11d
        setae cl
        lea r9d, [r10 + rdx]
        inc r9d
        cmp r9d, r14d
        setae r9b
        or r9b, cl
        jne fara_LBB18_68
        lea ecx, [rdi + rdx]
        inc ecx
        movsxd rcx, ecx
        mov dword[r8 + 4*rcx], 8421504
        jmp fara_LBB18_68
        align 16, 0x90
_Z10take_pressRiS_:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL6button]
        test eax, eax
        jne fara_LBB19_2
        mov ecx, dword[_ZL2px]
        mov dword[rdi], ecx
        mov ecx, dword[_ZL2py]
        mov dword[rsi], ecx
fara_LBB19_2:
        test eax, eax
        sete al
        pop rbp
        ret
        align 16, 0x90
_Z15kos_GetButtonIDRj:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL6button]
        mov dword[rdi], eax
        test eax, eax
        setne al
        pop rbp
        ret
        align 16, 0x90
_Z10kos_GetKeyRh:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call key_event
        mov ecx, eax
        and ecx, -256
        cmp ecx, 256
        mov ecx, 27
        cmovne ecx, eax
        mov byte[rbx], cl
        test ax, ax
        setns dl
        test cl, cl
        setne al
        and al, dl
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_Z16kos_WaitForEventv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[_ZL7pending], 1
        jne fara_LBB22_2
        mov byte[_ZL7pending], 0
        mov eax, 1
        jmp fara_LBB22_52
fara_LBB22_2:
        cmp byte[_ZL5dirty], 1
        jne fara_LBB22_4
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB22_4:
        mov rbx, -9223372036854775792
        mov byte[_ZL5dirty], 0
        align 16, 0x90
fara_LBB22_5:
        mov edi, 15
        mov esi, 19
        mov rdx, -1
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rbx
        jne fara_LBB22_55
        test al, 1
        jne fara_LBB22_20
        test al, 2
        je fara_LBB22_5
        call click_event
        test eax, eax
        js fara_LBB22_5
        movzx ecx, ax
        add ecx, dword[_ZL11left_offset]
        mov dword[_ZL2px], ecx
        shr eax, 16
        add eax, dword[_ZL10top_offset]
        mov dword[_ZL2py], eax
        mov dword[_ZL6button], 0
        mov edx, dword[_ZL7buttons+16]
        cmp ecx, edx
        jge fara_LBB22_21
fara_LBB22_10:
        mov edx, dword[_ZL7buttons+32]
        cmp ecx, edx
        jge fara_LBB22_24
fara_LBB22_11:
        mov edx, dword[_ZL7buttons+48]
        cmp ecx, edx
        jge fara_LBB22_27
fara_LBB22_12:
        mov edx, dword[_ZL7buttons+64]
        cmp ecx, edx
        jge fara_LBB22_30
fara_LBB22_13:
        mov edx, dword[_ZL7buttons+80]
        cmp ecx, edx
        jge fara_LBB22_33
fara_LBB22_14:
        mov edx, dword[_ZL7buttons+96]
        cmp ecx, edx
        jge fara_LBB22_36
fara_LBB22_15:
        mov edx, dword[_ZL7buttons+112]
        cmp ecx, edx
        jge fara_LBB22_39
fara_LBB22_16:
        mov edx, dword[_ZL7buttons+128]
        cmp ecx, edx
        jge fara_LBB22_42
fara_LBB22_17:
        mov edx, dword[_ZL7buttons+144]
        cmp ecx, edx
        jge fara_LBB22_45
fara_LBB22_18:
        mov edx, dword[_ZL7buttons+160]
        cmp ecx, edx
        jge fara_LBB22_48
fara_LBB22_19:
        mov eax, 6
        jmp fara_LBB22_52
fara_LBB22_20:
        mov eax, 2
        jmp fara_LBB22_52
fara_LBB22_21:
        mov esi, dword[_ZL7buttons+20]
        cmp eax, esi
        jl fara_LBB22_10
        add edx, dword[_ZL7buttons+24]
        cmp ecx, edx
        jge fara_LBB22_10
        add esi, dword[_ZL7buttons+28]
        mov edx, 1
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_10
fara_LBB22_24:
        mov esi, dword[_ZL7buttons+36]
        cmp eax, esi
        jl fara_LBB22_11
        add edx, dword[_ZL7buttons+40]
        cmp ecx, edx
        jge fara_LBB22_11
        add esi, dword[_ZL7buttons+44]
        mov edx, 2
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_11
fara_LBB22_27:
        mov esi, dword[_ZL7buttons+52]
        cmp eax, esi
        jl fara_LBB22_12
        add edx, dword[_ZL7buttons+56]
        cmp ecx, edx
        jge fara_LBB22_12
        add esi, dword[_ZL7buttons+60]
        mov edx, 3
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_12
fara_LBB22_30:
        mov esi, dword[_ZL7buttons+68]
        cmp eax, esi
        jl fara_LBB22_13
        add edx, dword[_ZL7buttons+72]
        cmp ecx, edx
        jge fara_LBB22_13
        add esi, dword[_ZL7buttons+76]
        mov edx, 4
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_13
fara_LBB22_33:
        mov esi, dword[_ZL7buttons+84]
        cmp eax, esi
        jl fara_LBB22_14
        add edx, dword[_ZL7buttons+88]
        cmp ecx, edx
        jge fara_LBB22_14
        add esi, dword[_ZL7buttons+92]
        mov edx, 5
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_14
fara_LBB22_36:
        mov esi, dword[_ZL7buttons+100]
        cmp eax, esi
        jl fara_LBB22_15
        add edx, dword[_ZL7buttons+104]
        cmp ecx, edx
        jge fara_LBB22_15
        add esi, dword[_ZL7buttons+108]
        mov edx, 6
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_15
fara_LBB22_39:
        mov esi, dword[_ZL7buttons+116]
        cmp eax, esi
        jl fara_LBB22_16
        add edx, dword[_ZL7buttons+120]
        cmp ecx, edx
        jge fara_LBB22_16
        add esi, dword[_ZL7buttons+124]
        mov edx, 7
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_16
fara_LBB22_42:
        mov esi, dword[_ZL7buttons+132]
        cmp eax, esi
        jl fara_LBB22_17
        add edx, dword[_ZL7buttons+136]
        cmp ecx, edx
        jge fara_LBB22_17
        add esi, dword[_ZL7buttons+140]
        mov edx, 8
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_17
fara_LBB22_45:
        mov esi, dword[_ZL7buttons+148]
        cmp eax, esi
        jl fara_LBB22_18
        add edx, dword[_ZL7buttons+152]
        cmp ecx, edx
        jge fara_LBB22_18
        add esi, dword[_ZL7buttons+156]
        mov edx, 9
        cmp eax, esi
        jl fara_LBB22_51
        jmp fara_LBB22_18
fara_LBB22_48:
        mov esi, dword[_ZL7buttons+164]
        cmp eax, esi
        jl fara_LBB22_19
        add edx, dword[_ZL7buttons+168]
        cmp ecx, edx
        jge fara_LBB22_19
        add esi, dword[_ZL7buttons+172]
        mov edx, 10
        cmp eax, esi
        mov eax, 6
        jge fara_LBB22_52
fara_LBB22_51:
        mov dword[_ZL6button], edx
        mov eax, 3
fara_LBB22_52:
        add rsp, 8
        pop rbx
        pop rbp
        ret
fara_LBB22_55:
        call _Z11kos_ExitAppv
        align 16, 0x90
_Z11kos_ExitAppv:
        push rbp
        mov rbp, rsp
        call _Z12ReleaseTop10v
        call _ZL4stopv
        align 16, 0x90
_Z22kos_WindowRedrawStatusi:
        cmp edi, 2
        jne fara_LBB24_4
        cmp byte[_ZL5dirty], 1
        jne fara_LBB24_3
        push rbp
        mov rbp, rsp
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
        pop rbp
fara_LBB24_3:
        mov byte[_ZL5dirty], 0
fara_LBB24_4:
        ret
        align 16, 0x90
_Z23kos_DefineAndDrawWindowiiiiijiiPKc:
        cmp r8d, 52
        jne fara_LBB25_17
        mov eax, dword[_ZL6height]
        test eax, eax
        jle fara_LBB25_16
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov ecx, dword[_ZL5width]
        mov edx, dword[_ZL11left_offset]
        mov esi, dword[_ZL10top_offset]
        mov edi, ecx
        and edi, 2147483646
        mov r8d, edx
        neg r8d
        mov r10d, esi
        imul r10d, ecx
        add r10d, edx
        neg r10d
        xor r11d, r11d
        lea rbx, [frame]
        jmp fara_LBB25_3
        align 16, 0x90
fara_LBB25_14:
        inc r11d
        add r10, rcx
        cmp r11d, eax
        je fara_LBB25_15
fara_LBB25_3:
        test ecx, ecx
        jle fara_LBB25_14
        mov r14d, r11d
        sub r14d, esi
        xor r15d, r15d
        cmp rcx, 1
        jne fara_LBB25_5
fara_LBB25_11:
        test cl, 1
        je fara_LBB25_14
        cmp r14d, eax
        setae r12b
        mov r13d, r15d
        sub r13d, edx
        cmp r13d, ecx
        setae r13b
        or r13b, r12b
        jne fara_LBB25_14
        imul r14d, ecx
        sub r14d, edx
        add r14d, r15d
        movsxd r14, r14d
        mov dword[rbx + 4*r14], r9d
        jmp fara_LBB25_14
        align 16, 0x90
fara_LBB25_5:
        xor r15d, r15d
        jmp fara_LBB25_6
        align 16, 0x90
fara_LBB25_10:
        add r15, 2
        cmp rdi, r15
        je fara_LBB25_11
fara_LBB25_6:
        cmp r14d, eax
        setae r12b
        lea r13d, [r8 + r15]
        cmp r13d, ecx
        setae r13b
        or r13b, r12b
        jne fara_LBB25_8
        lea r12d, [r10 + r15]
        movsxd r12, r12d
        mov dword[rbx + 4*r12], r9d
fara_LBB25_8:
        cmp r14d, eax
        setae r12b
        lea r13d, [r8 + r15]
        inc r13d
        cmp r13d, ecx
        setae r13b
        or r13b, r12b
        jne fara_LBB25_10
        lea r12d, [r10 + r15]
        inc r12d
        movsxd r12, r12d
        mov dword[rbx + 4*r12], r9d
        jmp fara_LBB25_10
fara_LBB25_15:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
fara_LBB25_16:
        mov byte[_ZL5dirty], 1
fara_LBB25_17:
        ret
        align 16, 0x90
_Z17kos_CheckForEventv:
        push rbp
        mov rbp, rsp
        mov edi, 15
        mov esi, 1
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        add eax, eax
        and eax, 2
        pop rbp
        ret
        align 16, 0x90
_ZN10CKosBitmapC2Ev:
        push rbp
        mov rbp, rsp
        mov dword[rdi], -1
        mov qword[rdi + 8], 0
        mov dword[rdi + 16], 0
        pop rbp
        ret
        align 16, 0x90
_ZN10CKosBitmapD2Ev:
        mov rax, qword[rdi + 8]
        test rax, rax
        je fara_LBB28_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
fara_LBB28_2:
        ret
        align 16, 0x90
_ZN10CKosBitmap4DrawEtt:
        mov rax, qword[rdi + 8]
        test rax, rax
        je fara_LBB29_12
        movzx ecx, word[rdi + 18]
        test ecx, ecx
        je fara_LBB29_11
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4
        movzx esi, si
        movzx edx, dx
        sub esi, dword[_ZL11left_offset]
        mov dword[rbp - 44], esi
        sub edx, dword[_ZL10top_offset]
        movzx edi, word[rdi + 16]
        mov r8d, dword[_ZL5width]
        mov r9d, dword[_ZL6height]
        mov r10d, r8d
        imul r10d, edx
        xor r11d, r11d
        lea rbx, [frame]
        jmp fara_LBB29_3
        align 16, 0x90
fara_LBB29_9:
        inc r11d
        add r10d, r8d
        cmp r11d, ecx
        je fara_LBB29_10
fara_LBB29_3:
        test rdi, rdi
        je fara_LBB29_9
        lea r14d, [r11 + rdx]
        mov esi, dword[rbp - 44]
        mov r15d, esi
        mov r12, rdi
        jmp fara_LBB29_5
        align 16, 0x90
fara_LBB29_8:
        add rax, 3
        inc r15d
        dec r12
        je fara_LBB29_9
fara_LBB29_5:
        cmp r15d, r8d
        jae fara_LBB29_8
        cmp r14d, r9d
        jae fara_LBB29_8
        movzx r13d, byte[rax + 2]
        movzx esi, word[rax]
        shl r13d, 16
        or r13d, esi
        lea esi, [r10 + r15]
        movsxd rsi, esi
        mov dword[rbx + 4*rsi], r13d
        jmp fara_LBB29_8
fara_LBB29_10:
        add rsp, 4
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
fara_LBB29_11:
        mov byte[_ZL5dirty], 1
fara_LBB29_12:
        ret
        align 16, 0x90
_ZN10CKosBitmap7GetBitsEv:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 8]
        pop rbp
        ret
        align 16, 0x90
_ZN10CKosBitmap7GetSizeERtS0_:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 16]
        mov word[rsi], ax
        movzx eax, word[rdi + 18]
        mov word[rdx], ax
        pop rbp
        ret
        align 16, 0x90
_ZN10CKosBitmap5ScaleEtP3RGB:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 48], rdx
        mov qword[rbp - 56], rdi
        mov dword[rdi + 16], 29556777
        mov rdi, qword[_ZL4heap]
        test rdi, rdi
        je fara_LBB32_22
        mov r15d, esi
        jmp fara_LBB32_2
        align 16, 0x90
fara_LBB32_6:
        xor eax, eax
fara_LBB32_7:
        mov edx, dword[rdi + 8]
        cmp rdx, 55488
        jae fara_LBB32_8
fara_LBB32_21:
        mov rdi, rax
        test rax, rax
        je fara_LBB32_22
fara_LBB32_2:
        cmp dword[rdi + 12], 0
        mov rax, qword[rdi]
        jne fara_LBB32_21
        jmp fara_LBB32_3
        align 16, 0x90
fara_LBB32_5:
        mov ecx, dword[rax + 8]
        mov edx, dword[rdi + 8]
        add ecx, edx
        add ecx, 16
        mov dword[rdi + 8], ecx
        mov rax, qword[rax]
        mov qword[rdi], rax
fara_LBB32_3:
        test rax, rax
        je fara_LBB32_6
        cmp dword[rax + 12], 0
        je fara_LBB32_5
        jmp fara_LBB32_7
fara_LBB32_8:
        cmp edx, 55505
        jb fara_LBB32_10
        lea rcx, [rdi + 55504]
        add edx, -55504
        mov qword[rdi + 55504], rax
        mov dword[rdi + 55512], edx
        mov dword[rdi + 55516], 0
        mov qword[rdi], rcx
        mov dword[rdi + 8], 55488
        mov edx, 55488
fara_LBB32_10:
        mov dword[rdi + 12], 1
        add rdi, 16
        xor ebx, ebx
        xor esi, esi
        call memset
        mov rcx, qword[rbp - 56]
        mov qword[rcx + 8], rax
        mov edx, 55473
        mov rdi, rax
        xor esi, esi
        call memset
        movzx r15d, r15w
        mov edi, r15d
        shl edi, 7
        sub edi, r15d
        sub edi, r15d
        call _Z6mallocj
        mov qword[rbp - 64], rax
        mov eax, 41
        sub eax, r15d
        mov r8d, eax
        shr r8d, 31
        add r8d, eax
        sar r8d, 1
        mov ax, 41
        xor edx, edx
        div r15w
        movzx edi, ax
        lea rsi, [rdi + 2*rdi]
        imul edi, r15d
        mov edx, edi
        shl edx, 8
        mov eax, 10496
        sub eax, edx
        cdq
        idiv r15d
        add qword[rbp - 48], 5043
        lea edx, [r8 + 4*r8]
        lea edx, [r8 + 8*rdx]
        movsxd rcx, edx
        mov qword[rbp - 88], rcx
        movsxd rcx, r8d
        mov qword[rbp - 80], rcx
        align 16, 0x90
fara_LBB32_11:
        imul r9, rbx, 1681
        mov qword[rbp - 72], rbx
        imul r10, rbx, 5043
        add r10, qword[rbp - 48]
        xor r11d, r11d
        mov r13, qword[rbp - 64]
        align 16, 0x90
fara_LBB32_12:
        imul rbx, r11, 123
        add rbx, r10
        xor r12d, r12d
        mov r14d, r15d
        align 16, 0x90
fara_LBB32_13:
        movzx ecx, byte[rbx]
        movzx edx, byte[rbx + 3]
        sub edx, ecx
        imul edx, r12d
        lea r8d, [rdx + 255]
        test edx, edx
        cmovns r8d, edx
        shr r8d, 8
        add r8b, cl
        mov byte[r13], r8b
        movzx ecx, byte[rbx + 1]
        movzx edx, byte[rbx + 4]
        sub edx, ecx
        imul edx, r12d
        lea r8d, [rdx + 255]
        test edx, edx
        cmovns r8d, edx
        shr r8d, 8
        add r8b, cl
        mov byte[r13 + 1], r8b
        movzx ecx, byte[rbx + 2]
        movzx edx, byte[rbx + 5]
        sub edx, ecx
        imul edx, r12d
        lea r8d, [rdx + 255]
        test edx, edx
        cmovns r8d, edx
        shr r8d, 8
        add r8b, cl
        mov byte[r13 + 2], r8b
        add r13, 3
        add rbx, rsi
        lea ecx, [r12 + rax]
        xor edx, edx
        cmp ecx, 256
        lea r12d, [r12 + rax - 256]
        cmovl r12d, ecx
        setge dl
        lea rcx, [rdx + 2*rdx]
        add rbx, rcx
        dec r14d
        jne fara_LBB32_13
        inc r11
        cmp r11, 41
        jne fara_LBB32_12
        xor r10d, r10d
        align 16, 0x90
fara_LBB32_16:
        lea rcx, [r9 + 2*r9]
        mov rdx, qword[rbp - 56]
        add rcx, qword[rdx + 8]
        mov rdx, qword[rbp - 88]
        lea rdx, [rdx + 2*rdx]
        mov r8, qword[rbp - 80]
        lea r11, [r8 + 2*r8]
        add r11, rdx
        lea r12, [r10 + 2*r10]
        add r11, r12
        add r11, rcx
        add r12, qword[rbp - 64]
        xor ebx, ebx
        mov r14d, r15d
        align 16, 0x90
fara_LBB32_17:
        movzx ecx, byte[r12]
        lea r13, [r15 + 2*r15]
        movzx edx, byte[r12 + r13]
        sub edx, ecx
        imul edx, ebx
        lea r8d, [rdx + 255]
        test edx, edx
        cmovns r8d, edx
        shr r8d, 8
        add r8b, cl
        mov byte[r11], r8b
        movzx ecx, byte[r12 + 1]
        movzx edx, byte[r12 + r13 + 1]
        sub edx, ecx
        imul edx, ebx
        lea r8d, [rdx + 255]
        test edx, edx
        cmovns r8d, edx
        shr r8d, 8
        add r8b, cl
        mov byte[r11 + 1], r8b
        movzx ecx, byte[r12 + 2]
        movzx edx, byte[r12 + r13 + 2]
        sub edx, ecx
        imul edx, ebx
        lea r8d, [rdx + 255]
        test edx, edx
        cmovns r8d, edx
        shr r8d, 8
        add r8b, cl
        lea rcx, [rdi + 2*rdi]
        add rcx, r12
        lea edx, [rbx + rax]
        cmp edx, 256
        lea ebx, [rbx + rax - 256]
        cmovl ebx, edx
        mov byte[r11 + 2], r8b
        mov edx, 0
        cmovge rdx, r15
        lea r12, [rdx + 2*rdx]
        add r12, rcx
        add r11, 123
        dec r14d
        jne fara_LBB32_17
        inc r10
        cmp r10, r15
        jne fara_LBB32_16
        mov rbx, qword[rbp - 72]
        inc rbx
        cmp rbx, 11
        jne fara_LBB32_11
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fara_LBB32_22:
        call _ZL4stopv
        align 16, 0x90
_ZN7CFishkaC2EP10CKosBitmapi3RGB:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea eax, [rdx + 4*rdx]
        lea eax, [rdx + 8*rax]
        cdqe
        lea rax, [rax + 2*rax]
        add rax, qword[rsi + 8]
        mov rbx, rdi
        mov qword[rdi], rax
        mov word[rdi + 8], cx
        shr ecx, 16
        mov byte[rdi + 10], cl
        mov rdi, qword[_ZL4heap]
        test rdi, rdi
        jne fara_LBB33_1
fara_LBB33_23:
        call _ZL4stopv
        align 16, 0x90
fara_LBB33_5:
        xor eax, eax
fara_LBB33_6:
        mov edx, dword[rdi + 8]
        cmp rdx, 5056
        jae fara_LBB33_7
fara_LBB33_22:
        mov rdi, rax
        test rax, rax
        je fara_LBB33_23
fara_LBB33_1:
        cmp dword[rdi + 12], 0
        mov rax, qword[rdi]
        jne fara_LBB33_22
        jmp fara_LBB33_2
        align 16, 0x90
fara_LBB33_4:
        mov ecx, dword[rax + 8]
        mov edx, dword[rdi + 8]
        add ecx, edx
        add ecx, 16
        mov dword[rdi + 8], ecx
        mov rax, qword[rax]
        mov qword[rdi], rax
fara_LBB33_2:
        test rax, rax
        je fara_LBB33_5
        cmp dword[rax + 12], 0
        je fara_LBB33_4
        jmp fara_LBB33_6
fara_LBB33_7:
        cmp edx, 5073
        jb fara_LBB33_9
        lea rcx, [rdi + 5072]
        add edx, -5072
        mov qword[rdi + 5072], rax
        mov dword[rdi + 5080], edx
        mov dword[rdi + 5084], 0
        mov qword[rdi], rcx
        mov dword[rdi + 8], 5056
        mov edx, 5056
fara_LBB33_9:
        mov dword[rdi + 12], 1
        add rdi, 16
        xor r14d, r14d
        xor esi, esi
        call memset
        mov qword[rbx + 16], rax
        jmp fara_LBB33_10
        align 16, 0x90
fara_LBB33_19:
        mov byte[rax + r14 + 2], cl
fara_LBB33_20:
        add r14, 3
        cmp r14, 5043
        je fara_LBB33_21
fara_LBB33_10:
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 16]
        movzx edx, byte[rax + r14 + 2]
        mov byte[rcx + r14 + 2], dl
        movzx eax, word[rax + r14]
        mov word[rcx + r14], ax
        mov rax, qword[rbx + 16]
        movzx ecx, byte[rax + r14]
        cmp cl, byte[rbx + 8]
        jne fara_LBB33_13
        movzx edx, byte[rax + r14 + 1]
        cmp dl, byte[rbx + 9]
        jne fara_LBB33_13
        movzx edx, byte[rax + r14 + 2]
        cmp dl, byte[rbx + 10]
        je fara_LBB33_20
        align 16, 0x90
fara_LBB33_13:
        movzx ecx, cx
        imul ecx, ecx, 185
        shr ecx, 2
        imul ecx, ecx, 5243
        shr ecx, 17
        cmp ecx, 255
        jb fara_LBB33_15
        mov ecx, 255
fara_LBB33_15:
        mov byte[rax + r14], cl
        mov rax, qword[rbx + 16]
        movzx ecx, byte[rax + r14 + 1]
        imul ecx, ecx, 185
        shr ecx, 2
        imul ecx, ecx, 5243
        shr ecx, 17
        cmp ecx, 255
        jb fara_LBB33_17
        mov ecx, 255
fara_LBB33_17:
        mov byte[rax + r14 + 1], cl
        mov rax, qword[rbx + 16]
        movzx ecx, byte[rax + r14 + 2]
        imul ecx, ecx, 185
        shr ecx, 2
        imul ecx, ecx, 5243
        shr ecx, 17
        cmp ecx, 255
        jb fara_LBB33_19
        mov ecx, 255
        jmp fara_LBB33_19
fara_LBB33_21:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
_ZN7CFishkaD2Ev:
        mov rax, qword[rdi + 16]
        test rax, rax
        je fara_LBB34_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
fara_LBB34_2:
        ret
        align 16, 0x90
_ZN7CFishka7GetBitsEv:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        pop rbp
        ret
        align 16, 0x90
_ZN7CFishka18GetHighlightedBitsEv:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 16]
        pop rbp
        ret
        align 16, 0x90
__dtor_gameFace:
        mov rax, qword[gameFace+8]
        test rax, rax
        je fara_LBB37_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
fara_LBB37_2:
        ret
        align 16, 0x90
__dtor_gameBlocks:
        mov rax, qword[gameBlocks+8]
        test rax, rax
        je fara_LBB38_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
fara_LBB38_2:
        ret
        align 16, 0x90
__dtor_gameNumbers:
        mov rax, qword[gameNumbers+8]
        test rax, rax
        je fara_LBB39_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
fara_LBB39_2:
        ret
        align 16, 0x90
__dtor_gameBlocksZ:
        push rbp
        mov rbp, rsp
        mov rax, qword[gameBlocksZ+80]
        test rax, rax
        je fara_LBB40_2
        mov dword[rax - 4], 0
fara_LBB40_2:
        mov rax, qword[gameBlocksZ+56]
        test rax, rax
        je fara_LBB40_4
        mov dword[rax - 4], 0
fara_LBB40_4:
        mov rax, qword[gameBlocksZ+32]
        test rax, rax
        je fara_LBB40_6
        mov dword[rax - 4], 0
fara_LBB40_6:
        mov rax, qword[gameBlocksZ+8]
        test rax, rax
        je fara_LBB40_8
        mov dword[rax - 4], 0
fara_LBB40_8:
        pop rbp
        ret
        align 16, 0x90
_ZeqRK12sRemoveBlockS1_:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi]
        cmp ax, word[rsi]
        sete al
        pop rbp
        ret
        align 16, 0x90
__dtor_toRemoveList:
        mov qword[toRemoveList+8], 0
        mov rax, qword[toRemoveList]
        test rax, rax
        je fara_LBB42_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
fara_LBB42_2:
        ret
        align 16, 0x90
__dtor_toFallList:
        mov qword[toFallList+8], 0
        mov rax, qword[toFallList]
        test rax, rax
        je fara_LBB43_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
fara_LBB43_2:
        ret
        align 16, 0x90
_Z15ClearGameMetersv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov esi, dword[_ZL11left_offset]
        mov edi, dword[_ZL10top_offset]
        mov eax, dword[_ZL5width]
        mov ecx, dword[_ZL6height]
        mov r8d, 409
        sub r8d, edi
        mov r9d, r8d
        imul r9d, eax
        mov r10d, 134
        sub r10d, esi
        mov r11d, 328
        lea rdx, [frame]
        jmp fara_LBB44_1
        align 16, 0x90
fara_LBB44_27:
        add r10d, 2
        add r11, -2
fara_LBB44_1:
        cmp r8d, ecx
        setae bl
        lea r14d, [r10 - 1]
        cmp r14d, eax
        setae r14b
        or r14b, bl
        jne fara_LBB44_3
        lea ebx, [r9 + r10]
        dec ebx
        movsxd rbx, ebx
        mov dword[rdx + 4*rbx], 0
fara_LBB44_3:
        test r11, r11
        je fara_LBB44_4
        cmp r8d, ecx
        setae bl
        cmp r10d, eax
        setae r14b
        or r14b, bl
        jne fara_LBB44_27
        lea ebx, [r9 + r10]
        movsxd rbx, ebx
        mov dword[rdx + 4*rbx], 0
        jmp fara_LBB44_27
fara_LBB44_4:
        mov r8d, 410
        sub r8d, edi
        mov r9d, r8d
        imul r9d, eax
        mov r10d, 134
        sub r10d, esi
        mov r11d, 328
        jmp fara_LBB44_5
        align 16, 0x90
fara_LBB44_10:
        add r10d, 2
        add r11, -2
fara_LBB44_5:
        cmp r8d, ecx
        setae bl
        lea r14d, [r10 - 1]
        cmp r14d, eax
        setae r14b
        or r14b, bl
        jne fara_LBB44_7
        lea ebx, [r9 + r10]
        dec ebx
        movsxd rbx, ebx
        mov dword[rdx + 4*rbx], 0
fara_LBB44_7:
        test r11, r11
        je fara_LBB44_11
        cmp r8d, ecx
        setae bl
        cmp r10d, eax
        setae r14b
        or r14b, bl
        jne fara_LBB44_10
        lea ebx, [r9 + r10]
        movsxd rbx, ebx
        mov dword[rdx + 4*rbx], 0
        jmp fara_LBB44_10
fara_LBB44_11:
        mov r8d, 411
        sub r8d, edi
        mov r9d, r8d
        imul r9d, eax
        mov r10d, 134
        sub r10d, esi
        mov r11d, 328
        jmp fara_LBB44_12
        align 16, 0x90
fara_LBB44_17:
        add r10d, 2
        add r11, -2
fara_LBB44_12:
        cmp r8d, ecx
        setae bl
        lea r14d, [r10 - 1]
        cmp r14d, eax
        setae r14b
        or r14b, bl
        jne fara_LBB44_14
        lea ebx, [r9 + r10]
        dec ebx
        movsxd rbx, ebx
        mov dword[rdx + 4*rbx], 0
fara_LBB44_14:
        test r11, r11
        je fara_LBB44_18
        cmp r8d, ecx
        setae bl
        cmp r10d, eax
        setae r14b
        or r14b, bl
        jne fara_LBB44_17
        lea ebx, [r9 + r10]
        movsxd rbx, ebx
        mov dword[rdx + 4*rbx], 0
        jmp fara_LBB44_17
fara_LBB44_18:
        mov r8d, 412
        sub r8d, edi
        mov r9d, r8d
        imul r9d, eax
        mov r10d, 134
        sub r10d, esi
        mov r11d, 328
        jmp fara_LBB44_19
        align 16, 0x90
fara_LBB44_24:
        add r10d, 2
        add r11, -2
fara_LBB44_19:
        cmp r8d, ecx
        setae bl
        lea r14d, [r10 - 1]
        cmp r14d, eax
        setae r14b
        or r14b, bl
        jne fara_LBB44_21
        lea ebx, [r9 + r10]
        dec ebx
        movsxd rbx, ebx
        mov dword[rdx + 4*rbx], 0
fara_LBB44_21:
        test r11, r11
        je fara_LBB44_28
        cmp r8d, ecx
        setae bl
        cmp r10d, eax
        setae r14b
        or r14b, bl
        jne fara_LBB44_24
        lea ebx, [r9 + r10]
        movsxd rbx, ebx
        mov dword[rdx + 4*rbx], 0
        jmp fara_LBB44_24
fara_LBB44_28:
        mov r8d, 34
        sub r8d, esi
        mov r9d, 35
        sub r9d, esi
        mov r10d, 36
        sub r10d, esi
        mov r11d, 37
        sub r11d, esi
        mov ebx, 139
        sub ebx, edi
        mov r14d, ebx
        imul r14d, eax
        sub r14d, esi
        add r14d, 34
        xor r15d, r15d
        jmp fara_LBB44_29
        align 16, 0x90
fara_LBB44_41:
        inc r15
        add r14d, eax
        cmp r15, 37
        je fara_LBB44_42
fara_LBB44_29:
        lea r12d, [rbx + r15]
        cmp r8d, eax
        jae fara_LBB44_32
        cmp r12d, ecx
        jae fara_LBB44_32
        movsxd r13, r14d
        mov dword[rdx + 4*r13], 0
fara_LBB44_32:
        cmp r9d, eax
        jae fara_LBB44_35
        cmp r12d, ecx
        jae fara_LBB44_35
        lea r13d, [r14 + 1]
        movsxd r13, r13d
        mov dword[rdx + 4*r13], 0
fara_LBB44_35:
        cmp r10d, eax
        jae fara_LBB44_38
        cmp r12d, ecx
        jae fara_LBB44_38
        lea r13d, [r14 + 2]
        movsxd r13, r13d
        mov dword[rdx + 4*r13], 0
fara_LBB44_38:
        cmp r11d, eax
        jae fara_LBB44_41
        cmp r12d, ecx
        jae fara_LBB44_41
        lea r12d, [r14 + 3]
        movsxd r12, r12d
        mov dword[rdx + 4*r12], 0
        jmp fara_LBB44_41
fara_LBB44_42:
        mov byte[_ZL5dirty], 1
        mov r8d, 59
        sub r8d, esi
        mov r9d, 60
        sub r9d, esi
        mov r10d, 61
        sub r10d, esi
        mov r11d, 62
        sub r11d, esi
        mov ebx, 187
        sub ebx, edi
        mov r14d, ebx
        imul r14d, eax
        sub r14d, esi
        add r14d, 59
        xor r15d, r15d
        jmp fara_LBB44_43
        align 16, 0x90
fara_LBB44_55:
        inc r15
        add r14d, eax
        cmp r15, 37
        je fara_LBB44_56
fara_LBB44_43:
        lea r12d, [rbx + r15]
        cmp r8d, eax
        jae fara_LBB44_46
        cmp r12d, ecx
        jae fara_LBB44_46
        movsxd r13, r14d
        mov dword[rdx + 4*r13], 0
fara_LBB44_46:
        cmp r9d, eax
        jae fara_LBB44_49
        cmp r12d, ecx
        jae fara_LBB44_49
        lea r13d, [r14 + 1]
        movsxd r13, r13d
        mov dword[rdx + 4*r13], 0
fara_LBB44_49:
        cmp r10d, eax
        jae fara_LBB44_52
        cmp r12d, ecx
        jae fara_LBB44_52
        lea r13d, [r14 + 2]
        movsxd r13, r13d
        mov dword[rdx + 4*r13], 0
fara_LBB44_52:
        cmp r11d, eax
        jae fara_LBB44_55
        cmp r12d, ecx
        jae fara_LBB44_55
        lea r12d, [r14 + 3]
        movsxd r12, r12d
        mov dword[rdx + 4*r12], 0
        jmp fara_LBB44_55
fara_LBB44_56:
        mov r8d, 38
        sub r8d, esi
        mov r9d, 39
        sub r9d, esi
        mov r10d, 40
        sub r10d, esi
        mov r11d, 41
        sub r11d, esi
        mov ebx, 234
        sub ebx, edi
        mov edi, ebx
        imul edi, eax
        sub edi, esi
        add edi, 38
        xor esi, esi
        jmp fara_LBB44_57
        align 16, 0x90
fara_LBB44_69:
        inc rsi
        add edi, eax
        cmp rsi, 37
        je fara_LBB44_70
fara_LBB44_57:
        lea r14d, [rbx + rsi]
        cmp r8d, eax
        jae fara_LBB44_60
        cmp r14d, ecx
        jae fara_LBB44_60
        movsxd r15, edi
        mov dword[rdx + 4*r15], 0
fara_LBB44_60:
        cmp r9d, eax
        jae fara_LBB44_63
        cmp r14d, ecx
        jae fara_LBB44_63
        lea r15d, [rdi + 1]
        movsxd r15, r15d
        mov dword[rdx + 4*r15], 0
fara_LBB44_63:
        cmp r10d, eax
        jae fara_LBB44_66
        cmp r14d, ecx
        jae fara_LBB44_66
        lea r15d, [rdi + 2]
        movsxd r15, r15d
        mov dword[rdx + 4*r15], 0
fara_LBB44_66:
        cmp r11d, eax
        jae fara_LBB44_69
        cmp r14d, ecx
        jae fara_LBB44_69
        lea r14d, [rdi + 3]
        movsxd r14, r14d
        mov dword[rdx + 4*r14], 0
        jmp fara_LBB44_69
fara_LBB44_70:
        mov byte[_ZL5dirty], 1
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z14drawGameMetersv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call _Z15ClearGameMetersv
        mov r8d, dword[levelProgressCount]
        mov edx, dword[_ZL11left_offset]
        mov r13d, dword[_ZL10top_offset]
        mov eax, dword[_ZL5width]
        mov ecx, dword[_ZL6height]
        test r8d, r8d
        jle fara_LBB45_43
        mov r15d, 133
        mov r11d, 409
        sub r11d, r13d
        mov r10d, r11d
        imul r10d, eax
        mov r9, r8
        dec r9
        mov qword[rbp - 56], r13
        je fara_LBB45_2
        mov r14d, r8d
        and r14d, 2147483646
        mov r15d, edx
        neg r15d
        mov r12d, r10d
        sub r12d, edx
        xor ebx, ebx
        lea r13, [frame]
        jmp fara_LBB45_93
        align 16, 0x90
fara_LBB45_97:
        add rbx, 2
        cmp r14, rbx
        je fara_LBB45_3
fara_LBB45_93:
        cmp r11d, ecx
        setae sil
        lea edi, [r15 + rbx]
        add edi, 133
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_95
        lea esi, [r12 + rbx]
        add esi, 133
        movsxd rsi, esi
        mov dword[r13 + 4*rsi], 14625075
fara_LBB45_95:
        cmp r11d, ecx
        setae sil
        lea edi, [r15 + rbx]
        add edi, 134
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_97
        lea esi, [r12 + rbx]
        add esi, 134
        movsxd rsi, esi
        mov dword[r13 + 4*rsi], 14625075
        jmp fara_LBB45_97
fara_LBB45_3:
        mov r13, qword[rbp - 56]
        mov r15d, 133
        jmp fara_LBB45_4
fara_LBB45_2:
        xor ebx, ebx
fara_LBB45_4:
        sub r15d, edx
        test r8b, 1
        je fara_LBB45_7
        cmp r11d, ecx
        setae r11b
        lea r14d, [r15 + rbx]
        cmp r14d, eax
        setae r14b
        or r14b, r11b
        jne fara_LBB45_7
        add r10d, r15d
        add r10d, ebx
        movsxd r10, r10d
        lea r11, [frame]
        mov dword[r11 + 4*r10], 14625075
fara_LBB45_7:
        mov r11d, 410
        sub r11d, r13d
        mov r10d, r11d
        imul r10d, eax
        test r9, r9
        mov qword[rbp - 48], r15
        je fara_LBB45_8
        mov r14d, r8d
        and r14d, 2147483646
        mov r15d, edx
        neg r15d
        mov r12d, r10d
        sub r12d, edx
        xor ebx, ebx
        lea r13, [frame]
        jmp fara_LBB45_10
        align 16, 0x90
fara_LBB45_14:
        add rbx, 2
        cmp r14, rbx
        je fara_LBB45_15
fara_LBB45_10:
        cmp r11d, ecx
        setae dil
        lea esi, [r15 + rbx]
        add esi, 133
        cmp esi, eax
        setae sil
        or sil, dil
        jne fara_LBB45_12
        lea esi, [r12 + rbx]
        add esi, 133
        movsxd rsi, esi
        mov dword[r13 + 4*rsi], 14625075
fara_LBB45_12:
        cmp r11d, ecx
        setae sil
        lea edi, [r15 + rbx]
        add edi, 134
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_14
        lea esi, [r12 + rbx]
        add esi, 134
        movsxd rsi, esi
        mov dword[r13 + 4*rsi], 14625075
        jmp fara_LBB45_14
fara_LBB45_15:
        mov r13, qword[rbp - 56]
        mov r15, qword[rbp - 48]
        test r8b, 1
        jne fara_LBB45_17
        jmp fara_LBB45_19
fara_LBB45_8:
        xor ebx, ebx
        test r8b, 1
        je fara_LBB45_19
fara_LBB45_17:
        cmp r11d, ecx
        setae sil
        lea edi, [r15 + rbx]
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_19
        add r10d, r15d
        add r10d, ebx
        movsxd rsi, r10d
        lea rdi, [frame]
        mov dword[rdi + 4*rsi], 14625075
fara_LBB45_19:
        mov r11d, 411
        sub r11d, r13d
        mov r10d, r11d
        imul r10d, eax
        test r9, r9
        je fara_LBB45_20
        mov r14d, r8d
        and r14d, 2147483646
        mov r15d, edx
        neg r15d
        mov r12d, r10d
        sub r12d, edx
        xor ebx, ebx
        lea r13, [frame]
        jmp fara_LBB45_22
        align 16, 0x90
fara_LBB45_26:
        add rbx, 2
        cmp r14, rbx
        je fara_LBB45_27
fara_LBB45_22:
        cmp r11d, ecx
        setae sil
        lea edi, [r15 + rbx]
        add edi, 133
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_24
        lea esi, [r12 + rbx]
        add esi, 133
        movsxd rsi, esi
        mov dword[r13 + 4*rsi], 14625075
fara_LBB45_24:
        cmp r11d, ecx
        setae sil
        lea edi, [r15 + rbx]
        add edi, 134
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_26
        lea esi, [r12 + rbx]
        add esi, 134
        movsxd rsi, esi
        mov dword[r13 + 4*rsi], 14625075
        jmp fara_LBB45_26
fara_LBB45_27:
        mov r13, qword[rbp - 56]
        mov r15, qword[rbp - 48]
        test r8b, 1
        jne fara_LBB45_29
        jmp fara_LBB45_31
fara_LBB45_20:
        xor ebx, ebx
        test r8b, 1
        je fara_LBB45_31
fara_LBB45_29:
        cmp r11d, ecx
        setae sil
        lea edi, [r15 + rbx]
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_31
        add r10d, r15d
        add r10d, ebx
        movsxd rsi, r10d
        lea rdi, [frame]
        mov dword[rdi + 4*rsi], 14625075
fara_LBB45_31:
        mov r11d, 412
        sub r11d, r13d
        mov r10d, r11d
        imul r10d, eax
        test r9, r9
        je fara_LBB45_32
        mov ebx, r8d
        and ebx, 2147483646
        mov r14d, edx
        neg r14d
        mov r15d, r10d
        sub r15d, edx
        xor r9d, r9d
        lea r12, [frame]
        jmp fara_LBB45_34
        align 16, 0x90
fara_LBB45_38:
        add r9, 2
        cmp rbx, r9
        je fara_LBB45_39
fara_LBB45_34:
        cmp r11d, ecx
        setae sil
        lea edi, [r14 + r9]
        add edi, 133
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_36
        lea esi, [r15 + r9]
        add esi, 133
        movsxd rsi, esi
        mov dword[r12 + 4*rsi], 14625075
fara_LBB45_36:
        cmp r11d, ecx
        setae sil
        lea edi, [r14 + r9]
        add edi, 134
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_38
        lea esi, [r15 + r9]
        add esi, 134
        movsxd rsi, esi
        mov dword[r12 + 4*rsi], 14625075
        jmp fara_LBB45_38
fara_LBB45_39:
        mov r15, qword[rbp - 48]
        test r8b, 1
        jne fara_LBB45_41
        jmp fara_LBB45_43
fara_LBB45_32:
        xor r9d, r9d
        test r8b, 1
        je fara_LBB45_43
fara_LBB45_41:
        cmp r11d, ecx
        setae sil
        lea edi, [r15 + r9]
        cmp edi, eax
        setae dil
        or dil, sil
        jne fara_LBB45_43
        add r10d, r15d
        add r10d, r9d
        movsxd rsi, r10d
        lea rdi, [frame]
        mov dword[rdi + 4*rsi], 14625075
fara_LBB45_43:
        mov byte[_ZL5dirty], 1
        movsxd rdi, dword[bonusSomeBlockProgressCount]
        test rdi, rdi
        jle fara_LBB45_59
        mov r8d, 34
        sub r8d, edx
        lea esi, [rdi + r13]
        mov r9d, 35
        sub r9d, edx
        mov r10d, 36
        sub r10d, edx
        mov r11d, 37
        sub r11d, edx
        mov ebx, 176
        sub ebx, esi
        mov r14d, eax
        imul r14d, ebx
        sub r14d, edx
        add r14d, 34
        lea r15, [frame]
        jmp fara_LBB45_45
        align 16, 0x90
fara_LBB45_57:
        add r14d, eax
        inc ebx
        dec rdi
        je fara_LBB45_58
fara_LBB45_45:
        cmp r8d, eax
        jae fara_LBB45_48
        cmp ebx, ecx
        jae fara_LBB45_48
        movsxd rsi, r14d
        mov dword[r15 + 4*rsi], 14625075
fara_LBB45_48:
        cmp r9d, eax
        jae fara_LBB45_51
        cmp ebx, ecx
        jae fara_LBB45_51
        lea esi, [r14 + 1]
        movsxd rsi, esi
        mov dword[r15 + 4*rsi], 14625075
fara_LBB45_51:
        cmp r10d, eax
        jae fara_LBB45_54
        cmp ebx, ecx
        jae fara_LBB45_54
        lea esi, [r14 + 2]
        movsxd rsi, esi
        mov dword[r15 + 4*rsi], 14625075
fara_LBB45_54:
        cmp r11d, eax
        jae fara_LBB45_57
        cmp ebx, ecx
        jae fara_LBB45_57
        lea esi, [r14 + 3]
        movsxd rsi, esi
        mov dword[r15 + 4*rsi], 14625075
        jmp fara_LBB45_57
fara_LBB45_58:
        mov byte[_ZL5dirty], 1
fara_LBB45_59:
        movsxd rdi, dword[bonusFreeBlockProgressCount]
        test rdi, rdi
        jle fara_LBB45_75
        mov r8d, 59
        sub r8d, edx
        lea esi, [rdi + r13]
        mov r9d, 60
        sub r9d, edx
        mov r10d, 61
        sub r10d, edx
        mov r11d, 62
        sub r11d, edx
        mov ebx, 224
        sub ebx, esi
        mov r14d, eax
        imul r14d, ebx
        sub r14d, edx
        add r14d, 59
        lea r15, [frame]
        jmp fara_LBB45_61
        align 16, 0x90
fara_LBB45_73:
        add r14d, eax
        inc ebx
        dec rdi
        je fara_LBB45_74
fara_LBB45_61:
        cmp r8d, eax
        jae fara_LBB45_64
        cmp ebx, ecx
        jae fara_LBB45_64
        movsxd rsi, r14d
        mov dword[r15 + 4*rsi], 14625075
fara_LBB45_64:
        cmp r9d, eax
        jae fara_LBB45_67
        cmp ebx, ecx
        jae fara_LBB45_67
        lea esi, [r14 + 1]
        movsxd rsi, esi
        mov dword[r15 + 4*rsi], 14625075
fara_LBB45_67:
        cmp r10d, eax
        jae fara_LBB45_70
        cmp ebx, ecx
        jae fara_LBB45_70
        lea esi, [r14 + 2]
        movsxd rsi, esi
        mov dword[r15 + 4*rsi], 14625075
fara_LBB45_70:
        cmp r11d, eax
        jae fara_LBB45_73
        cmp ebx, ecx
        jae fara_LBB45_73
        lea esi, [r14 + 3]
        movsxd rsi, esi
        mov dword[r15 + 4*rsi], 14625075
        jmp fara_LBB45_73
fara_LBB45_74:
        mov byte[_ZL5dirty], 1
fara_LBB45_75:
        movsxd rdi, dword[bonusDiagBlockProgressCount]
        test rdi, rdi
        jle fara_LBB45_91
        mov r8d, 38
        sub r8d, edx
        add r13d, edi
        mov r9d, 39
        sub r9d, edx
        mov r10d, 40
        sub r10d, edx
        mov r11d, 41
        sub r11d, edx
        mov ebx, 271
        sub ebx, r13d
        mov esi, eax
        imul esi, ebx
        sub esi, edx
        add esi, 38
        lea rdx, [frame]
        jmp fara_LBB45_77
        align 16, 0x90
fara_LBB45_89:
        add esi, eax
        inc ebx
        dec rdi
        je fara_LBB45_90
fara_LBB45_77:
        cmp r8d, eax
        jae fara_LBB45_80
        cmp ebx, ecx
        jae fara_LBB45_80
        movsxd r14, esi
        mov dword[rdx + 4*r14], 14625075
fara_LBB45_80:
        cmp r9d, eax
        jae fara_LBB45_83
        cmp ebx, ecx
        jae fara_LBB45_83
        lea r14d, [rsi + 1]
        movsxd r14, r14d
        mov dword[rdx + 4*r14], 14625075
fara_LBB45_83:
        cmp r10d, eax
        jae fara_LBB45_86
        cmp ebx, ecx
        jae fara_LBB45_86
        lea r14d, [rsi + 2]
        movsxd r14, r14d
        mov dword[rdx + 4*r14], 14625075
fara_LBB45_86:
        cmp r11d, eax
        jae fara_LBB45_89
        cmp ebx, ecx
        jae fara_LBB45_89
        lea r14d, [rsi + 3]
        movsxd r14, r14d
        mov dword[rdx + 4*r14], 14625075
        jmp fara_LBB45_89
fara_LBB45_90:
        mov byte[_ZL5dirty], 1
fara_LBB45_91:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z17SetLevelVariablesv:
        push rbp
        mov rbp, rsp
        mov eax, dword[gameLevel]
        imul ecx, eax, 50
        add ecx, 50
        mov edx, 11
        sub edx, eax
        imul esi, edx, 50
        cmp eax, 6
        cmovge esi, ecx
        mov dword[selectedBlock], -1
        mov dword[levelBlocksLimit], esi
        mov dword[insertedBlocksCount], 0
        mov dword[levelProgressCount], 0
        mov eax, 336896
        xor edx, edx
        idiv esi
        lea edi, [rsi + 3]
        test esi, esi
        cmovns edi, esi
        mov dword[levelProgressStep], eax
        sar edi, 2
        mov dword[bonusSomeBlockEdge], edi
        movsxd rcx, esi
        imul rsi, rcx, 1431655766
        mov rax, rsi
        shr rax, 63
        shr rsi, 32
        add esi, eax
        mov dword[bonusFreeBlockEdge], esi
        sar ecx, 1
        mov dword[bonusDiagBlockEdge], ecx
        mov eax, 37888
        xor edx, edx
        idiv edi
        mov edx, dword[bonusSomeBlockCount]
        cmp edx, edi
        cmovl edi, edx
        mov dword[bonusSomeBlockProgressStep], eax
        imul edi, eax
        lea eax, [rdi + 1023]
        test edi, edi
        cmovns eax, edi
        sar eax, 10
        mov dword[bonusSomeBlockProgressCount], eax
        mov eax, 37888
        xor edx, edx
        idiv esi
        mov edx, dword[bonusFreeBlockCount]
        cmp edx, esi
        cmovl esi, edx
        mov dword[bonusFreeBlockProgressStep], eax
        imul esi, eax
        lea eax, [rsi + 1023]
        test esi, esi
        cmovns eax, esi
        sar eax, 10
        mov dword[bonusFreeBlockProgressCount], eax
        mov eax, 37888
        xor edx, edx
        idiv ecx
        mov edx, dword[bonusDiagBlockCount]
        cmp edx, ecx
        cmovl ecx, edx
        mov dword[bonusDiagBlockProgressStep], eax
        imul ecx, eax
        lea eax, [rcx + 1023]
        test ecx, ecx
        cmovns eax, ecx
        sar eax, 10
        mov dword[bonusDiagBlockProgressCount], eax
        pop rbp
        ret
        align 16, 0x90
_Z16GetScoreByBlocksi:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp edi, 3
        jl fara_LBB47_6
        mov ecx, dword[gameLevel]
        mov edx, 1
        je fara_LBB47_5
        imul eax, ecx, 300
        lea esi, [rcx + 1]
        add edi, -3
        mov edx, 1
        align 16, 0x90
fara_LBB47_4:
        imul edx, esi
        lea r8d, [rdx + rcx]
        cmp r8d, eax
        jg fara_LBB47_6
        dec edi
        jne fara_LBB47_4
fara_LBB47_5:
        add edx, ecx
        mov eax, edx
fara_LBB47_6:
        pop rbp
        ret
        align 16, 0x90
_Z15insertNewBlocksv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[toFallList+8], 0
        mov eax, dword[gameLevel]
        cmp eax, 5
        mov ecx, 5
        cmovl ecx, eax
        add ecx, 5
        mov dword[rbp - 52], ecx
        mov dword[rbp - 48], 0
        xor ebx, ebx
        lea r12, [gameMap]
        lea r14, [toFallList]
        lea r15, [rbp - 44]
        xor ecx, ecx
        align 16, 0x90
fara_LBB48_1:
        movsxd rax, ecx
        cmp byte[rax + r12 + 56], 0
        je fara_LBB48_2
        cmp byte[rax + r12 + 48], 0
        je fara_LBB48_9
        cmp byte[rax + r12 + 40], 0
        je fara_LBB48_11
        cmp byte[rax + r12 + 32], 0
        je fara_LBB48_13
        cmp byte[rax + r12 + 24], 0
        je fara_LBB48_15
        cmp byte[rax + r12 + 16], 0
        je fara_LBB48_17
        cmp byte[rax + r12 + 8], 0
        je fara_LBB48_19
        cmp byte[rax + r12], 0
        jne fara_LBB48_21
        mov dword[rbp - 44], ecx
        jmp fara_LBB48_5
        align 16, 0x90
fara_LBB48_2:
        add rax, 56
        xor r13d, r13d
        jmp fara_LBB48_3
        align 16, 0x90
fara_LBB48_9:
        add rax, 48
        mov r13d, 1
        jmp fara_LBB48_3
fara_LBB48_11:
        add rax, 40
        mov r13d, 2
        jmp fara_LBB48_3
fara_LBB48_13:
        add rax, 32
        mov r13d, 3
        jmp fara_LBB48_3
fara_LBB48_15:
        add rax, 24
        mov r13d, 4
        jmp fara_LBB48_3
fara_LBB48_17:
        add rax, 16
        mov r13d, 5
        jmp fara_LBB48_3
fara_LBB48_19:
        add rax, 8
        mov r13d, 6
        align 16, 0x90
fara_LBB48_3:
        mov dword[rbp - 44], eax
        add r13d, -7
        align 16, 0x90
fara_LBB48_4:
        cdqe
        movzx ecx, byte[rax + r12 - 8]
        mov byte[rax + r12], cl
        mov rdi, r14
        mov rsi, r15
        call _ZN7MCArrayIiE12AddExclusiveERKi
        mov eax, dword[rbp - 44]
        add eax, -8
        mov dword[rbp - 44], eax
        inc r13d
        jne fara_LBB48_4
fara_LBB48_5:
        mov ecx, 32
        mov eax, dword[_ZL4seed]
        align 16, 0x90
fara_LBB48_6:
        mov edx, eax
        and edx, -2147481738
        mov esi, edx
        shr esi, 8
        mov edi, edx
        shr edi, 24
        or edi, esi
        xor esi, esi
        xor dl, dil
        setnp sil
        lea eax, [rsi + 2*rax]
        dec ecx
        jne fara_LBB48_6
        mov dword[_ZL4seed], eax
        xor edx, edx
        div dword[rbp - 52]
        inc dl
        movsxd rax, dword[rbp - 48]
        mov byte[rax + r12], dl
        mov rdi, r14
        lea rsi, [rbp - 48]
        call _ZN7MCArrayIiE12AddExclusiveERKi
        inc ebx
        mov ecx, dword[rbp - 48]
fara_LBB48_21:
        cmp ecx, 7
        lea eax, [rcx + 1]
        mov dword[rbp - 48], eax
        mov ecx, eax
        jl fara_LBB48_1
        add dword[insertedBlocksCount], ebx
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZN7MCArrayIiE12AddExclusiveERKi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        movsxd rcx, dword[rdi + 8]
        test rcx, rcx
        jle fara_LBB49_5
        mov eax, dword[r14]
        mov rsi, qword[rbx]
        xor edx, edx
        align 16, 0x90
fara_LBB49_2:
        cmp eax, dword[rsi + 4*rdx]
        je fara_LBB49_4
        inc rdx
        cmp rcx, rdx
        jne fara_LBB49_2
        jmp fara_LBB49_5
fara_LBB49_4:
        mov eax, -1
        test edx, edx
        jns fara_LBB49_12
fara_LBB49_5:
        mov eax, dword[rbx + 12]
        cmp ecx, eax
        jge fara_LBB49_7
        mov r15, qword[rbx]
        jmp fara_LBB49_11
fara_LBB49_7:
        cmp eax, -64
        lea eax, [4*rax + 256]
        mov edi, -1
        cmovge edi, eax
        call _Z6mallocj
        mov r15, rax
        movsxd rdx, dword[rbx + 12]
        test rdx, rdx
        jle fara_LBB49_10
        mov rsi, qword[rbx]
        shl rdx, 2
        mov rdi, r15
        call memcpy
        mov rax, qword[rbx]
        test rax, rax
        je fara_LBB49_10
        mov dword[rax - 4], 0
fara_LBB49_10:
        add dword[rbx + 12], 64
        mov qword[rbx], r15
        mov ecx, dword[rbx + 8]
fara_LBB49_11:
        mov eax, dword[r14]
        movsxd rcx, ecx
        mov dword[r15 + 4*rcx], eax
        mov eax, dword[rbx + 8]
        inc eax
        mov dword[rbx + 8], eax
fara_LBB49_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z14findBlockLinesv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[toRemoveList+8], 0
        lea r15, [gameMap+16]
        xor r12d, r12d
        mov qword[rbp - 56], 0
        jmp fara_LBB50_1
        align 16, 0x90
fara_LBB50_23:
        mov rcx, qword[rbp - 56]
        inc rcx
        add r12, 8
        add r15, 8
        mov qword[rbp - 56], rcx
        cmp rcx, 8
        je fara_LBB50_24
fara_LBB50_1:
        xor ebx, ebx
        jmp fara_LBB50_2
        align 16, 0x90
fara_LBB50_21:
        lea ecx, [r12 + rbx]
        mov word[rbp - 44], cx
        mov word[rbp - 42], ax
        lea r14, [toRemoveList]
        mov rdi, r14
        lea r13, [rbp - 44]
        mov rsi, r13
        call _ZN7MCArrayI12sRemoveBlockE12AddExclusiveERKS0_
        movzx eax, byte[r15 + rbx - 8]
        lea ecx, [r12 + rbx]
        add ecx, 8
        mov word[rbp - 44], cx
        mov word[rbp - 42], ax
        mov rdi, r14
        mov rsi, r13
        call _ZN7MCArrayI12sRemoveBlockE12AddExclusiveERKS0_
        movzx eax, byte[r15 + rbx]
        lea ecx, [r12 + rbx]
        add ecx, 16
        mov word[rbp - 44], cx
        mov word[rbp - 42], ax
        mov rdi, r14
        mov rsi, r13
        call _ZN7MCArrayI12sRemoveBlockE12AddExclusiveERKS0_
fara_LBB50_22:
        inc rbx
        cmp rbx, 8
        je fara_LBB50_23
fara_LBB50_2:
        movzx eax, byte[r15 + rbx - 16]
        test ax, ax
        je fara_LBB50_22
        cmp rbx, 5
        ja fara_LBB50_13
        movzx ecx, byte[r15 + rbx - 15]
        cmp al, cl
        jne fara_LBB50_6
        cmp al, byte[r15 + rbx - 14]
        je fara_LBB50_12
fara_LBB50_6:
        cmp al, 11
        jne fara_LBB50_8
        cmp cl, byte[r15 + rbx - 14]
        je fara_LBB50_12
fara_LBB50_8:
        movzx edx, byte[r15 + rbx - 14]
        cmp al, cl
        jne fara_LBB50_10
        cmp dl, 11
        je fara_LBB50_12
fara_LBB50_10:
        cmp cl, 11
        jne fara_LBB50_13
        cmp al, dl
        jne fara_LBB50_13
        align 16, 0x90
fara_LBB50_12:
        lea ecx, [r12 + rbx]
        mov word[rbp - 44], cx
        mov word[rbp - 42], ax
        lea r14, [toRemoveList]
        mov rdi, r14
        lea r13, [rbp - 44]
        mov rsi, r13
        call _ZN7MCArrayI12sRemoveBlockE12AddExclusiveERKS0_
        movzx eax, byte[r15 + rbx - 15]
        lea ecx, [r12 + rbx]
        inc ecx
        mov word[rbp - 44], cx
        mov word[rbp - 42], ax
        mov rdi, r14
        mov rsi, r13
        call _ZN7MCArrayI12sRemoveBlockE12AddExclusiveERKS0_
        movzx eax, byte[r15 + rbx - 14]
        lea ecx, [r12 + rbx]
        add ecx, 2
        mov word[rbp - 44], cx
        mov word[rbp - 42], ax
        mov rdi, r14
        mov rsi, r13
        call _ZN7MCArrayI12sRemoveBlockE12AddExclusiveERKS0_
fara_LBB50_13:
        cmp qword[rbp - 56], 5
        ja fara_LBB50_22
        movzx eax, byte[r15 + rbx - 16]
        movzx ecx, byte[r15 + rbx - 8]
        cmp al, cl
        jne fara_LBB50_16
        cmp al, byte[r15 + rbx]
        je fara_LBB50_21
fara_LBB50_16:
        cmp al, 11
        jne fara_LBB50_18
        cmp cl, byte[r15 + rbx]
        je fara_LBB50_21
fara_LBB50_18:
        mov esi, eax
        xor sil, cl
        movzx edx, byte[r15 + rbx]
        mov edi, edx
        xor dil, 11
        or dil, sil
        je fara_LBB50_21
        cmp cl, 11
        jne fara_LBB50_22
        cmp al, dl
        je fara_LBB50_21
        jmp fara_LBB50_22
fara_LBB50_24:
        mov eax, dword[toRemoveList+8]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZN7MCArrayI12sRemoveBlockE12AddExclusiveERKS0_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rsi
        mov rbx, rdi
        movsxd rcx, dword[rdi + 8]
        test rcx, rcx
        jle fara_LBB51_5
        mov rax, qword[rbx]
        movzx esi, word[r14]
        xor edx, edx
        align 16, 0x90
fara_LBB51_2:
        cmp si, word[rax + 4*rdx]
        je fara_LBB51_4
        inc rdx
        cmp rcx, rdx
        jne fara_LBB51_2
        jmp fara_LBB51_5
fara_LBB51_4:
        mov eax, -1
        test edx, edx
        jns fara_LBB51_15
fara_LBB51_5:
        movsxd r12, dword[rbx + 12]
        cmp ecx, r12d
        jge fara_LBB51_7
        mov r15, qword[rbx]
        jmp fara_LBB51_14
fara_LBB51_7:
        mov eax, r12d
        add r12, 64
        lea ecx, [4*r12]
        cmp eax, -64
        mov edi, -1
        cmovge edi, ecx
        call _Z6mallocj
        mov r15, rax
        test r12d, r12d
        je fara_LBB51_10
        lea rax, [r15 + 4*r12]
        mov rcx, r15
        align 16, 0x90
fara_LBB51_9:
        mov dword[rcx], 0
        add rcx, 4
        cmp rcx, rax
        jne fara_LBB51_9
fara_LBB51_10:
        movsxd rdx, dword[rbx + 12]
        test rdx, rdx
        jle fara_LBB51_13
        mov rsi, qword[rbx]
        shl rdx, 2
        mov rdi, r15
        call memcpy
        mov rax, qword[rbx]
        test rax, rax
        je fara_LBB51_13
        mov dword[rax - 4], 0
fara_LBB51_13:
        add dword[rbx + 12], 64
        mov qword[rbx], r15
        mov ecx, dword[rbx + 8]
fara_LBB51_14:
        movsxd rax, ecx
        mov ecx, dword[r14]
        mov dword[r15 + 4*rax], ecx
        mov eax, dword[rbx + 8]
        inc eax
        mov dword[rbx + 8], eax
fara_LBB51_15:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z12checkGameOutv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, dword[bonusSomeBlock]
        movzx edx, byte[bonusFreeBlock]
        xor esi, esi
        lea rdi, [gameMap]
        mov r8d, dword[bonusDiagBlock]
fara_LBB52_1:
        xor r9d, r9d
        jmp fara_LBB52_3
        align 16, 0x90
fara_LBB52_2:
        inc r9
        cmp r9d, 8
        je fara_LBB52_114
fara_LBB52_3:
        cmp r9d, 7
        je fara_LBB52_61
        movzx r10d, byte[rdi + r9]
        cmp r10b, byte[rdi + r9 + 1]
        jne fara_LBB52_44
        xor eax, eax
        cmp ecx, r10d
        je fara_LBB52_156
        test dl, dl
        jne fara_LBB52_156
        test esi, esi
        je fara_LBB52_12
        test r9d, r9d
        je fara_LBB52_11
        cmp byte[rdi + r9 - 9], r10b
        je fara_LBB52_155
        cmp r9d, 5
        ja fara_LBB52_22
fara_LBB52_11:
        cmp byte[rdi + r9 - 6], r10b
        je fara_LBB52_155
fara_LBB52_12:
        cmp r9d, 2
        setae r11b
        jb fara_LBB52_15
        cmp byte[rdi + r9 - 2], r10b
        je fara_LBB52_155
        cmp r9d, 4
        ja fara_LBB52_16
fara_LBB52_15:
        mov bl, 1
        cmp byte[rdi + r9 + 3], r10b
        jne fara_LBB52_17
        jmp fara_LBB52_155
fara_LBB52_16:
        xor ebx, ebx
fara_LBB52_17:
        mov r14b, 1
        cmp esi, 7
        je fara_LBB52_27
        test r9d, r9d
        je fara_LBB52_21
        cmp byte[rdi + r9 + 7], r10b
        je fara_LBB52_155
        cmp r9d, 5
        ja fara_LBB52_25
fara_LBB52_21:
        xor r14d, r14d
        mov eax, 0
        cmp byte[rdi + r9 + 10], r10b
        jne fara_LBB52_27
        jmp fara_LBB52_156
fara_LBB52_22:
        cmp byte[rdi + r9 - 2], r10b
        je fara_LBB52_155
        mov r11b, 1
        cmp esi, 7
        jne fara_LBB52_26
        xor ebx, ebx
        mov r14b, 1
        jmp fara_LBB52_27
fara_LBB52_25:
        xor r14d, r14d
        jmp fara_LBB52_27
fara_LBB52_26:
        xor r14d, r14d
        mov ebx, 0
        mov eax, 0
        cmp byte[rdi + r9 + 7], r10b
        je fara_LBB52_156
        align 16, 0x90
fara_LBB52_27:
        test r8d, r8d
        jle fara_LBB52_44
        test esi, esi
        je fara_LBB52_36
        test r11b, r11b
        je fara_LBB52_31
        cmp byte[rdi + r9 - 10], r10b
        je fara_LBB52_155
fara_LBB52_31:
        cmp byte[rdi + r9 - 8], r10b
        je fara_LBB52_155
        cmp r9d, 5
        ja fara_LBB52_34
        cmp byte[rdi + r9 - 7], r10b
        je fara_LBB52_155
fara_LBB52_34:
        test bl, bl
        je fara_LBB52_36
        cmp byte[rdi + r9 - 5], r10b
        je fara_LBB52_155
fara_LBB52_36:
        test r14b, r14b
        jne fara_LBB52_44
        test r11b, r11b
        je fara_LBB52_39
        cmp byte[rdi + r9 + 6], r10b
        je fara_LBB52_155
fara_LBB52_39:
        cmp byte[rdi + r9 + 8], r10b
        je fara_LBB52_155
        cmp r9d, 5
        ja fara_LBB52_42
        cmp byte[rdi + r9 + 9], r10b
        je fara_LBB52_155
fara_LBB52_42:
        test bl, bl
        je fara_LBB52_44
        cmp byte[rdi + r9 + 11], r10b
        jne fara_LBB52_45
        jmp fara_LBB52_155
        align 16, 0x90
fara_LBB52_44:
        cmp r9d, 5
        ja fara_LBB52_61
fara_LBB52_45:
        cmp r10b, byte[rdi + r9 + 2]
        jne fara_LBB52_61
        xor eax, eax
        cmp ecx, r10d
        je fara_LBB52_156
        test dl, dl
        jne fara_LBB52_156
        test esi, esi
        je fara_LBB52_52
        cmp byte[rdi + r9 - 7], r10b
        je fara_LBB52_155
        cmp esi, 7
        jne fara_LBB52_52
        mov al, 1
        test r8d, r8d
        jg fara_LBB52_56
        jmp fara_LBB52_2
fara_LBB52_52:
        cmp byte[rdi + r9 + 9], r10b
        je fara_LBB52_155
        test r8d, r8d
        jle fara_LBB52_61
        test esi, esi
        je fara_LBB52_59
        xor eax, eax
fara_LBB52_56:
        cmp byte[rdi + r9 - 8], r10b
        je fara_LBB52_155
        cmp byte[rdi + r9 - 6], r10b
        je fara_LBB52_155
        test al, al
        jne fara_LBB52_61
fara_LBB52_59:
        cmp byte[rdi + r9 + 8], r10b
        je fara_LBB52_155
        cmp byte[rdi + r9 + 10], r10b
        je fara_LBB52_155
        align 16, 0x90
fara_LBB52_61:
        cmp esi, 7
        je fara_LBB52_2
        movzx r10d, byte[rdi + r9]
        cmp r10b, byte[rdi + r9 + 8]
        jne fara_LBB52_98
        xor eax, eax
        cmp ecx, r10d
        je fara_LBB52_156
        test dl, dl
        jne fara_LBB52_156
        test r9d, r9d
        je fara_LBB52_70
        test esi, esi
        je fara_LBB52_69
        cmp byte[rdi + r9 - 9], r10b
        je fara_LBB52_155
        cmp esi, 5
        ja fara_LBB52_71
fara_LBB52_69:
        cmp byte[rdi + r9 + 15], r10b
        je fara_LBB52_155
fara_LBB52_70:
        cmp esi, 2
        jb fara_LBB52_74
fara_LBB52_71:
        cmp byte[rdi + r9 - 16], r10b
        je fara_LBB52_155
        mov r11b, 1
        cmp esi, 4
        jbe fara_LBB52_75
        xor eax, eax
        jmp fara_LBB52_76
fara_LBB52_74:
        xor r11d, r11d
fara_LBB52_75:
        mov al, 1
        cmp byte[rdi + r9 + 24], r10b
        je fara_LBB52_155
fara_LBB52_76:
        cmp r9d, 7
        je fara_LBB52_81
        test esi, esi
        je fara_LBB52_80
        cmp byte[rdi + r9 - 7], r10b
        je fara_LBB52_155
        cmp esi, 5
        ja fara_LBB52_81
fara_LBB52_80:
        cmp byte[rdi + r9 + 17], r10b
        je fara_LBB52_155
fara_LBB52_81:
        test r8d, r8d
        jle fara_LBB52_98
        test r9d, r9d
        je fara_LBB52_91
        test r11b, r11b
        je fara_LBB52_85
        cmp byte[rdi + r9 - 17], r10b
        je fara_LBB52_155
fara_LBB52_85:
        cmp byte[rdi + r9 - 1], r10b
        je fara_LBB52_155
        cmp esi, 5
        ja fara_LBB52_88
        cmp byte[rdi + r9 + 7], r10b
        je fara_LBB52_155
fara_LBB52_88:
        test al, al
        je fara_LBB52_90
        cmp byte[rdi + r9 + 23], r10b
        je fara_LBB52_155
fara_LBB52_90:
        cmp r9d, 7
        je fara_LBB52_98
fara_LBB52_91:
        test r11b, r11b
        je fara_LBB52_93
        cmp byte[rdi + r9 - 15], r10b
        je fara_LBB52_155
fara_LBB52_93:
        cmp byte[rdi + r9 + 1], r10b
        je fara_LBB52_155
        cmp esi, 5
        ja fara_LBB52_96
        cmp byte[rdi + r9 + 9], r10b
        je fara_LBB52_155
fara_LBB52_96:
        test al, al
        je fara_LBB52_98
        cmp byte[rdi + r9 + 25], r10b
        je fara_LBB52_155
        align 16, 0x90
fara_LBB52_98:
        cmp esi, 5
        ja fara_LBB52_2
        cmp r10b, byte[rdi + r9 + 16]
        jne fara_LBB52_2
        xor eax, eax
        cmp ecx, r10d
        je fara_LBB52_156
        test dl, dl
        jne fara_LBB52_156
        test r9d, r9d
        je fara_LBB52_106
        cmp byte[rdi + r9 + 7], r10b
        je fara_LBB52_155
        cmp r9d, 7
        jne fara_LBB52_106
        test r8d, r8d
        jg fara_LBB52_109
        jmp fara_LBB52_114
fara_LBB52_106:
        cmp byte[rdi + r9 + 9], r10b
        je fara_LBB52_155
        test r8d, r8d
        jle fara_LBB52_2
        test r9d, r9d
        je fara_LBB52_112
fara_LBB52_109:
        cmp byte[rdi + r9 - 1], r10b
        je fara_LBB52_155
        cmp byte[rdi + r9 + 15], r10b
        je fara_LBB52_155
        cmp r9d, 7
        je fara_LBB52_114
fara_LBB52_112:
        cmp byte[rdi + r9 + 1], r10b
        je fara_LBB52_155
        cmp byte[rdi + r9 + 17], r10b
        jne fara_LBB52_2
        jmp fara_LBB52_155
        align 16, 0x90
fara_LBB52_114:
        inc esi
        add rdi, 8
        cmp esi, 8
        jne fara_LBB52_1
        lea rax, [gameWndTitle2]
        mov qword[gameWndTitle], rax
        mov al, 1
        jmp fara_LBB52_156
fara_LBB52_155:
        xor eax, eax
fara_LBB52_156:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
_Z16exterminateLinesv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[gameLevel]
        cmp eax, 5
        mov ebx, 5
        cmovl ebx, eax
        call _Z14findBlockLinesv
        mov ecx, eax
        xor eax, eax
        cmp ecx, 3
        jl fara_LBB53_6
        mov edx, dword[gameLevel]
        mov esi, 1
        je fara_LBB53_5
        imul eax, edx, 300
        lea edi, [rdx + 1]
        lea r8d, [rcx - 3]
        mov esi, 1
        align 16, 0x90
fara_LBB53_3:
        imul esi, edi
        lea r9d, [rsi + rdx]
        cmp r9d, eax
        jg fara_LBB53_6
        dec r8d
        jne fara_LBB53_3
fara_LBB53_5:
        add esi, edx
        mov eax, esi
fara_LBB53_6:
        add dword[playerScore], eax
        cmp byte[freezeBonuses], 0
        jne fara_LBB53_40
        mov r9d, dword[gameLevel]
        cmp r9d, 2
        setge dl
        mov eax, dword[bonusSomeBlock]
        test eax, eax
        setle sil
        and sil, dl
        cmp sil, 1
        jne fara_LBB53_9
        add dword[bonusSomeBlockCount], ecx
fara_LBB53_9:
        cmp r9d, 3
        jl fara_LBB53_12
        cmp byte[bonusFreeBlock], 0
        jne fara_LBB53_12
        add dword[bonusFreeBlockCount], ecx
fara_LBB53_12:
        cmp r9d, 4
        jl fara_LBB53_15
        cmp dword[bonusDiagBlock], 0
        jg fara_LBB53_15
        add dword[bonusDiagBlockCount], ecx
fara_LBB53_15:
        mov r8d, dword[bonusSomeBlockCount]
        mov edi, dword[bonusSomeBlockEdge]
        cmp r8d, edi
        jge fara_LBB53_18
        test eax, eax
        setle al
        cmp r9d, 2
        setge dl
        cmp ecx, 4
        setge sil
        and sil, dl
        test sil, al
        je fara_LBB53_17
fara_LBB53_20:
        add ebx, 5
        mov eax, 32
        mov esi, dword[_ZL4seed]
        align 16, 0x90
fara_LBB53_21:
        mov edx, esi
        and edx, -2147481738
        mov r10d, edx
        shr r10d, 8
        mov r11d, edx
        shr r11d, 24
        or r11d, r10d
        xor r10d, r10d
        xor dl, r11b
        setnp r10b
        lea esi, [r10 + 2*rsi]
        dec eax
        jne fara_LBB53_21
        mov eax, esi
        xor edx, edx
        div ebx
        inc edx
        mov dword[_ZL4seed], esi
        mov dword[bonusSomeBlock], edx
        mov al, 1
        cmp r8d, edi
        jl fara_LBB53_24
        mov dword[bonusSomeBlockCount], 0
        xor r8d, r8d
        jmp fara_LBB53_24
fara_LBB53_18:
        test eax, eax
        jle fara_LBB53_20
fara_LBB53_17:
        xor eax, eax
fara_LBB53_24:
        cmp r8d, edi
        jl fara_LBB53_26
        mov dword[bonusSomeBlockCount], 0
        xor r8d, r8d
fara_LBB53_26:
        mov esi, dword[bonusFreeBlockCount]
        mov edx, dword[bonusFreeBlockEdge]
        cmp esi, edx
        jge fara_LBB53_29
        cmp r9d, 3
        setl r10b
        cmp ecx, 5
        setl r11b
        or r11b, r10b
        jne fara_LBB53_30
        mov byte[bonusFreeBlock], 1
        mov al, 1
        jmp fara_LBB53_30
fara_LBB53_29:
        mov byte[bonusFreeBlock], 1
        mov dword[bonusFreeBlockCount], 0
        mov al, 1
        xor esi, esi
fara_LBB53_30:
        cmp esi, edx
        jl fara_LBB53_32
        mov dword[bonusFreeBlockCount], 0
        xor esi, esi
fara_LBB53_32:
        mov r11d, dword[bonusDiagBlockCount]
        mov r10d, dword[bonusDiagBlockEdge]
        cmp r11d, r10d
        jge fara_LBB53_35
        cmp r9d, 4
        setl r9b
        cmp ecx, 6
        setl cl
        or cl, r9b
        jne fara_LBB53_36
        mov dword[bonusDiagBlock], 3
        mov al, 1
        jmp fara_LBB53_36
fara_LBB53_35:
        mov dword[bonusDiagBlock], 3
        mov dword[bonusDiagBlockCount], 0
        mov al, 1
        xor r11d, r11d
fara_LBB53_36:
        cmp r11d, r10d
        jl fara_LBB53_38
        mov dword[bonusDiagBlockCount], 0
        xor r11d, r11d
fara_LBB53_38:
        cmp r8d, edi
        cmovl edi, r8d
        imul edi, dword[bonusSomeBlockProgressStep]
        lea ecx, [rdi + 1023]
        test edi, edi
        cmovns ecx, edi
        sar ecx, 10
        mov dword[bonusSomeBlockProgressCount], ecx
        cmp esi, edx
        cmovl edx, esi
        imul edx, dword[bonusFreeBlockProgressStep]
        lea ecx, [rdx + 1023]
        test edx, edx
        cmovns ecx, edx
        sar ecx, 10
        cmp r11d, r10d
        cmovl r10d, r11d
        imul r10d, dword[bonusDiagBlockProgressStep]
        lea edx, [r10 + 1023]
        test r10d, r10d
        cmovns edx, r10d
        mov dword[bonusFreeBlockProgressCount], ecx
        sar edx, 10
        mov dword[bonusDiagBlockProgressCount], edx
        test al, al
        je fara_LBB53_40
        call _Z11drawBonusesv
fara_LBB53_40:
        movsxd rax, dword[toRemoveList+8]
        test rax, rax
        jle fara_LBB53_48
        mov rdx, qword[toRemoveList]
        mov ecx, eax
        and ecx, 3
        cmp eax, 4
        jae fara_LBB53_43
        xor esi, esi
        jmp fara_LBB53_45
fara_LBB53_43:
        mov edi, eax
        and edi, 2147483644
        xor esi, esi
        lea r8, [gameMap]
        align 16, 0x90
fara_LBB53_44:
        movsx r9, word[rdx + 4*rsi]
        mov byte[r9 + r8], 0
        movsx r9, word[rdx + 4*rsi + 4]
        mov byte[r9 + r8], 0
        movsx r9, word[rdx + 4*rsi + 8]
        mov byte[r9 + r8], 0
        movsx r9, word[rdx + 4*rsi + 12]
        mov byte[r9 + r8], 0
        add rsi, 4
        cmp rdi, rsi
        jne fara_LBB53_44
fara_LBB53_45:
        test rcx, rcx
        je fara_LBB53_48
        lea rdx, [rdx + 4*rsi]
        xor esi, esi
        lea rdi, [gameMap]
        align 16, 0x90
fara_LBB53_47:
        movsx r8, word[rdx + 4*rsi]
        mov byte[r8 + rdi], 0
        inc rsi
        cmp rcx, rsi
        jne fara_LBB53_47
fara_LBB53_48:
        test eax, eax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_Z11drawBonusesv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r9d, dword[selectedBlock]
        xor eax, eax
        cmp r9d, -2
        sete al
        movsxd rcx, dword[bonusSomeBlock]
        lea rdx, [fishki]
        mov rcx, qword[rdx + 8*rcx]
        shl eax, 4
        mov r10, qword[rcx + rax]
        mov edi, dword[_ZL11left_offset]
        mov eax, dword[_ZL10top_offset]
        mov ecx, dword[_ZL5width]
        mov edx, dword[_ZL6height]
        mov r11d, 141
        sub r11d, eax
        imul r11d, ecx
        sub r11d, edi
        add r11d, 47
        mov esi, edi
        neg esi
        movsxd rbx, esi
        add rbx, 47
        xor r14d, r14d
        lea rsi, [frame]
        jmp fara_LBB54_1
        align 16, 0x90
fara_LBB54_6:
        inc r14d
        add r11, rcx
        cmp r14d, 41
        je fara_LBB54_7
fara_LBB54_1:
        mov r15d, r14d
        sub r15d, eax
        add r15d, 141
        xor r12d, r12d
        jmp fara_LBB54_2
        align 16, 0x90
fara_LBB54_5:
        add r10, 3
        inc r12
        cmp r12, 41
        je fara_LBB54_6
fara_LBB54_2:
        lea r13d, [rbx + r12]
        cmp r13d, ecx
        jae fara_LBB54_5
        cmp r15d, edx
        jae fara_LBB54_5
        movzx r13d, byte[r10 + 2]
        movzx r8d, word[r10]
        shl r13d, 16
        or r13d, r8d
        lea r8d, [r11 + r12]
        movsxd r8, r8d
        mov dword[rsi + 4*r8], r13d
        jmp fara_LBB54_5
fara_LBB54_7:
        xor r10d, r10d
        cmp r9d, -3
        sete r9b
        cmp byte[bonusFreeBlock], 0
        jne fara_LBB54_8
        mov r10, qword[fishki]
        jmp fara_LBB54_10
fara_LBB54_8:
        mov r10b, r9b
        shl r10d, 4
        add r10, qword[fishki+88]
fara_LBB54_10:
        mov r9, qword[r10]
        mov r10d, 10
        sub r10d, edi
        mov r11d, 184
        sub r11d, eax
        imul r11d, ecx
        sub r11d, edi
        add r11d, 10
        xor ebx, ebx
        jmp fara_LBB54_11
        align 16, 0x90
fara_LBB54_16:
        inc ebx
        add r11, rcx
        cmp ebx, 41
        je fara_LBB54_17
fara_LBB54_11:
        mov r14d, ebx
        sub r14d, eax
        add r14d, 184
        xor r15d, r15d
        jmp fara_LBB54_12
        align 16, 0x90
fara_LBB54_15:
        add r9, 3
        inc r15
        cmp r15, 41
        je fara_LBB54_16
fara_LBB54_12:
        lea r8d, [r10 + r15]
        cmp r8d, ecx
        jae fara_LBB54_15
        cmp r14d, edx
        jae fara_LBB54_15
        movzx r8d, byte[r9 + 2]
        movzx r12d, word[r9]
        shl r8d, 16
        or r8d, r12d
        lea r12d, [r11 + r15]
        movsxd r12, r12d
        mov dword[rsi + 4*r12], r8d
        jmp fara_LBB54_15
fara_LBB54_17:
        mov r8d, dword[bonusDiagBlock]
        test r8d, r8d
        lea r9, [fishki]
        lea r8, [r9 + 8*r8 + 88]
        cmovle r8, r9
        mov r8, qword[r8]
        mov r8, qword[r8]
        mov r9d, 49
        sub r9d, edi
        mov r10d, 234
        sub r10d, eax
        imul r10d, ecx
        sub r10d, edi
        add r10d, 49
        xor edi, edi
        jmp fara_LBB54_18
        align 16, 0x90
fara_LBB54_23:
        inc edi
        add r10, rcx
        cmp edi, 41
        je fara_LBB54_24
fara_LBB54_18:
        mov r11d, edi
        sub r11d, eax
        add r11d, 234
        xor ebx, ebx
        jmp fara_LBB54_19
        align 16, 0x90
fara_LBB54_22:
        add r8, 3
        inc rbx
        cmp rbx, 41
        je fara_LBB54_23
fara_LBB54_19:
        lea r14d, [r9 + rbx]
        cmp r14d, ecx
        jae fara_LBB54_22
        cmp r11d, edx
        jae fara_LBB54_22
        movzx r14d, byte[r8 + 2]
        movzx r15d, word[r8]
        shl r14d, 16
        or r14d, r15d
        lea r15d, [r10 + rbx]
        movsxd r15, r15d
        mov dword[rsi + 4*r15], r14d
        jmp fara_LBB54_22
fara_LBB54_24:
        mov byte[_ZL5dirty], 1
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z11initGameMapv:
        mov eax, dword[gameLevel]
        cmp eax, 5
        mov esi, 5
        cmovl esi, eax
        add esi, 5
        mov ecx, dword[_ZL4seed]
        xor edi, edi
        lea r8, [gameMap]
        align 16, 0x90
fara_LBB55_1:
        mov eax, 32
        align 16, 0x90
fara_LBB55_2:
        mov edx, ecx
        and edx, -2147481738
        mov r9d, edx
        shr r9d, 8
        mov r10d, edx
        shr r10d, 24
        or r10d, r9d
        xor r9d, r9d
        xor dl, r10b
        setnp r9b
        lea ecx, [r9 + 2*rcx]
        dec eax
        jne fara_LBB55_2
        mov eax, ecx
        xor edx, edx
        div esi
        inc dl
        mov byte[rdi + r8], dl
        inc rdi
        cmp rdi, 64
        jne fara_LBB55_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[_ZL4seed], ecx
        mov ebx, dword[playerScore]
        mov r14d, dword[insertedBlocksCount]
        mov byte[freezeBonuses], 1
        align 16, 0x90
fara_LBB55_5:
        call _Z16exterminateLinesv
        test al, al
        je fara_LBB55_7
fara_LBB55_6:
        call _Z15insertNewBlocksv
        test eax, eax
        jg fara_LBB55_6
        jmp fara_LBB55_5
fara_LBB55_7:
        mov byte[freezeBonuses], 0
        mov dword[playerScore], ebx
        mov dword[insertedBlocksCount], r14d
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
_Z11drawGameMapv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov eax, dword[selectedBlock]
        mov ecx, dword[_ZL11left_offset]
        mov edi, dword[_ZL10top_offset]
        mov edx, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        mov r10d, 65
        mov dword[rbp - 44], edi
        sub r10d, edi
        imul r10d, edx
        sub r10d, ecx
        add r10d, 136
        lea edi, [rdx + 4*rdx]
        lea edi, [rdx + 8*rdi]
        mov qword[rbp - 64], rdi
        mov edi, 136
        sub edi, ecx
        mov qword[rbp - 56], rdi
        xor edi, edi
        lea r14, [frame]
        mov qword[rbp - 88], rax
        jmp fara_LBB56_1
        align 16, 0x90
fara_LBB56_13:
        mov rdi, qword[rbp - 72]
        inc rdi
        mov r10, qword[rbp - 80]
        add r10, qword[rbp - 64]
        cmp rdi, 8
        je fara_LBB56_14
fara_LBB56_1:
        lea rcx, [8*rdi]
        mov qword[rbp - 96], rcx
        lea ecx, [rdi + 4*rdi]
        mov qword[rbp - 72], rdi
        lea r12d, [rdi + 8*rcx]
        sub r12d, dword[rbp - 44]
        add r12d, 65
        mov r13, qword[rbp - 56]
        mov qword[rbp - 80], r10
        xor r8d, r8d
        jmp fara_LBB56_2
        align 16, 0x90
fara_LBB56_12:
        inc r8
        add r10, 41
        add r13, 41
        cmp r8, 8
        mov rax, qword[rbp - 88]
        je fara_LBB56_13
fara_LBB56_2:
        mov rcx, qword[rbp - 96]
        add rcx, r8
        cmp rcx, rax
        jne fara_LBB56_3
        lea rcx, [gameMap]
        movzx ecx, byte[rax + rcx]
        lea rax, [fishki]
        mov rcx, qword[rax + 8*rcx]
        add rcx, 16
        jmp fara_LBB56_5
        align 16, 0x90
fara_LBB56_3:
        lea rax, [gameMap]
        movzx ecx, byte[rcx + rax]
        lea rax, [fishki]
        mov rcx, qword[rax + 8*rcx]
fara_LBB56_5:
        mov r9, qword[rcx]
        xor ecx, ecx
        mov rdi, r10
        jmp fara_LBB56_6
        align 16, 0x90
fara_LBB56_11:
        inc ecx
        add rdi, rdx
        cmp ecx, 41
        je fara_LBB56_12
fara_LBB56_6:
        lea r11d, [r12 + rcx]
        xor ebx, ebx
        jmp fara_LBB56_7
        align 16, 0x90
fara_LBB56_10:
        add r9, 3
        inc rbx
        cmp rbx, 41
        je fara_LBB56_11
fara_LBB56_7:
        lea r15d, [rbx + r13]
        cmp r15d, edx
        jae fara_LBB56_10
        cmp r11d, esi
        jae fara_LBB56_10
        movzx r15d, byte[r9 + 2]
        movzx eax, word[r9]
        shl r15d, 16
        or r15d, eax
        lea eax, [rdi + rbx]
        cdqe
        mov dword[r14 + 4*rax], r15d
        jmp fara_LBB56_10
fara_LBB56_14:
        mov byte[_ZL5dirty], 1
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z16mouseLButtonDownv:
        push rbp
        mov rbp, rsp
        cmp dword[_ZL6button], 0
        setne al
        or al, byte[mouseButtonDisabled]
        jne fara_LBB57_2
        mov ecx, dword[_ZL2px]
        mov dword[mX], ecx
        mov ecx, dword[_ZL2py]
        mov dword[mY], ecx
fara_LBB57_2:
        xor al, 1
        pop rbp
        ret
        align 16, 0x90
_Z13flipTwoBlocksii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        lea eax, [rdi + 7]
        test edi, edi
        cmovns eax, edi
        mov ecx, eax
        and ecx, -8
        movsxd rdx, edi
        sub edi, ecx
        lea ecx, [rdi + 4*rdi]
        lea ecx, [rdi + 8*rcx]
        add ecx, 136
        sar eax, 3
        lea edi, [rax + 4*rax]
        lea eax, [rax + 8*rdi]
        add eax, 65
        lea rdi, [gameMap]
        movzx r10d, byte[rdx + rdi]
        movsxd r8, esi
        movzx r9d, byte[r8 + rdi]
        mov byte[rdx + rdi], r9b
        mov qword[rbp - 56], r10
        mov byte[r8 + rdi], r10b
        movzx edx, byte[rdx + rdi]
        lea rdi, [fishki]
        mov rdx, qword[rdi + 8*rdx]
        mov rbx, qword[rdx]
        movzx r14d, cx
        movzx r15d, ax
        mov edx, dword[_ZL11left_offset]
        mov eax, dword[_ZL10top_offset]
        mov dword[rbp - 44], eax
        sub r15d, eax
        mov eax, dword[_ZL5width]
        mov ecx, dword[_ZL6height]
        mov r12d, eax
        imul r12d, r15d
        add r12d, r14d
        sub r12d, edx
        mov dword[rbp - 48], edx
        neg edx
        movsxd rdx, edx
        add r14, rdx
        xor r13d, r13d
        lea rdi, [frame]
        jmp fara_LBB58_1
        align 16, 0x90
fara_LBB58_6:
        inc r13d
        add r12, rax
        cmp r13d, 41
        je fara_LBB58_7
fara_LBB58_1:
        lea r10d, [r15 + r13]
        xor r8d, r8d
        jmp fara_LBB58_2
        align 16, 0x90
fara_LBB58_5:
        add rbx, 3
        inc r8
        cmp r8, 41
        je fara_LBB58_6
fara_LBB58_2:
        lea r11d, [r14 + r8]
        cmp r11d, eax
        jae fara_LBB58_5
        cmp r10d, ecx
        jae fara_LBB58_5
        movzx r11d, byte[rbx + 2]
        movzx r9d, word[rbx]
        shl r11d, 16
        or r11d, r9d
        lea r9d, [r12 + r8]
        movsxd r9, r9d
        mov dword[rdi + 4*r9], r11d
        jmp fara_LBB58_5
fara_LBB58_7:
        lea r8d, [rsi + 7]
        test esi, esi
        cmovns r8d, esi
        mov r9d, r8d
        and r9d, -8
        sub esi, r9d
        lea r9d, [rsi + 4*rsi]
        lea r9d, [rsi + 8*r9]
        add r9d, 136
        sar r8d, 3
        lea esi, [r8 + 4*r8]
        lea r8d, [r8 + 8*rsi]
        add r8d, 65
        mov rsi, qword[rbp - 56]
        lea r10, [fishki]
        mov rsi, qword[r10 + 8*rsi]
        mov rsi, qword[rsi]
        movzx r9d, r9w
        movzx r8d, r8w
        sub r8d, dword[rbp - 44]
        mov r10d, eax
        imul r10d, r8d
        add r10d, r9d
        sub r10d, dword[rbp - 48]
        add rdx, r9
        xor r9d, r9d
        jmp fara_LBB58_8
        align 16, 0x90
fara_LBB58_13:
        inc r9d
        add r10, rax
        cmp r9d, 41
        je fara_LBB58_14
fara_LBB58_8:
        lea r11d, [r9 + r8]
        xor ebx, ebx
        jmp fara_LBB58_9
        align 16, 0x90
fara_LBB58_12:
        add rsi, 3
        inc rbx
        cmp rbx, 41
        je fara_LBB58_13
fara_LBB58_9:
        lea r14d, [rdx + rbx]
        cmp r14d, eax
        jae fara_LBB58_12
        cmp r11d, ecx
        jae fara_LBB58_12
        movzx r14d, byte[rsi + 2]
        movzx r15d, word[rsi]
        shl r14d, 16
        or r14d, r15d
        lea r15d, [r10 + rbx]
        movsxd r15, r15d
        mov dword[rdi + 4*r15], r14d
        jmp fara_LBB58_12
fara_LBB58_14:
        mov byte[_ZL5dirty], 1
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
fara_LCPI59_0:
        dd 445
        dd 23
        dd 54
        dd 20
        align 16, 0x90
_Z8GameLoopv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rax, [gameWndTitle1]
        mov qword[gameWndTitle], rax
        movzx eax, word[gameFace+16]
        mov word[gcx], ax
        movzx eax, word[gameFace+18]
        mov word[gcy], ax
        mov ecx, dword[startGameLevel]
        mov dword[gameLevel], ecx
        mov dword[playerScore], 0
        mov dword[bonusSomeBlock], 0
        mov byte[bonusFreeBlock], 0
        mov dword[bonusDiagBlock], 0
        mov dword[bonusSomeBlockCount], 0
        mov dword[bonusFreeBlockCount], 0
        mov dword[bonusDiagBlockCount], 0
        mov dword[selectedBlock], -1
        imul eax, ecx, 50
        add eax, 50
        mov edx, 11
        sub edx, ecx
        imul edi, edx, 50
        cmp ecx, 6
        cmovge edi, eax
        mov dword[levelBlocksLimit], edi
        mov dword[insertedBlocksCount], 0
        mov dword[levelProgressCount], 0
        xor esi, esi
        mov eax, 336896
        xor edx, edx
        idiv edi
        mov dword[levelProgressStep], eax
        lea r10d, [rdi + 3]
        test edi, edi
        cmovns r10d, edi
        mov r11d, r10d
        sar r11d, 2
        mov dword[bonusSomeBlockEdge], r11d
        movsxd rdi, edi
        imul r9, rdi, 1431655766
        mov rax, r9
        shr rax, 63
        shr r9, 32
        add r9d, eax
        mov dword[bonusFreeBlockEdge], r9d
        mov r8d, edi
        sar r8d, 1
        mov dword[bonusDiagBlockEdge], r8d
        mov eax, 37888
        xor edx, edx
        idiv r11d
        sar r10d, 31
        and r10d, r11d
        imul r10d, eax
        lea edx, [r10 + 1023]
        test r10d, r10d
        cmovns edx, r10d
        mov dword[bonusSomeBlockProgressStep], eax
        sar edx, 10
        mov dword[bonusSomeBlockProgressCount], edx
        mov eax, 37888
        xor edx, edx
        idiv r9d
        mov dword[bonusFreeBlockProgressStep], eax
        mov edx, r9d
        sar edx, 31
        and edx, r9d
        imul edx, eax
        lea eax, [rdx + 1023]
        test edx, edx
        cmovns eax, edx
        sar eax, 10
        mov dword[bonusFreeBlockProgressCount], eax
        mov eax, 37888
        xor edx, edx
        idiv r8d
        mov dword[bonusDiagBlockProgressStep], eax
        sar edi, 31
        and edi, r8d
        imul edi, eax
        lea eax, [rdi + 1023]
        test edi, edi
        cmovns eax, edi
        sar eax, 10
        mov dword[bonusDiagBlockProgressCount], eax
        cmp ecx, 5
        mov edi, 5
        cmovl edi, ecx
        mov byte[mouseButtonDisabled], 0
        add edi, 5
        mov ecx, dword[_ZL4seed]
        lea r10, [gameMap]
        align 16, 0x90
fara_LBB59_1:
        mov eax, 32
        align 16, 0x90
fara_LBB59_2:
        mov edx, ecx
        and edx, -2147481738
        mov r8d, edx
        shr r8d, 8
        mov r9d, edx
        shr r9d, 24
        or r9d, r8d
        xor r8d, r8d
        xor dl, r9b
        setnp r8b
        lea ecx, [r8 + 2*rcx]
        dec eax
        jne fara_LBB59_2
        mov eax, ecx
        xor edx, edx
        div edi
        inc dl
        mov byte[rsi + r10], dl
        inc rsi
        cmp rsi, 64
        jne fara_LBB59_1
        mov dword[_ZL4seed], ecx
        mov byte[freezeBonuses], 1
        align 16, 0x90
fara_LBB59_5:
        call _Z16exterminateLinesv
        test al, al
        je fara_LBB59_7
fara_LBB59_6:
        call _Z15insertNewBlocksv
        test eax, eax
        jg fara_LBB59_6
        jmp fara_LBB59_5
fara_LBB59_7:
        mov byte[freezeBonuses], 0
        mov dword[playerScore], 0
        mov dword[insertedBlocksCount], 0
        movzx edx, word[gcx]
        inc edx
        movzx ecx, word[gcy]
        add ecx, 21
        call _Z16kos_ChangeWindowiiii
        lea r13, [frame]
        jmp fara_LBB59_8
fara_LBB59_19:
        call _Z14DrawGameWindowv
        align 16, 0x90
fara_LBB59_8:
        call _Z16kos_WaitForEventv
        cmp eax, 2
        jg fara_LBB59_16
        cmp eax, 1
        je fara_LBB59_19
        cmp eax, 2
        jne fara_LBB59_8
        call key_event
        mov ecx, eax
        and ecx, -256
        cmp ecx, 256
        sete cl
        cmp al, 27
        sete dl
        test ax, ax
        js fara_LBB59_8
        or cl, dl
        je fara_LBB59_8
        jmp fara_LBB59_13
        align 16, 0x90
fara_LBB59_16:
        cmp eax, 3
        je fara_LBB59_20
        cmp eax, 6
        jne fara_LBB59_8
        mov eax, dword[_ZL6button]
        jmp fara_LBB59_22
fara_LBB59_20:
        mov eax, dword[_ZL6button]
        cmp eax, 10
        je fara_LBB59_13
        cmp eax, 1
        je fara_LBB59_128
fara_LBB59_22:
        cmp byte[mouseButtonDisabled], 0
        jne fara_LBB59_8
        test eax, eax
        jne fara_LBB59_8
        mov ecx, dword[_ZL2px]
        mov dword[mX], ecx
        mov eax, dword[_ZL2py]
        mov dword[mY], eax
        lea esi, [rcx - 136]
        cmp esi, 328
        setb dil
        lea edx, [rax - 65]
        cmp edx, 328
        setb r8b
        and r8b, dil
        cmp r8b, 1
        jne fara_LBB59_113
        movzx eax, si
        imul eax, eax, 36765
        shr eax, 16
        sub esi, eax
        movzx ecx, si
        shr ecx, 1
        add ecx, eax
        movzx r15d, cx
        shr r15d, 5
        movzx eax, dx
        imul eax, eax, 36765
        shr eax, 16
        sub edx, eax
        movzx ecx, dx
        shr ecx, 1
        add ecx, eax
        movzx r12d, cx
        shr r12d, 5
        lea edi, [r15 + 8*r12]
        mov esi, dword[selectedBlock]
        mov eax, 4294967295
        cmp rsi, rax
        lea r9, [gameMap]
        je fara_LBB59_26
        test esi, esi
        js fara_LBB59_81
        mov ecx, esi
        and ecx, 7
        mov r11d, esi
        shr r11d, 3
        cmp edi, esi
        jne fara_LBB59_35
        mov eax, edi
        movzx eax, byte[rax + r9]
        lea rdx, [fishki]
        mov rax, qword[rdx + 8*rax]
        mov rax, qword[rax]
        lea edx, [rcx + 4*rcx]
        lea r8d, [rcx + 8*rdx]
        lea ecx, [rcx + 8*rdx + 136]
        lea edx, [r11 + 4*r11]
        lea edx, [r11 + 8*rdx]
        mov r9d, dword[_ZL11left_offset]
        sub ecx, r9d
        sub edx, dword[_ZL10top_offset]
        add edx, 65
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        mov r10d, edi
        imul r10d, edx
        add r8d, r10d
        add r8d, 136
        sub r8d, r9d
        xor r9d, r9d
        jmp fara_LBB59_74
        align 16, 0x90
fara_LBB59_79:
        inc r9d
        add r8, rdi
        cmp r9d, 41
        je fara_LBB59_80
fara_LBB59_74:
        lea r10d, [rdx + r9]
        xor r11d, r11d
        jmp fara_LBB59_75
        align 16, 0x90
fara_LBB59_78:
        add rax, 3
        inc r11
        cmp r11, 41
        je fara_LBB59_79
fara_LBB59_75:
        lea ebx, [rcx + r11]
        cmp ebx, edi
        jae fara_LBB59_78
        cmp r10d, esi
        jae fara_LBB59_78
        movzx ebx, byte[rax + 2]
        movzx r14d, word[rax]
        shl ebx, 16
        or ebx, r14d
        lea r14d, [r8 + r11]
        movsxd r14, r14d
        mov dword[r13 + 4*r14], ebx
        jmp fara_LBB59_78
fara_LBB59_113:
        cmp ecx, 46
        jle fara_LBB59_114
        cmp ecx, 89
        setae dl
        lea esi, [rax - 141]
        cmp esi, 42
        setae sil
        or sil, dl
        movzx edx, sil
        lea esi, [2*rdx - 2]
        lea edx, [rax - 184]
        cmp edx, 42
        mov edx, esi
        mov edi, -3
        cmovb edx, edi
        cmp ecx, 52
        cmovae edx, esi
        cmp ecx, 49
        jb fara_LBB59_117
        cmp ecx, 91
        setb cl
        add eax, -234
        cmp eax, 42
        setb sil
        mov eax, -4
        test cl, sil
        jne fara_LBB59_118
fara_LBB59_117:
        mov eax, edx
        test edx, edx
        jne fara_LBB59_118
        jmp fara_LBB59_8
fara_LBB59_114:
        cmp ecx, 10
        setge cl
        add eax, -184
        cmp eax, 42
        setb dl
        mov eax, -3
        test cl, dl
        je fara_LBB59_8
fara_LBB59_118:
        movsxd rcx, dword[selectedBlock]
        test rcx, rcx
        js fara_LBB59_127
        lea rdx, [gameMap]
        movzx edx, byte[rcx + rdx]
        lea rsi, [fishki]
        mov rdx, qword[rsi + 8*rdx]
        mov rdx, qword[rdx]
        mov esi, ecx
        and esi, 7
        lea edi, [rsi + 4*rsi]
        lea r10d, [rsi + 8*rdi]
        lea esi, [rsi + 8*rdi]
        add esi, 136
        mov edi, ecx
        shr edi, 3
        lea r8d, [rdi + 4*rdi]
        lea edi, [rdi + 8*r8]
        mov r11d, dword[_ZL11left_offset]
        sub esi, r11d
        sub edi, dword[_ZL10top_offset]
        add edi, 65
        mov r8d, dword[_ZL5width]
        mov r9d, dword[_ZL6height]
        mov ebx, r8d
        imul ebx, edi
        add r10d, ebx
        add r10d, 136
        sub r10d, r11d
        xor r11d, r11d
        jmp fara_LBB59_120
        align 16, 0x90
fara_LBB59_125:
        inc r11d
        add r10, r8
        cmp r11d, 41
        je fara_LBB59_126
fara_LBB59_120:
        lea ebx, [rdi + r11]
        xor r14d, r14d
        jmp fara_LBB59_121
        align 16, 0x90
fara_LBB59_124:
        add rdx, 3
        inc r14
        cmp r14, 41
        je fara_LBB59_125
fara_LBB59_121:
        lea r15d, [rsi + r14]
        cmp r15d, r8d
        jae fara_LBB59_124
        cmp ebx, r9d
        jae fara_LBB59_124
        movzx r15d, byte[rdx + 2]
        movzx r12d, word[rdx]
        shl r15d, 16
        or r15d, r12d
        lea r12d, [r10 + r14]
        movsxd r12, r12d
        mov dword[r13 + 4*r12], r15d
        jmp fara_LBB59_124
fara_LBB59_126:
        mov byte[_ZL5dirty], 1
fara_LBB59_127:
        cmp ecx, eax
        mov ecx, -1
        cmove eax, ecx
        mov dword[selectedBlock], eax
        call _Z11drawBonusesv
        jmp fara_LBB59_8
fara_LBB59_26:
        mov dword[selectedBlock], edi
        mov eax, edi
        movzx eax, byte[rax + r9]
        lea rcx, [fishki]
        mov rax, qword[rcx + 8*rax]
        mov rax, qword[rax + 16]
        lea ecx, [r15 + 4*r15]
        lea r8d, [r15 + 8*rcx]
        add r8d, 136
        shr edi, 3
        lea ecx, [rdi + 4*rdi]
        lea ecx, [rdi + 8*rcx]
        mov r9d, dword[_ZL11left_offset]
        sub ecx, dword[_ZL10top_offset]
        add ecx, 65
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        mov edx, edi
        imul edx, ecx
        movzx r8d, r8w
        add edx, r8d
        sub edx, r9d
        neg r9d
        movsxd r9, r9d
        add r8, r9
        xor r9d, r9d
        jmp fara_LBB59_27
        align 16, 0x90
fara_LBB59_32:
        inc r9d
        add rdx, rdi
        cmp r9d, 41
        je fara_LBB59_71
fara_LBB59_27:
        lea r10d, [rcx + r9]
        xor r11d, r11d
        jmp fara_LBB59_28
        align 16, 0x90
fara_LBB59_31:
        add rax, 3
        inc r11
        cmp r11, 41
        je fara_LBB59_32
fara_LBB59_28:
        lea ebx, [r8 + r11]
        cmp ebx, edi
        jae fara_LBB59_31
        cmp r10d, esi
        jae fara_LBB59_31
        movzx ebx, byte[rax + 2]
        movzx r14d, word[rax]
        shl ebx, 16
        or ebx, r14d
        lea r14d, [rdx + r11]
        movsxd r14, r14d
        mov dword[r13 + 4*r14], ebx
        jmp fara_LBB59_31
fara_LBB59_81:
        mov rbx, rdi
        mov r14d, edi
        movzx eax, byte[r14 + r9]
        mov byte[rbp - 48], al
        mov eax, 4294967293
        cmp rsi, rax
        je fara_LBB59_82
        cmp esi, -2
        jne fara_LBB59_86
        movzx eax, byte[bonusSomeBlock]
        jmp fara_LBB59_85
fara_LBB59_35:
        mov eax, r11d
        sub eax, r12d
        mov r8d, r15d
        sub r8d, ecx
        mov edx, ecx
        sub edx, r15d
        cmovb edx, r8d
        xor r14d, r14d
        cmp dword[bonusDiagBlock], 0
        jle fara_LBB59_38
        cmp edx, 1
        jne fara_LBB59_38
        lea r8d, [rax + 1]
        test r8d, -3
        sete r14b
fara_LBB59_38:
        cmp edx, 1
        jne fara_LBB59_40
        cmp r11d, r12d
        je fara_LBB59_41
fara_LBB59_40:
        mov edx, eax
        neg edx
        cmovs edx, eax
        xor edx, 1
        mov eax, ecx
        xor eax, r15d
        or eax, edx
        sete al
        or al, r14b
        test al, 1
        je fara_LBB59_57
fara_LBB59_41:
        mov rbx, rdi
        call _Z13flipTwoBlocksii
        cmp byte[_ZL5dirty], 1
        jne fara_LBB59_43
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB59_43:
        mov byte[_ZL5dirty], 0
        mov edi, 15
        mov edx, 16
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call _Z14findBlockLinesv
        test eax, eax
        jle fara_LBB59_108
        test r14b, r14b
        je fara_LBB59_46
        dec dword[bonusDiagBlock]
        call _Z11drawBonusesv
fara_LBB59_46:
        mov dword[selectedBlock], -1
        align 16, 0x90
fara_LBB59_47:
        call _Z16exterminateLinesv
        test al, al
        je fara_LBB59_51
        call _Z13fadeOutBlocksv
        align 16, 0x90
fara_LBB59_49:
        call _Z15insertNewBlocksv
        test eax, eax
        jle fara_LBB59_47
        call _Z14fallDownBlocksv
        jmp fara_LBB59_49
fara_LBB59_80:
        mov byte[_ZL5dirty], 1
        mov dword[selectedBlock], -1
        jmp fara_LBB59_72
fara_LBB59_51:
        call _Z9drawScorev
        mov eax, dword[insertedBlocksCount]
        mov ecx, dword[levelBlocksLimit]
        cmp eax, ecx
        cmovl ecx, eax
        imul ecx, dword[levelProgressStep]
        lea eax, [rcx + 1023]
        test ecx, ecx
        cmovns eax, ecx
        sar eax, 10
        mov dword[levelProgressCount], eax
        call _Z14drawGameMetersv
        mov eax, dword[insertedBlocksCount]
        cmp eax, dword[levelBlocksLimit]
        jg fara_LBB59_52
        call _Z12checkGameOutv
        mov byte[mouseButtonDisabled], al
        test al, al
        je fara_LBB59_109
        call _Z14DrawGameWindowv
        jmp fara_LBB59_109
fara_LBB59_82:
        mov al, 11
fara_LBB59_85:
        mov byte[r14 + r9], al
fara_LBB59_86:
        call _Z14findBlockLinesv
        test eax, eax
        jle fara_LBB59_100
        mov eax, dword[selectedBlock]
        cmp eax, -3
        je fara_LBB59_90
        cmp eax, -2
        jne fara_LBB59_91
        mov dword[bonusSomeBlock], 0
        jmp fara_LBB59_91
fara_LBB59_100:
        movzx eax, byte[rbp - 48]
        lea rcx, [gameMap]
        mov byte[r14 + rcx], al
        mov dword[selectedBlock], ebx
        lea rcx, [fishki]
        mov rax, qword[rcx + 8*rax]
        mov rax, qword[rax + 16]
        lea ecx, [r15 + 4*r15]
        lea r8d, [r15 + 8*rcx]
        lea ecx, [r15 + 8*rcx + 136]
        lea edx, [r12 + 4*r12]
        lea edx, [r12 + 8*rdx]
        mov r9d, dword[_ZL11left_offset]
        sub ecx, r9d
        sub edx, dword[_ZL10top_offset]
        add edx, 65
        mov esi, dword[_ZL5width]
        mov edi, dword[_ZL6height]
        mov r10d, esi
        imul r10d, edx
        add r8d, r10d
        add r8d, 136
        sub r8d, r9d
        xor r9d, r9d
        jmp fara_LBB59_101
        align 16, 0x90
fara_LBB59_106:
        inc r9d
        add r8, rsi
        cmp r9d, 41
        je fara_LBB59_107
fara_LBB59_101:
        lea r10d, [rdx + r9]
        xor r11d, r11d
        jmp fara_LBB59_102
        align 16, 0x90
fara_LBB59_105:
        add rax, 3
        inc r11
        cmp r11, 41
        je fara_LBB59_106
fara_LBB59_102:
        lea ebx, [rcx + r11]
        cmp ebx, esi
        jae fara_LBB59_105
        cmp r10d, edi
        jae fara_LBB59_105
        movzx ebx, byte[rax + 2]
        movzx r14d, word[rax]
        shl ebx, 16
        or ebx, r14d
        lea r14d, [r8 + r11]
        movsxd r14, r14d
        mov dword[r13 + 4*r14], ebx
        jmp fara_LBB59_105
fara_LBB59_107:
        mov byte[_ZL5dirty], 1
        call _Z11drawBonusesv
        jmp fara_LBB59_109
fara_LBB59_108:
        mov esi, dword[selectedBlock]
        mov edi, ebx
        call _Z13flipTwoBlocksii
        mov dword[selectedBlock], -1
        jmp fara_LBB59_109
fara_LBB59_90:
        mov byte[bonusFreeBlock], 0
fara_LBB59_91:
        call _Z11drawBonusesv
        call _Z11drawGameMapv
        cmp byte[_ZL5dirty], 1
        jne fara_LBB59_93
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB59_93:
        mov byte[_ZL5dirty], 0
        mov edi, 15
        mov edx, 16
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[selectedBlock], -1
        align 16, 0x90
fara_LBB59_94:
        call _Z16exterminateLinesv
        test al, al
        je fara_LBB59_98
        call _Z13fadeOutBlocksv
        align 16, 0x90
fara_LBB59_96:
        call _Z15insertNewBlocksv
        test eax, eax
        jle fara_LBB59_94
        call _Z14fallDownBlocksv
        jmp fara_LBB59_96
fara_LBB59_98:
        call _Z9drawScorev
        mov eax, dword[insertedBlocksCount]
        mov ecx, dword[levelBlocksLimit]
        cmp eax, ecx
        cmovl ecx, eax
        imul ecx, dword[levelProgressStep]
        lea eax, [rcx + 1023]
        test ecx, ecx
        cmovns eax, ecx
        sar eax, 10
        mov dword[levelProgressCount], eax
        call _Z14drawGameMetersv
        mov eax, dword[insertedBlocksCount]
        cmp eax, dword[levelBlocksLimit]
        jle fara_LBB59_99
fara_LBB59_52:
        cmp byte[_ZL5dirty], 1
        jne fara_LBB59_54
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB59_54:
        mov byte[_ZL5dirty], 0
        mov edi, 15
        mov edx, 50
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov eax, dword[gameLevel]
        lea ecx, [rax + 1]
        mov dword[gameLevel], ecx
        imul ecx, eax, 50
        add ecx, 100
        mov edx, 10
        sub edx, eax
        imul esi, edx, 50
        cmp eax, 5
        cmovge esi, ecx
        mov dword[selectedBlock], -1
        mov dword[levelBlocksLimit], esi
        mov dword[insertedBlocksCount], 0
        mov dword[levelProgressCount], 0
        mov eax, 336896
        xor edx, edx
        idiv esi
        lea edi, [rsi + 3]
        test esi, esi
        cmovns edi, esi
        mov dword[levelProgressStep], eax
        sar edi, 2
        mov dword[bonusSomeBlockEdge], edi
        movsxd rcx, esi
        imul rsi, rcx, 1431655766
        mov rax, rsi
        shr rax, 63
        shr rsi, 32
        add esi, eax
        mov dword[bonusFreeBlockEdge], esi
        sar ecx, 1
        mov dword[bonusDiagBlockEdge], ecx
        mov eax, 37888
        xor edx, edx
        idiv edi
        mov edx, dword[bonusSomeBlockCount]
        cmp edx, edi
        cmovl edi, edx
        mov dword[bonusSomeBlockProgressStep], eax
        imul edi, eax
        lea eax, [rdi + 1023]
        test edi, edi
        cmovns eax, edi
        sar eax, 10
        mov dword[bonusSomeBlockProgressCount], eax
        mov eax, 37888
        xor edx, edx
        idiv esi
        mov edx, dword[bonusFreeBlockCount]
        cmp edx, esi
        cmovl esi, edx
        mov dword[bonusFreeBlockProgressStep], eax
        imul esi, eax
        lea eax, [rsi + 1023]
        test esi, esi
        cmovns eax, esi
        sar eax, 10
        mov dword[bonusFreeBlockProgressCount], eax
        mov eax, 37888
        xor edx, edx
        idiv ecx
        mov edx, dword[bonusDiagBlockCount]
        cmp edx, ecx
        cmovl ecx, edx
        mov dword[bonusDiagBlockProgressStep], eax
        imul ecx, eax
        lea eax, [rcx + 1023]
        test ecx, ecx
        cmovns eax, ecx
        sar eax, 10
        mov dword[bonusDiagBlockProgressCount], eax
        call _Z14drawGameMetersv
        call _Z12drawLevelNumv
        jmp fara_LBB59_109
fara_LBB59_99:
        call _Z12checkGameOutv
        mov byte[mouseButtonDisabled], al
fara_LBB59_109:
        movzx eax, byte[_ZL5dirty]
        movaps xmm0, dqword[fara_LCPI59_0]
        movaps dqword[_ZL7buttons+160], xmm0
        cmp al, 1
        jne fara_LBB59_112
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        jmp fara_LBB59_111
fara_LBB59_57:
        mov qword[rbp - 48], rdi
        movzx eax, byte[rsi + r9]
        lea rdx, [fishki]
        mov rax, qword[rdx + 8*rax]
        mov rdx, qword[rax]
        lea eax, [rcx + 4*rcx]
        lea r10d, [rcx + 8*rax]
        lea r8d, [rcx + 8*rax + 136]
        lea eax, [r11 + 4*r11]
        lea r9d, [r11 + 8*rax]
        mov eax, dword[_ZL11left_offset]
        sub r8d, eax
        mov ecx, dword[_ZL10top_offset]
        mov dword[rbp - 52], ecx
        sub r9d, ecx
        add r9d, 65
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        mov ecx, edi
        imul ecx, r9d
        add r10d, ecx
        add r10d, 136
        mov dword[rbp - 56], eax
        sub r10d, eax
        xor r11d, r11d
        jmp fara_LBB59_58
        align 16, 0x90
fara_LBB59_63:
        inc r11d
        add r10, rdi
        cmp r11d, 41
        je fara_LBB59_64
fara_LBB59_58:
        lea r14d, [r9 + r11]
        xor ecx, ecx
        jmp fara_LBB59_59
        align 16, 0x90
fara_LBB59_62:
        add rdx, 3
        inc rcx
        cmp rcx, 41
        je fara_LBB59_63
fara_LBB59_59:
        lea eax, [r8 + rcx]
        cmp eax, edi
        jae fara_LBB59_62
        cmp r14d, esi
        jae fara_LBB59_62
        movzx eax, byte[rdx + 2]
        movzx ebx, word[rdx]
        shl eax, 16
        or eax, ebx
        lea ebx, [r10 + rcx]
        movsxd rbx, ebx
        mov dword[r13 + 4*rbx], eax
        jmp fara_LBB59_62
fara_LBB59_64:
        mov rax, qword[rbp - 48]
        mov dword[selectedBlock], eax
        mov eax, eax
        lea rcx, [gameMap]
        movzx eax, byte[rax + rcx]
        lea rcx, [fishki]
        mov rax, qword[rcx + 8*rax]
        mov rdx, qword[rax + 16]
        lea eax, [r15 + 4*r15]
        lea ecx, [r15 + 8*rax]
        lea r8d, [r15 + 8*rax + 136]
        lea eax, [r12 + 4*r12]
        lea r9d, [r12 + 8*rax]
        mov r10d, dword[rbp - 56]
        sub r8d, r10d
        sub r9d, dword[rbp - 52]
        add r9d, 65
        mov eax, edi
        imul eax, r9d
        add ecx, eax
        add ecx, 136
        sub ecx, r10d
        xor eax, eax
        jmp fara_LBB59_65
        align 16, 0x90
fara_LBB59_70:
        inc eax
        add rcx, rdi
        cmp eax, 41
        je fara_LBB59_71
fara_LBB59_65:
        lea r10d, [r9 + rax]
        xor r11d, r11d
        jmp fara_LBB59_66
        align 16, 0x90
fara_LBB59_69:
        add rdx, 3
        inc r11
        cmp r11, 41
        je fara_LBB59_70
fara_LBB59_66:
        lea ebx, [r8 + r11]
        cmp ebx, edi
        jae fara_LBB59_69
        cmp r10d, esi
        jae fara_LBB59_69
        movzx ebx, byte[rdx + 2]
        movzx r14d, word[rdx]
        shl ebx, 16
        or ebx, r14d
        lea r14d, [rcx + r11]
        movsxd r14, r14d
        mov dword[r13 + 4*r14], ebx
        jmp fara_LBB59_69
fara_LBB59_71:
        mov byte[_ZL5dirty], 1
fara_LBB59_72:
        movaps xmm0, dqword[fara_LCPI59_0]
        movaps dqword[_ZL7buttons+160], xmm0
fara_LBB59_111:
        call present
fara_LBB59_112:
        mov byte[_ZL5dirty], 0
        jmp fara_LBB59_8
fara_LBB59_13:
        xorps xmm0, xmm0
        movaps dqword[_ZL7buttons+160], xmm0
        mov eax, dword[gameLevel]
        cmp eax, dword[maxGameLevel]
        jle fara_LBB59_15
        mov dword[maxGameLevel], eax
fara_LBB59_15:
        mov eax, 2
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fara_LBB59_128:
        call _Z11kos_ExitAppv
        align 16
fara_LCPI60_0:
        dd 445
        dd 23
        dd 54
        dd 20
        align 16, 0x90
_Z14DrawGameWindowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor eax, eax
        mov rdx, qword[gameWndTitle]
        align 16, 0x90
fara_LBB60_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne fara_LBB60_1
        mov edi, 13
        mov esi, 35
        xor r8d, r8d
        call native_call
        mov rax, qword[gameFace+8]
        test rax, rax
        je fara_LBB60_13
        movzx ecx, word[gameFace+18]
        test ecx, ecx
        je fara_LBB60_12
        mov edx, 1
        sub edx, dword[_ZL11left_offset]
        mov dword[rbp - 44], edx
        mov esi, dword[_ZL10top_offset]
        movzx edi, word[gameFace+16]
        mov r8d, dword[_ZL5width]
        mov r9d, dword[_ZL6height]
        mov r10d, 21
        mov edx, esi
        sub r10d, esi
        imul r10d, r8d
        xor r11d, r11d
        lea rbx, [frame]
        jmp fara_LBB60_5
        align 16, 0x90
fara_LBB60_11:
        inc r11d
        add r10d, r8d
        cmp r11d, ecx
        je fara_LBB60_12
fara_LBB60_5:
        test rdi, rdi
        je fara_LBB60_11
        mov r14d, r11d
        sub r14d, edx
        add r14d, 21
        mov esi, dword[rbp - 44]
        mov r15d, esi
        mov r12, rdi
        jmp fara_LBB60_7
        align 16, 0x90
fara_LBB60_10:
        add rax, 3
        inc r15d
        dec r12
        je fara_LBB60_11
fara_LBB60_7:
        cmp r15d, r8d
        jae fara_LBB60_10
        cmp r14d, r9d
        jae fara_LBB60_10
        movzx r13d, byte[rax + 2]
        movzx esi, word[rax]
        shl r13d, 16
        or r13d, esi
        lea esi, [r10 + r15]
        movsxd rsi, esi
        mov dword[rbx + 4*rsi], r13d
        jmp fara_LBB60_10
fara_LBB60_12:
        mov byte[_ZL5dirty], 1
fara_LBB60_13:
        call _Z11drawGameMapv
        call _Z14drawGameMetersv
        call _Z11drawBonusesv
        call _Z12drawLevelNumv
        call _Z9drawScorev
        cmp byte[mouseButtonDisabled], 1
        jne fara_LBB60_25
        movzx eax, word[gcx]
        mov ecx, eax
        add ecx, -159
        shr ecx, 31
        lea r8d, [rax + rcx]
        add r8d, -159
        sar r8d, 1
        movzx esi, word[gcy]
        lea ecx, [rsi - 11]
        shr ecx, 31
        add ecx, esi
        add ecx, -11
        sar ecx, 1
        mov r10d, dword[_ZL11left_offset]
        sub ecx, dword[_ZL10top_offset]
        mov edx, dword[_ZL5width]
        mov edi, edx
        imul edi, ecx
        add edi, r8d
        sub r8d, r10d
        mov r9d, dword[_ZL6height]
        sub edi, r10d
        xor r10d, r10d
        lea r11, [frame]
        jmp fara_LBB60_15
        align 16, 0x90
fara_LBB60_23:
        inc r10d
        add rdi, rdx
        cmp r10d, 32
        je fara_LBB60_24
fara_LBB60_15:
        lea ebx, [r10 + rcx]
        mov r14, -160
        jmp fara_LBB60_16
        align 16, 0x90
fara_LBB60_22:
        add r14, 2
        je fara_LBB60_23
fara_LBB60_16:
        lea r15d, [r8 + r14]
        add r15d, 160
        cmp r15d, edx
        jae fara_LBB60_19
        cmp ebx, r9d
        jae fara_LBB60_19
        lea r15d, [rdi + r14]
        add r15d, 160
        movsxd r15, r15d
        mov dword[r11 + 4*r15], 2327475
fara_LBB60_19:
        lea r15d, [r8 + r14]
        add r15d, 161
        cmp r15d, edx
        jae fara_LBB60_22
        cmp ebx, r9d
        jae fara_LBB60_22
        lea r15d, [rdi + r14]
        add r15d, 161
        movsxd r15, r15d
        mov dword[r11 + 4*r15], 2327475
        jmp fara_LBB60_22
fara_LBB60_24:
        mov byte[_ZL5dirty], 1
        mov rdi, 8589934497
        add rdi, rax
        shr rdi, 1
        add esi, 12
        shr esi, 1
        lea r8, [gameOverText]
        mov ecx, 16250871
        mov r9d, 16
        call _Z21kos_WriteTextToWindowiiijPKci
fara_LBB60_25:
        movaps xmm0, dqword[fara_LCPI60_0]
        movaps dqword[_ZL7buttons+160], xmm0
        cmp byte[_ZL5dirty], 1
        jne fara_LBB60_27
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB60_27:
        mov byte[_ZL5dirty], 0
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z13fadeOutBlocksv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov eax, dword[toRemoveList+8]
        mov qword[rbp - 48], rax
        xor ebx, ebx
        lea r14, [frame]
        jmp fara_LBB61_1
        align 16, 0x90
fara_LBB61_11:
        mov byte[_ZL5dirty], 1
        mov rbx, qword[rbp - 80]
fara_LBB61_25:
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB61_26:
        mov byte[_ZL5dirty], 0
        mov edi, 15
        mov edx, 3
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        inc rbx
        cmp rbx, 4
        je fara_LBB61_12
fara_LBB61_1:
        cmp dword[rbp - 48], 0
        jle fara_LBB61_24
        mov rax, qword[toRemoveList]
        mov qword[rbp - 80], rbx
        lea rcx, [rbx + 2*rbx]
        lea rdx, [gameBlocksZ]
        mov rdx, qword[rdx + 8*rcx + 8]
        mov rcx, -5043
        add rdx, rcx
        mov qword[rbp - 56], rdx
        mov ecx, dword[_ZL11left_offset]
        mov edx, dword[_ZL10top_offset]
        mov edi, dword[_ZL5width]
        mov r8d, dword[_ZL6height]
        mov esi, 136
        mov dword[rbp - 68], ecx
        sub esi, ecx
        mov dword[rbp - 60], esi
        mov ecx, 65
        mov dword[rbp - 64], edx
        sub ecx, edx
        mov qword[rbp - 88], rcx
        xor r11d, r11d
        jmp fara_LBB61_3
        align 16, 0x90
fara_LBB61_10:
        inc r11
        cmp r11, qword[rbp - 48]
        je fara_LBB61_11
fara_LBB61_3:
        movzx ecx, word[rax + 4*r11]
        lea edx, [rcx + 7]
        test cx, cx
        cmovns edx, ecx
        movsx esi, dx
        sar esi, 3
        and edx, -8
        sub ecx, edx
        movsx rdx, word[rax + 4*r11 + 2]
        imul r12, rdx, 5043
        add r12, qword[rbp - 56]
        lea edx, [rcx + 4*rcx]
        lea ebx, [rcx + 8*rdx]
        lea ecx, [rcx + 8*rdx]
        add ecx, 136
        movsx r13d, cx
        lea ecx, [rsi + 4*rsi]
        lea r15d, [rsi + 8*rcx]
        sub r13d, dword[rbp - 68]
        mov rcx, qword[rbp - 88]
        add ecx, r15d
        sub r15d, dword[rbp - 64]
        add r15d, 65
        imul ecx, edi
        movsx ebx, bx
        add ebx, dword[rbp - 60]
        add ebx, ecx
        xor edx, edx
        jmp fara_LBB61_4
        align 16, 0x90
fara_LBB61_9:
        inc edx
        add rbx, rdi
        cmp edx, 41
        je fara_LBB61_10
fara_LBB61_4:
        lea esi, [r15 + rdx]
        xor ecx, ecx
        jmp fara_LBB61_5
        align 16, 0x90
fara_LBB61_8:
        add r12, 3
        inc rcx
        cmp rcx, 41
        je fara_LBB61_9
fara_LBB61_5:
        lea r9d, [rcx + r13]
        cmp r9d, edi
        jae fara_LBB61_8
        cmp esi, r8d
        jae fara_LBB61_8
        movzx r9d, byte[r12 + 2]
        movzx r10d, word[r12]
        shl r9d, 16
        or r9d, r10d
        lea r10d, [rbx + rcx]
        movsxd r10, r10d
        mov dword[r14 + 4*r10], r9d
        jmp fara_LBB61_8
        align 16, 0x90
fara_LBB61_24:
        cmp byte[_ZL5dirty], 1
        je fara_LBB61_25
        jmp fara_LBB61_26
fara_LBB61_12:
        cmp dword[rbp - 48], 0
        jle fara_LBB61_30
        mov rax, qword[toRemoveList]
        mov qword[rbp - 56], rax
        mov ecx, dword[_ZL10top_offset]
        mov edx, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        xor edi, edi
        xor r8d, r8d
        sub r8d, dword[_ZL11left_offset]
        mov r9d, 65
        sub r9d, ecx
        jmp fara_LBB61_14
        align 16, 0x90
fara_LBB61_28:
        inc rdi
        cmp rdi, qword[rbp - 48]
        je fara_LBB61_29
fara_LBB61_14:
        mov rax, qword[rbp - 56]
        movzx r10d, word[rax + 4*rdi]
        lea r11d, [r10 + 7]
        test r10w, r10w
        cmovns r11d, r10d
        movsx ebx, r11w
        sar ebx, 3
        and r11d, -8
        sub r10d, r11d
        lea r11d, [r10 + 4*r10]
        lea r15d, [r10 + 8*r11]
        lea r10d, [rbx + 4*rbx]
        lea r10d, [rbx + 8*r10]
        lea r11d, [r9 + r10]
        sub r10d, ecx
        add r10d, 65
        movsx r15d, r15w
        add r15d, r8d
        imul r11d, edx
        add r11d, r15d
        xor ebx, ebx
        jmp fara_LBB61_15
        align 16, 0x90
fara_LBB61_27:
        inc ebx
        add r11, rdx
        cmp ebx, 41
        je fara_LBB61_28
fara_LBB61_15:
        lea r12d, [r10 + rbx]
        mov r13, -40
        jmp fara_LBB61_16
        align 16, 0x90
fara_LBB61_23:
        add r13, 2
fara_LBB61_16:
        lea eax, [r15 + r13]
        add eax, 176
        cmp eax, edx
        jae fara_LBB61_19
        cmp r12d, esi
        jae fara_LBB61_19
        lea eax, [r11 + r13]
        add eax, 176
        cdqe
        mov dword[r14 + 4*rax], 0
fara_LBB61_19:
        test r13, r13
        je fara_LBB61_27
        lea eax, [r15 + r13]
        add eax, 177
        cmp eax, edx
        jae fara_LBB61_23
        cmp r12d, esi
        jae fara_LBB61_23
        lea eax, [r11 + r13]
        add eax, 177
        cdqe
        mov dword[r14 + 4*rax], 0
        jmp fara_LBB61_23
fara_LBB61_29:
        mov byte[_ZL5dirty], 1
        jmp fara_LBB61_31
fara_LBB61_30:
        cmp byte[_ZL5dirty], 1
        jne fara_LBB61_32
fara_LBB61_31:
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB61_32:
        mov byte[_ZL5dirty], 0
        mov edi, 15
        mov edx, 16
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
        align 16, 0x90
_Z14fallDownBlocksv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov eax, dword[toFallList+8]
        mov qword[rbp - 80], rax
        mov eax, 1
        mov qword[rbp - 56], rax
        mov dword[rbp - 44], -40
        lea r12, [frame]
        jmp fara_LBB62_1
        align 16, 0x90
fara_LBB62_11:
        mov byte[_ZL5dirty], 1
fara_LBB62_13:
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB62_14:
        mov byte[_ZL5dirty], 0
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        add dword[rbp - 44], 2
        mov rax, qword[rbp - 56]
        cmp eax, 40
        lea eax, [rax + 2]
        mov qword[rbp - 56], rax
        jae fara_LBB62_15
fara_LBB62_1:
        cmp dword[rbp - 80], 0
        jle fara_LBB62_12
        mov rax, qword[toFallList]
        mov qword[rbp - 104], rax
        mov rcx, qword[rbp - 56]
        lea eax, [rcx - 41]
        mov qword[rbp - 96], rax
        mov eax, 41
        sub eax, ecx
        lea ecx, [rax + 4*rax]
        lea eax, [rax + 8*rcx]
        mov dword[rbp - 72], eax
        mov eax, dword[_ZL11left_offset]
        mov ecx, dword[_ZL10top_offset]
        mov r8d, dword[_ZL5width]
        mov r9d, dword[_ZL6height]
        mov edx, 136
        mov dword[rbp - 68], eax
        sub edx, eax
        mov qword[rbp - 88], rdx
        mov eax, 65
        mov dword[rbp - 64], ecx
        sub eax, ecx
        mov dword[rbp - 60], eax
        xor r13d, r13d
        jmp fara_LBB62_3
        align 16, 0x90
fara_LBB62_10:
        inc r13
        cmp r13, qword[rbp - 80]
        je fara_LBB62_11
fara_LBB62_3:
        mov rax, qword[rbp - 104]
        movsxd rdx, dword[rax + 4*r13]
        lea ecx, [rdx + 7]
        test edx, edx
        cmovns ecx, edx
        mov eax, ecx
        sar eax, 3
        lea esi, [rax + 4*rax]
        lea ebx, [rax + 8*rsi]
        mov rax, qword[rbp - 96]
        lea esi, [rax + rbx]
        xor r14d, r14d
        test esi, esi
        mov r15d, 0
        cmovg r15d, esi
        mov eax, 41
        cmovs eax, dword[rbp - 56]
        and ecx, -8
        mov edi, edx
        sub edi, ecx
        lea ecx, [rdi + 4*rdi]
        lea ecx, [rdi + 8*rcx]
        lea rdi, [gameMap]
        movzx edx, byte[rdx + rdi]
        sar esi, 31
        and esi, dword[rbp - 72]
        lea rdi, [fishki]
        mov rdi, qword[rdi + 8*rdx]
        lea rdx, [rsi + 2*rsi]
        add rdx, qword[rdi]
        mov rsi, qword[rbp - 88]
        add esi, ecx
        sub ecx, dword[rbp - 68]
        add ecx, 136
        sub r15d, dword[rbp - 64]
        add r15d, 65
        add ebx, dword[rbp - 44]
        test ebx, ebx
        cmovle ebx, r14d
        add ebx, dword[rbp - 60]
        imul ebx, r8d
        add ebx, esi
        jmp fara_LBB62_4
        align 16, 0x90
fara_LBB62_9:
        inc r14d
        add rbx, r8
        cmp r14d, eax
        je fara_LBB62_10
fara_LBB62_4:
        lea esi, [r15 + r14]
        xor edi, edi
        jmp fara_LBB62_5
        align 16, 0x90
fara_LBB62_8:
        add rdx, 3
        inc rdi
        cmp rdi, 41
        je fara_LBB62_9
fara_LBB62_5:
        lea r10d, [rcx + rdi]
        cmp r10d, r8d
        jae fara_LBB62_8
        cmp esi, r9d
        jae fara_LBB62_8
        movzx r10d, byte[rdx + 2]
        movzx r11d, word[rdx]
        shl r10d, 16
        or r10d, r11d
        lea r11d, [rbx + rdi]
        movsxd r11, r11d
        mov dword[r12 + 4*r11], r10d
        jmp fara_LBB62_8
        align 16, 0x90
fara_LBB62_12:
        cmp byte[_ZL5dirty], 1
        je fara_LBB62_13
        jmp fara_LBB62_14
fara_LBB62_15:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z9drawScorev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov ecx, dword[playerScore]
        xor eax, eax
        mov edx, 3435973837
        align 16, 0x90
fara_LBB63_1:
        mov esi, ecx
        imul rsi, rdx
        shr rsi, 35
        lea edi, [rsi + rsi]
        lea edi, [rdi + 4*rdi]
        mov r8d, ecx
        sub r8d, edi
        or r8b, 48
        mov edi, eax
        inc eax
        mov byte[rbp + rdi - 50], r8b
        cmp ecx, 9
        mov ecx, esi
        ja fara_LBB63_1
        test eax, eax
        je fara_LBB63_3
        mov ecx, eax
        test cl, 7
        je fara_LBB63_5
        mov esi, eax
        and esi, 7
        lea rdx, [rbp - 61]
        align 16, 0x90
fara_LBB63_7:
        movzx edi, byte[rbp + rcx - 51]
        dec rcx
        mov byte[rdx], dil
        inc rdx
        dec rsi
        jne fara_LBB63_7
        jmp fara_LBB63_8
fara_LBB63_3:
        lea rsi, [rbp - 61]
        jmp fara_LBB63_10
fara_LBB63_5:
        lea rdx, [rbp - 61]
fara_LBB63_8:
        dec eax
        mov rsi, rdx
        cmp eax, 7
        jb fara_LBB63_10
        align 16, 0x90
fara_LBB63_9:
        movzx eax, byte[rbp + rcx - 51]
        mov byte[rdx], al
        movzx eax, byte[rbp + rcx - 52]
        mov byte[rdx + 1], al
        movzx eax, byte[rbp + rcx - 53]
        mov byte[rdx + 2], al
        movzx eax, byte[rbp + rcx - 54]
        mov byte[rdx + 3], al
        movzx eax, byte[rbp + rcx - 55]
        mov byte[rdx + 4], al
        movzx eax, byte[rbp + rcx - 56]
        mov byte[rdx + 5], al
        movzx eax, byte[rbp + rcx - 57]
        mov byte[rdx + 6], al
        lea rsi, [rdx + 8]
        movzx eax, byte[rbp + rcx - 58]
        mov byte[rdx + 7], al
        mov rdx, rsi
        add rcx, -8
        jne fara_LBB63_9
fara_LBB63_10:
        mov byte[rsi], 0
        mov eax, -1
        mov ecx, -130988
        align 16, 0x90
fara_LBB63_11:
        inc eax
        add ecx, 131060
        cmp byte[rbp + rax - 61], 0
        jne fara_LBB63_11
        test eax, eax
        jle fara_LBB63_23
        shr ecx, 1
        add ecx, 11
        mov rdx, -34560
        add rdx, qword[gameNumbers+8]
        mov qword[rbp - 88], rdx
        mov edx, dword[_ZL11left_offset]
        mov esi, dword[_ZL10top_offset]
        mov edi, dword[_ZL5width]
        mov r8d, dword[_ZL6height]
        mov r9d, 79
        sub r9d, esi
        imul r9d, edi
        sub r9d, edx
        mov qword[rbp - 80], r9
        neg edx
        movsxd rdx, edx
        mov qword[rbp - 72], rdx
        xor edx, edx
        lea rbx, [frame]
        jmp fara_LBB63_14
        align 16, 0x90
fara_LBB63_21:
        add ecx, 12
        mov rdx, qword[rbp - 96]
        inc rdx
        cmp rdx, rax
        je fara_LBB63_22
fara_LBB63_14:
        mov qword[rbp - 96], rdx
        movsx rdx, byte[rbp + rdx - 61]
        imul r14, rdx, 720
        add r14, qword[rbp - 88]
        movzx ecx, cx
        mov rdx, qword[rbp - 80]
        lea r15d, [rdx + rcx]
        mov rdx, qword[rbp - 72]
        lea r12, [rdx + rcx]
        xor edx, edx
        jmp fara_LBB63_15
        align 16, 0x90
fara_LBB63_20:
        inc edx
        add r15, rdi
        cmp edx, 20
        je fara_LBB63_21
fara_LBB63_15:
        mov r13d, edx
        sub r13d, esi
        add r13d, 79
        xor r10d, r10d
        jmp fara_LBB63_16
        align 16, 0x90
fara_LBB63_19:
        add r14, 3
        inc r10
        cmp r10, 12
        je fara_LBB63_20
fara_LBB63_16:
        lea r9d, [r12 + r10]
        cmp r9d, edi
        jae fara_LBB63_19
        cmp r13d, r8d
        jae fara_LBB63_19
        movzx r9d, byte[r14 + 2]
        movzx r11d, word[r14]
        shl r9d, 16
        or r9d, r11d
        lea r11d, [r15 + r10]
        movsxd r11, r11d
        mov dword[rbx + 4*r11], r9d
        jmp fara_LBB63_19
fara_LBB63_22:
        mov byte[_ZL5dirty], 1
fara_LBB63_23:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z12drawLevelNumv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4
        mov r8d, dword[gameLevel]
        mov rax, qword[gameNumbers+8]
        mov ebx, dword[_ZL11left_offset]
        mov ecx, dword[_ZL10top_offset]
        mov edx, dword[_ZL5width]
        mov r9d, 74
        mov esi, dword[_ZL6height]
        cmp r8d, 10
        jl fara_LBB64_9
        mov r9d, r8d
        mov r10d, 3435973837
        imul r10, r9
        shr r10, 35
        imul r9, r10, 429496730
        shr r9, 32
        add r9d, r9d
        lea r9d, [r9 + 4*r9]
        sub r10d, r9d
        imul r9d, r10d, 240
        lea r9, [r9 + 2*r9]
        add r9, rax
        mov r10d, 68
        sub r10d, ebx
        mov r11d, 111
        sub r11d, ecx
        imul r11d, edx
        mov dword[rbp - 44], ebx
        sub r11d, ebx
        add r11d, 68
        xor ebx, ebx
        lea r14, [frame]
        jmp fara_LBB64_2
        align 16, 0x90
fara_LBB64_7:
        inc ebx
        add r11, rdx
        cmp ebx, 20
        je fara_LBB64_8
fara_LBB64_2:
        mov r15d, ebx
        sub r15d, ecx
        add r15d, 111
        xor r12d, r12d
        jmp fara_LBB64_3
        align 16, 0x90
fara_LBB64_6:
        add r9, 3
        inc r12
        cmp r12, 12
        je fara_LBB64_7
fara_LBB64_3:
        lea r13d, [r10 + r12]
        cmp r13d, edx
        jae fara_LBB64_6
        cmp r15d, esi
        jae fara_LBB64_6
        movzx r13d, byte[r9 + 2]
        movzx edi, word[r9]
        shl r13d, 16
        or r13d, edi
        lea edi, [r11 + r12]
        movsxd rdi, edi
        mov dword[r14 + 4*rdi], r13d
        jmp fara_LBB64_6
fara_LBB64_8:
        mov r9d, 80
        mov ebx, dword[rbp - 44]
fara_LBB64_9:
        movsxd rdi, r8d
        imul rdi, rdi, 1717986919
        mov r10, rdi
        shr r10, 63
        shr rdi, 34
        add edi, r10d
        add edi, edi
        lea edi, [rdi + 4*rdi]
        sub r8d, edi
        imul edi, r8d, 240
        movsxd rdi, edi
        lea rdi, [rdi + 2*rdi]
        add rax, rdi
        mov r8d, 111
        sub r8d, ecx
        imul r8d, edx
        add r8d, r9d
        sub r8d, ebx
        neg ebx
        movsxd r10, ebx
        mov edi, r9d
        add rdi, r10
        xor r9d, r9d
        lea r10, [frame]
        jmp fara_LBB64_10
        align 16, 0x90
fara_LBB64_15:
        inc r9d
        add r8, rdx
        cmp r9d, 20
        je fara_LBB64_16
fara_LBB64_10:
        mov r11d, r9d
        sub r11d, ecx
        add r11d, 111
        xor ebx, ebx
        jmp fara_LBB64_11
        align 16, 0x90
fara_LBB64_14:
        add rax, 3
        inc rbx
        cmp rbx, 12
        je fara_LBB64_15
fara_LBB64_11:
        lea r14d, [rdi + rbx]
        cmp r14d, edx
        jae fara_LBB64_14
        cmp r11d, esi
        jae fara_LBB64_14
        movzx r14d, byte[rax + 2]
        movzx r15d, word[rax]
        shl r14d, 16
        or r14d, r15d
        lea r15d, [r8 + rbx]
        movsxd r15, r15d
        mov dword[r10 + 4*r15], r14d
        jmp fara_LBB64_14
fara_LBB64_16:
        mov byte[_ZL5dirty], 1
        add rsp, 4
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
__dtor_mainWndFace:
        mov rax, qword[mainWndFace+8]
        test rax, rax
        je fara_LBB65_2
        push rbp
        mov rbp, rsp
        mov dword[rax - 4], 0
        pop rbp
fara_LBB65_2:
        ret
        align 16, 0x90
_Z11MainWndLoopv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[maxGameLevel]
        mov dword[startGameLevel], eax
        cmp byte[_ZZ11MainWndLoopvE9firstTime], 0
        jne fara_LBB66_2
        movzx eax, word[mainWndFace+16]
        mov word[mcx], ax
        movzx eax, word[mainWndFace+18]
        mov word[mcy], ax
        mov byte[_ZZ11MainWndLoopvE9firstTime], 1
        call _Z14DrawMainWindowv
fara_LBB66_2:
        movzx edx, word[mcx]
        inc edx
        movzx ecx, word[mcy]
        add ecx, 21
        call _Z16kos_ChangeWindowiiii
        mov ebx, 27
        jmp fara_LBB66_3
fara_LBB66_13:
        cmp eax, 1
        je fara_LBB66_21
        align 16, 0x90
fara_LBB66_3:
        call _Z16kos_WaitForEventv
        cmp eax, 3
        je fara_LBB66_11
        cmp eax, 2
        je fara_LBB66_7
        cmp eax, 1
        jne fara_LBB66_3
        call _Z14DrawMainWindowv
        jmp fara_LBB66_3
        align 16, 0x90
fara_LBB66_7:
        call key_event
        mov ecx, eax
        and ecx, -256
        cmp ecx, 256
        mov ecx, eax
        cmove ecx, ebx
        test ax, ax
        sets al
        test cl, cl
        sete dl
        or dl, al
        jne fara_LBB66_3
        cmp cl, 13
        je fara_LBB66_20
        movzx eax, cl
        cmp eax, 27
        jne fara_LBB66_3
        jmp fara_LBB66_10
        align 16, 0x90
fara_LBB66_11:
        mov eax, dword[_ZL6button]
        cmp eax, 4
        je fara_LBB66_14
        cmp eax, 5
        jne fara_LBB66_13
        mov ecx, dword[startGameLevel]
        lea eax, [rcx + 1]
        mov dword[startGameLevel], eax
        mov eax, dword[maxGameLevel]
        cmp ecx, eax
        jge fara_LBB66_18
        call _Z14DrawMainWindowv
        jmp fara_LBB66_3
fara_LBB66_14:
        mov eax, dword[startGameLevel]
        lea ecx, [rax - 1]
        mov dword[startGameLevel], ecx
        cmp eax, 1
        jg fara_LBB66_16
        mov dword[startGameLevel], 1
        jmp fara_LBB66_3
fara_LBB66_18:
        mov dword[startGameLevel], eax
        jmp fara_LBB66_3
fara_LBB66_16:
        call _Z14DrawMainWindowv
        jmp fara_LBB66_3
fara_LBB66_10:
        mov eax, 1
        jmp fara_LBB66_21
fara_LBB66_20:
        mov eax, 2
fara_LBB66_21:
        xorps xmm0, xmm0
        movaps dqword[_ZL7buttons+64], xmm0
        movaps dqword[_ZL7buttons+80], xmm0
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_Z14DrawMainWindowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        xor eax, eax
        lea rdx, [mainWndTitle]
        align 16, 0x90
fara_LBB67_1:
        mov ecx, eax
        inc eax
        cmp byte[rcx + rdx], 0
        jne fara_LBB67_1
        lea rdx, [mainWndTitle]
        mov edi, 13
        mov esi, 35
        xor r8d, r8d
        call native_call
        mov rax, qword[mainWndFace+8]
        test rax, rax
        je fara_LBB67_13
        movzx ecx, word[mainWndFace+18]
        test ecx, ecx
        je fara_LBB67_12
        mov edx, 1
        sub edx, dword[_ZL11left_offset]
        mov dword[rbp - 44], edx
        mov esi, dword[_ZL10top_offset]
        movzx edi, word[mainWndFace+16]
        mov r8d, dword[_ZL5width]
        mov r9d, dword[_ZL6height]
        mov r10d, 21
        mov edx, esi
        sub r10d, esi
        imul r10d, r8d
        xor r11d, r11d
        lea rbx, [frame]
        jmp fara_LBB67_5
        align 16, 0x90
fara_LBB67_11:
        inc r11d
        add r10d, r8d
        cmp r11d, ecx
        je fara_LBB67_12
fara_LBB67_5:
        test rdi, rdi
        je fara_LBB67_11
        mov r14d, r11d
        sub r14d, edx
        add r14d, 21
        mov esi, dword[rbp - 44]
        mov r15d, esi
        mov r12, rdi
        jmp fara_LBB67_7
        align 16, 0x90
fara_LBB67_10:
        add rax, 3
        inc r15d
        dec r12
        je fara_LBB67_11
fara_LBB67_7:
        cmp r15d, r8d
        jae fara_LBB67_10
        cmp r14d, r9d
        jae fara_LBB67_10
        movzx r13d, byte[rax + 2]
        movzx esi, word[rax]
        shl r13d, 16
        or r13d, esi
        lea esi, [r10 + r15]
        movsxd rsi, esi
        mov dword[rbx + 4*rsi], r13d
        jmp fara_LBB67_10
fara_LBB67_12:
        mov byte[_ZL5dirty], 1
fara_LBB67_13:
        lea r8, [mainWndMenuStart]
        mov edi, 8
        mov esi, 32
        xor ecx, ecx
        mov r9d, 18
        call _Z21kos_WriteTextToWindowiiijPKci
        lea rcx, [mainWndMenuLevel]
        lea rax, [rbp - 128]
        mov edx, dword[startGameLevel]
        align 16, 0x90
fara_LBB67_14:
        movzx esi, byte[rcx]
        test esi, esi
        je fara_LBB67_17
        cmp esi, 37
        je fara_LBB67_17
        inc rcx
        mov byte[rax], sil
        inc rax
        jmp fara_LBB67_14
fara_LBB67_17:
        xor ecx, ecx
        mov esi, 3435973837
        align 16, 0x90
fara_LBB67_18:
        mov edi, edx
        imul rdi, rsi
        shr rdi, 35
        lea r8d, [rdi + rdi]
        lea r8d, [r8 + 4*r8]
        mov r9d, edx
        sub r9d, r8d
        or r9b, 48
        mov r8d, ecx
        inc ecx
        mov byte[rbp + r8 - 54], r9b
        cmp edx, 9
        mov edx, edi
        ja fara_LBB67_18
        test ecx, ecx
        je fara_LBB67_20
        mov edx, ecx
        test dl, 7
        je fara_LBB67_22
        mov esi, ecx
        and esi, 7
        xor edi, edi
        align 16, 0x90
fara_LBB67_24:
        movzx r8d, byte[rbp + rdx - 55]
        dec rdx
        mov byte[rax + rdi], r8b
        inc rdi
        cmp rsi, rdi
        jne fara_LBB67_24
        add rax, rdi
        mov rsi, rax
        jmp fara_LBB67_26
fara_LBB67_20:
        mov rsi, rax
        jmp fara_LBB67_28
fara_LBB67_22:
fara_LBB67_26:
        dec ecx
        cmp ecx, 7
        jb fara_LBB67_28
        align 16, 0x90
fara_LBB67_27:
        movzx ecx, byte[rbp + rdx - 55]
        mov byte[rax], cl
        movzx ecx, byte[rbp + rdx - 56]
        mov byte[rax + 1], cl
        movzx ecx, byte[rbp + rdx - 57]
        mov byte[rax + 2], cl
        movzx ecx, byte[rbp + rdx - 58]
        mov byte[rax + 3], cl
        movzx ecx, byte[rbp + rdx - 59]
        mov byte[rax + 4], cl
        movzx ecx, byte[rbp + rdx - 60]
        mov byte[rax + 5], cl
        movzx ecx, byte[rbp + rdx - 61]
        mov byte[rax + 6], cl
        lea rsi, [rax + 8]
        movzx ecx, byte[rbp + rdx - 62]
        mov byte[rax + 7], cl
        mov rax, rsi
        add rdx, -8
        jne fara_LBB67_27
fara_LBB67_28:
        mov byte[rsi], 0
        mov r9d, -1
        align 16, 0x90
fara_LBB67_29:
        inc r9d
        cmp byte[rbp + r9 - 128], 0
        jne fara_LBB67_29
        lea r8, [rbp - 128]
        mov edi, 8
        mov esi, 64
        xor ecx, ecx
        call _Z21kos_WriteTextToWindowiiijPKci
        movzx edi, word[mcx]
        add edi, -29
        mov esi, 64
        mov edx, 12
        mov ecx, 12
        mov r8d, 4
        mov r9d, 13421772
        call _Z16kos_DefineButtoniiiijj
        movzx edi, word[mcx]
        mov ecx, dword[_ZL11left_offset]
        mov eax, edi
        mov dword[rbp - 60], ecx
        sub eax, ecx
        lea r9d, [rax - 26]
        mov esi, dword[_ZL10top_offset]
        mov ebx, dword[_ZL5width]
        mov r14d, dword[_ZL6height]
        cmp r9d, ebx
        setae dl
        lea ecx, [rax - 25]
        mov r11d, 69
        mov dword[rbp - 44], esi
        sub r11d, esi
        cmp r11d, r14d
        setae sil
        mov r8d, r11d
        imul r8d, ebx
        lea r10d, [r8 + rax]
        add r10d, -26
        or sil, dl
        jne fara_LBB67_32
        movzx edx, byte[bmPMButton+38]
        movzx esi, word[bmPMButton+36]
        shl edx, 16
        or edx, esi
        movsxd rsi, r10d
        lea r8, [frame]
        mov dword[r8 + 4*rsi], edx
fara_LBB67_32:
        lea edx, [rax - 24]
        cmp r11d, r14d
        setae sil
        cmp ecx, ebx
        setae r8b
        or r8b, sil
        jne fara_LBB67_34
        movzx esi, byte[bmPMButton+41]
        movzx r8d, word[bmPMButton+39]
        shl esi, 16
        or esi, r8d
        lea r8d, [r10 + 1]
        movsxd r8, r8d
        lea r13, [frame]
        mov dword[r13 + 4*r8], esi
fara_LBB67_34:
        lea esi, [rax - 23]
        cmp r11d, r14d
        setae r8b
        cmp edx, ebx
        setae r13b
        or r13b, r8b
        jne fara_LBB67_36
        movzx r8d, byte[bmPMButton+44]
        movzx r13d, word[bmPMButton+42]
        shl r8d, 16
        or r8d, r13d
        lea r13d, [r10 + 2]
        movsxd r13, r13d
        lea r15, [frame]
        mov dword[r15 + 4*r13], r8d
fara_LBB67_36:
        lea r8d, [rax - 22]
        cmp r11d, r14d
        setae r15b
        cmp esi, ebx
        setae r13b
        or r13b, r15b
        jne fara_LBB67_38
        movzx r15d, byte[bmPMButton+47]
        movzx r13d, word[bmPMButton+45]
        shl r15d, 16
        or r15d, r13d
        lea r13d, [r10 + 3]
        movsxd r13, r13d
        lea r12, [frame]
        mov dword[r12 + 4*r13], r15d
fara_LBB67_38:
        add eax, -21
        cmp r11d, r14d
        setae r15b
        cmp r8d, ebx
        setae r12b
        or r12b, r15b
        jne fara_LBB67_40
        movzx r15d, byte[bmPMButton+50]
        movzx r12d, word[bmPMButton+48]
        shl r15d, 16
        or r15d, r12d
        lea r12d, [r10 + 4]
        movsxd r12, r12d
        lea r13, [frame]
        mov dword[r13 + 4*r12], r15d
fara_LBB67_40:
        cmp r11d, r14d
        setae r11b
        cmp eax, ebx
        setae r15b
        or r15b, r11b
        jne fara_LBB67_42
        movzx r11d, byte[bmPMButton+53]
        movzx r15d, word[bmPMButton+51]
        shl r11d, 16
        or r11d, r15d
        add r10d, 5
        movsxd r10, r10d
        lea r15, [frame]
        mov dword[r15 + 4*r10], r11d
fara_LBB67_42:
        cmp r9d, ebx
        setae r15b
        mov r11d, 70
        mov r13d, dword[rbp - 44]
        sub r11d, r13d
        cmp r11d, r14d
        setae r12b
        mov r10d, r11d
        imul r10d, ebx
        add r10d, r9d
        or r12b, r15b
        jne fara_LBB67_44
        movzx r9d, byte[bmPMButton+56]
        movzx r15d, word[bmPMButton+54]
        shl r9d, 16
        or r9d, r15d
        movsxd r15, r10d
        lea r12, [frame]
        mov dword[r12 + 4*r15], r9d
fara_LBB67_44:
        cmp r11d, r14d
        setae r9b
        cmp ecx, ebx
        setae cl
        or cl, r9b
        jne fara_LBB67_46
        movzx ecx, byte[bmPMButton+59]
        movzx r9d, word[bmPMButton+57]
        shl ecx, 16
        or ecx, r9d
        lea r9d, [r10 + 1]
        movsxd r9, r9d
        lea r15, [frame]
        mov dword[r15 + 4*r9], ecx
fara_LBB67_46:
        cmp r11d, r14d
        setae cl
        cmp edx, ebx
        setae dl
        or dl, cl
        jne fara_LBB67_48
        movzx ecx, byte[bmPMButton+62]
        movzx edx, word[bmPMButton+60]
        shl ecx, 16
        or ecx, edx
        lea edx, [r10 + 2]
        movsxd rdx, edx
        lea r9, [frame]
        mov dword[r9 + 4*rdx], ecx
fara_LBB67_48:
        cmp r11d, r14d
        setae cl
        cmp esi, ebx
        setae dl
        or dl, cl
        jne fara_LBB67_50
        movzx ecx, byte[bmPMButton+65]
        movzx edx, word[bmPMButton+63]
        shl ecx, 16
        or ecx, edx
        lea edx, [r10 + 3]
        movsxd rdx, edx
        lea rsi, [frame]
        mov dword[rsi + 4*rdx], ecx
fara_LBB67_50:
        cmp r11d, r14d
        setae cl
        cmp r8d, ebx
        setae dl
        or dl, cl
        jne fara_LBB67_52
        movzx ecx, byte[bmPMButton+68]
        movzx edx, word[bmPMButton+66]
        shl ecx, 16
        or ecx, edx
        lea edx, [r10 + 4]
        movsxd rdx, edx
        lea rsi, [frame]
        mov dword[rsi + 4*rdx], ecx
fara_LBB67_52:
        cmp r11d, r14d
        setae cl
        cmp eax, ebx
        setae al
        or al, cl
        jne fara_LBB67_54
        movzx eax, byte[bmPMButton+71]
        movzx ecx, word[bmPMButton+69]
        shl eax, 16
        or eax, ecx
        add r10d, 5
        movsxd rcx, r10d
        lea rdx, [frame]
        mov dword[rdx + 4*rcx], eax
fara_LBB67_54:
        mov byte[_ZL5dirty], 1
        add edi, -16
        mov esi, 64
        mov edx, 12
        mov ecx, 12
        mov r8d, 5
        mov r9d, 13421772
        call _Z16kos_DefineButtoniiiijj
        movzx edx, word[mcx]
        mov eax, 67
        sub eax, r13d
        mov ecx, ebx
        imul ecx, eax
        add ecx, edx
        mov esi, dword[rbp - 60]
        sub edx, esi
        lea edi, [rdx - 13]
        mov dword[rbp - 44], edi
        lea edi, [rdx - 12]
        lea r8d, [rdx - 11]
        lea r9d, [rdx - 10]
        lea r10d, [rdx - 9]
        add edx, -8
        sub ecx, esi
        add ecx, -13
        mov r11d, 17
        lea r15, [bmPMButton]
        lea r12, [frame]
        jmp fara_LBB67_55
        align 16, 0x90
fara_LBB67_67:
        inc eax
        add ecx, ebx
        add r11, 18
        cmp r11, 125
        je fara_LBB67_68
fara_LBB67_55:
        cmp dword[rbp - 44], ebx
        setae r13b
        cmp eax, r14d
        setae sil
        or sil, r13b
        jne fara_LBB67_57
        movzx esi, byte[r11 + r15 - 15]
        movzx r13d, word[r11 + r15 - 17]
        shl esi, 16
        or esi, r13d
        movsxd r13, ecx
        mov dword[r12 + 4*r13], esi
fara_LBB67_57:
        cmp eax, r14d
        setae sil
        cmp edi, ebx
        setae r13b
        or r13b, sil
        jne fara_LBB67_59
        movzx esi, byte[r11 + r15 - 12]
        movzx r13d, word[r11 + r15 - 14]
        shl esi, 16
        or esi, r13d
        lea r13d, [rcx + 1]
        movsxd r13, r13d
        mov dword[r12 + 4*r13], esi
fara_LBB67_59:
        cmp eax, r14d
        setae sil
        cmp r8d, ebx
        setae r13b
        or r13b, sil
        jne fara_LBB67_61
        movzx esi, byte[r11 + r15 - 9]
        movzx r13d, word[r11 + r15 - 11]
        shl esi, 16
        or esi, r13d
        lea r13d, [rcx + 2]
        movsxd r13, r13d
        mov dword[r12 + 4*r13], esi
fara_LBB67_61:
        cmp eax, r14d
        setae sil
        cmp r9d, ebx
        setae r13b
        or r13b, sil
        jne fara_LBB67_63
        movzx esi, byte[r11 + r15 - 6]
        movzx r13d, word[r11 + r15 - 8]
        shl esi, 16
        or esi, r13d
        lea r13d, [rcx + 3]
        movsxd r13, r13d
        mov dword[r12 + 4*r13], esi
fara_LBB67_63:
        cmp eax, r14d
        setae sil
        cmp r10d, ebx
        setae r13b
        or r13b, sil
        jne fara_LBB67_65
        movzx esi, byte[r11 + r15 - 3]
        movzx r13d, word[r11 + r15 - 5]
        shl esi, 16
        or esi, r13d
        lea r13d, [rcx + 4]
        movsxd r13, r13d
        mov dword[r12 + 4*r13], esi
fara_LBB67_65:
        cmp eax, r14d
        setae sil
        cmp edx, ebx
        setae r13b
        or r13b, sil
        jne fara_LBB67_67
        movzx esi, byte[r11 + r15]
        movzx r13d, word[r11 + r15 - 2]
        shl esi, 16
        or esi, r13d
        lea r13d, [rcx + 5]
        movsxd r13, r13d
        mov dword[r12 + 4*r13], esi
        jmp fara_LBB67_67
fara_LBB67_68:
        mov byte[_ZL5dirty], 1
        movzx esi, word[mcy]
        add esi, 5
        lea r8, [mainWndCopyright]
        mov edi, 8
        mov ecx, 102
        mov r9d, 24
        call _Z21kos_WriteTextToWindowiiijPKci
        cmp byte[_ZL5dirty], 1
        jne fara_LBB67_70
        mov edi, dword[_ZL5width]
        mov esi, dword[_ZL6height]
        call present
fara_LBB67_70:
        mov byte[_ZL5dirty], 0
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z12ReleaseTop10v:
        mov rdi, qword[top10Heroes]
        test rdi, rdi
        je fara_LBB68_4
        push rbp
        mov rbp, rsp
        lea rsi, [heroTbl]
        mov edx, 160
        call memcpy
        mov rdi, qword[top10Heroes]
        call _ZN11hiScoreFile10SaveToDiskEv
        mov rax, qword[top10Heroes]
        test rax, rax
        je fara_LBB68_3
        mov dword[rax - 4], 0
fara_LBB68_3:
        pop rbp
fara_LBB68_4:
        ret
        align 16, 0x90
_ZN11hiScoreFile10SaveToDiskEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rdi
        mov rdi, qword[_ZL4heap]
        test rdi, rdi
        jne fara_LBB69_1
fara_LBB69_21:
        call _ZL4stopv
        align 16, 0x90
fara_LBB69_5:
        xor eax, eax
fara_LBB69_6:
        mov edx, dword[rdi + 8]
        cmp rdx, 6400
        jae fara_LBB69_7
fara_LBB69_20:
        mov rdi, rax
        test rax, rax
        je fara_LBB69_21
fara_LBB69_1:
        cmp dword[rdi + 12], 0
        mov rax, qword[rdi]
        jne fara_LBB69_20
        jmp fara_LBB69_2
        align 16, 0x90
fara_LBB69_4:
        mov ecx, dword[rax + 8]
        mov edx, dword[rdi + 8]
        add ecx, edx
        add ecx, 16
        mov dword[rdi + 8], ecx
        mov rax, qword[rax]
        mov qword[rdi], rax
fara_LBB69_2:
        test rax, rax
        je fara_LBB69_5
        cmp dword[rax + 12], 0
        je fara_LBB69_4
        jmp fara_LBB69_6
fara_LBB69_7:
        cmp edx, 6417
        jb fara_LBB69_9
        lea rcx, [rdi + 6416]
        add edx, -6416
        mov qword[rdi + 6416], rax
        mov dword[rdi + 6424], edx
        mov dword[rdi + 6428], 0
        mov qword[rdi], rcx
        mov dword[rdi + 8], 6400
        mov edx, 6400
fara_LBB69_9:
        mov dword[rdi + 12], 1
        add rdi, 16
        xor esi, esi
        call memset
        mov rbx, rax
        mov edi, 32
        mov r8d, dword[_ZL4seed]
        align 16, 0x90
fara_LBB69_10:
        mov ecx, r8d
        and ecx, -2147481738
        mov edx, ecx
        shr edx, 8
        mov esi, ecx
        shr esi, 24
        or esi, edx
        xor edx, edx
        xor cl, sil
        setnp dl
        lea r8d, [rdx + 2*r8]
        dec edi
        jne fara_LBB69_10
        xor r9d, r9d
        mov qword[rbp - 56], r8
        mov ecx, r8d
        align 16, 0x90
fara_LBB69_12:
        mov edx, 32
        align 16, 0x90
fara_LBB69_13:
        mov esi, ecx
        and esi, -2147481738
        mov edi, esi
        shr edi, 8
        mov r8d, esi
        shr r8d, 24
        or r8d, edi
        xor edi, edi
        xor sil, r8b
        setnp dil
        lea ecx, [rdi + 2*rcx]
        dec edx
        jne fara_LBB69_13
        mov edx, ecx
        imul rdx, rdx, 59534201
        shr rdx, 32
        mov esi, ecx
        sub esi, edx
        shr esi, 1
        add esi, edx
        shr esi, 8
        imul edx, esi, 505
        mov esi, ecx
        sub esi, edx
        mov dword[rbx + 8*r9], esi
        mov edx, 32
        align 16, 0x90
fara_LBB69_15:
        mov esi, ecx
        and esi, -2147481738
        mov edi, esi
        shr edi, 8
        mov r8d, esi
        shr r8d, 24
        or r8d, edi
        xor edi, edi
        xor sil, r8b
        setnp dil
        lea ecx, [rdi + 2*rcx]
        dec edx
        jne fara_LBB69_15
        mov edx, ecx
        imul rdx, rdx, 138547333
        shr rdx, 32
        mov esi, ecx
        sub esi, edx
        shr esi, 1
        add esi, edx
        shr esi, 4
        mov edx, esi
        shl edx, 5
        sub esi, edx
        lea edx, [rcx + rsi]
        inc edx
        mov dword[rbx + 8*r9 + 4], edx
        inc r9
        cmp r9, 800
        jne fara_LBB69_12
        mov dword[_ZL4seed], ecx
        mov r15d, 799
        align 16, 0x90
fara_LBB69_18:
        mov r12d, dword[rbx + 8*r15]
        add r12, r14
        movzx r13d, byte[rbx + 8*r15 + 4]
        mov edx, 4
        lea rdi, [rbp - 44]
        mov rsi, r12
        call memcpy
        mov eax, dword[rbp - 44]
        mov ecx, r13d
        rol eax, cl
        bswap eax
        mov dword[rbp - 44], eax
        mov edx, 4
        mov rdi, r12
        lea rsi, [rbp - 44]
        call memcpy
        add r15, -1
        jb fara_LBB69_18
        mov rax, qword[rbp - 56]
        mov dword[r14 + 508], eax
        mov dword[r14 + 512], 2
        mov dword[r14 + 524], 512
        mov rcx, qword[r14 + 528]
        lea rdx, [_ZL10score_path]
        mov edi, 11
        mov r8d, 512
        xor esi, esi
        call native_call
        test rax, rax
        setns al
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z12PrepareTop10v:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rdi, qword[_ZL4heap]
        test rdi, rdi
        jne fara_LBB70_1
fara_LBB70_18:
        call _ZL4stopv
        align 16, 0x90
fara_LBB70_5:
        xor eax, eax
fara_LBB70_6:
        mov edx, dword[rdi + 8]
        cmp rdx, 800
        jae fara_LBB70_7
fara_LBB70_17:
        mov rdi, rax
        test rax, rax
        je fara_LBB70_18
fara_LBB70_1:
        cmp dword[rdi + 12], 0
        mov rax, qword[rdi]
        jne fara_LBB70_17
        jmp fara_LBB70_2
        align 16, 0x90
fara_LBB70_4:
        mov ecx, dword[rax + 8]
        mov edx, dword[rdi + 8]
        add ecx, edx
        add ecx, 16
        mov dword[rdi + 8], ecx
        mov rax, qword[rax]
        mov qword[rdi], rax
fara_LBB70_2:
        test rax, rax
        je fara_LBB70_5
        cmp dword[rax + 12], 0
        je fara_LBB70_4
        jmp fara_LBB70_6
fara_LBB70_7:
        cmp edx, 817
        jb fara_LBB70_9
        lea rcx, [rdi + 816]
        add edx, -816
        mov qword[rdi + 816], rax
        mov dword[rdi + 824], edx
        mov dword[rdi + 828], 0
        mov qword[rdi], rcx
        mov dword[rdi + 8], 800
        mov edx, 800
fara_LBB70_9:
        mov dword[rdi + 12], 1
        add rdi, 16
        xor r14d, r14d
        xor esi, esi
        call memset
        mov rbx, rax
        mov qword[rax + 528], rax
        xorps xmm0, xmm0
        movups dqword[rax + 512], xmm0
        lea rax, [top10FilePath]
        align 16, 0x90
fara_LBB70_10:
        mov ecx, r14d
        inc r14d
        cmp byte[rcx + rax], 0
        jne fara_LBB70_10
        mov rdi, rbx
        add rdi, 536
        mov edx, r14d
        lea rsi, [top10FilePath]
        call memcpy
        xor eax, eax
        mov ecx, dword[_ZL4seed]
        align 16, 0x90
fara_LBB70_12:
        mov edx, 32
        align 16, 0x90
fara_LBB70_13:
        mov esi, ecx
        and esi, -2147481738
        mov edi, esi
        shr edi, 8
        mov r8d, esi
        shr r8d, 24
        or r8d, edi
        xor edi, edi
        xor sil, r8b
        setnp dil
        lea ecx, [rdi + 2*rcx]
        dec edx
        jne fara_LBB70_13
        mov dword[rbx + 4*rax], ecx
        inc rax
        cmp rax, 128
        jne fara_LBB70_12
        mov dword[_ZL4seed], ecx
        mov qword[top10Heroes], rbx
        mov rdi, rbx
        call _ZN11hiScoreFile12LoadFromDiskEv
        test al, al
        je fara_LBB70_19
        mov rsi, qword[top10Heroes]
        lea rdi, [heroTbl]
        mov edx, 160
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
fara_LBB70_19:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16, 0x90
_ZN11hiScoreFile12LoadFromDiskEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov qword[rdi + 512], 0
        mov rax, 2199023255552
        mov qword[rdi + 520], rax
        mov rsi, qword[rdi + 528]
        lea rdi, [_ZL10score_path]
        mov edx, 512
        call load_bounded
        mov ecx, dword[rbx + 524]
        cmp rax, rcx
        jne fara_LBB71_8
        mov qword[rbp - 56], rcx
        mov qword[rbp - 64], rax
        mov eax, dword[rbx + 508]
        cmp eax, 1
        adc eax, 0
        mov dword[_ZL4seed], eax
        xor r14d, r14d
        lea r15, [rbp - 44]
        align 16, 0x90
fara_LBB71_2:
        mov eax, 32
        mov r12d, dword[_ZL4seed]
        align 16, 0x90
fara_LBB71_3:
        mov ecx, r12d
        and ecx, -2147481738
        mov edx, ecx
        shr edx, 8
        mov esi, ecx
        shr esi, 24
        or esi, edx
        xor edx, edx
        xor cl, sil
        setnp dl
        lea r12d, [rdx + 2*r12]
        dec eax
        jne fara_LBB71_3
        mov ecx, 32
        mov eax, r12d
        align 16, 0x90
fara_LBB71_5:
        mov edx, eax
        and edx, -2147481738
        mov esi, edx
        shr esi, 8
        mov edi, edx
        shr edi, 24
        or edi, esi
        xor esi, esi
        xor dl, dil
        setnp sil
        lea eax, [rsi + 2*rax]
        dec ecx
        jne fara_LBB71_5
        mov ecx, r12d
        imul rcx, rcx, 59534201
        shr rcx, 32
        mov edx, r12d
        sub edx, ecx
        shr edx, 1
        add edx, ecx
        shr edx, 8
        imul ecx, edx, 505
        sub r12d, ecx
        mov dword[_ZL4seed], eax
        mov ecx, eax
        imul rcx, rcx, 138547333
        shr rcx, 32
        mov edx, eax
        sub edx, ecx
        shr edx, 1
        add edx, ecx
        shr edx, 4
        lea r13d, [rax + rdx]
        inc r13d
        add r12, rbx
        mov edx, 4
        mov rdi, r15
        mov rsi, r12
        call memcpy
        mov eax, dword[rbp - 44]
        bswap eax
        mov ecx, r13d
        ror eax, cl
        mov dword[rbp - 44], eax
        mov edx, 4
        mov rdi, r12
        mov rsi, r15
        call memcpy
        inc r14d
        cmp r14d, 800
        jne fara_LBB71_2
        call clock_ticks
        lea ecx, [rax + 1]
        cmp ecx, 1
        adc eax, 1
        mov dword[_ZL4seed], eax
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
fara_LBB71_8:
        cmp rax, rcx
        sete al
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z10SetUpTop10v:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        align 16, 0x90
fara_LBB72_2:
        mov edi, 15
        mov esi, 1
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        je fara_LBB72_3
        call key_event
        jmp fara_LBB72_2
fara_LBB72_3:
        mov edx, 176
        mov ecx, 144
        call _Z16kos_ChangeWindowiiii
        mov eax, dword[playerScore]
        cmp dword[heroTbl+12], eax
        jae fara_LBB72_13
        lea rdi, [heroTbl]
        jmp fara_LBB72_5
fara_LBB72_13:
        cmp dword[heroTbl+28], eax
        jae fara_LBB72_15
        lea rdi, [heroTbl+16]
        mov ebx, 1
        jmp fara_LBB72_5
fara_LBB72_15:
        cmp dword[heroTbl+44], eax
        jae fara_LBB72_17
        lea rdi, [heroTbl+32]
        mov ebx, 2
        jmp fara_LBB72_5
fara_LBB72_17:
        cmp dword[heroTbl+60], eax
        jae fara_LBB72_19
        lea rdi, [heroTbl+48]
        mov ebx, 3
        jmp fara_LBB72_5
fara_LBB72_19:
        cmp dword[heroTbl+76], eax
        jae fara_LBB72_21
        lea rdi, [heroTbl+64]
        mov ebx, 4
        jmp fara_LBB72_5
fara_LBB72_21:
        cmp dword[heroTbl+92], eax
        jae fara_LBB72_23
        lea rdi, [heroTbl+80]
        mov ebx, 5
        jmp fara_LBB72_5
fara_LBB72_23:
        cmp dword[heroTbl+108], eax
        jae fara_LBB72_25
        lea rdi, [heroTbl+96]
        mov ebx, 6
        jmp fara_LBB72_5
fara_LBB72_25:
        cmp dword[heroTbl+124], eax
        jae fara_LBB72_27
        lea rdi, [heroTbl+112]
        mov ebx, 7
fara_LBB72_5:
        xor eax, eax
fara_LBB72_6:
        mov esi, ebx
        mov ecx, 9
        mov edx, 9
        sub rdx, rsi
        test al, al
        jne fara_LBB72_9
        mov rax, rdx
        and rax, -2
        lea rsi, [heroTbl+144]
        align 16, 0x90
fara_LBB72_8:
        movaps xmm0, dqword[rsi - 32]
        movaps xmm1, dqword[rsi - 16]
        movaps dqword[rsi], xmm1
        movaps dqword[rsi - 16], xmm0
        add rsi, -32
        lea r8, [rax + rcx]
        add r8, -2
        add rcx, -2
        cmp r8, 9
        jne fara_LBB72_8
fara_LBB72_9:
        lea r14, [rdi + 12]
        test dl, 1
        je fara_LBB72_11
        lea rax, [heroTbl]
        shl rcx, 4
        movaps xmm0, dqword[rcx + rax - 16]
        movaps dqword[rcx + rax], xmm0
fara_LBB72_11:
        mov edx, 12
        mov esi, 46
        call memset
        mov eax, dword[playerScore]
        mov dword[r14], eax
        mov dword[enterName], ebx
        mov dword[enterCharNdx], 0
fara_LBB72_12:
        pop rbx
        pop r14
        pop rbp
        ret
fara_LBB72_27:
        cmp dword[heroTbl+140], eax
        jae fara_LBB72_29
        lea rdi, [heroTbl+128]
        mov ebx, 8
        mov al, 1
        jmp fara_LBB72_6
fara_LBB72_29:
        cmp dword[heroTbl+156], eax
        jae fara_LBB72_12
        lea r14, [heroTbl+156]
        mov ebx, 9
        lea rdi, [heroTbl+144]
        jmp fara_LBB72_11
        align 16, 0x90
_Z15DrawTop10Windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, dword[_ZL6height]
        test eax, eax
        jle fara_LBB73_14
        mov ecx, dword[_ZL5width]
        mov edx, dword[_ZL11left_offset]
        mov esi, dword[_ZL10top_offset]
        mov edi, ecx
        and edi, 2147483646
        mov r8d, edx
        neg r8d
        mov r9d, esi
        imul r9d, ecx
        add r9d, edx
        neg r9d
        xor r10d, r10d
        lea r11, [frame]
        jmp fara_LBB73_2
        align 16, 0x90
fara_LBB73_13:
        inc r10d
        add r9, rcx
        cmp r10d, eax
        je fara_LBB73_14
fara_LBB73_2:
        test ecx, ecx
        jle fara_LBB73_13
        mov ebx, r10d
        sub ebx, esi
        xor r14d, r14d
        cmp rcx, 1
        jne fara_LBB73_4
fara_LBB73_10:
        test cl, 1
        je fara_LBB73_13
        cmp ebx, eax
        setae r15b
        mov r12d, r14d
        sub r12d, edx
        cmp r12d, ecx
        setae r12b
        or r12b, r15b
        jne fara_LBB73_13
        imul ebx, ecx
        sub ebx, edx
        add ebx, r14d
        movsxd rbx, ebx
        mov dword[r11 + 4*rbx], 0
        jmp fara_LBB73_13
        align 16, 0x90
fara_LBB73_4:
        xor r14d, r14d
        jmp fara_LBB73_5
        align 16, 0x90
fara_LBB73_9:
        add r14, 2
        cmp rdi, r14
        je fara_LBB73_10
fara_LBB73_5:
        cmp ebx, eax
        setae r15b
        lea r12d, [r8 + r14]
        cmp r12d, ecx
        setae r12b
        or r12b, r15b
        jne fara_LBB73_7
        lea r15d, [r9 + r14]
        movsxd r15, r15d
        mov dword[r11 + 4*r15], 0
fara_LBB73_7:
        cmp ebx, eax
        setae r15b
        lea r12d, [r8 + r14]
        inc r12d
        cmp r12d, ecx
        setae r12b
        or r12b, r15b
        jne fara_LBB73_9
        lea r15d, [r9 + r14]
        inc r15d
        movsxd r15, r15d
        mov dword[r11 + 4*r15], 0
        jmp fara_LBB73_9
fara_LBB73_14:
        mov byte[_ZL5dirty], 1
        xor eax, eax
        lea rdx, [Top10WndTitle]
        align 16, 0x90
fara_LBB73_15:
        mov ecx, eax
        inc eax
        cmp byte[rcx + rdx], 0
        jne fara_LBB73_15
        lea rdx, [Top10WndTitle]
        xor r12d, r12d
        mov edi, 13
        mov esi, 35
        xor r8d, r8d
        call native_call
        mov ebx, 2
        lea r14, [heroTbl]
        mov r13d, 3518437209
        lea r15, [rbp - 52]
        align 16, 0x90
fara_LBB73_17:
        mov eax, dword[enterName]
        cmp r12, rax
        mov ecx, 16777215
        mov eax, 65280
        cmove ecx, eax
        mov edi, 6
        mov esi, ebx
        mov r8, r14
        mov r9d, 12
        call _Z21kos_WriteTextToWindowiiijPKci
        mov eax, dword[r14 + 12]
        mov ecx, eax
        imul rdx, rax, 1374389535
        imul rsi, rax, 274877907
        mov rdi, rax
        mov r8d, eax
        imul r9, rax, 1125899907
        imul r10, rax, 1801439851
        mov r11d, 3435973837
        imul rax, r11
        shr rax, 35
        lea r11d, [rax + rax]
        lea r11d, [r11 + 4*r11]
        sub ecx, r11d
        or cl, 48
        mov byte[rbp - 45], cl
        imul rcx, rax, 429496730
        shr rcx, 32
        add ecx, ecx
        lea ecx, [rcx + 4*rcx]
        sub eax, ecx
        or al, 48
        mov byte[rbp - 46], al
        shr rdx, 37
        imul rax, rdx, 429496730
        shr rax, 32
        add eax, eax
        lea eax, [rax + 4*rax]
        sub edx, eax
        or dl, 48
        mov byte[rbp - 47], dl
        shr rsi, 38
        imul rax, rsi, 429496730
        shr rax, 32
        add eax, eax
        lea eax, [rax + 4*rax]
        sub esi, eax
        or sil, 48
        mov byte[rbp - 48], sil
        imul rdi, r13
        shr rdi, 45
        imul rax, rdi, 429496730
        shr rax, 32
        add eax, eax
        lea eax, [rax + 4*rax]
        sub edi, eax
        or dil, 48
        mov byte[rbp - 49], dil
        shr r8d, 5
        imul rax, r8, 175921861
        shr rax, 39
        imul ecx, eax, 52429
        shr ecx, 18
        and ecx, -2
        lea ecx, [rcx + 4*rcx]
        sub eax, ecx
        or al, 48
        mov byte[rbp - 50], al
        shr r9, 50
        imul eax, r9d, 6554
        shr eax, 15
        and eax, -2
        lea eax, [rax + 4*rax]
        sub r9d, eax
        or r9b, 48
        mov byte[rbp - 51], r9b
        shr r10, 54
        imul eax, r10d, 6554
        shr eax, 15
        and eax, -2
        lea eax, [rax + 4*rax]
        sub r10d, eax
        or r10b, 48
        mov byte[rbp - 52], r10b
        mov edi, 112
        mov esi, ebx
        mov ecx, 16777045
        mov r8, r15
        mov r9d, 8
        call _Z21kos_WriteTextToWindowiiijPKci
        inc r12
        add ebx, 10
        add r14, 16
        cmp r12, 10
        jne fara_LBB73_17
        mov eax, dword[enterName]
        test eax, eax
        lea rcx, [top10str1]
        lea r8, [top10str2]
        cmovns r8, rcx
        shr eax, 31
        lea r9d, [rax + 2*rax]
        add r9d, 16
        mov edi, 6
        mov esi, 106
        mov ecx, 1073360
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z21kos_WriteTextToWindowiiijPKci
        align 16, 0x90
_Z9Top10Loopv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call _Z10SetUpTop10v
        mov ebx, 27
        lea r14, [heroTbl]
        jmp fara_LBB74_1
        align 16, 0x90
fara_LBB74_13:
        call _Z15DrawTop10Windowv
fara_LBB74_1:
        call _Z16kos_WaitForEventv
        cmp eax, 1
        je fara_LBB74_13
        cmp eax, 3
        je fara_LBB74_17
        cmp eax, 2
        jne fara_LBB74_1
        call key_event
        mov ecx, eax
        and ecx, -256
        cmp ecx, 256
        mov ecx, eax
        cmove ecx, ebx
        test ax, ax
        sets al
        test cl, cl
        sete dl
        or dl, al
        jne fara_LBB74_1
        movsxd rax, dword[enterName]
        test rax, rax
        js fara_LBB74_6
        cmp cl, 8
        je fara_LBB74_11
        movzx edx, cl
        cmp edx, 13
        jne fara_LBB74_14
        mov dword[enterName], -1
        call _Z15DrawTop10Windowv
        jmp fara_LBB74_1
        align 16, 0x90
fara_LBB74_17:
        cmp dword[_ZL6button], 1
        jne fara_LBB74_1
        jmp fara_LBB74_18
fara_LBB74_6:
        cmp cl, 27
        jne fara_LBB74_1
        jmp fara_LBB74_7
fara_LBB74_11:
        mov ecx, dword[enterCharNdx]
        test ecx, ecx
        jle fara_LBB74_13
        shl rax, 4
        add rax, r14
        dec ecx
        mov dword[enterCharNdx], ecx
        mov byte[rcx + rax], 46
        jmp fara_LBB74_13
fara_LBB74_14:
        cmp cl, 32
        jb fara_LBB74_13
        shl rax, 4
        add rax, r14
        movsxd rdx, dword[enterCharNdx]
        lea esi, [rdx + 1]
        mov dword[enterCharNdx], esi
        mov byte[rdx + rax], cl
        cmp esi, 12
        jb fara_LBB74_13
        mov dword[enterName], -1
        call _Z15DrawTop10Windowv
        jmp fara_LBB74_1
fara_LBB74_7:
        pop rbx
        pop r14
        pop rbp
        ret
fara_LBB74_18:
        call _Z11kos_ExitAppv
        align 16, 0x90
_ZN10CKosBitmap12LoadFromArchEP14SCompBmpHeaderPhi:
        movsx eax, word[rsi]
        movsxd r8, ecx
        lea r9, [fara_L__const__ZN10CKosBitmap12LoadFromArchEP14SCompBmpHeaderPhi_widths]
        cmp dword[r9 + 4*r8], eax
        jne fara_LBB75_5
        movsx r9d, word[rsi + 2]
        lea r10, [fara_L__const__ZN10CKosBitmap12LoadFromArchEP14SCompBmpHeaderPhi_heights]
        cmp dword[r10 + 4*r8], r9d
        jne fara_LBB75_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        movzx eax, ax
        mov word[rdi + 16], ax
        movzx ebx, word[rsi + 2]
        mov word[rdi + 18], bx
        mov dword[rdi], ecx
        imul ebx, eax
        lea r14d, [rbx + 2*rbx]
        mov qword[rbp - 48], rdi
        mov edi, r14d
        mov r12, rdx
        mov r13, rsi
        mov r15d, ecx
        call _Z6mallocj
        mov rcx, r13
        mov rdx, r12
        mov rsi, qword[rbp - 48]
        mov qword[rsi + 8], rax
        movsxd rsi, dword[r13 + 8]
        add rdx, rsi
        cmp r15d, 1
        jg fara_LBB75_6
        movsxd rsi, dword[rcx + 4]
        lea rcx, [rbp - 88]
        mov r8d, 3145728
        mov edi, -1
        mov r9d, ebx
        call k64_jpeg_preview
        test eax, eax
        jne fara_LBB75_13
        mov rcx, qword[rbp - 48]
        movzx eax, word[rcx + 16]
        cmp dword[rbp - 72], eax
        jne fara_LBB75_13
        test ebx, ebx
        sete dl
        movzx eax, word[rcx + 18]
        cmp dword[rbp - 68], eax
        sete al
        setne sil
        or sil, dl
        jne fara_LBB75_14
        mov r9d, ebx
        cmp ebx, 1
        jne fara_LBB75_15
        xor esi, esi
        jmp fara_LBB75_17
fara_LBB75_5:
        xor eax, eax
        ret
fara_LBB75_6:
        cmp dword[rcx + 12], r14d
        jne fara_LBB75_13
        mov ecx, dword[rcx + 4]
        mov rdi, rax
        mov esi, r14d
        call decode_kp
        test eax, eax
        setne al
        jmp fara_LBB75_14
fara_LBB75_13:
        xor eax, eax
fara_LBB75_14:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fara_LBB75_15:
        mov eax, r9d
        and eax, 2147483646
        mov edi, 2
        xor esi, esi
fara_LBB75_16:
        mov r8, qword[rbp - 80]
        mov ebx, dword[r8 + 4*rsi]
        mov rdx, qword[rcx + 8]
        mov byte[rdx + rdi - 2], bl
        mov byte[rdx + rdi - 1], bh
        shr ebx, 16
        mov byte[rdx + rdi], bl
        mov rdx, qword[rbp - 80]
        mov ebx, dword[rdx + 4*rsi + 4]
        mov rdx, qword[rcx + 8]
        mov byte[rdx + rdi + 1], bl
        mov byte[rdx + rdi + 2], bh
        shr ebx, 16
        mov byte[rdx + rdi + 3], bl
        add rsi, 2
        add rdi, 6
        cmp rax, rsi
        jne fara_LBB75_16
fara_LBB75_17:
        mov al, 1
        test r9b, 1
        je fara_LBB75_14
        mov rdx, qword[rbp - 80]
        mov edx, dword[rdx + 4*rsi]
        mov rcx, qword[rcx + 8]
        lea rsi, [rsi + 2*rsi]
        mov byte[rcx + rsi], dl
        mov byte[rcx + rsi + 1], dh
        shr edx, 16
        mov byte[rcx + rsi + 2], dl
        jmp fara_LBB75_14
        align 16, 0x90
fara_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov edi, 3145728
        call k64_image_resize
        test rax, rax
        jle fara_LBB76_50
        mov qword[_ZL4heap], rax
        mov qword[rax], 0
        mov qword[rax + 8], 3145712
        mov rdi, qword[_ZL4heap]
        test rdi, rdi
        jne fara_LBB76_2
fara_LBB76_50:
        call _ZL4stopv
        align 16, 0x90
fara_LBB76_6:
        xor eax, eax
fara_LBB76_7:
        mov edx, dword[rdi + 8]
        cmp rdx, 65536
        jae fara_LBB76_8
fara_LBB76_51:
        mov rdi, rax
        test rax, rax
        je fara_LBB76_50
fara_LBB76_2:
        cmp dword[rdi + 12], 0
        mov rax, qword[rdi]
        jne fara_LBB76_51
        jmp fara_LBB76_3
        align 16, 0x90
fara_LBB76_5:
        mov ecx, dword[rax + 8]
        mov edx, dword[rdi + 8]
        add ecx, edx
        add ecx, 16
        mov dword[rdi + 8], ecx
        mov rax, qword[rax]
        mov qword[rdi], rax
fara_LBB76_3:
        test rax, rax
        je fara_LBB76_6
        cmp dword[rax + 12], 0
        je fara_LBB76_5
        jmp fara_LBB76_7
fara_LBB76_8:
        cmp edx, 65553
        jb fara_LBB76_10
        lea rcx, [rdi + 65552]
        add edx, -65552
        mov qword[rdi + 65552], rax
        mov dword[rdi + 65560], edx
        mov dword[rdi + 65564], 0
        mov qword[rdi], rcx
        mov dword[rdi + 8], 65536
        mov edx, 65536
fara_LBB76_10:
        mov dword[rdi + 12], 1
        add rdi, 16
        xor esi, esi
        call memset
        mov rbx, rax
        lea rdi, [fara_L_str_9]
        mov edx, 65536
        mov rsi, rax
        call load_bounded
        cmp rax, 68
        jl fara_LBB76_50
        cmp dword[rbx], 4
        jne fara_LBB76_50
        movsxd rdx, dword[rbx + 12]
        cmp rdx, 68
        jl fara_LBB76_50
        mov rcx, rax
        sub rcx, rdx
        jb fara_LBB76_50
        mov edx, dword[rbx + 8]
        cmp edx, 5
        setl sil
        mov edx, edx
        cmp rcx, rdx
        setb cl
        or cl, sil
        jne fara_LBB76_50
        lea rsi, [rbx + 4]
        lea rdi, [mainWndFace]
        mov rdx, rbx
        xor ecx, ecx
        mov r14, rax
        call _ZN10CKosBitmap12LoadFromArchEP14SCompBmpHeaderPhi
        test al, al
        je fara_LBB76_50
        mov rcx, r14
        movsxd rdx, dword[rbx + 28]
        cmp rdx, 68
        jl fara_LBB76_50
        mov rax, rcx
        sub rax, rdx
        jb fara_LBB76_50
        mov ecx, dword[rbx + 24]
        cmp ecx, 5
        setl dl
        mov ecx, ecx
        cmp rax, rcx
        setb al
        or al, dl
        jne fara_LBB76_50
        lea rsi, [rbx + 20]
        lea rdi, [gameFace]
        mov rdx, rbx
        mov ecx, 1
        call _ZN10CKosBitmap12LoadFromArchEP14SCompBmpHeaderPhi
        test al, al
        je fara_LBB76_50
        movsxd rdx, dword[rbx + 44]
        cmp rdx, 68
        jl fara_LBB76_50
        mov rax, r14
        sub rax, rdx
        jb fara_LBB76_50
        mov ecx, dword[rbx + 40]
        cmp ecx, 5
        setl dl
        mov ecx, ecx
        cmp rax, rcx
        setb al
        or al, dl
        jne fara_LBB76_50
        cmp word[rbx + 36], 41
        jne fara_LBB76_50
        cmp word[rbx + 38], 615
        jne fara_LBB76_50
        mov dword[gameBlocks+16], 40304681
        mov dword[gameBlocks], 2
        mov edi, 75645
        call _Z6mallocj
        mov qword[gameBlocks+8], rax
        cmp dword[rbx + 48], 75645
        jne fara_LBB76_50
        movsxd rdx, dword[rbx + 44]
        add rdx, rbx
        mov ecx, dword[rbx + 40]
        mov rdi, rax
        mov esi, 75645
        call decode_kp
        test eax, eax
        je fara_LBB76_50
        movsxd rax, dword[rbx + 60]
        cmp rax, 68
        jl fara_LBB76_50
        sub r14, rax
        jb fara_LBB76_50
        mov eax, dword[rbx + 56]
        cmp eax, 5
        setl cl
        mov eax, eax
        cmp r14, rax
        setb al
        or al, cl
        jne fara_LBB76_50
        cmp word[rbx + 52], 12
        jne fara_LBB76_50
        cmp word[rbx + 54], 200
        jne fara_LBB76_50
        mov dword[gameNumbers+16], 13107212
        mov dword[gameNumbers], 3
        mov edi, 7200
        call _Z6mallocj
        mov qword[gameNumbers+8], rax
        cmp dword[rbx + 64], 7200
        jne fara_LBB76_50
        movsxd rcx, dword[rbx + 60]
        mov rdx, rbx
        add rdx, rcx
        mov ecx, dword[rbx + 56]
        mov rdi, rax
        mov esi, 7200
        call decode_kp
        test eax, eax
        je fara_LBB76_50
        mov dword[rbx - 4], 0
        mov edi, 3145728
        call k64_image_resize
        xor r15d, r15d
        mov edi, 13
        mov esi, 72
        mov edx, 1
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call clock_ticks
        lea ecx, [rax + 1]
        cmp ecx, 1
        adc eax, 1
        mov dword[_ZL4seed], eax
        lea rdi, [top10FilePath]
        lea rsi, [_ZL10score_path]
        mov edx, 31
        call memcpy
        call _Z12PrepareTop10v
        mov rdx, qword[gameBlocks+8]
        lea rdi, [gameBlocksZ]
        mov esi, 32
        call _ZN10CKosBitmap5ScaleEtP3RGB
        mov rdx, qword[gameBlocks+8]
        lea rdi, [gameBlocksZ+24]
        mov esi, 24
        call _ZN10CKosBitmap5ScaleEtP3RGB
        mov rdx, qword[gameBlocks+8]
        lea rdi, [gameBlocksZ+48]
        mov esi, 16
        call _ZN10CKosBitmap5ScaleEtP3RGB
        mov rdx, qword[gameBlocks+8]
        lea rdi, [gameBlocksZ+72]
        mov esi, 8
        call _ZN10CKosBitmap5ScaleEtP3RGB
        lea rbx, [gameBlocks]
        lea r12, [fishki]
        jmp fara_LBB76_35
fara_LBB76_44:
        mov dword[rdi + 12], 1
        add rdi, 16
        xor esi, esi
        call memset
        mov r14, rax
        lea eax, [r15 + 4*r15]
        lea edx, [r15 + 8*rax]
        mov rdi, r14
        mov rsi, rbx
        xor ecx, ecx
        call _ZN7CFishkaC2EP10CKosBitmapi3RGB
        mov qword[r12 + 8*r15], r14
        inc r15
        cmp r15, 15
        je fara_LBB76_45
fara_LBB76_35:
        mov rdi, qword[_ZL4heap]
        test rdi, rdi
        jne fara_LBB76_36
        jmp fara_LBB76_50
fara_LBB76_40:
        xor eax, eax
fara_LBB76_41:
        mov edx, dword[rdi + 8]
        cmp rdx, 32
        jae fara_LBB76_42
fara_LBB76_49:
        mov rdi, rax
        test rax, rax
        je fara_LBB76_50
fara_LBB76_36:
        cmp dword[rdi + 12], 0
        mov rax, qword[rdi]
        jne fara_LBB76_49
        jmp fara_LBB76_37
fara_LBB76_39:
        mov ecx, dword[rax + 8]
        mov edx, dword[rdi + 8]
        add ecx, edx
        add ecx, 16
        mov dword[rdi + 8], ecx
        mov rax, qword[rax]
        mov qword[rdi], rax
fara_LBB76_37:
        test rax, rax
        je fara_LBB76_40
        cmp dword[rax + 12], 0
        je fara_LBB76_39
        jmp fara_LBB76_41
fara_LBB76_42:
        cmp edx, 49
        jb fara_LBB76_44
        lea rcx, [rdi + 48]
        add edx, -48
        mov qword[rdi + 48], rax
        mov dword[rdi + 56], edx
        mov dword[rdi + 60], 0
        mov qword[rdi], rcx
        mov dword[rdi + 8], 32
        mov edx, 32
        jmp fara_LBB76_44
fara_LBB76_45:
        mov dword[maxGameLevel], 1
fara_LBB76_47:
        call _Z11MainWndLoopv
        cmp eax, 2
        jne fara_LBB76_48
        call _Z8GameLoopv
        call _Z9Top10Loopv
        jmp fara_LBB76_47
fara_LBB76_48:
        call _Z11kos_ExitAppv
        align 16, 0x90
_GLOBAL__sub_I_fara.cpp:
        push rbp
        mov rbp, rsp
        mov dword[gameFace], -1
        mov qword[gameFace+8], 0
        mov dword[gameFace+16], 0
        lea rdi, [__dtor_gameFace]
        call atexit
        mov dword[gameBlocks], -1
        mov qword[gameBlocks+8], 0
        mov dword[gameBlocks+16], 0
        lea rdi, [__dtor_gameBlocks]
        call atexit
        mov dword[gameNumbers], -1
        mov qword[gameNumbers+8], 0
        mov dword[gameNumbers+16], 0
        lea rdi, [__dtor_gameNumbers]
        call atexit
        mov dword[gameBlocksZ], -1
        mov qword[gameBlocksZ+8], 0
        mov dword[gameBlocksZ+16], 0
        mov dword[gameBlocksZ+24], -1
        mov qword[gameBlocksZ+32], 0
        mov dword[gameBlocksZ+40], 0
        mov dword[gameBlocksZ+48], -1
        mov qword[gameBlocksZ+56], 0
        mov dword[gameBlocksZ+64], 0
        mov dword[gameBlocksZ+72], -1
        mov qword[gameBlocksZ+80], 0
        mov dword[gameBlocksZ+88], 0
        lea rdi, [__dtor_gameBlocksZ]
        call atexit
        xorps xmm0, xmm0
        movups dqword[toRemoveList], xmm0
        lea rdi, [__dtor_toRemoveList]
        call atexit
        xorps xmm0, xmm0
        movups dqword[toFallList], xmm0
        lea rdi, [__dtor_toFallList]
        call atexit
        mov byte[bmPMButton+2], -52
        mov word[bmPMButton], -13108
        mov byte[bmPMButton+5], -52
        mov word[bmPMButton+3], -13108
        mov byte[bmPMButton+8], 0
        mov word[bmPMButton+6], 0
        mov byte[bmPMButton+11], 0
        mov word[bmPMButton+9], 0
        mov byte[bmPMButton+14], -52
        mov word[bmPMButton+12], -13108
        mov dword[bmPMButton+15], -858993460
        mov word[bmPMButton+19], -13108
        mov word[bmPMButton+22], -13108
        mov byte[bmPMButton+21], -52
        mov word[bmPMButton+25], 0
        mov byte[bmPMButton+24], 0
        mov byte[bmPMButton+29], 0
        mov word[bmPMButton+27], 0
        mov byte[bmPMButton+32], -52
        mov word[bmPMButton+30], -13108
        mov byte[bmPMButton+35], -52
        mov word[bmPMButton+33], -13108
        mov byte[bmPMButton+38], 0
        mov word[bmPMButton+36], 0
        mov dword[bmPMButton+39], 0
        mov word[bmPMButton+43], 0
        mov word[bmPMButton+46], 0
        mov byte[bmPMButton+45], 0
        mov word[bmPMButton+49], 0
        mov byte[bmPMButton+48], 0
        mov word[bmPMButton+52], 0
        mov byte[bmPMButton+51], 0
        mov word[bmPMButton+55], 0
        mov byte[bmPMButton+54], 0
        mov byte[bmPMButton+59], 0
        mov byte[bmPMButton+58], 0
        mov byte[bmPMButton+57], 0
        mov byte[bmPMButton+62], 0
        mov byte[bmPMButton+61], 0
        mov byte[bmPMButton+60], 0
        mov byte[bmPMButton+65], 0
        mov byte[bmPMButton+64], 0
        mov byte[bmPMButton+63], 0
        mov byte[bmPMButton+68], 0
        mov byte[bmPMButton+67], 0
        mov byte[bmPMButton+66], 0
        mov byte[bmPMButton+71], 0
        mov byte[bmPMButton+70], 0
        mov byte[bmPMButton+69], 0
        mov byte[bmPMButton+74], -52
        mov byte[bmPMButton+73], -52
        mov byte[bmPMButton+72], -52
        mov byte[bmPMButton+77], -52
        mov byte[bmPMButton+76], -52
        mov byte[bmPMButton+75], -52
        mov byte[bmPMButton+80], 0
        mov byte[bmPMButton+79], 0
        mov byte[bmPMButton+78], 0
        mov byte[bmPMButton+83], 0
        mov byte[bmPMButton+82], 0
        mov byte[bmPMButton+81], 0
        mov byte[bmPMButton+86], -52
        mov byte[bmPMButton+85], -52
        mov byte[bmPMButton+84], -52
        mov byte[bmPMButton+89], -52
        mov byte[bmPMButton+88], -52
        mov byte[bmPMButton+87], -52
        mov byte[bmPMButton+92], -52
        mov byte[bmPMButton+91], -52
        mov byte[bmPMButton+90], -52
        mov byte[bmPMButton+95], -52
        mov byte[bmPMButton+94], -52
        mov byte[bmPMButton+93], -52
        mov byte[bmPMButton+98], 0
        mov byte[bmPMButton+97], 0
        mov byte[bmPMButton+96], 0
        mov byte[bmPMButton+101], 0
        mov byte[bmPMButton+100], 0
        mov byte[bmPMButton+99], 0
        mov byte[bmPMButton+104], -52
        mov byte[bmPMButton+103], -52
        mov byte[bmPMButton+102], -52
        mov byte[bmPMButton+107], -52
        mov byte[bmPMButton+106], -52
        mov byte[bmPMButton+105], -52
        mov dword[mainWndFace], -1
        mov qword[mainWndFace+8], 0
        mov dword[mainWndFace+16], 0
        lea rdi, [__dtor_mainWndFace]
        call atexit
        lea rdi, [heroTbl]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+12], 0
        lea rdi, [heroTbl+16]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+28], 0
        lea rdi, [heroTbl+32]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+44], 0
        lea rdi, [heroTbl+48]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+60], 0
        lea rdi, [heroTbl+64]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+76], 0
        lea rdi, [heroTbl+80]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+92], 0
        lea rdi, [heroTbl+96]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+108], 0
        lea rdi, [heroTbl+112]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+124], 0
        lea rdi, [heroTbl+128]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+140], 0
        lea rdi, [heroTbl+144]
        mov edx, 12
        mov esi, 46
        call memset
        mov dword[heroTbl+156], 0
        pop rbp
        ret
        align 16
_ZL10score_path:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,70,65,82,65,47,70,65,82,65,46,84,49,48,0
        align 16
fara_L__const__ZN10CKosBitmap12LoadFromArchEP14SCompBmpHeaderPhi_widths:
        dd 240
        dd 505
        dd 41
        dd 12
        align 16
fara_L__const__ZN10CKosBitmap12LoadFromArchEP14SCompBmpHeaderPhi_heights:
        dd 160
        dd 406
        dd 615
        dd 200
fara_L_str_9:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,70,65,82,65,47,70,65,82,65,46,71,70,88,0
align 16
fara_initial:
        align 16
        gameWndTitle1 = fara_rw + ($ - fara_initial)
        db 80,104,97,114,97,111,104,32,119,97,105,116,115,32,102,111,114,32,121,111,117,32,58,41,0,0
        gameWndTitle2 = fara_rw + ($ - fara_initial)
        db 87,101,108,108,46,46,46,0,0
        align 16
        gameOverText = fara_rw + ($ - fara_initial)
        db 78,111,32,102,117,114,116,104,101,114,32,119,97,121,33,0
        align 16
        mainWndTitle = fara_rw + ($ - fara_initial)
        db 80,72,65,82,65,79,72,39,115,32,67,82,89,80,84,0,0
        align 16
        mainWndCopyright = fara_rw + ($ - fara_initial)
        db 40,67,41,32,77,77,86,73,32,98,121,32,82,97,98,105,100,32,82,97,98,98,105,116,0
        align 16
        mainWndMenuStart = fara_rw + ($ - fara_initial)
        db 69,110,116,101,114,32,45,32,83,116,97,114,116,32,103,97,109,101,0
        align 16
        mainWndMenuLevel = fara_rw + ($ - fara_initial)
        db 83,116,97,114,116,105,110,103,32,108,101,118,101,108,32,45,32,37,85,0
        Top10WndTitle = fara_rw + ($ - fara_initial)
        db 84,111,112,32,49,48,0,0
        align 16
        top10str1 = fara_rw + ($ - fara_initial)
        db 69,110,116,101,114,32,45,32,110,97,109,101,32,79,107,46,0
        align 16
        top10str2 = fara_rw + ($ - fara_initial)
        db 69,115,99,32,45,32,108,101,97,118,101,32,116,111,32,109,101,110,117,0
        align 4
        enterName = fara_rw + ($ - fara_initial)
        dd 4294967295
fara_initial_end:
align 8
fara_constructors:
        align 8
        dq _GLOBAL__sub_I_fara.cpp
        _ZN10CKosBitmapC1Ev = _ZN10CKosBitmapC2Ev
        _ZN10CKosBitmapD1Ev = _ZN10CKosBitmapD2Ev
        _ZN7CFishkaC1EP10CKosBitmapi3RGB = _ZN7CFishkaC2EP10CKosBitmapi3RGB
        _ZN7CFishkaD1Ev = _ZN7CFishkaD2Ev
fara_constructors_end:
virtual at 0x100600000
        align 8
_ZL4heap:
        rb 8
        align 4
_ZL4seed:
        rb 4
        align 16
frame:
        rb 820120
        align 4
_ZL11left_offset:
        rb 4
        align 4
_ZL10top_offset:
        rb 4
        align 4
_ZL5width:
        rb 4
        align 4
_ZL6height:
        rb 4
        align 16
_ZL7buttons:
        rb 176
        align 1
_ZL7pending:
        rb 1
        align 1
_ZL5dirty:
        rb 1
        align 4
_ZL6button:
        rb 4
        align 4
_ZL2px:
        rb 4
        align 4
_ZL2py:
        rb 4
        align 8
gameFace:
        rb 24
        align 8
gameBlocks:
        rb 24
        align 8
gameNumbers:
        rb 24
        align 16
gameBlocksZ:
        rb 96
        align 16
fishki:
        rb 120
        align 8
gameWndTitle:
        dq 0
        align 2
gcx:
        dw 0
        align 2
gcy:
        dw 0
        align 16
gameMap:
        rb 64
        align 4
gameLevel:
        dd 0
        align 4
maxGameLevel:
        dd 0
        align 4
startGameLevel:
        dd 0
        align 4
playerScore:
        dd 0
        align 4
insertedBlocksCount:
        dd 0
        align 4
levelBlocksLimit:
        dd 0
        align 4
selectedBlock:
        dd 0
        align 4
levelProgressStep:
        dd 0
        align 4
levelProgressCount:
        dd 0
        align 8
toRemoveList:
        rb 16
        align 8
toFallList:
        rb 16
mouseButtonDisabled:
        db 0
freezeBonuses:
        db 0
        align 4
bonusSomeBlockProgressStep:
        dd 0
        align 4
bonusSomeBlockProgressCount:
        dd 0
        align 4
bonusFreeBlockProgressStep:
        dd 0
        align 4
bonusFreeBlockProgressCount:
        dd 0
        align 4
bonusDiagBlockProgressStep:
        dd 0
        align 4
bonusDiagBlockProgressCount:
        dd 0
        align 4
bonusSomeBlock:
        dd 0
        align 4
bonusSomeBlockCount:
        dd 0
        align 4
bonusSomeBlockEdge:
        dd 0
bonusFreeBlock:
        db 0
        align 4
bonusFreeBlockCount:
        dd 0
        align 4
bonusFreeBlockEdge:
        dd 0
        align 4
bonusDiagBlock:
        dd 0
        align 4
bonusDiagBlockCount:
        dd 0
        align 4
bonusDiagBlockEdge:
        dd 0
        align 4
mX:
        dd 0
        align 4
mY:
        dd 0
        align 16
bmPMButton:
        rb 108
        align 8
mainWndFace:
        rb 24
        align 2
mcx:
        dw 0
        align 2
mcy:
        dw 0
        align 1
_ZZ11MainWndLoopvE9firstTime:
        rb 1
        align 16
top10FilePath:
        rb 256
        align 16
heroTbl:
        rb 160
        align 8
top10Heroes:
        dq 0
        align 4
enterCharNdx:
        dd 0
align 16
fara_rw:
        rb fara_initial_end - fara_initial
end virtual
