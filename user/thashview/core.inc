; Generated native x86-64 assembly.
md5_transform:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        xor eax, eax
thash_LBB0_1:
        cmp rax, 16
        je thash_LBB0_3
        mov ecx, dword[rsi + 4*rax]
        mov dword[rbp + 4*rax - 192], ecx
        inc rax
        jmp thash_LBB0_1
thash_LBB0_3:
        mov r8d, dword[rdi + 80]
        mov qword[rbp - 240], r8
        mov rax, rdi
        mov qword[rbp - 216], rdi
        mov edi, dword[rdi + 84]
        mov edx, dword[rax + 88]
        mov ecx, dword[rax + 92]
        mov eax, edx
        xor eax, ecx
        and eax, edi
        xor eax, ecx
        mov rsi, rcx
        mov qword[rbp - 232], rcx
        mov ebx, dword[rbp - 192]
        lea ecx, [r8 + rbx]
        mov qword[rbp - 200], rbx
        add eax, ecx
        add eax, -680876936
        rol eax, 7
        mov r9d, dword[rbp - 188]
        add eax, edi
        mov ecx, edi
        xor ecx, edx
        and ecx, eax
        xor ecx, edx
        mov r8, rdx
        mov qword[rbp - 224], rdx
        lea edx, [rsi + r9]
        mov r11, r9
        mov qword[rbp - 120], r9
        add ecx, edx
        add ecx, -389564586
        rol ecx, 12
        add ecx, eax
        mov edx, eax
        xor edx, edi
        and edx, ecx
        xor edx, edi
        mov qword[rbp - 208], rdi
        mov esi, dword[rbp - 184]
        mov qword[rbp - 80], rsi
        add esi, r8d
        add edx, esi
        add edx, 606105819
        rol edx, 17
        add edx, ecx
        mov esi, ecx
        xor esi, eax
        and esi, edx
        xor esi, eax
        mov r8d, dword[rbp - 180]
        mov qword[rbp - 112], r8
        add r8d, edi
        add esi, r8d
        add esi, -1044525330
        rol esi, 22
        add esi, edx
        mov r8d, edx
        xor r8d, ecx
        and r8d, esi
        xor r8d, ecx
        mov edi, dword[rbp - 176]
        mov dword[rbp - 60], edi
        add eax, edi
        add eax, r8d
        add eax, -176418897
        rol eax, 7
        add eax, esi
        mov r8d, esi
        xor r8d, edx
        and r8d, eax
        xor r8d, edx
        mov edi, dword[rbp - 172]
        mov dword[rbp - 48], edi
        add ecx, edi
        add ecx, r8d
        add ecx, 1200080426
        rol ecx, 12
        add ecx, eax
        mov r8d, eax
        xor r8d, esi
        and r8d, ecx
        xor r8d, esi
        mov r10d, dword[rbp - 168]
        add edx, r10d
        mov dword[rbp - 100], r10d
        add edx, r8d
        add edx, -1473231341
        rol edx, 17
        add edx, ecx
        mov r9d, ecx
        xor r9d, eax
        and r9d, edx
        xor r9d, eax
        mov edi, dword[rbp - 164]
        mov dword[rbp - 96], edi
        add esi, edi
        add esi, r9d
        add esi, -45705983
        rol esi, 22
        add esi, edx
        mov r9d, edx
        xor r9d, ecx
        and r9d, esi
        xor r9d, ecx
        mov edi, dword[rbp - 160]
        mov dword[rbp - 56], edi
        add eax, edi
        lea r14d, [r9 + rax]
        add r14d, 1770035416
        rol r14d, 7
        add r14d, esi
        mov eax, esi
        xor eax, edx
        and eax, r14d
        xor eax, edx
        mov edi, dword[rbp - 156]
        mov dword[rbp - 44], edi
        add ecx, edi
        add ecx, eax
        add ecx, -1958414417
        rol ecx, 12
        add ecx, r14d
        mov eax, r14d
        xor eax, esi
        and eax, ecx
        xor eax, esi
        mov r8d, dword[rbp - 152]
        add edx, r8d
        mov dword[rbp - 88], r8d
        lea r9d, [rax + rdx]
        add r9d, -42063
        rol r9d, 17
        add r9d, ecx
        mov eax, ecx
        xor eax, r14d
        and eax, r9d
        xor eax, r14d
        mov edi, dword[rbp - 148]
        add esi, edi
        mov dword[rbp - 68], edi
        add eax, esi
        add eax, -1990404162
        rol eax, 22
        add eax, r9d
        mov edx, r9d
        xor edx, ecx
        and edx, eax
        xor edx, ecx
        mov esi, dword[rbp - 144]
        mov dword[rbp - 64], esi
        add r14d, esi
        lea esi, [rdx + r14]
        add esi, 1804603682
        rol esi, 7
        add esi, eax
        mov r14d, eax
        xor r14d, r9d
        and r14d, esi
        xor r14d, r9d
        mov edx, dword[rbp - 140]
        mov dword[rbp - 52], edx
        add ecx, edx
        add r14d, ecx
        add r14d, -40341101
        rol r14d, 12
        add r14d, esi
        mov ecx, r14d
        and ecx, esi
        mov r12d, r14d
        not r12d
        mov r15d, eax
        and r15d, r12d
        or r15d, ecx
        mov ecx, dword[rbp - 136]
        mov dword[rbp - 84], ecx
        add r9d, ecx
        add r15d, r9d
        add r15d, -1502002290
        rol r15d, 17
        add r15d, r14d
        mov r9d, r15d
        and r9d, r14d
        mov r13d, r15d
        not r13d
        mov edx, esi
        and edx, r13d
        or edx, r9d
        mov ecx, dword[rbp - 132]
        add eax, ecx
        mov dword[rbp - 92], ecx
        add eax, edx
        add eax, 1236535329
        rol eax, 22
        add eax, r15d
        mov edx, eax
        and edx, r14d
        and r12d, r15d
        or r12d, edx
        add esi, r11d
        lea edx, [rsi + r12]
        add edx, -165796510
        rol edx, 5
        add edx, eax
        mov esi, edx
        and esi, r15d
        and r13d, eax
        or r13d, esi
        add r14d, r10d
        add r14d, r13d
        add r14d, -1069501632
        rol r14d, 9
        add r14d, edx
        mov esi, r14d
        xor esi, edx
        and esi, eax
        xor esi, edx
        add r15d, edi
        add r15d, esi
        add r15d, 643717713
        rol r15d, 14
        add r15d, r14d
        mov esi, r15d
        xor esi, r14d
        and esi, edx
        xor esi, r14d
        add eax, ebx
        add eax, esi
        add eax, -373897302
        rol eax, 20
        add eax, r15d
        mov esi, eax
        xor esi, r15d
        and esi, r14d
        xor esi, r15d
        mov ebx, dword[rbp - 48]
        add edx, ebx
        add edx, esi
        add edx, -701558691
        rol edx, 5
        add edx, eax
        mov esi, edx
        xor esi, eax
        and esi, r15d
        xor esi, eax
        add r14d, r8d
        add r14d, esi
        add r14d, 38016083
        rol r14d, 9
        add r14d, edx
        mov esi, r14d
        xor esi, edx
        and esi, eax
        xor esi, edx
        add r15d, ecx
        add r15d, esi
        add r15d, -660478335
        rol r15d, 14
        add r15d, r14d
        mov esi, r15d
        xor esi, r14d
        and esi, edx
        xor esi, r14d
        mov r11d, dword[rbp - 60]
        add eax, r11d
        add eax, esi
        add eax, -405537848
        rol eax, 20
        add eax, r15d
        mov esi, eax
        xor esi, r15d
        and esi, r14d
        xor esi, r15d
        add edx, dword[rbp - 44]
        add edx, esi
        add edx, 568446438
        rol edx, 5
        add edx, eax
        mov esi, edx
        xor esi, eax
        and esi, r15d
        xor esi, eax
        mov ecx, dword[rbp - 84]
        add r14d, ecx
        add r14d, esi
        add r14d, -1019803690
        rol r14d, 9
        add r14d, edx
        mov esi, r14d
        xor esi, edx
        and esi, eax
        xor esi, edx
        mov r9, qword[rbp - 112]
        add r15d, r9d
        add r15d, esi
        add r15d, -187363961
        rol r15d, 14
        add r15d, r14d
        mov esi, r15d
        xor esi, r14d
        and esi, edx
        xor esi, r14d
        mov r10d, dword[rbp - 56]
        add eax, r10d
        add eax, esi
        add eax, 1163531501
        rol eax, 20
        add eax, r15d
        mov esi, eax
        xor esi, r15d
        and esi, r14d
        xor esi, r15d
        mov r8d, dword[rbp - 52]
        add edx, r8d
        add edx, esi
        add edx, -1444681467
        rol edx, 5
        add edx, eax
        mov esi, edx
        xor esi, eax
        and esi, r15d
        xor esi, eax
        add r14d, dword[rbp - 80]
        add r14d, esi
        add r14d, -51403784
        rol r14d, 9
        add r14d, edx
        mov esi, r14d
        xor esi, edx
        and esi, eax
        xor esi, edx
        mov edi, dword[rbp - 96]
        add r15d, edi
        add r15d, esi
        add r15d, 1735328473
        rol r15d, 14
        add r15d, r14d
        mov esi, r15d
        xor esi, r14d
        and esi, edx
        xor esi, r14d
        add eax, dword[rbp - 64]
        lea r12d, [rsi + rax]
        add r12d, -1926607734
        rol r12d, 20
        add r12d, r15d
        mov eax, r12d
        xor eax, r15d
        mov esi, eax
        xor esi, r14d
        add edx, ebx
        lea r13d, [rsi + rdx]
        add r13d, -378558
        rol r13d, 4
        add r13d, r12d
        xor eax, r13d
        add r14d, r10d
        add eax, r14d
        add eax, -2022574463
        rol eax, 11
        add eax, r13d
        mov edx, r13d
        xor edx, r12d
        xor edx, eax
        add r15d, dword[rbp - 68]
        add edx, r15d
        add edx, 1839030562
        rol edx, 16
        add edx, eax
        mov esi, eax
        xor esi, r13d
        xor esi, edx
        add r12d, ecx
        lea r14d, [rsi + r12]
        add r14d, -35309556
        rol r14d, 23
        add r14d, edx
        mov esi, edx
        xor esi, eax
        xor esi, r14d
        add r13d, dword[rbp - 120]
        lea r15d, [rsi + r13]
        add r15d, -1530992060
        rol r15d, 4
        add r15d, r14d
        mov esi, r14d
        xor esi, edx
        xor esi, r15d
        add eax, r11d
        add eax, esi
        add eax, 1272893353
        rol eax, 11
        add eax, r15d
        mov esi, r15d
        xor esi, r14d
        xor esi, eax
        add edx, edi
        mov r10d, edi
        add edx, esi
        add edx, -155497632
        rol edx, 16
        add edx, eax
        mov esi, eax
        xor esi, r15d
        xor esi, edx
        mov r11d, dword[rbp - 88]
        add r14d, r11d
        add r14d, esi
        add r14d, -1094730640
        rol r14d, 23
        add r14d, edx
        mov esi, edx
        xor esi, eax
        xor esi, r14d
        add r15d, r8d
        add r15d, esi
        add r15d, 681279174
        rol r15d, 4
        add r15d, r14d
        mov esi, r14d
        xor esi, edx
        xor esi, r15d
        mov r8, qword[rbp - 200]
        add eax, r8d
        add eax, esi
        add eax, -358537222
        rol eax, 11
        add eax, r15d
        mov esi, r15d
        xor esi, r14d
        xor esi, eax
        add edx, r9d
        add edx, esi
        add edx, -722521979
        rol edx, 16
        add edx, eax
        mov esi, eax
        xor esi, r15d
        xor esi, edx
        mov r13d, dword[rbp - 100]
        add r14d, r13d
        lea r12d, [rsi + r14]
        add r12d, 76029189
        rol r12d, 23
        add r12d, edx
        mov esi, edx
        xor esi, eax
        xor esi, r12d
        add r15d, dword[rbp - 44]
        add r15d, esi
        add r15d, -640364487
        rol r15d, 4
        add r15d, r12d
        mov esi, r12d
        xor esi, edx
        xor esi, r15d
        mov edi, dword[rbp - 64]
        add eax, edi
        lea r14d, [rsi + rax]
        add r14d, -421815835
        rol r14d, 11
        add r14d, r15d
        mov eax, r15d
        xor eax, r12d
        xor eax, r14d
        mov r9d, dword[rbp - 92]
        add edx, r9d
        add eax, edx
        add eax, 530742520
        rol eax, 16
        add eax, r14d
        mov edx, r14d
        xor edx, r15d
        xor edx, eax
        add r12d, dword[rbp - 80]
        add edx, r12d
        add edx, -995338651
        add r15d, r8d
        rol edx, 23
        add edx, eax
        mov esi, r14d
        not esi
        or esi, edx
        xor esi, eax
        lea ebx, [rsi + r15]
        add ebx, -198630844
        add r14d, r10d
        rol ebx, 6
        add ebx, edx
        mov esi, eax
        not esi
        or esi, ebx
        xor esi, edx
        lea r8d, [rsi + r14]
        add r8d, 1126891415
        rol r8d, 10
        add eax, ecx
        add r8d, ebx
        mov ecx, edx
        not ecx
        or ecx, r8d
        xor ecx, ebx
        add ecx, eax
        add ecx, -1416354905
        add edx, dword[rbp - 48]
        rol ecx, 15
        add ecx, r8d
        mov eax, ebx
        not eax
        or eax, ecx
        xor eax, r8d
        add eax, edx
        add eax, -57434055
        add ebx, edi
        rol eax, 21
        add eax, ecx
        mov edx, r8d
        not edx
        or edx, eax
        xor edx, ecx
        lea esi, [rdx + rbx]
        add esi, 1700485571
        add r8d, dword[rbp - 112]
        rol esi, 6
        add esi, eax
        mov edx, ecx
        not edx
        or edx, esi
        xor edx, eax
        add r8d, edx
        add r8d, -1894986606
        rol r8d, 10
        add ecx, r11d
        add r8d, esi
        mov edx, eax
        not edx
        or edx, r8d
        xor edx, esi
        add ecx, edx
        add ecx, -1051523
        add eax, dword[rbp - 120]
        rol ecx, 15
        add ecx, r8d
        mov edx, esi
        not edx
        or edx, ecx
        xor edx, r8d
        add eax, edx
        add eax, -2054922799
        add esi, dword[rbp - 56]
        rol eax, 21
        add eax, ecx
        mov edx, r8d
        not edx
        or edx, eax
        xor edx, ecx
        add esi, edx
        add esi, 1873313359
        add r8d, r9d
        rol esi, 6
        add esi, eax
        mov edx, ecx
        not edx
        or edx, esi
        xor edx, eax
        add r8d, edx
        add r8d, -30611744
        rol r8d, 10
        add ecx, r13d
        add r8d, esi
        mov edx, eax
        not edx
        or edx, r8d
        xor edx, esi
        add ecx, edx
        add ecx, -1560198380
        add eax, dword[rbp - 52]
        rol ecx, 15
        add ecx, r8d
        mov edx, esi
        not edx
        or edx, ecx
        xor edx, r8d
        add eax, edx
        add eax, 1309151649
        rol eax, 21
        add eax, ecx
        add esi, dword[rbp - 60]
        mov edx, r8d
        not edx
        or edx, eax
        xor edx, ecx
        add edx, esi
        add edx, -145523070
        rol edx, 6
        add edx, eax
        add r8d, dword[rbp - 68]
        mov esi, ecx
        not esi
        or esi, edx
        xor esi, eax
        add esi, r8d
        add esi, -1120210379
        rol esi, 10
        add esi, edx
        add ecx, dword[rbp - 80]
        mov r8d, eax
        not r8d
        or r8d, esi
        xor r8d, edx
        add ecx, r8d
        add ecx, 718787259
        rol ecx, 15
        add ecx, esi
        add eax, dword[rbp - 44]
        mov r8d, edx
        not r8d
        or r8d, ecx
        xor r8d, esi
        add eax, r8d
        add eax, -343485551
        add edx, dword[rbp - 240]
        rol eax, 21
        mov r8, qword[rbp - 216]
        mov dword[r8 + 80], edx
        mov rdx, qword[rbp - 208]
        add edx, ecx
        add edx, eax
        mov dword[r8 + 84], edx
        add ecx, dword[rbp - 224]
        mov dword[r8 + 88], ecx
        add esi, dword[rbp - 232]
        mov dword[r8 + 92], esi
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
thash_LCPI1_0:
        dd 1732584193
        dd 4023233417
        dd 2562383102
        dd 271733878
md5_init:
        push rbp
        mov rbp, rsp
        and dword[rdi + 64], 0
        and qword[rdi + 72], 0
        movaps xmm0, dqword[thash_LCPI1_0]
        movups dqword[rdi + 80], xmm0
        pop rbp
        ret
md5_update:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        xor r12d, r12d
thash_LBB2_1:
        cmp rbx, r12
        je thash_LBB2_5
        mov al, byte[r14 + r12]
        mov ecx, dword[r15 + 64]
        mov byte[r15 + rcx], al
        mov eax, dword[r15 + 64]
        inc eax
        mov dword[r15 + 64], eax
        cmp eax, 64
        jne thash_LBB2_4
        mov rdi, r15
        mov rsi, r15
        call md5_transform
        add qword[r15 + 72], 512
        and dword[r15 + 64], 0
thash_LBB2_4:
        inc r12
        jmp thash_LBB2_1
thash_LBB2_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
md5_final:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov eax, dword[rdi + 64]
        mov byte[rdi + rax], -128
        cmp rax, 56
        mov r14, rdi
        jae thash_LBB3_3
thash_LBB3_1:
        cmp rax, 55
        je thash_LBB3_6
        mov byte[rdi + rax + 1], 0
        inc rax
        jmp thash_LBB3_1
thash_LBB3_3:
        cmp rax, 62
        ja thash_LBB3_5
        mov byte[rdi + rax + 1], 0
        inc rax
        jmp thash_LBB3_3
thash_LBB3_5:
        mov rsi, r14
        call md5_transform
        push 56
        pop rdx
        mov rdi, r14
        xor esi, esi
        call memset
        mov rdi, r14
thash_LBB3_6:
        mov eax, dword[rdi + 64]
        shl eax, 3
        add rax, qword[rdi + 72]
        mov qword[rdi + 72], rax
        mov byte[rdi + 56], al
        mov byte[rdi + 57], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rdi + 58], cl
        mov ecx, eax
        shr ecx, 24
        mov byte[rdi + 59], cl
        mov rcx, rax
        shr rcx, 32
        mov byte[rdi + 60], cl
        mov rcx, rax
        shr rcx, 40
        mov byte[rdi + 61], cl
        mov rcx, rax
        shr rcx, 48
        mov byte[rdi + 62], cl
        shr rax, 56
        mov byte[rdi + 63], al
        mov rsi, r14
        call md5_transform
        add rbx, 12
        xor ecx, ecx
thash_LBB3_7:
        cmp rcx, 32
        je thash_LBB3_9
        mov eax, dword[r14 + 80]
        shr eax, cl
        mov byte[rbx - 12], al
        mov eax, dword[r14 + 84]
        shr eax, cl
        mov byte[rbx - 8], al
        mov eax, dword[r14 + 88]
        shr eax, cl
        mov byte[rbx - 4], al
        mov eax, dword[r14 + 92]
        shr eax, cl
        mov byte[rbx], al
        add rcx, 8
        inc rbx
        jmp thash_LBB3_7
thash_LBB3_9:
        pop rbx
        pop r14
        pop rbp
        ret
sha1_transform:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 328
        xor eax, eax
thash_LBB4_1:
        cmp rax, 16
        je thash_LBB4_2
        mov ecx, dword[rsi + 4*rax]
        bswap ecx
        mov dword[rbp + 4*rax - 368], ecx
        inc rax
        jmp thash_LBB4_1
thash_LBB4_2:
        push 16
        pop rax
thash_LBB4_3:
        cmp rax, 80
        je thash_LBB4_5
        mov ecx, dword[rbp + 4*rax - 400]
        xor ecx, dword[rbp + 4*rax - 380]
        xor ecx, dword[rbp + 4*rax - 424]
        xor ecx, dword[rbp + 4*rax - 432]
        rol ecx, 1
        mov dword[rbp + 4*rax - 368], ecx
        inc rax
        jmp thash_LBB4_3
thash_LBB4_5:
        mov r8d, dword[rdi + 80]
        mov eax, dword[rdi + 84]
        mov edx, dword[rdi + 88]
        mov r15d, dword[rdi + 92]
        mov r10d, dword[rdi + 96]
        mov r9d, dword[rdi + 100]
        xor r11d, r11d
        mov r13d, r8d
        mov esi, eax
        mov r12d, edx
        mov dword[rbp - 44], r15d
        mov dword[rbp - 48], r10d
thash_LBB4_6:
        mov ebx, r15d
        mov r15d, r12d
        mov r14d, r13d
        cmp r11, 20
        je thash_LBB4_7
        mov r12d, r14d
        rol r12d, 5
        mov r13d, r15d
        xor r13d, ebx
        and r13d, esi
        xor r13d, ebx
        add r10d, r12d
        add r10d, r13d
        add r10d, r9d
        add r10d, dword[rbp + 4*r11 - 368]
        mov r12d, esi
        rol r12d, 30
        inc r11
        mov r13d, r10d
        mov esi, r14d
        mov r10d, ebx
        jmp thash_LBB4_6
thash_LBB4_7:
        mov r12d, dword[rdi + 104]
        push 20
        pop r13
thash_LBB4_8:
        mov r11d, ebx
        mov ebx, r15d
        mov r9d, r14d
        cmp r13, 40
        je thash_LBB4_9
        mov r15d, r9d
        rol r15d, 5
        mov r14d, ebx
        xor r14d, esi
        xor r14d, r11d
        add r14d, r15d
        add r14d, r10d
        add r14d, r12d
        add r14d, dword[rbp + 4*r13 - 368]
        mov r15d, esi
        rol r15d, 30
        inc r13
        mov esi, r9d
        mov r10d, r11d
        jmp thash_LBB4_8
thash_LBB4_9:
        mov r12d, dword[rdi + 108]
        push 40
        pop r13
thash_LBB4_10:
        mov ecx, r11d
        mov r11d, ebx
        mov r15d, r9d
        cmp r13, 60
        je thash_LBB4_11
        mov r9d, r15d
        rol r9d, 5
        mov ebx, ecx
        xor ebx, r11d
        and ebx, esi
        mov r14d, ecx
        and r14d, r11d
        xor r14d, ebx
        add r10d, r9d
        add r10d, r14d
        add r10d, r12d
        add r10d, dword[rbp + 4*r13 - 368]
        mov ebx, esi
        rol ebx, 30
        inc r13
        mov r9d, r10d
        mov esi, r15d
        mov r10d, ecx
        jmp thash_LBB4_10
thash_LBB4_11:
        mov r9d, dword[rdi + 112]
        push 60
        pop r12
thash_LBB4_12:
        mov ebx, ecx
        mov ecx, r11d
        mov r13d, r15d
        cmp r12, 80
        je thash_LBB4_14
        mov r11d, r13d
        rol r11d, 5
        mov r15d, ecx
        xor r15d, esi
        xor r15d, ebx
        add r15d, r11d
        add r15d, r10d
        add r15d, r9d
        add r15d, dword[rbp + 4*r12 - 368]
        mov r11d, esi
        rol r11d, 30
        inc r12
        mov esi, r13d
        mov r10d, ebx
        jmp thash_LBB4_12
thash_LBB4_14:
        add r13d, r8d
        mov dword[rdi + 80], r13d
        add esi, eax
        mov dword[rdi + 84], esi
        add ecx, edx
        mov dword[rdi + 88], ecx
        add ebx, dword[rbp - 44]
        mov dword[rdi + 92], ebx
        add r10d, dword[rbp - 48]
        mov dword[rdi + 96], r10d
        add rsp, 328
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
thash_LCPI5_0:
        dd 1732584193
        dd 4023233417
        dd 2562383102
        dd 271733878
thash_LCPI5_1:
        dd 3285377520
        dd 1518500249
        dd 1859775393
        dd 2400959708
sha1_init:
        push rbp
        mov rbp, rsp
        and dword[rdi + 64], 0
        and qword[rdi + 72], 0
        movaps xmm0, dqword[thash_LCPI5_0]
        movups dqword[rdi + 80], xmm0
        movaps xmm0, dqword[thash_LCPI5_1]
        movups dqword[rdi + 96], xmm0
        mov dword[rdi + 112], -899497514
        pop rbp
        ret
sha1_update:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        xor r12d, r12d
thash_LBB6_1:
        cmp rbx, r12
        je thash_LBB6_5
        mov al, byte[r14 + r12]
        mov ecx, dword[r15 + 64]
        mov byte[r15 + rcx], al
        mov eax, dword[r15 + 64]
        inc eax
        mov dword[r15 + 64], eax
        cmp eax, 64
        jne thash_LBB6_4
        mov rdi, r15
        mov rsi, r15
        call sha1_transform
        add qword[r15 + 72], 512
        and dword[r15 + 64], 0
thash_LBB6_4:
        inc r12
        jmp thash_LBB6_1
thash_LBB6_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sha1_final:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rdi + 64]
        mov byte[rdi + rax], -128
        cmp rax, 56
        jae thash_LBB7_1
thash_LBB7_4:
        cmp rax, 55
        je thash_LBB7_7
        mov byte[rbx + rax + 1], 0
        inc rax
        jmp thash_LBB7_4
thash_LBB7_1:
        inc eax
thash_LBB7_2:
        cmp eax, 63
        ja thash_LBB7_6
        mov byte[rbx + rax], 0
        inc rax
        jmp thash_LBB7_2
thash_LBB7_6:
        mov rdi, rbx
        mov rsi, rbx
        call sha1_transform
        push 56
        pop rdx
        mov rdi, rbx
        xor esi, esi
        call memset
thash_LBB7_7:
        mov eax, dword[rbx + 64]
        shl eax, 3
        add rax, qword[rbx + 72]
        mov qword[rbx + 72], rax
        mov byte[rbx + 63], al
        mov byte[rbx + 62], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rbx + 61], cl
        mov ecx, eax
        shr ecx, 24
        mov byte[rbx + 60], cl
        mov rcx, rax
        shr rcx, 32
        mov byte[rbx + 59], cl
        mov rcx, rax
        shr rcx, 40
        mov byte[rbx + 58], cl
        mov rcx, rax
        shr rcx, 48
        mov byte[rbx + 57], cl
        shr rax, 56
        mov byte[rbx + 56], al
        mov rdi, rbx
        mov rsi, rbx
        call sha1_transform
        push 24
        pop rcx
        push -4
        pop rax
thash_LBB7_8:
        test rax, rax
        je thash_LBB7_10
        mov edx, dword[rbx + 80]
        shr edx, cl
        mov byte[r14 + rax + 4], dl
        mov edx, dword[rbx + 84]
        shr edx, cl
        mov byte[r14 + rax + 8], dl
        mov edx, dword[rbx + 88]
        shr edx, cl
        mov byte[r14 + rax + 12], dl
        mov edx, dword[rbx + 92]
        shr edx, cl
        mov byte[r14 + rax + 16], dl
        mov edx, dword[rbx + 96]
        shr edx, cl
        mov byte[r14 + rax + 20], dl
        add ecx, -8
        inc rax
        jmp thash_LBB7_8
thash_LBB7_10:
        pop rbx
        pop r14
        pop rbp
        ret
sha256_transform:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        xor eax, eax
thash_LBB8_1:
        cmp rax, 16
        je thash_LBB8_2
        mov ecx, dword[rsi + 4*rax]
        bswap ecx
        mov dword[rbp + 4*rax - 336], ecx
        inc rax
        jmp thash_LBB8_1
thash_LBB8_2:
        push 16
        pop rax
thash_LBB8_3:
        cmp rax, 64
        je thash_LBB8_5
        mov ecx, dword[rbp + 4*rax - 344]
        mov edx, ecx
        rol edx, 15
        mov esi, ecx
        rol esi, 13
        xor esi, edx
        shr ecx, 10
        xor ecx, esi
        add ecx, dword[rbp + 4*rax - 364]
        mov edx, dword[rbp + 4*rax - 396]
        mov esi, edx
        rol esi, 25
        mov r8d, edx
        rol r8d, 14
        xor r8d, esi
        shr edx, 3
        add ecx, dword[rbp + 4*rax - 400]
        xor edx, r8d
        add ecx, edx
        mov dword[rbp + 4*rax - 336], ecx
        inc rax
        jmp thash_LBB8_3
thash_LBB8_5:
        mov r9d, dword[rdi + 80]
        mov ebx, dword[rdi + 84]
        mov ecx, dword[rdi + 88]
        mov r8d, dword[rdi + 92]
        mov edx, dword[rdi + 96]
        mov r15d, dword[rdi + 100]
        mov r14d, dword[rdi + 104]
        mov qword[rbp - 80], rdi
        mov r11d, dword[rdi + 108]
        xor eax, eax
        lea rdi, [k]
        mov dword[rbp - 52], ecx
        mov dword[rbp - 56], r8d
        mov dword[rbp - 60], edx
        mov dword[rbp - 64], r15d
        mov dword[rbp - 68], r14d
        mov dword[rbp - 72], r11d
        mov dword[rbp - 48], ebx
        mov dword[rbp - 44], r9d
thash_LBB8_6:
        mov r13d, r14d
        mov r14d, r15d
        mov r15d, edx
        mov r12d, ecx
        cmp rax, 256
        je thash_LBB8_8
        mov ecx, r15d
        rol ecx, 26
        mov edx, r15d
        rol edx, 21
        mov esi, r15d
        rol esi, 7
        xor edx, ecx
        xor esi, edx
        mov ecx, r14d
        xor ecx, r13d
        and ecx, r15d
        xor ecx, r13d
        add r11d, ecx
        add r11d, esi
        add r11d, dword[rax + rdi]
        add r11d, dword[rbp + rax - 336]
        mov r10d, r9d
        mov edx, r9d
        mov esi, ebx
        mov ecx, ebx
        xor ebx, r12d
        and ebx, r9d
        and esi, r12d
        xor esi, ebx
        mov ebx, r9d
        rol r9d, 30
        rol r10d, 19
        xor r10d, r9d
        rol edx, 10
        xor edx, r10d
        add esi, edx
        mov edx, r8d
        add edx, r11d
        add esi, r11d
        add rax, 4
        mov r8d, r12d
        mov r11d, r13d
        mov r9d, esi
        jmp thash_LBB8_6
thash_LBB8_8:
        add r9d, dword[rbp - 44]
        mov rax, qword[rbp - 80]
        mov dword[rax + 80], r9d
        add ebx, dword[rbp - 48]
        mov dword[rax + 84], ebx
        add r12d, dword[rbp - 52]
        mov dword[rax + 88], r12d
        add r8d, dword[rbp - 56]
        mov dword[rax + 92], r8d
        add r15d, dword[rbp - 60]
        mov dword[rax + 96], r15d
        add r14d, dword[rbp - 64]
        mov dword[rax + 100], r14d
        add r13d, dword[rbp - 68]
        mov dword[rax + 104], r13d
        add r11d, dword[rbp - 72]
        mov dword[rax + 108], r11d
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
thash_LCPI9_0:
        dd 1779033703
        dd 3144134277
        dd 1013904242
        dd 2773480762
thash_LCPI9_1:
        dd 1359893119
        dd 2600822924
        dd 528734635
        dd 1541459225
sha256_init:
        push rbp
        mov rbp, rsp
        and dword[rdi + 64], 0
        and qword[rdi + 72], 0
        movaps xmm0, dqword[thash_LCPI9_0]
        movups dqword[rdi + 80], xmm0
        movaps xmm0, dqword[thash_LCPI9_1]
        movups dqword[rdi + 96], xmm0
        pop rbp
        ret
sha256_update:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        xor r12d, r12d
thash_LBB10_1:
        mov r12d, r12d
        cmp rbx, r12
        jbe thash_LBB10_5
        mov al, byte[r14 + r12]
        mov ecx, dword[r15 + 64]
        mov byte[r15 + rcx], al
        mov eax, dword[r15 + 64]
        inc eax
        mov dword[r15 + 64], eax
        cmp eax, 64
        jne thash_LBB10_4
        mov rdi, r15
        mov rsi, r15
        call sha256_transform
        add qword[r15 + 72], 512
        and dword[r15 + 64], 0
thash_LBB10_4:
        inc r12d
        jmp thash_LBB10_1
thash_LBB10_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sha256_final:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rdi + 64]
        mov byte[rdi + rax], -128
        cmp rax, 56
        jae thash_LBB11_1
thash_LBB11_4:
        cmp rax, 55
        je thash_LBB11_7
        mov byte[rbx + rax + 1], 0
        inc rax
        jmp thash_LBB11_4
thash_LBB11_1:
        inc eax
thash_LBB11_2:
        cmp eax, 63
        ja thash_LBB11_6
        mov byte[rbx + rax], 0
        inc rax
        jmp thash_LBB11_2
thash_LBB11_6:
        mov rdi, rbx
        mov rsi, rbx
        call sha256_transform
        push 56
        pop rdx
        mov rdi, rbx
        xor esi, esi
        call memset
thash_LBB11_7:
        mov eax, dword[rbx + 64]
        shl eax, 3
        add rax, qword[rbx + 72]
        mov qword[rbx + 72], rax
        mov byte[rbx + 63], al
        mov byte[rbx + 62], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rbx + 61], cl
        mov ecx, eax
        shr ecx, 24
        mov byte[rbx + 60], cl
        mov rcx, rax
        shr rcx, 32
        mov byte[rbx + 59], cl
        mov rcx, rax
        shr rcx, 40
        mov byte[rbx + 58], cl
        mov rcx, rax
        shr rcx, 48
        mov byte[rbx + 57], cl
        shr rax, 56
        mov byte[rbx + 56], al
        mov rdi, rbx
        mov rsi, rbx
        call sha256_transform
        push 24
        pop rcx
        push -4
        pop rax
thash_LBB11_8:
        test rax, rax
        je thash_LBB11_10
        mov edx, dword[rbx + 80]
        shr edx, cl
        mov byte[r14 + rax + 4], dl
        mov edx, dword[rbx + 84]
        shr edx, cl
        mov byte[r14 + rax + 8], dl
        mov edx, dword[rbx + 88]
        shr edx, cl
        mov byte[r14 + rax + 12], dl
        mov edx, dword[rbx + 92]
        shr edx, cl
        mov byte[r14 + rax + 16], dl
        mov edx, dword[rbx + 96]
        shr edx, cl
        mov byte[r14 + rax + 20], dl
        mov edx, dword[rbx + 100]
        shr edx, cl
        mov byte[r14 + rax + 24], dl
        mov edx, dword[rbx + 104]
        shr edx, cl
        mov byte[r14 + rax + 28], dl
        mov edx, dword[rbx + 108]
        shr edx, cl
        mov byte[r14 + rax + 32], dl
        add ecx, -8
        inc rax
        jmp thash_LBB11_8
thash_LBB11_10:
        pop rbx
        pop r14
        pop rbp
        ret
checksum_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        test rdi, rdi
        je thash_LBB12_3
        mov rsi, rdi
        cmp byte[rdi], 0
        je thash_LBB12_3
        mov qword[file_path], rsi
        jmp thash_LBB12_4
thash_LBB12_3:
        call choose_path
        mov rsi, rax
        mov qword[file_path], rax
        test rax, rax
        je thash_LBB12_70
thash_LBB12_4:
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js thash_LBB12_69
        push 6
        pop rdi
        mov rsi, rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push -1
        pop rsi
        mov rcx, qword[file_path]
thash_LBB12_6:
        cmp byte[rcx + rsi + 1], 0
        lea rsi, [rsi + 1]
        jne thash_LBB12_6
        xor eax, eax
        mov edi, esi
        sub edi, 44
        cmovb edi, eax
        add rcx, rdi
        lea rdx, [title_text]
thash_LBB12_8:
        lea r8, [rdi + rax]
        cmp r8, rsi
        jae thash_LBB12_10
        mov r8b, byte[rcx + rax]
        mov byte[rax + rdx], r8b
        inc rax
        jmp thash_LBB12_8
thash_LBB12_10:
        lea rcx, [rax + 18]
        xor esi, esi
        lea rdi, [thash_L_str_2]
thash_LBB12_11:
        cmp rsi, 18
        je thash_LBB12_13
        mov r8b, byte[rsi + rdi]
        lea r9, [rax + rsi]
        mov byte[rdx + r9], r8b
        inc rsi
        jmp thash_LBB12_11
thash_LBB12_13:
        lea rdx, [title_text]
        push 13
        pop rbx
        push 35
        pop rsi
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 11
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        movzx ecx, ax
        shr eax, 16
        mov edx, 359
        cmp ecx, edx
        cmovb edx, ecx
        mov ecx, 591
        cmp eax, ecx
        cmovb ecx, eax
        shl ecx, 16
        or ecx, edx
        push 31
        pop rsi
        mov edx, 8192665
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        call refresh
        push 15
        pop r14
        push 3
        pop r15
        push -1
        pop r12
        lea rbx, [entry_text]
thash_LBB12_14:
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        test r13b, 1
        je thash_LBB12_22
        call key_event
        mov edi, eax
        sar edi, 8
        cmp edi, 28
        je thash_LBB12_20
        cmp edi, 1
        je thash_LBB12_68
        cmp edi, 331
        sete cl
        mov edx, dword[cursor]
        test edx, edx
        setne sil
        and sil, cl
        cmp sil, 1
        jne thash_LBB12_36
        dec edx
        jmp thash_LBB12_19
thash_LBB12_20:
        call compare_hash
        jmp thash_LBB12_21
thash_LBB12_36:
        cmp edi, 333
        sete sil
        mov ecx, dword[entry_len]
        cmp edx, ecx
        setl r8b
        and r8b, sil
        cmp r8b, 1
        jne thash_LBB12_38
        inc edx
thash_LBB12_19:
        mov dword[cursor], edx
thash_LBB12_21:
        call refresh
thash_LBB12_22:
        test r13b, 2
        je thash_LBB12_14
        call click_event
        test eax, eax
        js thash_LBB12_14
        movzx ecx, ax
        lea edx, [rax - 393216]
        cmp edx, 5242879
        ja thash_LBB12_28
        shr eax, 16
        add al, -6
        movzx eax, al
        mov dl, 30
        div dl
        movzx edx, ah
        cmp dl, 19
        ja thash_LBB12_62
        lea edx, [rcx - 10]
        movzx edi, al
        cmp edx, 59
        ja thash_LBB12_41
        call compute
        jmp thash_LBB12_62
thash_LBB12_28:
        add eax, -6291456
        cmp eax, 1310719
        ja thash_LBB12_62
        lea eax, [rcx - 540]
        cmp eax, 44
        ja thash_LBB12_45
        push 13
        pop rdi
        push 4
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle thash_LBB12_62
        dec rax
        lea rdi, [rbp - 112]
        mov rsi, rax
        call clip_text
        cmp rax, 64
        ja thash_LBB12_62
        xor ecx, ecx
thash_LBB12_33:
        cmp rax, rcx
        je thash_LBB12_59
        mov dl, byte[rbp + rcx - 112]
        test dl, dl
        je thash_LBB12_58
        mov byte[rcx + rbx], dl
        inc rcx
        jmp thash_LBB12_33
thash_LBB12_38:
        cmp edi, 335
        je thash_LBB12_47
        cmp edi, 327
        jne thash_LBB12_48
        and dword[cursor], 0
        jmp thash_LBB12_21
thash_LBB12_41:
        add ecx, -610
        cmp ecx, 41
        ja thash_LBB12_62
        imul rdx, rdi, 65
        lea rax, [sums]
        cmp byte[rdx + rax], 0
        je thash_LBB12_62
        lea rax, [sums]
        add rdx, rax
        lea rax, [digest_bytes]
        movsxd rcx, dword[rax + 4*rdi]
        add rcx, rcx
        push 13
        pop rdi
        push 6
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js thash_LBB12_62
        push 13
        pop rdi
        push 63
        pop rsi
        lea rdx, [thash_L_str_3]
        push 20
        jmp thash_LBB12_60
thash_LBB12_45:
        lea eax, [rcx - 592]
        cmp eax, 59
        ja thash_LBB12_50
        call compare_hash
        jmp thash_LBB12_62
thash_LBB12_47:
        mov dword[cursor], ecx
        jmp thash_LBB12_21
thash_LBB12_48:
        movsxd rsi, ecx
        test edx, edx
        setne r8b
        cmp edi, 14
        sete r9b
        test r9b, r8b
        je thash_LBB12_52
        dec edx
        mov dword[cursor], edx
        jmp thash_LBB12_53
thash_LBB12_50:
        lea eax, [rcx - 10]
        cmp eax, 524
        ja thash_LBB12_62
        shr eax, 3
        cmp ecx, 14
        mov ecx, 0
        cmovb eax, ecx
        mov ecx, dword[entry_len]
        cmp eax, ecx
        cmovge eax, ecx
        mov dword[cursor], eax
        jmp thash_LBB12_62
thash_LBB12_52:
        cmp edx, ecx
        setl r8b
        cmp edi, 339
        sete dil
        test dil, r8b
        je thash_LBB12_63
thash_LBB12_53:
        movsxd rax, edx
thash_LBB12_54:
        cmp rax, rsi
        jge thash_LBB12_56
        mov dl, byte[rax + rbx + 1]
        mov byte[rax + rbx], dl
        inc rax
        jmp thash_LBB12_54
thash_LBB12_56:
        dec ecx
thash_LBB12_57:
        mov dword[entry_len], ecx
        and dword[color], 0
        jmp thash_LBB12_21
thash_LBB12_58:
        mov rax, rcx
thash_LBB12_59:
        mov dword[entry_len], eax
        mov dword[cursor], eax
        mov byte[rax + rbx], 0
        and dword[color], 0
        push 13
        pop rdi
        push 63
        pop rsi
        lea rdx, [thash_L_str_17]
        push 22
thash_LBB12_60:
        pop rcx
        push 6
        pop r8
        call native_call
thash_LBB12_62:
        call refresh
        jmp thash_LBB12_14
thash_LBB12_63:
        movzx edi, al
        add edi, -32
        cmp edi, 95
        setb dil
        cmp ecx, 64
        setl r8b
        and r8b, dil
        cmp r8b, 1
        jne thash_LBB12_21
        movsxd rdi, edx
thash_LBB12_65:
        cmp rsi, rdi
        jl thash_LBB12_67
        mov r8b, byte[rsi + rbx]
        mov byte[rsi + rbx + 1], r8b
        dec rsi
        jmp thash_LBB12_65
thash_LBB12_67:
        inc edx
        mov dword[cursor], edx
        mov byte[rdi + rbx], al
        inc ecx
        jmp thash_LBB12_57
thash_LBB12_68:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
thash_LBB12_69:
        lea rdx, [thash_L_str_1]
        push 13
        pop rdi
        push 63
        pop rsi
        push 15
        jmp thash_LBB12_71
thash_LBB12_70:
        lea rdx, [thash_L_str]
        push 13
        pop rdi
        push 63
        pop rsi
        push 17
thash_LBB12_71:
        pop rcx
        push 2
        pop r8
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
refresh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r12d, r12d
        push 125
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 665
        mov r8d, 15790320
        call box
        push 6
        pop rbx
        push 1
        pop r13
        lea r14, [sums]
thash_LBB13_1:
        cmp r12, 195
        je thash_LBB13_3
        cmp r12, 65
        lea rcx, [thash_L_str_6]
        lea rax, [thash_L_str_5]
        cmove rcx, rax
        lea r15, [thash_L_str_14]
        lea rax, [thash_L_str_13]
        cmove r15, rax
        test r12, r12
        lea rax, [thash_L_str_4]
        cmove rcx, rax
        lea rax, [thash_L_str_12]
        cmove r15, rax
        push 10
        pop rdi
        mov esi, ebx
        push 60
        pop rdx
        push 1
        pop r8
        call button
        cmp byte[r12 + r14], 0
        lea rdx, [r14 + r12]
        cmove rdx, r15
        mov eax, dword[working]
        cmp r13, rax
        lea rax, [thash_L_str_7]
        cmove rdx, rax
        mov eax, dword[failed]
        cmp r13, rax
        lea rax, [thash_L_str_8]
        cmove rdx, rax
        lea esi, [rbx + 4]
        push 80
        pop rdi
        xor ecx, ecx
        call write_text
        mov edi, 610
        mov esi, ebx
        push 42
        pop rdx
        lea rcx, [thash_L_str_9]
        xor r8d, r8d
        call button
        add ebx, 30
        add r12, 65
        inc r13
        jmp thash_LBB13_1
thash_LBB13_3:
        push 10
        pop rdi
        push 97
        pop rsi
        push 19
        pop rcx
        mov edx, 525
        mov r8d, 9539985
        call box
        push 11
        pop rdi
        push 98
        pop rbx
        push 17
        pop rcx
        mov esi, ebx
        mov edx, 523
        mov r8d, 16777215
        call box
        mov ecx, dword[color]
        lea rdx, [entry_text]
        push 14
        pop rdi
        mov esi, ebx
        call write_text
        mov eax, dword[cursor]
        lea edi, [8*rax + 14]
        push 114
        pop rsi
        push 6
        pop rdx
        push 1
        pop rbx
        mov ecx, ebx
        xor r8d, r8d
        call box
        lea rcx, [thash_L_str_10]
        push 96
        pop r14
        push 45
        pop rdx
        mov edi, 540
        mov esi, r14d
        xor r8d, r8d
        call button
        lea rcx, [thash_L_str_11]
        push 60
        pop rdx
        mov edi, 592
        mov esi, r14d
        mov r8d, ebx
        call button
        push 125
        pop rsi
        mov edi, 665
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
compare_hash:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[color], 16711680
        lea rbx, [sums]
        lea rcx, [digest_bytes]
        mov eax, dword[entry_len]
        xor edi, edi
thash_LBB14_1:
        cmp rdi, 3
        je thash_LBB14_10
        mov edx, dword[rcx]
        add edx, edx
        cmp eax, edx
        je thash_LBB14_4
        inc rdi
        add rbx, 65
        add rcx, 4
        jmp thash_LBB14_1
thash_LBB14_4:
        cmp byte[rbx], 0
        jne thash_LBB14_7
        call compute
        test eax, eax
        je thash_LBB14_10
        mov eax, dword[entry_len]
thash_LBB14_7:
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        lea rdx, [entry_text]
thash_LBB14_8:
        cmp rax, rcx
        je thash_LBB14_12
        mov sil, byte[rbx]
        inc rbx
        cmp sil, byte[rcx + rdx]
        lea rcx, [rcx + 1]
        je thash_LBB14_8
thash_LBB14_10:
        cmp dword[color], 425222
        je thash_LBB14_13
        lea rdx, [thash_L_str_16]
        push 13
        pop rdi
        push 63
        pop rsi
        push 31
        pop rcx
        push 3
        jmp thash_LBB14_14
thash_LBB14_12:
        mov dword[color], 425222
thash_LBB14_13:
        lea rdx, [thash_L_str_15]
        push 13
        pop rdi
        push 63
        pop rsi
        push 23
        pop rcx
        push 4
thash_LBB14_14:
        pop r8
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
        align 16
thash_LCPI15_0:
        dd 1779033703
        dd 3144134277
        dd 1013904242
        dd 2773480762
thash_LCPI15_1:
        dd 1359893119
        dd 2600822924
        dd 528734635
        dd 1541459225
thash_LCPI15_2:
        dd 1732584193
        dd 4023233417
        dd 2562383102
        dd 271733878
thash_LCPI15_3:
        dd 3285377520
        dd 1518500249
        dd 1859775393
        dd 2400959708
compute:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov ebx, edi
        lea r13d, [rbx + 1]
        mov dword[working], r13d
        and dword[failed], 0
        movsxd r12, edi
        imul r15, r12, 65
        lea rax, [sums]
        mov byte[r15 + rax], 0
        call refresh
        mov rsi, qword[file_path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js thash_LBB15_13
        mov r14, rax
        test ebx, ebx
        mov qword[rbp - 64], r15
        mov qword[rbp - 56], r12
        mov dword[rbp - 44], r13d
        je thash_LBB15_2
        and dword[rbp - 120], 0
        and qword[rbp - 112], 0
        cmp ebx, 1
        jne thash_LBB15_5
        movaps xmm0, dqword[thash_LCPI15_2]
        movups dqword[rbp - 104], xmm0
        movaps xmm0, dqword[thash_LCPI15_3]
        movups dqword[rbp - 88], xmm0
        mov dword[rbp - 72], -899497514
        jmp thash_LBB15_6
thash_LBB15_13:
        and dword[working], 0
        jmp thash_LBB15_14
thash_LBB15_2:
        and dword[rbp - 120], 0
        and qword[rbp - 112], 0
        movaps xmm0, dqword[thash_LCPI15_2]
        movups dqword[rbp - 104], xmm0
        jmp thash_LBB15_6
thash_LBB15_5:
        movaps xmm0, dqword[thash_LCPI15_0]
        movups dqword[rbp - 104], xmm0
        movaps xmm0, dqword[thash_LCPI15_1]
        movups dqword[rbp - 88], xmm0
thash_LBB15_6:
        lea r15, [chunk]
        push 5
        pop r12
thash_LBB15_7:
        mov ecx, 4096
        mov rdi, r12
        mov rsi, r14
        mov rdx, r15
        xor r8d, r8d
        call native_call
        mov r13, rax
        test rax, rax
        jle thash_LBB15_15
        lea rdi, [rbp - 184]
        mov rsi, r15
        mov rdx, r13
        test ebx, ebx
        je thash_LBB15_9
        cmp ebx, 1
        jne thash_LBB15_12
        call sha1_update
        jmp thash_LBB15_7
thash_LBB15_9:
        call md5_update
        jmp thash_LBB15_7
thash_LBB15_12:
        call sha256_update
        jmp thash_LBB15_7
thash_LBB15_15:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and dword[working], 0
        test r13, r13
        mov r13d, dword[rbp - 44]
        je thash_LBB15_16
thash_LBB15_14:
        mov dword[failed], r13d
        xor eax, eax
        jmp thash_LBB15_24
thash_LBB15_16:
        cmp ebx, 1
        je thash_LBB15_19
        test ebx, ebx
        mov rbx, qword[rbp - 64]
        lea r14, [sums]
        mov r15, qword[rbp - 56]
        lea rdi, [rbp - 184]
        lea rsi, [rbp - 224]
        jne thash_LBB15_20
        call md5_final
        jmp thash_LBB15_21
thash_LBB15_19:
        lea rdi, [rbp - 184]
        lea rsi, [rbp - 224]
        call sha1_final
        mov rbx, qword[rbp - 64]
        lea r14, [sums]
        mov r15, qword[rbp - 56]
        jmp thash_LBB15_21
thash_LBB15_20:
        call sha256_final
thash_LBB15_21:
        lea rax, [digest_bytes]
        movsxd rax, dword[rax + 4*r15]
        xor ecx, ecx
        test eax, eax
        mov edx, 0
        cmovg edx, eax
        lea rsi, [rbx + r14]
        inc rsi
        lea rdi, [thash_L__const_compute_hex]
thash_LBB15_22:
        cmp rdx, rcx
        je thash_LBB15_23
        movzx r8d, byte[rbp + rcx - 224]
        mov r9d, r8d
        shr r9d, 4
        mov r9b, byte[r9 + rdi]
        mov byte[rsi + 2*rcx - 1], r9b
        and r8d, 15
        mov r8b, byte[r8 + rdi]
        mov byte[rsi + 2*rcx], r8b
        inc rcx
        jmp thash_LBB15_22
thash_LBB15_23:
        add r14, rbx
        mov byte[r14 + 2*rax], 0
        push 1
        pop rax
thash_LBB15_24:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 2660
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        xor esi, esi
thash_LBB16_1:
        cmp rsi, rax
        je thash_LBB16_6
        xor edi, edi
thash_LBB16_3:
        cmp rcx, rdi
        je thash_LBB16_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp thash_LBB16_3
thash_LBB16_4:
        inc rsi
        add rdx, 2660
        jmp thash_LBB16_1
thash_LBB16_6:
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
        push rax
        mov r13d, r8d
        mov qword[rbp - 48], rcx
        mov r12d, edx
        mov r14d, esi
        mov r15d, edi
        push 20
        pop rcx
        mov r8d, 9539985
        call box
        lea edi, [r15 + 1]
        lea esi, [r14 + 1]
        add r12d, -2
        test r13d, r13d
        mov eax, 13948116
        mov r8d, 425222
        cmove r8d, eax
        mov ebx, 16777215
        cmove ebx, r13d
        push 18
        pop rcx
        mov edx, r12d
        call box
        add r15d, 4
        add r14d, 3
        mov edi, r15d
        mov esi, r14d
        mov rdx, qword[rbp - 48]
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp write_text
write_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        movsxd rcx, r15d
        mov edx, r12d
        imul rcx, rcx, 2660
        lea rcx, [rcx + 4*rdx]
        mov rsi, 4301258752
        add rsi, rcx
thash_LBB18_1:
        movzx edi, byte[r14]
        test rdi, rdi
        je thash_LBB18_11
        cmp rdx, 657
        ja thash_LBB18_11
        add rdx, 8
        shl edi, 4
        add rdi, rax
        mov r8, rsi
        xor r9d, r9d
thash_LBB18_4:
        cmp r9, 16
        je thash_LBB18_12
        xor ecx, ecx
thash_LBB18_6:
        cmp rcx, 8
        je thash_LBB18_7
        movzx r10d, byte[rdi + r9]
        shl r10d, cl
        test r10b, r10b
        jns thash_LBB18_10
        mov dword[r8 + 4*rcx], ebx
thash_LBB18_10:
        inc rcx
        jmp thash_LBB18_6
thash_LBB18_7:
        inc r9
        add r8, 2660
        jmp thash_LBB18_4
thash_LBB18_12:
        inc r14
        add rsi, 32
        jmp thash_LBB18_1
thash_LBB18_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16
k:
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
thash_L_str:
        db 78,111,32,102,105,108,101,32,115,101,108,101,99,116,101,100,33,0
thash_L_str_1:
        db 70,105,108,101,32,110,111,116,32,102,111,117,110,100,33,0
thash_L_str_2:
        db 32,45,32,116,104,97,115,104,118,105,101,119,32,50,46,54,46,50,0
        align 4
digest_bytes:
        dd 16
        dd 20
        dd 32
thash_L_str_3:
        db 67,111,112,105,101,100,32,116,111,32,99,108,105,112,98,111,97,114,100,33,0
thash_L_str_4:
        db 77,68,53,58,0
thash_L_str_5:
        db 83,72,65,49,58,0
thash_L_str_6:
        db 83,72,65,50,53,54,58,0
thash_L_str_7:
        db 80,108,101,97,115,101,32,119,97,105,116,33,32,67,97,108,99,117,108,97,116,105,110,103,32,99,104,101,99,107,115,117,109,46,46,46,0
thash_L_str_8:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,102,105,108,101,0
thash_L_str_9:
        db 67,111,112,121,0
thash_L_str_10:
        db 80,97,115,116,101,0
thash_L_str_11:
        db 67,111,109,112,97,114,101,0
thash_L_str_12:
        db 67,108,105,99,107,32,116,104,101,32,39,77,68,53,58,39,32,98,117,116,116,111,110,32,116,111,32,115,104,111,119,32,116,104,101,32,109,100,53,45,99,104,101,99,107,115,117,109,33,0
thash_L_str_13:
        db 67,108,105,99,107,32,116,104,101,32,39,83,72,65,49,58,39,32,98,117,116,116,111,110,32,116,111,32,115,104,111,119,32,116,104,101,32,115,104,97,49,45,99,104,101,99,107,115,117,109,33,0
thash_L_str_14:
        db 67,108,105,99,107,32,116,104,101,32,39,83,72,65,50,53,54,58,39,32,98,117,116,116,111,110,32,116,111,32,115,104,111,119,32,116,104,101,32,115,104,97,50,53,54,45,99,104,101,99,107,115,117,109,33,0
thash_L_str_15:
        db 84,104,101,32,99,104,101,99,107,115,117,109,32,109,97,116,99,104,101,115,32,58,41,0
thash_L_str_16:
        db 84,104,101,32,99,104,101,99,107,115,117,109,32,100,111,101,115,32,110,111,116,32,109,97,116,99,104,33,32,58,40,0
        align 16
thash_L__const_compute_hex:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
thash_L_str_17:
        db 80,97,115,116,101,100,32,102,114,111,109,32,99,108,105,112,98,111,97,114,100,33,0
virtual at thash_bss
        align 8
file_path:
        rb 8
        align 16
title_text:
        rb 64
        align 16
sums:
        rb 195
        align 4
cursor:
        rb 4
        align 4
entry_len:
        rb 4
        align 4
working:
        rb 4
        align 4
failed:
        rb 4
        align 16
entry_text:
        rb 65
        align 4
color:
        rb 4
        align 16
chunk:
        rb 4096
end virtual
