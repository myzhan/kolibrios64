; Generated native x86-64 assembly.
h264bsdExtractNalUnit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        push 1
        pop rax
        cmp esi, 4
        jb avc_h264bsd_byte_stream_LBB0_17
        cmp byte[rdi], 0
        jne avc_h264bsd_byte_stream_LBB0_17
        cmp byte[rdi + 1], 0
        jne avc_h264bsd_byte_stream_LBB0_17
        mov r10b, byte[rdi + 2]
        cmp r10b, 1
        ja avc_h264bsd_byte_stream_LBB0_17
        mov r9d, esi
        push 2
        pop rsi
        push 3
        pop r8
avc_h264bsd_byte_stream_LBB0_5:
        cmp r9d, r8d
        je avc_h264bsd_byte_stream_LBB0_6
        test r10b, r10b
        je avc_h264bsd_byte_stream_LBB0_8
        cmp r10b, 1
        sete r10b
        cmp esi, 2
        setae r11b
        and r11b, r10b
        xor esi, esi
        cmp r11b, 1
        je avc_h264bsd_byte_stream_LBB0_11
        jmp avc_h264bsd_byte_stream_LBB0_9
avc_h264bsd_byte_stream_LBB0_8:
        inc esi
avc_h264bsd_byte_stream_LBB0_9:
        mov r10b, byte[rdi + r8]
        inc r8
        jmp avc_h264bsd_byte_stream_LBB0_5
avc_h264bsd_byte_stream_LBB0_17:
        mov dword[rdx + 20], esi
        xor r8d, r8d
        xor ebx, ebx
        mov r10d, eax
        xor r11d, r11d
avc_h264bsd_byte_stream_LBB0_18:
        mov r9d, r8d
        add r9, rdi
        mov qword[rdx], r9
        mov qword[rdx + 8], r9
        and dword[rdx + 16], 0
        and dword[rdx + 24], 0
        add ebx, r8d
        add ebx, esi
        mov dword[rcx], ebx
        test r11d, r11d
        jne avc_h264bsd_byte_stream_LBB0_31
        test r10d, r10d
        je avc_h264bsd_byte_stream_LBB0_30
        mov ecx, dword[rdx + 20]
        add r8d, edi
        xor esi, esi
        xor r10d, r10d
        mov rdi, r9
avc_h264bsd_byte_stream_LBB0_21:
        mov r11d, ecx
        lea rbx, [r11 - 1]
        xor ecx, ecx
avc_h264bsd_byte_stream_LBB0_22:
        cmp r11d, ecx
        je avc_h264bsd_byte_stream_LBB0_29
        mov r14b, byte[r9 + rcx]
        cmp r10d, 2
        jne avc_h264bsd_byte_stream_LBB0_28
        cmp r14b, 3
        jne avc_h264bsd_byte_stream_LBB0_27
        cmp ebx, ecx
        je avc_h264bsd_byte_stream_LBB0_31
        xor r10d, r10d
        cmp byte[r9 + rcx + 1], 3
        lea rcx, [rcx + 1]
        jbe avc_h264bsd_byte_stream_LBB0_22
        jmp avc_h264bsd_byte_stream_LBB0_31
avc_h264bsd_byte_stream_LBB0_27:
        jb avc_h264bsd_byte_stream_LBB0_31
avc_h264bsd_byte_stream_LBB0_28:
        inc r10d
        test r14b, r14b
        cmovne r10d, esi
        add r9, rcx
        inc r9
        mov byte[rdi], r14b
        inc rdi
        not ecx
        add ecx, r11d
        inc r8d
        jmp avc_h264bsd_byte_stream_LBB0_21
avc_h264bsd_byte_stream_LBB0_29:
        sub r8d, r9d
        add r8d, dword[rdx + 20]
        sub r8d, ecx
        mov dword[rdx + 20], r8d
avc_h264bsd_byte_stream_LBB0_30:
        xor eax, eax
avc_h264bsd_byte_stream_LBB0_31:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_byte_stream_LBB0_6:
        mov dword[rcx], r9d
        jmp avc_h264bsd_byte_stream_LBB0_31
avc_h264bsd_byte_stream_LBB0_11:
        mov qword[rbp - 48], rcx
        push 1
        pop r13
        mov r12, r8
        xor esi, esi
        xor eax, eax
        xor r10d, r10d
        xor r11d, r11d
        mov ebx, eax
        mov qword[rbp - 56], r9
avc_h264bsd_byte_stream_LBB0_12:
        mov r14b, byte[rdi + r12]
        cmp r14b, 1
        adc ebx, 0
        mov r15d, r10d
        cmp r14b, 1
        sete r9b
        cmp ebx, 2
        mov ecx, r13d
        cmove r10d, r13d
        setae r13b
        cmp r14b, 3
        cmovne r10d, r15d
        and r13b, r9b
        cmp r13b, 1
        je avc_h264bsd_byte_stream_LBB0_13
        cmp ebx, 3
        mov r9d, r11d
        mov r13d, ecx
        cmovae r9d, ecx
        test r14b, r14b
        mov r14d, 0
        cmovne ebx, r14d
        cmovne r11d, r9d
        dec esi
        inc r12
        mov eax, ebx
        mov r9, qword[rbp - 56]
        cmp r9d, r12d
        jne avc_h264bsd_byte_stream_LBB0_12
        sub r9d, ebx
        sub r9d, r8d
        mov dword[rdx + 20], r9d
        mov esi, r9d
        jmp avc_h264bsd_byte_stream_LBB0_16
avc_h264bsd_byte_stream_LBB0_13:
        add esi, eax
        neg esi
        mov dword[rdx + 20], esi
        xor r9d, r9d
        sub eax, 3
        cmovb eax, r9d
        mov ebx, eax
avc_h264bsd_byte_stream_LBB0_16:
        mov rcx, qword[rbp - 48]
        push 1
        pop rax
        jmp avc_h264bsd_byte_stream_LBB0_18
; Generated native x86-64 assembly.
h264bsdDecodeResidualBlockCavlc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov r14d, ecx
        mov ebx, edx
        mov qword[rbp - 80], rsi
        mov r13, rdi
        call h264bsdShowBits32
        push 1
        pop r12
        push 2
        pop rcx
        cmp ebx, 1
        ja avc_h264bsd_cavlc_LBB0_4
        test eax, eax
        js avc_h264bsd_cavlc_LBB0_11
        cmp eax, 201326592
        jb avc_h264bsd_cavlc_LBB0_12
        mov ecx, eax
        shr ecx, 26
        lea rdx, [avc_h264bsd_cavlc_coeffToken0_0]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_4:
        cmp ebx, 3
        ja avc_h264bsd_cavlc_LBB0_8
        test eax, eax
        js avc_h264bsd_cavlc_LBB0_16
        mov ecx, eax
        cmp eax, 268435456
        jb avc_h264bsd_cavlc_LBB0_17
        shr ecx, 26
        lea rdx, [avc_h264bsd_cavlc_coeffToken2_0]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_8:
        mov ecx, eax
        cmp ebx, 7
        ja avc_h264bsd_cavlc_LBB0_14
        cmp eax, 536870911
        ja avc_h264bsd_cavlc_LBB0_21
        shr ecx, 22
        lea rdx, [avc_h264bsd_cavlc_coeffToken4_1]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_11:
        push 1
        pop rbx
        jmp avc_h264bsd_cavlc_LBB0_28
avc_h264bsd_cavlc_LBB0_12:
        cmp eax, 16777216
        jb avc_h264bsd_cavlc_LBB0_19
        mov ecx, eax
        shr ecx, 22
        lea rdx, [avc_h264bsd_cavlc_coeffToken0_1]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_14:
        cmp ebx, 16
        ja avc_h264bsd_cavlc_LBB0_22
        shr ecx, 26
        lea rdx, [avc_h264bsd_cavlc_coeffToken8]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_16:
        bt eax, 30
        mov ebx, 2082
        cmovb ebx, ecx
        jmp avc_h264bsd_cavlc_LBB0_28
avc_h264bsd_cavlc_LBB0_17:
        cmp eax, 33554432
        jb avc_h264bsd_cavlc_LBB0_24
        shr ecx, 23
        lea rdx, [avc_h264bsd_cavlc_coeffToken2_1]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_19:
        cmp eax, 2097152
        jb avc_h264bsd_cavlc_LBB0_25
        mov ecx, eax
        shr ecx, 18
        add ecx, -8
        lea rdx, [avc_h264bsd_cavlc_coeffToken0_2]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_21:
        shr ecx, 26
        lea rdx, [avc_h264bsd_cavlc_coeffToken4_0]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_22:
        cmp eax, 536870911
        ja avc_h264bsd_cavlc_LBB0_26
        shr ecx, 24
        lea rdx, [avc_h264bsd_cavlc_coeffTokenMinus1_1]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_24:
        shr ecx, 18
        lea rdx, [avc_h264bsd_cavlc_coeffToken2_2]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_25:
        mov ecx, eax
        shr ecx, 16
        mov ecx, ecx
        lea rdx, [avc_h264bsd_cavlc_coeffToken0_3]
        jmp avc_h264bsd_cavlc_LBB0_27
avc_h264bsd_cavlc_LBB0_26:
        shr ecx, 29
        lea rdx, [avc_h264bsd_cavlc_coeffTokenMinus1_0]
avc_h264bsd_cavlc_LBB0_27:
        lea rcx, [rdx + 2*rcx]
        movzx ebx, word[rcx]
        test ebx, ebx
        je avc_h264bsd_cavlc_LBB0_156
avc_h264bsd_cavlc_LBB0_28:
        mov ecx, ebx
        and ecx, 31
        shl eax, cl
        mov edx, ebx
        shr edx, 11
        cmp edx, r14d
        ja avc_h264bsd_cavlc_LBB0_156
        mov dword[rbp - 52], r14d
        mov qword[rbp - 64], rdx
        xor r15d, r15d
        cmp ebx, 2048
        jae avc_h264bsd_cavlc_LBB0_32
avc_h264bsd_cavlc_LBB0_30:
        mov rdi, r13
        mov esi, ecx
        call h264bsdFlushBits
        test eax, eax
        jne avc_h264bsd_cavlc_LBB0_156
        mov rax, qword[rbp - 64]
        shl eax, 4
        or r15d, eax
        mov r12d, r15d
        jmp avc_h264bsd_cavlc_LBB0_156
avc_h264bsd_cavlc_LBB0_32:
        mov qword[rbp - 48], r13
        push 32
        pop r14
        mov edi, r14d
        sub edi, ecx
        mov r13d, ebx
        shr r13d, 5
        and r13d, 63
        je avc_h264bsd_cavlc_LBB0_40
        cmp edi, r13d
        jae avc_h264bsd_cavlc_LBB0_36
        mov r15, qword[rbp - 48]
        mov rdi, r15
        mov esi, ecx
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_cavlc_LBB0_156
        mov rdi, r15
        call h264bsdShowBits32
        mov edi, r14d
avc_h264bsd_cavlc_LBB0_36:
        mov ecx, r13d
        neg cl
        mov edx, eax
        shr edx, cl
        lea ecx, [r13 - 1]
        push 1
        pop rsi
        shl esi, cl
        xor r15d, r15d
avc_h264bsd_cavlc_LBB0_37:
        test esi, esi
        je avc_h264bsd_cavlc_LBB0_39
        mov ecx, esi
        and ecx, edx
        xor r8d, r8d
        neg ecx
        setae r8b
        lea ecx, [2*r8 - 1]
        mov dword[rbp + 4*r15 - 176], ecx
        shr esi, 1
        inc r15
        jmp avc_h264bsd_cavlc_LBB0_37
avc_h264bsd_cavlc_LBB0_39:
        mov ecx, r13d
        shl eax, cl
        sub edi, r13d
        jmp avc_h264bsd_cavlc_LBB0_41
avc_h264bsd_cavlc_LBB0_40:
        xor r15d, r15d
avc_h264bsd_cavlc_LBB0_41:
        cmp ebx, 22528
        setae cl
        cmp r13d, 3
        setb dl
        and dl, cl
        movzx r10d, dl
        mov ecx, dword[rbp - 64]
        mov qword[rbp - 104], rcx
        mov ecx, r13d
        mov qword[rbp - 96], rcx
        push 32
        pop r11
avc_h264bsd_cavlc_LBB0_42:
        cmp r15, qword[rbp - 104]
        jae avc_h264bsd_cavlc_LBB0_71
        cmp edi, 15
        ja avc_h264bsd_cavlc_LBB0_46
        mov r12d, r10d
        mov esi, r11d
        sub esi, edi
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        mov r14d, r11d
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_cavlc_LBB0_155
        mov rdi, rbx
        call h264bsdShowBits32
        mov edi, r14d
        mov r11d, r14d
        mov r10d, r12d
avc_h264bsd_cavlc_LBB0_46:
        xor esi, esi
        mov r14d, 0
        test eax, eax
        js avc_h264bsd_cavlc_LBB0_60
        push 1
        pop rcx
        mov r14d, ecx
        cmp eax, 1073741823
        ja avc_h264bsd_cavlc_LBB0_60
        push 2
        pop rcx
        mov r14d, ecx
        cmp eax, 536870911
        ja avc_h264bsd_cavlc_LBB0_60
        push 3
        pop rcx
        mov r14d, ecx
        cmp eax, 268435455
        ja avc_h264bsd_cavlc_LBB0_60
        push 4
        pop rcx
        mov r14d, ecx
        cmp eax, 134217727
        ja avc_h264bsd_cavlc_LBB0_60
        push 5
        pop rcx
        mov r14d, ecx
        cmp eax, 67108863
        ja avc_h264bsd_cavlc_LBB0_60
        push 6
        pop rcx
        mov r14d, ecx
        cmp eax, 33554431
        ja avc_h264bsd_cavlc_LBB0_60
        push 7
        pop rcx
        mov r14d, ecx
        cmp eax, 16777215
        ja avc_h264bsd_cavlc_LBB0_60
        push 8
        pop rcx
        mov r14d, ecx
        cmp eax, 8388607
        ja avc_h264bsd_cavlc_LBB0_60
        push 9
        pop rcx
        mov r14d, ecx
        cmp eax, 4194303
        ja avc_h264bsd_cavlc_LBB0_60
        push 10
        pop rcx
        mov r14d, ecx
        cmp eax, 2097151
        ja avc_h264bsd_cavlc_LBB0_60
        push 11
        pop rcx
        mov r14d, ecx
        cmp eax, 1048575
        ja avc_h264bsd_cavlc_LBB0_60
        push 12
        pop rcx
        mov r14d, ecx
        cmp eax, 524287
        ja avc_h264bsd_cavlc_LBB0_60
        push 13
        pop rcx
        mov r14d, ecx
        cmp eax, 262143
        jbe avc_h264bsd_cavlc_LBB0_66
avc_h264bsd_cavlc_LBB0_60:
        lea edx, [r14 + 1]
        mov ecx, edx
        shl eax, cl
        mov ecx, r10d
        shl r14d, cl
        sub edi, edx
        mov r12d, r10d
        test r10d, r10d
        je avc_h264bsd_cavlc_LBB0_65
avc_h264bsd_cavlc_LBB0_61:
        cmp edi, r12d
        jae avc_h264bsd_cavlc_LBB0_64
        mov dword[rbp - 68], r10d
        mov qword[rbp - 88], r15
        mov r15, r13
        mov esi, r11d
        sub esi, edi
        mov r13, qword[rbp - 48]
        mov rdi, r13
        mov ebx, r11d
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_cavlc_LBB0_155
        mov rdi, r13
        call h264bsdShowBits32
        mov edi, ebx
        mov r13, r15
        mov r15, qword[rbp - 88]
        mov r11d, ebx
        mov r10d, dword[rbp - 68]
avc_h264bsd_cavlc_LBB0_64:
        mov ecx, r12d
        neg cl
        mov edx, eax
        shr edx, cl
        mov ecx, r12d
        shl eax, cl
        add edx, r14d
        sub edi, r12d
        mov esi, r10d
        mov r14d, edx
avc_h264bsd_cavlc_LBB0_65:
        lea edx, [r14 + 2]
        cmp r13d, 3
        cmovae edx, r14d
        cmp qword[rbp - 96], r15
        cmovne edx, r14d
        lea r8d, [rdx + 2]
        shr r8d, 1
        cmp esi, 1
        mov r9d, esi
        adc r9d, 0
        lea ecx, [r9 - 1]
        push 3
        pop r10
        shl r10d, cl
        cmp r8d, r10d
        setg cl
        cmp esi, 6
        setb sil
        and sil, cl
        movzx r10d, sil
        add r10d, r9d
        mov ecx, r8d
        neg ecx
        test dl, 1
        cmove ecx, r8d
        mov dword[rbp + 4*r15 - 176], ecx
        inc r15
        jmp avc_h264bsd_cavlc_LBB0_42
avc_h264bsd_cavlc_LBB0_66:
        cmp eax, 131071
        jbe avc_h264bsd_cavlc_LBB0_68
        shl eax, 15
        add edi, -15
        test r10d, r10d
        mov r12d, r10d
        push 4
        pop rcx
        cmove r12d, ecx
        push 14
        pop rcx
        mov r14d, ecx
        jmp avc_h264bsd_cavlc_LBB0_70
avc_h264bsd_cavlc_LBB0_68:
        cmp eax, 65536
        jb avc_h264bsd_cavlc_LBB0_155
        shl eax, 16
        add edi, -16
        cmp r10d, 1
        adc r10d, 0
        push 15
        pop rcx
        mov r14d, ecx
        push 12
        pop r12
avc_h264bsd_cavlc_LBB0_70:
        mov ecx, r10d
        shl r14d, cl
        jmp avc_h264bsd_cavlc_LBB0_61
avc_h264bsd_cavlc_LBB0_71:
        mov r15, qword[rbp - 64]
        cmp r15d, dword[rbp - 52]
        jae avc_h264bsd_cavlc_LBB0_75
        cmp edi, 8
        mov rbx, qword[rbp - 48]
        ja avc_h264bsd_cavlc_LBB0_76
        push 32
        pop r14
        mov esi, r14d
        sub esi, edi
        mov rdi, rbx
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_cavlc_LBB0_155
        mov rdi, rbx
        call h264bsdShowBits32
        jmp avc_h264bsd_cavlc_LBB0_77
avc_h264bsd_cavlc_LBB0_75:
        xor r12d, r12d
        jmp avc_h264bsd_cavlc_LBB0_121
avc_h264bsd_cavlc_LBB0_76:
        mov r14d, edi
avc_h264bsd_cavlc_LBB0_77:
        cmp dword[rbp - 52], 4
        jne avc_h264bsd_cavlc_LBB0_81
        test eax, eax
        js avc_h264bsd_cavlc_LBB0_97
        cmp r15d, 3
        jne avc_h264bsd_cavlc_LBB0_99
        push 17
        jmp avc_h264bsd_cavlc_LBB0_98
avc_h264bsd_cavlc_LBB0_81:
        cmp r15d, 14
        je avc_h264bsd_cavlc_LBB0_111
        cmp r15d, 2
        je avc_h264bsd_cavlc_LBB0_105
        cmp r15d, 3
        je avc_h264bsd_cavlc_LBB0_116
        cmp r15d, 4
        je avc_h264bsd_cavlc_LBB0_115
        cmp r15d, 5
        je avc_h264bsd_cavlc_LBB0_110
        cmp r15d, 6
        je avc_h264bsd_cavlc_LBB0_107
        cmp r15d, 7
        je avc_h264bsd_cavlc_LBB0_104
        cmp r15d, 8
        je avc_h264bsd_cavlc_LBB0_106
        cmp r15d, 9
        je avc_h264bsd_cavlc_LBB0_114
        cmp r15d, 10
        je avc_h264bsd_cavlc_LBB0_112
        cmp r15d, 11
        je avc_h264bsd_cavlc_LBB0_109
        cmp r15d, 12
        je avc_h264bsd_cavlc_LBB0_108
        cmp r15d, 13
        je avc_h264bsd_cavlc_LBB0_113
        cmp r15d, 1
        jne avc_h264bsd_cavlc_LBB0_117
        mov edx, eax
        shr edx, 27
        cmp eax, 134217728
        setae cl
        cmp edx, 1
        setne sil
        test cl, sil
        jne avc_h264bsd_cavlc_LBB0_118
        mov ecx, eax
        shr ecx, 23
        mov edx, ecx
        lea rcx, [avc_h264bsd_cavlc_totalZeros_1_1]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_97:
        push 1
        jmp avc_h264bsd_cavlc_LBB0_98
avc_h264bsd_cavlc_LBB0_99:
        cmp eax, 1073741823
        jbe avc_h264bsd_cavlc_LBB0_101
        push 18
        jmp avc_h264bsd_cavlc_LBB0_98
avc_h264bsd_cavlc_LBB0_101:
        cmp r15d, 2
        jne avc_h264bsd_cavlc_LBB0_103
        push 34
avc_h264bsd_cavlc_LBB0_98:
        pop r12
        jmp avc_h264bsd_cavlc_LBB0_120
avc_h264bsd_cavlc_LBB0_103:
        xor r12d, r12d
        cmp eax, 536870912
        setb r12b
        shl r12d, 4
        or r12d, 35
        jmp avc_h264bsd_cavlc_LBB0_120
avc_h264bsd_cavlc_LBB0_104:
        mov edx, eax
        shr edx, 26
        lea rcx, [avc_h264bsd_cavlc_totalZeros_7]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_105:
        mov edx, eax
        shr edx, 26
        lea rcx, [avc_h264bsd_cavlc_totalZeros_2]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_106:
        mov edx, eax
        shr edx, 26
        lea rcx, [avc_h264bsd_cavlc_totalZeros_8]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_107:
        mov edx, eax
        shr edx, 26
        lea rcx, [avc_h264bsd_cavlc_totalZeros_6]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_108:
        mov edx, eax
        shr edx, 28
        lea rcx, [avc_h264bsd_cavlc_totalZeros_12]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_109:
        mov edx, eax
        shr edx, 28
        lea rcx, [avc_h264bsd_cavlc_totalZeros_11]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_110:
        mov edx, eax
        shr edx, 27
        lea rcx, [avc_h264bsd_cavlc_totalZeros_5]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_111:
        mov edx, eax
        shr edx, 30
        lea rcx, [avc_h264bsd_cavlc_totalZeros_14]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_112:
        mov edx, eax
        shr edx, 27
        lea rcx, [avc_h264bsd_cavlc_totalZeros_10]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_113:
        mov edx, eax
        shr edx, 29
        lea rcx, [avc_h264bsd_cavlc_totalZeros_13]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_114:
        mov edx, eax
        shr edx, 26
        lea rcx, [avc_h264bsd_cavlc_totalZeros_9]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_115:
        mov edx, eax
        shr edx, 27
        lea rcx, [avc_h264bsd_cavlc_totalZeros_4]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_116:
        mov edx, eax
        shr edx, 26
        lea rcx, [avc_h264bsd_cavlc_totalZeros_3]
        jmp avc_h264bsd_cavlc_LBB0_119
avc_h264bsd_cavlc_LBB0_117:
        mov r12d, eax
        shr r12d, 27
        and r12d, -16
        inc r12d
        jmp avc_h264bsd_cavlc_LBB0_120
avc_h264bsd_cavlc_LBB0_118:
        lea rcx, [avc_h264bsd_cavlc_totalZeros_1_0]
avc_h264bsd_cavlc_LBB0_119:
        add rcx, rdx
        movzx r12d, byte[rcx]
        test r12d, r12d
        je avc_h264bsd_cavlc_LBB0_155
avc_h264bsd_cavlc_LBB0_120:
        mov ecx, r12d
        and ecx, 15
        shl eax, cl
        sub r14d, ecx
        shr r12d, 4
        mov edi, r14d
avc_h264bsd_cavlc_LBB0_121:
        lea r14d, [r15 - 1]
        push 32
        pop r15
        xor r13d, r13d
        mov rbx, qword[rbp - 48]
avc_h264bsd_cavlc_LBB0_122:
        cmp r14, r13
        je avc_h264bsd_cavlc_LBB0_157
        test r12d, r12d
        je avc_h264bsd_cavlc_LBB0_134
        cmp edi, 10
        ja avc_h264bsd_cavlc_LBB0_127
        mov esi, r15d
        sub esi, edi
        mov rdi, rbx
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_cavlc_LBB0_155
        mov rdi, rbx
        call h264bsdShowBits32
        mov edi, r15d
avc_h264bsd_cavlc_LBB0_127:
        cmp r12d, 6
        je avc_h264bsd_cavlc_LBB0_141
        cmp r12d, 2
        je avc_h264bsd_cavlc_LBB0_140
        cmp r12d, 3
        je avc_h264bsd_cavlc_LBB0_135
        cmp r12d, 4
        je avc_h264bsd_cavlc_LBB0_137
        cmp r12d, 5
        je avc_h264bsd_cavlc_LBB0_136
        cmp r12d, 1
        jne avc_h264bsd_cavlc_LBB0_138
        mov ecx, eax
        shr ecx, 31
        lea rdx, [avc_h264bsd_cavlc_runBefore_1]
        jmp avc_h264bsd_cavlc_LBB0_142
avc_h264bsd_cavlc_LBB0_134:
        mov dword[rbp + 4*r13 - 240], 1
        xor r12d, r12d
        jmp avc_h264bsd_cavlc_LBB0_145
avc_h264bsd_cavlc_LBB0_135:
        mov ecx, eax
        shr ecx, 30
        lea rdx, [avc_h264bsd_cavlc_runBefore_3]
        jmp avc_h264bsd_cavlc_LBB0_142
avc_h264bsd_cavlc_LBB0_136:
        mov ecx, eax
        shr ecx, 29
        lea rdx, [avc_h264bsd_cavlc_runBefore_5]
        jmp avc_h264bsd_cavlc_LBB0_142
avc_h264bsd_cavlc_LBB0_137:
        mov ecx, eax
        shr ecx, 29
        lea rdx, [avc_h264bsd_cavlc_runBefore_4]
        jmp avc_h264bsd_cavlc_LBB0_142
avc_h264bsd_cavlc_LBB0_138:
        cmp eax, 536870912
        jb avc_h264bsd_cavlc_LBB0_146
        mov edx, eax
        shr edx, 25
        and edx, -16
        xor edx, 115
        jmp avc_h264bsd_cavlc_LBB0_154
avc_h264bsd_cavlc_LBB0_140:
        mov ecx, eax
        shr ecx, 30
        lea rdx, [avc_h264bsd_cavlc_runBefore_2]
        jmp avc_h264bsd_cavlc_LBB0_142
avc_h264bsd_cavlc_LBB0_141:
        mov ecx, eax
        shr ecx, 29
        lea rdx, [avc_h264bsd_cavlc_runBefore_6]
avc_h264bsd_cavlc_LBB0_142:
        movzx edx, byte[rcx + rdx]
avc_h264bsd_cavlc_LBB0_143:
        test edx, edx
        je avc_h264bsd_cavlc_LBB0_155
        mov ecx, edx
        and ecx, 15
        shl eax, cl
        sub edi, ecx
        shr edx, 4
        lea ecx, [rdx + 1]
        mov dword[rbp + 4*r13 - 240], ecx
        sub r12d, edx
avc_h264bsd_cavlc_LBB0_145:
        inc r13
        jmp avc_h264bsd_cavlc_LBB0_122
avc_h264bsd_cavlc_LBB0_146:
        push 116
        pop rcx
        mov edx, ecx
        cmp eax, 268435455
        ja avc_h264bsd_cavlc_LBB0_154
        mov edx, 133
        cmp eax, 134217727
        ja avc_h264bsd_cavlc_LBB0_154
        mov edx, 150
        cmp eax, 67108863
        ja avc_h264bsd_cavlc_LBB0_154
        mov edx, 167
        cmp eax, 33554431
        ja avc_h264bsd_cavlc_LBB0_154
        mov edx, 184
        cmp eax, 16777215
        ja avc_h264bsd_cavlc_LBB0_154
        mov edx, 201
        cmp eax, 8388607
        ja avc_h264bsd_cavlc_LBB0_154
        mov edx, 218
        cmp eax, 4194303
        ja avc_h264bsd_cavlc_LBB0_154
        cmp eax, 2097152
        mov edx, 235
        mov ecx, 0
        cmovb edx, ecx
avc_h264bsd_cavlc_LBB0_154:
        mov ecx, edx
        shr ecx, 4
        cmp ecx, r12d
        jbe avc_h264bsd_cavlc_LBB0_143
avc_h264bsd_cavlc_LBB0_155:
        push 1
        pop r12
avc_h264bsd_cavlc_LBB0_156:
        mov eax, r12d
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_cavlc_LBB0_157:
        mov eax, dword[rbp + 4*r14 - 176]
        mov ecx, r12d
        mov rdx, qword[rbp - 80]
        mov dword[rdx + 4*rcx], eax
        push 1
        pop r15
        mov ecx, r12d
        shl r15d, cl
        mov rcx, rdx
        mov r13, qword[rbp - 48]
avc_h264bsd_cavlc_LBB0_158:
        sub r14, 1
        jb avc_h264bsd_cavlc_LBB0_160
        add r12d, dword[rbp + 4*r14 - 240]
        bts r15d, r12d
        mov eax, dword[rbp + 4*r14 - 176]
        mov dword[rcx + 4*r12], eax
        jmp avc_h264bsd_cavlc_LBB0_158
avc_h264bsd_cavlc_LBB0_160:
        push 32
        pop rcx
        sub ecx, edi
        shl r15d, 16
        push 1
        pop r12
        jmp avc_h264bsd_cavlc_LBB0_30
        align 16
avc_h264bsd_cavlc_coeffToken0_0:
        dw 0
        dw 0
        dw 0
        dw 8294
        dw 4134
        dw 2054
        dw 6245
        dw 6245
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        dw 2082
        align 16
avc_h264bsd_cavlc_coeffToken0_1:
        dw 0
        dw 0
        dw 0
        dw 0
        dw 16490
        dw 12362
        dw 10282
        dw 8202
        dw 14441
        dw 14441
        dw 10313
        dw 10313
        dw 8233
        dw 8233
        dw 6153
        dw 6153
        dw 12392
        dw 12392
        dw 12392
        dw 12392
        dw 8264
        dw 8264
        dw 8264
        dw 8264
        dw 6184
        dw 6184
        dw 6184
        dw 6184
        dw 4104
        dw 4104
        dw 4104
        dw 4104
        dw 10343
        dw 10343
        dw 10343
        dw 10343
        dw 10343
        dw 10343
        dw 10343
        dw 10343
        dw 6215
        dw 6215
        dw 6215
        dw 6215
        dw 6215
        dw 6215
        dw 6215
        dw 6215
        align 16
avc_h264bsd_cavlc_coeffToken0_2:
        dw 24686
        dw 22606
        dw 20526
        dw 20494
        dw 22638
        dw 20558
        dw 18478
        dw 18446
        dw 16397
        dw 16397
        dw 18509
        dw 18509
        dw 16429
        dw 16429
        dw 14349
        dw 14349
        dw 20589
        dw 20589
        dw 16461
        dw 16461
        dw 14381
        dw 14381
        dw 12301
        dw 12301
        dw 18539
        dw 18539
        dw 18539
        dw 18539
        dw 18539
        dw 18539
        dw 18539
        dw 18539
        dw 14411
        dw 14411
        dw 14411
        dw 14411
        dw 14411
        dw 14411
        dw 14411
        dw 14411
        dw 12331
        dw 12331
        dw 12331
        dw 12331
        dw 12331
        dw 12331
        dw 12331
        dw 12331
        dw 10251
        dw 10251
        dw 10251
        dw 10251
        dw 10251
        dw 10251
        dw 10251
        dw 10251
        align 16
avc_h264bsd_cavlc_coeffToken0_3:
        dw 0
        dw 0
        dw 26671
        dw 26671
        dw 32784
        dw 32848
        dw 32816
        dw 30736
        dw 32880
        dw 30800
        dw 30768
        dw 28688
        dw 30832
        dw 28752
        dw 28720
        dw 26640
        dw 28783
        dw 28783
        dw 26703
        dw 26703
        dw 24623
        dw 24623
        dw 24591
        dw 24591
        dw 26735
        dw 26735
        dw 24655
        dw 24655
        dw 22575
        dw 22575
        dw 22543
        dw 22543
        align 16
avc_h264bsd_cavlc_coeffToken2_0:
        dw 0
        dw 0
        dw 0
        dw 0
        dw 14438
        dw 8262
        dw 8230
        dw 4102
        dw 12390
        dw 6214
        dw 6182
        dw 2054
        dw 10341
        dw 10341
        dw 4133
        dw 4133
        dw 8292
        dw 8292
        dw 8292
        dw 8292
        dw 6244
        dw 6244
        dw 6244
        dw 6244
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        dw 4163
        align 16
avc_h264bsd_cavlc_coeffToken2_1:
        dw 0
        dw 0
        dw 0
        dw 0
        dw 18537
        dw 14409
        dw 14377
        dw 12297
        dw 10248
        dw 10248
        dw 12360
        dw 12360
        dw 12328
        dw 12328
        dw 8200
        dw 8200
        dw 16487
        dw 16487
        dw 16487
        dw 16487
        dw 10311
        dw 10311
        dw 10311
        dw 10311
        dw 10279
        dw 10279
        dw 10279
        dw 10279
        dw 6151
        dw 6151
        dw 6151
        dw 6151
        align 16
avc_h264bsd_cavlc_coeffToken2_2:
        dw 0
        dw 0
        dw 30829
        dw 30829
        dw 32878
        dw 32846
        dw 32814
        dw 32782
        dw 30766
        dw 30734
        dw 30798
        dw 28718
        dw 28749
        dw 28749
        dw 28685
        dw 28685
        dw 28781
        dw 28781
        dw 26701
        dw 26701
        dw 26669
        dw 26669
        dw 26637
        dw 26637
        dw 26733
        dw 26733
        dw 24653
        dw 24653
        dw 24621
        dw 24621
        dw 24589
        dw 24589
        dw 22540
        dw 22540
        dw 22540
        dw 22540
        dw 22604
        dw 22604
        dw 22604
        dw 22604
        dw 22572
        dw 22572
        dw 22572
        dw 22572
        dw 20492
        dw 20492
        dw 20492
        dw 20492
        dw 24684
        dw 24684
        dw 24684
        dw 24684
        dw 20556
        dw 20556
        dw 20556
        dw 20556
        dw 20524
        dw 20524
        dw 20524
        dw 20524
        dw 18444
        dw 18444
        dw 18444
        dw 18444
        dw 22635
        dw 22635
        dw 22635
        dw 22635
        dw 22635
        dw 22635
        dw 22635
        dw 22635
        dw 18507
        dw 18507
        dw 18507
        dw 18507
        dw 18507
        dw 18507
        dw 18507
        dw 18507
        dw 18475
        dw 18475
        dw 18475
        dw 18475
        dw 18475
        dw 18475
        dw 18475
        dw 18475
        dw 16395
        dw 16395
        dw 16395
        dw 16395
        dw 16395
        dw 16395
        dw 16395
        dw 16395
        dw 20587
        dw 20587
        dw 20587
        dw 20587
        dw 20587
        dw 20587
        dw 20587
        dw 20587
        dw 16459
        dw 16459
        dw 16459
        dw 16459
        dw 16459
        dw 16459
        dw 16459
        dw 16459
        dw 16427
        dw 16427
        dw 16427
        dw 16427
        dw 16427
        dw 16427
        dw 16427
        dw 16427
        dw 14347
        dw 14347
        dw 14347
        dw 14347
        dw 14347
        dw 14347
        dw 14347
        dw 14347
        align 16
avc_h264bsd_cavlc_coeffToken4_0:
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 6150
        dw 14406
        dw 14374
        dw 4102
        dw 18534
        dw 12358
        dw 12326
        dw 2054
        dw 10277
        dw 10277
        dw 10309
        dw 10309
        dw 8229
        dw 8229
        dw 8261
        dw 8261
        dw 6181
        dw 6181
        dw 16485
        dw 16485
        dw 6213
        dw 6213
        dw 4133
        dw 4133
        dw 14436
        dw 14436
        dw 14436
        dw 14436
        dw 12388
        dw 12388
        dw 12388
        dw 12388
        dw 10340
        dw 10340
        dw 10340
        dw 10340
        dw 8292
        dw 8292
        dw 8292
        dw 8292
        dw 6244
        dw 6244
        dw 6244
        dw 6244
        dw 4164
        dw 4164
        dw 4164
        dw 4164
        dw 2084
        dw 2084
        dw 2084
        dw 2084
        dw 4
        dw 4
        dw 4
        dw 4
        align 16
avc_h264bsd_cavlc_coeffToken4_1:
        dw 0
        dw 32778
        dw 32874
        dw 32842
        dw 32810
        dw 30730
        dw 30826
        dw 30794
        dw 30762
        dw 28682
        dw 28778
        dw 28746
        dw 28714
        dw 26634
        dw 26665
        dw 26665
        dw 24585
        dw 24585
        dw 26697
        dw 26697
        dw 24617
        dw 24617
        dw 22537
        dw 22537
        dw 26729
        dw 26729
        dw 24649
        dw 24649
        dw 22569
        dw 22569
        dw 20489
        dw 20489
        dw 24680
        dw 24680
        dw 24680
        dw 24680
        dw 22600
        dw 22600
        dw 22600
        dw 22600
        dw 20520
        dw 20520
        dw 20520
        dw 20520
        dw 18440
        dw 18440
        dw 18440
        dw 18440
        dw 22632
        dw 22632
        dw 22632
        dw 22632
        dw 20552
        dw 20552
        dw 20552
        dw 20552
        dw 18472
        dw 18472
        dw 18472
        dw 18472
        dw 16392
        dw 16392
        dw 16392
        dw 16392
        dw 14343
        dw 14343
        dw 14343
        dw 14343
        dw 14343
        dw 14343
        dw 14343
        dw 14343
        dw 12295
        dw 12295
        dw 12295
        dw 12295
        dw 12295
        dw 12295
        dw 12295
        dw 12295
        dw 18503
        dw 18503
        dw 18503
        dw 18503
        dw 18503
        dw 18503
        dw 18503
        dw 18503
        dw 10247
        dw 10247
        dw 10247
        dw 10247
        dw 10247
        dw 10247
        dw 10247
        dw 10247
        dw 20583
        dw 20583
        dw 20583
        dw 20583
        dw 20583
        dw 20583
        dw 20583
        dw 20583
        dw 16455
        dw 16455
        dw 16455
        dw 16455
        dw 16455
        dw 16455
        dw 16455
        dw 16455
        dw 16423
        dw 16423
        dw 16423
        dw 16423
        dw 16423
        dw 16423
        dw 16423
        dw 16423
        dw 8199
        dw 8199
        dw 8199
        dw 8199
        dw 8199
        dw 8199
        dw 8199
        dw 8199
        align 16
avc_h264bsd_cavlc_coeffToken8:
        dw 2054
        dw 2086
        dw 0
        dw 6
        dw 4102
        dw 4134
        dw 4166
        dw 0
        dw 6150
        dw 6182
        dw 6214
        dw 6246
        dw 8198
        dw 8230
        dw 8262
        dw 8294
        dw 10246
        dw 10278
        dw 10310
        dw 10342
        dw 12294
        dw 12326
        dw 12358
        dw 12390
        dw 14342
        dw 14374
        dw 14406
        dw 14438
        dw 16390
        dw 16422
        dw 16454
        dw 16486
        dw 18438
        dw 18470
        dw 18502
        dw 18534
        dw 20486
        dw 20518
        dw 20550
        dw 20582
        dw 22534
        dw 22566
        dw 22598
        dw 22630
        dw 24582
        dw 24614
        dw 24646
        dw 24678
        dw 26630
        dw 26662
        dw 26694
        dw 26726
        dw 28678
        dw 28710
        dw 28742
        dw 28774
        dw 30726
        dw 30758
        dw 30790
        dw 30822
        dw 32774
        dw 32806
        dw 32838
        dw 32870
        align 16
avc_h264bsd_cavlc_coeffTokenMinus1_0:
        dw 0
        dw 4163
        dw 2
        dw 2
        dw 2081
        dw 2081
        dw 2081
        dw 2081
        align 16
avc_h264bsd_cavlc_coeffTokenMinus1_1:
        dw 8295
        dw 8295
        dw 8264
        dw 8232
        dw 6215
        dw 6215
        dw 6183
        dw 6183
        dw 8198
        dw 8198
        dw 8198
        dw 8198
        dw 6150
        dw 6150
        dw 6150
        dw 6150
        dw 4102
        dw 4102
        dw 4102
        dw 4102
        dw 6246
        dw 6246
        dw 6246
        dw 6246
        dw 4134
        dw 4134
        dw 4134
        dw 4134
        dw 2054
        dw 2054
        dw 2054
        dw 2054
        align 16
avc_h264bsd_cavlc_totalZeros_1_0:
        db 0,0,101,85,68,68,52,52,35,35,35,35,19,19,19,19,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
        align 16
avc_h264bsd_cavlc_totalZeros_1_1:
        db 0,249,233,217,200,200,184,184,167,167,167,167,151,151,151,151,134,134,134,134,134,134,134,134,118,118,118,118,118,118,118,118
        align 16
avc_h264bsd_cavlc_totalZeros_2:
        db 230,214,198,182,165,165,149,149,132,132,132,132,116,116,116,116,100,100,100,100,84,84,84,84,67,67,67,67,67,67,67,67,51,51,51,51,51,51,51,51,35,35,35,35,35,35,35,35,19,19,19,19,19,19,19,19,3,3,3,3,3,3,3,3
        align 16
avc_h264bsd_cavlc_totalZeros_3:
        db 214,182,197,197,165,165,149,149,132,132,132,132,84,84,84,84,68,68,68,68,4,4,4,4,115,115,115,115,115,115,115,115,99,99,99,99,99,99,99,99,51,51,51,51,51,51,51,51,35,35,35,35,35,35,35,35,19,19,19,19,19,19,19,19
        align 16
avc_h264bsd_cavlc_totalZeros_4:
        db 197,181,165,5,148,148,116,116,52,52,36,36,131,131,131,131,99,99,99,99,83,83,83,83,67,67,67,67,19,19,19,19
        align 16
avc_h264bsd_cavlc_totalZeros_5:
        db 181,149,164,164,132,132,36,36,20,20,4,4,115,115,115,115,99,99,99,99,83,83,83,83,67,67,67,67,51,51,51,51
        align 16
avc_h264bsd_cavlc_totalZeros_6:
        db 166,6,21,21,132,132,132,132,147,147,147,147,147,147,147,147,115,115,115,115,115,115,115,115,99,99,99,99,99,99,99,99,83,83,83,83,83,83,83,83,67,67,67,67,67,67,67,67,51,51,51,51,51,51,51,51,35,35,35,35,35,35,35,35
        align 16
avc_h264bsd_cavlc_totalZeros_7:
        db 150,6,21,21,116,116,116,116,131,131,131,131,131,131,131,131,99,99,99,99,99,99,99,99,67,67,67,67,67,67,67,67,51,51,51,51,51,51,51,51,35,35,35,35,35,35,35,35,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82
        align 16
avc_h264bsd_cavlc_totalZeros_8:
        db 134,6,37,37,20,20,20,20,115,115,115,115,115,115,115,115,99,99,99,99,99,99,99,99,51,51,51,51,51,51,51,51,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,66,66,66,66,66,66,66,66,66,66,66,66,66,66,66,66
        align 16
avc_h264bsd_cavlc_totalZeros_9:
        db 22,6,117,117,36,36,36,36,83,83,83,83,83,83,83,83,98,98,98,98,98,98,98,98,98,98,98,98,98,98,98,98,66,66,66,66,66,66,66,66,66,66,66,66,66,66,66,66,50,50,50,50,50,50,50,50,50,50,50,50,50,50,50,50
        align 16
avc_h264bsd_cavlc_totalZeros_10:
        db 21,5,100,100,35,35,35,35,82,82,82,82,82,82,82,82,66,66,66,66,66,66,66,66,50,50,50,50,50,50,50,50
        align 16
avc_h264bsd_cavlc_totalZeros_11:
        db 4,20,35,35,51,51,83,83,65,65,65,65,65,65,65,65
        align 16
avc_h264bsd_cavlc_totalZeros_12:
        db 4,20,67,67,34,34,34,34,49,49,49,49,49,49,49,49
avc_h264bsd_cavlc_totalZeros_13:
        db 3,19,50,50,33,33,33,33
avc_h264bsd_cavlc_totalZeros_14:
        db 2,18,33,33
avc_h264bsd_cavlc_runBefore_1:
        db 17,1
avc_h264bsd_cavlc_runBefore_2:
        db 34,18,1,1
avc_h264bsd_cavlc_runBefore_3:
        db 50,34,18,2
avc_h264bsd_cavlc_runBefore_4:
        db 67,51,34,34,18,18,2,2
avc_h264bsd_cavlc_runBefore_5:
        db 83,67,51,35,18,18,2,2
avc_h264bsd_cavlc_runBefore_6:
        db 19,35,67,51,99,83,2,2
; Generated native x86-64 assembly.
h264bsdConceal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r15, rdi
        mov r12d, dword[rsi + 8]
        mov qword[rbp - 64], rsi
        mov eax, dword[rsi + 12]
        mov dword[rbp - 56], eax
        test edx, edx
        mov dword[rbp - 52], edx
        je avc_h264bsd_conceal_LBB0_4
        cmp edx, 5
        je avc_h264bsd_conceal_LBB0_4
        cmp dword[r15 + 4628], 0
        je avc_h264bsd_conceal_LBB0_3
avc_h264bsd_conceal_LBB0_4:
        lea rbx, [r15 + 2400]
        xor r14d, r14d
avc_h264bsd_conceal_LBB0_5:
        mov rdi, rbx
        mov esi, r14d
        call h264bsdGetRefPicData
        mov r8, rax
        cmp r14d, 14
        ja avc_h264bsd_conceal_LBB0_7
        inc r14d
        test r8, r8
        je avc_h264bsd_conceal_LBB0_5
        jmp avc_h264bsd_conceal_LBB0_7
avc_h264bsd_conceal_LBB0_3:
        xor r8d, r8d
avc_h264bsd_conceal_LBB0_7:
        mov esi, dword[r15 + 2344]
        xor eax, eax
        mov ecx, 216
        mov qword[rbp - 48], 0
        xor r9d, r9d
        mov rdx, rsi
avc_h264bsd_conceal_LBB0_8:
        sub rdx, 1
        jb avc_h264bsd_conceal_LBB0_12
        mov r13, qword[r15 + 2384]
        cmp dword[r13 + rcx], 0
        jne avc_h264bsd_conceal_LBB0_11
        inc r9d
        xor esi, esi
        cmp r9d, r12d
        cmove r9d, eax
        sete sil
        mov rdi, qword[rbp - 48]
        add edi, esi
        mov qword[rbp - 48], rdi
        add rcx, 256
        mov rsi, rdx
        jmp avc_h264bsd_conceal_LBB0_8
avc_h264bsd_conceal_LBB0_11:
        test esi, esi
        je avc_h264bsd_conceal_LBB0_12
        mov qword[rbp - 72], r15
        mov rax, qword[rbp - 48]
        imul eax, r12d
        shl rax, 8
        mov qword[rbp - 104], rax
        add rax, r13
        mov qword[rbp - 96], rax
        mov r14d, r9d
        mov qword[rbp - 80], r8
        mov qword[rbp - 88], r9
        mov r15, qword[rbp - 96]
avc_h264bsd_conceal_LBB0_22:
        test r14, r14
        je avc_h264bsd_conceal_LBB0_23
        dec r14
        mov ebx, r14d
        shl rbx, 8
        lea rdi, [r15 + rbx]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        mov ecx, r14d
        mov r8d, dword[rbp - 52]
        mov r9, qword[rbp - 80]
        call avc_h264bsd_conceal_ConcealMb
        mov r9, qword[rbp - 88]
        mov dword[r15 + rbx + 216], 1
        mov rax, qword[rbp - 72]
        inc dword[rax + 2372]
        jmp avc_h264bsd_conceal_LBB0_22
avc_h264bsd_conceal_LBB0_12:
        mov eax, dword[rbp - 52]
        cmp eax, 7
        je avc_h264bsd_conceal_LBB0_14
        cmp eax, 2
        jne avc_h264bsd_conceal_LBB0_16
avc_h264bsd_conceal_LBB0_14:
        cmp dword[r15 + 4628], 0
        sete al
        test r8, r8
        sete cl
        or cl, al
        je avc_h264bsd_conceal_LBB0_15
avc_h264bsd_conceal_LBB0_17:
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax]
        imul r12d, dword[rbp - 56]
        imul edx, r12d, 384
        mov esi, 128
        call memset
        jmp avc_h264bsd_conceal_LBB0_18
avc_h264bsd_conceal_LBB0_23:
        inc r9d
        mov rax, r9
        shl rax, 8
        mov rcx, qword[rbp - 104]
        add rcx, rax
        add r13, rcx
        mov rbx, qword[rbp - 72]
        mov r14, qword[rbp - 64]
avc_h264bsd_conceal_LBB0_24:
        cmp r9d, r12d
        jae avc_h264bsd_conceal_LBB0_28
        cmp dword[r13 + 216], 0
        jne avc_h264bsd_conceal_LBB0_26
        mov rdi, r13
        mov rsi, r14
        mov rdx, qword[rbp - 48]
        mov ecx, r9d
        mov r8d, dword[rbp - 52]
        mov r15, r9
        mov r9, qword[rbp - 80]
        call avc_h264bsd_conceal_ConcealMb
        mov r9, r15
        mov dword[r13 + 216], 1
        inc dword[rbx + 2372]
avc_h264bsd_conceal_LBB0_26:
        inc r9d
        add r13, 256
        jmp avc_h264bsd_conceal_LBB0_24
avc_h264bsd_conceal_LBB0_28:
        cmp dword[rbp - 48], 0
        je avc_h264bsd_conceal_LBB0_34
        mov rax, qword[rbp - 48]
        dec eax
        mov dword[rbp - 88], eax
        imul eax, r12d
        shl rax, 8
        mov r8, r12
        shl r8, 8
        neg r8
        xor r15d, r15d
        mov qword[rbp - 112], r12
        mov r13d, dword[rbp - 52]
avc_h264bsd_conceal_LBB0_30:
        cmp r15, r12
        je avc_h264bsd_conceal_LBB0_34
        mov rdx, qword[rbp - 72]
        mov r14, qword[rdx + 2384]
        mov qword[rbp - 96], rax
        add r14, rax
        mov ebx, dword[rbp - 88]
avc_h264bsd_conceal_LBB0_32:
        mov rdi, r14
        mov rsi, qword[rbp - 64]
        mov edx, ebx
        mov r12, r8
        mov ecx, r15d
        mov r8d, r13d
        mov r9, qword[rbp - 80]
        call avc_h264bsd_conceal_ConcealMb
        mov r8, r12
        mov dword[r14 + 216], 1
        mov rax, qword[rbp - 72]
        inc dword[rax + 2372]
        add r14, r12
        add ebx, -1
        jb avc_h264bsd_conceal_LBB0_32
        inc r15
        mov rax, qword[rbp - 96]
        add rax, 256
        mov r12, qword[rbp - 112]
        jmp avc_h264bsd_conceal_LBB0_30
avc_h264bsd_conceal_LBB0_34:
        mov rax, qword[rbp - 48]
        lea ebx, [rax + 1]
        imul ebx, r12d
        mov r15, qword[rbp - 72]
avc_h264bsd_conceal_LBB0_36:
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        cmp eax, dword[rbp - 56]
        jae avc_h264bsd_conceal_LBB0_42
        mov r13d, ebx
        shl r13, 8
        add r13, qword[r15 + 2384]
        xor r14d, r14d
avc_h264bsd_conceal_LBB0_38:
        cmp r12, r14
        je avc_h264bsd_conceal_LBB0_35
        cmp dword[r13 + 216], 0
        jne avc_h264bsd_conceal_LBB0_41
        mov rdi, r13
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        mov ecx, r14d
        mov r8d, dword[rbp - 52]
        mov r9, qword[rbp - 80]
        call avc_h264bsd_conceal_ConcealMb
        mov dword[r13 + 216], 1
        inc dword[r15 + 2372]
avc_h264bsd_conceal_LBB0_41:
        inc r14
        add r13, 256
        jmp avc_h264bsd_conceal_LBB0_38
avc_h264bsd_conceal_LBB0_35:
        add ebx, r12d
        jmp avc_h264bsd_conceal_LBB0_36
avc_h264bsd_conceal_LBB0_16:
        test r8, r8
        je avc_h264bsd_conceal_LBB0_17
avc_h264bsd_conceal_LBB0_15:
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax]
        mov eax, dword[rbp - 56]
        imul eax, r12d
        imul edx, eax, 384
        mov rsi, r8
        call memcpy
avc_h264bsd_conceal_LBB0_18:
        mov eax, dword[r15 + 2344]
        mov dword[r15 + 2372], eax
        shl rax, 8
        xor ecx, ecx
avc_h264bsd_conceal_LBB0_19:
        cmp rax, rcx
        je avc_h264bsd_conceal_LBB0_42
        mov rdx, qword[r15 + 2384]
        mov dword[rdx + rcx + 8], 1
        add rcx, 256
        jmp avc_h264bsd_conceal_LBB0_19
avc_h264bsd_conceal_LBB0_42:
        xor eax, eax
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
avc_h264bsd_conceal_LCPI1_0:
        dd 0
        dd 0
        dd 0
        dd 40
avc_h264bsd_conceal_ConcealMb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 680
        mov qword[rbp - 88], r9
        mov r12d, r8d
        mov r14d, ecx
        mov r15, rsi
        mov rbx, rdi
        mov eax, dword[rsi + 8]
        mov ecx, dword[rsi + 12]
        mov qword[rbp - 64], rcx
        mov qword[rbp - 72], rax
        mov r13d, eax
        mov dword[rbp - 80], edx
        imul r13d, edx
        lea esi, [r14 + r13]
        mov rdi, r15
        call h264bsdSetCurrImageMbPointers
        mov qword[rbp - 208], r13
        mov eax, r13d
        shl eax, 8
        mov qword[rbp - 280], r15
        add rax, qword[r15]
        mov qword[rbp - 96], rax
        mov r15d, r14d
        shl r15d, 4
        mov dword[rbx], 6
        movdqa xmm0, dqword[avc_h264bsd_conceal_LCPI1_0]
        movdqu dqword[rbx + 8], xmm0
        mov qword[rbp - 56], rbx
        and dword[rbx + 24], 0
        cmp r12d, 7
        je avc_h264bsd_conceal_LBB1_2
        cmp r12d, 2
        jne avc_h264bsd_conceal_LBB1_3
avc_h264bsd_conceal_LBB1_2:
        lea rdi, [rbp - 688]
        mov edx, 384
        xor esi, esi
        call memset
        mov r12, qword[rbp - 72]
avc_h264bsd_conceal_LBB1_5:
        add qword[rbp - 96], r15
        lea r15, [rbp - 272]
        push 64
        pop rdx
        mov rdi, r15
        xor esi, esi
        call memset
        mov r9d, dword[rbp - 80]
        test r9d, r9d
        mov r13, qword[rbp - 64]
        je avc_h264bsd_conceal_LBB1_6
        mov rax, r12
        shl rax, 8
        mov rcx, qword[rbp - 56]
        sub rcx, rax
        cmp dword[rcx + 216], 0
        je avc_h264bsd_conceal_LBB1_6
        mov ecx, r12d
        shl ecx, 4
        mov rax, qword[rbp - 96]
        sub rax, rcx
        movd xmm1, dword[rax]
        pxor xmm0, xmm0
        punpcklbw xmm1, xmm0
        pshufd xmm2, xmm1, 85
        paddw xmm2, xmm1
        movdqa xmm1, xmm2
        psrld xmm1, 16
        paddw xmm1, xmm2
        pextrw edx, xmm1, 0
        movd xmm1, dword[rax + 4]
        punpcklbw xmm1, xmm0
        pshufd xmm2, xmm1, 85
        paddw xmm2, xmm1
        movdqa xmm1, xmm2
        psrld xmm1, 16
        paddw xmm1, xmm2
        pextrw esi, xmm1, 0
        movd xmm1, dword[rax + 8]
        punpcklbw xmm1, xmm0
        pshufd xmm2, xmm1, 85
        paddw xmm2, xmm1
        movdqa xmm1, xmm2
        psrld xmm1, 16
        paddw xmm1, xmm2
        pextrw edi, xmm1, 0
        movd xmm1, dword[rax + 12]
        punpcklbw xmm1, xmm0
        pshufd xmm0, xmm1, 85
        paddw xmm0, xmm1
        movdqa xmm1, xmm0
        psrld xmm1, 16
        paddw xmm1, xmm0
        pextrw r8d, xmm1, 0
        push 1
        pop rbx
        mov qword[rbp - 104], rdx
        mov qword[rbp - 192], rsi
        lea eax, [rsi + rdx]
        mov qword[rbp - 184], rdi
        mov qword[rbp - 176], r8
        lea edx, [r8 + rdi]
        lea esi, [rdx + rax]
        add dword[rbp - 272], esi
        sub eax, edx
        add dword[rbp - 268], eax
        mov al, 1
        mov qword[rbp - 88], rax
        jmp avc_h264bsd_conceal_LBB1_9
avc_h264bsd_conceal_LBB1_6:
        mov qword[rbp - 104], 0
        mov qword[rbp - 192], 0
        mov qword[rbp - 184], 0
        mov qword[rbp - 176], 0
        mov qword[rbp - 88], 0
        xor ebx, ebx
avc_h264bsd_conceal_LBB1_9:
        lea eax, [r13 - 1]
        mov qword[rbp - 136], 0
        cmp r9d, eax
        jne avc_h264bsd_conceal_LBB1_11
        mov qword[rbp - 144], rax
        mov qword[rbp - 152], rax
        mov qword[rbp - 160], rax
        mov qword[rbp - 168], rax
        mov qword[rbp - 200], 0
        jmp avc_h264bsd_conceal_LBB1_14
avc_h264bsd_conceal_LBB1_11:
        mov rax, r12
        shl rax, 8
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + rax + 216], 0
        je avc_h264bsd_conceal_LBB1_12
        mov eax, r12d
        shl eax, 8
        mov rcx, qword[rbp - 96]
        movd xmm1, dword[rcx + rax]
        pxor xmm0, xmm0
        punpcklbw xmm1, xmm0
        pshufd xmm2, xmm1, 85
        paddw xmm2, xmm1
        movdqa xmm1, xmm2
        psrld xmm1, 16
        paddw xmm1, xmm2
        pextrw edx, xmm1, 0
        movd xmm1, dword[rcx + rax + 4]
        punpcklbw xmm1, xmm0
        pshufd xmm2, xmm1, 85
        paddw xmm2, xmm1
        movdqa xmm1, xmm2
        psrld xmm1, 16
        paddw xmm1, xmm2
        pextrw esi, xmm1, 0
        movd xmm1, dword[rcx + rax + 8]
        punpcklbw xmm1, xmm0
        pshufd xmm2, xmm1, 85
        paddw xmm2, xmm1
        movdqa xmm1, xmm2
        psrld xmm1, 16
        paddw xmm1, xmm2
        pextrw edi, xmm1, 0
        movd xmm1, dword[rcx + rax + 12]
        punpcklbw xmm1, xmm0
        pshufd xmm0, xmm1, 85
        paddw xmm0, xmm1
        movdqa xmm1, xmm0
        psrld xmm1, 16
        paddw xmm1, xmm0
        pextrw r8d, xmm1, 0
        inc ebx
        mov qword[rbp - 168], rdx
        mov qword[rbp - 160], rsi
        lea eax, [rsi + rdx]
        mov qword[rbp - 152], rdi
        mov qword[rbp - 144], r8
        lea edx, [r8 + rdi]
        lea esi, [rdx + rax]
        add dword[rbp - 272], esi
        sub eax, edx
        add dword[rbp - 268], eax
        mov al, 1
        mov qword[rbp - 200], rax
        jmp avc_h264bsd_conceal_LBB1_14
avc_h264bsd_conceal_LBB1_3:
        and dword[rbp - 284], 0
        mov r12, qword[rbp - 72]
        mov dword[rbp - 264], r12d
        mov rax, qword[rbp - 64]
        mov dword[rbp - 260], eax
        mov rax, qword[rbp - 88]
        mov qword[rbp - 272], rax
        test rax, rax
        je avc_h264bsd_conceal_LBB1_4
        mov r8d, dword[rbp - 80]
        shl r8d, 4
        push 16
        pop rax
        mov dword[rsp + 16], eax
        mov dword[rsp + 8], eax
        and dword[rsp], 0
        lea rbx, [rbp - 688]
        lea rsi, [rbp - 284]
        lea rdx, [rbp - 272]
        mov rdi, rbx
        mov ecx, r15d
        xor r9d, r9d
        call h264bsdPredictSamples
        mov rdi, qword[rbp - 280]
        mov rsi, rbx
        jmp avc_h264bsd_conceal_LBB1_82
avc_h264bsd_conceal_LBB1_12:
        mov qword[rbp - 200], 0
        mov qword[rbp - 144], rax
        mov qword[rbp - 152], rax
        mov qword[rbp - 160], rax
        mov qword[rbp - 168], rax
avc_h264bsd_conceal_LBB1_14:
        test r14d, r14d
        je avc_h264bsd_conceal_LBB1_15
        mov rax, qword[rbp - 56]
        cmp dword[rax - 40], 0
        je avc_h264bsd_conceal_LBB1_17
        mov rcx, qword[rbp - 96]
        movzx edx, byte[rcx - 1]
        mov eax, r12d
        shl eax, 4
        movzx edi, byte[rcx + rax - 1]
        add edi, edx
        mov edx, r12d
        shl edx, 5
        movzx r8d, byte[rcx + rdx - 1]
        imul esi, r12d, 48
        movzx r11d, byte[rcx + rsi - 1]
        add r11d, r8d
        add r11d, edi
        mov edi, r12d
        shl edi, 6
        lea r8, [rcx + rdi]
        dec r8
        movzx r9d, byte[rcx + rdi - 1]
        movzx r10d, byte[rax + r8]
        add r10d, r9d
        movzx r9d, byte[rdx + r8]
        movzx r12d, byte[rsi + r8]
        add r12d, r9d
        add r12d, r10d
        movzx r9d, byte[rdi + r8]
        add r8, rdi
        movzx r10d, byte[rax + r8]
        add r10d, r9d
        movzx r9d, byte[rdx + r8]
        mov rcx, rbx
        movzx ebx, byte[rsi + r8]
        add ebx, r9d
        add ebx, r10d
        lea r9, [r8 + rdi]
        movzx edi, byte[rdi + r8]
        movzx eax, byte[rax + r9]
        add eax, edi
        movzx edx, byte[rdx + r9]
        movzx esi, byte[rsi + r9]
        add esi, edx
        add esi, eax
        mov qword[rbp - 136], r11
        mov qword[rbp - 128], r12
        lea eax, [r12 + r11]
        mov r12, qword[rbp - 72]
        mov qword[rbp - 120], rbx
        mov qword[rbp - 112], rsi
        lea edx, [rsi + rbx]
        mov rbx, rcx
        lea esi, [rdx + rax]
        add dword[rbp - 272], esi
        sub eax, edx
        add dword[rbp - 256], eax
        lea edx, [rcx + 1]
        push 1
        pop rax
        mov sil, 1
        mov qword[rbp - 80], rsi
        jmp avc_h264bsd_conceal_LBB1_19
avc_h264bsd_conceal_LBB1_17:
        mov qword[rbp - 136], 0
avc_h264bsd_conceal_LBB1_15:
        mov edx, ebx
        mov qword[rbp - 128], 0
        mov qword[rbp - 120], 0
        mov qword[rbp - 112], 0
        mov qword[rbp - 80], 0
        xor eax, eax
avc_h264bsd_conceal_LBB1_19:
        lea esi, [r12 - 1]
        cmp r14d, esi
        je avc_h264bsd_conceal_LBB1_21
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + 472], 0
        je avc_h264bsd_conceal_LBB1_21
        mov rcx, qword[rbp - 96]
        movzx esi, byte[rcx + 16]
        mov edi, r12d
        shl edi, 4
        movzx r8d, byte[rcx + rdi + 16]
        add r8d, esi
        mov r9d, r12d
        shl r9d, 5
        movzx esi, byte[rcx + r9 + 16]
        imul r10d, r12d, 48
        mov r11, r12
        movzx r12d, byte[rcx + r10 + 16]
        add r12d, esi
        add r12d, r8d
        shl r11d, 6
        lea r13, [rcx + r11]
        add r13, 16
        movzx esi, byte[rcx + r11 + 16]
        movzx r8d, byte[rdi + r13]
        add r8d, esi
        mov rcx, rbx
        movzx ebx, byte[r9 + r13]
        movzx esi, byte[r10 + r13]
        add esi, ebx
        add esi, r8d
        add esi, r12d
        movzx r8d, byte[r11 + r13]
        add r13, r11
        movzx ebx, byte[rdi + r13]
        add ebx, r8d
        movzx r12d, byte[r9 + r13]
        movzx r8d, byte[r10 + r13]
        add r8d, r12d
        add r8d, ebx
        lea rbx, [r11 + r13]
        movzx r11d, byte[r11 + r13]
        movzx edi, byte[rdi + rbx]
        add edi, r11d
        movzx r11d, byte[r9 + rbx]
        movzx r9d, byte[r10 + rbx]
        mov rbx, rcx
        add r9d, r11d
        add r9d, edi
        lea r10d, [r9 + r8]
        lea edi, [r10 + rsi]
        add dword[rbp - 272], edi
        inc edx
        inc eax
        mov edi, esi
        sub edi, r10d
        add edi, dword[rbp - 256]
        test ebx, ebx
        setne r10b
        mov r11, qword[rbp - 80]
        xor r11b, 1
        or r11b, r10b
        mov dword[rbp - 256], edi
        jne avc_h264bsd_conceal_LBB1_24
        mov rcx, qword[rbp - 136]
        mov r10, qword[rbp - 128]
        add ecx, r10d
        mov r10, qword[rbp - 120]
        mov r11, qword[rbp - 112]
        add r10d, r11d
        add r10d, ecx
        add esi, r8d
        add esi, r9d
        sub r10d, esi
        sar r10d, 5
        mov dword[rbp - 268], r10d
        mov cl, 1
        mov dword[rbp - 56], ecx
        mov r12, qword[rbp - 72]
        mov r13, qword[rbp - 64]
        jmp avc_h264bsd_conceal_LBB1_30
avc_h264bsd_conceal_LBB1_21:
        xor esi, esi
        mov dword[rbp - 56], 0
        test ebx, ebx
        mov r8, qword[rbp - 104]
        je avc_h264bsd_conceal_LBB1_26
avc_h264bsd_conceal_LBB1_25:
        add bl, 3
        mov ecx, ebx
        sar dword[rbp - 268], cl
        mov dword[rbp - 56], esi
avc_h264bsd_conceal_LBB1_26:
        test eax, eax
        sete cl
        mov rsi, qword[rbp - 200]
        and sil, byte[rbp - 88]
        and sil, cl
        cmp sil, 1
        jne avc_h264bsd_conceal_LBB1_28
        mov rax, qword[rbp - 192]
        add eax, r8d
        mov rcx, qword[rbp - 184]
        mov rsi, qword[rbp - 176]
        add ecx, esi
        add ecx, eax
        mov rax, qword[rbp - 152]
        mov rsi, qword[rbp - 144]
        add eax, esi
        mov rsi, qword[rbp - 168]
        mov rdi, qword[rbp - 160]
        add esi, edi
        add esi, eax
        sub ecx, esi
        sar ecx, 5
        mov dword[rbp - 256], ecx
        jmp avc_h264bsd_conceal_LBB1_31
avc_h264bsd_conceal_LBB1_28:
        test eax, eax
        je avc_h264bsd_conceal_LBB1_31
        mov edi, dword[rbp - 256]
avc_h264bsd_conceal_LBB1_30:
        add al, 3
        mov ecx, eax
        sar edi, cl
        mov dword[rbp - 256], edi
avc_h264bsd_conceal_LBB1_31:
        mov eax, dword[rbp - 272]
        cmp edx, 3
        je avc_h264bsd_conceal_LBB1_36
        cmp edx, 2
        je avc_h264bsd_conceal_LBB1_35
        cmp edx, 1
        jne avc_h264bsd_conceal_LBB1_37
        sar eax, 4
        jmp avc_h264bsd_conceal_LBB1_38
avc_h264bsd_conceal_LBB1_35:
        sar eax, 5
        jmp avc_h264bsd_conceal_LBB1_38
avc_h264bsd_conceal_LBB1_36:
        imul eax, eax, 21
        sar eax, 10
        jmp avc_h264bsd_conceal_LBB1_38
avc_h264bsd_conceal_LBB1_37:
        sar eax, 6
avc_h264bsd_conceal_LBB1_38:
        mov dword[rbp - 272], eax
        mov rdi, r15
        call avc_h264bsd_conceal_Transform
        xor eax, eax
        mov edx, 255
avc_h264bsd_conceal_LBB1_39:
        cmp eax, 256
        je avc_h264bsd_conceal_LBB1_45
        mov ecx, eax
        and ecx, 12
        mov ecx, dword[r15 + rcx]
        test ecx, ecx
        jg avc_h264bsd_conceal_LBB1_42
        xor ecx, ecx
avc_h264bsd_conceal_LBB1_42:
        cmp ecx, edx
        jl avc_h264bsd_conceal_LBB1_44
        mov ecx, 255
avc_h264bsd_conceal_LBB1_44:
        mov byte[rbp + rax - 688], cl
        inc rax
        xor ecx, ecx
        test al, 63
        sete cl
        shl ecx, 4
        add r15, rcx
        jmp avc_h264bsd_conceal_LBB1_39
avc_h264bsd_conceal_LBB1_45:
        imul r13d, r12d
        mov eax, r13d
        shl eax, 8
        mov rcx, qword[rbp - 280]
        add rax, qword[rcx]
        mov rcx, qword[rbp - 208]
        shl ecx, 6
        shl r14d, 3
        add r14, rcx
        add r14, rax
        mov rax, qword[rbp - 88]
        mov ecx, eax
        and cl, byte[rbp - 200]
        lea edx, [8*r12]
        mov rax, r12
        mov qword[rbp - 208], rdx
        neg rdx
        mov qword[rbp - 296], rdx
        mov ebx, eax
        shl ebx, 6
        shl eax, 4
        mov qword[rbp - 72], rax
        lea r15, [rbp - 432]
        shl r13d, 6
        xor eax, eax
        xor cl, 1
        mov byte[rbp - 41], cl
        mov qword[rbp - 64], r13
avc_h264bsd_conceal_LBB1_46:
        cmp rax, 2
        je avc_h264bsd_conceal_LBB1_81
        mov qword[rbp - 96], rax
        xor r13d, r13d
        lea rdi, [rbp - 272]
        xor esi, esi
        push 64
        pop rdx
        call memset
        cmp byte[rbp - 88], 0
        je avc_h264bsd_conceal_LBB1_49
        mov rdi, qword[rbp - 296]
        movzx eax, byte[r14 + rdi]
        movzx ecx, byte[r14 + rdi + 1]
        add ecx, eax
        movzx eax, byte[r14 + rdi + 2]
        movzx edx, byte[r14 + rdi + 3]
        add edx, eax
        movzx eax, byte[r14 + rdi + 4]
        movzx esi, byte[r14 + rdi + 5]
        add esi, eax
        movzx eax, byte[r14 + rdi + 6]
        movzx edi, byte[r14 + rdi + 7]
        add edi, eax
        mov qword[rbp - 104], rcx
        mov qword[rbp - 192], rdx
        lea eax, [rdx + rcx]
        mov qword[rbp - 184], rsi
        mov qword[rbp - 176], rdi
        lea ecx, [rdi + rsi]
        lea edx, [rcx + rax]
        add dword[rbp - 272], edx
        sub eax, ecx
        add dword[rbp - 268], eax
        push 1
        pop rax
        mov r13d, eax
avc_h264bsd_conceal_LBB1_49:
        cmp byte[rbp - 200], 0
        je avc_h264bsd_conceal_LBB1_51
        movzx eax, byte[r14 + rbx]
        movzx ecx, byte[r14 + rbx + 1]
        add ecx, eax
        movzx eax, byte[r14 + rbx + 2]
        movzx edx, byte[r14 + rbx + 3]
        add edx, eax
        movzx eax, byte[r14 + rbx + 4]
        movzx esi, byte[r14 + rbx + 5]
        add esi, eax
        movzx eax, byte[r14 + rbx + 6]
        movzx edi, byte[r14 + rbx + 7]
        add edi, eax
        inc r13d
        mov qword[rbp - 168], rcx
        mov qword[rbp - 160], rdx
        lea eax, [rdx + rcx]
        mov qword[rbp - 152], rsi
        mov qword[rbp - 144], rdi
        lea ecx, [rdi + rsi]
        lea edx, [rcx + rax]
        add dword[rbp - 272], edx
        sub eax, ecx
        add dword[rbp - 268], eax
avc_h264bsd_conceal_LBB1_51:
        xor eax, eax
        mov edx, r13d
        cmp byte[rbp - 80], 0
        je avc_h264bsd_conceal_LBB1_53
        movzx eax, byte[r14 - 1]
        mov r9, qword[rbp - 208]
        movzx esi, byte[r14 + r9 - 1]
        add esi, eax
        mov rdx, qword[rbp - 72]
        lea rax, [r14 + rdx]
        dec rax
        movzx ecx, byte[r14 + rdx - 1]
        movzx edi, byte[r9 + rax]
        add edi, ecx
        movzx ecx, byte[rdx + rax]
        add rax, rdx
        movzx r8d, byte[r9 + rax]
        add r8d, ecx
        movzx ecx, byte[rdx + rax]
        add rax, rdx
        movzx r9d, byte[r9 + rax]
        add r9d, ecx
        lea edx, [r13 + 1]
        mov qword[rbp - 136], rsi
        mov qword[rbp - 128], rdi
        lea eax, [rdi + rsi]
        mov qword[rbp - 120], r8
        mov qword[rbp - 112], r9
        lea ecx, [r9 + r8]
        lea esi, [rcx + rax]
        add dword[rbp - 272], esi
        sub eax, ecx
        add dword[rbp - 256], eax
        push 1
        pop rax
avc_h264bsd_conceal_LBB1_53:
        cmp byte[rbp - 56], 0
        je avc_h264bsd_conceal_LBB1_54
        movzx ecx, byte[r14 + 8]
        mov r10, qword[rbp - 208]
        movzx esi, byte[r14 + r10 + 8]
        add esi, ecx
        mov r9, qword[rbp - 72]
        lea r8, [r14 + r9]
        add r8, 8
        movzx edi, byte[r14 + r9 + 8]
        movzx ecx, byte[r10 + r8]
        add ecx, edi
        add ecx, esi
        movzx esi, byte[r9 + r8]
        add r8, r9
        movzx edi, byte[r10 + r8]
        add edi, esi
        movzx esi, byte[r9 + r8]
        add r8, r9
        movzx r8d, byte[r10 + r8]
        add r8d, esi
        lea r9d, [r8 + rdi]
        lea esi, [r9 + rcx]
        add dword[rbp - 272], esi
        inc edx
        inc eax
        mov esi, ecx
        sub esi, r9d
        add esi, dword[rbp - 256]
        mov dword[rbp - 256], esi
        test r13d, r13d
        setne r9b
        mov r10, qword[rbp - 80]
        xor r10b, 1
        or r10b, r9b
        jne avc_h264bsd_conceal_LBB1_57
        mov r9, qword[rbp - 136]
        mov r10, qword[rbp - 128]
        add r9d, r10d
        mov r10, qword[rbp - 120]
        mov r11, qword[rbp - 112]
        add r10d, r11d
        add r10d, r9d
        add ecx, edi
        add ecx, r8d
        sub r10d, ecx
        sar r10d, 4
        mov dword[rbp - 268], r10d
        jmp avc_h264bsd_conceal_LBB1_64
avc_h264bsd_conceal_LBB1_54:
        test r13d, r13d
        jne avc_h264bsd_conceal_LBB1_58
        jmp avc_h264bsd_conceal_LBB1_59
avc_h264bsd_conceal_LBB1_57:
        test r13d, r13d
        je avc_h264bsd_conceal_LBB1_64
avc_h264bsd_conceal_LBB1_58:
        add r13b, 2
        mov ecx, r13d
        sar dword[rbp - 268], cl
avc_h264bsd_conceal_LBB1_59:
        test eax, eax
        setne cl
        or cl, byte[rbp - 41]
        jne avc_h264bsd_conceal_LBB1_61
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 192]
        add eax, ecx
        mov rcx, qword[rbp - 184]
        mov rsi, qword[rbp - 176]
        add esi, ecx
        add esi, eax
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 144]
        add eax, ecx
        mov rcx, qword[rbp - 168]
        mov rdi, qword[rbp - 160]
        add ecx, edi
        add ecx, eax
        sub esi, ecx
        sar esi, 4
        jmp avc_h264bsd_conceal_LBB1_65
avc_h264bsd_conceal_LBB1_61:
        test eax, eax
        je avc_h264bsd_conceal_LBB1_62
        mov esi, dword[rbp - 256]
avc_h264bsd_conceal_LBB1_64:
        add al, 2
        mov ecx, eax
        sar esi, cl
avc_h264bsd_conceal_LBB1_65:
        mov r12, qword[rbp - 64]
        mov dword[rbp - 256], esi
avc_h264bsd_conceal_LBB1_66:
        mov eax, dword[rbp - 272]
        cmp edx, 3
        je avc_h264bsd_conceal_LBB1_71
        cmp edx, 2
        je avc_h264bsd_conceal_LBB1_70
        cmp edx, 1
        jne avc_h264bsd_conceal_LBB1_72
        sar eax, 3
        jmp avc_h264bsd_conceal_LBB1_73
avc_h264bsd_conceal_LBB1_70:
        sar eax, 4
        jmp avc_h264bsd_conceal_LBB1_73
avc_h264bsd_conceal_LBB1_71:
        imul eax, eax, 21
        sar eax, 9
        jmp avc_h264bsd_conceal_LBB1_73
avc_h264bsd_conceal_LBB1_72:
        sar eax, 5
avc_h264bsd_conceal_LBB1_73:
        mov dword[rbp - 272], eax
        lea r13, [rbp - 272]
        mov rdi, r13
        call avc_h264bsd_conceal_Transform
        xor eax, eax
        mov rcx, r13
        mov r13, r12
avc_h264bsd_conceal_LBB1_74:
        cmp eax, 64
        je avc_h264bsd_conceal_LBB1_80
        mov edx, eax
        and edx, 6
        mov edx, dword[rcx + 2*rdx]
        test edx, edx
        jg avc_h264bsd_conceal_LBB1_77
        xor edx, edx
avc_h264bsd_conceal_LBB1_77:
        mov esi, 255
        cmp edx, esi
        jl avc_h264bsd_conceal_LBB1_79
        mov edx, 255
avc_h264bsd_conceal_LBB1_79:
        mov byte[r15 + rax], dl
        inc rax
        xor edx, edx
        test al, 15
        sete dl
        shl edx, 4
        add rcx, rdx
        jmp avc_h264bsd_conceal_LBB1_74
avc_h264bsd_conceal_LBB1_80:
        add r14, r13
        mov rax, qword[rbp - 96]
        inc rax
        add r15, 64
        jmp avc_h264bsd_conceal_LBB1_46
avc_h264bsd_conceal_LBB1_62:
        mov r12, qword[rbp - 64]
        jmp avc_h264bsd_conceal_LBB1_66
avc_h264bsd_conceal_LBB1_81:
        lea rsi, [rbp - 688]
        mov rdi, qword[rbp - 280]
avc_h264bsd_conceal_LBB1_82:
        call h264bsdWriteMacroblock
        add rsp, 680
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_conceal_LBB1_4:
        lea rdi, [rbp - 688]
        mov edx, 384
        xor esi, esi
        call memset
        jmp avc_h264bsd_conceal_LBB1_5
avc_h264bsd_conceal_LBB1_24:
        mov sil, 1
        mov cl, 1
        mov dword[rbp - 56], ecx
        test ebx, ebx
        mov r12, qword[rbp - 72]
        mov r13, qword[rbp - 64]
        mov r8, qword[rbp - 104]
        jne avc_h264bsd_conceal_LBB1_25
        jmp avc_h264bsd_conceal_LBB1_30
avc_h264bsd_conceal_Transform:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 16]
        movq xmm0, qword[rdi]
        pshufd xmm1, xmm0, 85
        movd ecx, xmm1
        mov edx, ecx
        or edx, eax
        jne avc_h264bsd_conceal_LBB2_3
        movd dword[rdi + 60], xmm0
        movd dword[rdi + 56], xmm0
        movd dword[rdi + 52], xmm0
        pshufd xmm0, xmm0, 0
        movdqu dqword[rdi + 36], xmm0
        movdqu dqword[rdi + 20], xmm0
        movdqu dqword[rdi + 4], xmm0
avc_h264bsd_conceal_LBB2_2:
        pop rbp
        ret
avc_h264bsd_conceal_LBB2_3:
        pshufd xmm1, xmm0, 225
        mov edx, ecx
        sar edx, 1
        movd xmm2, edx
        movd esi, xmm0
        punpckldq xmm0, xmm2
        paddd xmm0, xmm1
        movq qword[rdi], xmm0
        mov r8d, esi
        sub r8d, edx
        mov dword[rdi + 8], r8d
        sub esi, ecx
        mov dword[rdi + 12], esi
        mov dword[rdi + 20], eax
        mov dword[rdi + 24], eax
        mov dword[rdi + 28], eax
        xor eax, eax
avc_h264bsd_conceal_LBB2_4:
        cmp eax, 4
        je avc_h264bsd_conceal_LBB2_2
        mov ecx, dword[rdi + 4*rax]
        mov edx, dword[rdi + 4*rax + 16]
        lea esi, [rdx + rcx]
        mov dword[rdi + 4*rax], esi
        mov esi, edx
        sar esi, 1
        lea r8d, [rsi + rcx]
        mov dword[rdi + 4*rax + 16], r8d
        mov r8d, ecx
        sub r8d, esi
        mov dword[rdi + 4*rax + 32], r8d
        sub ecx, edx
        mov dword[rdi + 4*rax + 48], ecx
        inc rax
        jmp avc_h264bsd_conceal_LBB2_4
; Generated native x86-64 assembly.
InnerBoundaryStrength2:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        movsx eax, word[rdi + 4*rcx + 152]
        mov r8d, edx
        movsx r9d, word[rdi + 4*r8 + 152]
        mov r10d, eax
        sub r10d, r9d
        sub r9d, eax
        cmovl r9d, r10d
        push 1
        pop rax
        cmp r9w, 3
        ja avc_h264bsd_deblocking_LBB0_3
        movsx r8d, word[rdi + 4*r8 + 154]
        movsx ecx, word[rdi + 4*rcx + 154]
        mov r9d, ecx
        sub r9d, r8d
        sub r8d, ecx
        cmovl r8d, r9d
        cmp r8w, 3
        ja avc_h264bsd_deblocking_LBB0_3
        shr esi, 2
        mov rcx, qword[rdi + 8*rsi + 120]
        shr edx, 2
        xor eax, eax
        cmp rcx, qword[rdi + 8*rdx + 120]
        setne al
avc_h264bsd_deblocking_LBB0_3:
        pop rbp
        ret
        align 16
avc_h264bsd_deblocking_LCPI1_0:
        dd 3
        dd 3
        dd 3
        dd 3
h264bsdFilterPicture:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 488
        mov r10d, dword[rdi + 8]
        mov qword[rbp - 432], rdi
        mov eax, dword[rdi + 12]
        mov edi, eax
        imul edi, r10d
        mov r8d, r10d
        shl r8d, 4
        mov ecx, r8d
        neg ecx
        lea edx, [rcx + rcx]
        movsxd rdx, edx
        mov qword[rbp - 512], rdx
        movsxd rdx, ecx
        imul ecx, r10d, -48
        movsxd rcx, ecx
        mov qword[rbp - 496], rcx
        mov r9d, r10d
        shl r9d, 5
        mov qword[rbp - 504], rdx
        lea ecx, [4*rdx]
        movsxd rcx, ecx
        mov qword[rbp - 488], rcx
        imul ecx, r10d, 48
        movsxd rcx, ecx
        mov qword[rbp - 480], rcx
        mov ecx, r10d
        shl ecx, 6
        mov qword[rbp - 520], rcx
        mov ecx, edi
        shl ecx, 8
        mov qword[rbp - 472], rcx
        shl edi, 6
        movsxd rcx, r8d
        mov qword[rbp - 464], rcx
        mov qword[rbp - 528], r9
        movsxd rcx, r9d
        mov qword[rbp - 456], rcx
        mov qword[rbp - 440], r10
        lea ecx, [8*r10]
        mov dword[rbp - 52], ecx
        mov qword[rbp - 408], rdi
        mov qword[rbp - 168], r8
        lea rcx, [rdi + r8]
        mov qword[rbp - 448], rcx
        mov qword[rbp - 424], 0
        xor ecx, ecx
avc_h264bsd_deblocking_LBB1_1:
        cmp ecx, eax
        jae avc_h264bsd_deblocking_LBB1_193
        mov dword[rbp - 412], ecx
        mov qword[rbp - 160], rsi
        mov eax, dword[rsi + 8]
        cmp eax, 1
        je avc_h264bsd_deblocking_LBB1_192
        mov r14, qword[rbp - 160]
        mov rbx, qword[r14 + 224]
        push 1
        pop r15
        test rbx, rbx
        je avc_h264bsd_deblocking_LBB1_7
        push 5
        pop r15
        cmp eax, 2
        jne avc_h264bsd_deblocking_LBB1_7
        mov eax, dword[r14 + 4]
        xor ecx, ecx
        cmp eax, dword[rbx + 4]
        sete cl
        mov r12, qword[r14 + 232]
        lea r15d, [4*rcx + 1]
        test r12, r12
        jne avc_h264bsd_deblocking_LBB1_10
        jmp avc_h264bsd_deblocking_LBB1_6
avc_h264bsd_deblocking_LBB1_7:
        mov r12, qword[r14 + 232]
        test r12, r12
        je avc_h264bsd_deblocking_LBB1_6
        cmp eax, 2
        jne avc_h264bsd_deblocking_LBB1_11
        mov eax, dword[r14 + 4]
avc_h264bsd_deblocking_LBB1_10:
        cmp eax, dword[r12 + 4]
        jne avc_h264bsd_deblocking_LBB1_12
avc_h264bsd_deblocking_LBB1_11:
        or r15d, 2
        jmp avc_h264bsd_deblocking_LBB1_12
avc_h264bsd_deblocking_LBB1_6:
        xor r12d, r12d
avc_h264bsd_deblocking_LBB1_12:
        test r15b, 2
        jne avc_h264bsd_deblocking_LBB1_13
        and dword[rbp - 296], 0
        and dword[rbp - 304], 0
        and dword[rbp - 312], 0
        and dword[rbp - 320], 0
        mov r14b, 1
        jmp avc_h264bsd_deblocking_LBB1_20
avc_h264bsd_deblocking_LBB1_13:
        cmp dword[r14], 5
        ja avc_h264bsd_deblocking_LBB1_15
        cmp dword[r12], 6
        jb avc_h264bsd_deblocking_LBB1_16
avc_h264bsd_deblocking_LBB1_15:
        push 4
        pop rax
        mov dword[rbp - 296], eax
        mov dword[rbp - 304], eax
        mov dword[rbp - 312], eax
        mov dword[rbp - 320], eax
avc_h264bsd_deblocking_LBB1_18:
        xor r14d, r14d
avc_h264bsd_deblocking_LBB1_20:
        test r15b, 4
        mov dword[rbp - 152], r15d
        jne avc_h264bsd_deblocking_LBB1_21
        and dword[rbp - 220], 0
        and dword[rbp - 252], 0
        and dword[rbp - 284], 0
        and dword[rbp - 316], 0
        mov rax, qword[rbp - 160]
        mov r12d, dword[rax]
        jmp avc_h264bsd_deblocking_LBB1_31
avc_h264bsd_deblocking_LBB1_21:
        mov rax, qword[rbp - 160]
        mov r12d, dword[rax]
        cmp r12d, 5
        ja avc_h264bsd_deblocking_LBB1_23
        cmp dword[rbx], 6
        jb avc_h264bsd_deblocking_LBB1_24
avc_h264bsd_deblocking_LBB1_23:
        push 4
        pop rax
        mov dword[rbp - 220], eax
        mov dword[rbp - 252], eax
        mov dword[rbp - 284], eax
        mov dword[rbp - 316], eax
        xor r14d, r14d
avc_h264bsd_deblocking_LBB1_31:
        cmp r12d, 6
        jb avc_h264bsd_deblocking_LBB1_28
        mov rax, 12884901891
        mov qword[rbp - 200], rax
        push 3
        pop rcx
        mov dword[rbp - 224], ecx
        mov qword[rbp - 232], rax
        mov dword[rbp - 256], ecx
        mov qword[rbp - 264], rax
        movaps xmm0, dqword[avc_h264bsd_deblocking_LCPI1_0]
        movups dqword[rbp - 216], xmm0
        movups dqword[rbp - 248], xmm0
        movups dqword[rbp - 280], xmm0
        mov qword[rbp - 292], rax
        mov dword[rbp - 300], ecx
        mov dword[rbp - 308], ecx
        jmp avc_h264bsd_deblocking_LBB1_95
avc_h264bsd_deblocking_LBB1_16:
        mov rdi, r14
        mov rsi, r12
        xor edx, edx
        push 10
        pop rcx
        call avc_h264bsd_deblocking_EdgeBoundaryStrength
        mov r13d, eax
        mov dword[rbp - 320], eax
        mov rdi, r14
        mov rsi, r12
        push 1
        pop rdx
        push 11
        pop rcx
        call avc_h264bsd_deblocking_EdgeBoundaryStrength
        mov dword[rbp - 64], eax
        mov dword[rbp - 312], eax
        mov rdi, r14
        mov rsi, r12
        push 4
        pop rdx
        push 14
        pop rcx
        call avc_h264bsd_deblocking_EdgeBoundaryStrength
        mov dword[rbp - 44], eax
        mov dword[rbp - 304], eax
        mov rdi, r14
        mov rsi, r12
        push 5
        pop rdx
        push 15
        pop rcx
        call avc_h264bsd_deblocking_EdgeBoundaryStrength
        mov dword[rbp - 296], eax
        or r13d, dword[rbp - 64]
        jne avc_h264bsd_deblocking_LBB1_18
        mov r14b, 1
        or dword[rbp - 44], eax
        jne avc_h264bsd_deblocking_LBB1_18
        jmp avc_h264bsd_deblocking_LBB1_20
avc_h264bsd_deblocking_LBB1_24:
        mov r13, qword[rbp - 160]
        mov rdi, r13
        mov rsi, rbx
        xor edx, edx
        push 5
        pop rcx
        call avc_h264bsd_deblocking_EdgeBoundaryStrength
        mov dword[rbp - 64], eax
        mov dword[rbp - 316], eax
        mov rdi, r13
        mov rsi, rbx
        push 2
        pop rdx
        push 7
        pop rcx
        call avc_h264bsd_deblocking_EdgeBoundaryStrength
        mov dword[rbp - 44], eax
        mov dword[rbp - 284], eax
        mov rdi, r13
        mov rsi, rbx
        push 8
        pop rdx
        push 13
        pop rcx
        call avc_h264bsd_deblocking_EdgeBoundaryStrength
        mov dword[rbp - 112], eax
        mov dword[rbp - 252], eax
        mov rdi, r13
        mov rsi, rbx
        push 10
        pop rdx
        push 15
        pop rcx
        call avc_h264bsd_deblocking_EdgeBoundaryStrength
        mov dword[rbp - 220], eax
        test r14b, r14b
        je avc_h264bsd_deblocking_LBB1_27
        mov ecx, dword[rbp - 44]
        or dword[rbp - 64], ecx
        jne avc_h264bsd_deblocking_LBB1_27
        mov r14b, 1
        or dword[rbp - 112], eax
        je avc_h264bsd_deblocking_LBB1_28
avc_h264bsd_deblocking_LBB1_27:
        xor r14d, r14d
avc_h264bsd_deblocking_LBB1_28:
        mov edi, r12d
        call h264bsdNumMbPart
        cmp eax, 1
        jne avc_h264bsd_deblocking_LBB1_33
        mov rdi, qword[rbp - 160]
        lea rsi, [rbp - 320]
        call GetBoundaryStrengthsA
        mov ecx, dword[rbp - 288]
        mov edx, dword[rbp - 280]
        mov esi, dword[rbp - 272]
        mov edi, dword[rbp - 264]
        mov r9d, dword[rbp - 256]
        mov r11d, dword[rbp - 248]
        mov r13d, dword[rbp - 240]
        mov r12d, dword[rbp - 232]
        mov r8d, dword[rbp - 224]
        mov r10d, dword[rbp - 216]
        mov eax, dword[rbp - 208]
        mov dword[rbp - 64], eax
        mov eax, dword[rbp - 200]
        mov dword[rbp - 44], eax
        mov eax, dword[rbp - 308]
        mov dword[rbp - 112], eax
        mov eax, dword[rbp - 300]
        mov dword[rbp - 96], eax
        mov eax, dword[rbp - 292]
        mov dword[rbp - 104], eax
        mov eax, dword[rbp - 276]
        mov dword[rbp - 48], eax
        mov eax, dword[rbp - 268]
        mov dword[rbp - 336], eax
        mov eax, dword[rbp - 260]
        mov dword[rbp - 176], eax
        mov eax, dword[rbp - 244]
        mov dword[rbp - 80], eax
        mov eax, dword[rbp - 236]
        mov dword[rbp - 68], eax
        mov eax, dword[rbp - 228]
        mov dword[rbp - 84], eax
        mov eax, dword[rbp - 212]
        mov dword[rbp - 328], eax
        mov eax, dword[rbp - 204]
        mov dword[rbp - 180], eax
        mov ebx, dword[rbp - 196]
        jmp avc_h264bsd_deblocking_LBB1_71
avc_h264bsd_deblocking_LBB1_33:
        mov dword[rbp - 344], r14d
        mov r14, qword[rbp - 160]
        mov eax, dword[r14]
        cmp eax, 3
        je avc_h264bsd_deblocking_LBB1_57
        cmp eax, 2
        jne avc_h264bsd_deblocking_LBB1_70
        movzx ecx, word[r14 + 32]
        push 2
        pop rdx
        mov eax, edx
        mov word[rbp - 48], cx
        test cx, cx
        jne avc_h264bsd_deblocking_LBB1_37
        xor eax, eax
        cmp word[r14 + 28], 0
        setne al
        add eax, eax
avc_h264bsd_deblocking_LBB1_37:
        mov dword[rbp - 288], eax
        mov r15, r14
        movzx r14d, word[r14 + 34]
        mov ecx, edx
        test r14w, r14w
        jne avc_h264bsd_deblocking_LBB1_39
        xor ecx, ecx
        cmp word[r15 + 30], 0
        setne cl
        add ecx, ecx
avc_h264bsd_deblocking_LBB1_39:
        mov dword[rbp - 280], ecx
        movzx edi, word[r15 + 40]
        mov esi, edx
        mov word[rbp - 176], di
        test di, di
        jne avc_h264bsd_deblocking_LBB1_41
        xor esi, esi
        cmp word[r15 + 36], 0
        setne sil
        add esi, esi
avc_h264bsd_deblocking_LBB1_41:
        mov dword[rbp - 272], esi
        movzx r8d, word[r15 + 42]
        mov edi, edx
        mov word[rbp - 80], r8w
        test r8w, r8w
        jne avc_h264bsd_deblocking_LBB1_43
        xor edi, edi
        cmp word[r15 + 38], 0
        setne dil
        add edi, edi
avc_h264bsd_deblocking_LBB1_43:
        mov dword[rbp - 264], edi
        movzx r9d, word[r15 + 48]
        mov r8d, edx
        mov word[rbp - 328], r9w
        test r9w, r9w
        jne avc_h264bsd_deblocking_LBB1_45
        xor r8d, r8d
        cmp word[r15 + 44], 0
        setne r8b
        add r8d, r8d
avc_h264bsd_deblocking_LBB1_45:
        mov dword[rbp - 224], r8d
        movzx r12d, word[r15 + 50]
        mov r9d, edx
        test r12w, r12w
        jne avc_h264bsd_deblocking_LBB1_47
        xor r9d, r9d
        cmp word[r15 + 46], 0
        setne r9b
        add r9d, r9d
avc_h264bsd_deblocking_LBB1_47:
        mov dword[rbp - 216], r9d
        movzx r11d, word[r15 + 56]
        mov r10d, edx
        mov word[rbp - 346], r11w
        test r11w, r11w
        jne avc_h264bsd_deblocking_LBB1_49
        xor r10d, r10d
        cmp word[r15 + 52], 0
        setne r10b
        add r10d, r10d
avc_h264bsd_deblocking_LBB1_49:
        mov dword[rbp - 340], r9d
        mov dword[rbp - 132], r8d
        mov dword[rbp - 136], edi
        mov dword[rbp - 140], esi
        mov dword[rbp - 144], ecx
        mov dword[rbp - 148], eax
        mov dword[rbp - 64], r10d
        mov dword[rbp - 208], r10d
        movzx r13d, word[r15 + 58]
        mov eax, edx
        test r13w, r13w
        jne avc_h264bsd_deblocking_LBB1_51
        xor eax, eax
        cmp word[r15 + 54], 0
        setne al
        add eax, eax
avc_h264bsd_deblocking_LBB1_51:
        mov dword[rbp - 44], eax
        mov dword[rbp - 200], eax
        mov rdi, r15
        push 8
        pop rsi
        mov ebx, edx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 128], eax
        mov dword[rbp - 256], eax
        mov rdi, r15
        push 9
        pop rsi
        push 3
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 124], eax
        mov dword[rbp - 248], eax
        mov rdi, r15
        push 12
        pop rsi
        push 6
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 116], eax
        mov dword[rbp - 240], eax
        mov rdi, r15
        push 13
        pop rsi
        push 7
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 120], eax
        mov dword[rbp - 232], eax
        cmp word[r15 + 30], 0
        mov ecx, ebx
        mov eax, ebx
        jne avc_h264bsd_deblocking_LBB1_53
        xor eax, eax
        cmp word[r15 + 28], 0
        setne al
        add eax, eax
        xor ecx, ecx
avc_h264bsd_deblocking_LBB1_53:
        mov dword[rbp - 112], eax
        mov dword[rbp - 308], eax
        cmp word[r15 + 36], 0
        sete al
        not al
        cmovne ecx, ebx
        mov dword[rbp - 96], ecx
        mov dword[rbp - 300], ecx
        cmp word[r15 + 38], 0
        setne cl
        or cl, al
        movzx eax, cl
        and eax, 1
        add eax, eax
        mov dword[rbp - 104], eax
        mov dword[rbp - 292], eax
        xor eax, eax
        or word[rbp - 48], r14w
        setne al
        add eax, eax
        mov dword[rbp - 48], eax
        mov dword[rbp - 276], eax
        xor eax, eax
        movzx ecx, word[rbp - 176]
        or r14w, cx
        setne al
        add eax, eax
        mov dword[rbp - 336], eax
        mov dword[rbp - 268], eax
        xor eax, eax
        or word[rbp - 80], cx
        setne al
        add eax, eax
        mov dword[rbp - 176], eax
        mov dword[rbp - 260], eax
        cmp word[r15 + 46], 0
        mov ecx, ebx
        mov eax, ebx
        mov edx, dword[rbp - 144]
        mov esi, dword[rbp - 140]
        mov edi, dword[rbp - 136]
        mov r8d, dword[rbp - 132]
        mov r10d, dword[rbp - 340]
        jne avc_h264bsd_deblocking_LBB1_55
        xor eax, eax
        cmp word[r15 + 44], 0
        setne al
        add eax, eax
        xor ecx, ecx
avc_h264bsd_deblocking_LBB1_55:
        mov dword[rbp - 80], eax
        mov dword[rbp - 244], eax
        cmp word[r15 + 52], 0
        sete al
        not al
        cmovne ecx, ebx
        mov dword[rbp - 68], ecx
        mov dword[rbp - 236], ecx
        cmp word[r15 + 54], 0
        setne cl
        or cl, al
        movzx eax, cl
        and eax, 1
        add eax, eax
        mov dword[rbp - 84], eax
        mov dword[rbp - 228], eax
        xor eax, eax
        or word[rbp - 328], r12w
        setne al
        add eax, eax
        mov dword[rbp - 328], eax
        mov dword[rbp - 212], eax
        xor eax, eax
        movzx ecx, word[rbp - 346]
        or r12w, cx
        setne al
        add eax, eax
        mov dword[rbp - 180], eax
        mov dword[rbp - 204], eax
        xor ebx, ebx
        or r13w, cx
        setne bl
        add ebx, ebx
        mov dword[rbp - 196], ebx
        mov r15d, dword[rbp - 152]
        mov r14d, dword[rbp - 344]
        mov ecx, dword[rbp - 148]
        mov r9d, dword[rbp - 128]
        jmp avc_h264bsd_deblocking_LBB1_56
avc_h264bsd_deblocking_LBB1_57:
        movzx r9d, word[r14 + 32]
        push 2
        pop rax
        mov ecx, eax
        test r9w, r9w
        jne avc_h264bsd_deblocking_LBB1_59
        xor ecx, ecx
        cmp word[r14 + 28], 0
        setne cl
        add ecx, ecx
avc_h264bsd_deblocking_LBB1_59:
        mov dword[rbp - 148], ecx
        mov dword[rbp - 288], ecx
        movzx ecx, word[r14 + 34]
        mov edx, eax
        test cx, cx
        jne avc_h264bsd_deblocking_LBB1_61
        xor edx, edx
        cmp word[r14 + 30], 0
        setne dl
        add edx, edx
avc_h264bsd_deblocking_LBB1_61:
        mov dword[rbp - 144], edx
        mov dword[rbp - 280], edx
        movzx r11d, word[r14 + 40]
        mov edx, eax
        test r11w, r11w
        jne avc_h264bsd_deblocking_LBB1_63
        xor edx, edx
        cmp word[r14 + 36], 0
        setne dl
        add edx, edx
avc_h264bsd_deblocking_LBB1_63:
        mov dword[rbp - 140], edx
        mov dword[rbp - 272], edx
        movzx esi, word[r14 + 42]
        mov ebx, eax
        mov edx, eax
        test si, si
        jne avc_h264bsd_deblocking_LBB1_65
        xor edx, edx
        cmp word[r14 + 38], 0
        setne dl
        add edx, edx
        xor ebx, ebx
avc_h264bsd_deblocking_LBB1_65:
        mov dword[rbp - 136], edx
        mov dword[rbp - 264], edx
        movzx edi, word[r14 + 44]
        xor edx, edx
        mov r8d, edi
        mov word[rbp - 96], r9w
        or r8w, r9w
        setne dl
        add edx, edx
        mov dword[rbp - 128], edx
        mov dword[rbp - 256], edx
        movzx r8d, word[r14 + 46]
        xor edx, edx
        mov r9d, r8d
        or r9w, cx
        setne dl
        add edx, edx
        mov dword[rbp - 124], edx
        mov dword[rbp - 248], edx
        movzx r9d, word[r14 + 52]
        xor edx, edx
        mov r10d, r9d
        mov word[rbp - 104], r11w
        or r10w, r11w
        setne dl
        add edx, edx
        mov dword[rbp - 116], edx
        mov dword[rbp - 240], edx
        movzx r11d, word[r14 + 54]
        test r11w, r11w
        sete r12b
        cmovne ebx, eax
        mov dword[rbp - 120], ebx
        mov dword[rbp - 232], ebx
        movzx r10d, word[r14 + 48]
        xor edx, edx
        mov ebx, r10d
        or bx, di
        setne dl
        add edx, edx
        mov dword[rbp - 132], edx
        mov dword[rbp - 224], edx
        movzx ebx, word[r14 + 50]
        xor edx, edx
        mov r15, r14
        mov r14d, ebx
        or r14w, r8w
        setne dl
        add edx, edx
        mov dword[rbp - 340], edx
        mov dword[rbp - 216], edx
        mov edx, eax
        movzx eax, word[r15 + 56]
        xor r13d, r13d
        mov r14, r15
        mov r15d, eax
        or r15w, r9w
        not r12b
        setne r13b
        add r13d, r13d
        mov dword[rbp - 64], r13d
        mov dword[rbp - 208], r13d
        movzx r15d, word[r14 + 58]
        test r15w, r15w
        setne r13b
        or r13b, r12b
        movzx r12d, r13b
        and r12d, 1
        add r12d, r12d
        mov dword[rbp - 44], r12d
        mov dword[rbp - 200], r12d
        cmp word[r14 + 30], 0
        mov r12d, edx
        jne avc_h264bsd_deblocking_LBB1_67
        xor r12d, r12d
        cmp word[r14 + 28], 0
        setne r12b
        add r12d, r12d
avc_h264bsd_deblocking_LBB1_67:
        mov dword[rbp - 112], r12d
        mov dword[rbp - 308], r12d
        cmp word[r14 + 38], 0
        jne avc_h264bsd_deblocking_LBB1_69
        xor edx, edx
        cmp word[r14 + 36], 0
        setne dl
        add edx, edx
avc_h264bsd_deblocking_LBB1_69:
        xor r12d, r12d
        or cx, word[rbp - 96]
        setne r12b
        add r12d, r12d
        xor ecx, ecx
        or si, word[rbp - 104]
        setne cl
        add ecx, ecx
        xor esi, esi
        or r8w, di
        setne sil
        add esi, esi
        xor edi, edi
        or r11w, r9w
        setne dil
        add edi, edi
        xor r8d, r8d
        or bx, r10w
        setne r8b
        add r8d, r8d
        xor ebx, ebx
        or r15w, ax
        mov dword[rbp - 104], edx
        mov dword[rbp - 292], edx
        mov dword[rbp - 48], r12d
        mov dword[rbp - 276], r12d
        mov dword[rbp - 176], ecx
        mov dword[rbp - 260], ecx
        mov dword[rbp - 80], esi
        mov dword[rbp - 244], esi
        mov dword[rbp - 84], edi
        mov dword[rbp - 228], edi
        mov dword[rbp - 328], r8d
        mov dword[rbp - 212], r8d
        setne bl
        add ebx, ebx
        mov dword[rbp - 196], ebx
        mov rdi, r14
        push 4
        pop rsi
        push 1
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 96], eax
        mov dword[rbp - 300], eax
        mov rdi, r14
        push 6
        pop rsi
        push 3
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 336], eax
        mov dword[rbp - 268], eax
        mov rdi, r14
        push 12
        pop rsi
        push 9
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 68], eax
        mov dword[rbp - 236], eax
        mov rdi, r14
        push 14
        pop rsi
        push 11
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 180], eax
        mov dword[rbp - 204], eax
        mov r15d, dword[rbp - 152]
        mov r14d, dword[rbp - 344]
        mov ecx, dword[rbp - 148]
        mov edx, dword[rbp - 144]
        mov esi, dword[rbp - 140]
        mov edi, dword[rbp - 136]
        mov r8d, dword[rbp - 132]
        mov r9d, dword[rbp - 128]
        mov r10d, dword[rbp - 340]
avc_h264bsd_deblocking_LBB1_56:
        mov r11d, dword[rbp - 124]
        mov r12d, dword[rbp - 120]
        mov r13d, dword[rbp - 116]
        jmp avc_h264bsd_deblocking_LBB1_71
avc_h264bsd_deblocking_LBB1_70:
        mov rdi, r14
        push 2
        pop rsi
        xor edx, edx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 148], eax
        mov dword[rbp - 288], eax
        mov rdi, r14
        mov r12, r14
        push 3
        pop r14
        mov esi, r14d
        push 1
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 144], eax
        mov dword[rbp - 280], eax
        mov rdi, r12
        push 6
        pop rsi
        push 4
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 140], eax
        mov dword[rbp - 272], eax
        mov rdi, r12
        push 7
        pop r15
        mov esi, r15d
        push 5
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 136], eax
        mov dword[rbp - 264], eax
        mov rdi, r12
        push 8
        pop rsi
        push 2
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 128], eax
        mov dword[rbp - 256], eax
        mov rdi, r12
        push 9
        pop rsi
        mov edx, r14d
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 124], eax
        mov dword[rbp - 248], eax
        mov rdi, r12
        push 12
        pop rbx
        mov esi, ebx
        push 6
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 116], eax
        mov dword[rbp - 240], eax
        mov rdi, r12
        push 13
        pop r14
        mov esi, r14d
        mov edx, r15d
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 120], eax
        mov dword[rbp - 232], eax
        mov rdi, r12
        push 10
        pop rsi
        push 8
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 132], eax
        mov dword[rbp - 224], eax
        mov rdi, r12
        push 11
        pop rsi
        push 9
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov r13d, eax
        mov dword[rbp - 216], eax
        mov rdi, r12
        push 14
        pop rsi
        mov edx, ebx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 64], eax
        mov dword[rbp - 208], eax
        mov rdi, r12
        push 15
        pop rsi
        mov edx, r14d
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 44], eax
        mov dword[rbp - 200], eax
        mov rdi, r12
        push 1
        pop r14
        mov esi, r14d
        xor edx, edx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 112], eax
        mov dword[rbp - 308], eax
        mov rdi, r12
        push 4
        pop rbx
        mov esi, ebx
        mov edx, r14d
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 96], eax
        mov dword[rbp - 300], eax
        mov rdi, r12
        push 5
        pop rsi
        mov edx, ebx
        mov r15d, dword[rbp - 152]
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 104], eax
        mov dword[rbp - 292], eax
        mov rdi, r12
        push 3
        pop r14
        mov esi, r14d
        push 2
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 48], eax
        mov dword[rbp - 276], eax
        mov rdi, r12
        push 6
        pop rbx
        mov esi, ebx
        mov edx, r14d
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 336], eax
        mov dword[rbp - 268], eax
        mov rdi, r12
        push 7
        pop rsi
        mov edx, ebx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 176], eax
        mov dword[rbp - 260], eax
        mov rdi, r12
        push 9
        pop r14
        mov esi, r14d
        push 8
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 80], eax
        mov dword[rbp - 244], eax
        mov rdi, r12
        push 12
        pop rbx
        mov esi, ebx
        mov edx, r14d
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 68], eax
        mov dword[rbp - 236], eax
        mov rdi, r12
        push 13
        pop rsi
        mov edx, ebx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 84], eax
        mov dword[rbp - 228], eax
        mov rdi, r12
        push 11
        pop r14
        mov esi, r14d
        push 10
        pop rdx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 328], eax
        mov dword[rbp - 212], eax
        mov rdi, r12
        push 14
        pop rbx
        mov esi, ebx
        mov edx, r14d
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov dword[rbp - 180], eax
        mov dword[rbp - 204], eax
        mov rdi, r12
        push 15
        pop rsi
        mov edx, ebx
        call avc_h264bsd_deblocking_InnerBoundaryStrength
        mov r11d, dword[rbp - 124]
        mov r10d, r13d
        mov r13d, dword[rbp - 116]
        mov r12d, dword[rbp - 120]
        mov r9d, dword[rbp - 128]
        mov r8d, dword[rbp - 132]
        mov edi, dword[rbp - 136]
        mov esi, dword[rbp - 140]
        mov edx, dword[rbp - 144]
        mov ecx, dword[rbp - 148]
        mov ebx, eax
        mov dword[rbp - 196], eax
        mov r14d, dword[rbp - 344]
avc_h264bsd_deblocking_LBB1_71:
        test ecx, ecx
        sete al
        and r14b, al
        cmp r14b, 1
        jne avc_h264bsd_deblocking_LBB1_95
        test edx, edx
        jne avc_h264bsd_deblocking_LBB1_95
        test esi, esi
        jne avc_h264bsd_deblocking_LBB1_95
        test edi, edi
        jne avc_h264bsd_deblocking_LBB1_95
        test r9d, r9d
        jne avc_h264bsd_deblocking_LBB1_95
        test r11d, r11d
        jne avc_h264bsd_deblocking_LBB1_95
        test r13d, r13d
        jne avc_h264bsd_deblocking_LBB1_95
        test r12d, r12d
        jne avc_h264bsd_deblocking_LBB1_95
        test r8d, r8d
        jne avc_h264bsd_deblocking_LBB1_95
        test r10d, r10d
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 64], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 44], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 112], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 96], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 104], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 48], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 336], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 176], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 80], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 68], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 84], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 328], 0
        jne avc_h264bsd_deblocking_LBB1_95
        cmp dword[rbp - 180], 0
        jne avc_h264bsd_deblocking_LBB1_95
        test ebx, ebx
        jne avc_h264bsd_deblocking_LBB1_95
avc_h264bsd_deblocking_LBB1_192:
        mov rdx, qword[rbp - 424]
        inc edx
        xor eax, eax
        cmp edx, dword[rbp - 440]
        mov ecx, 0
        cmove edx, ecx
        mov qword[rbp - 424], rdx
        sete al
        mov ecx, dword[rbp - 412]
        add ecx, eax
        mov rsi, qword[rbp - 160]
        add rsi, 256
        mov rax, qword[rbp - 432]
        mov eax, dword[rax + 12]
        jmp avc_h264bsd_deblocking_LBB1_1
avc_h264bsd_deblocking_LBB1_95:
        mov r14, qword[rbp - 160]
        mov edx, dword[r14 + 20]
        mov eax, dword[r14 + 12]
        lea edi, [rax + rdx]
        test edi, edi
        mov esi, 0
        cmovle edi, esi
        mov ecx, dword[r14 + 16]
        push 51
        pop r9
        cmp edi, r9d
        cmovge edi, r9d
        lea r8d, [rcx + rdx]
        test r8d, r8d
        cmovle r8d, esi
        cmp r8d, r9d
        cmovge r8d, r9d
        lea rsi, [rdi + 2*rdi]
        lea r9, [avc_h264bsd_deblocking_tc0]
        add rsi, r9
        lea r9, [avc_h264bsd_deblocking_alphas]
        movzx edi, byte[rdi + r9]
        mov dword[rbp - 360], edi
        lea r9, [avc_h264bsd_deblocking_betas]
        movzx r8d, byte[r8 + r9]
        mov dword[rbp - 356], r8d
        mov qword[rbp - 368], rsi
        test r15b, 2
        je avc_h264bsd_deblocking_LBB1_100
        mov r9, qword[r14 + 232]
        mov r9d, dword[r9 + 20]
        cmp r9d, edx
        jne avc_h264bsd_deblocking_LBB1_97
        mov dword[rbp - 392], edi
        mov dword[rbp - 388], r8d
        mov r9, rsi
        jmp avc_h264bsd_deblocking_LBB1_99
avc_h264bsd_deblocking_LBB1_97:
        add r9d, edx
        inc r9d
        shr r9d, 1
        lea r10d, [r9 + rax]
        test r10d, r10d
        mov r11d, 0
        cmovle r10d, r11d
        push 51
        pop rbx
        cmp r10d, ebx
        cmovge r10d, ebx
        add r9d, ecx
        test r9d, r9d
        cmovle r9d, r11d
        cmp r9d, ebx
        cmovge r9d, ebx
        lea r11, [avc_h264bsd_deblocking_alphas]
        movzx r11d, byte[r10 + r11]
        mov dword[rbp - 392], r11d
        lea r11, [avc_h264bsd_deblocking_betas]
        movzx r9d, byte[r9 + r11]
        mov dword[rbp - 388], r9d
        lea r9, [r10 + 2*r10]
        lea r10, [avc_h264bsd_deblocking_tc0]
        add r9, r10
avc_h264bsd_deblocking_LBB1_99:
        mov qword[rbp - 400], r9
avc_h264bsd_deblocking_LBB1_100:
        test r15b, 4
        je avc_h264bsd_deblocking_LBB1_105
        mov r9, qword[r14 + 224]
        mov r9d, dword[r9 + 20]
        cmp r9d, edx
        jne avc_h264bsd_deblocking_LBB1_102
        mov dword[rbp - 376], edi
        mov dword[rbp - 372], r8d
        jmp avc_h264bsd_deblocking_LBB1_104
avc_h264bsd_deblocking_LBB1_102:
        add edx, r9d
        inc edx
        shr edx, 1
        add eax, edx
        test eax, eax
        mov esi, 0
        cmovle eax, esi
        push 51
        pop rdi
        cmp eax, edi
        cmovge eax, edi
        add edx, ecx
        test edx, edx
        cmovle edx, esi
        cmp edx, edi
        cmovge edx, edi
        lea rcx, [avc_h264bsd_deblocking_alphas]
        movzx ecx, byte[rax + rcx]
        mov dword[rbp - 376], ecx
        lea rcx, [avc_h264bsd_deblocking_betas]
        movzx ecx, byte[rdx + rcx]
        mov dword[rbp - 372], ecx
        lea rsi, [rax + 2*rax]
        lea rax, [avc_h264bsd_deblocking_tc0]
        add rsi, rax
avc_h264bsd_deblocking_LBB1_104:
        mov qword[rbp - 384], rsi
avc_h264bsd_deblocking_LBB1_105:
        mov rax, qword[rbp - 432]
        mov rdx, qword[rax]
        mov eax, dword[rbp - 412]
        imul eax, dword[rbp - 440]
        mov qword[rbp - 328], rax
        shl eax, 8
        mov rcx, qword[rbp - 424]
        shl ecx, 4
        add rcx, rax
        lea rbx, [rcx + rdx]
        mov rax, qword[rbp - 488]
        add rax, rdx
        add rax, rcx
        mov qword[rbp - 336], rax
        mov rax, qword[rbp - 480]
        add rax, rdx
        add rax, rcx
        mov qword[rbp - 176], rax
        mov rax, qword[rbp - 456]
        add rax, rdx
        add rax, rcx
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 496]
        lea rsi, [rdx + rax]
        add rsi, rcx
        mov rax, qword[rbp - 464]
        add rax, rdx
        add rax, rcx
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 504]
        lea r14, [rdx + rax]
        add r14, rcx
        add rdx, qword[rbp - 512]
        add rdx, rcx
        mov qword[rbp - 64], rdx
        push 4
        pop r15
        lea r13, [rbp - 320]
        lea r12, [rbp - 400]
avc_h264bsd_deblocking_LBB1_106:
        sub r15d, 1
        jb avc_h264bsd_deblocking_LBB1_158
        mov qword[rbp - 112], rsi
        mov esi, dword[r13 + 4]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_109
        mov rdi, rbx
        lea rdx, [rbp - 384]
        mov rcx, qword[rbp - 168]
        call avc_h264bsd_deblocking_FilterVerLumaEdge
avc_h264bsd_deblocking_LBB1_109:
        mov esi, dword[r13 + 12]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_111
        lea rdi, [rbx + 4]
        lea rdx, [rbp - 368]
        mov rcx, qword[rbp - 168]
        call avc_h264bsd_deblocking_FilterVerLumaEdge
avc_h264bsd_deblocking_LBB1_111:
        mov esi, dword[r13 + 20]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_113
        lea rdi, [rbx + 8]
        lea rdx, [rbp - 368]
        mov rcx, qword[rbp - 168]
        call avc_h264bsd_deblocking_FilterVerLumaEdge
avc_h264bsd_deblocking_LBB1_113:
        mov esi, dword[r13 + 28]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_115
        lea rdi, [rbx + 12]
        lea rdx, [rbp - 368]
        mov rcx, qword[rbp - 168]
        call avc_h264bsd_deblocking_FilterVerLumaEdge
avc_h264bsd_deblocking_LBB1_115:
        mov esi, dword[r13]
        mov eax, dword[r13 + 8]
        cmp esi, eax
        jne avc_h264bsd_deblocking_LBB1_149
        cmp esi, dword[r13 + 16]
        jne avc_h264bsd_deblocking_LBB1_149
        cmp esi, dword[r13 + 24]
        jne avc_h264bsd_deblocking_LBB1_149
        test rsi, rsi
        je avc_h264bsd_deblocking_LBB1_157
        mov edx, dword[r12 + 8]
        mov eax, dword[r12 + 12]
        mov dword[rbp - 44], eax
        cmp esi, 4
        mov dword[rbp - 48], edx
        jae avc_h264bsd_deblocking_LBB1_120
        mov rcx, qword[r12]
        movzx eax, byte[rcx + rsi - 1]
        mov ecx, eax
        neg ecx
        mov dword[rbp - 68], ecx
        mov qword[rbp - 80], rax
        inc eax
        mov dword[rbp - 84], eax
        xor r8d, r8d
avc_h264bsd_deblocking_LBB1_129:
        cmp r8d, 16
        je avc_h264bsd_deblocking_LBB1_157
        movzx r10d, byte[r14 + r8]
        movzx r9d, byte[rbx + r8]
        mov ecx, r10d
        sub ecx, r9d
        mov r11d, r9d
        sub r11d, r10d
        cmovae ecx, r11d
        movzx ecx, cl
        cmp ecx, edx
        jae avc_h264bsd_deblocking_LBB1_142
        mov rax, qword[rbp - 64]
        movzx r12d, byte[rax + r8]
        mov ecx, r10d
        sub ecx, r12d
        mov edx, r12d
        sub edx, r10d
        cmovb edx, ecx
        cmp edx, dword[rbp - 44]
        mov edx, dword[rbp - 48]
        jae avc_h264bsd_deblocking_LBB1_142
        mov rax, qword[rbp - 96]
        movzx edi, byte[rax + r8]
        mov ecx, r9d
        sub ecx, edi
        mov edx, edi
        sub edx, r9d
        cmovb edx, ecx
        cmp edx, dword[rbp - 44]
        mov edx, dword[rbp - 48]
        jae avc_h264bsd_deblocking_LBB1_142
        mov rax, qword[rbp - 112]
        movzx eax, byte[rax + r8]
        mov ecx, r10d
        sub ecx, eax
        mov edx, eax
        sub edx, r10d
        cmovb edx, ecx
        mov rcx, qword[rbp - 80]
        mov esi, ecx
        cmp edx, dword[rbp - 44]
        jae avc_h264bsd_deblocking_LBB1_137
        lea ecx, [r10 + r9]
        inc ecx
        shr ecx, 1
        movzx esi, cl
        sub esi, r12d
        sub esi, r12d
        add esi, eax
        sar esi, 1
        mov ecx, esi
        cmp esi, dword[rbp - 80]
        jl avc_h264bsd_deblocking_LBB1_136
        mov rax, qword[rbp - 80]
        mov ecx, eax
avc_h264bsd_deblocking_LBB1_136:
        mov eax, dword[rbp - 68]
        cmp esi, eax
        cmovl ecx, eax
        add cl, r12b
        mov rax, qword[rbp - 64]
        mov byte[rax + r8], cl
        mov esi, dword[rbp - 84]
avc_h264bsd_deblocking_LBB1_137:
        mov rax, qword[rbp - 104]
        movzx edx, byte[rax + r8]
        mov eax, r9d
        sub eax, edx
        mov ecx, edx
        sub ecx, r9d
        cmovb ecx, eax
        cmp ecx, dword[rbp - 44]
        jae avc_h264bsd_deblocking_LBB1_141
        lea eax, [r10 + r9]
        inc eax
        shr eax, 1
        movzx ecx, al
        sub ecx, edi
        sub ecx, edi
        add ecx, edx
        sar ecx, 1
        mov edx, ecx
        cmp ecx, dword[rbp - 80]
        jl avc_h264bsd_deblocking_LBB1_140
        mov rax, qword[rbp - 80]
        mov edx, eax
avc_h264bsd_deblocking_LBB1_140:
        mov eax, dword[rbp - 68]
        cmp ecx, eax
        cmovl edx, eax
        add dl, dil
        mov rax, qword[rbp - 96]
        mov byte[rax + r8], dl
        inc esi
avc_h264bsd_deblocking_LBB1_141:
        sub r12d, edi
        lea eax, [r12 + 4*r11]
        add eax, 4
        sar eax, 3
        mov ecx, esi
        neg ecx
        cmp eax, esi
        cmovl esi, eax
        cmp eax, ecx
        cmovl esi, ecx
        movsxd rax, esi
        lea rcx, [rax + r10]
        lea rdx, [h264bsdClip]
        mov cl, byte[rdx + rcx + 512]
        sub r9, rax
        mov al, byte[rdx + r9 + 512]
        mov byte[r14 + r8], cl
        mov byte[rbx + r8], al
        mov edx, dword[rbp - 48]
avc_h264bsd_deblocking_LBB1_142:
        inc r8
        jmp avc_h264bsd_deblocking_LBB1_129
avc_h264bsd_deblocking_LBB1_149:
        test rsi, rsi
        je avc_h264bsd_deblocking_LBB1_151
        mov rdi, rbx
        mov rdx, r12
        mov rcx, qword[rbp - 168]
        call avc_h264bsd_deblocking_FilterHorLumaEdge
        mov eax, dword[r13 + 8]
avc_h264bsd_deblocking_LBB1_151:
        test eax, eax
        je avc_h264bsd_deblocking_LBB1_153
        lea rdi, [rbx + 4]
        mov esi, eax
        mov rdx, r12
        mov rcx, qword[rbp - 168]
        call avc_h264bsd_deblocking_FilterHorLumaEdge
avc_h264bsd_deblocking_LBB1_153:
        mov esi, dword[r13 + 16]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_155
        lea rdi, [rbx + 8]
        mov rdx, r12
        mov rcx, qword[rbp - 168]
        call avc_h264bsd_deblocking_FilterHorLumaEdge
avc_h264bsd_deblocking_LBB1_155:
        mov esi, dword[r13 + 24]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_157
        lea rdi, [rbx + 12]
        mov rdx, r12
        mov rcx, qword[rbp - 168]
        call avc_h264bsd_deblocking_FilterHorLumaEdge
avc_h264bsd_deblocking_LBB1_157:
        mov rax, qword[rbp - 520]
        add rbx, rax
        add r13, 32
        add qword[rbp - 336], rax
        add qword[rbp - 176], rax
        add qword[rbp - 104], rax
        mov rsi, qword[rbp - 112]
        add rsi, rax
        add qword[rbp - 96], rax
        add r14, rax
        add qword[rbp - 64], rax
        lea r12, [rbp - 368]
        jmp avc_h264bsd_deblocking_LBB1_106
avc_h264bsd_deblocking_LBB1_120:
        mov r12d, edx
        shr r12d, 2
        add r12d, 2
        xor esi, esi
        mov dword[rbp - 80], r12d
avc_h264bsd_deblocking_LBB1_121:
        cmp esi, 16
        je avc_h264bsd_deblocking_LBB1_157
        movzx r10d, byte[r14 + rsi]
        movzx edi, byte[rbx + rsi]
        mov eax, r10d
        sub eax, edi
        mov ecx, edi
        sub ecx, r10d
        cmovb ecx, eax
        movzx r11d, cl
        cmp r11d, edx
        jae avc_h264bsd_deblocking_LBB1_148
        mov rax, qword[rbp - 64]
        movzx r9d, byte[rax + rsi]
        mov eax, r10d
        sub eax, r9d
        mov ecx, r9d
        sub ecx, r10d
        cmovb ecx, eax
        cmp ecx, dword[rbp - 44]
        jae avc_h264bsd_deblocking_LBB1_148
        mov rax, qword[rbp - 96]
        movzx r8d, byte[rax + rsi]
        mov eax, edi
        sub eax, r8d
        mov ecx, r8d
        sub ecx, edi
        cmovb ecx, eax
        cmp ecx, dword[rbp - 44]
        jae avc_h264bsd_deblocking_LBB1_148
        cmp r11d, r12d
        jae avc_h264bsd_deblocking_LBB1_146
        mov rax, qword[rbp - 112]
        movzx r12d, byte[rax + rsi]
        mov rax, qword[rbp - 104]
        movzx r11d, byte[rax + rsi]
        mov eax, r10d
        sub eax, r12d
        mov ecx, r12d
        sub ecx, r10d
        cmovb ecx, eax
        cmp ecx, dword[rbp - 44]
        jae avc_h264bsd_deblocking_LBB1_143
        lea eax, [rdi + r9]
        add eax, r10d
        lea ecx, [r8 + 2*rax]
        add ecx, r12d
        add ecx, 4
        shr ecx, 3
        mov byte[r14 + rsi], cl
        lea ecx, [r12 + rax]
        add ecx, 2
        shr ecx, 2
        mov rdx, qword[rbp - 64]
        mov byte[rdx + rsi], cl
        mov edx, dword[rbp - 48]
        mov rcx, qword[rbp - 336]
        movzx ecx, byte[rcx + rsi]
        lea r12d, [r12 + 2*r12]
        add r12d, eax
        lea eax, [r12 + 2*rcx]
        add eax, 4
        shr eax, 3
        mov rcx, qword[rbp - 112]
        mov byte[rcx + rsi], al
        jmp avc_h264bsd_deblocking_LBB1_144
avc_h264bsd_deblocking_LBB1_146:
        lea eax, [r10 + 2*r9]
        add eax, r8d
        add eax, 2
        shr eax, 2
        mov byte[r14 + rsi], al
        jmp avc_h264bsd_deblocking_LBB1_147
avc_h264bsd_deblocking_LBB1_143:
        lea eax, [r10 + 2*r9]
        add eax, r8d
        add eax, 2
        shr eax, 2
        mov byte[r14 + rsi], al
avc_h264bsd_deblocking_LBB1_144:
        mov eax, edi
        sub eax, r11d
        mov ecx, r11d
        sub ecx, edi
        cmovb ecx, eax
        cmp ecx, dword[rbp - 44]
        mov r12d, dword[rbp - 80]
        jae avc_h264bsd_deblocking_LBB1_147
        add r8d, r10d
        add r8d, edi
        lea eax, [r9 + 2*r8]
        add eax, r11d
        add eax, 4
        shr eax, 3
        mov byte[rbx + rsi], al
        lea eax, [r11 + r8]
        add eax, 2
        shr eax, 2
        mov rcx, qword[rbp - 96]
        mov byte[rcx + rsi], al
        mov rax, qword[rbp - 176]
        movzx eax, byte[rax + rsi]
        lea ecx, [r11 + 2*r11]
        add ecx, r8d
        lea eax, [rcx + 2*rax]
        add eax, 4
        shr eax, 3
        mov rcx, qword[rbp - 104]
        mov byte[rcx + rsi], al
        jmp avc_h264bsd_deblocking_LBB1_148
avc_h264bsd_deblocking_LBB1_147:
        add edi, r9d
        lea eax, [rdi + 2*r8]
        add eax, 2
        shr eax, 2
        mov byte[rbx + rsi], al
avc_h264bsd_deblocking_LBB1_148:
        inc rsi
        jmp avc_h264bsd_deblocking_LBB1_121
avc_h264bsd_deblocking_LBB1_158:
        mov r14, qword[rbp - 160]
        mov edx, dword[r14 + 24]
        mov edi, dword[r14 + 20]
        lea eax, [rdi + rdx]
        test eax, eax
        mov r8d, 0
        cmovle eax, r8d
        push 51
        pop r11
        cmp eax, r11d
        cmovge eax, r11d
        lea rcx, [h264bsdQpC]
        mov esi, dword[rcx + 4*rax]
        mov eax, dword[r14 + 12]
        lea r9d, [rax + rsi]
        test r9d, r9d
        cmovle r9d, r8d
        mov ecx, dword[r14 + 16]
        cmp r9d, r11d
        cmovge r9d, r11d
        lea r10d, [rcx + rsi]
        test r10d, r10d
        cmovle r10d, r8d
        cmp r10d, r11d
        cmovge r10d, r11d
        lea r8, [r9 + 2*r9]
        lea r11, [avc_h264bsd_deblocking_tc0]
        add r8, r11
        lea r11, [avc_h264bsd_deblocking_alphas]
        movzx r9d, byte[r9 + r11]
        mov dword[rbp - 360], r9d
        lea r11, [avc_h264bsd_deblocking_betas]
        movzx r10d, byte[r10 + r11]
        mov dword[rbp - 356], r10d
        mov qword[rbp - 368], r8
        mov r15d, dword[rbp - 152]
        test r15b, 2
        je avc_h264bsd_deblocking_LBB1_163
        mov r11, qword[r14 + 232]
        mov r11d, dword[r11 + 20]
        cmp r11d, edi
        jne avc_h264bsd_deblocking_LBB1_160
        mov dword[rbp - 392], r9d
        mov dword[rbp - 388], r10d
        mov r11, r8
        jmp avc_h264bsd_deblocking_LBB1_162
avc_h264bsd_deblocking_LBB1_160:
        add r11d, edx
        test r11d, r11d
        mov r14d, 0
        cmovle r11d, r14d
        push 51
        pop r15
        cmp r11d, r15d
        cmovge r11d, r15d
        lea rbx, [h264bsdQpC]
        mov r11d, dword[rbx + 4*r11]
        add r11d, esi
        inc r11d
        shr r11d, 1
        lea ebx, [r11 + rax]
        test ebx, ebx
        cmovle ebx, r14d
        cmp ebx, r15d
        cmovge ebx, r15d
        add r11d, ecx
        test r11d, r11d
        cmovle r11d, r14d
        cmp r11d, r15d
        cmovge r11d, r15d
        mov r15d, dword[rbp - 152]
        lea r14, [avc_h264bsd_deblocking_alphas]
        movzx r14d, byte[rbx + r14]
        mov dword[rbp - 392], r14d
        lea r14, [avc_h264bsd_deblocking_betas]
        movzx r11d, byte[r11 + r14]
        mov r14, qword[rbp - 160]
        mov dword[rbp - 388], r11d
        lea r11, [rbx + 2*rbx]
        lea rbx, [avc_h264bsd_deblocking_tc0]
        add r11, rbx
avc_h264bsd_deblocking_LBB1_162:
        mov qword[rbp - 400], r11
avc_h264bsd_deblocking_LBB1_163:
        test r15b, 4
        je avc_h264bsd_deblocking_LBB1_168
        mov r11, qword[r14 + 224]
        mov r11d, dword[r11 + 20]
        cmp r11d, edi
        jne avc_h264bsd_deblocking_LBB1_165
        mov dword[rbp - 376], r9d
        mov dword[rbp - 372], r10d
        jmp avc_h264bsd_deblocking_LBB1_167
avc_h264bsd_deblocking_LBB1_165:
        add r11d, edx
        test r11d, r11d
        mov edi, 0
        cmovle r11d, edi
        push 51
        pop r8
        cmp r11d, r8d
        cmovge r11d, r8d
        lea rdx, [h264bsdQpC]
        mov edx, dword[rdx + 4*r11]
        add edx, esi
        inc edx
        shr edx, 1
        add eax, edx
        test eax, eax
        cmovle eax, edi
        cmp eax, r8d
        cmovge eax, r8d
        add edx, ecx
        test edx, edx
        cmovle edx, edi
        cmp edx, r8d
        cmovge edx, r8d
        lea rcx, [avc_h264bsd_deblocking_alphas]
        movzx ecx, byte[rax + rcx]
        mov dword[rbp - 376], ecx
        lea rcx, [avc_h264bsd_deblocking_betas]
        movzx ecx, byte[rdx + rcx]
        mov dword[rbp - 372], ecx
        lea r8, [rax + 2*rax]
        lea rax, [avc_h264bsd_deblocking_tc0]
        add r8, rax
avc_h264bsd_deblocking_LBB1_167:
        mov qword[rbp - 384], r8
avc_h264bsd_deblocking_LBB1_168:
        mov rax, qword[rbp - 432]
        mov rax, qword[rax]
        add rax, qword[rbp - 472]
        mov rdx, qword[rbp - 328]
        shl edx, 6
        mov rcx, qword[rbp - 424]
        lea ebx, [8*rcx]
        add rbx, rdx
        add rbx, rax
        xor r14d, r14d
        lea r12, [rbp - 400]
avc_h264bsd_deblocking_LBB1_169:
        cmp r14d, 128
        je avc_h264bsd_deblocking_LBB1_192
        mov qword[rbp - 64], r12
        mov rax, qword[rbp - 408]
        lea r13, [rbx + rax]
        mov esi, dword[rbp + r14 - 316]
        test esi, esi
        mov r12, r13
        je avc_h264bsd_deblocking_LBB1_172
        mov rdi, rbx
        lea r15, [rbp - 384]
        mov rdx, r15
        mov r13d, dword[rbp - 52]
        mov ecx, r13d
        call avc_h264bsd_deblocking_FilterVerChromaEdge
        mov esi, dword[rbp + r14 - 316]
        mov rdi, r12
        mov rdx, r15
        mov ecx, r13d
        mov r13, r12
        call avc_h264bsd_deblocking_FilterVerChromaEdge
avc_h264bsd_deblocking_LBB1_172:
        mov esi, dword[rbp + r14 - 284]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_174
        mov rax, qword[rbp - 168]
        lea rdi, [rbx + rax]
        lea r15, [rbp - 384]
        mov rdx, r15
        mov r13d, dword[rbp - 52]
        mov ecx, r13d
        call avc_h264bsd_deblocking_FilterVerChromaEdge
        mov rax, qword[rbp - 448]
        lea rdi, [rbx + rax]
        mov esi, dword[rbp + r14 - 284]
        mov rdx, r15
        mov ecx, r13d
        mov r13, r12
        call avc_h264bsd_deblocking_FilterVerChromaEdge
avc_h264bsd_deblocking_LBB1_174:
        mov esi, dword[rbp + r14 - 300]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_176
        lea rdi, [rbx + 4]
        lea r15, [rbp - 368]
        mov rdx, r15
        mov r13d, dword[rbp - 52]
        mov ecx, r13d
        call avc_h264bsd_deblocking_FilterVerChromaEdge
        mov rax, qword[rbp - 408]
        lea rdi, [rbx + rax]
        add rdi, 4
        mov esi, dword[rbp + r14 - 300]
        mov rdx, r15
        mov ecx, r13d
        mov r13, r12
        call avc_h264bsd_deblocking_FilterVerChromaEdge
avc_h264bsd_deblocking_LBB1_176:
        mov esi, dword[rbp + r14 - 268]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_178
        mov rax, qword[rbp - 168]
        lea rdi, [rbx + rax]
        add rdi, 4
        lea r15, [rbp - 368]
        mov rdx, r15
        mov r13d, dword[rbp - 52]
        mov ecx, r13d
        call avc_h264bsd_deblocking_FilterVerChromaEdge
        mov rax, qword[rbp - 448]
        lea rdi, [rbx + rax]
        add rdi, 4
        mov esi, dword[rbp + r14 - 268]
        mov rdx, r15
        mov ecx, r13d
        mov r13, r12
        call avc_h264bsd_deblocking_FilterVerChromaEdge
avc_h264bsd_deblocking_LBB1_178:
        mov esi, dword[rbp + r14 - 320]
        mov eax, dword[rbp + r14 - 312]
        cmp esi, eax
        jne avc_h264bsd_deblocking_LBB1_183
        cmp esi, dword[rbp + r14 - 304]
        jne avc_h264bsd_deblocking_LBB1_183
        cmp esi, dword[rbp + r14 - 296]
        jne avc_h264bsd_deblocking_LBB1_183
        test esi, esi
        mov r12, qword[rbp - 64]
        je avc_h264bsd_deblocking_LBB1_191
        mov rdi, rbx
        mov rdx, r12
        mov r15d, dword[rbp - 52]
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChroma
        mov esi, dword[rbp + r14 - 320]
        mov rdi, r13
        mov rdx, r12
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChroma
        jmp avc_h264bsd_deblocking_LBB1_191
avc_h264bsd_deblocking_LBB1_183:
        test esi, esi
        mov r12, qword[rbp - 64]
        je avc_h264bsd_deblocking_LBB1_185
        mov rdi, rbx
        mov rdx, r12
        mov r15d, dword[rbp - 52]
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChromaEdge
        mov esi, dword[rbp + r14 - 320]
        mov rdi, r13
        mov rdx, r12
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChromaEdge
        mov eax, dword[rbp + r14 - 312]
avc_h264bsd_deblocking_LBB1_185:
        test eax, eax
        je avc_h264bsd_deblocking_LBB1_187
        lea rdi, [rbx + 2]
        mov esi, eax
        mov rdx, r12
        mov r15d, dword[rbp - 52]
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChromaEdge
        mov rax, qword[rbp - 408]
        lea rdi, [rbx + rax]
        add rdi, 2
        mov esi, dword[rbp + r14 - 312]
        mov rdx, r12
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChromaEdge
avc_h264bsd_deblocking_LBB1_187:
        mov esi, dword[rbp + r14 - 304]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_189
        lea rdi, [rbx + 4]
        mov rdx, r12
        mov r15d, dword[rbp - 52]
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChromaEdge
        mov rax, qword[rbp - 408]
        lea rdi, [rbx + rax]
        add rdi, 4
        mov esi, dword[rbp + r14 - 304]
        mov rdx, r12
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChromaEdge
avc_h264bsd_deblocking_LBB1_189:
        mov esi, dword[rbp + r14 - 296]
        test esi, esi
        je avc_h264bsd_deblocking_LBB1_191
        lea rdi, [rbx + 6]
        mov rdx, r12
        mov r15d, dword[rbp - 52]
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChromaEdge
        mov rax, qword[rbp - 408]
        lea rdi, [rbx + rax]
        add rdi, 6
        mov esi, dword[rbp + r14 - 296]
        mov rdx, r12
        mov ecx, r15d
        call avc_h264bsd_deblocking_FilterHorChromaEdge
avc_h264bsd_deblocking_LBB1_191:
        add rbx, qword[rbp - 528]
        add r14, 64
        lea r12, [rbp - 368]
        jmp avc_h264bsd_deblocking_LBB1_169
avc_h264bsd_deblocking_LBB1_193:
        add rsp, 488
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
GetBoundaryStrengthsA:
        movzx r11d, word[rdi + 32]
        push 2
        pop r8
        mov eax, r8d
        test r11w, r11w
        jne avc_h264bsd_deblocking_LBB2_2
        xor eax, eax
        cmp word[rdi + 28], 0
        setne al
        add eax, eax
avc_h264bsd_deblocking_LBB2_2:
        mov dword[rsi + 32], eax
        movzx ecx, word[rdi + 34]
        mov eax, r8d
        test cx, cx
        jne avc_h264bsd_deblocking_LBB2_4
        xor eax, eax
        cmp word[rdi + 30], 0
        setne al
        add eax, eax
avc_h264bsd_deblocking_LBB2_4:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 6
        mov dword[rsi + 40], eax
        movzx r14d, word[rdi + 40]
        mov eax, r8d
        test r14w, r14w
        jne avc_h264bsd_deblocking_LBB2_6
        xor eax, eax
        cmp word[rdi + 36], 0
        setne al
        add eax, eax
avc_h264bsd_deblocking_LBB2_6:
        mov dword[rsi + 48], eax
        movzx edx, word[rdi + 42]
        mov r9d, r8d
        mov eax, r8d
        mov word[rbp - 46], dx
        test dx, dx
        jne avc_h264bsd_deblocking_LBB2_8
        xor eax, eax
        cmp word[rdi + 38], 0
        setne al
        add eax, eax
        xor r9d, r9d
avc_h264bsd_deblocking_LBB2_8:
        mov dword[rsi + 56], eax
        movzx r10d, word[rdi + 44]
        xor eax, eax
        mov edx, r10d
        or dx, r11w
        setne al
        add eax, eax
        mov dword[rsi + 64], eax
        mov word[rbp - 44], r11w
        movzx r11d, word[rdi + 46]
        xor eax, eax
        mov edx, r11d
        or dx, cx
        setne al
        add eax, eax
        mov dword[rsi + 72], eax
        movzx ebx, word[rdi + 52]
        xor eax, eax
        mov edx, ebx
        or dx, r14w
        setne al
        add eax, eax
        mov dword[rsi + 80], eax
        movzx r15d, word[rdi + 54]
        test r15w, r15w
        sete al
        not al
        cmovne r9d, r8d
        mov dword[rsi + 88], r9d
        mov word[rbp - 42], r14w
        movzx r14d, word[rdi + 48]
        xor edx, edx
        mov r9d, r14d
        or r9w, r10w
        setne dl
        add edx, edx
        mov dword[rsi + 96], edx
        movzx r12d, word[rdi + 50]
        xor edx, edx
        mov r9d, r12d
        or r9w, r11w
        setne dl
        add edx, edx
        mov dword[rsi + 104], edx
        movzx r13d, word[rdi + 56]
        xor edx, edx
        mov r9d, r13d
        or r9w, bx
        setne dl
        add edx, edx
        mov dword[rsi + 112], edx
        movzx r9d, word[rdi + 58]
        test r9w, r9w
        setne dl
        or dl, al
        movzx eax, dl
        and eax, 1
        add eax, eax
        mov dword[rsi + 120], eax
        cmp word[rdi + 30], 0
        mov eax, r8d
        mov edx, r8d
        jne avc_h264bsd_deblocking_LBB2_10
        xor edx, edx
        cmp word[rdi + 28], 0
        setne dl
        add edx, edx
        xor eax, eax
avc_h264bsd_deblocking_LBB2_10:
        mov dword[rsi + 12], edx
        cmp word[rdi + 36], 0
        cmove r8d, eax
        mov dword[rsi + 20], r8d
        sete al
        cmp word[rdi + 38], 0
        not al
        setne dl
        or dl, al
        movzx edx, dl
        and edx, 1
        add edx, edx
        xor edi, edi
        or word[rbp - 44], cx
        setne dil
        add edi, edi
        xor eax, eax
        movzx r8d, word[rbp - 42]
        or cx, r8w
        setne al
        add eax, eax
        xor ecx, ecx
        or word[rbp - 46], r8w
        setne cl
        add ecx, ecx
        xor r8d, r8d
        or r10w, r11w
        setne r8b
        add r8d, r8d
        xor r10d, r10d
        or r11w, bx
        setne r10b
        add r10d, r10d
        xor r11d, r11d
        or r15w, bx
        setne r11b
        add r11d, r11d
        xor ebx, ebx
        or r14w, r12w
        setne bl
        add ebx, ebx
        xor r14d, r14d
        or r12w, r13w
        setne r14b
        add r14d, r14d
        xor r15d, r15d
        or r9w, r13w
        mov dword[rsi + 28], edx
        mov dword[rsi + 44], edi
        mov dword[rsi + 52], eax
        mov dword[rsi + 60], ecx
        mov dword[rsi + 76], r8d
        mov dword[rsi + 84], r10d
        mov dword[rsi + 92], r11d
        mov dword[rsi + 108], ebx
        mov dword[rsi + 116], r14d
        setne r15b
        add r15d, r15d
        mov dword[rsi + 124], r15d
        add rsp, 6
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_deblocking_EdgeBoundaryStrength:
        push rbp
        mov rbp, rsp
        mov r8d, edx
        push 2
        pop rax
        cmp word[rdi + 2*r8 + 28], 0
        jne avc_h264bsd_deblocking_LBB3_5
        mov r9d, ecx
        cmp word[rsi + 2*r9 + 28], 0
        jne avc_h264bsd_deblocking_LBB3_5
        shr edx, 2
        mov rdx, qword[rdi + 8*rdx + 120]
        shr ecx, 2
        push 1
        pop rax
        cmp rdx, qword[rsi + 8*rcx + 120]
        jne avc_h264bsd_deblocking_LBB3_5
        movsx ecx, word[rdi + 4*r8 + 152]
        movsx edx, word[rsi + 4*r9 + 152]
        mov r10d, ecx
        sub r10d, edx
        sub edx, ecx
        cmovl edx, r10d
        cmp dx, 3
        ja avc_h264bsd_deblocking_LBB3_5
        movsx eax, word[rdi + 4*r8 + 154]
        movsx ecx, word[rsi + 4*r9 + 154]
        mov edx, eax
        sub edx, ecx
        sub ecx, eax
        cmovl ecx, edx
        xor eax, eax
        cmp cx, 4
        setae al
avc_h264bsd_deblocking_LBB3_5:
        pop rbp
        ret
avc_h264bsd_deblocking_InnerBoundaryStrength:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        mov r8d, edx
        movzx eax, word[rdi + 2*r8 + 28]
        or ax, word[rdi + 2*rcx + 28]
        je avc_h264bsd_deblocking_LBB4_2
        push 2
        pop rax
        jmp avc_h264bsd_deblocking_LBB4_5
avc_h264bsd_deblocking_LBB4_2:
        movsx r9d, word[rdi + 4*r8 + 152]
        movsx eax, word[rdi + 4*rcx + 152]
        mov r10d, eax
        sub r10d, r9d
        sub r9d, eax
        cmovl r9d, r10d
        push 1
        pop rax
        cmp r9w, 3
        ja avc_h264bsd_deblocking_LBB4_5
        movsx ecx, word[rdi + 4*rcx + 154]
        movsx r8d, word[rdi + 4*r8 + 154]
        mov r9d, ecx
        sub r9d, r8d
        sub r8d, ecx
        cmovl r8d, r9d
        cmp r8d, 3
        ja avc_h264bsd_deblocking_LBB4_5
        shr esi, 2
        mov rcx, qword[rdi + 8*rsi + 120]
        shr edx, 2
        xor eax, eax
        cmp rcx, qword[rdi + 8*rdx + 120]
        setne al
avc_h264bsd_deblocking_LBB4_5:
        pop rbp
        ret
avc_h264bsd_deblocking_FilterVerLumaEdge:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        mov eax, dword[rdx + 8]
        mov r8d, dword[rdx + 12]
        cmp esi, 4
        jae avc_h264bsd_deblocking_LBB5_1
        mov rdx, qword[rdx]
        mov esi, esi
        movzx edx, byte[rdx + rsi - 1]
        mov ecx, ecx
        mov esi, edx
        neg esi
        mov dword[rbp - 52], esi
        mov qword[rbp - 48], rdx
        inc edx
        mov dword[rbp - 56], edx
        push -4
        pop r10
avc_h264bsd_deblocking_LBB5_10:
        test r10d, r10d
        je avc_h264bsd_deblocking_LBB5_30
        movzx r14d, byte[rdi - 1]
        movzx ebx, byte[rdi]
        mov esi, r14d
        sub esi, ebx
        mov r15d, ebx
        sub r15d, r14d
        cmovae esi, r15d
        movzx esi, sil
        cmp esi, eax
        jae avc_h264bsd_deblocking_LBB5_23
        movzx r12d, byte[rdi - 2]
        mov esi, r14d
        sub esi, r12d
        mov r9d, r12d
        sub r9d, r14d
        cmovb r9d, esi
        cmp r9d, r8d
        jae avc_h264bsd_deblocking_LBB5_23
        movzx r13d, byte[rdi + 1]
        mov esi, ebx
        sub esi, r13d
        mov r9d, r13d
        sub r9d, ebx
        cmovb r9d, esi
        cmp r9d, r8d
        jae avc_h264bsd_deblocking_LBB5_23
        movzx edx, byte[rdi - 3]
        mov esi, r14d
        sub esi, edx
        mov r11d, edx
        sub r11d, r14d
        cmovb r11d, esi
        mov rsi, qword[rbp - 48]
        mov r9d, esi
        cmp r11d, r8d
        jae avc_h264bsd_deblocking_LBB5_18
        lea esi, [r14 + rbx]
        inc esi
        shr esi, 1
        movzx r9d, sil
        sub r9d, r12d
        sub r9d, r12d
        add r9d, edx
        sar r9d, 1
        mov esi, r9d
        cmp r9d, dword[rbp - 48]
        jl avc_h264bsd_deblocking_LBB5_17
        mov rdx, qword[rbp - 48]
        mov esi, edx
avc_h264bsd_deblocking_LBB5_17:
        mov edx, dword[rbp - 52]
        cmp r9d, edx
        cmovl esi, edx
        add sil, r12b
        mov byte[rdi - 2], sil
        mov r9d, dword[rbp - 56]
avc_h264bsd_deblocking_LBB5_18:
        movzx r11d, byte[rdi + 2]
        mov edx, ebx
        sub edx, r11d
        mov esi, r11d
        sub esi, ebx
        cmovb esi, edx
        cmp esi, r8d
        jae avc_h264bsd_deblocking_LBB5_22
        lea edx, [r14 + rbx]
        inc edx
        shr edx, 1
        movzx esi, dl
        sub esi, r13d
        sub esi, r13d
        add esi, r11d
        sar esi, 1
        mov r11d, esi
        cmp esi, dword[rbp - 48]
        jl avc_h264bsd_deblocking_LBB5_21
        mov rdx, qword[rbp - 48]
        mov r11d, edx
avc_h264bsd_deblocking_LBB5_21:
        mov edx, dword[rbp - 52]
        cmp esi, edx
        cmovl r11d, edx
        add r11b, r13b
        mov byte[rdi + 1], r11b
        inc r9d
avc_h264bsd_deblocking_LBB5_22:
        sub r12d, r13d
        lea edx, [r12 + 4*r15]
        add edx, 4
        sar edx, 3
        mov esi, r9d
        neg esi
        cmp edx, r9d
        cmovl r9d, edx
        cmp edx, esi
        cmovl r9d, esi
        movsxd rdx, r9d
        add r14, rdx
        lea r9, [h264bsdClip]
        mov sil, byte[r9 + r14 + 512]
        sub rbx, rdx
        mov dl, byte[r9 + rbx + 512]
        mov byte[rdi - 1], sil
        mov byte[rdi], dl
avc_h264bsd_deblocking_LBB5_23:
        add rdi, rcx
        inc r10d
        jmp avc_h264bsd_deblocking_LBB5_10
avc_h264bsd_deblocking_LBB5_1:
        mov ecx, ecx
        mov edx, eax
        shr edx, 2
        add edx, 2
        push -4
        pop rsi
avc_h264bsd_deblocking_LBB5_2:
        test esi, esi
        je avc_h264bsd_deblocking_LBB5_30
        movzx ebx, byte[rdi - 1]
        movzx r9d, byte[rdi]
        mov r10d, ebx
        sub r10d, r9d
        mov r11d, r9d
        sub r11d, ebx
        cmovb r11d, r10d
        movzx r14d, r11b
        cmp r14d, eax
        jae avc_h264bsd_deblocking_LBB5_29
        movzx r11d, byte[rdi - 2]
        mov r10d, ebx
        sub r10d, r11d
        mov r15d, r11d
        sub r15d, ebx
        cmovb r15d, r10d
        cmp r15d, r8d
        jae avc_h264bsd_deblocking_LBB5_29
        movzx r10d, byte[rdi + 1]
        mov r15d, r9d
        sub r15d, r10d
        mov r12d, r10d
        sub r12d, r9d
        cmovb r12d, r15d
        cmp r12d, r8d
        jae avc_h264bsd_deblocking_LBB5_29
        cmp r14d, edx
        jae avc_h264bsd_deblocking_LBB5_27
        movzx r14d, byte[rdi - 3]
        mov r15d, ebx
        sub r15d, r14d
        mov r12d, r14d
        sub r12d, ebx
        cmovb r12d, r15d
        cmp r12d, r8d
        jae avc_h264bsd_deblocking_LBB5_24
        lea r12d, [r9 + r11]
        add r12d, ebx
        lea r15d, [r10 + 2*r12]
        add r15d, r14d
        add r15d, 4
        shr r15d, 3
        lea r13d, [r14 + r12]
        add r13d, 2
        shr r13d, 2
        mov byte[rdi - 2], r13b
        movzx r13d, byte[rdi - 4]
        lea r14d, [r14 + 2*r14]
        add r14d, r12d
        lea r14d, [r14 + 2*r13]
        add r14d, 4
        shr r14d, 3
        mov byte[rdi - 3], r14b
        jmp avc_h264bsd_deblocking_LBB5_25
avc_h264bsd_deblocking_LBB5_27:
        lea ebx, [rbx + 2*r11]
        add ebx, r10d
        add ebx, 2
        shr ebx, 2
        mov byte[rdi - 1], bl
        jmp avc_h264bsd_deblocking_LBB5_28
avc_h264bsd_deblocking_LBB5_24:
        lea r14d, [rbx + 2*r11]
        lea r15d, [r10 + r14]
        add r15d, 2
        shr r15d, 2
avc_h264bsd_deblocking_LBB5_25:
        movzx r14d, byte[rdi + 2]
        mov byte[rdi - 1], r15b
        mov r15d, r9d
        sub r15d, r14d
        mov r12d, r14d
        sub r12d, r9d
        cmovb r12d, r15d
        cmp r12d, r8d
        jae avc_h264bsd_deblocking_LBB5_28
        add r10d, ebx
        add r10d, r9d
        lea r9d, [r11 + 2*r10]
        add r9d, r14d
        add r9d, 4
        shr r9d, 3
        mov byte[rdi], r9b
        lea r9d, [r14 + r10]
        add r9d, 2
        shr r9d, 2
        mov byte[rdi + 1], r9b
        movzx r9d, byte[rdi + 3]
        lea r11d, [r14 + 2*r14]
        add r11d, r10d
        lea r9d, [r11 + 2*r9]
        add r9d, 4
        shr r9d, 3
        mov byte[rdi + 2], r9b
        jmp avc_h264bsd_deblocking_LBB5_29
avc_h264bsd_deblocking_LBB5_28:
        add r9d, r11d
        lea r9d, [r9 + 2*r10]
        add r9d, 2
        shr r9d, 2
        mov byte[rdi], r9b
avc_h264bsd_deblocking_LBB5_29:
        add rdi, rcx
        inc esi
        jmp avc_h264bsd_deblocking_LBB5_2
avc_h264bsd_deblocking_LBB5_30:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_deblocking_FilterHorLumaEdge:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 48
        mov rax, qword[rdx]
        dec esi
        movzx r8d, byte[rax + rsi]
        movsxd rsi, ecx
        neg ecx
        lea eax, [rcx + rcx]
        movsxd r9, eax
        movsxd rcx, ecx
        imul eax, esi, -3
        cdqe
        mov qword[rbp - 88], rax
        mov eax, r8d
        neg eax
        mov dword[rbp - 44], eax
        lea eax, [r8 + 1]
        mov dword[rbp - 48], eax
        mov qword[rbp - 72], rsi
        lea eax, [rsi + rsi]
        mov rsi, r9
        cdqe
        mov qword[rbp - 80], rax
        push -4
        pop r14
        mov qword[rbp - 56], r8
        mov qword[rbp - 64], r9
avc_h264bsd_deblocking_LBB6_1:
        test r14d, r14d
        je avc_h264bsd_deblocking_LBB6_16
        movzx r13d, byte[rdi + rcx]
        movzx r11d, byte[rdi]
        mov eax, r13d
        sub eax, r11d
        mov r12d, r11d
        sub r12d, r13d
        cmovae eax, r12d
        movzx eax, al
        cmp eax, dword[rdx + 8]
        jae avc_h264bsd_deblocking_LBB6_15
        movzx r15d, byte[rdi + rsi]
        mov eax, r13d
        sub eax, r15d
        mov r9d, r15d
        sub r9d, r13d
        cmovb r9d, eax
        mov r10d, dword[rdx + 12]
        cmp r9d, r10d
        jae avc_h264bsd_deblocking_LBB6_15
        mov rax, qword[rbp - 72]
        movzx r9d, byte[rdi + rax]
        mov eax, r11d
        sub eax, r9d
        mov ebx, r9d
        sub ebx, r11d
        cmovb ebx, eax
        cmp ebx, r10d
        jae avc_h264bsd_deblocking_LBB6_15
        mov rax, qword[rbp - 88]
        movzx esi, byte[rdi + rax]
        mov ebx, r13d
        sub ebx, esi
        mov eax, esi
        sub eax, r13d
        cmovb eax, ebx
        mov ebx, r8d
        cmp eax, r10d
        jae avc_h264bsd_deblocking_LBB6_9
        lea eax, [r11 + r13]
        inc eax
        shr eax, 1
        movzx r10d, al
        sub r10d, r15d
        sub r10d, r15d
        add r10d, esi
        sar r10d, 1
        mov eax, r10d
        cmp r10d, r8d
        jl avc_h264bsd_deblocking_LBB6_8
        mov eax, r8d
avc_h264bsd_deblocking_LBB6_8:
        mov esi, dword[rbp - 44]
        cmp r10d, esi
        cmovl eax, esi
        add al, r15b
        mov rsi, qword[rbp - 64]
        mov byte[rdi + rsi], al
        mov r10d, dword[rdx + 12]
        mov ebx, dword[rbp - 48]
avc_h264bsd_deblocking_LBB6_9:
        mov rax, qword[rbp - 80]
        movzx r8d, byte[rdi + rax]
        mov esi, r11d
        sub esi, r8d
        mov eax, r8d
        sub eax, r11d
        cmovb eax, esi
        cmp eax, r10d
        jae avc_h264bsd_deblocking_LBB6_10
        lea eax, [r11 + r13]
        inc eax
        shr eax, 1
        movzx r10d, al
        sub r10d, r9d
        sub r10d, r9d
        add r10d, r8d
        sar r10d, 1
        mov eax, r10d
        mov r8, qword[rbp - 56]
        cmp r10d, r8d
        jl avc_h264bsd_deblocking_LBB6_13
        mov eax, r8d
avc_h264bsd_deblocking_LBB6_13:
        mov esi, dword[rbp - 44]
        cmp r10d, esi
        cmovl eax, esi
        add al, r9b
        mov rsi, qword[rbp - 72]
        mov byte[rdi + rsi], al
        inc ebx
        jmp avc_h264bsd_deblocking_LBB6_14
avc_h264bsd_deblocking_LBB6_10:
        mov r8, qword[rbp - 56]
avc_h264bsd_deblocking_LBB6_14:
        sub r15d, r9d
        lea eax, [r15 + 4*r12]
        add eax, 4
        sar eax, 3
        mov esi, ebx
        neg esi
        cmp eax, ebx
        cmovl ebx, eax
        cmp eax, esi
        cmovl ebx, esi
        movsxd rax, ebx
        lea rsi, [rax + r13]
        lea r9, [h264bsdClip]
        mov sil, byte[r9 + rsi + 512]
        sub r11, rax
        mov al, byte[r9 + r11 + 512]
        mov byte[rdi + rcx], sil
        mov byte[rdi], al
        mov rsi, qword[rbp - 64]
avc_h264bsd_deblocking_LBB6_15:
        inc rdi
        inc r14d
        jmp avc_h264bsd_deblocking_LBB6_1
avc_h264bsd_deblocking_LBB6_16:
        add rsp, 48
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_deblocking_FilterVerChromaEdge:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        movzx r8d, byte[rdi - 1]
        movzx eax, byte[rdi]
        mov r9d, r8d
        sub r9d, eax
        mov r10d, eax
        sub r10d, r8d
        cmovae r9d, r10d
        movzx r9d, r9b
        cmp r9d, dword[rdx + 8]
        jae avc_h264bsd_deblocking_LBB7_7
        movzx r9d, byte[rdi - 2]
        mov r11d, r8d
        sub r11d, r9d
        mov r14d, r9d
        sub r14d, r8d
        cmovb r14d, r11d
        mov ebx, dword[rdx + 12]
        cmp r14d, ebx
        jae avc_h264bsd_deblocking_LBB7_7
        movzx r11d, byte[rdi + 1]
        mov r14d, eax
        sub r14d, r11d
        mov r15d, r11d
        sub r15d, eax
        cmovb r15d, r14d
        cmp r15d, ebx
        jae avc_h264bsd_deblocking_LBB7_7
        cmp esi, 3
        ja avc_h264bsd_deblocking_LBB7_5
        mov rbx, qword[rdx]
        lea r14d, [rsi - 1]
        movzx ebx, byte[rbx + r14]
        lea r14d, [rbx + 1]
        lea r9d, [r9 + 4*r10]
        sub r9d, r11d
        add r9d, 4
        sar r9d, 3
        cmp r9d, r14d
        cmovl r14d, r9d
        not ebx
        cmp r9d, ebx
        cmovl r14d, ebx
        movsxd r9, r14d
        add r8, r9
        lea r10, [h264bsdClip]
        mov r8b, byte[r10 + r8 + 512]
        sub rax, r9
        mov al, byte[r10 + rax + 512]
        mov byte[rdi - 1], r8b
        jmp avc_h264bsd_deblocking_LBB7_6
avc_h264bsd_deblocking_LBB7_5:
        add r8d, r11d
        lea r8d, [r8 + 2*r9]
        add r8d, 2
        shr r8d, 2
        mov byte[rdi - 1], r8b
        lea eax, [rax + 2*r11]
        add eax, r9d
        add eax, 2
        shr eax, 2
avc_h264bsd_deblocking_LBB7_6:
        mov byte[rdi], al
avc_h264bsd_deblocking_LBB7_7:
        mov eax, ecx
        movzx r8d, byte[rdi + rax - 1]
        movzx ecx, byte[rdi + rax]
        mov r9d, r8d
        sub r9d, ecx
        mov r10d, ecx
        sub r10d, r8d
        cmovae r9d, r10d
        movzx r9d, r9b
        cmp r9d, dword[rdx + 8]
        jae avc_h264bsd_deblocking_LBB7_14
        movzx r9d, byte[rdi + rax - 2]
        mov r11d, r8d
        sub r11d, r9d
        mov r14d, r9d
        sub r14d, r8d
        cmovb r14d, r11d
        mov ebx, dword[rdx + 12]
        cmp r14d, ebx
        jae avc_h264bsd_deblocking_LBB7_14
        movzx r11d, byte[rdi + rax + 1]
        mov r14d, ecx
        sub r14d, r11d
        mov r15d, r11d
        sub r15d, ecx
        cmovb r15d, r14d
        cmp r15d, ebx
        jae avc_h264bsd_deblocking_LBB7_14
        cmp esi, 3
        ja avc_h264bsd_deblocking_LBB7_12
        mov rdx, qword[rdx]
        dec esi
        movzx edx, byte[rdx + rsi]
        lea esi, [rdx + 1]
        lea r9d, [r9 + 4*r10]
        sub r9d, r11d
        add r9d, 4
        sar r9d, 3
        cmp r9d, esi
        cmovl esi, r9d
        not edx
        cmp r9d, edx
        cmovl esi, edx
        movsxd rdx, esi
        add r8, rdx
        lea rsi, [h264bsdClip]
        mov r8b, byte[rsi + r8 + 512]
        sub rcx, rdx
        mov cl, byte[rsi + rcx + 512]
        mov byte[rdi + rax - 1], r8b
        jmp avc_h264bsd_deblocking_LBB7_13
avc_h264bsd_deblocking_LBB7_12:
        add r8d, r11d
        lea edx, [r8 + 2*r9]
        add edx, 2
        shr edx, 2
        mov byte[rdi + rax - 1], dl
        lea ecx, [rcx + 2*r11]
        add ecx, r9d
        add ecx, 2
        shr ecx, 2
avc_h264bsd_deblocking_LBB7_13:
        mov byte[rdi + rax], cl
avc_h264bsd_deblocking_LBB7_14:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_deblocking_FilterHorChroma:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        cmp esi, 4
        jae avc_h264bsd_deblocking_LBB8_1
        mov rax, qword[rdx]
        dec esi
        movzx eax, byte[rax + rsi]
        lea esi, [rax + 1]
        mov dword[rbp - 44], esi
        movsxd rsi, ecx
        mov qword[rbp - 56], rsi
        neg ecx
        movsxd rcx, ecx
        lea r9d, [rcx + rcx]
        movsxd r9, r9d
        not eax
        push -8
        pop r10
avc_h264bsd_deblocking_LBB8_9:
        test r10d, r10d
        je avc_h264bsd_deblocking_LBB8_15
        movzx r14d, byte[rdi + rcx]
        movzx ebx, byte[rdi]
        mov r11d, r14d
        sub r11d, ebx
        mov r15d, ebx
        sub r15d, r14d
        cmovae r11d, r15d
        movzx r11d, r11b
        cmp r11d, dword[rdx + 8]
        jae avc_h264bsd_deblocking_LBB8_14
        movzx r12d, byte[rdi + r9]
        mov r11d, r14d
        sub r11d, r12d
        mov r13d, r12d
        sub r13d, r14d
        cmovb r13d, r11d
        mov r11d, dword[rdx + 12]
        cmp r13d, r11d
        jae avc_h264bsd_deblocking_LBB8_14
        mov rsi, qword[rbp - 56]
        movzx esi, byte[rdi + rsi]
        mov r8d, ebx
        sub r8d, esi
        mov r13d, esi
        sub r13d, ebx
        cmovb r13d, r8d
        cmp r13d, r11d
        jae avc_h264bsd_deblocking_LBB8_14
        lea r8d, [r12 + 4*r15]
        sub r8d, esi
        add r8d, 4
        sar r8d, 3
        mov esi, dword[rbp - 44]
        cmp r8d, esi
        cmovl esi, r8d
        cmp r8d, eax
        cmovl esi, eax
        movsxd rsi, esi
        add r14, rsi
        lea r11, [h264bsdClip]
        mov r8b, byte[r11 + r14 + 512]
        sub rbx, rsi
        mov sil, byte[r11 + rbx + 512]
        mov byte[rdi + rcx], r8b
        mov byte[rdi], sil
avc_h264bsd_deblocking_LBB8_14:
        inc rdi
        inc r10d
        jmp avc_h264bsd_deblocking_LBB8_9
avc_h264bsd_deblocking_LBB8_1:
        movsxd rax, ecx
        neg ecx
        movsxd rcx, ecx
        lea esi, [rcx + rcx]
        movsxd rsi, esi
        push -8
        pop r8
avc_h264bsd_deblocking_LBB8_2:
        test r8d, r8d
        je avc_h264bsd_deblocking_LBB8_15
        movzx r10d, byte[rdi + rcx]
        movzx r9d, byte[rdi]
        mov r11d, r10d
        sub r11d, r9d
        mov ebx, r9d
        sub ebx, r10d
        cmovb ebx, r11d
        movzx r11d, bl
        cmp r11d, dword[rdx + 8]
        jae avc_h264bsd_deblocking_LBB8_7
        movzx r11d, byte[rdi + rsi]
        mov ebx, r10d
        sub ebx, r11d
        mov r15d, r11d
        sub r15d, r10d
        cmovb r15d, ebx
        mov r14d, dword[rdx + 12]
        cmp r15d, r14d
        jae avc_h264bsd_deblocking_LBB8_7
        movzx ebx, byte[rdi + rax]
        mov r15d, r9d
        sub r15d, ebx
        mov r12d, ebx
        sub r12d, r9d
        cmovb r12d, r15d
        cmp r12d, r14d
        jae avc_h264bsd_deblocking_LBB8_7
        add r10d, ebx
        lea r10d, [r10 + 2*r11]
        add r10d, 2
        shr r10d, 2
        mov byte[rdi + rcx], r10b
        lea r9d, [r9 + 2*rbx]
        add r9d, r11d
        add r9d, 2
        shr r9d, 2
        mov byte[rdi], r9b
avc_h264bsd_deblocking_LBB8_7:
        inc rdi
        inc r8d
        jmp avc_h264bsd_deblocking_LBB8_2
avc_h264bsd_deblocking_LBB8_15:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_deblocking_FilterHorChromaEdge:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        mov rax, qword[rdx]
        dec esi
        movzx eax, byte[rax + rsi]
        lea esi, [rax + 1]
        mov dword[rbp - 44], esi
        movsxd rsi, ecx
        mov qword[rbp - 56], rsi
        neg ecx
        movsxd rcx, ecx
        lea r9d, [rcx + rcx]
        movsxd r9, r9d
        not eax
        push -2
        pop r10
avc_h264bsd_deblocking_LBB9_1:
        test r10d, r10d
        je avc_h264bsd_deblocking_LBB9_7
        movzx r14d, byte[rdi + rcx]
        movzx ebx, byte[rdi]
        mov r11d, r14d
        sub r11d, ebx
        mov r15d, ebx
        sub r15d, r14d
        cmovae r11d, r15d
        movzx r11d, r11b
        cmp r11d, dword[rdx + 8]
        jae avc_h264bsd_deblocking_LBB9_6
        movzx r12d, byte[rdi + r9]
        mov r11d, r14d
        sub r11d, r12d
        mov r13d, r12d
        sub r13d, r14d
        cmovb r13d, r11d
        mov r11d, dword[rdx + 12]
        cmp r13d, r11d
        jae avc_h264bsd_deblocking_LBB9_6
        mov rsi, qword[rbp - 56]
        movzx esi, byte[rdi + rsi]
        mov r8d, ebx
        sub r8d, esi
        mov r13d, esi
        sub r13d, ebx
        cmovb r13d, r8d
        cmp r13d, r11d
        jae avc_h264bsd_deblocking_LBB9_6
        lea r8d, [r12 + 4*r15]
        sub r8d, esi
        add r8d, 4
        sar r8d, 3
        mov esi, dword[rbp - 44]
        cmp r8d, esi
        cmovl esi, r8d
        cmp r8d, eax
        cmovl esi, eax
        movsxd rsi, esi
        add r14, rsi
        lea r11, [h264bsdClip]
        mov r8b, byte[r11 + r14 + 512]
        sub rbx, rsi
        mov sil, byte[r11 + rbx + 512]
        mov byte[rdi + rcx], r8b
        mov byte[rdi], sil
avc_h264bsd_deblocking_LBB9_6:
        inc rdi
        inc r10d
        jmp avc_h264bsd_deblocking_LBB9_1
avc_h264bsd_deblocking_LBB9_7:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
avc_h264bsd_deblocking_alphas:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,5,6,7,8,9,10,12,13,15,17,20,22,25,28,32,36,40,45,50,56,63,71,80,90,101,113,127,144,162,182,203,226,255,255
        align 16
avc_h264bsd_deblocking_betas:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,3,3,3,3,4,4,4,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13,14,14,15,15,16,16,17,17,18,18
        align 16
avc_h264bsd_deblocking_tc0:
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 3 dup 0
        db 0,0,1
        db 0,0,1
        db 0,0,1
        db 0,0,1
        db 0,1,1
        db 0,1,1
        db 3 dup 1
        db 3 dup 1
        db 3 dup 1
        db 3 dup 1
        db 1,1,2
        db 1,1,2
        db 1,1,2
        db 1,1,2
        db 1,2,3
        db 1,2,3
        db 2,2,3
        db 2,2,4
        db 2,3,4
        db 2,3,4
        db 3,3,5
        db 3,4,6
        db 3,4,6
        db 4,5,7
        db 4,5,8
        db 4,6,9
        db 5,7,10
        db 6,8,11
        db 6,8,13
        db 7,10,14
        db 8,11,16
        db 9,12,18
        db 10,13,20
        db 11,15,23
        db 13,17,25
; Generated native x86-64 assembly.
h264bsdInit:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        call h264bsdInitStorage
        mov edi, 2112
        call fplay_avc_alloc
        mov qword[rbx + 4616], rax
        test rax, rax
        je avc_h264bsd_decoder_LBB0_1
        xor eax, eax
        test r14d, r14d
        je avc_h264bsd_decoder_LBB0_4
        mov dword[rbx + 2392], 1
        jmp avc_h264bsd_decoder_LBB0_4
avc_h264bsd_decoder_LBB0_1:
        push 1
        pop rax
avc_h264bsd_decoder_LBB0_4:
        pop rbx
        pop r14
        pop rbp
        ret
h264bsdDecode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r15, r8
        mov r12d, ecx
        mov r13, rsi
        and dword[rbp - 52], 0
        mov rbx, rdi
        cmp dword[rdi + 4560], 0
        push 3
        pop r14
        je avc_h264bsd_decoder_LBB1_2
        cmp r13, qword[rbx + 4568]
        je avc_h264bsd_decoder_LBB1_4
avc_h264bsd_decoder_LBB1_2:
        lea rax, [rbp - 96]
        mov rdi, r13
        mov esi, edx
        mov rdx, rax
        mov rcx, r15
        call h264bsdExtractNalUnit
        test eax, eax
        jne avc_h264bsd_decoder_LBB1_12
        movaps xmm0, dqword[rbp - 96]
        movaps xmm1, dqword[rbp - 80]
        movups dqword[rbx + 4600], xmm1
        movups dqword[rbx + 4584], xmm0
        mov eax, dword[r15]
        mov dword[rbx + 4576], eax
        mov qword[rbx + 4568], r13
        jmp avc_h264bsd_decoder_LBB1_5
avc_h264bsd_decoder_LBB1_4:
        movups xmm0, dqword[rbx + 4584]
        movups xmm1, dqword[rbx + 4600]
        movaps dqword[rbp - 96], xmm0
        movaps dqword[rbp - 80], xmm1
        mov rax, qword[rbp - 96]
        mov qword[rbp - 88], rax
        and dword[rbp - 80], 0
        and dword[rbp - 72], 0
        mov eax, dword[rbx + 4576]
        mov dword[r15], eax
avc_h264bsd_decoder_LBB1_5:
        and dword[rbx + 4560], 0
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 48]
        call h264bsdDecodeNalUnit
        test eax, eax
        jne avc_h264bsd_decoder_LBB1_12
        mov eax, dword[rbp - 48]
        add eax, -13
        cmp eax, -12
        jae avc_h264bsd_decoder_LBB1_8
avc_h264bsd_decoder_LBB1_7:
        xor r14d, r14d
        jmp avc_h264bsd_decoder_LBB1_12
avc_h264bsd_decoder_LBB1_8:
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 48]
        lea rcx, [rbp - 52]
        mov rdx, rbx
        call h264bsdCheckAccessUnitBoundary
        test eax, eax
        je avc_h264bsd_decoder_LBB1_13
        cmp eax, 65520
        jne avc_h264bsd_decoder_LBB1_12
        push 4
avc_h264bsd_decoder_LBB1_11:
        pop r14
avc_h264bsd_decoder_LBB1_12:
        mov eax, r14d
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_decoder_LBB1_13:
        cmp dword[rbp - 52], 0
        je avc_h264bsd_decoder_LBB1_20
        cmp dword[rbx + 2352], 0
        je avc_h264bsd_decoder_LBB1_19
        cmp qword[rbx + 24], 0
        je avc_h264bsd_decoder_LBB1_19
        cmp dword[rbx + 4624], 0
        jne avc_h264bsd_decoder_LBB1_12
        cmp dword[rbx + 2356], 0
        je avc_h264bsd_decoder_LBB1_35
        lea rsi, [rbx + 2536]
        mov edx, dword[rbx + 2588]
        mov rdi, rbx
        jmp avc_h264bsd_decoder_LBB1_36
avc_h264bsd_decoder_LBB1_19:
        and dword[rbx + 2356], 0
        and dword[rbx + 2348], 0
avc_h264bsd_decoder_LBB1_20:
        mov eax, dword[rbp - 48]
        cmp eax, 1
        je avc_h264bsd_decoder_LBB1_27
        cmp eax, 5
        je avc_h264bsd_decoder_LBB1_27
        cmp eax, 8
        je avc_h264bsd_decoder_LBB1_31
        cmp eax, 7
        jne avc_h264bsd_decoder_LBB1_7
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 208]
        call h264bsdDecodeSeqParamSet
        test eax, eax
        je avc_h264bsd_decoder_LBB1_33
        mov rdi, qword[rbp - 168]
        call fplay_avc_free
        and qword[rbp - 168], 0
        mov rdi, qword[rbp - 120]
        jmp avc_h264bsd_decoder_LBB1_26
avc_h264bsd_decoder_LBB1_27:
        cmp dword[rbx + 2348], 0
        jne avc_h264bsd_decoder_LBB1_7
        mov dword[rbx + 2352], 1
        mov rdi, rbx
        call h264bsdIsStartOfPicture
        test eax, eax
        je avc_h264bsd_decoder_LBB1_41
        and dword[rbx + 2372], 0
        mov dword[rbx + 2376], r12d
        lea rdi, [rbp - 96]
        lea r12, [rbp - 208]
        mov rsi, r12
        call h264bsdCheckPpsId
        mov r13d, dword[rbx + 8]
        mov esi, dword[r12]
        xor edx, edx
        cmp dword[rbp - 48], 5
        sete dl
        mov rdi, rbx
        call h264bsdActivateParamSets
        test eax, eax
        je avc_h264bsd_decoder_LBB1_40
        mov rcx, 137438953728
        mov qword[rbx + 4], rcx
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        and dword[rbx + 4624], 0
        xor r14d, r14d
        cmp eax, 65535
        sete r14b
        or r14d, 4
        jmp avc_h264bsd_decoder_LBB1_12
avc_h264bsd_decoder_LBB1_31:
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 208]
        call h264bsdDecodePicParamSet
        test eax, eax
        je avc_h264bsd_decoder_LBB1_34
        mov rdi, qword[rbp - 184]
        call fplay_avc_free
        and qword[rbp - 184], 0
        mov rdi, qword[rbp - 176]
        call fplay_avc_free
        and qword[rbp - 176], 0
        mov rdi, qword[rbp - 168]
        call fplay_avc_free
        and qword[rbp - 168], 0
        mov rdi, qword[rbp - 144]
avc_h264bsd_decoder_LBB1_26:
        call fplay_avc_free
        jmp avc_h264bsd_decoder_LBB1_12
avc_h264bsd_decoder_LBB1_33:
        lea rsi, [rbp - 208]
        mov rdi, rbx
        call h264bsdStoreSeqParamSet
        jmp avc_h264bsd_decoder_LBB1_7
avc_h264bsd_decoder_LBB1_34:
        lea rsi, [rbp - 208]
        mov rdi, rbx
        call h264bsdStorePicParamSet
        jmp avc_h264bsd_decoder_LBB1_7
avc_h264bsd_decoder_LBB1_35:
        lea r14, [rbx + 2400]
        mov rdi, r14
        call h264bsdAllocateDpbImage
        lea r12, [rbx + 2536]
        mov qword[rbx + 2536], rax
        mov rdi, r14
        call h264bsdInitRefPicList
        mov rdi, rbx
        mov rsi, r12
        xor edx, edx
avc_h264bsd_decoder_LBB1_36:
        call h264bsdConceal
        and dword[r15], 0
        mov dword[rbx + 4560], 1
        and dword[rbx + 2348], 0
avc_h264bsd_decoder_LBB1_37:
        lea r14, [rbx + 2536]
        mov rsi, qword[rbx + 2384]
        mov rdi, r14
        call h264bsdFilterPicture
        mov rdi, rbx
        call h264bsdResetStorage
        lea rdi, [rbx + 2480]
        mov rsi, qword[rbx + 24]
        lea rdx, [rbx + 2584]
        lea rcx, [rbx + 2576]
        call h264bsdDecodePicOrderCnt
        cmp dword[rbx + 2356], 0
        je avc_h264bsd_decoder_LBB1_39
        lea rcx, [rbx + 2860]
        xor esi, esi
        cmp dword[rbx + 2580], 0
        cmovne rsi, rcx
        lea rdi, [rbx + 2400]
        xor r9d, r9d
        cmp dword[rbx + 2576], 5
        mov ecx, dword[rbx + 2596]
        sete r9b
        mov r10d, dword[rbx + 2372]
        mov r11d, dword[rbx + 2376]
        mov rdx, r14
        mov r8d, eax
        push r10
        push r11
        call h264bsdMarkDecRefPic
        pop rcx
        pop rdx
avc_h264bsd_decoder_LBB1_39:
        and qword[rbx + 2352], 0
        push 1
        jmp avc_h264bsd_decoder_LBB1_11
avc_h264bsd_decoder_LBB1_40:
        cmp r13d, dword[rbx + 8]
        jne avc_h264bsd_decoder_LBB1_50
avc_h264bsd_decoder_LBB1_41:
        cmp dword[rbx + 4624], 0
        jne avc_h264bsd_decoder_LBB1_12
        lea r15, [rbx + 3572]
        mov rcx, qword[rbx + 16]
        mov rdx, qword[rbx + 24]
        lea rdi, [rbp - 96]
        lea r8, [rbp - 48]
        mov rsi, r15
        call h264bsdDecodeSliceHeader
        test eax, eax
        jne avc_h264bsd_decoder_LBB1_12
        mov rdi, rbx
        call h264bsdIsStartOfPicture
        test eax, eax
        je avc_h264bsd_decoder_LBB1_47
        cmp dword[rbp - 48], 5
        je avc_h264bsd_decoder_LBB1_46
        lea rdi, [rbx + 2400]
        xor edx, edx
        cmp dword[rbp - 44], 0
        mov esi, dword[rbx + 3584]
        setne dl
        mov rax, qword[rbx + 24]
        mov ecx, dword[rax + 52]
        call h264bsdCheckGapsInFrameNum
        test eax, eax
        jne avc_h264bsd_decoder_LBB1_12
avc_h264bsd_decoder_LBB1_46:
        lea rdi, [rbx + 2400]
        call h264bsdAllocateDpbImage
        mov qword[rbx + 2536], rax
avc_h264bsd_decoder_LBB1_47:
        lea r12, [rbx + 2584]
        mov ecx, 988
        mov rdi, r12
        mov rsi, r15
        rep movsb
        mov dword[rbx + 2356], 1
        mov rax, qword[rbp - 48]
        mov qword[rbx + 2576], rax
        mov esi, dword[rbx + 2648]
        mov rdi, rbx
        call h264bsdComputeSliceGroupMap
        lea r15, [rbx + 2400]
        mov rdi, r15
        call h264bsdInitRefPicList
        lea rsi, [rbx + 2652]
        mov edx, dword[rbx + 2596]
        mov ecx, dword[rbx + 2628]
        mov rdi, r15
        call h264bsdReorderRefPicList
        test eax, eax
        jne avc_h264bsd_decoder_LBB1_12
        lea rdx, [rbx + 2536]
        lea rdi, [rbp - 96]
        mov rsi, rbx
        mov rcx, r12
        call h264bsdDecodeSliceData
        test eax, eax
        je avc_h264bsd_decoder_LBB1_63
        mov esi, dword[rbx + 2584]
        mov rdi, rbx
        call h264bsdMarkSliceCorrupted
        jmp avc_h264bsd_decoder_LBB1_12
avc_h264bsd_decoder_LBB1_50:
        mov r14, qword[rbx + 24]
        mov dword[rbp - 100], 1
        mov eax, dword[rbx]
        cmp rax, 31
        ja avc_h264bsd_decoder_LBB1_52
        mov r12, qword[rbx + 8*rax + 32]
        jmp avc_h264bsd_decoder_LBB1_53
avc_h264bsd_decoder_LBB1_52:
        xor r12d, r12d
avc_h264bsd_decoder_LBB1_53:
        and dword[r15], 0
        mov dword[rbx + 4560], 1
        cmp dword[rbp - 48], 5
        jne avc_h264bsd_decoder_LBB1_55
        mov rcx, qword[rbx + 16]
        lea r15, [rbp - 100]
        lea rsi, [rbp - 96]
        push 5
        pop r8
        mov rdi, r15
        mov rdx, r14
        call h264bsdCheckPriorPicsFlag
        or eax, dword[r15]
        je avc_h264bsd_decoder_LBB1_57
avc_h264bsd_decoder_LBB1_55:
        and dword[rbx + 2476], 0
avc_h264bsd_decoder_LBB1_56:
        mov eax, dword[rbx + 8]
        mov dword[rbx], eax
        push 2
        jmp avc_h264bsd_decoder_LBB1_11
avc_h264bsd_decoder_LBB1_57:
        cmp dword[rbx + 2472], 0
        jne avc_h264bsd_decoder_LBB1_55
        test r12, r12
        je avc_h264bsd_decoder_LBB1_55
        mov eax, dword[r12 + 56]
        cmp eax, dword[r14 + 56]
        jne avc_h264bsd_decoder_LBB1_55
        mov eax, dword[r12 + 60]
        cmp eax, dword[r14 + 60]
        jne avc_h264bsd_decoder_LBB1_55
        mov eax, dword[r12 + 96]
        cmp eax, dword[r14 + 96]
        jne avc_h264bsd_decoder_LBB1_55
        lea rdi, [rbx + 2400]
        call h264bsdFlushDpb
        jmp avc_h264bsd_decoder_LBB1_56
avc_h264bsd_decoder_LBB1_63:
        mov rdi, rbx
        call h264bsdIsEndOfPicture
        mov r14d, 0
        test eax, eax
        je avc_h264bsd_decoder_LBB1_12
        mov dword[rbx + 2348], 1
        jmp avc_h264bsd_decoder_LBB1_37
h264bsdShutdown:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor r14d, r14d
avc_h264bsd_decoder_LBB2_1:
        cmp r14, 32
        je avc_h264bsd_decoder_LBB2_2
        mov rax, qword[rbx + 8*r14 + 32]
        test rax, rax
        je avc_h264bsd_decoder_LBB2_9
        mov rdi, qword[rax + 40]
        call fplay_avc_free
        mov rax, qword[rbx + 8*r14 + 32]
        and qword[rax + 40], 0
        mov rax, qword[rbx + 8*r14 + 32]
        mov rdi, qword[rax + 88]
        call fplay_avc_free
        mov rax, qword[rbx + 8*r14 + 32]
        and qword[rax + 88], 0
        mov rdi, qword[rbx + 8*r14 + 32]
        call fplay_avc_free
        and qword[rbx + 8*r14 + 32], 0
avc_h264bsd_decoder_LBB2_9:
        inc r14
        jmp avc_h264bsd_decoder_LBB2_1
avc_h264bsd_decoder_LBB2_2:
        xor r14d, r14d
avc_h264bsd_decoder_LBB2_3:
        cmp r14, 256
        je avc_h264bsd_decoder_LBB2_10
        mov rax, qword[rbx + 8*r14 + 288]
        test rax, rax
        je avc_h264bsd_decoder_LBB2_6
        mov rdi, qword[rax + 24]
        call fplay_avc_free
        mov rax, qword[rbx + 8*r14 + 288]
        and qword[rax + 24], 0
        mov rax, qword[rbx + 8*r14 + 288]
        mov rdi, qword[rax + 32]
        call fplay_avc_free
        mov rax, qword[rbx + 8*r14 + 288]
        and qword[rax + 32], 0
        mov rax, qword[rbx + 8*r14 + 288]
        mov rdi, qword[rax + 40]
        call fplay_avc_free
        mov rax, qword[rbx + 8*r14 + 288]
        and qword[rax + 40], 0
        mov rax, qword[rbx + 8*r14 + 288]
        mov rdi, qword[rax + 64]
        call fplay_avc_free
        mov rax, qword[rbx + 8*r14 + 288]
        and qword[rax + 64], 0
        mov rdi, qword[rbx + 8*r14 + 288]
        call fplay_avc_free
        and qword[rbx + 8*r14 + 288], 0
avc_h264bsd_decoder_LBB2_6:
        inc r14
        jmp avc_h264bsd_decoder_LBB2_3
avc_h264bsd_decoder_LBB2_10:
        mov rdi, qword[rbx + 4616]
        call fplay_avc_free
        and qword[rbx + 4616], 0
        mov rdi, qword[rbx + 2384]
        call fplay_avc_free
        and qword[rbx + 2384], 0
        mov rdi, qword[rbx + 2336]
        call fplay_avc_free
        and qword[rbx + 2336], 0
        mov rdi, qword[rbx + 4632]
        test rdi, rdi
        je avc_h264bsd_decoder_LBB2_12
        call fplay_avc_free
        and qword[rbx + 4632], 0
avc_h264bsd_decoder_LBB2_12:
        add rbx, 2400
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp h264bsdFreeDpb
h264bsdNextOutputPicture:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rcx
        mov r14, rdx
        mov r15, rsi
        add rdi, 2400
        call h264bsdDpbOutputPicture
        test rax, rax
        je avc_h264bsd_decoder_LBB3_1
        mov ecx, dword[rax + 8]
        mov dword[r15], ecx
        mov ecx, dword[rax + 16]
        mov dword[r14], ecx
        mov ecx, dword[rax + 12]
        mov dword[rbx], ecx
        mov rax, qword[rax]
        jmp avc_h264bsd_decoder_LBB3_3
avc_h264bsd_decoder_LBB3_1:
        xor eax, eax
avc_h264bsd_decoder_LBB3_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
h264bsdNextOutputPictureRGBA:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 24]
        test rax, rax
        je avc_h264bsd_decoder_LBB4_1
        mov r14d, dword[rax + 56]
        mov r15d, dword[rax + 60]
        shl r14d, 4
        shl r15d, 4
        jmp avc_h264bsd_decoder_LBB4_3
avc_h264bsd_decoder_LBB4_1:
        xor r14d, r14d
        xor r15d, r15d
avc_h264bsd_decoder_LBB4_3:
        mov rdi, rbx
        call h264bsdNextOutputPicture
        test rax, rax
        je avc_h264bsd_decoder_LBB4_4
        mov r12, rax
        mov eax, r14d
        mov r13d, r15d
        imul r13, rax
        shl r13, 2
        mov rcx, qword[rbx + 4632]
        cmp qword[rbx + 4640], r13
        jae avc_h264bsd_decoder_LBB4_9
        test rcx, rcx
        je avc_h264bsd_decoder_LBB4_8
        mov rdi, rcx
        call fplay_avc_free
avc_h264bsd_decoder_LBB4_8:
        mov qword[rbx + 4640], r13
        mov rdi, r13
        call fplay_avc_alloc
        mov rcx, rax
        mov qword[rbx + 4632], rax
avc_h264bsd_decoder_LBB4_9:
        mov edi, r14d
        mov esi, r15d
        mov rdx, r12
        call h264bsdConvertToRGBA
        mov rax, qword[rbx + 4632]
        jmp avc_h264bsd_decoder_LBB4_10
avc_h264bsd_decoder_LBB4_4:
        xor eax, eax
avc_h264bsd_decoder_LBB4_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdPicWidth:
        mov rax, qword[rdi + 24]
        test rax, rax
        je avc_h264bsd_decoder_LBB5_1
        push rbp
        mov rbp, rsp
        mov eax, dword[rax + 56]
        pop rbp
        ret
avc_h264bsd_decoder_LBB5_1:
        xor eax, eax
        ret
h264bsdPicHeight:
        mov rax, qword[rdi + 24]
        test rax, rax
        je avc_h264bsd_decoder_LBB6_1
        push rbp
        mov rbp, rsp
        mov eax, dword[rax + 60]
        pop rbp
        ret
avc_h264bsd_decoder_LBB6_1:
        xor eax, eax
        ret
h264bsdConvertToRGBA:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r8, rdx
        mov eax, esi
        imul eax, edi
        movsxd r10, eax
        push 2
        pop r11
        mov dword[rbp - 48], edi
        mov eax, edi
        cdq
        idiv r11d
        mov edi, eax
        imul eax, esi
        cdq
        idiv r11d
        cdqe
        add r10, r8
        add rax, r10
        neg edi
        mov dword[rbp - 44], edi
        xor edx, edx
avc_h264bsd_decoder_LBB7_1:
        xor r11d, r11d
avc_h264bsd_decoder_LBB7_2:
        cmp edx, esi
        jge avc_h264bsd_decoder_LBB7_17
        movzx ebx, byte[r8 + r11]
        movzx r15d, byte[rax]
        add r15d, -128
        imul r14d, ebx, 298
        imul ebx, r15d, 409
        add ebx, r14d
        add ebx, -4640
        sar ebx, 8
        test ebx, ebx
        jg avc_h264bsd_decoder_LBB7_5
        xor ebx, ebx
avc_h264bsd_decoder_LBB7_5:
        mov r12d, 255
        cmp ebx, r12d
        jl avc_h264bsd_decoder_LBB7_7
        mov ebx, 255
avc_h264bsd_decoder_LBB7_7:
        movzx r13d, byte[r10]
        add r13d, -128
        imul r9d, r13d, -100
        imul edi, r15d, -208
        lea r15d, [r14 + r9]
        add r15d, -4640
        add r15d, edi
        sar r15d, 8
        test r15d, r15d
        jg avc_h264bsd_decoder_LBB7_9
        xor r15d, r15d
avc_h264bsd_decoder_LBB7_9:
        cmp r15d, r12d
        jl avc_h264bsd_decoder_LBB7_11
        mov r15d, 255
avc_h264bsd_decoder_LBB7_11:
        imul edi, r13d, 516
        lea r12d, [r14 + rdi]
        add r12d, -4640
        mov r13d, r12d
        sar r13d, 8
        js avc_h264bsd_decoder_LBB7_12
        mov r14d, 16776960
        cmp r13d, 255
        ja avc_h264bsd_decoder_LBB7_15
        and r12d, -256
        add r12d, 16711680
        mov r14d, r12d
        jmp avc_h264bsd_decoder_LBB7_15
avc_h264bsd_decoder_LBB7_12:
        mov r14d, 16711680
avc_h264bsd_decoder_LBB7_15:
        add r14d, r15d
        shl r14d, 8
        or r14d, ebx
        mov dword[rcx], r14d
        add rcx, 4
        mov edi, r11d
        and edi, 1
        add rax, rdi
        add r10, rdi
        inc r11
        cmp r11d, dword[rbp - 48]
        jl avc_h264bsd_decoder_LBB7_2
        test dl, 1
        lea edx, [rdx + 1]
        mov edi, 0
        cmove edi, dword[rbp - 44]
        movsxd rdi, edi
        add rax, rdi
        add r10, rdi
        add r8, r11
        jmp avc_h264bsd_decoder_LBB7_1
avc_h264bsd_decoder_LBB7_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdNextOutputPictureBGRA:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 24]
        test rax, rax
        je avc_h264bsd_decoder_LBB8_1
        mov r14d, dword[rax + 56]
        mov r15d, dword[rax + 60]
        shl r14d, 4
        shl r15d, 4
        jmp avc_h264bsd_decoder_LBB8_3
avc_h264bsd_decoder_LBB8_1:
        xor r14d, r14d
        xor r15d, r15d
avc_h264bsd_decoder_LBB8_3:
        mov rdi, rbx
        call h264bsdNextOutputPicture
        test rax, rax
        je avc_h264bsd_decoder_LBB8_4
        mov r12, rax
        mov eax, r14d
        mov r13d, r15d
        imul r13, rax
        shl r13, 2
        mov rcx, qword[rbx + 4632]
        cmp qword[rbx + 4640], r13
        jae avc_h264bsd_decoder_LBB8_9
        test rcx, rcx
        je avc_h264bsd_decoder_LBB8_8
        mov rdi, rcx
        call fplay_avc_free
avc_h264bsd_decoder_LBB8_8:
        mov qword[rbx + 4640], r13
        mov rdi, r13
        call fplay_avc_alloc
        mov rcx, rax
        mov qword[rbx + 4632], rax
avc_h264bsd_decoder_LBB8_9:
        mov edi, r14d
        mov esi, r15d
        mov rdx, r12
        call h264bsdConvertToBGRA
        mov rax, qword[rbx + 4632]
        jmp avc_h264bsd_decoder_LBB8_10
avc_h264bsd_decoder_LBB8_4:
        xor eax, eax
avc_h264bsd_decoder_LBB8_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdConvertToBGRA:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r8, rdx
        mov eax, esi
        imul eax, edi
        movsxd r10, eax
        push 2
        pop r11
        mov eax, edi
        cdq
        idiv r11d
        mov r9d, eax
        imul eax, esi
        cdq
        idiv r11d
        cdqe
        add r10, r8
        add rax, r10
        neg r9d
        xor edx, edx
avc_h264bsd_decoder_LBB9_1:
        xor r11d, r11d
avc_h264bsd_decoder_LBB9_2:
        cmp edx, esi
        jge avc_h264bsd_decoder_LBB9_17
        movzx ebx, byte[r8 + r11]
        movzx r12d, byte[rax]
        add r12d, -128
        imul ebx, ebx, 298
        imul r14d, r12d, 409
        lea r15d, [rbx + r14]
        add r15d, -4640
        mov r13d, r15d
        sar r13d, 8
        js avc_h264bsd_decoder_LBB9_4
        mov r14d, 16776960
        cmp r13d, 255
        ja avc_h264bsd_decoder_LBB9_7
        and r15d, -256
        add r15d, 16711680
        mov r14d, r15d
        jmp avc_h264bsd_decoder_LBB9_7
avc_h264bsd_decoder_LBB9_4:
        mov r14d, 16711680
avc_h264bsd_decoder_LBB9_7:
        movzx r13d, byte[r10]
        add r13d, -128
        add ebx, -4640
        imul r15d, r13d, -100
        imul r12d, r12d, -208
        add r15d, ebx
        add r15d, r12d
        sar r15d, 8
        test r15d, r15d
        jg avc_h264bsd_decoder_LBB9_9
        xor r15d, r15d
avc_h264bsd_decoder_LBB9_9:
        mov r12d, 255
        cmp r15d, r12d
        jl avc_h264bsd_decoder_LBB9_11
        mov r15d, 255
avc_h264bsd_decoder_LBB9_11:
        imul r13d, r13d, 516
        add ebx, r13d
        sar ebx, 8
        test ebx, ebx
        jg avc_h264bsd_decoder_LBB9_13
        xor ebx, ebx
avc_h264bsd_decoder_LBB9_13:
        cmp ebx, r12d
        jl avc_h264bsd_decoder_LBB9_15
        mov ebx, 255
avc_h264bsd_decoder_LBB9_15:
        add r14d, r15d
        shl r14d, 8
        or r14d, ebx
        mov dword[rcx], r14d
        add rcx, 4
        mov ebx, r11d
        and ebx, 1
        add rax, rbx
        add r10, rbx
        inc r11
        cmp r11d, edi
        jl avc_h264bsd_decoder_LBB9_2
        test dl, 1
        lea edx, [rdx + 1]
        mov ebx, 0
        cmove ebx, r9d
        movsxd rbx, ebx
        add rax, rbx
        add r10, rbx
        add r8, r11
        jmp avc_h264bsd_decoder_LBB9_1
avc_h264bsd_decoder_LBB9_17:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdNextOutputPictureYCbCrA:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi + 24]
        test rax, rax
        je avc_h264bsd_decoder_LBB10_1
        mov r14d, dword[rax + 56]
        mov r15d, dword[rax + 60]
        shl r14d, 4
        shl r15d, 4
        jmp avc_h264bsd_decoder_LBB10_3
avc_h264bsd_decoder_LBB10_1:
        xor r14d, r14d
        xor r15d, r15d
avc_h264bsd_decoder_LBB10_3:
        mov rdi, rbx
        call h264bsdNextOutputPicture
        test rax, rax
        je avc_h264bsd_decoder_LBB10_4
        mov r12, rax
        mov eax, r14d
        mov r13d, r15d
        imul r13, rax
        shl r13, 2
        mov rcx, qword[rbx + 4632]
        cmp qword[rbx + 4640], r13
        jae avc_h264bsd_decoder_LBB10_9
        test rcx, rcx
        je avc_h264bsd_decoder_LBB10_8
        mov rdi, rcx
        call fplay_avc_free
avc_h264bsd_decoder_LBB10_8:
        mov qword[rbx + 4640], r13
        mov rdi, r13
        call fplay_avc_alloc
        mov rcx, rax
        mov qword[rbx + 4632], rax
avc_h264bsd_decoder_LBB10_9:
        mov edi, r14d
        mov esi, r15d
        mov rdx, r12
        call h264bsdConvertToYCbCrA
        mov rax, qword[rbx + 4632]
        jmp avc_h264bsd_decoder_LBB10_10
avc_h264bsd_decoder_LBB10_4:
        xor eax, eax
avc_h264bsd_decoder_LBB10_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdConvertToYCbCrA:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r8, rdx
        mov eax, esi
        imul eax, edi
        movsxd r10, eax
        push 2
        pop r11
        mov eax, edi
        cdq
        idiv r11d
        mov r9d, eax
        imul eax, esi
        cdq
        idiv r11d
        cdqe
        add r10, r8
        add rax, r10
        neg r9d
        xor edx, edx
avc_h264bsd_decoder_LBB11_1:
        xor r11d, r11d
avc_h264bsd_decoder_LBB11_2:
        cmp edx, esi
        jge avc_h264bsd_decoder_LBB11_5
        movzx ebx, byte[rax]
        movzx r14d, byte[r10]
        shl ebx, 16
        shl r14d, 8
        or r14d, ebx
        movzx ebx, byte[r8 + r11]
        or ebx, r14d
        or ebx, -16777216
        mov dword[rcx], ebx
        add rcx, 4
        mov ebx, r11d
        and ebx, 1
        add r10, rbx
        add rax, rbx
        inc r11
        cmp r11d, edi
        jl avc_h264bsd_decoder_LBB11_2
        test dl, 1
        lea edx, [rdx + 1]
        mov ebx, 0
        cmove ebx, r9d
        movsxd rbx, ebx
        add r10, rbx
        add rax, rbx
        add r8, r11
        jmp avc_h264bsd_decoder_LBB11_1
avc_h264bsd_decoder_LBB11_5:
        pop rbx
        pop r14
        pop rbp
        ret
h264bsdFlushBuffer:
        push rbp
        mov rbp, rsp
        add rdi, 2400
        pop rbp
        jmp h264bsdFlushDpb
h264bsdCheckValidParamSets:
        push rbp
        mov rbp, rsp
        call h264bsdValidParamSets
        xor ecx, ecx
        test eax, eax
        sete cl
        mov eax, ecx
        pop rbp
        ret
h264bsdVideoRange:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 24]
        test rax, rax
        je avc_h264bsd_decoder_LBB14_6
        cmp dword[rax + 84], 0
        je avc_h264bsd_decoder_LBB14_6
        mov rax, qword[rax + 88]
        test rax, rax
        je avc_h264bsd_decoder_LBB14_6
        cmp dword[rax + 24], 0
        je avc_h264bsd_decoder_LBB14_6
        cmp dword[rax + 32], 0
        je avc_h264bsd_decoder_LBB14_6
        push 1
        pop rax
        jmp avc_h264bsd_decoder_LBB14_7
avc_h264bsd_decoder_LBB14_6:
        xor eax, eax
avc_h264bsd_decoder_LBB14_7:
        pop rbp
        ret
h264bsdMatrixCoefficients:
        mov rcx, qword[rdi + 24]
        push 2
        pop rax
        test rcx, rcx
        je avc_h264bsd_decoder_LBB15_7
        push rbp
        mov rbp, rsp
        cmp dword[rcx + 84], 0
        je avc_h264bsd_decoder_LBB15_6
        mov rcx, qword[rcx + 88]
        test rcx, rcx
        je avc_h264bsd_decoder_LBB15_6
        cmp dword[rcx + 24], 0
        je avc_h264bsd_decoder_LBB15_6
        cmp dword[rcx + 36], 0
        je avc_h264bsd_decoder_LBB15_6
        mov eax, dword[rcx + 48]
avc_h264bsd_decoder_LBB15_6:
        pop rbp
avc_h264bsd_decoder_LBB15_7:
        ret
h264bsdCroppingParams:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 24]
        test rax, rax
        je avc_h264bsd_decoder_LBB16_3
        cmp dword[rax + 64], 0
        je avc_h264bsd_decoder_LBB16_3
        mov dword[rsi], 1
        mov esi, dword[rax + 68]
        add esi, esi
        mov dword[rdx], esi
        mov edx, dword[rax + 56]
        mov esi, dword[rax + 72]
        shl edx, 4
        add esi, dword[rax + 68]
        add esi, esi
        sub edx, esi
        mov dword[rcx], edx
        mov ecx, dword[rax + 76]
        add ecx, ecx
        mov dword[r8], ecx
        mov ecx, dword[rax + 60]
        mov edx, dword[rax + 80]
        shl ecx, 4
        add edx, dword[rax + 76]
        add edx, edx
        sub ecx, edx
        jmp avc_h264bsd_decoder_LBB16_4
avc_h264bsd_decoder_LBB16_3:
        and dword[rsi], 0
        and dword[rdx], 0
        and dword[rcx], 0
        and dword[r8], 0
        xor ecx, ecx
avc_h264bsd_decoder_LBB16_4:
        mov dword[r9], ecx
        pop rbp
        ret
h264bsdSampleAspectRatio:
        mov rax, qword[rdi + 24]
        push 1
        pop rcx
        test rax, rax
        je avc_h264bsd_decoder_LBB17_21
        push rbp
        mov rbp, rsp
        cmp dword[rax + 84], 0
        je avc_h264bsd_decoder_LBB17_19
        mov rdi, qword[rax + 88]
        test rdi, rdi
        je avc_h264bsd_decoder_LBB17_19
        cmp dword[rdi], 0
        mov eax, ecx
        je avc_h264bsd_decoder_LBB17_20
        mov eax, dword[rdi + 4]
        cmp eax, 1
        je avc_h264bsd_decoder_LBB17_31
        cmp eax, 255
        je avc_h264bsd_decoder_LBB17_24
        cmp eax, 3
        je avc_h264bsd_decoder_LBB17_36
        cmp eax, 4
        je avc_h264bsd_decoder_LBB17_35
        cmp eax, 5
        je avc_h264bsd_decoder_LBB17_30
        cmp eax, 6
        je avc_h264bsd_decoder_LBB17_26
        cmp eax, 7
        je avc_h264bsd_decoder_LBB17_23
        cmp eax, 8
        je avc_h264bsd_decoder_LBB17_25
        cmp eax, 9
        je avc_h264bsd_decoder_LBB17_34
        cmp eax, 10
        je avc_h264bsd_decoder_LBB17_32
        cmp eax, 11
        je avc_h264bsd_decoder_LBB17_28
        cmp eax, 12
        je avc_h264bsd_decoder_LBB17_27
        cmp eax, 13
        je avc_h264bsd_decoder_LBB17_33
        cmp eax, 2
        jne avc_h264bsd_decoder_LBB17_37
        push 11
        pop rax
        push 12
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_19:
        mov eax, ecx
        jmp avc_h264bsd_decoder_LBB17_20
avc_h264bsd_decoder_LBB17_21:
        mov eax, ecx
        jmp avc_h264bsd_decoder_LBB17_22
avc_h264bsd_decoder_LBB17_23:
        push 11
        pop rax
        push 20
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_24:
        mov r8d, dword[rdi + 8]
        mov eax, dword[rdi + 12]
        test eax, eax
        mov ecx, r8d
        cmove ecx, eax
        test r8d, r8d
        cmove ecx, r8d
        cmove eax, r8d
        jmp avc_h264bsd_decoder_LBB17_20
avc_h264bsd_decoder_LBB17_25:
        push 11
        pop rax
        push 32
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_26:
        push 11
        pop rax
        push 24
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_27:
        push 33
        pop rax
        push 64
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_28:
        push 15
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_30:
        push 33
        pop rax
        push 40
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_31:
        mov ecx, eax
        jmp avc_h264bsd_decoder_LBB17_20
avc_h264bsd_decoder_LBB17_32:
        push 11
        pop rax
        push 18
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_33:
        push 99
        pop rax
        mov ecx, 160
        jmp avc_h264bsd_decoder_LBB17_20
avc_h264bsd_decoder_LBB17_34:
        push 33
        pop rax
        push 80
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_35:
        push 11
        pop rax
        push 16
        jmp avc_h264bsd_decoder_LBB17_29
avc_h264bsd_decoder_LBB17_36:
        push 11
        pop rax
        push 10
avc_h264bsd_decoder_LBB17_29:
        pop rcx
avc_h264bsd_decoder_LBB17_20:
        pop rbp
avc_h264bsd_decoder_LBB17_22:
        mov dword[rsi], ecx
        mov dword[rdx], eax
        ret
avc_h264bsd_decoder_LBB17_37:
        xor ecx, ecx
        xor eax, eax
        jmp avc_h264bsd_decoder_LBB17_20
h264bsdProfile:
        mov rax, qword[rdi + 24]
        test rax, rax
        je avc_h264bsd_decoder_LBB18_1
        push rbp
        mov rbp, rsp
        mov eax, dword[rax]
        pop rbp
        ret
avc_h264bsd_decoder_LBB18_1:
        xor eax, eax
        ret
h264bsdAlloc:
        push rbp
        mov rbp, rsp
        mov edi, 4648
        pop rbp
        jmp fplay_avc_alloc
h264bsdFree:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp fplay_avc_free
; Generated native x86-64 assembly.
h264bsdReorderRefPicList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, ecx
        mov r14d, edx
        mov r15, rsi
        mov r12, rdi
        mov esi, edx
        call avc_h264bsd_dpb_SetPicNums
        cmp dword[r15], 0
        je avc_h264bsd_dpb_LBB0_23
        add r15, 4
        mov eax, ebx
        mov qword[rbp - 56], rax
        xor ecx, ecx
        mov dword[rbp - 44], r14d
avc_h264bsd_dpb_LBB0_2:
        mov r13d, ecx
        imul rcx, r13, 12
        lea rax, [r15 + rcx]
        mov ecx, dword[r15 + rcx]
        cmp ecx, 2
        ja avc_h264bsd_dpb_LBB0_23
        je avc_h264bsd_dpb_LBB0_7
        test ecx, ecx
        jne avc_h264bsd_dpb_LBB0_8
        sub r14d, dword[rax + 4]
        jns avc_h264bsd_dpb_LBB0_9
        add r14d, dword[r12 + 48]
        jmp avc_h264bsd_dpb_LBB0_9
avc_h264bsd_dpb_LBB0_7:
        mov esi, dword[rax + 8]
        xor edx, edx
        jmp avc_h264bsd_dpb_LBB0_13
avc_h264bsd_dpb_LBB0_8:
        add r14d, dword[rax + 4]
        mov eax, dword[r12 + 48]
        cmp r14d, eax
        mov ecx, 0
        cmovl eax, ecx
        sub r14d, eax
avc_h264bsd_dpb_LBB0_9:
        cmp r14d, dword[rbp - 44]
        jbe avc_h264bsd_dpb_LBB0_11
        mov esi, r14d
        sub esi, dword[r12 + 48]
        jmp avc_h264bsd_dpb_LBB0_12
avc_h264bsd_dpb_LBB0_11:
        mov esi, r14d
avc_h264bsd_dpb_LBB0_12:
        push 1
        pop rdx
avc_h264bsd_dpb_LBB0_13:
        mov rdi, r12
        call avc_h264bsd_dpb_FindDpbPic
        test eax, eax
        js avc_h264bsd_dpb_LBB0_24
        mov rcx, qword[r12]
        mov eax, eax
        imul rax, rax, 48
        cmp dword[rcx + rax + 28], 2
        jb avc_h264bsd_dpb_LBB0_24
        mov rcx, qword[rbp - 56]
avc_h264bsd_dpb_LBB0_16:
        cmp rcx, r13
        jbe avc_h264bsd_dpb_LBB0_18
        mov rdx, qword[r12 + 8]
        lea rsi, [rcx - 1]
        mov edi, esi
        mov rdi, qword[rdx + 8*rdi]
        mov qword[rdx + 8*rcx], rdi
        mov rcx, rsi
        jmp avc_h264bsd_dpb_LBB0_16
avc_h264bsd_dpb_LBB0_18:
        mov rdx, qword[r12]
        add rdx, rax
        mov rsi, qword[r12 + 8]
        lea ecx, [r13 + 1]
        mov qword[rsi + 8*r13], rdx
        mov edx, ecx
        mov esi, ecx
avc_h264bsd_dpb_LBB0_19:
        cmp edx, ebx
        ja avc_h264bsd_dpb_LBB0_2
        mov rdi, qword[r12 + 8]
        mov r8d, edx
        mov r8, qword[rdi + 8*r8]
        mov r9, qword[r12]
        add r9, rax
        cmp r8, r9
        je avc_h264bsd_dpb_LBB0_22
        mov r9d, esi
        inc esi
        mov qword[rdi + 8*r9], r8
avc_h264bsd_dpb_LBB0_22:
        inc edx
        jmp avc_h264bsd_dpb_LBB0_19
avc_h264bsd_dpb_LBB0_23:
        xor eax, eax
        jmp avc_h264bsd_dpb_LBB0_25
avc_h264bsd_dpb_LBB0_24:
        push 1
        pop rax
avc_h264bsd_dpb_LBB0_25:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_dpb_SetPicNums:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 56]
        push 28
        pop rcx
        xor edx, edx
avc_h264bsd_dpb_LBB1_1:
        cmp rdx, rax
        jae avc_h264bsd_dpb_LBB1_7
        mov r8, qword[rdi]
        mov r9d, dword[r8 + rcx]
        dec r9d
        cmp r9d, 1
        ja avc_h264bsd_dpb_LBB1_6
        mov r9d, dword[r8 + rcx - 8]
        cmp r9d, esi
        jbe avc_h264bsd_dpb_LBB1_5
        sub r9d, dword[rdi + 48]
avc_h264bsd_dpb_LBB1_5:
        mov dword[r8 + rcx - 12], r9d
avc_h264bsd_dpb_LBB1_6:
        inc rdx
        add rcx, 48
        jmp avc_h264bsd_dpb_LBB1_1
avc_h264bsd_dpb_LBB1_7:
        pop rbp
        ret
avc_h264bsd_dpb_FindDpbPic:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 40]
        test edx, edx
        je avc_h264bsd_dpb_LBB2_2
        xor edx, edx
        push 28
        pop r9
        push 1
        pop r8
        xor ecx, ecx
avc_h264bsd_dpb_LBB2_7:
        cmp ecx, eax
        jae avc_h264bsd_dpb_LBB2_12
        mov r10, qword[rdi]
        mov r11d, dword[r10 + r9]
        dec r11d
        cmp r11d, 1
        ja avc_h264bsd_dpb_LBB2_6
        cmp dword[r10 + r9 - 12], esi
        je avc_h264bsd_dpb_LBB2_5
avc_h264bsd_dpb_LBB2_6:
        inc ecx
        add r9, 48
        jmp avc_h264bsd_dpb_LBB2_7
avc_h264bsd_dpb_LBB2_2:
        xor edx, edx
        push 28
        pop r9
        push 1
        pop r8
        xor ecx, ecx
avc_h264bsd_dpb_LBB2_11:
        cmp ecx, eax
        jae avc_h264bsd_dpb_LBB2_12
        mov r10, qword[rdi]
        cmp dword[r10 + r9], 3
        jne avc_h264bsd_dpb_LBB2_10
        cmp dword[r10 + r9 - 12], esi
        je avc_h264bsd_dpb_LBB2_5
avc_h264bsd_dpb_LBB2_10:
        inc ecx
        add r9, 48
        jmp avc_h264bsd_dpb_LBB2_11
avc_h264bsd_dpb_LBB2_5:
        mov edx, r8d
avc_h264bsd_dpb_LBB2_12:
        xor eax, eax
        cmp edx, 1
        sbb eax, eax
        or eax, ecx
        pop rbp
        ret
h264bsdMarkDecRefPic:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, r9d
        mov r9d, ecx
        mov rcx, qword[rdx]
        mov rax, qword[rdi + 16]
        cmp rcx, qword[rax]
        je avc_h264bsd_dpb_LBB3_2
        push 1
        pop r12
        jmp avc_h264bsd_dpb_LBB3_82
avc_h264bsd_dpb_LBB3_2:
        mov r12, rsi
        mov rbx, rdi
        mov dword[rbp - 52], r8d
        mov r13d, dword[rbp + 24]
        mov r15d, dword[rbp + 16]
        and dword[rdi + 68], 0
        mov ecx, dword[rdi + 72]
        xor edx, edx
        test ecx, ecx
        sete dl
        test rsi, rsi
        je avc_h264bsd_dpb_LBB3_8
        test r14d, r14d
        mov dword[rbp - 44], edx
        je avc_h264bsd_dpb_LBB3_10
        and qword[rbx + 32], 0
        mov rdi, rbx
        call avc_h264bsd_dpb_Mmcop5
        cmp dword[r12], 0
        jne avc_h264bsd_dpb_LBB3_6
        cmp dword[rbx + 72], 0
        je avc_h264bsd_dpb_LBB3_7
avc_h264bsd_dpb_LBB3_6:
        and qword[rbx + 32], 0
avc_h264bsd_dpb_LBB3_7:
        xor ecx, ecx
        cmp dword[r12 + 4], 0
        mov r12d, 0
        sete cl
        mov rax, qword[rbx + 16]
        mov edx, 65535
        cmovne edx, r12d
        xor ecx, 3
        mov dword[rax + 28], ecx
        mov dword[rbx + 52], edx
        and qword[rax + 16], 0
        and dword[rax + 24], 0
        mov ecx, dword[rbp - 44]
        mov dword[rax + 32], ecx
        mov rcx, 4294967297
        mov qword[rbx + 56], rcx
        jmp avc_h264bsd_dpb_LBB3_77
avc_h264bsd_dpb_LBB3_8:
        and dword[rax + 28], 0
        xor r12d, r12d
        mov dword[rax + 20], r9d
        mov dword[rax + 16], r9d
        mov esi, dword[rbp - 52]
        mov dword[rax + 24], esi
        mov dword[rax + 32], edx
        test ecx, ecx
        jne avc_h264bsd_dpb_LBB3_77
        inc dword[rbx + 60]
        jmp avc_h264bsd_dpb_LBB3_77
avc_h264bsd_dpb_LBB3_10:
        cmp dword[r12 + 8], 0
        je avc_h264bsd_dpb_LBB3_61
        mov dword[rbp - 60], r14d
        add r12, 12
        xor r14d, r14d
        mov dword[rbp - 56], 0
avc_h264bsd_dpb_LBB3_12:
        mov eax, r14d
        imul rcx, rax, 20
        lea rax, [r12 + rcx]
        mov ecx, dword[r12 + rcx]
        cmp ecx, 1
        je avc_h264bsd_dpb_LBB3_45
        cmp ecx, 2
        je avc_h264bsd_dpb_LBB3_32
        cmp ecx, 3
        je avc_h264bsd_dpb_LBB3_25
        cmp ecx, 4
        je avc_h264bsd_dpb_LBB3_37
        cmp ecx, 5
        mov esi, dword[rbp - 44]
        je avc_h264bsd_dpb_LBB3_36
        cmp ecx, 6
        jne avc_h264bsd_dpb_LBB3_62
        mov ecx, dword[rbx + 52]
        cmp ecx, 65535
        je avc_h264bsd_dpb_LBB3_64
        mov eax, dword[rax + 12]
        cmp eax, ecx
        ja avc_h264bsd_dpb_LBB3_64
        mov ecx, dword[rbx + 40]
        imul rdx, rcx, 48
        xor esi, esi
avc_h264bsd_dpb_LBB3_21:
        cmp rdx, rsi
        je avc_h264bsd_dpb_LBB3_50
        mov rdi, qword[rbx]
        cmp dword[rdi + rsi + 28], 3
        jne avc_h264bsd_dpb_LBB3_24
        cmp dword[rdi + rsi + 16], eax
        je avc_h264bsd_dpb_LBB3_56
avc_h264bsd_dpb_LBB3_24:
        add rsi, 48
        jmp avc_h264bsd_dpb_LBB3_21
avc_h264bsd_dpb_LBB3_25:
        mov ecx, dword[rbx + 52]
        cmp ecx, 65535
        je avc_h264bsd_dpb_LBB3_72
        mov r15d, r13d
        mov r13d, dword[rax + 12]
        cmp r13d, ecx
        ja avc_h264bsd_dpb_LBB3_71
        mov eax, dword[rax + 4]
        mov ecx, dword[rbx + 40]
        imul rdx, rcx, 48
        xor ecx, ecx
avc_h264bsd_dpb_LBB3_28:
        cmp rdx, rcx
        je avc_h264bsd_dpb_LBB3_53
        mov rsi, qword[rbx]
        cmp dword[rsi + rcx + 28], 3
        jne avc_h264bsd_dpb_LBB3_31
        cmp dword[rsi + rcx + 16], r13d
        je avc_h264bsd_dpb_LBB3_51
avc_h264bsd_dpb_LBB3_31:
        add rcx, 48
        jmp avc_h264bsd_dpb_LBB3_28
avc_h264bsd_dpb_LBB3_32:
        mov r15d, r13d
        mov r13, r14
        mov r14d, r9d
        mov esi, dword[rax + 8]
        mov rdi, rbx
        xor edx, edx
        call avc_h264bsd_dpb_FindDpbPic
        test eax, eax
        js avc_h264bsd_dpb_LBB3_65
        mov rcx, qword[rbx]
        mov eax, eax
        imul rax, rax, 48
        and dword[rcx + rax + 28], 0
        dec dword[rbx + 56]
        cmp dword[rcx + rax + 32], 0
        mov r9d, r14d
        jne avc_h264bsd_dpb_LBB3_35
        dec dword[rbx + 60]
avc_h264bsd_dpb_LBB3_35:
        mov r14, r13
        jmp avc_h264bsd_dpb_LBB3_49
avc_h264bsd_dpb_LBB3_36:
        mov rdi, rbx
        call avc_h264bsd_dpb_Mmcop5
        mov dword[rbx + 68], 1
        xor r9d, r9d
        jmp avc_h264bsd_dpb_LBB3_60
avc_h264bsd_dpb_LBB3_37:
        mov eax, dword[rax + 16]
        mov dword[rbx + 52], eax
        mov ecx, dword[rbx + 40]
        imul rcx, rcx, 48
        xor edx, edx
avc_h264bsd_dpb_LBB3_38:
        cmp rcx, rdx
        je avc_h264bsd_dpb_LBB3_60
        mov rsi, qword[rbx]
        cmp dword[rsi + rdx + 28], 3
        jne avc_h264bsd_dpb_LBB3_44
        cmp eax, 65535
        je avc_h264bsd_dpb_LBB3_42
        cmp dword[rsi + rdx + 16], eax
        jbe avc_h264bsd_dpb_LBB3_44
avc_h264bsd_dpb_LBB3_42:
        and dword[rsi + rdx + 28], 0
        dec dword[rbx + 56]
        cmp dword[rsi + rdx + 32], 0
        jne avc_h264bsd_dpb_LBB3_44
        dec dword[rbx + 60]
avc_h264bsd_dpb_LBB3_44:
        add rdx, 48
        jmp avc_h264bsd_dpb_LBB3_38
avc_h264bsd_dpb_LBB3_45:
        mov r15d, r13d
        mov r13d, r9d
        sub r9d, dword[rax + 4]
        mov rdi, rbx
        mov esi, r9d
        push 1
        pop rdx
        call avc_h264bsd_dpb_FindDpbPic
        test eax, eax
        js avc_h264bsd_dpb_LBB3_66
        mov rcx, qword[rbx]
        mov eax, eax
        imul rax, rax, 48
        and dword[rcx + rax + 28], 0
        dec dword[rbx + 56]
        cmp dword[rcx + rax + 32], 0
        jne avc_h264bsd_dpb_LBB3_48
        dec dword[rbx + 60]
avc_h264bsd_dpb_LBB3_48:
        mov r9d, r13d
avc_h264bsd_dpb_LBB3_49:
        mov r13d, r15d
        mov r15d, dword[rbp + 16]
        jmp avc_h264bsd_dpb_LBB3_60
avc_h264bsd_dpb_LBB3_50:
        mov edx, dword[rbx + 56]
        jmp avc_h264bsd_dpb_LBB3_58
avc_h264bsd_dpb_LBB3_51:
        and dword[rsi + rcx + 28], 0
        dec dword[rbx + 56]
        cmp dword[rsi + rcx + 32], 0
        jne avc_h264bsd_dpb_LBB3_53
        dec dword[rbx + 60]
avc_h264bsd_dpb_LBB3_53:
        mov dword[rbp - 48], r9d
        sub r9d, eax
        mov rdi, rbx
        mov esi, r9d
        push 1
        pop rdx
        call avc_h264bsd_dpb_FindDpbPic
        test eax, eax
        js avc_h264bsd_dpb_LBB3_68
        mov rcx, qword[rbx]
        mov eax, eax
        imul rax, rax, 48
        cmp dword[rcx + rax + 28], 2
        mov esi, dword[rbp - 44]
        jb avc_h264bsd_dpb_LBB3_69
        add rax, rcx
        add rax, 28
        mov dword[rax], 3
        mov dword[rax - 12], r13d
        mov r13d, r15d
        mov r15d, dword[rbp + 16]
        mov r9d, dword[rbp - 48]
        jmp avc_h264bsd_dpb_LBB3_60
avc_h264bsd_dpb_LBB3_56:
        and dword[rdi + rsi + 28], 0
        mov edx, dword[rbx + 56]
        dec edx
        mov dword[rbx + 56], edx
        cmp dword[rdi + rsi + 32], 0
        jne avc_h264bsd_dpb_LBB3_58
        dec dword[rbx + 60]
avc_h264bsd_dpb_LBB3_58:
        mov esi, dword[rbp - 44]
        cmp edx, ecx
        jae avc_h264bsd_dpb_LBB3_64
        mov rcx, qword[rbx + 16]
        mov dword[rcx + 20], r9d
        mov dword[rcx + 16], eax
        mov eax, dword[rbp - 52]
        mov dword[rcx + 24], eax
        mov dword[rcx + 28], 3
        xor eax, eax
        cmp dword[rbx + 72], 0
        sete al
        mov dword[rcx + 32], eax
        inc edx
        mov dword[rbx + 56], edx
        inc dword[rbx + 60]
        push 1
        pop rax
        mov dword[rbp - 56], eax
avc_h264bsd_dpb_LBB3_60:
        inc r14d
        jmp avc_h264bsd_dpb_LBB3_12
avc_h264bsd_dpb_LBB3_61:
        mov rdi, rbx
        mov r12d, r9d
        call avc_h264bsd_dpb_SlidingWindowRefPicMarking
        mov r9d, r12d
        mov esi, dword[rbp - 44]
        mov r12d, eax
        mov rax, qword[rbx + 16]
        jmp avc_h264bsd_dpb_LBB3_74
avc_h264bsd_dpb_LBB3_62:
        test ecx, ecx
        push 1
        pop r12
        jne avc_h264bsd_dpb_LBB3_73
        mov r12d, ecx
        jmp avc_h264bsd_dpb_LBB3_73
avc_h264bsd_dpb_LBB3_64:
        push 1
        pop r12
        jmp avc_h264bsd_dpb_LBB3_73
avc_h264bsd_dpb_LBB3_65:
        push 1
        pop r12
        mov esi, dword[rbp - 44]
        mov r9d, r14d
        jmp avc_h264bsd_dpb_LBB3_67
avc_h264bsd_dpb_LBB3_66:
        push 1
        pop r12
        mov esi, dword[rbp - 44]
        mov r9d, r13d
avc_h264bsd_dpb_LBB3_67:
        mov r13d, r15d
        mov r15d, dword[rbp + 16]
        jmp avc_h264bsd_dpb_LBB3_73
avc_h264bsd_dpb_LBB3_68:
        mov r13d, r15d
        mov r15d, dword[rbp + 16]
        push 1
        pop r12
        mov esi, dword[rbp - 44]
        jmp avc_h264bsd_dpb_LBB3_70
avc_h264bsd_dpb_LBB3_69:
        mov r13d, r15d
        mov r15d, dword[rbp + 16]
        push 1
        pop r12
avc_h264bsd_dpb_LBB3_70:
        mov r9d, dword[rbp - 48]
        jmp avc_h264bsd_dpb_LBB3_73
avc_h264bsd_dpb_LBB3_71:
        mov r13d, r15d
        mov r15d, dword[rbp + 16]
avc_h264bsd_dpb_LBB3_72:
        push 1
        pop r12
        mov esi, dword[rbp - 44]
avc_h264bsd_dpb_LBB3_73:
        mov rax, qword[rbx + 16]
        cmp dword[rbp - 56], 0
        mov r14d, dword[rbp - 60]
        jne avc_h264bsd_dpb_LBB3_77
avc_h264bsd_dpb_LBB3_74:
        mov ecx, dword[rbx + 56]
        cmp ecx, dword[rbx + 40]
        jae avc_h264bsd_dpb_LBB3_76
        mov dword[rax + 20], r9d
        mov dword[rax + 16], r9d
        mov edx, dword[rbp - 52]
        mov dword[rax + 24], edx
        mov dword[rax + 28], 2
        mov dword[rax + 32], esi
        inc dword[rbx + 60]
        inc ecx
        mov dword[rbx + 56], ecx
        jmp avc_h264bsd_dpb_LBB3_77
avc_h264bsd_dpb_LBB3_76:
        push 1
        pop r12
avc_h264bsd_dpb_LBB3_77:
        mov dword[rax + 44], r14d
        mov dword[rax + 36], r15d
        mov dword[rax + 40], r13d
        cmp dword[rbx + 72], 0
        je avc_h264bsd_dpb_LBB3_80
        mov rax, qword[rax]
        mov rcx, qword[rbx + 24]
        mov edx, dword[rbx + 32]
        imul rsi, rdx, 24
        mov qword[rcx + rsi], rax
        mov dword[rcx + rsi + 16], r14d
        mov dword[rcx + rsi + 8], r15d
        mov dword[rcx + rsi + 12], r13d
        lea eax, [rdx + 1]
        mov dword[rbx + 32], eax
        mov esi, dword[rbx + 44]
        jmp avc_h264bsd_dpb_LBB3_81
avc_h264bsd_dpb_LBB3_79:
        mov rdi, rbx
        call avc_h264bsd_dpb_OutputPicture
avc_h264bsd_dpb_LBB3_80:
        mov esi, dword[rbx + 44]
        cmp dword[rbx + 60], esi
        ja avc_h264bsd_dpb_LBB3_79
avc_h264bsd_dpb_LBB3_81:
        mov rdi, qword[rbx]
        inc esi
        call avc_h264bsd_dpb_ShellSort
avc_h264bsd_dpb_LBB3_82:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_dpb_Mmcop5:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rdi]
        xor ecx, ecx
avc_h264bsd_dpb_LBB4_1:
        cmp rcx, 768
        je avc_h264bsd_dpb_LBB4_6
        cmp dword[rax + rcx + 28], 0
        je avc_h264bsd_dpb_LBB4_5
        and dword[rax + rcx + 28], 0
        cmp dword[rax + rcx + 32], 0
        jne avc_h264bsd_dpb_LBB4_5
        dec dword[rbx + 60]
avc_h264bsd_dpb_LBB4_5:
        add rcx, 48
        jmp avc_h264bsd_dpb_LBB4_1
avc_h264bsd_dpb_LBB4_6:
        mov rdi, rbx
        call avc_h264bsd_dpb_OutputPicture
        test eax, eax
        je avc_h264bsd_dpb_LBB4_6
        mov qword[rbx + 52], 65535
        and dword[rbx + 64], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
avc_h264bsd_dpb_SlidingWindowRefPicMarking:
        mov ecx, dword[rdi + 56]
        xor eax, eax
        cmp ecx, dword[rdi + 40]
        jb avc_h264bsd_dpb_LBB5_13
        push rbp
        mov rbp, rsp
        xor edx, edx
        push -1
        pop rax
        push 28
        pop rsi
        xor r8d, r8d
avc_h264bsd_dpb_LBB5_2:
        cmp rcx, rdx
        je avc_h264bsd_dpb_LBB5_8
        mov r9, qword[rdi]
        mov r10d, dword[r9 + rsi]
        dec r10d
        cmp r10d, 1
        ja avc_h264bsd_dpb_LBB5_7
        mov r9d, dword[r9 + rsi - 12]
        cmp r9d, r8d
        setl r10b
        cmp eax, -1
        sete r11b
        or r11b, r10b
        mov r10d, edx
        jne avc_h264bsd_dpb_LBB5_6
        mov r10d, eax
        mov r9d, r8d
avc_h264bsd_dpb_LBB5_6:
        mov eax, r10d
        mov r8d, r9d
avc_h264bsd_dpb_LBB5_7:
        inc rdx
        add rsi, 48
        jmp avc_h264bsd_dpb_LBB5_2
avc_h264bsd_dpb_LBB5_8:
        test eax, eax
        js avc_h264bsd_dpb_LBB5_9
        mov rdx, qword[rdi]
        mov eax, eax
        imul rsi, rax, 48
        and dword[rdx + rsi + 28], 0
        dec ecx
        mov dword[rdi + 56], ecx
        xor eax, eax
        cmp dword[rdx + rsi + 32], 0
        jne avc_h264bsd_dpb_LBB5_12
        dec dword[rdi + 60]
        jmp avc_h264bsd_dpb_LBB5_12
avc_h264bsd_dpb_LBB5_9:
        push 1
        pop rax
avc_h264bsd_dpb_LBB5_12:
        pop rbp
avc_h264bsd_dpb_LBB5_13:
        ret
avc_h264bsd_dpb_OutputPicture:
        push 1
        pop rax
        cmp dword[rdi + 72], 0
        je avc_h264bsd_dpb_LBB6_1
        ret
avc_h264bsd_dpb_LBB6_1:
        push rbp
        mov rbp, rsp
        mov edx, dword[rdi + 44]
        mov rsi, qword[rdi]
        inc edx
        mov r8d, 2147483647
        xor ecx, ecx
avc_h264bsd_dpb_LBB6_2:
        sub rdx, 1
        jb avc_h264bsd_dpb_LBB6_6
        cmp dword[rsi + 32], 0
        je avc_h264bsd_dpb_LBB6_5
        mov r9d, dword[rsi + 24]
        cmp r9d, r8d
        cmovl r8d, r9d
        cmovl rcx, rsi
avc_h264bsd_dpb_LBB6_5:
        add rsi, 48
        jmp avc_h264bsd_dpb_LBB6_2
avc_h264bsd_dpb_LBB6_6:
        test rcx, rcx
        je avc_h264bsd_dpb_LBB6_9
        mov rax, qword[rcx]
        mov rdx, qword[rdi + 24]
        mov esi, dword[rdi + 32]
        imul r8, rsi, 24
        mov qword[rdx + r8], rax
        mov eax, dword[rcx + 44]
        mov dword[rdx + r8 + 16], eax
        mov rax, qword[rcx + 36]
        mov qword[rdx + r8 + 8], rax
        lea eax, [rsi + 1]
        mov dword[rdi + 32], eax
        and dword[rcx + 32], 0
        xor eax, eax
        cmp dword[rcx + 28], 0
        jne avc_h264bsd_dpb_LBB6_9
        dec dword[rdi + 60]
avc_h264bsd_dpb_LBB6_9:
        pop rbp
        ret
avc_h264bsd_dpb_ShellSort:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov eax, esi
        mov qword[rbp - 64], rax
        push 7
        pop rcx
avc_h264bsd_dpb_LBB7_1:
        test ecx, ecx
        je avc_h264bsd_dpb_LBB7_19
        mov edx, ecx
        mov rax, rdx
        neg rax
        xor esi, esi
        imul r8, rax, 48
avc_h264bsd_dpb_LBB7_3:
        cmp rdx, qword[rbp - 64]
        jae avc_h264bsd_dpb_LBB7_18
        imul rax, rdx, 48
        movups xmm0, dqword[rdi + rax]
        movaps dqword[rbp - 80], xmm0
        mov r9d, dword[rdi + rax + 16]
        mov r10, qword[rdi + rax + 20]
        mov r11d, dword[rdi + rax + 28]
        mov ebx, dword[rdi + rax + 32]
        mov r14d, dword[rdi + rax + 44]
        mov dword[rbp - 48], r14d
        mov rax, qword[rdi + rax + 36]
        mov qword[rbp - 56], rax
        mov r14d, esi
avc_h264bsd_dpb_LBB7_5:
        mov r12d, ecx
        add r12d, r14d
        jb avc_h264bsd_dpb_LBB7_14
        imul r15, r12, 48
        add r15, rdi
        lea r13, [r15 + r8]
        mov eax, dword[r8 + r15 + 28]
        test eax, eax
        je avc_h264bsd_dpb_LBB7_7
        test r11d, r11d
        je avc_h264bsd_dpb_LBB7_14
        cmp eax, 2
        ja avc_h264bsd_dpb_LBB7_15
        cmp r11d, 2
        ja avc_h264bsd_dpb_LBB7_14
        cmp dword[r13 + 16], r9d
        jge avc_h264bsd_dpb_LBB7_14
        jmp avc_h264bsd_dpb_LBB7_17
avc_h264bsd_dpb_LBB7_7:
        test r11d, r11d
        jne avc_h264bsd_dpb_LBB7_17
        cmp dword[r13 + 32], 0
        jne avc_h264bsd_dpb_LBB7_14
        test ebx, ebx
        je avc_h264bsd_dpb_LBB7_14
        jmp avc_h264bsd_dpb_LBB7_17
avc_h264bsd_dpb_LBB7_15:
        cmp r11d, 3
        jb avc_h264bsd_dpb_LBB7_17
        cmp dword[r13 + 16], r9d
        jle avc_h264bsd_dpb_LBB7_14
avc_h264bsd_dpb_LBB7_17:
        mov eax, r14d
        imul rax, rax, 48
        movups xmm0, dqword[rdi + rax]
        movups xmm1, dqword[rdi + rax + 16]
        movups xmm2, dqword[rdi + rax + 32]
        movups dqword[r15 + 32], xmm2
        movups dqword[r15 + 16], xmm1
        movups dqword[r15], xmm0
        sub r14d, ecx
        jmp avc_h264bsd_dpb_LBB7_5
avc_h264bsd_dpb_LBB7_14:
        imul rax, r12, 48
        movaps xmm0, dqword[rbp - 80]
        movups dqword[rdi + rax], xmm0
        mov dword[rdi + rax + 16], r9d
        mov qword[rdi + rax + 20], r10
        mov dword[rdi + rax + 28], r11d
        mov dword[rdi + rax + 32], ebx
        mov r9, qword[rbp - 56]
        mov qword[rdi + rax + 36], r9
        mov r9d, dword[rbp - 48]
        mov dword[rdi + rax + 44], r9d
        inc rdx
        inc esi
        jmp avc_h264bsd_dpb_LBB7_3
avc_h264bsd_dpb_LBB7_18:
        shr ecx, 1
        jmp avc_h264bsd_dpb_LBB7_1
avc_h264bsd_dpb_LBB7_19:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdGetRefPicData:
        cmp esi, 16
        jbe avc_h264bsd_dpb_LBB8_3
        xor eax, eax
        ret
avc_h264bsd_dpb_LBB8_3:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 8]
        mov ecx, esi
        mov rax, qword[rax + 8*rcx]
        test rax, rax
        je avc_h264bsd_dpb_LBB8_4
        cmp dword[rax + 28], 2
        jb avc_h264bsd_dpb_LBB8_4
        mov rax, qword[rax]
        jmp avc_h264bsd_dpb_LBB8_7
avc_h264bsd_dpb_LBB8_4:
        xor eax, eax
avc_h264bsd_dpb_LBB8_7:
        pop rbp
        ret
h264bsdAllocateDpbImage:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov ecx, dword[rdi + 44]
        imul rcx, rcx, 48
        lea rdx, [rax + rcx]
        mov qword[rdi + 16], rdx
        mov rax, qword[rax + rcx]
        pop rbp
        ret
        align 16
avc_h264bsd_dpb_LCPI10_0:
        dd 65535
        dd 0
        dd 0
        dd 0
        align 4
avc_h264bsd_dpb_LCPI10_1:
        dd 65535
h264bsdInitDpb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, esi
        mov rbx, rdi
        cmp ecx, 1
        adc ecx, 0
        mov dword[rdi + 40], ecx
        test r9d, r9d
        cmove ecx, edx
        mov dword[rdi + 44], ecx
        mov dword[rdi + 48], r8d
        mov dword[rdi + 72], r9d
        movss xmm0, dword[avc_h264bsd_dpb_LCPI10_1]
        movups dqword[rdi + 52], xmm0
        mov edi, 816
        call fplay_avc_alloc
        mov qword[rbx], rax
        mov r14d, 65535
        test rax, rax
        je avc_h264bsd_dpb_LBB10_8
        xor r12d, r12d
        mov edx, 816
        mov rdi, rax
        xor esi, esi
        call memset
        imul r15d, r15d, 384
        or r15d, 47
        push 8
        pop r13
avc_h264bsd_dpb_LBB10_2:
        mov eax, dword[rbx + 44]
        inc eax
        cmp r12, rax
        jae avc_h264bsd_dpb_LBB10_5
        mov rdi, r15
        call fplay_avc_alloc
        mov rcx, qword[rbx]
        mov qword[rcx + r13], rax
        test rax, rax
        je avc_h264bsd_dpb_LBB10_8
        mov edx, eax
        neg edx
        and edx, 15
        add rdx, rax
        mov qword[rcx + r13 - 8], rdx
        inc r12
        add r13, 48
        jmp avc_h264bsd_dpb_LBB10_2
avc_h264bsd_dpb_LBB10_5:
        mov edi, 136
        call fplay_avc_alloc
        mov qword[rbx + 8], rax
        mov eax, dword[rbx + 44]
        inc eax
        imul rdi, rax, 24
        call fplay_avc_alloc
        mov qword[rbx + 24], rax
        mov rdi, qword[rbx + 8]
        test rdi, rdi
        je avc_h264bsd_dpb_LBB10_8
        test rax, rax
        je avc_h264bsd_dpb_LBB10_8
        xor r14d, r14d
        mov edx, 136
        xor esi, esi
        call memset
        and qword[rbx + 32], 0
avc_h264bsd_dpb_LBB10_8:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdResetDpb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r9d
        mov r14d, r8d
        mov r15d, ecx
        mov r12d, edx
        mov r13d, esi
        mov rbx, rdi
        call h264bsdFreeDpb
        mov rdi, rbx
        mov esi, r13d
        mov edx, r12d
        mov ecx, r15d
        mov r8d, r14d
        mov r9d, dword[rbp - 44]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp h264bsdInitDpb
h264bsdFreeDpb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi]
        test rdi, rdi
        je avc_h264bsd_dpb_LBB12_1
        push 8
        pop r14
        xor r15d, r15d
avc_h264bsd_dpb_LBB12_4:
        mov eax, dword[rbx + 44]
        inc eax
        cmp r15, rax
        jae avc_h264bsd_dpb_LBB12_2
        mov rdi, qword[rdi + r14]
        call fplay_avc_free
        mov rdi, qword[rbx]
        and qword[rdi + r14], 0
        inc r15
        add r14, 48
        jmp avc_h264bsd_dpb_LBB12_4
avc_h264bsd_dpb_LBB12_1:
        xor edi, edi
avc_h264bsd_dpb_LBB12_2:
        call fplay_avc_free
        and qword[rbx], 0
        mov rdi, qword[rbx + 8]
        call fplay_avc_free
        and qword[rbx + 8], 0
        mov rdi, qword[rbx + 24]
        call fplay_avc_free
        and qword[rbx + 24], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
h264bsdInitRefPicList:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 56]
        xor ecx, ecx
        xor edx, edx
avc_h264bsd_dpb_LBB13_1:
        cmp rdx, rax
        jae avc_h264bsd_dpb_LBB13_3
        mov rsi, qword[rdi]
        add rsi, rcx
        mov r8, qword[rdi + 8]
        mov qword[r8 + 8*rdx], rsi
        inc rdx
        add rcx, 48
        jmp avc_h264bsd_dpb_LBB13_1
avc_h264bsd_dpb_LBB13_3:
        pop rbp
        ret
h264bsdCheckGapsInFrameNum:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        and qword[rdi + 32], 0
        test ecx, ecx
        je avc_h264bsd_dpb_LBB14_23
        mov r8d, edx
        mov r14d, esi
        mov rbx, rdi
        mov ecx, dword[rdi + 64]
        cmp esi, ecx
        jne avc_h264bsd_dpb_LBB14_2
        xor r12d, r12d
        test r8d, r8d
        setne r12b
        jmp avc_h264bsd_dpb_LBB14_24
avc_h264bsd_dpb_LBB14_2:
        lea eax, [rcx + 1]
        xor edx, edx
        div dword[rbx + 48]
        cmp r14d, edx
        jne avc_h264bsd_dpb_LBB14_3
        test r8d, r8d
        je avc_h264bsd_dpb_LBB14_20
        jmp avc_h264bsd_dpb_LBB14_22
avc_h264bsd_dpb_LBB14_3:
        mov r13d, edx
        mov dword[rbp - 44], r8d
        mov rax, qword[rbx]
        mov ecx, dword[rbx + 44]
        imul rcx, rcx, 48
        mov rax, qword[rax + rcx]
        mov qword[rbp - 56], rax
        push 1
        pop r12
        mov r15, 4294967296
avc_h264bsd_dpb_LBB14_4:
        mov rdi, rbx
        mov esi, r13d
        call avc_h264bsd_dpb_SetPicNums
        mov rdi, rbx
        call avc_h264bsd_dpb_SlidingWindowRefPicMarking
        test eax, eax
        jne avc_h264bsd_dpb_LBB14_24
        jmp avc_h264bsd_dpb_LBB14_5
avc_h264bsd_dpb_LBB14_6:
        mov rdi, rbx
        call avc_h264bsd_dpb_OutputPicture
avc_h264bsd_dpb_LBB14_5:
        mov eax, dword[rbx + 44]
        mov ecx, dword[rbx + 60]
        cmp ecx, eax
        jae avc_h264bsd_dpb_LBB14_6
        mov rdi, qword[rbx]
        imul rdx, rax, 48
        mov dword[rdi + rdx + 20], r13d
        mov dword[rdi + rdx + 16], r13d
        mov qword[rdi + rdx + 24], r15
        and dword[rdi + rdx + 32], 0
        inc ecx
        mov dword[rbx + 60], ecx
        inc dword[rbx + 56]
        lea esi, [rax + 1]
        call avc_h264bsd_dpb_ShellSort
        inc r13d
        mov eax, r13d
        xor edx, edx
        div dword[rbx + 48]
        mov r13d, edx
        cmp edx, r14d
        jne avc_h264bsd_dpb_LBB14_4
        mov r8d, dword[rbx + 32]
        test r8, r8
        mov r11, qword[rbp - 56]
        je avc_h264bsd_dpb_LBB14_16
        mov rax, qword[rbx]
        mov rdi, qword[rbx + 24]
        mov ecx, dword[rbx + 44]
        imul rdx, rcx, 48
        lea rcx, [rax + rdx]
        mov rsi, qword[rax + rdx]
        imul r8, r8, 24
        add r8, 24
        xor r9d, r9d
avc_h264bsd_dpb_LBB14_10:
        lea r10, [r9 + 24]
        cmp r8, r10
        je avc_h264bsd_dpb_LBB14_16
        cmp qword[rdi + r9], rsi
        mov r9, r10
        jne avc_h264bsd_dpb_LBB14_10
        push -48
        pop rdi
avc_h264bsd_dpb_LBB14_13:
        lea r8, [rdi + 48]
        cmp rdx, r8
        je avc_h264bsd_dpb_LBB14_16
        cmp qword[rax + rdi + 48], r11
        mov rdi, r8
        jne avc_h264bsd_dpb_LBB14_13
        mov qword[rax + r8], rsi
        mov qword[rcx], r11
avc_h264bsd_dpb_LBB14_16:
        cmp dword[rbp - 44], 0
        jne avc_h264bsd_dpb_LBB14_22
        mov ecx, dword[rbx + 64]
avc_h264bsd_dpb_LBB14_20:
        cmp r14d, ecx
        je avc_h264bsd_dpb_LBB14_23
        mov ecx, dword[rbx + 48]
        lea eax, [r14 + rcx]
        dec eax
        xor edx, edx
        div ecx
        mov r14d, edx
avc_h264bsd_dpb_LBB14_22:
        mov dword[rbx + 64], r14d
avc_h264bsd_dpb_LBB14_23:
        xor r12d, r12d
avc_h264bsd_dpb_LBB14_24:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdDpbOutputPicture:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 36]
        cmp eax, dword[rdi + 32]
        jae avc_h264bsd_dpb_LBB15_1
        lea ecx, [rax + 1]
        mov dword[rdi + 36], ecx
        imul rax, rax, 24
        add rax, qword[rdi + 24]
        jmp avc_h264bsd_dpb_LBB15_3
avc_h264bsd_dpb_LBB15_1:
        xor eax, eax
avc_h264bsd_dpb_LBB15_3:
        pop rbp
        ret
h264bsdFlushDpb:
        cmp qword[rdi], 0
        je avc_h264bsd_dpb_LBB16_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov dword[rdi + 76], 1
avc_h264bsd_dpb_LBB16_2:
        mov rdi, rbx
        call avc_h264bsd_dpb_OutputPicture
        test eax, eax
        je avc_h264bsd_dpb_LBB16_2
        add rsp, 8
        pop rbx
        pop rbp
avc_h264bsd_dpb_LBB16_4:
        ret
; Generated native x86-64 assembly.
h264bsdWriteMacroblock:
        push rbp
        mov rbp, rsp
        mov r9d, dword[rdi + 8]
        mov rdx, qword[rdi + 16]
        mov rcx, qword[rdi + 24]
        mov rax, qword[rdi + 32]
        lea r8d, [4*r9 - 4]
        mov edi, r9d
        shl edi, 2
        push 16
        pop r9
avc_h264bsd_image_LBB0_1:
        sub r9d, 1
        jb avc_h264bsd_image_LBB0_3
        mov r10, qword[rsi]
        mov qword[rdx], r10
        mov r10, qword[rsi + 8]
        add rsi, 16
        mov qword[rdx + 8], r10
        lea rdx, [rdx + 4*r8]
        add rdx, 16
        jmp avc_h264bsd_image_LBB0_1
avc_h264bsd_image_LBB0_3:
        shr edi, 1
        add edi, -2
        lea rdx, [4*rdi + 8]
        xor edi, edi
avc_h264bsd_image_LBB0_4:
        cmp edi, 64
        je avc_h264bsd_image_LBB0_5
        mov r8, qword[rsi + rdi]
        mov qword[rcx], r8
        add rdi, 8
        add rcx, rdx
        jmp avc_h264bsd_image_LBB0_4
avc_h264bsd_image_LBB0_5:
        add rsi, rdi
        xor ecx, ecx
avc_h264bsd_image_LBB0_6:
        cmp ecx, 8
        je avc_h264bsd_image_LBB0_8
        mov rdi, qword[rsi + 8*rcx]
        mov qword[rax], rdi
        inc rcx
        add rax, rdx
        jmp avc_h264bsd_image_LBB0_6
avc_h264bsd_image_LBB0_8:
        pop rbp
        ret
h264bsdWriteOutputBlocks:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r10, rcx
        mov qword[rbp - 56], rdx
        mov r8d, dword[rdi + 8]
        mov eax, dword[rdi + 12]
        mov qword[rbp - 80], rax
        xor r9d, r9d
        mov eax, esi
        xor edx, edx
        div r8d
        mov rcx, qword[rdi]
        sub esi, edx
        mov qword[rbp - 72], rsi
        mov eax, esi
        shl eax, 8
        mov qword[rbp - 48], rdx
        mov r12d, edx
        shl r12d, 4
        mov qword[rbp - 64], rcx
        add r12, rcx
        add r12, rax
        mov edx, r8d
        mov r13d, r8d
        shl r13d, 4
        mov edi, r13d
        shr edi, 2
        shl edi, 2
        lea r11, [h264bsdClip]
        mov rcx, r10
avc_h264bsd_image_LBB1_1:
        cmp r9, 16
        je avc_h264bsd_image_LBB1_8
        lea rax, [h264bsdBlockX]
        mov r14d, dword[rax + 4*r9]
        lea rax, [h264bsdBlockY]
        mov esi, dword[rax + 4*r9]
        mov r15, r9
        shl r15, 6
        mov eax, r13d
        imul eax, esi
        mov ebx, esi
        shl ebx, 4
        mov rsi, qword[rbp - 56]
        add rsi, r14
        add rbx, rsi
        add r14, r12
        add r14, rax
        cmp dword[r10 + r15], 16777215
        jne avc_h264bsd_image_LBB1_3
        mov eax, dword[rbx]
        mov esi, dword[rbx + 16]
        mov dword[r14], eax
        mov dword[r14 + rdi], esi
        add r14, rdi
        mov eax, dword[rbx + 32]
        mov esi, dword[rbx + 48]
        mov dword[rdi + r14], eax
        add r14, rdi
        mov dword[rdi + r14], esi
avc_h264bsd_image_LBB1_7:
        inc r9
        add rcx, 64
        jmp avc_h264bsd_image_LBB1_1
avc_h264bsd_image_LBB1_3:
        xor esi, esi
avc_h264bsd_image_LBB1_4:
        cmp esi, 64
        je avc_h264bsd_image_LBB1_7
        movzx eax, byte[rbx + rsi]
        movsxd r15, dword[rcx + rsi]
        movzx r8d, byte[rbx + rsi + 1]
        add r15, rax
        mov al, byte[r11 + r15 + 512]
        movsxd r15, dword[rcx + rsi + 4]
        mov byte[r14], al
        add r15, r8
        mov al, byte[r11 + r15 + 512]
        movzx r8d, byte[rbx + rsi + 2]
        movsxd r15, dword[rcx + rsi + 8]
        mov byte[r14 + 1], al
        add r15, r8
        mov al, byte[r11 + r15 + 512]
        movzx r8d, byte[rbx + rsi + 3]
        movsxd r15, dword[rcx + rsi + 12]
        mov byte[r14 + 2], al
        add r15, r8
        mov al, byte[r11 + r15 + 512]
        mov byte[r14 + 3], al
        add r14, r13
        add rsi, 16
        jmp avc_h264bsd_image_LBB1_4
avc_h264bsd_image_LBB1_8:
        mov rcx, qword[rbp - 80]
        imul ecx, edx
        mov eax, ecx
        shl eax, 8
        mov rsi, qword[rbp - 64]
        add rsi, rax
        mov rdx, qword[rbp - 72]
        shl edx, 6
        mov rax, qword[rbp - 48]
        shl eax, 3
        add rax, rdx
        add rax, rsi
        mov qword[rbp - 48], rax
        shl ecx, 6
        mov rdx, rcx
        mov esi, r13d
        shr esi, 1
        shr r13d, 3
        lea rbx, [r10 + 1024]
        push 16
        pop r14
        shl r13d, 2
avc_h264bsd_image_LBB1_9:
        cmp r14, 24
        je avc_h264bsd_image_LBB1_16
        mov eax, r14d
        and eax, 3
        shl eax, 2
        lea rcx, [h264bsdBlockX]
        mov edi, dword[rcx + rax]
        lea rcx, [h264bsdBlockY]
        mov eax, dword[rcx + rax]
        mov r12, r14
        shl r12, 6
        xor ecx, ecx
        cmp r14, 20
        mov r8d, 0
        cmovae r8, rdx
        setae cl
        shl ecx, 6
        add rcx, qword[rbp - 56]
        lea r9d, [rdi + 8*rax]
        lea r15, [r9 + rcx]
        add r15, 256
        mov ecx, esi
        imul ecx, eax
        add ecx, edi
        add r8, qword[rbp - 48]
        add rcx, r8
        cmp dword[r10 + r12], 16777215
        jne avc_h264bsd_image_LBB1_11
        mov eax, dword[r15]
        mov edi, dword[r15 + 8]
        mov dword[rcx], eax
        mov dword[rcx + r13], edi
        add rcx, r13
        mov eax, dword[r15 + 16]
        mov edi, dword[r15 + 24]
        mov dword[r13 + rcx], eax
        add rcx, r13
        mov dword[r13 + rcx], edi
avc_h264bsd_image_LBB1_15:
        inc r14
        add rbx, 64
        jmp avc_h264bsd_image_LBB1_9
avc_h264bsd_image_LBB1_11:
        xor r12d, r12d
avc_h264bsd_image_LBB1_12:
        cmp r12d, 32
        je avc_h264bsd_image_LBB1_15
        movzx eax, byte[r15 + r12]
        movsxd rdi, dword[rbx + 2*r12]
        movzx r8d, byte[r15 + r12 + 1]
        add rdi, rax
        mov al, byte[r11 + rdi + 512]
        movsxd rdi, dword[rbx + 2*r12 + 4]
        mov byte[rcx], al
        add rdi, r8
        mov al, byte[r11 + rdi + 512]
        movzx edi, byte[r15 + r12 + 2]
        movsxd r8, dword[rbx + 2*r12 + 8]
        mov byte[rcx + 1], al
        add r8, rdi
        mov al, byte[r11 + r8 + 512]
        movzx edi, byte[r15 + r12 + 3]
        movsxd r8, dword[rbx + 2*r12 + 12]
        mov byte[rcx + 2], al
        add r8, rdi
        mov al, byte[r11 + r8 + 512]
        mov byte[rcx + 3], al
        add rcx, rsi
        add r12, 8
        jmp avc_h264bsd_image_LBB1_12
avc_h264bsd_image_LBB1_16:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
h264bsdInterPrediction:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov qword[rbp - 120], r9
        mov eax, ecx
        mov r15, rdx
        mov r13, rsi
        mov rcx, qword[r8 + 8]
        mov dword[rbp - 192], eax
        xor edx, edx
        mov qword[rbp - 200], r8
        div dword[r8 + 8]
        shl eax, 4
        mov dword[rbp - 48], eax
        shl edx, 4
        mov dword[rbp - 44], edx
        mov qword[rbp - 296], rcx
        mov ecx, dword[rdi]
        mov r12, -4294967296
        cmp ecx, 2
        mov qword[rbp - 112], rdi
        mov qword[rbp - 168], r15
        jb avc_h264bsd_inter_prediction_LBB0_9
        mov qword[rbp - 152], r13
        je avc_h264bsd_inter_prediction_LBB0_39
        cmp ecx, 3
        jne avc_h264bsd_inter_prediction_LBB0_114
        push -1
        pop rax
        movzx r15d, word[r13 + 160]
        movzx r8d, word[r13 + 162]
        mov edx, dword[r13 + 144]
        mov ecx, dword[rdi + 4]
        mov r9, qword[rdi + 224]
        mov qword[rbp - 96], r12
        and dword[rbp - 88], 0
        test r9, r9
        je avc_h264bsd_inter_prediction_LBB0_7
        cmp ecx, dword[r9 + 4]
        jne avc_h264bsd_inter_prediction_LBB0_7
        mov esi, dword[r9]
        mov dword[rbp - 96], 1
        cmp esi, 5
        ja avc_h264bsd_inter_prediction_LBB0_7
        mov eax, dword[r9 + 104]
        mov esi, dword[r9 + 172]
        mov dword[rbp - 92], eax
        mov dword[rbp - 88], esi
avc_h264bsd_inter_prediction_LBB0_7:
        cmp eax, edx
        jne avc_h264bsd_inter_prediction_LBB0_77
        mov ebx, edx
        mov r13d, dword[rbp - 88]
        mov dword[rbp - 100], r13d
        mov r14d, r13d
        shr r14d, 16
        jmp avc_h264bsd_inter_prediction_LBB0_89
avc_h264bsd_inter_prediction_LBB0_9:
        mov edx, dword[r13 + 144]
        mov eax, dword[rdi + 4]
        mov r9, qword[rdi + 224]
        mov qword[rbp - 96], r12
        and dword[rbp - 88], 0
        test r9, r9
        je avc_h264bsd_inter_prediction_LBB0_10
        cmp eax, dword[r9 + 4]
        jne avc_h264bsd_inter_prediction_LBB0_10
        mov r8d, dword[r9]
        mov dword[rbp - 96], 1
        mov sil, 1
        cmp r8d, 5
        ja avc_h264bsd_inter_prediction_LBB0_13
        mov r8d, dword[r9 + 104]
        mov r9d, dword[r9 + 172]
        mov dword[rbp - 92], r8d
        mov dword[rbp - 88], r9d
        test r8d, r8d
        sete r11b
        jmp avc_h264bsd_inter_prediction_LBB0_15
avc_h264bsd_inter_prediction_LBB0_10:
        xor r11d, r11d
        xor esi, esi
avc_h264bsd_inter_prediction_LBB0_15:
        mov r10, qword[rdi + 232]
        mov qword[rbp - 84], r12
        and dword[rbp - 76], 0
        test r10, r10
        je avc_h264bsd_inter_prediction_LBB0_16
        cmp eax, dword[r10 + 4]
        jne avc_h264bsd_inter_prediction_LBB0_16
        mov r9d, dword[r10]
        mov dword[rbp - 84], 1
        mov r8b, 1
        cmp r9d, 5
        ja avc_h264bsd_inter_prediction_LBB0_19
        mov r9d, dword[r10 + 108]
        mov r10d, dword[r10 + 192]
        mov dword[rbp - 80], r9d
        mov dword[rbp - 76], r10d
        test r9d, r9d
        sete r9b
        jmp avc_h264bsd_inter_prediction_LBB0_21
avc_h264bsd_inter_prediction_LBB0_16:
        xor r9d, r9d
        xor r8d, r8d
avc_h264bsd_inter_prediction_LBB0_21:
        test ecx, ecx
        je avc_h264bsd_inter_prediction_LBB0_22
avc_h264bsd_inter_prediction_LBB0_26:
        movzx r15d, word[r13 + 160]
        movzx r12d, word[r13 + 162]
        mov rcx, qword[rdi + 240]
        mov esi, 4294967295
        mov qword[rbp - 68], rsi
        test rcx, rcx
        je avc_h264bsd_inter_prediction_LBB0_30
        cmp eax, dword[rcx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_30
        mov eax, dword[rcx]
        mov dword[rbp - 72], 1
        cmp eax, 5
        ja avc_h264bsd_inter_prediction_LBB0_35
        lea rax, [rcx + 192]
        add rcx, 108
        jmp avc_h264bsd_inter_prediction_LBB0_34
avc_h264bsd_inter_prediction_LBB0_39:
        movzx r15d, word[r13 + 160]
        movzx r8d, word[r13 + 162]
        mov ebx, dword[r13 + 144]
        mov eax, dword[rdi + 4]
        mov rdx, qword[rdi + 232]
        mov qword[rbp - 84], r12
        and dword[rbp - 76], 0
        push -1
        pop rcx
        test rdx, rdx
        je avc_h264bsd_inter_prediction_LBB0_43
        cmp eax, dword[rdx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_43
        mov esi, dword[rdx]
        mov dword[rbp - 84], 1
        cmp esi, 5
        ja avc_h264bsd_inter_prediction_LBB0_43
        mov ecx, dword[rdx + 108]
        mov edx, dword[rdx + 192]
        mov dword[rbp - 80], ecx
        mov dword[rbp - 76], edx
avc_h264bsd_inter_prediction_LBB0_43:
        cmp ecx, ebx
        jne avc_h264bsd_inter_prediction_LBB0_45
        mov r13d, dword[rbp - 76]
        mov dword[rbp - 100], r13d
        mov r14d, r13d
        shr r14d, 16
        jmp avc_h264bsd_inter_prediction_LBB0_59
avc_h264bsd_inter_prediction_LBB0_114:
        lea rax, [r13 + 208]
        mov qword[rbp - 256], rax
        lea rax, [avc_h264bsd_inter_prediction_N_D_SUB_PART]
        mov qword[rbp - 224], rax
        lea rax, [avc_h264bsd_inter_prediction_N_C_SUB_PART]
        mov qword[rbp - 248], rax
        lea rax, [avc_h264bsd_inter_prediction_N_B_SUB_PART]
        mov qword[rbp - 240], rax
        lea rax, [avc_h264bsd_inter_prediction_N_A_SUB_PART]
        mov qword[rbp - 232], rax
        mov qword[rbp - 184], 0
        xor r12d, r12d
avc_h264bsd_inter_prediction_LBB0_115:
        cmp r12, 4
        je avc_h264bsd_inter_prediction_LBB0_116
        mov edi, dword[r13 + 4*r12 + 176]
        call h264bsdNumSubMbPart
        mov r14d, eax
        mov esi, dword[r13 + 4*r12 + 192]
        mov rbx, qword[rbp - 112]
        mov dword[rbx + 4*r12 + 100], esi
        mov rdi, r15
        call h264bsdGetRefPicData
        mov qword[rbx + 8*r12 + 120], rax
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_38
        lea rcx, [4*r12]
        lea rax, [4*r12 + 2]
        mov qword[rbp - 208], rax
        mov edx, r14d
        mov qword[rbp - 216], rcx
        lea eax, [rcx + 3]
        mov dword[rbp - 188], eax
        add rdx, rdx
        mov qword[rbp - 312], rdx
        xor r15d, r15d
        xor esi, esi
        mov qword[rbp - 176], r12
avc_h264bsd_inter_prediction_LBB0_124:
        cmp qword[rbp - 312], r15
        je avc_h264bsd_inter_prediction_LBB0_140
        mov qword[rbp - 264], rsi
        mov rax, qword[rbp - 256]
        movss xmm0, dword[rax + 2*r15]
        movaps dqword[rbp - 144], xmm0
        mov edi, dword[r13 + 4*r12 + 176]
        call h264bsdSubMbPartMode
        mov ecx, dword[r13 + 4*r12 + 192]
        mov dword[rbp - 156], ecx
        mov r12d, eax
        mov r13, r12
        shl r13, 5
        mov rax, qword[rbp - 232]
        lea rbx, [rax + r13]
        mov esi, dword[rbx + 4*r15]
        mov r14, qword[rbp - 112]
        mov rdi, r14
        call h264bsdGetNeighbourMb
        mov edi, dword[r14 + 4]
        movzx ecx, byte[rbx + 4*r15 + 4]
        mov rsi, rax
        lea rdx, [rbp - 96]
        call avc_h264bsd_inter_prediction_GetInterNeighbour
        mov rax, qword[rbp - 240]
        lea rbx, [rax + r13]
        mov esi, dword[rbx + 4*r15]
        mov rdi, r14
        call h264bsdGetNeighbourMb
        mov edi, dword[r14 + 4]
        movzx ecx, byte[rbx + 4*r15 + 4]
        mov rsi, rax
        lea rdx, [rbp - 84]
        call avc_h264bsd_inter_prediction_GetInterNeighbour
        mov rax, qword[rbp - 248]
        lea rbx, [rax + r13]
        mov esi, dword[rbx + 4*r15]
        mov rdi, r14
        call h264bsdGetNeighbourMb
        mov edi, dword[r14 + 4]
        movzx ecx, byte[rbx + 4*r15 + 4]
        mov rsi, rax
        lea rdx, [rbp - 72]
        call avc_h264bsd_inter_prediction_GetInterNeighbour
        cmp dword[rbp - 72], 0
        jne avc_h264bsd_inter_prediction_LBB0_127
        add r13, qword[rbp - 224]
        mov esi, dword[r13 + 4*r15]
        mov rbx, qword[rbp - 112]
        mov rdi, rbx
        call h264bsdGetNeighbourMb
        mov edi, dword[rbx + 4]
        movzx ecx, byte[r13 + 4*r15 + 4]
        mov rsi, rax
        lea rdx, [rbp - 72]
        call avc_h264bsd_inter_prediction_GetInterNeighbour
avc_h264bsd_inter_prediction_LBB0_127:
        lea rdi, [rbp - 100]
        lea rsi, [rbp - 96]
        mov edx, dword[rbp - 156]
        call avc_h264bsd_inter_prediction_GetPredictionMv
        movd xmm0, dword[rbp - 100]
        paddw xmm0, dqword[rbp - 144]
        movd eax, xmm0
        cwde
        add eax, -8192
        cmp eax, -16384
        jb avc_h264bsd_inter_prediction_LBB0_38
        pextrw eax, xmm0, 1
        cwde
        add eax, -2048
        cmp eax, -4096
        jb avc_h264bsd_inter_prediction_LBB0_38
        cmp r12, 3
        je avc_h264bsd_inter_prediction_LBB0_136
        cmp r12d, 1
        mov r13, qword[rbp - 152]
        mov rcx, qword[rbp - 112]
        mov rsi, qword[rbp - 264]
        je avc_h264bsd_inter_prediction_LBB0_134
        cmp r12d, 2
        je avc_h264bsd_inter_prediction_LBB0_135
        test r12d, r12d
        mov r12, qword[rbp - 176]
        jne avc_h264bsd_inter_prediction_LBB0_139
        pshufd xmm1, xmm0, 80
        mov rax, qword[rbp - 216]
        movq qword[rcx + 4*rax + 152], xmm1
        mov rax, qword[rbp - 208]
        movd dword[rcx + 4*rax + 152], xmm0
        mov eax, dword[rbp - 188]
        jmp avc_h264bsd_inter_prediction_LBB0_138
avc_h264bsd_inter_prediction_LBB0_134:
        mov rdx, qword[rbp - 184]
        lea eax, [rdx + r15]
        movd dword[rcx + 4*rax + 152], xmm0
        lea eax, [rdx + r15]
        inc eax
        jmp avc_h264bsd_inter_prediction_LBB0_137
avc_h264bsd_inter_prediction_LBB0_135:
        mov rax, qword[rbp - 184]
        add eax, esi
        movd dword[rcx + 4*rax + 152], xmm0
        mov rax, qword[rbp - 208]
        add eax, esi
        jmp avc_h264bsd_inter_prediction_LBB0_137
avc_h264bsd_inter_prediction_LBB0_136:
        mov rax, qword[rbp - 216]
        mov rsi, qword[rbp - 264]
        add eax, esi
        mov r13, qword[rbp - 152]
        mov rcx, qword[rbp - 112]
avc_h264bsd_inter_prediction_LBB0_137:
        mov r12, qword[rbp - 176]
avc_h264bsd_inter_prediction_LBB0_138:
        mov eax, eax
        movd dword[rcx + 4*rax + 152], xmm0
avc_h264bsd_inter_prediction_LBB0_139:
        inc rsi
        add r15, 2
        jmp avc_h264bsd_inter_prediction_LBB0_124
avc_h264bsd_inter_prediction_LBB0_140:
        inc r12
        mov eax, 128
        add qword[rbp - 224], rax
        add qword[rbp - 184], 4
        add qword[rbp - 248], rax
        add qword[rbp - 240], rax
        add qword[rbp - 232], rax
        add qword[rbp - 256], 16
        mov r15, qword[rbp - 168]
        jmp avc_h264bsd_inter_prediction_LBB0_115
avc_h264bsd_inter_prediction_LBB0_30:
        mov rcx, qword[rdi + 248]
        and dword[rbp - 72], 0
        test rcx, rcx
        je avc_h264bsd_inter_prediction_LBB0_35
        cmp eax, dword[rcx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_35
        mov eax, dword[rcx]
        mov dword[rbp - 72], 1
        cmp eax, 5
        ja avc_h264bsd_inter_prediction_LBB0_35
        lea rax, [rcx + 212]
        add rcx, 112
avc_h264bsd_inter_prediction_LBB0_34:
        mov eax, dword[rax]
        mov ecx, dword[rcx]
        mov dword[rbp - 68], ecx
        mov dword[rbp - 64], eax
avc_h264bsd_inter_prediction_LBB0_35:
        lea r14, [rbp - 100]
        lea rsi, [rbp - 96]
        mov rdi, r14
        mov ebx, edx
        call avc_h264bsd_inter_prediction_GetPredictionMv
        add r15w, word[r14]
        movsx eax, r15w
        add eax, -8192
        cmp eax, -16384
        jb avc_h264bsd_inter_prediction_LBB0_38
        add r12w, word[rbp - 98]
        movsx eax, r12w
        add eax, -2048
        cmp eax, -4096
        jae avc_h264bsd_inter_prediction_LBB0_37
        jmp avc_h264bsd_inter_prediction_LBB0_38
avc_h264bsd_inter_prediction_LBB0_22:
        and sil, r8b
        cmp sil, 1
        jne avc_h264bsd_inter_prediction_LBB0_23
        cmp dword[rbp - 88], 0
        sete cl
        test r11b, cl
        jne avc_h264bsd_inter_prediction_LBB0_23
        cmp dword[rbp - 76], 0
        sete cl
        test r9b, cl
        je avc_h264bsd_inter_prediction_LBB0_26
avc_h264bsd_inter_prediction_LBB0_23:
        mov ebx, edx
        xor r15d, r15d
        xor r12d, r12d
avc_h264bsd_inter_prediction_LBB0_37:
        mov rdi, qword[rbp - 168]
        mov esi, ebx
        call h264bsdGetRefPicData
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_38
        mov r14, qword[rbp - 112]
        lea rsi, [r14 + 152]
        mov word[r14 + 212], r15w
        mov word[r14 + 214], r12w
        mov ecx, dword[r14 + 212]
        mov dword[r14 + 208], ecx
        mov dword[r14 + 204], ecx
        mov dword[r14 + 200], ecx
        movd xmm0, ecx
        pshufd xmm0, xmm0, 0
        movdqu dqword[r14 + 184], xmm0
        movdqu dqword[r14 + 168], xmm0
        movdqu dqword[r14 + 152], xmm0
        movd xmm0, ebx
        pshufd xmm0, xmm0, 0
        movdqu dqword[r14 + 100], xmm0
        mov qword[r14 + 120], rax
        mov qword[r14 + 128], rax
        mov qword[r14 + 136], rax
        mov qword[r14 + 144], rax
        lea rdx, [rbp - 304]
        mov qword[rdx], rax
        sub rsp, 32
        push 16
        pop rax
        and dword[rsp], 0
        mov dword[rsp + 16], eax
        mov dword[rsp + 8], eax
        mov rdi, qword[rbp - 120]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        xor r9d, r9d
        call h264bsdPredictSamples
        add rsp, 32
avc_h264bsd_inter_prediction_LBB0_148:
        xor ebx, ebx
        cmp dword[r14 + 216], 1
        ja avc_h264bsd_inter_prediction_LBB0_152
        cmp dword[r14], 0
        je avc_h264bsd_inter_prediction_LBB0_151
        add r13, 328
        mov rdi, qword[rbp - 200]
        mov esi, dword[rbp - 192]
        mov rdx, qword[rbp - 120]
        mov rcx, r13
        call h264bsdWriteOutputBlocks
        jmp avc_h264bsd_inter_prediction_LBB0_152
avc_h264bsd_inter_prediction_LBB0_77:
        mov rax, qword[rdi + 232]
        mov qword[rbp - 84], r12
        and dword[rbp - 76], 0
        test rax, rax
        mov dword[rbp - 144], r8d
        je avc_h264bsd_inter_prediction_LBB0_83
        cmp ecx, dword[rax + 4]
        jne avc_h264bsd_inter_prediction_LBB0_83
        mov ecx, dword[rax]
        mov dword[rbp - 84], 1
        cmp ecx, 5
        ja avc_h264bsd_inter_prediction_LBB0_81
        mov ecx, dword[rax + 108]
        mov esi, dword[rax + 192]
        mov dword[rbp - 80], ecx
        mov dword[rbp - 76], esi
avc_h264bsd_inter_prediction_LBB0_81:
        mov ecx, 4294967295
        mov qword[rbp - 68], rcx
        mov ecx, dword[rax]
        mov dword[rbp - 72], 1
        cmp ecx, 5
        ja avc_h264bsd_inter_prediction_LBB0_88
        lea rcx, [rax + 208]
        jmp avc_h264bsd_inter_prediction_LBB0_87
avc_h264bsd_inter_prediction_LBB0_45:
        mov rcx, qword[rdi + 224]
        mov qword[rbp - 96], r12
        and dword[rbp - 88], 0
        test rcx, rcx
        je avc_h264bsd_inter_prediction_LBB0_49
        cmp eax, dword[rcx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_49
        mov edx, dword[rcx]
        mov dword[rbp - 96], 1
        cmp edx, 5
        ja avc_h264bsd_inter_prediction_LBB0_49
        mov edx, dword[rcx + 104]
        mov ecx, dword[rcx + 172]
        mov dword[rbp - 92], edx
        mov dword[rbp - 88], ecx
avc_h264bsd_inter_prediction_LBB0_49:
        mov rcx, qword[rdi + 240]
        mov edx, 4294967295
        mov qword[rbp - 68], rdx
        test rcx, rcx
        je avc_h264bsd_inter_prediction_LBB0_53
        cmp eax, dword[rcx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_53
        mov r12d, r8d
        mov eax, dword[rcx]
        mov dword[rbp - 72], 1
        cmp eax, 5
        ja avc_h264bsd_inter_prediction_LBB0_58
        lea rax, [rcx + 192]
        add rcx, 108
        jmp avc_h264bsd_inter_prediction_LBB0_57
avc_h264bsd_inter_prediction_LBB0_83:
        or dword[rbp - 68], -1
        and word[rbp - 64], 0
        mov rax, qword[rdi + 248]
        and dword[rbp - 72], 0
        and word[rbp - 62], 0
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_88
        cmp ecx, dword[rax + 4]
        jne avc_h264bsd_inter_prediction_LBB0_88
        mov ecx, dword[rax]
        mov dword[rbp - 72], 1
        cmp ecx, 5
        ja avc_h264bsd_inter_prediction_LBB0_88
        lea rcx, [rax + 212]
avc_h264bsd_inter_prediction_LBB0_87:
        mov ecx, dword[rcx]
        mov eax, dword[rax + 112]
        mov dword[rbp - 68], eax
        mov dword[rbp - 64], ecx
avc_h264bsd_inter_prediction_LBB0_88:
        lea r14, [rbp - 100]
        lea rsi, [rbp - 96]
        mov rdi, r14
        mov ebx, edx
        call avc_h264bsd_inter_prediction_GetPredictionMv
        movzx r13d, word[r14]
        movzx r14d, word[r14 + 2]
        mov r8d, dword[rbp - 144]
avc_h264bsd_inter_prediction_LBB0_89:
        add r13d, r15d
        movsx eax, r13w
        add eax, -8192
        cmp eax, -16384
        jb avc_h264bsd_inter_prediction_LBB0_38
        add r14d, r8d
        movsx eax, r14w
        add eax, -2048
        cmp eax, -4096
        jb avc_h264bsd_inter_prediction_LBB0_38
        mov rdi, qword[rbp - 168]
        mov esi, ebx
        call h264bsdGetRefPicData
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_38
        mov rdx, qword[rbp - 112]
        mov word[rdx + 196], r13w
        mov word[rdx + 198], r14w
        mov ecx, dword[rdx + 196]
        mov dword[rdx + 192], ecx
        mov dword[rdx + 188], ecx
        mov dword[rdx + 184], ecx
        movd xmm0, ecx
        pshufd xmm0, xmm0, 0
        movdqu dqword[rdx + 152], xmm0
        mov dword[rdx + 100], ebx
        mov dword[rdx + 108], ebx
        mov qword[rdx + 120], rax
        mov qword[rdx + 136], rax
        mov rax, qword[rbp - 152]
        movzx r9d, word[rax + 164]
        movzx r14d, word[rax + 166]
        mov r15d, dword[rax + 148]
        mov eax, dword[rdx + 4]
        mov rdx, qword[rdx + 240]
        mov esi, 4294967295
        mov qword[rbp - 68], rsi
        test rdx, rdx
        je avc_h264bsd_inter_prediction_LBB0_97
        cmp eax, dword[rdx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_97
        mov esi, dword[rdx]
        mov dword[rbp - 72], 1
        cmp esi, 5
        ja avc_h264bsd_inter_prediction_LBB0_95
        lea rsi, [rdx + 192]
        jmp avc_h264bsd_inter_prediction_LBB0_101
avc_h264bsd_inter_prediction_LBB0_53:
        mov r12d, r8d
        mov rcx, qword[rdi + 248]
        and dword[rbp - 72], 0
        test rcx, rcx
        je avc_h264bsd_inter_prediction_LBB0_58
        cmp eax, dword[rcx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_58
        mov eax, dword[rcx]
        mov dword[rbp - 72], 1
        cmp eax, 5
        ja avc_h264bsd_inter_prediction_LBB0_58
        lea rax, [rcx + 212]
        add rcx, 112
avc_h264bsd_inter_prediction_LBB0_57:
        mov eax, dword[rax]
        mov ecx, dword[rcx]
        mov dword[rbp - 68], ecx
        mov dword[rbp - 64], eax
avc_h264bsd_inter_prediction_LBB0_58:
        lea r14, [rbp - 100]
        lea rsi, [rbp - 96]
        mov rdi, r14
        mov edx, ebx
        call avc_h264bsd_inter_prediction_GetPredictionMv
        movzx r13d, word[r14]
        movzx r14d, word[r14 + 2]
        mov r8d, r12d
        mov r12, -4294967296
avc_h264bsd_inter_prediction_LBB0_59:
        add r13d, r15d
        movsx eax, r13w
        add eax, -8192
        cmp eax, -16384
        jb avc_h264bsd_inter_prediction_LBB0_38
        add r14d, r8d
        movsx eax, r14w
        add eax, -2048
        cmp eax, -4096
        jb avc_h264bsd_inter_prediction_LBB0_38
        mov rdi, qword[rbp - 168]
        mov esi, ebx
        call h264bsdGetRefPicData
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_38
        mov rsi, qword[rbp - 112]
        mov word[rsi + 180], r13w
        mov word[rsi + 182], r14w
        mov ecx, dword[rsi + 180]
        mov dword[rsi + 176], ecx
        mov dword[rsi + 172], ecx
        mov dword[rsi + 168], ecx
        movd xmm0, ecx
        pshufd xmm0, xmm0, 0
        movdqu dqword[rsi + 152], xmm0
        mov dword[rsi + 100], ebx
        mov dword[rsi + 104], ebx
        mov qword[rsi + 120], rax
        mov qword[rsi + 128], rax
        mov rax, qword[rbp - 152]
        movzx r13d, word[rax + 164]
        movzx r14d, word[rax + 166]
        mov r15d, dword[rax + 148]
        mov edx, dword[rsi + 4]
        mov rax, qword[rsi + 224]
        mov qword[rbp - 96], r12
        and dword[rbp - 88], 0
        push -1
        pop rsi
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_66
        cmp edx, dword[rax + 4]
        jne avc_h264bsd_inter_prediction_LBB0_66
        mov edi, dword[rax]
        mov dword[rbp - 96], 1
        cmp edi, 5
        ja avc_h264bsd_inter_prediction_LBB0_66
        mov esi, dword[rax + 112]
        mov edi, dword[rax + 204]
        mov dword[rbp - 92], esi
        mov dword[rbp - 88], edi
avc_h264bsd_inter_prediction_LBB0_66:
        cmp esi, r15d
        jne avc_h264bsd_inter_prediction_LBB0_68
        mov r12d, dword[rbp - 88]
        mov ebx, r12d
        shr ebx, 16
        jmp avc_h264bsd_inter_prediction_LBB0_73
avc_h264bsd_inter_prediction_LBB0_13:
        xor r11d, r11d
        jmp avc_h264bsd_inter_prediction_LBB0_15
avc_h264bsd_inter_prediction_LBB0_19:
        xor r9d, r9d
        jmp avc_h264bsd_inter_prediction_LBB0_21
avc_h264bsd_inter_prediction_LBB0_151:
        mov rdi, qword[rbp - 200]
        mov rsi, qword[rbp - 120]
        call h264bsdWriteMacroblock
        jmp avc_h264bsd_inter_prediction_LBB0_152
avc_h264bsd_inter_prediction_LBB0_97:
        mov rdx, qword[rbp - 112]
        mov rdx, qword[rdx + 232]
        and dword[rbp - 72], 0
        push -1
        pop rsi
        test rdx, rdx
        je avc_h264bsd_inter_prediction_LBB0_102
        cmp eax, dword[rdx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_102
        mov edi, dword[rdx]
        mov dword[rbp - 72], 1
        cmp edi, 5
        ja avc_h264bsd_inter_prediction_LBB0_102
        lea rsi, [rdx + 196]
avc_h264bsd_inter_prediction_LBB0_101:
        mov edi, dword[rsi]
        mov esi, dword[rdx + 108]
        mov dword[rbp - 68], esi
        mov dword[rbp - 64], edi
        jmp avc_h264bsd_inter_prediction_LBB0_102
avc_h264bsd_inter_prediction_LBB0_68:
        and dword[rbp - 64], 0
        mov dword[rbp - 84], 1
        mov dword[rbp - 80], ebx
        mov dword[rbp - 76], ecx
        mov qword[rbp - 72], r12
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_72
        cmp edx, dword[rax + 4]
        jne avc_h264bsd_inter_prediction_LBB0_72
        mov ecx, dword[rax]
        mov dword[rbp - 72], 1
        cmp ecx, 5
        ja avc_h264bsd_inter_prediction_LBB0_72
        mov ecx, dword[rax + 104]
        mov eax, dword[rax + 180]
        mov dword[rbp - 68], ecx
        mov dword[rbp - 64], eax
avc_h264bsd_inter_prediction_LBB0_72:
        lea rbx, [rbp - 100]
        lea rsi, [rbp - 96]
        mov rdi, rbx
        mov edx, r15d
        call avc_h264bsd_inter_prediction_GetPredictionMv
        movzx r12d, word[rbx]
        movzx ebx, word[rbx + 2]
avc_h264bsd_inter_prediction_LBB0_73:
        add r12d, r13d
        movsx eax, r12w
        add eax, -8192
        cmp eax, -16384
        jb avc_h264bsd_inter_prediction_LBB0_38
        add ebx, r14d
        movsx eax, bx
        add eax, -2048
        cmp eax, -4096
        jb avc_h264bsd_inter_prediction_LBB0_38
        mov rdi, qword[rbp - 168]
        mov esi, r15d
        call h264bsdGetRefPicData
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_38
        mov r14, qword[rbp - 112]
        lea rsi, [r14 + 152]
        lea rcx, [r14 + 184]
        mov qword[rbp - 144], rcx
        mov word[r14 + 212], r12w
        mov word[r14 + 214], bx
        mov ecx, dword[r14 + 212]
        mov dword[r14 + 208], ecx
        mov dword[r14 + 204], ecx
        mov dword[r14 + 200], ecx
        movd xmm0, ecx
        pshufd xmm0, xmm0, 0
        movdqu dqword[r14 + 184], xmm0
        mov dword[r14 + 108], r15d
        mov dword[r14 + 112], r15d
        mov qword[r14 + 136], rax
        mov qword[r14 + 144], rax
        mov rax, qword[r14 + 120]
        lea r15, [rbp - 304]
        mov qword[r15], rax
        sub rsp, 32
        push 8
        pop rax
        mov dword[rsp + 16], eax
        and dword[rsp], 0
        push 16
        pop rax
        mov dword[rsp + 8], eax
        mov r13, qword[rbp - 120]
        mov rdi, r13
        mov rdx, r15
        mov ebx, dword[rbp - 44]
        mov ecx, ebx
        mov r12d, dword[rbp - 48]
        mov r8d, r12d
        xor r9d, r9d
        call h264bsdPredictSamples
        add rsp, 32
        mov rax, qword[r14 + 136]
        mov qword[r15], rax
        sub rsp, 8
        mov rdi, r13
        mov rsi, qword[rbp - 144]
        mov rdx, r15
        mov ecx, ebx
        mov r8d, r12d
        xor r9d, r9d
        push 8
        pop rax
        push rax
        push 16
        pop r10
        push r10
        push rax
        jmp avc_h264bsd_inter_prediction_LBB0_113
avc_h264bsd_inter_prediction_LBB0_116:
        xor r15d, r15d
        xor ebx, ebx
        xor r12d, r12d
        mov r14, qword[rbp - 112]
avc_h264bsd_inter_prediction_LBB0_117:
        cmp rbx, 64
        je avc_h264bsd_inter_prediction_LBB0_148
        mov rax, qword[r14 + 2*r15 + 120]
        mov qword[rbp - 304], rax
        mov edi, dword[r13 + r15 + 176]
        call h264bsdSubMbPartMode
        mov rcx, r14
        mov r14d, r12d
        and r14d, 8
        mov r13d, r15d
        and r13d, 8
        lea rsi, [rcx + rbx]
        add rsi, 152
        sub rsp, 8
        cmp eax, 2
        je avc_h264bsd_inter_prediction_LBB0_142
        cmp eax, 1
        je avc_h264bsd_inter_prediction_LBB0_141
        test eax, eax
        jne avc_h264bsd_inter_prediction_LBB0_143
        mov rdi, qword[rbp - 120]
        lea rdx, [rbp - 304]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        mov r9d, r14d
        push 8
        pop rax
        push rax
        push rax
        push r13
        call h264bsdPredictSamples
        add rsp, 32
        mov r14, qword[rbp - 112]
        jmp avc_h264bsd_inter_prediction_LBB0_146
avc_h264bsd_inter_prediction_LBB0_141:
        mov dword[rbp - 144], r12d
        mov r12, qword[rbp - 120]
        mov rdi, r12
        lea rdx, [rbp - 304]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        mov r9d, r14d
        push 4
        pop rax
        push rax
        push 8
        pop rax
        push rax
        push r13
        call h264bsdPredictSamples
        add rsp, 32
        mov r10, qword[rbp - 112]
        lea rsi, [r10 + rbx]
        add rsi, 160
        mov eax, r15d
        push 4
        pop r11
        or eax, r11d
        sub rsp, 8
        mov rdi, r12
        mov r12d, dword[rbp - 144]
        lea rdx, [rbp - 304]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        mov r9d, r14d
        mov r14, r10
        push r11
        push 8
        pop r10
        push r10
        push rax
        jmp avc_h264bsd_inter_prediction_LBB0_145
avc_h264bsd_inter_prediction_LBB0_142:
        mov dword[rbp - 144], r12d
        mov r12, qword[rbp - 120]
        mov rdi, r12
        lea rdx, [rbp - 304]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        mov r9d, r14d
        push 8
        pop rax
        push rax
        push 4
        pop rax
        push rax
        push r13
        call h264bsdPredictSamples
        add rsp, 32
        mov rax, qword[rbp - 112]
        lea rsi, [rax + rbx]
        add rsi, 156
        push 4
        pop r10
        or r14d, r10d
        sub rsp, 8
        mov rdi, r12
        mov r12d, dword[rbp - 144]
        lea rdx, [rbp - 304]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        mov r9d, r14d
        mov r14, rax
        push 8
        pop rax
        push rax
        push r10
        jmp avc_h264bsd_inter_prediction_LBB0_144
avc_h264bsd_inter_prediction_LBB0_143:
        mov rdi, qword[rbp - 120]
        lea rdx, [rbp - 304]
        mov ecx, dword[rbp - 44]
        mov r8d, dword[rbp - 48]
        mov r9d, r14d
        push 4
        pop rax
        push rax
        push rax
        push r13
        call h264bsdPredictSamples
        add rsp, 32
        mov rax, qword[rbp - 112]
        lea rsi, [rax + rbx]
        add rsi, 156
        mov dword[rbp - 144], r12d
        mov r9d, r14d
        push 4
        pop rax
        or r9d, eax
        mov dword[rbp - 156], r9d
        sub rsp, 8
        mov rdi, qword[rbp - 120]
        lea rdx, [rbp - 304]
        mov r12d, dword[rbp - 44]
        mov ecx, r12d
        mov r8d, dword[rbp - 48]
        push rax
        push rax
        push r13
        call h264bsdPredictSamples
        add rsp, 32
        mov r10, qword[rbp - 112]
        lea rsi, [r10 + rbx]
        add rsi, 160
        mov r13d, r15d
        push 4
        pop rax
        or r13d, eax
        sub rsp, 8
        mov rdi, qword[rbp - 120]
        lea rdx, [rbp - 304]
        mov ecx, r12d
        mov r12d, dword[rbp - 48]
        mov r8d, r12d
        mov r9d, r14d
        mov r14, r10
        push rax
        push rax
        push r13
        call h264bsdPredictSamples
        add rsp, 32
        lea rsi, [r14 + rbx]
        add rsi, 164
        sub rsp, 8
        mov rdi, qword[rbp - 120]
        lea rdx, [rbp - 304]
        mov ecx, dword[rbp - 44]
        mov r8d, r12d
        mov r9d, dword[rbp - 156]
        mov r12d, dword[rbp - 144]
        push 4
        pop rax
        push rax
        push rax
avc_h264bsd_inter_prediction_LBB0_144:
        push r13
avc_h264bsd_inter_prediction_LBB0_145:
        call h264bsdPredictSamples
        add rsp, 32
avc_h264bsd_inter_prediction_LBB0_146:
        add r12d, 8
        add rbx, 16
        add r15, 4
        mov r13, qword[rbp - 152]
        jmp avc_h264bsd_inter_prediction_LBB0_117
avc_h264bsd_inter_prediction_LBB0_95:
        push -1
        pop rsi
avc_h264bsd_inter_prediction_LBB0_102:
        cmp esi, r15d
        jne avc_h264bsd_inter_prediction_LBB0_104
        mov r12d, dword[rbp - 64]
        mov r13d, r12d
        shr r13d, 16
        jmp avc_h264bsd_inter_prediction_LBB0_109
avc_h264bsd_inter_prediction_LBB0_104:
        mov dword[rbp - 144], r9d
        mov dword[rbp - 96], 1
        mov dword[rbp - 92], ebx
        mov dword[rbp - 88], ecx
        mov rcx, qword[rbp - 112]
        mov rcx, qword[rcx + 232]
        mov qword[rbp - 84], r12
        and dword[rbp - 76], 0
        test rcx, rcx
        je avc_h264bsd_inter_prediction_LBB0_108
        cmp eax, dword[rcx + 4]
        jne avc_h264bsd_inter_prediction_LBB0_108
        mov eax, dword[rcx]
        mov dword[rbp - 84], 1
        cmp eax, 5
        ja avc_h264bsd_inter_prediction_LBB0_108
        mov eax, dword[rcx + 112]
        mov ecx, dword[rcx + 208]
        mov dword[rbp - 80], eax
        mov dword[rbp - 76], ecx
avc_h264bsd_inter_prediction_LBB0_108:
        lea rbx, [rbp - 100]
        lea rsi, [rbp - 96]
        mov rdi, rbx
        mov edx, r15d
        call avc_h264bsd_inter_prediction_GetPredictionMv
        movzx r12d, word[rbx]
        movzx r13d, word[rbx + 2]
        mov r9d, dword[rbp - 144]
avc_h264bsd_inter_prediction_LBB0_109:
        add r12d, r9d
        movsx eax, r12w
        add eax, -8192
        cmp eax, -16384
        jb avc_h264bsd_inter_prediction_LBB0_38
        add r13d, r14d
        movsx eax, r13w
        add eax, -2048
        cmp eax, -4096
        jb avc_h264bsd_inter_prediction_LBB0_38
        mov rdi, qword[rbp - 168]
        mov esi, r15d
        call h264bsdGetRefPicData
        test rax, rax
        je avc_h264bsd_inter_prediction_LBB0_38
        mov r14, qword[rbp - 112]
        lea rsi, [r14 + 152]
        lea rcx, [r14 + 168]
        mov qword[rbp - 144], rcx
        mov word[r14 + 212], r12w
        mov word[r14 + 214], r13w
        mov ecx, dword[r14 + 212]
        mov dword[r14 + 208], ecx
        mov dword[r14 + 204], ecx
        mov dword[r14 + 200], ecx
        movd xmm0, ecx
        pshufd xmm0, xmm0, 0
        movdqu dqword[r14 + 168], xmm0
        mov dword[r14 + 104], r15d
        mov dword[r14 + 112], r15d
        mov qword[r14 + 128], rax
        mov qword[r14 + 144], rax
        mov rax, qword[r14 + 120]
        lea r15, [rbp - 304]
        mov qword[r15], rax
        sub rsp, 32
        push 16
        pop rax
        mov dword[rsp + 16], eax
        and dword[rsp], 0
        push 8
        pop rax
        mov dword[rsp + 8], eax
        mov r13, qword[rbp - 120]
        mov rdi, r13
        mov rdx, r15
        mov r12d, dword[rbp - 44]
        mov ecx, r12d
        mov ebx, dword[rbp - 48]
        mov r8d, ebx
        xor r9d, r9d
        call h264bsdPredictSamples
        add rsp, 32
        mov rax, qword[r14 + 128]
        mov qword[r15], rax
        sub rsp, 8
        mov rdi, r13
        mov rsi, qword[rbp - 144]
        mov rdx, r15
        mov ecx, r12d
        mov r8d, ebx
        push 8
        pop r9
        push 16
        pop rax
        push rax
        push r9
        push 0
avc_h264bsd_inter_prediction_LBB0_113:
        call h264bsdPredictSamples
        add rsp, 32
        mov r13, qword[rbp - 152]
        jmp avc_h264bsd_inter_prediction_LBB0_148
avc_h264bsd_inter_prediction_LBB0_38:
        push 1
        pop rbx
avc_h264bsd_inter_prediction_LBB0_152:
        mov eax, ebx
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_inter_prediction_GetInterNeighbour:
        push rbp
        mov rbp, rsp
        mov rax, -4294967296
        mov qword[rdx], rax
        and dword[rdx + 8], 0
        test rsi, rsi
        je avc_h264bsd_inter_prediction_LBB1_4
        cmp edi, dword[rsi + 4]
        jne avc_h264bsd_inter_prediction_LBB1_4
        mov eax, dword[rsi]
        mov dword[rdx], 1
        cmp eax, 5
        ja avc_h264bsd_inter_prediction_LBB1_4
        mov eax, ecx
        mov eax, dword[rsi + 4*rax + 152]
        and ecx, -4
        mov ecx, dword[rsi + rcx + 100]
        mov dword[rdx + 4], ecx
        mov dword[rdx + 8], eax
avc_h264bsd_inter_prediction_LBB1_4:
        pop rbp
        ret
avc_h264bsd_inter_prediction_GetPredictionMv:
        push rbp
        mov rbp, rsp
        cmp dword[rsi + 12], 0
        jne avc_h264bsd_inter_prediction_LBB2_3
        cmp dword[rsi + 24], 0
        je avc_h264bsd_inter_prediction_LBB2_2
avc_h264bsd_inter_prediction_LBB2_3:
        mov ecx, dword[rsi + 4]
        mov eax, dword[rsi + 16]
        xor r8d, r8d
        cmp ecx, edx
        sete r8b
        xor r9d, r9d
        cmp eax, edx
        sete r9b
        xor r10d, r10d
        cmp dword[rsi + 28], edx
        sete r10b
        add r9d, r8d
        add r9d, r10d
        cmp r9d, 1
        jne avc_h264bsd_inter_prediction_LBB2_4
        cmp ecx, edx
        je avc_h264bsd_inter_prediction_LBB2_9
        cmp eax, edx
        jne avc_h264bsd_inter_prediction_LBB2_8
        mov eax, dword[rsi + 20]
        jmp avc_h264bsd_inter_prediction_LBB2_10
avc_h264bsd_inter_prediction_LBB2_4:
        movsx eax, word[rsi + 8]
        movsx ecx, word[rsi + 20]
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        cmovg eax, ecx
        movsx ecx, word[rsi + 32]
        cmp ecx, edx
        cmovg edx, ecx
        cmp eax, ecx
        cmovl edx, eax
        mov word[rdi], dx
        movsx eax, word[rsi + 10]
        movsx ecx, word[rsi + 22]
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        cmovg eax, ecx
        movsx ecx, word[rsi + 34]
        cmp ecx, edx
        cmovg edx, ecx
        cmp eax, ecx
        cmovl edx, eax
        mov word[rdi + 2], dx
        jmp avc_h264bsd_inter_prediction_LBB2_11
avc_h264bsd_inter_prediction_LBB2_2:
        cmp dword[rsi], 0
        je avc_h264bsd_inter_prediction_LBB2_3
avc_h264bsd_inter_prediction_LBB2_9:
        mov eax, dword[rsi + 8]
        jmp avc_h264bsd_inter_prediction_LBB2_10
avc_h264bsd_inter_prediction_LBB2_8:
        mov eax, dword[rsi + 32]
avc_h264bsd_inter_prediction_LBB2_10:
        mov dword[rdi], eax
avc_h264bsd_inter_prediction_LBB2_11:
        pop rbp
        ret
        align 16
avc_h264bsd_inter_prediction_N_A_SUB_PART:
        dd 0
        db 5
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 5
        db 3 dup 0
        dd 0
        db 7
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 5
        db 3 dup 0
        dd 4
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 5
        db 3 dup 0
        dd 4
        db 0
        db 3 dup 0
        dd 0
        db 7
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 4
        db 4
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 4
        db 4
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 0
        db 13
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 13
        db 3 dup 0
        dd 0
        db 15
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 13
        db 3 dup 0
        dd 4
        db 8
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 13
        db 3 dup 0
        dd 4
        db 8
        db 3 dup 0
        dd 0
        db 15
        db 3 dup 0
        dd 4
        db 10
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 4
        db 11
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 4
        db 12
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 4
        db 12
        db 3 dup 0
        dd 4
        db 11
        db 3 dup 0
        dd 4
        db 14
        db 3 dup 0
        align 16
avc_h264bsd_inter_prediction_N_B_SUB_PART:
        dd 1
        db 10
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 10
        db 3 dup 0
        dd 4
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 10
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 10
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 4
        db 0
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 4
        db 4
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 1
        db 15
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 1
        db 15
        db 3 dup 0
        dd 4
        db 4
        db 3 dup 0
        dd 4
        db 5
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 4
        db 8
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 8
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 4
        db 12
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 4
        db 7
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 4
        db 7
        db 3 dup 0
        dd 4
        db 12
        db 3 dup 0
        dd 4
        db 13
        db 3 dup 0
        align 16
avc_h264bsd_inter_prediction_N_C_SUB_PART:
        dd 1
        db 14
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 255
        db 4
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 255
        db 4
        db 3 dup 0
        dd 2
        db 10
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 2
        db 10
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 15
        db 3 dup 0
        dd 2
        db 10
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 15
        db 3 dup 0
        dd 2
        db 10
        db 3 dup 0
        dd 4
        db 5
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 255
        db 12
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 255
        db 12
        db 3 dup 0
        dd 255
        db 2
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 2
        db 3 dup 0
        dd 255
        db 8
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 7
        db 3 dup 0
        dd 255
        db 2
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 7
        db 3 dup 0
        dd 255
        db 2
        db 3 dup 0
        dd 4
        db 13
        db 3 dup 0
        dd 255
        db 8
        db 3 dup 0
        align 16
avc_h264bsd_inter_prediction_N_D_SUB_PART:
        dd 3
        db 15
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 3
        db 15
        db 3 dup 0
        dd 0
        db 5
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 3
        db 15
        db 3 dup 0
        dd 1
        db 10
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 3
        db 15
        db 3 dup 0
        dd 1
        db 10
        db 3 dup 0
        dd 0
        db 5
        db 3 dup 0
        dd 4
        db 0
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 4
        db 4
        db 3 dup 0
        dd 0
        db 7
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 7
        db 3 dup 0
        dd 0
        db 13
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 7
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 0
        db 7
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 0
        db 13
        db 3 dup 0
        dd 4
        db 8
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 4
        db 12
        db 3 dup 0
; Generated native x86-64 assembly.
get_h264bsdClip:
        push rbp
        mov rbp, rsp
        lea rax, [h264bsdClip]
        pop rbp
        ret
h264bsdIntraPrediction:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, r9
        mov r14d, r8d
        mov rax, rdx
        mov r13, rsi
        mov r12, rdi
        lea rsi, [rbp - 128]
        lea rdx, [rbp - 80]
        mov qword[rbp - 48], rax
        mov rdi, rax
        call h264bsdGetNeighbourPels
        mov edi, dword[r12]
        call h264bsdMbPartPredMode
        push 1
        pop r15
        cmp eax, 1
        jne avc_h264bsd_intra_prediction_LBB1_2
        lea rdx, [r13 + 328]
        lea rcx, [rbp - 128]
        lea r8, [rbp - 80]
        mov rdi, r12
        mov rsi, rbx
        mov r9d, r14d
        call h264bsdIntra16x16Prediction
        jmp avc_h264bsd_intra_prediction_LBB1_3
avc_h264bsd_intra_prediction_LBB1_2:
        lea rcx, [rbp - 128]
        lea r8, [rbp - 80]
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r13
        mov r9d, r14d
        call h264bsdIntra4x4Prediction
avc_h264bsd_intra_prediction_LBB1_3:
        test eax, eax
        jne avc_h264bsd_intra_prediction_LBB1_7
        lea rsi, [rbx + 256]
        lea rcx, [rbp - 107]
        lea r8, [rbp - 64]
        mov r9d, dword[r13 + 140]
        add r13, 1352
        mov dword[rsp], r14d
        mov rdi, r12
        mov rdx, r13
        call h264bsdIntraChromaPrediction
        test eax, eax
        jne avc_h264bsd_intra_prediction_LBB1_7
        xor r15d, r15d
        cmp dword[r12 + 216], 1
        ja avc_h264bsd_intra_prediction_LBB1_7
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        call h264bsdWriteMacroblock
avc_h264bsd_intra_prediction_LBB1_7:
        mov eax, r15d
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdGetNeighbourPels:
        test ecx, ecx
        je avc_h264bsd_intra_prediction_LBB2_26
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r8, rdx
        mov r10d, dword[rdi + 8]
        mov r9d, dword[rdi + 12]
        mov eax, ecx
        xor edx, edx
        div r10d
        imul r9d, r10d
        mov ebx, eax
        imul ebx, r10d
        mov r11d, r10d
        shl r11d, 4
        mov r15d, ebx
        shl r15d, 8
        add r15, qword[rdi]
        mov r14d, edx
        shl r14d, 4
        add r14, r15
        cmp r10d, ecx
        ja avc_h264bsd_intra_prediction_LBB2_6
        mov r15d, r11d
        or r15d, 1
        mov r12, r14
        sub r12, r15
        xor r15d, r15d
avc_h264bsd_intra_prediction_LBB2_3:
        cmp r15d, 21
        je avc_h264bsd_intra_prediction_LBB2_5
        mov r13b, byte[r12]
        inc r12
        mov byte[rsi + r15], r13b
        inc r15
        jmp avc_h264bsd_intra_prediction_LBB2_3
avc_h264bsd_intra_prediction_LBB2_5:
        add rsi, r15
avc_h264bsd_intra_prediction_LBB2_6:
        cmp ecx, ebx
        je avc_h264bsd_intra_prediction_LBB2_11
        dec r14
        mov r12d, r11d
        xor r15d, r15d
avc_h264bsd_intra_prediction_LBB2_8:
        cmp r15d, 16
        je avc_h264bsd_intra_prediction_LBB2_10
        mov r13b, byte[r14]
        mov byte[r8 + r15], r13b
        add r14, r12
        inc r15
        jmp avc_h264bsd_intra_prediction_LBB2_8
avc_h264bsd_intra_prediction_LBB2_10:
        add r8, r15
avc_h264bsd_intra_prediction_LBB2_11:
        shr r11d, 1
        mov r14d, r9d
        shl r14d, 8
        add r14, qword[rdi]
        imul eax, r11d
        shl eax, 3
        shl edx, 3
        add rdx, rax
        add rdx, r14
        cmp r10d, ecx
        jbe avc_h264bsd_intra_prediction_LBB2_12
avc_h264bsd_intra_prediction_LBB2_18:
        cmp ecx, ebx
        jne avc_h264bsd_intra_prediction_LBB2_19
avc_h264bsd_intra_prediction_LBB2_25:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
avc_h264bsd_intra_prediction_LBB2_26:
        ret
avc_h264bsd_intra_prediction_LBB2_12:
        mov edi, r11d
        or edi, 1
        mov rax, rdx
        sub rax, rdi
        xor edi, edi
avc_h264bsd_intra_prediction_LBB2_13:
        cmp edi, 9
        je avc_h264bsd_intra_prediction_LBB2_15
        mov r14b, byte[rax]
        inc rax
        mov byte[rsi + rdi], r14b
        inc rdi
        jmp avc_h264bsd_intra_prediction_LBB2_13
avc_h264bsd_intra_prediction_LBB2_19:
        dec rdx
        mov eax, r11d
        xor ecx, ecx
avc_h264bsd_intra_prediction_LBB2_20:
        cmp ecx, 8
        je avc_h264bsd_intra_prediction_LBB2_22
        mov sil, byte[rdx]
        mov byte[r8 + rcx], sil
        add rdx, rax
        inc rcx
        jmp avc_h264bsd_intra_prediction_LBB2_20
avc_h264bsd_intra_prediction_LBB2_15:
        mov r14d, r9d
        shl r14d, 6
        add r14d, -9
        add rax, r14
        xor r14d, r14d
avc_h264bsd_intra_prediction_LBB2_16:
        cmp r14d, 9
        je avc_h264bsd_intra_prediction_LBB2_18
        lea r15, [rsi + r14]
        mov r12b, byte[rax]
        inc rax
        mov byte[r15 + rdi], r12b
        inc r14
        jmp avc_h264bsd_intra_prediction_LBB2_16
avc_h264bsd_intra_prediction_LBB2_22:
        sub r9d, r10d
        shl r9d, 6
        add rdx, r9
        xor esi, esi
avc_h264bsd_intra_prediction_LBB2_23:
        cmp esi, 8
        je avc_h264bsd_intra_prediction_LBB2_25
        lea rdi, [r8 + rsi]
        mov r9b, byte[rdx]
        mov byte[rdi + rcx], r9b
        add rdx, rax
        inc rsi
        jmp avc_h264bsd_intra_prediction_LBB2_23
h264bsdIntra16x16Prediction:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, r9d
        mov r12, r8
        mov r15, rcx
        mov rbx, rdx
        mov qword[rbp - 64], rsi
        mov r13, rdi
        mov rsi, qword[rdi + 224]
        call h264bsdIsNeighbourAvailable
        mov dword[rbp - 48], eax
        test eax, eax
        sete al
        mov dword[rbp - 52], r14d
        test r14d, r14d
        sete cl
        or cl, al
        jne avc_h264bsd_intra_prediction_LBB3_2
        mov rax, qword[r13 + 224]
        mov edi, dword[rax]
        call h264bsdMbPartPredMode
        xor ecx, ecx
        cmp eax, 2
        mov eax, dword[rbp - 48]
        cmove eax, ecx
        mov dword[rbp - 48], eax
avc_h264bsd_intra_prediction_LBB3_2:
        cmp dword[rbp - 52], 0
        sete r14b
        mov rsi, qword[r13 + 232]
        mov rdi, r13
        call h264bsdIsNeighbourAvailable
        mov dword[rbp - 44], eax
        test eax, eax
        sete al
        or al, r14b
        jne avc_h264bsd_intra_prediction_LBB3_4
        mov rax, qword[r13 + 232]
        mov edi, dword[rax]
        call h264bsdMbPartPredMode
        xor ecx, ecx
        cmp eax, 2
        mov eax, dword[rbp - 44]
        cmove eax, ecx
        mov dword[rbp - 44], eax
avc_h264bsd_intra_prediction_LBB3_4:
        cmp dword[rbp - 52], 0
        sete r14b
        mov rsi, qword[r13 + 248]
        mov rdi, r13
        call h264bsdIsNeighbourAvailable
        mov ecx, eax
        test eax, eax
        sete al
        or al, r14b
        mov r14, qword[rbp - 64]
        jne avc_h264bsd_intra_prediction_LBB3_6
        mov rax, qword[r13 + 248]
        mov edi, dword[rax]
        call h264bsdMbPartPredMode
        xor ecx, ecx
        cmp eax, 2
        setne cl
avc_h264bsd_intra_prediction_LBB3_6:
        mov dword[rbp - 52], ecx
        mov edi, dword[r13]
        call h264bsdPredModeIntra16x16
        cmp eax, 2
        je avc_h264bsd_intra_prediction_LBB3_25
        cmp eax, 1
        je avc_h264bsd_intra_prediction_LBB3_18
        test eax, eax
        jne avc_h264bsd_intra_prediction_LBB3_44
        cmp dword[rbp - 44], 0
        je avc_h264bsd_intra_prediction_LBB3_10
        xor eax, eax
        mov rcx, r14
avc_h264bsd_intra_prediction_LBB3_13:
        cmp eax, 16
        je avc_h264bsd_intra_prediction_LBB3_55
        xor edx, edx
avc_h264bsd_intra_prediction_LBB3_15:
        cmp rdx, 16
        je avc_h264bsd_intra_prediction_LBB3_17
        mov sil, byte[r15 + rdx + 1]
        mov byte[rcx + rdx], sil
        inc rdx
        jmp avc_h264bsd_intra_prediction_LBB3_15
avc_h264bsd_intra_prediction_LBB3_17:
        inc eax
        add rcx, rdx
        jmp avc_h264bsd_intra_prediction_LBB3_13
avc_h264bsd_intra_prediction_LBB3_18:
        cmp dword[rbp - 48], 0
        je avc_h264bsd_intra_prediction_LBB3_10
        xor eax, eax
        mov rcx, r14
avc_h264bsd_intra_prediction_LBB3_20:
        cmp rax, 16
        je avc_h264bsd_intra_prediction_LBB3_55
        xor edx, edx
avc_h264bsd_intra_prediction_LBB3_22:
        cmp edx, 16
        je avc_h264bsd_intra_prediction_LBB3_24
        mov sil, byte[r12 + rax]
        mov byte[rcx + rdx], sil
        inc rdx
        jmp avc_h264bsd_intra_prediction_LBB3_22
avc_h264bsd_intra_prediction_LBB3_24:
        inc rax
        add rcx, rdx
        jmp avc_h264bsd_intra_prediction_LBB3_20
avc_h264bsd_intra_prediction_LBB3_25:
        mov eax, dword[rbp - 48]
        test eax, eax
        je avc_h264bsd_intra_prediction_LBB3_31
        cmp dword[rbp - 44], 0
        je avc_h264bsd_intra_prediction_LBB3_31
        xor ecx, ecx
        xor eax, eax
avc_h264bsd_intra_prediction_LBB3_28:
        cmp rcx, 16
        je avc_h264bsd_intra_prediction_LBB3_30
        movzx edx, byte[r15 + rcx + 1]
        movzx esi, byte[r12 + rcx]
        add eax, edx
        add eax, esi
        inc rcx
        jmp avc_h264bsd_intra_prediction_LBB3_28
avc_h264bsd_intra_prediction_LBB3_44:
        push 1
        pop r13
        cmp dword[rbp - 48], 0
        je avc_h264bsd_intra_prediction_LBB3_11
        cmp dword[rbp - 44], 0
        je avc_h264bsd_intra_prediction_LBB3_11
        cmp dword[rbp - 52], 0
        je avc_h264bsd_intra_prediction_LBB3_11
        movzx eax, byte[r15 + 16]
        movzx ecx, byte[r12 + 15]
        lea rsi, [r15 + 7]
        xor edx, edx
        push 9
        pop rdi
avc_h264bsd_intra_prediction_LBB3_48:
        cmp rdi, 17
        je avc_h264bsd_intra_prediction_LBB3_50
        movzx r8d, byte[r15 + rdi]
        movzx r9d, byte[rsi]
        sub r8d, r9d
        lea r9d, [rdi - 8]
        imul r9d, r8d
        add edx, r9d
        dec rsi
        inc rdi
        jmp avc_h264bsd_intra_prediction_LBB3_48
avc_h264bsd_intra_prediction_LBB3_10:
        push 1
        pop r13
avc_h264bsd_intra_prediction_LBB3_11:
        mov eax, r13d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_intra_prediction_LBB3_31:
        test eax, eax
        je avc_h264bsd_intra_prediction_LBB3_35
        xor ecx, ecx
        xor eax, eax
avc_h264bsd_intra_prediction_LBB3_33:
        cmp rcx, 16
        je avc_h264bsd_intra_prediction_LBB3_40
        movzx edx, byte[r12 + rcx]
        add eax, edx
        inc rcx
        jmp avc_h264bsd_intra_prediction_LBB3_33
avc_h264bsd_intra_prediction_LBB3_30:
        add eax, 16
        shr eax, 5
        jmp avc_h264bsd_intra_prediction_LBB3_41
avc_h264bsd_intra_prediction_LBB3_50:
        lea rdi, [r12 + 6]
        xor r8d, r8d
        xor esi, esi
avc_h264bsd_intra_prediction_LBB3_51:
        cmp r8, 7
        je avc_h264bsd_intra_prediction_LBB3_53
        movzx r9d, byte[r12 + r8 + 8]
        inc r8
        movzx r10d, byte[rdi]
        sub r9d, r10d
        mov r10d, r8d
        imul r10d, r9d
        add esi, r10d
        dec rdi
        jmp avc_h264bsd_intra_prediction_LBB3_51
avc_h264bsd_intra_prediction_LBB3_53:
        add eax, ecx
        shl eax, 4
        lea edx, [rdx + 4*rdx]
        add edx, 32
        sar edx, 6
        movzx edi, byte[r15]
        sub ecx, edi
        lea ecx, [rsi + 8*rcx]
        lea ecx, [rcx + 4*rcx]
        add ecx, 32
        sar ecx, 6
        imul esi, ecx, 7
        sub eax, esi
        imul esi, edx, 7
        sub eax, esi
        add eax, 16
        xor esi, esi
        mov edi, 255
        mov r8, r14
        xor r9d, r9d
avc_h264bsd_intra_prediction_LBB3_54:
        cmp r9, 16
        je avc_h264bsd_intra_prediction_LBB3_55
        mov r10d, eax
        xor r11d, r11d
avc_h264bsd_intra_prediction_LBB3_59:
        cmp r11, 16
        je avc_h264bsd_intra_prediction_LBB3_61
        mov r15d, r10d
        sar r15d, 5
        test r15d, r15d
        cmovle r15d, esi
        cmp r15d, edi
        cmovge r15d, edi
        mov byte[r8 + r11], r15b
        inc r11
        add r10d, edx
        jmp avc_h264bsd_intra_prediction_LBB3_59
avc_h264bsd_intra_prediction_LBB3_61:
        inc r9
        add r8, 16
        add eax, ecx
        jmp avc_h264bsd_intra_prediction_LBB3_54
avc_h264bsd_intra_prediction_LBB3_35:
        cmp dword[rbp - 44], 0
        je avc_h264bsd_intra_prediction_LBB3_36
        xor ecx, ecx
        xor eax, eax
avc_h264bsd_intra_prediction_LBB3_38:
        cmp rcx, 16
        je avc_h264bsd_intra_prediction_LBB3_40
        movzx edx, byte[r15 + rcx + 1]
        add eax, edx
        inc rcx
        jmp avc_h264bsd_intra_prediction_LBB3_38
avc_h264bsd_intra_prediction_LBB3_40:
        add eax, 8
        shr eax, 4
avc_h264bsd_intra_prediction_LBB3_41:
        xor ecx, ecx
avc_h264bsd_intra_prediction_LBB3_42:
        cmp rcx, 256
        je avc_h264bsd_intra_prediction_LBB3_55
        mov byte[r14 + rcx], al
        inc rcx
        jmp avc_h264bsd_intra_prediction_LBB3_42
avc_h264bsd_intra_prediction_LBB3_55:
        xor r13d, r13d
        xor r15d, r15d
avc_h264bsd_intra_prediction_LBB3_56:
        cmp r15, 16
        je avc_h264bsd_intra_prediction_LBB3_11
        mov rdi, r14
        mov rsi, rbx
        mov edx, r15d
        call h264bsdAddResidual
        inc r15
        add rbx, 64
        jmp avc_h264bsd_intra_prediction_LBB3_56
avc_h264bsd_intra_prediction_LBB3_36:
        mov eax, 128
        jmp avc_h264bsd_intra_prediction_LBB3_41
h264bsdIntra4x4Prediction:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov dword[rbp - 88], r9d
        mov qword[rbp - 144], r8
        mov qword[rbp - 168], rcx
        mov rbx, rdx
        mov qword[rbp - 120], rdi
        mov r15d, 328
        xor r13d, r13d
        mov qword[rbp - 160], 0
        xor r12d, r12d
        mov qword[rbp - 152], rdx
        mov qword[rbp - 64], rsi
avc_h264bsd_intra_prediction_LBB4_1:
        cmp r12, 16
        je avc_h264bsd_intra_prediction_LBB4_66
        mov qword[rbp - 56], r12
        mov edi, r12d
        call h264bsdNeighbour4x4BlockA
        mov rsi, qword[rax]
        mov r14, qword[rbp - 120]
        mov rdi, r14
        mov qword[rbp - 80], rsi
        call h264bsdGetNeighbourMb
        mov r13, rax
        mov rdi, r14
        mov rsi, rax
        call h264bsdIsNeighbourAvailable
        mov r14d, eax
        cmp dword[rbp - 88], 0
        mov qword[rbp - 72], r15
        je avc_h264bsd_intra_prediction_LBB4_5
        test r14d, r14d
        je avc_h264bsd_intra_prediction_LBB4_5
        mov edi, dword[r13]
        call h264bsdMbPartPredMode
        cmp eax, 2
        mov eax, 0
        cmove r14d, eax
avc_h264bsd_intra_prediction_LBB4_5:
        mov dword[rbp - 96], r14d
        mov rdi, qword[rbp - 56]
        call h264bsdNeighbour4x4BlockB
        mov r15, qword[rax]
        mov r12, qword[rbp - 120]
        mov rdi, r12
        mov esi, r15d
        call h264bsdGetNeighbourMb
        mov r14, rax
        mov rdi, r12
        mov rsi, rax
        call h264bsdIsNeighbourAvailable
        mov ecx, eax
        cmp dword[rbp - 88], 0
        je avc_h264bsd_intra_prediction_LBB4_6
        test ecx, ecx
        push 2
        pop r12
        je avc_h264bsd_intra_prediction_LBB4_9
        mov qword[rbp - 136], r13
        mov r13, r15
        mov r15, rbx
        mov ebx, ecx
        mov edi, dword[r14]
        call h264bsdMbPartPredMode
        mov ecx, ebx
        mov rbx, r15
        mov r15, r13
        mov r13, qword[rbp - 136]
        cmp eax, 2
        mov eax, 0
        cmove ecx, eax
        jmp avc_h264bsd_intra_prediction_LBB4_9
avc_h264bsd_intra_prediction_LBB4_6:
        push 2
        pop r12
avc_h264bsd_intra_prediction_LBB4_9:
        cmp dword[rbp - 96], 0
        setne al
        mov dword[rbp - 84], ecx
        test ecx, ecx
        setne cl
        and cl, al
        mov byte[rbp - 41], cl
        cmp cl, 1
        jne avc_h264bsd_intra_prediction_LBB4_15
        mov edi, dword[r13]
        call h264bsdMbPartPredMode
        mov ebx, r12d
        test eax, eax
        jne avc_h264bsd_intra_prediction_LBB4_12
        mov rax, qword[rbp - 80]
        shr rax, 32
        movzx eax, al
        movzx ebx, byte[r13 + rax + 82]
avc_h264bsd_intra_prediction_LBB4_12:
        mov edi, dword[r14]
        call h264bsdMbPartPredMode
        test eax, eax
        jne avc_h264bsd_intra_prediction_LBB4_14
        shr r15, 32
        movzx eax, r15b
        movzx r12d, byte[r14 + rax + 82]
avc_h264bsd_intra_prediction_LBB4_14:
        cmp ebx, r12d
        cmovb r12d, ebx
        mov rbx, qword[rbp - 152]
avc_h264bsd_intra_prediction_LBB4_15:
        mov rdi, qword[rbp - 56]
        cmp dword[rbx + 4*rdi + 12], 0
        jne avc_h264bsd_intra_prediction_LBB4_17
        mov eax, dword[rbx + 4*rdi + 76]
        cmp eax, r12d
        sbb eax, -1
        mov r12d, eax
avc_h264bsd_intra_prediction_LBB4_17:
        mov r14, qword[rbp - 120]
        mov byte[r14 + rdi + 82], r12b
        call h264bsdNeighbour4x4BlockC
        mov esi, dword[rax]
        mov rdi, r14
        call h264bsdGetNeighbourMb
        mov rbx, rax
        mov rdi, r14
        mov rsi, rax
        call h264bsdIsNeighbourAvailable
        mov r13d, eax
        cmp dword[rbp - 88], 0
        je avc_h264bsd_intra_prediction_LBB4_20
        test r13d, r13d
        je avc_h264bsd_intra_prediction_LBB4_20
        mov edi, dword[rbx]
        call h264bsdMbPartPredMode
        xor r13d, r13d
        cmp eax, 2
        setne r13b
avc_h264bsd_intra_prediction_LBB4_20:
        mov rdi, qword[rbp - 56]
        call h264bsdNeighbour4x4BlockD
        mov esi, dword[rax]
        mov rbx, qword[rbp - 120]
        mov rdi, rbx
        call h264bsdGetNeighbourMb
        mov r14, rax
        mov rdi, rbx
        mov rsi, rax
        call h264bsdIsNeighbourAvailable
        mov ebx, eax
        cmp dword[rbp - 88], 0
        je avc_h264bsd_intra_prediction_LBB4_23
        test ebx, ebx
        je avc_h264bsd_intra_prediction_LBB4_23
        mov edi, dword[r14]
        call h264bsdMbPartPredMode
        cmp eax, 2
        mov eax, 0
        cmove ebx, eax
avc_h264bsd_intra_prediction_LBB4_23:
        lea rax, [h264bsdBlockX]
        mov rcx, qword[rbp - 160]
        mov r15d, dword[rcx + rax]
        lea rax, [h264bsdBlockY]
        mov eax, dword[rcx + rax]
        push 1
        pop rsi
        mov rdx, qword[rbp - 56]
        mov ecx, edx
        shl rsi, cl
        mov ecx, 1285
        bt rcx, rdx
        jae avc_h264bsd_intra_prediction_LBB4_25
        mov r14, qword[rbp - 144]
        lea rcx, [r14 + rax]
        lea edi, [rax + 1]
        add rdi, r14
        lea r8d, [rax + 2]
        add r8, r14
        lea r11d, [rax + 3]
        jmp avc_h264bsd_intra_prediction_LBB4_26
avc_h264bsd_intra_prediction_LBB4_25:
        mov r9d, eax
        shl r9d, 4
        lea ecx, [r9 + r15]
        dec ecx
        mov r14, qword[rbp - 64]
        add rcx, r14
        lea edi, [r9 + r15]
        add edi, 15
        add rdi, r14
        lea r8d, [r9 + r15]
        add r8d, 31
        add r8, r14
        lea r11d, [r9 + r15]
        add r11d, 47
avc_h264bsd_intra_prediction_LBB4_26:
        movzx ecx, byte[rcx]
        mov qword[rbp - 128], rcx
        movzx r10d, byte[rdi]
        mov ecx, r11d
        movzx ecx, byte[r14 + rcx]
        mov qword[rbp - 80], rcx
        movzx ecx, byte[r8]
        mov qword[rbp - 112], rcx
        test sil, 51
        mov qword[rbp - 136], r15
        je avc_h264bsd_intra_prediction_LBB4_28
        mov r9, rax
        mov r14, qword[rbp - 168]
        lea rdi, [r14 + r15]
        lea ecx, [r15 + 1]
        mov r11b, byte[r14 + rcx]
        lea ecx, [r15 + 2]
        mov cl, byte[r14 + rcx]
        lea esi, [r15 + 3]
        mov al, byte[r14 + rsi]
        lea esi, [r15 + 4]
        mov r8b, byte[r14 + rsi]
        lea esi, [r15 + 5]
        mov dl, byte[r14 + rsi]
        mov byte[rbp - 42], dl
        lea esi, [r15 + 6]
        mov dl, byte[r14 + rsi]
        mov byte[rbp - 43], dl
        lea esi, [r15 + 7]
        mov dl, byte[r14 + rsi]
        mov byte[rbp - 104], dl
        lea esi, [r15 + 8]
        mov r15b, byte[r14 + rsi]
        jmp avc_h264bsd_intra_prediction_LBB4_31
avc_h264bsd_intra_prediction_LBB4_28:
        mov r9, rax
        lea r14d, [rax - 1]
        mov r11d, r14d
        shl r11d, 4
        lea ecx, [r11 + r15]
        inc ecx
        mov rdx, qword[rbp - 64]
        mov cl, byte[rdx + rcx]
        lea edi, [r11 + r15 + 2]
        mov al, byte[rdx + rdi]
        lea edi, [r11 + r15 + 3]
        mov r8b, byte[rdx + rdi]
        lea edi, [r11 + r15 + 4]
        mov dil, byte[rdx + rdi]
        mov byte[rbp - 42], dil
        lea edi, [r11 + r15 + 5]
        mov dil, byte[rdx + rdi]
        mov byte[rbp - 43], dil
        lea edi, [r11 + r15 + 6]
        mov dil, byte[rdx + rdi]
        mov byte[rbp - 104], dil
        lea edi, [r11 + r15]
        add r11d, r15d
        add r11d, 7
        mov r15b, byte[rdx + r11]
        mov r11b, byte[rdx + rdi]
        test si, 1285
        je avc_h264bsd_intra_prediction_LBB4_30
        mov edi, r14d
        add rdi, qword[rbp - 144]
        jmp avc_h264bsd_intra_prediction_LBB4_31
avc_h264bsd_intra_prediction_LBB4_30:
        dec edi
        add rdi, rdx
avc_h264bsd_intra_prediction_LBB4_31:
        movzx esi, r8b
        movzx r11d, r11b
        movzx edx, cl
        movzx ecx, al
        cmp r12d, 7
        je avc_h264bsd_intra_prediction_LBB4_64
        cmp r12d, 1
        mov rax, r9
        je avc_h264bsd_intra_prediction_LBB4_42
        movzx r14d, word[rbp - 80]
        cmp r12d, 2
        je avc_h264bsd_intra_prediction_LBB4_45
        cmp r12d, 3
        je avc_h264bsd_intra_prediction_LBB4_54
        movzx edi, byte[rdi]
        movzx r13d, di
        mov rdi, qword[rbp - 128]
        movzx r9d, di
        movzx r8d, r10w
        movzx r15d, word[rbp - 112]
        cmp r12d, 4
        je avc_h264bsd_intra_prediction_LBB4_58
        cmp r12d, 5
        je avc_h264bsd_intra_prediction_LBB4_60
        cmp r12d, 6
        je avc_h264bsd_intra_prediction_LBB4_62
        test r12d, r12d
        jne avc_h264bsd_intra_prediction_LBB4_68
        cmp dword[rbp - 84], 0
        mov r13d, 0
        mov r14, qword[rbp - 64]
        mov r15, qword[rbp - 72]
        mov r12, qword[rbp - 56]
        je avc_h264bsd_intra_prediction_LBB4_65
        shl edx, 8
        shl ecx, 16
        shl esi, 24
        or esi, ecx
        or esi, r11d
        or esi, edx
        jmp avc_h264bsd_intra_prediction_LBB4_41
avc_h264bsd_intra_prediction_LBB4_58:
        mov r12, r8
        test ebx, ebx
        sete dil
        mov r8b, byte[rbp - 41]
        xor r8b, 1
        or r8b, dil
        jne avc_h264bsd_intra_prediction_LBB4_65
        lea edi, [r11 + r9]
        add edi, 2
        lea edi, [rdi + 2*r13]
        shr edi, 2
        mov qword[rbp - 104], r9
        mov r9d, edi
        mov rbx, r11
        mov r11d, edi
        shl r11d, 8
        shl r9d, 16
        lea r8d, [rdx + 2*rbx]
        add r8d, 2
        add r8d, r13d
        shr r8d, 2
        mov r10d, r8d
        shl r10d, 16
        or r10d, r11d
        mov r11d, r8d
        shl r11d, 8
        shl r8d, 24
        or r8d, r9d
        lea r9d, [rcx + 2*rdx]
        add r9d, ebx
        add r9d, 2
        shr r9d, 2
        mov ebx, r9d
        shl ebx, 16
        or ebx, r11d
        add esi, edx
        add esi, 2
        lea ecx, [rsi + 2*rcx]
        and ecx, -4
        shl ecx, 22
        or ecx, edi
        or ecx, ebx
        mov rdx, qword[rbp - 104]
        lea r11d, [r12 + 2*rdx]
        add r11d, 2
        add r11d, r13d
        shl r9d, 24
        shr r11d, 2
        or r9d, r11d
        or r9d, r10d
        mov ebx, r11d
        shl ebx, 8
        or ebx, r8d
        shl edi, 24
        shl r11d, 16
        or r11d, edi
        lea esi, [rdx + 2*r12]
        lea edi, [r12 + r14]
        add edi, 2
        lea r8d, [r15 + rsi]
        add r8d, 2
        lea esi, [rdi + 2*r15]
        shr r8d, 2
        or ebx, r8d
        shl r8d, 8
        shr esi, 2
        or esi, r8d
        or esi, r11d
        jmp avc_h264bsd_intra_prediction_LBB4_44
avc_h264bsd_intra_prediction_LBB4_62:
        test ebx, ebx
        sete sil
        mov dil, byte[rbp - 41]
        xor dil, 1
        or dil, sil
        jne avc_h264bsd_intra_prediction_LBB4_65
        lea esi, [r9 + r11]
        add esi, 2
        mov rbx, r9
        lea r9d, [rsi + 2*r13]
        shr r9d, 2
        mov esi, r9d
        shl esi, 8
        lea edi, [rdx + 2*r11]
        add edi, r13d
        shl edi, 14
        add edi, 32768
        and edi, 1073676288
        or edi, esi
        add ecx, r11d
        lea ecx, [rcx + 2*rdx]
        lea esi, [rbx + r13]
        inc esi
        shr esi, 1
        mov edx, 255
        and esi, edx
        shl ecx, 22
        add ecx, 8388608
        and ecx, -16777216
        or ecx, edi
        or ecx, esi
        shl esi, 16
        lea edi, [r8 + 2*rbx]
        add edi, 2
        add edi, r13d
        shr edi, 2
        mov r10, r8
        mov r8d, edi
        shl r8d, 8
        or r8d, esi
        shl edi, 24
        shl r9d, 24
        or r9d, r8d
        lea esi, [rbx + r10]
        inc esi
        shr esi, 1
        and esi, edx
        or r9d, esi
        shl esi, 16
        or esi, edi
        lea edi, [rbx + 2*r10]
        add edi, 2
        add edi, r15d
        shr edi, 2
        mov ebx, edi
        shl ebx, 8
        or ebx, esi
        shl edi, 24
        lea r8d, [r10 + r15]
        inc r8d
        shr r8d, 1
        and r8d, edx
        or ebx, r8d
        shl r8d, 16
        or r8d, edi
        lea esi, [r10 + r14]
        add esi, 2
        mov edi, r15d
        shl edi, 7
        shl esi, 6
        add esi, edi
        lea edi, [r15 + r14]
        inc edi
        and esi, 65280
        or esi, r8d
        shr edi, 1
        and edi, edx
        or esi, edi
        jmp avc_h264bsd_intra_prediction_LBB4_44
avc_h264bsd_intra_prediction_LBB4_60:
        mov qword[rbp - 96], r8
        test ebx, ebx
        sete dil
        mov r8b, byte[rbp - 41]
        xor r8b, 1
        or r8b, dil
        jne avc_h264bsd_intra_prediction_LBB4_65
        lea r8d, [rdx + 2*r11]
        add r8d, 2
        add r8d, r13d
        shr r8d, 2
        mov edi, r8d
        shl r8d, 16
        mov qword[rbp - 104], r9
        add r9d, r11d
        add r9d, 2
        lea r10d, [r9 + 2*r13]
        shr r10d, 2
        lea r9d, [rdx + rsi]
        add r9d, 2
        lea r9d, [r9 + 2*rcx]
        and r9d, -4
        shl r9d, 22
        or r9d, r10d
        shl r10d, 8
        or r10d, r8d
        mov qword[rbp - 80], r15
        mov r15, r11
        add r11d, edx
        inc r11d
        shr r11d, 1
        mov r12, rdx
        mov edx, 255
        and r11d, edx
        mov ebx, r11d
        shl ebx, 8
        lea r8d, [rcx + r12]
        inc r8d
        shr r8d, 1
        mov r14d, r8d
        and r14d, edx
        shl r14d, 16
        or r14d, ebx
        lea ebx, [rcx + 2*r12]
        add ecx, esi
        shl ecx, 23
        add ecx, 8388608
        and ecx, -16777216
        or ecx, r14d
        lea esi, [r15 + r13]
        inc esi
        shr esi, 1
        and esi, edx
        or ecx, esi
        shl esi, 8
        shl r11d, 16
        or r11d, esi
        shl edi, 8
        lea r14d, [r15 + rbx]
        add r14d, 2
        shr r14d, 2
        mov esi, r14d
        shl esi, 16
        or esi, edi
        shl r8d, 24
        or r8d, r11d
        or r9d, esi
        mov rdx, qword[rbp - 96]
        mov rdi, qword[rbp - 104]
        lea esi, [rdx + 2*rdi]
        lea ebx, [rsi + r13]
        add ebx, 2
        shr ebx, 2
        or ebx, r8d
        lea esi, [rdi + 2*rdx]
        mov rdx, qword[rbp - 80]
        add esi, edx
        add esi, 2
        shl r14d, 24
        shr esi, 2
        or esi, r14d
        or esi, r10d
        jmp avc_h264bsd_intra_prediction_LBB4_44
avc_h264bsd_intra_prediction_LBB4_42:
        cmp dword[rbp - 96], 0
        je avc_h264bsd_intra_prediction_LBB4_65
        mov rdx, qword[rbp - 128]
        mov ecx, edx
        shl ecx, 24
        mov esi, edx
        shl esi, 16
        or esi, ecx
        mov ecx, edx
        shl ecx, 8
        or ecx, esi
        or ecx, edx
        mov esi, r10d
        shl esi, 24
        mov edi, r10d
        shl edi, 16
        or edi, esi
        mov r9d, r10d
        shl r9d, 8
        or r9d, edi
        or r9d, r10d
        mov rdx, qword[rbp - 112]
        mov esi, edx
        shl esi, 24
        mov edi, edx
        shl edi, 16
        or edi, esi
        mov ebx, edx
        shl ebx, 8
        or ebx, edi
        or ebx, edx
        mov rdx, qword[rbp - 80]
        mov esi, edx
        shl esi, 24
        mov edi, edx
        shl edi, 16
        or edi, esi
        mov esi, edx
        shl esi, 8
        or esi, edi
        or esi, edx
        jmp avc_h264bsd_intra_prediction_LBB4_44
avc_h264bsd_intra_prediction_LBB4_68:
        mov r11, r14
        cmp dword[rbp - 96], 0
        mov r13d, 0
        mov r14, qword[rbp - 64]
        mov r15, qword[rbp - 72]
        mov r12, qword[rbp - 56]
        je avc_h264bsd_intra_prediction_LBB4_65
        lea ecx, [r10 + rdi]
        inc ecx
        shr ecx, 1
        mov edx, 255
        and ecx, edx
        mov rbx, qword[rbp - 112]
        lea esi, [rbx + rdi]
        add esi, 2
        mov edi, r10d
        shl edi, 7
        shl esi, 6
        add esi, edi
        and esi, -256
        or esi, ecx
        mov ecx, 65535
        and esi, ecx
        lea edi, [r10 + rbx]
        inc edi
        shr edi, 1
        and edi, edx
        mov r9, qword[rbp - 80]
        add r10d, r9d
        lea r8d, [r10 + 2*rbx]
        add r8d, 2
        shr r8d, 2
        mov ecx, r8d
        shl r8d, 8
        lea r10d, [rbx + r9]
        inc r10d
        shr r10d, 1
        and r10d, edx
        lea r9d, [r9 + 2*r9]
        add ebx, r9d
        add ebx, 2
        shr ebx, 2
        mov r9d, ebx
        shl ebx, 8
        or ebx, r10d
        shl r10d, 16
        or r10d, r8d
        shl r9d, 24
        or r9d, r10d
        or r9d, edi
        shl edi, 16
        or edi, esi
        shl ecx, 24
        or ecx, edi
        mov rdx, r11
        mov edi, edx
        shl edi, 16
        or ebx, edi
        mov r8d, edx
        shl r8d, 24
        or ebx, r8d
        mov esi, edx
        shl esi, 8
        or esi, edi
        or esi, r8d
        or esi, edx
        jmp avc_h264bsd_intra_prediction_LBB4_70
avc_h264bsd_intra_prediction_LBB4_54:
        cmp dword[rbp - 84], 0
        je avc_h264bsd_intra_prediction_LBB4_65
        test r13d, r13d
        mov r9b, byte[rbp - 104]
        mov bl, byte[rbp - 43]
        mov r14b, byte[rbp - 42]
        jne avc_h264bsd_intra_prediction_LBB4_57
        mov r15d, r8d
        mov r9d, r8d
        mov ebx, r8d
        mov r14d, r8d
avc_h264bsd_intra_prediction_LBB4_57:
        lea edi, [rcx + r11]
        add edi, 2
        lea r10d, [rdi + 2*rdx]
        shr r10d, 2
        lea edi, [rsi + rdx]
        add edi, 2
        lea r11d, [rdi + 2*rcx]
        shr r11d, 2
        movzx r8d, r14b
        movzx ebx, bl
        movzx r14d, r9b
        lea edi, [r14 + r8]
        add edi, 2
        lea edi, [rdi + 2*rbx]
        shr edi, 2
        mov r9d, edi
        shl r9d, 24
        or r9d, r11d
        shl r11d, 8
        or r11d, r10d
        lea ecx, [rcx + 2*rsi]
        add ecx, 2
        add ecx, r8d
        shr ecx, 2
        mov r10d, ecx
        add esi, ebx
        add esi, 2
        movzx r12d, r15b
        add ebx, r12d
        lea r15d, [rbx + 2*r14]
        add r15d, 2
        shr r15d, 2
        mov ebx, r15d
        shl ebx, 24
        or ebx, ecx
        mov r13d, ecx
        shl r13d, 16
        lea ecx, [rsi + 2*r8]
        shr ecx, 2
        mov r8d, ecx
        lea esi, [r12 + 2*r12]
        add esi, r14d
        add esi, 2
        mov r14d, ecx
        and esi, -4
        shl esi, 22
        or esi, ecx
        shl ecx, 24
        or ecx, r13d
        shl r10d, 8
        or ecx, r11d
        shl r8d, 16
        or r8d, r10d
        shl r14d, 8
        or r9d, r8d
        mov r8d, edi
        shl r8d, 16
        or r8d, r14d
        shl edi, 8
        or ebx, r8d
        shl r15d, 16
        or r15d, edi
        or esi, r15d
        jmp avc_h264bsd_intra_prediction_LBB4_44
avc_h264bsd_intra_prediction_LBB4_45:
        mov rbx, r14
        movzx edi, word[rbp - 128]
        movzx r9d, r10w
        movzx r8d, word[rbp - 112]
        cmp byte[rbp - 41], 0
        mov r13d, 0
        mov r14, qword[rbp - 64]
        mov r15, qword[rbp - 72]
        mov r12, qword[rbp - 56]
        je avc_h264bsd_intra_prediction_LBB4_47
        add edi, r9d
        add ebx, r8d
        add ebx, edi
        add esi, ecx
        add esi, edx
        add esi, ebx
        lea ecx, [r11 + rsi]
        add ecx, 4
        movzx ecx, cx
        shr ecx, 3
        jmp avc_h264bsd_intra_prediction_LBB4_53
avc_h264bsd_intra_prediction_LBB4_64:
        cmp dword[rbp - 84], 0
        je avc_h264bsd_intra_prediction_LBB4_65
        mov rax, r9
        test r13d, r13d
        movzx r8d, byte[rbp - 104]
        cmove r8d, esi
        movzx r9d, byte[rbp - 43]
        cmove r9d, esi
        movzx edi, byte[rbp - 42]
        cmove edi, esi
        lea ebx, [rsi + rcx]
        inc ebx
        shr ebx, 1
        mov r12d, 255
        and ebx, r12d
        mov qword[rbp - 96], r11
        mov r11d, ebx
        and edi, r12d
        lea r15d, [rsi + rdi]
        inc r15d
        lea r14d, [rcx + 2*rsi]
        add r14d, 2
        mov r10d, r15d
        shl ebx, 8
        shl r15d, 15
        and r15d, 16711680
        or r15d, ebx
        lea r13d, [rsi + rdx]
        add r13d, 2
        and r9d, r12d
        add esi, r9d
        add esi, 2
        mov qword[rbp - 80], rsi
        and r8d, r12d
        add r8d, edi
        lea esi, [r8 + 2*r9]
        mov ebx, r9d
        add ebx, edi
        shl ebx, 23
        mov r8d, 8388608
        add ebx, r8d
        mov r8d, -16777216
        and ebx, r8d
        or ebx, r15d
        lea r9d, [rcx + rdx]
        inc r9d
        lea r8d, [r13 + 2*rcx]
        mov r15, qword[rbp - 96]
        add ecx, r15d
        add ecx, 2
        add r15d, edx
        inc r15d
        shr r15d, 1
        shr r9d, 1
        and r9d, r12d
        or ebx, r9d
        shl r9d, 8
        and r15d, r12d
        or r15d, r9d
        shl r11d, 16
        or r11d, r15d
        shr r10d, 1
        shl r10d, 24
        or r10d, r11d
        lea ecx, [rcx + 2*rdx]
        add r14d, edi
        shr r14d, 2
        mov r11d, r14d
        mov rdx, qword[rbp - 80]
        lea edi, [rdx + 2*rdi]
        shr edi, 2
        mov r9d, edi
        shl r14d, 8
        shl edi, 16
        or edi, r14d
        shl esi, 22
        mov edx, 8388608
        add esi, edx
        mov edx, -16777216
        and esi, edx
        or esi, edi
        shr ecx, 2
        shr r8d, 2
        or esi, r8d
        shl r8d, 8
        or r8d, ecx
        shl r11d, 16
        or r11d, r8d
        shl r9d, 24
        or r9d, r11d
        mov ecx, r10d
avc_h264bsd_intra_prediction_LBB4_44:
        xor r13d, r13d
        mov r14, qword[rbp - 64]
        mov r15, qword[rbp - 72]
        mov r12, qword[rbp - 56]
        jmp avc_h264bsd_intra_prediction_LBB4_70
avc_h264bsd_intra_prediction_LBB4_47:
        cmp dword[rbp - 96], 0
        je avc_h264bsd_intra_prediction_LBB4_49
        add edi, r9d
        add edi, ebx
        lea ecx, [r8 + rdi]
        add ecx, 2
        jmp avc_h264bsd_intra_prediction_LBB4_52
avc_h264bsd_intra_prediction_LBB4_49:
        cmp dword[rbp - 84], 0
        je avc_h264bsd_intra_prediction_LBB4_50
        add esi, ecx
        add esi, edx
        lea ecx, [r11 + rsi]
        add ecx, 2
avc_h264bsd_intra_prediction_LBB4_52:
        shr ecx, 2
avc_h264bsd_intra_prediction_LBB4_53:
        movzx ecx, cx
        mov edi, ecx
        mov esi, ecx
        shl esi, 8
        or esi, ecx
        shl ecx, 24
        shl edi, 16
        or edi, ecx
        or esi, edi
avc_h264bsd_intra_prediction_LBB4_41:
        mov ebx, esi
        mov r9d, esi
        mov ecx, esi
avc_h264bsd_intra_prediction_LBB4_70:
        shl eax, 4
        add eax, dword[rbp - 136]
        mov dword[r14 + rax], ecx
        mov dword[r14 + rax + 16], r9d
        mov dword[r14 + rax + 32], ebx
        mov dword[r14 + rax + 48], esi
        mov rbx, qword[rbp - 152]
        lea rsi, [rbx + r15]
        mov rdi, r14
        mov edx, r12d
        call h264bsdAddResidual
        inc r12
        add r15, 64
        add qword[rbp - 160], 4
        jmp avc_h264bsd_intra_prediction_LBB4_1
avc_h264bsd_intra_prediction_LBB4_50:
        mov cx, 128
        jmp avc_h264bsd_intra_prediction_LBB4_53
avc_h264bsd_intra_prediction_LBB4_65:
        push 1
        pop rax
        mov r13d, eax
avc_h264bsd_intra_prediction_LBB4_66:
        mov eax, r13d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdIntraChromaPrediction:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 76], r9d
        mov qword[rbp - 72], r8
        mov qword[rbp - 64], rcx
        mov r15, rdx
        mov r13, rsi
        mov rbx, rdi
        mov r14d, dword[rbp + 16]
        mov rsi, qword[rdi + 224]
        call h264bsdIsNeighbourAvailable
        mov dword[rbp - 52], eax
        test eax, eax
        sete al
        test r14d, r14d
        sete cl
        or cl, al
        jne avc_h264bsd_intra_prediction_LBB5_2
        mov rax, qword[rbx + 224]
        mov edi, dword[rax]
        call h264bsdMbPartPredMode
        xor ecx, ecx
        cmp eax, 2
        mov eax, dword[rbp - 52]
        cmove eax, ecx
        mov dword[rbp - 52], eax
avc_h264bsd_intra_prediction_LBB5_2:
        test r14d, r14d
        sete r12b
        mov rsi, qword[rbx + 232]
        mov rdi, rbx
        call h264bsdIsNeighbourAvailable
        mov dword[rbp - 44], eax
        test eax, eax
        sete al
        or al, r12b
        jne avc_h264bsd_intra_prediction_LBB5_4
        mov rax, qword[rbx + 232]
        mov edi, dword[rax]
        call h264bsdMbPartPredMode
        xor ecx, ecx
        cmp eax, 2
        mov eax, dword[rbp - 44]
        cmove eax, ecx
        mov dword[rbp - 44], eax
avc_h264bsd_intra_prediction_LBB5_4:
        test r14d, r14d
        sete r14b
        mov rsi, qword[rbx + 248]
        mov rdi, rbx
        call h264bsdIsNeighbourAvailable
        test eax, eax
        sete cl
        or cl, r14b
        jne avc_h264bsd_intra_prediction_LBB5_6
        mov rax, qword[rbx + 248]
        mov edi, dword[rax]
        call h264bsdMbPartPredMode
        mov ecx, eax
        xor eax, eax
        cmp ecx, 2
        setne al
avc_h264bsd_intra_prediction_LBB5_6:
        cmp dword[rbp - 52], 0
        setne cl
        cmp dword[rbp - 44], 0
        setne dl
        and dl, cl
        test eax, eax
        setne al
        mov byte[rbp - 46], dl
        and al, dl
        mov byte[rbp - 45], al
        push 16
        pop rbx
        xor ecx, ecx
avc_h264bsd_intra_prediction_LBB5_7:
        cmp ecx, 2
        mov eax, dword[rbp - 76]
        je avc_h264bsd_intra_prediction_LBB5_8
        cmp eax, 2
        mov dword[rbp - 80], ecx
        je avc_h264bsd_intra_prediction_LBB5_38
        cmp eax, 1
        je avc_h264bsd_intra_prediction_LBB5_34
        test eax, eax
        jne avc_h264bsd_intra_prediction_LBB5_43
        cmp byte[rbp - 46], 0
        je avc_h264bsd_intra_prediction_LBB5_15
        mov rdx, qword[rbp - 64]
        movd xmm0, dword[rdx + 1]
        mov rax, qword[rbp - 72]
        movd xmm1, dword[rax]
        pxor xmm2, xmm2
        punpcklbw xmm0, xmm2
        punpcklwd xmm0, xmm2
        punpcklbw xmm1, xmm2
        punpcklwd xmm1, xmm2
        paddd xmm1, xmm0
        pshufd xmm0, xmm1, 238
        paddd xmm0, xmm1
        pshufd xmm1, xmm0, 85
        paddd xmm1, xmm0
        movd ecx, xmm1
        add ecx, 4
        shr ecx, 3
        movd xmm0, dword[rdx + 5]
        jmp avc_h264bsd_intra_prediction_LBB5_17
avc_h264bsd_intra_prediction_LBB5_34:
        cmp dword[rbp - 52], 0
        je avc_h264bsd_intra_prediction_LBB5_39
        xor eax, eax
avc_h264bsd_intra_prediction_LBB5_36:
        cmp eax, 8
        je avc_h264bsd_intra_prediction_LBB5_46
        mov rdx, qword[rbp - 72]
        mov cl, byte[rdx + rax]
        mov byte[r13 + 8*rax], cl
        mov byte[r13 + 8*rax + 1], cl
        mov cl, byte[rdx + rax]
        mov byte[r13 + 8*rax + 2], cl
        mov byte[r13 + 8*rax + 3], cl
        mov cl, byte[rdx + rax]
        mov byte[r13 + 8*rax + 4], cl
        mov byte[r13 + 8*rax + 5], cl
        mov cl, byte[rdx + rax]
        mov byte[r13 + 8*rax + 6], cl
        mov byte[r13 + 8*rax + 7], cl
        inc rax
        jmp avc_h264bsd_intra_prediction_LBB5_36
avc_h264bsd_intra_prediction_LBB5_38:
        cmp dword[rbp - 44], 0
        je avc_h264bsd_intra_prediction_LBB5_39
        push 1
        pop rax
avc_h264bsd_intra_prediction_LBB5_41:
        cmp eax, 9
        je avc_h264bsd_intra_prediction_LBB5_46
        mov rdx, qword[rbp - 64]
        mov cl, byte[rdx + rax]
        mov byte[r13 + rax - 1], cl
        mov byte[r13 + rax + 7], cl
        mov cl, byte[rdx + rax]
        mov byte[r13 + rax + 15], cl
        mov byte[r13 + rax + 23], cl
        mov cl, byte[rdx + rax]
        mov byte[r13 + rax + 31], cl
        mov byte[r13 + rax + 39], cl
        mov cl, byte[rdx + rax]
        mov byte[r13 + rax + 47], cl
        mov byte[r13 + rax + 55], cl
        inc rax
        jmp avc_h264bsd_intra_prediction_LBB5_41
avc_h264bsd_intra_prediction_LBB5_43:
        cmp byte[rbp - 45], 0
        je avc_h264bsd_intra_prediction_LBB5_39
        mov r9, qword[rbp - 64]
        movzx eax, byte[r9 + 8]
        mov r10, qword[rbp - 72]
        movzx ecx, byte[r10 + 7]
        lea edx, [rcx + rax]
        shl edx, 4
        movzx esi, byte[r9 + 5]
        movzx edi, byte[r9 + 3]
        sub esi, edi
        movzx edi, byte[r9 + 6]
        movzx r8d, byte[r9 + 2]
        sub edi, r8d
        lea esi, [rsi + 2*rdi]
        movzx edi, byte[r9 + 7]
        movzx r8d, byte[r9 + 1]
        sub edi, r8d
        lea edi, [rdi + 2*rdi]
        add edi, esi
        movzx esi, byte[r9]
        sub eax, esi
        lea eax, [rdi + 4*rax]
        imul eax, eax, 17
        add eax, 16
        sar eax, 5
        movzx edi, byte[r10 + 4]
        movzx r8d, byte[r10 + 2]
        sub edi, r8d
        movzx r8d, byte[r10 + 5]
        movzx r9d, byte[r10 + 1]
        sub r8d, r9d
        movzx r9d, byte[r10 + 6]
        movzx r10d, byte[r10]
        sub r9d, r10d
        lea r9d, [r9 + 2*r9]
        sub ecx, esi
        lea ecx, [rdi + 4*rcx]
        lea ecx, [rcx + 2*r8]
        add ecx, r9d
        imul ecx, ecx, 17
        add ecx, 16
        sar ecx, 5
        imul esi, ecx, -3
        add edx, esi
        add edx, 16
        imul esi, eax, -3
        mov qword[rbp - 88], rsi
        lea edi, [rax + rax]
        lea r8d, [rax + 2*rax]
        lea r9d, [4*rax]
        mov rsi, rax
        mov r10d, eax
        neg r10d
        mov r11d, edi
        neg r11d
        xor r14d, r14d
avc_h264bsd_intra_prediction_LBB5_45:
        cmp r14d, 8
        je avc_h264bsd_intra_prediction_LBB5_46
        mov r12, r15
        mov rax, qword[rbp - 88]
        lea r15d, [rax + rdx]
        sar r15d, 5
        movsxd r15, r15d
        lea rax, [h264bsdClip]
        mov r15b, byte[r15 + rax + 512]
        mov byte[r13 + 8*r14], r15b
        lea r15d, [r11 + rdx]
        sar r15d, 5
        movsxd r15, r15d
        mov r15b, byte[r15 + rax + 512]
        mov byte[r13 + 8*r14 + 1], r15b
        lea r15d, [r10 + rdx]
        sar r15d, 5
        movsxd r15, r15d
        mov r15b, byte[r15 + rax + 512]
        mov byte[r13 + 8*r14 + 2], r15b
        mov r15d, edx
        sar r15d, 5
        movsxd r15, r15d
        mov r15b, byte[r15 + rax + 512]
        mov byte[r13 + 8*r14 + 3], r15b
        lea r15d, [rsi + rdx]
        sar r15d, 5
        movsxd r15, r15d
        mov r15b, byte[r15 + rax + 512]
        mov byte[r13 + 8*r14 + 4], r15b
        lea r15d, [rdi + rdx]
        sar r15d, 5
        movsxd r15, r15d
        mov r15b, byte[r15 + rax + 512]
        mov byte[r13 + 8*r14 + 5], r15b
        lea r15d, [r8 + rdx]
        sar r15d, 5
        movsxd r15, r15d
        mov r15b, byte[r15 + rax + 512]
        mov byte[r13 + 8*r14 + 6], r15b
        lea r15d, [r9 + rdx]
        sar r15d, 5
        movsxd r15, r15d
        mov r15b, byte[r15 + rax + 512]
        mov byte[r13 + 8*r14 + 7], r15b
        mov r15, r12
        add edx, ecx
        inc r14
        jmp avc_h264bsd_intra_prediction_LBB5_45
avc_h264bsd_intra_prediction_LBB5_15:
        cmp dword[rbp - 44], 0
        je avc_h264bsd_intra_prediction_LBB5_18
        mov rax, qword[rbp - 64]
        movd xmm0, dword[rax + 1]
        pxor xmm2, xmm2
        punpcklbw xmm0, xmm2
        pshufd xmm1, xmm0, 85
        paddw xmm1, xmm0
        movdqa xmm0, xmm1
        psrld xmm0, 16
        paddw xmm0, xmm1
        pextrw ecx, xmm0, 0
        add ecx, 2
        shr ecx, 2
        movd xmm0, dword[rax + 5]
avc_h264bsd_intra_prediction_LBB5_17:
        punpcklbw xmm0, xmm2
        pshufd xmm1, xmm0, 85
        paddw xmm1, xmm0
        movdqa xmm0, xmm1
        psrld xmm0, 16
        paddw xmm0, xmm1
        pextrw edx, xmm0, 0
        add edx, 2
        shr edx, 2
avc_h264bsd_intra_prediction_LBB5_21:
        xor eax, eax
avc_h264bsd_intra_prediction_LBB5_22:
        cmp eax, 32
        je avc_h264bsd_intra_prediction_LBB5_24
        mov byte[r13 + rax], cl
        mov byte[r13 + rax + 1], cl
        mov byte[r13 + rax + 2], cl
        mov byte[r13 + rax + 3], cl
        mov byte[r13 + rax + 4], dl
        mov byte[r13 + rax + 5], dl
        mov byte[r13 + rax + 6], dl
        mov byte[r13 + rax + 7], dl
        add rax, 8
        jmp avc_h264bsd_intra_prediction_LBB5_22
avc_h264bsd_intra_prediction_LBB5_24:
        cmp dword[rbp - 52], 0
        je avc_h264bsd_intra_prediction_LBB5_28
        mov rdi, qword[rbp - 72]
        movzx ecx, byte[rdi + 4]
        movzx esi, byte[rdi + 5]
        add esi, ecx
        movzx edx, byte[rdi + 6]
        add edx, esi
        movzx esi, byte[rdi + 7]
        lea ecx, [rsi + rdx]
        add ecx, 2
        shr ecx, 2
        cmp dword[rbp - 44], 0
        je avc_h264bsd_intra_prediction_LBB5_26
        mov rdi, qword[rbp - 64]
        movd xmm0, dword[rdi + 5]
        pxor xmm1, xmm1
        punpcklbw xmm0, xmm1
        pshufd xmm1, xmm0, 85
        paddw xmm1, xmm0
        movdqa xmm0, xmm1
        psrld xmm0, 16
        paddw xmm0, xmm1
        pextrw edi, xmm0, 0
        add edi, esi
        add edx, edi
        add edx, 4
        shr edx, 3
        jmp avc_h264bsd_intra_prediction_LBB5_31
avc_h264bsd_intra_prediction_LBB5_28:
        cmp dword[rbp - 44], 0
        je avc_h264bsd_intra_prediction_LBB5_29
        mov rdx, qword[rbp - 64]
        movd xmm0, dword[rdx + 1]
        pxor xmm2, xmm2
        punpcklbw xmm0, xmm2
        pshufd xmm1, xmm0, 85
        paddw xmm1, xmm0
        movdqa xmm0, xmm1
        psrld xmm0, 16
        paddw xmm0, xmm1
        pextrw ecx, xmm0, 0
        add ecx, 2
        shr ecx, 2
        movd xmm0, dword[rdx + 5]
        punpcklbw xmm0, xmm2
        pshufd xmm1, xmm0, 85
        paddw xmm1, xmm0
        movdqa xmm0, xmm1
        psrld xmm0, 16
        paddw xmm0, xmm1
        pextrw edx, xmm0, 0
        add edx, 2
        shr edx, 2
        jmp avc_h264bsd_intra_prediction_LBB5_31
avc_h264bsd_intra_prediction_LBB5_26:
        mov edx, ecx
        jmp avc_h264bsd_intra_prediction_LBB5_31
avc_h264bsd_intra_prediction_LBB5_18:
        cmp dword[rbp - 52], 0
        je avc_h264bsd_intra_prediction_LBB5_19
        mov rax, qword[rbp - 72]
        movd xmm0, dword[rax]
        pxor xmm1, xmm1
        punpcklbw xmm0, xmm1
        pshufd xmm1, xmm0, 85
        paddw xmm1, xmm0
        movdqa xmm0, xmm1
        psrld xmm0, 16
        paddw xmm0, xmm1
        pextrw ecx, xmm0, 0
        add ecx, 2
        shr ecx, 2
        mov edx, ecx
        jmp avc_h264bsd_intra_prediction_LBB5_21
avc_h264bsd_intra_prediction_LBB5_29:
        mov ecx, 128
        mov edx, 128
avc_h264bsd_intra_prediction_LBB5_31:
        add rax, r13
        push -4
        pop rsi
avc_h264bsd_intra_prediction_LBB5_32:
        test esi, esi
        je avc_h264bsd_intra_prediction_LBB5_46
        mov byte[rax], cl
        mov byte[rax + 1], cl
        mov byte[rax + 2], cl
        mov byte[rax + 3], cl
        mov byte[rax + 4], dl
        mov byte[rax + 5], dl
        mov byte[rax + 6], dl
        mov byte[rax + 7], dl
        add rax, 8
        inc esi
        jmp avc_h264bsd_intra_prediction_LBB5_32
avc_h264bsd_intra_prediction_LBB5_46:
        xor r14d, r14d
avc_h264bsd_intra_prediction_LBB5_47:
        cmp r14, 256
        je avc_h264bsd_intra_prediction_LBB5_49
        lea rsi, [r15 + r14]
        mov rdi, r13
        mov edx, ebx
        call h264bsdAddResidual
        inc ebx
        add r14, 64
        jmp avc_h264bsd_intra_prediction_LBB5_47
avc_h264bsd_intra_prediction_LBB5_49:
        add r13, 64
        add qword[rbp - 64], 9
        add qword[rbp - 72], 8
        add r15, 256
        mov ecx, dword[rbp - 80]
        inc ecx
        jmp avc_h264bsd_intra_prediction_LBB5_7
avc_h264bsd_intra_prediction_LBB5_19:
        mov ecx, 128
        mov edx, 128
        jmp avc_h264bsd_intra_prediction_LBB5_21
avc_h264bsd_intra_prediction_LBB5_8:
        xor eax, eax
        jmp avc_h264bsd_intra_prediction_LBB5_9
avc_h264bsd_intra_prediction_LBB5_39:
        push 1
        pop rax
avc_h264bsd_intra_prediction_LBB5_9:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdAddResidual:
        cmp dword[rsi], 16777215
        je avc_h264bsd_intra_prediction_LBB6_5
        push rbp
        mov rbp, rsp
        mov r8d, edx
        and r8d, 3
        xor ecx, ecx
        cmp edx, 16
        setb cl
        lea rax, [8*rcx + 8]
        cmovb r8d, edx
        lea rdx, [h264bsdBlockX]
        mov edx, dword[rdx + 4*r8]
        lea r9, [h264bsdBlockY]
        mov r8d, dword[r9 + 4*r8]
        add cl, 3
        shl r8d, cl
        add r8, rdx
        lea rcx, [rdi + r8]
        add rcx, 3
        xor edx, edx
        lea rdi, [h264bsdClip+512]
avc_h264bsd_intra_prediction_LBB6_2:
        cmp edx, 64
        je avc_h264bsd_intra_prediction_LBB6_4
        movsxd r8, dword[rsi + rdx]
        movzx r9d, byte[rcx - 3]
        movsxd r10, dword[rsi + rdx + 4]
        movzx r11d, byte[rcx - 2]
        add r9, r8
        mov r8b, byte[rdi + r9]
        mov byte[rcx - 3], r8b
        movsxd r8, dword[rsi + rdx + 8]
        movzx r9d, byte[rcx - 1]
        add r11, r10
        mov r10b, byte[rdi + r11]
        mov byte[rcx - 2], r10b
        movsxd r10, dword[rsi + rdx + 12]
        movzx r11d, byte[rcx]
        add r9, r8
        mov r8b, byte[rdi + r9]
        add r11, r10
        mov r9b, byte[rdi + r11]
        mov byte[rcx - 1], r8b
        mov byte[rcx], r9b
        add rdx, 16
        add rcx, rax
        jmp avc_h264bsd_intra_prediction_LBB6_2
avc_h264bsd_intra_prediction_LBB6_4:
        pop rbp
avc_h264bsd_intra_prediction_LBB6_5:
        ret
        align 16
h264bsdBlockX:
        dd 0
        dd 4
        dd 0
        dd 4
        dd 8
        dd 12
        dd 8
        dd 12
        dd 0
        dd 4
        dd 0
        dd 4
        dd 8
        dd 12
        dd 8
        dd 12
        align 16
h264bsdBlockY:
        dd 0
        dd 0
        dd 4
        dd 4
        dd 0
        dd 0
        dd 4
        dd 4
        dd 8
        dd 8
        dd 12
        dd 12
        dd 8
        dd 8
        dd 12
        dd 12
        align 16
h264bsdClip:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255
; Generated native x86-64 assembly.
h264bsdDecodeMacroblockLayer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r12d, r8d
        mov r15d, ecx
        mov r13, rdx
        mov r14, rsi
        mov rbx, rdi
        mov edx, 2088
        mov rdi, rsi
        xor esi, esi
        call memset
        lea rsi, [rbp - 68]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        push 1
        pop rdx
        cmp r15d, 7
        je avc_h264bsd_macroblock_layer_LBB0_2
        cmp r15d, 2
        jne avc_h264bsd_macroblock_layer_LBB0_3
avc_h264bsd_macroblock_layer_LBB0_2:
        mov r15d, dword[rbp - 68]
        add r15d, 6
        jmp avc_h264bsd_macroblock_layer_LBB0_4
avc_h264bsd_macroblock_layer_LBB0_3:
        mov r15d, dword[rbp - 68]
        inc r15d
avc_h264bsd_macroblock_layer_LBB0_4:
        cmp r15d, 32
        setae cl
        test eax, eax
        setne al
        or al, cl
        je avc_h264bsd_macroblock_layer_LBB0_6
        mov r13d, edx
        jmp avc_h264bsd_macroblock_layer_LBB0_79
avc_h264bsd_macroblock_layer_LBB0_6:
        mov dword[r14], r15d
        cmp r15d, 31
        jne avc_h264bsd_macroblock_layer_LBB0_10
        push 1
        pop r13
avc_h264bsd_macroblock_layer_LBB0_8:
        mov rdi, rbx
        call h264bsdIsByteAligned
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_28
        mov rdi, rbx
        mov esi, r13d
        call h264bsdGetBits
        test eax, eax
        je avc_h264bsd_macroblock_layer_LBB0_8
        jmp avc_h264bsd_macroblock_layer_LBB0_79
avc_h264bsd_macroblock_layer_LBB0_10:
        mov dword[rbp - 56], r12d
        xor r12d, r12d
        cmp r15d, 6
        setne r12b
        push 2
        pop rax
        cmovb r12d, eax
        mov qword[rbp - 64], rbx
        mov qword[rbp - 104], r13
        mov dword[rbp - 80], r15d
        mov dword[rbp - 96], r12d
        jae avc_h264bsd_macroblock_layer_LBB0_17
        mov edi, r15d
        call h264bsdNumMbPart
        cmp eax, 4
        jne avc_h264bsd_macroblock_layer_LBB0_17
        xor r12d, r12d
        lea r15, [rbp - 44]
avc_h264bsd_macroblock_layer_LBB0_13:
        cmp r12, 4
        je avc_h264bsd_macroblock_layer_LBB0_43
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_51
        mov eax, dword[rbp - 44]
        cmp eax, 3
        ja avc_h264bsd_macroblock_layer_LBB0_51
        mov dword[r14 + 4*r12 + 176], eax
        inc r12
        jmp avc_h264bsd_macroblock_layer_LBB0_13
avc_h264bsd_macroblock_layer_LBB0_17:
        cmp r12d, 2
        je avc_h264bsd_macroblock_layer_LBB0_32
        cmp r12d, 1
        je avc_h264bsd_macroblock_layer_LBB0_50
        mov qword[rbp - 56], r14
        xor r13d, r13d
        xor r12d, r12d
        mov r14, qword[rbp - 64]
avc_h264bsd_macroblock_layer_LBB0_20:
        cmp r13d, 2
        je avc_h264bsd_macroblock_layer_LBB0_49
        mov rdi, rbx
        call h264bsdShowBits32
        mov r15d, eax
        xor eax, eax
        xor ecx, ecx
        mov rdi, qword[rbp - 56]
avc_h264bsd_macroblock_layer_LBB0_22:
        lea ebx, [r12 + rax]
        cmp eax, 8
        je avc_h264bsd_macroblock_layer_LBB0_26
        mov edx, r15d
        shr edx, 31
        mov esi, ebx
        mov dword[rdi + 4*rsi + 12], edx
        lea edx, [r15 + r15]
        test r15d, r15d
        js avc_h264bsd_macroblock_layer_LBB0_25
        shr edx, 29
        mov dword[rdi + 4*rsi + 76], edx
        shl r15d, 4
        inc ecx
        mov edx, r15d
avc_h264bsd_macroblock_layer_LBB0_25:
        inc eax
        mov r15d, edx
        jmp avc_h264bsd_macroblock_layer_LBB0_22
avc_h264bsd_macroblock_layer_LBB0_26:
        lea esi, [rcx + 2*rcx]
        add esi, 8
        mov rdi, r14
        call h264bsdFlushBits
        inc r13d
        mov r12d, ebx
        mov rbx, r14
        cmp eax, -1
        jne avc_h264bsd_macroblock_layer_LBB0_20
        mov r14, qword[rbp - 56]
        jmp avc_h264bsd_macroblock_layer_LBB0_51
avc_h264bsd_macroblock_layer_LBB0_28:
        push 82
        pop r12
        push 8
        pop r15
avc_h264bsd_macroblock_layer_LBB0_29:
        cmp r12d, 466
        je avc_h264bsd_macroblock_layer_LBB0_78
        mov rdi, rbx
        mov esi, r15d
        call h264bsdGetBits
        mov dword[rbp - 68], eax
        cmp eax, -1
        je avc_h264bsd_macroblock_layer_LBB0_79
        mov dword[r14 + 4*r12], eax
        inc r12
        jmp avc_h264bsd_macroblock_layer_LBB0_29
avc_h264bsd_macroblock_layer_LBB0_32:
        mov edi, r15d
        call h264bsdNumMbPart
        mov r13d, eax
        cmp dword[rbp - 56], 2
        jb avc_h264bsd_macroblock_layer_LBB0_38
        setne al
        movzx eax, al
        mov dword[rbp - 64], eax
        xor r15d, r15d
        push 1
        pop r12
avc_h264bsd_macroblock_layer_LBB0_34:
        cmp r13d, r15d
        je avc_h264bsd_macroblock_layer_LBB0_38
        mov rdi, rbx
        lea rsi, [rbp - 44]
        mov edx, dword[rbp - 64]
        call h264bsdDecodeExpGolombTruncated
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_69
        mov eax, dword[rbp - 44]
        cmp eax, dword[rbp - 56]
        jae avc_h264bsd_macroblock_layer_LBB0_69
        mov dword[r14 + 4*r15 + 144], eax
        inc r15
        jmp avc_h264bsd_macroblock_layer_LBB0_34
avc_h264bsd_macroblock_layer_LBB0_38:
        lea r15, [rbp - 72]
        xor r12d, r12d
avc_h264bsd_macroblock_layer_LBB0_39:
        cmp r13d, r12d
        je avc_h264bsd_macroblock_layer_LBB0_53
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_67
        movzx eax, word[rbp - 72]
        mov word[r14 + 4*r12 + 160], ax
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_67
        movzx eax, word[rbp - 72]
        mov word[r14 + 4*r12 + 162], ax
        inc r12
        jmp avc_h264bsd_macroblock_layer_LBB0_39
avc_h264bsd_macroblock_layer_LBB0_43:
        cmp dword[rbp - 56], 2
        setb al
        cmp dword[rbp - 80], 5
        sete cl
        or cl, al
        jne avc_h264bsd_macroblock_layer_LBB0_54
        xor r13d, r13d
        cmp dword[rbp - 56], 3
        setae r13b
        xor r12d, r12d
        lea r15, [rbp - 44]
avc_h264bsd_macroblock_layer_LBB0_45:
        cmp r12, 4
        je avc_h264bsd_macroblock_layer_LBB0_54
        mov rdi, rbx
        mov rsi, r15
        mov edx, r13d
        call h264bsdDecodeExpGolombTruncated
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_51
        mov eax, dword[rbp - 44]
        cmp eax, dword[rbp - 56]
        jae avc_h264bsd_macroblock_layer_LBB0_51
        mov dword[r14 + 4*r12 + 192], eax
        inc r12
        jmp avc_h264bsd_macroblock_layer_LBB0_45
avc_h264bsd_macroblock_layer_LBB0_49:
        mov dword[rbp - 44], r15d
        mov r14, qword[rbp - 56]
avc_h264bsd_macroblock_layer_LBB0_50:
        lea r15, [rbp - 44]
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        setne cl
        mov eax, dword[r15]
        cmp eax, 4
        setae dl
        or dl, cl
        je avc_h264bsd_macroblock_layer_LBB0_52
avc_h264bsd_macroblock_layer_LBB0_51:
        push 1
        pop r12
        jmp avc_h264bsd_macroblock_layer_LBB0_69
avc_h264bsd_macroblock_layer_LBB0_52:
        mov dword[r14 + 140], eax
avc_h264bsd_macroblock_layer_LBB0_53:
        xor r12d, r12d
        jmp avc_h264bsd_macroblock_layer_LBB0_69
avc_h264bsd_macroblock_layer_LBB0_54:
        lea rax, [r14 + 208]
        mov qword[rbp - 88], rax
        xor r12d, r12d
        lea r15, [rbp - 72]
        xor ecx, ecx
avc_h264bsd_macroblock_layer_LBB0_55:
        cmp rcx, 4
        je avc_h264bsd_macroblock_layer_LBB0_69
        mov qword[rbp - 56], rcx
        mov r13d, dword[r14 + 4*rcx + 176]
        lea eax, [r13 - 1]
        cmp eax, 2
        jae avc_h264bsd_macroblock_layer_LBB0_58
        xor r13d, r13d
        push 2
        jmp avc_h264bsd_macroblock_layer_LBB0_60
avc_h264bsd_macroblock_layer_LBB0_58:
        push 1
        pop rax
        test r13d, r13d
        je avc_h264bsd_macroblock_layer_LBB0_61
        xor r13d, r13d
        push 4
avc_h264bsd_macroblock_layer_LBB0_60:
        pop rax
avc_h264bsd_macroblock_layer_LBB0_61:
        mov r12, qword[rbp - 56]
        shl r12, 4
        add r12, qword[rbp - 88]
avc_h264bsd_macroblock_layer_LBB0_62:
        sub eax, 1
        mov dword[rbp - 44], eax
        jb avc_h264bsd_macroblock_layer_LBB0_66
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_67
        movzx eax, word[rbp - 72]
        mov rdi, rbx
        mov ebx, r13d
        mov word[r12 + 4*rbx], ax
        mov rsi, r15
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_68
        lea rax, [r12 + 4*rbx]
        movzx ecx, word[rbp - 72]
        mov word[rax + 2], cx
        inc r13d
        mov eax, dword[rbp - 44]
        mov rbx, qword[rbp - 64]
        jmp avc_h264bsd_macroblock_layer_LBB0_62
avc_h264bsd_macroblock_layer_LBB0_66:
        mov rcx, qword[rbp - 56]
        inc rcx
        xor r12d, r12d
        jmp avc_h264bsd_macroblock_layer_LBB0_55
avc_h264bsd_macroblock_layer_LBB0_67:
        mov r12d, eax
        jmp avc_h264bsd_macroblock_layer_LBB0_69
avc_h264bsd_macroblock_layer_LBB0_68:
        mov r12d, eax
        mov rbx, qword[rbp - 64]
avc_h264bsd_macroblock_layer_LBB0_69:
        mov r13, r12
        test r12d, r12d
        jne avc_h264bsd_macroblock_layer_LBB0_79
        cmp dword[rbp - 80], 6
        jbe avc_h264bsd_macroblock_layer_LBB0_76
        push 15
        pop rax
        mov ecx, dword[r14]
        xor edx, edx
        cmp ecx, 19
        cmovae edx, eax
        lea eax, [4*rcx - 28]
        add ecx, -7
        and eax, -16
        lea esi, [rax - 48]
        cmp ecx, 12
        cmovb esi, eax
        or esi, edx
        mov dword[r14 + 4], esi
avc_h264bsd_macroblock_layer_LBB0_72:
        lea r15, [rbp - 44]
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        setne cl
        mov eax, dword[r15]
        lea edx, [rax - 26]
        cmp edx, -52
        setb dl
        or dl, cl
        push 1
        pop rcx
        mov r13d, ecx
        jne avc_h264bsd_macroblock_layer_LBB0_79
        mov dword[r14 + 8], eax
        lea r13, [r14 + 272]
        mov eax, dword[r14]
        mov r15d, dword[r14 + 4]
        mov dword[rbp - 56], eax
        cmp eax, 7
        jb avc_h264bsd_macroblock_layer_LBB0_81
        mov rdi, qword[rbp - 104]
        xor esi, esi
        mov rdx, r13
        call avc_h264bsd_macroblock_layer_DetermineNc
        lea rsi, [r14 + 1864]
        push 16
        pop rcx
        mov rdi, rbx
        mov edx, eax
        call h264bsdDecodeResidualBlockCavlc
        test al, 15
        je avc_h264bsd_macroblock_layer_LBB0_80
avc_h264bsd_macroblock_layer_LBB0_75:
        mov ecx, dword[rbx + 8]
        sub ecx, dword[rbx]
        shl ecx, 3
        add ecx, dword[rbx + 16]
        mov dword[rbx + 24], ecx
        mov r13, rax
        test eax, eax
        je avc_h264bsd_macroblock_layer_LBB0_78
        jmp avc_h264bsd_macroblock_layer_LBB0_79
avc_h264bsd_macroblock_layer_LBB0_76:
        xor edx, edx
        cmp dword[rbp - 96], 0
        sete dl
        lea rsi, [rbp - 68]
        mov rdi, rbx
        call h264bsdDecodeExpGolombMapped
        mov r13, rax
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_79
        mov eax, dword[rbp - 68]
        mov dword[r14 + 4], eax
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB0_72
avc_h264bsd_macroblock_layer_LBB0_78:
        xor r13d, r13d
avc_h264bsd_macroblock_layer_LBB0_79:
        mov eax, r13d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_macroblock_layer_LBB0_80:
        shr eax, 4
        movzx eax, al
        mov word[r14 + 320], ax
avc_h264bsd_macroblock_layer_LBB0_81:
        lea rax, [r14 + 328]
        mov qword[rbp - 96], rax
        lea rax, [r14 + 332]
        mov qword[rbp - 80], rax
        mov qword[rbp - 64], 0
        push 4
        pop rcx
avc_h264bsd_macroblock_layer_LBB0_82:
        sub ecx, 1
        jb avc_h264bsd_macroblock_layer_LBB0_93
        mov edx, r15d
        shr edx, 1
        test r15b, 1
        jne avc_h264bsd_macroblock_layer_LBB0_85
        mov rax, qword[rbp - 64]
        add eax, 4
        mov qword[rbp - 64], rax
        mov r15d, edx
        jmp avc_h264bsd_macroblock_layer_LBB0_82
avc_h264bsd_macroblock_layer_LBB0_85:
        mov dword[rbp - 108], edx
        mov dword[rbp - 88], ecx
        xor r15d, r15d
avc_h264bsd_macroblock_layer_LBB0_86:
        mov rax, qword[rbp - 64]
        lea r12d, [rax + r15]
        cmp r15d, 4
        je avc_h264bsd_macroblock_layer_LBB0_92
        mov rdi, qword[rbp - 104]
        mov esi, r12d
        mov rdx, r13
        call avc_h264bsd_macroblock_layer_DetermineNc
        mov r12d, r12d
        cmp dword[rbp - 56], 7
        jb avc_h264bsd_macroblock_layer_LBB0_89
        mov rsi, r12
        shl rsi, 6
        add rsi, qword[rbp - 80]
        mov rdi, rbx
        mov edx, eax
        push 15
        pop rcx
        call h264bsdDecodeResidualBlockCavlc
        mov ecx, eax
        shr ecx, 15
        jmp avc_h264bsd_macroblock_layer_LBB0_90
avc_h264bsd_macroblock_layer_LBB0_89:
        mov rsi, r12
        shl rsi, 6
        add rsi, qword[rbp - 96]
        mov rdi, rbx
        mov edx, eax
        push 16
        pop rcx
        call h264bsdDecodeResidualBlockCavlc
        mov ecx, eax
        shr ecx, 16
avc_h264bsd_macroblock_layer_LBB0_90:
        mov dword[r14 + 4*r12 + 1992], ecx
        test al, 15
        jne avc_h264bsd_macroblock_layer_LBB0_75
        shr eax, 4
        movzx eax, al
        mov word[r13 + 2*r12], ax
        inc r15d
        jmp avc_h264bsd_macroblock_layer_LBB0_86
avc_h264bsd_macroblock_layer_LBB0_92:
        mov r15d, dword[rbp - 108]
        mov eax, r12d
        mov qword[rbp - 64], rax
        mov ecx, dword[rbp - 88]
        jmp avc_h264bsd_macroblock_layer_LBB0_82
avc_h264bsd_macroblock_layer_LBB0_93:
        test r15b, 3
        je avc_h264bsd_macroblock_layer_LBB0_97
        lea rsi, [r14 + 1928]
        push -1
        pop rdx
        push 4
        pop rcx
        mov rdi, rbx
        call h264bsdDecodeResidualBlockCavlc
        test al, 15
        jne avc_h264bsd_macroblock_layer_LBB0_75
        shr eax, 4
        movzx eax, al
        mov word[r14 + 322], ax
        lea rsi, [r14 + 1944]
        push -1
        pop rdx
        push 4
        pop rcx
        mov rdi, rbx
        call h264bsdDecodeResidualBlockCavlc
        test al, 15
        jne avc_h264bsd_macroblock_layer_LBB0_75
        shr eax, 4
        movzx eax, al
        mov word[r14 + 324], ax
avc_h264bsd_macroblock_layer_LBB0_97:
        xor eax, eax
        test r15b, 2
        je avc_h264bsd_macroblock_layer_LBB0_75
        xor eax, eax
        xor r15d, r15d
avc_h264bsd_macroblock_layer_LBB0_99:
        cmp r15d, 8
        je avc_h264bsd_macroblock_layer_LBB0_75
        mov rax, qword[rbp - 64]
        lea r12d, [rax + r15]
        mov rdi, qword[rbp - 104]
        mov esi, r12d
        mov rdx, r13
        call avc_h264bsd_macroblock_layer_DetermineNc
        mov r12d, r12d
        mov rsi, r12
        shl rsi, 6
        add rsi, qword[rbp - 80]
        mov rdi, rbx
        mov edx, eax
        push 15
        pop rcx
        call h264bsdDecodeResidualBlockCavlc
        test al, 15
        jne avc_h264bsd_macroblock_layer_LBB0_102
        mov ecx, eax
        shr ecx, 4
        movzx ecx, cl
        mov word[r14 + 2*r12 + 272], cx
        shr eax, 15
        mov dword[r14 + 4*r12 + 1992], eax
        inc r15d
        xor eax, eax
        jmp avc_h264bsd_macroblock_layer_LBB0_99
avc_h264bsd_macroblock_layer_LBB0_102:
        jmp avc_h264bsd_macroblock_layer_LBB0_75
h264bsdMbPartPredMode:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        cmp edi, 6
        setne cl
        push 2
        pop rax
        cmovae eax, ecx
        pop rbp
        ret
h264bsdNumMbPart:
        push rbp
        mov rbp, rsp
        cmp edi, 2
        jb avc_h264bsd_macroblock_layer_LBB2_3
        add edi, -2
        cmp edi, 1
        ja avc_h264bsd_macroblock_layer_LBB2_4
        push 2
        jmp avc_h264bsd_macroblock_layer_LBB2_5
avc_h264bsd_macroblock_layer_LBB2_3:
        push 1
        jmp avc_h264bsd_macroblock_layer_LBB2_5
avc_h264bsd_macroblock_layer_LBB2_4:
        push 4
avc_h264bsd_macroblock_layer_LBB2_5:
        pop rax
        pop rbp
        ret
h264bsdNumSubMbPart:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 1]
        cmp eax, 2
        jae avc_h264bsd_macroblock_layer_LBB3_2
        push 2
        jmp avc_h264bsd_macroblock_layer_LBB3_5
avc_h264bsd_macroblock_layer_LBB3_2:
        test edi, edi
        jne avc_h264bsd_macroblock_layer_LBB3_4
        push 1
        jmp avc_h264bsd_macroblock_layer_LBB3_5
avc_h264bsd_macroblock_layer_LBB3_4:
        push 4
avc_h264bsd_macroblock_layer_LBB3_5:
        pop rax
        pop rbp
        ret
h264bsdPredModeIntra16x16:
        push rbp
        mov rbp, rsp
        lea eax, [rdi + 1]
        and eax, 3
        pop rbp
        ret
h264bsdDecodeMacroblock:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, r8
        mov qword[rbp - 96], rcx
        mov r12, rdx
        mov r15, rsi
        mov r13, rdi
        mov ebx, dword[rsi]
        mov dword[rdi], ebx
        inc dword[rdi + 216]
        mov rdi, rdx
        mov dword[rbp - 52], r9d
        mov esi, r9d
        call h264bsdSetCurrImageMbPointers
        mov qword[rbp - 48], r13
        add r13, 28
        test ebx, ebx
        je avc_h264bsd_macroblock_layer_LBB5_52
        cmp ebx, 31
        jne avc_h264bsd_macroblock_layer_LBB5_12
        mov rax, qword[rbp - 48]
        and dword[rax + 20], 0
        cmp dword[rax + 216], 2
        jb avc_h264bsd_macroblock_layer_LBB5_6
        xor r14d, r14d
        xor eax, eax
avc_h264bsd_macroblock_layer_LBB5_4:
        cmp eax, 24
        je avc_h264bsd_macroblock_layer_LBB5_56
        mov word[r13 + 2*rax], 16
        inc rax
        jmp avc_h264bsd_macroblock_layer_LBB5_4
avc_h264bsd_macroblock_layer_LBB5_52:
        push 54
        pop rdx
        mov rdi, r13
        xor esi, esi
        call memset
        mov eax, dword[r14]
        mov rdi, qword[rbp - 48]
        mov dword[rdi + 20], eax
        mov r9, qword[rbp + 24]
avc_h264bsd_macroblock_layer_LBB5_53:
        mov rsi, r15
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rbp - 52]
        mov r8, r12
        call h264bsdInterPrediction
avc_h264bsd_macroblock_layer_LBB5_50:
        test eax, eax
        je avc_h264bsd_macroblock_layer_LBB5_55
        mov r14d, eax
        jmp avc_h264bsd_macroblock_layer_LBB5_56
avc_h264bsd_macroblock_layer_LBB5_12:
        mov dword[rbp - 76], ebx
        lea rsi, [r15 + 272]
        push 54
        pop rdx
        mov rdi, r13
        call memcpy
        mov eax, dword[r15 + 8]
        mov esi, dword[r14]
        test eax, eax
        je avc_h264bsd_macroblock_layer_LBB5_13
        add esi, eax
        mov dword[r14], esi
        js avc_h264bsd_macroblock_layer_LBB5_15
        cmp esi, 52
        mov rbx, qword[rbp - 48]
        jb avc_h264bsd_macroblock_layer_LBB5_19
        push -52
        pop rax
        jmp avc_h264bsd_macroblock_layer_LBB5_18
avc_h264bsd_macroblock_layer_LBB5_6:
        add r15, 328
        push 24
        pop rax
        mov rsi, qword[rbp + 24]
        mov rcx, rsi
avc_h264bsd_macroblock_layer_LBB5_8:
        sub eax, 1
        jb avc_h264bsd_macroblock_layer_LBB5_54
        mov word[r13], 16
        xor edx, edx
avc_h264bsd_macroblock_layer_LBB5_10:
        cmp edx, 16
        je avc_h264bsd_macroblock_layer_LBB5_7
        mov dil, byte[r15]
        add r15, 4
        mov byte[rcx + rdx], dil
        inc rdx
        jmp avc_h264bsd_macroblock_layer_LBB5_10
avc_h264bsd_macroblock_layer_LBB5_7:
        add r13, 2
        add rcx, rdx
        jmp avc_h264bsd_macroblock_layer_LBB5_8
avc_h264bsd_macroblock_layer_LBB5_54:
        mov rdi, r12
        call h264bsdWriteMacroblock
avc_h264bsd_macroblock_layer_LBB5_55:
        xor r14d, r14d
        jmp avc_h264bsd_macroblock_layer_LBB5_56
avc_h264bsd_macroblock_layer_LBB5_13:
        mov rbx, qword[rbp - 48]
        jmp avc_h264bsd_macroblock_layer_LBB5_19
avc_h264bsd_macroblock_layer_LBB5_15:
        push 52
        pop rax
        mov rbx, qword[rbp - 48]
avc_h264bsd_macroblock_layer_LBB5_18:
        add esi, eax
        mov dword[r14], esi
avc_h264bsd_macroblock_layer_LBB5_19:
        mov dword[rbx + 20], esi
        cmp dword[rbx], 6
        mov qword[rbp - 88], r12
        jbe avc_h264bsd_macroblock_layer_LBB5_20
        lea rcx, [r15 + 1864]
        cmp word[rbx + 76], 0
        mov qword[rbp - 72], rcx
        je avc_h264bsd_macroblock_layer_LBB5_27
        mov rdi, qword[rbp - 72]
        call h264bsdProcessLumaDc
        mov rcx, qword[rbp - 72]
avc_h264bsd_macroblock_layer_LBB5_27:
        lea r12, [r15 + 328]
        lea rax, [r15 + 1992]
        mov qword[rbp - 64], rax
        xor r14d, r14d
avc_h264bsd_macroblock_layer_LBB5_28:
        cmp r14d, 64
        je avc_h264bsd_macroblock_layer_LBB5_36
        lea rax, [avc_h264bsd_macroblock_layer_dcCoeffIndex]
        mov eax, dword[r14 + rax]
        mov eax, dword[rcx + 4*rax]
        mov dword[r12], eax
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB5_31
        cmp word[r13], 0
        je avc_h264bsd_macroblock_layer_LBB5_32
avc_h264bsd_macroblock_layer_LBB5_31:
        mov esi, dword[rbx + 20]
        mov rax, qword[rbp - 64]
        mov ecx, dword[rax + r14]
        mov rdi, r12
        push 1
        pop rdx
        call h264bsdProcessBlock
        mov rcx, qword[rbp - 72]
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB5_24
avc_h264bsd_macroblock_layer_LBB5_33:
        add r12, 64
        add r13, 2
        add r14, 4
        jmp avc_h264bsd_macroblock_layer_LBB5_28
avc_h264bsd_macroblock_layer_LBB5_32:
        mov dword[r12], 16777215
        jmp avc_h264bsd_macroblock_layer_LBB5_33
avc_h264bsd_macroblock_layer_LBB5_20:
        mov r13d, 498
        mov r14, -1992
        mov ebx, 328
avc_h264bsd_macroblock_layer_LBB5_21:
        lea r12, [r15 + rbx]
        cmp r13d, 514
        je avc_h264bsd_macroblock_layer_LBB5_37
        mov rax, qword[rbp - 48]
        cmp word[rax + 2*r13 - 968], 0
        je avc_h264bsd_macroblock_layer_LBB5_34
        mov esi, dword[rax + 20]
        mov ecx, dword[r15 + 4*r13]
        mov rdi, r12
        xor edx, edx
        call h264bsdProcessBlock
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB5_24
        jmp avc_h264bsd_macroblock_layer_LBB5_35
avc_h264bsd_macroblock_layer_LBB5_34:
        mov dword[r12], 16777215
avc_h264bsd_macroblock_layer_LBB5_35:
        inc r13
        add r14, -4
        add rbx, 64
        jmp avc_h264bsd_macroblock_layer_LBB5_21
avc_h264bsd_macroblock_layer_LBB5_24:
        push 1
        pop r14
avc_h264bsd_macroblock_layer_LBB5_56:
        mov eax, r14d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_macroblock_layer_LBB5_37:
        mov rax, r15
        sub rax, r14
        mov qword[rbp - 64], rax
        mov rbx, qword[rbp - 48]
        jmp avc_h264bsd_macroblock_layer_LBB5_38
avc_h264bsd_macroblock_layer_LBB5_36:
        add qword[rbp - 64], r14
avc_h264bsd_macroblock_layer_LBB5_38:
        mov eax, dword[rbx + 24]
        add eax, dword[rbx + 20]
        xor ecx, ecx
        test eax, eax
        cmovg ecx, eax
        cmp ecx, 51
        push 51
        pop rax
        cmovl eax, ecx
        lea rcx, [h264bsdQpC]
        mov r13d, dword[rcx + 4*rax]
        cmp word[rbx + 78], 0
        jne avc_h264bsd_macroblock_layer_LBB5_40
        cmp word[rbx + 80], 0
        je avc_h264bsd_macroblock_layer_LBB5_41
avc_h264bsd_macroblock_layer_LBB5_40:
        lea rdi, [r15 + 1928]
        mov esi, r13d
        call h264bsdProcessChromaDc
avc_h264bsd_macroblock_layer_LBB5_41:
        xor ebx, ebx
        push 1
        pop r14
avc_h264bsd_macroblock_layer_LBB5_42:
        cmp ebx, 16
        je avc_h264bsd_macroblock_layer_LBB5_48
        mov eax, dword[r15 + 2*rbx + 1928]
        mov dword[r12], eax
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB5_45
        mov rax, qword[rbp - 48]
        cmp word[rax + rbx + 60], 0
        je avc_h264bsd_macroblock_layer_LBB5_46
avc_h264bsd_macroblock_layer_LBB5_45:
        mov rax, qword[rbp - 64]
        mov ecx, dword[rax + 2*rbx]
        mov rdi, r12
        mov esi, r13d
        mov edx, r14d
        call h264bsdProcessBlock
        test eax, eax
        jne avc_h264bsd_macroblock_layer_LBB5_56
avc_h264bsd_macroblock_layer_LBB5_47:
        add r12, 64
        add rbx, 2
        jmp avc_h264bsd_macroblock_layer_LBB5_42
avc_h264bsd_macroblock_layer_LBB5_46:
        mov dword[r12], 16777215
        jmp avc_h264bsd_macroblock_layer_LBB5_47
avc_h264bsd_macroblock_layer_LBB5_48:
        cmp dword[rbp - 76], 6
        mov r9, qword[rbp + 24]
        mov r12, qword[rbp - 88]
        mov rdi, qword[rbp - 48]
        jb avc_h264bsd_macroblock_layer_LBB5_53
        mov rsi, r15
        mov rdx, r12
        mov ecx, dword[rbp - 52]
        mov r8d, dword[rbp + 16]
        call h264bsdIntraPrediction
        jmp avc_h264bsd_macroblock_layer_LBB5_50
h264bsdSubMbPartMode:
        push rbp
        mov rbp, rsp
        mov eax, edi
        pop rbp
        ret
avc_h264bsd_macroblock_layer_DetermineNc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rdx
        mov ebx, esi
        mov r14, rdi
        mov edi, esi
        call h264bsdNeighbour4x4BlockA
        mov r12, rax
        mov edi, ebx
        call h264bsdNeighbour4x4BlockB
        movzx r13d, byte[r12 + 4]
        movzx ecx, byte[rax + 4]
        cmp dword[r12], 4
        mov eax, dword[rax]
        jne avc_h264bsd_macroblock_layer_LBB7_5
        movsx ebx, word[r15 + 2*r13]
        cmp eax, 4
        jne avc_h264bsd_macroblock_layer_LBB7_3
        movsx eax, word[r15 + 2*rcx]
        jmp avc_h264bsd_macroblock_layer_LBB7_8
avc_h264bsd_macroblock_layer_LBB7_5:
        cmp eax, 4
        jne avc_h264bsd_macroblock_layer_LBB7_9
        movsx ebx, word[r15 + 2*rcx]
        mov rsi, qword[r14 + 224]
        mov rdi, r14
        call h264bsdIsNeighbourAvailable
        test eax, eax
        je avc_h264bsd_macroblock_layer_LBB7_15
        mov rax, qword[r14 + 224]
        movsx eax, word[rax + 2*r13 + 28]
        jmp avc_h264bsd_macroblock_layer_LBB7_8
avc_h264bsd_macroblock_layer_LBB7_3:
        mov r15, rcx
        mov rsi, qword[r14 + 232]
        mov rdi, r14
        call h264bsdIsNeighbourAvailable
        test eax, eax
        je avc_h264bsd_macroblock_layer_LBB7_15
        mov rax, qword[r14 + 232]
        movsx eax, word[rax + 2*r15 + 28]
        jmp avc_h264bsd_macroblock_layer_LBB7_8
avc_h264bsd_macroblock_layer_LBB7_9:
        mov r12, rcx
        mov rsi, qword[r14 + 224]
        mov rdi, r14
        call h264bsdIsNeighbourAvailable
        mov r15d, eax
        test eax, eax
        je avc_h264bsd_macroblock_layer_LBB7_10
        mov rax, qword[r14 + 224]
        movsx ebx, word[rax + 2*r13 + 28]
        jmp avc_h264bsd_macroblock_layer_LBB7_12
avc_h264bsd_macroblock_layer_LBB7_10:
        xor ebx, ebx
avc_h264bsd_macroblock_layer_LBB7_12:
        mov rsi, qword[r14 + 232]
        mov rdi, r14
        call h264bsdIsNeighbourAvailable
        test eax, eax
        je avc_h264bsd_macroblock_layer_LBB7_15
        mov rax, qword[r14 + 232]
        movsx eax, word[rax + 2*r12 + 28]
        test r15d, r15d
        je avc_h264bsd_macroblock_layer_LBB7_14
avc_h264bsd_macroblock_layer_LBB7_8:
        add eax, ebx
        inc eax
        shr eax, 1
        movsx ebx, ax
avc_h264bsd_macroblock_layer_LBB7_15:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_macroblock_layer_LBB7_14:
        mov ebx, eax
        jmp avc_h264bsd_macroblock_layer_LBB7_15
        align 16
avc_h264bsd_macroblock_layer_dcCoeffIndex:
        dd 0
        dd 1
        dd 4
        dd 5
        dd 2
        dd 3
        dd 6
        dd 7
        dd 8
        dd 9
        dd 12
        dd 13
        dd 10
        dd 11
        dd 14
        dd 15
; Generated native x86-64 assembly.
h264bsdDecodeNalUnit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        push 1
        pop rbx
        mov esi, ebx
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_nal_unit_LBB0_9
        push 2
        pop rsi
        mov rdi, r15
        call h264bsdGetBits
        mov dword[r14 + 4], eax
        push 5
        pop rsi
        mov rdi, r15
        call h264bsdGetBits
        mov dword[r14], eax
        lea ecx, [rax - 2]
        cmp ecx, 3
        jb avc_h264bsd_nal_unit_LBB0_9
        cmp eax, 12
        ja avc_h264bsd_nal_unit_LBB0_8
        mov ecx, 7744
        bt ecx, eax
        jae avc_h264bsd_nal_unit_LBB0_4
        cmp dword[r14 + 4], 0
        je avc_h264bsd_nal_unit_LBB0_8
        jmp avc_h264bsd_nal_unit_LBB0_9
avc_h264bsd_nal_unit_LBB0_4:
        mov ecx, 416
        bt ecx, eax
        jae avc_h264bsd_nal_unit_LBB0_8
        cmp eax, 6
        je avc_h264bsd_nal_unit_LBB0_9
        cmp dword[r14 + 4], 0
        je avc_h264bsd_nal_unit_LBB0_9
avc_h264bsd_nal_unit_LBB0_8:
        xor ebx, ebx
avc_h264bsd_nal_unit_LBB0_9:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
h264bsdInitMbNeighbours:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r10d, esi
        lea eax, [rsi - 1]
        lea r11d, [rsi + 1]
        mov ecx, edx
        shl rcx, 8
        lea rdx, [rdi - 256]
        mov r9, rax
        shl r9, 8
        mov r8, rdi
        sub r8, r9
        shl r10, 8
        mov r9, rdi
        sub r9, r10
        shl r11, 8
        mov r10, rdi
        sub r10, r11
        xor r11d, r11d
        xor ebx, ebx
        xor r14d, r14d
        xor r15d, r15d
avc_h264bsd_neighbour_LBB0_1:
        cmp rcx, rbx
        je avc_h264bsd_neighbour_LBB0_14
        test r15d, r15d
        je avc_h264bsd_neighbour_LBB0_4
        lea r12, [rdx + rbx]
        mov qword[rdi + rbx + 224], r12
        jmp avc_h264bsd_neighbour_LBB0_5
avc_h264bsd_neighbour_LBB0_4:
        and qword[rdi + rbx + 224], 0
avc_h264bsd_neighbour_LBB0_5:
        test r14d, r14d
        je avc_h264bsd_neighbour_LBB0_6
        lea r12, [r9 + rbx]
        mov qword[rdi + rbx + 232], r12
        cmp r15d, eax
        jae avc_h264bsd_neighbour_LBB0_7
        lea r12, [r8 + rbx]
        mov qword[rdi + rbx + 240], r12
        jmp avc_h264bsd_neighbour_LBB0_10
avc_h264bsd_neighbour_LBB0_6:
        and qword[rdi + rbx + 232], 0
avc_h264bsd_neighbour_LBB0_7:
        and qword[rdi + rbx + 240], 0
avc_h264bsd_neighbour_LBB0_10:
        test r14d, r14d
        sete r12b
        test r15d, r15d
        sete r13b
        or r13b, r12b
        jne avc_h264bsd_neighbour_LBB0_12
        lea r12, [r10 + rbx]
        mov qword[rdi + rbx + 248], r12
        jmp avc_h264bsd_neighbour_LBB0_13
avc_h264bsd_neighbour_LBB0_12:
        and qword[rdi + rbx + 248], 0
avc_h264bsd_neighbour_LBB0_13:
        inc r15d
        xor r12d, r12d
        cmp r15d, esi
        sete r12b
        cmove r15d, r11d
        add r14d, r12d
        add rbx, 256
        jmp avc_h264bsd_neighbour_LBB0_1
avc_h264bsd_neighbour_LBB0_14:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdGetNeighbourMb:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        cmp esi, 4
        je avc_h264bsd_neighbour_LBB1_10
        cmp esi, 1
        je avc_h264bsd_neighbour_LBB1_6
        cmp esi, 2
        je avc_h264bsd_neighbour_LBB1_7
        cmp esi, 3
        je avc_h264bsd_neighbour_LBB1_8
        test esi, esi
        jne avc_h264bsd_neighbour_LBB1_9
        mov rax, qword[rax + 224]
        jmp avc_h264bsd_neighbour_LBB1_10
avc_h264bsd_neighbour_LBB1_6:
        mov rax, qword[rax + 232]
        jmp avc_h264bsd_neighbour_LBB1_10
avc_h264bsd_neighbour_LBB1_8:
        mov rax, qword[rax + 248]
        jmp avc_h264bsd_neighbour_LBB1_10
avc_h264bsd_neighbour_LBB1_7:
        mov rax, qword[rax + 240]
        jmp avc_h264bsd_neighbour_LBB1_10
avc_h264bsd_neighbour_LBB1_9:
        xor eax, eax
avc_h264bsd_neighbour_LBB1_10:
        pop rbp
        ret
h264bsdNeighbour4x4BlockA:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [avc_h264bsd_neighbour_N_A_4x4B]
        lea rax, [rcx + 8*rax]
        pop rbp
        ret
h264bsdNeighbour4x4BlockB:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [avc_h264bsd_neighbour_N_B_4x4B]
        lea rax, [rcx + 8*rax]
        pop rbp
        ret
h264bsdNeighbour4x4BlockC:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [avc_h264bsd_neighbour_N_C_4x4B]
        lea rax, [rcx + 8*rax]
        pop rbp
        ret
h264bsdNeighbour4x4BlockD:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [avc_h264bsd_neighbour_N_D_4x4B]
        lea rax, [rcx + 8*rax]
        pop rbp
        ret
h264bsdIsNeighbourAvailable:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je avc_h264bsd_neighbour_LBB6_1
        mov ecx, dword[rdi + 4]
        xor eax, eax
        cmp ecx, dword[rsi + 4]
        sete al
        jmp avc_h264bsd_neighbour_LBB6_3
avc_h264bsd_neighbour_LBB6_1:
        xor eax, eax
avc_h264bsd_neighbour_LBB6_3:
        pop rbp
        ret
        align 16
avc_h264bsd_neighbour_N_A_4x4B:
        dd 0
        db 5
        db 3 dup 0
        dd 4
        db 0
        db 3 dup 0
        dd 0
        db 7
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 4
        db 4
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 0
        db 13
        db 3 dup 0
        dd 4
        db 8
        db 3 dup 0
        dd 0
        db 15
        db 3 dup 0
        dd 4
        db 10
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 4
        db 12
        db 3 dup 0
        dd 4
        db 11
        db 3 dup 0
        dd 4
        db 14
        db 3 dup 0
        dd 0
        db 17
        db 3 dup 0
        dd 4
        db 16
        db 3 dup 0
        dd 0
        db 19
        db 3 dup 0
        dd 4
        db 18
        db 3 dup 0
        dd 0
        db 21
        db 3 dup 0
        dd 4
        db 20
        db 3 dup 0
        dd 0
        db 23
        db 3 dup 0
        dd 4
        db 22
        db 3 dup 0
        align 16
avc_h264bsd_neighbour_N_B_4x4B:
        dd 1
        db 10
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 4
        db 0
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 1
        db 15
        db 3 dup 0
        dd 4
        db 4
        db 3 dup 0
        dd 4
        db 5
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 8
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 4
        db 7
        db 3 dup 0
        dd 4
        db 12
        db 3 dup 0
        dd 4
        db 13
        db 3 dup 0
        dd 1
        db 18
        db 3 dup 0
        dd 1
        db 19
        db 3 dup 0
        dd 4
        db 16
        db 3 dup 0
        dd 4
        db 17
        db 3 dup 0
        dd 1
        db 22
        db 3 dup 0
        dd 1
        db 23
        db 3 dup 0
        dd 4
        db 20
        db 3 dup 0
        dd 4
        db 21
        db 3 dup 0
        align 16
avc_h264bsd_neighbour_N_C_4x4B:
        dd 1
        db 11
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 255
        db 4
        db 3 dup 0
        dd 1
        db 15
        db 3 dup 0
        dd 2
        db 10
        db 3 dup 0
        dd 4
        db 5
        db 3 dup 0
        dd 255
        db 0
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 255
        db 12
        db 3 dup 0
        dd 4
        db 7
        db 3 dup 0
        dd 255
        db 2
        db 3 dup 0
        dd 4
        db 13
        db 3 dup 0
        dd 255
        db 8
        db 3 dup 0
        dd 1
        db 19
        db 3 dup 0
        dd 2
        db 18
        db 3 dup 0
        dd 4
        db 17
        db 3 dup 0
        dd 255
        db 16
        db 3 dup 0
        dd 1
        db 23
        db 3 dup 0
        dd 2
        db 22
        db 3 dup 0
        dd 4
        db 21
        db 3 dup 0
        dd 255
        db 20
        db 3 dup 0
        align 16
avc_h264bsd_neighbour_N_D_4x4B:
        dd 3
        db 15
        db 3 dup 0
        dd 1
        db 10
        db 3 dup 0
        dd 0
        db 5
        db 3 dup 0
        dd 4
        db 0
        db 3 dup 0
        dd 1
        db 11
        db 3 dup 0
        dd 1
        db 14
        db 3 dup 0
        dd 4
        db 1
        db 3 dup 0
        dd 4
        db 4
        db 3 dup 0
        dd 0
        db 7
        db 3 dup 0
        dd 4
        db 2
        db 3 dup 0
        dd 0
        db 13
        db 3 dup 0
        dd 4
        db 8
        db 3 dup 0
        dd 4
        db 3
        db 3 dup 0
        dd 4
        db 6
        db 3 dup 0
        dd 4
        db 9
        db 3 dup 0
        dd 4
        db 12
        db 3 dup 0
        dd 3
        db 19
        db 3 dup 0
        dd 1
        db 18
        db 3 dup 0
        dd 0
        db 17
        db 3 dup 0
        dd 4
        db 16
        db 3 dup 0
        dd 3
        db 23
        db 3 dup 0
        dd 1
        db 22
        db 3 dup 0
        dd 0
        db 21
        db 3 dup 0
        dd 4
        db 20
        db 3 dup 0
; Generated native x86-64 assembly.
h264bsdDecodePicOrderCnt:
        mov r8, rdx
        mov r9b, 1
        cmp dword[rdx + 284], 0
        je avc_h264bsd_pic_order_cnt_LBB0_6
        lea rax, [r8 + 288]
        xor edx, edx
avc_h264bsd_pic_order_cnt_LBB0_2:
        mov r10d, edx
        imul r10, r10, 20
        mov r10d, dword[rax + r10]
        test r10d, r10d
        je avc_h264bsd_pic_order_cnt_LBB0_6
        cmp r10d, 5
        je avc_h264bsd_pic_order_cnt_LBB0_5
        inc edx
        jmp avc_h264bsd_pic_order_cnt_LBB0_2
avc_h264bsd_pic_order_cnt_LBB0_5:
        xor r9d, r9d
avc_h264bsd_pic_order_cnt_LBB0_6:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, dword[rsi + 16]
        mov r11d, dword[rcx]
        cmp eax, 1
        je avc_h264bsd_pic_order_cnt_LBB0_23
        test eax, eax
        jne avc_h264bsd_pic_order_cnt_LBB0_43
        cmp r11d, 5
        jne avc_h264bsd_pic_order_cnt_LBB0_13
        and qword[rdi], 0
        mov edx, dword[r8 + 20]
        xor eax, eax
        jmp avc_h264bsd_pic_order_cnt_LBB0_10
avc_h264bsd_pic_order_cnt_LBB0_23:
        xor ebx, ebx
        mov r10d, 0
        cmp r11d, 5
        je avc_h264bsd_pic_order_cnt_LBB0_26
        mov eax, dword[rdi + 8]
        mov r10d, dword[rdi + 12]
        cmp eax, dword[r8 + 12]
        jbe avc_h264bsd_pic_order_cnt_LBB0_26
        add r10d, dword[rsi + 12]
avc_h264bsd_pic_order_cnt_LBB0_26:
        mov r14d, dword[rsi + 36]
        test r14, r14
        je avc_h264bsd_pic_order_cnt_LBB0_28
        mov ebx, dword[r8 + 12]
        add ebx, r10d
avc_h264bsd_pic_order_cnt_LBB0_28:
        mov r11d, dword[rcx + 4]
        test r11d, r11d
        sete al
        test ebx, ebx
        setne cl
        and cl, al
        movzx eax, cl
        xor ecx, ecx
        sub ebx, eax
        je avc_h264bsd_pic_order_cnt_LBB0_29
        lea eax, [rbx - 1]
        xor edx, edx
        div r14d
        inc edx
        jmp avc_h264bsd_pic_order_cnt_LBB0_31
avc_h264bsd_pic_order_cnt_LBB0_43:
        xor edx, edx
        mov eax, 0
        cmp r11d, 5
        je avc_h264bsd_pic_order_cnt_LBB0_47
        mov eax, dword[r8 + 12]
        mov edx, dword[rdi + 12]
        cmp dword[rdi + 8], eax
        jbe avc_h264bsd_pic_order_cnt_LBB0_46
        add edx, dword[rsi + 12]
avc_h264bsd_pic_order_cnt_LBB0_46:
        add eax, edx
        add eax, eax
        cmp dword[rcx + 4], 1
        sbb eax, 0
avc_h264bsd_pic_order_cnt_LBB0_47:
        test r9b, r9b
        je avc_h264bsd_pic_order_cnt_LBB0_50
        mov dword[rdi + 12], edx
        jmp avc_h264bsd_pic_order_cnt_LBB0_49
avc_h264bsd_pic_order_cnt_LBB0_13:
        mov eax, dword[rdi]
        mov edx, dword[r8 + 20]
        mov r11d, eax
        sub r11d, edx
        jbe avc_h264bsd_pic_order_cnt_LBB0_10
        mov r10d, dword[rsi + 20]
        mov ebx, r10d
        shr ebx, 1
        cmp r11d, ebx
        jae avc_h264bsd_pic_order_cnt_LBB0_15
avc_h264bsd_pic_order_cnt_LBB0_10:
        mov r10d, edx
        sub r10d, eax
        jbe avc_h264bsd_pic_order_cnt_LBB0_16
        mov eax, dword[rsi + 20]
        mov esi, eax
        shr esi, 1
        cmp r10d, esi
        jbe avc_h264bsd_pic_order_cnt_LBB0_16
        mov r10d, dword[rdi + 4]
        sub r10d, eax
        jmp avc_h264bsd_pic_order_cnt_LBB0_17
avc_h264bsd_pic_order_cnt_LBB0_16:
        mov r10d, dword[rdi + 4]
avc_h264bsd_pic_order_cnt_LBB0_17:
        mov r11d, dword[rcx + 4]
        test r11d, r11d
        je avc_h264bsd_pic_order_cnt_LBB0_19
        mov dword[rdi + 4], r10d
avc_h264bsd_pic_order_cnt_LBB0_19:
        add r10d, edx
        mov esi, dword[r8 + 24]
        mov ecx, esi
        sar ecx, 31
        mov eax, ecx
        and eax, esi
        add eax, r10d
        test r11d, r11d
        je avc_h264bsd_pic_order_cnt_LBB0_52
        test r9b, r9b
        je avc_h264bsd_pic_order_cnt_LBB0_21
        mov dword[rdi], edx
        jmp avc_h264bsd_pic_order_cnt_LBB0_52
avc_h264bsd_pic_order_cnt_LBB0_29:
        xor edx, edx
avc_h264bsd_pic_order_cnt_LBB0_31:
        xor r15d, r15d
avc_h264bsd_pic_order_cnt_LBB0_32:
        cmp r14, r15
        je avc_h264bsd_pic_order_cnt_LBB0_34
        mov r12, qword[rsi + 40]
        add ecx, dword[r12 + 4*r15]
        inc r15
        jmp avc_h264bsd_pic_order_cnt_LBB0_32
avc_h264bsd_pic_order_cnt_LBB0_34:
        test ebx, ebx
        je avc_h264bsd_pic_order_cnt_LBB0_35
        imul ecx, eax
        mov rax, qword[rsi + 40]
        xor ebx, ebx
avc_h264bsd_pic_order_cnt_LBB0_41:
        cmp rdx, rbx
        je avc_h264bsd_pic_order_cnt_LBB0_36
        add ecx, dword[rax + 4*rbx]
        inc rbx
        jmp avc_h264bsd_pic_order_cnt_LBB0_41
avc_h264bsd_pic_order_cnt_LBB0_35:
        xor ecx, ecx
avc_h264bsd_pic_order_cnt_LBB0_36:
        test r11d, r11d
        jne avc_h264bsd_pic_order_cnt_LBB0_38
        add ecx, dword[rsi + 28]
avc_h264bsd_pic_order_cnt_LBB0_38:
        test r9b, r9b
        je avc_h264bsd_pic_order_cnt_LBB0_50
        add ecx, dword[r8 + 28]
        mov edx, dword[r8 + 32]
        add edx, dword[rsi + 32]
        mov eax, edx
        sar eax, 31
        and eax, edx
        add eax, ecx
        mov dword[rdi + 12], r10d
avc_h264bsd_pic_order_cnt_LBB0_49:
        mov ecx, dword[r8 + 12]
        mov dword[rdi + 8], ecx
        jmp avc_h264bsd_pic_order_cnt_LBB0_52
avc_h264bsd_pic_order_cnt_LBB0_50:
        and qword[rdi + 8], 0
        jmp avc_h264bsd_pic_order_cnt_LBB0_51
avc_h264bsd_pic_order_cnt_LBB0_21:
        and dword[rdi + 4], 0
        neg esi
        and ecx, esi
        mov dword[rdi], ecx
avc_h264bsd_pic_order_cnt_LBB0_51:
        xor eax, eax
avc_h264bsd_pic_order_cnt_LBB0_52:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_pic_order_cnt_LBB0_15:
        add r10d, dword[rdi + 4]
        jmp avc_h264bsd_pic_order_cnt_LBB0_17
; Generated native x86-64 assembly.
h264bsdDecodePicParamSet:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        push 96
        pop rdx
        mov rdi, rsi
        xor esi, esi
        call memset
        mov rdi, rbx
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_pic_param_set_LBB0_2
avc_h264bsd_pic_param_set_LBB0_1:
        mov r12d, eax
        jmp avc_h264bsd_pic_param_set_LBB0_49
avc_h264bsd_pic_param_set_LBB0_2:
        push 1
        pop r12
        cmp dword[r14], 255
        jbe avc_h264bsd_pic_param_set_LBB0_3
avc_h264bsd_pic_param_set_LBB0_49:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_pic_param_set_LBB0_3:
        lea r15, [r14 + 4]
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        cmp dword[r15], 31
        ja avc_h264bsd_pic_param_set_LBB0_49
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_49
        push 1
        pop r15
        mov rdi, rbx
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_pic_param_set_LBB0_7
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 8], ecx
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 44]
        inc eax
        mov dword[r14 + 12], eax
        cmp eax, 8
        jbe avc_h264bsd_pic_param_set_LBB0_10
avc_h264bsd_pic_param_set_LBB0_7:
        mov r12d, r15d
        jmp avc_h264bsd_pic_param_set_LBB0_49
avc_h264bsd_pic_param_set_LBB0_10:
        cmp eax, 2
        jb avc_h264bsd_pic_param_set_LBB0_33
        lea r13, [r14 + 16]
        mov rdi, rbx
        mov rsi, r13
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[r13]
        cmp eax, 6
        ja avc_h264bsd_pic_param_set_LBB0_7
        lea ecx, [rax - 3]
        cmp ecx, 3
        jb avc_h264bsd_pic_param_set_LBB0_30
        cmp eax, 6
        je avc_h264bsd_pic_param_set_LBB0_50
        cmp eax, 2
        je avc_h264bsd_pic_param_set_LBB0_23
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_33
        mov edi, dword[r14 + 12]
        shl rdi, 2
        call fplay_avc_alloc
        mov qword[r14 + 24], rax
        test rax, rax
        je avc_h264bsd_pic_param_set_LBB0_18
        xor r13d, r13d
avc_h264bsd_pic_param_set_LBB0_20:
        mov eax, dword[r14 + 12]
        cmp r13, rax
        jae avc_h264bsd_pic_param_set_LBB0_33
        mov rdi, rbx
        lea rsi, [rbp - 44]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 44]
        inc eax
        mov rcx, qword[r14 + 24]
        mov dword[rcx + 4*r13], eax
        inc r13
        jmp avc_h264bsd_pic_param_set_LBB0_20
avc_h264bsd_pic_param_set_LBB0_30:
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_pic_param_set_LBB0_49
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 48], ecx
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 44]
        inc eax
        mov dword[r14 + 52], eax
avc_h264bsd_pic_param_set_LBB0_33:
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 44]
        cmp eax, 31
        ja avc_h264bsd_pic_param_set_LBB0_7
        inc eax
        mov dword[r14 + 72], eax
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        cmp dword[rbp - 44], 31
        mov r12d, r15d
        ja avc_h264bsd_pic_param_set_LBB0_49
        push 1
        pop r12
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_49
        push 2
        pop rsi
        mov rdi, rbx
        call h264bsdGetBits
        cmp eax, 2
        ja avc_h264bsd_pic_param_set_LBB0_49
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 48]
        lea ecx, [rax - 26]
        cmp ecx, -52
        jb avc_h264bsd_pic_param_set_LBB0_49
        add eax, 26
        mov dword[r14 + 76], eax
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 48]
        add eax, -26
        cmp eax, -52
        jb avc_h264bsd_pic_param_set_LBB0_49
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 48]
        lea ecx, [rax - 13]
        cmp ecx, -25
        jb avc_h264bsd_pic_param_set_LBB0_49
        mov dword[r14 + 80], eax
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_pic_param_set_LBB0_49
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 84], ecx
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_pic_param_set_LBB0_49
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 88], ecx
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_pic_param_set_LBB0_49
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 92], ecx
        mov rdi, rbx
        call h264bsdRbspTrailingBits
        xor r12d, r12d
        jmp avc_h264bsd_pic_param_set_LBB0_49
avc_h264bsd_pic_param_set_LBB0_23:
        mov edi, dword[r14 + 12]
        dec edi
        shl rdi, 2
        call fplay_avc_alloc
        mov qword[r14 + 32], rax
        mov edi, dword[r14 + 12]
        dec edi
        shl rdi, 2
        call fplay_avc_alloc
        mov qword[r14 + 40], rax
        cmp qword[r14 + 32], 0
        mov r12d, 65535
        je avc_h264bsd_pic_param_set_LBB0_49
        test rax, rax
        je avc_h264bsd_pic_param_set_LBB0_49
        xor r13d, r13d
avc_h264bsd_pic_param_set_LBB0_26:
        mov eax, dword[r14 + 12]
        dec eax
        cmp r13, rax
        jae avc_h264bsd_pic_param_set_LBB0_33
        mov rdi, rbx
        lea rsi, [rbp - 44]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 44]
        mov rcx, qword[r14 + 32]
        mov dword[rcx + 4*r13], eax
        mov rdi, rbx
        lea rsi, [rbp - 44]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov eax, dword[rbp - 44]
        mov rcx, qword[r14 + 40]
        mov dword[rcx + 4*r13], eax
        inc r13
        jmp avc_h264bsd_pic_param_set_LBB0_26
avc_h264bsd_pic_param_set_LBB0_50:
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_pic_param_set_LBB0_1
        mov edi, dword[rbp - 44]
        inc edi
        mov dword[r14 + 56], edi
        shl rdi, 2
        call fplay_avc_alloc
        mov qword[r14 + 64], rax
        test rax, rax
        je avc_h264bsd_pic_param_set_LBB0_18
        mov eax, dword[r14 + 12]
        dec eax
        lea rcx, [avc_h264bsd_pic_param_set_CeilLog2NumSliceGroups]
        mov r12d, dword[rcx + 4*rax]
        xor r13d, r13d
avc_h264bsd_pic_param_set_LBB0_53:
        mov eax, dword[r14 + 56]
        cmp r13, rax
        jae avc_h264bsd_pic_param_set_LBB0_33
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        mov rcx, qword[r14 + 64]
        mov dword[rcx + 4*r13], eax
        inc r13
        cmp eax, dword[r14 + 12]
        jae avc_h264bsd_pic_param_set_LBB0_7
        jmp avc_h264bsd_pic_param_set_LBB0_53
avc_h264bsd_pic_param_set_LBB0_18:
        mov r12d, 65535
        jmp avc_h264bsd_pic_param_set_LBB0_49
        align 16
avc_h264bsd_pic_param_set_CeilLog2NumSliceGroups:
        dd 1
        dd 1
        dd 2
        dd 2
        dd 3
        dd 3
        dd 3
        dd 3
; Generated native x86-64 assembly.
h264bsdInterpolateChromaHor:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov dword[rbp - 44], r9d
        mov r12d, edx
        mov qword[rbp - 104], rsi
        mov r11d, dword[rbp + 32]
        mov eax, dword[rbp + 24]
        mov ebx, dword[rbp + 16]
        lea r13d, [rax + 1]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB0_5
        lea eax, [r11 + rcx]
        cmp eax, dword[rbp - 44]
        ja avc_h264bsd_reconstruct_LBB0_5
        test ecx, ecx
        js avc_h264bsd_reconstruct_LBB0_5
        lea eax, [r12 + r13]
        cmp eax, r8d
        ja avc_h264bsd_reconstruct_LBB0_5
        mov r13d, r8d
        jmp avc_h264bsd_reconstruct_LBB0_6
avc_h264bsd_reconstruct_LBB0_5:
        sub rsp, 8
        lea rsi, [rbp - 272]
        mov qword[rbp - 64], rdi
        mov edx, r12d
        mov r14d, r8d
        mov r15d, dword[rbp - 44]
        mov r9d, r15d
        push r13
        push r11
        push r13
        mov qword[rbp - 56], rcx
        call h264bsdFillBlock
        add rsp, 32
        mov edi, r15d
        imul edi, r14d
        add rdi, qword[rbp - 64]
        mov eax, r13d
        mov ecx, dword[rbp + 32]
        imul eax, ecx
        lea rsi, [rax + rbp]
        add rsi, -272
        sub rsp, 8
        mov edx, r12d
        mov rcx, qword[rbp - 56]
        mov r8d, r14d
        mov r9d, r15d
        push r13
        mov eax, dword[rbp + 32]
        push rax
        push r13
        call h264bsdFillBlock
        mov r11d, dword[rbp + 32]
        add rsp, 32
        xor ecx, ecx
        mov dword[rbp - 44], r11d
        xor r12d, r12d
        lea rdi, [rbp - 272]
avc_h264bsd_reconstruct_LBB0_6:
        mov eax, r12d
        add rax, rdi
        mov qword[rbp - 72], rax
        shr r11d, 1
        shl ebx, 3
        push 64
        pop r12
        sub r12d, ebx
        mov edx, r13d
        push 16
        pop rsi
        mov eax, dword[rbp + 24]
        sub esi, eax
        mov qword[rbp - 128], rsi
        lea esi, [2*r13]
        sub esi, eax
        mov qword[rbp - 120], rsi
        shr eax, 1
        mov qword[rbp - 80], rax
        add rdx, 2
        mov qword[rbp - 64], rdx
        xor r10d, r10d
        mov qword[rbp - 96], r11
        mov qword[rbp - 88], r13
        mov qword[rbp - 56], rcx
avc_h264bsd_reconstruct_LBB0_7:
        cmp r10, 2
        je avc_h264bsd_reconstruct_LBB0_15
        mov eax, dword[rbp - 44]
        mov r9d, eax
        imul r9d, r10d
        add r9d, ecx
        imul r9d, r13d
        add r9, qword[rbp - 72]
        mov qword[rbp - 112], r10
        shl r10, 6
        add r10, qword[rbp - 104]
        mov rcx, qword[rbp - 80]
avc_h264bsd_reconstruct_LBB0_9:
        sub r11d, 1
        jb avc_h264bsd_reconstruct_LBB0_14
        mov rax, qword[rbp - 64]
        lea r13, [r9 + rax]
        xor r15d, r15d
        xor r14d, r14d
avc_h264bsd_reconstruct_LBB0_11:
        cmp ecx, r14d
        je avc_h264bsd_reconstruct_LBB0_13
        movzx edx, byte[r13 + 2*r14 - 2]
        movzx esi, byte[r9 + 2*r14]
        movzx r8d, byte[r13 + 2*r14 - 1]
        movzx eax, byte[r9 + 2*r14 + 1]
        imul edx, r12d
        mov edi, ebx
        imul edi, r8d
        add edx, edi
        add edx, 32
        shr edx, 6
        mov byte[r10 + 2*r14 + 8], dl
        imul esi, r12d
        mov edx, ebx
        imul edx, eax
        add edx, esi
        add edx, 32
        shr edx, 6
        mov byte[r10 + 2*r14], dl
        movzx edx, byte[r13 + 2*r14]
        movzx esi, byte[r9 + 2*r14 + 2]
        imul r8d, r12d
        imul edx, ebx
        add edx, r8d
        add edx, 32
        shr edx, 6
        mov byte[r10 + 2*r14 + 9], dl
        imul eax, r12d
        imul esi, ebx
        add eax, esi
        add eax, 32
        shr eax, 6
        mov byte[r10 + 2*r14 + 1], al
        inc r14
        add r15, -2
        jmp avc_h264bsd_reconstruct_LBB0_11
avc_h264bsd_reconstruct_LBB0_13:
        add r10, qword[rbp - 128]
        sub r10, r15
        add r9, qword[rbp - 120]
        sub r9, r15
        jmp avc_h264bsd_reconstruct_LBB0_9
avc_h264bsd_reconstruct_LBB0_14:
        mov r10, qword[rbp - 112]
        inc r10
        mov r11, qword[rbp - 96]
        mov r13, qword[rbp - 88]
        mov rcx, qword[rbp - 56]
        jmp avc_h264bsd_reconstruct_LBB0_7
avc_h264bsd_reconstruct_LBB0_15:
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdFillBlock:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r13d, dword[rbp + 16]
        mov r15d, dword[rbp + 24]
        mov ebx, r15d
        neg ebx
        mov eax, r15d
        add eax, ecx
        cmovns ebx, ecx
        mov r10d, r13d
        neg r10d
        mov eax, r13d
        add eax, edx
        cmovns r10d, edx
        mov r12, rsi
        cmp ebx, r9d
        cmovge ebx, r9d
        cmp r10d, r8d
        cmovge r10d, r8d
        xor eax, eax
        test r10d, r10d
        mov edx, 0
        cmovg edx, r10d
        sets cl
        add rdx, rdi
        mov esi, ebx
        imul esi, r8d
        test ebx, ebx
        cmovle esi, eax
        lea edi, [r10 + r13]
        movsxd r14, esi
        add r14, rdx
        mov edx, r10d
        neg edx
        sar r10d, 31
        and r10d, edx
        mov dword[rbp - 48], r8d
        sub edi, r8d
        setg r11b
        cmovle edi, eax
        mov qword[rbp - 80], r10
        mov qword[rbp - 72], rdi
        sub r13d, r10d
        sub r13d, edi
        mov edx, ebx
        neg edx
        mov esi, ebx
        sar esi, 31
        and esi, edx
        lea edx, [rbx + r15]
        mov dword[rbp - 84], edx
        mov dword[rbp - 88], r9d
        sub edx, r9d
        cmovle edx, eax
        add edx, esi
        sub r15d, edx
        or r11b, cl
        mov ecx, dword[rbp + 32]
        mov byte[rbp - 41], r11b
        test r11b, 1
        mov qword[rbp - 56], r13
        je avc_h264bsd_reconstruct_LBB1_1
        mov r13d, ecx
        test ebx, ebx
        cmovg eax, ebx
        sub ebx, eax
avc_h264bsd_reconstruct_LBB1_8:
        test ebx, ebx
        je avc_h264bsd_reconstruct_LBB1_9
        mov rdi, r14
        mov rsi, r12
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        mov r8, qword[rbp - 72]
        call h264bsdFillRow7
        add r12, r13
        inc ebx
        jmp avc_h264bsd_reconstruct_LBB1_8
avc_h264bsd_reconstruct_LBB1_1:
        movsxd rdx, r13d
        mov qword[rbp - 64], rdx
        mov r13d, ecx
        test ebx, ebx
        cmovg eax, ebx
        sub ebx, eax
avc_h264bsd_reconstruct_LBB1_2:
        test ebx, ebx
        je avc_h264bsd_reconstruct_LBB1_3
        mov rdi, r12
        mov rsi, r14
        mov rdx, qword[rbp - 64]
        call memcpy
        add r12, r13
        inc ebx
        jmp avc_h264bsd_reconstruct_LBB1_2
avc_h264bsd_reconstruct_LBB1_9:
        mov ebx, dword[rbp - 48]
avc_h264bsd_reconstruct_LBB1_10:
        sub r15d, 1
        jb avc_h264bsd_reconstruct_LBB1_12
        mov rdi, r14
        mov rsi, r12
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        mov r8, qword[rbp - 72]
        call h264bsdFillRow7
        add r14, rbx
        add r12, r13
        jmp avc_h264bsd_reconstruct_LBB1_10
avc_h264bsd_reconstruct_LBB1_3:
        mov ebx, dword[rbp - 48]
avc_h264bsd_reconstruct_LBB1_4:
        sub r15d, 1
        jb avc_h264bsd_reconstruct_LBB1_5
        mov rdi, r12
        mov rsi, r14
        mov rdx, qword[rbp - 64]
        call memcpy
        add r14, rbx
        add r12, r13
        jmp avc_h264bsd_reconstruct_LBB1_4
avc_h264bsd_reconstruct_LBB1_12:
        mov r15, qword[rbp - 56]
        movsxd rax, r15d
        mov qword[rbp - 64], rax
        jmp avc_h264bsd_reconstruct_LBB1_13
avc_h264bsd_reconstruct_LBB1_5:
        mov r15, qword[rbp - 56]
avc_h264bsd_reconstruct_LBB1_13:
        sub r14, rbx
        mov ebx, dword[rbp - 88]
        mov eax, dword[rbp - 84]
        cmp ebx, eax
        cmovg eax, ebx
        sub ebx, eax
avc_h264bsd_reconstruct_LBB1_14:
        test ebx, ebx
        je avc_h264bsd_reconstruct_LBB1_19
        test byte[rbp - 41], 1
        je avc_h264bsd_reconstruct_LBB1_16
        mov rdi, r14
        mov rsi, r12
        mov rdx, qword[rbp - 80]
        mov ecx, r15d
        mov r8, qword[rbp - 72]
        call h264bsdFillRow7
        jmp avc_h264bsd_reconstruct_LBB1_18
avc_h264bsd_reconstruct_LBB1_16:
        mov rdi, r12
        mov rsi, r14
        mov rdx, qword[rbp - 64]
        call memcpy
avc_h264bsd_reconstruct_LBB1_18:
        add r12, r13
        inc ebx
        jmp avc_h264bsd_reconstruct_LBB1_14
avc_h264bsd_reconstruct_LBB1_19:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdInterpolateChromaVer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov dword[rbp - 44], r9d
        mov r15d, r8d
        mov qword[rbp - 96], rsi
        mov esi, dword[rbp + 32]
        mov r10d, dword[rbp + 24]
        mov ebx, dword[rbp + 16]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB2_3
        lea eax, [r10 + rdx]
        cmp eax, r15d
        seta al
        test ecx, ecx
        sets r9b
        or r9b, al
        jne avc_h264bsd_reconstruct_LBB2_3
        lea eax, [rsi + rcx]
        inc eax
        cmp eax, dword[rbp - 44]
        jbe avc_h264bsd_reconstruct_LBB2_4
avc_h264bsd_reconstruct_LBB2_3:
        mov eax, dword[rbp + 32]
        lea r14d, [rax + 1]
        sub rsp, 8
        lea rsi, [rbp - 272]
        mov r8d, r15d
        mov r12d, dword[rbp - 44]
        mov qword[rbp - 64], rdx
        mov r13, rdi
        mov r9d, r12d
        push r10
        push r14
        push r10
        mov qword[rbp - 56], rcx
        call h264bsdFillBlock
        add rsp, 32
        mov edi, r12d
        imul edi, r15d
        add rdi, r13
        mov eax, r14d
        mov ecx, dword[rbp + 24]
        imul eax, ecx
        lea rsi, [rax + rbp]
        add rsi, -272
        sub rsp, 8
        mov rdx, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        mov r8d, r15d
        mov r9d, r12d
        mov eax, dword[rbp + 24]
        push rax
        push r14
        mov eax, dword[rbp + 24]
        push rax
        call h264bsdFillBlock
        mov r10d, dword[rbp + 24]
        add rsp, 32
        xor ecx, ecx
        mov dword[rbp - 44], r14d
        mov esi, dword[rbp + 32]
        mov r15d, r10d
        xor edx, edx
        lea rdi, [rbp - 272]
avc_h264bsd_reconstruct_LBB2_4:
        mov eax, edx
        add rax, rdi
        mov qword[rbp - 72], rax
        shr esi, 1
        mov eax, r10d
        shr eax, 1
        mov dword[rbp - 64], eax
        shl ebx, 3
        push 64
        pop rdx
        sub edx, ebx
        lea r9d, [r15 + r15]
        mov eax, r15d
        push 16
        pop rdi
        sub edi, r10d
        mov qword[rbp - 128], rdi
        lea rdi, [r9 + 1]
        mov qword[rbp - 120], rdi
        sub r9d, r10d
        mov qword[rbp - 112], r9
        inc rax
        mov r9, rax
        xor r10d, r10d
        mov qword[rbp - 88], rsi
        mov qword[rbp - 56], rcx
        mov qword[rbp - 80], r15
avc_h264bsd_reconstruct_LBB2_5:
        cmp r10, 2
        je avc_h264bsd_reconstruct_LBB2_13
        mov eax, dword[rbp - 44]
        mov r11d, eax
        imul r11d, r10d
        add r11d, ecx
        imul r11d, r15d
        add r11, qword[rbp - 72]
        mov qword[rbp - 104], r10
        shl r10, 6
        add r10, qword[rbp - 96]
        mov r14d, esi
avc_h264bsd_reconstruct_LBB2_7:
        sub r14d, 1
        jb avc_h264bsd_reconstruct_LBB2_12
        lea r12, [r11 + r9]
        mov rax, qword[rbp - 120]
        add rax, r11
        xor r15d, r15d
        mov ecx, dword[rbp - 64]
avc_h264bsd_reconstruct_LBB2_9:
        sub ecx, 1
        jb avc_h264bsd_reconstruct_LBB2_11
        movzx r13d, byte[rax + r15 - 1]
        movzx esi, byte[r12 + r15 - 1]
        movzx edi, byte[r11 + r15]
        mov r8d, edx
        imul r8d, esi
        imul r13d, ebx
        add r8d, r13d
        add r8d, 32
        shr r8d, 6
        mov byte[r10 + r15 + 8], r8b
        imul edi, edx
        imul esi, ebx
        add esi, edi
        add esi, 32
        shr esi, 6
        mov byte[r10 + r15], sil
        movzx esi, byte[rax + r15]
        movzx edi, byte[r12 + r15]
        movzx r8d, byte[r11 + r15 + 1]
        mov r13d, edx
        imul r13d, edi
        imul esi, ebx
        add esi, r13d
        add esi, 32
        shr esi, 6
        mov byte[r10 + r15 + 9], sil
        imul r8d, edx
        imul edi, ebx
        lea esi, [r8 + rdi]
        add esi, 32
        shr esi, 6
        mov byte[r10 + r15 + 1], sil
        add r15, 2
        jmp avc_h264bsd_reconstruct_LBB2_9
avc_h264bsd_reconstruct_LBB2_11:
        add r10, qword[rbp - 128]
        add r10, r15
        add r11, qword[rbp - 112]
        add r11, r15
        jmp avc_h264bsd_reconstruct_LBB2_7
avc_h264bsd_reconstruct_LBB2_12:
        mov r10, qword[rbp - 104]
        inc r10
        mov rsi, qword[rbp - 88]
        mov rcx, qword[rbp - 56]
        mov r15, qword[rbp - 80]
        jmp avc_h264bsd_reconstruct_LBB2_5
avc_h264bsd_reconstruct_LBB2_13:
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdInterpolateChromaHorVer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 328
        mov dword[rbp - 44], r9d
        mov qword[rbp - 128], rsi
        mov ebx, dword[rbp + 40]
        mov r9d, dword[rbp + 32]
        lea r14d, [r9 + 1]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB3_4
        lea eax, [r14 + rdx]
        cmp eax, r8d
        seta al
        test ecx, ecx
        mov qword[rbp - 80], rcx
        sets cl
        or cl, al
        mov rcx, qword[rbp - 80]
        jne avc_h264bsd_reconstruct_LBB3_4
        lea eax, [rbx + rcx]
        inc eax
        cmp eax, dword[rbp - 44]
        jbe avc_h264bsd_reconstruct_LBB3_3
avc_h264bsd_reconstruct_LBB3_4:
        lea r15d, [rbx + 1]
        sub rsp, 8
        lea rsi, [rbp - 368]
        mov qword[rbp - 64], rdi
        mov qword[rbp - 56], rdx
        mov rbx, rcx
        mov r12d, dword[rbp - 44]
        mov r13d, r8d
        mov r9d, r12d
        push r14
        push r15
        push r14
        call h264bsdFillBlock
        add rsp, 32
        mov edi, r12d
        imul edi, r13d
        add rdi, qword[rbp - 64]
        mov eax, r15d
        imul eax, r14d
        lea rsi, [rax + rbp]
        add rsi, -368
        sub rsp, 8
        mov rdx, qword[rbp - 56]
        mov ecx, ebx
        mov ebx, dword[rbp + 40]
        mov r8d, r13d
        mov r9d, r12d
        push r14
        push r15
        push r14
        call h264bsdFillBlock
        mov r8d, dword[rbp + 32]
        mov r9, r8
        mov r10, r14
        add rsp, 32
        mov qword[rbp - 80], 0
        mov dword[rbp - 44], r15d
        xor edx, edx
        lea rdi, [rbp - 368]
avc_h264bsd_reconstruct_LBB3_5:
        push 8
        pop rax
        mov ecx, eax
        sub ecx, dword[rbp + 16]
        mov dword[rbp - 92], ecx
        sub eax, dword[rbp + 24]
        mov dword[rbp - 68], eax
        mov edx, edx
        add rdx, rdi
        mov qword[rbp - 112], rdx
        shr ebx, 1
        mov qword[rbp - 120], rbx
        mov esi, r10d
        add r10d, r10d
        mov edx, r9d
        shr edx, 1
        mov dword[rbp - 84], edx
        push 16
        pop rdx
        sub edx, r9d
        mov qword[rbp - 168], rdx
        mov edx, r10d
        sub edx, r9d
        mov qword[rbp - 160], rdx
        mov qword[rbp - 104], rsi
        lea rdx, [rsi + 2]
        mov qword[rbp - 152], rdx
        lea rdx, [r10 + 2]
        mov qword[rbp - 144], rdx
        xor r14d, r14d
        mov qword[rbp - 176], r10
avc_h264bsd_reconstruct_LBB3_6:
        cmp r14, 2
        je avc_h264bsd_reconstruct_LBB3_14
        mov edx, dword[rbp - 44]
        imul edx, r14d
        add edx, dword[rbp - 80]
        imul edx, dword[rbp - 104]
        add rdx, qword[rbp - 112]
        mov qword[rbp - 56], rdx
        mov qword[rbp - 136], r14
        shl r14, 6
        add r14, qword[rbp - 128]
        mov qword[rbp - 64], r14
        mov rdx, qword[rbp - 120]
avc_h264bsd_reconstruct_LBB3_8:
        sub edx, 1
        jb avc_h264bsd_reconstruct_LBB3_13
        mov dword[rbp - 88], edx
        mov r9, qword[rbp - 56]
        movzx edx, byte[r9]
        mov rsi, qword[rbp - 104]
        movzx esi, byte[r9 + rsi]
        movzx edi, byte[r9 + r10]
        mov eax, dword[rbp - 68]
        imul edx, eax
        mov r8d, dword[rbp + 24]
        mov r10d, r8d
        imul r10d, esi
        add r10d, edx
        imul esi, eax
        imul edi, r8d
        add edi, esi
        mov rdx, qword[rbp - 152]
        add rdx, r9
        mov qword[rbp - 192], rdx
        mov rdx, qword[rbp - 144]
        lea rcx, [r9 + rdx]
        mov qword[rbp - 184], rcx
        xor r13d, r13d
        mov r9d, dword[rbp - 84]
avc_h264bsd_reconstruct_LBB3_10:
        sub r9d, 1
        jb avc_h264bsd_reconstruct_LBB3_12
        mov rsi, qword[rbp - 56]
        movzx r11d, byte[rsi + r13 + 1]
        mov r8, qword[rbp - 192]
        movzx ebx, byte[r8 + r13 - 1]
        mov r14d, dword[rbp - 68]
        imul r11d, r14d
        mov eax, dword[rbp + 24]
        mov edx, eax
        imul edx, ebx
        add edx, r11d
        mov r15, qword[rbp - 184]
        movzx r11d, byte[r15 + r13 - 1]
        imul ebx, r14d
        imul r11d, eax
        add r11d, ebx
        mov eax, dword[rbp - 92]
        imul r10d, eax
        imul edi, eax
        mov ebx, edx
        mov r12d, dword[rbp + 16]
        imul ebx, r12d
        add r10d, ebx
        add r10d, 32
        shr r10d, 6
        mov ebx, r11d
        imul ebx, r12d
        add edi, ebx
        add edi, 32
        shr edi, 6
        mov rcx, qword[rbp - 64]
        mov byte[rcx + r13 + 8], dil
        mov byte[rcx + r13], r10b
        movzx edi, byte[rsi + r13 + 2]
        movzx ebx, byte[r8 + r13]
        imul edi, r14d
        mov esi, dword[rbp + 24]
        mov r10d, esi
        imul r10d, ebx
        add r10d, edi
        movzx edi, byte[r15 + r13]
        imul ebx, r14d
        imul edi, esi
        add edi, ebx
        imul edx, eax
        imul r11d, eax
        mov ebx, r10d
        imul ebx, r12d
        add edx, ebx
        add edx, 32
        mov ebx, edi
        imul ebx, r12d
        add r11d, ebx
        add r11d, 32
        shr r11d, 6
        mov byte[rcx + r13 + 9], r11b
        shr edx, 6
        mov byte[rcx + r13 + 1], dl
        add r13, 2
        jmp avc_h264bsd_reconstruct_LBB3_10
avc_h264bsd_reconstruct_LBB3_12:
        mov rax, qword[rbp - 64]
        add rax, qword[rbp - 168]
        add rax, r13
        mov qword[rbp - 64], rax
        mov rdx, qword[rbp - 56]
        add rdx, qword[rbp - 160]
        add rdx, r13
        mov qword[rbp - 56], rdx
        mov r10, qword[rbp - 176]
        mov edx, dword[rbp - 88]
        jmp avc_h264bsd_reconstruct_LBB3_8
avc_h264bsd_reconstruct_LBB3_13:
        mov r14, qword[rbp - 136]
        inc r14
        jmp avc_h264bsd_reconstruct_LBB3_6
avc_h264bsd_reconstruct_LBB3_14:
        add rsp, 328
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_reconstruct_LBB3_3:
        mov r10d, r8d
        jmp avc_h264bsd_reconstruct_LBB3_5
h264bsdInterpolateVerHalf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov rbx, rsi
        mov r15d, dword[rbp + 24]
        mov r12d, dword[rbp + 16]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB4_3
        lea eax, [r12 + rdx]
        cmp eax, r8d
        seta al
        test ecx, ecx
        sets sil
        or sil, al
        jne avc_h264bsd_reconstruct_LBB4_3
        lea eax, [r15 + rcx]
        add eax, 5
        cmp eax, r9d
        jbe avc_h264bsd_reconstruct_LBB4_4
avc_h264bsd_reconstruct_LBB4_3:
        lea eax, [r15 + 5]
        sub rsp, 8
        lea r14, [rbp - 592]
        mov rsi, r14
        push r12
        push rax
        push r12
        call h264bsdFillBlock
        add rsp, 32
        xor ecx, ecx
        mov r8d, r12d
        xor edx, edx
        mov rdi, r14
avc_h264bsd_reconstruct_LBB4_4:
        imul ecx, r8d
        add ecx, edx
        mov eax, r8d
        mov qword[rbp - 88], rax
        add rdi, rax
        add rdi, rcx
        lea eax, [r8 + 4*r8]
        add rax, rdi
        mov qword[rbp - 48], rax
        shr r15d, 2
        mov eax, r8d
        neg eax
        lea ecx, [rax + rax]
        movsxd rcx, ecx
        mov qword[rbp - 80], rcx
        cdqe
        mov qword[rbp - 72], rax
        lea eax, [r8 + r8]
        mov qword[rbp - 64], rax
        shl r8d, 2
        sub r8d, r12d
        push 64
        pop rax
        sub eax, r12d
        mov qword[rbp - 56], rax
        mov eax, r12d
        mov qword[rbp - 144], rax
        lea r14, [h264bsdClip]
        mov qword[rbp - 96], r8
avc_h264bsd_reconstruct_LBB4_5:
        sub r15d, 1
        jb avc_h264bsd_reconstruct_LBB4_10
        mov qword[rbp - 104], r15
        mov rdx, qword[rbp - 72]
        lea rax, [rdi + rdx]
        mov qword[rbp - 136], rax
        mov rax, qword[rbp - 88]
        lea rcx, [rdi + rax]
        mov qword[rbp - 128], rcx
        mov rsi, qword[rbp - 64]
        lea rcx, [rdi + rsi]
        mov qword[rbp - 120], rcx
        mov rcx, qword[rbp - 48]
        add rsi, rcx
        mov qword[rbp - 112], rsi
        lea r8, [rcx + rax]
        lea rsi, [rcx + rdx]
        mov rax, qword[rbp - 80]
        lea r9, [rcx + rax]
        xor r12d, r12d
avc_h264bsd_reconstruct_LBB4_7:
        cmp dword[rbp - 144], r12d
        je avc_h264bsd_reconstruct_LBB4_9
        movzx r11d, byte[r9 + r12]
        movzx r15d, byte[rsi + r12]
        movzx r13d, byte[r8 + r12]
        mov rax, qword[rbp - 112]
        movzx edx, byte[rax + r12]
        mov rax, qword[rbp - 48]
        movzx ecx, byte[rax + r12]
        lea eax, [r11 + r13]
        imul r10d, eax, -5
        mov rax, qword[rbp - 120]
        movzx eax, byte[rax + r12]
        add edx, eax
        add edx, r10d
        lea r10d, [rcx + r15]
        imul r10d, r10d, 20
        add edx, r10d
        add edx, 16
        sar edx, 5
        movsxd rdx, edx
        mov dl, byte[r14 + rdx + 512]
        mov byte[rbx + r12 + 48], dl
        lea edx, [r15 + r11]
        imul edx, edx, 20
        add edx, r13d
        lea r10d, [rax + rcx]
        imul r10d, r10d, -5
        add edx, r10d
        mov r10, qword[rbp - 128]
        movzx r13d, byte[r10 + r12]
        add edx, r13d
        add edx, 16
        sar edx, 5
        movsxd rdx, edx
        mov dl, byte[r14 + rdx + 512]
        mov byte[rbx + r12 + 32], dl
        lea edx, [rax + r11]
        imul edx, edx, 20
        add edx, ecx
        lea ecx, [r15 + r13]
        imul ecx, ecx, -5
        add edx, ecx
        movzx ecx, byte[rdi + r12]
        add edx, ecx
        add edx, 16
        add ecx, r11d
        add r13d, eax
        imul eax, r13d, 20
        add eax, r15d
        sar edx, 5
        movsxd rdx, edx
        mov dl, byte[r14 + rdx + 512]
        mov byte[rbx + r12 + 16], dl
        imul ecx, ecx, -5
        add eax, ecx
        mov rcx, qword[rbp - 136]
        movzx ecx, byte[rcx + r12]
        add ecx, eax
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        mov cl, byte[r14 + rcx + 512]
        mov byte[rbx + r12], cl
        inc r12
        jmp avc_h264bsd_reconstruct_LBB4_7
avc_h264bsd_reconstruct_LBB4_9:
        mov r8, qword[rbp - 96]
        add rdi, r8
        add rdi, r12
        mov rax, qword[rbp - 48]
        add rax, r8
        add rax, r12
        mov qword[rbp - 48], rax
        add rbx, qword[rbp - 56]
        add rbx, r12
        mov r15, qword[rbp - 104]
        jmp avc_h264bsd_reconstruct_LBB4_5
avc_h264bsd_reconstruct_LBB4_10:
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdInterpolateVerQuarter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 584
        mov rbx, rsi
        mov r12d, dword[rbp + 32]
        mov r13d, dword[rbp + 24]
        mov r15d, dword[rbp + 16]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB5_3
        lea eax, [r15 + rdx]
        cmp eax, r8d
        seta al
        test ecx, ecx
        sets sil
        or sil, al
        jne avc_h264bsd_reconstruct_LBB5_3
        lea eax, [rcx + r13]
        add eax, 5
        cmp eax, r9d
        jbe avc_h264bsd_reconstruct_LBB5_4
avc_h264bsd_reconstruct_LBB5_3:
        lea eax, [r13 + 5]
        sub rsp, 8
        lea r14, [rbp - 624]
        mov rsi, r14
        push r15
        push rax
        push r15
        call h264bsdFillBlock
        add rsp, 32
        xor ecx, ecx
        mov r8d, r15d
        xor edx, edx
        mov rdi, r14
avc_h264bsd_reconstruct_LBB5_4:
        imul ecx, r8d
        add ecx, edx
        mov eax, r8d
        mov qword[rbp - 96], rax
        add rdi, rax
        add rdi, rcx
        lea eax, [r8 + 4*r8]
        add rax, rdi
        mov qword[rbp - 48], rax
        add r12d, 2
        imul r12d, r8d
        add r12, rdi
        mov qword[rbp - 56], r12
        shr r13d, 2
        mov eax, r8d
        neg eax
        lea ecx, [rax + rax]
        movsxd rcx, ecx
        mov qword[rbp - 88], rcx
        cdqe
        mov qword[rbp - 80], rax
        lea eax, [r8 + r8]
        mov qword[rbp - 72], rax
        shl r8d, 2
        sub r8d, r15d
        push 64
        pop rax
        sub eax, r15d
        mov qword[rbp - 64], rax
        mov eax, r15d
        mov qword[rbp - 176], rax
        lea r14, [h264bsdClip]
        mov qword[rbp - 104], r8
avc_h264bsd_reconstruct_LBB5_5:
        sub r13d, 1
        jb avc_h264bsd_reconstruct_LBB5_10
        mov qword[rbp - 112], r13
        mov rsi, qword[rbp - 80]
        lea rax, [rdi + rsi]
        mov qword[rbp - 168], rax
        mov rcx, qword[rbp - 96]
        lea rax, [rdi + rcx]
        mov qword[rbp - 160], rax
        mov r12, rdi
        mov r8, qword[rbp - 72]
        lea rax, [rdi + r8]
        mov qword[rbp - 152], rax
        mov rax, qword[rbp - 48]
        lea rdx, [rax + r8]
        mov qword[rbp - 144], rdx
        lea rdx, [rax + rcx]
        mov qword[rbp - 136], rdx
        lea rdx, [rax + rsi]
        mov qword[rbp - 128], rdx
        mov rdx, qword[rbp - 88]
        add rax, rdx
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 56]
        lea r15, [rax + rsi]
        lea r11, [rax + rcx]
        lea rdi, [rax + r8]
        xor r13d, r13d
avc_h264bsd_reconstruct_LBB5_7:
        cmp dword[rbp - 176], r13d
        je avc_h264bsd_reconstruct_LBB5_9
        mov rax, qword[rbp - 120]
        movzx edx, byte[rax + r13]
        mov rax, qword[rbp - 128]
        movzx ecx, byte[rax + r13]
        mov rax, qword[rbp - 136]
        movzx r8d, byte[rax + r13]
        mov rax, qword[rbp - 144]
        movzx esi, byte[rax + r13]
        mov rax, qword[rbp - 48]
        movzx eax, byte[rax + r13]
        lea r10d, [r8 + rdx]
        imul r9d, r10d, -5
        mov r10, qword[rbp - 152]
        movzx r10d, byte[r10 + r13]
        add esi, r10d
        add esi, r9d
        lea r9d, [rax + rcx]
        imul r9d, r9d, 20
        add esi, r9d
        add esi, 16
        sar esi, 5
        movsxd rsi, esi
        movzx esi, byte[r14 + rsi + 512]
        movzx r9d, byte[rdi + r13]
        add esi, r9d
        inc esi
        shr esi, 1
        mov byte[rbx + r13 + 48], sil
        lea esi, [r10 + rax]
        imul esi, esi, -5
        lea r9d, [rcx + rdx]
        imul r9d, r9d, 20
        add r9d, r8d
        mov r8, qword[rbp - 160]
        movzx r8d, byte[r8 + r13]
        add r9d, esi
        lea esi, [r8 + r9]
        add esi, 16
        sar esi, 5
        movsxd rsi, esi
        movzx esi, byte[r14 + rsi + 512]
        movzx r9d, byte[r11 + r13]
        add esi, r9d
        inc esi
        shr esi, 1
        mov byte[rbx + r13 + 32], sil
        lea esi, [r8 + rcx]
        imul esi, esi, -5
        lea r9d, [r10 + rdx]
        imul r9d, r9d, 20
        add r9d, eax
        movzx eax, byte[r12 + r13]
        add r9d, esi
        lea esi, [rax + r9]
        add esi, 16
        sar esi, 5
        movsxd rsi, esi
        movzx esi, byte[r14 + rsi + 512]
        mov r9, qword[rbp - 56]
        movzx r9d, byte[r9 + r13]
        add esi, r9d
        inc esi
        shr esi, 1
        mov byte[rbx + r13 + 16], sil
        add eax, edx
        add r8d, r10d
        imul edx, r8d, 20
        add edx, ecx
        imul eax, eax, -5
        add edx, eax
        mov rax, qword[rbp - 168]
        movzx eax, byte[rax + r13]
        add eax, edx
        add eax, 16
        sar eax, 5
        cdqe
        movzx eax, byte[r14 + rax + 512]
        movzx ecx, byte[r15 + r13]
        add eax, ecx
        inc eax
        shr eax, 1
        mov byte[rbx + r13], al
        inc r13
        jmp avc_h264bsd_reconstruct_LBB5_7
avc_h264bsd_reconstruct_LBB5_9:
        mov r8, qword[rbp - 104]
        mov rdi, r12
        add rdi, r8
        add rdi, r13
        mov rax, qword[rbp - 48]
        add rax, r8
        add rax, r13
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 56]
        add rax, r8
        add rax, r13
        mov qword[rbp - 56], rax
        add rbx, qword[rbp - 64]
        add rbx, r13
        mov r13, qword[rbp - 112]
        jmp avc_h264bsd_reconstruct_LBB5_5
avc_h264bsd_reconstruct_LBB5_10:
        add rsp, 584
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdInterpolateHorHalf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 472
        mov rbx, rsi
        mov r15d, dword[rbp + 24]
        mov r12d, dword[rbp + 16]
        lea r13d, [r12 + 5]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB6_5
        lea eax, [r15 + rcx]
        cmp eax, r9d
        ja avc_h264bsd_reconstruct_LBB6_5
        test ecx, ecx
        js avc_h264bsd_reconstruct_LBB6_5
        lea eax, [rdx + r13]
        cmp eax, r8d
        ja avc_h264bsd_reconstruct_LBB6_5
        mov r13d, r8d
        jmp avc_h264bsd_reconstruct_LBB6_6
avc_h264bsd_reconstruct_LBB6_5:
        sub rsp, 8
        lea r14, [rbp - 512]
        mov rsi, r14
        push r13
        push r15
        push r13
        call h264bsdFillBlock
        add rsp, 32
        xor ecx, ecx
        xor edx, edx
        mov rdi, r14
avc_h264bsd_reconstruct_LBB6_6:
        imul ecx, r13d
        add ecx, edx
        lea rax, [rdi + rcx]
        add rax, 5
        sub r13d, r12d
        push 16
        pop rcx
        sub ecx, r12d
        mov qword[rbp - 48], rcx
        shr r12d, 2
        lea rdx, [h264bsdClip]
        mov qword[rbp - 56], r13
avc_h264bsd_reconstruct_LBB6_7:
        sub r15d, 1
        jb avc_h264bsd_reconstruct_LBB6_12
        mov qword[rbp - 64], r15
        movzx r14d, byte[rax - 5]
        movzx r10d, byte[rax - 4]
        movzx r11d, byte[rax - 3]
        movzx r9d, byte[rax - 2]
        movzx r13d, byte[rax - 1]
        xor edi, edi
        xor esi, esi
avc_h264bsd_reconstruct_LBB6_9:
        cmp r12d, edi
        je avc_h264bsd_reconstruct_LBB6_11
        mov r8d, r13d
        lea ecx, [r11 + r9]
        lea r15d, [r10 + r8]
        lea r13d, [r9 + r8]
        imul r13d, r13d, 20
        add r13d, r10d
        movzx r10d, byte[rax + 4*rdi]
        imul r15d, r15d, -5
        imul ecx, ecx, 20
        add r14d, ecx
        add r14d, r15d
        lea ecx, [r10 + r14]
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        mov cl, byte[rdx + rcx + 512]
        mov byte[rbx + 4*rdi], cl
        lea ecx, [r11 + r10]
        lea r14d, [r8 + r10]
        imul r14d, r14d, 20
        add r14d, r11d
        movzx r11d, byte[rax + 4*rdi + 1]
        imul ecx, ecx, -5
        add r13d, ecx
        lea ecx, [r11 + r13]
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        mov cl, byte[rdx + rcx + 512]
        mov byte[rbx + 4*rdi + 1], cl
        lea ecx, [r9 + r11]
        lea r15d, [r11 + r10]
        imul r15d, r15d, 20
        add r15d, r9d
        movzx r9d, byte[rax + 4*rdi + 2]
        imul ecx, ecx, -5
        add r14d, ecx
        lea ecx, [r9 + r14]
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        mov cl, byte[rdx + rcx + 512]
        mov byte[rbx + 4*rdi + 2], cl
        lea ecx, [r8 + r9]
        movzx r13d, byte[rax + 4*rdi + 3]
        imul ecx, ecx, -5
        add r15d, ecx
        lea ecx, [r15 + r13]
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        mov cl, byte[rdx + rcx + 512]
        mov byte[rbx + 4*rdi + 3], cl
        add rsi, -4
        inc rdi
        mov r14d, r8d
        jmp avc_h264bsd_reconstruct_LBB6_9
avc_h264bsd_reconstruct_LBB6_11:
        mov r13, qword[rbp - 56]
        add rax, r13
        sub rax, rsi
        add rbx, qword[rbp - 48]
        sub rbx, rsi
        mov r15, qword[rbp - 64]
        jmp avc_h264bsd_reconstruct_LBB6_7
avc_h264bsd_reconstruct_LBB6_12:
        add rsp, 472
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdInterpolateHorQuarter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 504
        mov qword[rbp - 56], rsi
        mov r15d, dword[rbp + 24]
        mov eax, dword[rbp + 16]
        mov r12, rax
        lea r13d, [rax + 5]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB7_5
        lea eax, [r15 + rcx]
        cmp eax, r9d
        ja avc_h264bsd_reconstruct_LBB7_5
        test ecx, ecx
        js avc_h264bsd_reconstruct_LBB7_5
        lea eax, [rdx + r13]
        cmp eax, r8d
        ja avc_h264bsd_reconstruct_LBB7_5
        mov r13d, r8d
        jmp avc_h264bsd_reconstruct_LBB7_6
avc_h264bsd_reconstruct_LBB7_5:
        sub rsp, 8
        lea r14, [rbp - 544]
        mov rsi, r14
        push r13
        push r15
        push r13
        call h264bsdFillBlock
        add rsp, 32
        xor ecx, ecx
        xor edx, edx
        mov rdi, r14
avc_h264bsd_reconstruct_LBB7_6:
        imul ecx, r13d
        add ecx, edx
        lea rax, [rdi + rcx]
        add rax, 5
        mov qword[rbp - 48], rax
        sub r13d, r12d
        push 16
        pop rax
        sub eax, r12d
        mov qword[rbp - 64], rax
        shr r12d, 2
        mov qword[rbp - 88], r12
        mov qword[rbp - 72], r13
avc_h264bsd_reconstruct_LBB7_7:
        sub r15d, 1
        jb avc_h264bsd_reconstruct_LBB7_12
        mov qword[rbp - 80], r15
        mov rax, qword[rbp - 48]
        movzx edx, byte[rax - 5]
        movzx r12d, byte[rax - 4]
        movzx r13d, byte[rax - 3]
        movzx r11d, byte[rax - 2]
        movzx eax, byte[rax - 1]
        xor r8d, r8d
        xor ebx, ebx
avc_h264bsd_reconstruct_LBB7_9:
        cmp dword[rbp - 88], r8d
        je avc_h264bsd_reconstruct_LBB7_11
        mov r15d, eax
        lea eax, [r11 + r13]
        lea r9d, [r12 + r15]
        mov rcx, qword[rbp - 48]
        movzx r10d, byte[rcx + 4*r8]
        imul r9d, r9d, -5
        imul eax, eax, 20
        add edx, eax
        add edx, r9d
        lea eax, [r10 + rdx]
        add eax, 16
        sar eax, 5
        mov esi, dword[rbp + 32]
        mov qword[rbp - 96], rbx
        test esi, esi
        cdqe
        lea rbx, [h264bsdClip]
        movzx eax, byte[rbx + rax + 512]
        mov edx, r11d
        cmove edx, r13d
        add eax, edx
        inc eax
        shr eax, 1
        test esi, esi
        mov r9d, r15d
        cmove r9d, r11d
        mov rdi, qword[rbp - 56]
        mov byte[rdi + 4*r8], al
        mov eax, r10d
        cmove eax, r15d
        movzx r14d, byte[rcx + 4*r8 + 1]
        mov edx, r14d
        cmove edx, r10d
        lea esi, [r11 + r15]
        imul esi, esi, 20
        add esi, r12d
        lea r12d, [r10 + r13]
        imul r12d, r12d, -5
        add esi, r12d
        add esi, r14d
        add esi, 16
        sar esi, 5
        movsxd rsi, esi
        movzx esi, byte[rbx + rsi + 512]
        add esi, r9d
        inc esi
        shr esi, 1
        mov byte[rdi + 4*r8 + 1], sil
        lea esi, [r15 + r10]
        imul r12d, esi, 20
        add r12d, r13d
        lea esi, [r11 + r14]
        imul esi, esi, -5
        add r12d, esi
        lea esi, [r14 + r10]
        imul esi, esi, 20
        add esi, r11d
        movzx r11d, byte[rcx + 4*r8 + 2]
        lea r9d, [r11 + r12]
        add r9d, 16
        sar r9d, 5
        movsxd r9, r9d
        movzx r9d, byte[rbx + r9 + 512]
        add eax, r9d
        inc eax
        shr eax, 1
        mov byte[rdi + 4*r8 + 2], al
        lea eax, [r15 + r11]
        imul eax, eax, -5
        add esi, eax
        movzx eax, byte[rcx + 4*r8 + 3]
        add esi, eax
        add esi, 16
        sar esi, 5
        movsxd rsi, esi
        movzx esi, byte[rbx + rsi + 512]
        add edx, esi
        inc edx
        mov rbx, qword[rbp - 96]
        shr edx, 1
        mov byte[rdi + 4*r8 + 3], dl
        add rbx, -4
        inc r8
        mov r13d, r14d
        mov r12d, r10d
        mov edx, r15d
        jmp avc_h264bsd_reconstruct_LBB7_9
avc_h264bsd_reconstruct_LBB7_11:
        mov r13, qword[rbp - 72]
        mov rax, qword[rbp - 48]
        add rax, r13
        sub rax, rbx
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 56]
        add rax, qword[rbp - 64]
        sub rax, rbx
        mov qword[rbp - 56], rax
        mov r15, qword[rbp - 80]
        jmp avc_h264bsd_reconstruct_LBB7_7
avc_h264bsd_reconstruct_LBB7_12:
        add rsp, 504
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdInterpolateHorVerQuarter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov rbx, rsi
        mov eax, dword[rbp + 16]
        lea r12d, [rax + 5]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB8_4
        lea eax, [r12 + rdx]
        cmp eax, r8d
        seta al
        test ecx, ecx
        sets sil
        or sil, al
        jne avc_h264bsd_reconstruct_LBB8_4
        mov eax, dword[rbp + 24]
        add eax, ecx
        add eax, 5
        cmp eax, r9d
        jbe avc_h264bsd_reconstruct_LBB8_3
avc_h264bsd_reconstruct_LBB8_4:
        mov r15d, dword[rbp + 24]
        lea eax, [r15 + 5]
        sub rsp, 8
        lea r14, [rbp - 592]
        mov rsi, r14
        push r12
        push rax
        push r12
        call h264bsdFillBlock
        add rsp, 32
        xor ecx, ecx
        xor edx, edx
        mov rdi, r14
avc_h264bsd_reconstruct_LBB8_5:
        imul ecx, r12d
        add ecx, edx
        add rcx, rdi
        mov eax, dword[rbp + 32]
        shr eax, 1
        and eax, 1
        or eax, 2
        imul eax, r12d
        mov qword[rbp - 72], rcx
        lea rdx, [rax + rcx]
        add rdx, 5
        mov qword[rbp - 64], r12
        mov r8d, dword[rbp + 16]
        sub r12d, r8d
        mov qword[rbp - 48], r12
        push 16
        pop rax
        sub eax, r8d
        mov qword[rbp - 80], rax
        shr r8d, 2
        lea rax, [h264bsdClip]
        mov ecx, r15d
avc_h264bsd_reconstruct_LBB8_6:
        sub ecx, 1
        jb avc_h264bsd_reconstruct_LBB8_11
        mov dword[rbp - 56], ecx
        movzx r14d, byte[rdx - 5]
        movzx r15d, byte[rdx - 4]
        movzx r13d, byte[rdx - 3]
        movzx r12d, byte[rdx - 2]
        movzx ecx, byte[rdx - 1]
        xor r11d, r11d
        xor r10d, r10d
avc_h264bsd_reconstruct_LBB8_8:
        cmp r8d, r11d
        je avc_h264bsd_reconstruct_LBB8_10
        mov esi, ecx
        lea edi, [r12 + r13]
        lea r9d, [r15 + rsi]
        lea ecx, [r12 + rsi]
        imul ecx, ecx, 20
        add ecx, r15d
        movzx r15d, byte[rdx + 4*r11]
        imul r9d, r9d, -5
        imul edi, edi, 20
        add r14d, edi
        add r14d, r9d
        lea edi, [r15 + r14]
        add edi, 16
        sar edi, 5
        movsxd rdi, edi
        mov dil, byte[rax + rdi + 512]
        mov byte[rbx + 4*r11], dil
        lea edi, [r15 + r13]
        lea r9d, [rsi + r15]
        imul r14d, r9d, 20
        add r14d, r13d
        movzx r13d, byte[rdx + 4*r11 + 1]
        imul edi, edi, -5
        add ecx, edi
        add ecx, r13d
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        mov cl, byte[rax + rcx + 512]
        mov byte[rbx + 4*r11 + 1], cl
        lea ecx, [r12 + r13]
        lea edi, [r15 + r13]
        imul edi, edi, 20
        add edi, r12d
        movzx r12d, byte[rdx + 4*r11 + 2]
        imul ecx, ecx, -5
        add r14d, ecx
        lea ecx, [r12 + r14]
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        mov cl, byte[rax + rcx + 512]
        mov byte[rbx + 4*r11 + 2], cl
        lea r9d, [rsi + r12]
        movzx ecx, byte[rdx + 4*r11 + 3]
        imul r9d, r9d, -5
        add edi, r9d
        add edi, ecx
        add edi, 16
        sar edi, 5
        movsxd rdi, edi
        mov dil, byte[rax + rdi + 512]
        mov byte[rbx + 4*r11 + 3], dil
        add r10, -4
        inc r11
        mov r14d, esi
        jmp avc_h264bsd_reconstruct_LBB8_8
avc_h264bsd_reconstruct_LBB8_10:
        add rdx, qword[rbp - 48]
        sub rdx, r10
        add rbx, qword[rbp - 80]
        sub rbx, r10
        mov ecx, dword[rbp - 56]
        jmp avc_h264bsd_reconstruct_LBB8_6
avc_h264bsd_reconstruct_LBB8_11:
        mov rdi, qword[rbp - 64]
        mov ecx, edi
        mov rsi, qword[rbp - 72]
        mov qword[rbp - 120], rcx
        add rsi, rcx
        mov ecx, dword[rbp + 32]
        mov rdx, rcx
        and edx, 1
        lea rcx, [rsi + rdx]
        add rdx, rsi
        add rdx, 2
        mov qword[rbp - 56], rdx
        mov esi, dword[rbp + 24]
        mov edx, esi
        shl edx, 4
        sub rbx, rdx
        lea edx, [rdi + 4*rdi]
        add rcx, rdx
        add rcx, 2
        mov qword[rbp - 48], rcx
        shr esi, 2
        mov ecx, edi
        neg ecx
        lea edx, [rcx + rcx]
        movsxd rdx, edx
        mov qword[rbp - 112], rdx
        movsxd rcx, ecx
        mov qword[rbp - 104], rcx
        lea ecx, [rdi + rdi]
        mov qword[rbp - 96], rcx
        shl edi, 2
        mov ecx, dword[rbp + 16]
        sub edi, ecx
        push 64
        pop rdx
        sub edx, ecx
        mov qword[rbp - 88], rdx
        mov ecx, ecx
        mov qword[rbp - 80], rcx
        mov qword[rbp - 64], rdi
avc_h264bsd_reconstruct_LBB8_12:
        sub esi, 1
        jb avc_h264bsd_reconstruct_LBB8_17
        mov qword[rbp - 128], rsi
        mov rdx, qword[rbp - 56]
        mov rdi, qword[rbp - 104]
        lea rcx, [rdx + rdi]
        mov qword[rbp - 72], rcx
        mov rcx, qword[rbp - 120]
        lea rsi, [rdx + rcx]
        mov qword[rbp - 144], rsi
        mov r8, qword[rbp - 96]
        add rdx, r8
        mov qword[rbp - 136], rdx
        mov rsi, qword[rbp - 48]
        lea r10, [rsi + r8]
        lea rdx, [rsi + rcx]
        lea r8, [rsi + rdi]
        mov rcx, qword[rbp - 112]
        lea r9, [rsi + rcx]
        xor r14d, r14d
avc_h264bsd_reconstruct_LBB8_14:
        cmp dword[rbp - 80], r14d
        je avc_h264bsd_reconstruct_LBB8_16
        movzx r11d, byte[r9 + r14]
        movzx r15d, byte[r8 + r14]
        movzx r13d, byte[rdx + r14]
        movzx edi, byte[r10 + r14]
        mov rcx, qword[rbp - 48]
        movzx esi, byte[rcx + r14]
        lea ecx, [r11 + r13]
        imul r12d, ecx, -5
        mov rcx, qword[rbp - 136]
        movzx ecx, byte[rcx + r14]
        add edi, ecx
        add edi, r12d
        lea r12d, [rsi + r15]
        imul r12d, r12d, 20
        add edi, r12d
        add edi, 16
        sar edi, 5
        movsxd rdi, edi
        movzx edi, byte[rax + rdi + 512]
        movzx r12d, byte[rbx + r14 + 48]
        add edi, r12d
        inc edi
        shr edi, 1
        mov byte[rbx + r14 + 48], dil
        lea edi, [rcx + rsi]
        imul edi, edi, -5
        lea r12d, [r15 + r11]
        imul r12d, r12d, 20
        add r12d, r13d
        mov r13, qword[rbp - 144]
        movzx r13d, byte[r13 + r14]
        add r12d, edi
        lea edi, [r12 + r13]
        add edi, 16
        sar edi, 5
        movsxd rdi, edi
        movzx edi, byte[rax + rdi + 512]
        movzx r12d, byte[rbx + r14 + 32]
        add edi, r12d
        inc edi
        shr edi, 1
        mov byte[rbx + r14 + 32], dil
        mov rdi, qword[rbp - 56]
        movzx edi, byte[rdi + r14]
        lea r12d, [rcx + r11]
        imul r12d, r12d, 20
        add r12d, esi
        lea esi, [r15 + r13]
        imul esi, esi, -5
        add r12d, esi
        lea esi, [rdi + r12]
        add esi, 16
        sar esi, 5
        movsxd rsi, esi
        movzx esi, byte[rax + rsi + 512]
        movzx r12d, byte[rbx + r14 + 16]
        add esi, r12d
        inc esi
        shr esi, 1
        mov byte[rbx + r14 + 16], sil
        add edi, r11d
        add r13d, ecx
        imul ecx, r13d, 20
        add ecx, r15d
        imul esi, edi, -5
        add ecx, esi
        mov rsi, qword[rbp - 72]
        movzx esi, byte[rsi + r14]
        add ecx, esi
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        movzx ecx, byte[rax + rcx + 512]
        movzx esi, byte[rbx + r14]
        add ecx, esi
        inc ecx
        shr ecx, 1
        mov byte[rbx + r14], cl
        inc r14
        jmp avc_h264bsd_reconstruct_LBB8_14
avc_h264bsd_reconstruct_LBB8_16:
        mov rdi, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        add rcx, rdi
        add rcx, r14
        mov qword[rbp - 56], rcx
        mov rcx, qword[rbp - 48]
        add rcx, rdi
        add rcx, r14
        mov qword[rbp - 48], rcx
        add rbx, qword[rbp - 88]
        add rbx, r14
        mov rsi, qword[rbp - 128]
        jmp avc_h264bsd_reconstruct_LBB8_12
avc_h264bsd_reconstruct_LBB8_17:
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_reconstruct_LBB8_3:
        mov r12d, r8d
        mov r15d, dword[rbp + 24]
        jmp avc_h264bsd_reconstruct_LBB8_5
h264bsdInterpolateMidHalf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1928
        mov rbx, rsi
        mov eax, dword[rbp + 24]
        mov esi, dword[rbp + 16]
        add esi, 5
        test edx, edx
        mov qword[rbp - 64], rax
        js avc_h264bsd_reconstruct_LBB9_4
        lea eax, [rsi + rdx]
        cmp eax, r8d
        seta al
        test ecx, ecx
        mov r10, rsi
        sets sil
        or sil, al
        mov rsi, r10
        mov eax, dword[rbp + 24]
        jne avc_h264bsd_reconstruct_LBB9_4
        mov eax, dword[rbp + 24]
        add eax, ecx
        add eax, 5
        cmp eax, r9d
        mov eax, dword[rbp + 24]
        jbe avc_h264bsd_reconstruct_LBB9_3
avc_h264bsd_reconstruct_LBB9_4:
        lea r12d, [rax + 5]
        sub rsp, 8
        lea r14, [rbp - 624]
        mov r15, rsi
        mov rsi, r14
        push r15
        push r12
        push r15
        call h264bsdFillBlock
        mov r9, r12
        mov rsi, r15
        add rsp, 32
        xor ecx, ecx
        xor edx, edx
        mov rdi, r14
avc_h264bsd_reconstruct_LBB9_5:
        imul ecx, esi
        add ecx, edx
        lea rax, [rdi + rcx]
        add rax, 5
        mov ecx, dword[rbp + 16]
        sub esi, ecx
        shr ecx, 2
        lea rdx, [rbp - 1968]
        mov qword[rbp - 48], rsi
avc_h264bsd_reconstruct_LBB9_6:
        sub r9d, 1
        jb avc_h264bsd_reconstruct_LBB9_11
        mov qword[rbp - 56], r9
        movzx r14d, byte[rax - 5]
        movzx r11d, byte[rax - 4]
        movzx r10d, byte[rax - 3]
        movzx r9d, byte[rax - 2]
        movzx r15d, byte[rax - 1]
        add rsi, rax
        xor edi, edi
avc_h264bsd_reconstruct_LBB9_8:
        cmp ecx, edi
        je avc_h264bsd_reconstruct_LBB9_9
        mov r8d, r15d
        lea r13d, [r10 + r9]
        lea r12d, [r11 + r8]
        lea r15d, [r9 + r8]
        imul r15d, r15d, 20
        add r15d, r11d
        movzx r11d, byte[rax + 4*rdi]
        imul r12d, r12d, -5
        imul r13d, r13d, 20
        add r13d, r14d
        add r13d, r12d
        add r13d, r11d
        mov dword[rdx], r13d
        lea r14d, [r10 + r11]
        lea r12d, [r8 + r11]
        imul r12d, r12d, 20
        add r12d, r10d
        movzx r10d, byte[rax + 4*rdi + 1]
        imul r14d, r14d, -5
        add r15d, r10d
        add r15d, r14d
        mov dword[rdx + 4], r15d
        lea r14d, [r9 + r10]
        lea r15d, [r10 + r11]
        imul r13d, r15d, 20
        add r13d, r9d
        movzx r9d, byte[rax + 4*rdi + 2]
        imul r14d, r14d, -5
        add r14d, r9d
        add r14d, r12d
        mov dword[rdx + 8], r14d
        lea r14d, [r8 + r9]
        movzx r15d, byte[rax + 4*rdi + 3]
        imul r14d, r14d, -5
        add r14d, r15d
        add r14d, r13d
        mov dword[rdx + 12], r14d
        add rdx, 16
        inc rdi
        add rsi, 4
        mov r14d, r8d
        jmp avc_h264bsd_reconstruct_LBB9_8
avc_h264bsd_reconstruct_LBB9_9:
        mov rax, rsi
        mov rsi, qword[rbp - 48]
        mov r9, qword[rbp - 56]
        jmp avc_h264bsd_reconstruct_LBB9_6
avc_h264bsd_reconstruct_LBB9_11:
        mov eax, dword[rbp + 16]
        mov rcx, rax
        mov edx, ecx
        lea rsi, [4*rdx - 1968]
        add rsi, rbp
        lea eax, [rax + 4*rax]
        mov qword[rbp - 56], rsi
        lea rax, [rsi + 4*rax]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 64]
        shr eax, 2
        mov qword[rbp - 64], rax
        mov eax, ecx
        neg eax
        add eax, eax
        cdqe
        lea esi, [rcx + rcx]
        push 64
        pop rdi
        sub edi, ecx
        mov qword[rbp - 96], rdi
        lea edi, [rcx + 2*rcx]
        shl rdi, 2
        neg rdi
        mov qword[rbp - 88], rdi
        movsxd rcx, ecx
        shl rcx, 2
        neg rcx
        mov qword[rbp - 80], rcx
        mov qword[rbp - 168], rdx
        lea rcx, [4*rdx]
        mov qword[rbp - 72], rcx
        shl rsi, 2
        mov qword[rbp - 104], rsi
        shl rax, 2
        mov qword[rbp - 112], rax
        mov r14d, 512
        lea r12, [h264bsdClip]
avc_h264bsd_reconstruct_LBB9_12:
        mov rax, qword[rbp - 64]
        sub eax, 1
        jb avc_h264bsd_reconstruct_LBB9_17
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 56]
        mov rdx, qword[rbp - 80]
        lea rcx, [rax + rdx]
        mov qword[rbp - 160], rcx
        mov rsi, qword[rbp - 72]
        lea rcx, [rax + rsi]
        mov qword[rbp - 152], rcx
        mov rcx, qword[rbp - 104]
        add rax, rcx
        mov qword[rbp - 144], rax
        mov rax, qword[rbp - 48]
        add rcx, rax
        mov qword[rbp - 136], rcx
        lea rcx, [rax + rsi]
        mov qword[rbp - 128], rcx
        lea rcx, [rax + rdx]
        mov qword[rbp - 120], rcx
        mov rcx, qword[rbp - 112]
        add rax, rcx
        mov r13, qword[rbp - 88]
        xor r10d, r10d
avc_h264bsd_reconstruct_LBB9_14:
        cmp dword[rbp - 168], r10d
        je avc_h264bsd_reconstruct_LBB9_16
        mov edx, dword[rax + 4*r10]
        mov rcx, qword[rbp - 120]
        mov ecx, dword[rcx + 4*r10]
        mov rsi, qword[rbp - 128]
        mov r9d, dword[rsi + 4*r10]
        mov rsi, qword[rbp - 48]
        mov r8d, dword[rsi + 4*r10]
        lea esi, [r9 + rdx]
        imul edi, esi, -5
        lea r11d, [r8 + rcx]
        mov rsi, qword[rbp - 144]
        mov esi, dword[rsi + 4*r10]
        imul r11d, r11d, 20
        mov r15, qword[rbp - 136]
        add edi, dword[r15 + 4*r10]
        add r11d, esi
        add r11d, r14d
        add r11d, edi
        sar r11d, 10
        movsxd rdi, r11d
        mov dil, byte[r12 + rdi + 512]
        mov byte[rbx + r10 + 48], dil
        lea edi, [rsi + r8]
        imul edi, edi, -5
        lea r11d, [rcx + rdx]
        imul r11d, r11d, 20
        add r11d, r9d
        mov r9, qword[rbp - 152]
        mov r9d, dword[r9 + 4*r10]
        add edi, r9d
        add edi, r11d
        add edi, r14d
        sar edi, 10
        movsxd rdi, edi
        mov dil, byte[r12 + rdi + 512]
        mov byte[rbx + r10 + 32], dil
        mov rdi, qword[rbp - 56]
        mov edi, dword[rdi + 4*r10]
        lea r11d, [rsi + rdx]
        imul r11d, r11d, 20
        add r11d, r8d
        lea r8d, [r9 + rcx]
        imul r8d, r8d, -5
        add r8d, edi
        add r8d, r11d
        add edi, edx
        add r9d, esi
        imul edx, r9d, 20
        add edx, ecx
        imul ecx, edi, -5
        add edx, ecx
        add r8d, r14d
        sar r8d, 10
        movsxd rcx, r8d
        mov cl, byte[r12 + rcx + 512]
        mov byte[rbx + r10 + 16], cl
        mov rcx, qword[rbp - 160]
        add edx, dword[rcx + 4*r10]
        add edx, r14d
        sar edx, 10
        movsxd rcx, edx
        mov cl, byte[r12 + rcx + 512]
        mov byte[rbx + r10], cl
        inc r10
        add r13, -4
        jmp avc_h264bsd_reconstruct_LBB9_14
avc_h264bsd_reconstruct_LBB9_16:
        add rbx, qword[rbp - 96]
        add rbx, r10
        sub qword[rbp - 56], r13
        sub qword[rbp - 48], r13
        jmp avc_h264bsd_reconstruct_LBB9_12
avc_h264bsd_reconstruct_LBB9_17:
        add rsp, 1928
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_reconstruct_LBB9_3:
        lea r9d, [rax + 5]
        mov esi, r8d
        jmp avc_h264bsd_reconstruct_LBB9_5
h264bsdInterpolateMidVerQuarter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1960
        mov rbx, rsi
        mov r10d, dword[rbp + 24]
        mov eax, dword[rbp + 16]
        lea r15d, [rax + 5]
        test edx, edx
        js avc_h264bsd_reconstruct_LBB10_4
        lea eax, [r15 + rdx]
        cmp eax, r8d
        seta al
        test ecx, ecx
        sets sil
        or sil, al
        jne avc_h264bsd_reconstruct_LBB10_4
        lea eax, [r10 + rcx]
        add eax, 5
        cmp eax, r9d
        jbe avc_h264bsd_reconstruct_LBB10_3
avc_h264bsd_reconstruct_LBB10_4:
        lea r12d, [r10 + 5]
        sub rsp, 8
        lea r14, [rbp - 656]
        mov rsi, r14
        push r15
        push r12
        push r15
        call h264bsdFillBlock
        mov rsi, r12
        add rsp, 32
        xor ecx, ecx
        xor edx, edx
        mov rdi, r14
        mov r8, r15
avc_h264bsd_reconstruct_LBB10_5:
        imul ecx, r8d
        add ecx, edx
        lea rax, [rdi + rcx]
        add rax, 5
        mov ecx, dword[rbp + 16]
        sub r8d, ecx
        shr ecx, 2
        lea rdx, [rbp - 2000]
        mov qword[rbp - 48], r8
avc_h264bsd_reconstruct_LBB10_6:
        sub esi, 1
        jb avc_h264bsd_reconstruct_LBB10_11
        mov qword[rbp - 56], rsi
        movzx r15d, byte[rax - 5]
        movzx r14d, byte[rax - 4]
        movzx r11d, byte[rax - 3]
        movzx r10d, byte[rax - 2]
        movzx esi, byte[rax - 1]
        lea rdi, [rax + r8]
        xor r8d, r8d
avc_h264bsd_reconstruct_LBB10_8:
        cmp ecx, r8d
        je avc_h264bsd_reconstruct_LBB10_9
        mov r9d, esi
        lea r13d, [r11 + r10]
        lea r12d, [r14 + r9]
        lea esi, [r10 + r9]
        imul esi, esi, 20
        add esi, r14d
        movzx r14d, byte[rax + 4*r8]
        imul r12d, r12d, -5
        imul r13d, r13d, 20
        add r13d, r15d
        add r13d, r12d
        add r13d, r14d
        mov dword[rdx], r13d
        lea r15d, [r11 + r14]
        lea r12d, [r9 + r14]
        imul r12d, r12d, 20
        add r12d, r11d
        movzx r11d, byte[rax + 4*r8 + 1]
        imul r15d, r15d, -5
        add esi, r11d
        add esi, r15d
        mov dword[rdx + 4], esi
        lea esi, [r10 + r11]
        lea r15d, [r11 + r14]
        imul r15d, r15d, 20
        add r15d, r10d
        movzx r10d, byte[rax + 4*r8 + 2]
        imul esi, esi, -5
        add esi, r10d
        add esi, r12d
        mov dword[rdx + 8], esi
        lea r12d, [r9 + r10]
        movzx esi, byte[rax + 4*r8 + 3]
        imul r12d, r12d, -5
        add r12d, esi
        add r12d, r15d
        mov dword[rdx + 12], r12d
        add rdx, 16
        inc r8
        add rdi, 4
        mov r15d, r9d
        jmp avc_h264bsd_reconstruct_LBB10_8
avc_h264bsd_reconstruct_LBB10_9:
        mov rax, rdi
        mov r8, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        jmp avc_h264bsd_reconstruct_LBB10_6
avc_h264bsd_reconstruct_LBB10_11:
        mov edx, dword[rbp + 16]
        mov esi, edx
        lea rcx, [4*rsi - 2000]
        add rcx, rbp
        lea eax, [rdx + 4*rdx]
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 48], rax
        mov eax, dword[rbp + 32]
        add eax, 2
        imul eax, edx
        mov qword[rbp - 56], rcx
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 64], rax
        mov ecx, dword[rbp + 24]
        shr ecx, 2
        mov eax, edx
        neg eax
        add eax, eax
        cdqe
        lea edi, [rdx + rdx]
        push 64
        pop r8
        sub r8d, edx
        mov qword[rbp - 96], r8
        lea r8d, [rdx + 2*rdx]
        shl r8, 2
        neg r8
        mov qword[rbp - 88], r8
        movsxd rdx, edx
        shl rdx, 2
        neg rdx
        mov qword[rbp - 80], rdx
        mov qword[rbp - 200], rsi
        lea rdx, [4*rsi]
        mov qword[rbp - 72], rdx
        shl rdi, 2
        mov qword[rbp - 104], rdi
        shl rax, 2
        mov qword[rbp - 112], rax
        mov r12d, 512
        lea r13, [h264bsdClip]
avc_h264bsd_reconstruct_LBB10_12:
        sub ecx, 1
        jb avc_h264bsd_reconstruct_LBB10_17
        mov qword[rbp - 120], rcx
        mov rax, qword[rbp - 56]
        mov rdx, qword[rbp - 80]
        lea rcx, [rax + rdx]
        mov qword[rbp - 192], rcx
        mov rdi, qword[rbp - 72]
        lea rcx, [rax + rdi]
        mov qword[rbp - 184], rcx
        mov rsi, qword[rbp - 104]
        add rax, rsi
        mov qword[rbp - 176], rax
        mov rax, qword[rbp - 48]
        lea rcx, [rax + rsi]
        mov qword[rbp - 168], rcx
        lea rcx, [rax + rdi]
        mov qword[rbp - 160], rcx
        lea rcx, [rax + rdx]
        mov qword[rbp - 152], rcx
        mov rcx, qword[rbp - 112]
        add rax, rcx
        mov qword[rbp - 144], rax
        mov rax, qword[rbp - 64]
        lea rcx, [rax + rdx]
        mov qword[rbp - 136], rcx
        lea rcx, [rax + rdi]
        mov qword[rbp - 128], rcx
        lea rdi, [rax + rsi]
        mov r10, qword[rbp - 88]
        xor esi, esi
avc_h264bsd_reconstruct_LBB10_14:
        cmp dword[rbp - 200], esi
        je avc_h264bsd_reconstruct_LBB10_16
        mov rax, qword[rbp - 144]
        mov r8d, dword[rax + 4*rsi]
        mov rax, qword[rbp - 152]
        mov r9d, dword[rax + 4*rsi]
        mov rax, qword[rbp - 160]
        mov r11d, dword[rax + 4*rsi]
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax + 4*rsi]
        lea eax, [r11 + r8]
        imul eax, eax, -5
        lea ecx, [r14 + r9]
        mov r15, qword[rbp - 176]
        mov r15d, dword[r15 + 4*rsi]
        imul ecx, ecx, 20
        mov rdx, qword[rbp - 168]
        add eax, dword[rdx + 4*rsi]
        add ecx, r15d
        add ecx, r12d
        add ecx, eax
        mov eax, dword[rdi + 4*rsi]
        sar ecx, 10
        movsxd rcx, ecx
        movzx ecx, byte[r13 + rcx + 512]
        add eax, 16
        sar eax, 5
        cdqe
        movzx eax, byte[r13 + rax + 512]
        add eax, ecx
        inc eax
        shr eax, 1
        mov byte[rbx + rsi + 48], al
        lea eax, [r15 + r14]
        imul eax, eax, -5
        lea ecx, [r9 + r8]
        imul ecx, ecx, 20
        add ecx, r11d
        mov r11, qword[rbp - 184]
        mov r11d, dword[r11 + 4*rsi]
        add eax, r11d
        add eax, ecx
        mov rcx, qword[rbp - 128]
        mov ecx, dword[rcx + 4*rsi]
        add eax, r12d
        sar eax, 10
        cdqe
        movzx eax, byte[r13 + rax + 512]
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        movzx ecx, byte[r13 + rcx + 512]
        add eax, ecx
        inc eax
        shr eax, 1
        mov byte[rbx + rsi + 32], al
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 4*rsi]
        lea ecx, [r15 + r8]
        imul ecx, ecx, 20
        add ecx, r14d
        lea r14d, [r11 + r9]
        imul r14d, r14d, -5
        add r14d, eax
        add r14d, ecx
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + 4*rsi]
        add r14d, r12d
        sar r14d, 10
        movsxd r14, r14d
        movzx r14d, byte[r13 + r14 + 512]
        add ecx, 16
        sar ecx, 5
        movsxd rcx, ecx
        movzx ecx, byte[r13 + rcx + 512]
        add ecx, r14d
        inc ecx
        shr ecx, 1
        mov byte[rbx + rsi + 16], cl
        add eax, r8d
        add r11d, r15d
        imul ecx, r11d, 20
        add ecx, r9d
        imul eax, eax, -5
        add ecx, eax
        mov rax, qword[rbp - 136]
        mov eax, dword[rax + 4*rsi]
        mov r8, qword[rbp - 192]
        add ecx, dword[r8 + 4*rsi]
        add ecx, r12d
        sar ecx, 10
        movsxd rcx, ecx
        movzx ecx, byte[r13 + rcx + 512]
        add eax, 16
        sar eax, 5
        cdqe
        movzx eax, byte[r13 + rax + 512]
        add eax, ecx
        inc eax
        shr eax, 1
        mov byte[rbx + rsi], al
        inc rsi
        add r10, -4
        jmp avc_h264bsd_reconstruct_LBB10_14
avc_h264bsd_reconstruct_LBB10_16:
        add rbx, qword[rbp - 96]
        add rbx, rsi
        sub qword[rbp - 56], r10
        sub qword[rbp - 48], r10
        sub qword[rbp - 64], r10
        mov rcx, qword[rbp - 120]
        jmp avc_h264bsd_reconstruct_LBB10_12
avc_h264bsd_reconstruct_LBB10_17:
        add rsp, 1960
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_reconstruct_LBB10_3:
        lea esi, [r10 + 5]
        jmp avc_h264bsd_reconstruct_LBB10_5
h264bsdInterpolateMidHorQuarter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1960
        mov qword[rbp - 72], rsi
        mov esi, dword[rbp + 24]
        mov eax, dword[rbp + 16]
        lea ebx, [rax + 5]
        test edx, edx
        mov qword[rbp - 88], rsi
        js avc_h264bsd_reconstruct_LBB11_3
        lea eax, [rbx + rdx]
        cmp eax, r8d
        seta al
        test ecx, ecx
        sets sil
        or sil, al
        mov esi, dword[rbp + 24]
        jne avc_h264bsd_reconstruct_LBB11_3
        lea eax, [rsi + rcx]
        add eax, 5
        cmp eax, r9d
        jbe avc_h264bsd_reconstruct_LBB11_4
avc_h264bsd_reconstruct_LBB11_3:
        lea eax, [rsi + 5]
        sub rsp, 8
        lea r14, [rbp - 656]
        mov rsi, r14
        push rbx
        push rax
        push rbx
        call h264bsdFillBlock
        mov esi, dword[rbp + 24]
        add rsp, 32
        xor ecx, ecx
        mov r8d, ebx
        xor edx, edx
        mov rdi, r14
avc_h264bsd_reconstruct_LBB11_4:
        imul ecx, r8d
        add ecx, edx
        movsxd rdx, ebx
        lea rax, [4*rdx - 2000]
        add rax, rbp
        mov qword[rbp - 56], rax
        mov eax, r8d
        mov qword[rbp - 144], rax
        add rdi, rax
        add rdi, rcx
        lea eax, [r8 + 4*r8]
        add rax, rdi
        mov qword[rbp - 48], rax
        shr esi, 2
        mov eax, r8d
        neg eax
        lea ecx, [rax + rax]
        movsxd rcx, ecx
        mov qword[rbp - 136], rcx
        cdqe
        mov qword[rbp - 128], rax
        lea eax, [r8 + r8]
        mov qword[rbp - 120], rax
        lea eax, [rbx + rbx]
        movsxd r9, eax
        push -5
        pop rax
        mov ecx, dword[rbp + 16]
        sub eax, ecx
        movsxd r10, eax
        shl r8d, 2
        sub r8d, ecx
        add r8d, -5
        lea eax, [rbx + 2*rbx]
        cdqe
        mov ecx, ebx
        mov qword[rbp - 64], rcx
        shl rax, 2
        neg rax
        mov qword[rbp - 96], rax
        shl r10, 2
        mov qword[rbp - 104], r10
        shl rdx, 2
        mov qword[rbp - 152], rdx
        shl r9, 2
        mov qword[rbp - 112], r9
        mov qword[rbp - 160], r8
avc_h264bsd_reconstruct_LBB11_5:
        sub esi, 1
        jb avc_h264bsd_reconstruct_LBB11_10
        mov dword[rbp - 76], esi
        mov rcx, qword[rbp - 56]
        mov rax, qword[rbp - 104]
        add rax, rcx
        mov qword[rbp - 208], rax
        mov rax, qword[rbp - 152]
        lea rax, [rcx + rax]
        mov qword[rbp - 200], rax
        mov rax, qword[rbp - 112]
        lea rax, [rcx + rax]
        mov qword[rbp - 192], rax
        mov rdx, qword[rbp - 128]
        lea rax, [rdi + rdx]
        mov qword[rbp - 184], rax
        mov rax, qword[rbp - 144]
        lea rcx, [rdi + rax]
        mov qword[rbp - 176], rcx
        mov r10, rdi
        mov rsi, qword[rbp - 120]
        lea rcx, [rdi + rsi]
        mov qword[rbp - 168], rcx
        mov rcx, qword[rbp - 48]
        lea r12, [rcx + rsi]
        lea rsi, [rcx + rax]
        lea rdi, [rcx + rdx]
        mov rax, qword[rbp - 136]
        add rax, rcx
        mov r11, qword[rbp - 96]
        xor r13d, r13d
avc_h264bsd_reconstruct_LBB11_7:
        cmp dword[rbp - 64], r13d
        je avc_h264bsd_reconstruct_LBB11_9
        movzx ebx, byte[rax + r13]
        movzx ecx, byte[rdi + r13]
        movzx r8d, byte[rsi + r13]
        movzx r14d, byte[r12 + r13]
        mov rdx, qword[rbp - 48]
        movzx r9d, byte[rdx + r13]
        lea edx, [r8 + rbx]
        imul r15d, edx, -5
        mov rdx, qword[rbp - 168]
        movzx edx, byte[rdx + r13]
        add r14d, edx
        add r14d, r15d
        lea r15d, [r9 + rcx]
        imul r15d, r15d, 20
        add r14d, r15d
        mov r15, qword[rbp - 192]
        mov dword[r15 + 4*r13], r14d
        lea r14d, [rdx + r9]
        imul r14d, r14d, -5
        lea r15d, [rcx + rbx]
        imul r15d, r15d, 20
        add r15d, r8d
        mov r8, qword[rbp - 176]
        movzx r8d, byte[r8 + r13]
        add r14d, r8d
        add r14d, r15d
        mov r15, qword[rbp - 200]
        mov dword[r15 + 4*r13], r14d
        movzx r14d, byte[r10 + r13]
        lea r15d, [rdx + rbx]
        imul r15d, r15d, 20
        add r15d, r9d
        lea r9d, [r8 + rcx]
        imul r9d, r9d, -5
        add r9d, r14d
        add r9d, r15d
        mov r15, qword[rbp - 56]
        mov dword[r15 + 4*r13], r9d
        add r14d, ebx
        mov r9, qword[rbp - 184]
        movzx r9d, byte[r9 + r13]
        imul ebx, r14d, -5
        add ebx, r9d
        add r8d, edx
        imul edx, r8d, 20
        add edx, ecx
        add edx, ebx
        mov rcx, qword[rbp - 208]
        mov dword[rcx + 4*r13], edx
        inc r13
        add r11, -4
        jmp avc_h264bsd_reconstruct_LBB11_7
avc_h264bsd_reconstruct_LBB11_9:
        mov r8, qword[rbp - 160]
        mov rdi, r10
        add rdi, r8
        add rdi, r13
        mov rax, qword[rbp - 48]
        add rax, r8
        add rax, r13
        mov qword[rbp - 48], rax
        sub qword[rbp - 56], r11
        mov esi, dword[rbp - 76]
        jmp avc_h264bsd_reconstruct_LBB11_5
avc_h264bsd_reconstruct_LBB11_10:
        mov eax, dword[rbp + 32]
        lea rax, [4*rax - 1992]
        add rax, rbp
        push 16
        pop rdx
        mov ecx, dword[rbp + 16]
        sub edx, ecx
        mov qword[rbp - 64], rdx
        shr ecx, 2
        mov qword[rbp - 56], rcx
        lea r9, [rbp - 2000]
        lea rsi, [h264bsdClip]
avc_h264bsd_reconstruct_LBB11_11:
        mov rcx, qword[rbp - 88]
        sub ecx, 1
        mov qword[rbp - 88], rcx
        jb avc_h264bsd_reconstruct_LBB11_16
        lea rdi, [r9 + 20]
        mov r15d, dword[r9]
        mov r13d, dword[r9 + 4]
        mov ecx, dword[r9 + 8]
        mov r14d, dword[r9 + 12]
        mov ebx, dword[r9 + 16]
        mov rdx, qword[rbp - 72]
        mov r8, qword[rbp - 64]
        add rdx, r8
        xor r9d, r9d
        xor r10d, r10d
avc_h264bsd_reconstruct_LBB11_13:
        cmp dword[rbp - 56], r10d
        je avc_h264bsd_reconstruct_LBB11_15
        mov r11d, ebx
        lea r12d, [rcx + r14]
        lea ebx, [r11 + r13]
        imul r12d, r12d, 20
        add r15d, r12d
        lea r12d, [r14 + r11]
        imul r12d, r12d, 20
        add r12d, r13d
        mov r13d, dword[rdi + r9]
        imul ebx, ebx, -5
        add r15d, ebx
        mov r8d, 512
        add r15d, r13d
        add r15d, r8d
        mov ebx, dword[rax + r9]
        sar r15d, 10
        movsxd r15, r15d
        movzx r15d, byte[rsi + r15 + 512]
        add ebx, 16
        sar ebx, 5
        movsxd rbx, ebx
        movzx ebx, byte[rsi + rbx + 512]
        add ebx, r15d
        inc ebx
        shr ebx, 1
        mov qword[rbp - 48], rdx
        mov rdx, qword[rbp - 72]
        mov byte[rdx + 4*r10], bl
        lea r15d, [rcx + r13]
        lea ebx, [r11 + r13]
        imul ebx, ebx, 20
        add ebx, ecx
        mov ecx, dword[rdi + r9 + 4]
        imul r15d, r15d, -5
        add r12d, ecx
        add r12d, r8d
        add r12d, r15d
        mov r15d, dword[rax + r9 + 4]
        sar r12d, 10
        movsxd r12, r12d
        movzx r12d, byte[rsi + r12 + 512]
        add r15d, 16
        sar r15d, 5
        movsxd r15, r15d
        movzx r15d, byte[rsi + r15 + 512]
        add r15d, r12d
        inc r15d
        shr r15d, 1
        mov byte[rdx + 4*r10 + 1], r15b
        lea r15d, [rcx + r14]
        lea r12d, [rcx + r13]
        imul r12d, r12d, 20
        add r12d, r14d
        mov r14d, dword[rdi + r9 + 8]
        imul r15d, r15d, -5
        add r15d, r14d
        add r15d, ebx
        mov ebx, dword[rax + r9 + 8]
        add r15d, r8d
        sar r15d, 10
        movsxd r15, r15d
        movzx r15d, byte[rsi + r15 + 512]
        add ebx, 16
        sar ebx, 5
        movsxd rbx, ebx
        movzx ebx, byte[rsi + rbx + 512]
        add ebx, r15d
        inc ebx
        shr ebx, 1
        mov byte[rdx + 4*r10 + 2], bl
        lea r15d, [r14 + r11]
        mov ebx, dword[rdi + r9 + 12]
        imul r15d, r15d, -5
        add r15d, ebx
        add r15d, r12d
        mov r12d, dword[rax + r9 + 12]
        add r15d, r8d
        sar r15d, 10
        movsxd r15, r15d
        movzx r15d, byte[rsi + r15 + 512]
        add r12d, 16
        sar r12d, 5
        movsxd r12, r12d
        movzx r12d, byte[rsi + r12 + 512]
        add r15d, r12d
        inc r15d
        shr r15d, 1
        mov byte[rdx + 4*r10 + 3], r15b
        mov rdx, qword[rbp - 48]
        inc r10
        add r9, 16
        add rdx, 4
        mov r15d, r11d
        jmp avc_h264bsd_reconstruct_LBB11_13
avc_h264bsd_reconstruct_LBB11_15:
        add rax, r9
        add rax, 20
        add rdi, r9
        mov r9, rdi
        mov qword[rbp - 72], rdx
        jmp avc_h264bsd_reconstruct_LBB11_11
avc_h264bsd_reconstruct_LBB11_16:
        add rsp, 1960
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdPredictSamples:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14d, r9d
        mov r13d, r8d
        mov r12d, ecx
        mov r15, rdx
        mov rcx, rsi
        mov ebx, dword[rbp + 16]
        mov eax, ebx
        shl eax, 4
        mov esi, r9d
        mov qword[rbp - 72], rdi
        add rsi, rdi
        add rsi, rax
        movsx edx, word[rcx]
        mov edi, edx
        and edi, 3
        mov qword[rbp - 56], rcx
        movsx ecx, word[rcx + 2]
        mov eax, ecx
        and eax, 3
        shl edi, 4
        lea r9, [avc_h264bsd_reconstruct_lumaFracPos]
        add r9, rdi
        mov r8d, dword[r15 + 8]
        shl r8d, 4
        mov eax, dword[r9 + 4*rax]
        mov r9d, dword[r15 + 12]
        shl r9d, 4
        add r12d, r14d
        sar edx, 2
        add edx, r12d
        add r13d, ebx
        sar ecx, 2
        add ecx, r13d
        mov r11d, dword[rbp + 32]
        mov r10d, dword[rbp + 24]
        mov rdi, qword[r15]
        cmp eax, 14
        mov qword[rbp - 64], r15
        mov dword[rbp - 44], r13d
        je avc_h264bsd_reconstruct_LBB12_34
        cmp eax, 1
        je avc_h264bsd_reconstruct_LBB12_16
        cmp eax, 2
        je avc_h264bsd_reconstruct_LBB12_18
        cmp eax, 3
        je avc_h264bsd_reconstruct_LBB12_20
        cmp eax, 4
        je avc_h264bsd_reconstruct_LBB12_21
        cmp eax, 5
        je avc_h264bsd_reconstruct_LBB12_23
        cmp eax, 6
        je avc_h264bsd_reconstruct_LBB12_24
        cmp eax, 7
        je avc_h264bsd_reconstruct_LBB12_26
        cmp eax, 8
        je avc_h264bsd_reconstruct_LBB12_27
        cmp eax, 9
        je avc_h264bsd_reconstruct_LBB12_28
        cmp eax, 10
        je avc_h264bsd_reconstruct_LBB12_30
        cmp eax, 11
        je avc_h264bsd_reconstruct_LBB12_31
        cmp eax, 12
        je avc_h264bsd_reconstruct_LBB12_32
        cmp eax, 13
        je avc_h264bsd_reconstruct_LBB12_33
        test eax, eax
        jne avc_h264bsd_reconstruct_LBB12_35
        sub rsp, 8
        push 16
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdFillBlock
        jmp avc_h264bsd_reconstruct_LBB12_37
avc_h264bsd_reconstruct_LBB12_16:
        add ecx, -2
        sub rsp, 8
        push 0
        jmp avc_h264bsd_reconstruct_LBB12_17
avc_h264bsd_reconstruct_LBB12_21:
        add edx, -2
        sub rsp, 8
        push 0
        jmp avc_h264bsd_reconstruct_LBB12_22
avc_h264bsd_reconstruct_LBB12_31:
        add edx, -2
        add ecx, -2
        sub rsp, 8
        push 1
        jmp avc_h264bsd_reconstruct_LBB12_29
avc_h264bsd_reconstruct_LBB12_20:
        add ecx, -2
        sub rsp, 8
        push 1
avc_h264bsd_reconstruct_LBB12_17:
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdInterpolateVerQuarter
        jmp avc_h264bsd_reconstruct_LBB12_37
avc_h264bsd_reconstruct_LBB12_24:
        add edx, -2
        add ecx, -2
        sub rsp, 8
        push 0
        jmp avc_h264bsd_reconstruct_LBB12_25
avc_h264bsd_reconstruct_LBB12_33:
        add edx, -2
        add ecx, -2
        sub rsp, 8
        push 1
        jmp avc_h264bsd_reconstruct_LBB12_36
avc_h264bsd_reconstruct_LBB12_34:
        add edx, -2
        add ecx, -2
        sub rsp, 8
        push 1
avc_h264bsd_reconstruct_LBB12_25:
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdInterpolateMidHorQuarter
        jmp avc_h264bsd_reconstruct_LBB12_37
avc_h264bsd_reconstruct_LBB12_32:
        add edx, -2
        sub rsp, 8
        push 1
avc_h264bsd_reconstruct_LBB12_22:
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdInterpolateHorQuarter
        jmp avc_h264bsd_reconstruct_LBB12_37
avc_h264bsd_reconstruct_LBB12_27:
        add edx, -2
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdInterpolateHorHalf
        jmp avc_h264bsd_reconstruct_LBB12_19
avc_h264bsd_reconstruct_LBB12_35:
        add edx, -2
        add ecx, -2
        sub rsp, 8
        push 3
        jmp avc_h264bsd_reconstruct_LBB12_36
avc_h264bsd_reconstruct_LBB12_30:
        add edx, -2
        add ecx, -2
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdInterpolateMidHalf
        jmp avc_h264bsd_reconstruct_LBB12_19
avc_h264bsd_reconstruct_LBB12_18:
        add ecx, -2
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdInterpolateVerHalf
avc_h264bsd_reconstruct_LBB12_19:
        pop rax
        pop rcx
        jmp avc_h264bsd_reconstruct_LBB12_38
avc_h264bsd_reconstruct_LBB12_28:
        add edx, -2
        add ecx, -2
        sub rsp, 8
        push 0
avc_h264bsd_reconstruct_LBB12_29:
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdInterpolateMidVerQuarter
        jmp avc_h264bsd_reconstruct_LBB12_37
avc_h264bsd_reconstruct_LBB12_23:
        add edx, -2
        add ecx, -2
        sub rsp, 8
        push 0
        jmp avc_h264bsd_reconstruct_LBB12_36
avc_h264bsd_reconstruct_LBB12_26:
        add edx, -2
        add ecx, -2
        sub rsp, 8
        push 2
avc_h264bsd_reconstruct_LBB12_36:
        push r11
        push r10
        mov r13, r10
        mov r15, r11
        call h264bsdInterpolateHorVerQuarter
avc_h264bsd_reconstruct_LBB12_37:
        add rsp, 32
avc_h264bsd_reconstruct_LBB12_38:
        shl ebx, 2
        and ebx, -8
        mov rax, qword[rbp - 72]
        add rax, rbx
        shr r14d, 1
        lea rsi, [r14 + rax]
        add rsi, 256
        mov rdi, qword[rbp - 64]
        mov r14d, dword[rdi + 8]
        mov edx, dword[rdi + 12]
        lea r8d, [8*r14]
        shr r12d, 1
        mov rax, qword[rbp - 56]
        movsx ecx, word[rax]
        mov ebx, ecx
        sar ebx, 3
        add ebx, r12d
        mov r9d, dword[rbp - 44]
        shr r9d, 1
        movzx r11d, word[rax + 2]
        movsx eax, r11w
        mov r12d, eax
        sar r12d, 3
        add r12d, r9d
        mov r10d, ecx
        and r10d, 7
        and eax, 7
        shr r13d, 1
        imul r14d, edx
        shl r14d, 8
        add r14, qword[rdi]
        shr r15d, 1
        test r10d, r10d
        setne dil
        test r11b, 7
        setne r9b
        and r9b, dil
        lea edx, [8*rdx]
        cmp r9b, 1
        jne avc_h264bsd_reconstruct_LBB12_40
        mov rdi, r14
        mov r9d, edx
        mov edx, ebx
        mov ecx, r12d
        push r15
        push r13
        push rax
        push r10
        call h264bsdInterpolateChromaHorVer
        jmp avc_h264bsd_reconstruct_LBB12_44
avc_h264bsd_reconstruct_LBB12_40:
        test cl, 7
        je avc_h264bsd_reconstruct_LBB12_42
        sub rsp, 8
        mov rdi, r14
        mov r9d, edx
        mov edx, ebx
        mov ecx, r12d
        push r15
        push r13
        push r10
        call h264bsdInterpolateChromaHor
        jmp avc_h264bsd_reconstruct_LBB12_44
avc_h264bsd_reconstruct_LBB12_42:
        mov r9d, edx
        sub rsp, 8
        test r11b, 7
        je avc_h264bsd_reconstruct_LBB12_45
        mov rdi, r14
        mov edx, ebx
        mov ecx, r12d
        push r15
        push r13
        push rax
        call h264bsdInterpolateChromaVer
        jmp avc_h264bsd_reconstruct_LBB12_44
avc_h264bsd_reconstruct_LBB12_45:
        push 8
        pop rax
        mov rdi, r14
        mov edx, ebx
        mov ecx, r12d
        mov dword[rbp - 44], r8d
        mov dword[rbp - 56], r9d
        push rax
        push r15
        push r13
        mov qword[rbp - 64], r13
        mov r13, rsi
        call h264bsdFillBlock
        add rsp, 32
        mov r9d, dword[rbp - 56]
        mov edi, r9d
        mov r8d, dword[rbp - 44]
        imul edi, r8d
        add rdi, r14
        add r13, 64
        sub rsp, 8
        mov rsi, r13
        mov edx, ebx
        mov ecx, r12d
        push 8
        pop rax
        push rax
        push r15
        push qword[rbp - 64]
        call h264bsdFillBlock
avc_h264bsd_reconstruct_LBB12_44:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdFillRow7:
        test edx, edx
        je avc_h264bsd_reconstruct_LBB13_1
        mov al, byte[rdi]
        jmp avc_h264bsd_reconstruct_LBB13_3
avc_h264bsd_reconstruct_LBB13_1:
        xor eax, eax
avc_h264bsd_reconstruct_LBB13_3:
        push rbp
        mov rbp, rsp
avc_h264bsd_reconstruct_LBB13_4:
        sub edx, 1
        jb avc_h264bsd_reconstruct_LBB13_5
        mov byte[rsi], al
        inc rsi
        jmp avc_h264bsd_reconstruct_LBB13_4
avc_h264bsd_reconstruct_LBB13_5:
        mov edx, ecx
        xor ecx, ecx
avc_h264bsd_reconstruct_LBB13_6:
        cmp edx, ecx
        je avc_h264bsd_reconstruct_LBB13_8
        mov r9b, byte[rdi + rcx]
        mov byte[rsi + rcx], r9b
        inc rcx
        jmp avc_h264bsd_reconstruct_LBB13_6
avc_h264bsd_reconstruct_LBB13_8:
        test r8d, r8d
        je avc_h264bsd_reconstruct_LBB13_10
        mov al, byte[rdi + rcx - 1]
avc_h264bsd_reconstruct_LBB13_10:
        mov edx, r8d
        xor edi, edi
avc_h264bsd_reconstruct_LBB13_11:
        cmp edx, edi
        je avc_h264bsd_reconstruct_LBB13_13
        lea r8, [rsi + rdi]
        mov byte[r8 + rcx], al
        inc rdi
        jmp avc_h264bsd_reconstruct_LBB13_11
avc_h264bsd_reconstruct_LBB13_13:
        pop rbp
        ret
        align 16
avc_h264bsd_reconstruct_lumaFracPos:
        dd 0
        dd 1
        dd 2
        dd 3
        dd 4
        dd 5
        dd 6
        dd 7
        dd 8
        dd 9
        dd 10
        dd 11
        dd 12
        dd 13
        dd 14
        dd 15
; Generated native x86-64 assembly.
h264bsdDecodeSeiMessage:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        mov r15d, ecx
        mov r14, rdx
        mov qword[rbp - 80], rsi
        mov r12, rdi
        xor ebx, ebx
        mov edx, 8568
        mov rdi, r14
        xor esi, esi
        call memset
        lea rax, [r14 + 8504]
        mov qword[rbp - 312], rax
        mov dword[rbp - 96], r15d
        mov eax, r15d
        mov qword[rbp - 208], rax
        lea rax, [r14 + 8548]
        mov qword[rbp - 136], rax
        lea rax, [r14 + 8500]
        mov qword[rbp - 304], rax
        lea rax, [r14 + 8492]
        mov qword[rbp - 296], rax
        lea rax, [r14 + 8496]
        mov qword[rbp - 216], rax
        lea rax, [r14 + 8488]
        mov qword[rbp - 288], rax
        lea rax, [r14 + 8484]
        mov qword[rbp - 280], rax
        lea rax, [r14 + 5376]
        mov qword[rbp - 272], rax
        lea rax, [r14 + 5380]
        mov qword[rbp - 200], rax
        lea rax, [r14 + 5408]
        mov qword[rbp - 120], rax
        lea rax, [r14 + 5412]
        mov qword[rbp - 184], rax
        lea rax, [r14 + 2300]
        mov qword[rbp - 264], rax
        lea rax, [r14 + 2272]
        mov qword[rbp - 256], rax
        lea rax, [r14 + 2276]
        mov qword[rbp - 192], rax
        lea rax, [r14 + 2296]
        mov qword[rbp - 152], rax
        lea rax, [r14 + 2260]
        mov qword[rbp - 176], rax
        lea rax, [r14 + 2264]
        mov qword[rbp - 168], rax
        lea rax, [r14 + 2268]
        mov qword[rbp - 144], rax
        lea rax, [r14 + 1792]
        mov qword[rbp - 248], rax
        lea rax, [r14 + 1804]
        mov qword[rbp - 112], rax
        lea rax, [r14 + 1808]
        mov qword[rbp - 328], rax
        lea rax, [r14 + 1936]
        mov qword[rbp - 320], rax
        lea rax, [r14 + 1056]
        mov qword[rbp - 240], rax
        lea rax, [r14 + 468]
        mov qword[rbp - 232], rax
        lea rax, [r14 + 476]
        mov qword[rbp - 88], rax
        lea rax, [r14 + 864]
        mov qword[rbp - 160], rax
        lea rax, [r14 + 992]
        mov qword[rbp - 128], rax
        mov qword[rbp - 56], r14
        lea rax, [r14 + 4]
        mov qword[rbp - 224], rax
        push 8
        pop r14
        push 1
        pop r15
        mov qword[rbp - 48], r12
avc_h264bsd_sei_LBB0_1:
        mov rdi, r12
        mov esi, r14d
        call h264bsdGetBits
        cmp eax, 255
        je avc_h264bsd_sei_LBB0_4
        mov r13d, eax
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        add r13d, ebx
        xor r12d, r12d
        push -16
        pop r14
        xor r15d, r15d
avc_h264bsd_sei_LBB0_6:
        mov rdi, qword[rbp - 48]
        push 8
        pop rsi
        call h264bsdGetBits
        cmp eax, 255
        jne avc_h264bsd_sei_LBB0_7
        add r15d, -255
        mov eax, 255
        add r14d, eax
        add r12d, eax
        jmp avc_h264bsd_sei_LBB0_6
avc_h264bsd_sei_LBB0_4:
        add ebx, 255
        mov r12, qword[rbp - 48]
        jmp avc_h264bsd_sei_LBB0_1
avc_h264bsd_sei_LBB0_7:
        mov ebx, eax
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_112
        mov rax, qword[rbp - 56]
        mov dword[rax], r13d
        test r13d, r13d
        je avc_h264bsd_sei_LBB0_29
        cmp r13d, 1
        je avc_h264bsd_sei_LBB0_44
        cmp r13d, 2
        je avc_h264bsd_sei_LBB0_83
        mov eax, ebx
        sub eax, r15d
        mov qword[rbp - 64], rax
        cmp r13d, 3
        je avc_h264bsd_sei_LBB0_98
        cmp r13d, 4
        je avc_h264bsd_sei_LBB0_100
        cmp r13d, 5
        je avc_h264bsd_sei_LBB0_109
        cmp r13d, 6
        je avc_h264bsd_sei_LBB0_120
        cmp r13d, 8
        push 1
        pop r15
        je avc_h264bsd_sei_LBB0_125
        cmp r13d, 9
        je avc_h264bsd_sei_LBB0_152
        cmp r13d, 10
        je avc_h264bsd_sei_LBB0_160
        cmp r13d, 11
        je avc_h264bsd_sei_LBB0_170
        cmp r13d, 12
        je avc_h264bsd_sei_LBB0_178
        cmp r13d, 13
        je avc_h264bsd_sei_LBB0_199
        cmp r13d, 14
        je avc_h264bsd_sei_LBB0_207
        cmp r13d, 15
        je avc_h264bsd_sei_LBB0_202
        cmp r13d, 16
        je avc_h264bsd_sei_LBB0_204
        cmp r13d, 17
        je avc_h264bsd_sei_LBB0_212
        cmp r13d, 18
        je avc_h264bsd_sei_LBB0_213
        cmp r13d, 7
        je avc_h264bsd_sei_LBB0_27
        mov r14, qword[rbp - 64]
        mov edi, r14d
        call fplay_avc_alloc
        mov rcx, qword[rbp - 56]
        mov qword[rcx + 8552], rax
        test rax, rax
        je avc_h264bsd_sei_LBB0_105
        mov dword[rcx + 8560], r14d
        add ebx, r12d
        xor r14d, r14d
avc_h264bsd_sei_LBB0_225:
        cmp rbx, r14
        je avc_h264bsd_sei_LBB0_207
        mov rdi, qword[rbp - 48]
        push 8
        pop rsi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx + 8552]
        mov byte[rcx + r14], al
        inc r14
        jmp avc_h264bsd_sei_LBB0_225
avc_h264bsd_sei_LBB0_83:
        mov r15, qword[rbp - 48]
        mov rdi, r15
        mov rsi, qword[rbp - 232]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        mov r14, qword[rbp - 56]
        jne avc_h264bsd_sei_LBB0_30
        mov rdi, r15
        push 1
        pop r15
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 472], ecx
        je avc_h264bsd_sei_LBB0_207
        mov r13, qword[rbp - 48]
        mov rdi, r13
        mov r14, qword[rbp - 88]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov eax, dword[r14]
        cmp eax, 2
        ja avc_h264bsd_sei_LBB0_3
        inc eax
        mov dword[r14], eax
        push -1
        pop r14
        mov r12, qword[rbp - 160]
avc_h264bsd_sei_LBB0_89:
        mov rax, qword[rbp - 88]
        mov eax, dword[rax]
        inc r14
        cmp r14, rax
        jae avc_h264bsd_sei_LBB0_94
        lea rsi, [r12 - 384]
        mov rdi, r13
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        lea rsi, [r12 - 256]
        mov rdi, r13
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        lea rsi, [r12 - 128]
        mov rdi, r13
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        lea r15, [r12 + 4]
        mov rdi, r13
        mov rsi, r12
        call h264bsdDecodeExpGolombSigned
        mov r12, r15
        push 1
        pop r15
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        jmp avc_h264bsd_sei_LBB0_89
avc_h264bsd_sei_LBB0_98:
        cmp ebx, r15d
        push 1
        pop r15
        je avc_h264bsd_sei_LBB0_207
        mov rsi, qword[rbp - 64]
        shl esi, 3
        mov rdi, qword[rbp - 48]
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        jmp avc_h264bsd_sei_LBB0_207
avc_h264bsd_sei_LBB0_152:
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov rax, qword[rbp - 56]
        mov dword[rax + 2256], ecx
        jne avc_h264bsd_sei_LBB0_207
        mov r14, qword[rbp - 48]
        mov rdi, r14
        mov rsi, qword[rbp - 176]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov rdi, r14
        mov r14, qword[rbp - 168]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov eax, dword[r14]
        cmp eax, 6
        ja avc_h264bsd_sei_LBB0_3
        test eax, eax
        je avc_h264bsd_sei_LBB0_207
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 144]
        jmp avc_h264bsd_sei_LBB0_159
avc_h264bsd_sei_LBB0_212:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 304]
        jmp avc_h264bsd_sei_LBB0_203
avc_h264bsd_sei_LBB0_204:
        mov r14, qword[rbp - 48]
        mov rdi, r14
        mov rsi, qword[rbp - 296]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov rdi, r14
        mov r14, qword[rbp - 216]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        inc dword[r14]
        jmp avc_h264bsd_sei_LBB0_207
avc_h264bsd_sei_LBB0_100:
        mov r13, qword[rbp - 48]
        mov rdi, r13
        push 8
        pop rsi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_112
        mov r12, qword[rbp - 56]
        mov dword[r12 + 1000], eax
        push 1
        pop r14
        cmp eax, 255
        jne avc_h264bsd_sei_LBB0_104
        mov rdi, r13
        push 8
        pop rsi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_112
        mov dword[r12 + 1004], eax
        push 2
        pop r14
avc_h264bsd_sei_LBB0_104:
        sub ebx, r14d
        sub ebx, r15d
        mov rdi, rbx
        call fplay_avc_alloc
        mov qword[r12 + 1008], rax
        mov dword[r12 + 1016], ebx
        test rax, rax
        je avc_h264bsd_sei_LBB0_105
        mov ebx, r14d
        xor r14d, r14d
        push 1
        pop r15
avc_h264bsd_sei_LBB0_107:
        mov rdi, qword[rbp - 48]
        push 8
        pop rsi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx + 1008]
        mov byte[rcx + r14], al
        inc r14
        lea eax, [rbx + r14]
        cmp eax, dword[rbp - 64]
        jb avc_h264bsd_sei_LBB0_107
        jmp avc_h264bsd_sei_LBB0_207
avc_h264bsd_sei_LBB0_213:
        mov r12, qword[rbp - 48]
        mov rdi, r12
        mov r14, qword[rbp - 312]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov ecx, dword[r14]
        inc ecx
        mov dword[r14], ecx
        cmp ecx, dword[rbp - 96]
        ja avc_h264bsd_sei_LBB0_3
        xor ebx, ebx
        mov r14, qword[rbp - 56]
        mov r13, qword[rbp - 208]
avc_h264bsd_sei_LBB0_216:
        mov eax, ecx
        cmp rbx, rax
        jae avc_h264bsd_sei_LBB0_219
        lea rax, [avc_h264bsd_sei_ceilLog2NumSliceGroups]
        mov esi, dword[rax + 4*r13]
        mov rdi, r12
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*rbx + 8508], eax
        mov ecx, dword[r14 + 8504]
        lea edx, [rcx - 1]
        inc rbx
        cmp eax, edx
        ja avc_h264bsd_sei_LBB0_3
        jmp avc_h264bsd_sei_LBB0_216
avc_h264bsd_sei_LBB0_120:
        mov r12, qword[rbp - 48]
        mov rdi, r12
        mov rsi, qword[rbp - 240]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        push 1
        pop r15
        mov r14, qword[rbp - 56]
        jne avc_h264bsd_sei_LBB0_30
        mov rdi, r12
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 1060], ecx
        mov rdi, r12
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 1064], ecx
        mov rdi, r12
        push 2
        pop rsi
        call h264bsdGetBits
        cmp eax, 2
        ja avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 1068], eax
        jmp avc_h264bsd_sei_LBB0_207
avc_h264bsd_sei_LBB0_170:
        mov rdi, qword[rbp - 48]
        mov r14, qword[rbp - 264]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov eax, dword[r14]
        inc eax
        mov dword[r14], eax
        cmp eax, 256
        ja avc_h264bsd_sei_LBB0_3
        xor ebx, ebx
avc_h264bsd_sei_LBB0_173:
        mov eax, eax
        cmp rbx, rax
        jae avc_h264bsd_sei_LBB0_207
        mov r12, qword[rbp - 48]
        mov rdi, r12
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov r14, qword[rbp - 56]
        mov dword[r14 + 4*rbx + 2304], ecx
        mov rdi, r12
        push 16
        pop r13
        mov esi, r13d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*rbx + 3328], eax
        mov rdi, r12
        mov esi, r13d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*rbx + 4352], eax
        inc rbx
        mov eax, dword[r14 + 2300]
        jmp avc_h264bsd_sei_LBB0_173
avc_h264bsd_sei_LBB0_199:
        mov rdi, qword[rbp - 48]
        mov r14, qword[rbp - 280]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        xor ebx, ebx
        cmp dword[r14], 16385
        setae bl
        jmp avc_h264bsd_sei_LBB0_201
avc_h264bsd_sei_LBB0_29:
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 88]
        mov r14d, dword[rax + 500]
        mov r12d, dword[rax + 896]
        mov r13d, dword[rax + 80]
        mov eax, dword[rax + 496]
        mov dword[rbp - 64], eax
        mov rdi, qword[rbp - 48]
        mov r15, qword[rbp - 224]
        mov rsi, r15
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        cmp dword[r15], 31
        ja avc_h264bsd_sei_LBB0_112
        test r13d, r13d
        mov r13, qword[rbp - 56]
        je avc_h264bsd_sei_LBB0_38
        xor ebx, ebx
avc_h264bsd_sei_LBB0_34:
        cmp r14, rbx
        je avc_h264bsd_sei_LBB0_38
        mov r15, qword[rbp - 48]
        mov rdi, r15
        mov esi, r12d
        call h264bsdGetBits
        lea ecx, [rax + 1]
        cmp ecx, 2
        jb avc_h264bsd_sei_LBB0_112
        mov dword[r13 + 4*rbx + 8], eax
        mov rdi, r15
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_112
        mov dword[r13 + 4*rbx + 136], eax
        inc rbx
        jmp avc_h264bsd_sei_LBB0_34
avc_h264bsd_sei_LBB0_160:
        mov r14, qword[rbp - 48]
        mov rdi, r14
        mov r12, qword[rbp - 256]
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        cmp dword[r12], 255
        ja avc_h264bsd_sei_LBB0_3
        mov rdi, r14
        mov r12, qword[rbp - 192]
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        cmp dword[r12], 65535
        ja avc_h264bsd_sei_LBB0_3
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov rbx, qword[rbp - 56]
        mov dword[rbx + 2280], ecx
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 2284], ecx
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 2288], ecx
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 2292], ecx
        jne avc_h264bsd_sei_LBB0_207
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 152]
        jmp avc_h264bsd_sei_LBB0_159
avc_h264bsd_sei_LBB0_202:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 288]
avc_h264bsd_sei_LBB0_203:
        call h264bsdDecodeExpGolombUnsigned
        mov ebx, eax
avc_h264bsd_sei_LBB0_201:
        test ebx, ebx
        jne avc_h264bsd_sei_LBB0_113
        jmp avc_h264bsd_sei_LBB0_207
avc_h264bsd_sei_LBB0_178:
        mov r14, qword[rbp - 48]
        mov rdi, r14
        mov r12, qword[rbp - 272]
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        cmp dword[r12], 255
        ja avc_h264bsd_sei_LBB0_3
        mov rdi, r14
        mov r12, qword[rbp - 200]
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        cmp dword[r12], 65535
        ja avc_h264bsd_sei_LBB0_3
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov rbx, qword[rbp - 56]
        mov dword[rbx + 5384], ecx
        jne avc_h264bsd_sei_LBB0_185
        mov rdi, r14
        call h264bsdShowBits32
        mov dword[rbx + 5388], eax
        mov rdi, r14
        push 32
        pop rsi
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
avc_h264bsd_sei_LBB0_185:
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 5392], ecx
        push 16
        pop r12
        jne avc_h264bsd_sei_LBB0_191
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 5396], ecx
        mov rdi, r14
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[rbx + 5400], eax
        mov rdi, r14
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[rbx + 5404], eax
avc_h264bsd_sei_LBB0_191:
        mov rdi, r14
        mov r14, qword[rbp - 120]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov eax, dword[r14]
        cmp eax, 255
        ja avc_h264bsd_sei_LBB0_3
        mov r12, qword[rbp - 184]
        xor r14d, r14d
avc_h264bsd_sei_LBB0_194:
        mov eax, eax
        cmp r14, rax
        jae avc_h264bsd_sei_LBB0_207
        mov r13, qword[rbp - 48]
        mov rdi, r13
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        lea rsi, [r12 + 1024]
        mov rdi, r13
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r12 + 2048], eax
        inc r14
        mov rax, qword[rbp - 120]
        mov eax, dword[rax]
        add r12, 4
        jmp avc_h264bsd_sei_LBB0_194
avc_h264bsd_sei_LBB0_125:
        mov rax, qword[rbp - 80]
        mov ecx, dword[rax + 60]
        imul ecx, dword[rax + 56]
        mov dword[rbp - 64], ecx
        mov r13, qword[rbp - 48]
        mov rdi, r13
        mov rsi, qword[rbp - 248]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        mov r14, qword[rbp - 56]
        jne avc_h264bsd_sei_LBB0_30
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 1796], ecx
        je avc_h264bsd_sei_LBB0_3
        mov rdi, r13
        mov r14, qword[rbp - 112]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov eax, dword[r14]
        inc eax
        mov dword[r14], eax
        cmp eax, 16
        ja avc_h264bsd_sei_LBB0_3
        mov ecx, dword[rbp - 64]
        mov qword[rbp - 72], rcx
        lea rcx, [4*rcx]
        mov qword[rbp - 104], rcx
        xor r14d, r14d
avc_h264bsd_sei_LBB0_131:
        cmp r14d, eax
        jae avc_h264bsd_sei_LBB0_132
        mov r12d, r14d
        mov rax, qword[rbp - 328]
        lea rsi, [rax + 4*r12]
        mov rdi, r13
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov rdi, r13
        mov rax, qword[rbp - 320]
        lea r13, [rax + 4*r12]
        mov rsi, r13
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov eax, dword[r13]
        cmp eax, 2
        ja avc_h264bsd_sei_LBB0_112
        mov dword[rbp - 92], r14d
        je avc_h264bsd_sei_LBB0_146
        cmp eax, 1
        mov r15, qword[rbp - 56]
        mov r13, qword[rbp - 48]
        jne avc_h264bsd_sei_LBB0_151
        mov rdi, qword[rbp - 104]
        call fplay_avc_alloc
        mov qword[r15 + 8*r12 + 2000], rax
        test rax, rax
        je avc_h264bsd_sei_LBB0_105
        and qword[r15 + 8*r12 + 2128], 0
        xor ebx, ebx
avc_h264bsd_sei_LBB0_142:
        cmp qword[rbp - 72], rbx
        je avc_h264bsd_sei_LBB0_151
        mov rdi, r13
        push 1
        pop r14
        mov esi, r14d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_144
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov rax, qword[r15 + 8*r12 + 2000]
        mov dword[rax + 4*rbx], ecx
        inc rbx
        jmp avc_h264bsd_sei_LBB0_142
avc_h264bsd_sei_LBB0_146:
        mov rdi, qword[rbp - 104]
        call fplay_avc_alloc
        mov rcx, qword[rbp - 56]
        mov qword[rcx + 8*r12 + 2128], rax
        test rax, rax
        mov r13, qword[rbp - 48]
        je avc_h264bsd_sei_LBB0_105
        and qword[rcx + 8*r12 + 2000], 0
        xor r14d, r14d
        xor r15d, r15d
avc_h264bsd_sei_LBB0_148:
        cmp r15d, dword[rbp - 64]
        jae avc_h264bsd_sei_LBB0_151
        mov rdi, r13
        mov r13d, r14d
        lea rsi, [rax + 4*r13]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 8*r12 + 2128]
        mov ecx, dword[rax + 4*r13]
        add r15d, ecx
        inc r15d
        inc r14d
        mov r13, qword[rbp - 48]
        jmp avc_h264bsd_sei_LBB0_148
avc_h264bsd_sei_LBB0_151:
        mov r14d, dword[rbp - 92]
        inc r14d
        mov rax, qword[rbp - 112]
        mov eax, dword[rax]
        jmp avc_h264bsd_sei_LBB0_131
avc_h264bsd_sei_LBB0_109:
        xor r15d, r15d
        mov r12, qword[rbp - 56]
        mov r13, qword[rbp - 48]
avc_h264bsd_sei_LBB0_110:
        cmp r15, 4
        je avc_h264bsd_sei_LBB0_115
        mov rdi, r13
        call h264bsdShowBits32
        mov dword[r12 + 4*r15 + 1024], eax
        mov rdi, r13
        push 32
        pop rsi
        call h264bsdFlushBits
        inc r15
        cmp eax, -1
        jne avc_h264bsd_sei_LBB0_110
        jmp avc_h264bsd_sei_LBB0_112
avc_h264bsd_sei_LBB0_44:
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 88]
        mov esi, dword[rax + 900]
        mov ebx, dword[rax + 904]
        mov ecx, dword[rax + 908]
        mov dword[rbp - 64], ecx
        cmp dword[rax + 80], 0
        je avc_h264bsd_sei_LBB0_46
        mov r14d, dword[rax + 916]
        push 1
        pop r15
        mov r12, qword[rbp - 56]
        mov r13, qword[rbp - 48]
        jmp avc_h264bsd_sei_LBB0_47
avc_h264bsd_sei_LBB0_115:
        mov r15, qword[rbp - 64]
        add r15d, -16
        mov rdi, r15
        call fplay_avc_alloc
        mov qword[r12 + 1040], rax
        test rax, rax
        je avc_h264bsd_sei_LBB0_105
        mov dword[r12 + 1048], r15d
        add ebx, r14d
        xor r14d, r14d
        push 1
        pop r15
avc_h264bsd_sei_LBB0_117:
        cmp rbx, r14
        je avc_h264bsd_sei_LBB0_207
        mov rdi, qword[rbp - 48]
        push 8
        pop rsi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx + 1040]
        mov byte[rcx + r14], al
        inc r14
        jmp avc_h264bsd_sei_LBB0_117
avc_h264bsd_sei_LBB0_38:
        cmp dword[rbp - 64], 0
        push 1
        pop r15
        je avc_h264bsd_sei_LBB0_207
        xor ebx, ebx
avc_h264bsd_sei_LBB0_40:
        cmp r14, rbx
        je avc_h264bsd_sei_LBB0_207
        mov r13, qword[rbp - 48]
        mov rdi, r13
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov rdi, r13
        mov r13, qword[rbp - 56]
        mov dword[r13 + 4*rbx + 8], eax
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r13 + 4*rbx + 136], eax
        inc rbx
        jmp avc_h264bsd_sei_LBB0_40
avc_h264bsd_sei_LBB0_46:
        cmp dword[rax + 496], 0
        mov r14d, dword[rax + 916]
        push 1
        pop r15
        mov r12, qword[rbp - 56]
        mov r13, qword[rbp - 48]
        je avc_h264bsd_sei_LBB0_50
avc_h264bsd_sei_LBB0_47:
        mov rdi, r13
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r12 + 264], eax
        mov rdi, r13
        mov esi, ebx
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r12 + 268], eax
avc_h264bsd_sei_LBB0_50:
        test r14d, r14d
        je avc_h264bsd_sei_LBB0_207
        mov rdi, qword[rbp - 48]
        push 4
        pop rsi
        call h264bsdGetBits
        cmp eax, 8
        ja avc_h264bsd_sei_LBB0_3
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 272], eax
        push 32
        pop rbx
        sub ebx, dword[rbp - 64]
        mov dword[rbp - 72], ebx
        xor r12d, r12d
avc_h264bsd_sei_LBB0_53:
        mov eax, eax
        lea rcx, [avc_h264bsd_sei_numClockTS]
        mov eax, dword[rcx + 4*rax]
        cmp r12, rax
        jae avc_h264bsd_sei_LBB0_207
        mov r13, qword[rbp - 48]
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov r14, qword[rbp - 56]
        mov dword[r14 + 4*r12 + 276], ecx
        jne avc_h264bsd_sei_LBB0_82
        mov rdi, r13
        push 2
        pop rsi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*r12 + 300], eax
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 4*r12 + 312], ecx
        mov rdi, r13
        push 5
        pop rsi
        call h264bsdGetBits
        cmp eax, 6
        ja avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*r12 + 324], eax
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 4*r12 + 336], ecx
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 4*r12 + 348], ecx
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 4*r12 + 360], ecx
        mov rdi, r13
        push 8
        pop rsi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*r12 + 372], eax
        cmp dword[r14 + 4*r12 + 336], 0
        je avc_h264bsd_sei_LBB0_67
        mov rdi, r13
        push 6
        pop rbx
        mov esi, ebx
        call h264bsdGetBits
        cmp eax, 59
        ja avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*r12 + 396], eax
        mov rdi, r13
        mov esi, ebx
        call h264bsdGetBits
        cmp eax, 59
        ja avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*r12 + 420], eax
avc_h264bsd_sei_LBB0_75:
        mov rdi, r13
        push 5
        pop rsi
        call h264bsdGetBits
        cmp eax, 23
        ja avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*r12 + 444], eax
        jmp avc_h264bsd_sei_LBB0_77
avc_h264bsd_sei_LBB0_67:
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 4*r12 + 384], ecx
        push 6
        pop rsi
        jne avc_h264bsd_sei_LBB0_77
        mov rdi, r13
        call h264bsdGetBits
        cmp eax, 59
        ja avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*r12 + 396], eax
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 4*r12 + 408], ecx
        push 6
        pop rsi
        jne avc_h264bsd_sei_LBB0_77
        mov rdi, r13
        call h264bsdGetBits
        cmp eax, 59
        ja avc_h264bsd_sei_LBB0_3
        mov dword[r14 + 4*r12 + 420], eax
        mov rdi, r13
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 4*r12 + 432], ecx
        je avc_h264bsd_sei_LBB0_75
avc_h264bsd_sei_LBB0_77:
        mov esi, dword[rbp - 64]
        test esi, esi
        je avc_h264bsd_sei_LBB0_78
        mov rdi, r13
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        mov ecx, dword[rbp - 72]
        shl eax, cl
        sar eax, cl
        jmp avc_h264bsd_sei_LBB0_81
avc_h264bsd_sei_LBB0_78:
        xor eax, eax
avc_h264bsd_sei_LBB0_81:
        mov dword[r14 + 4*r12 + 456], eax
avc_h264bsd_sei_LBB0_82:
        inc r12
        mov eax, dword[r14 + 272]
        jmp avc_h264bsd_sei_LBB0_53
avc_h264bsd_sei_LBB0_219:
        mov rdi, r12
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 8540], ecx
        mov rdi, r12
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 8544], ecx
        jne avc_h264bsd_sei_LBB0_207
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 136]
avc_h264bsd_sei_LBB0_159:
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
avc_h264bsd_sei_LBB0_207:
        mov r12, qword[rbp - 48]
        push 8
        pop r14
avc_h264bsd_sei_LBB0_208:
        mov rdi, r12
        call h264bsdIsByteAligned
        mov rdi, r12
        test eax, eax
        jne avc_h264bsd_sei_LBB0_228
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, 1
        jne avc_h264bsd_sei_LBB0_3
avc_h264bsd_sei_LBB0_210:
        mov rdi, r12
        call h264bsdIsByteAligned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_208
        mov rdi, r12
        mov esi, r15d
        call h264bsdGetBits
        test eax, eax
        jne avc_h264bsd_sei_LBB0_3
        jmp avc_h264bsd_sei_LBB0_210
avc_h264bsd_sei_LBB0_228:
        call h264bsdMoreRbspData
        xor ebx, ebx
        test eax, eax
        jne avc_h264bsd_sei_LBB0_1
        jmp avc_h264bsd_sei_LBB0_229
avc_h264bsd_sei_LBB0_94:
        mov rdi, r13
        mov r14, qword[rbp - 128]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_sei_LBB0_30
        mov eax, dword[r14]
        cmp eax, 16384
        ja avc_h264bsd_sei_LBB0_3
        cmp eax, 2
        jb avc_h264bsd_sei_LBB0_207
        mov rax, qword[rbp - 88]
        cmp dword[rax], 1
        ja avc_h264bsd_sei_LBB0_3
        jmp avc_h264bsd_sei_LBB0_207
avc_h264bsd_sei_LBB0_132:
        mov eax, eax
        push 1
        pop r15
avc_h264bsd_sei_LBB0_133:
        cmp rax, 15
        ja avc_h264bsd_sei_LBB0_207
        mov rcx, qword[rbp - 56]
        and qword[rcx + 8*rax + 2000], 0
        and qword[rcx + 8*rax + 2128], 0
        inc rax
        jmp avc_h264bsd_sei_LBB0_133
avc_h264bsd_sei_LBB0_112:
        push 1
        pop rbx
        jmp avc_h264bsd_sei_LBB0_113
avc_h264bsd_sei_LBB0_3:
        mov ebx, r15d
avc_h264bsd_sei_LBB0_113:
        mov eax, ebx
avc_h264bsd_sei_LBB0_114:
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_sei_LBB0_30:
        mov ebx, eax
        jmp avc_h264bsd_sei_LBB0_113
avc_h264bsd_sei_LBB0_144:
        mov ebx, r14d
        jmp avc_h264bsd_sei_LBB0_113
avc_h264bsd_sei_LBB0_105:
        mov ebx, 65535
        jmp avc_h264bsd_sei_LBB0_113
avc_h264bsd_sei_LBB0_27:
        push 1
        pop rbx
        mov rdi, qword[rbp - 48]
        mov esi, ebx
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_sei_LBB0_113
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov rsi, qword[rbp - 56]
        mov dword[rsi + 1072], ecx
        add rsi, 1076
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombUnsigned
        cmp eax, 1
        adc eax, 0
        jmp avc_h264bsd_sei_LBB0_114
avc_h264bsd_sei_LBB0_229:
        mov rdi, r12
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp h264bsdRbspTrailingBits
        align 16
avc_h264bsd_sei_numClockTS:
        dd 1
        dd 1
        dd 1
        dd 2
        dd 2
        dd 3
        dd 3
        dd 2
        dd 3
        align 16
avc_h264bsd_sei_ceilLog2NumSliceGroups:
        dd 0
        dd 1
        dd 1
        dd 2
        dd 2
        dd 3
        dd 3
        dd 3
        dd 3
; Generated native x86-64 assembly.
h264bsdDecodeSeqParamSet:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        mov rbx, rdi
        push 104
        pop rdx
        mov rdi, rsi
        xor esi, esi
        call memset
        push 8
        pop rsi
        mov rdi, rbx
        call h264bsdGetBits
        cmp eax, 66
        jne avc_h264bsd_seq_param_set_LBB0_1
        mov dword[r14], 66
        push 1
        pop r13
        mov rdi, rbx
        mov esi, r13d
        call h264bsdGetBits
        mov rdi, rbx
        mov esi, r13d
        call h264bsdGetBits
        mov rdi, rbx
        mov esi, r13d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_seq_param_set_LBB0_3
        push 5
        pop rsi
        mov rdi, rbx
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_seq_param_set_LBB0_3
        push 8
        pop rsi
        mov rdi, rbx
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_seq_param_set_LBB0_3
        mov dword[r14 + 4], eax
        lea r15, [r14 + 8]
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_seq_param_set_LBB0_8
avc_h264bsd_seq_param_set_LBB0_7:
        mov r12d, eax
        jmp avc_h264bsd_seq_param_set_LBB0_86
avc_h264bsd_seq_param_set_LBB0_1:
        push 1
        pop r12
        jmp avc_h264bsd_seq_param_set_LBB0_86
avc_h264bsd_seq_param_set_LBB0_8:
        cmp dword[r15], 31
        jbe avc_h264bsd_seq_param_set_LBB0_9
avc_h264bsd_seq_param_set_LBB0_3:
        mov r12d, r13d
avc_h264bsd_seq_param_set_LBB0_86:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_seq_param_set_LBB0_9:
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov ecx, dword[rbp - 44]
        cmp ecx, 12
        ja avc_h264bsd_seq_param_set_LBB0_3
        push 16
        pop r15
        mov eax, r15d
        shl eax, cl
        mov dword[r14 + 12], eax
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov eax, dword[rbp - 44]
        cmp eax, 2
        ja avc_h264bsd_seq_param_set_LBB0_3
        mov dword[r14 + 16], eax
        cmp eax, 1
        je avc_h264bsd_seq_param_set_LBB0_18
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_30
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov ecx, dword[rbp - 44]
        cmp ecx, 12
        ja avc_h264bsd_seq_param_set_LBB0_3
        mov eax, r15d
        shl eax, cl
        mov dword[r14 + 20], eax
avc_h264bsd_seq_param_set_LBB0_30:
        lea r15, [r14 + 48]
        mov rdi, rbx
        mov rsi, r15
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov qword[rbp - 56], r15
        cmp dword[r15], 16
        mov r12d, r13d
        ja avc_h264bsd_seq_param_set_LBB0_86
        push 1
        pop r12
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_seq_param_set_LBB0_86
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 52], ecx
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov eax, dword[rbp - 44]
        cmp eax, 127
        ja avc_h264bsd_seq_param_set_LBB0_86
        inc eax
        mov dword[r14 + 56], eax
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov eax, dword[rbp - 44]
        cmp eax, 127
        ja avc_h264bsd_seq_param_set_LBB0_86
        inc eax
        mov dword[r14 + 60], eax
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        inc eax
        cmp eax, 2
        jb avc_h264bsd_seq_param_set_LBB0_86
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_seq_param_set_LBB0_86
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_seq_param_set_LBB0_86
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 64], ecx
        jne avc_h264bsd_seq_param_set_LBB0_41
        lea rsi, [r14 + 68]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        lea rsi, [r14 + 72]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        lea rsi, [r14 + 76]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        lea rsi, [r14 + 80]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov ecx, dword[r14 + 56]
        mov eax, dword[r14 + 72]
        not eax
        lea eax, [rax + 8*rcx]
        cmp dword[r14 + 68], eax
        jg avc_h264bsd_seq_param_set_LBB0_86
        mov edx, dword[r14 + 60]
        mov eax, dword[r14 + 80]
        not eax
        lea eax, [rax + 8*rdx]
        cmp dword[r14 + 76], eax
        jg avc_h264bsd_seq_param_set_LBB0_86
        jmp avc_h264bsd_seq_param_set_LBB0_48
avc_h264bsd_seq_param_set_LBB0_18:
        push 1
        pop r12
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_seq_param_set_LBB0_86
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 24], ecx
        lea rsi, [r14 + 28]
        mov rdi, rbx
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        lea rsi, [r14 + 32]
        mov rdi, rbx
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        lea rsi, [r14 + 36]
        mov rdi, rbx
        mov qword[rbp - 56], rsi
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov rax, qword[rbp - 56]
        mov edi, dword[rax]
        cmp rdi, 255
        ja avc_h264bsd_seq_param_set_LBB0_86
        test rdi, rdi
        je avc_h264bsd_seq_param_set_LBB0_29
        shl rdi, 2
        call fplay_avc_alloc
        mov qword[r14 + 40], rax
        test rax, rax
        je avc_h264bsd_seq_param_set_LBB0_25
        push -1
        pop r15
        xor esi, esi
avc_h264bsd_seq_param_set_LBB0_27:
        mov rax, qword[rbp - 56]
        mov eax, dword[rax]
        mov rcx, r15
        inc rcx
        cmp rcx, rax
        jae avc_h264bsd_seq_param_set_LBB0_30
        mov r15, rcx
        lea rax, [rsi + 4]
        mov qword[rbp - 64], rax
        add rsi, qword[r14 + 40]
        mov rdi, rbx
        call h264bsdDecodeExpGolombSigned
        mov rsi, qword[rbp - 64]
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        jmp avc_h264bsd_seq_param_set_LBB0_27
avc_h264bsd_seq_param_set_LBB0_29:
        and qword[r14 + 40], 0
        jmp avc_h264bsd_seq_param_set_LBB0_30
avc_h264bsd_seq_param_set_LBB0_41:
        mov ecx, dword[r14 + 56]
        mov edx, dword[r14 + 60]
avc_h264bsd_seq_param_set_LBB0_48:
        mov eax, dword[r14 + 4]
        lea esi, [rax - 12]
        cmp esi, 2
        jb avc_h264bsd_seq_param_set_LBB0_63
        lea esi, [rax - 40]
        cmp esi, 2
        jb avc_h264bsd_seq_param_set_LBB0_68
        cmp eax, 10
        je avc_h264bsd_seq_param_set_LBB0_51
        cmp eax, 51
        je avc_h264bsd_seq_param_set_LBB0_71
        cmp eax, 20
        je avc_h264bsd_seq_param_set_LBB0_63
        cmp eax, 21
        je avc_h264bsd_seq_param_set_LBB0_64
        cmp eax, 22
        je avc_h264bsd_seq_param_set_LBB0_65
        cmp eax, 30
        je avc_h264bsd_seq_param_set_LBB0_65
        cmp eax, 31
        je avc_h264bsd_seq_param_set_LBB0_66
        cmp eax, 32
        je avc_h264bsd_seq_param_set_LBB0_67
        cmp eax, 42
        je avc_h264bsd_seq_param_set_LBB0_69
        cmp eax, 50
        je avc_h264bsd_seq_param_set_LBB0_70
        cmp eax, 11
        jne avc_h264bsd_seq_param_set_LBB0_73
        mov esi, 396
        mov eax, 345600
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_63:
        mov esi, 396
        mov eax, 912384
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_68:
        mov esi, 8192
        mov eax, 12582912
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_65:
        mov esi, 1620
        mov eax, 3110400
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_51:
        push 99
        pop rsi
        mov eax, 152064
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_71:
        mov esi, 36864
        mov eax, 70778880
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_64:
        mov esi, 792
        mov eax, 1824768
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_66:
        mov esi, 3600
        mov eax, 6912000
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_67:
        mov esi, 5120
        mov eax, 7864320
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_69:
        mov esi, 8704
        mov eax, 13369344
        jmp avc_h264bsd_seq_param_set_LBB0_72
avc_h264bsd_seq_param_set_LBB0_70:
        mov esi, 22080
        mov eax, 42393600
avc_h264bsd_seq_param_set_LBB0_72:
        imul edx, ecx
        cmp edx, esi
        jbe avc_h264bsd_seq_param_set_LBB0_74
avc_h264bsd_seq_param_set_LBB0_73:
        mov rax, qword[rbp - 56]
        mov eax, dword[rax]
        jmp avc_h264bsd_seq_param_set_LBB0_75
avc_h264bsd_seq_param_set_LBB0_74:
        imul ecx, edx, 384
        xor edx, edx
        div ecx
        cmp eax, 16
        push 16
        pop rdx
        cmovb edx, eax
        mov dword[rbp - 44], edx
        mov rax, qword[rbp - 56]
        mov eax, dword[rax]
        mov ecx, edx
        cmp eax, edx
        jbe avc_h264bsd_seq_param_set_LBB0_76
avc_h264bsd_seq_param_set_LBB0_75:
        mov dword[rbp - 44], eax
        mov ecx, eax
avc_h264bsd_seq_param_set_LBB0_76:
        mov dword[r14 + 96], ecx
        mov rdi, rbx
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_seq_param_set_LBB0_86
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r14 + 84], ecx
        jne avc_h264bsd_seq_param_set_LBB0_85
        mov edi, 952
        call fplay_avc_alloc
        mov qword[r14 + 88], rax
        test rax, rax
        je avc_h264bsd_seq_param_set_LBB0_25
        mov rdi, rbx
        mov rsi, rax
        call h264bsdDecodeVuiParameters
        test eax, eax
        jne avc_h264bsd_seq_param_set_LBB0_7
        mov rcx, qword[r14 + 88]
        cmp dword[rcx + 920], 0
        je avc_h264bsd_seq_param_set_LBB0_85
        mov eax, dword[rcx + 948]
        cmp dword[rcx + 944], eax
        ja avc_h264bsd_seq_param_set_LBB0_86
        mov rcx, qword[rbp - 56]
        cmp eax, dword[rcx]
        jb avc_h264bsd_seq_param_set_LBB0_86
        cmp eax, dword[r14 + 96]
        ja avc_h264bsd_seq_param_set_LBB0_86
        cmp eax, 1
        adc eax, 0
        mov dword[r14 + 96], eax
avc_h264bsd_seq_param_set_LBB0_85:
        mov rdi, rbx
        call h264bsdRbspTrailingBits
        xor r12d, r12d
        jmp avc_h264bsd_seq_param_set_LBB0_86
avc_h264bsd_seq_param_set_LBB0_25:
        mov r12d, 65535
        jmp avc_h264bsd_seq_param_set_LBB0_86
h264bsdCompareSeqParamSets:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi]
        push 1
        pop rax
        cmp ecx, dword[rsi]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 4]
        cmp ecx, dword[rsi + 4]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 12]
        cmp ecx, dword[rsi + 12]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov edx, dword[rdi + 16]
        cmp edx, dword[rsi + 16]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 48]
        cmp ecx, dword[rsi + 48]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 52]
        cmp ecx, dword[rsi + 52]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 56]
        cmp ecx, dword[rsi + 56]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 60]
        cmp ecx, dword[rsi + 60]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 64]
        cmp ecx, dword[rsi + 64]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov r8d, dword[rdi + 84]
        cmp r8d, dword[rsi + 84]
        jne avc_h264bsd_seq_param_set_LBB1_26
        cmp edx, 1
        je avc_h264bsd_seq_param_set_LBB1_19
        test edx, edx
        jne avc_h264bsd_seq_param_set_LBB1_13
        mov edx, dword[rdi + 20]
        cmp edx, dword[rsi + 20]
        jne avc_h264bsd_seq_param_set_LBB1_26
avc_h264bsd_seq_param_set_LBB1_13:
        test ecx, ecx
        je avc_h264bsd_seq_param_set_LBB1_18
        mov ecx, dword[rdi + 68]
        cmp ecx, dword[rsi + 68]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 72]
        cmp ecx, dword[rsi + 72]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 76]
        cmp ecx, dword[rsi + 76]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov ecx, dword[rdi + 80]
        cmp ecx, dword[rsi + 80]
        jne avc_h264bsd_seq_param_set_LBB1_26
avc_h264bsd_seq_param_set_LBB1_18:
        xor eax, eax
        jmp avc_h264bsd_seq_param_set_LBB1_26
avc_h264bsd_seq_param_set_LBB1_19:
        mov edx, dword[rdi + 24]
        cmp edx, dword[rsi + 24]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov edx, dword[rdi + 28]
        cmp edx, dword[rsi + 28]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov edx, dword[rdi + 32]
        cmp edx, dword[rsi + 32]
        jne avc_h264bsd_seq_param_set_LBB1_26
        mov edx, dword[rdi + 36]
        cmp edx, dword[rsi + 36]
        jne avc_h264bsd_seq_param_set_LBB1_26
        xor r8d, r8d
avc_h264bsd_seq_param_set_LBB1_24:
        cmp rdx, r8
        je avc_h264bsd_seq_param_set_LBB1_13
        mov r9, qword[rdi + 40]
        mov r9d, dword[r9 + 4*r8]
        mov r10, qword[rsi + 40]
        cmp r9d, dword[r10 + 4*r8]
        lea r8, [r8 + 1]
        je avc_h264bsd_seq_param_set_LBB1_24
avc_h264bsd_seq_param_set_LBB1_26:
        pop rbp
        ret
; Generated native x86-64 assembly.
h264bsdDecodeSliceData:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 504
        mov r14, rcx
        mov rbx, rsi
        mov r15, qword[rsi + 4616]
        mov r13d, dword[rcx]
        lea rax, [rbp - 48]
        and dword[rax], 0
        mov qword[rbp - 104], rdx
        inc dword[rsi + 2360]
        mov qword[rbp - 64], rdi
        and dword[rsi + 2368], 0
        mov rax, qword[rsi + 16]
        mov ecx, dword[rcx + 48]
        add ecx, dword[rax + 76]
        lea rax, [rbp - 72]
        mov dword[rax], ecx
        lea rax, [r15 + 12]
        mov qword[rbp - 80], rax
        lea rax, [rsi + 2400]
        mov qword[rbp - 96], rax
        mov dword[rbp - 52], 0
        xor edx, edx
        mov qword[rbp - 88], r15
avc_h264bsd_slice_data_LBB0_1:
        cmp dword[r14 + 36], 0
        mov rax, qword[rbx + 2384]
        mov r12d, r13d
        jne avc_h264bsd_slice_data_LBB0_4
        mov rcx, r12
        shl rcx, 8
        cmp dword[rax + rcx + 216], 0
        jne avc_h264bsd_slice_data_LBB0_3
avc_h264bsd_slice_data_LBB0_4:
        mov dword[rbp - 68], edx
        shl r12, 8
        mov ecx, dword[rbx + 2360]
        mov rdx, qword[rbx + 16]
        mov edx, dword[rdx + 80]
        mov esi, dword[r14 + 60]
        mov dword[rax + r12 + 4], ecx
        mov rcx, qword[r14 + 52]
        mov qword[rax + r12 + 8], rcx
        mov dword[rax + r12 + 16], esi
        mov dword[rax + r12 + 24], edx
        mov eax, dword[r14 + 4]
        cmp eax, 2
        je avc_h264bsd_slice_data_LBB0_11
        cmp eax, 7
        sete al
        cmp dword[rbp - 52], 0
        setne cl
        or cl, al
        jne avc_h264bsd_slice_data_LBB0_11
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 48]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_data_LBB0_22
        mov eax, dword[rbp - 48]
        mov ecx, dword[rbx + 2344]
        sub ecx, r13d
        cmp eax, ecx
        ja avc_h264bsd_slice_data_LBB0_3
        test eax, eax
        je avc_h264bsd_slice_data_LBB0_9
        mov edx, 164
        mov rdi, qword[rbp - 80]
        xor esi, esi
        call memset
        and dword[r15], 0
        push 1
        pop rax
        mov dword[rbp - 52], eax
        jmp avc_h264bsd_slice_data_LBB0_11
avc_h264bsd_slice_data_LBB0_9:
        mov dword[rbp - 52], 0
avc_h264bsd_slice_data_LBB0_11:
        mov eax, dword[rbp - 48]
        test eax, eax
        je avc_h264bsd_slice_data_LBB0_13
        dec eax
        mov dword[rbp - 48], eax
        jmp avc_h264bsd_slice_data_LBB0_14
avc_h264bsd_slice_data_LBB0_13:
        mov rdx, qword[rbx + 2384]
        add rdx, r12
        mov ecx, dword[r14 + 4]
        mov r8d, dword[r14 + 44]
        mov rdi, qword[rbp - 64]
        mov rsi, r15
        call h264bsdDecodeMacroblockLayer
        mov dword[rbp - 52], 0
        test eax, eax
        jne avc_h264bsd_slice_data_LBB0_22
avc_h264bsd_slice_data_LBB0_14:
        mov rdi, qword[rbx + 2384]
        add rdi, r12
        mov rax, qword[rbx + 16]
        mov eax, dword[rax + 88]
        mov rsi, r15
        mov rdx, qword[rbp - 104]
        mov rcx, qword[rbp - 96]
        lea r8, [rbp - 72]
        mov r9d, r13d
        lea r10, [rbp - 544]
        push r10
        push rax
        call h264bsdDecodeMacroblock
        pop rcx
        pop rdx
        test eax, eax
        jne avc_h264bsd_slice_data_LBB0_22
        mov rax, qword[rbx + 2384]
        xor r15d, r15d
        cmp dword[rax + r12 + 216], 1
        sete byte[rbp - 41]
        mov rdi, qword[rbp - 64]
        call h264bsdMoreRbspData
        or eax, dword[rbp - 48]
        mov rax, r14
        sete r14b
        mov r12, rax
        mov eax, dword[rax + 4]
        cmp eax, 7
        je avc_h264bsd_slice_data_LBB0_17
        cmp eax, 2
        jne avc_h264bsd_slice_data_LBB0_18
avc_h264bsd_slice_data_LBB0_17:
        mov dword[rbx + 2368], r13d
avc_h264bsd_slice_data_LBB0_18:
        mov rdi, qword[rbx + 2336]
        mov esi, dword[rbx + 2344]
        mov edx, r13d
        call h264bsdNextMbAddress
        mov r13d, eax
        test eax, eax
        setne al
        or al, r14b
        cmp al, 1
        jne avc_h264bsd_slice_data_LBB0_3
        mov al, byte[rbp - 41]
        mov r15b, al
        mov edx, dword[rbp - 68]
        add edx, r15d
        test r14b, r14b
        mov r14, r12
        mov r15, qword[rbp - 88]
        je avc_h264bsd_slice_data_LBB0_1
        add edx, dword[rbx + 2364]
        cmp edx, dword[rbx + 2344]
        push 1
        pop rax
        ja avc_h264bsd_slice_data_LBB0_22
        mov dword[rbx + 2364], edx
        xor eax, eax
        jmp avc_h264bsd_slice_data_LBB0_22
avc_h264bsd_slice_data_LBB0_3:
        push 1
        pop rax
avc_h264bsd_slice_data_LBB0_22:
        add rsp, 504
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdMarkSliceCorrupted:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, esi
        mov rbx, rdi
        mov r14d, dword[rdi + 2360]
        mov ecx, dword[rdi + 2368]
        test rcx, rcx
        je avc_h264bsd_slice_data_LBB1_7
        lea edx, [rcx - 1]
        cmp eax, edx
        cmovb edx, eax
        xor esi, esi
        push 10
        pop rdi
avc_h264bsd_slice_data_LBB1_2:
        lea r8d, [rcx - 1]
        cmp eax, r8d
        jae avc_h264bsd_slice_data_LBB1_3
        dec rcx
        mov r8, qword[rbx + 2384]
        mov r9d, ecx
        shl r9, 8
        cmp dword[r8 + r9 + 4], r14d
        jne avc_h264bsd_slice_data_LBB1_2
        inc esi
        mov r8, qword[rbx + 24]
        mov r8d, dword[r8 + 56]
        cmp r8d, 11
        cmovb r8d, edi
        cmp esi, r8d
        jb avc_h264bsd_slice_data_LBB1_2
        mov eax, ecx
        jmp avc_h264bsd_slice_data_LBB1_7
avc_h264bsd_slice_data_LBB1_3:
        mov eax, edx
avc_h264bsd_slice_data_LBB1_7:
        mov rcx, qword[rbx + 2384]
        mov edx, eax
        shl rdx, 8
        cmp dword[rcx + rdx + 4], r14d
        jne avc_h264bsd_slice_data_LBB1_10
        add rcx, rdx
        mov edx, dword[rcx + 216]
        test edx, edx
        je avc_h264bsd_slice_data_LBB1_10
        dec edx
        mov dword[rcx + 216], edx
        mov rdi, qword[rbx + 2336]
        mov esi, dword[rbx + 2344]
        mov edx, eax
        call h264bsdNextMbAddress
        test eax, eax
        jne avc_h264bsd_slice_data_LBB1_7
avc_h264bsd_slice_data_LBB1_10:
        pop rbx
        pop r14
        pop rbp
        ret
; Generated native x86-64 assembly.
h264bsdDecodeSliceGroupMap:
        mov eax, r8d
        imul eax, ecx
        mov r10d, dword[rsi + 12]
        cmp r10, 1
        jne avc_h264bsd_slice_group_map_LBB0_1
        mov edx, eax
        shl rdx, 2
        xor esi, esi
        jmp memset
avc_h264bsd_slice_group_map_LBB0_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 20
        mov ebx, dword[rsi + 16]
        lea r9d, [rbx - 3]
        xor r11d, r11d
        cmp r9d, 2
        ja avc_h264bsd_slice_group_map_LBB0_4
        imul edx, dword[rsi + 52]
        cmp edx, eax
        cmovae edx, eax
        mov r11d, ebx
        and r11d, 6
        mov r9d, dword[rsi + 48]
        cmp r11d, 4
        jne avc_h264bsd_slice_group_map_LBB0_34
        mov r11d, eax
        sub r11d, edx
        test r9d, r9d
        cmove r11d, edx
avc_h264bsd_slice_group_map_LBB0_4:
        test ebx, ebx
        je avc_h264bsd_slice_group_map_LBB0_12
        cmp ebx, 1
        je avc_h264bsd_slice_group_map_LBB0_20
        cmp ebx, 2
        je avc_h264bsd_slice_group_map_LBB0_23
        cmp ebx, 4
        je avc_h264bsd_slice_group_map_LBB0_55
        cmp ebx, 5
        jne avc_h264bsd_slice_group_map_LBB0_9
        mov eax, dword[rsi + 48]
        push 1
        pop rdx
        sub edx, eax
        mov esi, r8d
        xor r9d, r9d
        xor r10d, r10d
avc_h264bsd_slice_group_map_LBB0_59:
        cmp r9d, ecx
        je avc_h264bsd_slice_group_map_LBB0_65
        mov rbx, rsi
        mov r14d, r9d
        mov r15d, r10d
avc_h264bsd_slice_group_map_LBB0_61:
        sub rbx, 1
        jb avc_h264bsd_slice_group_map_LBB0_63
        cmp r15d, r11d
        lea r15d, [r15 + 1]
        mov r12d, edx
        cmovb r12d, eax
        mov r13d, r14d
        mov dword[rdi + 4*r13], r12d
        add r14d, ecx
        jmp avc_h264bsd_slice_group_map_LBB0_61
avc_h264bsd_slice_group_map_LBB0_63:
        add r10d, r8d
        inc r9d
        jmp avc_h264bsd_slice_group_map_LBB0_59
avc_h264bsd_slice_group_map_LBB0_34:
        mov eax, eax
        xor esi, esi
avc_h264bsd_slice_group_map_LBB0_35:
        cmp rax, rsi
        je avc_h264bsd_slice_group_map_LBB0_37
        mov dword[rdi + 4*rsi], 1
        inc rsi
        jmp avc_h264bsd_slice_group_map_LBB0_35
avc_h264bsd_slice_group_map_LBB0_37:
        mov eax, ecx
        sub eax, r9d
        shr eax, 1
        mov esi, r8d
        sub esi, r9d
        shr esi, 1
        lea r13d, [r9 - 1]
        dec r8d
        lea r11d, [r9 + r9 - 1]
        mov dword[rbp - 56], r11d
        push 1
        pop r11
        sub r11d, r9d
        sub r11d, r9d
        mov dword[rbp - 52], r11d
        lea r10d, [rcx - 1]
        mov dword[rbp - 60], r10d
        xor r15d, r15d
        mov r12d, eax
        mov dword[rbp - 48], esi
        mov r11d, eax
        mov dword[rbp - 44], esi
avc_h264bsd_slice_group_map_LBB0_38:
        cmp r15d, edx
        jae avc_h264bsd_slice_group_map_LBB0_65
        mov r14d, esi
        imul r14d, ecx
        add r14d, eax
        xor ebx, ebx
        cmp dword[rdi + 4*r14], 1
        sete r10b
        jne avc_h264bsd_slice_group_map_LBB0_41
        and dword[rdi + 4*r14], 0
avc_h264bsd_slice_group_map_LBB0_41:
        mov bl, r10b
        cmp r13d, -1
        jne avc_h264bsd_slice_group_map_LBB0_44
        cmp eax, r12d
        jne avc_h264bsd_slice_group_map_LBB0_44
        cmp eax, 2
        push 1
        pop r9
        cmovl eax, r9d
        dec eax
        xor r13d, r13d
        mov r9d, dword[rbp - 56]
        mov r12d, eax
        jmp avc_h264bsd_slice_group_map_LBB0_54
avc_h264bsd_slice_group_map_LBB0_44:
        cmp r13d, 1
        jne avc_h264bsd_slice_group_map_LBB0_47
        cmp eax, r11d
        jne avc_h264bsd_slice_group_map_LBB0_47
        inc eax
        mov r9d, dword[rbp - 60]
        cmp eax, r9d
        cmovge eax, r9d
        xor r13d, r13d
        mov r9d, dword[rbp - 52]
        mov r11d, eax
        jmp avc_h264bsd_slice_group_map_LBB0_54
avc_h264bsd_slice_group_map_LBB0_47:
        cmp r9d, -1
        jne avc_h264bsd_slice_group_map_LBB0_50
        cmp esi, dword[rbp - 48]
        jne avc_h264bsd_slice_group_map_LBB0_50
        cmp esi, 2
        push 1
        pop r9
        cmovl esi, r9d
        dec esi
        xor r9d, r9d
        mov r13d, dword[rbp - 52]
        mov dword[rbp - 48], esi
        jmp avc_h264bsd_slice_group_map_LBB0_54
avc_h264bsd_slice_group_map_LBB0_50:
        cmp r9d, 1
        jne avc_h264bsd_slice_group_map_LBB0_53
        cmp esi, dword[rbp - 44]
        jne avc_h264bsd_slice_group_map_LBB0_53
        inc esi
        cmp esi, r8d
        cmovge esi, r8d
        xor r9d, r9d
        mov r13d, dword[rbp - 56]
        mov dword[rbp - 44], esi
        jmp avc_h264bsd_slice_group_map_LBB0_54
avc_h264bsd_slice_group_map_LBB0_53:
        add eax, r13d
        add esi, r9d
avc_h264bsd_slice_group_map_LBB0_54:
        add r15d, ebx
        jmp avc_h264bsd_slice_group_map_LBB0_38
avc_h264bsd_slice_group_map_LBB0_20:
        mov r8d, eax
        xor esi, esi
avc_h264bsd_slice_group_map_LBB0_21:
        cmp r8, rsi
        je avc_h264bsd_slice_group_map_LBB0_65
        mov eax, esi
        xor edx, edx
        div ecx
        imul eax, r10d
        shr eax, 1
        add eax, edx
        xor edx, edx
        div r10d
        mov dword[rdi + 4*rsi], edx
        inc rsi
        jmp avc_h264bsd_slice_group_map_LBB0_21
avc_h264bsd_slice_group_map_LBB0_55:
        mov ecx, dword[rsi + 48]
        push 1
        pop rdx
        sub edx, ecx
        mov esi, r11d
        mov eax, eax
        xor r8d, r8d
avc_h264bsd_slice_group_map_LBB0_56:
        cmp rax, r8
        je avc_h264bsd_slice_group_map_LBB0_65
        cmp r8, rsi
        mov r9d, edx
        cmovb r9d, ecx
        mov dword[rdi + 4*r8], r9d
        inc r8
        jmp avc_h264bsd_slice_group_map_LBB0_56
avc_h264bsd_slice_group_map_LBB0_23:
        mov r11, qword[rsi + 32]
        mov rbx, qword[rsi + 40]
        dec r10d
        mov eax, eax
        xor edx, edx
avc_h264bsd_slice_group_map_LBB0_24:
        cmp rax, rdx
        je avc_h264bsd_slice_group_map_LBB0_26
        mov dword[rdi + 4*rdx], r10d
        inc rdx
        jmp avc_h264bsd_slice_group_map_LBB0_24
avc_h264bsd_slice_group_map_LBB0_26:
        mov r10d, r10d
avc_h264bsd_slice_group_map_LBB0_27:
        sub r10, 1
        jb avc_h264bsd_slice_group_map_LBB0_65
        mov r14d, r10d
        shl r14, 2
        mov esi, dword[r11 + r14]
        mov eax, esi
        xor edx, edx
        div ecx
        mov r8d, eax
        mov r9d, edx
        mov eax, dword[rbx + r14]
        xor edx, edx
        div ecx
avc_h264bsd_slice_group_map_LBB0_29:
        cmp r8d, eax
        ja avc_h264bsd_slice_group_map_LBB0_27
        mov r14d, esi
        mov r15d, r9d
avc_h264bsd_slice_group_map_LBB0_31:
        cmp r15d, edx
        ja avc_h264bsd_slice_group_map_LBB0_33
        mov r12d, r14d
        mov dword[rdi + 4*r12], r10d
        inc r15d
        inc r14d
        jmp avc_h264bsd_slice_group_map_LBB0_31
avc_h264bsd_slice_group_map_LBB0_33:
        inc r8d
        add esi, ecx
        jmp avc_h264bsd_slice_group_map_LBB0_29
avc_h264bsd_slice_group_map_LBB0_9:
        mov eax, eax
        xor ecx, ecx
avc_h264bsd_slice_group_map_LBB0_10:
        cmp rax, rcx
        je avc_h264bsd_slice_group_map_LBB0_65
        mov rdx, qword[rsi + 64]
        mov edx, dword[rdx + 4*rcx]
        mov dword[rdi + 4*rcx], edx
        inc rcx
        jmp avc_h264bsd_slice_group_map_LBB0_10
avc_h264bsd_slice_group_map_LBB0_12:
        mov rcx, qword[rsi + 24]
        xor edx, edx
        xor esi, esi
avc_h264bsd_slice_group_map_LBB0_13:
        cmp rdx, r10
        jae avc_h264bsd_slice_group_map_LBB0_64
        mov r8d, eax
        sub r8d, esi
        ja avc_h264bsd_slice_group_map_LBB0_15
avc_h264bsd_slice_group_map_LBB0_64:
        mov edx, 0
        cmp eax, esi
        ja avc_h264bsd_slice_group_map_LBB0_13
        jmp avc_h264bsd_slice_group_map_LBB0_65
avc_h264bsd_slice_group_map_LBB0_15:
        mov r9d, esi
        lea r9, [rdi + 4*r9]
        xor r11d, r11d
avc_h264bsd_slice_group_map_LBB0_16:
        mov ebx, dword[rcx + 4*rdx]
        cmp r11, rbx
        jae avc_h264bsd_slice_group_map_LBB0_19
        cmp r8, r11
        je avc_h264bsd_slice_group_map_LBB0_19
        mov dword[r9 + 4*r11], edx
        inc r11
        jmp avc_h264bsd_slice_group_map_LBB0_16
avc_h264bsd_slice_group_map_LBB0_19:
        inc rdx
        add ebx, esi
        mov esi, ebx
        jmp avc_h264bsd_slice_group_map_LBB0_13
avc_h264bsd_slice_group_map_LBB0_65:
        add rsp, 20
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
h264bsdDecodeSliceHeader:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 80], r8
        mov r12, rcx
        mov r13, rdx
        mov r15, rsi
        mov rbx, rdi
        mov edx, 988
        mov rdi, rsi
        xor esi, esi
        call memset
        mov r14d, dword[r13 + 60]
        imul r14d, dword[r13 + 56]
        lea rsi, [rbp - 52]
        mov rdi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_slice_header_LBB0_3
avc_h264bsd_slice_header_LBB0_1:
        mov edx, eax
avc_h264bsd_slice_header_LBB0_2:
        mov eax, edx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_slice_header_LBB0_3:
        mov qword[rbp - 96], r13
        mov qword[rbp - 48], rbx
        mov eax, dword[rbp - 52]
        mov dword[r15], eax
        push 1
        pop rdx
        cmp eax, r14d
        jae avc_h264bsd_slice_header_LBB0_2
        lea rsi, [rbp - 52]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 52]
        mov dword[r15 + 4], eax
        test eax, eax
        push 1
        pop r13
        mov rbx, qword[rbp - 96]
        je avc_h264bsd_slice_header_LBB0_9
        cmp eax, 2
        je avc_h264bsd_slice_header_LBB0_11
        cmp eax, 7
        je avc_h264bsd_slice_header_LBB0_11
        cmp eax, 5
        jne avc_h264bsd_slice_header_LBB0_18
avc_h264bsd_slice_header_LBB0_9:
        mov rax, qword[rbp - 80]
        cmp dword[rax], 5
        je avc_h264bsd_slice_header_LBB0_18
        cmp dword[rbx + 48], 0
        je avc_h264bsd_slice_header_LBB0_18
avc_h264bsd_slice_header_LBB0_11:
        lea rsi, [rbp - 52]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 52]
        mov dword[r15 + 8], eax
        cmp eax, dword[r12]
        jne avc_h264bsd_slice_header_LBB0_17
        mov r13, r12
        mov eax, dword[rbx + 12]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB0_14:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB0_14
        mov rdi, qword[rbp - 48]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB0_17
        mov rcx, qword[rbp - 80]
        mov ecx, dword[rcx]
        cmp ecx, 5
        sete dl
        test eax, eax
        setne sil
        test sil, dl
        je avc_h264bsd_slice_header_LBB0_19
avc_h264bsd_slice_header_LBB0_17:
        push 1
        pop rdx
        jmp avc_h264bsd_slice_header_LBB0_2
avc_h264bsd_slice_header_LBB0_18:
        mov edx, r13d
        jmp avc_h264bsd_slice_header_LBB0_2
avc_h264bsd_slice_header_LBB0_19:
        mov dword[r15 + 12], eax
        cmp ecx, 5
        jne avc_h264bsd_slice_header_LBB0_22
        lea rsi, [rbp - 52]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 52]
        mov dword[r15 + 16], eax
        cmp eax, 65535
        mov r13, r12
        ja avc_h264bsd_slice_header_LBB0_17
avc_h264bsd_slice_header_LBB0_22:
        mov eax, dword[rbx + 16]
        test eax, eax
        je avc_h264bsd_slice_header_LBB0_35
avc_h264bsd_slice_header_LBB0_23:
        cmp eax, 1
        jne avc_h264bsd_slice_header_LBB0_25
        cmp dword[rbx + 24], 0
        je avc_h264bsd_slice_header_LBB0_45
avc_h264bsd_slice_header_LBB0_25:
        cmp dword[r13 + 92], 0
        je avc_h264bsd_slice_header_LBB0_28
        lea rsi, [rbp - 52]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 52]
        mov dword[r15 + 36], eax
        cmp eax, 127
        ja avc_h264bsd_slice_header_LBB0_17
avc_h264bsd_slice_header_LBB0_28:
        mov eax, dword[r15 + 4]
        cmp eax, 5
        je avc_h264bsd_slice_header_LBB0_30
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_54
avc_h264bsd_slice_header_LBB0_30:
        push 1
        pop rsi
        mov rdi, qword[rbp - 48]
        mov ebx, esi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB0_51
        mov dword[r15 + 40], eax
        test eax, eax
        je avc_h264bsd_slice_header_LBB0_52
        lea rsi, [rbp - 52]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 52]
        cmp eax, 15
        mov edx, ebx
        ja avc_h264bsd_slice_header_LBB0_2
        inc eax
        jmp avc_h264bsd_slice_header_LBB0_53
avc_h264bsd_slice_header_LBB0_35:
        mov eax, dword[rbx + 20]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB0_36:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB0_36
        mov rdi, qword[rbp - 48]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB0_17
        mov dword[r15 + 20], eax
        cmp dword[r13 + 8], 0
        je avc_h264bsd_slice_header_LBB0_41
        lea rsi, [rbp - 60]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 60]
        mov dword[r15 + 24], eax
        mov r13, r12
avc_h264bsd_slice_header_LBB0_41:
        mov rax, qword[rbp - 80]
        cmp dword[rax], 5
        jne avc_h264bsd_slice_header_LBB0_44
        mov eax, dword[r15 + 20]
        mov ecx, dword[rbx + 20]
        shr ecx, 1
        cmp eax, ecx
        ja avc_h264bsd_slice_header_LBB0_17
        mov ecx, dword[r15 + 24]
        mov edx, ecx
        sar edx, 31
        and edx, ecx
        add eax, edx
        jne avc_h264bsd_slice_header_LBB0_17
avc_h264bsd_slice_header_LBB0_44:
        mov eax, dword[rbx + 16]
        jmp avc_h264bsd_slice_header_LBB0_23
avc_h264bsd_slice_header_LBB0_45:
        lea rsi, [rbp - 60]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 60]
        mov qword[rbp - 104], r15
        mov dword[r15 + 28], eax
        cmp dword[r12 + 8], 0
        je avc_h264bsd_slice_header_LBB0_49
        lea rsi, [rbp - 60]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 60]
        mov rcx, qword[rbp - 104]
        mov dword[rcx + 32], eax
avc_h264bsd_slice_header_LBB0_49:
        mov rax, qword[rbp - 80]
        cmp dword[rax], 5
        mov r13, r12
        mov r15, qword[rbp - 104]
        mov rbx, qword[rbp - 96]
        jne avc_h264bsd_slice_header_LBB0_25
        mov eax, dword[r15 + 28]
        mov ecx, dword[rbx + 32]
        add ecx, eax
        add ecx, dword[r15 + 32]
        cmp eax, ecx
        cmovl ecx, eax
        test ecx, ecx
        jne avc_h264bsd_slice_header_LBB0_17
        jmp avc_h264bsd_slice_header_LBB0_25
avc_h264bsd_slice_header_LBB0_51:
        mov edx, ebx
        jmp avc_h264bsd_slice_header_LBB0_2
avc_h264bsd_slice_header_LBB0_52:
        mov eax, dword[r12 + 72]
        cmp eax, 16
        mov edx, ebx
        ja avc_h264bsd_slice_header_LBB0_2
avc_h264bsd_slice_header_LBB0_53:
        mov dword[r15 + 44], eax
        mov eax, dword[r15 + 4]
        mov rbx, qword[rbp - 96]
avc_h264bsd_slice_header_LBB0_54:
        mov qword[rbp - 120], r14
        cmp eax, 5
        je avc_h264bsd_slice_header_LBB0_56
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_73
avc_h264bsd_slice_header_LBB0_56:
        mov r13d, dword[r15 + 44]
        mov eax, dword[rbx + 12]
        mov dword[rbp - 84], eax
        push 1
        pop rsi
        mov rdi, qword[rbp - 48]
        mov dword[rbp - 56], esi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB0_118
        mov dword[r15 + 68], eax
        test eax, eax
        je avc_h264bsd_slice_header_LBB0_72
        mov qword[rbp - 104], r15
        add r15, 72
        xor eax, eax
        mov rdi, qword[rbp - 48]
avc_h264bsd_slice_header_LBB0_59:
        cmp eax, r13d
        ja avc_h264bsd_slice_header_LBB0_118
        mov r14, rax
        lea rsi, [rbp - 68]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_117
        mov eax, dword[rbp - 68]
        cmp eax, 3
        ja avc_h264bsd_slice_header_LBB0_118
        mov ecx, r14d
        imul rcx, rcx, 12
        mov rbx, rcx
        mov dword[r15 + rcx], eax
        cmp eax, 1
        mov rdi, qword[rbp - 48]
        ja avc_h264bsd_slice_header_LBB0_66
        lea rsi, [rbp - 64]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_117
        mov eax, dword[rbp - 64]
        cmp eax, dword[rbp - 84]
        jae avc_h264bsd_slice_header_LBB0_118
        inc eax
        push 4
        jmp avc_h264bsd_slice_header_LBB0_69
avc_h264bsd_slice_header_LBB0_66:
        cmp eax, 2
        jne avc_h264bsd_slice_header_LBB0_71
        lea rsi, [rbp - 64]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_117
        mov eax, dword[rbp - 64]
        push 8
avc_h264bsd_slice_header_LBB0_69:
        pop rcx
        mov rdi, qword[rbp - 48]
        add rbx, r15
        mov dword[rbx + rcx], eax
        lea eax, [r14 + 1]
        cmp dword[rbp - 68], 3
        jne avc_h264bsd_slice_header_LBB0_59
avc_h264bsd_slice_header_LBB0_71:
        test r14d, r14d
        mov r15, qword[rbp - 104]
        je avc_h264bsd_slice_header_LBB0_118
avc_h264bsd_slice_header_LBB0_72:
        mov rbx, qword[rbp - 96]
avc_h264bsd_slice_header_LBB0_73:
        mov r14, r15
        mov rax, qword[rbp - 80]
        cmp dword[rax + 4], 0
        je avc_h264bsd_slice_header_LBB0_104
        mov r15d, dword[rax]
        mov r13d, dword[rbx + 48]
        push 1
        pop rsi
        mov rdi, qword[rbp - 48]
        mov dword[rbp - 56], esi
        call h264bsdGetBits
        cmp r15d, 5
        jne avc_h264bsd_slice_header_LBB0_78
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB0_118
        mov dword[r14 + 276], eax
        push 1
        pop rsi
        mov rdi, qword[rbp - 48]
        mov dword[rbp - 56], esi
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB0_118
        mov dword[r14 + 280], eax
        test r13d, r13d
        setne cl
        test eax, eax
        sete al
        or al, cl
        jne avc_h264bsd_slice_header_LBB0_104
        jmp avc_h264bsd_slice_header_LBB0_118
avc_h264bsd_slice_header_LBB0_78:
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB0_118
        mov dword[r14 + 284], eax
        test eax, eax
        je avc_h264bsd_slice_header_LBB0_104
        lea eax, [2*r13 + 2]
        imul rax, rax, 20
        add rax, 40
        mov qword[rbp - 104], rax
        xor ebx, ebx
        mov dword[rbp - 108], 0
        xor ecx, ecx
        xor edx, edx
        xor esi, esi
avc_h264bsd_slice_header_LBB0_81:
        mov dword[rbp - 84], esi
        mov dword[rbp - 96], edx
        mov dword[rbp - 80], ecx
        lea rax, [rbx + 20]
        cmp qword[rbp - 104], rax
        je avc_h264bsd_slice_header_LBB0_118
        mov r15, rax
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 68]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_117
        mov eax, dword[rbp - 68]
        cmp eax, 6
        ja avc_h264bsd_slice_header_LBB0_118
        mov dword[r14 + rbx + 288], eax
        mov ecx, eax
        and ecx, 5
        cmp ecx, 1
        jne avc_h264bsd_slice_header_LBB0_87
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 64]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_117
        mov eax, dword[rbp - 64]
        inc eax
        mov dword[r14 + rbx + 292], eax
        mov eax, dword[rbp - 68]
avc_h264bsd_slice_header_LBB0_87:
        cmp eax, 2
        jne avc_h264bsd_slice_header_LBB0_90
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 64]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_117
        mov eax, dword[rbp - 64]
        mov dword[r14 + rbx + 296], eax
        mov eax, dword[rbp - 68]
avc_h264bsd_slice_header_LBB0_90:
        cmp eax, 6
        je avc_h264bsd_slice_header_LBB0_92
        cmp eax, 3
        jne avc_h264bsd_slice_header_LBB0_94
avc_h264bsd_slice_header_LBB0_92:
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 64]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_117
        mov eax, dword[rbp - 64]
        mov dword[r14 + rbx + 300], eax
        mov eax, dword[rbp - 68]
avc_h264bsd_slice_header_LBB0_94:
        cmp eax, 4
        jne avc_h264bsd_slice_header_LBB0_98
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 64]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_117
        mov eax, dword[rbp - 64]
        cmp eax, r13d
        ja avc_h264bsd_slice_header_LBB0_118
        sub eax, 1
        mov ecx, 65535
        cmovb eax, ecx
        mov dword[r14 + rbx + 304], eax
        inc dword[rbp - 108]
        mov eax, dword[rbp - 68]
avc_h264bsd_slice_header_LBB0_98:
        xor ecx, ecx
        cmp eax, 5
        sete cl
        add ecx, dword[rbp - 80]
        lea edx, [rax - 1]
        cmp edx, 3
        mov esi, dword[rbp - 84]
        adc esi, 0
        xor edx, edx
        cmp eax, 6
        sete dl
        add edx, dword[rbp - 96]
        mov rbx, r15
        cmp eax, 1
        jae avc_h264bsd_slice_header_LBB0_81
        cmp dword[rbp - 108], 1
        ja avc_h264bsd_slice_header_LBB0_118
        cmp dword[rbp - 80], 1
        ja avc_h264bsd_slice_header_LBB0_118
        cmp dword[rbp - 96], 1
        ja avc_h264bsd_slice_header_LBB0_118
        cmp dword[rbp - 84], 0
        je avc_h264bsd_slice_header_LBB0_104
        cmp dword[rbp - 80], 0
        jne avc_h264bsd_slice_header_LBB0_118
avc_h264bsd_slice_header_LBB0_104:
        lea rsi, [rbp - 60]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 60]
        mov dword[r14 + 48], eax
        add eax, dword[r12 + 76]
        mov dword[rbp - 60], eax
        cmp eax, 51
        ja avc_h264bsd_slice_header_LBB0_17
        cmp dword[r12 + 84], 0
        je avc_h264bsd_slice_header_LBB0_110
        lea rsi, [rbp - 52]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 52]
        mov dword[r14 + 52], eax
        cmp eax, 2
        ja avc_h264bsd_slice_header_LBB0_17
        cmp eax, 1
        jne avc_h264bsd_slice_header_LBB0_119
avc_h264bsd_slice_header_LBB0_110:
        cmp dword[r12 + 12], 2
        jb avc_h264bsd_slice_header_LBB0_116
        mov eax, dword[r12 + 16]
        add eax, -3
        cmp eax, 2
        ja avc_h264bsd_slice_header_LBB0_116
        mov rax, qword[rbp - 120]
        xor edx, edx
        div dword[r12 + 52]
        cmp edx, 1
        sbb eax, 0
        add eax, 2
        push -1
        pop rdx
avc_h264bsd_slice_header_LBB0_113:
        lea ecx, [rdx + 2]
        mov esi, eax
        shr esi, cl
        inc edx
        test esi, esi
        jne avc_h264bsd_slice_header_LBB0_113
        push -1
        pop rdi
        mov ecx, edx
        shl edi, cl
        not edi
        lea esi, [rdx + 1]
        test eax, edi
        cmove esi, edx
        mov rdi, qword[rbp - 48]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB0_17
        mov ecx, eax
        mov dword[r14 + 64], eax
        mov esi, dword[r12 + 52]
        mov rax, qword[rbp - 120]
        add eax, esi
        dec eax
        xor edx, edx
        div esi
        push 1
        pop rdx
        cmp ecx, eax
        ja avc_h264bsd_slice_header_LBB0_2
avc_h264bsd_slice_header_LBB0_116:
        xor edx, edx
        jmp avc_h264bsd_slice_header_LBB0_2
avc_h264bsd_slice_header_LBB0_117:
        mov dword[rbp - 56], eax
avc_h264bsd_slice_header_LBB0_118:
        mov edx, dword[rbp - 56]
        jmp avc_h264bsd_slice_header_LBB0_2
avc_h264bsd_slice_header_LBB0_119:
        lea rsi, [rbp - 60]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 60]
        lea ecx, [rax - 7]
        cmp ecx, -13
        jb avc_h264bsd_slice_header_LBB0_17
        add eax, eax
        mov dword[r14 + 56], eax
        lea rsi, [rbp - 60]
        mov rdi, qword[rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB0_1
        mov eax, dword[rbp - 60]
        lea ecx, [rax - 7]
        cmp ecx, -13
        jb avc_h264bsd_slice_header_LBB0_17
        add eax, eax
        mov dword[r14 + 60], eax
        jmp avc_h264bsd_slice_header_LBB0_110
h264bsdCheckPpsId:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov rbx, rsi
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        lea rdi, [rbp - 48]
        movaps dqword[rdi + 16], xmm1
        movaps dqword[rdi], xmm0
        lea rsi, [rbp - 12]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB1_6
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 12]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB1_6
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 12]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB1_6
        mov eax, dword[rbp - 12]
        cmp eax, 255
        jbe avc_h264bsd_slice_header_LBB1_5
        push 1
        pop rax
        jmp avc_h264bsd_slice_header_LBB1_6
avc_h264bsd_slice_header_LBB1_5:
        mov dword[rbx], eax
        xor eax, eax
avc_h264bsd_slice_header_LBB1_6:
        add rsp, 40
        pop rbx
        pop rbp
        ret
h264bsdCheckFrameNum:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 48
        mov rbx, rdx
        mov r14d, esi
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        lea rdi, [rbp - 64]
        movaps dqword[rdi + 16], xmm1
        movaps dqword[rdi], xmm0
        lea rsi, [rbp - 20]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB2_8
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 20]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB2_8
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 20]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB2_8
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB2_4:
        lea ecx, [rsi + 2]
        mov eax, r14d
        shr eax, cl
        inc esi
        test eax, eax
        jne avc_h264bsd_slice_header_LBB2_4
        lea rdi, [rbp - 64]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB2_6
        mov dword[rbx], eax
        xor eax, eax
        jmp avc_h264bsd_slice_header_LBB2_8
avc_h264bsd_slice_header_LBB2_6:
        push 1
        pop rax
avc_h264bsd_slice_header_LBB2_8:
        add rsp, 48
        pop rbx
        pop r14
        pop rbp
        ret
h264bsdCheckIdrPicId:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        push 1
        pop rbx
        cmp edx, 5
        jne avc_h264bsd_slice_header_LBB3_9
        mov r14, rcx
        mov r15d, esi
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        lea rdi, [rbp - 64]
        movaps dqword[rdi + 16], xmm1
        movaps dqword[rdi], xmm0
        lea rsi, [rbp - 28]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB3_8
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 28]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB3_8
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 28]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB3_8
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB3_5:
        lea ecx, [rsi + 2]
        mov eax, r15d
        shr eax, cl
        inc esi
        test eax, eax
        jne avc_h264bsd_slice_header_LBB3_5
        lea rdi, [rbp - 64]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB3_9
        lea rdi, [rbp - 64]
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
avc_h264bsd_slice_header_LBB3_8:
        mov ebx, eax
avc_h264bsd_slice_header_LBB3_9:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
h264bsdCheckPicOrderCntLsb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov rbx, rcx
        mov r12d, edx
        mov r14, rsi
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        lea rdi, [rbp - 80]
        movaps dqword[rdi + 16], xmm1
        movaps dqword[rdi], xmm0
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB4_1
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB4_1
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_slice_header_LBB4_4
avc_h264bsd_slice_header_LBB4_1:
        mov r15d, eax
avc_h264bsd_slice_header_LBB4_13:
        mov eax, r15d
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_slice_header_LBB4_4:
        mov eax, dword[r14 + 12]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB4_5:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB4_5
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        push 1
        pop r15
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB4_13
        cmp r12d, 5
        jne avc_h264bsd_slice_header_LBB4_9
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB4_1
avc_h264bsd_slice_header_LBB4_9:
        mov eax, dword[r14 + 20]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB4_10:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB4_10
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB4_13
        mov dword[rbx], eax
        xor r15d, r15d
        jmp avc_h264bsd_slice_header_LBB4_13
h264bsdCheckDeltaPicOrderCntBottom:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov rbx, rcx
        mov r12d, edx
        mov r14, rsi
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        lea rdi, [rbp - 80]
        movaps dqword[rdi + 16], xmm1
        movaps dqword[rdi], xmm0
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB5_12
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB5_12
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_slice_header_LBB5_3
avc_h264bsd_slice_header_LBB5_12:
        mov r15d, eax
avc_h264bsd_slice_header_LBB5_13:
        mov eax, r15d
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_slice_header_LBB5_3:
        mov eax, dword[r14 + 12]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB5_4:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB5_4
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        push 1
        pop r15
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB5_13
        cmp r12d, 5
        jne avc_h264bsd_slice_header_LBB5_8
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB5_12
avc_h264bsd_slice_header_LBB5_8:
        mov eax, dword[r14 + 20]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB5_9:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB5_9
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB5_13
        lea rdi, [rbp - 80]
        mov rsi, rbx
        call h264bsdDecodeExpGolombSigned
        jmp avc_h264bsd_slice_header_LBB5_12
h264bsdCheckDeltaPicOrderCnt:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov rbx, r8
        mov r14d, ecx
        mov r15d, edx
        mov r12, rsi
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        lea rdi, [rbp - 80]
        movaps dqword[rdi + 16], xmm1
        movaps dqword[rdi], xmm0
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB6_13
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB6_13
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_slice_header_LBB6_3
avc_h264bsd_slice_header_LBB6_13:
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_slice_header_LBB6_3:
        mov eax, dword[r12 + 12]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB6_4:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB6_4
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB6_6
        cmp r15d, 5
        jne avc_h264bsd_slice_header_LBB6_9
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB6_13
avc_h264bsd_slice_header_LBB6_9:
        lea rdi, [rbp - 80]
        mov rsi, rbx
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB6_13
        test r14d, r14d
        je avc_h264bsd_slice_header_LBB6_12
        add rbx, 4
        lea rdi, [rbp - 80]
        mov rsi, rbx
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB6_13
avc_h264bsd_slice_header_LBB6_12:
        xor eax, eax
        jmp avc_h264bsd_slice_header_LBB6_13
avc_h264bsd_slice_header_LBB6_6:
        push 1
        pop rax
        jmp avc_h264bsd_slice_header_LBB6_13
h264bsdCheckRedundantPicCnt:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, r8
        mov r13d, ecx
        mov r14, rdx
        mov r15, rsi
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        lea rdi, [rbp - 80]
        movaps dqword[rdi + 16], xmm1
        movaps dqword[rdi], xmm0
        lea rsi, [rbp - 44]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB7_21
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 44]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB7_21
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 44]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_slice_header_LBB7_3
avc_h264bsd_slice_header_LBB7_21:
        mov r12d, eax
avc_h264bsd_slice_header_LBB7_22:
        mov eax, r12d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_slice_header_LBB7_3:
        mov eax, dword[r15 + 12]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB7_4:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB7_4
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        push 1
        pop r12
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB7_22
        cmp r13d, 5
        jne avc_h264bsd_slice_header_LBB7_8
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 44]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB7_21
avc_h264bsd_slice_header_LBB7_8:
        mov eax, dword[r15 + 16]
        test eax, eax
        je avc_h264bsd_slice_header_LBB7_9
avc_h264bsd_slice_header_LBB7_15:
        cmp eax, 1
        jne avc_h264bsd_slice_header_LBB7_20
        cmp dword[r15 + 24], 0
        je avc_h264bsd_slice_header_LBB7_17
avc_h264bsd_slice_header_LBB7_20:
        lea rdi, [rbp - 80]
        mov rsi, rbx
        call h264bsdDecodeExpGolombUnsigned
        jmp avc_h264bsd_slice_header_LBB7_21
avc_h264bsd_slice_header_LBB7_9:
        mov eax, dword[r15 + 20]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB7_10:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB7_10
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB7_22
        cmp dword[r14 + 8], 0
        je avc_h264bsd_slice_header_LBB7_14
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB7_21
avc_h264bsd_slice_header_LBB7_14:
        mov eax, dword[r15 + 16]
        jmp avc_h264bsd_slice_header_LBB7_15
avc_h264bsd_slice_header_LBB7_17:
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB7_21
        cmp dword[r14 + 8], 0
        je avc_h264bsd_slice_header_LBB7_20
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 48]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB7_21
        jmp avc_h264bsd_slice_header_LBB7_20
h264bsdCheckPriorPicsFlag:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov r14, rcx
        mov r15, rdx
        mov rbx, rdi
        movups xmm0, dqword[rsi]
        movups xmm1, dqword[rsi + 16]
        lea rdi, [rbp - 80]
        movaps dqword[rdi + 16], xmm1
        movaps dqword[rdi], xmm0
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB8_1
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB8_1
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_slice_header_LBB8_4
avc_h264bsd_slice_header_LBB8_1:
        mov r12d, eax
avc_h264bsd_slice_header_LBB8_23:
        mov eax, r12d
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_slice_header_LBB8_4:
        mov eax, dword[r15 + 12]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB8_5:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB8_5
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        push 1
        pop r12
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB8_23
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB8_1
        mov eax, dword[r15 + 16]
        test eax, eax
        je avc_h264bsd_slice_header_LBB8_9
avc_h264bsd_slice_header_LBB8_15:
        cmp eax, 1
        jne avc_h264bsd_slice_header_LBB8_20
        cmp dword[r15 + 24], 0
        je avc_h264bsd_slice_header_LBB8_17
avc_h264bsd_slice_header_LBB8_20:
        cmp dword[r14 + 92], 0
        je avc_h264bsd_slice_header_LBB8_22
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 36]
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB8_1
avc_h264bsd_slice_header_LBB8_22:
        lea rdi, [rbp - 80]
        push 1
        pop rsi
        call h264bsdGetBits
        mov dword[rbx], eax
        xor r12d, r12d
        cmp eax, -1
        sete r12b
        jmp avc_h264bsd_slice_header_LBB8_23
avc_h264bsd_slice_header_LBB8_9:
        mov eax, dword[r15 + 20]
        push -2
        pop rsi
avc_h264bsd_slice_header_LBB8_10:
        lea ecx, [rsi + 2]
        mov edx, eax
        shr edx, cl
        inc esi
        test edx, edx
        jne avc_h264bsd_slice_header_LBB8_10
        lea rdi, [rbp - 80]
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_slice_header_LBB8_23
        cmp dword[r14 + 8], 0
        je avc_h264bsd_slice_header_LBB8_14
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 40]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB8_1
avc_h264bsd_slice_header_LBB8_14:
        mov eax, dword[r15 + 16]
        jmp avc_h264bsd_slice_header_LBB8_15
avc_h264bsd_slice_header_LBB8_17:
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 40]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB8_1
        cmp dword[r14 + 8], 0
        je avc_h264bsd_slice_header_LBB8_20
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 40]
        call h264bsdDecodeExpGolombSigned
        test eax, eax
        jne avc_h264bsd_slice_header_LBB8_1
        jmp avc_h264bsd_slice_header_LBB8_20
; Generated native x86-64 assembly.
h264bsdInitStorage:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov edx, 4648
        xor esi, esi
        call memset
        mov rax, 137438953728
        mov qword[rbx + 4], rax
        mov dword[rbx + 2528], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
h264bsdStoreSeqParamSet:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15d, dword[rsi + 8]
        mov rax, qword[rdi + 8*r15 + 32]
        test rax, rax
        je avc_h264bsd_storage_LBB1_1
        cmp r15d, dword[r14 + 8]
        jne avc_h264bsd_storage_LBB1_7
        mov rsi, qword[r14 + 24]
        mov rdi, rbx
        call h264bsdCompareSeqParamSets
        test eax, eax
        je avc_h264bsd_storage_LBB1_6
        mov rax, qword[r14 + 8*r15 + 32]
        mov rdi, qword[rax + 40]
        call fplay_avc_free
        mov rax, qword[r14 + 8*r15 + 32]
        and qword[rax + 40], 0
        mov rax, qword[r14 + 8*r15 + 32]
        mov rdi, qword[rax + 88]
        call fplay_avc_free
        mov rax, qword[r14 + 8*r15 + 32]
        and qword[rax + 88], 0
        mov rax, 141733921025
        mov qword[r14 + 4], rax
        xorps xmm0, xmm0
        movups dqword[r14 + 16], xmm0
        jmp avc_h264bsd_storage_LBB1_8
avc_h264bsd_storage_LBB1_1:
        push 104
        pop rdi
        call fplay_avc_alloc
        mov qword[r14 + 8*r15 + 32], rax
        test rax, rax
        jne avc_h264bsd_storage_LBB1_8
        mov eax, 65535
        jmp avc_h264bsd_storage_LBB1_10
avc_h264bsd_storage_LBB1_7:
        mov rdi, qword[rax + 40]
        call fplay_avc_free
        mov rax, qword[r14 + 8*r15 + 32]
        and qword[rax + 40], 0
        mov rax, qword[r14 + 8*r15 + 32]
        mov rdi, qword[rax + 88]
        call fplay_avc_free
        mov rax, qword[r14 + 8*r15 + 32]
        and qword[rax + 88], 0
avc_h264bsd_storage_LBB1_8:
        mov rdi, qword[r14 + 8*r15 + 32]
        push 104
        pop rcx
        mov rsi, rbx
        rep movsb
avc_h264bsd_storage_LBB1_9:
        xor eax, eax
avc_h264bsd_storage_LBB1_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_storage_LBB1_6:
        mov rdi, qword[rbx + 40]
        call fplay_avc_free
        and qword[rbx + 40], 0
        mov rdi, qword[rbx + 88]
        call fplay_avc_free
        and qword[rbx + 88], 0
        jmp avc_h264bsd_storage_LBB1_9
h264bsdStorePicParamSet:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15d, dword[rsi]
        mov rax, qword[rdi + 8*r15 + 288]
        test rax, rax
        je avc_h264bsd_storage_LBB2_1
        cmp r15d, dword[r14 + 4]
        jne avc_h264bsd_storage_LBB2_6
        mov ecx, dword[rbx + 4]
        cmp ecx, dword[r14 + 8]
        je avc_h264bsd_storage_LBB2_6
        mov dword[r14 + 4], 257
avc_h264bsd_storage_LBB2_6:
        mov rdi, qword[rax + 24]
        call fplay_avc_free
        mov rax, qword[r14 + 8*r15 + 288]
        and qword[rax + 24], 0
        mov rax, qword[r14 + 8*r15 + 288]
        mov rdi, qword[rax + 32]
        call fplay_avc_free
        mov rax, qword[r14 + 8*r15 + 288]
        and qword[rax + 32], 0
        mov rax, qword[r14 + 8*r15 + 288]
        mov rdi, qword[rax + 40]
        call fplay_avc_free
        mov rax, qword[r14 + 8*r15 + 288]
        and qword[rax + 40], 0
        mov rax, qword[r14 + 8*r15 + 288]
        mov rdi, qword[rax + 64]
        call fplay_avc_free
        mov rax, qword[r14 + 8*r15 + 288]
        and qword[rax + 64], 0
        jmp avc_h264bsd_storage_LBB2_7
avc_h264bsd_storage_LBB2_1:
        push 96
        pop rdi
        call fplay_avc_alloc
        mov qword[r14 + 8*r15 + 288], rax
        test rax, rax
        je avc_h264bsd_storage_LBB2_2
avc_h264bsd_storage_LBB2_7:
        mov rdi, qword[r14 + 8*r15 + 288]
        push 96
        pop rcx
        mov rsi, rbx
        rep movsb
        xor eax, eax
avc_h264bsd_storage_LBB2_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_storage_LBB2_2:
        mov eax, 65535
        jmp avc_h264bsd_storage_LBB2_8
h264bsdActivateParamSets:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, esi
        mov r12, qword[rdi + 8*rax + 288]
        push 1
        pop r14
        test r12, r12
        je avc_h264bsd_storage_LBB3_20
        mov rbx, rdi
        mov eax, dword[r12 + 4]
        mov r13, qword[rdi + 8*rax + 32]
        test r13, r13
        je avc_h264bsd_storage_LBB3_20
        mov r15d, esi
        mov dword[rbp - 52], edx
        mov qword[rbp - 48], rax
        mov rdi, r12
        mov rsi, r13
        call avc_h264bsd_storage_CheckPps
        test eax, eax
        jne avc_h264bsd_storage_LBB3_20
        mov eax, dword[rbx + 4]
        cmp eax, 256
        jne avc_h264bsd_storage_LBB3_5
avc_h264bsd_storage_LBB3_4:
        mov dword[rbx + 4], r15d
        mov qword[rbx + 16], r12
        mov rax, qword[rbp - 48]
        mov dword[rbx + 8], eax
        mov qword[rbx + 24], r13
        mov eax, dword[r13 + 56]
        mov ecx, dword[r13 + 60]
        mov edx, ecx
        imul edx, eax
        mov dword[rbx + 2344], edx
        mov dword[rbx + 2544], eax
        mov dword[rbx + 2548], ecx
        mov dword[rbx + 4624], 1
avc_h264bsd_storage_LBB3_19:
        xor r14d, r14d
avc_h264bsd_storage_LBB3_20:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_storage_LBB3_5:
        cmp dword[rbx + 4624], 0
        je avc_h264bsd_storage_LBB3_15
        and dword[rbx + 4624], 0
        mov rdi, qword[rbx + 2384]
        call fplay_avc_free
        and qword[rbx + 2384], 0
        mov rdi, qword[rbx + 2336]
        call fplay_avc_free
        and qword[rbx + 2336], 0
        mov edi, dword[rbx + 2344]
        shl rdi, 8
        call fplay_avc_alloc
        mov qword[rbx + 2384], rax
        mov edi, dword[rbx + 2344]
        shl rdi, 2
        call fplay_avc_alloc
        mov qword[rbx + 2336], rax
        mov rdi, qword[rbx + 2384]
        mov r14d, 65535
        test rdi, rdi
        je avc_h264bsd_storage_LBB3_20
        test rax, rax
        je avc_h264bsd_storage_LBB3_20
        mov edx, dword[rbx + 2344]
        shl rdx, 8
        xor esi, esi
        call memset
        mov rdi, qword[rbx + 2384]
        mov rax, qword[rbx + 24]
        mov esi, dword[rax + 56]
        mov edx, dword[rbx + 2344]
        call h264bsdInitMbNeighbours
        cmp dword[rbx + 2392], 0
        mov rax, qword[rbx + 24]
        push 1
        pop r9
        jne avc_h264bsd_storage_LBB3_14
        cmp dword[rax + 16], 2
        je avc_h264bsd_storage_LBB3_14
        cmp dword[rax + 84], 0
        je avc_h264bsd_storage_LBB3_13
        mov rcx, qword[rax + 88]
        cmp dword[rcx + 920], 0
        je avc_h264bsd_storage_LBB3_13
        cmp dword[rcx + 944], 0
        je avc_h264bsd_storage_LBB3_14
avc_h264bsd_storage_LBB3_13:
        xor r9d, r9d
avc_h264bsd_storage_LBB3_14:
        mov esi, dword[rax + 60]
        imul esi, dword[rax + 56]
        add rbx, 2400
        mov edx, dword[rax + 96]
        mov r8d, dword[rax + 12]
        mov ecx, dword[rax + 48]
        mov rdi, rbx
        call h264bsdResetDpb
        mov r14d, eax
        test eax, eax
        je avc_h264bsd_storage_LBB3_19
        jmp avc_h264bsd_storage_LBB3_20
avc_h264bsd_storage_LBB3_15:
        cmp r15d, eax
        je avc_h264bsd_storage_LBB3_19
        mov rax, qword[rbp - 48]
        cmp eax, dword[rbx + 8]
        jne avc_h264bsd_storage_LBB3_17
        mov dword[rbx + 4], r15d
        mov qword[rbx + 16], r12
        jmp avc_h264bsd_storage_LBB3_19
avc_h264bsd_storage_LBB3_17:
        cmp dword[rbp - 52], 0
        jne avc_h264bsd_storage_LBB3_4
        jmp avc_h264bsd_storage_LBB3_20
avc_h264bsd_storage_CheckPps:
        push rbp
        mov rbp, rsp
        push rbx
        mov r10d, dword[rdi + 12]
        cmp r10, 2
        jb avc_h264bsd_storage_LBB4_16
        mov r11d, dword[rsi + 56]
        mov r9d, dword[rsi + 60]
        imul r9d, r11d
        mov eax, dword[rdi + 16]
        test eax, eax
        je avc_h264bsd_storage_LBB4_8
        cmp eax, 2
        jne avc_h264bsd_storage_LBB4_11
        dec r10d
        xor ebx, ebx
        push 1
        pop rcx
avc_h264bsd_storage_LBB4_4:
        cmp r10, rbx
        je avc_h264bsd_storage_LBB4_16
        mov rax, qword[rdi + 32]
        mov rdx, qword[rdi + 40]
        mov eax, dword[rax + 4*rbx]
        mov esi, dword[rdx + 4*rbx]
        cmp eax, esi
        ja avc_h264bsd_storage_LBB4_17
        cmp esi, r9d
        jae avc_h264bsd_storage_LBB4_17
        xor edx, edx
        div r11d
        mov r8d, edx
        mov eax, esi
        xor edx, edx
        div r11d
        inc rbx
        cmp r8d, edx
        jbe avc_h264bsd_storage_LBB4_4
        jmp avc_h264bsd_storage_LBB4_17
avc_h264bsd_storage_LBB4_8:
        mov rax, qword[rdi + 24]
        xor edx, edx
        push 1
        pop rcx
avc_h264bsd_storage_LBB4_9:
        cmp r10, rdx
        je avc_h264bsd_storage_LBB4_16
        cmp dword[rax + 4*rdx], r9d
        lea rdx, [rdx + 1]
        jbe avc_h264bsd_storage_LBB4_9
        jmp avc_h264bsd_storage_LBB4_17
avc_h264bsd_storage_LBB4_11:
        lea ecx, [rax - 3]
        cmp ecx, 2
        ja avc_h264bsd_storage_LBB4_14
        cmp dword[rdi + 52], r9d
        ja avc_h264bsd_storage_LBB4_13
        jmp avc_h264bsd_storage_LBB4_16
avc_h264bsd_storage_LBB4_14:
        cmp eax, 6
        jne avc_h264bsd_storage_LBB4_16
        cmp dword[rdi + 56], r9d
        jae avc_h264bsd_storage_LBB4_16
avc_h264bsd_storage_LBB4_13:
        push 1
        pop rcx
        jmp avc_h264bsd_storage_LBB4_17
avc_h264bsd_storage_LBB4_16:
        xor ecx, ecx
avc_h264bsd_storage_LBB4_17:
        mov eax, ecx
        pop rbx
        pop rbp
        ret
h264bsdResetStorage:
        push rbp
        mov rbp, rsp
        and qword[rdi + 2360], 0
        mov eax, dword[rdi + 2344]
        mov ecx, 216
        xor edx, edx
avc_h264bsd_storage_LBB5_1:
        cmp rdx, rax
        jae avc_h264bsd_storage_LBB5_3
        mov rsi, qword[rdi + 2384]
        and dword[rsi + rcx - 212], 0
        and dword[rsi + rcx], 0
        inc rdx
        add rcx, 256
        jmp avc_h264bsd_storage_LBB5_1
avc_h264bsd_storage_LBB5_3:
        pop rbp
        ret
h264bsdIsStartOfPicture:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[rdi + 2356], 0
        sete al
        pop rbp
        ret
h264bsdIsEndOfPicture:
        cmp dword[rdi + 2620], 0
        je avc_h264bsd_storage_LBB7_4
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 2344]
        mov rcx, rax
        shl rcx, 8
        xor edx, edx
        xor esi, esi
avc_h264bsd_storage_LBB7_2:
        cmp rcx, rdx
        je avc_h264bsd_storage_LBB7_6
        mov r8, qword[rdi + 2384]
        cmp dword[r8 + rdx + 216], 1
        sbb esi, -1
        add rdx, 256
        jmp avc_h264bsd_storage_LBB7_2
avc_h264bsd_storage_LBB7_6:
        cmp esi, eax
        pop rbp
        jne avc_h264bsd_storage_LBB7_7
avc_h264bsd_storage_LBB7_5:
        push 1
        pop rax
        ret
avc_h264bsd_storage_LBB7_4:
        mov eax, dword[rdi + 2364]
        cmp eax, dword[rdi + 2344]
        je avc_h264bsd_storage_LBB7_5
avc_h264bsd_storage_LBB7_7:
        xor eax, eax
        ret
h264bsdComputeSliceGroupMap:
        push rbp
        mov rbp, rsp
        mov edx, esi
        mov rax, qword[rdi + 2336]
        mov rsi, qword[rdi + 16]
        mov rdi, qword[rdi + 24]
        mov ecx, dword[rdi + 56]
        mov r8d, dword[rdi + 60]
        mov rdi, rax
        pop rbp
        jmp h264bsdDecodeSliceGroupMap
h264bsdCheckAccessUnitBoundary:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and dword[rcx], 0
        mov eax, dword[rsi]
        xor r13d, r13d
        cmp eax, 18
        ja avc_h264bsd_storage_LBB9_44
        mov r14, rcx
        mov ecx, 520128
        bt ecx, eax
        jae avc_h264bsd_storage_LBB9_2
        mov dword[r14], 1
avc_h264bsd_storage_LBB9_44:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_storage_LBB9_2:
        push 34
        pop rcx
        bt ecx, eax
        jae avc_h264bsd_storage_LBB9_44
        mov rbx, rdx
        mov r15, rsi
        mov r12, rdi
        cmp dword[rdx + 2528], 0
        je avc_h264bsd_storage_LBB9_5
        mov dword[r14], 1
        and dword[rbx + 2528], 0
avc_h264bsd_storage_LBB9_5:
        lea rsi, [rbp - 80]
        mov rdi, r12
        call h264bsdCheckPpsId
        test eax, eax
        je avc_h264bsd_storage_LBB9_7
avc_h264bsd_storage_LBB9_6:
        mov r13d, eax
        jmp avc_h264bsd_storage_LBB9_44
avc_h264bsd_storage_LBB9_7:
        mov eax, dword[rbp - 80]
        mov rdx, qword[rbx + 8*rax + 288]
        mov r13d, 65520
        test rdx, rdx
        je avc_h264bsd_storage_LBB9_44
        mov eax, dword[rdx + 4]
        mov rsi, qword[rbx + 8*rax + 32]
        test rsi, rsi
        je avc_h264bsd_storage_LBB9_44
        mov ecx, dword[rbx + 8]
        cmp ecx, 32
        je avc_h264bsd_storage_LBB9_12
        cmp eax, ecx
        je avc_h264bsd_storage_LBB9_12
        cmp dword[r15], 5
        jne avc_h264bsd_storage_LBB9_44
avc_h264bsd_storage_LBB9_12:
        mov ecx, dword[rbx + 2500]
        mov eax, dword[r15 + 4]
        cmp ecx, eax
        je avc_h264bsd_storage_LBB9_15
        test ecx, ecx
        setne cl
        test eax, eax
        setne al
        test cl, al
        jne avc_h264bsd_storage_LBB9_15
        mov dword[r14], 1
avc_h264bsd_storage_LBB9_15:
        mov qword[rbp - 64], rdx
        cmp dword[rbx + 2496], 5
        sete al
        cmp dword[r15], 5
        sete cl
        cmp al, cl
        je avc_h264bsd_storage_LBB9_17
        mov dword[r14], 1
avc_h264bsd_storage_LBB9_17:
        mov qword[rbp - 48], rsi
        mov esi, dword[rsi + 12]
        lea rdx, [rbp - 76]
        mov rdi, r12
        call h264bsdCheckFrameNum
        push 1
        pop r13
        test eax, eax
        jne avc_h264bsd_storage_LBB9_44
        mov eax, dword[rbp - 76]
        cmp dword[rbx + 2504], eax
        je avc_h264bsd_storage_LBB9_20
        mov dword[rbx + 2504], eax
        mov dword[r14], 1
avc_h264bsd_storage_LBB9_20:
        cmp dword[r15], 5
        mov rsi, qword[rbp - 48]
        jne avc_h264bsd_storage_LBB9_26
        mov esi, dword[rsi + 12]
        push 5
        pop rdx
        lea rcx, [rbp - 72]
        mov rdi, r12
        call h264bsdCheckIdrPicId
        test eax, eax
        jne avc_h264bsd_storage_LBB9_44
        cmp dword[rbx + 2496], 5
        mov eax, dword[rbp - 72]
        jne avc_h264bsd_storage_LBB9_25
        cmp dword[rbx + 2508], eax
        je avc_h264bsd_storage_LBB9_25
        mov dword[r14], 1
avc_h264bsd_storage_LBB9_25:
        mov dword[rbx + 2508], eax
        mov rsi, qword[rbp - 48]
avc_h264bsd_storage_LBB9_26:
        mov eax, dword[rsi + 16]
        cmp eax, 1
        je avc_h264bsd_storage_LBB9_35
        test eax, eax
        jne avc_h264bsd_storage_LBB9_43
        mov edx, dword[r15]
        lea rcx, [rbp - 56]
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        call h264bsdCheckPicOrderCntLsb
        mov rsi, qword[rbp - 48]
        test eax, eax
        mov rcx, qword[rbp - 64]
        jne avc_h264bsd_storage_LBB9_44
        mov eax, dword[rbp - 56]
        cmp dword[rbx + 2512], eax
        je avc_h264bsd_storage_LBB9_31
        mov dword[rbx + 2512], eax
        mov dword[r14], 1
avc_h264bsd_storage_LBB9_31:
        cmp dword[rcx + 8], 0
        je avc_h264bsd_storage_LBB9_43
        mov edx, dword[r15]
        lea rcx, [rbp - 68]
        mov rdi, r12
        call h264bsdCheckDeltaPicOrderCntBottom
        test eax, eax
        jne avc_h264bsd_storage_LBB9_6
        mov eax, dword[rbp - 68]
        cmp dword[rbx + 2516], eax
        je avc_h264bsd_storage_LBB9_43
        mov dword[rbx + 2516], eax
        jmp avc_h264bsd_storage_LBB9_42
avc_h264bsd_storage_LBB9_35:
        cmp dword[rsi + 24], 0
        je avc_h264bsd_storage_LBB9_36
avc_h264bsd_storage_LBB9_43:
        mov rax, qword[r15]
        mov qword[rbx + 2496], rax
        xor r13d, r13d
        jmp avc_h264bsd_storage_LBB9_44
avc_h264bsd_storage_LBB9_36:
        mov edx, dword[r15]
        mov rax, qword[rbp - 64]
        mov ecx, dword[rax + 8]
        lea r8, [rbp - 56]
        mov rdi, r12
        call h264bsdCheckDeltaPicOrderCnt
        test eax, eax
        jne avc_h264bsd_storage_LBB9_6
        mov eax, dword[rbp - 56]
        cmp dword[rbx + 2520], eax
        je avc_h264bsd_storage_LBB9_39
        mov dword[rbx + 2520], eax
        mov dword[r14], 1
avc_h264bsd_storage_LBB9_39:
        mov rax, qword[rbp - 64]
        cmp dword[rax + 8], 0
        je avc_h264bsd_storage_LBB9_43
        mov eax, dword[rbp - 52]
        cmp dword[rbx + 2524], eax
        je avc_h264bsd_storage_LBB9_43
        mov dword[rbx + 2524], eax
avc_h264bsd_storage_LBB9_42:
        mov dword[r14], 1
        jmp avc_h264bsd_storage_LBB9_43
h264bsdValidParamSets:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        xor r15d, r15d
        push 1
        pop rbx
avc_h264bsd_storage_LBB10_1:
        cmp r15, 256
        je avc_h264bsd_storage_LBB10_6
        mov rdi, qword[r14 + 8*r15 + 288]
        test rdi, rdi
        je avc_h264bsd_storage_LBB10_7
        mov eax, dword[rdi + 4]
        mov rsi, qword[r14 + 8*rax + 32]
        test rsi, rsi
        je avc_h264bsd_storage_LBB10_7
        call avc_h264bsd_storage_CheckPps
        test eax, eax
        je avc_h264bsd_storage_LBB10_5
avc_h264bsd_storage_LBB10_7:
        inc r15
        jmp avc_h264bsd_storage_LBB10_1
avc_h264bsd_storage_LBB10_5:
        xor ebx, ebx
avc_h264bsd_storage_LBB10_6:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
; Generated native x86-64 assembly.
h264bsdGetBits:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        call h264bsdShowBits32
        mov r15d, eax
        mov rdi, r14
        mov esi, ebx
        call h264bsdFlushBits
        neg bl
        mov ecx, ebx
        shr r15d, cl
        xor ecx, ecx
        neg eax
        sbb ecx, ecx
        or ecx, r15d
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
h264bsdShowBits32:
        mov rsi, qword[rdi + 8]
        mov r8d, dword[rdi + 20]
        shl r8d, 3
        sub r8d, dword[rdi + 24]
        cmp r8d, 32
        jl avc_h264bsd_stream_LBB1_3
        mov ecx, dword[rdi + 16]
        mov eax, dword[rsi]
        bswap eax
        test ecx, ecx
        je avc_h264bsd_stream_LBB1_8
        shl eax, cl
        movzx esi, byte[rsi + 4]
        mov dl, 8
        sub dl, cl
        mov ecx, edx
        shr esi, cl
        or eax, esi
        ret
avc_h264bsd_stream_LBB1_3:
        test r8d, r8d
        jle avc_h264bsd_stream_LBB1_4
        push rbp
        mov rbp, rsp
        mov edx, dword[rdi + 16]
        movzx eax, byte[rsi]
        lea ecx, [rdx + 24]
        shl eax, cl
        inc rsi
        add edx, 16
avc_h264bsd_stream_LBB1_6:
        lea ecx, [r8 + rdx]
        add ecx, -24
        test ecx, ecx
        jle avc_h264bsd_stream_LBB1_7
        movzx edi, byte[rsi]
        mov ecx, edx
        shl edi, cl
        or eax, edi
        inc rsi
        add edx, -8
        jmp avc_h264bsd_stream_LBB1_6
avc_h264bsd_stream_LBB1_7:
        pop rbp
avc_h264bsd_stream_LBB1_8:
        ret
avc_h264bsd_stream_LBB1_4:
        xor eax, eax
        ret
h264bsdFlushBits:
        push rbp
        mov rbp, rsp
        add esi, dword[rdi + 24]
        mov dword[rdi + 24], esi
        mov eax, esi
        and eax, 7
        mov dword[rdi + 16], eax
        mov eax, dword[rdi + 20]
        shl eax, 3
        cmp esi, eax
        jbe avc_h264bsd_stream_LBB2_2
        push -1
        pop rax
        jmp avc_h264bsd_stream_LBB2_3
avc_h264bsd_stream_LBB2_2:
        shr esi, 3
        add rsi, qword[rdi]
        mov qword[rdi + 8], rsi
        xor eax, eax
avc_h264bsd_stream_LBB2_3:
        pop rbp
        ret
h264bsdIsByteAligned:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[rdi + 16], 0
        sete al
        pop rbp
        ret
; Generated native x86-64 assembly.
h264bsdProcessBlock:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, ecx
        mov esi, esi
        lea rcx, [avc_h264bsd_transform_qpDiv6]
        mov cl, byte[rsi + rcx]
        lea r8, [avc_h264bsd_transform_qpMod6]
        movzx esi, byte[rsi + r8]
        imul r9, rsi, 12
        lea r10, [avc_h264bsd_transform_levelScale]
        mov r8d, dword[r9 + r10]
        mov esi, dword[r9 + r10 + 4]
        shl r8d, cl
        shl esi, cl
        mov r9d, dword[r9 + r10 + 8]
        shl r9d, cl
        test edx, edx
        jne avc_h264bsd_transform_LBB0_2
        mov ecx, dword[rdi]
        imul ecx, r8d
        mov dword[rdi], ecx
avc_h264bsd_transform_LBB0_2:
        test ax, -100
        je avc_h264bsd_transform_LBB0_11
        mov eax, dword[rdi + 4]
        imul eax, esi
        mov dword[rdi + 4], eax
        mov eax, dword[rdi + 56]
        imul eax, esi
        mov dword[rdi + 56], eax
        mov eax, dword[rdi + 60]
        imul eax, r9d
        mov dword[rdi + 60], eax
        mov eax, dword[rdi + 8]
        imul eax, esi
        mov ecx, dword[rdi + 16]
        imul ecx, r9d
        mov dword[rdi + 16], eax
        mov eax, dword[rdi + 20]
        imul eax, r8d
        mov dword[rdi + 8], eax
        mov dword[rdi + 20], ecx
        mov eax, dword[rdi + 32]
        imul eax, esi
        mov ecx, dword[rdi + 12]
        imul ecx, r8d
        mov dword[rdi + 32], ecx
        mov ecx, dword[rdi + 24]
        imul ecx, esi
        mov dword[rdi + 12], ecx
        mov ecx, dword[rdi + 28]
        imul ecx, esi
        mov edx, dword[rdi + 48]
        imul edx, r9d
        mov r10d, dword[rdi + 36]
        imul r10d, esi
        mov dword[rdi + 24], ecx
        mov dword[rdi + 28], edx
        mov dword[rdi + 48], r10d
        mov dword[rdi + 36], eax
        imul r9d, dword[rdi + 40]
        imul r8d, dword[rdi + 44]
        imul esi, dword[rdi + 52]
        mov dword[rdi + 52], r9d
        mov dword[rdi + 40], r8d
        mov dword[rdi + 44], esi
        xor eax, eax
avc_h264bsd_transform_LBB0_4:
        cmp eax, 64
        je avc_h264bsd_transform_LBB0_5
        mov ecx, dword[rdi + rax + 8]
        mov edx, dword[rdi + rax]
        mov esi, dword[rdi + rax + 4]
        lea r8d, [rcx + rdx]
        sub edx, ecx
        mov ecx, esi
        sar ecx, 1
        mov r9d, dword[rdi + rax + 12]
        sub ecx, r9d
        sar r9d, 1
        add r9d, esi
        lea esi, [r9 + r8]
        mov dword[rdi + rax], esi
        lea esi, [rcx + rdx]
        mov dword[rdi + rax + 4], esi
        sub edx, ecx
        mov dword[rdi + rax + 8], edx
        sub r8d, r9d
        mov dword[rdi + rax + 12], r8d
        add rax, 16
        jmp avc_h264bsd_transform_LBB0_4
avc_h264bsd_transform_LBB0_5:
        xor ecx, ecx
        mov edx, -512
        push 1
        pop rax
avc_h264bsd_transform_LBB0_6:
        cmp ecx, 4
        je avc_h264bsd_transform_LBB0_19
        mov r10d, dword[rdi + 4*rcx + 32]
        mov r11d, dword[rdi + 4*rcx]
        mov esi, dword[rdi + 4*rcx + 16]
        mov r9d, esi
        sar r9d, 1
        mov r8d, dword[rdi + 4*rcx + 48]
        sub r9d, r8d
        sar r8d, 1
        add r8d, esi
        lea esi, [r10 + r11]
        add esi, 32
        mov ebx, r11d
        sub ebx, r10d
        lea r14d, [rsi + r8]
        sar r14d, 6
        mov dword[rdi + 4*rcx], r14d
        lea r11d, [rbx + r9]
        add r11d, 32
        mov r10d, ebx
        add r10d, 32
        sar r11d, 6
        mov dword[rdi + 4*rcx + 16], r11d
        sub r10d, r9d
        sar r10d, 6
        mov dword[rdi + 4*rcx + 32], r10d
        sub esi, r8d
        sar esi, 6
        mov dword[rdi + 4*rcx + 48], esi
        add r14d, edx
        cmp r14d, -1024
        jb avc_h264bsd_transform_LBB0_20
        add r11d, edx
        cmp r11d, -1024
        jb avc_h264bsd_transform_LBB0_20
        add r10d, edx
        cmp r10d, -1024
        jb avc_h264bsd_transform_LBB0_20
        add esi, edx
        inc rcx
        cmp esi, -1024
        jae avc_h264bsd_transform_LBB0_6
        jmp avc_h264bsd_transform_LBB0_20
avc_h264bsd_transform_LBB0_11:
        test al, 98
        je avc_h264bsd_transform_LBB0_12
        mov eax, dword[rdi + 4]
        imul eax, esi
        imul r8d, dword[rdi + 20]
        imul esi, dword[rdi + 24]
        mov edx, dword[rdi]
        lea ecx, [rdx + r8]
        sub edx, r8d
        mov r10d, eax
        sar r10d, 1
        sub r10d, esi
        sar esi, 1
        add esi, eax
        lea r8d, [rsi + rcx]
        add r8d, 32
        sar r8d, 6
        mov dword[rdi], r8d
        lea r9d, [r10 + rdx]
        add r9d, 32
        sar r9d, 6
        mov dword[rdi + 4], r9d
        sub edx, r10d
        add edx, 32
        sar edx, 6
        mov dword[rdi + 8], edx
        sub ecx, esi
        add ecx, 32
        sar ecx, 6
        mov dword[rdi + 12], ecx
        mov dword[rdi + 48], r8d
        mov dword[rdi + 32], r8d
        mov dword[rdi + 16], r8d
        mov dword[rdi + 52], r9d
        mov dword[rdi + 36], r9d
        mov dword[rdi + 20], r9d
        mov dword[rdi + 56], edx
        mov dword[rdi + 40], edx
        mov dword[rdi + 24], edx
        mov dword[rdi + 60], ecx
        mov dword[rdi + 44], ecx
        mov dword[rdi + 28], ecx
        mov esi, -512
        add r8d, esi
        push 1
        pop rax
        cmp r8d, -1024
        jb avc_h264bsd_transform_LBB0_20
        add r9d, esi
        cmp r9d, -1024
        jb avc_h264bsd_transform_LBB0_20
        add edx, esi
        cmp edx, -1024
        jb avc_h264bsd_transform_LBB0_20
        add ecx, esi
        cmp ecx, -1024
        jae avc_h264bsd_transform_LBB0_19
        jmp avc_h264bsd_transform_LBB0_20
avc_h264bsd_transform_LBB0_12:
        mov eax, dword[rdi]
        add eax, 32
        sar eax, 6
        lea ecx, [rax - 512]
        cmp ecx, -1024
        jae avc_h264bsd_transform_LBB0_14
        push 1
        pop rax
        jmp avc_h264bsd_transform_LBB0_20
avc_h264bsd_transform_LBB0_14:
        movd xmm0, eax
        pshufd xmm0, xmm0, 0
        movdqu dqword[rdi + 48], xmm0
        movdqu dqword[rdi + 32], xmm0
        movdqu dqword[rdi + 16], xmm0
        movdqu dqword[rdi], xmm0
avc_h264bsd_transform_LBB0_19:
        xor eax, eax
avc_h264bsd_transform_LBB0_20:
        pop rbx
        pop r14
        pop rbp
        ret
h264bsdProcessLumaDc:
        mov eax, esi
        lea rcx, [avc_h264bsd_transform_qpMod6]
        movzx ecx, byte[rax + rcx]
        lea rdx, [avc_h264bsd_transform_qpDiv6]
        movzx eax, byte[rax + rdx]
        mov edx, dword[rdi + 16]
        mov r8d, dword[rdi + 8]
        mov r9d, dword[rdi + 12]
        mov dword[rdi + 16], r8d
        mov r8d, dword[rdi + 32]
        mov dword[rdi + 32], r9d
        mov r9, qword[rdi + 20]
        mov dword[rdi + 20], edx
        mov qword[rdi + 8], r9
        mov edx, dword[rdi + 28]
        mov dword[rdi + 24], edx
        mov edx, dword[rdi + 48]
        mov dword[rdi + 28], edx
        mov edx, dword[rdi + 44]
        mov r9d, dword[rdi + 52]
        mov dword[rdi + 44], r9d
        mov r9, qword[rdi + 36]
        mov dword[rdi + 36], r8d
        mov dword[rdi + 40], edx
        mov qword[rdi + 48], r9
        xor edx, edx
avc_h264bsd_transform_LBB1_1:
        cmp edx, 64
        je avc_h264bsd_transform_LBB1_3
        movdqu xmm0, dqword[rdi + rdx]
        pshufd xmm1, xmm0, 78
        movdqa xmm2, xmm0
        paddd xmm2, xmm1
        psubd xmm0, xmm1
        shufps xmm0, xmm2, 228
        movaps xmm1, xmm0
        shufps xmm1, xmm0, 177
        movaps xmm2, xmm0
        paddd xmm2, xmm1
        psubd xmm0, xmm1
        shufps xmm2, xmm0, 135
        movups dqword[rdi + rdx], xmm2
        add rdx, 16
        jmp avc_h264bsd_transform_LBB1_1
avc_h264bsd_transform_LBB1_3:
        imul rcx, rcx, 12
        lea rdx, [avc_h264bsd_transform_levelScale]
        mov edx, dword[rcx + rdx]
        cmp esi, 12
        jb avc_h264bsd_transform_LBB1_7
        add al, -2
        mov ecx, eax
        shl edx, cl
        xor eax, eax
avc_h264bsd_transform_LBB1_5:
        cmp eax, 4
        je avc_h264bsd_transform_LBB1_11
        mov esi, dword[rdi + 4*rax + 32]
        mov r8d, dword[rdi + 4*rax]
        mov r9d, dword[rdi + 4*rax + 16]
        lea ecx, [rsi + r8]
        sub r8d, esi
        mov esi, dword[rdi + 4*rax + 48]
        mov r10d, r9d
        sub r10d, esi
        add esi, r9d
        lea r9d, [rsi + rcx]
        imul r9d, edx
        mov dword[rdi + 4*rax], r9d
        lea r9d, [r10 + r8]
        imul r9d, edx
        mov dword[rdi + 4*rax + 16], r9d
        sub r8d, r10d
        imul r8d, edx
        mov dword[rdi + 4*rax + 32], r8d
        sub ecx, esi
        imul ecx, edx
        mov dword[rdi + 4*rax + 48], ecx
        inc rax
        jmp avc_h264bsd_transform_LBB1_5
avc_h264bsd_transform_LBB1_7:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        add esi, -6
        cmp esi, 6
        push 2
        pop rcx
        mov esi, ecx
        sbb esi, 0
        sub ecx, eax
        xor eax, eax
avc_h264bsd_transform_LBB1_8:
        cmp eax, 4
        je avc_h264bsd_transform_LBB1_10
        mov ebx, dword[rdi + 4*rax + 32]
        mov r8d, dword[rdi + 4*rax]
        mov r11d, dword[rdi + 4*rax + 16]
        lea r9d, [rbx + r8]
        mov r10d, dword[rdi + 4*rax + 48]
        mov r14d, r11d
        sub r14d, r10d
        add r10d, r11d
        lea r11d, [r10 + r9]
        imul r11d, edx
        add r11d, esi
        sar r11d, cl
        sub r8d, ebx
        lea ebx, [r14 + r8]
        imul ebx, edx
        add ebx, esi
        sar ebx, cl
        sub r8d, r14d
        imul r8d, edx
        add r8d, esi
        sar r8d, cl
        mov dword[rdi + 4*rax], r11d
        sub r9d, r10d
        imul r9d, edx
        add r9d, esi
        sar r9d, cl
        mov dword[rdi + 4*rax + 16], ebx
        mov dword[rdi + 4*rax + 32], r8d
        mov dword[rdi + 4*rax + 48], r9d
        inc rax
        jmp avc_h264bsd_transform_LBB1_8
avc_h264bsd_transform_LBB1_10:
        pop rbx
        pop r14
        pop rbp
avc_h264bsd_transform_LBB1_11:
        ret
h264bsdProcessChromaDc:
        push rbp
        mov rbp, rsp
        mov eax, esi
        lea rcx, [avc_h264bsd_transform_qpMod6]
        movzx ecx, byte[rax + rcx]
        imul rcx, rcx, 12
        lea rdx, [avc_h264bsd_transform_levelScale]
        mov edx, dword[rcx + rdx]
        cmp esi, 6
        jb avc_h264bsd_transform_LBB2_1
        lea rcx, [avc_h264bsd_transform_qpDiv6]
        mov cl, byte[rax + rcx]
        dec cl
        shl edx, cl
        xor eax, eax
        jmp avc_h264bsd_transform_LBB2_3
avc_h264bsd_transform_LBB2_1:
        push 1
        pop rax
avc_h264bsd_transform_LBB2_3:
        movups xmm0, dqword[rdi]
        movups xmm1, dqword[rdi + 16]
        movaps xmm2, xmm0
        shufps xmm2, xmm1, 136
        movaps xmm3, xmm0
        shufps xmm3, xmm1, 34
        paddd xmm3, xmm2
        movaps xmm2, xmm0
        unpckhps xmm2, xmm1
        movaps xmm4, xmm0
        unpcklps xmm4, xmm1
        psubd xmm4, xmm2
        pshufd xmm2, xmm3, 237
        punpckldq xmm4, xmm2
        movaps xmm2, xmm0
        shufps xmm2, xmm1, 221
        shufps xmm0, xmm1, 119
        movaps xmm1, xmm2
        paddd xmm1, xmm0
        shufps xmm0, xmm0, 232
        shufps xmm2, xmm2, 232
        psubd xmm2, xmm0
        pshufd xmm0, xmm1, 237
        punpckldq xmm2, xmm0
        movdqa xmm0, xmm2
        paddd xmm0, xmm4
        psubd xmm4, xmm2
        pshufd xmm1, xmm4, 177
        movd xmm2, edx
        pshufd xmm2, xmm2, 0
        pmuludq xmm4, xmm2
        pshufd xmm3, xmm4, 232
        pmuludq xmm1, xmm2
        pshufd xmm1, xmm1, 232
        punpckldq xmm1, xmm3
        pshufd xmm3, xmm0, 245
        pmuludq xmm0, xmm2
        pshufd xmm4, xmm0, 232
        pmuludq xmm3, xmm2
        pshufd xmm2, xmm3, 232
        punpckldq xmm2, xmm4
        punpckldq xmm3, xmm0
        punpckldq xmm3, xmm1
        punpckhdq xmm2, xmm1
        movd xmm0, eax
        psrad xmm2, xmm0
        psrad xmm3, xmm0
        movdqu dqword[rdi], xmm3
        movdqu dqword[rdi + 16], xmm2
        pop rbp
        ret
        align 16
avc_h264bsd_transform_qpDiv6:
        db 0,0,0,0,0,0,1,1,1,1,1,1,2,2,2,2,2,2,3,3,3,3,3,3,4,4,4,4,4,4,5,5,5,5,5,5,6,6,6,6,6,6,7,7,7,7,7,7,8,8,8,8
        align 16
avc_h264bsd_transform_levelScale:
        dd 10
        dd 13
        dd 16
        dd 11
        dd 14
        dd 18
        dd 13
        dd 16
        dd 20
        dd 14
        dd 18
        dd 23
        dd 16
        dd 20
        dd 25
        dd 18
        dd 23
        dd 29
        align 16
avc_h264bsd_transform_qpMod6:
        db 0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3,4,5,0,1,2,3
; Generated native x86-64 assembly.
h264bsdCountLeadingZeros:
        push rbp
        mov rbp, rsp
        lea ecx, [rsi - 1]
        push 1
        pop rdx
        shl edx, cl
        xor eax, eax
avc_h264bsd_util_LBB0_1:
        test edx, edx
        je avc_h264bsd_util_LBB0_4
        mov ecx, edx
        and ecx, edi
        jne avc_h264bsd_util_LBB0_4
        inc eax
        shr edx, 1
        jmp avc_h264bsd_util_LBB0_1
avc_h264bsd_util_LBB0_4:
        pop rbp
        ret
h264bsdRbspTrailingBits:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[rdi + 16]
        push 8
        pop rsi
        sub esi, ebx
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_util_LBB1_1
        push 7
        pop rdx
        sub edx, ebx
        lea rsi, [avc_h264bsd_util_stuffingTable]
        xor ecx, ecx
        cmp eax, dword[rsi + 4*rdx]
        setne cl
        jmp avc_h264bsd_util_LBB1_3
avc_h264bsd_util_LBB1_1:
        push 1
        pop rcx
avc_h264bsd_util_LBB1_3:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
h264bsdMoreRbspData:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[rdi + 20]
        shl ebx, 3
        xor eax, eax
        sub ebx, dword[rdi + 24]
        je avc_h264bsd_util_LBB2_4
        cmp ebx, 8
        jbe avc_h264bsd_util_LBB2_3
        push 1
        pop rax
        jmp avc_h264bsd_util_LBB2_4
avc_h264bsd_util_LBB2_3:
        call h264bsdShowBits32
        mov edx, eax
        mov ecx, ebx
        neg cl
        shr edx, cl
        dec bl
        push 1
        pop rsi
        mov ecx, ebx
        shl rsi, cl
        xor eax, eax
        cmp rsi, rdx
        setne al
avc_h264bsd_util_LBB2_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
h264bsdNextMbAddress:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov eax, dword[rdi + 4*rax]
        lea ecx, [rdx + 1]
        cmp esi, ecx
        cmova ecx, esi
avc_h264bsd_util_LBB3_1:
        inc edx
        cmp edx, esi
        jae avc_h264bsd_util_LBB3_2
        mov r8d, edx
        cmp dword[rdi + 4*r8], eax
        jne avc_h264bsd_util_LBB3_1
        jmp avc_h264bsd_util_LBB3_4
avc_h264bsd_util_LBB3_2:
        mov edx, ecx
avc_h264bsd_util_LBB3_4:
        xor eax, eax
        cmp edx, esi
        cmovne eax, edx
        pop rbp
        ret
h264bsdSetCurrImageMbPointers:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 8]
        mov eax, esi
        xor edx, edx
        div ecx
        imul ecx, dword[rdi + 12]
        sub esi, edx
        mov rax, qword[rdi]
        mov r8d, edx
        shl r8d, 4
        add r8, rax
        mov r9d, esi
        shl r9d, 8
        add r9, r8
        mov qword[rdi + 16], r9
        mov r8d, ecx
        shl r8d, 8
        shl esi, 6
        add rsi, rax
        add rsi, r8
        shl edx, 3
        add rdx, rsi
        mov qword[rdi + 24], rdx
        shl ecx, 6
        add rcx, rdx
        mov qword[rdi + 32], rcx
        pop rbp
        ret
        align 16
h264bsdQpC:
        dd 0
        dd 1
        dd 2
        dd 3
        dd 4
        dd 5
        dd 6
        dd 7
        dd 8
        dd 9
        dd 10
        dd 11
        dd 12
        dd 13
        dd 14
        dd 15
        dd 16
        dd 17
        dd 18
        dd 19
        dd 20
        dd 21
        dd 22
        dd 23
        dd 24
        dd 25
        dd 26
        dd 27
        dd 28
        dd 29
        dd 29
        dd 30
        dd 31
        dd 32
        dd 32
        dd 33
        dd 34
        dd 34
        dd 35
        dd 35
        dd 36
        dd 36
        dd 37
        dd 37
        dd 37
        dd 38
        dd 38
        dd 38
        dd 39
        dd 39
        dd 39
        dd 39
        align 16
avc_h264bsd_util_stuffingTable:
        dd 1
        dd 2
        dd 4
        dd 8
        dd 16
        dd 32
        dd 64
        dd 128
; Generated native x86-64 assembly.
h264bsdDecodeExpGolombUnsigned:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r15, rdi
        call h264bsdShowBits32
        test eax, eax
        js avc_h264bsd_vlc_LBB0_1
        mov r14d, eax
        cmp eax, 1073741824
        jb avc_h264bsd_vlc_LBB0_6
        push 3
        pop rsi
        mov rdi, r15
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_vlc_LBB0_4
        xor r12d, r12d
        bt r14d, 29
        mov r14d, 0
        adc r14d, 1
        jmp avc_h264bsd_vlc_LBB0_19
avc_h264bsd_vlc_LBB0_1:
        push 1
        pop rsi
        mov rdi, r15
        call h264bsdFlushBits
        xor r14d, r14d
        jmp avc_h264bsd_vlc_LBB0_18
avc_h264bsd_vlc_LBB0_6:
        cmp r14d, 536870912
        jb avc_h264bsd_vlc_LBB0_9
        push 5
        pop rsi
        mov rdi, r15
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_vlc_LBB0_4
        shr r14d, 27
        and r14d, 3
        add r14d, 3
        jmp avc_h264bsd_vlc_LBB0_18
avc_h264bsd_vlc_LBB0_9:
        cmp r14d, 268435456
        jb avc_h264bsd_vlc_LBB0_12
        push 7
        pop rsi
        mov rdi, r15
        call h264bsdFlushBits
        cmp eax, -1
        je avc_h264bsd_vlc_LBB0_4
        shr r14d, 25
        and r14d, 7
        add r14d, 7
        jmp avc_h264bsd_vlc_LBB0_18
avc_h264bsd_vlc_LBB0_12:
        push 28
        pop rsi
        mov edi, r14d
        call h264bsdCountLeadingZeros
        lea r12d, [rax + 4]
        cmp r12d, 32
        jne avc_h264bsd_vlc_LBB0_16
        and dword[rbx], 0
        push 32
        pop rsi
        mov rdi, r15
        call h264bsdFlushBits
        push 1
        pop r12
        mov rdi, r15
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, 1
        jne avc_h264bsd_vlc_LBB0_20
        mov rdi, r15
        call h264bsdShowBits32
        mov r13d, eax
        push 32
        pop rsi
        mov rdi, r15
        call h264bsdFlushBits
        cmp eax, -1
        setne al
        cmp r13d, 2
        setb cl
        test al, cl
        je avc_h264bsd_vlc_LBB0_20
        push -1
        pop r14
        mov r12d, r13d
        jmp avc_h264bsd_vlc_LBB0_19
avc_h264bsd_vlc_LBB0_16:
        add eax, 5
        mov rdi, r15
        mov esi, eax
        call h264bsdFlushBits
        mov rdi, r15
        mov esi, r12d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vlc_LBB0_4
        mov r14d, eax
        push -1
        pop rax
        mov ecx, r12d
        shl eax, cl
        not eax
        add r14d, eax
avc_h264bsd_vlc_LBB0_18:
        xor r12d, r12d
avc_h264bsd_vlc_LBB0_19:
        mov dword[rbx], r14d
        jmp avc_h264bsd_vlc_LBB0_20
avc_h264bsd_vlc_LBB0_4:
        push 1
        pop r12
avc_h264bsd_vlc_LBB0_20:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
h264bsdDecodeExpGolombSigned:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rsi
        lea r14, [rbp - 20]
        and dword[r14], 0
        mov rsi, r14
        call h264bsdDecodeExpGolombUnsigned
        mov ecx, dword[r14]
        cmp ecx, -1
        je avc_h264bsd_vlc_LBB1_1
        test eax, eax
        jne avc_h264bsd_vlc_LBB1_2
        lea eax, [rcx + 1]
        shr eax, 1
        mov edx, ecx
        shr edx, 1
        neg edx
        test cl, 1
        cmovne edx, eax
        jmp avc_h264bsd_vlc_LBB1_5
avc_h264bsd_vlc_LBB1_1:
        mov edx, -2147483648
        test eax, eax
        je avc_h264bsd_vlc_LBB1_2
avc_h264bsd_vlc_LBB1_5:
        mov dword[rbx], edx
        xor eax, eax
        jmp avc_h264bsd_vlc_LBB1_6
avc_h264bsd_vlc_LBB1_2:
        push 1
        pop rax
avc_h264bsd_vlc_LBB1_6:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
h264bsdDecodeExpGolombMapped:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov r14d, edx
        mov rbx, rsi
        lea rsi, [rbp - 20]
        call h264bsdDecodeExpGolombUnsigned
        mov ecx, eax
        push 1
        pop rax
        test ecx, ecx
        jne avc_h264bsd_vlc_LBB2_3
        mov ecx, dword[rbp - 20]
        cmp rcx, 47
        ja avc_h264bsd_vlc_LBB2_3
        test r14d, r14d
        lea rax, [avc_h264bsd_vlc_codedBlockPatternInter]
        lea rdx, [avc_h264bsd_vlc_codedBlockPatternIntra4x4]
        cmove rdx, rax
        movzx eax, byte[rdx + rcx]
        mov dword[rbx], eax
        xor eax, eax
avc_h264bsd_vlc_LBB2_3:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
h264bsdDecodeExpGolombTruncated:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        test edx, edx
        je avc_h264bsd_vlc_LBB3_1
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp h264bsdDecodeExpGolombUnsigned
avc_h264bsd_vlc_LBB3_1:
        push 1
        pop r14
        mov esi, r14d
        call h264bsdGetBits
        mov dword[rbx], eax
        cmp eax, -1
        je avc_h264bsd_vlc_LBB3_3
        xor eax, 1
        mov dword[rbx], eax
        xor r14d, r14d
avc_h264bsd_vlc_LBB3_3:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
avc_h264bsd_vlc_codedBlockPatternIntra4x4:
        db 47,31,15,0,23,27,29,30,7,11,13,14,39,43,45,46,16,3,5,10,12,19,21,26,28,35,37,42,44,1,2,4,8,17,18,20,24,6,9,22,25,32,33,34,36,40,38,41
        align 16
avc_h264bsd_vlc_codedBlockPatternInter:
        db 0,16,1,2,4,8,32,3,5,10,12,15,47,7,11,13,14,6,9,31,35,37,42,44,33,34,36,40,39,43,45,46,17,18,20,24,19,21,26,28,23,27,29,30,22,25,38,41
; Generated native x86-64 assembly.
        align 16
avc_h264bsd_vui_LCPI0_0:
        dd 24
        dd 24
        dd 24
        dd 24
avc_h264bsd_vui_LCPI0_1:
        dd 1
        dd 2
        dd 1
        dd 16
h264bsdDecodeVuiParameters:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov edx, 952
        mov rdi, rsi
        xor esi, esi
        call memset
        push 1
        pop r15
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx], ecx
        jne avc_h264bsd_vui_LBB0_7
        push 8
        pop rsi
        mov rdi, r14
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        mov dword[rbx + 4], eax
        cmp eax, 255
        jne avc_h264bsd_vui_LBB0_7
        push 16
        pop rsi
        mov rdi, r14
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        mov dword[rbx + 8], eax
        push 16
        pop rsi
        mov rdi, r14
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        mov dword[rbx + 12], eax
avc_h264bsd_vui_LBB0_7:
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 16], ecx
        jne avc_h264bsd_vui_LBB0_11
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 20], ecx
avc_h264bsd_vui_LBB0_11:
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 24], ecx
        jne avc_h264bsd_vui_LBB0_20
        push 3
        pop rsi
        mov rdi, r14
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        mov dword[rbx + 28], eax
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 32], ecx
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 36], ecx
        jne avc_h264bsd_vui_LBB0_21
        push 8
        pop rsi
        mov rdi, r14
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        mov dword[rbx + 40], eax
        push 8
        pop rsi
        mov rdi, r14
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        mov dword[rbx + 44], eax
        push 8
        pop rsi
        mov rdi, r14
        call h264bsdGetBits
        cmp eax, -1
        jne avc_h264bsd_vui_LBB0_22
        jmp avc_h264bsd_vui_LBB0_63
avc_h264bsd_vui_LBB0_20:
        mov dword[rbx + 28], 5
avc_h264bsd_vui_LBB0_21:
        mov rax, 8589934594
        mov qword[rbx + 40], rax
        push 2
        pop rax
avc_h264bsd_vui_LBB0_22:
        mov dword[rbx + 48], eax
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 52], ecx
        jne avc_h264bsd_vui_LBB0_29
        lea r12, [rbx + 56]
        mov rdi, r14
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_vui_LBB0_26
avc_h264bsd_vui_LBB0_25:
        mov r15d, eax
        jmp avc_h264bsd_vui_LBB0_63
avc_h264bsd_vui_LBB0_26:
        cmp dword[r12], 5
        ja avc_h264bsd_vui_LBB0_63
        lea r12, [rbx + 60]
        mov rdi, r14
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        cmp dword[r12], 5
        ja avc_h264bsd_vui_LBB0_63
avc_h264bsd_vui_LBB0_29:
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 64], ecx
        jne avc_h264bsd_vui_LBB0_35
        mov rdi, r14
        call h264bsdShowBits32
        mov r12d, eax
        push 32
        pop rsi
        mov rdi, r14
        call h264bsdFlushBits
        cmp eax, -1
        sete al
        test r12d, r12d
        sete cl
        or cl, al
        jne avc_h264bsd_vui_LBB0_63
        mov dword[rbx + 68], r12d
        mov rdi, r14
        call h264bsdShowBits32
        mov r12d, eax
        push 32
        pop rsi
        mov rdi, r14
        call h264bsdFlushBits
        cmp eax, -1
        sete al
        test r12d, r12d
        sete cl
        or cl, al
        jne avc_h264bsd_vui_LBB0_63
        mov dword[rbx + 72], r12d
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 76], ecx
avc_h264bsd_vui_LBB0_35:
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 80], ecx
        jne avc_h264bsd_vui_LBB0_38
        lea rsi, [rbx + 84]
        mov rdi, r14
        call avc_h264bsd_vui_DecodeHrdParameters
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        jmp avc_h264bsd_vui_LBB0_39
avc_h264bsd_vui_LBB0_38:
        mov dword[rbx + 84], 1
        mov eax, 288000001
        mov dword[rbx + 96], eax
        mov dword[rbx + 224], eax
        movaps xmm0, dqword[avc_h264bsd_vui_LCPI0_0]
        movups dqword[rbx + 480], xmm0
avc_h264bsd_vui_LBB0_39:
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 496], ecx
        jne avc_h264bsd_vui_LBB0_42
        lea rsi, [rbx + 500]
        mov rdi, r14
        call avc_h264bsd_vui_DecodeHrdParameters
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        jmp avc_h264bsd_vui_LBB0_43
avc_h264bsd_vui_LBB0_42:
        mov dword[rbx + 500], 1
        mov eax, 240000001
        mov dword[rbx + 512], eax
        mov dword[rbx + 640], eax
        movaps xmm0, dqword[avc_h264bsd_vui_LCPI0_0]
        movups dqword[rbx + 896], xmm0
avc_h264bsd_vui_LBB0_43:
        cmp dword[rbx + 80], 0
        jne avc_h264bsd_vui_LBB0_45
        cmp dword[rbx + 496], 0
        je avc_h264bsd_vui_LBB0_47
avc_h264bsd_vui_LBB0_45:
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 912], ecx
avc_h264bsd_vui_LBB0_47:
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 916], ecx
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 920], ecx
        jne avc_h264bsd_vui_LBB0_61
        mov rdi, r14
        mov esi, r15d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB0_63
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[rbx + 924], ecx
        lea r12, [rbx + 928]
        mov rdi, r14
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        cmp dword[r12], 16
        ja avc_h264bsd_vui_LBB0_63
        lea r12, [rbx + 932]
        mov rdi, r14
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        cmp dword[r12], 16
        ja avc_h264bsd_vui_LBB0_63
        lea r12, [rbx + 936]
        mov rdi, r14
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        cmp dword[r12], 16
        ja avc_h264bsd_vui_LBB0_63
        lea r12, [rbx + 940]
        mov rdi, r14
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        cmp dword[r12], 16
        ja avc_h264bsd_vui_LBB0_63
        lea rsi, [rbx + 944]
        mov rdi, r14
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        add rbx, 948
        mov rdi, r14
        mov rsi, rbx
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_vui_LBB0_25
        jmp avc_h264bsd_vui_LBB0_62
avc_h264bsd_vui_LBB0_61:
        movaps xmm0, dqword[avc_h264bsd_vui_LCPI0_1]
        movups dqword[rbx + 924], xmm0
        mov rax, 68719476752
        mov qword[rbx + 940], rax
        mov dword[rbx + 948], 16
avc_h264bsd_vui_LBB0_62:
        xor r15d, r15d
avc_h264bsd_vui_LBB0_63:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
avc_h264bsd_vui_DecodeHrdParameters:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        je avc_h264bsd_vui_LBB1_2
avc_h264bsd_vui_LBB1_1:
        mov r13d, eax
        jmp avc_h264bsd_vui_LBB1_19
avc_h264bsd_vui_LBB1_2:
        mov eax, dword[r14]
        inc eax
        mov dword[r14], eax
        push 1
        pop r13
        cmp eax, 32
        ja avc_h264bsd_vui_LBB1_19
        push 4
        pop rsi
        mov rdi, r15
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_19
        mov dword[r14 + 4], eax
        push 4
        pop rsi
        mov rdi, r15
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_19
        mov dword[r14 + 8], eax
        lea rcx, [r14 + 140]
        xor ebx, ebx
avc_h264bsd_vui_LBB1_6:
        mov eax, dword[r14]
        cmp rbx, rax
        jae avc_h264bsd_vui_LBB1_14
        mov rdi, r15
        mov r12, rcx
        lea r13, [rcx - 128]
        mov rsi, r13
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        jne avc_h264bsd_vui_LBB1_1
        mov eax, dword[r13]
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_9
        inc eax
        mov cl, byte[r14 + 4]
        add cl, 6
        shl eax, cl
        mov dword[r12 - 128], eax
        mov rdi, r15
        mov rsi, r12
        call h264bsdDecodeExpGolombUnsigned
        test eax, eax
        push 1
        pop r13
        jne avc_h264bsd_vui_LBB1_1
        mov eax, dword[r12]
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_19
        inc eax
        mov cl, byte[r14 + 8]
        add cl, 4
        shl eax, cl
        mov dword[r12], eax
        mov rdi, r15
        mov esi, r13d
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_19
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[r12 + 128], ecx
        inc rbx
        add r12, 4
        mov rcx, r12
        jmp avc_h264bsd_vui_LBB1_6
avc_h264bsd_vui_LBB1_14:
        push 5
        pop rsi
        mov rdi, r15
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_19
        inc eax
        mov dword[r14 + 396], eax
        push 5
        pop rsi
        mov rdi, r15
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_19
        inc eax
        mov dword[r14 + 400], eax
        push 5
        pop rsi
        mov rdi, r15
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_19
        inc eax
        mov dword[r14 + 404], eax
        push 5
        pop rsi
        mov rdi, r15
        call h264bsdGetBits
        cmp eax, -1
        je avc_h264bsd_vui_LBB1_19
        mov dword[r14 + 408], eax
        xor r13d, r13d
        jmp avc_h264bsd_vui_LBB1_19
avc_h264bsd_vui_LBB1_9:
        push 1
        pop r13
avc_h264bsd_vui_LBB1_19:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
