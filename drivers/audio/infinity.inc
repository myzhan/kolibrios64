; Generated native x86-64 assembly.
infinity_shutdown:
        cmp dword[queued], 0
        je infinity_LBB0_2
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call sound_call
        pop rbp
infinity_LBB0_2:
        and dword[queued], 0
        ret
infinity_pump:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov eax, dword[sweep]
        inc eax
        mov dword[sweep], eax
        test al, 31
        jne infinity_LBB1_2
        call reap
infinity_LBB1_2:
        mov dword[rbp - 44], 0
        push 60
        pop rdx
        xor eax, eax
        lea rsi, [voices]
infinity_LBB1_3:
        cmp rdx, 3900
        je infinity_LBB1_4
        xor ecx, ecx
        cmp dword[rdx + rsi - 44], 0
        setne cl
        or eax, ecx
        mov ecx, dword[rbp - 44]
        or ecx, dword[rdx + rsi]
        mov dword[rbp - 44], ecx
        add rdx, 120
        jmp infinity_LBB1_3
infinity_LBB1_4:
        mov ecx, dword[queued]
        or ecx, dword[rbp - 44]
        je infinity_LBB1_7
        mov dword[rbp - 48], eax
        call sound_pending
        push 1
        pop rcx
        cmp rax, -12
        jne infinity_LBB1_8
        mov eax, ecx
        jmp infinity_LBB1_7
infinity_LBB1_8:
        test rax, rax
        js infinity_LBB1_9
        mov ecx, dword[queued]
        lea rsi, [voices+92]
        lea rbx, [voices]
infinity_LBB1_15:
        mov edi, ecx
        cmp rax, rdi
        jge infinity_LBB1_23
        mov rdi, rsi
        xor r8d, r8d
infinity_LBB1_17:
        cmp r8, 32
        je infinity_LBB1_18
        imul r10, r8, 120
        lea r9, [rbx + r10]
        mov r11d, dword[r10 + rbx + 88]
        add qword[r10 + rbx + 104], r11
        xor r10d, r10d
infinity_LBB1_20:
        cmp r10, 3
        je infinity_LBB1_21
        mov r11d, dword[rdi + 4*r10]
        mov dword[rdi + 4*r10 - 4], r11d
        inc r10
        jmp infinity_LBB1_20
infinity_LBB1_21:
        and dword[r9 + 100], 0
        inc r8
        add rdi, 120
        jmp infinity_LBB1_17
infinity_LBB1_18:
        dec ecx
        mov dword[queued], ecx
        jmp infinity_LBB1_15
infinity_LBB1_23:
        mov rax, rdx
        dec rax
        cmp rax, 4
        push 2
        pop rax
        cmovb eax, edx
        mov dword[rbp - 60], eax
infinity_LBB1_24:
        cmp dword[rbp - 44], 0
        je infinity_LBB1_25
        cmp ecx, eax
        jae infinity_LBB1_25
        mov ecx, 2048
        xor eax, eax
        lea rdi, [accumulator]
        rep stosd
        lea rax, [voices+80]
        mov qword[rbp - 80], rax
        xor eax, eax
        mov dword[rbp - 44], 0
infinity_LBB1_28:
        cmp rax, 32
        mov rcx, rax
        lea rax, [voices]
        je infinity_LBB1_29
        mov qword[rbp - 104], rcx
        imul rbx, rcx, 120
        add rbx, rax
        lea rax, [accumulator]
        mov qword[rbp - 96], rax
        xor r14d, r14d
        mov qword[rbp - 88], rbx
infinity_LBB1_34:
        mov eax, dword[rbx + 60]
        cmp r14, 1024
        je infinity_LBB1_35
        test eax, eax
        je infinity_LBB1_54
        mov r15d, dword[rbx + 52]
        mov r8d, dword[rbx + 20]
        mov edx, dword[rbx + 32]
        lea ecx, [rdx + r15]
        lea edi, [rcx + rdx]
        mov eax, dword[rbx + 48]
        cmp r8d, 536870912
        mov r9d, 0
        cmove r9d, r15d
        mov dword[rbp - 64], edi
        cmp edi, eax
        cmovbe r9d, ecx
        cmp r8d, 134217728
        mov qword[rbp - 128], r14
        mov dword[rbp - 52], eax
        mov qword[rbp - 120], rcx
        mov qword[rbp - 112], rdx
        mov dword[rbp - 68], r8d
        jne infinity_LBB1_39
        lea eax, [rdx + rdx]
        cmp dword[rbx + 56], eax
        cmovb r9d, r15d
infinity_LBB1_39:
        mov dword[rbp - 56], r9d
        mov r12d, dword[rbx + 36]
        xor r14d, r14d
infinity_LBB1_40:
        cmp r14, 2
        je infinity_LBB1_41
        mov r13, qword[rbp - 88]
        mov rdi, r13
        mov esi, r15d
        mov edx, r14d
        call read_sample
        mov ebx, eax
        mov rdi, r13
        mov esi, dword[rbp - 56]
        mov edx, r14d
        call read_sample
        sub eax, ebx
        cdqe
        imul rax, r12
        cqo
        mov ecx, 48000
        idiv rcx
        add eax, ebx
        mov rcx, qword[rbp - 80]
        imul eax, dword[rcx + 4*r14]
        sar eax, 15
        mov rcx, qword[rbp - 96]
        add dword[rcx + 4*r14], eax
        inc r14
        jmp infinity_LBB1_40
infinity_LBB1_41:
        mov rbx, qword[rbp - 88]
        add r12d, dword[rbx + 28]
        mov dword[rbx + 36], r12d
        cmp r12d, 48000
        mov r14, qword[rbp - 128]
        jae infinity_LBB1_42
infinity_LBB1_53:
        inc r14
        add qword[rbp - 96], 8
        jmp infinity_LBB1_34
infinity_LBB1_42:
        add r12d, -48000
        mov dword[rbx + 36], r12d
        mov rsi, qword[rbp - 120]
        mov dword[rbx + 52], esi
        mov eax, dword[rbp - 68]
        cmp eax, 536870912
        jne infinity_LBB1_45
        mov eax, dword[rbp - 64]
        cmp eax, dword[rbp - 52]
        jbe infinity_LBB1_53
        and dword[rbx + 60], 0
        and dword[rbx + 52], 0
        jmp infinity_LBB1_53
infinity_LBB1_45:
        mov ecx, dword[rbp - 52]
        cmp esi, ecx
        jne infinity_LBB1_47
        and dword[rbx + 52], 0
        xor esi, esi
infinity_LBB1_47:
        cmp eax, 134217728
        jne infinity_LBB1_50
        mov eax, dword[rbx + 56]
        mov rcx, qword[rbp - 112]
        sub eax, ecx
        mov dword[rbx + 56], eax
        cmp eax, ecx
        jae infinity_LBB1_53
        and dword[rbx + 60], 0
        jmp infinity_LBB1_53
infinity_LBB1_50:
        test esi, esi
        setne al
        shr ecx, 1
        mov edx, ecx
        cmp esi, ecx
        setne cl
        test al, cl
        jne infinity_LBB1_53
        mov rdi, rsi
        test edi, edi
        mov eax, 4278190081
        mov qword[rbp - 160], rax
        mov eax, dword[rbx + 16]
        mov dword[rbp - 152], eax
        mov eax, 0
        cmovne edx, eax
        mov dword[rbp - 148], edx
        and qword[rbp - 144], 0
        mov rdx, qword[rbx + 8]
        push 10
        pop rdi
        push 56
        pop rsi
        lea rcx, [rbp - 160]
        xor r8d, r8d
        call sound_call
        test rax, rax
        jns infinity_LBB1_53
        mov rax, 4294967296
        mov qword[rbx + 60], rax
        jmp infinity_LBB1_53
infinity_LBB1_35:
        mov r14d, 1024
        jmp infinity_LBB1_55
infinity_LBB1_54:
        xor eax, eax
infinity_LBB1_55:
        mov ecx, dword[queued]
        mov dword[rbx + 4*rcx + 88], r14d
        or dword[rbp - 44], eax
        mov rax, qword[rbp - 104]
        inc rax
        add qword[rbp - 80], 120
        jmp infinity_LBB1_28
infinity_LBB1_29:
        lea rax, [accumulator]
        xor ecx, ecx
infinity_LBB1_30:
        cmp rcx, 4096
        je infinity_LBB1_31
        mov edx, dword[rax]
        cmp edx, -32767
        mov esi, -32768
        cmovl edx, esi
        mov esi, 32767
        cmp edx, esi
        cmovge edx, esi
        lea rsi, [output_pcm]
        mov word[rcx + rsi], dx
        add rcx, 2
        add rax, 4
        jmp infinity_LBB1_30
infinity_LBB1_31:
        mov ecx, 4096
        push 13
        pop rdi
        push 61
        pop rsi
        lea rdx, [output_pcm]
        push 2
        pop r8
        call sound_call
        cmp rax, 4096
        jne infinity_LBB1_9
        mov ecx, dword[queued]
        inc ecx
        mov dword[queued], ecx
        mov eax, dword[rbp - 60]
        cmp eax, 3
        jae infinity_LBB1_24
infinity_LBB1_25:
        push 1
        pop rax
infinity_LBB1_7:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
infinity_LBB1_9:
        xor ebx, ebx
infinity_LBB1_10:
        mov eax, dword[rbp - 48]
        cmp rbx, 3840
        je infinity_LBB1_7
        lea r15, [voices]
        lea r14, [r15 + rbx]
        mov rdi, r14
        call active
        test eax, eax
        je infinity_LBB1_13
        mov dword[rbx + r15 + 64], 1
        mov rdi, r14
        call stop_voice
infinity_LBB1_13:
        add rbx, 120
        jmp infinity_LBB1_10
reap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r13d, r13d
        lea rbx, [voices]
        push 37
        pop r14
        push -1
        pop r15
infinity_LBB2_1:
        cmp r13, 3840
        je infinity_LBB2_6
        cmp dword[r13 + rbx + 16], 0
        je infinity_LBB2_5
        lea r12, [rbx + r13]
        mov rdx, qword[r12]
        push 10
        pop rdi
        mov rsi, r14
        mov rcx, r15
        xor r8d, r8d
        call sound_call
        test rax, rax
        jns infinity_LBB2_5
        mov rdi, r12
        call release_voice
infinity_LBB2_5:
        add r13, 120
        jmp infinity_LBB2_1
infinity_LBB2_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
active:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
infinity_LBB3_1:
        cmp rcx, 4
        je infinity_LBB3_3
        cmp dword[rdi + 4*rcx + 88], 0
        lea rcx, [rcx + 1]
        je infinity_LBB3_1
        jmp infinity_LBB3_4
infinity_LBB3_3:
        mov eax, dword[rdi + 60]
infinity_LBB3_4:
        pop rbp
        ret
stop_voice:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call elapsed
        mov qword[rbx + 104], rax
        and dword[rbx + 60], 0
        xorps xmm0, xmm0
        movups dqword[rbx + 88], xmm0
        xor edi, edi
        lea rbx, [voices]
infinity_LBB4_1:
        lea r14, [rdi + 120]
        cmp r14, 3960
        je infinity_LBB4_4
        add rdi, rbx
        call active
        mov rdi, r14
        test eax, eax
        je infinity_LBB4_1
        pop rbx
        pop r14
        pop rbp
        ret
infinity_LBB4_4:
        pop rbx
        pop r14
        pop rbp
        jmp infinity_shutdown
        align 8
infinity_LCPI5_0:
        dq 0x4048000000000000
infinity_LCPI5_1:
        dq 0xc048000000000000
service_proc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, qword[rdi + 8]
        push -1
        pop rbx
        cmp r14, 20
        ja infinity_LBB5_94
        mov r13, rdx
        mov r12, rdi
        lea rax, [service_proc.out_size]
        movzx edx, byte[r14 + rax]
        cmp qword[rdi + 24], rdx
        jne infinity_LBB5_94
        mov r15, rsi
        mov ecx, r14d
        and ecx, 30
        mov rax, qword[r12 + 16]
        cmp ecx, 8
        jne infinity_LBB5_4
        add rax, -4097
        cmp rax, -4088
        jae infinity_LBB5_6
        jmp infinity_LBB5_94
infinity_LBB5_4:
        lea rcx, [service_proc.in_size]
        movzx ecx, byte[r14 + rcx]
        cmp rax, rcx
        jne infinity_LBB5_94
        test r14, r14
        je infinity_LBB5_22
infinity_LBB5_6:
        mov qword[rbp - 48], rdx
        mov qword[rbp - 56], 0
        push 10
        pop rdi
        push 36
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call sound_call
        test rax, rax
        jle infinity_LBB5_94
        mov rsi, rax
        mov qword[rbp - 64], r15
        mov r9, qword[r12 + 16]
        cmp r9, 8
        jb infinity_LBB5_9
        mov eax, dword[r12 + 36]
        mov qword[rbp - 56], rax
infinity_LBB5_9:
        mov r15d, dword[r12 + 32]
        cmp r14, 1
        mov rdx, qword[rbp - 48]
        jne infinity_LBB5_18
        mov eax, r15d
        and eax, -65536
        mov r14d, 134217728
        cmovne r14d, eax
        cmp r14d, 134217728
        setne al
        lea ecx, [r14 - 268435456]
        test ecx, -268500992
        setne cl
        and r15d, 65535
        sete dl
        test dl, al
        jne infinity_LBB5_94
        and al, cl
        jne infinity_LBB5_94
        cmp r15d, 36
        ja infinity_LBB5_94
        cmp r14d, 536870912
        sete al
        mov rcx, qword[rbp - 56]
        add ecx, -33554433
        cmp ecx, -33554432
        setb cl
        test al, cl
        jne infinity_LBB5_94
        mov qword[rbp - 48], rsi
        call reap
        lea rdx, [voices+16]
        xor ecx, ecx
        push 32
        pop rax
infinity_LBB5_15:
        cmp rcx, 32
        je infinity_LBB5_47
        cmp dword[rdx], 0
        je infinity_LBB5_46
        inc rcx
        add rdx, 120
        jmp infinity_LBB5_15
infinity_LBB5_18:
        xor r13d, r13d
        lea r8, [voices]
infinity_LBB5_19:
        cmp r13, 3840
        je infinity_LBB5_94
        cmp dword[r13 + r8 + 16], r15d
        je infinity_LBB5_26
        add r13, 120
        jmp infinity_LBB5_19
infinity_LBB5_22:
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call sound_call
        test rax, rax
        sets cl
        cmp rax, -12
        setne al
        test cl, al
        jne infinity_LBB5_94
        mov dword[r15], 16777473
infinity_LBB5_24:
        push 4
infinity_LBB5_25:
        pop rbx
        jmp infinity_LBB5_94
infinity_LBB5_26:
        test r15d, r15d
        je infinity_LBB5_94
        cmp qword[r13 + r8], rsi
        jne infinity_LBB5_94
        lea eax, [r14 - 8]
        cmp eax, 2
        jb infinity_LBB5_54
        lea r15, [r8 + r13]
        cmp r14d, 20
        je infinity_LBB5_58
        cmp r14d, 3
        je infinity_LBB5_71
        cmp r14d, 4
        je infinity_LBB5_61
        cmp r14d, 5
        je infinity_LBB5_80
        cmp r14d, 6
        je infinity_LBB5_65
        cmp r14d, 7
        je infinity_LBB5_62
        cmp r14d, 10
        je infinity_LBB5_87
        cmp r14d, 11
        je infinity_LBB5_68
        cmp r14d, 12
        je infinity_LBB5_90
        cmp r14d, 13
        mov rcx, qword[rbp - 56]
        je infinity_LBB5_76
        cmp r14d, 14
        je infinity_LBB5_81
        cmp r14d, 15
        je infinity_LBB5_78
        cmp r14d, 16
        mov rdx, qword[rbp - 48]
        je infinity_LBB5_64
        cmp r14d, 17
        je infinity_LBB5_73
        cmp r14d, 18
        je infinity_LBB5_70
        cmp r14d, 19
        jne infinity_LBB5_77
        movsd xmm0, qword[r13 + r8 + 112]
        movsd qword[rbp - 56], xmm0
        mov rdi, r15
        call elapsed
        mov rdx, qword[rbp - 48]
        cvtsi2sd xmm0, rax
        divsd xmm0, qword[infinity_LCPI5_0]
        addsd xmm0, qword[rbp - 56]
        mov rax, qword[rbp - 64]
        movsd qword[rax], xmm0
        jmp infinity_LBB5_93
infinity_LBB5_46:
        mov eax, ecx
infinity_LBB5_47:
        cmp eax, 32
        je infinity_LBB5_94
        cmp dword[serial], -1
        je infinity_LBB5_94
        mov eax, eax
        imul rax, rax, 120
        lea r12, [voices]
        add r12, rax
        mov rdi, r12
        mov esi, r15d
        call configure
        cmp r14d, 134217728
        mov eax, 65536
        mov rdx, qword[rbp - 56]
        cmove edx, eax
        cmp r14d, 268435456
        jne infinity_LBB5_52
        mov eax, dword[r12 + 28]
        mov esi, dword[r12 + 32]
        cmp eax, 12000
        mov cl, 11
        sbb cl, -1
        cmp eax, 24000
        movzx edx, cl
        push 13
        pop rcx
        cmovb ecx, edx
        mov rdx, rsi
        shl edx, cl
        cmp r15d, 19
        jb infinity_LBB5_52
        cmp eax, 48000
        sete cl
        shl edx, cl
infinity_LBB5_52:
        mov qword[rbp - 56], rdx
        mov edx, edx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call sound_call
        test rax, rax
        jle infinity_LBB5_94
        mov qword[r12 + 40], rax
        mov rax, qword[rbp - 56]
        mov dword[r12 + 48], eax
        mov dword[r12 + 20], r14d
        mov rax, qword[rbp - 48]
        mov qword[r12], rax
        mov qword[r12 + 8], r13
        mov eax, dword[serial]
        inc eax
        mov dword[serial], eax
        mov dword[r12 + 16], eax
        mov rcx, qword[rbp - 64]
        mov dword[rcx], eax
        mov rdi, r12
        call gains
        xor esi, esi
        cmp r15d, 19
        setae sil
        mov rdi, r12
        call reset_voice
        jmp infinity_LBB5_24
infinity_LBB5_54:
        add r12, 40
        add r9d, -8
        mov eax, dword[r13 + r8 + 20]
        cmp r14, 8
        jne infinity_LBB5_82
        cmp eax, 134217728
        mov rdx, qword[rbp - 56]
        je infinity_LBB5_94
        mov eax, dword[r13 + r8 + 48]
        sub eax, edx
        setbe cl
        cmp r9d, eax
        seta al
        or al, cl
        jne infinity_LBB5_94
        mov edi, edx
        add rdi, qword[r13 + r8 + 40]
        mov edx, r9d
        mov rsi, r12
        call memcpy
        xor ebx, ebx
        jmp infinity_LBB5_94
infinity_LBB5_58:
        cmp dword[r13 + r8 + 64], 0
        jne infinity_LBB5_94
        mov rbx, r8
        mov rdi, r15
        call active
        test eax, eax
        je infinity_LBB5_95
        mov eax, 2147483647
        and eax, dword[r13 + rbx + 104]
        inc eax
        jmp infinity_LBB5_79
infinity_LBB5_61:
        mov eax, dword[r13 + r8 + 24]
        jmp infinity_LBB5_75
infinity_LBB5_62:
        cmp dword[r13 + r8 + 20], 536870912
        jne infinity_LBB5_94
        mov eax, dword[r13 + r8 + 52]
        jmp infinity_LBB5_75
infinity_LBB5_64:
        mov eax, dword[r13 + r8 + 48]
        jmp infinity_LBB5_75
infinity_LBB5_65:
        cmp dword[r13 + r8 + 20], 536870912
        jne infinity_LBB5_94
        mov r14, qword[rbp - 56]
        cmp r14d, dword[r13 + r8 + 48]
        jae infinity_LBB5_94
        mov rdi, r15
        mov rbx, r8
        call stop_voice
        mov rdx, qword[rbp - 48]
        mov dword[r13 + rbx + 52], r14d
        and dword[r13 + rbx + 36], 0
        jmp infinity_LBB5_93
infinity_LBB5_68:
        cmp dword[r13 + r8 + 20], 134217728
        je infinity_LBB5_94
        mov rdi, r15
        call stop_voice
        jmp infinity_LBB5_92
infinity_LBB5_70:
        mov rax, qword[r12 + 36]
        mov qword[r13 + r8 + 112], rax
        mov rdi, r15
        mov rbx, r8
        call elapsed
        mov rdx, qword[rbp - 48]
        cvtsi2sd xmm0, rax
        divsd xmm0, qword[infinity_LCPI5_1]
        addsd xmm0, qword[r13 + rbx + 112]
        movsd qword[r13 + rbx + 112], xmm0
        jmp infinity_LBB5_93
infinity_LBB5_71:
        cmp dword[r13 + r8 + 20], 268435456
        sete al
        mov r14, qword[rbp - 56]
        lea ecx, [r14 - 37]
        cmp ecx, -36
        setb cl
        or cl, al
        jne infinity_LBB5_94
        mov rdi, r15
        mov rbx, r8
        call stop_voice
        mov rdi, r15
        mov esi, r14d
        call configure
        mov rdx, qword[rbp - 48]
        xorpd xmm0, xmm0
        movupd dqword[r13 + rbx + 104], xmm0
        and dword[r13 + rbx + 64], 0
        and dword[r13 + rbx + 36], 0
        and qword[r13 + rbx + 52], 0
        jmp infinity_LBB5_93
infinity_LBB5_73:
        cmp dword[r13 + r8 + 20], 134217728
        jne infinity_LBB5_94
        mov eax, dword[r13 + r8 + 48]
        sub eax, dword[r13 + r8 + 56]
infinity_LBB5_75:
        mov rcx, qword[rbp - 64]
        mov dword[rcx], eax
        jmp infinity_LBB5_93
infinity_LBB5_76:
        mov eax, dword[r13 + r8 + 68]
        mov rcx, qword[rbp - 64]
        mov dword[rcx], eax
        mov eax, dword[r13 + r8 + 72]
        mov dword[rcx + 4], eax
        jmp infinity_LBB5_92
infinity_LBB5_77:
        mov rdi, r15
        call release_voice
        jmp infinity_LBB5_92
infinity_LBB5_78:
        mov eax, dword[r13 + r8 + 76]
infinity_LBB5_79:
        mov rcx, qword[rbp - 64]
        mov dword[rcx], eax
        jmp infinity_LBB5_92
infinity_LBB5_80:
        mov rdi, r15
        call stop_voice
        mov rsi, qword[rbp - 56]
        and esi, 1
        mov rdi, r15
        call reset_voice
        jmp infinity_LBB5_92
infinity_LBB5_81:
        cmp ecx, -9999
        mov eax, -10000
        cmovge eax, ecx
        mov ecx, 10000
        cmp eax, ecx
        cmovge eax, ecx
        mov dword[r13 + r8 + 76], eax
        jmp infinity_LBB5_91
infinity_LBB5_82:
        cmp eax, 134217728
        mov rax, qword[rbp - 56]
        jne infinity_LBB5_94
        cmp dword[r13 + r8 + 24], 0
        je infinity_LBB5_94
        or eax, dword[r13 + r8 + 64]
        jne infinity_LBB5_94
        mov r14d, dword[r13 + r8 + 48]
        mov eax, dword[r13 + r8 + 56]
        mov ecx, r14d
        sub ecx, eax
        cmp r9d, ecx
        jbe infinity_LBB5_96
        push -12
        jmp infinity_LBB5_25
infinity_LBB5_87:
        cmp dword[r13 + r8 + 20], 134217728
        je infinity_LBB5_94
        mov eax, dword[r13 + r8 + 32]
        add eax, dword[r13 + r8 + 52]
        cmp eax, dword[r13 + r8 + 48]
        ja infinity_LBB5_94
        mov qword[r13 + r8 + 60], 1
        jmp infinity_LBB5_93
infinity_LBB5_90:
        mov eax, -9999
        mov rsi, qword[rbp - 56]
        cmp esi, eax
        mov ecx, -10000
        cmovl esi, ecx
        mov edx, esi
        sar edx, 31
        and edx, esi
        mov dword[r13 + r8 + 68], edx
        mov edx, dword[r12 + 40]
        cmp edx, eax
        cmovge ecx, edx
        mov eax, ecx
        sar eax, 31
        and eax, ecx
        mov dword[r13 + r8 + 72], eax
infinity_LBB5_91:
        mov rdi, r15
        call gains
infinity_LBB5_92:
        mov rdx, qword[rbp - 48]
infinity_LBB5_93:
        mov ebx, edx
infinity_LBB5_94:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
infinity_LBB5_95:
        xor eax, eax
        jmp infinity_LBB5_79
infinity_LBB5_96:
        add eax, dword[r13 + r8 + 52]
        xor ebx, ebx
        xor edx, edx
        div r14d
        mov edi, edx
        sub r14d, edx
        mov r15, r9
        cmp r15d, r14d
        cmovb r14d, r15d
        add rdi, qword[r13 + r8 + 40]
        mov rsi, r12
        mov rdx, r14
        call memcpy
        lea rax, [voices]
        mov rdi, qword[r13 + rax + 40]
        add r12, r14
        mov edx, r15d
        sub edx, r14d
        mov rsi, r12
        call memcpy
        lea rcx, [voices]
        add r15d, dword[r13 + rcx + 56]
        mov dword[r13 + rcx + 56], r15d
        xor eax, eax
        cmp r15d, dword[r13 + rcx + 32]
        setae al
        mov dword[r13 + rcx + 60], eax
        jmp infinity_LBB5_94
release_voice:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call stop_voice
        mov rdx, qword[rbx + 40]
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call sound_call
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx + 32], xmm0
        movups dqword[rbx + 48], xmm0
        movups dqword[rbx + 64], xmm0
        movups dqword[rbx + 80], xmm0
        movups dqword[rbx + 96], xmm0
        and qword[rbx + 112], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
configure:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 24], esi
        test esi, esi
        je infinity_LBB7_1
        xor eax, eax
        cmp esi, 19
        sbb eax, eax
        or eax, -19
        add eax, esi
        shr eax, 1
        lea rcx, [configure.rates]
        mov eax, dword[rcx + 4*rax]
        jmp infinity_LBB7_3
infinity_LBB7_1:
        xor eax, eax
infinity_LBB7_3:
        mov dword[rdi + 28], eax
        mov eax, esi
        and eax, 1
        inc eax
        cmp esi, 19
        setb cl
        shl eax, cl
        mov dword[rdi + 32], eax
        pop rbp
        ret
reset_voice:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi + 104], xmm0
        and dword[rdi + 64], 0
        and dword[rdi + 36], 0
        and qword[rdi + 52], 0
        test esi, esi
        je infinity_LBB8_1
        xor esi, esi
        cmp dword[rdi + 24], 19
        mov rax, qword[rdi + 40]
        setb sil
        mov edx, dword[rdi + 48]
        shl esi, 7
        add esi, -128
        mov rdi, rax
        pop rbp
        jmp memset
infinity_LBB8_1:
        pop rbp
        ret
gains:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov eax, dword[rdi + 76]
        xor r14d, r14d
        test eax, eax
        mov ecx, 0
        cmovg ecx, eax
        mov edi, dword[rdi + 68]
        cmovs r14d, eax
        sub edi, ecx
        call amplitude
        mov dword[rbx + 80], eax
        add r14d, dword[rbx + 72]
        mov edi, r14d
        call amplitude
        mov dword[rbx + 84], eax
        pop rbx
        pop r14
        pop rbp
        ret
elapsed:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, qword[rdi + 104]
        cmp dword[rdi + 88], 0
        je infinity_LBB10_3
        mov r14, rdi
        push 13
        pop rdi
        mov esi, 215
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call sound_call
        test rax, rax
        jle infinity_LBB10_3
        mov ecx, dword[r14 + 88]
        cmp rax, rcx
        cmovb rcx, rax
        add rbx, rcx
infinity_LBB10_3:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
read_sample:
        push rbp
        mov rbp, rsp
        mov eax, esi
        add rax, qword[rdi + 40]
        mov esi, dword[rdi + 24]
        mov ecx, esi
        and ecx, 1
        neg ecx
        and ecx, edx
        mov ecx, ecx
        cmp esi, 19
        jb infinity_LBB11_2
        movzx eax, byte[rax + rcx]
        shl eax, 8
        add eax, -32768
        jmp infinity_LBB11_3
infinity_LBB11_2:
        movsx eax, word[rax + 2*rcx]
infinity_LBB11_3:
        pop rbp
        ret
        align 8
infinity_LCPI12_0:
        dq 0x40e0000000000000
infinity_LCPI12_1:
        dq 0x3f52ed733253d1dd
infinity_LCPI12_2:
        dq 0x3ff0000000000000
infinity_LCPI12_3:
        dq 0x3fe0000000000000
amplitude:
        movsd xmm0, qword[infinity_LCPI12_0]
        movsd xmm1, qword[infinity_LCPI12_3]
infinity_LBB12_1:
        cmp edi, -600
        jg infinity_LBB12_3
        mulsd xmm0, xmm1
        add edi, 600
        jmp infinity_LBB12_1
infinity_LBB12_3:
        push rbp
        mov rbp, rsp
        cvtsi2sd xmm1, edi
        mulsd xmm1, qword[infinity_LCPI12_1]
        push 8
        pop rcx
        movsd xmm3, qword[infinity_LCPI12_2]
        movapd xmm2, xmm3
        mov eax, ecx
infinity_LBB12_4:
        sub eax, 1
        jb infinity_LBB12_5
        cvtsi2sd xmm4, ecx
        mulsd xmm2, xmm1
        divsd xmm2, xmm4
        addsd xmm2, xmm3
        mov ecx, eax
        jmp infinity_LBB12_4
infinity_LBB12_5:
        mulsd xmm0, xmm2
        addsd xmm0, qword[infinity_LCPI12_3]
        cvttsd2si eax, xmm0
        pop rbp
        ret
        align 16
service_proc.in_size:
        db 0,8,4,8,4,8,8,4,0,0,8,4,12,4,8,4,4,4,12,4,4
        align 16
service_proc.out_size:
        db 4,4,0,0,4,0,0,4,0,0,0,0,0,8,0,4,4,4,0,8,4
        align 16
configure.rates:
        dd 48000
        dd 44100
        dd 32000
        dd 24000
        dd 22050
        dd 16000
        dd 12000
        dd 11025
        dd 8000
virtual at driver_bss
        align 4
queued:
        rb 4
        align 4
sweep:
        rb 4
        align 16
voices:
        rb 3840
        align 16
accumulator:
        rb 8192
        align 16
output_pcm:
        rb 4096
        align 4
serial:
        rb 4
end virtual
