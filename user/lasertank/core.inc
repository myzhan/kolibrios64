; Generated native x86-64 assembly.
        align 8
laser_LCPI0_0:
        dq 0x3fe0000000000000
        align 16, 0x90
_Z8roundIntd:
        push rbp
        mov rbp, rsp
        addsd xmm0, xmm0
        addsd xmm0, qword[laser_LCPI0_0]
        call laser_round
        sar eax, 1
        pop rbp
        ret
        align 16, 0x90
_Z11kos_ExitAppv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        align 16, 0x90
_Znwm:
        add rdi, 15
        and rdi, -16
        mov rcx, qword[_ZL9available]
        sub rcx, rdi
        jb laser_LBB2_2
        mov rax, qword[_ZL4heap]
        add rdi, rax
        mov qword[_ZL4heap], rdi
        mov qword[_ZL9available], rcx
        ret
laser_LBB2_2:
        push rbp
        mov rbp, rsp
        call _Z11kos_ExitAppv
        align 16, 0x90
_Znam:
        add rdi, 15
        and rdi, -16
        mov rcx, qword[_ZL9available]
        sub rcx, rdi
        jb laser_LBB3_2
        mov rax, qword[_ZL4heap]
        add rdi, rax
        mov qword[_ZL4heap], rdi
        mov qword[_ZL9available], rcx
        ret
laser_LBB3_2:
        push rbp
        mov rbp, rsp
        call _Z11kos_ExitAppv
        align 16, 0x90
_ZdlPv:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
_ZdaPv:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
_Z21kos_WriteTextToWindowiiiiPKci:
        push rbp
        mov rbp, rsp
        mov qword[_ZL7overlay], r8
        pop rbp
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
        sub rsp, 24
        mov qword[rbp - 48], rcx
        test rdi, rdi
        je laser_LBB7_13
        test edx, edx
        jle laser_LBB7_12
        movsxd rax, dword[rbp - 48]
        movsxd rcx, r8d
        mov edx, edx
        mov r9d, esi
        mov r10d, r9d
        and r10d, 2147483646
        mov qword[rbp - 64], rcx
        lea rcx, [rcx + 2*rcx]
        shl rcx, 9
        mov qword[rbp - 56], rax
        lea r11, [rcx + 4*rax]
        add r11, 4
        xor ebx, ebx
        jmp laser_LBB7_3
        align 16, 0x90
laser_LBB7_4:
        mov rcx, rdi
laser_LBB7_11:
        inc rbx
        add r11, 1536
        mov rdi, rcx
        cmp rbx, rdx
        je laser_LBB7_12
laser_LBB7_3:
        test esi, esi
        jle laser_LBB7_4
        mov rax, qword[rbp - 64]
        lea r12, [rbx + rax]
        mov r14, qword[frame]
        cmp esi, 1
        jne laser_LBB7_14
        xor r15d, r15d
laser_LBB7_7:
        mov rcx, rdi
        test r9b, 1
        je laser_LBB7_11
        lea rcx, [rdi + 3]
        cmp r12, 383
        ja laser_LBB7_11
        mov rax, qword[rbp - 48]
        lea r13d, [rax + r15]
        cmp r13d, 383
        ja laser_LBB7_11
        lea r12, [r12 + 2*r12]
        shl r12, 9
        add r14, r12
        mov rax, qword[rbp - 56]
        lea r14, [r14 + 4*rax]
        movzx r12d, byte[rdi + 2]
        movzx edi, word[rdi]
        shl r12d, 16
        or r12d, edi
        mov dword[r14 + 4*r15], r12d
        jmp laser_LBB7_11
        align 16, 0x90
laser_LBB7_14:
        lea r13, [r14 + r11]
        mov rcx, qword[rbp - 48]
        xor r15d, r15d
        jmp laser_LBB7_15
        align 16, 0x90
laser_LBB7_19:
        add rdi, 6
        add r15, 2
        add ecx, 2
        cmp r10, r15
        je laser_LBB7_7
laser_LBB7_15:
        cmp r12, 384
        setae al
        cmp ecx, 384
        setae r8b
        or r8b, al
        jne laser_LBB7_17
        movzx eax, byte[rdi + 2]
        movzx r8d, word[rdi]
        shl eax, 16
        or eax, r8d
        mov dword[r13 + 4*r15 - 4], eax
laser_LBB7_17:
        cmp r12, 384
        setae al
        lea r8d, [rcx + 1]
        cmp r8d, 384
        setae r8b
        or r8b, al
        jne laser_LBB7_19
        movzx eax, byte[rdi + 5]
        movzx r8d, word[rdi + 3]
        shl eax, 16
        or eax, r8d
        mov dword[r13 + 4*r15], eax
        jmp laser_LBB7_19
laser_LBB7_12:
        mov byte[_ZL5dirty], 1
laser_LBB7_13:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z5flushv:
        push rbp
        mov rbp, rsp
        cmp byte[_ZL5dirty], 1
        jne laser_LBB8_2
        mov edi, 384
        mov esi, 384
        call present
laser_LBB8_2:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB8_4
        call message
laser_LBB8_4:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        pop rbp
        ret
        align 16, 0x90
_Z9kos_Pausei:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp byte[_ZL5dirty], 1
        jne laser_LBB9_2
        mov edi, 384
        mov esi, 384
        call present
laser_LBB9_2:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB9_4
        call message
laser_LBB9_4:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        movsxd rdx, ebx
        mov edi, 15
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
        align 16, 0x90
_Z5pausei:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp byte[_ZL5dirty], 1
        jne laser_LBB10_2
        mov edi, 384
        mov esi, 384
        call present
laser_LBB10_2:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB10_4
        call message
laser_LBB10_4:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        movsxd rdx, ebx
        mov edi, 15
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
        align 16, 0x90
_Z8read_keyv:
        push rbp
        mov rbp, rsp
        call key_event
        xor ecx, ecx
        test ax, ax
        js laser_LBB11_18
        mov ecx, eax
        shr ecx, 8
        and ecx, 127
        cmp ecx, 74
        jle laser_LBB11_2
        cmp ecx, 79
        jg laser_LBB11_11
        cmp ecx, 75
        je laser_LBB11_14
        cmp ecx, 77
        jne laser_LBB11_17
        mov ecx, 179
        jmp laser_LBB11_18
laser_LBB11_2:
        cmp ecx, 1
        je laser_LBB11_3
        cmp ecx, 72
        je laser_LBB11_16
        cmp ecx, 73
        jne laser_LBB11_17
        mov ecx, 183
        jmp laser_LBB11_18
laser_LBB11_11:
        cmp ecx, 80
        je laser_LBB11_15
        cmp ecx, 81
        jne laser_LBB11_17
        mov ecx, 184
        jmp laser_LBB11_18
laser_LBB11_3:
        mov ecx, 27
        jmp laser_LBB11_18
laser_LBB11_17:
        movzx ecx, al
        jmp laser_LBB11_18
laser_LBB11_14:
        mov ecx, 176
        jmp laser_LBB11_18
laser_LBB11_15:
        mov ecx, 177
        jmp laser_LBB11_18
laser_LBB11_16:
        mov ecx, 178
laser_LBB11_18:
        mov eax, ecx
        pop rbp
        ret
        align 16, 0x90
_ZN10CKosRenderC2Eii:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 8], esi
        mov dword[rdi + 12], edx
        mov ecx, edx
        imul ecx, esi
        movsxd rax, ecx
        mov edx, 3
        mul rdx
        seto dl
        lea rsi, [rax + 15]
        and rsi, -16
        xor eax, eax
        test dl, dl
        cmove rax, rsi
        mov rdx, qword[_ZL9available]
        sub rdx, rax
        jb laser_LBB12_9
        mov rsi, qword[_ZL4heap]
        add rax, rsi
        mov qword[_ZL4heap], rax
        mov qword[_ZL9available], rdx
        mov qword[rdi], rsi
        test ecx, ecx
        jle laser_LBB12_6
        mov eax, ecx
        cmp ecx, 1
        jne laser_LBB12_7
        xor ecx, ecx
        jmp laser_LBB12_4
laser_LBB12_7:
        mov edx, eax
        and edx, 2147483646
        mov esi, 2
        xor ecx, ecx
        align 16, 0x90
laser_LBB12_8:
        mov r8, qword[rdi]
        mov word[r8 + rsi - 2], 0
        mov byte[r8 + rsi], 0
        mov r8, qword[rdi]
        mov word[r8 + rsi + 1], 0
        mov byte[r8 + rsi + 3], 0
        add rcx, 2
        add rsi, 6
        cmp rdx, rcx
        jne laser_LBB12_8
laser_LBB12_4:
        test al, 1
        je laser_LBB12_6
        mov rax, qword[rdi]
        lea rcx, [rcx + 2*rcx]
        mov word[rax + rcx], 0
        mov byte[rax + rcx + 2], 0
laser_LBB12_6:
        pop rbp
        ret
laser_LBB12_9:
        call _Z11kos_ExitAppv
        align 16, 0x90
_ZN10CKosRenderD2Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
_ZN10CKosRender4DrawE5Point:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        mov qword[rbp - 48], rsi
        mov r9, qword[rdi]
        test r9, r9
        je laser_LBB14_13
        mov eax, dword[rdi + 12]
        test eax, eax
        jle laser_LBB14_12
        mov ecx, dword[rdi + 8]
        mov rdx, qword[rbp - 48]
        mov rsi, rdx
        sar rsi, 32
        movsxd rdx, edx
        mov r8d, ecx
        and r8d, 2147483646
        lea r10, [rsi + 2*rsi]
        shl r10, 9
        lea r10, [r10 + 4*rdx]
        add r10, 4
        shl rdx, 2
        mov qword[rbp - 56], rdx
        xor r11d, r11d
        jmp laser_LBB14_3
        align 16, 0x90
laser_LBB14_4:
        mov r12, r9
laser_LBB14_11:
        inc r11
        add r10, 1536
        mov r9, r12
        cmp r11, rax
        je laser_LBB14_12
laser_LBB14_3:
        test ecx, ecx
        jle laser_LBB14_4
        lea r15, [r11 + rsi]
        mov rbx, qword[frame]
        cmp ecx, 1
        jne laser_LBB14_14
        xor r14d, r14d
laser_LBB14_7:
        mov r12, r9
        test cl, 1
        je laser_LBB14_11
        lea r12, [r9 + 3]
        cmp r15, 383
        ja laser_LBB14_11
        mov rdx, qword[rbp - 48]
        lea r13d, [r14 + rdx]
        cmp r13d, 383
        ja laser_LBB14_11
        lea r15, [r15 + 2*r15]
        shl r15, 9
        add r15, qword[rbp - 56]
        add rbx, r15
        movzx r15d, byte[r9 + 2]
        movzx r9d, word[r9]
        shl r15d, 16
        or r15d, r9d
        mov dword[rbx + 4*r14], r15d
        jmp laser_LBB14_11
        align 16, 0x90
laser_LBB14_14:
        lea r12, [rbx + r10]
        mov r13, qword[rbp - 48]
        xor r14d, r14d
        jmp laser_LBB14_15
        align 16, 0x90
laser_LBB14_19:
        add r9, 6
        add r14, 2
        add r13d, 2
        cmp r8, r14
        je laser_LBB14_7
laser_LBB14_15:
        cmp r15, 384
        setae dil
        cmp r13d, 384
        setae dl
        or dl, dil
        jne laser_LBB14_17
        movzx edx, byte[r9 + 2]
        movzx edi, word[r9]
        shl edx, 16
        or edx, edi
        mov dword[r12 + 4*r14 - 4], edx
laser_LBB14_17:
        cmp r15, 384
        setae dl
        lea edi, [r13 + 1]
        cmp edi, 384
        setae dil
        or dil, dl
        jne laser_LBB14_19
        movzx edx, byte[r9 + 5]
        movzx edi, word[r9 + 3]
        shl edx, 16
        or edx, edi
        mov dword[r12 + 4*r14], edx
        jmp laser_LBB14_19
laser_LBB14_12:
        mov byte[_ZL5dirty], 1
laser_LBB14_13:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZN10CKosRender9RenderImgEP3RGB5Pointii:
        test r8d, r8d
        jle laser_LBB15_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov rax, rdx
        shr rax, 32
        add r8d, eax
        lea r9d, [rcx + rdx]
        movsxd rdx, edx
        movsxd r9, r9d
        xor r10d, r10d
        jmp laser_LBB15_2
        align 16, 0x90
laser_LBB15_3:
        inc eax
        add r10d, ecx
        cmp eax, r8d
        jge laser_LBB15_4
laser_LBB15_2:
        mov r11d, r10d
        mov rbx, rdx
        test ecx, ecx
        jg laser_LBB15_6
        jmp laser_LBB15_3
        align 16, 0x90
laser_LBB15_10:
        inc rbx
        inc r11d
        cmp rbx, r9
        jge laser_LBB15_3
laser_LBB15_6:
        mov r14d, eax
        or r14d, ebx
        js laser_LBB15_10
        movsxd r14, dword[rdi + 8]
        cmp rbx, r14
        jge laser_LBB15_10
        cmp eax, dword[rdi + 12]
        jge laser_LBB15_10
        movsxd r15, r11d
        lea r15, [r15 + 2*r15]
        mov r12, qword[rdi]
        imul r14d, eax
        add r14d, ebx
        lea r14, [r14 + 2*r14]
        movzx r13d, byte[rsi + r15 + 2]
        mov byte[r12 + r14 + 2], r13b
        movzx r15d, word[rsi + r15]
        mov word[r12 + r14], r15w
        jmp laser_LBB15_10
laser_LBB15_4:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
laser_LBB15_5:
        ret
        align 16, 0x90
_ZN10CKosRender8getPixelEii:
        push rbp
        mov rbp, rsp
        imul edx, dword[rdi + 8]
        lea eax, [rdx + rsi]
        pop rbp
        ret
        align 16, 0x90
_ZN9CKosImageC2EP10CKosRenderP4RGBAii:
        push rbp
        mov rbp, rsp
        mov byte[rdi], 0
        mov dword[rdi + 40], ecx
        mov dword[rdi + 44], r8d
        mov qword[rdi + 32], rdx
        mov qword[rdi + 24], rsi
        mov byte[rdi + 4], 1
        mov qword[rdi + 8], 0
        mov dword[rdi + 16], 0
        pop rbp
        ret
        align 16, 0x90
_ZN9CKosImageD2Ev:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
        align 16, 0x90
_ZN9CKosImage7SetModeEi:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 4], sil
        pop rbp
        ret
        align 16, 0x90
_ZN9CKosImage12SetFrameSizeEii:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 12], esi
        mov dword[rdi + 16], edx
        pop rbp
        ret
        align 16, 0x90
_ZN9CKosImage4DrawE5Pointf3RGB:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov byte[rdi], 1
        mov word[rdi + 1], dx
        shr edx, 16
        mov byte[rdi + 3], dl
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 4
laser_LCPI22_0:
        dd 0x43870000
laser_LCPI22_1:
        dd 0x43340000
laser_LCPI22_2:
        dd 0x42b40000
laser_LCPI22_5:
        dd 0x437f0000
laser_LCPI22_6:
        dd 0x3f800000
        align 8
laser_LCPI22_3:
        dq 0xbf91dcf4d98b0955
laser_LCPI22_4:
        dq 0x3fe0000000000000
        align 16, 0x90
_ZN9CKosImage4DrawE5Pointf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r14, rsi
        mov rbx, rdi
        mov eax, -1
        ucomiss xmm0, dword[laser_LCPI22_0]
        jne laser_LBB22_2
        jp laser_LBB22_2
        mov qword[rbp - 80], rax
        mov qword[rbp - 88], 0
        jmp laser_LBB22_7
laser_LBB22_2:
        mov qword[rbp - 88], rax
        ucomiss xmm0, dword[laser_LCPI22_1]
        jne laser_LBB22_4
        jp laser_LBB22_4
        mov eax, -1
        mov qword[rbp - 80], rax
        jmp laser_LBB22_7
laser_LBB22_4:
        ucomiss xmm0, dword[laser_LCPI22_2]
        jne laser_LBB22_5
        jnp laser_LBB22_6
laser_LBB22_5:
        mov qword[rbp - 88], 0
laser_LBB22_6:
        mov qword[rbp - 80], 0
laser_LBB22_7:
        mov r13d, dword[rbx + 40]
        mov r12d, dword[rbx + 44]
        cvtss2sd xmm0, xmm0
        mulsd xmm0, qword[laser_LCPI22_3]
        movsd qword[rbp - 64], xmm0
        call sin
        movsd qword[rbp - 120], xmm0
        movsd xmm0, qword[rbp - 64]
        call cos
        movsd qword[rbp - 112], xmm0
        mov eax, dword[rbx + 44]
        test eax, eax
        jle laser_LBB22_23
        mov rcx, r14
        shr rcx, 32
        mov r15d, r13d
        shr r15d, 31
        add r15d, r13d
        sar r15d, 1
        mov edx, r12d
        shr edx, 31
        add edx, r12d
        sar edx, 1
        mov dword[rbp - 104], edx
        mov rsi, qword[rbp - 80]
        add esi, ecx
        mov ecx, dword[rbx + 40]
        mov r13d, r15d
        neg r13d
        mov rdx, qword[rbp - 88]
        add edx, r14d
        mov qword[rbp - 88], rdx
        xor edx, edx
        mov qword[rbp - 80], rsi
        jmp laser_LBB22_9
        align 16, 0x90
laser_LBB22_21:
        mov eax, dword[rbx + 44]
        mov rdx, qword[rbp - 128]
        mov esi, dword[rbp - 96]
laser_LBB22_22:
        inc edx
        inc esi
        cmp edx, eax
        jge laser_LBB22_23
laser_LBB22_9:
        test ecx, ecx
        jle laser_LBB22_22
        mov dword[rbp - 96], esi
        mov eax, edx
        sub eax, dword[rbp - 104]
        xorps xmm0, xmm0
        cvtsi2sd xmm0, eax
        movsd xmm1, qword[rbp - 120]
        mulsd xmm1, xmm0
        movsd qword[rbp - 136], xmm1
        mulsd xmm0, qword[rbp - 112]
        movsd qword[rbp - 144], xmm0
        mov rax, qword[rbp - 80]
        mov qword[rbp - 128], rdx
        add eax, edx
        mov dword[rbp - 100], eax
        xor r12d, r12d
        jmp laser_LBB22_11
laser_LBB22_24:
        movzx ecx, dl
        xorps xmm0, xmm0
        cvtsi2ss xmm0, ecx
        movss xmm3, dword[laser_LCPI22_6]
        movzx ecx, dil
        cvtsi2ss xmm1, ecx
        subss xmm3, xmm2
        movss dword[rbp - 48], xmm3
        mulss xmm0, xmm3
        mulss xmm1, xmm2
        addss xmm1, xmm0
        movss xmm0, dword[laser_LCPI22_5]
        minss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        mov dword[rbp - 68], eax
        mov dword[rbp - 64], r8d
        movss dword[rbp - 52], xmm2
        mov byte[rbp - 42], r10b
        mov byte[rbp - 41], sil
        call laser_round
        movzx ecx, byte[rbp - 41]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, ecx
        movzx ecx, byte[rbp - 64]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, ecx
        mov dword[rbp - 92], eax
        mulss xmm0, dword[rbp - 48]
        mulss xmm1, dword[rbp - 52]
        addss xmm1, xmm0
        movss xmm0, dword[laser_LCPI22_5]
        minss xmm0, xmm1
        cvtss2sd xmm0, xmm0
        call laser_round
        mov dword[rbp - 64], eax
        movzx eax, byte[rbp - 42]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[rbp - 48]
        movzx eax, byte[rbp - 68]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, eax
        mulss xmm1, dword[rbp - 52]
        addss xmm1, xmm0
        movss xmm0, dword[laser_LCPI22_5]
        minss xmm0, xmm1
laser_LBB22_25:
        cvtss2sd xmm0, xmm0
        call laser_round
        mov r8d, dword[rbp - 64]
        mov edi, dword[rbp - 92]
laser_LBB22_26:
        mov rcx, qword[rbx + 24]
        mov rcx, qword[rcx]
        mov byte[rcx + r14], al
        mov byte[rcx + r14 + 1], r8b
        mov byte[rcx + r14 + 2], dil
        mov ecx, dword[rbx + 40]
        align 16, 0x90
laser_LBB22_27:
        inc r12d
        cmp r12d, ecx
        jge laser_LBB22_21
laser_LBB22_11:
        lea eax, [r12 + r13]
        xorps xmm1, xmm1
        cvtsi2sd xmm1, eax
        movsd qword[rbp - 64], xmm1
        movsd xmm0, qword[rbp - 112]
        mulsd xmm0, xmm1
        subsd xmm0, qword[rbp - 136]
        addsd xmm0, xmm0
        movsd xmm1, qword[laser_LCPI22_4]
        addsd xmm0, xmm1
        call laser_round
        mov r14d, eax
        sar r14d, 1
        movsd xmm0, qword[rbp - 64]
        mulsd xmm0, qword[rbp - 120]
        addsd xmm0, qword[rbp - 144]
        addsd xmm0, xmm0
        addsd xmm0, qword[laser_LCPI22_4]
        call laser_round
        add r14d, r15d
        mov ecx, dword[rbx + 40]
        js laser_LBB22_27
        cmp r14d, ecx
        jge laser_LBB22_27
        sar eax, 1
        add eax, dword[rbp - 104]
        js laser_LBB22_27
        mov rdx, qword[rbp - 88]
        add edx, r12d
        cmp eax, dword[rbx + 44]
        setl sil
        mov edi, edx
        or edi, dword[rbp - 100]
        setns dil
        and dil, sil
        cmp dil, 1
        jne laser_LBB22_27
        mov rsi, qword[rbx + 24]
        mov edi, dword[rsi + 8]
        cmp edx, edi
        jge laser_LBB22_27
        mov r8d, dword[rbp - 100]
        cmp r8d, dword[rsi + 12]
        jge laser_LBB22_27
        mov r8d, dword[rbx + 16]
        imul r8d, dword[rbx + 8]
        add r8d, eax
        mov rax, qword[rbx + 32]
        imul r8d, ecx
        add r8d, r14d
        movsxd r8, r8d
        mov r8d, dword[rax + 4*r8]
        cmp r8d, 16777216
        jb laser_LBB22_27
        imul edi, dword[rbp - 96]
        add edx, edi
        mov r9, qword[rsi]
        mov ecx, r8d
        shr ecx, 24
        mov esi, r8d
        shr esi, 16
        mov edi, r8d
        shr edi, 8
        movzx eax, byte[rbx + 1]
        cmp byte[rbx], 0
        cmove eax, r8d
        lea r14, [rdx + 2*rdx]
        movzx r8d, byte[rbx + 2]
        cmove r8d, edi
        movzx r10d, byte[r9 + r14]
        movzx edi, byte[rbx + 3]
        cmove edi, esi
        movzx esi, byte[r9 + r14 + 1]
        cvtsi2ss xmm2, ecx
        movzx edx, byte[r9 + r14 + 2]
        divss xmm2, dword[laser_LCPI22_5]
        movzx ecx, byte[rbx + 4]
        cmp ecx, 2
        je laser_LBB22_24
        cmp ecx, 1
        jne laser_LBB22_26
        movzx ecx, dl
        cvtsi2ss xmm0, ecx
        movss xmm1, dword[laser_LCPI22_6]
        subss xmm1, xmm2
        movss dword[rbp - 48], xmm1
        mulss xmm0, xmm1
        movzx ecx, dil
        xorps xmm1, xmm1
        cvtsi2ss xmm1, ecx
        mulss xmm1, xmm2
        addss xmm1, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        mov dword[rbp - 68], eax
        mov dword[rbp - 64], r8d
        movss dword[rbp - 52], xmm2
        mov byte[rbp - 42], r10b
        mov byte[rbp - 41], sil
        call laser_round
        mov dword[rbp - 92], eax
        movzx eax, byte[rbp - 41]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[rbp - 48]
        movzx eax, byte[rbp - 64]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, eax
        mulss xmm1, dword[rbp - 52]
        addss xmm1, xmm0
        xorps xmm0, xmm0
        cvtss2sd xmm0, xmm1
        call laser_round
        movzx ecx, byte[rbp - 42]
        xorps xmm1, xmm1
        cvtsi2ss xmm1, ecx
        movzx ecx, byte[rbp - 68]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, ecx
        mov dword[rbp - 64], eax
        mulss xmm1, dword[rbp - 48]
        mulss xmm0, dword[rbp - 52]
        addss xmm0, xmm1
        jmp laser_LBB22_25
laser_LBB22_23:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_ZN9CKosImage8getPixelEii:
        push rbp
        mov rbp, rsp
        imul edx, dword[rdi + 40]
        lea eax, [rdx + rsi]
        pop rbp
        ret
        align 16, 0x90
_ZN9CKosImage4DrawE5Pointfi:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 8], edx
        pop rbp
        jmp _ZN9CKosImage4DrawE5Pointf
        align 16, 0x90
_ZN9CKosImage4DrawE5Pointfi3RGB:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov byte[rdi], 1
        mov word[rdi + 1], cx
        shr ecx, 16
        mov byte[rdi + 3], cl
        mov dword[rdi + 8], edx
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_Z15CollRecrVsPoint5Point4Rect:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        shr rax, 32
        mov rcx, rsi
        shr rcx, 32
        cmp edi, esi
        setg r8b
        cmp eax, ecx
        setg r9b
        and r9b, r8b
        add esi, edx
        cmp esi, edi
        setg sil
        and sil, r9b
        cmp sil, 1
        jne laser_LBB26_1
        shr rdx, 32
        add edx, ecx
        cmp edx, eax
        setg al
        pop rbp
        ret
laser_LBB26_1:
        xor eax, eax
        pop rbp
        ret
        align 16, 0x90
_Z8GetField5Pointb:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        shr rcx, 32
        mov rax, -9223372034707292160
        test rdi, rax
        setne al
        cmp edi, 16
        setge dl
        cmp ecx, 16
        setge r8b
        or r8b, dl
        or r8b, al
        mov al, 4
        jne laser_LBB27_4
        and edi, 2147483647
        lea rdx, [rcx + 2*rcx]
        lea rcx, [level]
        test sil, sil
        je laser_LBB27_3
        mov rax, rdx
        shl rax, 4
        add rax, rcx
        lea rsi, [rdi + 2*rdi]
        movzx eax, byte[rax + rsi + 1]
        test al, al
        je laser_LBB27_3
laser_LBB27_4:
        pop rbp
        ret
laser_LBB27_3:
        shl rdx, 4
        add rcx, rdx
        lea rax, [rdi + 2*rdi]
        movzx eax, byte[rcx + rax]
        pop rbp
        ret
        align 16, 0x90
_Z7SetModei:
        push rbp
        mov rbp, rsp
        mov dword[gameMode], edi
        call _Z11draw_windowv
        cmp byte[_ZL5dirty], 1
        jne laser_LBB28_2
        mov edi, 384
        mov esi, 384
        call present
laser_LBB28_2:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB28_4
        call message
laser_LBB28_4:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 40
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
        align 4
laser_LCPI29_0:
        dd 0x43340000
        align 16, 0x90
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, dword[gameMode]
        cmp eax, 1
        jg laser_LBB29_14
        test eax, eax
        je laser_LBB29_58
        cmp eax, 1
        jne laser_LBB29_185
        xor eax, eax
        lea rcx, [img_levels]
        mov rdx, qword[renderLevels]
        jmp laser_LBB29_4
        align 16, 0x90
laser_LBB29_9:
        inc eax
        add rcx, 1152
        cmp eax, 384
        je laser_LBB29_10
laser_LBB29_4:
        mov rsi, rcx
        xor edi, edi
        jmp laser_LBB29_5
        align 16, 0x90
laser_LBB29_8:
        inc rdi
        add rsi, 3
        cmp rdi, 384
        je laser_LBB29_9
laser_LBB29_5:
        movsxd r8, dword[rdx + 8]
        cmp rdi, r8
        jge laser_LBB29_8
        cmp eax, dword[rdx + 12]
        jge laser_LBB29_8
        mov r9, qword[rdx]
        imul r8d, eax
        add r8d, edi
        lea r8, [r8 + 2*r8]
        movzx r10d, byte[rsi + 2]
        mov byte[r9 + r8 + 2], r10b
        movzx r10d, word[rsi]
        mov word[r9 + r8], r10w
        jmp laser_LBB29_8
laser_LBB29_14:
        cmp eax, 4
        je laser_LBB29_85
        cmp eax, 2
        jne laser_LBB29_185
        mov eax, 388
        mov ecx, 772
        mov edx, 1156
        xor esi, esi
        lea rdi, [img_gamebg]
        xor r8d, r8d
        align 16, 0x90
laser_LBB29_17:
        mov r9, rsi
        xor r10d, r10d
        mov rbx, rdi
        align 16, 0x90
laser_LBB29_18:
        mov r11, qword[frame]
        add r11, r9
        mov r14d, 2
        align 16, 0x90
laser_LBB29_19:
        movzx r15d, byte[rbx + 2]
        movzx r12d, word[rbx]
        shl r15d, 16
        or r15d, r12d
        mov dword[r11 + 4*r14 - 8], r15d
        movzx r15d, byte[rbx + 5]
        movzx r12d, word[rbx + 3]
        shl r15d, 16
        or r15d, r12d
        mov dword[r11 + 4*r14 - 4], r15d
        movzx r15d, byte[rbx + 8]
        movzx r12d, word[rbx + 6]
        add rbx, 9
        shl r15d, 16
        or r15d, r12d
        mov dword[r11 + 4*r14], r15d
        add r14, 3
        cmp r14, 98
        jne laser_LBB29_19
        inc r10
        add r9, 1536
        cmp r10, 96
        jne laser_LBB29_18
        mov r9, rax
        xor r10d, r10d
        mov r11, rdi
        align 16, 0x90
laser_LBB29_22:
        mov rbx, qword[frame]
        add rbx, r9
        xor r14d, r14d
        align 16, 0x90
laser_LBB29_23:
        movzx r15d, byte[r11 + 2]
        movzx r12d, word[r11]
        shl r15d, 16
        or r15d, r12d
        mov dword[rbx + 4*r14 - 4], r15d
        movzx r15d, byte[r11 + 5]
        movzx r12d, word[r11 + 3]
        add r11, 6
        shl r15d, 16
        or r15d, r12d
        mov dword[rbx + 4*r14], r15d
        add r14, 2
        cmp r14, 96
        jne laser_LBB29_23
        inc r10
        add r9, 1536
        cmp r10, 96
        jne laser_LBB29_22
        mov r9, rcx
        xor r10d, r10d
        mov r11, rdi
        align 16, 0x90
laser_LBB29_26:
        mov rbx, qword[frame]
        add rbx, r9
        xor r14d, r14d
        align 16, 0x90
laser_LBB29_27:
        movzx r15d, byte[r11 + 2]
        movzx r12d, word[r11]
        shl r15d, 16
        or r15d, r12d
        mov dword[rbx + 4*r14 - 4], r15d
        movzx r15d, byte[r11 + 5]
        movzx r12d, word[r11 + 3]
        add r11, 6
        shl r15d, 16
        or r15d, r12d
        mov dword[rbx + 4*r14], r15d
        add r14, 2
        cmp r14, 96
        jne laser_LBB29_27
        inc r10
        add r9, 1536
        cmp r10, 96
        jne laser_LBB29_26
        mov r9, rdx
        xor r10d, r10d
        mov r11, rdi
        align 16, 0x90
laser_LBB29_30:
        mov rbx, qword[frame]
        add rbx, r9
        xor r14d, r14d
        align 16, 0x90
laser_LBB29_31:
        movzx r15d, byte[r11 + 2]
        movzx r12d, word[r11]
        shl r15d, 16
        or r15d, r12d
        mov dword[rbx + 4*r14 - 4], r15d
        movzx r15d, byte[r11 + 5]
        movzx r12d, word[r11 + 3]
        add r11, 6
        shl r15d, 16
        or r15d, r12d
        mov dword[rbx + 4*r14], r15d
        add r14, 2
        cmp r14, 96
        jne laser_LBB29_31
        inc r10
        add r9, 1536
        cmp r10, 96
        jne laser_LBB29_30
        inc r8
        add rsi, 147456
        add rax, 147456
        add rcx, 147456
        add rdx, 147456
        cmp r8, 4
        jne laser_LBB29_17
        mov byte[_ZL5dirty], 1
        xor ebx, ebx
        xor r15d, r15d
        jmp laser_LBB29_35
        align 16, 0x90
laser_LBB29_44:
        inc r15
        mov rbx, qword[rbp - 48]
        add rbx, 36864
        cmp r15, 16
        je laser_LBB29_45
laser_LBB29_35:
        mov r12, r15
        shl r12, 32
        lea r13, [r15 + 2*r15]
        shl r13, 4
        lea rax, [level]
        add r13, rax
        mov qword[rbp - 48], rbx
        xor r14d, r14d
        jmp laser_LBB29_36
        align 16, 0x90
laser_LBB29_43:
        inc r14
        add rbx, 96
        cmp r14, 16
        je laser_LBB29_44
laser_LBB29_36:
        lea rax, [r14 + 2*r14]
        cmp byte[r13 + rax], 0
        je laser_LBB29_43
        mov rdi, r12
        or rdi, r14
        mov esi, 1
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB29_43
        mov rcx, rbx
        xor edx, edx
        align 16, 0x90
laser_LBB29_39:
        mov rsi, qword[frame]
        add rsi, rcx
        mov edi, 1
        align 16, 0x90
laser_LBB29_40:
        movzx r8d, byte[rax + 2]
        movzx r9d, word[rax]
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi - 4], r8d
        movzx r8d, byte[rax + 5]
        movzx r9d, word[rax + 3]
        add rax, 6
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi], r8d
        add rdi, 2
        cmp rdi, 25
        jne laser_LBB29_40
        inc rdx
        add rcx, 1536
        cmp rdx, 24
        jne laser_LBB29_39
        mov byte[_ZL5dirty], 1
        jmp laser_LBB29_43
laser_LBB29_10:
        movsxd rcx, dword[levelIndex]
        imul rax, rcx, -2004318071
        shr rax, 32
        add eax, ecx
        mov ecx, eax
        shr ecx, 31
        sar eax, 4
        add eax, ecx
        mov dword[levelPage], eax
        mov edx, eax
        shl edx, 5
        sub edx, eax
        sub edx, eax
        mov ecx, dword[levelCount]
        lea esi, [rdx + 30]
        cmp ecx, esi
        cmovl esi, ecx
        cmp edx, esi
        jge laser_LBB29_64
        mov ebx, edx
        xor r12d, r12d
        xor r13d, r13d
        jmp laser_LBB29_12
        align 16, 0x90
laser_LBB29_62:
        mov byte[r15], 1
        mov byte[r15 + 3], -86
        mov word[r15 + 1], 0
        xorps xmm0, xmm0
        mov rdi, r15
        mov rsi, r14
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[r15], 0
        mov edx, 11141120
laser_LBB29_63:
        inc ebx
        mov rdi, r14
        mov esi, ebx
        call _Z17draw_level_number5Pointi3RGB
        inc r13d
        mov eax, dword[levelPage]
        mov ecx, dword[levelCount]
        mov edx, eax
        shl edx, 5
        sub edx, eax
        sub edx, eax
        lea esi, [rdx + 30]
        cmp ecx, esi
        cmovl esi, ecx
        cmp ebx, esi
        jge laser_LBB29_64
laser_LBB29_12:
        mov eax, r12d
        imul ecx, ebx, -1431655765
        add ecx, 715827882
        ror ecx, 1
        cmp ecx, 715827883
        setb cl
        cmp ebx, edx
        setne dl
        and dl, cl
        mov ecx, 0
        cmovne r13d, ecx
        movzx r12d, dl
        add r12d, eax
        mov r14d, r13d
        shl r14d, 6
        sub r14d, r13d
        sub r14d, r13d
        add r14d, 11
        imul eax, r12d, 61
        add eax, 11
        shl rax, 32
        or r14, rax
        mov r15, qword[objnumber_box]
        cmp ebx, dword[levelIndex]
        je laser_LBB29_62
        xorps xmm0, xmm0
        mov rdi, r15
        mov rsi, r14
        call _ZN9CKosImage4DrawE5Pointf
        mov edx, 2433815
        jmp laser_LBB29_63
laser_LBB29_45:
        cmp dword[gameStatus], 2
        je laser_LBB29_185
        mov rbx, qword[renderPlayer]
        mov rdi, qword[player+8]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB29_47
        align 16, 0x90
laser_LBB29_52:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB29_53
laser_LBB29_47:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB29_48
        align 16, 0x90
laser_LBB29_51:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB29_52
laser_LBB29_48:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB29_51
        cmp r14d, dword[rbx + 12]
        jge laser_LBB29_51
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB29_51
laser_LBB29_64:
        mov rbx, 1365799600137
        test eax, eax
        jle laser_LBB29_66
        mov rdi, qword[objbutton1]
        xorps xmm0, xmm0
        mov rsi, rbx
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objbutton_arrow]
        mov rsi, 1451698946072
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov eax, dword[levelPage]
        mov ecx, dword[levelCount]
laser_LBB29_66:
        mov edx, ecx
        dec edx
        movsxd rdx, edx
        imul rdx, rdx, -2004318071
        shr rdx, 32
        add ecx, edx
        dec ecx
        mov edx, ecx
        shr edx, 31
        sar ecx, 4
        add ecx, edx
        cmp eax, ecx
        jge laser_LBB29_68
        mov rdi, qword[objbutton1]
        add rbx, 61
        xorps xmm0, xmm0
        mov rsi, rbx
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objbutton_arrow]
        mov rsi, 1455993913433
        movss xmm0, dword[laser_LCPI29_0]
        call _ZN9CKosImage4DrawE5Pointf
laser_LBB29_68:
        mov rcx, qword[renderLevels]
        mov r8, qword[rcx]
        test r8, r8
        je laser_LBB29_185
        mov eax, dword[rcx + 12]
        test eax, eax
        jle laser_LBB29_184
        mov ecx, dword[rcx + 8]
        mov edx, ecx
        and edx, 2147483646
        mov esi, 4
        xor edi, edi
        jmp laser_LBB29_71
        align 16, 0x90
laser_LBB29_72:
        mov r11, r8
laser_LBB29_78:
        inc rdi
        add rsi, 1536
        mov r8, r11
        cmp rdi, rax
        je laser_LBB29_184
laser_LBB29_71:
        test ecx, ecx
        jle laser_LBB29_72
        mov r9, qword[frame]
        cmp ecx, 1
        jne laser_LBB29_79
        xor r10d, r10d
laser_LBB29_75:
        mov r11, r8
        test cl, 1
        je laser_LBB29_78
        cmp rdi, 384
        setae bl
        lea r11, [r8 + 3]
        cmp r10, 384
        setae r14b
        or r14b, bl
        jne laser_LBB29_78
        lea rbx, [rdi + 2*rdi]
        shl rbx, 9
        add r9, rbx
        movzx ebx, byte[r8 + 2]
        movzx r8d, word[r8]
        shl ebx, 16
        or ebx, r8d
        mov dword[r9 + 4*r10], ebx
        jmp laser_LBB29_78
        align 16, 0x90
laser_LBB29_79:
        lea r11, [r9 + rsi]
        xor r10d, r10d
        jmp laser_LBB29_80
        align 16, 0x90
laser_LBB29_84:
        add r8, 6
        add r10, 2
        cmp rdx, r10
        je laser_LBB29_75
laser_LBB29_80:
        cmp rdi, 384
        setae bl
        cmp r10, 384
        setae r14b
        or r14b, bl
        jne laser_LBB29_82
        movzx ebx, byte[r8 + 2]
        movzx r14d, word[r8]
        shl ebx, 16
        or ebx, r14d
        mov dword[r11 + 4*r10 - 4], ebx
laser_LBB29_82:
        cmp rdi, 384
        setae bl
        cmp r10, 384
        setae r14b
        or r14b, bl
        jne laser_LBB29_84
        movzx ebx, byte[r8 + 5]
        movzx r14d, word[r8 + 3]
        shl ebx, 16
        or ebx, r14d
        mov dword[r11 + 4*r10], ebx
        jmp laser_LBB29_84
laser_LBB29_58:
        lea rdx, [img_menu]
        xor eax, eax
        xor ecx, ecx
        align 16, 0x90
laser_LBB29_59:
        mov rsi, qword[frame]
        add rsi, rax
        mov edi, 2
        align 16, 0x90
laser_LBB29_60:
        movzx r8d, byte[rdx + 2]
        movzx r9d, word[rdx]
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi - 8], r8d
        movzx r8d, byte[rdx + 5]
        movzx r9d, word[rdx + 3]
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi - 4], r8d
        movzx r8d, byte[rdx + 8]
        movzx r9d, word[rdx + 6]
        add rdx, 9
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi], r8d
        add rdi, 3
        cmp rdi, 386
        jne laser_LBB29_60
        inc rcx
        add rax, 1536
        cmp rcx, 384
        jne laser_LBB29_59
laser_LBB29_184:
        mov byte[_ZL5dirty], 1
laser_LBB29_185:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
laser_LBB29_85:
        mov eax, 96
        xor ecx, ecx
        lea rdx, [img_gamebg]
        jmp laser_LBB29_86
        align 16, 0x90
laser_LBB29_114:
        inc rcx
        add eax, 96
        cmp rcx, 4
        je laser_LBB29_115
laser_LBB29_86:
        mov rdi, qword[renderLevels]
        mov esi, ecx
        shl esi, 5
        lea esi, [rsi + 2*rsi]
        mov r8, rdx
        mov r9d, esi
        jmp laser_LBB29_87
        align 16, 0x90
laser_LBB29_92:
        inc r9d
        add r8, 288
        cmp r9d, eax
        je laser_LBB29_93
laser_LBB29_87:
        mov r10, r8
        xor r11d, r11d
        jmp laser_LBB29_88
        align 16, 0x90
laser_LBB29_91:
        inc r11
        add r10, 3
        cmp r11, 96
        je laser_LBB29_92
laser_LBB29_88:
        movsxd rbx, dword[rdi + 8]
        cmp r11, rbx
        jge laser_LBB29_91
        cmp r9d, dword[rdi + 12]
        jge laser_LBB29_91
        mov r14, qword[rdi]
        imul ebx, r9d
        add ebx, r11d
        lea rbx, [rbx + 2*rbx]
        movzx r15d, byte[r10 + 2]
        mov byte[r14 + rbx + 2], r15b
        movzx r15d, word[r10]
        mov word[r14 + rbx], r15w
        jmp laser_LBB29_91
        align 16, 0x90
laser_LBB29_93:
        mov rdi, qword[renderLevels]
        mov r8, rdx
        mov r9d, esi
        jmp laser_LBB29_94
        align 16, 0x90
laser_LBB29_99:
        inc r9d
        add r8, 288
        cmp r9d, eax
        je laser_LBB29_100
laser_LBB29_94:
        mov r10d, 96
        mov r11, r8
        jmp laser_LBB29_95
        align 16, 0x90
laser_LBB29_98:
        inc r10
        add r11, 3
        cmp r10, 192
        je laser_LBB29_99
laser_LBB29_95:
        movsxd rbx, dword[rdi + 8]
        cmp r10, rbx
        jge laser_LBB29_98
        cmp r9d, dword[rdi + 12]
        jge laser_LBB29_98
        mov r14, qword[rdi]
        imul ebx, r9d
        add ebx, r10d
        lea rbx, [rbx + 2*rbx]
        movzx r15d, byte[r11 + 2]
        mov byte[r14 + rbx + 2], r15b
        movzx r15d, word[r11]
        mov word[r14 + rbx], r15w
        jmp laser_LBB29_98
        align 16, 0x90
laser_LBB29_100:
        mov rdi, qword[renderLevels]
        mov r8, rdx
        mov r9d, esi
        jmp laser_LBB29_101
        align 16, 0x90
laser_LBB29_106:
        inc r9d
        add r8, 288
        cmp r9d, eax
        je laser_LBB29_107
laser_LBB29_101:
        mov r10d, 192
        mov r11, r8
        jmp laser_LBB29_102
        align 16, 0x90
laser_LBB29_105:
        inc r10
        add r11, 3
        cmp r10, 288
        je laser_LBB29_106
laser_LBB29_102:
        movsxd rbx, dword[rdi + 8]
        cmp r10, rbx
        jge laser_LBB29_105
        cmp r9d, dword[rdi + 12]
        jge laser_LBB29_105
        mov r14, qword[rdi]
        imul ebx, r9d
        add ebx, r10d
        lea rbx, [rbx + 2*rbx]
        movzx r15d, byte[r11 + 2]
        mov byte[r14 + rbx + 2], r15b
        movzx r15d, word[r11]
        mov word[r14 + rbx], r15w
        jmp laser_LBB29_105
        align 16, 0x90
laser_LBB29_107:
        mov rdi, qword[renderLevels]
        mov r8, rdx
        jmp laser_LBB29_108
        align 16, 0x90
laser_LBB29_113:
        inc esi
        add r8, 288
        cmp esi, eax
        je laser_LBB29_114
laser_LBB29_108:
        mov r9d, 288
        mov r10, r8
        jmp laser_LBB29_109
        align 16, 0x90
laser_LBB29_112:
        inc r9
        add r10, 3
        cmp r9, 384
        je laser_LBB29_113
laser_LBB29_109:
        movsxd r11, dword[rdi + 8]
        cmp r9, r11
        jge laser_LBB29_112
        cmp esi, dword[rdi + 12]
        jge laser_LBB29_112
        mov rbx, qword[rdi]
        imul r11d, esi
        add r11d, r9d
        lea r11, [r11 + 2*r11]
        movzx r14d, byte[r10 + 2]
        mov byte[rbx + r11 + 2], r14b
        movzx r14d, word[r10]
        mov word[rbx + r11], r14w
        jmp laser_LBB29_112
laser_LBB29_115:
        mov ebx, 24
        xor ecx, ecx
        jmp laser_LBB29_116
        align 16, 0x90
laser_LBB29_126:
        mov rcx, qword[rbp - 56]
        inc rcx
        add ebx, 24
        cmp rcx, 16
        je laser_LBB29_127
laser_LBB29_116:
        mov r12, rcx
        shl r12, 32
        lea eax, [8*rcx]
        lea eax, [rax + 2*rax]
        mov dword[rbp - 48], eax
        mov qword[rbp - 56], rcx
        lea r15, [rcx + 2*rcx]
        shl r15, 4
        lea rax, [level]
        add r15, rax
        xor r14d, r14d
        jmp laser_LBB29_117
        align 16, 0x90
laser_LBB29_125:
        inc r14
        cmp r14, 16
        je laser_LBB29_126
laser_LBB29_117:
        lea rax, [r14 + 2*r14]
        cmp byte[r15 + rax], 0
        je laser_LBB29_125
        mov r13, qword[renderLevels]
        mov rdi, r12
        or rdi, r14
        mov esi, 1
        call _Z6GetImg5Pointb
        lea rcx, [8*r14]
        lea rcx, [rcx + 2*rcx]
        mov edx, dword[rbp - 48]
        jmp laser_LBB29_119
        align 16, 0x90
laser_LBB29_124:
        inc edx
        add rax, 72
        cmp edx, ebx
        je laser_LBB29_125
laser_LBB29_119:
        xor esi, esi
        mov rdi, rcx
        jmp laser_LBB29_120
        align 16, 0x90
laser_LBB29_123:
        inc rdi
        add rsi, 3
        cmp rsi, 72
        je laser_LBB29_124
laser_LBB29_120:
        movsxd r8, dword[r13 + 8]
        cmp rdi, r8
        jge laser_LBB29_123
        cmp edx, dword[r13 + 12]
        jge laser_LBB29_123
        mov r9, qword[r13]
        imul r8d, edx
        add r8d, edi
        lea r8, [r8 + 2*r8]
        movzx r10d, byte[rax + rsi + 2]
        mov byte[r9 + r8 + 2], r10b
        movzx r10d, word[rax + rsi]
        mov word[r9 + r8], r10w
        jmp laser_LBB29_123
laser_LBB29_127:
        mov eax, dword[gameStatus]
        test eax, eax
        je laser_LBB29_131
        cmp eax, 1
        je laser_LBB29_132
        cmp eax, 2
        jne laser_LBB29_134
        lea rax, [laser_L_str_36]
        jmp laser_LBB29_133
laser_LBB29_53:
        mov rdi, qword[objPlayer]
        movss xmm0, dword[player+16]
        xor esi, esi
        call _ZN9CKosImage4DrawE5Pointf
        mov rdx, qword[renderPlayer]
        mov rsi, qword[rdx]
        test rsi, rsi
        je laser_LBB29_185
        mov eax, dword[rdx + 12]
        test eax, eax
        jle laser_LBB29_184
        mov ecx, dword[player+8]
        shl ecx, 3
        lea ecx, [rcx + 2*rcx]
        mov edi, dword[player+12]
        shl edi, 3
        lea edi, [rdi + 2*rdi]
        mov edx, dword[rdx + 8]
        movsxd rdi, edi
        mov qword[rbp - 48], rcx
        movsxd rcx, ecx
        mov r9d, edx
        and r9d, 2147483646
        lea r10, [rdi + 2*rdi]
        shl r10, 9
        lea r10, [r10 + 4*rcx]
        add r10, 4
        shl rcx, 2
        mov qword[rbp - 56], rcx
        xor r11d, r11d
        jmp laser_LBB29_56
        align 16, 0x90
laser_LBB29_57:
        mov r12, rsi
laser_LBB29_183:
        inc r11
        add r10, 1536
        mov rsi, r12
        cmp r11, rax
        je laser_LBB29_184
laser_LBB29_56:
        test edx, edx
        jle laser_LBB29_57
        lea r15, [r11 + rdi]
        mov rbx, qword[frame]
        cmp edx, 1
        jne laser_LBB29_186
        xor r14d, r14d
laser_LBB29_179:
        mov r12, rsi
        test dl, 1
        je laser_LBB29_183
        lea r12, [rsi + 3]
        cmp r15, 383
        ja laser_LBB29_183
        mov rcx, qword[rbp - 48]
        lea r13d, [rcx + r14]
        cmp r13d, 383
        ja laser_LBB29_183
        lea r15, [r15 + 2*r15]
        shl r15, 9
        add r15, qword[rbp - 56]
        add rbx, r15
        movzx r15d, byte[rsi + 2]
        movzx esi, word[rsi]
        shl r15d, 16
        or r15d, esi
        mov dword[rbx + 4*r14], r15d
        jmp laser_LBB29_183
        align 16, 0x90
laser_LBB29_186:
        lea r12, [rbx + r10]
        mov r13, qword[rbp - 48]
        xor r14d, r14d
        jmp laser_LBB29_187
        align 16, 0x90
laser_LBB29_191:
        add rsi, 6
        add r14, 2
        add r13d, 2
        cmp r9, r14
        je laser_LBB29_179
laser_LBB29_187:
        cmp r15, 384
        setae r8b
        cmp r13d, 384
        setae cl
        or cl, r8b
        jne laser_LBB29_189
        movzx ecx, byte[rsi + 2]
        movzx r8d, word[rsi]
        shl ecx, 16
        or ecx, r8d
        mov dword[r12 + 4*r14 - 4], ecx
laser_LBB29_189:
        cmp r15, 384
        setae cl
        lea r8d, [r13 + 1]
        cmp r8d, 384
        setae r8b
        or r8b, cl
        jne laser_LBB29_191
        movzx ecx, byte[rsi + 5]
        movzx r8d, word[rsi + 3]
        shl ecx, 16
        or ecx, r8d
        mov dword[r12 + 4*r14], ecx
        jmp laser_LBB29_191
laser_LBB29_132:
        lea rax, [laser_L_str_35]
laser_LBB29_133:
        mov qword[_ZL7overlay], rax
        jmp laser_LBB29_134
laser_LBB29_131:
        mov rdi, qword[objPlayer1]
        mov eax, dword[player+8]
        shl eax, 3
        lea esi, [rax + 2*rax]
        mov eax, dword[player+12]
        shl eax, 3
        lea eax, [rax + 2*rax]
        shl rax, 32
        or rsi, rax
        movss xmm0, dword[player+16]
        call _ZN9CKosImage4DrawE5Pointf
laser_LBB29_134:
        mov ebx, 360
        mov r14d, 16
        mov r15, 103079215104
        align 16, 0x90
laser_LBB29_135:
        lea rsi, [rbx - 360]
        mov rdi, qword[objblack]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 336]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 312]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 288]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 264]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 240]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 216]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 192]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 168]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 144]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 120]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 96]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 72]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 48]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        lea rsi, [rbx - 24]
        xorps xmm0, xmm0
        call _ZN9CKosImage4DrawE5Pointf
        mov rdi, qword[objblack]
        xorps xmm0, xmm0
        mov rsi, rbx
        call _ZN9CKosImage4DrawE5Pointf
        add rbx, r15
        dec r14
        jne laser_LBB29_135
        mov eax, dword[gameStatus]
        test eax, eax
        je laser_LBB29_139
        cmp eax, 1
        jne laser_LBB29_146
        mov eax, dword[levelCount]
        dec eax
        cmp dword[levelIndex], eax
        jge laser_LBB29_146
laser_LBB29_139:
        mov eax, 192
        lea rcx, [img_buttons+39159]
        mov rdx, qword[renderLevels]
        jmp laser_LBB29_140
        align 16, 0x90
laser_LBB29_145:
        inc eax
        add rcx, 687
        cmp eax, 249
        je laser_LBB29_146
laser_LBB29_140:
        mov esi, 77
        mov rdi, rcx
        jmp laser_LBB29_141
        align 16, 0x90
laser_LBB29_144:
        inc rsi
        add rdi, 3
        cmp rsi, 306
        je laser_LBB29_145
laser_LBB29_141:
        movsxd r8, dword[rdx + 8]
        cmp rsi, r8
        jge laser_LBB29_144
        cmp eax, dword[rdx + 12]
        jge laser_LBB29_144
        mov r9, qword[rdx]
        imul r8d, eax
        add r8d, esi
        lea r8, [r8 + 2*r8]
        movzx r10d, byte[rdi + 2]
        mov byte[r9 + r8 + 2], r10b
        movzx r10d, word[rdi]
        mov word[r9 + r8], r10w
        jmp laser_LBB29_144
laser_LBB29_146:
        mov eax, 255
        lea rcx, [img_buttons+78318]
        mov rdx, qword[renderLevels]
        jmp laser_LBB29_147
        align 16, 0x90
laser_LBB29_152:
        inc eax
        add rcx, 687
        cmp eax, 312
        je laser_LBB29_153
laser_LBB29_147:
        mov esi, 77
        mov rdi, rcx
        jmp laser_LBB29_148
        align 16, 0x90
laser_LBB29_151:
        inc rsi
        add rdi, 3
        cmp rsi, 306
        je laser_LBB29_152
laser_LBB29_148:
        movsxd r8, dword[rdx + 8]
        cmp rsi, r8
        jge laser_LBB29_151
        cmp eax, dword[rdx + 12]
        jge laser_LBB29_151
        mov r9, qword[rdx]
        imul r8d, eax
        add r8d, esi
        lea r8, [r8 + 2*r8]
        movzx r10d, byte[rdi + 2]
        mov byte[r9 + r8 + 2], r10b
        movzx r10d, word[rdi]
        mov word[r9 + r8], r10w
        jmp laser_LBB29_151
laser_LBB29_153:
        mov eax, 318
        lea rcx, [img_buttons]
        mov rdx, qword[renderLevels]
        jmp laser_LBB29_154
        align 16, 0x90
laser_LBB29_159:
        inc eax
        add rcx, 687
        cmp eax, 375
        je laser_LBB29_160
laser_LBB29_154:
        mov esi, 77
        mov rdi, rcx
        jmp laser_LBB29_155
        align 16, 0x90
laser_LBB29_158:
        inc rsi
        add rdi, 3
        cmp rsi, 306
        je laser_LBB29_159
laser_LBB29_155:
        movsxd r8, dword[rdx + 8]
        cmp rsi, r8
        jge laser_LBB29_158
        cmp eax, dword[rdx + 12]
        jge laser_LBB29_158
        mov r9, qword[rdx]
        imul r8d, eax
        add r8d, esi
        lea r8, [r8 + 2*r8]
        movzx r10d, byte[rdi + 2]
        mov byte[r9 + r8 + 2], r10b
        movzx r10d, word[rdi]
        mov word[r9 + r8], r10w
        jmp laser_LBB29_158
laser_LBB29_160:
        mov rcx, qword[renderLevels]
        mov r8, qword[rcx]
        test r8, r8
        je laser_LBB29_185
        mov eax, dword[rcx + 12]
        test eax, eax
        jle laser_LBB29_184
        mov ecx, dword[rcx + 8]
        mov edx, ecx
        and edx, 2147483646
        mov esi, 4
        xor edi, edi
        jmp laser_LBB29_163
        align 16, 0x90
laser_LBB29_164:
        mov r11, r8
laser_LBB29_170:
        inc rdi
        add rsi, 1536
        mov r8, r11
        cmp rdi, rax
        je laser_LBB29_184
laser_LBB29_163:
        test ecx, ecx
        jle laser_LBB29_164
        mov r9, qword[frame]
        cmp ecx, 1
        jne laser_LBB29_171
        xor r10d, r10d
laser_LBB29_167:
        mov r11, r8
        test cl, 1
        je laser_LBB29_170
        cmp rdi, 384
        setae bl
        lea r11, [r8 + 3]
        cmp r10, 384
        setae r14b
        or r14b, bl
        jne laser_LBB29_170
        lea rbx, [rdi + 2*rdi]
        shl rbx, 9
        add r9, rbx
        movzx ebx, byte[r8 + 2]
        movzx r8d, word[r8]
        shl ebx, 16
        or ebx, r8d
        mov dword[r9 + 4*r10], ebx
        jmp laser_LBB29_170
        align 16, 0x90
laser_LBB29_171:
        lea r11, [r9 + rsi]
        xor r10d, r10d
        jmp laser_LBB29_172
        align 16, 0x90
laser_LBB29_176:
        add r8, 6
        add r10, 2
        cmp rdx, r10
        je laser_LBB29_167
laser_LBB29_172:
        cmp rdi, 384
        setae bl
        cmp r10, 384
        setae r14b
        or r14b, bl
        jne laser_LBB29_174
        movzx ebx, byte[r8 + 2]
        movzx r14d, word[r8]
        shl ebx, 16
        or ebx, r14d
        mov dword[r11 + 4*r10 - 4], ebx
laser_LBB29_174:
        cmp rdi, 384
        setae bl
        cmp r10, 384
        setae r14b
        or r14b, bl
        jne laser_LBB29_176
        movzx ebx, byte[r8 + 5]
        movzx r14d, word[r8 + 3]
        shl ebx, 16
        or ebx, r14d
        mov dword[r11 + 4*r10], ebx
        jmp laser_LBB29_176
        align 16, 0x90
_Z7IsWater5Point:
        push rbp
        mov rbp, rsp
        mov rcx, rdi
        shr rcx, 32
        mov rax, -9223372034707292160
        test rdi, rax
        setne al
        cmp edi, 16
        setge dl
        cmp ecx, 16
        setge sil
        or sil, dl
        or sil, al
        mov al, 1
        jne laser_LBB30_2
        and edi, 2147483647
        lea rax, [rcx + 2*rcx]
        shl rax, 4
        lea rcx, [level]
        add rcx, rax
        lea rax, [rdi + 2*rdi]
        movzx eax, byte[rcx + rax]
        cmp al, 1
        sete cl
        cmp al, 23
        sete al
        or al, cl
laser_LBB30_2:
        pop rbp
        ret
        align 16, 0x90
_Z12RenderPandus5Point:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2
        mov rbx, -9223372034707292160
        mov r9, rdi
        shr r9, 32
        lea r8d, [rdi - 1]
        lea eax, [r9 - 1]
        mov rdx, rax
        shl rdx, 32
        mov r10b, 1
        mov cl, 1
        cmp eax, 15
        jg laser_LBB31_4
        cmp r8d, 15
        jg laser_LBB31_4
        lea rsi, [rdx + r8]
        and rsi, rbx
        jne laser_LBB31_4
        mov ecx, r8d
        and ecx, 2147483647
        lea rsi, [rax + 2*rax]
        shl rsi, 4
        lea r11, [level]
        add r11, rsi
        lea rcx, [rcx + 2*rcx]
        movzx ecx, byte[r11 + rcx]
        cmp cl, 1
        sete sil
        cmp cl, 23
        sete cl
        or cl, sil
laser_LBB31_4:
        mov r15d, edi
        cmp eax, 15
        jg laser_LBB31_8
        cmp edi, 15
        jg laser_LBB31_8
        mov rsi, rdx
        or rsi, r15
        and rsi, rbx
        jne laser_LBB31_8
        mov esi, edi
        and esi, 2147483647
        lea r10, [rax + 2*rax]
        shl r10, 4
        lea r11, [level]
        add r11, r10
        lea rsi, [rsi + 2*rsi]
        movzx esi, byte[r11 + rsi]
        cmp sil, 1
        sete r11b
        cmp sil, 23
        sete r10b
        or r10b, r11b
laser_LBB31_8:
        lea r14d, [rdi + 1]
        mov sil, 1
        mov r11b, 1
        cmp eax, 15
        jg laser_LBB31_12
        cmp r14d, 15
        jg laser_LBB31_12
        or rdx, r14
        and rdx, rbx
        jne laser_LBB31_12
        mov edx, r14d
        and edx, 2147483647
        lea rax, [rax + 2*rax]
        shl rax, 4
        lea r11, [level]
        add r11, rax
        lea rax, [rdx + 2*rdx]
        movzx eax, byte[r11 + rax]
        cmp al, 1
        sete dl
        cmp al, 23
        sete r11b
        or r11b, dl
laser_LBB31_12:
        mov r12, -4294967296
        and r12, rdi
        cmp r9d, 15
        jg laser_LBB31_16
        cmp r8d, 15
        jg laser_LBB31_16
        lea rax, [r12 + r8]
        and rax, rbx
        jne laser_LBB31_16
        mov eax, r8d
        and eax, 2147483647
        lea rdx, [r9 + 2*r9]
        shl rdx, 4
        lea rsi, [level]
        add rsi, rdx
        lea rax, [rax + 2*rax]
        movzx eax, byte[rsi + rax]
        cmp al, 1
        sete dl
        cmp al, 23
        sete sil
        or sil, dl
laser_LBB31_16:
        mov byte[rbp - 41], 1
        mov dl, 1
        cmp r9d, 15
        jg laser_LBB31_20
        cmp r14d, 15
        jg laser_LBB31_20
        or r12, r14
        and r12, rbx
        jne laser_LBB31_20
        mov edx, r14d
        and edx, 2147483647
        lea r12, [r9 + 2*r9]
        shl r12, 4
        lea r13, [level]
        add r13, r12
        lea rdx, [rdx + 2*rdx]
        movzx edx, byte[r13 + rdx]
        cmp dl, 1
        sete r12b
        cmp dl, 23
        sete dl
        or dl, r12b
laser_LBB31_20:
        lea r12d, [r9 + 1]
        mov r13, r12
        shl r13, 32
        cmp r12d, 15
        jg laser_LBB31_24
        cmp r8d, 15
        jg laser_LBB31_24
        lea r9, [r8 + r13]
        and r9, rbx
        jne laser_LBB31_24
        and r8d, 2147483647
        lea rax, [r12 + 2*r12]
        shl rax, 4
        lea r9, [level]
        add r9, rax
        lea rax, [r8 + 2*r8]
        movzx eax, byte[r9 + rax]
        cmp al, 1
        sete r8b
        cmp al, 23
        sete al
        or al, r8b
        mov byte[rbp - 41], al
laser_LBB31_24:
        mov al, 1
        mov r9b, 1
        cmp r12d, 15
        jg laser_LBB31_28
        cmp edi, 15
        jg laser_LBB31_28
        or r15, r13
        and r15, rbx
        jne laser_LBB31_28
        and edi, 2147483647
        lea r9, [r12 + 2*r12]
        shl r9, 4
        lea r15, [level]
        add r15, r9
        lea rdi, [rdi + 2*rdi]
        movzx edi, byte[r15 + rdi]
        cmp dil, 1
        sete r15b
        cmp dil, 23
        sete r9b
        or r9b, r15b
laser_LBB31_28:
        cmp r12d, 15
        jg laser_LBB31_32
        cmp r14d, 15
        jg laser_LBB31_32
        or r13, r14
        and r13, rbx
        jne laser_LBB31_32
        and r14d, 2147483647
        lea rdi, [r12 + 2*r12]
        shl rdi, 4
        lea r8, [level]
        add r8, rdi
        lea rdi, [r14 + 2*r14]
        movzx edi, byte[r8 + rdi]
        cmp dil, 1
        sete bl
        cmp dil, 23
        sete al
        or al, bl
laser_LBB31_32:
        mov byte[rbp - 42], al
        mov r14d, r9d
        not r14b
        mov ebx, r10d
        not bl
        test dl, dl
        je laser_LBB31_33
laser_LBB31_55:
        not dl
        mov edi, esi
        not dil
        test r10b, r10b
        je laser_LBB31_56
laser_LBB31_76:
        test sil, sil
        je laser_LBB31_77
laser_LBB31_99:
        test r9b, r9b
        je laser_LBB31_100
laser_LBB31_122:
        add rsp, 2
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
laser_LBB31_33:
        mov r15d, ebx
        or r15b, r11b
        mov rdi, qword[renderWater]
        test r15b, 1
        je laser_LBB31_34
        lea r15, [img_pandus]
        xor r12d, r12d
        jmp laser_LBB31_40
        align 16, 0x90
laser_LBB31_43:
        inc r12
        add r15, 3
        cmp r12, 12
        je laser_LBB31_44
laser_LBB31_40:
        mov r13d, dword[rdi + 8]
        cmp r13d, 24
        jl laser_LBB31_43
        movsxd rax, dword[rdi + 12]
        cmp r12, rax
        jge laser_LBB31_43
        mov rax, qword[rdi]
        imul r13d, r12d
        movsxd r13, r13d
        lea r13, [r13 + 2*r13]
        movzx r8d, byte[r15 + 2]
        mov byte[rax + r13 + 71], r8b
        movzx r8d, word[r15]
        mov word[rax + r13 + 69], r8w
        jmp laser_LBB31_43
laser_LBB31_56:
        mov eax, edi
        or al, cl
        mov r10, qword[renderWater]
        xor r15d, r15d
        lea r12, [img_pandus]
        xor r13d, r13d
        test al, 1
        jne laser_LBB31_61
        jmp laser_LBB31_57
        align 16, 0x90
laser_LBB31_64:
        inc r13
        add r15, 3
        cmp r13, 12
        je laser_LBB31_65
laser_LBB31_61:
        movsxd rax, dword[r10 + 8]
        cmp r13, rax
        jge laser_LBB31_64
        cmp dword[r10 + 12], 0
        jle laser_LBB31_64
        mov rax, qword[r10]
        movzx r8d, byte[r15 + r12 + 2]
        mov byte[rax + r15 + 2], r8b
        movzx r8d, word[r15 + r12]
        mov word[rax + r15], r8w
        jmp laser_LBB31_64
        align 16, 0x90
laser_LBB31_60:
        inc r13
        add r15, 3
        cmp r13, 12
        je laser_LBB31_65
laser_LBB31_57:
        movsxd rax, dword[r10 + 8]
        cmp r13, rax
        jge laser_LBB31_60
        cmp dword[r10 + 12], 0
        jle laser_LBB31_60
        mov rax, qword[r10]
        movzx r8d, byte[r15 + r12 + 38]
        mov byte[rax + r15 + 2], r8b
        movzx r8d, word[r15 + r12 + 36]
        mov word[rax + r15], r8w
        jmp laser_LBB31_60
laser_LBB31_77:
        or r14b, byte[rbp - 41]
        mov rsi, qword[renderWater]
        mov r10d, 12
        test r14b, 1
        je laser_LBB31_78
        lea r11, [img_pandus+72]
        jmp laser_LBB31_81
        align 16, 0x90
laser_LBB31_80:
        inc r10
        add r11, 3
        cmp r10, 24
        je laser_LBB31_88
laser_LBB31_81:
        movsxd r14, dword[rsi + 8]
        test r14, r14
        jle laser_LBB31_80
        movsxd rax, dword[rsi + 12]
        cmp r10, rax
        jge laser_LBB31_80
        mov rax, qword[rsi]
        imul r14, r10
        lea r8, [r14 + 2*r14]
        movzx r14d, byte[r11 + 2]
        mov byte[rax + r8 + 2], r14b
        movzx r14d, word[r11]
        mov word[rax + r8], r14w
        jmp laser_LBB31_80
laser_LBB31_100:
        or dl, byte[rbp - 42]
        mov rcx, qword[renderWater]
        test dl, 1
        je laser_LBB31_101
        mov edx, 12
        lea rsi, [img_pandus]
        jmp laser_LBB31_107
        align 16, 0x90
laser_LBB31_110:
        inc rdx
        add rsi, 3
        cmp rdx, 24
        je laser_LBB31_111
laser_LBB31_107:
        movsxd r8, dword[rcx + 8]
        cmp rdx, r8
        jge laser_LBB31_110
        cmp dword[rcx + 12], 24
        jl laser_LBB31_110
        mov rax, qword[rcx]
        lea r9d, [r8 + 2*r8]
        lea r9d, [rdx + 8*r9]
        sub r9d, r8d
        lea r8, [r9 + 2*r9]
        movzx r9d, byte[rsi + 2]
        mov byte[rax + r8 + 2], r9b
        movzx r9d, word[rsi]
        mov word[rax + r8], r9w
        jmp laser_LBB31_110
laser_LBB31_65:
        or r11b, dl
        mov r10, qword[renderWater]
        test r11b, 1
        je laser_LBB31_66
        mov r11d, 12
        xor r15d, r15d
        lea r12, [img_pandus]
        jmp laser_LBB31_72
        align 16, 0x90
laser_LBB31_75:
        inc r11
        add r15, 3
        cmp r11, 24
        je laser_LBB31_76
laser_LBB31_72:
        movsxd rax, dword[r10 + 8]
        cmp r11, rax
        jge laser_LBB31_75
        cmp dword[r10 + 12], 0
        jle laser_LBB31_75
        mov rax, qword[r10]
        movzx r8d, byte[r15 + r12 + 74]
        mov byte[rax + r15 + 38], r8b
        movzx r8d, word[r15 + r12 + 72]
        mov word[rax + r15 + 36], r8w
        jmp laser_LBB31_75
laser_LBB31_34:
        lea r15, [img_pandus+36]
        xor r12d, r12d
        jmp laser_LBB31_35
        align 16, 0x90
laser_LBB31_38:
        inc r12
        add r15, 3
        cmp r12, 12
        je laser_LBB31_44
laser_LBB31_35:
        mov r13d, dword[rdi + 8]
        cmp r13d, 24
        jl laser_LBB31_38
        movsxd rax, dword[rdi + 12]
        cmp r12, rax
        jge laser_LBB31_38
        mov rax, qword[rdi]
        imul r13d, r12d
        movsxd r8, r13d
        lea r8, [r8 + 2*r8]
        movzx r13d, byte[r15 + 2]
        mov byte[rax + r8 + 71], r13b
        movzx r13d, word[r15]
        mov word[rax + r8 + 69], r13w
        jmp laser_LBB31_38
laser_LBB31_44:
        mov eax, r14d
        or al, byte[rbp - 42]
        mov rdi, qword[renderWater]
        mov r15d, 12
        test al, 1
        je laser_LBB31_45
        lea r12, [img_pandus+72]
        jmp laser_LBB31_51
        align 16, 0x90
laser_LBB31_54:
        inc r15
        add r12, 3
        cmp r15, 24
        je laser_LBB31_55
laser_LBB31_51:
        mov r13d, dword[rdi + 8]
        cmp r13d, 24
        jl laser_LBB31_54
        movsxd rax, dword[rdi + 12]
        cmp r15, rax
        jge laser_LBB31_54
        mov rax, qword[rdi]
        imul r13d, r15d
        movsxd r8, r13d
        lea r8, [r8 + 2*r8]
        movzx r13d, byte[r12 + 2]
        mov byte[rax + r8 + 71], r13b
        movzx r13d, word[r12]
        mov word[rax + r8 + 69], r13w
        jmp laser_LBB31_54
laser_LBB31_78:
        lea r11, [img_pandus+36]
        jmp laser_LBB31_85
        align 16, 0x90
laser_LBB31_84:
        inc r10
        add r11, 3
        cmp r10, 24
        je laser_LBB31_88
laser_LBB31_85:
        movsxd r14, dword[rsi + 8]
        test r14, r14
        jle laser_LBB31_84
        movsxd rax, dword[rsi + 12]
        cmp r10, rax
        jge laser_LBB31_84
        mov rax, qword[rsi]
        imul r14, r10
        lea r8, [r14 + 2*r14]
        movzx r14d, byte[r11 + 2]
        mov byte[rax + r8 + 2], r14b
        movzx r14d, word[r11]
        mov word[rax + r8], r14w
        jmp laser_LBB31_84
laser_LBB31_88:
        or bl, cl
        mov rcx, qword[renderWater]
        test bl, 1
        je laser_LBB31_89
        lea rsi, [img_pandus]
        xor r10d, r10d
        jmp laser_LBB31_92
        align 16, 0x90
laser_LBB31_91:
        inc r10
        add rsi, 3
        cmp r10, 12
        je laser_LBB31_99
laser_LBB31_92:
        movsxd r11, dword[rcx + 8]
        test r11, r11
        jle laser_LBB31_91
        movsxd rax, dword[rcx + 12]
        cmp r10, rax
        jge laser_LBB31_91
        mov rax, qword[rcx]
        imul r11, r10
        lea r8, [r11 + 2*r11]
        movzx r11d, byte[rsi + 2]
        mov byte[rax + r8 + 2], r11b
        movzx r11d, word[rsi]
        mov word[rax + r8], r11w
        jmp laser_LBB31_91
laser_LBB31_101:
        mov edx, 12
        lea rsi, [img_pandus+36]
        jmp laser_LBB31_102
        align 16, 0x90
laser_LBB31_105:
        inc rdx
        add rsi, 3
        cmp rdx, 24
        je laser_LBB31_111
laser_LBB31_102:
        movsxd r8, dword[rcx + 8]
        cmp rdx, r8
        jge laser_LBB31_105
        cmp dword[rcx + 12], 24
        jl laser_LBB31_105
        mov rax, qword[rcx]
        lea r9d, [r8 + 2*r8]
        lea r9d, [rdx + 8*r9]
        sub r9d, r8d
        lea r8, [r9 + 2*r9]
        movzx r9d, byte[rsi + 2]
        mov byte[rax + r8 + 2], r9b
        movzx r9d, word[rsi]
        mov word[rax + r8], r9w
        jmp laser_LBB31_105
laser_LBB31_111:
        or dil, byte[rbp - 41]
        mov rax, qword[renderWater]
        test dil, 1
        je laser_LBB31_112
        lea rcx, [img_pandus+72]
        xor edx, edx
        jmp laser_LBB31_118
        align 16, 0x90
laser_LBB31_121:
        inc rdx
        add rcx, 3
        cmp rdx, 12
        je laser_LBB31_122
laser_LBB31_118:
        movsxd rsi, dword[rax + 8]
        cmp rdx, rsi
        jge laser_LBB31_121
        cmp dword[rax + 12], 24
        jl laser_LBB31_121
        mov rdi, qword[rax]
        lea r8d, [rsi + 2*rsi]
        lea r8d, [rdx + 8*r8]
        sub r8d, esi
        lea rsi, [r8 + 2*r8]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB31_121
laser_LBB31_66:
        mov r11d, 12
        mov r15d, 36
        lea r12, [img_pandus]
        jmp laser_LBB31_67
        align 16, 0x90
laser_LBB31_70:
        inc r11
        add r15, 3
        cmp r11, 24
        je laser_LBB31_76
laser_LBB31_67:
        movsxd rax, dword[r10 + 8]
        cmp r11, rax
        jge laser_LBB31_70
        cmp dword[r10 + 12], 0
        jle laser_LBB31_70
        mov rax, qword[r10]
        movzx r8d, byte[r15 + r12 + 2]
        mov byte[rax + r15 + 2], r8b
        movzx r8d, word[r15 + r12]
        mov word[rax + r15], r8w
        jmp laser_LBB31_70
laser_LBB31_45:
        lea r12, [img_pandus+36]
        jmp laser_LBB31_46
        align 16, 0x90
laser_LBB31_49:
        inc r15
        add r12, 3
        cmp r15, 24
        je laser_LBB31_55
laser_LBB31_46:
        mov r13d, dword[rdi + 8]
        cmp r13d, 24
        jl laser_LBB31_49
        movsxd rax, dword[rdi + 12]
        cmp r15, rax
        jge laser_LBB31_49
        mov rax, qword[rdi]
        imul r13d, r15d
        movsxd r8, r13d
        lea r8, [r8 + 2*r8]
        movzx r13d, byte[r12 + 2]
        mov byte[rax + r8 + 71], r13b
        movzx r13d, word[r12]
        mov word[rax + r8 + 69], r13w
        jmp laser_LBB31_49
laser_LBB31_89:
        lea rsi, [img_pandus+36]
        xor r10d, r10d
        jmp laser_LBB31_96
        align 16, 0x90
laser_LBB31_95:
        inc r10
        add rsi, 3
        cmp r10, 12
        je laser_LBB31_99
laser_LBB31_96:
        movsxd r11, dword[rcx + 8]
        test r11, r11
        jle laser_LBB31_95
        movsxd rax, dword[rcx + 12]
        cmp r10, rax
        jge laser_LBB31_95
        mov rax, qword[rcx]
        imul r11, r10
        lea r8, [r11 + 2*r11]
        movzx r11d, byte[rsi + 2]
        mov byte[rax + r8 + 2], r11b
        movzx r11d, word[rsi]
        mov word[rax + r8], r11w
        jmp laser_LBB31_95
laser_LBB31_112:
        lea rcx, [img_pandus+36]
        xor edx, edx
        jmp laser_LBB31_113
        align 16, 0x90
laser_LBB31_116:
        inc rdx
        add rcx, 3
        cmp rdx, 12
        je laser_LBB31_122
laser_LBB31_113:
        movsxd rsi, dword[rax + 8]
        cmp rdx, rsi
        jge laser_LBB31_116
        cmp dword[rax + 12], 24
        jl laser_LBB31_116
        mov rdi, qword[rax]
        lea r8d, [rsi + 2*rsi]
        lea r8d, [rdx + 8*r8]
        sub r8d, esi
        lea rsi, [r8 + 2*r8]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB31_116
        align 4
laser_LCPI32_0:
        dd 0x43870000
laser_LCPI32_1:
        dd 0x43340000
laser_LCPI32_2:
        dd 0x42b40000
        align 16, 0x90
_Z6GetImg5Pointb:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rdx, rdi
        shr rdx, 32
        mov rax, -9223372034707292160
        test rdi, rax
        setne al
        cmp edi, 16
        setge cl
        cmp edx, 16
        setge r8b
        or r8b, cl
        or r8b, al
        lea rax, [img_wall]
        jne laser_LBB32_136
        mov r8d, edi
        and r8d, 2147483647
        test sil, sil
        je laser_LBB32_3
        lea rcx, [rdx + 2*rdx]
        shl rcx, 4
        lea rsi, [level]
        add rsi, rcx
        lea rcx, [r8 + 2*r8]
        movzx ecx, byte[rsi + rcx + 1]
        test cl, cl
        jne laser_LBB32_4
laser_LBB32_3:
        lea rcx, [rdx + 2*rdx]
        shl rcx, 4
        lea rsi, [level]
        add rsi, rcx
        lea rcx, [r8 + 2*r8]
        movzx ecx, byte[rsi + rcx]
laser_LBB32_4:
        movzx ecx, cl
        cmp ecx, 13
        jg laser_LBB32_11
        cmp ecx, 6
        jg laser_LBB32_23
        cmp ecx, 3
        jg laser_LBB32_33
        cmp ecx, 1
        je laser_LBB32_97
        cmp ecx, 2
        je laser_LBB32_61
        cmp ecx, 3
        jne laser_LBB32_138
        lea rax, [rdx + 2*rdx]
        shl rax, 4
        lea rcx, [level]
        add rcx, rax
        lea rax, [r8 + 2*r8]
        movzx eax, byte[rcx + rax + 2]
        imul rcx, rax, 1728
        lea rax, [img_brick]
        add rax, rcx
        jmp laser_LBB32_136
laser_LBB32_11:
        cmp ecx, 19
        jg laser_LBB32_28
        cmp ecx, 16
        jg laser_LBB32_37
        cmp ecx, 14
        je laser_LBB32_104
        cmp ecx, 15
        je laser_LBB32_62
        cmp ecx, 16
        jne laser_LBB32_138
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_18
        align 16, 0x90
laser_LBB32_17:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_131
laser_LBB32_18:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_20
        align 16, 0x90
laser_LBB32_19:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_17
laser_LBB32_20:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_19
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_19
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_19
laser_LBB32_23:
        cmp ecx, 10
        jg laser_LBB32_47
        cmp ecx, 7
        je laser_LBB32_111
        cmp ecx, 8
        je laser_LBB32_69
        cmp ecx, 9
        jne laser_LBB32_138
        lea rax, [img_mirror+5184]
        jmp laser_LBB32_136
laser_LBB32_28:
        cmp ecx, 22
        jg laser_LBB32_57
        cmp ecx, 20
        je laser_LBB32_112
        cmp ecx, 21
        je laser_LBB32_70
        cmp ecx, 22
        jne laser_LBB32_138
        lea rax, [img_wall_v]
        jmp laser_LBB32_136
laser_LBB32_33:
        cmp ecx, 4
        je laser_LBB32_136
        cmp ecx, 5
        je laser_LBB32_71
        cmp ecx, 6
        jne laser_LBB32_138
        lea rax, [img_mirror]
        jmp laser_LBB32_136
laser_LBB32_37:
        cmp ecx, 17
        je laser_LBB32_113
        cmp ecx, 18
        je laser_LBB32_78
        cmp ecx, 19
        jne laser_LBB32_138
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_42
        align 16, 0x90
laser_LBB32_41:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_132
laser_LBB32_42:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_44
        align 16, 0x90
laser_LBB32_43:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_41
laser_LBB32_44:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_43
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_43
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_43
laser_LBB32_47:
        cmp ecx, 11
        je laser_LBB32_120
        cmp ecx, 12
        je laser_LBB32_85
        cmp ecx, 13
        jne laser_LBB32_138
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_52
        align 16, 0x90
laser_LBB32_51:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_137
laser_LBB32_52:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_54
        align 16, 0x90
laser_LBB32_53:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_51
laser_LBB32_54:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_53
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_53
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_53
laser_LBB32_57:
        cmp ecx, 23
        je laser_LBB32_121
        cmp ecx, 24
        je laser_LBB32_92
        cmp ecx, 25
        jne laser_LBB32_138
        lea rax, [img_crater]
        jmp laser_LBB32_136
laser_LBB32_61:
        lea rax, [img_ground]
        jmp laser_LBB32_136
laser_LBB32_62:
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_64
        align 16, 0x90
laser_LBB32_63:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_93
laser_LBB32_64:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_66
        align 16, 0x90
laser_LBB32_65:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_63
laser_LBB32_66:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_65
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_65
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_65
laser_LBB32_69:
        lea rax, [img_mirror+3456]
        jmp laser_LBB32_136
laser_LBB32_70:
        lea rax, [img_wall_h]
        jmp laser_LBB32_136
laser_LBB32_71:
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_73
        align 16, 0x90
laser_LBB32_72:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_94
laser_LBB32_73:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_75
        align 16, 0x90
laser_LBB32_74:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_72
laser_LBB32_75:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_74
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_74
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_74
laser_LBB32_78:
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_80
        align 16, 0x90
laser_LBB32_79:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_95
laser_LBB32_80:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_82
        align 16, 0x90
laser_LBB32_81:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_79
laser_LBB32_82:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_81
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_81
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_81
laser_LBB32_85:
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_87
        align 16, 0x90
laser_LBB32_86:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_96
laser_LBB32_87:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_89
        align 16, 0x90
laser_LBB32_88:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_86
laser_LBB32_89:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_88
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_88
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_88
laser_LBB32_92:
        lea rax, [img_brick1]
        jmp laser_LBB32_136
laser_LBB32_93:
        mov rdi, qword[objGun]
        movss xmm0, dword[laser_LCPI32_0]
        jmp laser_LBB32_134
laser_LBB32_94:
        mov rdi, qword[objBox]
        jmp laser_LBB32_133
laser_LBB32_95:
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 2
        jmp laser_LBB32_133
laser_LBB32_96:
        mov rdi, qword[objGun]
        jmp laser_LBB32_133
laser_LBB32_97:
        xor eax, eax
        lea rcx, [img_water]
        mov rdx, qword[renderWater]
        jmp laser_LBB32_99
        align 16, 0x90
laser_LBB32_98:
        inc eax
        add rcx, 72
        cmp eax, 24
        je laser_LBB32_128
laser_LBB32_99:
        mov rsi, rcx
        xor r8d, r8d
        jmp laser_LBB32_101
        align 16, 0x90
laser_LBB32_100:
        inc r8
        add rsi, 3
        cmp r8, 24
        je laser_LBB32_98
laser_LBB32_101:
        movsxd r9, dword[rdx + 8]
        cmp r8, r9
        jge laser_LBB32_100
        cmp eax, dword[rdx + 12]
        jge laser_LBB32_100
        mov r10, qword[rdx]
        imul r9d, eax
        add r9d, r8d
        lea r9, [r9 + 2*r9]
        movzx r11d, byte[rsi + 2]
        mov byte[r10 + r9 + 2], r11b
        movzx r11d, word[rsi]
        mov word[r10 + r9], r11w
        jmp laser_LBB32_100
laser_LBB32_104:
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_106
        align 16, 0x90
laser_LBB32_105:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_129
laser_LBB32_106:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_108
        align 16, 0x90
laser_LBB32_107:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_105
laser_LBB32_108:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_107
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_107
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_107
laser_LBB32_111:
        lea rax, [img_mirror+1728]
        jmp laser_LBB32_136
laser_LBB32_112:
        lea rax, [img_wall_x]
        jmp laser_LBB32_136
laser_LBB32_113:
        mov rbx, qword[renderBox]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB32_115
        align 16, 0x90
laser_LBB32_114:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB32_130
laser_LBB32_115:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB32_117
        align 16, 0x90
laser_LBB32_116:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB32_114
laser_LBB32_117:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB32_116
        cmp r14d, dword[rbx + 12]
        jge laser_LBB32_116
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB32_116
laser_LBB32_120:
        lea rax, [img_finish]
        jmp laser_LBB32_136
laser_LBB32_121:
        xor eax, eax
        lea rcx, [img_waterbox]
        mov rdx, qword[renderWater]
        jmp laser_LBB32_123
        align 16, 0x90
laser_LBB32_122:
        inc eax
        add rcx, 72
        cmp eax, 24
        je laser_LBB32_128
laser_LBB32_123:
        mov rsi, rcx
        xor r8d, r8d
        jmp laser_LBB32_125
        align 16, 0x90
laser_LBB32_124:
        inc r8
        add rsi, 3
        cmp r8, 24
        je laser_LBB32_122
laser_LBB32_125:
        movsxd r9, dword[rdx + 8]
        cmp r8, r9
        jge laser_LBB32_124
        cmp eax, dword[rdx + 12]
        jge laser_LBB32_124
        mov r10, qword[rdx]
        imul r9d, eax
        add r9d, r8d
        lea r9, [r9 + 2*r9]
        movzx r11d, byte[rsi + 2]
        mov byte[r10 + r9 + 2], r11b
        movzx r11d, word[rsi]
        mov word[r10 + r9], r11w
        jmp laser_LBB32_124
laser_LBB32_128:
        call _Z12RenderPandus5Point
        mov rax, qword[renderWater]
        jmp laser_LBB32_135
laser_LBB32_129:
        mov rdi, qword[objGun]
        movss xmm0, dword[laser_LCPI32_1]
        jmp laser_LBB32_134
laser_LBB32_130:
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 1
        jmp laser_LBB32_133
laser_LBB32_131:
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 0
        jmp laser_LBB32_133
laser_LBB32_132:
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 3
laser_LBB32_133:
        xorps xmm0, xmm0
laser_LBB32_134:
        xor esi, esi
        call _ZN9CKosImage4DrawE5Pointf
        mov rax, qword[renderBox]
laser_LBB32_135:
        mov rax, qword[rax]
laser_LBB32_136:
        pop rbx
        pop r14
        pop rbp
        ret
laser_LBB32_137:
        mov rdi, qword[objGun]
        movss xmm0, dword[laser_LCPI32_2]
        jmp laser_LBB32_134
laser_LBB32_138:
        xor eax, eax
        jmp laser_LBB32_136
        align 16, 0x90
_Z9CollField5Point:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        shr rax, 32
        mov rcx, -9223372034707292160
        test rdi, rcx
        setne cl
        cmp edi, 16
        setge dl
        cmp eax, 16
        setge sil
        or sil, dl
        or sil, cl
        je laser_LBB33_2
laser_LBB33_1:
        xor eax, eax
        pop rbp
        ret
laser_LBB33_2:
        and edi, 2147483647
        lea rcx, [rax + 2*rax]
        shl rcx, 4
        lea rax, [level]
        add rax, rcx
        lea rdx, [rdi + 2*rdi]
        movzx ecx, byte[rax + rdx + 1]
        test cl, cl
        jne laser_LBB33_4
        movzx ecx, byte[rax + rdx]
laser_LBB33_4:
        cmp cl, 25
        ja laser_LBB33_1
        movzx edx, cl
        mov al, 1
        mov esi, 58722311
        bt esi, edx
        jae laser_LBB33_7
laser_LBB33_6:
        pop rbp
        ret
laser_LBB33_7:
        mov eax, 61440
        bt eax, edx
        mov eax, ecx
        jb laser_LBB33_6
        jmp laser_LBB33_1
        align 16, 0x90
_Z9ExistGun15PointS_i:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov rax, rdi
        mov rcx, rsi
        shr rcx, 32
        mov r8, rdi
        shr r8, 32
        lea r10d, [rdi + rsi]
        lea r11d, [r8 + rcx]
        mov rdi, r11
        shl rdi, 32
        or rdi, r10
        xor r14d, r14d
        cmp r11d, 15
        jg laser_LBB34_22
        cmp r10d, 15
        jg laser_LBB34_22
        mov rdx, -9223372034707292160
        mov r9, rdi
        and r9, rdx
        jne laser_LBB34_22
        lea r8d, [r8 + 2*rcx]
        lea eax, [rax + 2*rsi]
        lea r9, [level]
        align 16, 0x90
laser_LBB34_4:
        and r10d, 2147483647
        lea r11, [r11 + 2*r11]
        shl r11, 4
        add r11, r9
        lea r15, [r10 + 2*r10]
        movzx r10d, byte[r11 + r15 + 1]
        test r10b, r10b
        jne laser_LBB34_6
        movzx r10d, byte[r11 + r15]
laser_LBB34_6:
        movzx r10d, r10b
        cmp r10d, 11
        jg laser_LBB34_12
        cmp r10d, 3
        jb laser_LBB34_9
        cmp r10d, 11
        je laser_LBB34_9
        jmp laser_LBB34_22
        align 16, 0x90
laser_LBB34_12:
        cmp r10d, 14
        jle laser_LBB34_13
        lea r11d, [r10 - 23]
        cmp r11d, 3
        jae laser_LBB34_18
laser_LBB34_9:
        mov r11d, r8d
        mov rdi, r11
        shl rdi, 32
        mov r10d, eax
        or rdi, r10
        cmp r8d, 15
        jg laser_LBB34_22
        cmp eax, 15
        jg laser_LBB34_22
        mov r15, rdi
        and r15, rdx
        add r8d, ecx
        add eax, esi
        test r15, r15
        je laser_LBB34_4
        jmp laser_LBB34_22
laser_LBB34_13:
        cmp r10d, 12
        je laser_LBB34_20
        cmp r10d, 13
        je laser_LBB34_21
        cmp r10d, 14
        jne laser_LBB34_22
        mov r14d, 14
        jmp laser_LBB34_22
laser_LBB34_20:
        mov r14d, 12
        jmp laser_LBB34_22
laser_LBB34_21:
        mov r14d, 13
        jmp laser_LBB34_22
laser_LBB34_18:
        cmp r10d, 15
        jne laser_LBB34_22
        mov r14d, r10d
laser_LBB34_22:
        cmp ebx, r14d
        jne laser_LBB34_24
        mov eax, esi
        neg eax
        mov rcx, -4294967296
        and rcx, rsi
        sub rax, rcx
        mov rsi, rax
        mov edx, 52479
        call _Z5Laser5PointS_3RGB
laser_LBB34_24:
        cmp ebx, r14d
        sete al
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z5Laser5PointS_3RGB:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 48], edx
        mov r13, rsi
        mov rcx, -4294967296
        mov rsi, -9223372034707292160
        lea rdx, [rdi + r13]
        mov rbx, r13
        and rbx, rcx
        add rbx, rdi
        mov rax, rbx
        and rax, rcx
        mov edi, edx
        or rdi, rax
        mov rax, rbx
        shr rax, 32
        test rdi, rsi
        setne cl
        mov qword[rbp - 56], rdx
        cmp edx, 16
        setge dl
        cmp eax, 16
        setge sil
        or sil, dl
        or sil, cl
        cmp sil, 1
        jne laser_LBB35_7
laser_LBB35_1:
        mov ebx, 21
        jmp laser_LBB35_2
        align 16, 0x90
laser_LBB35_6:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_2:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_4
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_4:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_6
        call message
        jmp laser_LBB35_6
laser_LBB35_7:
        shr rbx, 32
        mov r15, r13
        shr r15, 32
        lea r12, [level]
        mov r14, qword[rbp - 56]
        align 16, 0x90
laser_LBB35_8:
        mov ecx, edi
        and ecx, 2147483647
        lea r8, [rax + 2*rax]
        shl r8, 4
        add r8, r12
        lea r9, [rcx + 2*rcx]
        movzx ecx, byte[r8 + r9 + 1]
        test cl, cl
        jne laser_LBB35_10
        movzx ecx, byte[r8 + r9]
laser_LBB35_10:
        movzx edx, cl
        cmp edx, 16
        jle laser_LBB35_11
        cmp edx, 20
        jle laser_LBB35_110
        lea eax, [rdx - 23]
        cmp eax, 3
        jb laser_LBB35_174
        cmp edx, 21
        je laser_LBB35_167
        cmp edx, 22
        jne laser_LBB35_1
        test r15d, r15d
        jne laser_LBB35_122
        jmp laser_LBB35_129
        align 16, 0x90
laser_LBB35_11:
        cmp edx, 7
        jle laser_LBB35_12
        cmp edx, 10
        jle laser_LBB35_55
        cmp edx, 13
        jg laser_LBB35_73
        cmp edx, 11
        je laser_LBB35_174
        jmp laser_LBB35_69
        align 16, 0x90
laser_LBB35_12:
        cmp edx, 4
        jg laser_LBB35_30
        lea ecx, [rdx - 1]
        cmp ecx, 2
        jae laser_LBB35_14
laser_LBB35_174:
        cmp dword[player+8], r14d
        jne laser_LBB35_233
        cmp dword[player+12], ebx
        je laser_LBB35_176
laser_LBB35_233:
        mov esi, 3
        cmp byte[r8 + r9 + 2], 1
        je laser_LBB35_119
        cmp r13d, 1
        mov esi, 0
        adc esi, 1
        jmp laser_LBB35_119
        align 16, 0x90
laser_LBB35_110:
        cmp edx, 18
        jg laser_LBB35_120
        cmp edx, 17
        je laser_LBB35_248
        cmp edx, 18
        jne laser_LBB35_1
        cmp r13d, 1
        jne laser_LBB35_115
        mov rax, -4294967296
        test r15d, r15d
        je laser_LBB35_117
laser_LBB35_115:
        test r13d, r13d
        jne laser_LBB35_261
        mov eax, 4294967295
        cmp r15d, 1
        je laser_LBB35_117
        jmp laser_LBB35_261
laser_LBB35_30:
        cmp edx, 6
        je laser_LBB35_280
        cmp edx, 7
        jne laser_LBB35_32
        test r13d, r13d
        jne laser_LBB35_294
        mov eax, 4294967295
        cmp r15d, -1
        je laser_LBB35_253
laser_LBB35_294:
        cmp r13d, 1
        jne laser_LBB35_296
        test r15d, r15d
        je laser_LBB35_252
        jmp laser_LBB35_296
laser_LBB35_55:
        cmp edx, 8
        je laser_LBB35_302
        cmp edx, 9
        jne laser_LBB35_1
        cmp r13d, -1
        jne laser_LBB35_59
        mov rax, -4294967296
        test r15d, r15d
        je laser_LBB35_272
laser_LBB35_59:
        test r13d, r13d
        jne laser_LBB35_61
        mov eax, 1
        cmp r15d, 1
        je laser_LBB35_272
        jmp laser_LBB35_61
laser_LBB35_120:
        cmp edx, 19
        je laser_LBB35_268
        cmp edx, 20
        je laser_LBB35_122
        jmp laser_LBB35_1
laser_LBB35_73:
        cmp edx, 16
        jne laser_LBB35_74
        cmp r13d, -1
        jne laser_LBB35_238
        test r15d, r15d
        jne laser_LBB35_238
        mov eax, 4294967295
        inc rax
        jmp laser_LBB35_240
laser_LBB35_167:
        test r13d, r13d
        jne laser_LBB35_122
        jmp laser_LBB35_168
laser_LBB35_302:
        cmp r13d, 1
        jne laser_LBB35_304
        mov rax, -4294967296
        test r15d, r15d
        je laser_LBB35_117
laser_LBB35_304:
        test r13d, r13d
        jne laser_LBB35_306
        mov eax, 4294967295
        cmp r15d, 1
        jne laser_LBB35_306
laser_LBB35_117:
        mov r15, rax
        shr r15, 32
        mov esi, 180
        jmp laser_LBB35_118
laser_LBB35_248:
        test r13d, r13d
        jne laser_LBB35_250
        mov eax, 4294967295
        cmp r15d, -1
        je laser_LBB35_253
laser_LBB35_250:
        cmp r13d, 1
        jne laser_LBB35_254
        test r15d, r15d
        jne laser_LBB35_254
laser_LBB35_252:
        mov eax, 4294967295
        inc rax
laser_LBB35_253:
        mov r15, rax
        shr r15, 32
        mov esi, 90
        jmp laser_LBB35_118
laser_LBB35_268:
        cmp r13d, -1
        jne laser_LBB35_270
        mov rax, -4294967296
        test r15d, r15d
        je laser_LBB35_272
laser_LBB35_270:
        test r13d, r13d
        jne laser_LBB35_273
        mov eax, 1
        cmp r15d, 1
        jne laser_LBB35_273
laser_LBB35_272:
        mov r15, rax
        shr r15, 32
        mov esi, 270
        jmp laser_LBB35_118
laser_LBB35_280:
        cmp r13d, -1
        jne laser_LBB35_284
        test r15d, r15d
        jne laser_LBB35_284
        mov eax, 4294967295
        lea r13, [rax + 1]
        jmp laser_LBB35_283
laser_LBB35_238:
        test r13d, r13d
        jne laser_LBB35_241
        mov eax, 1
        cmp r15d, -1
        jne laser_LBB35_241
laser_LBB35_240:
        mov r15, rax
        shr r15, 32
        xor esi, esi
        align 16, 0x90
laser_LBB35_118:
        mov r13d, eax
laser_LBB35_119:
        mov edx, dword[rbp - 48]
        call _Z9DrawLaser5Pointi3RGB
laser_LBB35_122:
        add r14d, r13d
        lea eax, [r15 + rbx]
        mov rcx, rax
        shl rcx, 32
        lea rdi, [r14 + rcx]
        mov rcx, -9223372034707292160
        test rdi, rcx
        jne laser_LBB35_1
        cmp r14d, 15
        jg laser_LBB35_1
        mov qword[rbp - 56], r14
        mov r14, rdi
        mov rbx, rax
        cmp eax, 15
        jle laser_LBB35_8
        jmp laser_LBB35_1
laser_LBB35_284:
        test r13d, r13d
        jne laser_LBB35_286
        mov r13d, 1
        cmp r15d, -1
        jne laser_LBB35_286
laser_LBB35_283:
        mov r15, r13
        shr r15, 32
        xor esi, esi
        jmp laser_LBB35_119
laser_LBB35_176:
        mov qword[rbp - 72], rbx
        mov qword[rbp - 80], rdi
        mov ebx, 21
        jmp laser_LBB35_177
        align 16, 0x90
laser_LBB35_181:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_182
laser_LBB35_177:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_179
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_179:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_181
        call message
        jmp laser_LBB35_181
laser_LBB35_182:
        xor ebx, ebx
        xor eax, eax
        jmp laser_LBB35_183
        align 16, 0x90
laser_LBB35_193:
        mov rax, qword[rbp - 64]
        inc rax
        mov rbx, qword[rbp - 48]
        add rbx, 36864
        cmp rax, 16
        je laser_LBB35_194
laser_LBB35_183:
        mov r12, rax
        shl r12, 32
        mov qword[rbp - 64], rax
        lea r13, [rax + 2*rax]
        shl r13, 4
        lea rax, [level]
        add r13, rax
        mov qword[rbp - 48], rbx
        xor r14d, r14d
        jmp laser_LBB35_184
        align 16, 0x90
laser_LBB35_191:
        lea rax, [r15 + r13]
        add rax, 2
        mov byte[rax], 0
laser_LBB35_192:
        inc r14
        add rbx, 96
        cmp r14, 16
        je laser_LBB35_193
laser_LBB35_184:
        lea r15, [r14 + 2*r14]
        cmp byte[r13 + r15 + 2], 1
        jne laser_LBB35_192
        mov rdi, r12
        or rdi, r14
        mov esi, 1
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB35_191
        mov rcx, rbx
        xor edx, edx
        align 16, 0x90
laser_LBB35_187:
        mov rsi, qword[frame]
        add rsi, rcx
        mov edi, 1
        align 16, 0x90
laser_LBB35_188:
        movzx r8d, byte[rax + 2]
        movzx r9d, word[rax]
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi - 4], r8d
        movzx r8d, byte[rax + 5]
        movzx r9d, word[rax + 3]
        add rax, 6
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi], r8d
        add rdi, 2
        cmp rdi, 25
        jne laser_LBB35_188
        inc rdx
        add rcx, 1536
        cmp rdx, 24
        jne laser_LBB35_187
        mov byte[_ZL5dirty], 1
        jmp laser_LBB35_191
laser_LBB35_194:
        mov rax, qword[rbp - 72]
        shl rax, 35
        lea rcx, [rax + 2*rax]
        mov rax, qword[rbp - 56]
        shl eax, 3
        lea eax, [rax + 2*rax]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 80]
        shl rax, 35
        lea rdx, [rax + 2*rax]
        sar rcx, 32
        sar rdx, 30
        mov qword[rbp - 56], rcx
        lea rax, [rcx + 2*rcx]
        shl rax, 9
        mov qword[rbp - 64], rdx
        add rax, rdx
        add rax, 4
        mov qword[rbp - 72], rax
        xor r13d, r13d
        jmp laser_LBB35_195
        align 16, 0x90
laser_LBB35_232:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 2
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        inc r13d
        cmp r13d, 14
        je laser_LBB35_207
laser_LBB35_195:
        mov r12, qword[renderBox]
        mov rdi, qword[rbp - 80]
        xor esi, esi
        call _Z6GetImg5Pointb
        xor ecx, ecx
        jmp laser_LBB35_196
        align 16, 0x90
laser_LBB35_201:
        inc ecx
        add rax, 72
        cmp ecx, 24
        je laser_LBB35_202
laser_LBB35_196:
        mov rdx, rax
        xor esi, esi
        jmp laser_LBB35_197
        align 16, 0x90
laser_LBB35_200:
        inc rsi
        add rdx, 3
        cmp rsi, 24
        je laser_LBB35_201
laser_LBB35_197:
        movsxd rdi, dword[r12 + 8]
        cmp rsi, rdi
        jge laser_LBB35_200
        cmp ecx, dword[r12 + 12]
        jge laser_LBB35_200
        mov r8, qword[r12]
        imul edi, ecx
        add edi, esi
        lea rdi, [rdi + 2*rdi]
        movzx r9d, byte[rdx + 2]
        mov byte[r8 + rdi + 2], r9b
        movzx r9d, word[rdx]
        mov word[r8 + rdi], r9w
        jmp laser_LBB35_200
        align 16, 0x90
laser_LBB35_202:
        mov rdi, qword[objExplosion]
        mov dword[rdi + 8], r13d
        xorps xmm0, xmm0
        xor esi, esi
        call _ZN9CKosImage4DrawE5Pointf
        mov rcx, qword[renderBox]
        mov r8, qword[rcx]
        test r8, r8
        je laser_LBB35_228
        mov eax, dword[rcx + 12]
        test eax, eax
        jle laser_LBB35_219
        mov ecx, dword[rcx + 8]
        mov edx, ecx
        and edx, 2147483646
        mov rsi, qword[rbp - 72]
        xor edi, edi
        jmp laser_LBB35_205
        align 16, 0x90
laser_LBB35_206:
        mov rbx, r8
laser_LBB35_218:
        inc rdi
        add rsi, 1536
        mov r8, rbx
        cmp rdi, rax
        je laser_LBB35_219
laser_LBB35_205:
        test ecx, ecx
        jle laser_LBB35_206
        mov r9, qword[rbp - 56]
        lea r11, [rdi + r9]
        mov r9, qword[frame]
        cmp ecx, 1
        jne laser_LBB35_220
        xor r10d, r10d
laser_LBB35_214:
        mov rbx, r8
        test cl, 1
        je laser_LBB35_218
        lea rbx, [r8 + 3]
        cmp r11, 383
        ja laser_LBB35_218
        mov r14, qword[rbp - 48]
        lea r12d, [r14 + r10]
        cmp r12d, 383
        ja laser_LBB35_218
        lea r11, [r11 + 2*r11]
        shl r11, 9
        add r11, qword[rbp - 64]
        add r9, r11
        movzx r11d, byte[r8 + 2]
        movzx r8d, word[r8]
        shl r11d, 16
        or r11d, r8d
        mov dword[r9 + 4*r10], r11d
        jmp laser_LBB35_218
        align 16, 0x90
laser_LBB35_220:
        lea r12, [r9 + rsi]
        mov rbx, qword[rbp - 48]
        xor r10d, r10d
        jmp laser_LBB35_221
        align 16, 0x90
laser_LBB35_227:
        add r8, 6
        add r10, 2
        add ebx, 2
        cmp rdx, r10
        je laser_LBB35_214
laser_LBB35_221:
        cmp r11, 383
        ja laser_LBB35_224
        cmp ebx, 383
        ja laser_LBB35_224
        movzx r15d, byte[r8 + 2]
        movzx r14d, word[r8]
        shl r15d, 16
        or r15d, r14d
        mov dword[r12 + 4*r10 - 4], r15d
laser_LBB35_224:
        cmp r11, 383
        ja laser_LBB35_227
        lea r14d, [rbx + 1]
        cmp r14d, 383
        ja laser_LBB35_227
        movzx r14d, byte[r8 + 5]
        movzx r15d, word[r8 + 3]
        shl r14d, 16
        or r14d, r15d
        mov dword[r12 + 4*r10], r14d
        jmp laser_LBB35_227
        align 16, 0x90
laser_LBB35_219:
        mov byte[_ZL5dirty], 1
        jmp laser_LBB35_229
        align 16, 0x90
laser_LBB35_228:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_230
laser_LBB35_229:
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_230:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_232
        call message
        jmp laser_LBB35_232
laser_LBB35_207:
        movsxd rax, dword[player+12]
        movsxd rcx, dword[player+8]
        lea rax, [rax + 2*rax]
        shl rax, 4
        lea rdx, [level]
        add rdx, rax
        lea rax, [rcx + 2*rcx]
        mov byte[rdx + rax], 25
        mov dword[gameStatus], 2
        mov dword[gameMode], 4
        call _Z11draw_windowv
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_209
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_209:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_211
        call message
laser_LBB35_211:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 40
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
laser_LBB35_69:
        cmp edx, 12
        je laser_LBB35_135
        cmp edx, 13
        jne laser_LBB35_1
        test r13d, r13d
        jne laser_LBB35_33
        cmp r15d, -1
        je laser_LBB35_78
        jmp laser_LBB35_33
laser_LBB35_74:
        cmp edx, 14
        je laser_LBB35_137
        cmp edx, 15
        jne laser_LBB35_1
        test r13d, r13d
        jne laser_LBB35_33
        cmp r15d, 1
        je laser_LBB35_78
        jmp laser_LBB35_33
laser_LBB35_32:
        cmp edx, 5
        je laser_LBB35_33
        jmp laser_LBB35_1
laser_LBB35_14:
        cmp edx, 3
        jne laser_LBB35_1
        lea rcx, [r8 + r9]
        add rcx, 2
        mov qword[rbp - 48], rcx
        add r8, r9
        mov rcx, qword[rbp - 56]
        shl ecx, 3
        lea ebx, [rcx + 2*rcx]
        shl rax, 35
        lea r13, [rax + 2*rax]
        sar r13, 32
        lea rax, [2*r13]
        add rax, r13
        shl rax, 9
        lea rax, [rax + 4*rbx]
        add rax, 4
        mov qword[rbp - 56], rax
        xor r14d, r14d
        xor r15d, r15d
        jmp laser_LBB35_16
        align 16, 0x90
laser_LBB35_166:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 5
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        inc r15d
        cmp r15d, 6
        mov rdi, r14
        mov r8, r12
        mov r14, qword[rbp - 64]
        je laser_LBB35_40
laser_LBB35_16:
        mov rcx, qword[rbp - 48]
        movzx eax, byte[rcx]
        inc al
        mov byte[rcx], al
        cmp al, 11
        jne laser_LBB35_18
        mov byte[r8], 24
        mov rax, qword[rbp - 48]
        mov byte[rax], 0
        mov r14b, 1
laser_LBB35_18:
        mov qword[rbp - 64], r14
        mov r12, r8
        mov r14, rdi
        xor esi, esi
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB35_162
        mov rcx, qword[rbp - 56]
        xor edx, edx
        jmp laser_LBB35_20
        align 16, 0x90
laser_LBB35_28:
        inc rdx
        add rcx, 1536
        cmp rdx, 24
        je laser_LBB35_29
laser_LBB35_20:
        lea rsi, [rdx + r13]
        mov rdi, qword[frame]
        add rdi, rcx
        xor r8d, r8d
        jmp laser_LBB35_21
        align 16, 0x90
laser_LBB35_27:
        add rax, 6
        add r8, 2
        cmp r8, 24
        je laser_LBB35_28
laser_LBB35_21:
        cmp rsi, 383
        ja laser_LBB35_24
        lea r9d, [rbx + r8]
        cmp r9d, 383
        ja laser_LBB35_24
        movzx r9d, byte[rax + 2]
        movzx r10d, word[rax]
        shl r9d, 16
        or r9d, r10d
        mov dword[rdi + 4*r8 - 4], r9d
laser_LBB35_24:
        cmp rsi, 383
        ja laser_LBB35_27
        lea r9d, [rbx + r8]
        inc r9d
        cmp r9d, 383
        ja laser_LBB35_27
        movzx r9d, byte[rax + 5]
        movzx r10d, word[rax + 3]
        shl r9d, 16
        or r9d, r10d
        mov dword[rdi + 4*r8], r9d
        jmp laser_LBB35_27
        align 16, 0x90
laser_LBB35_29:
        mov byte[_ZL5dirty], 1
        jmp laser_LBB35_163
laser_LBB35_162:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_164
laser_LBB35_163:
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_164:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_166
        call message
        jmp laser_LBB35_166
laser_LBB35_135:
        cmp r13d, -1
        je laser_LBB35_136
        jmp laser_LBB35_33
laser_LBB35_137:
        cmp r13d, 1
        jne laser_LBB35_33
laser_LBB35_136:
        test r15d, r15d
        jne laser_LBB35_33
laser_LBB35_78:
        mov qword[rbp - 72], rbx
        mov r14, rdi
        mov qword[rbp - 104], r8
        mov qword[rbp - 96], r9
        lea rax, [r8 + r9]
        inc rax
        mov qword[rbp - 88], rax
        mov ebx, 21
        jmp laser_LBB35_79
        align 16, 0x90
laser_LBB35_83:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_84
laser_LBB35_79:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_81
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_81:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_83
        call message
        jmp laser_LBB35_83
laser_LBB35_33:
        shl r15, 32
        mov esi, r13d
        or rsi, r15
        mov ecx, dword[rbp - 48]
        call _Z16LaserMoveElement5PointS_i3RGB
        mov r14b, 1
        test al, al
        je laser_LBB35_34
laser_LBB35_40:
        mov qword[rbp - 64], r14
        xor ebx, ebx
        xor eax, eax
        jmp laser_LBB35_41
        align 16, 0x90
laser_LBB35_51:
        mov rax, qword[rbp - 48]
        inc rax
        mov rbx, qword[rbp - 56]
        add rbx, 36864
        cmp rax, 16
        je laser_LBB35_52
laser_LBB35_41:
        mov r13, rax
        shl r13, 32
        mov qword[rbp - 48], rax
        lea r15, [rax + 2*rax]
        shl r15, 4
        lea rax, [level]
        add r15, rax
        mov qword[rbp - 56], rbx
        xor r14d, r14d
        jmp laser_LBB35_42
        align 16, 0x90
laser_LBB35_49:
        lea rax, [r15 + r12]
        add rax, 2
        mov byte[rax], 0
laser_LBB35_50:
        inc r14
        add rbx, 96
        cmp r14, 16
        je laser_LBB35_51
laser_LBB35_42:
        lea r12, [r14 + 2*r14]
        cmp byte[r15 + r12 + 2], 1
        jne laser_LBB35_50
        mov rdi, r13
        or rdi, r14
        mov esi, 1
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB35_49
        mov rcx, rbx
        xor edx, edx
        align 16, 0x90
laser_LBB35_45:
        mov rsi, qword[frame]
        add rsi, rcx
        mov edi, 1
        align 16, 0x90
laser_LBB35_46:
        movzx r8d, byte[rax + 2]
        movzx r9d, word[rax]
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi - 4], r8d
        movzx r8d, byte[rax + 5]
        movzx r9d, word[rax + 3]
        add rax, 6
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi], r8d
        add rdi, 2
        cmp rdi, 25
        jne laser_LBB35_46
        inc rdx
        add rcx, 1536
        cmp rdx, 24
        jne laser_LBB35_45
        mov byte[_ZL5dirty], 1
        jmp laser_LBB35_49
laser_LBB35_52:
        test byte[rbp - 64], 1
        je laser_LBB35_312
        mov rdi, qword[player+8]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z8ExistGun5Point
laser_LBB35_312:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
laser_LBB35_84:
        mov qword[rbp - 80], r14
        xor ebx, ebx
        xor eax, eax
        jmp laser_LBB35_85
        align 16, 0x90
laser_LBB35_95:
        mov rax, qword[rbp - 64]
        inc rax
        mov rbx, qword[rbp - 48]
        add rbx, 36864
        cmp rax, 16
        lea r12, [level]
        je laser_LBB35_96
laser_LBB35_85:
        mov r13, rax
        shl r13, 32
        mov qword[rbp - 64], rax
        lea r14, [rax + 2*rax]
        shl r14, 4
        add r14, r12
        mov qword[rbp - 48], rbx
        xor r15d, r15d
        jmp laser_LBB35_86
        align 16, 0x90
laser_LBB35_93:
        lea rax, [r14 + r12]
        add rax, 2
        mov byte[rax], 0
laser_LBB35_94:
        inc r15
        add rbx, 96
        cmp r15, 16
        je laser_LBB35_95
laser_LBB35_86:
        lea r12, [r15 + 2*r15]
        cmp byte[r14 + r12 + 2], 1
        jne laser_LBB35_94
        mov rdi, r13
        or rdi, r15
        mov esi, 1
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB35_93
        mov rcx, rbx
        xor edx, edx
        align 16, 0x90
laser_LBB35_89:
        mov rsi, qword[frame]
        add rsi, rcx
        mov edi, 1
        align 16, 0x90
laser_LBB35_90:
        movzx r8d, byte[rax + 2]
        movzx r9d, word[rax]
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi - 4], r8d
        movzx r8d, byte[rax + 5]
        movzx r9d, word[rax + 3]
        add rax, 6
        shl r8d, 16
        or r8d, r9d
        mov dword[rsi + 4*rdi], r8d
        add rdi, 2
        cmp rdi, 25
        jne laser_LBB35_90
        inc rdx
        add rcx, 1536
        cmp rdx, 24
        jne laser_LBB35_89
        mov byte[_ZL5dirty], 1
        jmp laser_LBB35_93
laser_LBB35_96:
        mov rax, qword[rbp - 72]
        shl rax, 35
        lea rcx, [rax + 2*rax]
        mov rax, qword[rbp - 56]
        shl eax, 3
        lea eax, [rax + 2*rax]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 80]
        shl rax, 35
        lea rdx, [rax + 2*rax]
        sar rcx, 32
        sar rdx, 30
        mov qword[rbp - 56], rcx
        lea rax, [rcx + 2*rcx]
        shl rax, 9
        mov qword[rbp - 64], rdx
        add rax, rdx
        add rax, 4
        mov qword[rbp - 72], rax
        xor r15d, r15d
        jmp laser_LBB35_97
        align 16, 0x90
laser_LBB35_158:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 2
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        inc r15d
        cmp r15d, 14
        je laser_LBB35_159
laser_LBB35_97:
        mov r12, qword[renderBox]
        mov rdi, qword[rbp - 80]
        xor esi, esi
        call _Z6GetImg5Pointb
        xor ecx, ecx
        jmp laser_LBB35_98
        align 16, 0x90
laser_LBB35_103:
        inc ecx
        add rax, 72
        cmp ecx, 24
        je laser_LBB35_104
laser_LBB35_98:
        mov rdx, rax
        xor esi, esi
        jmp laser_LBB35_99
        align 16, 0x90
laser_LBB35_102:
        inc rsi
        add rdx, 3
        cmp rsi, 24
        je laser_LBB35_103
laser_LBB35_99:
        movsxd rdi, dword[r12 + 8]
        cmp rsi, rdi
        jge laser_LBB35_102
        cmp ecx, dword[r12 + 12]
        jge laser_LBB35_102
        mov r8, qword[r12]
        imul edi, ecx
        add edi, esi
        lea rdi, [rdi + 2*rdi]
        movzx r9d, byte[rdx + 2]
        mov byte[r8 + rdi + 2], r9b
        movzx r9d, word[rdx]
        mov word[r8 + rdi], r9w
        jmp laser_LBB35_102
        align 16, 0x90
laser_LBB35_104:
        mov rdi, qword[objExplosion]
        mov dword[rdi + 8], r15d
        xorps xmm0, xmm0
        xor esi, esi
        call _ZN9CKosImage4DrawE5Pointf
        mov rcx, qword[renderBox]
        mov r8, qword[rcx]
        test r8, r8
        je laser_LBB35_154
        mov eax, dword[rcx + 12]
        test eax, eax
        jle laser_LBB35_145
        mov ecx, dword[rcx + 8]
        mov edx, ecx
        and edx, 2147483646
        mov rsi, qword[rbp - 72]
        xor edi, edi
        jmp laser_LBB35_107
        align 16, 0x90
laser_LBB35_108:
        mov rbx, r8
laser_LBB35_144:
        inc rdi
        add rsi, 1536
        mov r8, rbx
        cmp rdi, rax
        je laser_LBB35_145
laser_LBB35_107:
        test ecx, ecx
        jle laser_LBB35_108
        mov r9, qword[rbp - 56]
        lea r11, [rdi + r9]
        mov r9, qword[frame]
        cmp ecx, 1
        jne laser_LBB35_146
        xor r10d, r10d
laser_LBB35_140:
        mov rbx, r8
        test cl, 1
        je laser_LBB35_144
        lea rbx, [r8 + 3]
        cmp r11, 383
        ja laser_LBB35_144
        mov r14, qword[rbp - 48]
        lea r12d, [r14 + r10]
        cmp r12d, 383
        ja laser_LBB35_144
        lea r11, [r11 + 2*r11]
        shl r11, 9
        add r11, qword[rbp - 64]
        add r9, r11
        movzx r11d, byte[r8 + 2]
        movzx r8d, word[r8]
        shl r11d, 16
        or r11d, r8d
        mov dword[r9 + 4*r10], r11d
        jmp laser_LBB35_144
        align 16, 0x90
laser_LBB35_146:
        lea r12, [r9 + rsi]
        mov rbx, qword[rbp - 48]
        xor r10d, r10d
        jmp laser_LBB35_147
        align 16, 0x90
laser_LBB35_153:
        add r8, 6
        add r10, 2
        add ebx, 2
        cmp rdx, r10
        je laser_LBB35_140
laser_LBB35_147:
        cmp r11, 383
        ja laser_LBB35_150
        cmp ebx, 383
        ja laser_LBB35_150
        movzx r13d, byte[r8 + 2]
        movzx r14d, word[r8]
        shl r13d, 16
        or r13d, r14d
        mov dword[r12 + 4*r10 - 4], r13d
laser_LBB35_150:
        cmp r11, 383
        ja laser_LBB35_153
        lea r14d, [rbx + 1]
        cmp r14d, 383
        ja laser_LBB35_153
        movzx r14d, byte[r8 + 5]
        movzx r13d, word[r8 + 3]
        shl r14d, 16
        or r14d, r13d
        mov dword[r12 + 4*r10], r14d
        jmp laser_LBB35_153
        align 16, 0x90
laser_LBB35_145:
        mov byte[_ZL5dirty], 1
        jmp laser_LBB35_155
        align 16, 0x90
laser_LBB35_154:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_156
laser_LBB35_155:
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_156:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_158
        call message
        jmp laser_LBB35_158
laser_LBB35_159:
        mov rax, qword[rbp - 88]
        mov byte[rax], 0
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 96]
        cmp byte[rax + rcx], 2
        jne laser_LBB35_161
        add rax, rcx
        mov byte[rax], 25
laser_LBB35_161:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11draw_windowv
laser_LBB35_34:
        mov ebx, 21
        jmp laser_LBB35_35
        align 16, 0x90
laser_LBB35_39:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_35:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_37
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_37:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_39
        call message
        jmp laser_LBB35_39
laser_LBB35_129:
        mov ebx, 21
        jmp laser_LBB35_130
        align 16, 0x90
laser_LBB35_134:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_130:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_132
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_132:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_134
        call message
        jmp laser_LBB35_134
laser_LBB35_168:
        mov ebx, 21
        jmp laser_LBB35_169
        align 16, 0x90
laser_LBB35_173:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_169:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_171
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_171:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_173
        call message
        jmp laser_LBB35_173
laser_LBB35_273:
        shl r15, 32
        mov esi, r13d
        or rsi, r15
        mov edx, 19
        mov ecx, dword[rbp - 48]
        call _Z16LaserMoveElement5PointS_i3RGB
        mov r14b, 1
        test al, al
        jne laser_LBB35_40
        mov ebx, 21
        jmp laser_LBB35_275
laser_LBB35_279:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_275:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_277
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_277:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_279
        call message
        jmp laser_LBB35_279
laser_LBB35_61:
        mov ebx, 21
        jmp laser_LBB35_62
        align 16, 0x90
laser_LBB35_66:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_62:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_64
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_64:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_66
        call message
        jmp laser_LBB35_66
laser_LBB35_241:
        shl r15, 32
        mov esi, r13d
        or rsi, r15
        mov edx, 16
        mov ecx, dword[rbp - 48]
        call _Z16LaserMoveElement5PointS_i3RGB
        mov r14b, 1
        test al, al
        jne laser_LBB35_40
        mov ebx, 21
        jmp laser_LBB35_243
laser_LBB35_247:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_243:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_245
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_245:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_247
        call message
        jmp laser_LBB35_247
laser_LBB35_261:
        shl r15, 32
        mov esi, r13d
        or rsi, r15
        mov edx, 18
        mov ecx, dword[rbp - 48]
        call _Z16LaserMoveElement5PointS_i3RGB
        mov r14b, 1
        test al, al
        jne laser_LBB35_40
        mov ebx, 21
        jmp laser_LBB35_263
laser_LBB35_267:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_263:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_265
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_265:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_267
        call message
        jmp laser_LBB35_267
laser_LBB35_296:
        mov ebx, 21
        jmp laser_LBB35_297
        align 16, 0x90
laser_LBB35_301:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_297:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_299
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_299:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_301
        call message
        jmp laser_LBB35_301
laser_LBB35_306:
        mov ebx, 21
        jmp laser_LBB35_307
        align 16, 0x90
laser_LBB35_311:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_307:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_309
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_309:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_311
        call message
        jmp laser_LBB35_311
laser_LBB35_254:
        shl r15, 32
        mov esi, r13d
        or rsi, r15
        mov edx, 17
        mov ecx, dword[rbp - 48]
        call _Z16LaserMoveElement5PointS_i3RGB
        mov r14b, 1
        test al, al
        jne laser_LBB35_40
        mov ebx, 21
        jmp laser_LBB35_256
laser_LBB35_260:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_256:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_258
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_258:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_260
        call message
        jmp laser_LBB35_260
laser_LBB35_286:
        mov ebx, 21
        jmp laser_LBB35_287
        align 16, 0x90
laser_LBB35_291:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        xor r14d, r14d
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        dec ebx
        je laser_LBB35_40
laser_LBB35_287:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB35_289
        mov edi, 384
        mov esi, 384
        call present
laser_LBB35_289:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB35_291
        call message
        jmp laser_LBB35_291
        align 16, 0x90
_Z8ExistGun5Point:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov esi, 1
        mov edx, 14
        call _Z9ExistGun15PointS_i
        test al, al
        jne laser_LBB36_3
        mov eax, 4294967295
        lea rsi, [rax + 1]
        mov rdi, rbx
        mov edx, 15
        call _Z9ExistGun15PointS_i
        test al, al
        jne laser_LBB36_3
        mov esi, 4294967295
        mov rdi, rbx
        mov edx, 12
        call _Z9ExistGun15PointS_i
        test al, al
        je laser_LBB36_4
laser_LBB36_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
laser_LBB36_4:
        mov rsi, -4294967296
        mov rdi, rbx
        mov edx, 13
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z9ExistGun15PointS_i
        align 16, 0x90
_Z11DrawElevent5Pointb:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB37_12
        lea ecx, [8*rbx]
        lea ecx, [rcx + 2*rcx]
        movsxd rsi, ecx
        shl rbx, 3
        mov rcx, -34359738368
        and rcx, rbx
        lea rcx, [rcx + 2*rcx]
        sar rcx, 32
        mov edx, esi
        lea rdi, [rcx + 2*rcx]
        shl rdi, 9
        lea rsi, [rdi + 4*rsi]
        add rsi, 4
        xor edi, edi
        jmp laser_LBB37_2
        align 16, 0x90
laser_LBB37_10:
        inc rdi
        add rsi, 1536
        cmp rdi, 24
        je laser_LBB37_11
laser_LBB37_2:
        lea r8, [rdi + rcx]
        mov r9, qword[frame]
        add r9, rsi
        xor r10d, r10d
        jmp laser_LBB37_3
        align 16, 0x90
laser_LBB37_9:
        add rax, 6
        add r10, 2
        cmp r10, 24
        je laser_LBB37_10
laser_LBB37_3:
        cmp r8, 383
        ja laser_LBB37_6
        lea r11d, [rdx + r10]
        cmp r11d, 383
        ja laser_LBB37_6
        movzx r11d, byte[rax + 2]
        movzx ebx, word[rax]
        shl r11d, 16
        or r11d, ebx
        mov dword[r9 + 4*r10 - 4], r11d
laser_LBB37_6:
        cmp r8, 383
        ja laser_LBB37_9
        lea r11d, [rdx + r10]
        inc r11d
        cmp r11d, 383
        ja laser_LBB37_9
        movzx r11d, byte[rax + 5]
        movzx ebx, word[rax + 3]
        shl r11d, 16
        or r11d, ebx
        mov dword[r9 + 4*r10], r11d
        jmp laser_LBB37_9
laser_LBB37_11:
        mov byte[_ZL5dirty], 1
laser_LBB37_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16, 0x90
_Z11MoveElement5PointS_i:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov rbx, rsi
        mov r15, rdi
        mov r12, 103079215104
        mov rax, rdi
        sar rax, 32
        movsxd rcx, r15d
        lea rax, [rax + 2*rax]
        shl rax, 4
        lea r13, [level]
        add rax, r13
        lea rcx, [rcx + 2*rcx]
        mov byte[rax + rcx + 1], 0
        xor esi, esi
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB38_12
        lea ecx, [8*r15]
        lea ecx, [rcx + 2*rcx]
        shr r15, 32
        movsxd rdx, ecx
        imul r15, r12
        sar r15, 32
        mov ecx, edx
        lea rsi, [r15 + 2*r15]
        shl rsi, 9
        lea rdx, [rsi + 4*rdx]
        add rdx, 4
        xor esi, esi
        jmp laser_LBB38_2
        align 16, 0x90
laser_LBB38_10:
        inc rsi
        add rdx, 1536
        cmp rsi, 24
        je laser_LBB38_11
laser_LBB38_2:
        lea rdi, [rsi + r15]
        mov r8, qword[frame]
        add r8, rdx
        xor r9d, r9d
        jmp laser_LBB38_3
        align 16, 0x90
laser_LBB38_9:
        add rax, 6
        add r9, 2
        cmp r9, 24
        je laser_LBB38_10
laser_LBB38_3:
        cmp rdi, 383
        ja laser_LBB38_6
        lea r10d, [rcx + r9]
        cmp r10d, 383
        ja laser_LBB38_6
        movzx r10d, byte[rax + 2]
        movzx r11d, word[rax]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9 - 4], r10d
laser_LBB38_6:
        cmp rdi, 383
        ja laser_LBB38_9
        lea r10d, [rcx + r9]
        inc r10d
        cmp r10d, 383
        ja laser_LBB38_9
        movzx r10d, byte[rax + 5]
        movzx r11d, word[rax + 3]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9], r10d
        jmp laser_LBB38_9
laser_LBB38_11:
        mov byte[_ZL5dirty], 1
laser_LBB38_12:
        mov rax, rbx
        sar rax, 32
        movsxd rcx, ebx
        lea rax, [rax + 2*rax]
        shl rax, 4
        add r13, rax
        lea rcx, [rcx + 2*rcx]
        lea rax, [rcx + r13]
        cmp byte[r13 + rcx], 1
        jne laser_LBB38_15
        cmp r14d, 5
        jne laser_LBB38_16
        mov byte[rax], 23
        jmp laser_LBB38_16
laser_LBB38_15:
        mov byte[rax + 1], r14b
laser_LBB38_16:
        mov rdi, rbx
        mov esi, 1
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB38_28
        lea ecx, [8*rbx]
        lea ecx, [rcx + 2*rcx]
        shr rbx, 32
        movsxd rdx, ecx
        imul rbx, r12
        sar rbx, 32
        mov ecx, edx
        lea rsi, [rbx + 2*rbx]
        shl rsi, 9
        lea rdx, [rsi + 4*rdx]
        add rdx, 4
        xor esi, esi
        jmp laser_LBB38_18
        align 16, 0x90
laser_LBB38_26:
        inc rsi
        add rdx, 1536
        cmp rsi, 24
        je laser_LBB38_27
laser_LBB38_18:
        lea rdi, [rsi + rbx]
        mov r8, qword[frame]
        add r8, rdx
        xor r9d, r9d
        jmp laser_LBB38_19
        align 16, 0x90
laser_LBB38_25:
        add rax, 6
        add r9, 2
        cmp r9, 24
        je laser_LBB38_26
laser_LBB38_19:
        cmp rdi, 383
        ja laser_LBB38_22
        lea r10d, [rcx + r9]
        cmp r10d, 383
        ja laser_LBB38_22
        movzx r10d, byte[rax + 2]
        movzx r11d, word[rax]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9 - 4], r10d
laser_LBB38_22:
        cmp rdi, 383
        ja laser_LBB38_25
        lea r10d, [rcx + r9]
        inc r10d
        cmp r10d, 383
        ja laser_LBB38_25
        movzx r10d, byte[rax + 5]
        movzx r11d, word[rax + 3]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9], r10d
        jmp laser_LBB38_25
laser_LBB38_27:
        mov byte[_ZL5dirty], 1
laser_LBB38_28:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
laser_LCPI39_0:
        dd 0x43870000
laser_LCPI39_1:
        dd 0x43340000
laser_LCPI39_2:
        dd 0x42b40000
        align 16, 0x90
_Z9animation5Pointfi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov dword[rbp - 60], esi
        movss dword[rbp - 92], xmm0
        mov rax, rdi
        shr rax, 32
        mov qword[rbp - 56], rax
        add eax, eax
        mov dword[rbp - 88], eax
        lea ecx, [rdi + rdi]
        mov rdx, rdi
        sar rdx, 32
        movsxd rsi, edi
        mov rax, rdi
        shl rax, 35
        lea rax, [rax + 2*rax]
        sar rax, 32
        mov qword[rbp - 200], rax
        lea eax, [8*rsi]
        lea eax, [rax + 2*rax]
        mov qword[rbp - 184], rax
        mov rax, rdx
        shl rax, 10
        lea rax, [rax + 2*rax]
        add rax, 4
        mov qword[rbp - 160], rax
        mov rax, rdx
        shl rax, 9
        lea rax, [rax + 2*rax]
        mov qword[rbp - 192], rax
        mov qword[rbp - 208], rsi
        lea eax, [rsi + 4*rsi]
        lea eax, [rax + 4*rax]
        add eax, edi
        mov qword[rbp - 112], rax
        mov qword[rbp - 120], rdx
        lea rax, [rdx + rdx]
        mov qword[rbp - 104], rax
        mov eax, 2
        mov qword[rbp - 80], rax
        mov dword[rbp - 84], ecx
        mov dword[rbp - 64], ecx
        mov qword[rbp - 48], rdi
        jmp laser_LBB39_1
        align 16, 0x90
laser_LBB39_129:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, qword[rbp - 80]
        inc rcx
        mov rdi, qword[rbp - 48]
        add dword[rbp - 64], edi
        mov rax, qword[rbp - 192]
        add qword[rbp - 160], rax
        mov rax, qword[rbp - 112]
        add eax, edi
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 104]
        add rax, qword[rbp - 120]
        mov qword[rbp - 104], rax
        mov qword[rbp - 80], rcx
        cmp rcx, 23
        je laser_LBB39_130
laser_LBB39_1:
        mov r15, qword[player+8]
        mov rdi, r15
        xor esi, esi
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB39_13
        lea ecx, [8*r15]
        lea ecx, [rcx + 2*rcx]
        shr r15, 32
        movsxd rdx, ecx
        mov rcx, 103079215104
        imul r15, rcx
        sar r15, 32
        mov ecx, edx
        lea rsi, [r15 + 2*r15]
        shl rsi, 9
        lea rdx, [rsi + 4*rdx]
        add rdx, 4
        xor esi, esi
        jmp laser_LBB39_3
        align 16, 0x90
laser_LBB39_11:
        inc rsi
        add rdx, 1536
        cmp rsi, 24
        je laser_LBB39_12
laser_LBB39_3:
        lea rdi, [rsi + r15]
        mov r8, qword[frame]
        add r8, rdx
        xor r9d, r9d
        jmp laser_LBB39_4
        align 16, 0x90
laser_LBB39_10:
        add rax, 6
        add r9, 2
        cmp r9, 24
        je laser_LBB39_11
laser_LBB39_4:
        cmp rdi, 383
        ja laser_LBB39_7
        lea r10d, [rcx + r9]
        cmp r10d, 383
        ja laser_LBB39_7
        movzx r10d, byte[rax + 2]
        movzx r11d, word[rax]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9 - 4], r10d
laser_LBB39_7:
        cmp rdi, 383
        ja laser_LBB39_10
        lea r10d, [rcx + r9]
        inc r10d
        cmp r10d, 383
        ja laser_LBB39_10
        movzx r10d, byte[rax + 5]
        movzx r11d, word[rax + 3]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9], r10d
        jmp laser_LBB39_10
        align 16, 0x90
laser_LBB39_12:
        mov byte[_ZL5dirty], 1
laser_LBB39_13:
        mov r14d, dword[player+8]
        mov rax, qword[rbp - 48]
        lea r15d, [r14 + rax]
        mov ebx, dword[player+12]
        add ebx, dword[rbp - 56]
        mov rax, rbx
        shl rax, 32
        lea rdi, [r15 + rax]
        xor esi, esi
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB39_25
        shl r15d, 3
        lea ecx, [r15 + 2*r15]
        movsxd rdx, ecx
        mov rcx, 103079215104
        imul rbx, rcx
        sar rbx, 32
        lea ecx, [r14 + 2*r14]
        mov rsi, qword[rbp - 184]
        lea ecx, [rsi + 8*rcx]
        lea rsi, [rbx + 2*rbx]
        shl rsi, 9
        lea rdx, [rsi + 4*rdx]
        add rdx, 4
        xor esi, esi
        jmp laser_LBB39_15
        align 16, 0x90
laser_LBB39_23:
        inc rsi
        add rdx, 1536
        cmp rsi, 24
        je laser_LBB39_24
laser_LBB39_15:
        lea rdi, [rsi + rbx]
        mov r8, qword[frame]
        add r8, rdx
        xor r9d, r9d
        jmp laser_LBB39_16
        align 16, 0x90
laser_LBB39_22:
        add rax, 6
        add r9, 2
        cmp r9, 24
        je laser_LBB39_23
laser_LBB39_16:
        cmp rdi, 383
        ja laser_LBB39_19
        lea r10d, [rcx + r9]
        cmp r10d, 383
        ja laser_LBB39_19
        movzx r10d, byte[rax + 2]
        movzx r11d, word[rax]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9 - 4], r10d
laser_LBB39_19:
        cmp rdi, 383
        ja laser_LBB39_22
        lea r10d, [rcx + r9]
        inc r10d
        cmp r10d, 383
        ja laser_LBB39_22
        movzx r10d, byte[rax + 5]
        movzx r11d, word[rax + 3]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9], r10d
        jmp laser_LBB39_22
        align 16, 0x90
laser_LBB39_24:
        mov byte[_ZL5dirty], 1
laser_LBB39_25:
        mov rbx, qword[renderPlayer]
        mov rdi, qword[player+8]
        xor r15d, r15d
        xor esi, esi
        call _Z6GetImg5Pointb
        mov r13, qword[rbp - 80]
        neg r13
        mov r11, qword[rbp - 208]
        imul r11, r13
        imul r13, qword[rbp - 120]
        lea r12, [r13 + 24]
        lea r14, [r11 + 24]
        mov ecx, r13d
        jmp laser_LBB39_26
        align 16, 0x90
laser_LBB39_32:
        inc ecx
        movsxd rdx, ecx
        add r15d, 24
        cmp r12, rdx
        jle laser_LBB39_33
laser_LBB39_26:
        mov edx, r15d
        mov rsi, r11
        jmp laser_LBB39_27
        align 16, 0x90
laser_LBB39_31:
        inc rsi
        inc edx
        cmp rsi, r14
        jge laser_LBB39_32
laser_LBB39_27:
        mov edi, ecx
        or edi, esi
        js laser_LBB39_31
        movsxd rdi, dword[rbx + 8]
        cmp rsi, rdi
        jge laser_LBB39_31
        cmp ecx, dword[rbx + 12]
        jge laser_LBB39_31
        movsxd r8, edx
        lea r8, [r8 + 2*r8]
        mov r9, qword[rbx]
        imul edi, ecx
        add edi, esi
        lea rdi, [rdi + 2*rdi]
        movzx r10d, byte[rax + r8 + 2]
        mov byte[r9 + rdi + 2], r10b
        movzx r8d, word[rax + r8]
        mov word[r9 + rdi], r8w
        jmp laser_LBB39_31
        align 16, 0x90
laser_LBB39_33:
        mov qword[rbp - 72], r12
        mov r12, qword[renderPlayer]
        mov edi, dword[player+8]
        add edi, dword[rbp - 48]
        mov eax, dword[player+12]
        mov rbx, qword[rbp - 56]
        add eax, ebx
        shl rax, 32
        or rdi, rax
        xor esi, esi
        mov qword[rbp - 176], r11
        call _Z6GetImg5Pointb
        mov rdx, qword[rbp - 176]
        mov rcx, qword[rbp - 200]
        lea r10, [rdx + rcx]
        mov r15d, 24
        sub r15d, dword[rbp - 80]
        imul r15d, ebx
        lea r11d, [r15 + 24]
        lea rbx, [rdx + rcx]
        add rbx, 24
        mov ecx, r15d
        jmp laser_LBB39_34
        align 16, 0x90
laser_LBB39_40:
        inc ecx
        add rax, 72
        cmp ecx, r11d
        jge laser_LBB39_41
laser_LBB39_34:
        mov rdx, rax
        mov rsi, r10
        jmp laser_LBB39_35
        align 16, 0x90
laser_LBB39_39:
        inc rsi
        add rdx, 3
        cmp rsi, rbx
        jge laser_LBB39_40
laser_LBB39_35:
        mov edi, ecx
        or edi, esi
        js laser_LBB39_39
        movsxd rdi, dword[r12 + 8]
        cmp rsi, rdi
        jge laser_LBB39_39
        cmp ecx, dword[r12 + 12]
        jge laser_LBB39_39
        mov r8, qword[r12]
        imul edi, ecx
        add edi, esi
        lea rdi, [rdi + 2*rdi]
        movzx r9d, byte[rdx + 2]
        mov byte[r8 + rdi + 2], r9b
        movzx r9d, word[rdx]
        mov word[r8 + rdi], r9w
        jmp laser_LBB39_39
        align 16, 0x90
laser_LBB39_41:
        mov dword[rbp - 148], r11d
        mov qword[rbp - 216], r10
        mov rdi, qword[objPlayer]
        xor esi, esi
        movss xmm0, dword[rbp - 92]
        call _ZN9CKosImage4DrawE5Pointf
        mov rdx, qword[renderPlayer]
        mov ecx, dword[player+8]
        mov eax, dword[player+12]
        mov rsi, qword[rbp - 80]
        mov edi, esi
        imul edi, dword[rbp - 48]
        mov qword[rbp - 168], rdi
        imul rsi, qword[rbp - 120]
        mov qword[rbp - 128], rsi
        mov rdi, qword[rdx]
        test rdi, rdi
        je laser_LBB39_49
        mov esi, dword[rdx + 12]
        mov qword[rbp - 144], rsi
        test esi, esi
        jle laser_LBB39_48
        shl ecx, 3
        lea ecx, [rcx + 2*rcx]
        shl eax, 3
        lea eax, [rax + 2*rax]
        mov rsi, qword[rbp - 168]
        lea r8d, [rcx + rsi]
        cdqe
        mov rsi, qword[rbp - 128]
        add rsi, rax
        mov qword[rbp - 240], rsi
        mov esi, dword[rdx + 8]
        mov qword[rbp - 232], r8
        movsxd rdx, r8d
        shl rdx, 2
        mov qword[rbp - 224], rdx
        mov r10d, esi
        and r10d, 2147483646
        add ecx, dword[rbp - 64]
        lea rax, [rax + 2*rax]
        shl rax, 9
        add rax, qword[rbp - 160]
        movsxd rdx, ecx
        lea r11, [rax + 4*rdx]
        mov rdx, rsi
        xor r9d, r9d
        mov qword[rbp - 136], rsi
        jmp laser_LBB39_44
        align 16, 0x90
laser_LBB39_45:
        mov r12, rdi
laser_LBB39_46:
        inc r9
        add r11, 1536
        mov rdi, r12
        cmp r9, qword[rbp - 144]
        je laser_LBB39_47
laser_LBB39_44:
        test edx, edx
        jle laser_LBB39_45
        mov rax, qword[rbp - 240]
        add rax, r9
        mov rsi, qword[frame]
        cmp edx, 1
        mov qword[rbp - 248], rsi
        jne laser_LBB39_78
        xor esi, esi
laser_LBB39_73:
        mov r12, rdi
        mov rdx, qword[rbp - 136]
        test dl, 1
        je laser_LBB39_46
        lea r12, [rdi + 3]
        cmp rax, 383
        ja laser_LBB39_46
        mov rdx, qword[rbp - 232]
        add edx, esi
        cmp edx, 383
        ja laser_LBB39_77
        lea rax, [rax + 2*rax]
        shl rax, 9
        add rax, qword[rbp - 224]
        mov r8, qword[rbp - 248]
        add r8, rax
        movzx eax, byte[rdi + 2]
        movzx edx, word[rdi]
        shl eax, 16
        or eax, edx
        mov dword[r8 + 4*rsi], eax
laser_LBB39_77:
        mov rdx, qword[rbp - 136]
        jmp laser_LBB39_46
        align 16, 0x90
laser_LBB39_78:
        lea r12, [rsi + r11]
        xor esi, esi
        jmp laser_LBB39_79
        align 16, 0x90
laser_LBB39_85:
        add rdi, 6
        add rsi, 2
        cmp r10, rsi
        je laser_LBB39_73
laser_LBB39_79:
        cmp rax, 383
        ja laser_LBB39_82
        lea edx, [rcx + rsi]
        cmp edx, 383
        ja laser_LBB39_82
        movzx edx, byte[rdi + 2]
        movzx r8d, word[rdi]
        shl edx, 16
        or edx, r8d
        mov dword[r12 + 4*rsi - 4], edx
laser_LBB39_82:
        cmp rax, 383
        ja laser_LBB39_85
        lea edx, [rcx + rsi]
        inc edx
        cmp edx, 383
        ja laser_LBB39_85
        movzx edx, byte[rdi + 5]
        movzx r8d, word[rdi + 3]
        shl edx, 16
        or edx, r8d
        mov dword[r12 + 4*rsi], edx
        jmp laser_LBB39_85
        align 16, 0x90
laser_LBB39_47:
        mov eax, dword[player+12]
        mov ecx, dword[player+8]
laser_LBB39_48:
        mov byte[_ZL5dirty], 1
laser_LBB39_49:
        mov rsi, qword[rbp - 48]
        add eax, dword[rbp - 56]
        movsxd rdx, eax
        add ecx, esi
        movsxd rsi, ecx
        lea rdx, [rdx + 2*rdx]
        shl rdx, 4
        lea rdi, [level]
        add rdx, rdi
        lea rsi, [rsi + 2*rsi]
        movzx edx, byte[rdx + rsi + 1]
        cmp dword[rbp - 60], edx
        jne laser_LBB39_125
        mov r12, qword[renderBox]
        shl rax, 32
        mov edi, ecx
        or rdi, rax
        xor esi, esi
        call _Z6GetImg5Pointb
        xor r11d, r11d
        mov r10, qword[rbp - 176]
        jmp laser_LBB39_51
        align 16, 0x90
laser_LBB39_57:
        inc r13d
        movsxd rcx, r13d
        add r11d, 24
        cmp qword[rbp - 72], rcx
        jle laser_LBB39_58
laser_LBB39_51:
        mov ecx, r11d
        mov rdx, r10
        jmp laser_LBB39_52
        align 16, 0x90
laser_LBB39_56:
        inc rdx
        inc ecx
        cmp rdx, r14
        jge laser_LBB39_57
laser_LBB39_52:
        mov esi, r13d
        or esi, edx
        js laser_LBB39_56
        movsxd rsi, dword[r12 + 8]
        cmp rdx, rsi
        jge laser_LBB39_56
        cmp r13d, dword[r12 + 12]
        jge laser_LBB39_56
        movsxd rdi, ecx
        lea rdi, [rdi + 2*rdi]
        mov r8, qword[r12]
        imul esi, r13d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r9d, byte[rax + rdi + 2]
        mov byte[r8 + rsi + 2], r9b
        movzx edi, word[rax + rdi]
        mov word[r8 + rsi], di
        jmp laser_LBB39_56
        align 16, 0x90
laser_LBB39_58:
        mov r14, qword[renderBox]
        mov edi, dword[player+8]
        add edi, dword[rbp - 84]
        mov eax, dword[player+12]
        add eax, dword[rbp - 88]
        shl rax, 32
        or rdi, rax
        xor esi, esi
        call _Z6GetImg5Pointb
        mov r9, qword[rbp - 216]
        mov r10d, dword[rbp - 148]
        jmp laser_LBB39_59
        align 16, 0x90
laser_LBB39_65:
        inc r15d
        add rax, 72
        cmp r15d, r10d
        jge laser_LBB39_66
laser_LBB39_59:
        mov rcx, rax
        mov rdx, r9
        jmp laser_LBB39_60
        align 16, 0x90
laser_LBB39_64:
        inc rdx
        add rcx, 3
        cmp rdx, rbx
        jge laser_LBB39_65
laser_LBB39_60:
        mov esi, r15d
        or esi, edx
        js laser_LBB39_64
        movsxd rsi, dword[r14 + 8]
        cmp rdx, rsi
        jge laser_LBB39_64
        cmp r15d, dword[r14 + 12]
        jge laser_LBB39_64
        mov rdi, qword[r14]
        imul esi, r15d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB39_64
        align 16, 0x90
laser_LBB39_66:
        mov eax, dword[rbp - 60]
        cmp eax, 14
        jle laser_LBB39_67
        cmp eax, 16
        jle laser_LBB39_90
        cmp eax, 17
        je laser_LBB39_99
        cmp eax, 18
        je laser_LBB39_100
        cmp eax, 19
        jne laser_LBB39_104
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 3
        jmp laser_LBB39_102
        align 16, 0x90
laser_LBB39_67:
        cmp eax, 12
        jg laser_LBB39_86
        cmp eax, 5
        je laser_LBB39_101
        cmp eax, 12
        jne laser_LBB39_104
        mov rdi, qword[objGun]
        jmp laser_LBB39_102
laser_LBB39_86:
        cmp eax, 13
        je laser_LBB39_97
        cmp eax, 14
        jne laser_LBB39_104
        mov rdi, qword[objGun]
        xor esi, esi
        movss xmm0, dword[laser_LCPI39_1]
        jmp laser_LBB39_103
laser_LBB39_90:
        cmp eax, 15
        je laser_LBB39_98
        cmp eax, 16
        jne laser_LBB39_104
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 0
        jmp laser_LBB39_102
laser_LBB39_101:
        mov rdi, qword[objBox]
        jmp laser_LBB39_102
laser_LBB39_97:
        mov rdi, qword[objGun]
        xor esi, esi
        movss xmm0, dword[laser_LCPI39_2]
        jmp laser_LBB39_103
laser_LBB39_99:
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 1
        jmp laser_LBB39_102
laser_LBB39_98:
        mov rdi, qword[objGun]
        xor esi, esi
        movss xmm0, dword[laser_LCPI39_0]
        jmp laser_LBB39_103
laser_LBB39_100:
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 2
        align 16, 0x90
laser_LBB39_102:
        xorps xmm0, xmm0
        xor esi, esi
laser_LBB39_103:
        call _ZN9CKosImage4DrawE5Pointf
laser_LBB39_104:
        mov rdx, qword[renderBox]
        mov rcx, qword[rdx]
        test rcx, rcx
        je laser_LBB39_125
        mov eax, dword[rdx + 12]
        test eax, eax
        jle laser_LBB39_116
        mov r8d, dword[player+8]
        mov rsi, qword[rbp - 48]
        add esi, r8d
        mov edi, dword[player+12]
        add edi, dword[rbp - 56]
        shl esi, 3
        lea r9d, [rsi + 2*rsi]
        shl edi, 3
        lea esi, [rdi + 2*rdi]
        mov rdi, qword[rbp - 168]
        add edi, r9d
        movsxd r10, esi
        add qword[rbp - 128], r10
        mov edx, dword[rdx + 8]
        mov rsi, rdi
        movsxd rdi, edi
        shl rdi, 2
        mov qword[rbp - 72], rdi
        mov edi, edx
        and edi, 2147483646
        lea r8d, [r8 + 2*r8]
        mov r11, qword[rbp - 112]
        lea r8d, [r11 + 8*r8]
        add r10, qword[rbp - 104]
        lea r10, [r10 + 2*r10]
        shl r10, 9
        add r9d, dword[rbp - 64]
        movsxd r9, r9d
        lea r9, [r10 + 4*r9]
        add r9, 4
        xor r10d, r10d
        jmp laser_LBB39_107
        align 16, 0x90
laser_LBB39_108:
        mov r15, rcx
laser_LBB39_115:
        inc r10
        add r9, 1536
        mov rcx, r15
        cmp r10, rax
        je laser_LBB39_116
laser_LBB39_107:
        test edx, edx
        jle laser_LBB39_108
        mov r11, qword[rbp - 128]
        lea r14, [r10 + r11]
        mov r11, qword[frame]
        cmp edx, 1
        jne laser_LBB39_117
        xor ebx, ebx
laser_LBB39_111:
        mov r15, rcx
        test dl, 1
        je laser_LBB39_115
        lea r15, [rcx + 3]
        cmp r14, 383
        ja laser_LBB39_115
        lea r12d, [rbx + rsi]
        cmp r12d, 383
        ja laser_LBB39_115
        lea r14, [r14 + 2*r14]
        shl r14, 9
        add r14, qword[rbp - 72]
        add r11, r14
        movzx r14d, byte[rcx + 2]
        movzx ecx, word[rcx]
        shl r14d, 16
        or r14d, ecx
        mov dword[r11 + 4*rbx], r14d
        jmp laser_LBB39_115
        align 16, 0x90
laser_LBB39_117:
        lea r15, [r11 + r9]
        xor ebx, ebx
        jmp laser_LBB39_118
        align 16, 0x90
laser_LBB39_124:
        add rcx, 6
        add rbx, 2
        cmp rdi, rbx
        je laser_LBB39_111
laser_LBB39_118:
        cmp r14, 383
        ja laser_LBB39_121
        lea r12d, [r8 + rbx]
        cmp r12d, 383
        ja laser_LBB39_121
        movzx r12d, byte[rcx + 2]
        movzx r13d, word[rcx]
        shl r12d, 16
        or r12d, r13d
        mov dword[r15 + 4*rbx - 4], r12d
laser_LBB39_121:
        cmp r14, 383
        ja laser_LBB39_124
        lea r12d, [r8 + rbx]
        inc r12d
        cmp r12d, 383
        ja laser_LBB39_124
        movzx r12d, byte[rcx + 5]
        movzx r13d, word[rcx + 3]
        shl r12d, 16
        or r12d, r13d
        mov dword[r15 + 4*rbx], r12d
        jmp laser_LBB39_124
        align 16, 0x90
laser_LBB39_125:
        cmp byte[_ZL5dirty], 1
        je laser_LBB39_126
        jmp laser_LBB39_127
        align 16, 0x90
laser_LBB39_116:
        mov byte[_ZL5dirty], 1
laser_LBB39_126:
        mov edi, 384
        mov esi, 384
        call present
laser_LBB39_127:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB39_129
        call message
        jmp laser_LBB39_129
laser_LBB39_130:
        mov edx, dword[player+12]
        mov rax, qword[rbp - 56]
        add eax, edx
        movsxd rcx, eax
        mov esi, dword[player+8]
        lea r9d, [rsi + rdi]
        movsxd rdi, r9d
        lea rcx, [rcx + 2*rcx]
        shl rcx, 4
        lea r8, [level]
        add rcx, r8
        lea rdi, [rdi + 2*rdi]
        movzx ecx, byte[rcx + rdi + 1]
        cmp dword[rbp - 60], ecx
        jne laser_LBB39_137
        mov r8d, eax
        mov rdi, r8
        shl rdi, 32
        mov ecx, r9d
        or rdi, rcx
        add esi, dword[rbp - 84]
        add edx, dword[rbp - 88]
        shl rdx, 32
        or rsi, rdx
        mov dl, 4
        cmp eax, 15
        jg laser_LBB39_136
        cmp r9d, 15
        jg laser_LBB39_136
        mov rax, -9223372034707292160
        and rax, rdi
        jne laser_LBB39_136
        and ecx, 2147483647
        lea rax, [r8 + 2*r8]
        shl rax, 4
        lea rdx, [level]
        add rdx, rax
        lea rax, [rcx + 2*rcx]
        mov rcx, rdx
        movzx edx, byte[rdx + rax + 1]
        test dl, dl
        jne laser_LBB39_136
        movzx edx, byte[rcx + rax]
laser_LBB39_136:
        movsx edx, dl
        call _Z11MoveElement5PointS_i
laser_LBB39_137:
        mov r14, qword[player+8]
        mov rdi, r14
        mov esi, 1
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB39_149
        lea ecx, [8*r14]
        lea ecx, [rcx + 2*rcx]
        shr r14, 32
        movsxd rdx, ecx
        mov rcx, 103079215104
        imul r14, rcx
        sar r14, 32
        mov ecx, edx
        lea rsi, [r14 + 2*r14]
        shl rsi, 9
        lea rdx, [rsi + 4*rdx]
        add rdx, 4
        xor esi, esi
        jmp laser_LBB39_139
        align 16, 0x90
laser_LBB39_147:
        inc rsi
        add rdx, 1536
        cmp rsi, 24
        je laser_LBB39_148
laser_LBB39_139:
        lea rdi, [rsi + r14]
        mov r8, qword[frame]
        add r8, rdx
        xor r9d, r9d
        jmp laser_LBB39_140
        align 16, 0x90
laser_LBB39_146:
        add rax, 6
        add r9, 2
        cmp r9, 24
        je laser_LBB39_147
laser_LBB39_140:
        cmp rdi, 383
        ja laser_LBB39_143
        lea r10d, [rcx + r9]
        cmp r10d, 383
        ja laser_LBB39_143
        movzx r10d, byte[rax + 2]
        movzx r11d, word[rax]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9 - 4], r10d
laser_LBB39_143:
        cmp rdi, 383
        ja laser_LBB39_146
        lea r10d, [rcx + r9]
        inc r10d
        cmp r10d, 383
        ja laser_LBB39_146
        movzx r10d, byte[rax + 5]
        movzx r11d, word[rax + 3]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9], r10d
        jmp laser_LBB39_146
laser_LBB39_148:
        mov byte[_ZL5dirty], 1
laser_LBB39_149:
        mov r14d, dword[player+8]
        mov r12, qword[rbp - 48]
        lea r15d, [r14 + r12]
        mov ebx, dword[player+12]
        add ebx, dword[rbp - 56]
        mov rax, rbx
        shl rax, 32
        lea rdi, [r15 + rax]
        mov esi, 1
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB39_161
        shl r15d, 3
        lea ecx, [r15 + 2*r15]
        movsxd rdx, ecx
        mov rcx, 103079215104
        imul rbx, rcx
        sar rbx, 32
        lea ecx, [r14 + 2*r14]
        lea esi, [r12 + 2*r12]
        shl esi, 3
        lea ecx, [rsi + 8*rcx]
        lea rsi, [rbx + 2*rbx]
        shl rsi, 9
        lea rdx, [rsi + 4*rdx]
        add rdx, 4
        xor esi, esi
        jmp laser_LBB39_151
        align 16, 0x90
laser_LBB39_159:
        inc rsi
        add rdx, 1536
        cmp rsi, 24
        je laser_LBB39_160
laser_LBB39_151:
        lea rdi, [rsi + rbx]
        mov r8, qword[frame]
        add r8, rdx
        xor r9d, r9d
        jmp laser_LBB39_152
        align 16, 0x90
laser_LBB39_158:
        add rax, 6
        add r9, 2
        cmp r9, 24
        je laser_LBB39_159
laser_LBB39_152:
        cmp rdi, 383
        ja laser_LBB39_155
        lea r10d, [rcx + r9]
        cmp r10d, 383
        ja laser_LBB39_155
        movzx r10d, byte[rax + 2]
        movzx r11d, word[rax]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9 - 4], r10d
laser_LBB39_155:
        cmp rdi, 383
        ja laser_LBB39_158
        lea r10d, [rcx + r9]
        inc r10d
        cmp r10d, 383
        ja laser_LBB39_158
        movzx r10d, byte[rax + 5]
        movzx r11d, word[rax + 3]
        shl r10d, 16
        or r10d, r11d
        mov dword[r8 + 4*r9], r10d
        jmp laser_LBB39_158
laser_LBB39_160:
        mov byte[_ZL5dirty], 1
        mov r12, qword[rbp - 48]
laser_LBB39_161:
        mov edi, dword[player+8]
        add edi, r12d
        mov rax, qword[rbp - 56]
        add eax, dword[player+12]
        shl rax, 32
        or rdi, rax
        mov qword[player+8], rdi
        mov rbx, qword[renderPlayer]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB39_162
        align 16, 0x90
laser_LBB39_167:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB39_168
laser_LBB39_162:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB39_163
        align 16, 0x90
laser_LBB39_166:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB39_167
laser_LBB39_163:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB39_166
        cmp r14d, dword[rbx + 12]
        jge laser_LBB39_166
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB39_166
laser_LBB39_168:
        mov rdi, qword[objPlayer]
        xor esi, esi
        movss xmm0, dword[rbp - 92]
        call _ZN9CKosImage4DrawE5Pointf
        mov rdx, qword[renderPlayer]
        mov rsi, qword[rdx]
        test rsi, rsi
        je laser_LBB39_181
        mov eax, dword[rdx + 12]
        test eax, eax
        jle laser_LBB39_180
        mov ecx, dword[player+8]
        shl ecx, 3
        lea ecx, [rcx + 2*rcx]
        mov edi, dword[player+12]
        shl edi, 3
        lea edi, [rdi + 2*rdi]
        mov edx, dword[rdx + 8]
        movsxd rdi, edi
        mov qword[rbp - 72], rcx
        movsxd rcx, ecx
        mov r9d, edx
        and r9d, 2147483646
        lea r10, [rdi + 2*rdi]
        shl r10, 9
        lea r10, [r10 + 4*rcx]
        add r10, 4
        shl rcx, 2
        mov qword[rbp - 144], rcx
        xor r11d, r11d
        jmp laser_LBB39_171
        align 16, 0x90
laser_LBB39_172:
        mov r12, rsi
laser_LBB39_179:
        inc r11
        add r10, 1536
        mov rsi, r12
        cmp r11, rax
        je laser_LBB39_180
laser_LBB39_171:
        test edx, edx
        jle laser_LBB39_172
        lea r15, [r11 + rdi]
        mov rbx, qword[frame]
        cmp edx, 1
        jne laser_LBB39_185
        xor r14d, r14d
laser_LBB39_175:
        mov r12, rsi
        test dl, 1
        je laser_LBB39_179
        lea r12, [rsi + 3]
        cmp r15, 383
        ja laser_LBB39_179
        mov rcx, qword[rbp - 72]
        lea r13d, [rcx + r14]
        cmp r13d, 383
        ja laser_LBB39_179
        lea r15, [r15 + 2*r15]
        shl r15, 9
        add r15, qword[rbp - 144]
        add rbx, r15
        movzx r15d, byte[rsi + 2]
        movzx esi, word[rsi]
        shl r15d, 16
        or r15d, esi
        mov dword[rbx + 4*r14], r15d
        jmp laser_LBB39_179
        align 16, 0x90
laser_LBB39_185:
        lea r12, [rbx + r10]
        mov r13, qword[rbp - 72]
        xor r14d, r14d
        jmp laser_LBB39_186
        align 16, 0x90
laser_LBB39_190:
        add rsi, 6
        add r14, 2
        add r13d, 2
        cmp r9, r14
        je laser_LBB39_175
laser_LBB39_186:
        cmp r15, 384
        setae r8b
        cmp r13d, 384
        setae cl
        or cl, r8b
        jne laser_LBB39_188
        movzx ecx, byte[rsi + 2]
        movzx r8d, word[rsi]
        shl ecx, 16
        or ecx, r8d
        mov dword[r12 + 4*r14 - 4], ecx
laser_LBB39_188:
        cmp r15, 384
        setae cl
        lea r8d, [r13 + 1]
        cmp r8d, 384
        setae r8b
        or r8b, cl
        jne laser_LBB39_190
        movzx ecx, byte[rsi + 5]
        movzx r8d, word[rsi + 3]
        shl ecx, 16
        or ecx, r8d
        mov dword[r12 + 4*r14], ecx
        jmp laser_LBB39_190
laser_LBB39_180:
        mov byte[_ZL5dirty], 1
laser_LBB39_181:
        mov rbx, qword[player+8]
        mov esi, 1
        mov rdi, rbx
        mov edx, 14
        call _Z9ExistGun15PointS_i
        test al, al
        jne laser_LBB39_191
        mov eax, 4294967295
        lea rsi, [rax + 1]
        mov rdi, rbx
        mov edx, 15
        call _Z9ExistGun15PointS_i
        test al, al
        jne laser_LBB39_191
        mov esi, 4294967295
        mov rdi, rbx
        mov edx, 12
        call _Z9ExistGun15PointS_i
        test al, al
        je laser_LBB39_184
laser_LBB39_191:
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
laser_LBB39_184:
        mov rsi, -4294967296
        mov rdi, rbx
        mov edx, 13
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z9ExistGun15PointS_i
        align 4
laser_LCPI40_0:
        dd 0x42b40000
        align 16, 0x90
_Z9DrawLaser5Pointi3RGB:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, edx
        mov r15d, esi
        mov r12, qword[renderBox]
        xor r13d, r13d
        mov qword[rbp - 48], rdi
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB40_1
        align 16, 0x90
laser_LBB40_6:
        inc r13d
        add rax, 72
        cmp r13d, 24
        je laser_LBB40_7
laser_LBB40_1:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB40_2
        align 16, 0x90
laser_LBB40_5:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB40_6
laser_LBB40_2:
        movsxd rsi, dword[r12 + 8]
        cmp rdx, rsi
        jge laser_LBB40_5
        cmp r13d, dword[r12 + 12]
        jge laser_LBB40_5
        mov rdi, qword[r12]
        imul esi, r13d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB40_5
laser_LBB40_7:
        mov rcx, qword[rbp - 48]
        mov r13, rcx
        shr r13, 32
        mov rax, -9223372034707292160
        test rcx, rax
        setne al
        cmp ecx, 16
        setge cl
        cmp r13d, 16
        setge dl
        or dl, cl
        or dl, al
        jne laser_LBB40_12
        mov rax, qword[rbp - 48]
        and eax, 2147483647
        lea rdx, [2*r13]
        add rdx, r13
        shl rdx, 4
        lea rcx, [level]
        add rcx, rdx
        lea rdx, [rax + 2*rax]
        movzx eax, byte[rcx + rdx + 1]
        test al, al
        jne laser_LBB40_10
        movzx eax, byte[rcx + rdx]
laser_LBB40_10:
        mov ecx, eax
        and cl, -4
        cmp cl, 16
        jne laser_LBB40_12
        movzx eax, al
        mov rdi, qword[objMiniMirror]
        add eax, -16
        mov dword[rdi + 8], eax
        xorps xmm0, xmm0
        xor esi, esi
        call _ZN9CKosImage4DrawE5Pointf
laser_LBB40_12:
        cmp r15d, 3
        je laser_LBB40_18
        cmp r15d, 2
        je laser_LBB40_17
        cmp r15d, 1
        jne laser_LBB40_19
        mov r12, qword[objLaser]
        jmp laser_LBB40_16
laser_LBB40_17:
        mov r12, qword[objLaser]
        mov byte[r12], 1
        mov word[r12 + 1], r14w
        shr r14d, 16
        mov byte[r12 + 3], r14b
        movss xmm0, dword[laser_LCPI40_0]
        jmp laser_LBB40_20
laser_LBB40_18:
        mov r12, qword[objLaser2]
laser_LBB40_16:
        mov byte[r12], 1
        mov word[r12 + 1], r14w
        shr r14d, 16
        mov byte[r12 + 3], r14b
        xorps xmm0, xmm0
        jmp laser_LBB40_20
laser_LBB40_19:
        mov r12, qword[objLaser1]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r15d
        mov byte[r12], 1
        mov word[r12 + 1], r14w
        shr r14d, 16
        mov byte[r12 + 3], r14b
laser_LBB40_20:
        mov rdi, r12
        xor esi, esi
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[r12], 0
        mov rsi, qword[renderBox]
        mov r8, qword[rsi]
        test r8, r8
        je laser_LBB40_33
        mov eax, dword[rsi + 12]
        test eax, eax
        jle laser_LBB40_32
        mov r10, 103079215104
        shl r13, 35
        lea rdx, [2*r13]
        add rdx, r13
        mov rcx, qword[rbp - 48]
        lea edi, [8*rcx]
        lea edi, [rdi + 2*rdi]
        mov qword[rbp - 56], rdi
        mov edi, dword[rsi + 8]
        imul r10, rcx
        sar rdx, 32
        sar r10, 30
        mov r9d, edi
        and r9d, 2147483646
        lea rsi, [rdx + 2*rdx]
        shl rsi, 9
        mov qword[rbp - 64], r10
        add r10, rsi
        add r10, 4
        xor r11d, r11d
        jmp laser_LBB40_23
        align 16, 0x90
laser_LBB40_24:
        mov rsi, r8
laser_LBB40_31:
        inc r11
        add r10, 1536
        mov r8, rsi
        cmp r11, rax
        je laser_LBB40_32
laser_LBB40_23:
        test edi, edi
        jle laser_LBB40_24
        lea r12, [r11 + rdx]
        mov r14, qword[frame]
        cmp edi, 1
        jne laser_LBB40_34
        xor r15d, r15d
laser_LBB40_27:
        mov rsi, r8
        test dil, 1
        je laser_LBB40_31
        lea rsi, [r8 + 3]
        cmp r12, 383
        ja laser_LBB40_31
        mov rcx, qword[rbp - 56]
        lea r13d, [rcx + r15]
        cmp r13d, 383
        ja laser_LBB40_31
        lea r12, [r12 + 2*r12]
        shl r12, 9
        add r12, qword[rbp - 64]
        add r14, r12
        movzx r12d, byte[r8 + 2]
        movzx r8d, word[r8]
        shl r12d, 16
        or r12d, r8d
        mov dword[r14 + 4*r15], r12d
        jmp laser_LBB40_31
        align 16, 0x90
laser_LBB40_34:
        lea r13, [r14 + r10]
        mov rsi, qword[rbp - 56]
        xor r15d, r15d
        jmp laser_LBB40_35
        align 16, 0x90
laser_LBB40_39:
        add r8, 6
        add r15, 2
        add esi, 2
        cmp r9, r15
        je laser_LBB40_27
laser_LBB40_35:
        cmp r12, 384
        setae cl
        cmp esi, 384
        setae bl
        or bl, cl
        jne laser_LBB40_37
        movzx ecx, byte[r8 + 2]
        movzx ebx, word[r8]
        shl ecx, 16
        or ecx, ebx
        mov dword[r13 + 4*r15 - 4], ecx
laser_LBB40_37:
        cmp r12, 384
        setae cl
        lea ebx, [rsi + 1]
        cmp ebx, 384
        setae bl
        or bl, cl
        jne laser_LBB40_39
        movzx ecx, byte[r8 + 5]
        movzx ebx, word[r8 + 3]
        shl ecx, 16
        or ecx, ebx
        mov dword[r13 + 4*r15], ecx
        jmp laser_LBB40_39
laser_LBB40_32:
        mov byte[_ZL5dirty], 1
laser_LBB40_33:
        mov rcx, qword[rbp - 48]
        mov rax, rcx
        sar rax, 32
        movsxd rcx, ecx
        lea rax, [rax + 2*rax]
        shl rax, 4
        lea rdx, [level]
        add rdx, rax
        lea rax, [rcx + 2*rcx]
        mov byte[rdx + rax + 2], 1
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
laser_LCPI41_0:
        dd 0x42b40000
laser_LCPI41_1:
        dd 0x43870000
laser_LCPI41_2:
        dd 0x43340000
        align 16, 0x90
_Z16LaserMoveElement5PointS_i3RGB:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov dword[rbp - 92], ecx
        mov r9, rdi
        shr r9, 32
        mov rcx, rsi
        shr rcx, 32
        mov qword[rbp - 64], rdi
        mov qword[rbp - 72], rsi
        add rsi, rdi
        mov qword[rbp - 112], rcx
        add ecx, r9d
        cmp dword[player+8], esi
        jne laser_LBB41_3
        cmp ecx, dword[player+12]
        je laser_LBB41_2
laser_LBB41_3:
        mov rax, rcx
        shl rax, 32
        mov edi, esi
        or rdi, rax
        mov rax, -9223372034707292160
        mov qword[rbp - 80], rdi
        test rdi, rax
        setne al
        cmp esi, 16
        setge dil
        cmp ecx, 16
        setge r8b
        or r8b, dil
        or r8b, al
        je laser_LBB41_5
laser_LBB41_2:
        xor eax, eax
        jmp laser_LBB41_117
laser_LBB41_5:
        mov edi, esi
        and edi, 2147483647
        lea r8, [rcx + 2*rcx]
        shl r8, 4
        lea rax, [level]
        add rax, r8
        lea r8, [rdi + 2*rdi]
        movzx edi, byte[rax + r8 + 1]
        test dil, dil
        jne laser_LBB41_7
        movzx edi, byte[rax + r8]
laser_LBB41_7:
        xor eax, eax
        cmp dil, 25
        ja laser_LBB41_117
        movzx edi, dil
        mov r8d, 58720262
        bt r8d, edi
        jae laser_LBB41_117
        mov dword[rbp - 52], edx
        mov rdx, qword[rbp - 64]
        lea eax, [8*rdx]
        lea edi, [rax + 2*rax]
        mov rax, rdx
        shl rax, 35
        lea r8, [rax + 2*rax]
        shl r9, 35
        lea rax, [r9 + 2*r9]
        mov rdx, rax
        sar rdx, 32
        mov qword[rbp - 120], rdx
        sar r8, 30
        lea edx, [8*rsi]
        lea r12d, [rdx + 2*rdx]
        movsxd rdx, r12d
        shl rcx, 35
        lea r9, [rcx + 2*rcx]
        sar r9, 32
        mov rsi, qword[rbp - 72]
        mov r10, rsi
        sar r10, 32
        movsxd rcx, esi
        mov qword[rbp - 168], rcx
        mov rcx, rsi
        shl rcx, 35
        lea rcx, [rcx + 2*rcx]
        sar rcx, 32
        mov qword[rbp - 160], rcx
        sar rax, 23
        lea rax, [rax + 2*rax]
        mov qword[rbp - 184], r8
        lea rcx, [r8 + rax]
        add rcx, 4
        mov qword[rbp - 128], rcx
        mov qword[rbp - 144], r9
        lea rcx, [r9 + 2*r9]
        shl rcx, 9
        lea rcx, [rcx + 4*rdx]
        add rcx, 4
        mov qword[rbp - 136], rcx
        mov qword[rbp - 88], rdi
        lea ecx, [rdi + 2*rsi]
        lea rdx, [r10 + 2*r10]
        shl rdx, 10
        add rdx, rax
        mov qword[rbp - 104], r10
        mov rax, r10
        shl rax, 9
        lea rax, [rax + 2*rax]
        mov qword[rbp - 152], rax
        mov eax, 2
        mov qword[rbp - 48], rax
        jmp laser_LBB41_11
        align 16, 0x90
laser_LBB41_10:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[rbp - 48]
        inc rsi
        mov ecx, dword[rbp - 56]
        add ecx, dword[rbp - 72]
        mov rdx, qword[rbp - 192]
        add rdx, qword[rbp - 152]
        mov qword[rbp - 48], rsi
        cmp rsi, 23
        je laser_LBB41_116
laser_LBB41_11:
        mov dword[rbp - 56], ecx
        movsxd rax, ecx
        mov qword[rbp - 192], rdx
        lea rax, [rdx + 4*rax]
        mov qword[rbp - 176], rax
        mov rbx, qword[renderBox]
        mov rdi, qword[rbp - 64]
        xor esi, esi
        call _Z6GetImg5Pointb
        xor ecx, ecx
        jmp laser_LBB41_13
        align 16, 0x90
laser_LBB41_12:
        inc ecx
        add rax, 72
        cmp ecx, 24
        je laser_LBB41_18
laser_LBB41_13:
        mov rdx, rax
        xor esi, esi
        jmp laser_LBB41_15
        align 16, 0x90
laser_LBB41_14:
        inc rsi
        add rdx, 3
        cmp rsi, 24
        je laser_LBB41_12
laser_LBB41_15:
        movsxd rdi, dword[rbx + 8]
        cmp rsi, rdi
        jge laser_LBB41_14
        cmp ecx, dword[rbx + 12]
        jge laser_LBB41_14
        mov r8, qword[rbx]
        imul edi, ecx
        add edi, esi
        lea rdi, [rdi + 2*rdi]
        movzx r9d, byte[rdx + 2]
        mov byte[r8 + rdi + 2], r9b
        movzx r9d, word[rdx]
        mov word[r8 + rdi], r9w
        jmp laser_LBB41_14
        align 16, 0x90
laser_LBB41_18:
        mov esi, 24
        mov rax, qword[rbp - 48]
        sub rsi, rax
        mov ecx, 4294967272
        add rax, rcx
        mov edx, dword[rbp - 92]
        mov ecx, edx
        shr ecx, 16
        mov r14, qword[objLaser]
        mov byte[r14], 1
        mov word[r14 + 1], dx
        mov byte[r14 + 3], cl
        cmp dword[rbp - 72], 0
        je laser_LBB41_20
        cmovg rsi, rax
        mov esi, esi
        xorps xmm0, xmm0
        mov rdi, r14
        jmp laser_LBB41_21
        align 16, 0x90
laser_LBB41_20:
        cmp dword[rbp - 112], 0
        cmovg rsi, rax
        shl rsi, 32
        mov rdi, r14
        movss xmm0, dword[laser_LCPI41_0]
laser_LBB41_21:
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[r14], 0
        mov rcx, qword[renderBox]
        mov r8, qword[rcx]
        test r8, r8
        je laser_LBB41_40
        mov r13d, dword[rcx + 12]
        test r13d, r13d
        jle laser_LBB41_39
        mov ecx, dword[rcx + 8]
        mov edx, ecx
        and edx, 2147483646
        mov rsi, qword[rbp - 128]
        xor edi, edi
        jmp laser_LBB41_26
        align 16, 0x90
laser_LBB41_24:
        mov rbx, r8
laser_LBB41_25:
        inc rdi
        add rsi, 1536
        mov r8, rbx
        cmp rdi, r13
        je laser_LBB41_39
laser_LBB41_26:
        test ecx, ecx
        jle laser_LBB41_24
        mov rax, qword[rbp - 120]
        lea r11, [rdi + rax]
        mov r9, qword[frame]
        cmp ecx, 1
        jne laser_LBB41_33
        xor r10d, r10d
laser_LBB41_29:
        mov rbx, r8
        test cl, 1
        je laser_LBB41_25
        lea rbx, [r8 + 3]
        cmp r11, 383
        ja laser_LBB41_25
        mov rax, qword[rbp - 88]
        lea r14d, [rax + r10]
        cmp r14d, 383
        ja laser_LBB41_25
        lea r11, [r11 + 2*r11]
        shl r11, 9
        add r11, qword[rbp - 184]
        add r9, r11
        movzx r11d, byte[r8 + 2]
        movzx r8d, word[r8]
        shl r11d, 16
        or r11d, r8d
        mov dword[r9 + 4*r10], r11d
        jmp laser_LBB41_25
        align 16, 0x90
laser_LBB41_33:
        lea rbx, [r9 + rsi]
        mov r14, qword[rbp - 88]
        xor r10d, r10d
        jmp laser_LBB41_35
        align 16, 0x90
laser_LBB41_34:
        add r8, 6
        add r10, 2
        add r14d, 2
        cmp rdx, r10
        je laser_LBB41_29
laser_LBB41_35:
        cmp r11, 384
        setae r15b
        cmp r14d, 384
        setae al
        or al, r15b
        jne laser_LBB41_37
        movzx eax, byte[r8 + 2]
        movzx r15d, word[r8]
        shl eax, 16
        or eax, r15d
        mov dword[rbx + 4*r10 - 4], eax
laser_LBB41_37:
        cmp r11, 384
        setae al
        lea r15d, [r14 + 1]
        cmp r15d, 384
        setae r15b
        or r15b, al
        jne laser_LBB41_34
        movzx eax, byte[r8 + 5]
        movzx r15d, word[r8 + 3]
        shl eax, 16
        or eax, r15d
        mov dword[rbx + 4*r10], eax
        jmp laser_LBB41_34
        align 16, 0x90
laser_LBB41_39:
        mov byte[_ZL5dirty], 1
laser_LBB41_40:
        mov rdi, qword[rbp - 80]
        xor esi, esi
        call _Z6GetImg5Pointb
        test rax, rax
        je laser_LBB41_52
        mov rcx, qword[rbp - 136]
        xor edx, edx
        mov r11, qword[rbp - 144]
        jmp laser_LBB41_43
        align 16, 0x90
laser_LBB41_42:
        inc rdx
        add rcx, 1536
        cmp rdx, 24
        je laser_LBB41_51
laser_LBB41_43:
        lea rsi, [rdx + r11]
        mov rdi, qword[frame]
        add rdi, rcx
        xor r8d, r8d
        jmp laser_LBB41_45
        align 16, 0x90
laser_LBB41_44:
        add rax, 6
        add r8, 2
        cmp r8, 24
        je laser_LBB41_42
laser_LBB41_45:
        cmp rsi, 383
        ja laser_LBB41_48
        lea r9d, [r12 + r8]
        cmp r9d, 383
        ja laser_LBB41_48
        movzx r9d, byte[rax + 2]
        movzx r10d, word[rax]
        shl r9d, 16
        or r9d, r10d
        mov dword[rdi + 4*r8 - 4], r9d
laser_LBB41_48:
        cmp rsi, 383
        ja laser_LBB41_44
        lea r9d, [r12 + r8]
        inc r9d
        cmp r9d, 383
        ja laser_LBB41_44
        movzx r9d, byte[rax + 5]
        movzx r10d, word[rax + 3]
        shl r9d, 16
        or r9d, r10d
        mov dword[rdi + 4*r8], r9d
        jmp laser_LBB41_44
        align 16, 0x90
laser_LBB41_51:
        mov byte[_ZL5dirty], 1
laser_LBB41_52:
        mov r15, qword[renderBox]
        xor ebx, ebx
        mov rdi, qword[rbp - 64]
        xor esi, esi
        call _Z6GetImg5Pointb
        mov rcx, qword[rbp - 48]
        neg rcx
        mov r14, qword[rbp - 168]
        imul r14, rcx
        imul rcx, qword[rbp - 104]
        lea rdx, [rcx + 23]
        lea rsi, [r14 + 23]
        jmp laser_LBB41_54
        align 16, 0x90
laser_LBB41_53:
        movsxd rdi, ecx
        inc ecx
        add ebx, 24
        cmp rdx, rdi
        jle laser_LBB41_60
laser_LBB41_54:
        mov edi, ebx
        mov r8, r14
        jmp laser_LBB41_56
        align 16, 0x90
laser_LBB41_55:
        inc edi
        cmp r8, rsi
        lea r8, [r8 + 1]
        jge laser_LBB41_53
laser_LBB41_56:
        mov r9d, ecx
        or r9d, r8d
        js laser_LBB41_55
        movsxd r9, dword[r15 + 8]
        cmp r8, r9
        jge laser_LBB41_55
        cmp ecx, dword[r15 + 12]
        jge laser_LBB41_55
        movsxd r10, edi
        lea r10, [r10 + 2*r10]
        mov r11, qword[r15]
        imul r9d, ecx
        add r9d, r8d
        lea r9, [r9 + 2*r9]
        movzx r13d, byte[rax + r10 + 2]
        mov byte[r11 + r9 + 2], r13b
        movzx r10d, word[rax + r10]
        mov word[r11 + r9], r10w
        jmp laser_LBB41_55
        align 16, 0x90
laser_LBB41_60:
        mov r15, qword[renderBox]
        mov rdi, qword[rbp - 80]
        xor esi, esi
        call _Z6GetImg5Pointb
        mov ecx, 24
        sub ecx, dword[rbp - 48]
        imul ecx, dword[rbp - 112]
        lea edx, [rcx + 23]
        mov rdi, qword[rbp - 160]
        lea rsi, [r14 + rdi]
        add rsi, 23
        add r14, rdi
        jmp laser_LBB41_62
        align 16, 0x90
laser_LBB41_61:
        add rax, 72
        cmp ecx, edx
        lea ecx, [rcx + 1]
        jge laser_LBB41_68
laser_LBB41_62:
        mov rdi, rax
        mov r8, r14
        jmp laser_LBB41_64
        align 16, 0x90
laser_LBB41_63:
        add rdi, 3
        cmp r8, rsi
        lea r8, [r8 + 1]
        jge laser_LBB41_61
laser_LBB41_64:
        mov r9d, ecx
        or r9d, r8d
        js laser_LBB41_63
        movsxd r9, dword[r15 + 8]
        cmp r8, r9
        jge laser_LBB41_63
        cmp ecx, dword[r15 + 12]
        jge laser_LBB41_63
        mov r10, qword[r15]
        imul r9d, ecx
        add r9d, r8d
        lea r9, [r9 + 2*r9]
        movzx r11d, byte[rdi + 2]
        mov byte[r10 + r9 + 2], r11b
        movzx r11d, word[rdi]
        mov word[r10 + r9], r11w
        jmp laser_LBB41_63
        align 16, 0x90
laser_LBB41_68:
        mov eax, dword[rbp - 52]
        cmp eax, 14
        jle laser_LBB41_74
        cmp eax, 16
        jle laser_LBB41_81
        cmp eax, 17
        je laser_LBB41_86
        cmp eax, 18
        je laser_LBB41_88
        cmp eax, 19
        jne laser_LBB41_91
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 3
        jmp laser_LBB41_89
        align 16, 0x90
laser_LBB41_74:
        cmp eax, 12
        jg laser_LBB41_78
        cmp eax, 5
        je laser_LBB41_84
        cmp eax, 12
        jne laser_LBB41_91
        mov rdi, qword[objGun]
        jmp laser_LBB41_89
        align 16, 0x90
laser_LBB41_78:
        cmp eax, 13
        je laser_LBB41_85
        cmp eax, 14
        jne laser_LBB41_91
        mov rdi, qword[objGun]
        xor esi, esi
        movss xmm0, dword[laser_LCPI41_2]
        jmp laser_LBB41_90
        align 16, 0x90
laser_LBB41_81:
        cmp eax, 15
        je laser_LBB41_87
        cmp eax, 16
        jne laser_LBB41_91
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 0
        jmp laser_LBB41_89
laser_LBB41_84:
        mov rdi, qword[objBox]
        jmp laser_LBB41_89
laser_LBB41_85:
        mov rdi, qword[objGun]
        xor esi, esi
        movss xmm0, dword[laser_LCPI41_0]
        jmp laser_LBB41_90
laser_LBB41_86:
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 1
        jmp laser_LBB41_89
laser_LBB41_87:
        mov rdi, qword[objGun]
        xor esi, esi
        movss xmm0, dword[laser_LCPI41_1]
        jmp laser_LBB41_90
laser_LBB41_88:
        mov rdi, qword[objMiniMirror]
        mov dword[rdi + 8], 2
        align 16, 0x90
laser_LBB41_89:
        xorps xmm0, xmm0
        xor esi, esi
laser_LBB41_90:
        call _ZN9CKosImage4DrawE5Pointf
laser_LBB41_91:
        mov rsi, qword[renderBox]
        mov rdi, qword[rsi]
        test rdi, rdi
        je laser_LBB41_112
        mov eax, dword[rsi + 12]
        test eax, eax
        mov rcx, qword[rbp - 176]
        jle laser_LBB41_111
        mov rdx, qword[rbp - 48]
        mov r8d, edx
        imul r8d, dword[rbp - 72]
        imul rdx, qword[rbp - 104]
        add rdx, qword[rbp - 120]
        mov qword[rbp - 216], rdx
        add r8d, dword[rbp - 88]
        mov esi, dword[rsi + 8]
        mov qword[rbp - 208], r8
        movsxd rdx, r8d
        shl rdx, 2
        mov qword[rbp - 200], rdx
        mov r9d, esi
        and r9d, 2147483646
        xor r10d, r10d
        jmp laser_LBB41_96
        align 16, 0x90
laser_LBB41_94:
        mov r8, rdi
laser_LBB41_95:
        inc r10
        add rcx, 1536
        mov rdi, r8
        cmp r10, rax
        je laser_LBB41_111
laser_LBB41_96:
        test esi, esi
        jle laser_LBB41_94
        mov rdx, qword[rbp - 216]
        lea r15, [r10 + rdx]
        mov r11, qword[frame]
        cmp esi, 1
        jne laser_LBB41_103
        mov rdx, rcx
        xor r14d, r14d
laser_LBB41_99:
        mov r8, rdi
        test sil, 1
        mov rcx, rdx
        je laser_LBB41_95
        lea r8, [rdi + 3]
        cmp r15, 383
        ja laser_LBB41_95
        mov rdx, qword[rbp - 208]
        lea ebx, [r14 + rdx]
        cmp ebx, 383
        ja laser_LBB41_95
        lea rbx, [r15 + 2*r15]
        shl rbx, 9
        add rbx, qword[rbp - 200]
        add r11, rbx
        movzx ebx, byte[rdi + 2]
        movzx edi, word[rdi]
        shl ebx, 16
        or ebx, edi
        mov dword[r11 + 4*r14], ebx
        jmp laser_LBB41_95
        align 16, 0x90
laser_LBB41_103:
        mov rdx, rcx
        lea rbx, [r11 + rcx]
        mov ecx, dword[rbp - 56]
        mov r8d, ecx
        xor r14d, r14d
        jmp laser_LBB41_105
        align 16, 0x90
laser_LBB41_104:
        add rdi, 6
        add r14, 2
        add r8d, 2
        cmp r9, r14
        je laser_LBB41_99
laser_LBB41_105:
        cmp r15, 383
        ja laser_LBB41_108
        cmp r8d, 383
        ja laser_LBB41_108
        movzx r13d, byte[rdi + 2]
        movzx ecx, word[rdi]
        shl r13d, 16
        or r13d, ecx
        mov dword[rbx + 4*r14], r13d
laser_LBB41_108:
        cmp r15, 383
        ja laser_LBB41_104
        lea ecx, [r8 + 1]
        cmp ecx, 383
        ja laser_LBB41_104
        movzx ecx, byte[rdi + 5]
        movzx r13d, word[rdi + 3]
        shl ecx, 16
        or ecx, r13d
        mov dword[rbx + 4*r14 + 4], ecx
        jmp laser_LBB41_104
        align 16, 0x90
laser_LBB41_111:
        mov byte[_ZL5dirty], 1
        jmp laser_LBB41_113
        align 16, 0x90
laser_LBB41_112:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB41_114
laser_LBB41_113:
        mov edi, 384
        mov esi, 384
        call present
laser_LBB41_114:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB41_10
        call message
        jmp laser_LBB41_10
laser_LBB41_116:
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 80]
        mov edx, dword[rbp - 52]
        call _Z11MoveElement5PointS_i
        mov al, 1
laser_LBB41_117:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
laser_LCPI42_0:
        dd 0x40600000
laser_LCPI42_1:
        dd 0x43870000
        align 4
laser_LCPI42_2:
        dd 0x40600000
        dd 0xc0600000
        align 16, 0x90
_Z11player_move5Pointf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rax, rdi
        shr rax, 32
        mov ecx, dword[player]
        mov esi, ecx
        xor esi, edi
        mov edx, dword[player+4]
        mov r8d, edx
        xor r8d, eax
        or r8d, esi
        jne laser_LBB42_50
        mov r8d, dword[player+12]
        lea ecx, [r8 + rax]
        cmp ecx, 15
        jg laser_LBB42_118
        mov r11d, dword[player+8]
        lea esi, [r11 + rdi]
        cmp esi, 15
        jg laser_LBB42_118
        mov rdx, -9223372034707292160
        mov r9, rcx
        shl r9, 32
        or r9, rsi
        and r9, rdx
        jne laser_LBB42_118
        and esi, 2147483647
        lea r9, [rcx + 2*rcx]
        shl r9, 4
        lea rcx, [level]
        add r9, rcx
        lea r10, [rsi + 2*rsi]
        movzx esi, byte[r9 + r10 + 1]
        test sil, sil
        jne laser_LBB42_6
        movzx esi, byte[r9 + r10]
laser_LBB42_6:
        movzx esi, sil
        cmp esi, 10
        jle laser_LBB42_7
        cmp esi, 22
        ja laser_LBB42_19
        mov r9d, 61440
        bt r9d, esi
        jb laser_LBB42_11
        mov r9d, 983040
        bt r9d, esi
        jae laser_LBB42_27
        lea r8d, [r8 + 2*rax]
        cmp r8d, 15
        jg laser_LBB42_118
        lea r10d, [r11 + 2*rdi]
        cmp r10d, 15
        jg laser_LBB42_118
        mov r9, r8
        shl r9, 32
        or r9, r10
        and r9, rdx
        jne laser_LBB42_118
        and r10d, 2147483647
        lea rdx, [r8 + 2*r8]
        shl rdx, 4
        add rcx, rdx
        lea r8, [r10 + 2*r10]
        movzx edx, byte[rcx + r8 + 1]
        test dl, dl
        jne laser_LBB42_33
        movzx edx, byte[rcx + r8]
laser_LBB42_33:
        cmp dl, 25
        ja laser_LBB42_118
        movzx ecx, dl
        mov edx, 58720262
        bt edx, ecx
        jae laser_LBB42_118
        cmp esi, 17
        jg laser_LBB42_44
        cmp esi, 16
        jne laser_LBB42_41
        test rax, rax
        sete cl
        cmp edi, 1
        jmp laser_LBB42_38
laser_LBB42_50:
        neg eax
        mov esi, edi
        neg esi
        xor ecx, esi
        xor edx, eax
        or edx, ecx
        movss dword[rbp - 68], xmm0
        mov qword[rbp - 80], rdi
        jne laser_LBB42_52
        mov dword[rbp - 44], 47
        movss xmm0, dword[laser_LCPI42_0]
        movss dword[rbp - 48], xmm0
        jmp laser_LBB42_59
laser_LBB42_52:
        movss xmm2, dword[player+16]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne laser_LBB42_54
        jp laser_LBB42_54
        ucomiss xmm2, dword[laser_LCPI42_1]
        jne laser_LBB42_54
        jnp laser_LBB42_56
laser_LBB42_54:
        ucomiss xmm0, dword[laser_LCPI42_1]
        jne laser_LBB42_57
        jp laser_LBB42_57
        ucomiss xmm2, xmm1
        jne laser_LBB42_57
        jp laser_LBB42_57
laser_LBB42_56:
        cmpeqss xmm2, xmm1
        movd eax, xmm2
        and eax, 1
        jmp laser_LBB42_58
laser_LBB42_7:
        cmp esi, 5
        jg laser_LBB42_117
        cmp esi, 2
        jb laser_LBB42_118
        lea r9d, [rsi - 3]
        cmp r9d, 2
        jb laser_LBB42_118
        cmp esi, 5
        jne laser_LBB42_49
laser_LBB42_11:
        lea eax, [r8 + 2*rax]
        cmp eax, 15
        jg laser_LBB42_118
        lea r9d, [r11 + 2*rdi]
        cmp r9d, 15
        jg laser_LBB42_118
        mov r8, rax
        shl r8, 32
        or r8, r9
        and r8, rdx
        jne laser_LBB42_118
        and r9d, 2147483647
        lea rax, [rax + 2*rax]
        shl rax, 4
        add rcx, rax
        lea rdx, [r9 + 2*r9]
        movzx eax, byte[rcx + rdx + 1]
        test al, al
        jne laser_LBB42_16
        movzx eax, byte[rcx + rdx]
laser_LBB42_16:
        cmp al, 25
        ja laser_LBB42_118
        movzx eax, al
        mov ecx, 58720262
        bt ecx, eax
        jae laser_LBB42_118
laser_LBB42_47:
        jmp laser_LBB42_48
laser_LBB42_57:
        xor eax, eax
        ucomiss xmm2, xmm0
        seta al
laser_LBB42_58:
        lea rcx, [laser_LCPI42_2]
        movss xmm0, dword[rcx + 4*rax]
        movss dword[rbp - 48], xmm0
        mov dword[rbp - 44], 23
laser_LBB42_59:
        mov r14d, 1
        jmp laser_LBB42_60
        align 16, 0x90
laser_LBB42_116:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 1
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        inc r14d
        cmp r14d, dword[rbp - 44]
        je laser_LBB42_72
laser_LBB42_60:
        movss xmm0, dword[player+16]
        addss xmm0, dword[rbp - 48]
        movss dword[player+16], xmm0
        mov rbx, qword[renderPlayer]
        mov rdi, qword[player+8]
        xor esi, esi
        call _Z6GetImg5Pointb
        xor ecx, ecx
        jmp laser_LBB42_61
        align 16, 0x90
laser_LBB42_66:
        inc ecx
        add rax, 72
        cmp ecx, 24
        je laser_LBB42_67
laser_LBB42_61:
        mov rdx, rax
        xor esi, esi
        jmp laser_LBB42_62
        align 16, 0x90
laser_LBB42_65:
        inc rsi
        add rdx, 3
        cmp rsi, 24
        je laser_LBB42_66
laser_LBB42_62:
        movsxd rdi, dword[rbx + 8]
        cmp rsi, rdi
        jge laser_LBB42_65
        cmp ecx, dword[rbx + 12]
        jge laser_LBB42_65
        mov r8, qword[rbx]
        imul edi, ecx
        add edi, esi
        lea rdi, [rdi + 2*rdi]
        movzx r9d, byte[rdx + 2]
        mov byte[r8 + rdi + 2], r9b
        movzx r9d, word[rdx]
        mov word[r8 + rdi], r9w
        jmp laser_LBB42_65
        align 16, 0x90
laser_LBB42_67:
        mov rdi, qword[objPlayer]
        movss xmm0, dword[player+16]
        xor esi, esi
        call _ZN9CKosImage4DrawE5Pointf
        mov rcx, qword[renderPlayer]
        mov rsi, qword[rcx]
        test rsi, rsi
        je laser_LBB42_112
        mov dword[rbp - 72], r14d
        mov eax, dword[rcx + 12]
        test eax, eax
        jle laser_LBB42_105
        mov edx, dword[player+8]
        shl edx, 3
        lea r8d, [rdx + 2*rdx]
        mov edx, dword[player+12]
        shl edx, 3
        lea edi, [rdx + 2*rdx]
        mov edx, dword[rcx + 8]
        movsxd rdi, edi
        mov qword[rbp - 56], r8
        movsxd r8, r8d
        mov r9d, edx
        and r9d, 2147483646
        lea rcx, [rdi + 2*rdi]
        shl rcx, 9
        lea r10, [rcx + 4*r8]
        add r10, 4
        shl r8, 2
        mov qword[rbp - 64], r8
        xor r11d, r11d
        jmp laser_LBB42_70
        align 16, 0x90
laser_LBB42_71:
        mov rcx, rsi
laser_LBB42_104:
        inc r11
        add r10, 1536
        mov rsi, rcx
        cmp r11, rax
        je laser_LBB42_105
laser_LBB42_70:
        test edx, edx
        jle laser_LBB42_71
        lea rbx, [r11 + rdi]
        mov r12, qword[frame]
        cmp edx, 1
        jne laser_LBB42_106
        xor r13d, r13d
laser_LBB42_100:
        mov rcx, rsi
        test dl, 1
        je laser_LBB42_104
        lea rcx, [rsi + 3]
        cmp rbx, 383
        ja laser_LBB42_104
        mov r8, qword[rbp - 56]
        lea r14d, [r8 + r13]
        cmp r14d, 383
        ja laser_LBB42_104
        lea rbx, [rbx + 2*rbx]
        shl rbx, 9
        add rbx, qword[rbp - 64]
        add r12, rbx
        movzx ebx, byte[rsi + 2]
        movzx esi, word[rsi]
        shl ebx, 16
        or ebx, esi
        mov dword[r12 + 4*r13], ebx
        jmp laser_LBB42_104
        align 16, 0x90
laser_LBB42_106:
        lea r14, [r12 + r10]
        mov rcx, qword[rbp - 56]
        xor r13d, r13d
        jmp laser_LBB42_107
        align 16, 0x90
laser_LBB42_111:
        add rsi, 6
        add r13, 2
        add ecx, 2
        cmp r9, r13
        je laser_LBB42_100
laser_LBB42_107:
        cmp rbx, 384
        setae r15b
        cmp ecx, 384
        setae r8b
        or r8b, r15b
        jne laser_LBB42_109
        movzx r8d, byte[rsi + 2]
        movzx r15d, word[rsi]
        shl r8d, 16
        or r8d, r15d
        mov dword[r14 + 4*r13 - 4], r8d
laser_LBB42_109:
        cmp rbx, 384
        setae r8b
        lea r15d, [rcx + 1]
        cmp r15d, 384
        setae r15b
        or r15b, r8b
        jne laser_LBB42_111
        movzx r8d, byte[rsi + 5]
        movzx r15d, word[rsi + 3]
        shl r8d, 16
        or r8d, r15d
        mov dword[r14 + 4*r13], r8d
        jmp laser_LBB42_111
        align 16, 0x90
laser_LBB42_105:
        mov byte[_ZL5dirty], 1
        mov r14d, dword[rbp - 72]
        jmp laser_LBB42_113
        align 16, 0x90
laser_LBB42_112:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB42_114
laser_LBB42_113:
        mov edi, 384
        mov esi, 384
        call present
laser_LBB42_114:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB42_116
        call message
        jmp laser_LBB42_116
laser_LBB42_72:
        mov rax, qword[rbp - 80]
        mov qword[player], rax
        movss xmm0, dword[rbp - 68]
        movss dword[player+16], xmm0
        mov rbx, qword[renderPlayer]
        mov rdi, qword[player+8]
        xor r14d, r14d
        xor esi, esi
        call _Z6GetImg5Pointb
        jmp laser_LBB42_73
        align 16, 0x90
laser_LBB42_78:
        inc r14d
        add rax, 72
        cmp r14d, 24
        je laser_LBB42_79
laser_LBB42_73:
        mov rcx, rax
        xor edx, edx
        jmp laser_LBB42_74
        align 16, 0x90
laser_LBB42_77:
        inc rdx
        add rcx, 3
        cmp rdx, 24
        je laser_LBB42_78
laser_LBB42_74:
        movsxd rsi, dword[rbx + 8]
        cmp rdx, rsi
        jge laser_LBB42_77
        cmp r14d, dword[rbx + 12]
        jge laser_LBB42_77
        mov rdi, qword[rbx]
        imul esi, r14d
        add esi, edx
        lea rsi, [rsi + 2*rsi]
        movzx r8d, byte[rcx + 2]
        mov byte[rdi + rsi + 2], r8b
        movzx r8d, word[rcx]
        mov word[rdi + rsi], r8w
        jmp laser_LBB42_77
laser_LBB42_79:
        mov rdi, qword[objPlayer]
        movss xmm0, dword[player+16]
        xor esi, esi
        call _ZN9CKosImage4DrawE5Pointf
        mov rdx, qword[renderPlayer]
        mov rsi, qword[rdx]
        test rsi, rsi
        je laser_LBB42_118
        mov eax, dword[rdx + 12]
        test eax, eax
        jle laser_LBB42_91
        mov ecx, dword[player+8]
        shl ecx, 3
        lea ecx, [rcx + 2*rcx]
        mov edi, dword[player+12]
        shl edi, 3
        lea edi, [rdi + 2*rdi]
        mov edx, dword[rdx + 8]
        movsxd rdi, edi
        mov qword[rbp - 56], rcx
        movsxd rcx, ecx
        mov r9d, edx
        and r9d, 2147483646
        lea r10, [rdi + 2*rdi]
        shl r10, 9
        lea r10, [r10 + 4*rcx]
        add r10, 4
        shl rcx, 2
        mov qword[rbp - 64], rcx
        xor r11d, r11d
        jmp laser_LBB42_82
        align 16, 0x90
laser_LBB42_83:
        mov r12, rsi
laser_LBB42_90:
        inc r11
        add r10, 1536
        mov rsi, r12
        cmp r11, rax
        je laser_LBB42_91
laser_LBB42_82:
        test edx, edx
        jle laser_LBB42_83
        lea r15, [r11 + rdi]
        mov rbx, qword[frame]
        cmp edx, 1
        jne laser_LBB42_92
        xor r14d, r14d
laser_LBB42_86:
        mov r12, rsi
        test dl, 1
        je laser_LBB42_90
        lea r12, [rsi + 3]
        cmp r15, 383
        ja laser_LBB42_90
        mov rcx, qword[rbp - 56]
        lea r13d, [rcx + r14]
        cmp r13d, 383
        ja laser_LBB42_90
        lea r15, [r15 + 2*r15]
        shl r15, 9
        add r15, qword[rbp - 64]
        add rbx, r15
        movzx r15d, byte[rsi + 2]
        movzx esi, word[rsi]
        shl r15d, 16
        or r15d, esi
        mov dword[rbx + 4*r14], r15d
        jmp laser_LBB42_90
        align 16, 0x90
laser_LBB42_92:
        lea r12, [rbx + r10]
        mov r13, qword[rbp - 56]
        xor r14d, r14d
        jmp laser_LBB42_93
        align 16, 0x90
laser_LBB42_97:
        add rsi, 6
        add r14, 2
        add r13d, 2
        cmp r9, r14
        je laser_LBB42_86
laser_LBB42_93:
        cmp r15, 384
        setae r8b
        cmp r13d, 384
        setae cl
        or cl, r8b
        jne laser_LBB42_95
        movzx ecx, byte[rsi + 2]
        movzx r8d, word[rsi]
        shl ecx, 16
        or ecx, r8d
        mov dword[r12 + 4*r14 - 4], ecx
laser_LBB42_95:
        cmp r15, 384
        setae cl
        lea r8d, [r13 + 1]
        cmp r8d, 384
        setae r8b
        or r8b, cl
        jne laser_LBB42_97
        movzx ecx, byte[rsi + 5]
        movzx r8d, word[rsi + 3]
        shl ecx, 16
        or ecx, r8d
        mov dword[r12 + 4*r14], ecx
        jmp laser_LBB42_97
laser_LBB42_91:
        mov byte[_ZL5dirty], 1
laser_LBB42_118:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
laser_LBB42_117:
        add esi, -6
        cmp esi, 4
        jb laser_LBB42_118
        jmp laser_LBB42_49
laser_LBB42_27:
        mov eax, 7340032
        bt eax, esi
        jb laser_LBB42_118
laser_LBB42_19:
        cmp esi, 11
        jne laser_LBB42_49
        mov dword[gameStatus], 1
        mov dword[gameMode], 4
        call _Z11draw_windowv
        cmp byte[_ZL5dirty], 1
        jne laser_LBB42_22
        mov edi, 384
        mov esi, 384
        call present
laser_LBB42_22:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB42_24
        call message
laser_LBB42_24:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 40
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11draw_windowv
laser_LBB42_49:
        mov esi, -1
laser_LBB42_48:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z9animation5Pointfi
laser_LBB42_44:
        cmp esi, 18
        jne laser_LBB42_45
        test rax, rax
        sete cl
        cmp edi, -1
        sete dl
        test cl, dl
        jne laser_LBB42_47
        test edi, edi
        sete cl
        cmp eax, -1
        jmp laser_LBB42_40
laser_LBB42_41:
        test rax, rax
        sete cl
        cmp edi, -1
laser_LBB42_38:
        sete dl
        test cl, dl
        jne laser_LBB42_47
        test edi, edi
        sete cl
        cmp eax, 1
laser_LBB42_40:
        sete al
        test cl, al
        jne laser_LBB42_47
        jmp laser_LBB42_118
laser_LBB42_45:
        test rax, rax
        sete cl
        cmp edi, 1
        sete dl
        test cl, dl
        jne laser_LBB42_47
        test edi, edi
        setne cl
        cmp eax, -1
        setne al
        or al, cl
        je laser_LBB42_47
        jmp laser_LBB42_118
        align 4
laser_LCPI43_0:
        dd 0x43340000
laser_LCPI43_1:
        dd 0x42b40000
laser_LCPI43_2:
        dd 0x43870000
        align 16, 0x90
_Z9key_pressi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[gameMode]
        cmp eax, 1
        jg laser_LBB43_9
        test eax, eax
        je laser_LBB43_14
        cmp eax, 1
        jne laser_LBB43_107
        cmp edi, 27
        mov ebx, edi
        jne laser_LBB43_24
        mov dword[gameMode], 0
        call _Z11draw_windowv
        cmp byte[_ZL5dirty], 1
        jne laser_LBB43_6
        mov edi, 384
        mov esi, 384
        call present
laser_LBB43_6:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB43_8
        call message
laser_LBB43_8:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 40
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp laser_LBB43_70
laser_LBB43_9:
        cmp eax, 2
        je laser_LBB43_18
        cmp eax, 4
        jne laser_LBB43_107
        cmp edi, 31
        jg laser_LBB43_26
        cmp edi, 13
        je laser_LBB43_43
        cmp edi, 27
        je laser_LBB43_23
        jmp laser_LBB43_107
laser_LBB43_14:
        cmp edi, 13
        je laser_LBB43_23
        cmp edi, 32
        je laser_LBB43_23
        cmp edi, 27
        jne laser_LBB43_107
        call _Z11kos_ExitAppv
laser_LBB43_18:
        cmp edi, 114
        jle laser_LBB43_39
        cmp edi, 176
        jg laser_LBB43_47
        cmp edi, 115
        je laser_LBB43_62
        cmp edi, 119
        je laser_LBB43_50
        cmp edi, 176
        je laser_LBB43_58
        jmp laser_LBB43_107
laser_LBB43_23:
        mov dword[gameMode], 1
        jmp laser_LBB43_98
laser_LBB43_24:
        mov ecx, dword[levelPage]
        test ecx, ecx
        setle al
        cmp edi, 183
        setne dl
        or dl, al
        jne laser_LBB43_52
        add dword[levelIndex], -30
        jmp laser_LBB43_69
laser_LBB43_26:
        cmp edi, 32
        je laser_LBB43_43
        cmp edi, 114
        jne laser_LBB43_107
        movsxd rax, dword[levelIndex]
        test rax, rax
        js laser_LBB43_97
        cmp eax, dword[levelCount]
        jge laser_LBB43_97
        mov rcx, -4294967296
        shl rax, 8
        add rax, qword[levels]
        mov rdx, 4294967296
        lea rsi, [level]
        xor edi, edi
        xor r8d, r8d
        jmp laser_LBB43_32
        align 16, 0x90
laser_LBB43_31:
        inc r8
        add rdi, rdx
        add rsi, 48
        add rax, 16
        cmp r8, 16
        je laser_LBB43_96
laser_LBB43_32:
        mov r9, rsi
        xor r10d, r10d
        jmp laser_LBB43_35
        align 16, 0x90
laser_LBB43_33:
        mov byte[r9], 2
        movzx r11d, byte[rax + r10]
        mov byte[r9 + 1], r11b
laser_LBB43_34:
        inc r10
        add r9, 3
        cmp r10, 16
        je laser_LBB43_31
laser_LBB43_35:
        movzx r11d, byte[rax + r10]
        mov byte[r9], r11b
        mov word[r9 + 1], 0
        movzx r11d, byte[rax + r10]
        lea ebx, [r11 - 12]
        cmp ebx, 8
        jb laser_LBB43_33
        cmp r11d, 10
        je laser_LBB43_38
        cmp r11d, 5
        je laser_LBB43_33
        jmp laser_LBB43_34
laser_LBB43_38:
        lea r11, [rdi + r10]
        mov qword[player], rcx
        mov qword[player+8], r11
        mov dword[player+16], 1132920832
        mov byte[r9], 2
        jmp laser_LBB43_34
laser_LBB43_39:
        cmp edi, 31
        jle laser_LBB43_55
        cmp edi, 32
        je laser_LBB43_106
        cmp edi, 97
        je laser_LBB43_58
        cmp edi, 100
        je laser_LBB43_60
        jmp laser_LBB43_107
laser_LBB43_43:
        mov eax, dword[gameStatus]
        test eax, eax
        je laser_LBB43_97
        cmp eax, 1
        jne laser_LBB43_107
        mov edi, dword[levelIndex]
        mov eax, dword[levelCount]
        dec eax
        cmp edi, eax
        jge laser_LBB43_107
        inc edi
        call _Z9openLeveli
        jmp laser_LBB43_97
laser_LBB43_47:
        cmp edi, 177
        je laser_LBB43_62
        cmp edi, 179
        je laser_LBB43_60
        cmp edi, 178
        jne laser_LBB43_107
laser_LBB43_50:
        cmp dword[gameStatus], 0
        jne laser_LBB43_107
        mov rdi, -4294967296
        movss xmm0, dword[laser_LCPI43_2]
        jmp laser_LBB43_64
laser_LBB43_52:
        mov eax, dword[levelCount]
        cmp edi, 184
        jne laser_LBB43_65
        lea edx, [rax - 1]
        movsxd rsi, edx
        imul rsi, rsi, -2004318071
        shr rsi, 32
        add esi, eax
        dec esi
        mov r8d, esi
        shr r8d, 31
        sar esi, 4
        add esi, r8d
        cmp ecx, esi
        jge laser_LBB43_65
        mov eax, dword[levelIndex]
        add eax, 30
        cmp eax, edx
        cmovge eax, edx
        mov dword[levelIndex], eax
        jmp laser_LBB43_69
laser_LBB43_55:
        cmp edi, 13
        je laser_LBB43_103
        cmp edi, 27
        jne laser_LBB43_107
        mov edi, 4
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z7SetModei
laser_LBB43_58:
        cmp dword[gameStatus], 0
        jne laser_LBB43_107
        mov rdi, 4294967296
        dec rdi
        movss xmm0, dword[laser_LCPI43_0]
        jmp laser_LBB43_64
laser_LBB43_60:
        cmp dword[gameStatus], 0
        jne laser_LBB43_107
        mov edi, 1
        xorps xmm0, xmm0
        jmp laser_LBB43_64
laser_LBB43_62:
        cmp dword[gameStatus], 0
        jne laser_LBB43_107
        mov rdi, 4294967296
        movss xmm0, dword[laser_LCPI43_1]
laser_LBB43_64:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z11player_move5Pointf
laser_LBB43_65:
        cmp edi, 179
        je laser_LBB43_67
        cmp edi, 100
        jne laser_LBB43_71
laser_LBB43_67:
        mov ecx, dword[levelIndex]
        inc ecx
        cmp ecx, eax
        jge laser_LBB43_71
        mov dword[levelIndex], ecx
laser_LBB43_69:
        call _Z11draw_windowv
laser_LBB43_70:
        mov edi, ebx
laser_LBB43_71:
        cmp edi, 176
        sete al
        cmp edi, 97
        sete cl
        or cl, al
        mov eax, dword[levelIndex]
        test eax, eax
        setg dl
        and dl, cl
        cmp dl, 1
        jne laser_LBB43_73
        dec eax
        mov dword[levelIndex], eax
        call _Z11draw_windowv
        mov edi, ebx
laser_LBB43_73:
        cmp edi, 118
        jg laser_LBB43_77
        cmp edi, 13
        je laser_LBB43_85
        cmp edi, 32
        je laser_LBB43_85
        cmp edi, 115
        je laser_LBB43_83
        jmp laser_LBB43_107
laser_LBB43_77:
        cmp edi, 178
        je laser_LBB43_80
        cmp edi, 177
        je laser_LBB43_83
        cmp edi, 119
        jne laser_LBB43_107
laser_LBB43_80:
        mov eax, dword[levelIndex]
        cmp eax, 6
        jl laser_LBB43_82
        add eax, -6
        mov dword[levelIndex], eax
        call _Z11draw_windowv
        mov edi, ebx
laser_LBB43_82:
        cmp edi, 177
        jne laser_LBB43_107
laser_LBB43_83:
        mov eax, dword[levelIndex]
        add eax, 6
        cmp eax, dword[levelCount]
        jge laser_LBB43_107
        mov dword[levelIndex], eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z11draw_windowv
laser_LBB43_85:
        movsxd rax, dword[levelIndex]
        test rax, rax
        js laser_LBB43_97
        cmp eax, dword[levelCount]
        jge laser_LBB43_97
        mov rcx, -4294967296
        shl rax, 8
        add rax, qword[levels]
        mov rdx, 4294967296
        lea rsi, [level]
        xor edi, edi
        xor r8d, r8d
        jmp laser_LBB43_89
        align 16, 0x90
laser_LBB43_88:
        inc r8
        add rdi, rdx
        add rsi, 48
        add rax, 16
        cmp r8, 16
        je laser_LBB43_96
laser_LBB43_89:
        mov r9, rsi
        xor r10d, r10d
        jmp laser_LBB43_92
        align 16, 0x90
laser_LBB43_90:
        mov byte[r9], 2
        movzx r11d, byte[rax + r10]
        mov byte[r9 + 1], r11b
laser_LBB43_91:
        inc r10
        add r9, 3
        cmp r10, 16
        je laser_LBB43_88
laser_LBB43_92:
        movzx r11d, byte[rax + r10]
        mov byte[r9], r11b
        mov word[r9 + 1], 0
        movzx r11d, byte[rax + r10]
        lea ebx, [r11 - 12]
        cmp ebx, 8
        jb laser_LBB43_90
        cmp r11d, 10
        je laser_LBB43_95
        cmp r11d, 5
        je laser_LBB43_90
        jmp laser_LBB43_91
laser_LBB43_95:
        lea r11, [rdi + r10]
        mov qword[player], rcx
        mov qword[player+8], r11
        mov dword[player+16], 1132920832
        mov byte[r9], 2
        jmp laser_LBB43_91
laser_LBB43_96:
        mov dword[gameStatus], 0
        call _Z11draw_windowv
laser_LBB43_97:
        mov dword[gameMode], 2
laser_LBB43_98:
        call _Z11draw_windowv
        cmp byte[_ZL5dirty], 1
        jne laser_LBB43_100
        mov edi, 384
        mov esi, 384
        call present
laser_LBB43_100:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB43_102
        call message
laser_LBB43_102:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 40
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
laser_LBB43_103:
        mov eax, dword[gameStatus]
        cmp eax, 2
        je laser_LBB43_109
        cmp eax, 1
        jne laser_LBB43_107
        mov edi, dword[levelIndex]
        inc edi
        jmp laser_LBB43_110
laser_LBB43_106:
        cmp dword[gameStatus], 0
        je laser_LBB43_108
laser_LBB43_107:
        add rsp, 8
        pop rbx
        pop rbp
        ret
laser_LBB43_108:
        mov rdi, qword[player+8]
        mov rsi, qword[player]
        mov edx, 65280
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z5Laser5PointS_3RGB
laser_LBB43_109:
        mov edi, dword[levelIndex]
laser_LBB43_110:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z9openLeveli
        align 16, 0x90
_Z9openLeveli:
        test edi, edi
        js laser_LBB44_12
        cmp edi, dword[levelCount]
        jge laser_LBB44_12
        push rbp
        mov rbp, rsp
        push rbx
        mov dword[levelIndex], edi
        mov eax, edi
        shl rax, 8
        add rax, qword[levels]
        lea rcx, [level]
        xor edx, edx
        mov rsi, 4294967296
        mov rdi, -4294967296
        xor r8d, r8d
        jmp laser_LBB44_3
        align 16, 0x90
laser_LBB44_8:
        inc r8
        add rax, 16
        add rcx, 48
        add rdx, rsi
        cmp r8, 16
        je laser_LBB44_9
laser_LBB44_3:
        mov r9, rcx
        xor r10d, r10d
        jmp laser_LBB44_4
        align 16, 0x90
laser_LBB44_7:
        mov byte[r9], 2
        movzx r11d, byte[rax + r10]
        mov byte[r9 + 1], r11b
laser_LBB44_11:
        inc r10
        add r9, 3
        cmp r10, 16
        je laser_LBB44_8
laser_LBB44_4:
        movzx r11d, byte[rax + r10]
        mov byte[r9], r11b
        mov word[r9 + 1], 0
        movzx r11d, byte[rax + r10]
        lea ebx, [r11 - 12]
        cmp ebx, 8
        jb laser_LBB44_7
        cmp r11d, 10
        je laser_LBB44_10
        cmp r11d, 5
        je laser_LBB44_7
        jmp laser_LBB44_11
laser_LBB44_10:
        lea r11, [rdx + r10]
        mov qword[player], rdi
        mov qword[player+8], r11
        mov dword[player+16], 1132920832
        mov byte[r9], 2
        jmp laser_LBB44_11
laser_LBB44_12:
        ret
laser_LBB44_9:
        mov dword[gameStatus], 0
        pop rbx
        pop rbp
        jmp _Z11draw_windowv
        align 16, 0x90
_Z10MousePressi5Point:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov eax, dword[gameMode]
        cmp eax, 4
        je laser_LBB45_49
        cmp eax, 1
        je laser_LBB45_13
        test eax, eax
        jne laser_LBB45_70
        mov rdx, qword[ToGame]
        mov rax, qword[ToGame+8]
        mov rbx, rsi
        shr rbx, 32
        mov rcx, rdx
        shr rcx, 32
        cmp esi, edx
        setg dil
        cmp ebx, ecx
        setg r8b
        and r8b, dil
        add edx, eax
        cmp edx, esi
        setg dl
        and dl, r8b
        cmp dl, 1
        jne laser_LBB45_10
        shr rax, 32
        add eax, ecx
        cmp eax, ebx
        jle laser_LBB45_10
        mov r14, rsi
        mov dword[gameMode], 1
        call _Z11draw_windowv
        cmp byte[_ZL5dirty], 1
        jne laser_LBB45_7
        mov edi, 384
        mov esi, 384
        call present
laser_LBB45_7:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB45_9
        call message
laser_LBB45_9:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 40
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, r14
laser_LBB45_10:
        mov rdx, qword[ToExit]
        mov rax, qword[ToExit+8]
        mov rcx, rdx
        shr rcx, 32
        cmp esi, edx
        setg dil
        cmp ebx, ecx
        setg r8b
        and r8b, dil
        add edx, eax
        cmp edx, esi
        setg dl
        and dl, r8b
        cmp dl, 1
        jne laser_LBB45_70
        shr rax, 32
        add eax, ecx
        cmp eax, ebx
        jle laser_LBB45_70
        call _Z11kos_ExitAppv
laser_LBB45_13:
        mov rdi, qword[ToExit]
        mov rcx, qword[ToExit+8]
        mov rax, rsi
        shr rax, 32
        mov rdx, rdi
        shr rdx, 32
        cmp esi, edi
        setg r8b
        cmp eax, edx
        setg r9b
        and r9b, r8b
        add edi, ecx
        cmp edi, esi
        setg dil
        and dil, r9b
        cmp dil, 1
        jne laser_LBB45_21
        shr rcx, 32
        add ecx, edx
        cmp ecx, eax
        jle laser_LBB45_21
        mov dword[gameMode], 0
        jmp laser_LBB45_16
laser_LBB45_49:
        mov rax, rsi
        shr rax, 32
        cmp eax, 319
        setge dl
        lea ecx, [rsi - 78]
        cmp ecx, 228
        setb dil
        cmp rax, 375
        setb r8b
        and r8b, dil
        and r8b, dl
        cmp r8b, 1
        jne laser_LBB45_51
        mov dword[gameMode], 1
        jmp laser_LBB45_16
laser_LBB45_21:
        mov edi, dword[levelPage]
        test edi, edi
        jle laser_LBB45_25
        cmp eax, 319
        setge cl
        lea edx, [rsi - 10]
        cmp edx, 56
        setb dl
        cmp eax, 375
        setb r8b
        and r8b, dl
        and r8b, cl
        cmp r8b, 1
        jne laser_LBB45_25
        add dword[levelIndex], -30
        jmp laser_LBB45_24
laser_LBB45_25:
        mov edx, dword[levelCount]
        lea ecx, [rdx - 1]
        movsxd r8, ecx
        imul r8, r8, -2004318071
        shr r8, 32
        add r8d, edx
        dec r8d
        mov r9d, r8d
        shr r9d, 31
        sar r8d, 4
        add r8d, r9d
        cmp edi, r8d
        jge laser_LBB45_28
        cmp eax, 319
        setge dil
        lea r8d, [rsi - 71]
        cmp r8d, 56
        setb r8b
        cmp eax, 375
        setb r9b
        and r9b, r8b
        and r9b, dil
        cmp r9b, 1
        jne laser_LBB45_28
        mov eax, dword[levelIndex]
        add eax, 30
        cmp eax, ecx
        cmovge eax, ecx
        mov dword[levelIndex], eax
laser_LBB45_24:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z11draw_windowv
laser_LBB45_51:
        cmp ecx, 228
        setb dl
        cmp eax, 256
        setge dil
        shr rsi, 35
        cmp esi, 39
        setb sil
        and sil, dl
        and sil, dil
        cmp sil, 1
        jne laser_LBB45_63
        movsxd rax, dword[levelIndex]
        test rax, rax
        js laser_LBB45_46
        cmp eax, dword[levelCount]
        jge laser_LBB45_46
        mov rcx, -4294967296
        shl rax, 8
        add rax, qword[levels]
        mov rdx, 4294967296
        lea rsi, [level]
        xor edi, edi
        xor r8d, r8d
        jmp laser_LBB45_55
        align 16, 0x90
laser_LBB45_62:
        inc r8
        add rdi, rdx
        add rsi, 48
        add rax, 16
        cmp r8, 16
        je laser_LBB45_45
laser_LBB45_55:
        mov r9, rsi
        xor r10d, r10d
        jmp laser_LBB45_56
        align 16, 0x90
laser_LBB45_59:
        mov byte[r9], 2
        movzx r11d, byte[rax + r10]
        mov byte[r9 + 1], r11b
laser_LBB45_61:
        inc r10
        add r9, 3
        cmp r10, 16
        je laser_LBB45_62
laser_LBB45_56:
        movzx r11d, byte[rax + r10]
        mov byte[r9], r11b
        mov word[r9 + 1], 0
        movzx r11d, byte[rax + r10]
        lea ebx, [r11 - 12]
        cmp ebx, 8
        jb laser_LBB45_59
        cmp r11d, 10
        je laser_LBB45_60
        cmp r11d, 5
        je laser_LBB45_59
        jmp laser_LBB45_61
laser_LBB45_60:
        lea r11, [rdi + r10]
        mov qword[player], rcx
        mov qword[player+8], r11
        mov dword[player+16], 1132920832
        mov byte[r9], 2
        jmp laser_LBB45_61
laser_LBB45_28:
        movsxd rdi, dword[levelIndex]
        imul rcx, rdi, -2004318071
        shr rcx, 32
        add ecx, edi
        mov edi, ecx
        shr edi, 31
        sar ecx, 4
        add ecx, edi
        mov dword[levelPage], ecx
        lea edi, [rcx + rcx]
        shl ecx, 5
        sub ecx, edi
        lea edi, [rcx + 30]
        cmp edx, edi
        cmovl edi, edx
        mov edx, ecx
        sub edx, edi
        jge laser_LBB45_70
        lea r8d, [rsi - 12]
        cmp r8d, 50
        setb r8b
        lea r9d, [rax - 12]
        cmp r9d, 49
        setb r9b
        test r8b, r9b
        je laser_LBB45_31
        mov r11d, ecx
        jmp laser_LBB45_37
laser_LBB45_63:
        cmp ecx, 228
        setb cl
        cmp eax, 193
        setge dl
        cmp eax, 249
        setb al
        and al, cl
        and al, dl
        cmp al, 1
        jne laser_LBB45_70
        mov eax, dword[gameStatus]
        test eax, eax
        je laser_LBB45_68
        cmp eax, 1
        jne laser_LBB45_70
        mov edi, dword[levelIndex]
        mov eax, dword[levelCount]
        dec eax
        cmp edi, eax
        jge laser_LBB45_70
        inc edi
        call _Z9openLeveli
laser_LBB45_68:
        mov edi, 2
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z7SetModei
laser_LBB45_31:
        mov r8d, ecx
        or r8d, 1
        cmp r8d, edi
        jne laser_LBB45_32
laser_LBB45_70:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
laser_LBB45_32:
        xor edi, edi
        mov r8d, 1
        mov r9d, 1
        xor r10d, r10d
        jmp laser_LBB45_33
laser_LBB45_69:
        inc r9d
        inc r8d
        mov r11d, edx
        add r11d, r8d
        je laser_LBB45_70
laser_LBB45_33:
        lea r11d, [rcx + r8]
        imul ebx, r11d, -1431655765
        add ebx, 715827882
        ror ebx, 1
        cmp ebx, 715827883
        setb bl
        test r8d, r8d
        setne r14b
        and r14b, bl
        movzx ebx, r14b
        add r10d, ebx
        test bl, bl
        cmovne r9d, edi
        mov ebx, r9d
        shl ebx, 6
        sub ebx, r9d
        sub ebx, r9d
        lea r14d, [rbx + 11]
        cmp r14d, esi
        jge laser_LBB45_69
        imul r14d, r10d, 61
        lea r15d, [r14 + 11]
        cmp r15d, eax
        jge laser_LBB45_69
        add ebx, 62
        cmp ebx, esi
        jle laser_LBB45_69
        add r14d, 61
        cmp r14d, eax
        jle laser_LBB45_69
laser_LBB45_37:
        test r11d, r11d
        js laser_LBB45_46
        mov rax, -4294967296
        mov rcx, 4294967296
        mov edx, r11d
        shl rdx, 8
        add rdx, qword[levels]
        mov dword[levelIndex], r11d
        lea rsi, [level]
        xor edi, edi
        xor r8d, r8d
        jmp laser_LBB45_39
        align 16, 0x90
laser_LBB45_44:
        inc r8
        add rdi, rcx
        add rsi, 48
        add rdx, 16
        cmp r8, 16
        je laser_LBB45_45
laser_LBB45_39:
        mov r9, rsi
        xor r10d, r10d
        jmp laser_LBB45_40
        align 16, 0x90
laser_LBB45_43:
        mov byte[r9], 2
        movzx r11d, byte[rdx + r10]
        mov byte[r9 + 1], r11b
laser_LBB45_48:
        inc r10
        add r9, 3
        cmp r10, 16
        je laser_LBB45_44
laser_LBB45_40:
        movzx r11d, byte[rdx + r10]
        mov byte[r9], r11b
        mov word[r9 + 1], 0
        movzx r11d, byte[rdx + r10]
        lea ebx, [r11 - 12]
        cmp ebx, 8
        jb laser_LBB45_43
        cmp r11d, 10
        je laser_LBB45_47
        cmp r11d, 5
        je laser_LBB45_43
        jmp laser_LBB45_48
laser_LBB45_47:
        lea r11, [rdi + r10]
        mov qword[player], rax
        mov qword[player+8], r11
        mov dword[player+16], 1132920832
        mov byte[r9], 2
        jmp laser_LBB45_48
laser_LBB45_45:
        mov dword[gameStatus], 0
        call _Z11draw_windowv
laser_LBB45_46:
        mov dword[gameMode], 2
laser_LBB45_16:
        call _Z11draw_windowv
        cmp byte[_ZL5dirty], 1
        jne laser_LBB45_18
        mov edi, 384
        mov esi, 384
        call present
laser_LBB45_18:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB45_20
        call message
laser_LBB45_20:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        mov edi, 15
        mov edx, 40
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp native_call
        align 16, 0x90
_Z17draw_level_number5Pointi3RGB:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15d, esi
        mov rbx, rdi
        mov rax, -4294967296
        and rax, rdi
        mov r12, 51539607552
        add r12, rax
        cmp esi, 100
        jl laser_LBB46_2
        mov r13, qword[objnumbers]
        lea esi, [rbx + 4]
        or rsi, r12
        mov byte[r13], 1
        mov word[r13 + 1], dx
        mov eax, edx
        shr eax, 16
        mov dword[rbp - 60], eax
        mov byte[r13 + 3], al
        mov eax, r15d
        mov qword[rbp - 56], rax
        imul r14, rax, 1374389535
        shr r14, 37
        mov dword[r13 + 8], r14d
        xorps xmm0, xmm0
        mov rdi, r13
        mov dword[rbp - 44], edx
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[r13], 0
        mov r13, qword[objnumbers]
        lea esi, [rbx + 18]
        or rsi, r12
        imul eax, r14d, 100
        mov ecx, r15d
        sub ecx, eax
        imul eax, ecx, 103
        movzx eax, ax
        shr eax, 10
        mov byte[r13], 1
        mov r14d, dword[rbp - 60]
        mov byte[r13 + 3], r14b
        mov ecx, dword[rbp - 44]
        mov word[r13 + 1], cx
        mov dword[r13 + 8], eax
        xorps xmm0, xmm0
        mov rdi, r13
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[r13], 0
        mov r13, qword[objnumbers]
        add ebx, 32
        or rbx, r12
        mov eax, 3435973837
        imul rax, qword[rbp - 56]
        shr rax, 35
        add eax, eax
        lea eax, [rax + 4*rax]
        sub r15d, eax
        mov byte[r13], 1
        mov byte[r13 + 3], r14b
        mov eax, dword[rbp - 44]
        mov word[r13 + 1], ax
        mov dword[r13 + 8], r15d
        jmp laser_LBB46_4
laser_LBB46_2:
        mov r13, qword[objnumbers]
        cmp r15d, 10
        jl laser_LBB46_5
        lea esi, [rbx + 11]
        or rsi, r12
        mov byte[r13], 1
        mov word[r13 + 1], dx
        mov eax, edx
        shr eax, 16
        mov dword[rbp - 56], eax
        mov byte[r13 + 3], al
        imul eax, r15d, 205
        movzx r14d, ax
        shr r14d, 11
        mov dword[r13 + 8], r14d
        xorps xmm0, xmm0
        mov rdi, r13
        mov dword[rbp - 44], edx
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[r13], 0
        mov r13, qword[objnumbers]
        add ebx, 25
        or rbx, r12
        add r14d, r14d
        lea eax, [r14 + 4*r14]
        sub r15b, al
        movzx eax, r15b
        mov byte[r13], 1
        mov ecx, dword[rbp - 56]
        mov byte[r13 + 3], cl
        mov ecx, dword[rbp - 44]
        mov word[r13 + 1], cx
        mov dword[r13 + 8], eax
laser_LBB46_4:
        xorps xmm0, xmm0
        mov rdi, r13
        mov rsi, rbx
        jmp laser_LBB46_6
laser_LBB46_5:
        add ebx, 18
        or r12, rbx
        mov byte[r13], 1
        mov word[r13 + 1], dx
        shr edx, 16
        mov byte[r13 + 3], dl
        mov dword[r13 + 8], r15d
        xorps xmm0, xmm0
        mov rdi, r13
        mov rsi, r12
laser_LBB46_6:
        call _ZN9CKosImage4DrawE5Pointf
        mov byte[r13], 0
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
_Z10LevelsLoadv:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+48]
        movaps dqword[rbp - 16], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+32]
        movaps dqword[rbp - 32], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+16]
        movaps dqword[rbp - 48], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path]
        movaps dqword[rbp - 64], xmm0
        lea rax, [rbp - 64]
        align 16, 0x90
laser_LBB47_1:
        cmp byte[rax], 0
        lea rax, [rax + 1]
        jne laser_LBB47_1
        mov rcx, 5500667756427886916
        mov qword[rax - 1], rcx
        mov rsi, qword[_ZL7scratch]
        lea rdi, [rbp - 64]
        mov edx, 655360
        call load_bounded
        test rax, rax
        jle laser_LBB47_10
        mov ecx, eax
        shr ecx, 8
        mov dword[levelCount], ecx
        test al, -5
        jne laser_LBB47_10
        test al, 4
        je laser_LBB47_6
        mov eax, eax
        mov rcx, qword[_ZL7scratch]
        lea rsi, [rcx + rax]
        add rsi, -4
        lea rdi, [rbp - 64]
        mov edx, 4
        call memcpy
        mov ecx, dword[rbp - 64]
        cmp ecx, dword[levelCount]
        jne laser_LBB47_10
laser_LBB47_6:
        test ecx, ecx
        je laser_LBB47_10
        cmp ecx, 1000
        jge laser_LBB47_10
        movsxd rdx, ecx
        shl rdx, 8
        xor eax, eax
        test ecx, ecx
        cmovns rax, rdx
        mov rcx, qword[_ZL9available]
        sub rcx, rax
        jb laser_LBB47_10
        mov rdi, qword[_ZL4heap]
        add rax, rdi
        mov qword[_ZL4heap], rax
        mov qword[_ZL9available], rcx
        mov qword[levels], rdi
        mov rsi, qword[_ZL7scratch]
        call memcpy
        add rsp, 64
        pop rbp
        ret
laser_LBB47_10:
        call _Z11kos_ExitAppv
        align 16, 0x90
laser_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[_ZL9available], 3145728
        mov edi, 13
        mov esi, 57
        mov edx, 3145728
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle laser_LBB48_124
        mov qword[_ZL4heap], rax
        mov rcx, qword[_ZL9available]
        cmp rcx, 655359
        jbe laser_LBB48_124
        lea rdx, [rax + 655360]
        mov qword[_ZL4heap], rdx
        lea rsi, [rcx - 655360]
        mov qword[_ZL9available], rsi
        mov qword[_ZL7scratch], rax
        cmp rsi, 589823
        jbe laser_LBB48_124
        mov rsi, rax
        add rsi, 1245184
        mov qword[_ZL4heap], rsi
        add rcx, -1245184
        mov qword[_ZL9available], rcx
        mov qword[frame], rdx
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+48]
        movaps dqword[rbp - 64], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+32]
        movaps dqword[rbp - 80], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+16]
        movaps dqword[rbp - 96], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path]
        movaps dqword[rbp - 112], xmm0
        lea rcx, [rbp - 112]
        align 16, 0x90
laser_LBB48_4:
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne laser_LBB48_4
        mov rdx, 5777609455287157060
        mov qword[rcx - 1], rdx
        mov word[rcx + 7], 19265
        lea r12, [rbp - 112]
        mov edx, 655360
        mov rdi, r12
        mov rsi, rax
        call load_bounded
        test rax, rax
        jle laser_LBB48_124
        mov rbx, rax
        cmp ebx, 2303
        jbe laser_LBB48_124
        mov rsi, qword[_ZL7scratch]
        lea rdi, [img_box]
        mov r14d, 2304
        mov edx, 2304
        call memcpy
        lea eax, [rbx - 2304]
        cmp eax, 1728
        jb laser_LBB48_124
        add r14, qword[_ZL7scratch]
        lea rdi, [img_brick]
        mov edx, 1728
        mov rsi, r14
        call memcpy
        lea eax, [rbx - 4032]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 4032
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+1728]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 5760]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 5760
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+3456]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 7488]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 7488
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+5184]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 9216]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 9216
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+6912]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 10944]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 10944
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+8640]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 12672]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 12672
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+10368]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 14400]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 14400
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+12096]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 16128]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 16128
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+13824]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 17856]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 17856
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+15552]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 19584]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 19584
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick+17280]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 21312]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 21312
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_brick1]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 23040]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 23040
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_finish]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 24768]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 24768
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_ground]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 26496]
        cmp eax, 2303
        jbe laser_LBB48_124
        mov esi, 26496
        add rsi, qword[_ZL7scratch]
        lea r15, [img_laser]
        mov edx, 2304
        mov rdi, r15
        call memcpy
        lea eax, [rbx - 28800]
        cmp eax, 2303
        jbe laser_LBB48_124
        mov esi, 28800
        add rsi, qword[_ZL7scratch]
        lea r13, [img_laser1]
        mov edx, 2304
        mov rdi, r13
        call memcpy
        lea eax, [rbx - 31104]
        cmp eax, 2303
        jbe laser_LBB48_124
        mov esi, 31104
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_laser2]
        mov edx, 2304
        call memcpy
        lea eax, [rbx - 33408]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 33408
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_mirror]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 35136]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 35136
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_mirror+1728]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 36864]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 36864
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_mirror+3456]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 38592]
        cmp eax, 1728
        jb laser_LBB48_124
        mov esi, 38592
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_mirror+5184]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 40320]
        cmp eax, 9216
        jb laser_LBB48_124
        mov esi, 40320
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_mini_mirror]
        mov edx, 9216
        call memcpy
        lea eax, [rbx - 49536]
        cmp eax, 2303
        jbe laser_LBB48_124
        mov esi, 49536
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_tank]
        mov edx, 2304
        call memcpy
        lea eax, [rbx - 51840]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 51840
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_wall]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 53568]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 53568
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_water]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 55296]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 55296
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_waterbox]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 57024]
        cmp eax, 442367
        jbe laser_LBB48_124
        mov esi, 57024
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_menu]
        mov edx, 442368
        call memcpy
        lea eax, [rbx - 499392]
        cmp eax, 32255
        jbe laser_LBB48_124
        mov esi, 499392
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_explosion]
        mov edx, 32256
        call memcpy
        lea eax, [rbx - 531648]
        cmp eax, 2303
        jbe laser_LBB48_124
        mov esi, 531648
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_gun]
        mov edx, 2304
        call memcpy
        add ebx, -533952
        cmp ebx, 27647
        jbe laser_LBB48_124
        mov esi, 533952
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_gamebg]
        mov edx, 27648
        call memcpy
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+48]
        movaps dqword[rbp - 64], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+32]
        movaps dqword[rbp - 80], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path+16]
        movaps dqword[rbp - 96], xmm0
        movaps xmm0, dqword[laser_L__const__ZL10read_assetPKc_path]
        movaps dqword[rbp - 112], xmm0
        align 16, 0x90
laser_LBB48_38:
        cmp byte[r12], 0
        lea r12, [r12 + 1]
        jne laser_LBB48_38
        mov rax, 5777610554798784836
        mov qword[r12 - 1], rax
        mov word[r12 + 7], 19265
        mov rsi, qword[_ZL7scratch]
        lea rdi, [rbp - 112]
        mov edx, 655360
        call load_bounded
        test rax, rax
        jle laser_LBB48_124
        mov rbx, rax
        cmp ebx, 442367
        jbe laser_LBB48_124
        mov rsi, qword[_ZL7scratch]
        lea rdi, [img_levels]
        mov r14d, 442368
        mov edx, 442368
        call memcpy
        lea eax, [rbx - 442368]
        cmp eax, 36
        jb laser_LBB48_124
        add r14, qword[_ZL7scratch]
        lea rdi, [img_pandus]
        mov edx, 36
        mov rsi, r14
        call memcpy
        lea eax, [rbx - 442404]
        cmp eax, 36
        jb laser_LBB48_124
        mov esi, 442404
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_pandus+36]
        mov edx, 36
        call memcpy
        lea eax, [rbx - 442440]
        cmp eax, 36
        jb laser_LBB48_124
        mov esi, 442440
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_pandus+72]
        mov edx, 36
        call memcpy
        lea eax, [rbx - 442476]
        cmp eax, 10200
        jb laser_LBB48_124
        mov esi, 442476
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_number_box]
        mov edx, 10200
        call memcpy
        lea eax, [rbx - 452676]
        cmp eax, 13999
        jbe laser_LBB48_124
        mov esi, 452676
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_numbers]
        mov edx, 14000
        call memcpy
        lea eax, [rbx - 466676]
        cmp eax, 12995
        jbe laser_LBB48_124
        mov esi, 466676
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_button1]
        mov edx, 12996
        call memcpy
        lea eax, [rbx - 479672]
        cmp eax, 1499
        jbe laser_LBB48_124
        mov esi, 479672
        add rsi, qword[_ZL7scratch]
        lea r12, [img_button_arrow]
        mov edx, 1500
        mov rdi, r12
        call memcpy
        lea eax, [rbx - 481172]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 481172
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_wall_h]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 482900]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 482900
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_wall_v]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 484628]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 484628
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_wall_x]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 486356]
        cmp eax, 1727
        jbe laser_LBB48_124
        mov esi, 486356
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_crater]
        mov edx, 1728
        call memcpy
        lea eax, [rbx - 488084]
        cmp eax, 2303
        jbe laser_LBB48_124
        mov esi, 488084
        add rsi, qword[_ZL7scratch]
        lea r14, [img_black]
        mov edx, 2304
        mov rdi, r14
        call memcpy
        lea eax, [rbx - 490388]
        cmp eax, 39159
        jb laser_LBB48_124
        mov esi, 490388
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_buttons]
        mov edx, 39159
        call memcpy
        lea eax, [rbx - 529547]
        cmp eax, 39159
        jb laser_LBB48_124
        mov esi, 529547
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_buttons+39159]
        mov edx, 39159
        call memcpy
        add ebx, -568706
        cmp ebx, 39159
        jb laser_LBB48_124
        mov esi, 568706
        add rsi, qword[_ZL7scratch]
        lea rdi, [img_buttons+78318]
        mov edx, 39159
        call memcpy
        mov rcx, qword[_ZL9available]
        cmp rcx, 16
        jb laser_LBB48_124
        mov rax, qword[_ZL4heap]
        lea r8, [rax + 16]
        mov qword[_ZL4heap], r8
        lea rsi, [rcx - 16]
        mov qword[_ZL9available], rsi
        mov rdx, 103079215128
        mov qword[rax + 8], rdx
        cmp rsi, 1727
        lea r11, [img_tank]
        jbe laser_LBB48_124
        lea rsi, [rax + 1744]
        mov qword[_ZL4heap], rsi
        lea rdi, [rcx - 1744]
        mov qword[_ZL9available], rdi
        mov qword[rax], r8
        xor r8d, r8d
        align 16, 0x90
laser_LBB48_59:
        mov r9, qword[rax]
        mov word[r9 + r8], 0
        mov byte[r9 + r8 + 2], 0
        mov r9, qword[rax]
        mov word[r9 + r8 + 3], 0
        mov byte[r9 + r8 + 5], 0
        mov r9, qword[rax]
        mov word[r9 + r8 + 6], 0
        mov byte[r9 + r8 + 8], 0
        add r8, 9
        cmp r8, 1728
        jne laser_LBB48_59
        mov qword[renderPlayer], rax
        cmp rdi, 47
        jbe laser_LBB48_124
        lea rdi, [rax + 1792]
        mov qword[_ZL4heap], rdi
        lea r8, [rcx - 1792]
        mov qword[_ZL9available], r8
        mov byte[rax + 1744], 0
        mov qword[rax + 1784], rdx
        mov qword[rax + 1776], r11
        mov qword[rax + 1768], rax
        mov byte[rax + 1748], 1
        mov qword[rax + 1752], 0
        mov dword[rax + 1760], 0
        mov qword[objPlayer], rsi
        cmp r8, 15
        jbe laser_LBB48_124
        lea r9, [rax + 1808]
        mov qword[_ZL4heap], r9
        lea rsi, [rcx - 1808]
        mov qword[_ZL9available], rsi
        mov qword[rax + 1800], rdx
        cmp rsi, 1727
        jbe laser_LBB48_124
        lea rsi, [rax + 3536]
        mov qword[_ZL4heap], rsi
        lea r8, [rcx - 3536]
        mov qword[_ZL9available], r8
        mov qword[rax + 1792], r9
        xor r9d, r9d
        align 16, 0x90
laser_LBB48_64:
        mov r10, qword[rdi]
        mov word[r10 + r9], 0
        mov byte[r10 + r9 + 2], 0
        mov r10, qword[rdi]
        mov word[r10 + r9 + 3], 0
        mov byte[r10 + r9 + 5], 0
        mov r10, qword[rdi]
        mov word[r10 + r9 + 6], 0
        mov byte[r10 + r9 + 8], 0
        add r9, 9
        cmp r9, 1728
        jne laser_LBB48_64
        mov qword[renderWater], rdi
        cmp r8, 15
        jbe laser_LBB48_124
        lea r9, [rax + 3552]
        mov qword[_ZL4heap], r9
        lea rdi, [rcx - 3552]
        mov qword[_ZL9available], rdi
        mov qword[rax + 3544], rdx
        cmp rdi, 1727
        jbe laser_LBB48_124
        lea rdi, [rax + 5280]
        mov qword[_ZL4heap], rdi
        lea r8, [rcx - 5280]
        mov qword[_ZL9available], r8
        mov qword[rax + 3536], r9
        xor r9d, r9d
        align 16, 0x90
laser_LBB48_68:
        mov r10, qword[rsi]
        mov word[r10 + r9], 0
        mov byte[r10 + r9 + 2], 0
        mov r10, qword[rsi]
        mov word[r10 + r9 + 3], 0
        mov byte[r10 + r9 + 5], 0
        mov r10, qword[rsi]
        mov word[r10 + r9 + 6], 0
        mov byte[r10 + r9 + 8], 0
        add r9, 9
        cmp r9, 1728
        jne laser_LBB48_68
        mov qword[renderBox], rsi
        cmp r8, 47
        jbe laser_LBB48_124
        lea r8, [rax + 5328]
        mov qword[_ZL4heap], r8
        lea r9, [rcx - 5328]
        mov qword[_ZL9available], r9
        mov byte[rax + 5280], 0
        mov qword[rax + 5320], rdx
        mov qword[rax + 5312], r15
        mov qword[rax + 5304], rsi
        mov qword[rax + 5288], 0
        mov dword[rax + 5296], 0
        mov qword[objLaser], rdi
        mov byte[rax + 5284], 2
        cmp r9, 47
        jbe laser_LBB48_124
        lea rdi, [rax + 5376]
        mov qword[_ZL4heap], rdi
        lea r9, [rcx - 5376]
        mov qword[_ZL9available], r9
        mov byte[rax + 5328], 0
        mov qword[rax + 5368], rdx
        mov qword[rax + 5360], r13
        mov qword[rax + 5352], rsi
        mov qword[rax + 5336], 0
        mov dword[rax + 5344], 0
        mov qword[objLaser1], r8
        mov byte[rax + 5332], 2
        cmp r9, 47
        jbe laser_LBB48_124
        lea r8, [rax + 5424]
        mov qword[_ZL4heap], r8
        lea r9, [rcx - 5424]
        mov qword[_ZL9available], r9
        mov byte[rax + 5376], 0
        mov qword[rax + 5416], rdx
        lea r10, [img_laser2]
        mov qword[rax + 5408], r10
        mov qword[rax + 5400], rsi
        mov qword[rax + 5384], 0
        mov dword[rax + 5392], 0
        mov qword[objLaser2], rdi
        mov byte[rax + 5380], 2
        cmp r9, 47
        jbe laser_LBB48_124
        lea rdi, [rax + 5472]
        mov qword[_ZL4heap], rdi
        lea r9, [rcx - 5472]
        mov qword[_ZL9available], r9
        mov byte[rax + 5424], 0
        mov qword[rax + 5464], rdx
        lea r10, [img_mini_mirror]
        mov qword[rax + 5456], r10
        mov qword[rax + 5448], rsi
        mov byte[rax + 5428], 1
        mov dword[rax + 5432], 0
        mov qword[objMiniMirror], r8
        mov qword[rax + 5436], rdx
        cmp r9, 47
        jbe laser_LBB48_124
        lea r8, [rax + 5520]
        mov qword[_ZL4heap], r8
        lea r9, [rcx - 5520]
        mov qword[_ZL9available], r9
        mov byte[rax + 5472], 0
        mov qword[rax + 5512], rdx
        lea r10, [img_box]
        mov qword[rax + 5504], r10
        mov qword[rax + 5496], rsi
        mov byte[rax + 5476], 1
        mov qword[rax + 5480], 0
        mov dword[rax + 5488], 0
        mov qword[objBox], rdi
        cmp r9, 47
        jbe laser_LBB48_124
        lea r9, [rax + 5568]
        mov qword[_ZL4heap], r9
        lea rdi, [rcx - 5568]
        mov qword[_ZL9available], rdi
        mov byte[rax + 5520], 0
        mov qword[rax + 5560], rdx
        lea r10, [img_gun]
        mov qword[rax + 5552], r10
        mov qword[rax + 5544], rsi
        mov byte[rax + 5524], 1
        mov qword[rax + 5528], 0
        mov dword[rax + 5536], 0
        mov qword[objGun], r8
        cmp rdi, 47
        jbe laser_LBB48_124
        lea rdi, [rax + 5616]
        mov qword[_ZL4heap], rdi
        lea r8, [rcx - 5616]
        mov qword[_ZL9available], r8
        mov byte[rax + 5568], 0
        mov qword[rax + 5608], rdx
        lea r10, [img_explosion]
        mov qword[rax + 5600], r10
        mov qword[rax + 5592], rsi
        mov byte[rax + 5572], 1
        mov dword[rax + 5576], 0
        mov qword[objExplosion], r9
        mov qword[rax + 5580], rdx
        cmp r8, 15
        jbe laser_LBB48_124
        lea r9, [rax + 5632]
        mov qword[_ZL4heap], r9
        lea rsi, [rcx - 5632]
        mov qword[_ZL9available], rsi
        mov r8, 1649267442048
        mov qword[rax + 5624], r8
        cmp rsi, 442367
        jbe laser_LBB48_124
        lea rsi, [rax + 448000]
        mov qword[_ZL4heap], rsi
        lea r8, [rcx - 448000]
        mov qword[_ZL9available], r8
        mov qword[rax + 5616], r9
        xor r9d, r9d
        align 16, 0x90
laser_LBB48_79:
        mov r10, qword[rdi]
        mov word[r10 + r9], 0
        mov byte[r10 + r9 + 2], 0
        mov r10, qword[rdi]
        mov word[r10 + r9 + 3], 0
        mov byte[r10 + r9 + 5], 0
        mov r10, qword[rdi]
        mov word[r10 + r9 + 6], 0
        mov byte[r10 + r9 + 8], 0
        add r9, 9
        cmp r9, 442368
        jne laser_LBB48_79
        mov qword[renderLevels], rdi
        cmp r8, 47
        jbe laser_LBB48_124
        lea r8, [rax + 448048]
        mov qword[_ZL4heap], r8
        lea r9, [rcx - 448048]
        mov qword[_ZL9available], r9
        mov byte[rax + 448000], 0
        mov qword[rax + 448040], rdx
        mov qword[rax + 448032], r11
        mov qword[rax + 448024], rdi
        mov byte[rax + 448004], 1
        mov qword[rax + 448008], 0
        mov dword[rax + 448016], 0
        mov qword[objPlayer1], rsi
        cmp r9, 47
        jbe laser_LBB48_124
        lea r9, [rax + 448096]
        mov qword[_ZL4heap], r9
        lea rsi, [rcx - 448096]
        mov qword[_ZL9available], rsi
        mov byte[rax + 448048], 0
        mov r10, 214748364851
        mov qword[rax + 448088], r10
        lea r10, [img_number_box]
        mov qword[rax + 448080], r10
        mov qword[rax + 448072], rdi
        mov byte[rax + 448052], 1
        mov qword[rax + 448056], 0
        mov dword[rax + 448064], 0
        mov qword[objnumber_box], r8
        cmp rsi, 47
        jbe laser_LBB48_124
        lea rsi, [rax + 448144]
        mov qword[_ZL4heap], rsi
        lea r8, [rcx - 448144]
        mov qword[_ZL9available], r8
        mov byte[rax + 448096], 0
        mov r10, 107374182414
        mov qword[rax + 448136], r10
        lea r11, [img_numbers]
        mov qword[rax + 448128], r11
        mov qword[rax + 448120], rdi
        mov byte[rax + 448100], 1
        mov dword[rax + 448104], 0
        mov qword[objnumbers], r9
        mov qword[rax + 448108], r10
        cmp r8, 47
        jbe laser_LBB48_124
        lea r8, [rax + 448192]
        mov qword[_ZL4heap], r8
        lea r9, [rcx - 448192]
        mov qword[_ZL9available], r9
        mov byte[rax + 448144], 0
        mov r10, 244813135929
        mov qword[rax + 448184], r10
        lea r10, [img_button1]
        mov qword[rax + 448176], r10
        mov qword[rax + 448168], rdi
        mov byte[rax + 448148], 1
        mov qword[rax + 448152], 0
        mov dword[rax + 448160], 0
        mov qword[objbutton1], rsi
        cmp r9, 47
        jbe laser_LBB48_124
        lea rsi, [rax + 448240]
        mov qword[_ZL4heap], rsi
        lea r9, [rcx - 448240]
        mov qword[_ZL9available], r9
        mov byte[rax + 448192], 0
        mov r10, 64424509465
        mov qword[rax + 448232], r10
        mov qword[rax + 448224], r12
        mov qword[rax + 448216], rdi
        mov byte[rax + 448196], 1
        mov qword[rax + 448200], 0
        mov dword[rax + 448208], 0
        mov qword[objbutton_arrow], r8
        cmp r9, 47
        jbe laser_LBB48_124
        lea r8, [rax + 448288]
        mov qword[_ZL4heap], r8
        add rcx, -448288
        mov qword[_ZL9available], rcx
        mov byte[rax + 448240], 0
        mov qword[rax + 448280], rdx
        mov qword[rax + 448272], r14
        mov qword[rax + 448264], rdi
        mov byte[rax + 448244], 1
        mov qword[rax + 448248], 0
        mov dword[rax + 448256], 0
        mov qword[objblack], rsi
        call _Z10LevelsLoadv
        cmp dword[levelCount], 0
        jle laser_LBB48_95
        mov dword[levelIndex], 0
        lea rax, [level]
        mov rcx, qword[levels]
        xor edx, edx
        mov rsi, 4294967296
        mov rdi, -4294967296
        xor r8d, r8d
        jmp laser_LBB48_88
        align 16, 0x90
laser_LBB48_93:
        inc r8
        add rdx, rsi
        add rax, 48
        add rcx, 16
        cmp r8, 16
        je laser_LBB48_94
laser_LBB48_88:
        mov r9, rax
        xor r10d, r10d
        jmp laser_LBB48_89
        align 16, 0x90
laser_LBB48_92:
        mov byte[r9], 2
        movzx r11d, byte[rcx + r10]
        mov byte[r9 + 1], r11b
laser_LBB48_105:
        inc r10
        add r9, 3
        cmp r10, 16
        je laser_LBB48_93
laser_LBB48_89:
        movzx r11d, byte[rcx + r10]
        mov byte[r9], r11b
        mov word[r9 + 1], 0
        movzx r11d, byte[rcx + r10]
        lea ebx, [r11 - 12]
        cmp ebx, 8
        jb laser_LBB48_92
        cmp r11d, 10
        je laser_LBB48_104
        cmp r11d, 5
        je laser_LBB48_92
        jmp laser_LBB48_105
laser_LBB48_104:
        lea r11, [rdx + r10]
        mov qword[player], rdi
        mov qword[player+8], r11
        mov dword[player+16], 1132920832
        mov byte[r9], 2
        jmp laser_LBB48_105
laser_LBB48_94:
        mov dword[gameStatus], 0
        call _Z11draw_windowv
        align 16, 0x90
laser_LBB48_95:
        cmp byte[_ZL5dirty], 1
        jne laser_LBB48_97
        mov edi, 384
        mov esi, 384
        call present
laser_LBB48_97:
        mov rdi, qword[_ZL7overlay]
        test rdi, rdi
        je laser_LBB48_99
        call message
laser_LBB48_99:
        mov byte[_ZL5dirty], 0
        mov qword[_ZL7overlay], 0
        call wait_event
        mov ebx, eax
        test bl, 1
        je laser_LBB48_121
        call key_event
        test ax, ax
        js laser_LBB48_121
        mov ecx, eax
        shr ecx, 8
        and ecx, 127
        cmp ecx, 74
        jle laser_LBB48_102
        cmp ecx, 79
        jg laser_LBB48_113
        cmp ecx, 75
        je laser_LBB48_116
        cmp ecx, 77
        jne laser_LBB48_119
        mov eax, 179
        jmp laser_LBB48_120
laser_LBB48_102:
        cmp ecx, 1
        je laser_LBB48_103
        cmp ecx, 72
        je laser_LBB48_118
        cmp ecx, 73
        jne laser_LBB48_119
        mov eax, 183
        jmp laser_LBB48_120
laser_LBB48_113:
        cmp ecx, 80
        je laser_LBB48_117
        cmp ecx, 81
        jne laser_LBB48_119
        mov eax, 184
        jmp laser_LBB48_120
laser_LBB48_103:
        mov eax, 27
        jmp laser_LBB48_120
laser_LBB48_119:
        and eax, 255
        jne laser_LBB48_120
        jmp laser_LBB48_121
laser_LBB48_116:
        mov eax, 176
        jmp laser_LBB48_120
laser_LBB48_117:
        mov eax, 177
        jmp laser_LBB48_120
laser_LBB48_118:
        mov eax, 178
        align 16, 0x90
laser_LBB48_120:
        mov edi, eax
        call _Z9key_pressi
laser_LBB48_121:
        test bl, 2
        je laser_LBB48_95
        call click_event
        test eax, eax
        js laser_LBB48_95
        movzx esi, ax
        shr eax, 16
        shl rax, 32
        or rsi, rax
        call _Z10MousePressi5Point
        jmp laser_LBB48_95
laser_LBB48_124:
        call _Z11kos_ExitAppv
        align 16, 0x90
_GLOBAL__sub_I_laser.cpp:
        push rbp
        mov rbp, rsp
        lea rax, [laser_L_str_32]
        mov qword[ToGame+16], rax
        mov rax, 1108101562518
        mov qword[ToGame], rax
        mov rax, 214748365024
        mov qword[ToGame+8], rax
        lea rcx, [laser_L_str_34]
        mov qword[ToExit+16], rcx
        mov rcx, 1378684502166
        mov qword[ToExit], rcx
        mov qword[ToExit+8], rax
        pop rbp
        ret
laser_L_str:
        db 76,97,115,101,114,32,84,97,110,107,0
laser_L_str_32:
        db 71,97,109,101,0
laser_L_str_34:
        db 69,120,105,116,0
laser_L_str_35:
        db 86,73,67,84,79,82,89,0
laser_L_str_36:
        db 68,69,70,69,65,84,0
        align 16
laser_L__const__ZL10read_assetPKc_path:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,76,65,83,69,82,84,65,78,75,47,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
align 16
laser_initial:
        align 8
        header = laser_rw + ($ - laser_initial)
        dq laser_L_str
        w_redraw = laser_rw + ($ - laser_initial)
        db 1
laser_initial_end:
align 8
laser_constructors:
        align 8
        dq _GLOBAL__sub_I_laser.cpp
        _ZN10CKosRenderC1Eii = _ZN10CKosRenderC2Eii
        _ZN10CKosRenderD1Ev = _ZN10CKosRenderD2Ev
        _ZN9CKosImageC1EP10CKosRenderP4RGBAii = _ZN9CKosImageC2EP10CKosRenderP4RGBAii
        _ZN9CKosImageD1Ev = _ZN9CKosImageD2Ev
laser_constructors_end:
virtual at 0x100600000
        align 8
frame:
        dq 0
        align 8
_ZL9available:
        rb 8
        align 8
_ZL4heap:
        rb 8
        align 8
_ZL7overlay:
        rb 8
        align 1
_ZL5dirty:
        rb 1
        align 8
levels:
        dq 0
        align 4
levelCount:
        dd 0
        align 4
levelIndex:
        dd 0
        align 4
levelPage:
        dd 0
        align 4
clickTime:
        dd 0x00000000
        align 16
img_tank:
        rb 2304
        align 16
img_water:
        rb 1728
        align 16
img_brick:
        rb 19008
        align 16
img_waterbox:
        rb 1728
        align 16
img_ground:
        rb 1728
        align 16
img_crater:
        rb 1728
        align 16
img_wall:
        rb 1728
        align 16
img_wall_x:
        rb 1728
        align 16
img_wall_h:
        rb 1728
        align 16
img_wall_v:
        rb 1728
        align 16
img_finish:
        rb 1728
        align 16
img_box:
        rb 2304
        align 16
img_laser:
        rb 2304
        align 16
img_mirror:
        rb 6912
        align 16
img_mini_mirror:
        rb 9216
        align 16
img_laser1:
        rb 2304
        align 16
img_laser2:
        rb 2304
        align 16
img_brick1:
        rb 1728
        align 16
img_menu:
        rb 442368
        align 16
img_explosion:
        rb 32256
        align 16
img_gun:
        rb 2304
        align 16
img_gamebg:
        rb 27648
        align 16
img_black:
        rb 2304
        align 16
img_pandus:
        rb 108
        align 16
img_number_box:
        rb 10200
        align 16
img_numbers:
        rb 14000
        align 16
img_button1:
        rb 12996
        align 16
img_button_arrow:
        rb 1500
        align 16
img_levels:
        rb 442368
        align 16
img_buttons:
        rb 117477
        align 8
player:
        rb 20
        align 8
renderPlayer:
        dq 0
        align 8
objPlayer:
        dq 0
        align 8
objPlayer1:
        dq 0
        align 8
renderBox:
        dq 0
        align 8
renderWater:
        dq 0
        align 8
objLaser:
        dq 0
        align 8
objLaser1:
        dq 0
        align 8
objLaser2:
        dq 0
        align 8
objMiniMirror:
        dq 0
        align 8
objBox:
        dq 0
        align 8
objGun:
        dq 0
        align 8
objExplosion:
        dq 0
        align 8
objblack:
        dq 0
        align 8
renderLevels:
        dq 0
        align 8
objnumber_box:
        dq 0
        align 8
objnumbers:
        dq 0
        align 8
objbutton1:
        dq 0
        align 8
objbutton_arrow:
        dq 0
        align 4
gameMode:
        dd 0
        align 4
gameStatus:
        dd 0
        align 8
ToGame:
        rb 24
        align 8
ToExit:
        rb 24
        align 16
level:
        rb 768
        align 8
_ZL7scratch:
        rb 8
align 16
laser_rw:
        rb laser_initial_end - laser_initial
end virtual
