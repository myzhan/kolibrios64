; Generated native x86-64 assembly.
        align 16
crash_LCPI0_0:
        dd 1779033703
        dd 3144134277
        dd 1013904242
        dd 2773480762
crash_LCPI0_1:
        dd 1359893119
        dd 2600822924
        dd 528734635
        dd 1541459225
sha256_init:
        push rbp
        mov rbp, rsp
        movaps xmm0, dqword[crash_LCPI0_0]
        movups dqword[rdi], xmm0
        movaps xmm0, dqword[crash_LCPI0_1]
        movups dqword[rdi + 16], xmm0
        and qword[rdi + 32], 0
        and dword[rdi + 104], 0
        pop rbp
        ret
sha256_update:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rdi
        lea rax, [8*rdx]
        add qword[rdi + 32], rax
        mov r15, rsi
        lea r12, [rdi + 40]
        push 64
        pop r13
crash_LBB1_1:
        test rbx, rbx
        je crash_LBB1_6
        mov eax, r13d
        sub eax, dword[r14 + 104]
        cmp rbx, rax
        cmovb rax, rbx
        xor ecx, ecx
crash_LBB1_3:
        cmp rax, rcx
        je crash_LBB1_4
        mov dl, byte[r15 + rcx]
        mov esi, dword[r14 + 104]
        add esi, ecx
        mov byte[r14 + rsi + 40], dl
        inc rcx
        jmp crash_LBB1_3
crash_LBB1_4:
        mov ecx, dword[r14 + 104]
        add ecx, eax
        mov dword[r14 + 104], ecx
        add r15, rax
        sub rbx, rax
        cmp ecx, 64
        jne crash_LBB1_1
        mov rdi, r14
        mov rsi, r12
        call transform
        and dword[r14 + 104], 0
        jmp crash_LBB1_1
crash_LBB1_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
transform:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        xor eax, eax
crash_LBB2_1:
        cmp rax, 16
        je crash_LBB2_2
        mov ecx, dword[rsi + 4*rax]
        bswap ecx
        mov dword[rbp + 4*rax - 336], ecx
        inc rax
        jmp crash_LBB2_1
crash_LBB2_2:
        push 16
        pop rax
crash_LBB2_3:
        cmp rax, 64
        je crash_LBB2_4
        mov ecx, dword[rbp + 4*rax - 396]
        mov edx, ecx
        rol edx, 25
        mov esi, ecx
        rol esi, 14
        mov r8d, dword[rbp + 4*rax - 344]
        xor esi, edx
        shr ecx, 3
        xor ecx, esi
        mov edx, r8d
        rol edx, 15
        mov esi, r8d
        rol esi, 13
        xor esi, edx
        shr r8d, 10
        add ecx, dword[rbp + 4*rax - 400]
        add ecx, dword[rbp + 4*rax - 364]
        xor r8d, esi
        add ecx, r8d
        mov dword[rbp + 4*rax - 336], ecx
        inc rax
        jmp crash_LBB2_3
crash_LBB2_4:
        mov r10d, dword[rdi]
        mov eax, dword[rdi + 4]
        mov r8d, dword[rdi + 12]
        mov r14d, dword[rdi + 16]
        mov r13d, dword[rdi + 20]
        mov r9d, dword[rdi + 24]
        mov edx, dword[rdi + 28]
        mov qword[rbp - 80], rdi
        mov ecx, dword[rdi + 8]
        xor r12d, r12d
        mov dword[rbp - 72], edx
        mov dword[rbp - 68], r9d
        mov dword[rbp - 64], r13d
        mov dword[rbp - 44], ecx
        mov dword[rbp - 60], r14d
        mov dword[rbp - 56], r8d
        mov dword[rbp - 52], eax
        mov edi, eax
        mov dword[rbp - 48], r10d
crash_LBB2_5:
        mov r15d, ecx
        cmp r12, 256
        je crash_LBB2_9
        mov ecx, r14d
        mov r11d, r14d
        mov esi, r13d
        xor esi, r9d
        and esi, r14d
        mov ebx, r14d
        rol ebx, 26
        rol ecx, 21
        xor esi, r9d
        add esi, edx
        mov edx, r9d
        mov r9d, r13d
        mov r13d, r14d
        xor ecx, ebx
        rol r11d, 7
        xor r11d, ecx
        mov ebx, r10d
        mov r14d, r10d
        mov eax, edi
        mov ecx, edi
        xor edi, r15d
        and edi, r10d
        and eax, r15d
        xor eax, edi
        mov edi, r10d
        rol r10d, 30
        rol ebx, 19
        add esi, r11d
        xor ebx, r10d
        lea r10, [K]
        add esi, dword[r12 + r10]
        add esi, dword[rbp + r12 - 336]
        rol r14d, 10
        xor r14d, ebx
        add eax, r14d
        add r8d, esi
        add eax, esi
        add r12, 4
        mov r14d, r8d
        mov r8d, r15d
        mov r10d, eax
        jmp crash_LBB2_5
crash_LBB2_9:
        add r10d, dword[rbp - 48]
        mov rax, qword[rbp - 80]
        mov dword[rax], r10d
        add edi, dword[rbp - 52]
        mov dword[rax + 4], edi
        add r15d, dword[rbp - 44]
        mov dword[rax + 8], r15d
        add r8d, dword[rbp - 56]
        mov dword[rax + 12], r8d
        add r14d, dword[rbp - 60]
        mov dword[rax + 16], r14d
        add r13d, dword[rbp - 64]
        mov dword[rax + 20], r13d
        add r9d, dword[rbp - 68]
        mov dword[rax + 24], r9d
        add edx, dword[rbp - 72]
        mov dword[rax + 28], edx
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sha256_finish:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov eax, dword[rdi + 104]
        lea r15, [rdi + 40]
        mov r12b, -128
crash_LBB3_1:
        mov ecx, eax
        mov byte[r15 + rcx], r12b
        xor r12d, r12d
        cmp eax, 63
        je crash_LBB3_8
        cmp eax, 55
        lea eax, [rax + 1]
        jne crash_LBB3_1
        jmp crash_LBB3_3
crash_LBB3_8:
        mov rdi, r14
        mov rsi, r15
        call transform
        xor eax, eax
        jmp crash_LBB3_1
crash_LBB3_3:
        mov rax, qword[r14 + 32]
        lea rdx, [r14 + 96]
        push 56
        pop rcx
crash_LBB3_4:
        cmp rcx, -8
        je crash_LBB3_5
        mov rsi, rax
        shr rsi, cl
        mov byte[rdx], sil
        add rcx, -8
        inc rdx
        jmp crash_LBB3_4
crash_LBB3_5:
        mov rdi, r14
        mov rsi, r15
        call transform
        xor eax, eax
crash_LBB3_6:
        cmp rax, 8
        je crash_LBB3_10
        mov ecx, dword[r14 + 4*rax]
        bswap ecx
        mov dword[rbx + 4*rax], ecx
        inc rax
        jmp crash_LBB3_6
crash_LBB3_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sha2_256_init:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp sha256_init
sha2_256_update:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp sha256_update
sha2_256_finish:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        pop rbp
        jmp sha256_finish
        align 16
crash_LCPI7_0:
        dd 3238371032
        dd 914150663
        dd 812702999
        dd 4144912697
crash_LCPI7_1:
        dd 4290775857
        dd 1750603025
        dd 1694076839
        dd 3204075428
sha2_224_init:
        push rbp
        mov rbp, rsp
        movaps xmm0, dqword[crash_LCPI7_0]
        movups dqword[rdi], xmm0
        movaps xmm0, dqword[crash_LCPI7_1]
        movups dqword[rdi + 16], xmm0
        and qword[rdi + 32], 0
        and dword[rdi + 104], 0
        pop rbp
        ret
sha2_224_update:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp sha256_update
sha2_224_finish:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        pop rbp
        jmp sha256_finish
        align 16
crash_LCPI10_0:
        dd 1732584193
        dd 4023233417
        dd 2562383102
        dd 271733878
md5_init:
        push rbp
        mov rbp, rsp
        movaps xmm0, dqword[crash_LCPI10_0]
        movups dqword[rdi], xmm0
        and qword[rdi + 16], 0
        and dword[rdi + 88], 0
        pop rbp
        ret
md5_update:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rdi
        lea rax, [8*rdx]
        add qword[rdi + 16], rax
        mov r15, rsi
        lea r12, [rdi + 24]
        push 64
        pop r13
crash_LBB11_1:
        test rbx, rbx
        je crash_LBB11_6
        mov eax, r13d
        sub eax, dword[r14 + 88]
        cmp rbx, rax
        cmovb rax, rbx
        xor ecx, ecx
crash_LBB11_3:
        cmp rax, rcx
        je crash_LBB11_4
        mov dl, byte[r15 + rcx]
        mov esi, dword[r14 + 88]
        add esi, ecx
        mov byte[r14 + rsi + 24], dl
        inc rcx
        jmp crash_LBB11_3
crash_LBB11_4:
        mov ecx, dword[r14 + 88]
        add ecx, eax
        mov dword[r14 + 88], ecx
        add r15, rax
        sub rbx, rax
        cmp ecx, 64
        jne crash_LBB11_1
        mov rdi, r14
        mov rsi, r12
        call md5_x
        and dword[r14 + 88], 0
        jmp crash_LBB11_1
crash_LBB11_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
md5_x:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r10d, dword[rdi]
        mov r9d, dword[rdi + 4]
        mov edx, dword[rdi + 12]
        xor eax, eax
crash_LBB12_1:
        cmp rax, 16
        je crash_LBB12_2
        mov ecx, dword[rsi + 4*rax]
        mov dword[rbp + 4*rax - 144], ecx
        inc rax
        jmp crash_LBB12_1
crash_LBB12_2:
        mov qword[rbp - 208], rdi
        mov esi, dword[rdi + 8]
        mov eax, esi
        xor eax, edx
        and eax, r9d
        xor eax, edx
        mov ecx, dword[rbp - 144]
        mov qword[rbp - 152], rcx
        mov r8d, dword[rbp - 140]
        mov qword[rbp - 184], r10
        add ecx, r10d
        add eax, ecx
        add eax, -680876936
        rol eax, 7
        add eax, r9d
        mov ecx, r9d
        xor ecx, esi
        and ecx, eax
        xor ecx, esi
        mov qword[rbp - 200], rdx
        add edx, r8d
        add ecx, edx
        add ecx, -389564586
        rol ecx, 12
        add ecx, eax
        mov edx, eax
        xor edx, r9d
        and edx, ecx
        xor edx, r9d
        mov edi, dword[rbp - 136]
        mov qword[rbp - 168], rdi
        mov qword[rbp - 176], rsi
        add esi, edi
        add edx, esi
        add edx, 606105819
        rol edx, 17
        add edx, ecx
        mov esi, ecx
        xor esi, eax
        and esi, edx
        xor esi, eax
        mov edi, dword[rbp - 132]
        mov qword[rbp - 160], rdi
        mov qword[rbp - 192], r9
        add edi, r9d
        add esi, edi
        add esi, -1044525330
        rol esi, 22
        add esi, edx
        mov edi, edx
        xor edi, ecx
        and edi, esi
        xor edi, ecx
        mov r9d, dword[rbp - 128]
        mov dword[rbp - 56], r9d
        add eax, r9d
        add eax, edi
        add eax, -176418897
        rol eax, 7
        add eax, esi
        mov edi, esi
        xor edi, edx
        and edi, eax
        xor edi, edx
        mov r9d, dword[rbp - 124]
        mov dword[rbp - 44], r9d
        add ecx, r9d
        add ecx, edi
        add ecx, 1200080426
        rol ecx, 12
        add ecx, eax
        mov edi, eax
        xor edi, esi
        and edi, ecx
        xor edi, esi
        mov r10d, dword[rbp - 120]
        add edx, r10d
        add edx, edi
        add edx, -1473231341
        rol edx, 17
        add edx, ecx
        mov edi, ecx
        xor edi, eax
        and edi, edx
        xor edi, eax
        mov r9d, dword[rbp - 116]
        mov dword[rbp - 68], r9d
        add esi, r9d
        add esi, edi
        add esi, -45705983
        rol esi, 22
        add esi, edx
        mov edi, edx
        xor edi, ecx
        and edi, esi
        xor edi, ecx
        mov r9d, dword[rbp - 112]
        mov dword[rbp - 64], r9d
        add eax, r9d
        lea r11d, [rdi + rax]
        add r11d, 1770035416
        rol r11d, 7
        add r11d, esi
        mov eax, esi
        xor eax, edx
        and eax, r11d
        xor eax, edx
        mov edi, dword[rbp - 108]
        mov dword[rbp - 48], edi
        add ecx, edi
        lea r12d, [rax + rcx]
        add r12d, -1958414417
        rol r12d, 12
        add r12d, r11d
        mov eax, r11d
        xor eax, esi
        and eax, r12d
        xor eax, esi
        mov r9d, dword[rbp - 104]
        add edx, r9d
        lea ecx, [rax + rdx]
        add ecx, -42063
        rol ecx, 17
        add ecx, r12d
        mov eax, r12d
        xor eax, r11d
        and eax, ecx
        xor eax, r11d
        mov ebx, dword[rbp - 100]
        add esi, ebx
        lea edi, [rax + rsi]
        add edi, -1990404162
        rol edi, 22
        add edi, ecx
        mov eax, ecx
        xor eax, r12d
        and eax, edi
        xor eax, r12d
        mov edx, dword[rbp - 96]
        mov dword[rbp - 60], edx
        add r11d, edx
        lea esi, [rax + r11]
        add esi, 1804603682
        rol esi, 7
        add esi, edi
        mov eax, edi
        xor eax, ecx
        and eax, esi
        xor eax, ecx
        mov edx, dword[rbp - 92]
        mov dword[rbp - 52], edx
        add r12d, edx
        add r12d, eax
        add r12d, -40341101
        rol r12d, 12
        add r12d, esi
        mov eax, r12d
        and eax, esi
        mov r13d, r12d
        not r13d
        mov edx, edi
        and edx, r13d
        or edx, eax
        mov r14d, dword[rbp - 88]
        add ecx, r14d
        add edx, ecx
        add edx, -1502002290
        rol edx, 17
        add edx, r12d
        mov ecx, edx
        and ecx, r12d
        mov eax, edx
        not eax
        mov r15d, esi
        and r15d, eax
        or r15d, ecx
        mov r11d, dword[rbp - 84]
        add edi, r11d
        lea ecx, [rdi + r15]
        add ecx, 1236535329
        rol ecx, 22
        add ecx, edx
        mov edi, ecx
        and edi, r12d
        and r13d, edx
        or r13d, edi
        add esi, r8d
        lea r15d, [rsi + r13]
        add r15d, -165796510
        rol r15d, 5
        add r15d, ecx
        mov esi, r15d
        and esi, edx
        and eax, ecx
        or eax, esi
        add r12d, r10d
        lea r8d, [r12 + rax]
        add r8d, -1069501632
        add edx, ebx
        rol r8d, 9
        add r8d, r15d
        mov eax, r8d
        xor eax, r15d
        and eax, ecx
        xor eax, r15d
        lea r10d, [rax + rdx]
        add r10d, 643717713
        add ecx, dword[rbp - 152]
        rol r10d, 14
        add r10d, r8d
        mov eax, r10d
        xor eax, r8d
        and eax, r15d
        xor eax, r8d
        lea ebx, [rax + rcx]
        add ebx, -373897302
        add r15d, dword[rbp - 44]
        rol ebx, 20
        add ebx, r10d
        mov eax, ebx
        xor eax, r10d
        and eax, r8d
        xor eax, r10d
        add eax, r15d
        add eax, -701558691
        rol eax, 5
        add r8d, r9d
        add eax, ebx
        mov ecx, eax
        xor ecx, ebx
        and ecx, r10d
        xor ecx, ebx
        add r8d, ecx
        add r8d, 38016083
        add r10d, r11d
        rol r8d, 9
        add r8d, eax
        mov ecx, r8d
        xor ecx, eax
        and ecx, ebx
        xor ecx, eax
        add ecx, r10d
        add ecx, -660478335
        add ebx, dword[rbp - 56]
        rol ecx, 14
        add ecx, r8d
        mov edx, ecx
        xor edx, r8d
        and edx, eax
        xor edx, r8d
        lea r9d, [rdx + rbx]
        add r9d, -405537848
        rol r9d, 20
        add r9d, ecx
        add eax, dword[rbp - 48]
        mov edx, r9d
        xor edx, ecx
        and edx, r8d
        xor edx, ecx
        add eax, edx
        add eax, 568446438
        rol eax, 5
        add eax, r9d
        add r8d, r14d
        mov edx, eax
        xor edx, r9d
        and edx, ecx
        xor edx, r9d
        add edx, r8d
        add edx, -1019803690
        rol edx, 9
        add edx, eax
        add ecx, dword[rbp - 160]
        mov esi, edx
        xor esi, eax
        and esi, r9d
        xor esi, eax
        add ecx, esi
        add ecx, -187363961
        rol ecx, 14
        add ecx, edx
        add r9d, dword[rbp - 64]
        mov esi, ecx
        xor esi, edx
        and esi, eax
        xor esi, edx
        add esi, r9d
        add esi, 1163531501
        rol esi, 20
        add esi, ecx
        mov edi, esi
        xor edi, ecx
        and edi, edx
        xor edi, ecx
        add eax, dword[rbp - 52]
        lea r8d, [rdi + rax]
        add r8d, -1444681467
        rol r8d, 5
        add r8d, esi
        mov eax, r8d
        xor eax, esi
        and eax, ecx
        xor eax, esi
        add edx, dword[rbp - 168]
        lea r15d, [rax + rdx]
        add r15d, -51403784
        rol r15d, 9
        add r15d, r8d
        mov eax, r15d
        xor eax, r8d
        and eax, esi
        xor eax, r8d
        add ecx, dword[rbp - 68]
        add eax, ecx
        add eax, 1735328473
        rol eax, 14
        add eax, r15d
        mov ecx, eax
        xor ecx, r15d
        and ecx, r8d
        xor ecx, r15d
        add esi, dword[rbp - 60]
        add esi, ecx
        add esi, -1926607734
        rol esi, 20
        add esi, eax
        xor edx, edx
        lea r10, [crash_L__const_md5_x_q1]
        lea r11, [md5_x.md5c3]
        lea rbx, [md5_x.sh3]
        xor r14d, r14d
crash_LBB12_3:
        mov r9d, r15d
        cmp r14, 16
        je crash_LBB12_4
        mov edi, eax
        xor edi, r9d
        xor edi, esi
        add edi, r8d
        movsxd rcx, dword[rdx + r10]
        add edi, dword[rbp + 4*rcx - 144]
        add edi, dword[rdx + r11]
        mov ecx, r14d
        and ecx, 3
        mov cl, byte[rbx + 4*rcx]
        mov r8d, edi
        shl r8d, cl
        neg cl
        shr edi, cl
        mov r15d, eax
        add r8d, esi
        add r8d, edi
        inc r14
        add rdx, 4
        mov eax, esi
        mov esi, r8d
        mov r8d, r9d
        jmp crash_LBB12_3
crash_LBB12_4:
        xor edx, edx
        lea r10, [md5_x.q4]
        lea r11, [md5_x.md5c4]
        lea rbx, [md5_x.sh4]
        xor r15d, r15d
crash_LBB12_5:
        mov r14d, r9d
        cmp r15, 16
        je crash_LBB12_9
        mov ecx, r14d
        not ecx
        or ecx, esi
        xor ecx, eax
        add r8d, ecx
        movsxd rcx, dword[rdx + r10]
        add r8d, dword[rbp + 4*rcx - 144]
        add r8d, dword[rdx + r11]
        mov ecx, r15d
        and ecx, 3
        mov cl, byte[rbx + 4*rcx]
        mov edi, r8d
        shl edi, cl
        neg cl
        shr r8d, cl
        add edi, esi
        add edi, r8d
        inc r15
        add rdx, 4
        mov r9d, eax
        mov eax, esi
        mov esi, edi
        mov r8d, r14d
        jmp crash_LBB12_5
crash_LBB12_9:
        add r8d, dword[rbp - 184]
        mov rcx, qword[rbp - 208]
        mov dword[rcx], r8d
        add esi, dword[rbp - 192]
        mov dword[rcx + 4], esi
        add eax, dword[rbp - 176]
        mov dword[rcx + 8], eax
        add r14d, dword[rbp - 200]
        mov dword[rcx + 12], r14d
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
md5_finish:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 88]
        lea r14, [rdi + 24]
        mov r15b, -128
crash_LBB13_1:
        mov ecx, eax
        mov byte[r14 + rcx], r15b
        xor r15d, r15d
        cmp eax, 63
        je crash_LBB13_6
        cmp eax, 55
        lea eax, [rax + 1]
        jne crash_LBB13_1
        jmp crash_LBB13_3
crash_LBB13_6:
        mov rdi, rbx
        mov rsi, r14
        call md5_x
        xor eax, eax
        jmp crash_LBB13_1
crash_LBB13_3:
        mov rax, qword[rbx + 16]
        lea rdx, [rbx + 80]
        xor ecx, ecx
crash_LBB13_4:
        cmp rcx, 64
        je crash_LBB13_7
        mov rsi, rax
        shr rsi, cl
        mov byte[rdx], sil
        add rcx, 8
        inc rdx
        jmp crash_LBB13_4
crash_LBB13_7:
        mov rdi, rbx
        mov rsi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp md5_x
crc32_init:
        push rbp
        mov rbp, rsp
        or dword[rdi], -1
        pop rbp
        ret
crc32_update:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        push 8
        pop rcx
crash_LBB15_2:
        sub rdx, 1
        jb crash_LBB15_6
        movzx r8d, byte[rsi]
        xor eax, r8d
        mov r8d, ecx
crash_LBB15_4:
        sub r8d, 1
        jb crash_LBB15_1
        mov r9d, eax
        shr r9d, 1
        and eax, 1
        neg eax
        and eax, -306674912
        xor eax, r9d
        jmp crash_LBB15_4
crash_LBB15_1:
        inc rsi
        jmp crash_LBB15_2
crash_LBB15_6:
        mov dword[rdi], eax
        pop rbp
        ret
crc32_finish:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        not eax
        bswap eax
        mov dword[rdi], eax
        pop rbp
        ret
crc32_oneshot:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        or dword[rdi], -1
        call crc32_update
        mov eax, dword[rbx]
        not eax
        bswap eax
        mov dword[rbx], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16
crash_LCPI18_0:
        dd 1732584193
        dd 4023233417
        dd 2562383102
        dd 271733878
md5_oneshot:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movaps xmm0, dqword[crash_LCPI18_0]
        movups dqword[rdi], xmm0
        and qword[rdi + 16], 0
        and dword[rdi + 88], 0
        call md5_update
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp md5_finish
sha2_224_oneshot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        call sha2_224_init
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        call sha256_update
        mov rdi, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp sha2_224_finish
sha2_256_oneshot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        call sha256_init
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        call sha256_update
        mov rdi, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp sha2_256_finish
sha256_oneshot:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp sha2_256_oneshot
        align 16
K:
        dd 1116352408
        dd 1899447441
        dd 3049323471
        dd 3921009573
        dd 961987163
        dd 1508970993
        dd 2453635748
        dd 2870763221
        dd 3624381080
        dd 310598401
        dd 607225278
        dd 1426881987
        dd 1925078388
        dd 2162078206
        dd 2614888103
        dd 3248222580
        dd 3835390401
        dd 4022224774
        dd 264347078
        dd 604807628
        dd 770255983
        dd 1249150122
        dd 1555081692
        dd 1996064986
        dd 2554220882
        dd 2821834349
        dd 2952996808
        dd 3210313671
        dd 3336571891
        dd 3584528711
        dd 113926993
        dd 338241895
        dd 666307205
        dd 773529912
        dd 1294757372
        dd 1396182291
        dd 1695183700
        dd 1986661051
        dd 2177026350
        dd 2456956037
        dd 2730485921
        dd 2820302411
        dd 3259730800
        dd 3345764771
        dd 3516065817
        dd 3600352804
        dd 4094571909
        dd 275423344
        dd 430227734
        dd 506948616
        dd 659060556
        dd 883997877
        dd 958139571
        dd 1322822218
        dd 1537002063
        dd 1747873779
        dd 1955562222
        dd 2024104815
        dd 2227730452
        dd 2361852424
        dd 2428436474
        dd 2756734187
        dd 3204031479
        dd 3329325298
        align 16
md5_x.md5c3:
        dd 4294588738
        dd 2272392833
        dd 1839030562
        dd 4259657740
        dd 2763975236
        dd 1272893353
        dd 4139469664
        dd 3200236656
        dd 681279174
        dd 3936430074
        dd 3572445317
        dd 76029189
        dd 3654602809
        dd 3873151461
        dd 530742520
        dd 3299628645
        align 16
crash_L__const_md5_x_q1:
        dd 5
        dd 8
        dd 11
        dd 14
        dd 1
        dd 4
        dd 7
        dd 10
        dd 13
        dd 0
        dd 3
        dd 6
        dd 9
        dd 12
        dd 15
        dd 2
        align 16
md5_x.sh3:
        dd 4
        dd 11
        dd 16
        dd 23
        align 16
md5_x.q4:
        dd 0
        dd 7
        dd 14
        dd 5
        dd 12
        dd 3
        dd 10
        dd 1
        dd 8
        dd 15
        dd 6
        dd 13
        dd 4
        dd 11
        dd 2
        dd 9
        align 16
md5_x.md5c4:
        dd 4096336452
        dd 1126891415
        dd 2878612391
        dd 4237533241
        dd 1700485571
        dd 2399980690
        dd 4293915773
        dd 2240044497
        dd 1873313359
        dd 4264355552
        dd 2734768916
        dd 1309151649
        dd 4149444226
        dd 3174756917
        dd 718787259
        dd 3951481745
        align 16
md5_x.sh4:
        dd 6
        dd 10
        dd 15
        dd 21
virtual at image_end

end virtual
