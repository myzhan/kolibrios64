; Generated native x86-64 assembly.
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
digest_LBB0_1:
        cmp rax, 16
        je digest_LBB0_2
        mov ecx, dword[rsi + 4*rax]
        bswap ecx
        mov dword[rbp + 4*rax - 336], ecx
        inc rax
        jmp digest_LBB0_1
digest_LBB0_2:
        push 16
        pop rax
digest_LBB0_3:
        cmp rax, 64
        je digest_LBB0_5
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
        jmp digest_LBB0_3
digest_LBB0_5:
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
digest_LBB0_6:
        mov r13d, r14d
        mov r14d, r15d
        mov r15d, edx
        mov r12d, ecx
        cmp rax, 256
        je digest_LBB0_8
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
        jmp digest_LBB0_6
digest_LBB0_8:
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
digest_LCPI1_0:
        dd 1779033703
        dd 3144134277
        dd 1013904242
        dd 2773480762
digest_LCPI1_1:
        dd 1359893119
        dd 2600822924
        dd 528734635
        dd 1541459225
sha256_init:
        push rbp
        mov rbp, rsp
        and dword[rdi + 64], 0
        and qword[rdi + 72], 0
        movaps xmm0, dqword[digest_LCPI1_0]
        movups dqword[rdi + 80], xmm0
        movaps xmm0, dqword[digest_LCPI1_1]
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
digest_LBB2_1:
        mov r12d, r12d
        cmp rbx, r12
        jbe digest_LBB2_5
        mov al, byte[r14 + r12]
        mov ecx, dword[r15 + 64]
        mov byte[r15 + rcx], al
        mov eax, dword[r15 + 64]
        inc eax
        mov dword[r15 + 64], eax
        cmp eax, 64
        jne digest_LBB2_4
        mov rdi, r15
        mov rsi, r15
        call sha256_transform
        add qword[r15 + 72], 512
        and dword[r15 + 64], 0
digest_LBB2_4:
        inc r12d
        jmp digest_LBB2_1
digest_LBB2_5:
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
        jae digest_LBB3_1
digest_LBB3_4:
        cmp rax, 55
        je digest_LBB3_7
        mov byte[rbx + rax + 1], 0
        inc rax
        jmp digest_LBB3_4
digest_LBB3_1:
        inc eax
digest_LBB3_2:
        cmp eax, 63
        ja digest_LBB3_6
        mov byte[rbx + rax], 0
        inc rax
        jmp digest_LBB3_2
digest_LBB3_6:
        mov rdi, rbx
        mov rsi, rbx
        call sha256_transform
        push 56
        pop rdx
        mov rdi, rbx
        xor esi, esi
        call memset
digest_LBB3_7:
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
digest_LBB3_8:
        test rax, rax
        je digest_LBB3_10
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
        jmp digest_LBB3_8
digest_LBB3_10:
        pop rbx
        pop r14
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
virtual at CMM_DATA

assert $ = CMM_DATA
end virtual
