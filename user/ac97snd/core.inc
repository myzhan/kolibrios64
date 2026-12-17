; Generated native x86-64 assembly.
mp3dec_init:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 6152], 0
        pop rbp
        ret
        align 4
ac97snd_LCPI1_0:
        dd 0x45000000
ac97snd_LCPI1_2:
        dd 0x3e638e39
ac97snd_LCPI1_3:
        dd 0x3faaaaab
ac97snd_LCPI1_4:
        dd 0x3f800000
        align 16
ac97snd_LCPI1_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
ac97snd_LCPI1_5:
        dd 0x43800000
        dd 0x41800000
ac97snd_LCPI1_6:
        dd 0x3fb504f3
        dd 0x3f800000
mp3dec_decode_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1112
        mov qword[rbp - 192], r8
        mov qword[rbp - 200], rcx
        mov r15d, edx
        mov r12, rsi
        mov r14, rdi
        cmp edx, 5
        mov qword[rbp - 80], rdi
        jl ac97snd_LBB1_8
        cmp byte[r14 + 6152], -1
        je ac97snd_LBB1_2
ac97snd_LBB1_8:
        push 8
        pop r13
        mov edx, 6668
        mov rdi, r14
        xor esi, esi
        call memset
        lea eax, [r15 - 4]
        movsxd rcx, r15d
        mov qword[rbp - 184], rcx
        test eax, eax
        mov ecx, 0
        mov dword[rbp - 72], eax
        cmovg ecx, eax
        mov qword[rbp - 152], rcx
        xor ebx, ebx
        mov qword[rbp - 176], r12
        mov qword[rbp - 64], r15
ac97snd_LBB1_9:
        cmp rbx, qword[rbp - 152]
        je ac97snd_LBB1_10
        mov rdi, r12
        call hdr_valid
        test eax, eax
        je ac97snd_LBB1_42
        mov qword[rbp - 88], rbx
        mov rax, qword[rbp - 80]
        mov esi, dword[rax + 6148]
        mov rdi, r12
        call hdr_frame_bytes
        mov ebx, eax
        mov rdi, r12
        call hdr_padding
        mov esi, ebx
        add eax, ebx
        mov qword[rbp - 56], rax
        mov dword[rbp - 120], r13d
        mov r14d, r13d
        push 4
        pop r13
ac97snd_LBB1_13:
        test esi, esi
        jne ac97snd_LBB1_22
        cmp r13, 2303
        ja ac97snd_LBB1_22
        cmp dword[rbp - 72], r14d
        jle ac97snd_LBB1_32
        lea r15, [r12 + r13]
        mov rdi, r12
        mov rsi, r15
        call hdr_compare
        xor esi, esi
        test eax, eax
        je ac97snd_LBB1_21
        mov rdi, r12
        call hdr_padding
        mov ebx, eax
        mov rdi, r15
        call hdr_padding
        mov ecx, eax
        sub ecx, ebx
        add ecx, r14d
        add ecx, 4
        cmp ecx, dword[rbp - 64]
        jle ac97snd_LBB1_19
        xor esi, esi
        jmp ac97snd_LBB1_21
ac97snd_LBB1_19:
        add eax, r13d
        sub eax, ebx
        add r15, rax
        mov rdi, r12
        mov rsi, r15
        call hdr_compare
        test eax, eax
        mov esi, 0
        je ac97snd_LBB1_21
        neg ebx
        add rbx, r13
        mov rax, qword[rbp - 80]
        mov dword[rax + 6148], ebx
        mov esi, ebx
        mov eax, r13d
        mov qword[rbp - 56], rax
ac97snd_LBB1_21:
        inc r13
        add r14d, 2
        jmp ac97snd_LBB1_13
ac97snd_LBB1_22:
        test esi, esi
        je ac97snd_LBB1_32
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 56]
        add eax, ecx
        mov dword[rbp - 112], eax
        cmp eax, dword[rbp - 64]
        jg ac97snd_LBB1_32
        mov rax, qword[rbp - 184]
        sub rax, qword[rbp - 88]
        mov qword[rbp - 104], rax
        xor r15d, r15d
        xor r13d, r13d
ac97snd_LBB1_25:
        cmp r15d, -10
        je ac97snd_LBB1_26
        movsxd r13, r13d
        lea rbx, [r12 + r13]
        mov rdi, rbx
        mov r14d, esi
        call hdr_frame_bytes
        mov dword[rbp - 48], eax
        mov rdi, rbx
        call hdr_padding
        add r13d, dword[rbp - 48]
        lea ecx, [rax + r13]
        add ecx, 4
        movsxd rcx, ecx
        cmp qword[rbp - 104], rcx
        jl ac97snd_LBB1_30
        add r13d, eax
        movsxd rsi, r13d
        add rsi, r12
        mov rdi, r12
        call hdr_compare
        test eax, eax
        je ac97snd_LBB1_32
        mov esi, r14d
        dec r15d
        jmp ac97snd_LBB1_25
ac97snd_LBB1_30:
        test r15d, r15d
        jne ac97snd_LBB1_31
ac97snd_LBB1_32:
        mov rbx, qword[rbp - 88]
        test rbx, rbx
        mov r15, qword[rbp - 64]
        jne ac97snd_LBB1_41
        cmp dword[rbp - 56], r15d
        je ac97snd_LBB1_34
ac97snd_LBB1_41:
        mov rax, qword[rbp - 80]
        and dword[rax + 6148], 0
        mov r13d, dword[rbp - 120]
ac97snd_LBB1_42:
        inc rbx
        inc r12
        inc r13d
        jmp ac97snd_LBB1_9
ac97snd_LBB1_26:
        mov r12, qword[rbp - 176]
        mov r15, qword[rbp - 64]
        mov rbx, qword[rbp - 88]
        mov r13, qword[rbp - 56]
        mov eax, dword[rbp - 112]
        jmp ac97snd_LBB1_36
ac97snd_LBB1_10:
        mov ebx, r15d
        xor r13d, r13d
        jmp ac97snd_LBB1_35
ac97snd_LBB1_2:
        lea rdi, [r14 + 6152]
        mov rsi, r12
        call hdr_compare
        test eax, eax
        je ac97snd_LBB1_8
        mov esi, dword[r14 + 6148]
        mov rdi, r12
        call hdr_frame_bytes
        mov ebx, eax
        mov rdi, r12
        call hdr_padding
        mov r13d, eax
        add r13d, ebx
        xor ebx, ebx
        cmp r13d, r15d
        jne ac97snd_LBB1_5
        mov r13d, r15d
        jmp ac97snd_LBB1_38
ac97snd_LBB1_34:
        xor ebx, ebx
        mov r13d, r15d
ac97snd_LBB1_35:
        lea eax, [rbx + r13]
        mov r12, qword[rbp - 176]
ac97snd_LBB1_36:
        test r13d, r13d
        je ac97snd_LBB1_43
        cmp eax, r15d
        jg ac97snd_LBB1_43
ac97snd_LBB1_38:
        mov r14, qword[rbp - 80]
ac97snd_LBB1_39:
        movsxd rbx, ebx
        lea r15, [r12 + rbx]
        lea rdi, [r14 + 6152]
        push 4
        pop rdx
        mov qword[rbp - 216], rdi
        mov rsi, r15
        call memcpy
        lea eax, [rbx + r13]
        mov r14, qword[rbp - 192]
        mov dword[r14], eax
        mov dword[r14 + 4], ebx
        xor eax, eax
        cmp byte[r12 + rbx + 3], -64
        adc eax, 1
        mov dword[r14 + 8], eax
        mov rdi, r15
        call hdr_sample_rate_hz
        mov dword[r14 + 12], eax
        movzx ebx, byte[r12 + rbx + 1]
        shr ebx, 1
        and ebx, 3
        push 4
        pop rax
        sub eax, ebx
        mov dword[r14 + 16], eax
        mov rdi, r15
        call hdr_bitrate_kbps
        mov dword[r14 + 20], eax
        cmp qword[rbp - 200], 0
        je ac97snd_LBB1_40
        lea rax, [r15 + 4]
        mov qword[rbp - 144], rax
        and dword[rbp - 136], 0
        lea eax, [8*r13 - 32]
        mov dword[rbp - 132], eax
        movzx r12d, byte[r15 + 1]
        test r12b, 1
        mov qword[rbp - 168], r15
        jne ac97snd_LBB1_46
        lea rdi, [rbp - 144]
        push 16
        pop rsi
        call get_bits
        mov r15, qword[rbp - 168]
ac97snd_LBB1_46:
        cmp bl, 1
        jne ac97snd_LBB1_246
        movzx eax, byte[r15 + 2]
        shr eax, 2
        and eax, 3
        mov ecx, r12d
        shr ecx, 3
        and ecx, 1
        bt r12d, 4
        adc ecx, 0
        lea r14d, [rcx + 2*rcx]
        add r14d, eax
        cmp r14d, 1
        adc r14d, -1
        mov eax, r12d
        xor r12d, r12d
        cmp byte[r15 + 3], -64
        mov ecx, 0
        adc ecx, 1
        mov qword[rbp - 72], rcx
        test al, 8
        jne ac97snd_LBB1_48
        mov rbx, qword[rbp - 72]
        mov esi, ebx
        or esi, 8
        lea rdi, [rbp - 144]
        call get_bits
        mov ecx, ebx
        shr eax, cl
        mov qword[rbp - 120], rax
        jmp ac97snd_LBB1_50
ac97snd_LBB1_43:
        mov rax, qword[rbp - 192]
        mov dword[rax], ebx
        jmp ac97snd_LBB1_311
ac97snd_LBB1_40:
        mov rdi, r15
        add rsp, 1112
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp hdr_frame_samples
ac97snd_LBB1_246:
        push 32
        pop r13
        movzx ebx, byte[r15 + 3]
        mov eax, ebx
        shr ebx, 6
        cmp ebx, 3
        je ac97snd_LBB1_247
        cmp ebx, 1
        jne ac97snd_LBB1_250
        shr eax, 2
        and eax, 12
        add eax, 4
        mov dword[rbp - 48], eax
        jmp ac97snd_LBB1_251
ac97snd_LBB1_48:
        mov r12, qword[rbp - 72]
        lea r15d, [r12 + r12]
        lea rbx, [rbp - 144]
        push 9
        pop rsi
        mov rdi, rbx
        call get_bits
        mov qword[rbp - 120], rax
        lea esi, [2*r12 + 7]
        mov rdi, rbx
        call get_bits
        mov r12d, eax
        mov eax, r15d
        mov qword[rbp - 72], rax
ac97snd_LBB1_50:
        movsxd rax, r14d
        imul rcx, rax, 23
        lea rdx, [L3_read_side_info.g_scf_long]
        add rdx, rcx
        mov qword[rbp - 56], rdx
        imul rax, rax, 40
        lea rcx, [L3_read_side_info.g_scf_mixed]
        add rcx, rax
        mov qword[rbp - 104], rcx
        lea rcx, [L3_read_side_info.g_scf_short]
        add rcx, rax
        mov qword[rbp - 88], rcx
        mov dword[rbp - 64], 0
        lea r14, [mp3dec_decode_frame.scratch+2863]
        lea r15, [rbp - 144]
        mov r13d, 65535
        mov ebx, r12d
        mov rax, qword[rbp - 168]
ac97snd_LBB1_51:
        shl ebx, 4
        cmp byte[rax + 3], -64
        cmovb ebx, r12d
        mov rdi, r15
        push 12
        pop rsi
        call get_bits
        mov dword[rbp - 48], eax
        mov word[r14 - 23], ax
        mov rdi, r15
        push 9
        pop rsi
        call get_bits
        mov word[r14 - 21], ax
        and eax, r13d
        cmp eax, 288
        mov r12d, 65535
        ja ac97snd_LBB1_310
        mov rdi, r15
        push 8
        pop rsi
        call get_bits
        mov byte[r14 - 17], al
        xor eax, eax
        mov rcx, qword[rbp - 168]
        test byte[rcx + 1], 8
        sete al
        lea esi, [rax + 4*rax]
        add esi, 4
        mov rdi, r15
        call get_bits
        mov word[r14 - 19], ax
        mov rax, qword[rbp - 56]
        mov qword[r14 - 31], rax
        mov word[r14 - 14], 22
        mov rdi, r15
        push 1
        pop rsi
        call get_bits
        test eax, eax
        je ac97snd_LBB1_60
        mov rdi, r15
        push 2
        pop rsi
        call get_bits
        mov byte[r14 - 16], al
        test al, al
        je ac97snd_LBB1_310
        mov rdi, r15
        push 1
        pop rsi
        call get_bits
        mov byte[r14 - 15], al
        mov word[r14 - 9], -249
        cmp byte[r14 - 16], 2
        jne ac97snd_LBB1_59
        test al, al
        je ac97snd_LBB1_56
        mov rax, qword[rbp - 104]
        mov qword[r14 - 31], rax
        mov rax, qword[rbp - 168]
        mov al, byte[rax + 1]
        and al, 8
        shr al, 2
        add al, 6
        mov cl, 30
        jmp ac97snd_LBB1_58
ac97snd_LBB1_60:
        and word[r14 - 16], 0
        mov rdi, r15
        push 15
        pop rsi
        call get_bits
        mov r13d, eax
        mov rdi, r15
        push 4
        pop rsi
        call get_bits
        mov byte[r14 - 9], al
        mov rdi, r15
        push 3
        pop rsi
        call get_bits
        mov byte[r14 - 8], al
        mov byte[r14 - 7], -1
        jmp ac97snd_LBB1_61
ac97snd_LBB1_56:
        mov byte[r14 - 9], 8
        mov rax, qword[rbp - 88]
        mov qword[r14 - 31], rax
        mov cl, 39
        xor eax, eax
ac97snd_LBB1_58:
        and ebx, 3855
        mov byte[r14 - 14], al
        mov byte[r14 - 13], cl
ac97snd_LBB1_59:
        mov rdi, r15
        push 10
        pop rsi
        call get_bits
        mov r12, r15
        mov r13d, eax
        shl r13d, 5
        mov rdi, r15
        push 3
        pop r15
        mov esi, r15d
        call get_bits
        mov byte[r14 - 6], al
        mov rdi, r12
        mov esi, r15d
        call get_bits
        mov byte[r14 - 5], al
        mov rdi, r12
        mov esi, r15d
        call get_bits
        mov byte[r14 - 4], al
        mov r12d, 65535
ac97snd_LBB1_61:
        mov eax, r13d
        shr eax, 10
        mov byte[r14 - 12], al
        mov eax, r13d
        shr eax, 5
        and al, 31
        mov byte[r14 - 11], al
        and r13b, 31
        mov byte[r14 - 10], r13b
        mov rax, qword[rbp - 168]
        test byte[rax + 1], 8
        jne ac97snd_LBB1_62
        xor eax, eax
        cmp word[r14 - 19], 500
        setae al
        push 1
        pop r13
        mov ecx, dword[rbp - 64]
        lea r15, [rbp - 144]
        jmp ac97snd_LBB1_64
ac97snd_LBB1_62:
        lea r15, [rbp - 144]
        mov rdi, r15
        push 1
        pop r13
        mov esi, r13d
        call get_bits
        mov ecx, dword[rbp - 64]
ac97snd_LBB1_64:
        mov edx, dword[rbp - 48]
        and edx, r12d
        add ecx, edx
        mov dword[rbp - 64], ecx
        mov byte[r14 - 3], al
        mov rdi, r15
        mov esi, r13d
        call get_bits
        mov byte[r14 - 2], al
        mov rdi, r15
        mov esi, r13d
        call get_bits
        mov byte[r14 - 1], al
        mov eax, ebx
        shr eax, 12
        and al, 15
        mov byte[r14], al
        shl ebx, 4
        add r14, 32
        mov r13d, 65535
        mov r12d, ebx
        mov rax, qword[rbp - 72]
        dec eax
        mov qword[rbp - 72], rax
        mov rax, qword[rbp - 168]
        jne ac97snd_LBB1_51
        mov r13d, dword[rbp - 136]
        mov r14d, dword[rbp - 132]
        mov edx, dword[rbp - 64]
        add edx, r13d
        mov rcx, qword[rbp - 120]
        lea eax, [r14 + 8*rcx]
        cmp edx, eax
        setg al
        test ecx, ecx
        sets cl
        sub r14d, r13d
        setl dl
        or dl, cl
        or dl, al
        jne ac97snd_LBB1_310
        mov rdx, qword[rbp - 80]
        mov eax, dword[rdx + 6144]
        mov ecx, eax
        mov r15, qword[rbp - 120]
        sub ecx, r15d
        cmovge eax, r15d
        xor r12d, r12d
        test ecx, ecx
        cmovle ecx, r12d
        lea rsi, [rdx + rcx]
        add rsi, 6156
        shr r14d, 3
        movsxd rbx, eax
        lea rdi, [mp3dec_decode_frame.scratch+16]
        mov rdx, rbx
        call memcpy
        lea rax, [mp3dec_decode_frame.scratch]
        lea rdi, [rbx + rax]
        add rdi, 16
        mov eax, r13d
        cdq
        push 8
        pop rcx
        idiv ecx
        movsxd rsi, eax
        add rsi, qword[rbp - 144]
        mov rdx, r14
        call memcpy
        lea rax, [mp3dec_decode_frame.scratch+16]
        mov qword[mp3dec_decode_frame.scratch], rax
        and dword[mp3dec_decode_frame.scratch+8], 0
        add ebx, r14d
        shl ebx, 3
        mov dword[mp3dec_decode_frame.scratch+12], ebx
        mov dword[rbp - 156], 0
        mov rax, qword[rbp - 80]
        cmp dword[rax + 6144], r15d
        setge byte[rbp - 89]
        jl ac97snd_LBB1_242
        mov rax, qword[rbp - 80]
        add rax, 2304
        mov qword[rbp - 232], rax
        lea r13, [L3_decode_scalefactors.g_mod]
        xor ecx, ecx
        push 1
        pop r15
        push 3
        pop r12
ac97snd_LBB1_68:
        mov rax, qword[rbp - 168]
        mov al, byte[rax + 1]
        and al, 8
        cmp al, 1
        push 2
        pop rax
        sbb eax, 0
        cmp ecx, eax
        jae ac97snd_LBB1_241
        mov edx, 4608
        lea rdi, [mp3dec_decode_frame.scratch+2960]
        xor esi, esi
        mov ebx, ecx
        call memset
        movss xmm4, dword[ac97snd_LCPI1_4]
        mov rax, qword[rbp - 192]
        mov edx, dword[rax + 8]
        mov eax, edx
        mov dword[rbp - 220], ebx
        imul eax, ebx
        cdqe
        shl rax, 5
        lea rcx, [mp3dec_decode_frame.scratch]
        add rax, rcx
        add rax, 2832
        mov qword[rbp - 112], rax
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        mov qword[rbp - 208], rdx
        xor esi, esi
ac97snd_LBB1_70:
        cmp rsi, qword[rbp - 208]
        je ac97snd_LBB1_174
        movsxd rax, dword[mp3dec_decode_frame.scratch+8]
        mov qword[rbp - 176], rax
        mov rax, rsi
        shl rax, 5
        xor ecx, ecx
        mov rdx, qword[rbp - 112]
        cmp byte[rdx + rax + 17], 0
        lea r8, [rdx + rax]
        sete cl
        cmp byte[rdx + rax + 18], 1
        movzx edi, word[rdx + rax + 8]
        sbb rcx, -1
        imul r11, rcx, 28
        lea rcx, [L3_decode_scalefactors.g_scf_partitions]
        add r11, rcx
        movzx eax, byte[rdx + rax + 29]
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 80]
        test byte[rax + 6153], 8
        mov qword[rbp - 152], r8
        mov qword[rbp - 184], rsi
        jne ac97snd_LBB1_72
        mov al, byte[rax + 6155]
        and al, 16
        shr al, 4
        test rsi, rsi
        setne cl
        and cl, al
        movzx esi, word[r8 + 12]
        shr esi, cl
        test cl, cl
        mov ecx, 0
        push 12
        pop rax
        cmovne ecx, eax
ac97snd_LBB1_74:
        test esi, esi
        js ac97snd_LBB1_79
        mov r8d, r15d
        mov r9d, r12d
ac97snd_LBB1_76:
        test r9d, r9d
        js ac97snd_LBB1_78
        mov eax, esi
        xor edx, edx
        div r8d
        lea edx, [rcx + r9]
        movzx r10d, byte[rdx + r13]
        xor edx, edx
        div r10d
        mov eax, r9d
        mov byte[rbp + rax - 124], dl
        imul r8d, r10d
        dec r9d
        jmp ac97snd_LBB1_76
ac97snd_LBB1_78:
        sub esi, r8d
        add ecx, 4
        jmp ac97snd_LBB1_74
ac97snd_LBB1_72:
        movzx edx, byte[r8 + 31]
        movzx eax, word[r8 + 12]
        lea rcx, [L3_decode_scalefactors.g_scfc_decode]
        mov al, byte[rax + rcx]
        mov ecx, eax
        shr cl, 2
        mov byte[rbp - 124], cl
        mov byte[rbp - 123], cl
        and al, 3
        mov byte[rbp - 122], al
        mov byte[rbp - 121], al
        jmp ac97snd_LBB1_80
ac97snd_LBB1_79:
        mov eax, ecx
        add r11, rax
        push -16
        pop rdx
ac97snd_LBB1_80:
        add qword[rbp - 176], rdi
        imul rax, qword[rbp - 184], 39
        lea rcx, [mp3dec_decode_frame.scratch]
        lea r15, [rax + rcx]
        add r15, 16176
        mov rax, qword[rbp - 104]
        inc eax
        mov dword[rbp - 88], eax
        xor ecx, ecx
        lea rbx, [rbp - 1152]
        lea r12, [g_pow43]
        mov qword[rbp - 56], r11
ac97snd_LBB1_81:
        cmp rcx, 4
        je ac97snd_LBB1_91
        movzx r13d, byte[r11 + rcx]
        test r13, r13
        je ac97snd_LBB1_91
        test dl, 8
        mov qword[rbp - 64], rcx
        jne ac97snd_LBB1_84
        mov qword[rbp - 72], r15
        movzx r15d, byte[rbp + rcx - 124]
        test r15d, r15d
        je ac97snd_LBB1_86
        mov r14, rbx
        push -1
        pop rax
        mov ebx, eax
        mov ecx, r15d
        shl ebx, cl
        not ebx
        mov dword[rbp - 48], edx
        test edx, edx
        cmovns ebx, eax
        xor r12d, r12d
ac97snd_LBB1_88:
        cmp r13, r12
        je ac97snd_LBB1_89
        lea rdi, [mp3dec_decode_frame.scratch]
        mov esi, r15d
        call get_bits
        cmp eax, ebx
        mov byte[r14 + r12], al
        mov ecx, 255
        cmove eax, ecx
        mov rcx, qword[rbp - 72]
        mov byte[rcx + r12], al
        inc r12
        jmp ac97snd_LBB1_88
ac97snd_LBB1_84:
        mov rdi, rbx
        mov rsi, r15
        mov dword[rbp - 48], edx
        mov rdx, r13
        mov r14, r11
        call memcpy
        mov edx, dword[rbp - 48]
        mov r11, r14
        jmp ac97snd_LBB1_90
ac97snd_LBB1_89:
        lea r12, [g_pow43]
        mov r11, qword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov r15, qword[rbp - 72]
        mov rbx, r14
        jmp ac97snd_LBB1_90
ac97snd_LBB1_86:
        mov rdi, rbx
        xor esi, esi
        mov r14d, edx
        mov rdx, r13
        call memset
        mov r15, qword[rbp - 72]
        mov rdi, r15
        xor esi, esi
        mov rdx, r13
        call memset
        mov edx, r14d
        mov r11, qword[rbp - 56]
ac97snd_LBB1_90:
        add r15, r13
        add rbx, r13
        mov rcx, qword[rbp - 64]
        inc rcx
        add edx, edx
        jmp ac97snd_LBB1_81
ac97snd_LBB1_91:
        mov rdx, qword[rbp - 104]
        mov byte[rbx + 2], 0
        and word[rbx], 0
        mov r14, qword[rbp - 152]
        movzx ebx, byte[r14 + 18]
        test rbx, rbx
        je ac97snd_LBB1_95
        movzx eax, byte[r14 + 25]
        mov cl, 2
        sub cl, dl
        shl eax, cl
        movzx edx, byte[r14 + 26]
        shl edx, cl
        movzx esi, byte[r14 + 17]
        lea rdi, [rbp - 1150]
        add rsi, rdi
        movzx edi, byte[r14 + 27]
        shl edi, cl
        xor ecx, ecx
        mov r13d, dword[rbp - 88]
ac97snd_LBB1_93:
        cmp rcx, rbx
        jae ac97snd_LBB1_99
        add byte[rsi + rcx - 2], al
        add byte[rsi + rcx - 1], dl
        add byte[rsi + rcx], dil
        add rcx, 3
        jmp ac97snd_LBB1_93
ac97snd_LBB1_95:
        cmp byte[r14 + 28], 0
        lea rdx, [L3_decode_scalefactors.g_preamp]
        mov r13d, dword[rbp - 88]
        je ac97snd_LBB1_99
        xor eax, eax
ac97snd_LBB1_97:
        cmp rax, 10
        je ac97snd_LBB1_99
        mov cl, byte[rax + rdx]
        add byte[rbp + rax - 1141], cl
        inc rax
        jmp ac97snd_LBB1_97
ac97snd_LBB1_99:
        movzx eax, byte[r14 + 14]
        mov rcx, qword[rbp - 80]
        mov cl, byte[rcx + 6155]
        and cl, -32
        xor edi, edi
        cmp cl, 96
        sete dil
        add edi, edi
        sub edi, eax
        add edi, 258
        movss xmm0, dword[ac97snd_LCPI1_0]
        call L3_ldexp_q2
        movss dword[rbp - 72], xmm0
        movzx r15d, byte[r14 + 17]
        add r15, rbx
        xor ebx, ebx
ac97snd_LBB1_100:
        cmp r15, rbx
        je ac97snd_LBB1_102
        movzx edi, byte[rbp + rbx - 1152]
        mov ecx, r13d
        shl edi, cl
        movss xmm0, dword[rbp - 72]
        call L3_ldexp_q2
        lea rax, [mp3dec_decode_frame.scratch]
        movss dword[rax + 4*rbx + 7568], xmm0
        inc rbx
        jmp ac97snd_LBB1_100
ac97snd_LBB1_102:
        imul rax, qword[rbp - 184], 2304
        lea rcx, [mp3dec_decode_frame.scratch]
        lea r13, [rax + rcx]
        add r13, 2960
        movzx r8d, word[r14 + 10]
        mov rax, qword[r14]
        mov qword[rbp - 48], rax
        mov rdi, qword[mp3dec_decode_frame.scratch]
        mov esi, dword[mp3dec_decode_frame.scratch+8]
        mov eax, esi
        cdq
        push 8
        pop rcx
        idiv ecx
        cdqe
        mov qword[rbp - 240], rdi
        lea r10, [rdi + rax]
        add r10, 4
        mov edi, r8d
        mov r15d, dword[r10 - 4]
        bswap r15d
        mov ecx, esi
        and cl, 7
        shl r15d, cl
        or esi, -8
        xorps xmm0, xmm0
        xor eax, eax
        lea rcx, [mp3dec_decode_frame.scratch+7568]
        mov qword[rbp - 56], rcx
        movss xmm4, dword[ac97snd_LCPI1_4]
        movss xmm3, dword[ac97snd_LCPI1_2]
        movss xmm5, dword[ac97snd_LCPI1_3]
ac97snd_LBB1_103:
        test edi, edi
        jle ac97snd_LBB1_143
        mov rdx, qword[rbp - 152]
        movzx ecx, byte[rdx + rax + 19]
        lea r8, [rax + 1]
        mov qword[rbp - 120], r8
        movzx r9d, byte[rdx + rax + 22]
        lea rax, [L3_huffman.tabindex]
        movsx rax, word[rax + 2*rcx]
        lea rdx, [L3_huffman.tabs]
        lea r8, [rdx + 2*rax]
        cmp ecx, 15
        ja ac97snd_LBB1_110
        mov qword[rbp - 64], r9
ac97snd_LBB1_106:
        mov rax, qword[rbp - 48]
        mov ecx, edi
        movzx edi, byte[rax]
        shr edi, 1
        cmp ecx, edi
        mov r11d, edi
        mov r14d, ecx
        cmovb r11d, ecx
        mov rax, qword[rbp - 56]
        movss xmm0, dword[rax]
ac97snd_LBB1_107:
        mov rdx, r13
        mov ebx, r15d
        shr ebx, 27
        push 5
        pop rax
ac97snd_LBB1_108:
        mov ecx, ebx
        movsx r9d, word[r8 + 2*rcx]
        test r9d, r9d
        jns ac97snd_LBB1_134
        mov ecx, eax
        shl r15d, cl
        add esi, eax
        mov eax, r9d
        and eax, 7
        mov ecx, eax
        neg cl
        mov ebx, r15d
        shr ebx, cl
        sar r9d, 3
        sub ebx, r9d
        jmp ac97snd_LBB1_108
ac97snd_LBB1_134:
        mov ecx, r9d
        shr ecx, 8
        shl r15d, cl
        add esi, ecx
        xor eax, eax
ac97snd_LBB1_135:
        cmp eax, 8
        je ac97snd_LBB1_136
        mov ebx, r9d
        and ebx, 15
        mov ecx, r15d
        shr ecx, 27
        and ecx, -16
        or ecx, ebx
        xor ecx, 16
        movss xmm1, dword[r12 + 4*rcx]
        mulss xmm1, xmm0
        xor ecx, ecx
        test ebx, ebx
        setne cl
        shl r15d, cl
        movss dword[rdx + rax], xmm1
        add esi, ecx
        shr r9d, 4
        add rax, 4
        jmp ac97snd_LBB1_135
ac97snd_LBB1_136:
        lea r13, [rdx + rax]
ac97snd_LBB1_137:
        test esi, esi
        js ac97snd_LBB1_139
        movzx r9d, byte[r10]
        mov ecx, esi
        shl r9d, cl
        inc r10
        or r15d, r9d
        add esi, -8
        jmp ac97snd_LBB1_137
ac97snd_LBB1_139:
        dec r11d
        jne ac97snd_LBB1_107
        inc qword[rbp - 48]
        add qword[rbp - 56], 4
        sub r14d, edi
        mov edi, r14d
        jle ac97snd_LBB1_142
        lea r13, [rdx + rax]
        mov rcx, qword[rbp - 64]
        test ecx, ecx
        lea ecx, [rcx - 1]
        mov qword[rbp - 64], rcx
        jg ac97snd_LBB1_106
ac97snd_LBB1_142:
        add rdx, rax
        mov rax, qword[rbp - 120]
        mov r13, rdx
        jmp ac97snd_LBB1_103
ac97snd_LBB1_110:
        lea rax, [L3_huffman.g_linbits]
        movzx eax, byte[rcx + rax]
        push 32
        pop rdx
        sub edx, eax
ac97snd_LBB1_111:
        mov rcx, qword[rbp - 48]
        movzx ecx, byte[rcx]
        shr ecx, 1
        cmp edi, ecx
        mov dword[rbp - 88], ecx
        mov r11d, ecx
        mov dword[rbp - 104], edi
        cmovb r11d, edi
        mov rcx, qword[rbp - 56]
        movss xmm0, dword[rcx]
        mov qword[rbp - 64], r9
ac97snd_LBB1_112:
        mov dword[rbp - 72], r11d
        mov r9d, r15d
        shr r9d, 27
        push 5
        pop rdi
ac97snd_LBB1_113:
        mov ecx, r9d
        movsx r11d, word[r8 + 2*rcx]
        test r11d, r11d
        jns ac97snd_LBB1_115
        mov ecx, edi
        shl r15d, cl
        add esi, edi
        mov edi, r11d
        and edi, 7
        mov ecx, edi
        neg cl
        mov r9d, r15d
        shr r9d, cl
        sar r11d, 3
        sub r9d, r11d
        jmp ac97snd_LBB1_113
ac97snd_LBB1_115:
        mov ecx, r11d
        shr ecx, 8
        shl r15d, cl
        add esi, ecx
        xor edi, edi
ac97snd_LBB1_116:
        cmp edi, 2
        je ac97snd_LBB1_117
        mov ebx, r11d
        and ebx, 15
        cmp ebx, 15
        jne ac97snd_LBB1_128
        mov r9d, r15d
        mov ecx, eax
        shl r9d, cl
        add esi, eax
ac97snd_LBB1_122:
        test esi, esi
        js ac97snd_LBB1_124
        movzx ebx, byte[r10]
        mov ecx, esi
        shl ebx, cl
        inc r10
        or r9d, ebx
        add esi, -8
        jmp ac97snd_LBB1_122
ac97snd_LBB1_124:
        mov ecx, edx
        shr r15d, cl
        lea ebx, [r15 + 15]
        cmp ebx, 128
        jg ac97snd_LBB1_126
        add r15d, 31
        movsxd rcx, r15d
        movss xmm1, dword[r12 + 4*rcx]
        jmp ac97snd_LBB1_127
ac97snd_LBB1_128:
        mov ecx, r15d
        shr ecx, 27
        and ecx, -16
        or ecx, ebx
        xor ecx, 16
        movss xmm2, dword[r12 + 4*rcx]
        mulss xmm2, xmm0
        mov r9d, r15d
        jmp ac97snd_LBB1_129
ac97snd_LBB1_126:
        lea r14d, [8*rbx]
        xor ecx, ecx
        cmp ebx, 1024
        setb cl
        cmovae r14d, ebx
        lea r15d, [r14 + r14]
        and r15d, 64
        mov r12d, r14d
        and r12d, 63
        sub r12d, r15d
        cvtsi2ss xmm2, r12d
        mov r12d, r14d
        and r12d, 2147483584
        add r12d, r15d
        cvtsi2ss xmm1, r12d
        lea r12, [g_pow43]
        divss xmm2, xmm1
        add r15d, r14d
        shr r15d, 6
        movaps xmm1, xmm2
        mulss xmm1, xmm3
        addss xmm1, xmm5
        mulss xmm1, xmm2
        addss xmm1, xmm4
        mulss xmm1, dword[r12 + 4*r15 + 64]
        lea r14, [ac97snd_LCPI1_5]
        mulss xmm1, dword[r14 + 4*rcx]
ac97snd_LBB1_127:
        mulss xmm1, xmm0
        mov ecx, r9d
        sar ecx, 31
        or ecx, 1
        cvtsi2ss xmm2, ecx
        mulss xmm2, xmm1
ac97snd_LBB1_129:
        movss dword[r13], xmm2
        xor ecx, ecx
        test ebx, ebx
        setne cl
        shl r9d, cl
        add esi, ecx
        inc edi
        add r13, 4
        shr r11d, 4
        mov r15d, r9d
        jmp ac97snd_LBB1_116
ac97snd_LBB1_117:
        mov r9, qword[rbp - 64]
        mov r11d, dword[rbp - 72]
ac97snd_LBB1_118:
        test esi, esi
        js ac97snd_LBB1_130
        movzx edi, byte[r10]
        mov ecx, esi
        shl edi, cl
        inc r10
        or r15d, edi
        add esi, -8
        jmp ac97snd_LBB1_118
ac97snd_LBB1_130:
        dec r11d
        jne ac97snd_LBB1_112
        inc qword[rbp - 48]
        add qword[rbp - 56], 4
        lea ecx, [r9 - 1]
        mov edi, dword[rbp - 104]
        sub edi, dword[rbp - 88]
        jle ac97snd_LBB1_132
        test r9d, r9d
        mov r9d, ecx
        jg ac97snd_LBB1_111
ac97snd_LBB1_132:
        mov rax, qword[rbp - 120]
        jmp ac97snd_LBB1_103
ac97snd_LBB1_143:
        push 1
        pop rdx
        sub edx, edi
        mov rax, qword[rbp - 152]
        cmp byte[rax + 30], 0
        lea rdi, [L3_huffman.tab33]
        lea rax, [L3_huffman.tab32]
        cmove rdi, rax
        mov r11, qword[rbp - 176]
        mov rbx, qword[rbp - 240]
ac97snd_LBB1_144:
        mov eax, r15d
        shr eax, 28
        movzx eax, byte[rdi + rax]
        test al, 8
        jne ac97snd_LBB1_146
        mov r8d, eax
        mov r9d, r15d
        shl r9d, 4
        and al, 3
        neg al
        mov ecx, eax
        shr r9d, cl
        shr r8d, 3
        add r9, r8
        movzx eax, byte[rdi + r9]
ac97snd_LBB1_146:
        mov ecx, eax
        and ecx, 7
        shl r15d, cl
        add ecx, esi
        mov rsi, r10
        sub rsi, rbx
        movsxd r8, ecx
        lea rsi, [r8 + 8*rsi]
        add rsi, -24
        cmp rsi, r11
        jg ac97snd_LBB1_173
        dec edx
        jne ac97snd_LBB1_150
        mov rdx, qword[rbp - 48]
        movzx edx, byte[rdx]
        cmp edx, 2
        jb ac97snd_LBB1_173
        inc qword[rbp - 48]
        shr edx, 1
        mov rsi, qword[rbp - 56]
        movss xmm0, dword[rsi]
        add rsi, 4
        mov qword[rbp - 56], rsi
ac97snd_LBB1_150:
        cmp eax, 128
        jb ac97snd_LBB1_154
        movaps xmm1, xmm0
        test r15d, r15d
        jns ac97snd_LBB1_153
        xorps xmm1, dqword[ac97snd_LCPI1_1]
ac97snd_LBB1_153:
        movss dword[r13], xmm1
        add r15d, r15d
        inc ecx
ac97snd_LBB1_154:
        test al, 64
        je ac97snd_LBB1_158
        movaps xmm1, xmm0
        test r15d, r15d
        jns ac97snd_LBB1_157
        xorps xmm1, dqword[ac97snd_LCPI1_1]
ac97snd_LBB1_157:
        movss dword[r13 + 4], xmm1
        add r15d, r15d
        inc ecx
ac97snd_LBB1_158:
        dec edx
        jne ac97snd_LBB1_161
        mov rdx, qword[rbp - 48]
        movzx edx, byte[rdx]
        cmp edx, 2
        jb ac97snd_LBB1_173
        inc qword[rbp - 48]
        shr edx, 1
        mov rsi, qword[rbp - 56]
        movss xmm0, dword[rsi]
        add rsi, 4
        mov qword[rbp - 56], rsi
ac97snd_LBB1_161:
        test al, 32
        je ac97snd_LBB1_165
        movaps xmm1, xmm0
        test r15d, r15d
        jns ac97snd_LBB1_164
        xorps xmm1, dqword[ac97snd_LCPI1_1]
ac97snd_LBB1_164:
        movss dword[r13 + 8], xmm1
        add r15d, r15d
        inc ecx
ac97snd_LBB1_165:
        test al, 16
        je ac97snd_LBB1_169
        movaps xmm1, xmm0
        test r15d, r15d
        jns ac97snd_LBB1_168
        xorps xmm1, dqword[ac97snd_LCPI1_1]
ac97snd_LBB1_168:
        movss dword[r13 + 12], xmm1
        add r15d, r15d
        inc ecx
ac97snd_LBB1_169:
        mov esi, ecx
ac97snd_LBB1_170:
        test esi, esi
        js ac97snd_LBB1_172
        movzx eax, byte[r10]
        mov ecx, esi
        shl eax, cl
        inc r10
        or r15d, eax
        add esi, -8
        jmp ac97snd_LBB1_170
ac97snd_LBB1_172:
        add r13, 16
        jmp ac97snd_LBB1_144
ac97snd_LBB1_173:
        mov dword[mp3dec_decode_frame.scratch+8], r11d
        mov rsi, qword[rbp - 184]
        inc rsi
        push 1
        pop r15
        push 3
        pop r12
        lea r13, [L3_decode_scalefactors.g_mod]
        jmp ac97snd_LBB1_70
ac97snd_LBB1_174:
        mov rax, qword[rbp - 80]
        movzx eax, byte[rax + 6155]
        test al, 16
        xorps xmm1, xmm1
        jne ac97snd_LBB1_175
        and eax, -32
        cmp eax, 96
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        jne ac97snd_LBB1_210
        lea rdi, [mp3dec_decode_frame.scratch+2960]
        mov esi, 576
        call L3_midside_stereo
        lea r8, [L3_antialias.g_aa]
        push -8
        pop rdi
        jmp ac97snd_LBB1_210
ac97snd_LBB1_175:
        mov rax, qword[rbp - 112]
        movzx edi, byte[rax + 17]
        or dword[rbp - 1144], -1
        movzx r8d, byte[rax + 18]
        or qword[rbp - 1152], -1
        lea esi, [r8 + rdi]
        mov r9, qword[rax]
        xor ecx, ecx
        lea r10, [mp3dec_decode_frame.scratch+5264]
ac97snd_LBB1_176:
        cmp rcx, rsi
        je ac97snd_LBB1_183
        movzx r11d, byte[r9 + rcx]
        xor eax, eax
ac97snd_LBB1_178:
        cmp rax, r11
        jae ac97snd_LBB1_182
        movss xmm0, dword[r10 + 4*rax]
        ucomiss xmm0, xmm1
        jne ac97snd_LBB1_181
        jp ac97snd_LBB1_181
        movss xmm0, dword[r10 + 4*rax + 4]
        add rax, 2
        ucomiss xmm0, xmm1
        jne ac97snd_LBB1_181
        jnp ac97snd_LBB1_178
ac97snd_LBB1_181:
        mov eax, ecx
        xor edx, edx
        div r12d
        mov dword[rbp + 4*rdx - 1152], ecx
ac97snd_LBB1_182:
        lea r10, [r10 + 4*r11]
        inc rcx
        jmp ac97snd_LBB1_176
ac97snd_LBB1_183:
        xor eax, eax
        test r8d, r8d
        setne cl
        test edi, edi
        je ac97snd_LBB1_185
        mov edx, dword[rbp - 1152]
        mov edi, dword[rbp - 1148]
        cmp edx, edi
        cmovg edi, edx
        mov edx, dword[rbp - 1144]
        cmp edi, edx
        cmovle edi, edx
        mov dword[rbp - 1144], edi
        mov dword[rbp - 1148], edi
        mov dword[rbp - 1152], edi
ac97snd_LBB1_185:
        mov al, cl
        lea edi, [2*rax + 1]
        mov ecx, esi
        sub ecx, edi
        mov eax, edi
        movsxd rcx, ecx
        lea rdx, [mp3dec_decode_frame.scratch]
        add rcx, rdx
        add rcx, 16215
        mov rdx, rcx
        sub rdx, rax
        neg rax
        add edi, edi
        sub esi, edi
        xor edi, edi
ac97snd_LBB1_186:
        mov r8, rax
        add r8, rdi
        je ac97snd_LBB1_191
        lea r8d, [rsi + rdi]
        cmp dword[rbp + 4*rdi - 1152], r8d
        jge ac97snd_LBB1_188
        mov r8b, byte[rdx + rdi]
        jmp ac97snd_LBB1_190
ac97snd_LBB1_188:
        mov r8, qword[rbp - 80]
        mov r8b, byte[r8 + 6153]
        shl r8b, 4
        sar r8b, 7
        and r8b, 3
ac97snd_LBB1_190:
        mov byte[rcx + rdi], r8b
        inc rdi
        jmp ac97snd_LBB1_186
ac97snd_LBB1_191:
        mov rax, qword[rbp - 112]
        mov r14, qword[rax]
        movzx eax, word[rax + 44]
        and eax, 1
        mov dword[rbp - 56], eax
        mov rax, qword[rbp - 80]
        test byte[rax + 6153], 8
        push 7
        pop rcx
        push 64
        pop rax
        cmove ecx, eax
        mov dword[rbp - 72], ecx
        xor eax, eax
        lea r15, [mp3dec_decode_frame.scratch+2960]
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
ac97snd_LBB1_192:
        mov esi, eax
        movzx r13d, byte[r14 + rsi]
        test r13, r13
        je ac97snd_LBB1_207
        mov eax, esi
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov rax, qword[rbp - 80]
        mov al, byte[rax + 6155]
        cmp esi, dword[rbp + 4*rdx - 1152]
        jle ac97snd_LBB1_204
        lea rcx, [mp3dec_decode_frame.scratch]
        movzx r12d, byte[rsi + rcx + 16215]
        cmp dword[rbp - 72], r12d
        jbe ac97snd_LBB1_204
        xor ebx, ebx
        test al, 32
        sete cl
        mov rax, qword[rbp - 80]
        test byte[rax + 6153], 8
        jne ac97snd_LBB1_196
        mov byte[rbp - 48], cl
        mov qword[rbp - 64], rsi
        lea edi, [r12 + 1]
        shr edi, 1
        mov ecx, dword[rbp - 56]
        shl edi, cl
        movaps xmm0, xmm4
        call L3_ldexp_q2
        test r12b, 1
        jne ac97snd_LBB1_199
        movss xmm4, dword[ac97snd_LCPI1_4]
        movaps xmm1, xmm4
        jmp ac97snd_LBB1_200
ac97snd_LBB1_204:
        test al, 32
        je ac97snd_LBB1_206
        mov rdi, r15
        mov rbx, rsi
        mov esi, r13d
        call L3_midside_stereo
        mov rsi, rbx
        movss xmm4, dword[ac97snd_LCPI1_4]
        lea r8, [L3_antialias.g_aa]
        push -8
        pop rdi
ac97snd_LBB1_206:
        movzx eax, byte[r14 + rsi]
        lea r15, [r15 + 4*rax]
        lea eax, [rsi + 1]
        jmp ac97snd_LBB1_192
ac97snd_LBB1_196:
        lea rax, [L3_stereo_process.g_pan]
        movss xmm1, dword[rax + 8*r12]
        movss xmm0, dword[rax + 8*r12 + 4]
        jmp ac97snd_LBB1_201
ac97snd_LBB1_199:
        movaps xmm1, xmm0
        movss xmm4, dword[ac97snd_LCPI1_4]
        movaps xmm0, xmm4
ac97snd_LBB1_200:
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        mov rsi, qword[rbp - 64]
        mov cl, byte[rbp - 48]
ac97snd_LBB1_201:
        mov bl, cl
        lea rax, [ac97snd_LCPI1_6]
        movss xmm2, dword[rax + 4*rbx]
        mulss xmm1, xmm2
        mulss xmm0, xmm2
        xor eax, eax
ac97snd_LBB1_202:
        cmp r13, rax
        je ac97snd_LBB1_206
        movss xmm2, dword[r15 + 4*rax]
        movaps xmm3, xmm0
        mulss xmm3, xmm2
        movss dword[r15 + 4*rax + 2304], xmm3
        mulss xmm2, xmm1
        movss dword[r15 + 4*rax], xmm2
        inc rax
        jmp ac97snd_LBB1_202
ac97snd_LBB1_207:
        push 1
        pop r15
        push 3
        pop r12
        lea r13, [L3_decode_scalefactors.g_mod]
ac97snd_LBB1_210:
        lea r9, [mp3dec_decode_frame.scratch]
        lea rax, [mp3dec_decode_frame.scratch+3028]
        mov qword[rbp - 48], rax
        xor r10d, r10d
ac97snd_LBB1_211:
        cmp r10, qword[rbp - 208]
        mov rax, qword[rbp - 80]
        je ac97snd_LBB1_240
        mov rsi, qword[rbp - 112]
        mov r15b, byte[rsi + 16]
        xor r14d, r14d
        test r15b, r15b
        setne r14b
        add r14d, r14d
        mov rcx, rax
        movzx eax, byte[rax + 6154]
        shr eax, 2
        and eax, 3
        movzx ecx, byte[rcx + 6153]
        mov edx, ecx
        shr edx, 3
        and edx, 1
        bt ecx, 4
        adc edx, 0
        lea ecx, [rdx + 2*rdx]
        add ecx, eax
        cmp ecx, 2
        sete cl
        shl r14d, cl
        cmp byte[rsi + 18], 0
        push 31
        pop rbx
        mov qword[rbp - 72], r9
        mov qword[rbp - 64], r10
        je ac97snd_LBB1_220
        imul rax, r10, 2304
        lea rcx, [mp3dec_decode_frame.scratch]
        add rax, rcx
        imul ecx, r14d, 72
        lea rdi, [rcx + rax]
        add rdi, 2960
        mov rcx, qword[rbp - 112]
        movzx eax, byte[rcx + 17]
        add rax, qword[rcx]
        mov rcx, rdi
        lea rdx, [mp3dec_decode_frame.scratch+7728]
ac97snd_LBB1_214:
        movzx esi, byte[rax]
        test rsi, rsi
        je ac97snd_LBB1_219
        lea r8d, [4*rsi]
        lea rsi, [rcx + 8*rsi]
        lea r10, [rcx + r8]
        xor r9d, r9d
ac97snd_LBB1_216:
        cmp r8d, r9d
        je ac97snd_LBB1_218
        movss xmm0, dword[rcx + r9]
        movss dword[rdx], xmm0
        movss xmm0, dword[r10 + r9]
        movss dword[rdx + 4], xmm0
        movss xmm0, dword[rsi + r9]
        movss dword[rdx + 8], xmm0
        add rdx, 12
        add r9, 4
        jmp ac97snd_LBB1_216
ac97snd_LBB1_218:
        add rax, 3
        add rsi, r9
        mov rcx, rsi
        jmp ac97snd_LBB1_214
ac97snd_LBB1_219:
        lea ebx, [r14 - 1]
        lea rsi, [mp3dec_decode_frame.scratch+7728]
        sub rdx, rsi
        call memcpy
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        mov r9, qword[rbp - 72]
        mov r10, qword[rbp - 64]
ac97snd_LBB1_220:
        imul rax, r10, 2304
        lea rcx, [mp3dec_decode_frame.scratch]
        lea r12, [rax + rcx]
        add r12, 2960
        mov rax, r9
        mov rcx, qword[rbp - 48]
ac97snd_LBB1_221:
        test ebx, ebx
        jle ac97snd_LBB1_226
        mov rdx, rcx
        mov rsi, rdi
ac97snd_LBB1_223:
        test rsi, rsi
        je ac97snd_LBB1_225
        movss xmm0, dword[rax + 4*rsi + 3064]
        movss xmm1, dword[rdx]
        movss xmm2, dword[r8 + 4*rsi + 32]
        movss xmm3, dword[r8 + 4*rsi + 64]
        movaps xmm4, xmm0
        mulss xmm4, xmm2
        movaps xmm5, xmm1
        mulss xmm5, xmm3
        subss xmm4, xmm5
        movss dword[rax + 4*rsi + 3064], xmm4
        mulss xmm0, xmm3
        mulss xmm1, xmm2
        addss xmm1, xmm0
        movss dword[rdx], xmm1
        inc rsi
        add rdx, -4
        jmp ac97snd_LBB1_223
ac97snd_LBB1_225:
        dec ebx
        add rcx, 72
        add rax, 72
        jmp ac97snd_LBB1_221
ac97snd_LBB1_226:
        imul r13, r10, 1152
        add r13, qword[rbp - 80]
        mov rax, qword[rbp - 112]
        mov bl, byte[rax + 15]
        test r15b, r15b
        je ac97snd_LBB1_228
        mov rdi, r12
        mov rsi, r13
        lea rdx, [L3_imdct_gr.g_mdct_window]
        mov ecx, r14d
        call L3_imdct36
        imul eax, r14d, 72
        add r12, rax
        imul eax, r14d, 36
        add r13, rax
ac97snd_LBB1_228:
        cmp bl, 2
        jne ac97snd_LBB1_232
        push 32
        pop rbx
        sub ebx, r14d
ac97snd_LBB1_230:
        test ebx, ebx
        jle ac97snd_LBB1_233
        lea r14, [rbp - 1152]
        mov rdi, r14
        mov rsi, r12
        push 72
        pop rdx
        call memcpy
        mov rdi, r12
        mov rsi, r13
        push 24
        pop rdx
        call memcpy
        lea rsi, [r12 + 24]
        lea r15, [r13 + 24]
        mov rdi, r14
        mov rdx, r15
        call L3_imdct12
        lea rsi, [r12 + 48]
        lea rdi, [rbp - 1148]
        mov rdx, r15
        call L3_imdct12
        lea rdi, [rbp - 1144]
        mov rsi, r13
        mov rdx, r15
        call L3_imdct12
        dec ebx
        add r12, 72
        add r13, 36
        jmp ac97snd_LBB1_230
ac97snd_LBB1_232:
        xor eax, eax
        cmp bl, 3
        sete al
        imul rdx, rax, 72
        lea rax, [L3_imdct_gr.g_mdct_window]
        add rdx, rax
        push 32
        pop rcx
        sub ecx, r14d
        mov rdi, r12
        mov rsi, r13
        call L3_imdct36
ac97snd_LBB1_233:
        xor eax, eax
        mov r9, qword[rbp - 72]
        mov rcx, r9
        push 1
        pop r15
        push 3
        pop r12
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        lea r13, [L3_decode_scalefactors.g_mod]
        mov r10, qword[rbp - 64]
ac97snd_LBB1_234:
        cmp eax, 31
        ja ac97snd_LBB1_239
        mov edx, 759
ac97snd_LBB1_236:
        lea rsi, [rdx - 758]
        cmp rsi, 17
        ja ac97snd_LBB1_238
        xor byte[rcx + 4*rdx + 3], -128
        add rdx, 2
        jmp ac97snd_LBB1_236
ac97snd_LBB1_238:
        add eax, 2
        add rcx, 144
        jmp ac97snd_LBB1_234
ac97snd_LBB1_239:
        inc r10
        add qword[rbp - 112], 32
        mov eax, 2304
        add qword[rbp - 48], rax
        add r9, rax
        jmp ac97snd_LBB1_211
ac97snd_LBB1_240:
        mov rbx, qword[rbp - 192]
        mov edx, dword[rbx + 8]
        mov rdi, qword[rbp - 232]
        push 18
        pop rsi
        mov r14, qword[rbp - 200]
        mov rcx, r14
        call mp3d_synth_granule
        mov ecx, dword[rbp - 220]
        inc ecx
        movsxd rax, dword[rbx + 8]
        imul rax, rax, 1152
        add r14, rax
        mov qword[rbp - 200], r14
        jmp ac97snd_LBB1_68
ac97snd_LBB1_5:
        lea eax, [r13 + 4]
        cmp eax, r15d
        mov r14, qword[rbp - 80]
        jg ac97snd_LBB1_8
        movsxd rsi, r13d
        add rsi, r12
        mov rdi, r12
        call hdr_compare
        test r13d, r13d
        je ac97snd_LBB1_8
        test eax, eax
        je ac97snd_LBB1_8
        jmp ac97snd_LBB1_39
ac97snd_LBB1_247:
        mov dword[rbp - 48], 0
        jmp ac97snd_LBB1_251
ac97snd_LBB1_250:
        mov dword[rbp - 48], r13d
ac97snd_LBB1_251:
        mov eax, r12d
        not eax
        test al, 6
        mov dword[rbp - 88], r12d
        jne ac97snd_LBB1_253
        lea rax, [L12_subband_alloc_table.g_alloc_L1]
        jmp ac97snd_LBB1_258
ac97snd_LBB1_253:
        test r12b, 8
        jne ac97snd_LBB1_255
        lea rax, [L12_subband_alloc_table.g_alloc_L2M2]
        mov qword[rbp - 56], rax
        push 30
        pop r13
        jmp ac97snd_LBB1_259
ac97snd_LBB1_255:
        mov r14b, byte[r15 + 2]
        shr r14b, 2
        and r14b, 3
        mov rdi, r15
        call hdr_bitrate_kbps
        cmp ebx, 3
        setne cl
        shr eax, cl
        test eax, eax
        mov ecx, 192
        cmovne ecx, eax
        cmp ecx, 55
        ja ac97snd_LBB1_257
        xor eax, eax
        cmp r14b, 2
        sete al
        lea r13d, [4*rax + 8]
        lea rax, [L12_subband_alloc_table.g_alloc_L2M1_lowrate]
        jmp ac97snd_LBB1_258
ac97snd_LBB1_257:
        cmp ecx, 96
        setae al
        cmp r14b, 1
        setne cl
        and cl, al
        movzx eax, cl
        lea r13d, [rax + 2*rax]
        add r13d, 27
        lea rax, [L12_subband_alloc_table.g_alloc_L2M1]
ac97snd_LBB1_258:
        mov qword[rbp - 56], rax
ac97snd_LBB1_259:
        lea rcx, [rbp - 382]
        mov byte[rcx - 2], r13b
        mov edx, dword[rbp - 48]
        cmp edx, r13d
        mov eax, r13d
        mov qword[rbp - 72], rax
        cmovb r13d, edx
        push 1
        pop rax
        mov dword[rbp - 156], eax
        mov qword[rbp - 64], rcx
        mov byte[rcx - 1], r13b
        lea r15, [L12_read_scale_info.g_bitalloc_code_tab]
        xor ebx, ebx
        xor r12d, r12d
        xor r14d, r14d
ac97snd_LBB1_260:
        cmp qword[rbp - 72], rbx
        je ac97snd_LBB1_261
        mov eax, r12d
        cmp rbx, rax
        jne ac97snd_LBB1_269
        mov rcx, qword[rbp - 56]
        movzx eax, byte[rcx + 2]
        add r12d, eax
        movzx r14d, byte[rcx + 1]
        movzx r15d, byte[rcx]
        lea rax, [L12_read_scale_info.g_bitalloc_code_tab]
        add r15, rax
        add rcx, 3
        mov qword[rbp - 56], rcx
ac97snd_LBB1_269:
        lea rdi, [rbp - 144]
        mov esi, r14d
        call get_bits
        mov eax, eax
        mov al, byte[r15 + rax]
        mov byte[rbp + 2*rbx - 382], al
        cmp rbx, r13
        jae ac97snd_LBB1_271
        lea rdi, [rbp - 144]
        mov esi, r14d
        call get_bits
        mov eax, eax
        mov al, byte[r15 + rax]
ac97snd_LBB1_271:
        mov ecx, dword[rbp - 48]
        test ecx, ecx
        movzx eax, al
        cmove eax, ecx
        mov byte[rbp + 2*rbx - 381], al
        inc rbx
        jmp ac97snd_LBB1_260
ac97snd_LBB1_261:
        mov rax, qword[rbp - 72]
        add eax, eax
        mov qword[rbp - 48], rax
        mov r15d, dword[rbp - 88]
        and r15b, 6
        xor ebx, ebx
        lea r14, [rbp - 144]
ac97snd_LBB1_262:
        cmp qword[rbp - 48], rbx
        je ac97snd_LBB1_263
        mov cl, byte[rbp + rbx - 382]
        test cl, cl
        sete al
        shl al, 2
        or al, 2
        test cl, cl
        je ac97snd_LBB1_275
        cmp r15b, 6
        je ac97snd_LBB1_275
        mov rdi, r14
        push 2
        pop rsi
        call get_bits
ac97snd_LBB1_275:
        mov byte[rbp + rbx - 318], al
        inc rbx
        jmp ac97snd_LBB1_262
ac97snd_LBB1_263:
        lea rbx, [rbp - 1152]
        xor ecx, ecx
        push 6
        pop r15
        mov qword[rbp - 104], r13
ac97snd_LBB1_264:
        cmp rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        je ac97snd_LBB1_283
        movzx eax, byte[rdx]
        test eax, eax
        mov qword[rbp - 56], rcx
        je ac97snd_LBB1_266
        mov cl, byte[rbp + rcx - 318]
        push 19
        pop r13
        shr r13d, cl
        or r13d, 4
        jmp ac97snd_LBB1_277
ac97snd_LBB1_266:
        xor r13d, r13d
ac97snd_LBB1_277:
        inc rdx
        mov qword[rbp - 64], rdx
        lea r14d, [rax + 2*rax]
        add r14d, -6
        xorps xmm0, xmm0
        push 4
        pop r12
ac97snd_LBB1_278:
        test r12d, r12d
        je ac97snd_LBB1_282
        test r12d, r13d
        je ac97snd_LBB1_281
        lea rdi, [rbp - 144]
        mov esi, r15d
        call get_bits
        cdq
        push 3
        pop rcx
        idiv ecx
        mov esi, 2097152
        mov ecx, eax
        shr esi, cl
        cvtsi2ss xmm0, esi
        add edx, r14d
        movsxd rax, edx
        lea rcx, [L12_read_scalefactors.g_deq_L12]
        mulss xmm0, dword[rcx + 4*rax]
ac97snd_LBB1_281:
        movss dword[rbx], xmm0
        add rbx, 4
        shr r12d, 1
        jmp ac97snd_LBB1_278
ac97snd_LBB1_282:
        mov rcx, qword[rbp - 56]
        inc rcx
        mov r13, qword[rbp - 104]
        jmp ac97snd_LBB1_264
ac97snd_LBB1_284:
        mov byte[rbp + 2*r13 - 381], 0
        inc r13
ac97snd_LBB1_283:
        cmp qword[rbp - 72], r13
        jne ac97snd_LBB1_284
        lea rdi, [mp3dec_decode_frame.scratch+2960]
        xor ebx, ebx
        mov edx, 4608
        xor esi, esi
        call memset
        lea rdx, [mp3dec_decode_frame.scratch]
        movzx eax, byte[rbp - 383]
        imul ecx, eax, 72
        lea rsi, [rcx + rdx]
        add rsi, 5264
        mov qword[rbp - 184], rsi
        lea rcx, [rcx + rdx + 2960]
        mov qword[rbp - 176], rcx
        movzx ecx, byte[rbp - 384]
        mov qword[rbp - 120], rcx
        sub rcx, rax
        imul rax, rcx, 72
        mov qword[rbp - 208], rax
        mov rax, qword[rbp - 80]
        add rax, 2304
        xor ecx, ecx
        mov qword[rbp - 80], rax
ac97snd_LBB1_286:
        cmp rbx, 3
        je ac97snd_LBB1_245
        mov qword[rbp - 152], rbx
        mov qword[rbp - 112], rcx
        movsxd rax, ecx
        lea rcx, [mp3dec_decode_frame.scratch]
        lea rax, [rcx + 4*rax]
        add rax, 2960
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 192]
        movsxd rcx, dword[rax + 16]
        or rcx, 1
        test ecx, ecx
        mov ebx, 0
        mov qword[rbp - 104], rcx
        cmovg ebx, ecx
        mov edx, 576
        xor eax, eax
ac97snd_LBB1_288:
        cmp rax, 4
        je ac97snd_LBB1_301
        mov qword[rbp - 56], rax
        imul rax, qword[rbp - 104]
        mov rcx, qword[rbp - 88]
        lea r12, [rcx + 4*rax]
        xor eax, eax
ac97snd_LBB1_290:
        cmp rax, qword[rbp - 48]
        je ac97snd_LBB1_300
        mov dword[rbp - 72], edx
        mov qword[rbp - 64], rax
        movzx r15d, byte[rbp + rax - 382]
        test r15d, r15d
        je ac97snd_LBB1_299
        cmp r15b, 16
        ja ac97snd_LBB1_296
        lea ecx, [r15 - 1]
        push -1
        pop r13
        shl r13d, cl
        inc r13d
        xor r14d, r14d
ac97snd_LBB1_294:
        cmp rbx, r14
        je ac97snd_LBB1_299
        lea rdi, [rbp - 144]
        mov esi, r15d
        call get_bits
        add eax, r13d
        cvtsi2ss xmm0, eax
        movss dword[r12 + 4*r14], xmm0
        inc r14
        jmp ac97snd_LBB1_294
ac97snd_LBB1_296:
        add r15b, -17
        push 2
        pop rax
        mov r13d, eax
        mov ecx, r15d
        shl r13d, cl
        lea r15d, [r13 + 1]
        mov eax, r13d
        shr eax, 3
        neg eax
        lea esi, [rax + r13]
        add esi, 3
        lea rdi, [rbp - 144]
        call get_bits
        shr r13d, 1
        xor ecx, ecx
ac97snd_LBB1_297:
        cmp rbx, rcx
        je ac97snd_LBB1_299
        xor edx, edx
        div r15d
        sub edx, r13d
        cvtsi2ss xmm0, edx
        movss dword[r12 + 4*rcx], xmm0
        inc rcx
        jmp ac97snd_LBB1_297
ac97snd_LBB1_299:
        movsxd rax, dword[rbp - 72]
        lea r12, [r12 + 4*rax]
        push 18
        pop rdx
        sub edx, eax
        mov rax, qword[rbp - 64]
        inc rax
        jmp ac97snd_LBB1_290
ac97snd_LBB1_300:
        mov rax, qword[rbp - 56]
        inc rax
        jmp ac97snd_LBB1_288
ac97snd_LBB1_301:
        mov rcx, qword[rbp - 112]
        mov rax, qword[rbp - 104]
        lea ecx, [rcx + 4*rax]
        cmp ecx, 12
        jne ac97snd_LBB1_309
        mov rax, qword[rbp - 152]
        lea rbx, [4*rax - 1152]
        add rbx, rbp
        mov rdi, qword[rbp - 184]
        mov rsi, qword[rbp - 176]
        mov rdx, qword[rbp - 208]
        call memcpy
        xor eax, eax
        lea rcx, [mp3dec_decode_frame.scratch+2960]
ac97snd_LBB1_303:
        cmp eax, dword[rbp - 120]
        je ac97snd_LBB1_308
        movss xmm0, dword[rbx]
        movss xmm1, dword[rbx + 12]
        xor edx, edx
ac97snd_LBB1_305:
        cmp rdx, 12
        je ac97snd_LBB1_307
        movss xmm2, dword[rcx + 4*rdx]
        mulss xmm2, xmm0
        movss dword[rcx + 4*rdx], xmm2
        movss xmm2, dword[rcx + 4*rdx + 2304]
        mulss xmm2, xmm1
        movss dword[rcx + 4*rdx + 2304], xmm2
        inc rdx
        jmp ac97snd_LBB1_305
ac97snd_LBB1_307:
        inc eax
        add rcx, 72
        add rbx, 24
        jmp ac97snd_LBB1_303
ac97snd_LBB1_308:
        mov rbx, qword[rbp - 192]
        mov edx, dword[rbx + 8]
        mov rdi, qword[rbp - 80]
        push 12
        pop rsi
        mov r14, qword[rbp - 200]
        mov rcx, r14
        call mp3d_synth_granule
        mov edx, 4608
        lea rdi, [mp3dec_decode_frame.scratch+2960]
        xor esi, esi
        call memset
        xor ecx, ecx
        movsxd rax, dword[rbx + 8]
        imul rax, rax, 768
        add r14, rax
        mov qword[rbp - 200], r14
ac97snd_LBB1_309:
        mov rbx, qword[rbp - 152]
        mov eax, dword[rbp - 136]
        inc rbx
        cmp eax, dword[rbp - 132]
        jle ac97snd_LBB1_286
ac97snd_LBB1_310:
        mov rax, qword[rbp - 216]
        mov byte[rax], 0
ac97snd_LBB1_311:
        xor eax, eax
ac97snd_LBB1_312:
        add rsp, 1112
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB1_241:
        mov r12d, dword[mp3dec_decode_frame.scratch+8]
        mov ebx, dword[mp3dec_decode_frame.scratch+12]
        add r12d, 7
        shr r12d, 3
ac97snd_LBB1_242:
        shr ebx, 3
        mov eax, ebx
        sub eax, r12d
        mov r14d, 511
        cmp eax, r14d
        cmovl r14d, eax
        test eax, eax
        mov r15, qword[rbp - 80]
        jle ac97snd_LBB1_244
        lea rdi, [r15 + 6156]
        add ebx, -511
        cmp eax, 512
        cmovae r12d, ebx
        lea rax, [mp3dec_decode_frame.scratch]
        lea rsi, [r12 + rax]
        add rsi, 16
        mov edx, r14d
        call memmove
ac97snd_LBB1_244:
        mov eax, dword[rbp - 156]
        mov cl, byte[rbp - 89]
        mov al, cl
        mov dword[rbp - 156], eax
        mov dword[r15 + 6144], r14d
ac97snd_LBB1_245:
        mov rdi, qword[rbp - 216]
        call hdr_frame_samples
        imul eax, dword[rbp - 156]
        jmp ac97snd_LBB1_312
ac97snd_LBB1_31:
        mov rax, qword[rbp - 56]
        mov r13d, eax
        mov r15, qword[rbp - 64]
        mov rbx, qword[rbp - 88]
        jmp ac97snd_LBB1_35
hdr_compare:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call hdr_valid
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je ac97snd_LBB2_4
        mov cl, byte[rbx + 1]
        xor cl, byte[r14 + 1]
        cmp cl, 1
        ja ac97snd_LBB2_4
        mov dl, byte[r14 + 2]
        mov cl, byte[rbx + 2]
        mov esi, ecx
        xor sil, dl
        test sil, 12
        jne ac97snd_LBB2_4
        cmp dl, 16
        setb al
        cmp cl, 16
        setae cl
        xor cl, al
        movzx eax, cl
ac97snd_LBB2_4:
        pop rbx
        pop r14
        pop rbp
        ret
hdr_frame_bytes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        call hdr_frame_samples
        mov r15d, eax
        mov rdi, r14
        call hdr_bitrate_kbps
        imul eax, r15d
        imul r15d, eax, 125
        mov rdi, r14
        call hdr_sample_rate_hz
        mov ecx, eax
        mov eax, r15d
        xor edx, edx
        div ecx
        mov cl, byte[r14 + 1]
        not cl
        mov edx, eax
        and edx, 134217724
        test cl, 6
        cmove eax, edx
        test eax, eax
        cmove eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
hdr_padding:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test byte[rdi + 2], 2
        je ac97snd_LBB4_2
        mov al, byte[rdi + 1]
        not al
        xor ecx, ecx
        test al, 6
        sete cl
        lea eax, [rcx + 2*rcx]
        inc eax
ac97snd_LBB4_2:
        pop rbp
        ret
hdr_sample_rate_hz:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 2]
        and eax, 12
        lea rcx, [hdr_sample_rate_hz.g_hz]
        mov eax, dword[rax + rcx]
        mov dl, byte[rdi + 1]
        test dl, 8
        sete cl
        shr eax, cl
        test dl, 16
        sete cl
        shr eax, cl
        pop rbp
        ret
hdr_bitrate_kbps:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 1]
        mov ecx, eax
        shr ecx, 3
        and ecx, 1
        shr eax, 1
        and eax, 3
        dec eax
        cdqe
        movzx edx, byte[rdi + 2]
        shr edx, 4
        imul rcx, rcx, 45
        lea rsi, [hdr_bitrate_kbps.halfrate]
        add rsi, rcx
        imul rax, rax, 15
        add rax, rsi
        movzx eax, byte[rdx + rax]
        add eax, eax
        pop rbp
        ret
hdr_frame_samples:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 1]
        mov edx, eax
        not edx
        and eax, 14
        cmp eax, 2
        sete cl
        mov esi, 1152
        shr esi, cl
        test dl, 6
        mov eax, 384
        cmovne eax, esi
        pop rbp
        ret
get_bits:
        mov ecx, dword[rdi + 8]
        mov rdx, qword[rdi]
        lea r8d, [rcx + rsi]
        mov dword[rdi + 8], r8d
        xor eax, eax
        cmp r8d, dword[rdi + 12]
        jg ac97snd_LBB8_5
        push rbp
        mov rbp, rsp
        mov eax, ecx
        sar eax, 3
        cdqe
        and ecx, 7
        add rdx, rax
        inc rdx
        mov eax, 255
        shr eax, cl
        movzx edi, byte[rdx - 1]
        and eax, edi
        add ecx, esi
        add ecx, -8
        xor esi, esi
ac97snd_LBB8_2:
        lea edi, [rcx + 8]
        cmp edi, 9
        jl ac97snd_LBB8_4
        shl eax, cl
        or esi, eax
        movzx eax, byte[rdx]
        add ecx, -8
        inc rdx
        jmp ac97snd_LBB8_2
ac97snd_LBB8_4:
        neg cl
        shr eax, cl
        or eax, esi
        pop rbp
ac97snd_LBB8_5:
        ret
        align 4
ac97snd_LCPI9_0:
        dd 0x3f3504f3
ac97snd_LCPI9_1:
        dd 0x3e4bafaf
ac97snd_LCPI9_2:
        dd 0x3ec3ef15
ac97snd_LCPI9_3:
        dd 0x3f0281f7
ac97snd_LCPI9_4:
        dd 0x3f0a8bd4
ac97snd_LCPI9_5:
        dd 0x3f19f1bd
ac97snd_LCPI9_6:
        dd 0x3f6664d7
ac97snd_LCPI9_7:
        dd 0x3fa73d75
ac97snd_LCPI9_8:
        dd 0x402406cf
mp3d_synth_granule:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 392
        mov qword[rbp - 368], rcx
        mov qword[rbp - 88], rdi
        xor eax, eax
        test edx, edx
        mov ecx, 0
        mov qword[rbp - 96], rdx
        cmovg ecx, edx
        mov qword[rbp - 48], rcx
        mov qword[rbp - 344], rsi
        mov ecx, esi
        mov qword[rbp - 104], rcx
        lea rdi, [mp3dec_decode_frame.scratch+4040]
        lea rsi, [mp3dec_decode_frame.scratch+2960]
        push 25
        pop r8
        movss xmm0, dword[ac97snd_LCPI9_0]
        movss xmm1, dword[ac97snd_LCPI9_1]
        movss xmm4, dword[ac97snd_LCPI9_4]
        movss xmm5, dword[ac97snd_LCPI9_5]
        movss xmm6, dword[ac97snd_LCPI9_6]
        movss xmm7, dword[ac97snd_LCPI9_7]
        movss xmm8, dword[ac97snd_LCPI9_8]
        lea r9, [mp3d_DCT_II.g_sec]
ac97snd_LBB9_1:
        cmp rax, qword[rbp - 48]
        je ac97snd_LBB9_13
        imul rcx, rax, 2304
        lea rdx, [mp3dec_decode_frame.scratch]
        lea r10, [rcx + rdx]
        add r10, 2960
        mov r11, rsi
        mov rdx, rdi
        xor r14d, r14d
ac97snd_LBB9_3:
        cmp r14, qword[rbp - 104]
        je ac97snd_LBB9_12
        lea r15, [r10 + 4*r14]
        xor r12d, r12d
        mov r13, r11
        mov rbx, rdx
        xor ecx, ecx
ac97snd_LBB9_5:
        cmp rcx, 96
        je ac97snd_LBB9_6
        movss xmm2, dword[r13]
        movss xmm9, dword[rbx]
        movss xmm10, dword[r13 + 1152]
        movss xmm11, dword[rbx + 1152]
        movaps xmm12, xmm2
        addss xmm12, xmm11
        movaps xmm13, xmm9
        addss xmm13, xmm10
        subss xmm9, xmm10
        mulss xmm9, dword[rcx + r9]
        subss xmm2, xmm11
        mulss xmm2, dword[rcx + r9 + 4]
        movaps xmm10, xmm13
        addss xmm10, xmm12
        movss dword[rbp + r12 - 256], xmm10
        subss xmm12, xmm13
        movss xmm10, dword[rcx + r9 + 8]
        mulss xmm12, xmm10
        movss dword[rbp + r12 - 224], xmm12
        movaps xmm11, xmm9
        addss xmm11, xmm2
        movss dword[rbp + r12 - 192], xmm11
        subss xmm2, xmm9
        mulss xmm2, xmm10
        movss dword[rbp + r12 - 160], xmm2
        add rcx, 12
        add rbx, -72
        add r13, 72
        add r12, 4
        jmp ac97snd_LBB9_5
ac97snd_LBB9_6:
        xor r12d, r12d
ac97snd_LBB9_7:
        cmp r12d, 128
        je ac97snd_LBB9_8
        movss xmm12, dword[rbp + r12 - 256]
        movss xmm3, dword[rbp + r12 - 252]
        movss xmm9, dword[rbp + r12 - 248]
        movss xmm15, dword[rbp + r12 - 244]
        movss xmm10, dword[rbp + r12 - 240]
        movss xmm11, dword[rbp + r12 - 236]
        movss xmm2, dword[rbp + r12 - 232]
        movss xmm14, dword[rbp + r12 - 228]
        movaps xmm13, xmm12
        subss xmm13, xmm14
        addss xmm12, xmm14
        movaps xmm14, xmm3
        subss xmm14, xmm2
        addss xmm3, xmm2
        movaps xmm2, xmm9
        subss xmm2, xmm11
        addss xmm9, xmm11
        movaps xmm11, xmm15
        subss xmm11, xmm10
        addss xmm15, xmm10
        movaps xmm10, xmm12
        subss xmm10, xmm15
        addss xmm15, xmm12
        movaps xmm12, xmm3
        subss xmm12, xmm9
        addss xmm9, xmm3
        movaps xmm3, xmm9
        addss xmm3, xmm15
        movss dword[rbp + r12 - 256], xmm3
        subss xmm15, xmm9
        mulss xmm15, xmm0
        movss dword[rbp + r12 - 240], xmm15
        addss xmm11, xmm2
        addss xmm2, xmm14
        mulss xmm2, xmm0
        addss xmm14, xmm13
        movaps xmm3, xmm14
        mulss xmm3, xmm1
        subss xmm11, xmm3
        movaps xmm15, xmm11
        mulss xmm15, dword[ac97snd_LCPI9_2]
        addss xmm15, xmm14
        movaps xmm14, xmm13
        subss xmm14, xmm2
        addss xmm2, xmm13
        movaps xmm9, xmm2
        addss xmm9, xmm15
        subss xmm2, xmm15
        mulss xmm15, xmm1
        subss xmm11, xmm15
        addss xmm12, xmm10
        mulss xmm12, xmm0
        mulss xmm9, dword[ac97snd_LCPI9_3]
        movss dword[rbp + r12 - 252], xmm9
        movaps xmm3, xmm10
        addss xmm3, xmm12
        mulss xmm3, xmm4
        movss dword[rbp + r12 - 248], xmm3
        movaps xmm3, xmm14
        subss xmm3, xmm11
        mulss xmm3, xmm5
        movss dword[rbp + r12 - 244], xmm3
        addss xmm14, xmm11
        mulss xmm14, xmm6
        movss dword[rbp + r12 - 236], xmm14
        subss xmm10, xmm12
        mulss xmm10, xmm7
        movss dword[rbp + r12 - 232], xmm10
        mulss xmm2, xmm8
        movss dword[rbp + r12 - 228], xmm2
        add r12, 32
        jmp ac97snd_LBB9_7
ac97snd_LBB9_8:
        mov rcx, r8
ac97snd_LBB9_9:
        cmp rcx, 32
        je ac97snd_LBB9_11
        movss xmm2, dword[rbp + 4*rcx - 356]
        movss dword[r15], xmm2
        movss xmm2, dword[rbp + 4*rcx - 260]
        movss xmm3, dword[rbp + 4*rcx - 256]
        movss xmm9, dword[rbp + 4*rcx - 292]
        addss xmm9, xmm2
        addss xmm9, xmm3
        movss xmm10, dword[rbp + 4*rcx - 324]
        addss xmm10, dword[rbp + 4*rcx - 320]
        movss dword[r15 + 72], xmm9
        movss dword[r15 + 144], xmm10
        addss xmm2, dword[rbp + 4*rcx - 288]
        addss xmm2, xmm3
        movss dword[r15 + 216], xmm2
        add r15, 288
        inc rcx
        jmp ac97snd_LBB9_9
ac97snd_LBB9_11:
        movss xmm2, dword[rbp - 228]
        movss dword[r15], xmm2
        movss xmm2, dword[rbp - 132]
        movss xmm3, dword[rbp - 164]
        addss xmm3, xmm2
        movss dword[r15 + 72], xmm3
        movss xmm3, dword[rbp - 196]
        movss dword[r15 + 144], xmm3
        movss dword[r15 + 216], xmm2
        inc r14
        add rdx, 4
        add r11, 4
        jmp ac97snd_LBB9_3
ac97snd_LBB9_12:
        inc rax
        mov ecx, 2304
        add rdi, rcx
        add rsi, rcx
        jmp ac97snd_LBB9_1
ac97snd_LBB9_13:
        lea rdi, [mp3dec_decode_frame.scratch+7728]
        mov edx, 3840
        mov rsi, qword[rbp - 88]
        call memcpy
        mov rsi, qword[rbp - 96]
        mov eax, esi
        shl eax, 5
        lea ecx, [rsi - 1]
        imul edx, ecx, 576
        movsxd rdx, edx
        mov qword[rbp - 360], rdx
        movsxd rcx, ecx
        mov qword[rbp - 352], rcx
        cdqe
        mov qword[rbp - 320], rax
        movsxd rax, esi
        mov qword[rbp - 72], rax
        lea rax, [mp3dec_decode_frame.scratch+11792]
        mov qword[rbp - 312], rax
        lea rsi, [mp3dec_decode_frame.scratch+11536]
        lea rax, [mp3dec_decode_frame.scratch+11280]
        mov qword[rbp - 304], rax
        lea rax, [mp3dec_decode_frame.scratch+11024]
        mov qword[rbp - 296], rax
        lea rax, [mp3dec_decode_frame.scratch+10768]
        mov qword[rbp - 288], rax
        lea rax, [mp3dec_decode_frame.scratch+10512]
        mov qword[rbp - 280], rax
        lea rax, [mp3dec_decode_frame.scratch+10256]
        mov qword[rbp - 272], rax
        lea rax, [mp3dec_decode_frame.scratch+10000]
        mov qword[rbp - 264], rax
        xor ebx, ebx
ac97snd_LBB9_14:
        cmp rbx, qword[rbp - 104]
        jae ac97snd_LBB9_43
        lea r15, [mp3dec_decode_frame.scratch]
        lea rdx, [r15 + 4*rbx]
        add rdx, 2960
        mov rax, rbx
        imul rax, qword[rbp - 320]
        mov rcx, qword[rbp - 368]
        mov qword[rbp - 328], rsi
        lea r13, [rcx + 2*rax]
        mov qword[rbp - 376], rbx
        shl rbx, 8
        lea rsi, [rbx + r15]
        add rsi, 7728
        mov rax, qword[rbp - 360]
        lea rcx, [rdx + 4*rax]
        mov qword[rbp - 384], rcx
        mov rcx, qword[rbp - 352]
        lea r12, [r13 + 2*rcx]
        movss xmm0, dword[rdx + 1152]
        movss dword[rsi + 4080], xmm0
        movss xmm0, dword[rdx + 4*rax + 1152]
        movss dword[rsi + 4084], xmm0
        movss xmm0, dword[rdx]
        movss dword[rsi + 4088], xmm0
        movss xmm0, dword[rdx + 4*rax]
        movss dword[rsi + 4092], xmm0
        movss xmm0, dword[rdx + 1156]
        movss dword[rsi + 4336], xmm0
        movss xmm0, dword[rdx + 4*rax + 1156]
        movss dword[rsi + 4340], xmm0
        movss xmm0, dword[rdx + 4]
        movss dword[rsi + 4344], xmm0
        mov qword[rbp - 400], rdx
        movss xmm0, dword[rdx + 4*rax + 4]
        mov qword[rbp - 392], rsi
        movss dword[rsi + 4348], xmm0
        lea rax, [rbx + r15 + 7968]
        mov qword[rbp - 48], rax
        lea rdx, [rbx + r15 + 7972]
        mov rdi, r12
        mov r14, qword[rbp - 96]
        mov esi, r14d
        call mp3d_synth_pair
        mov qword[rbp - 80], r12
        mov r15, qword[rbp - 320]
        lea rdi, [r12 + 2*r15]
        lea rax, [mp3dec_decode_frame.scratch]
        lea r12, [rbx + rax]
        add r12, 8224
        lea rdx, [rbx + rax]
        add rdx, 8228
        mov esi, r14d
        call mp3d_synth_pair
        mov rdi, r13
        mov esi, r14d
        mov rdx, qword[rbp - 48]
        call mp3d_synth_pair
        mov qword[rbp - 120], r13
        lea rdi, [2*r15]
        add rdi, r13
        mov esi, r14d
        mov rdx, r12
        call mp3d_synth_pair
        mov r8, qword[rbp - 264]
        mov r9, qword[rbp - 272]
        mov r10, qword[rbp - 280]
        mov r11, qword[rbp - 288]
        mov r12, qword[rbp - 296]
        mov r15, qword[rbp - 304]
        mov r13, qword[rbp - 328]
        mov r14, qword[rbp - 312]
        push 14
        pop rbx
        lea rax, [mp3d_synth.g_win]
        mov qword[rbp - 336], rax
ac97snd_LBB9_16:
        test rbx, rbx
        js ac97snd_LBB9_42
        push 31
        pop rax
        sub rax, rbx
        imul rax, rax, 72
        mov rdx, qword[rbp - 400]
        movss xmm0, dword[rdx + rax]
        mov rcx, rbx
        shl rcx, 4
        mov rsi, qword[rbp - 392]
        movss dword[rsi + rcx + 3840], xmm0
        mov rdi, qword[rbp - 384]
        movss xmm0, dword[rdi + rax]
        movss dword[rsi + rcx + 3844], xmm0
        movss xmm0, dword[rdx + rax + 4]
        movss dword[rsi + rcx + 3848], xmm0
        movss xmm0, dword[rdi + rax + 4]
        movss dword[rsi + rcx + 3852], xmm0
        imul rax, rbx, 72
        movss xmm0, dword[rdx + rax + 76]
        movss dword[rsi + rcx + 4096], xmm0
        movss xmm0, dword[rdi + rax + 76]
        movss dword[rsi + rcx + 4100], xmm0
        movss xmm0, dword[rdx + rax + 72]
        movss dword[rsi + rcx + 3592], xmm0
        movss xmm0, dword[rdi + rax + 72]
        movss dword[rsi + rcx + 3596], xmm0
        mov rcx, qword[rbp - 336]
        movss xmm0, dword[rcx]
        movss xmm1, dword[rcx + 4]
        xor eax, eax
ac97snd_LBB9_18:
        cmp rax, 4
        je ac97snd_LBB9_20
        movss xmm2, dword[r14 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r14 + 4*rax - 3840]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        movss dword[rbp + 4*rax - 64], xmm5
        mulss xmm2, xmm0
        mulss xmm4, xmm1
        subss xmm2, xmm4
        movss dword[rbp + 4*rax - 256], xmm2
        inc rax
        jmp ac97snd_LBB9_18
ac97snd_LBB9_20:
        movss xmm0, dword[rcx + 8]
        movss xmm1, dword[rcx + 12]
        xor eax, eax
ac97snd_LBB9_21:
        cmp rax, 4
        je ac97snd_LBB9_23
        movss xmm2, dword[r13 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r13 + 4*rax - 3328]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 64]
        movss dword[rbp + 4*rax - 64], xmm5
        mulss xmm4, xmm1
        mulss xmm2, xmm0
        subss xmm4, xmm2
        addss xmm4, dword[rbp + 4*rax - 256]
        movss dword[rbp + 4*rax - 256], xmm4
        inc rax
        jmp ac97snd_LBB9_21
ac97snd_LBB9_23:
        movss xmm0, dword[rcx + 16]
        movss xmm1, dword[rcx + 20]
        xor eax, eax
ac97snd_LBB9_24:
        cmp rax, 4
        je ac97snd_LBB9_26
        movss xmm2, dword[r15 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r15 + 4*rax - 2816]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 64]
        movss dword[rbp + 4*rax - 64], xmm5
        mulss xmm2, xmm0
        mulss xmm4, xmm1
        subss xmm2, xmm4
        addss xmm2, dword[rbp + 4*rax - 256]
        movss dword[rbp + 4*rax - 256], xmm2
        inc rax
        jmp ac97snd_LBB9_24
ac97snd_LBB9_26:
        movss xmm0, dword[rcx + 24]
        movss xmm1, dword[rcx + 28]
        xor eax, eax
ac97snd_LBB9_27:
        cmp rax, 4
        je ac97snd_LBB9_29
        movss xmm2, dword[r12 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r12 + 4*rax - 2304]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 64]
        movss dword[rbp + 4*rax - 64], xmm5
        mulss xmm4, xmm1
        mulss xmm2, xmm0
        subss xmm4, xmm2
        addss xmm4, dword[rbp + 4*rax - 256]
        movss dword[rbp + 4*rax - 256], xmm4
        inc rax
        jmp ac97snd_LBB9_27
ac97snd_LBB9_29:
        movss xmm0, dword[rcx + 32]
        movss xmm1, dword[rcx + 36]
        xor eax, eax
ac97snd_LBB9_30:
        cmp rax, 4
        je ac97snd_LBB9_32
        movss xmm2, dword[r11 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r11 + 4*rax - 1792]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 64]
        movss dword[rbp + 4*rax - 64], xmm5
        mulss xmm2, xmm0
        mulss xmm4, xmm1
        subss xmm2, xmm4
        addss xmm2, dword[rbp + 4*rax - 256]
        movss dword[rbp + 4*rax - 256], xmm2
        inc rax
        jmp ac97snd_LBB9_30
ac97snd_LBB9_32:
        movss xmm0, dword[rcx + 40]
        movss xmm1, dword[rcx + 44]
        xor eax, eax
ac97snd_LBB9_33:
        cmp rax, 4
        je ac97snd_LBB9_35
        movss xmm2, dword[r10 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r10 + 4*rax - 1280]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 64]
        movss dword[rbp + 4*rax - 64], xmm5
        mulss xmm4, xmm1
        mulss xmm2, xmm0
        subss xmm4, xmm2
        addss xmm4, dword[rbp + 4*rax - 256]
        movss dword[rbp + 4*rax - 256], xmm4
        inc rax
        jmp ac97snd_LBB9_33
ac97snd_LBB9_35:
        movss xmm0, dword[rcx + 48]
        movss xmm1, dword[rcx + 52]
        xor eax, eax
ac97snd_LBB9_36:
        cmp rax, 4
        je ac97snd_LBB9_38
        movss xmm2, dword[r9 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r9 + 4*rax - 768]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 64]
        movss dword[rbp + 4*rax - 64], xmm5
        mulss xmm2, xmm0
        mulss xmm4, xmm1
        subss xmm2, xmm4
        addss xmm2, dword[rbp + 4*rax - 256]
        movss dword[rbp + 4*rax - 256], xmm2
        inc rax
        jmp ac97snd_LBB9_36
ac97snd_LBB9_38:
        movss xmm0, dword[rcx + 56]
        movss xmm1, dword[rcx + 60]
        xor eax, eax
ac97snd_LBB9_39:
        cmp rax, 4
        je ac97snd_LBB9_41
        movss xmm2, dword[r8 + 4*rax - 256]
        movss xmm3, dword[r8 + 4*rax]
        movaps xmm4, xmm1
        mulss xmm4, xmm3
        movaps xmm5, xmm0
        mulss xmm5, xmm2
        addss xmm5, xmm4
        addss xmm5, dword[rbp + 4*rax - 64]
        movss dword[rbp + 4*rax - 64], xmm5
        mulss xmm2, xmm1
        mulss xmm3, xmm0
        subss xmm2, xmm3
        addss xmm2, dword[rbp + 4*rax - 256]
        movss dword[rbp + 4*rax - 256], xmm2
        inc rax
        jmp ac97snd_LBB9_39
ac97snd_LBB9_41:
        add rcx, 64
        mov qword[rbp - 336], rcx
        movss xmm0, dword[rbp - 252]
        mov qword[rbp - 432], r8
        mov qword[rbp - 424], r9
        mov qword[rbp - 416], r10
        mov qword[rbp - 408], r11
        call mp3d_scale_pcm
        mov qword[rbp - 48], rbx
        push 15
        pop rbx
        sub rbx, qword[rbp - 48]
        imul rbx, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*rbx], ax
        movss xmm0, dword[rbp - 60]
        call mp3d_scale_pcm
        mov rcx, qword[rbp - 48]
        lea rdx, [rcx + 17]
        imul rdx, qword[rbp - 72]
        mov qword[rbp - 112], rdx
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*rdx], ax
        movss xmm0, dword[rbp - 256]
        call mp3d_scale_pcm
        mov rcx, qword[rbp - 120]
        mov word[rcx + 2*rbx], ax
        mov rbx, rcx
        movss xmm0, dword[rbp - 64]
        call mp3d_scale_pcm
        mov rcx, qword[rbp - 112]
        mov word[rbx + 2*rcx], ax
        movss xmm0, dword[rbp - 244]
        call mp3d_scale_pcm
        push 47
        pop rbx
        sub rbx, qword[rbp - 48]
        imul rbx, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*rbx], ax
        movss xmm0, dword[rbp - 52]
        call mp3d_scale_pcm
        mov rcx, qword[rbp - 48]
        lea rdx, [rcx + 49]
        imul rdx, qword[rbp - 72]
        mov qword[rbp - 112], rdx
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*rdx], ax
        movss xmm0, dword[rbp - 248]
        call mp3d_scale_pcm
        mov rcx, qword[rbp - 120]
        mov word[rcx + 2*rbx], ax
        mov rbx, qword[rbp - 48]
        movss xmm0, dword[rbp - 56]
        call mp3d_scale_pcm
        mov r11, qword[rbp - 408]
        mov r10, qword[rbp - 416]
        mov r9, qword[rbp - 424]
        mov r8, qword[rbp - 432]
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 112]
        mov word[rcx + 2*rdx], ax
        dec rbx
        add r14, -16
        add r13, -16
        add r15, -16
        add r12, -16
        add r11, -16
        add r10, -16
        add r9, -16
        add r8, -16
        jmp ac97snd_LBB9_16
ac97snd_LBB9_42:
        mov rbx, qword[rbp - 376]
        add rbx, 2
        mov eax, 512
        add qword[rbp - 312], rax
        mov rsi, qword[rbp - 328]
        add rsi, rax
        add qword[rbp - 304], rax
        add qword[rbp - 296], rax
        add qword[rbp - 288], rax
        add qword[rbp - 280], rax
        add qword[rbp - 272], rax
        add qword[rbp - 264], rax
        jmp ac97snd_LBB9_14
ac97snd_LBB9_43:
        cmp dword[rbp - 96], 1
        jne ac97snd_LBB9_47
        mov rax, qword[rbp - 104]
        shl rax, 8
        lea rcx, [mp3dec_decode_frame.scratch]
        add rax, rcx
        add rax, 7728
        xor ecx, ecx
        mov rdx, qword[rbp - 88]
ac97snd_LBB9_45:
        cmp rcx, 959
        ja ac97snd_LBB9_48
        movss xmm0, dword[rax + 4*rcx]
        movss dword[rdx + 4*rcx], xmm0
        add rcx, 2
        jmp ac97snd_LBB9_45
ac97snd_LBB9_47:
        mov rax, qword[rbp - 344]
        shl eax, 6
        lea rcx, [mp3dec_decode_frame.scratch]
        lea rsi, [rcx + 4*rax]
        add rsi, 7728
        mov edx, 3840
        mov rdi, qword[rbp - 88]
        add rsp, 392
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp memcpy
ac97snd_LBB9_48:
        add rsp, 392
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xm_prescan_module:
        cmp esi, 10
        jb ac97snd_LBB10_9
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdx
        mov r14d, esi
        mov r15, rdi
        lea rsi, [rdi + 2]
        lea rdi, [ac97snd_L_str]
        push 8
        pop rdx
        call memcmp
        test eax, eax
        je ac97snd_LBB10_11
        cmp r14d, 60
        jb ac97snd_LBB10_101
        lea rdi, [ac97snd_L_str_1]
        push 17
        pop rdx
        mov rsi, r15
        call memcmp
        test eax, eax
        jne ac97snd_LBB10_15
        cmp byte[r15 + 37], 26
        jne ac97snd_LBB10_15
        cmp byte[r15 + 59], 1
        jne ac97snd_LBB10_15
        cmp byte[r15 + 58], 4
        jne ac97snd_LBB10_15
        mov byte[rbx + 4], 1
        mov rdi, r15
        mov esi, r14d
        mov rdx, rbx
        xor ecx, ecx
        call xm_prescan_xm0104
        test al, al
        jne ac97snd_LBB10_95
        mov byte[rbx + 4], 2
        push 1
        pop rcx
        mov rdi, r15
        mov esi, r14d
        mov rdx, rbx
        call xm_prescan_xm0104
        test al, al
        jne ac97snd_LBB10_95
        jmp ac97snd_LBB10_101
ac97snd_LBB10_9:
        xor eax, eax
        ret
ac97snd_LBB10_11:
        mov byte[rbx + 4], 0
        xor eax, eax
        cmp byte[r15 + 1], 0
        jne ac97snd_LBB10_102
        mov ecx, 0
        mov edx, 0
        cmp r14d, 13
        jb ac97snd_LBB10_61
        movzx edx, byte[r15 + 12]
        xor ecx, ecx
        cmp r14d, 13
        jne ac97snd_LBB10_49
        mov eax, edx
        xor edx, edx
        jmp ac97snd_LBB10_61
ac97snd_LBB10_15:
        cmp r14d, 96
        jb ac97snd_LBB10_101
        lea rsi, [r15 + 29]
        lea rdi, [ac97snd_L_str_2]
        push 3
        pop rdx
        call memcmp
        test eax, eax
        jne ac97snd_LBB10_18
        lea rsi, [r15 + 44]
        lea rdi, [ac97snd_L_str_3]
        push 4
        pop rdx
        call memcmp
        test eax, eax
        je ac97snd_LBB10_52
ac97snd_LBB10_18:
        cmp r14d, 1084
        jb ac97snd_LBB10_101
        mov byte[rbx + 19], 31
        mov byte[rbx + 4], 3
        lea r12, [r15 + 1080]
        mov r13b, byte[r15 + 1080]
        mov al, byte[r15 + 1081]
        mov qword[rbp - 48], rax
        mov al, byte[r15 + 1083]
        mov qword[rbp - 56], rax
        lea rdi, [ac97snd_L_str_4]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ac97snd_LBB10_34
        lea rdi, [ac97snd_L_str_5]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ac97snd_LBB10_34
        lea rdi, [ac97snd_L_str_6]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ac97snd_LBB10_34
        lea rdi, [ac97snd_L_str_7]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ac97snd_LBB10_73
        lea rdi, [ac97snd_L_str_8]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ac97snd_LBB10_73
        lea rdi, [ac97snd_L_str_9]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ac97snd_LBB10_73
        lea rdi, [ac97snd_L_str_10]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ac97snd_LBB10_141
        lea eax, [r13 - 49]
        cmp al, 8
        ja ac97snd_LBB10_31
        lea rsi, [r15 + 1081]
        lea rdi, [ac97snd_L_str_11]
        push 3
        pop rdx
        call memcmp
        test eax, eax
        je ac97snd_LBB10_33
        mov rax, qword[rbp - 48]
        add eax, -48
        cmp al, 9
        ja ac97snd_LBB10_31
        lea rsi, [r15 + 1082]
        lea rdi, [ac97snd_L_str_12]
        push 2
        pop rdx
        mov qword[rbp - 64], rsi
        call memcmp
        test eax, eax
        je ac97snd_LBB10_142
        lea rdi, [ac97snd_L_str_13]
        push 2
        pop rdx
        mov rsi, qword[rbp - 64]
        call memcmp
        test eax, eax
        je ac97snd_LBB10_142
ac97snd_LBB10_31:
        mov r13, qword[rbp - 56]
        lea eax, [r13 - 49]
        cmp al, 8
        ja ac97snd_LBB10_101
        lea rdi, [ac97snd_L_str_14]
        push 3
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        jne ac97snd_LBB10_101
ac97snd_LBB10_33:
        add r13b, -48
        mov byte[rbx + 18], r13b
        jmp ac97snd_LBB10_35
ac97snd_LBB10_34:
        mov byte[rbx + 18], 4
ac97snd_LBB10_35:
        xor ecx, ecx
ac97snd_LBB10_36:
        mov word[rbx + 14], 31
        xor edx, edx
        push 49
        pop rsi
        xor eax, eax
ac97snd_LBB10_37:
        cmp rsi, 979
        je ac97snd_LBB10_41
        movzx edi, byte[r15 + rsi - 7]
        movzx r8d, byte[r15 + rsi - 6]
        shl edi, 9
        lea edi, [rdi + 2*r8]
        movzx r8d, word[r15 + rsi - 1]
        rol r8w, 8
        cmp r8w, 2
        jb ac97snd_LBB10_40
        movzx r8d, r8w
        movzx r9d, byte[r15 + rsi - 2]
        movzx r10d, byte[r15 + rsi - 3]
        shl r10d, 9
        lea r9d, [r10 + 2*r9]
        add r8d, r8d
        mov r10d, edi
        sub r10d, r9d
        cmp r8d, r10d
        cmova r8d, edx
        add r8d, r9d
        cmp edi, r9d
        cmovae edi, r8d
ac97snd_LBB10_40:
        add eax, edi
        add rsi, 30
        jmp ac97snd_LBB10_37
ac97snd_LBB10_41:
        mov dword[rbx + 8], eax
        movzx edx, byte[r15 + 950]
        mov word[rbx + 16], dx
        and word[rbx + 12], 0
        xor esi, esi
        xor edx, edx
ac97snd_LBB10_42:
        cmp rsi, 128
        je ac97snd_LBB10_46
        movzx edi, byte[r15 + rsi + 952]
        cmp dx, di
        ja ac97snd_LBB10_45
        movzx edx, di
        inc edx
        mov word[rbx + 12], dx
ac97snd_LBB10_45:
        inc rsi
        jmp ac97snd_LBB10_42
ac97snd_LBB10_46:
        test cl, cl
        je ac97snd_LBB10_48
        inc edx
        movzx edx, dx
        shr edx, 1
        mov word[rbx + 12], dx
ac97snd_LBB10_48:
        movzx ecx, dx
        mov edx, ecx
        shl edx, 6
        shr ecx, 10
        mov byte[rbx + 7], cl
        mov word[rbx + 5], dx
        add eax, 1084
        cmp r14d, eax
        jae ac97snd_LBB10_95
        jmp ac97snd_LBB10_101
ac97snd_LBB10_49:
        movzx eax, byte[r15 + 13]
        shl eax, 8
        or eax, edx
        xor edx, edx
        cmp r14d, 15
        jb ac97snd_LBB10_60
        mov cl, byte[r15 + 14]
        je ac97snd_LBB10_61
        movzx edx, byte[r15 + 15]
        shl edx, 8
        jmp ac97snd_LBB10_61
ac97snd_LBB10_52:
        mov byte[rbx + 4], 5
        and word[rbx + 16], 0
        movzx edx, word[r15 + 32]
        xor eax, eax
        xor ecx, ecx
ac97snd_LBB10_53:
        movzx esi, cl
        cmp edx, esi
        jbe ac97snd_LBB10_68
        mov esi, esi
        add rsi, 96
        cmp esi, r14d
        jae ac97snd_LBB10_57
        movzx esi, byte[r15 + rsi]
        cmp esi, 254
        je ac97snd_LBB10_59
        cmp esi, 255
        je ac97snd_LBB10_68
ac97snd_LBB10_57:
        cmp ax, 256
        je ac97snd_LBB10_101
        inc eax
        mov word[rbx + 16], ax
ac97snd_LBB10_59:
        inc cl
        jmp ac97snd_LBB10_53
ac97snd_LBB10_60:
        xor ecx, ecx
ac97snd_LBB10_61:
        movzx ecx, cl
        or ecx, edx
        shl ecx, 16
        or ecx, eax
        xor eax, eax
        cmp ecx, 16777215
        ja ac97snd_LBB10_102
        mov word[rbx + 5], cx
        shr ecx, 16
        mov byte[rbx + 7], cl
        mov ecx, 0
        mov edx, 0
        cmp r14d, 17
        jb ac97snd_LBB10_75
        movzx edx, byte[r15 + 16]
        xor ecx, ecx
        cmp r14d, 17
        jne ac97snd_LBB10_65
        mov eax, edx
        xor edx, edx
        jmp ac97snd_LBB10_75
ac97snd_LBB10_65:
        movzx eax, byte[r15 + 17]
        shl eax, 8
        or eax, edx
        xor edx, edx
        cmp r14d, 19
        jb ac97snd_LBB10_74
        mov cl, byte[r15 + 18]
        je ac97snd_LBB10_75
        movzx edx, byte[r15 + 19]
        shl edx, 8
        jmp ac97snd_LBB10_75
ac97snd_LBB10_68:
        movzx esi, byte[r15 + 34]
        movzx eax, byte[r15 + 35]
        mov ecx, eax
        shl ecx, 8
        or ecx, esi
        mov word[rbx + 14], cx
        test al, al
        jne ac97snd_LBB10_101
        movzx ecx, word[r15 + 36]
        mov word[rbx + 12], cx
        xor eax, eax
        cmp cx, 256
        ja ac97snd_LBB10_102
        mov byte[rbx + 19], sil
        shl ecx, 6
        mov word[rbx + 5], cx
        mov byte[rbx + 7], 0
        push 1
        pop r8
        xor r9d, r9d
        xor edi, edi
ac97snd_LBB10_71:
        cmp r9, 32
        je ac97snd_LBB10_103
        mov cl, byte[r15 + r9 + 64]
        mov r10d, r8d
        shl r10d, cl
        cmp cl, 16
        cmovae r10d, eax
        or edi, r10d
        inc r9
        jmp ac97snd_LBB10_71
ac97snd_LBB10_73:
        mov byte[rbx + 18], 8
        jmp ac97snd_LBB10_35
ac97snd_LBB10_74:
        xor ecx, ecx
ac97snd_LBB10_75:
        movzx ecx, cl
        or ecx, edx
        shl ecx, 16
        or ecx, eax
        mov dword[rbx + 8], ecx
        cmp r14d, 21
        jb ac97snd_LBB10_78
        movzx eax, byte[r15 + 20]
        jne ac97snd_LBB10_80
        mov word[rbx + 12], ax
        jmp ac97snd_LBB10_83
ac97snd_LBB10_78:
        and dword[rbx + 12], 0
        cmp r14d, 10
        jne ac97snd_LBB10_84
        xor eax, eax
        jmp ac97snd_LBB10_85
ac97snd_LBB10_80:
        movzx ecx, byte[r15 + 21]
        shl ecx, 8
        movzx eax, ax
        or eax, ecx
        mov word[rbx + 12], ax
        cmp r14d, 23
        jb ac97snd_LBB10_83
        movzx eax, byte[r15 + 22]
        jne ac97snd_LBB10_86
        xor ecx, ecx
        jmp ac97snd_LBB10_87
ac97snd_LBB10_83:
        xor eax, eax
        jmp ac97snd_LBB10_88
ac97snd_LBB10_84:
        movzx eax, byte[r15 + 10]
        cmp r14d, 11
        jne ac97snd_LBB10_89
ac97snd_LBB10_85:
        mov word[rbx + 16], ax
        mov byte[rbx + 18], 0
        jmp ac97snd_LBB10_93
ac97snd_LBB10_86:
        movzx ecx, byte[r15 + 23]
        shl ecx, 8
ac97snd_LBB10_87:
        movzx eax, ax
        or eax, ecx
ac97snd_LBB10_88:
        mov word[rbx + 14], ax
        movzx eax, byte[r15 + 10]
ac97snd_LBB10_89:
        movzx ecx, byte[r15 + 11]
        shl ecx, 8
        movzx eax, ax
        or eax, ecx
        mov word[rbx + 16], ax
        cmp r14d, 26
        jb ac97snd_LBB10_91
        mov al, byte[r15 + 25]
        mov byte[rbx + 18], al
        jmp ac97snd_LBB10_92
ac97snd_LBB10_91:
        mov byte[rbx + 18], 0
        cmp r14d, 25
        jne ac97snd_LBB10_93
ac97snd_LBB10_92:
        mov al, byte[r15 + 24]
        jmp ac97snd_LBB10_94
ac97snd_LBB10_93:
        xor eax, eax
ac97snd_LBB10_94:
        mov byte[rbx + 19], al
ac97snd_LBB10_95:
        movzx ecx, word[rbx + 12]
        movzx eax, word[rbx + 5]
        movzx edx, byte[rbx + 7]
        shl edx, 16
        or rdx, rax
        movzx eax, byte[rbx + 18]
        imul rdx, rax
        lea rdx, [rdx + 4*rdx]
        lea rdx, [rdx + 4*rcx]
        add rdx, 616
        mov rcx, rdx
        shr rcx, 32
        jne ac97snd_LBB10_101
        movzx ecx, byte[rbx + 19]
        imul rcx, rcx, 304
        add rcx, rdx
        mov rdx, rcx
        shr rdx, 32
        jne ac97snd_LBB10_101
        movzx edx, word[rbx + 14]
        shl edx, 4
        add rdx, rcx
        mov rcx, rdx
        shr rcx, 32
        jne ac97snd_LBB10_101
        mov ecx, dword[rbx + 8]
        lea rcx, [rdx + 2*rcx]
        mov rdx, rcx
        shr rdx, 32
        jne ac97snd_LBB10_101
        imul rax, rax, 1136
        add rcx, rax
        mov rax, rcx
        shr rax, 32
        jne ac97snd_LBB10_101
        movzx eax, word[rbx + 16]
        shl eax, 8
        add rax, rcx
        mov rcx, rax
        shr rcx, 32
        setne cl
        cmp eax, 134217729
        setae dl
        or dl, cl
        je ac97snd_LBB10_140
ac97snd_LBB10_101:
        xor eax, eax
ac97snd_LBB10_102:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB10_103:
        mov eax, edi
        shr eax, 1
        and eax, 21845
        sub edi, eax
        mov eax, 13107
        mov ecx, edi
        and ecx, eax
        shr edi, 2
        and edi, eax
        add edi, ecx
        mov eax, edi
        shr eax, 4
        add eax, edi
        and eax, 3855
        mov ecx, eax
        shr ecx, 8
        add ecx, eax
        mov byte[rbx + 18], cl
        and dword[rbx + 8], 0
        add edx, 96
        mov r8d, r14d
        xor r9d, r9d
        mov qword[rbp - 88], r8
ac97snd_LBB10_104:
        sub rsi, 1
        jb ac97snd_LBB10_95
        xor eax, eax
        mov ecx, 0
        cmp rdx, r8
        jae ac97snd_LBB10_107
        movzx ecx, byte[r15 + rdx]
ac97snd_LBB10_107:
        lea rdi, [rdx + 1]
        cmp rdi, r8
        jae ac97snd_LBB10_109
        movzx eax, byte[r15 + rdx + 1]
        shl eax, 8
ac97snd_LBB10_109:
        or eax, ecx
        shl eax, 4
        cmp eax, r14d
        jae ac97snd_LBB10_139
        cmp byte[r15 + rax], 1
        jne ac97snd_LBB10_139
        mov dword[rbp - 68], r9d
        mov r9d, eax
        lea rax, [r9 + 16]
        xor ecx, ecx
        mov edi, 0
        cmp eax, r14d
        jae ac97snd_LBB10_113
        movzx edi, byte[r15 + rax]
ac97snd_LBB10_113:
        lea rax, [r9 + 17]
        cmp eax, r14d
        jae ac97snd_LBB10_115
        movzx ecx, byte[r15 + rax]
        shl ecx, 8
ac97snd_LBB10_115:
        lea rax, [r9 + 18]
        xor r8d, r8d
        mov r10d, 0
        cmp eax, r14d
        jae ac97snd_LBB10_117
        movzx r10d, byte[r15 + rax]
ac97snd_LBB10_117:
        lea rax, [r9 + 19]
        cmp eax, r14d
        jae ac97snd_LBB10_119
        movzx r8d, byte[r15 + rax]
        shl r8d, 8
ac97snd_LBB10_119:
        lea rax, [r9 + 20]
        xor r13d, r13d
        mov r11d, 0
        cmp eax, r14d
        jae ac97snd_LBB10_121
        movzx r11d, byte[r15 + rax]
ac97snd_LBB10_121:
        lea rax, [r9 + 21]
        cmp eax, r14d
        jae ac97snd_LBB10_123
        movzx r13d, byte[r15 + rax]
        shl r13d, 8
ac97snd_LBB10_123:
        lea rax, [r9 + 22]
        xor r12d, r12d
        mov dword[rbp - 56], 0
        cmp eax, r14d
        jae ac97snd_LBB10_125
        movzx eax, byte[r15 + rax]
        mov dword[rbp - 56], eax
ac97snd_LBB10_125:
        mov dword[rbp - 64], edi
        lea rax, [r9 + 23]
        cmp eax, r14d
        jae ac97snd_LBB10_127
        movzx r12d, byte[r15 + rax]
        shl r12d, 8
ac97snd_LBB10_127:
        lea rax, [r9 + 24]
        xor edi, edi
        mov dword[rbp - 48], 0
        cmp eax, r14d
        jae ac97snd_LBB10_129
        movzx eax, byte[r15 + rax]
        mov dword[rbp - 48], eax
ac97snd_LBB10_129:
        mov dword[rbp - 72], r11d
        mov dword[rbp - 76], r10d
        lea rax, [r9 + 25]
        cmp eax, r14d
        jae ac97snd_LBB10_131
        movzx edi, byte[r15 + rax]
        shl edi, 8
ac97snd_LBB10_131:
        lea r10, [r9 + 26]
        xor r11d, r11d
        mov eax, 0
        cmp r10d, r14d
        jae ac97snd_LBB10_133
        movzx eax, byte[r15 + r10]
ac97snd_LBB10_133:
        lea r10, [r9 + 27]
        cmp r10d, r14d
        jae ac97snd_LBB10_135
        movzx r11d, byte[r15 + r10]
        shl r11d, 8
ac97snd_LBB10_135:
        add r9, 31
        xor r10d, r10d
        cmp r9d, r14d
        jae ac97snd_LBB10_137
        movzx r10d, byte[r15 + r9]
ac97snd_LBB10_137:
        or ecx, dword[rbp - 64]
        or r8d, dword[rbp - 76]
        shl r8d, 16
        or r8d, ecx
        or r13d, dword[rbp - 72]
        or r12d, dword[rbp - 56]
        shl r12d, 16
        or r12d, r13d
        or edi, dword[rbp - 48]
        or r11d, eax
        shl r11d, 16
        or r11d, edi
        mov ecx, r10d
        shr cl, 2
        and cl, 1
        shr r8d, cl
        shr r12d, cl
        shr r11d, cl
        mov eax, r8d
        sub eax, r12d
        setb cl
        mov edi, r11d
        sub edi, r12d
        cmp edi, eax
        cmova r11d, r12d
        test cl, 1
        cmovne r11d, r8d
        test r10b, 1
        cmove r11d, r8d
        cmp r11d, 1048575
        ja ac97snd_LBB10_101
        mov r9d, dword[rbp - 68]
        add r9d, r11d
        mov dword[rbx + 8], r9d
        mov r8, qword[rbp - 88]
ac97snd_LBB10_139:
        add rdx, 2
        jmp ac97snd_LBB10_104
ac97snd_LBB10_140:
        mov dword[rbx], eax
        mov al, 1
        jmp ac97snd_LBB10_102
ac97snd_LBB10_141:
        mov byte[rbx + 18], 8
        mov byte[rbx + 4], 4
        mov cl, 1
        jmp ac97snd_LBB10_36
ac97snd_LBB10_142:
        movzx eax, r13b
        imul eax, eax, 10
        add al, byte[rbp - 48]
        add al, -16
        mov byte[rbx + 18], al
        jmp ac97snd_LBB10_35
xm_prescan_xm0104:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov r15d, esi
        lea eax, [r15 - 60]
        cmp eax, 20
        jb ac97snd_LBB11_1
        mov r12, rdi
        mov r13d, dword[rdi + 60]
        cmp r13d, 20
        setb sil
        cmp r13d, eax
        seta al
        or al, sil
        jne ac97snd_LBB11_1
        movzx ebx, word[r12 + 64]
        mov word[rdx + 16], bx
        test ebx, ebx
        je ac97snd_LBB11_1
        lea esi, [r13 - 20]
        xor eax, eax
        cmp esi, ebx
        jb ac97snd_LBB11_122
        movzx r8d, byte[r12 + 68]
        movzx esi, byte[r12 + 69]
        mov edi, esi
        shl edi, 8
        or edi, r8d
        test di, di
        je ac97snd_LBB11_122
        test sil, sil
        jne ac97snd_LBB11_1
        mov byte[rdx + 18], r8b
        movzx eax, word[r12 + 70]
        mov word[rdx + 12], ax
        mov dword[rbp - 56], eax
        cmp ax, 256
        jbe ac97snd_LBB11_8
ac97snd_LBB11_1:
        xor eax, eax
ac97snd_LBB11_122:
        and al, 1
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB11_8:
        cmp byte[r12 + 73], 0
        mov eax, 0
        jne ac97snd_LBB11_122
        mov dword[rbp - 44], 0
        mov al, byte[r12 + 72]
        movzx eax, al
        mov dword[rbp - 96], eax
        mov byte[rdx + 19], al
        and word[rdx + 14], 0
        and word[rdx + 5], 0
        mov byte[rdx + 7], 0
        mov qword[rbp - 80], rdx
        and dword[rdx + 8], 0
        movzx eax, di
        mov dword[rbp - 60], eax
        lea rsi, [r12 + 80]
        mov edx, 336
        cmp r15d, edx
        cmovb edx, r15d
        add edx, -80
        lea rdi, [rbp - 384]
        mov dword[rbp - 52], ecx
        call memcpy
        mov esi, dword[rbp - 52]
        add r13d, 60
        mov eax, dword[rbp - 56]
        mov ecx, eax
        mov dword[rbp - 48], 0
ac97snd_LBB11_10:
        sub cx, 1
        jb ac97snd_LBB11_45
        mov edx, r15d
        sub edx, r13d
        xor eax, eax
        cmp edx, 9
        jb ac97snd_LBB11_122
        mov word[rbp - 88], cx
        cmp r15d, r13d
        jbe ac97snd_LBB11_14
        mov eax, r13d
        movzx eax, byte[r12 + rax]
ac97snd_LBB11_14:
        lea ecx, [r13 + 1]
        xor edi, edi
        mov esi, 0
        cmp ecx, r15d
        jae ac97snd_LBB11_16
        mov ecx, ecx
        movzx esi, byte[r12 + rcx]
        shl esi, 8
ac97snd_LBB11_16:
        lea ecx, [r13 + 2]
        cmp ecx, r15d
        jae ac97snd_LBB11_18
        mov ecx, ecx
        movzx edi, byte[r12 + rcx]
ac97snd_LBB11_18:
        lea ecx, [r13 + 3]
        xor r14d, r14d
        cmp ecx, r15d
        jae ac97snd_LBB11_20
        mov ecx, ecx
        movzx r14d, byte[r12 + rcx]
        shl r14d, 8
ac97snd_LBB11_20:
        lea ecx, [r13 + 5]
        cmp ecx, r15d
        jae ac97snd_LBB11_21
        mov ecx, ecx
        movzx r8d, byte[r12 + rcx]
        jmp ac97snd_LBB11_23
ac97snd_LBB11_21:
        xor r8d, r8d
ac97snd_LBB11_23:
        lea ecx, [r13 + 6]
        xor r10d, r10d
        mov r9d, 0
        cmp ecx, r15d
        jae ac97snd_LBB11_25
        mov ecx, ecx
        movzx r9d, byte[r12 + rcx]
        shl r9d, 8
ac97snd_LBB11_25:
        lea ecx, [r13 + 7]
        cmp ecx, r15d
        jae ac97snd_LBB11_27
        mov ecx, ecx
        movzx r10d, byte[r12 + rcx]
ac97snd_LBB11_27:
        lea r11d, [r13 + 8]
        xor ecx, ecx
        cmp r11d, r15d
        jae ac97snd_LBB11_29
        mov ecx, r11d
        movzx ecx, byte[r12 + rcx]
        shl ecx, 8
ac97snd_LBB11_29:
        or esi, eax
        or r14d, edi
        shl r14d, 16
        or r14d, esi
        sub edx, r14d
        setb sil
        xor eax, eax
        cmp r14d, 9
        jb ac97snd_LBB11_122
        test sil, sil
        jne ac97snd_LBB11_122
        or ecx, r10d
        cmp ecx, edx
        ja ac97snd_LBB11_122
        movzx edx, r8w
        or edx, r9d
        test ecx, ecx
        je ac97snd_LBB11_34
        mov eax, edx
        add eax, -257
        cmp ax, -256
        jb ac97snd_LBB11_1
ac97snd_LBB11_34:
        mov esi, dword[rbp - 52]
        test sil, sil
        je ac97snd_LBB11_36
        test ecx, ecx
        je ac97snd_LBB11_36
        xor eax, eax
        cmp ecx, 1
        jne ac97snd_LBB11_122
        cmp r14d, 9
        jne ac97snd_LBB11_122
        lea eax, [r13 + 9]
        lea rdi, [r12 + rax]
        mov esi, r15d
        sub esi, eax
        movzx edx, dx
        mov dword[rbp - 64], edx
        imul edx, dword[rbp - 60]
        call xm_stripped_pattern_bytes
        mov ecx, eax
        cmp eax, 1
        setne al
        test ecx, ecx
        je ac97snd_LBB11_1
        mov edx, dword[rbp - 48]
        or dl, al
        mov dword[rbp - 48], edx
        mov esi, dword[rbp - 52]
        mov edx, dword[rbp - 64]
        jmp ac97snd_LBB11_41
ac97snd_LBB11_36:
        movzx edx, dx
ac97snd_LBB11_41:
        push 64
        pop rax
        test ecx, ecx
        je ac97snd_LBB11_43
        mov eax, edx
ac97snd_LBB11_43:
        cmp eax, 256
        ja ac97snd_LBB11_1
        mov edi, dword[rbp - 44]
        and edi, 16777215
        add edi, eax
        mov rdx, qword[rbp - 80]
        mov word[rdx + 5], di
        mov dword[rbp - 44], edi
        mov eax, edi
        shr eax, 16
        mov byte[rdx + 7], al
        add r14d, r13d
        add r14d, ecx
        mov r13d, r14d
        movzx ecx, word[rbp - 88]
        jmp ac97snd_LBB11_10
ac97snd_LBB11_45:
        cmp bx, 257
        mov rdi, qword[rbp - 80]
        jb ac97snd_LBB11_47
        mov word[rdi + 16], 256
        mov bx, 256
ac97snd_LBB11_47:
        movzx eax, bx
        xor ecx, ecx
        mov r8d, dword[rbp - 56]
ac97snd_LBB11_48:
        cmp rax, rcx
        je ac97snd_LBB11_51
        movzx edx, byte[rbp + rcx - 384]
        inc rcx
        cmp r8w, dx
        ja ac97snd_LBB11_48
        mov eax, dword[rbp - 44]
        add eax, 64
        mov word[rdi + 5], ax
        shr eax, 16
        mov byte[rdi + 7], al
        inc r8d
        mov word[rdi + 12], r8w
ac97snd_LBB11_51:
        xor r9d, r9d
        mov dword[rbp - 68], 0
        xor eax, eax
ac97snd_LBB11_52:
        mov dword[rbp - 92], eax
        cmp ax, word[rbp - 96]
        je ac97snd_LBB11_121
        mov ecx, r15d
        sub ecx, r13d
        xor eax, eax
        cmp ecx, 29
        jb ac97snd_LBB11_122
        cmp r15d, r13d
        jbe ac97snd_LBB11_56
        mov eax, r13d
        movzx eax, byte[r12 + rax]
ac97snd_LBB11_56:
        lea edi, [r13 + 1]
        xor esi, esi
        mov edx, 0
        cmp edi, r15d
        jae ac97snd_LBB11_58
        mov edx, edi
        movzx edx, byte[r12 + rdx]
        shl edx, 8
ac97snd_LBB11_58:
        lea edi, [r13 + 2]
        cmp edi, r15d
        jae ac97snd_LBB11_60
        mov esi, edi
        movzx esi, byte[r12 + rsi]
ac97snd_LBB11_60:
        lea r8d, [r13 + 3]
        xor edi, edi
        mov r10d, 0
        cmp r8d, r15d
        jae ac97snd_LBB11_62
        mov r8d, r8d
        movzx r10d, byte[r12 + r8]
        shl r10d, 8
ac97snd_LBB11_62:
        lea r8d, [r13 + 27]
        cmp r8d, r15d
        jae ac97snd_LBB11_64
        mov edi, r8d
        movzx edi, byte[r12 + rdi]
ac97snd_LBB11_64:
        lea r8d, [r13 + 28]
        xor r11d, r11d
        cmp r8d, r15d
        jae ac97snd_LBB11_66
        mov r8d, r8d
        movzx r11d, byte[r12 + r8]
        shl r11d, 8
ac97snd_LBB11_66:
        or edx, eax
        or r10d, esi
        shl r10d, 16
        or r10d, edx
        xor edx, edx
        or r11d, edi
        setne sil
        xor eax, eax
        cmp r10d, ecx
        ja ac97snd_LBB11_122
        mov dl, sil
        lea ecx, [4*rdx + 29]
        cmp r10d, ecx
        jb ac97snd_LBB11_122
        mov ecx, 65535
        mov edx, dword[rbp - 68]
        and edx, ecx
        add edx, r11d
        mov rax, qword[rbp - 80]
        mov word[rax + 14], dx
        mov dword[rbp - 68], edx
        cmp edx, ecx
        ja ac97snd_LBB11_1
        cmp byte[rbp - 52], 0
        je ac97snd_LBB11_70
        test r11d, r11d
        je ac97snd_LBB11_70
        lea ecx, [r13 + 29]
        xor ebx, ebx
        mov eax, 0
        cmp ecx, r15d
        jae ac97snd_LBB11_74
        mov eax, ecx
        movzx eax, byte[r12 + rax]
ac97snd_LBB11_74:
        lea ecx, [r13 + 30]
        cmp ecx, r15d
        jae ac97snd_LBB11_76
        mov ecx, ecx
        movzx ebx, byte[r12 + rcx]
        shl ebx, 8
ac97snd_LBB11_76:
        lea esi, [r13 + 31]
        xor ecx, ecx
        mov edx, 0
        cmp esi, r15d
        jae ac97snd_LBB11_78
        mov edx, esi
        movzx edx, byte[r12 + rdx]
ac97snd_LBB11_78:
        lea esi, [r13 + 32]
        cmp esi, r15d
        jae ac97snd_LBB11_80
        mov ecx, esi
        movzx ecx, byte[r12 + rcx]
        shl ecx, 8
ac97snd_LBB11_80:
        or ecx, edx
        or ebx, eax
        shl ecx, 16
        lea eax, [rbx + rcx]
        add eax, -41
        cmp eax, -23
        jb ac97snd_LBB11_1
        or ebx, ecx
        cmp ebx, 40
        setne al
        mov ecx, dword[rbp - 48]
        or cl, al
        mov dword[rbp - 48], ecx
        jmp ac97snd_LBB11_82
ac97snd_LBB11_70:
        push 40
        pop rax
        mov ebx, eax
ac97snd_LBB11_82:
        add r10d, r13d
        mov ecx, ebx
        imul ecx, r11d
        mov edx, r15d
        sub edx, r10d
        xor eax, eax
        mov qword[rbp - 128], rcx
        mov dword[rbp - 104], edx
        cmp ecx, edx
        ja ac97snd_LBB11_122
        xor ecx, ecx
        mov dword[rbp - 100], r11d
        mov qword[rbp - 120], rbx
ac97snd_LBB11_84:
        cmp cx, r11w
        jae ac97snd_LBB11_120
        mov dword[rbp - 108], ecx
        mov dword[rbp - 112], r9d
        xor r9d, r9d
        mov ecx, 0
        cmp r10d, r15d
        jae ac97snd_LBB11_87
        mov ecx, r10d
        movzx ecx, byte[r12 + rcx]
ac97snd_LBB11_87:
        mov qword[rbp - 88], rcx
        lea ecx, [r10 + 1]
        cmp ecx, r15d
        jae ac97snd_LBB11_89
        mov ecx, ecx
        movzx r9d, byte[r12 + rcx]
        shl r9d, 8
ac97snd_LBB11_89:
        lea ecx, [r10 + 2]
        xor r14d, r14d
        mov edx, 0
        cmp ecx, r15d
        jae ac97snd_LBB11_91
        mov ecx, ecx
        movzx edx, byte[r12 + rcx]
ac97snd_LBB11_91:
        lea ecx, [r10 + 3]
        cmp ecx, r15d
        jae ac97snd_LBB11_93
        mov ecx, ecx
        movzx r14d, byte[r12 + rcx]
        shl r14d, 8
ac97snd_LBB11_93:
        lea ecx, [r10 + 4]
        xor edi, edi
        mov esi, 0
        cmp ecx, r15d
        jae ac97snd_LBB11_95
        mov ecx, ecx
        movzx esi, byte[r12 + rcx]
ac97snd_LBB11_95:
        lea ecx, [r10 + 5]
        cmp ecx, r15d
        jae ac97snd_LBB11_97
        mov ecx, ecx
        movzx edi, byte[r12 + rcx]
        shl edi, 8
ac97snd_LBB11_97:
        lea ecx, [r10 + 6]
        xor ebx, ebx
        mov r8d, 0
        cmp ecx, r15d
        jae ac97snd_LBB11_99
        mov ecx, ecx
        movzx r8d, byte[r12 + rcx]
ac97snd_LBB11_99:
        mov dword[rbp - 56], esi
        lea ecx, [r10 + 7]
        cmp ecx, r15d
        jae ac97snd_LBB11_101
        mov ecx, ecx
        movzx ebx, byte[r12 + rcx]
        shl ebx, 8
ac97snd_LBB11_101:
        lea ecx, [r10 + 8]
        xor esi, esi
        mov r13d, 0
        cmp ecx, r15d
        jae ac97snd_LBB11_103
        mov ecx, ecx
        movzx r13d, byte[r12 + rcx]
ac97snd_LBB11_103:
        lea ecx, [r10 + 9]
        cmp ecx, r15d
        jae ac97snd_LBB11_105
        mov ecx, ecx
        movzx esi, byte[r12 + rcx]
        shl esi, 8
ac97snd_LBB11_105:
        lea ecx, [r10 + 10]
        xor r11d, r11d
        mov dword[rbp - 44], 0
        cmp ecx, r15d
        jae ac97snd_LBB11_107
        mov ecx, ecx
        movzx ecx, byte[r12 + rcx]
        mov dword[rbp - 44], ecx
ac97snd_LBB11_107:
        mov dword[rbp - 60], r13d
        lea ecx, [r10 + 11]
        cmp ecx, r15d
        jae ac97snd_LBB11_109
        mov ecx, ecx
        movzx r11d, byte[r12 + rcx]
        shl r11d, 8
ac97snd_LBB11_109:
        mov dword[rbp - 64], r8d
        lea ecx, [r10 + 14]
        xor r13d, r13d
        cmp ecx, r15d
        jae ac97snd_LBB11_111
        mov ecx, ecx
        movzx r13d, byte[r12 + rcx]
ac97snd_LBB11_111:
        mov r8d, edx
        lea ecx, [r10 + 17]
        cmp ecx, r15d
        jae ac97snd_LBB11_112
        mov edx, ecx
        mov ecx, r13d
        and ecx, 16
        cmp byte[r12 + rdx], -83
        sete dl
        jne ac97snd_LBB11_115
        test ecx, ecx
        jne ac97snd_LBB11_1
        jmp ac97snd_LBB11_115
ac97snd_LBB11_112:
        mov ecx, r13d
        and ecx, 16
        xor edx, edx
ac97snd_LBB11_115:
        or r14d, r8d
        shl r14d, 16
        or r9d, r14d
        mov r8, qword[rbp - 88]
        or r9d, r8d
        mov r14d, r9d
        shr r14d, 1
        and r8d, 1
        add r8d, r14d
        add r8d, 16
        test dl, 1
        cmove r8d, r9d
        mov rdx, qword[rbp - 128]
        add edx, eax
        mov r14d, dword[rbp - 104]
        sub r14d, edx
        cmp r8d, r14d
        ja ac97snd_LBB11_1
        or edi, dword[rbp - 56]
        or ebx, dword[rbp - 64]
        shl ebx, 16
        or ebx, edi
        or esi, dword[rbp - 60]
        or r11d, dword[rbp - 44]
        shl r11d, 16
        or r11d, esi
        mov esi, r9d
        sub esi, ebx
        mov edx, 0
        cmp r11d, esi
        ja ac97snd_LBB11_118
        mov edx, r11d
ac97snd_LBB11_118:
        add edx, ebx
        cmp r9d, ebx
        cmovb edx, r9d
        test r13b, 3
        cmove edx, r9d
        shr ecx, 4
        shr edx, cl
        xor ecx, ecx
        test r13b, 2
        sete cl
        shl ecx, 19
        or ecx, 524287
        cmp edx, ecx
        mov rcx, qword[rbp - 80]
        ja ac97snd_LBB11_1
        mov r9d, dword[rbp - 112]
        add r9d, edx
        mov dword[rcx + 8], r9d
        add r8d, eax
        mov rbx, qword[rbp - 120]
        add r10d, ebx
        mov ecx, dword[rbp - 108]
        inc ecx
        mov eax, r8d
        mov r11d, dword[rbp - 100]
        jmp ac97snd_LBB11_84
ac97snd_LBB11_120:
        add r10d, eax
        mov eax, dword[rbp - 92]
        inc eax
        mov r13d, r10d
        mov esi, dword[rbp - 52]
        jmp ac97snd_LBB11_52
ac97snd_LBB11_121:
        xor sil, 1
        or sil, byte[rbp - 48]
        mov eax, esi
        jmp ac97snd_LBB11_122
        align 16
ac97snd_LCPI12_0:
        db 16 dup 16
        align 4
ac97snd_LCPI12_1:
        dd 0x4602ac00
ac97snd_LCPI12_2:
        dd 0x43400000
ac97snd_LCPI12_3:
        dd 0x47000000
xm_create_context:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2872
        mov qword[rbp - 48], rdx
        mov r12, rdi
        test r12b, 7
        jne ac97snd_LBB12_898
        mov r15d, ecx
        mov r14, rsi
        mov r13d, dword[rsi]
        mov rdi, r12
        xor esi, esi
        mov rdx, r13
        call memset
        lea rax, [r12 + 616]
        mov qword[r12 + 40], rax
        movzx edx, byte[r14 + 18]
        imul r10, rdx, 1136
        lea rcx, [r12 + r10]
        add rcx, 616
        mov qword[r12 + 16], rcx
        movzx eax, byte[r14 + 19]
        mov qword[rbp - 216], rax
        imul rbx, rax, 304
        add rcx, rbx
        mov qword[r12 + 24], rcx
        movzx eax, word[r14 + 14]
        mov word[rbp - 84], ax
        movzx eax, ax
        mov dword[rbp - 104], eax
        mov r11d, eax
        shl r11d, 4
        mov qword[rbp - 280], rcx
        lea r8, [rcx + r11]
        test r8b, 1
        jne ac97snd_LBB12_898
        mov qword[r12], r8
        movzx eax, word[r14 + 12]
        mov word[rbp - 82], ax
        movzx eax, ax
        mov qword[rbp - 96], rax
        lea eax, [4*rax]
        add r8, rax
        mov qword[r12 + 32], r8
        mov edi, dword[r14 + 8]
        lea r9, [r8 + 2*rdi]
        mov qword[r12 + 8], r9
        movzx ecx, word[r14 + 5]
        movzx esi, byte[r14 + 7]
        shl esi, 16
        or rsi, rcx
        mov qword[rbp - 232], rdx
        lea rcx, [rdx + 4*rdx]
        mov qword[rbp - 264], rcx
        mov qword[rbp - 224], rsi
        imul rcx, rsi
        lea rdx, [r9 + rcx]
        mov qword[rbp - 56], r12
        mov qword[r12 + 48], rdx
        movzx edx, word[r14 + 16]
        mov qword[rbp - 64], r10
        add rbx, r10
        mov qword[rbp - 80], r11
        add rax, r11
        add rax, rbx
        mov qword[rbp - 272], rdi
        lea rax, [rax + 2*rdi]
        add rax, rcx
        mov dword[rbp - 124], edx
        mov ecx, edx
        shl ecx, 8
        add rax, rcx
        add rax, 616
        cmp rax, r13
        jne ac97snd_LBB12_898
        mov r12b, byte[r14 + 4]
        movzx eax, r12b
        lea ecx, [rax - 1]
        cmp ecx, 2
        mov qword[rbp - 256], r13
        jb ac97snd_LBB12_225
        cmp eax, 5
        je ac97snd_LBB12_557
        cmp eax, 3
        je ac97snd_LBB12_850
        cmp eax, 4
        je ac97snd_LBB12_549
        test eax, eax
        jne ac97snd_LBB12_898
        mov dword[rbp - 68], 0
        test r15d, r15d
        je ac97snd_LBB12_9
        mov rcx, qword[rbp - 48]
        movzx edi, byte[rcx]
        shl edi, 3
        cmp r15d, 33
        jb ac97snd_LBB12_21
        movzx eax, byte[rcx + 32]
        mov dword[rbp - 120], 0
        cmp r15d, 33
        jne ac97snd_LBB12_13
        xor r10d, r10d
        jmp ac97snd_LBB12_14
ac97snd_LBB12_225:
        cmp r15d, 61
        jb ac97snd_LBB12_226
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi + 60]
        mov r9, qword[rbp - 56]
        jne ac97snd_LBB12_229
        xor edx, edx
        xor ecx, ecx
        xor r14d, r14d
        jmp ac97snd_LBB12_233
ac97snd_LBB12_549:
        mov r12, qword[rbp - 56]
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        mov edx, r15d
        mov rcx, r14
        call xm_load_mod
        cmp byte[r12 + 70], 8
        jne ac97snd_LBB12_898
        xor edx, edx
        lea rax, [rbp - 2912]
ac97snd_LBB12_551:
        movzx ecx, dl
        cmp word[r12 + 66], cx
        jbe ac97snd_LBB12_851
        mov rsi, qword[r12]
        cmp word[rsi + 4*rcx + 2], 64
        jne ac97snd_LBB12_898
        movzx ecx, word[rsi + 4*rcx]
        imul rdi, rcx, 40
        add rdi, qword[r12 + 8]
        xor ecx, ecx
ac97snd_LBB12_554:
        cmp rcx, 1280
        je ac97snd_LBB12_555
        mov esi, dword[rdi + rcx + 16]
        mov dword[rbp + 2*rcx - 2896], esi
        movups xmm0, dqword[rdi + rcx]
        movups dqword[rbp + 2*rcx - 2912], xmm0
        movups xmm0, dqword[rdi + rcx + 1280]
        movups dqword[rbp + 2*rcx - 2892], xmm0
        mov esi, dword[rdi + rcx + 1296]
        mov dword[rbp + 2*rcx - 2876], esi
        add rcx, 20
        jmp ac97snd_LBB12_554
ac97snd_LBB12_555:
        mov ecx, 2560
        mov rsi, rax
        rep movsb
        inc dl
        jmp ac97snd_LBB12_551
ac97snd_LBB12_226:
        xor edx, edx
        xor ecx, ecx
        xor eax, eax
        xor r14d, r14d
        xor ebx, ebx
        xor esi, esi
        mov r9, qword[rbp - 56]
        jmp ac97snd_LBB12_239
ac97snd_LBB12_557:
        xor eax, eax
        cmp r15d, 41
        jb ac97snd_LBB12_558
        mov rdx, qword[rbp - 48]
        mov cl, byte[rdx + 40]
        mov r12, qword[rbp - 56]
        mov ebx, dword[rbp - 124]
        je ac97snd_LBB12_561
        movzx eax, byte[rdx + 41]
        shl eax, 8
        jmp ac97snd_LBB12_561
ac97snd_LBB12_850:
        mov r12, qword[rbp - 56]
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        mov edx, r15d
        mov rcx, r14
        call xm_load_mod
ac97snd_LBB12_851:
        mov rax, qword[rbp - 232]
        cmp byte[r12 + 70], al
        jne ac97snd_LBB12_898
        mov ebx, dword[rbp - 124]
        cmp word[r12 + 64], bx
        mov r14, qword[rbp - 224]
        jne ac97snd_LBB12_898
        movzx eax, word[rbp - 82]
        cmp word[r12 + 66], ax
        jne ac97snd_LBB12_898
        cmp dword[r12 + 60], r14d
        jne ac97snd_LBB12_898
        mov rax, qword[rbp - 216]
        cmp byte[r12 + 71], al
        jne ac97snd_LBB12_898
        movzx eax, word[rbp - 84]
        cmp word[r12 + 68], ax
        jne ac97snd_LBB12_898
        mov rax, qword[rbp - 272]
        cmp dword[r12 + 56], eax
        jne ac97snd_LBB12_898
        mov rdi, r12
        call xm_dump_size
        cmp eax, dword[rbp - 256]
        jne ac97snd_LBB12_898
        mov rax, qword[r12 + 8]
        mov ecx, r14d
        mov rdx, rax
        mov r10, qword[rbp - 264]
ac97snd_LBB12_860:
        sub ecx, 1
        jb ac97snd_LBB12_861
        xor esi, esi
        mov rdi, r10
        xor r8d, r8d
ac97snd_LBB12_872:
        test rdi, rdi
        je ac97snd_LBB12_873
        movzx r9d, byte[rdx + rdi - 2]
        cmp r9d, 15
        je ac97snd_LBB12_878
        cmp r9d, 14
        jne ac97snd_LBB12_881
        test sil, 1
        jne ac97snd_LBB12_880
        mov sil, 1
        jmp ac97snd_LBB12_881
ac97snd_LBB12_878:
        test r8b, 1
        je ac97snd_LBB12_879
ac97snd_LBB12_880:
        and word[rdx + rdi - 2], 0
        jmp ac97snd_LBB12_881
ac97snd_LBB12_879:
        mov r8b, 1
ac97snd_LBB12_881:
        add rdi, -5
        jmp ac97snd_LBB12_872
ac97snd_LBB12_873:
        add rdx, r10
        jmp ac97snd_LBB12_860
ac97snd_LBB12_861:
        mov rdx, qword[rbp - 232]
        imul edx, r14d
        add rax, 4
ac97snd_LBB12_862:
        sub edx, 1
        jb ac97snd_LBB12_897
        movzx ecx, byte[rax - 1]
        cmp ecx, 45
        je ac97snd_LBB12_889
        cmp ecx, 12
        je ac97snd_LBB12_882
        cmp ecx, 16
        je ac97snd_LBB12_882
        cmp ecx, 41
        je ac97snd_LBB12_894
        cmp ecx, 44
        je ac97snd_LBB12_887
        cmp ecx, 11
        jne ac97snd_LBB12_884
        movzx ecx, byte[rax]
        cmp bx, cx
        ja ac97snd_LBB12_891
        mov byte[rax], 0
        jmp ac97snd_LBB12_891
ac97snd_LBB12_882:
        cmp byte[rax], 65
        jb ac97snd_LBB12_884
        mov byte[rax], 64
ac97snd_LBB12_884:
        and cl, -2
        cmp cl, 14
        jne ac97snd_LBB12_891
        cmp byte[rax], 0
        jne ac97snd_LBB12_891
        mov byte[rax - 1], 11
        mov cl, byte[r12 + 328]
        mov byte[rax], cl
        jmp ac97snd_LBB12_891
ac97snd_LBB12_887:
        cmp byte[rax], 0
        jne ac97snd_LBB12_891
        mov byte[rax - 1], 12
        jmp ac97snd_LBB12_891
ac97snd_LBB12_894:
        cmp byte[rax], 0
        jne ac97snd_LBB12_891
        cmp byte[rax - 4], 0
        jne ac97snd_LBB12_890
        mov byte[rax - 4], 97
        jmp ac97snd_LBB12_890
ac97snd_LBB12_889:
        cmp byte[rax], 0
        jne ac97snd_LBB12_891
ac97snd_LBB12_890:
        mov byte[rax - 1], 0
ac97snd_LBB12_891:
        cmp byte[rax - 2], -96
        jne ac97snd_LBB12_893
        mov byte[rax - 2], 0
ac97snd_LBB12_893:
        add rax, 5
        jmp ac97snd_LBB12_862
ac97snd_LBB12_897:
        mov rdi, r12
        call xm_reset_context
        mov rax, r12
        add rsp, 2872
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB12_229:
        movzx r14d, byte[rsi + 61]
        shl r14d, 8
        cmp r15d, 63
        jb ac97snd_LBB12_230
        mov cl, byte[rsi + 62]
        jne ac97snd_LBB12_234
        xor edx, edx
        jmp ac97snd_LBB12_233
ac97snd_LBB12_558:
        xor ecx, ecx
        mov r12, qword[rbp - 56]
        mov ebx, dword[rbp - 124]
ac97snd_LBB12_561:
        movzx ecx, cl
        mov rdx, qword[rbp - 216]
        mov byte[r12 + 71], dl
        movzx edx, word[rbp - 84]
        mov word[r12 + 68], dx
        movzx edx, word[rbp - 82]
        mov word[r12 + 66], dx
        mov rdx, qword[rbp - 224]
        mov dword[r12 + 60], edx
        cmp r15d, 39
        jb ac97snd_LBB12_562
        mov rdx, qword[rbp - 48]
        mov dl, byte[rdx + 38]
        and dl, 64
        shr dl, 6
        jmp ac97snd_LBB12_564
ac97snd_LBB12_562:
        xor edx, edx
ac97snd_LBB12_564:
        or eax, ecx
        cmp eax, 4864
        sete al
        or al, dl
        mov byte[r12 + 590], al
        mov byte[r12 + 589], 1
        cmp r15d, 48
        jbe ac97snd_LBB12_565
        mov rax, qword[rbp - 48]
        mov al, byte[rax + 48]
        movzx eax, al
        cmp al, 64
        push 64
        pop rcx
        cmovae eax, ecx
        mov byte[r12 + 332], al
        cmp r15d, 49
        je ac97snd_LBB12_567
        mov rax, qword[rbp - 48]
        movzx ecx, byte[rax + 49]
        lea rax, [r12 + 330]
        mov byte[r12 + 330], cl
        cmp ecx, 255
        je ac97snd_LBB12_570
        test ecx, ecx
        je ac97snd_LBB12_570
        jmp ac97snd_LBB12_571
ac97snd_LBB12_565:
        mov byte[r12 + 332], 0
ac97snd_LBB12_567:
        lea rax, [r12 + 330]
ac97snd_LBB12_570:
        mov byte[rax], 6
ac97snd_LBB12_571:
        cmp r15d, 50
        jbe ac97snd_LBB12_572
        mov rax, qword[rbp - 48]
        mov cl, byte[rax + 50]
        lea rax, [r12 + 331]
        cmp cl, 32
        jbe ac97snd_LBB12_574
        jmp ac97snd_LBB12_575
ac97snd_LBB12_572:
        lea rax, [r12 + 331]
ac97snd_LBB12_574:
        mov cl, 125
ac97snd_LBB12_575:
        mov byte[rax], cl
        movaps xmm0, dqword[ac97snd_LCPI12_0]
        movaps dqword[rbp - 208], xmm0
        mov rax, qword[rbp - 48]
        lea rsi, [rax + 64]
        cmp r15d, 95
        mov qword[rbp - 248], r8
        jbe ac97snd_LBB12_577
        push 32
        pop rdx
        jmp ac97snd_LBB12_578
ac97snd_LBB12_577:
        xor eax, eax
        mov edx, r15d
        sub edx, 64
        cmovb edx, eax
ac97snd_LBB12_578:
        lea rdi, [rbp - 320]
        call memcpy
        xor ecx, ecx
        xor eax, eax
        mov r11, qword[rbp - 48]
ac97snd_LBB12_579:
        cmp rcx, 32
        je ac97snd_LBB12_580
        movzx edx, byte[rbp + rcx - 320]
        cmp rdx, 15
        ja ac97snd_LBB12_585
        cmp byte[rbp + rdx - 208], 16
        jb ac97snd_LBB12_585
        mov byte[rbp + rdx - 208], al
        inc al
ac97snd_LBB12_585:
        inc rcx
        jmp ac97snd_LBB12_579
ac97snd_LBB12_580:
        mov byte[r12 + 70], al
        mov word[r12 + 64], bx
        cmp r15d, 32
        jbe ac97snd_LBB12_581
        movzx r14d, byte[r11 + 32]
        cmp r15d, 33
        je ac97snd_LBB12_589
        movzx ecx, byte[r11 + 33]
        shl ecx, 8
        movzx r14d, r14w
        or r14d, ecx
        cmp r15d, 52
        jb ac97snd_LBB12_589
        cmp byte[r11 + 51], 0
        jns ac97snd_LBB12_589
        push 51
        pop r13
        cmp r15d, 54
        jb ac97snd_LBB12_599
        cmp byte[r11 + 53], -4
        jne ac97snd_LBB12_599
        mov rax, qword[rbp - 56]
        lea rbx, [rax + 333]
        mov rcx, qword[rbp - 96]
        add ecx, dword[rbp - 104]
        lea eax, [r14 + 2*rcx]
        lea rsi, [rax + r11]
        add rsi, 96
        lea eax, [r14 + 2*rcx]
        add eax, 128
        cmp eax, r15d
        jbe ac97snd_LBB12_604
        lea eax, [r14 + 2*rcx]
        add eax, 96
        mov edx, r15d
        sub edx, eax
        ja ac97snd_LBB12_607
        xor edx, edx
        jmp ac97snd_LBB12_607
ac97snd_LBB12_581:
        xor r14d, r14d
ac97snd_LBB12_589:
        lea rdi, [r12 + 333]
        movzx edx, al
        mov esi, 128
        call memset
ac97snd_LBB12_590:
        mov r11, qword[rbp - 48]
ac97snd_LBB12_591:
        movzx r14d, r14w
        xor eax, eax
        xor ecx, ecx
ac97snd_LBB12_592:
        movzx edx, al
        cmp edx, r14d
        jae ac97snd_LBB12_617
        mov esi, edx
        add rsi, 96
        movzx edx, cl
        cmp esi, r15d
        jae ac97snd_LBB12_594
        movzx esi, byte[r11 + rsi]
        cmp esi, 254
        je ac97snd_LBB12_596
        cmp esi, 255
        je ac97snd_LBB12_615
        jmp ac97snd_LBB12_595
ac97snd_LBB12_594:
        xor esi, esi
ac97snd_LBB12_595:
        lea ecx, [rdx + 1]
        mov byte[r12 + rdx + 72], sil
ac97snd_LBB12_596:
        inc al
        jmp ac97snd_LBB12_592
ac97snd_LBB12_617:
        add r14d, 96
        xor ecx, ecx
        cmp r15d, 43
        jb ac97snd_LBB12_618
        movzx eax, byte[r11 + 42]
        mov rdx, qword[rbp - 64]
        jne ac97snd_LBB12_620
        jmp ac97snd_LBB12_621
ac97snd_LBB12_618:
        xor eax, eax
        mov rdx, qword[rbp - 64]
        jmp ac97snd_LBB12_621
ac97snd_LBB12_9:
        xor eax, eax
        xor edi, edi
        jmp ac97snd_LBB12_25
ac97snd_LBB12_21:
        xor eax, eax
        cmp r15d, 10
        jbe ac97snd_LBB12_25
        mov rcx, qword[rbp - 48]
        movzx ecx, byte[rcx + 10]
        cmp r15d, 11
        jne ac97snd_LBB12_23
        mov eax, ecx
ac97snd_LBB12_25:
        mov r8, qword[rbp - 56]
        mov dword[rbp - 136], eax
        mov word[r8 + 64], ax
        xor ecx, ecx
        xor eax, eax
        xor r10d, r10d
        mov dword[rbp - 120], 0
        xor edx, edx
        xor esi, esi
        jmp ac97snd_LBB12_33
ac97snd_LBB12_230:
        xor edx, edx
        xor ecx, ecx
ac97snd_LBB12_233:
        xor ebx, ebx
ac97snd_LBB12_237:
        xor esi, esi
ac97snd_LBB12_239:
        movzx edx, dl
        or esi, edx
        cmp si, 256
        mov edx, 256
        cmovb edx, esi
        mov word[r9 + 64], dx
        xor esi, esi
        cmp r15d, 67
        jb ac97snd_LBB12_240
        mov r8, qword[rbp - 48]
        mov dil, byte[r8 + 66]
        je ac97snd_LBB12_242
        movzx r8d, byte[r8 + 67]
        shl r8d, 8
        jmp ac97snd_LBB12_244
ac97snd_LBB12_240:
        xor edi, edi
ac97snd_LBB12_242:
        xor r8d, r8d
ac97snd_LBB12_244:
        movzx edi, dil
        or r8d, edi
        cmp r8w, dx
        cmovb esi, edi
        mov byte[r9 + 328], sil
        cmp r15d, 68
        jbe ac97snd_LBB12_245
        mov rsi, qword[rbp - 48]
        mov r13b, byte[rsi + 68]
        mov byte[r9 + 70], r13b
        cmp r15d, 71
        jb ac97snd_LBB12_247
        mov dl, byte[rsi + 70]
        je ac97snd_LBB12_249
        movzx r8d, byte[rsi + 71]
        shl r8d, 8
        jmp ac97snd_LBB12_251
ac97snd_LBB12_245:
        mov byte[r9 + 70], 0
        xor r13d, r13d
        xor edx, edx
        xor r8d, r8d
        jmp ac97snd_LBB12_252
ac97snd_LBB12_247:
        xor edx, edx
ac97snd_LBB12_249:
        xor r8d, r8d
ac97snd_LBB12_251:
        mov r9, qword[rbp - 56]
ac97snd_LBB12_252:
        movzx edx, dl
        or r8d, edx
        mov word[r9 + 66], r8w
        cmp r8w, 257
        jae ac97snd_LBB12_898
        cmp r15d, 72
        jbe ac97snd_LBB12_254
        mov rsi, qword[rbp - 48]
        mov dl, byte[rsi + 72]
        mov rdi, qword[rbp - 56]
        mov byte[rdi + 71], dl
        cmp r15d, 74
        mov dword[rbp - 112], edx
        jbe ac97snd_LBB12_256
        mov dl, byte[rsi + 74]
        not dl
        and dl, 1
        mov byte[rdi + 589], dl
        cmp r15d, 77
        jb ac97snd_LBB12_258
        mov dl, byte[rsi + 76]
        je ac97snd_LBB12_260
        movzx esi, byte[rsi + 77]
        shl esi, 8
        jmp ac97snd_LBB12_262
ac97snd_LBB12_254:
        mov rdi, qword[rbp - 56]
        mov byte[rdi + 71], 0
        mov dword[rbp - 112], 0
ac97snd_LBB12_256:
        mov byte[rdi + 589], 1
        xor edx, edx
        xor esi, esi
        jmp ac97snd_LBB12_263
ac97snd_LBB12_258:
        xor edx, edx
ac97snd_LBB12_260:
        xor esi, esi
ac97snd_LBB12_262:
        mov rdi, qword[rbp - 56]
ac97snd_LBB12_263:
        movzx edx, dl
        or esi, edx
        cmp si, 31
        push 31
        pop rdx
        cmovb edx, esi
        mov byte[rdi + 330], dl
        cmp r15d, 79
        mov byte[rbp - 68], r12b
        mov dword[rbp - 64], r8d
        jb ac97snd_LBB12_264
        mov r9, r14
        mov rdi, qword[rbp - 48]
        mov dl, byte[rdi + 78]
        mov r12, rbx
        je ac97snd_LBB12_266
        xor esi, esi
        cmp sil, byte[rdi + 79]
        sbb esi, esi
        or sil, dl
        mov rdx, qword[rbp - 56]
        mov byte[rdx + 331], sil
        mov byte[rdx + 332], 64
        mov edx, 256
        cmp r15d, 335
        jbe ac97snd_LBB12_268
        jmp ac97snd_LBB12_269
ac97snd_LBB12_264:
        mov r12, rbx
        mov r9, r14
        xor edx, edx
ac97snd_LBB12_266:
        mov rsi, qword[rbp - 56]
        mov byte[rsi + 331], dl
        mov byte[rsi + 332], 64
        mov rdi, qword[rbp - 48]
ac97snd_LBB12_268:
        xor esi, esi
        mov edx, r15d
        sub edx, 80
        cmovb edx, esi
ac97snd_LBB12_269:
        movzx eax, al
        mov rbx, r9
        or ebx, eax
        movzx eax, cl
        or r12d, eax
        lea rsi, [rdi + 80]
        mov r14, qword[rbp - 56]
        lea rdi, [r14 + 72]
        shl r12d, 16
        call memcpy
        add ebx, r12d
        add ebx, 60
        lea rdi, [r14 + 333]
        movzx edx, r13b
        mov esi, 128
        call memset
        mov r11, qword[rbp - 48]
        xor r13d, r13d
        mov r8d, dword[rbp - 64]
        mov dword[rbp - 180], r15d
ac97snd_LBB12_270:
        movzx eax, r8w
        cmp r13, rax
        jae ac97snd_LBB12_271
        lea ecx, [rbx + 7]
        xor r10d, r10d
        mov r9d, 0
        cmp ecx, r15d
        mov r11, qword[rbp - 56]
        jae ac97snd_LBB12_296
        mov eax, ecx
        mov rcx, qword[rbp - 48]
        movzx r9d, byte[rcx + rax]
ac97snd_LBB12_296:
        lea ecx, [rbx + 8]
        cmp ecx, r15d
        jae ac97snd_LBB12_298
        mov ecx, ecx
        mov rdx, qword[rbp - 48]
        movzx r10d, byte[rdx + rcx]
        shl r10d, 8
ac97snd_LBB12_298:
        lea ecx, [rbx + 5]
        cmp ecx, r15d
        jae ac97snd_LBB12_299
        mov ecx, ecx
        mov rdx, qword[rbp - 48]
        movzx edx, byte[rdx + rcx]
        jmp ac97snd_LBB12_301
ac97snd_LBB12_299:
        xor edx, edx
ac97snd_LBB12_301:
        lea ecx, [rbx + 6]
        cmp ecx, r15d
        jae ac97snd_LBB12_302
        mov ecx, ecx
        mov rsi, qword[rbp - 48]
        movzx edi, byte[rsi + rcx]
        shl edi, 8
        jmp ac97snd_LBB12_304
ac97snd_LBB12_302:
        xor edi, edi
ac97snd_LBB12_304:
        mov rcx, qword[r11]
        movzx esi, dx
        or esi, edi
        mov word[rcx + 4*r13 + 2], si
        cmp si, 257
        jae ac97snd_LBB12_898
        mov edx, dword[r11 + 60]
        cmp edx, 65536
        jae ac97snd_LBB12_898
        mov eax, r8d
        mov dword[rbp - 64], r9d
        mov word[rcx + 4*r13], dx
        movzx esi, si
        mov qword[rbp - 104], rsi
        lea edi, [rdx + rsi]
        mov dword[r11 + 60], edi
        xor edi, edi
        mov r8d, 0
        cmp ebx, r15d
        jae ac97snd_LBB12_308
        mov r8d, ebx
        mov r9, qword[rbp - 48]
        movzx r8d, byte[r9 + r8]
ac97snd_LBB12_308:
        mov rsi, r10
        movzx r10d, byte[r11 + 70]
        mov r9d, edx
        mov qword[rbp - 80], r10
        imul r9d, r10d
        lea r14, [r9 + 4*r9]
        add r14, qword[r11 + 8]
        lea r9d, [rbx + 1]
        cmp r9d, r15d
        jae ac97snd_LBB12_310
        mov edi, r9d
        mov r9, qword[rbp - 48]
        movzx edi, byte[r9 + rdi]
        shl edi, 8
ac97snd_LBB12_310:
        lea r10d, [rbx + 2]
        xor r12d, r12d
        mov r9d, 0
        cmp r10d, r15d
        jae ac97snd_LBB12_312
        mov r9d, r10d
        mov r10, qword[rbp - 48]
        movzx r9d, byte[r10 + r9]
ac97snd_LBB12_312:
        lea r10d, [rbx + 3]
        cmp r10d, r15d
        jae ac97snd_LBB12_314
        mov r10d, r10d
        mov r12, qword[rbp - 48]
        movzx r12d, byte[r12 + r10]
        shl r12d, 8
ac97snd_LBB12_314:
        or r12d, r9d
        mov r9, rsi
        or r9d, dword[rbp - 64]
        or edi, r8d
        shl r12d, 16
        or r12d, edi
        add r12d, ebx
        test r9d, r9d
        je ac97snd_LBB12_315
        mov qword[rbp - 96], r13
        mov rbx, qword[rbp - 80]
        imul ebx, dword[rbp - 104]
        cmp byte[rbp - 68], 2
        jne ac97snd_LBB12_318
        mov edi, r12d
        add rdi, qword[rbp - 48]
        mov esi, r15d
        sub esi, r12d
        mov edx, ebx
        call xm_stripped_pattern_bytes
        mov r9d, eax
ac97snd_LBB12_318:
        lea rdx, [rbx + 4*rbx]
        add rdx, r14
        lea ebx, [r9 + r12]
        lea eax, [r12 + 1]
        mov qword[rbp - 80], rax
        xor esi, esi
        mov r11, qword[rbp - 48]
ac97snd_LBB12_319:
        cmp esi, r9d
        jae ac97snd_LBB12_394
        cmp r14, rdx
        jae ac97snd_LBB12_394
        lea ecx, [rsi + r12]
        cmp ecx, ebx
        jae ac97snd_LBB12_322
        mov eax, ecx
        mov al, byte[r11 + rax]
        test al, al
        jns ac97snd_LBB12_323
        test al, 1
        jne ac97snd_LBB12_328
        inc esi
        jmp ac97snd_LBB12_332
ac97snd_LBB12_322:
        xor eax, eax
ac97snd_LBB12_323:
        mov byte[r14], al
        lea eax, [rcx + 1]
        cmp eax, ebx
        jae ac97snd_LBB12_324
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_353
ac97snd_LBB12_324:
        xor eax, eax
ac97snd_LBB12_353:
        mov byte[r14 + 1], al
        lea eax, [rcx + 2]
        cmp eax, ebx
        jae ac97snd_LBB12_354
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_356
ac97snd_LBB12_354:
        xor eax, eax
ac97snd_LBB12_356:
        mov byte[r14 + 2], al
        lea eax, [rcx + 3]
        cmp eax, ebx
        jae ac97snd_LBB12_357
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_359
ac97snd_LBB12_357:
        xor eax, eax
ac97snd_LBB12_359:
        mov byte[r14 + 3], al
        add ecx, 4
        cmp ecx, ebx
        jae ac97snd_LBB12_360
        mov eax, ecx
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_362
ac97snd_LBB12_360:
        xor eax, eax
ac97snd_LBB12_362:
        mov byte[r14 + 4], al
        add esi, 5
ac97snd_LBB12_363:
        cmp byte[r14], 97
        jne ac97snd_LBB12_365
        mov byte[r14], -128
ac97snd_LBB12_365:
        movzx eax, byte[r14 + 3]
        cmp eax, 16
        jb ac97snd_LBB12_389
        je ac97snd_LBB12_375
        cmp eax, 17
        je ac97snd_LBB12_376
        cmp eax, 20
        je ac97snd_LBB12_377
        cmp eax, 21
        je ac97snd_LBB12_380
        cmp eax, 25
        je ac97snd_LBB12_381
        cmp eax, 27
        je ac97snd_LBB12_382
        cmp eax, 29
        je ac97snd_LBB12_383
        cmp eax, 33
        jne ac97snd_LBB12_374
        movzx eax, byte[r14 + 4]
        mov ecx, eax
        shr ecx, 4
        cmp ecx, 2
        je ac97snd_LBB12_388
        cmp ecx, 1
        jne ac97snd_LBB12_374
        mov byte[r14 + 3], 18
        jmp ac97snd_LBB12_387
ac97snd_LBB12_389:
        mov rdi, r14
        mov r13, r9
        mov qword[rbp - 64], r14
        mov r15, rdx
        mov r14, rsi
        call xm_load_mod_effect
        mov rsi, r14
        mov rdx, r15
        mov r15d, dword[rbp - 180]
        mov r14, qword[rbp - 64]
        mov r9, r13
        mov r11, qword[rbp - 48]
        movzx eax, byte[r14 + 3]
        cmp eax, 39
        je ac97snd_LBB12_391
        cmp eax, 36
        jne ac97snd_LBB12_393
ac97snd_LBB12_391:
        mov al, byte[r14 + 4]
        mov ecx, eax
        and cl, 127
        cmp cl, 3
        jne ac97snd_LBB12_393
        and al, -126
        mov byte[r14 + 4], al
        jmp ac97snd_LBB12_393
ac97snd_LBB12_328:
        mov rcx, qword[rbp - 80]
        add ecx, esi
        cmp ecx, ebx
        jae ac97snd_LBB12_329
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ac97snd_LBB12_331
ac97snd_LBB12_374:
        and word[r14 + 3], 0
        jmp ac97snd_LBB12_393
ac97snd_LBB12_381:
        mov byte[r14 + 3], 25
        jmp ac97snd_LBB12_393
ac97snd_LBB12_383:
        mov byte[r14 + 3], 29
        jmp ac97snd_LBB12_393
ac97snd_LBB12_382:
        mov byte[r14 + 3], 27
        jmp ac97snd_LBB12_393
ac97snd_LBB12_376:
        mov byte[r14 + 3], 17
        jmp ac97snd_LBB12_393
ac97snd_LBB12_380:
        mov byte[r14 + 3], 21
        jmp ac97snd_LBB12_393
ac97snd_LBB12_377:
        cmp byte[r14 + 4], 0
        je ac97snd_LBB12_378
        mov byte[r14 + 3], 20
        jmp ac97snd_LBB12_393
ac97snd_LBB12_375:
        mov byte[r14 + 3], 16
        jmp ac97snd_LBB12_393
ac97snd_LBB12_329:
        xor ecx, ecx
ac97snd_LBB12_331:
        mov byte[r14], cl
        add esi, 2
ac97snd_LBB12_332:
        test al, 2
        je ac97snd_LBB12_337
        lea ecx, [rsi + r12]
        cmp ecx, ebx
        jae ac97snd_LBB12_334
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ac97snd_LBB12_336
ac97snd_LBB12_334:
        xor ecx, ecx
ac97snd_LBB12_336:
        mov byte[r14 + 1], cl
        inc esi
ac97snd_LBB12_337:
        test al, 4
        je ac97snd_LBB12_342
        lea ecx, [rsi + r12]
        cmp ecx, ebx
        jae ac97snd_LBB12_339
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ac97snd_LBB12_341
ac97snd_LBB12_339:
        xor ecx, ecx
ac97snd_LBB12_341:
        mov byte[r14 + 2], cl
        inc esi
ac97snd_LBB12_342:
        test al, 8
        je ac97snd_LBB12_347
        lea ecx, [rsi + r12]
        cmp ecx, ebx
        jae ac97snd_LBB12_344
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ac97snd_LBB12_346
ac97snd_LBB12_344:
        xor ecx, ecx
ac97snd_LBB12_346:
        mov byte[r14 + 3], cl
        inc esi
ac97snd_LBB12_347:
        test al, 16
        je ac97snd_LBB12_363
        lea eax, [rsi + r12]
        cmp eax, ebx
        jae ac97snd_LBB12_349
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_351
ac97snd_LBB12_349:
        xor eax, eax
ac97snd_LBB12_351:
        mov byte[r14 + 4], al
        inc esi
        jmp ac97snd_LBB12_363
ac97snd_LBB12_378:
        mov byte[r14], -128
        mov byte[r14 + 3], 0
        jmp ac97snd_LBB12_393
ac97snd_LBB12_388:
        mov byte[r14 + 3], 19
ac97snd_LBB12_387:
        and al, 15
        mov byte[r14 + 4], al
ac97snd_LBB12_393:
        add r14, 5
        jmp ac97snd_LBB12_319
ac97snd_LBB12_394:
        mov rax, qword[rbp - 56]
        movzx r8d, word[rax + 66]
        mov r13, qword[rbp - 96]
        jmp ac97snd_LBB12_395
ac97snd_LBB12_315:
        mov word[rcx + 4*r13 + 2], 64
        add edx, 64
        mov dword[r11 + 60], edx
        mov ebx, r12d
        mov r11, qword[rbp - 48]
        mov r8d, eax
ac97snd_LBB12_395:
        inc r13
        jmp ac97snd_LBB12_270
ac97snd_LBB12_271:
        mov r12, qword[rbp - 56]
        movzx ecx, word[r12 + 64]
        xor edx, edx
ac97snd_LBB12_272:
        cmp rcx, rdx
        je ac97snd_LBB12_278
        movzx esi, byte[r12 + rdx + 72]
        inc rdx
        cmp r8w, si
        ja ac97snd_LBB12_272
        xor edx, edx
ac97snd_LBB12_275:
        cmp rcx, rdx
        je ac97snd_LBB12_276
        movzx esi, byte[r12 + rdx + 72]
        cmp r8w, si
        ja ac97snd_LBB12_398
        mov byte[r12 + rdx + 72], r8b
ac97snd_LBB12_398:
        inc rdx
        jmp ac97snd_LBB12_275
ac97snd_LBB12_276:
        mov rdx, qword[r12]
        mov word[rdx + 4*rax + 2], 64
        mov ecx, dword[r12 + 60]
        cmp ecx, 65535
        jae ac97snd_LBB12_898
        mov word[rdx + 4*rax], cx
        inc r8d
        mov word[r12 + 66], r8w
        add ecx, 64
        mov dword[r12 + 60], ecx
ac97snd_LBB12_278:
        movzx eax, byte[rbp - 112]
        mov qword[rbp - 144], rax
        push 104
        pop r9
        xor r10d, r10d
ac97snd_LBB12_279:
        cmp r10, qword[rbp - 144]
        je ac97snd_LBB12_851
        xor eax, eax
        mov ecx, 0
        cmp ebx, r15d
        jae ac97snd_LBB12_282
        mov ecx, ebx
        movzx ecx, byte[r11 + rcx]
ac97snd_LBB12_282:
        lea edx, [rbx + 1]
        cmp edx, r15d
        mov r8b, byte[rbp - 68]
        jae ac97snd_LBB12_284
        mov eax, edx
        movzx eax, byte[r11 + rax]
        shl eax, 8
ac97snd_LBB12_284:
        lea esi, [rbx + 2]
        xor r13d, r13d
        mov edx, 0
        cmp esi, r15d
        jae ac97snd_LBB12_286
        mov edx, esi
        movzx edx, byte[r11 + rdx]
ac97snd_LBB12_286:
        lea esi, [rbx + 3]
        cmp esi, r15d
        jae ac97snd_LBB12_288
        mov esi, esi
        movzx r13d, byte[r11 + rsi]
        shl r13d, 8
ac97snd_LBB12_288:
        or r13d, edx
        or eax, ecx
        shl r13d, 16
        or r13d, eax
        add r13d, ebx
        lea eax, [rbx + 27]
        xor r14d, r14d
        mov ecx, 0
        cmp eax, r13d
        jae ac97snd_LBB12_290
        mov eax, eax
        movzx ecx, byte[r11 + rax]
ac97snd_LBB12_290:
        lea eax, [rbx + 28]
        cmp eax, r13d
        jae ac97snd_LBB12_292
        mov eax, eax
        movzx r14d, byte[r11 + rax]
        shl r14d, 8
ac97snd_LBB12_292:
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 16]
        imul rdi, r10, 304
        add rdi, rax
        or r14d, ecx
        je ac97snd_LBB12_293
        mov qword[rbp - 64], rdi
        push 40
        pop rcx
        mov qword[rbp - 112], rcx
        cmp r8b, 2
        jne ac97snd_LBB12_409
        lea esi, [rbx + 29]
        xor ecx, ecx
        mov edx, 0
        cmp esi, r13d
        jae ac97snd_LBB12_402
        mov edx, esi
        movzx edx, byte[r11 + rdx]
ac97snd_LBB12_402:
        lea esi, [rbx + 30]
        cmp esi, r13d
        jae ac97snd_LBB12_404
        mov ecx, esi
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
ac97snd_LBB12_404:
        lea edi, [rbx + 31]
        xor r8d, r8d
        mov esi, 0
        cmp edi, r13d
        jae ac97snd_LBB12_406
        mov esi, edi
        movzx esi, byte[r11 + rsi]
ac97snd_LBB12_406:
        lea edi, [rbx + 32]
        cmp edi, r13d
        jae ac97snd_LBB12_408
        mov edi, edi
        movzx r8d, byte[r11 + rdi]
        shl r8d, 8
ac97snd_LBB12_408:
        or r8d, esi
        or ecx, edx
        shl r8d, 16
        or r8d, ecx
        mov qword[rbp - 112], r8
ac97snd_LBB12_409:
        lea ecx, [rbx + 33]
        add rax, r9
        xor edx, edx
ac97snd_LBB12_410:
        cmp rdx, 96
        je ac97snd_LBB12_411
        lea rsi, [rcx + rdx]
        cmp esi, r13d
        jae ac97snd_LBB12_414
        mov esi, esi
        movzx esi, byte[r11 + rsi]
        jmp ac97snd_LBB12_416
ac97snd_LBB12_414:
        xor esi, esi
ac97snd_LBB12_416:
        mov word[rax + 2*rdx], si
        movzx r8d, si
        mov di, -1
        cmp r14d, r8d
        jbe ac97snd_LBB12_418
        mov rdi, qword[rbp - 56]
        add si, word[rdi + 68]
        mov edi, esi
ac97snd_LBB12_418:
        mov word[rax + 2*rdx], di
        inc rdx
        jmp ac97snd_LBB12_410
ac97snd_LBB12_411:
        mov qword[rbp - 136], r10
        mov qword[rbp - 120], r9
        lea ecx, [rbx + 129]
        mov rdi, qword[rbp - 64]
        mov rsi, r11
        mov edx, r13d
        mov r12, r11
        call xm_load_xm0104_envelope_points
        lea eax, [rbx + 225]
        cmp eax, r13d
        jae ac97snd_LBB12_412
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_420
ac97snd_LBB12_293:
        add rdi, 104
        mov ecx, 192
        mov al, -1
        rep stosb
        jmp ac97snd_LBB12_548
ac97snd_LBB12_412:
        xor eax, eax
ac97snd_LBB12_420:
        mov rdi, qword[rbp - 64]
        mov byte[rdi + 48], al
        lea eax, [rbx + 227]
        cmp eax, r13d
        jae ac97snd_LBB12_421
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_423
ac97snd_LBB12_421:
        xor eax, eax
ac97snd_LBB12_423:
        mov byte[rdi + 49], al
        lea eax, [rbx + 228]
        cmp eax, r13d
        jae ac97snd_LBB12_424
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_426
ac97snd_LBB12_424:
        xor eax, eax
ac97snd_LBB12_426:
        mov byte[rdi + 50], al
        lea eax, [rbx + 229]
        cmp eax, r13d
        jae ac97snd_LBB12_427
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_429
ac97snd_LBB12_427:
        xor eax, eax
ac97snd_LBB12_429:
        mov byte[rdi + 51], al
        lea eax, [rbx + 233]
        cmp eax, r13d
        jae ac97snd_LBB12_430
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_432
ac97snd_LBB12_430:
        xor eax, eax
ac97snd_LBB12_432:
        movzx esi, al
        mov r12, rdi
        call xm_check_and_fix_envelope
        lea rdi, [r12 + 52]
        lea ecx, [rbx + 177]
        mov qword[rbp - 80], rdi
        mov r12, qword[rbp - 48]
        mov rsi, r12
        mov edx, r13d
        call xm_load_xm0104_envelope_points
        lea eax, [rbx + 226]
        cmp eax, r13d
        jae ac97snd_LBB12_433
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_435
ac97snd_LBB12_433:
        xor eax, eax
ac97snd_LBB12_435:
        mov rcx, qword[rbp - 64]
        mov byte[rcx + 100], al
        lea eax, [rbx + 230]
        cmp eax, r13d
        jae ac97snd_LBB12_436
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_438
ac97snd_LBB12_436:
        xor eax, eax
ac97snd_LBB12_438:
        mov byte[rcx + 101], al
        lea eax, [rbx + 231]
        cmp eax, r13d
        jae ac97snd_LBB12_439
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_441
ac97snd_LBB12_439:
        xor eax, eax
ac97snd_LBB12_441:
        mov byte[rcx + 102], al
        lea eax, [rbx + 232]
        cmp eax, r13d
        jae ac97snd_LBB12_442
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_444
ac97snd_LBB12_442:
        xor eax, eax
ac97snd_LBB12_444:
        mov byte[rcx + 103], al
        lea eax, [rbx + 234]
        cmp eax, r13d
        jae ac97snd_LBB12_445
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ac97snd_LBB12_447
ac97snd_LBB12_445:
        xor eax, eax
ac97snd_LBB12_447:
        movzx esi, al
        mov rdi, qword[rbp - 80]
        call xm_check_and_fix_envelope
        lea eax, [rbx + 235]
        cmp eax, r13d
        jae ac97snd_LBB12_448
        mov eax, eax
        mov r11, qword[rbp - 48]
        movzx eax, byte[r11 + rax]
        test eax, eax
        mov rdx, qword[rbp - 64]
        je ac97snd_LBB12_456
        cmp eax, 3
        je ac97snd_LBB12_454
        cmp eax, 2
        je ac97snd_LBB12_455
        cmp eax, 1
        jne ac97snd_LBB12_898
        mov al, 2
        jmp ac97snd_LBB12_456
ac97snd_LBB12_448:
        xor eax, eax
        mov r11, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
ac97snd_LBB12_456:
        mov byte[rdx + 298], al
        lea eax, [rbx + 236]
        cmp eax, r13d
        jae ac97snd_LBB12_457
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_459
ac97snd_LBB12_457:
        xor eax, eax
ac97snd_LBB12_459:
        mov byte[rdx + 299], al
        lea eax, [rbx + 237]
        cmp eax, r13d
        jae ac97snd_LBB12_460
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_462
ac97snd_LBB12_460:
        xor eax, eax
ac97snd_LBB12_462:
        mov byte[rdx + 300], al
        lea eax, [rbx + 238]
        cmp eax, r13d
        jae ac97snd_LBB12_463
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_465
ac97snd_LBB12_463:
        xor eax, eax
ac97snd_LBB12_465:
        mov byte[rdx + 301], al
        lea eax, [rbx + 239]
        cmp eax, r13d
        jae ac97snd_LBB12_466
        mov eax, eax
        movzx eax, byte[r11 + rax]
        jmp ac97snd_LBB12_468
ac97snd_LBB12_466:
        xor eax, eax
ac97snd_LBB12_468:
        add ebx, 240
        cmp ebx, r13d
        jae ac97snd_LBB12_469
        mov ecx, ebx
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
        jmp ac97snd_LBB12_471
ac97snd_LBB12_469:
        xor ecx, ecx
ac97snd_LBB12_471:
        movzx eax, ax
        or eax, ecx
        mov word[rdx + 296], ax
        mov rcx, qword[rbp - 56]
        movzx edx, word[rcx + 68]
        lea eax, [rdx + r14]
        mov word[rcx + 68], ax
        mov eax, r14d
        mov esi, edx
        shl esi, 4
        shl edx, 4
        mov qword[rbp - 152], rdx
        mov qword[rbp - 96], rax
        mov rcx, rax
ac97snd_LBB12_472:
        mov rax, qword[rbp - 56]
        mov rdx, qword[rax + 24]
        sub rcx, 1
        jb ac97snd_LBB12_473
        mov rax, qword[rbp - 112]
        lea r8d, [rax + r13]
        xor r9d, r9d
        mov ebx, 0
        cmp r13d, r8d
        jae ac97snd_LBB12_484
        mov eax, r13d
        movzx ebx, byte[r11 + rax]
ac97snd_LBB12_484:
        mov qword[rbp - 64], rcx
        lea eax, [r13 + 1]
        cmp eax, r8d
        jae ac97snd_LBB12_486
        mov eax, eax
        movzx r9d, byte[r11 + rax]
        shl r9d, 8
ac97snd_LBB12_486:
        lea edi, [r13 + 2]
        xor eax, eax
        mov ecx, 0
        cmp edi, r8d
        jae ac97snd_LBB12_488
        mov ecx, edi
        movzx ecx, byte[r11 + rcx]
ac97snd_LBB12_488:
        lea edi, [r13 + 3]
        cmp edi, r8d
        jae ac97snd_LBB12_490
        mov eax, edi
        movzx eax, byte[r11 + rax]
        shl eax, 8
ac97snd_LBB12_490:
        or eax, ecx
        shl eax, 16
        or r9d, eax
        or r9d, ebx
        mov dword[rdx + rsi], r9d
        lea ecx, [r13 + 4]
        xor r14d, r14d
        mov eax, 0
        cmp ecx, r8d
        jae ac97snd_LBB12_492
        mov eax, ecx
        movzx eax, byte[r11 + rax]
ac97snd_LBB12_492:
        mov dword[rbp - 80], eax
        lea eax, [r13 + 5]
        cmp eax, r8d
        jae ac97snd_LBB12_494
        mov eax, eax
        movzx r14d, byte[r11 + rax]
        shl r14d, 8
ac97snd_LBB12_494:
        lea edi, [r13 + 6]
        xor ecx, ecx
        mov r10d, 0
        cmp edi, r8d
        jae ac97snd_LBB12_496
        mov eax, edi
        movzx r10d, byte[r11 + rax]
ac97snd_LBB12_496:
        mov qword[rbp - 104], rbx
        lea eax, [r13 + 7]
        cmp eax, r8d
        jae ac97snd_LBB12_498
        mov eax, eax
        movzx ecx, byte[r11 + rax]
        shl ecx, 8
ac97snd_LBB12_498:
        lea edi, [r13 + 8]
        xor ebx, ebx
        mov r12d, 0
        cmp edi, r8d
        jae ac97snd_LBB12_500
        mov eax, edi
        movzx r12d, byte[r11 + rax]
ac97snd_LBB12_500:
        lea eax, [r13 + 9]
        cmp eax, r8d
        jae ac97snd_LBB12_502
        mov eax, eax
        movzx ebx, byte[r11 + rax]
        shl ebx, 8
ac97snd_LBB12_502:
        lea eax, [r13 + 10]
        xor r11d, r11d
        mov edi, 0
        cmp eax, r8d
        jae ac97snd_LBB12_504
        mov eax, eax
        mov rdi, qword[rbp - 48]
        movzx edi, byte[rdi + rax]
ac97snd_LBB12_504:
        lea eax, [r13 + 11]
        cmp eax, r8d
        jae ac97snd_LBB12_506
        mov eax, eax
        mov r11, qword[rbp - 48]
        movzx r11d, byte[r11 + rax]
        shl r11d, 8
ac97snd_LBB12_506:
        or r11d, edi
        or ebx, r12d
        shl r11d, 16
        or r11d, ebx
        mov dword[rdx + rsi + 8], r11d
        lea eax, [r13 + 14]
        xor ebx, ebx
        cmp eax, r8d
        jae ac97snd_LBB12_508
        mov eax, eax
        mov rdi, qword[rbp - 48]
        movzx ebx, byte[rdi + rax]
ac97snd_LBB12_508:
        or r14d, dword[rbp - 80]
        or ecx, r10d
        shl ecx, 16
        or ecx, r14d
        cmp ecx, r9d
        cmovae ecx, r9d
        mov edi, r9d
        sub edi, ecx
        cmp r11d, edi
        jbe ac97snd_LBB12_510
        and dword[rdx + rsi + 8], 0
        xor r11d, r11d
ac97snd_LBB12_510:
        xor eax, eax
        mov r14d, 0
        cmp r11d, edi
        ja ac97snd_LBB12_512
        mov r14d, r11d
ac97snd_LBB12_512:
        add r14d, ecx
        test bl, 3
        cmove r14d, r9d
        mov dword[rdx + rsi + 4], r14d
        lea ecx, [r13 + 12]
        cmp ecx, r8d
        jae ac97snd_LBB12_514
        mov eax, ecx
        mov rcx, qword[rbp - 48]
        mov al, byte[rcx + rax]
ac97snd_LBB12_514:
        movzx eax, al
        cmp al, 64
        push 64
        pop rcx
        cmovae eax, ecx
        lea ecx, [r13 + 13]
        cmp ecx, r8d
        jae ac97snd_LBB12_515
        mov ecx, ecx
        mov rdi, qword[rbp - 48]
        movsx ecx, byte[rdi + rcx]
        sub ecx, -128
        shr ecx, 3
        add cl, -16
        jmp ac97snd_LBB12_517
ac97snd_LBB12_515:
        xor ecx, ecx
ac97snd_LBB12_517:
        add al, al
        mov edi, ebx
        shr dil, 1
        and dil, 1
        or dil, al
        mov byte[rdx + rsi + 14], cl
        mov byte[rdx + rsi + 12], dil
        test bl, 3
        jne ac97snd_LBB12_519
        and dword[rdx + rsi + 8], 0
        xor r11d, r11d
ac97snd_LBB12_519:
        lea eax, [r13 + 15]
        cmp eax, r8d
        jae ac97snd_LBB12_520
        mov eax, eax
        mov rcx, qword[rbp - 48]
        mov al, byte[rcx + rax]
        jmp ac97snd_LBB12_522
ac97snd_LBB12_520:
        xor eax, eax
ac97snd_LBB12_522:
        mov byte[rdx + rsi + 13], al
        lea eax, [r13 + 16]
        cmp eax, r8d
        jae ac97snd_LBB12_523
        mov eax, eax
        mov rcx, qword[rbp - 48]
        mov al, byte[rcx + rax]
        jmp ac97snd_LBB12_525
ac97snd_LBB12_523:
        xor eax, eax
ac97snd_LBB12_525:
        mov rcx, qword[rbp - 64]
        mov byte[rdx + rsi + 15], al
        test bl, 16
        jne ac97snd_LBB12_526
        add r13d, 17
        cmp r13d, r8d
        mov r11, qword[rbp - 48]
        jae ac97snd_LBB12_530
        mov eax, r13d
        cmp byte[r11 + rax], -83
        jne ac97snd_LBB12_530
        or r14d, 1073741824
        mov dword[rdx + rsi + 4], r14d
        shr r9d, 1
        mov rax, qword[rbp - 104]
        and eax, 1
        add eax, r9d
        add eax, 16
        mov dword[rdx + rsi], eax
        jmp ac97snd_LBB12_530
ac97snd_LBB12_526:
        shr r11d, 1
        mov dword[rdx + rsi + 8], r11d
        shr r14d, 1
        or r14d, -2147483648
        mov dword[rdx + rsi + 4], r14d
        mov r11, qword[rbp - 48]
ac97snd_LBB12_530:
        add rsi, 16
        mov r13d, r8d
        jmp ac97snd_LBB12_472
ac97snd_LBB12_473:
        add rdx, qword[rbp - 152]
        mov rax, qword[rbp - 56]
        mov rcx, qword[rax + 32]
        mov qword[rbp - 64], rcx
        mov edi, dword[rax + 56]
        xor r8d, r8d
ac97snd_LBB12_474:
        cmp r8, qword[rbp - 96]
        je ac97snd_LBB12_547
        mov rax, r8
        shl rax, 4
        lea r10, [rdx + rax]
        mov ecx, edi
        mov rsi, qword[rbp - 64]
        lea r11, [rsi + 2*rcx]
        mov r9d, dword[rdx + rax + 4]
        bt r9d, 30
        jb ac97snd_LBB12_476
        test r9d, r9d
        js ac97snd_LBB12_534
        mov eax, r13d
        xor ecx, ecx
        xor esi, esi
ac97snd_LBB12_542:
        cmp r9, rcx
        je ac97snd_LBB12_546
        lea r14, [rax + rcx]
        xor ebx, ebx
        cmp r14d, r15d
        jae ac97snd_LBB12_545
        mov ebx, r14d
        mov r14, qword[rbp - 48]
        movzx ebx, byte[r14 + rbx]
ac97snd_LBB12_545:
        movsx esi, sil
        add esi, ebx
        mov ebx, esi
        shl ebx, 8
        mov word[r11 + 2*rcx], bx
        inc rcx
        jmp ac97snd_LBB12_542
ac97snd_LBB12_476:
        and r9d, -1073741825
        mov dword[r10 + 4], r9d
        lea eax, [r13 + 16]
        xor ebx, ebx
        xor r14d, r14d
        xor esi, esi
ac97snd_LBB12_477:
        cmp r9, r14
        je ac97snd_LBB12_546
        mov ecx, r14d
        shr ecx, 1
        add ecx, eax
        xor r12d, r12d
        cmp ecx, r15d
        jae ac97snd_LBB12_480
        mov ecx, ecx
        mov r12, qword[rbp - 48]
        movzx r12d, byte[r12 + rcx]
ac97snd_LBB12_480:
        mov ecx, ebx
        and cl, 4
        shr r12d, cl
        and r12d, 15
        add r12d, r13d
        cmp r12d, r15d
        jae ac97snd_LBB12_481
        mov ecx, r12d
        mov r12, qword[rbp - 48]
        movzx ecx, byte[r12 + rcx]
        jmp ac97snd_LBB12_532
ac97snd_LBB12_481:
        xor ecx, ecx
ac97snd_LBB12_532:
        movzx ecx, cx
        add ecx, esi
        mov esi, ecx
        shl ecx, 8
        mov word[r11 + 2*r14], cx
        inc r14
        add ebx, 4
        jmp ac97snd_LBB12_477
ac97snd_LBB12_534:
        and r9d, 1073741823
        mov dword[r10 + 4], r9d
        xor eax, eax
        mov ecx, r13d
        xor esi, esi
ac97snd_LBB12_535:
        cmp r9, rax
        je ac97snd_LBB12_546
        xor ebx, ebx
        mov r14d, 0
        cmp ecx, r15d
        jae ac97snd_LBB12_538
        mov r14d, ecx
        mov r12, qword[rbp - 48]
        movzx r14d, byte[r12 + r14]
ac97snd_LBB12_538:
        lea r12d, [rcx + 1]
        cmp r12d, r15d
        jae ac97snd_LBB12_540
        mov ebx, r12d
        mov r12, qword[rbp - 48]
        movzx ebx, byte[r12 + rbx]
        shl ebx, 8
ac97snd_LBB12_540:
        or ebx, r14d
        movsx esi, si
        add esi, ebx
        mov word[r11 + 2*rax], si
        inc rax
        add ecx, 2
        jmp ac97snd_LBB12_535
ac97snd_LBB12_546:
        add r13d, dword[r10]
        mov dword[r10], edi
        add r9d, edi
        inc r8
        mov edi, r9d
        mov r11, qword[rbp - 48]
        jmp ac97snd_LBB12_474
ac97snd_LBB12_547:
        mov rax, qword[rbp - 56]
        mov dword[rax + 56], r9d
        mov r9, qword[rbp - 120]
        mov r10, qword[rbp - 136]
ac97snd_LBB12_548:
        inc r10
        add r9, 304
        mov ebx, r13d
        mov r12, qword[rbp - 56]
        jmp ac97snd_LBB12_279
ac97snd_LBB12_455:
        mov al, 1
        jmp ac97snd_LBB12_456
ac97snd_LBB12_454:
        mov al, 4
        jmp ac97snd_LBB12_456
ac97snd_LBB12_615:
        cmp bx, dx
        jne ac97snd_LBB12_898
        add r14d, 96
        movzx eax, byte[r11 + 42]
        mov rdx, qword[rbp - 64]
ac97snd_LBB12_620:
        movzx ecx, byte[r11 + 43]
        shl ecx, 8
ac97snd_LBB12_621:
        or eax, ecx
        xor r13d, r13d
        cmp eax, 1
        setne r13b
        mov eax, r13d
        shl eax, 15
        mov dword[rbp - 64], eax
        shl r13b, 7
        lea rdi, [rdx + r12]
        add rdi, 720
        xor eax, eax
        mov dword[rbp - 156], r13d
        mov qword[rbp - 240], rdi
ac97snd_LBB12_622:
        movzx ebx, al
        cmp word[rbp - 84], bx
        jbe ac97snd_LBB12_623
        xor eax, eax
        mov ecx, 0
        cmp r14d, r15d
        jae ac97snd_LBB12_640
        mov ecx, r14d
        movzx ecx, byte[r11 + rcx]
ac97snd_LBB12_640:
        lea edx, [r14 + 1]
        cmp edx, r15d
        jae ac97snd_LBB12_642
        mov eax, edx
        movzx eax, byte[r11 + rax]
        shl eax, 8
ac97snd_LBB12_642:
        imul rdx, rbx, 304
        add rdx, rdi
        movzx r8d, bx
        xor esi, esi
ac97snd_LBB12_643:
        cmp rsi, 96
        je ac97snd_LBB12_644
        mov word[rdx + 2*rsi], bx
        inc rsi
        jmp ac97snd_LBB12_643
ac97snd_LBB12_644:
        or eax, ecx
        shl eax, 4
        cmp eax, r15d
        jae ac97snd_LBB12_696
        cmp byte[r11 + rax], 1
        jne ac97snd_LBB12_696
        mov r12d, eax
        lea rax, [r12 + 16]
        xor ecx, ecx
        mov edx, 0
        cmp eax, r15d
        jae ac97snd_LBB12_648
        movzx edx, byte[r11 + rax]
ac97snd_LBB12_648:
        lea rax, [r12 + 17]
        cmp eax, r15d
        jae ac97snd_LBB12_650
        movzx ecx, byte[r11 + rax]
        shl ecx, 8
ac97snd_LBB12_650:
        lea rax, [r12 + 18]
        xor r9d, r9d
        mov esi, 0
        cmp eax, r15d
        jae ac97snd_LBB12_652
        movzx esi, byte[r11 + rax]
ac97snd_LBB12_652:
        lea rax, [r12 + 19]
        cmp eax, r15d
        jae ac97snd_LBB12_654
        movzx r9d, byte[r11 + rax]
        shl r9d, 8
ac97snd_LBB12_654:
        lea rax, [r12 + 20]
        xor r10d, r10d
        mov dword[rbp - 80], 0
        cmp eax, r15d
        jae ac97snd_LBB12_656
        movzx eax, byte[r11 + rax]
        mov dword[rbp - 80], eax
ac97snd_LBB12_656:
        lea rax, [r12 + 21]
        cmp eax, r15d
        jae ac97snd_LBB12_658
        movzx r10d, byte[r11 + rax]
        shl r10d, 8
ac97snd_LBB12_658:
        lea rax, [r12 + 22]
        mov dword[rbp - 96], 0
        mov dword[rbp - 112], 0
        cmp eax, r15d
        jae ac97snd_LBB12_660
        movzx eax, byte[r11 + rax]
        mov dword[rbp - 112], eax
ac97snd_LBB12_660:
        lea rax, [r12 + 23]
        cmp eax, r15d
        jae ac97snd_LBB12_662
        movzx eax, byte[r11 + rax]
        shl eax, 8
        mov dword[rbp - 96], eax
ac97snd_LBB12_662:
        lea rax, [r12 + 24]
        mov dword[rbp - 68], 0
        mov dword[rbp - 120], 0
        cmp eax, r15d
        jae ac97snd_LBB12_664
        movzx eax, byte[r11 + rax]
        mov dword[rbp - 120], eax
ac97snd_LBB12_664:
        lea rax, [r12 + 25]
        cmp eax, r15d
        jae ac97snd_LBB12_666
        movzx eax, byte[r11 + rax]
        shl eax, 8
        mov dword[rbp - 68], eax
ac97snd_LBB12_666:
        lea rax, [r12 + 26]
        xor r13d, r13d
        mov dword[rbp - 152], 0
        cmp eax, r15d
        jae ac97snd_LBB12_668
        movzx eax, byte[r11 + rax]
        mov dword[rbp - 152], eax
ac97snd_LBB12_668:
        mov qword[rbp - 104], r14
        lea rax, [r12 + 27]
        cmp eax, r15d
        jae ac97snd_LBB12_670
        movzx r13d, byte[r11 + rax]
        shl r13d, 8
ac97snd_LBB12_670:
        lea rax, [r12 + 28]
        xor r14d, r14d
        mov dword[rbp - 136], 0
        cmp eax, r15d
        jae ac97snd_LBB12_672
        mov al, byte[r11 + rax]
        mov dword[rbp - 136], eax
ac97snd_LBB12_672:
        mov dword[rbp - 168], edx
        mov dword[rbp - 172], ecx
        lea rax, [r12 + 31]
        cmp eax, r15d
        jae ac97snd_LBB12_674
        movzx r14d, byte[r11 + rax]
ac97snd_LBB12_674:
        lea rdx, [r12 + 32]
        xor eax, eax
        mov ecx, 0
        cmp edx, r15d
        jae ac97snd_LBB12_676
        movzx ecx, byte[r11 + rdx]
ac97snd_LBB12_676:
        mov dword[rbp - 164], esi
        lea rdx, [r12 + 33]
        cmp edx, r15d
        jae ac97snd_LBB12_678
        movzx eax, byte[r11 + rdx]
        shl eax, 8
ac97snd_LBB12_678:
        lea rdi, [r12 + 34]
        xor edx, edx
        mov esi, 0
        cmp edi, r15d
        jae ac97snd_LBB12_680
        movzx esi, byte[r11 + rdi]
ac97snd_LBB12_680:
        mov dword[rbp - 160], r10d
        mov dword[rbp - 176], r9d
        mov qword[rbp - 144], r8
        lea rdi, [r12 + 35]
        cmp edi, r15d
        jae ac97snd_LBB12_682
        movzx edx, byte[r11 + rdi]
        shl edx, 8
ac97snd_LBB12_682:
        or edx, esi
        or eax, ecx
        shl edx, 16
        or edx, eax
        cvtsi2ss xmm0, rdx
        divss xmm0, dword[ac97snd_LCPI12_1]
        call log2f
        mulss xmm0, dword[ac97snd_LCPI12_2]
        cvttss2si eax, xmm0
        lea ecx, [rax + 2048]
        cmp cx, 4081
        jae ac97snd_LBB12_898
        mov ecx, dword[rbp - 172]
        or ecx, dword[rbp - 168]
        mov r8d, dword[rbp - 176]
        or r8d, dword[rbp - 164]
        shl r8d, 16
        or r8d, ecx
        mov ecx, dword[rbp - 160]
        or ecx, dword[rbp - 80]
        mov esi, dword[rbp - 96]
        or esi, dword[rbp - 112]
        shl esi, 16
        or esi, ecx
        mov ecx, dword[rbp - 68]
        or ecx, dword[rbp - 120]
        or r13d, dword[rbp - 152]
        shl r13d, 16
        or r13d, ecx
        mov edx, r8d
        sub edx, esi
        mov ecx, r13d
        sub ecx, esi
        cmp ecx, edx
        cmova r13d, esi
        cmp r8d, esi
        cmovb r13d, r8d
        mov rdi, qword[rbp - 144]
        shl edi, 4
        mov edx, eax
        shr edx, 4
        mov rsi, qword[rbp - 280]
        mov byte[rsi + rdi + 15], dl
        and al, 15
        mov byte[rsi + rdi + 14], al
        lea rdx, [rsi + rdi]
        test r14b, 1
        cmove r13d, r8d
        mov dword[rsi + rdi + 4], r13d
        je ac97snd_LBB12_685
        cmp ecx, r13d
        cmovae ecx, r13d
        mov dword[rdx + 8], ecx
ac97snd_LBB12_685:
        movzx eax, byte[rbp - 136]
        cmp al, 64
        push 64
        pop rcx
        cmovae eax, ecx
        mov cl, byte[rdx + 12]
        add al, al
        and cl, 1
        or cl, al
        mov byte[rdx + 12], cl
        mov byte[rdx + 13], -128
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 56]
        mov dword[rdx], eax
        mov rsi, r12
        or rsi, 13
        xor ecx, ecx
        mov edi, 0
        cmp esi, r15d
        mov r11, qword[rbp - 48]
        jae ac97snd_LBB12_687
        movzx edi, byte[r11 + rsi]
        shl edi, 16
ac97snd_LBB12_687:
        mov rsi, r12
        or rsi, 14
        cmp esi, r15d
        jae ac97snd_LBB12_689
        movzx ecx, byte[r11 + rsi]
ac97snd_LBB12_689:
        or r12, 15
        xor r8d, r8d
        cmp r12d, r15d
        jae ac97snd_LBB12_691
        movzx r8d, byte[r11 + r12]
        shl r8d, 8
ac97snd_LBB12_691:
        test r14b, 4
        je ac97snd_LBB12_693
        shr r13d, 1
        mov dword[rdx + 4], r13d
        shr dword[rdx + 8], 1
ac97snd_LBB12_693:
        mov rdx, qword[rbp - 248]
        lea rsi, [rdx + 2*rax]
        mov edx, r13d
        add ecx, edi
        add ecx, r8d
        shl ecx, 4
        mov edi, ecx
        xor r8d, r8d
        mov r12, qword[rbp - 56]
        mov r13d, dword[rbp - 156]
ac97snd_LBB12_694:
        cmp rdx, r8
        je ac97snd_LBB12_695
        test r14b, 4
        jne ac97snd_LBB12_698
        cmp edi, r15d
        jae ac97snd_LBB12_706
        mov r9d, edi
        mov r9b, byte[r11 + r9]
        jmp ac97snd_LBB12_708
ac97snd_LBB12_698:
        cmp ecx, r15d
        jae ac97snd_LBB12_699
        mov r9d, ecx
        movzx r9d, byte[r11 + r9]
        jmp ac97snd_LBB12_701
ac97snd_LBB12_706:
        xor r9d, r9d
ac97snd_LBB12_708:
        add r9b, r13b
        movzx r10d, r9b
        shl r10d, 8
        jmp ac97snd_LBB12_709
ac97snd_LBB12_699:
        xor r9d, r9d
ac97snd_LBB12_701:
        lea r10d, [rcx + 1]
        cmp r10d, r15d
        jae ac97snd_LBB12_702
        mov r10d, r10d
        movzx r10d, byte[r11 + r10]
        shl r10d, 8
        jmp ac97snd_LBB12_704
ac97snd_LBB12_702:
        xor r10d, r10d
ac97snd_LBB12_704:
        movzx r9d, r9w
        or r9d, dword[rbp - 64]
        add r10d, r9d
ac97snd_LBB12_709:
        mov word[rsi + 2*r8], r10w
        inc r8
        inc edi
        add ecx, 2
        jmp ac97snd_LBB12_694
ac97snd_LBB12_695:
        add edx, eax
        mov dword[r12 + 56], edx
        mov r14, qword[rbp - 104]
        mov rdi, qword[rbp - 240]
ac97snd_LBB12_696:
        add r14d, 2
        lea eax, [rbx + 1]
        jmp ac97snd_LBB12_622
ac97snd_LBB12_623:
        xorps xmm0, xmm0
        xor ebx, ebx
ac97snd_LBB12_624:
        movzx ebx, bl
        cmp word[rbp - 82], bx
        jbe ac97snd_LBB12_851
        xor r9d, r9d
        mov eax, 0
        cmp r14d, r15d
        jae ac97snd_LBB12_627
        mov eax, r14d
        movzx eax, byte[r11 + rax]
ac97snd_LBB12_627:
        lea ecx, [r14 + 1]
        cmp ecx, r15d
        jae ac97snd_LBB12_629
        mov ecx, ecx
        movzx r9d, byte[r11 + rcx]
        shl r9d, 8
ac97snd_LBB12_629:
        or r9d, eax
        movzx eax, bx
        shl r9d, 4
        mov rcx, qword[r12]
        mov word[rcx + 4*rax + 2], 64
        mov edx, eax
        shl edx, 6
        mov word[rcx + 4*rax], dx
        xor ecx, ecx
        mov eax, 0
        cmp r9d, r15d
        jae ac97snd_LBB12_631
        movzx eax, byte[r11 + r9]
ac97snd_LBB12_631:
        mov qword[rbp - 104], r14
        mov rdi, qword[r12 + 8]
        mov sil, byte[r12 + 70]
        mov byte[rbp - 64], sil
        mov esi, r9d
        or rsi, 1
        cmp esi, r15d
        jae ac97snd_LBB12_633
        movzx ecx, byte[r11 + rsi]
        shl ecx, 8
ac97snd_LBB12_633:
        mov qword[rbp - 96], rbx
        imul rsi, rbx, 320
        mov qword[rbp - 80], rsi
        movzx esi, byte[rbp - 64]
        imul rdx, rsi
        lea r11, [rdx + 4*rdx]
        mov qword[rbp - 112], rdi
        add r11, rdi
        add eax, r9d
        add eax, ecx
        or r9d, 2
        movaps dqword[rbp - 336], xmm0
        movaps dqword[rbp - 352], xmm0
        xor edi, edi
        mov r14, r11
ac97snd_LBB12_634:
        cmp r9d, eax
        jae ac97snd_LBB12_816
        cmp di, 63
        ja ac97snd_LBB12_816
        cmp r9d, r15d
        jae ac97snd_LBB12_637
        mov r12d, r9d
        mov rcx, qword[rbp - 48]
        movzx r10d, byte[rcx + r12]
        lea rcx, [r12 + 1]
        test r10d, r10d
        je ac97snd_LBB12_711
        mov r13d, r10d
        and r13d, 31
        movzx edx, byte[rbp + r13 - 320]
        cmp rdx, 16
        jb ac97snd_LBB12_714
        add r9d, 3
        test r10b, 32
        cmove r9d, ecx
        bt r10d, 6
        adc r9d, 0
        lea ecx, [r9 + 2]
        test r10b, r10b
        cmovns ecx, r9d
        mov r9d, ecx
        jmp ac97snd_LBB12_634
ac97snd_LBB12_637:
        inc r9d
        mov ecx, r9d
ac97snd_LBB12_711:
        lea rdx, [rsi + 4*rsi]
        add r14, rdx
        inc edi
        mov r9d, ecx
        jmp ac97snd_LBB12_634
ac97snd_LBB12_714:
        movzx ebx, byte[rbp + rdx - 208]
        lea rbx, [rbx + 4*rbx]
        add rbx, r14
        test r10b, 32
        je ac97snd_LBB12_727
        cmp ecx, r15d
        jae ac97snd_LBB12_716
        mov r8, qword[rbp - 48]
        mov cl, byte[r8 + rcx]
        jmp ac97snd_LBB12_718
ac97snd_LBB12_716:
        xor ecx, ecx
ac97snd_LBB12_718:
        add r12, 2
        cmp r12d, r15d
        jae ac97snd_LBB12_719
        mov r8, qword[rbp - 48]
        mov r12b, byte[r8 + r12]
        jmp ac97snd_LBB12_721
ac97snd_LBB12_719:
        xor r12d, r12d
ac97snd_LBB12_721:
        mov byte[rbx + 1], r12b
        cmp cl, -2
        je ac97snd_LBB12_722
        movzx r8d, cl
        cmp r8d, 255
        jne ac97snd_LBB12_725
        test r12b, r12b
        push 98
        pop rcx
        mov r8d, 0
        cmove ecx, r8d
        jmp ac97snd_LBB12_726
ac97snd_LBB12_722:
        mov cl, -128
        jmp ac97snd_LBB12_726
ac97snd_LBB12_725:
        mov r8d, ecx
        shr r8b, 4
        movzx r8d, r8b
        imul r8d, r8d, 12
        and cl, 15
        add cl, r8b
        inc cl
ac97snd_LBB12_726:
        add r9d, 3
        mov byte[rbx], cl
        mov ecx, r9d
ac97snd_LBB12_727:
        test r10b, 64
        je ac97snd_LBB12_731
        mov r9b, 16
        cmp ecx, r15d
        jae ac97snd_LBB12_730
        mov r8d, ecx
        mov r9, qword[rbp - 48]
        mov r9b, byte[r9 + r8]
        add r9b, 16
ac97snd_LBB12_730:
        mov byte[rbx + 2], r9b
        inc ecx
ac97snd_LBB12_731:
        mov r9d, ecx
        test r10b, r10b
        jns ac97snd_LBB12_634
        mov r10d, r9d
        cmp r9d, r15d
        jae ac97snd_LBB12_733
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + r10]
        jmp ac97snd_LBB12_735
ac97snd_LBB12_733:
        xor ecx, ecx
ac97snd_LBB12_735:
        mov byte[rbx + 3], cl
        inc r10
        cmp r10d, r15d
        jae ac97snd_LBB12_736
        mov r8, qword[rbp - 48]
        mov r10b, byte[r8 + r10]
        lea r8, [rbx + 4]
        mov byte[rbx + 4], r10b
        test r10b, r10b
        je ac97snd_LBB12_739
        mov byte[rbp + r13 - 352], r10b
        mov cl, byte[rbx + 3]
        jmp ac97snd_LBB12_739
ac97snd_LBB12_736:
        lea r8, [rbx + 4]
        mov byte[rbx + 4], 0
ac97snd_LBB12_739:
        add r9d, 2
        cmp cl, 1
        je ac97snd_LBB12_814
        movzx ecx, cl
        cmp ecx, 2
        je ac97snd_LBB12_760
        cmp ecx, 3
        je ac97snd_LBB12_761
        cmp ecx, 4
        je ac97snd_LBB12_770
        cmp ecx, 5
        je ac97snd_LBB12_773
        cmp ecx, 6
        je ac97snd_LBB12_774
        cmp ecx, 7
        je ac97snd_LBB12_766
        cmp ecx, 8
        je ac97snd_LBB12_767
        cmp ecx, 9
        je ac97snd_LBB12_775
        cmp ecx, 10
        je ac97snd_LBB12_776
        cmp ecx, 11
        je ac97snd_LBB12_771
        cmp ecx, 12
        je ac97snd_LBB12_772
        cmp ecx, 15
        je ac97snd_LBB12_768
        cmp ecx, 17
        je ac97snd_LBB12_777
        cmp ecx, 18
        je ac97snd_LBB12_779
        cmp ecx, 19
        je ac97snd_LBB12_780
        cmp ecx, 20
        je ac97snd_LBB12_811
        cmp ecx, 21
        je ac97snd_LBB12_769
        cmp ecx, 22
        je ac97snd_LBB12_762
        cmp ecx, 24
        jne ac97snd_LBB12_759
        mov cl, byte[r8]
        cmp cl, -128
        ja ac97snd_LBB12_813
        mov byte[rbx + 3], 40
        lea edx, [rcx + rcx]
        cmp cl, -128
        movzx ecx, dl
        mov edx, 255
        cmove ecx, edx
        mov byte[rbx + 4], cl
        jmp ac97snd_LBB12_634
ac97snd_LBB12_773:
        mov byte[rbx + 3], 24
        jmp ac97snd_LBB12_634
ac97snd_LBB12_766:
        mov byte[rbx + 3], 3
        jmp ac97snd_LBB12_634
ac97snd_LBB12_776:
        mov byte[rbx + 3], 48
        jmp ac97snd_LBB12_634
ac97snd_LBB12_811:
        mov byte[rbx + 3], 15
        mov cl, byte[rbx + 4]
        cmp cl, 33
        jae ac97snd_LBB12_634
        jmp ac97snd_LBB12_812
ac97snd_LBB12_775:
        mov byte[rbx + 3], 49
        jmp ac97snd_LBB12_634
ac97snd_LBB12_772:
        mov byte[rbx + 3], 28
        jmp ac97snd_LBB12_634
ac97snd_LBB12_762:
        cmp byte[r8], 64
        ja ac97snd_LBB12_813
        mov byte[rbx + 3], 16
        jmp ac97snd_LBB12_634
ac97snd_LBB12_774:
        mov byte[rbx + 3], 23
        jmp ac97snd_LBB12_634
ac97snd_LBB12_769:
        mov byte[rbx + 3], 22
        jmp ac97snd_LBB12_634
ac97snd_LBB12_777:
        mov byte[rbx + 3], 32
        mov cl, byte[rbx + 4]
        cmp cl, 15
        ja ac97snd_LBB12_634
        or cl, -128
        mov byte[r8], cl
        jmp ac97snd_LBB12_634
ac97snd_LBB12_759:
        mov cl, byte[r8]
ac97snd_LBB12_812:
        test cl, cl
        je ac97snd_LBB12_815
ac97snd_LBB12_813:
        mov byte[rbx + 3], -1
        jmp ac97snd_LBB12_634
ac97snd_LBB12_770:
        mov byte[rbx + 3], 31
        jmp ac97snd_LBB12_634
ac97snd_LBB12_814:
        mov byte[rbx + 3], 14
        cmp byte[rbx + 4], 0
        jne ac97snd_LBB12_634
        jmp ac97snd_LBB12_815
ac97snd_LBB12_780:
        mov r10b, byte[r8]
        test r10b, r10b
        jne ac97snd_LBB12_782
        mov r10b, byte[rbp + r13 - 352]
        mov byte[r8], r10b
        test r10b, r10b
        je ac97snd_LBB12_815
ac97snd_LBB12_782:
        mov r13, r8
        mov r12d, r10d
        shr r12b, 4
        movzx ecx, r12b
        lea r8d, [rcx - 12]
        cmp r8d, 3
        jb ac97snd_LBB12_809
        cmp ecx, 11
        je ac97snd_LBB12_808
        cmp ecx, 2
        je ac97snd_LBB12_785
        cmp ecx, 3
        je ac97snd_LBB12_787
        cmp ecx, 4
        mov r12, r13
        je ac97snd_LBB12_793
        cmp ecx, 8
        je ac97snd_LBB12_801
        cmp ecx, 10
        je ac97snd_LBB12_802
        cmp ecx, 1
        jne ac97snd_LBB12_813
        mov word[rbx + 3], 291
        jmp ac97snd_LBB12_634
ac97snd_LBB12_815:
        mov byte[rbx + 3], 0
        jmp ac97snd_LBB12_634
ac97snd_LBB12_767:
        mov byte[rbx + 3], 4
        jmp ac97snd_LBB12_634
ac97snd_LBB12_779:
        mov byte[rbx + 3], 47
        jmp ac97snd_LBB12_634
ac97snd_LBB12_761:
        mov byte[rbx + 3], 13
        jmp ac97snd_LBB12_634
ac97snd_LBB12_771:
        mov byte[rbx + 3], 26
        jmp ac97snd_LBB12_634
ac97snd_LBB12_768:
        mov byte[rbx + 3], 9
        jmp ac97snd_LBB12_634
ac97snd_LBB12_760:
        mov byte[rbx + 3], 11
        jmp ac97snd_LBB12_634
ac97snd_LBB12_809:
        or r12b, 32
        jmp ac97snd_LBB12_810
ac97snd_LBB12_793:
        mov cl, 39
        jmp ac97snd_LBB12_794
ac97snd_LBB12_802:
        mov byte[rbx + 3], 40
        and r10b, 15
        cmp r10b, 7
        ja ac97snd_LBB12_813
        movzx ecx, r10b
        mov r8d, 240
        bt r8d, ecx
        jae ac97snd_LBB12_804
        mov byte[r12], -128
        jmp ac97snd_LBB12_634
ac97snd_LBB12_801:
        mov byte[rbx + 3], 40
        and r10b, 15
        movzx ecx, r10b
        imul ecx, ecx, 17
        mov byte[rbx + 4], cl
        jmp ac97snd_LBB12_634
ac97snd_LBB12_808:
        mov r12b, 38
        jmp ac97snd_LBB12_810
ac97snd_LBB12_787:
        mov cl, 36
        mov r12, r13
ac97snd_LBB12_794:
        mov byte[rbx + 3], cl
        and r10b, 3
        cmp r10b, 3
        je ac97snd_LBB12_800
        movzx ecx, r10b
        cmp ecx, 1
        je ac97snd_LBB12_798
        cmp ecx, 2
        jne ac97snd_LBB12_797
        mov byte[r12], 2
        jmp ac97snd_LBB12_634
ac97snd_LBB12_785:
        mov r12b, 37
ac97snd_LBB12_810:
        mov byte[rbx + 3], r12b
        and r10b, 15
        mov byte[rbx + 4], r10b
        jmp ac97snd_LBB12_634
ac97snd_LBB12_798:
        mov byte[r12], 1
        jmp ac97snd_LBB12_634
ac97snd_LBB12_800:
        mov byte[r12], 3
        jmp ac97snd_LBB12_634
ac97snd_LBB12_797:
        mov byte[r12], 0
        jmp ac97snd_LBB12_634
ac97snd_LBB12_804:
        push 5
        pop r8
        bt r8d, ecx
        jae ac97snd_LBB12_806
        cmp dl, 8
        mov ecx, 0
        adc cl, -1
        mov byte[r12], cl
        jmp ac97snd_LBB12_634
ac97snd_LBB12_806:
        cmp dl, 8
        mov ecx, 0
        sbb ecx, ecx
        mov byte[r12], cl
        jmp ac97snd_LBB12_634
ac97snd_LBB12_816:
        xor edx, edx
        mov ecx, 195
        xor eax, eax
        lea rdi, [rbp - 2912]
        rep stosb
        xor eax, eax
        mov r14, qword[rbp - 104]
        mov rbx, qword[rbp - 96]
        mov r13, qword[rbp - 112]
ac97snd_LBB12_817:
        cmp al, 64
        je ac97snd_LBB12_829
        xor ecx, ecx
        mov dil, byte[rbp - 64]
ac97snd_LBB12_819:
        sub dil, 1
        jb ac97snd_LBB12_820
        cmp byte[r11 + 3], 38
        jne ac97snd_LBB12_824
        mov cl, byte[r11 + 4]
        or cl, -128
        and word[r11 + 3], 0
ac97snd_LBB12_824:
        add r11, 5
        jmp ac97snd_LBB12_819
ac97snd_LBB12_820:
        mov edi, ecx
        neg dil
        jno ac97snd_LBB12_825
        mov ecx, eax
        jmp ac97snd_LBB12_827
ac97snd_LBB12_825:
        test cl, cl
        jns ac97snd_LBB12_828
        movzx edx, dl
        lea rdi, [rdx + 2*rdx]
        mov byte[rbp + rdi - 2911], al
        and cl, 127
        mov byte[rbp + rdi - 2910], cl
        lea ecx, [rax + 1]
        inc dl
ac97snd_LBB12_827:
        movzx edi, dl
        lea rdi, [rdi + 2*rdi]
        mov byte[rbp + rdi - 2912], cl
ac97snd_LBB12_828:
        inc al
        jmp ac97snd_LBB12_817
ac97snd_LBB12_829:
        mov rax, rsi
        imul rax, rbx
        imul rax, rax, 320
        add rax, r13
        add rax, 4
        add r13, 4
        lea rcx, [rsi + 4*rsi]
        xor edx, edx
        mov r12, qword[rbp - 56]
ac97snd_LBB12_830:
        cmp rdx, 64
        je ac97snd_LBB12_849
        lea r9, [rdx + 2*rdx]
        mov dil, byte[rbp + r9 - 2910]
        test dil, dil
        je ac97snd_LBB12_848
        lea r8, [r9 + rbp]
        add r8, -2912
        movzx r10d, byte[r8]
        movzx r9d, byte[r8 + 1]
        cmp r10b, r9b
        jne ac97snd_LBB12_839
        lea r9, [r10 + 4*r10]
        add r9, qword[rbp - 80]
        imul r9, rsi
        add r9, r13
        mov r10b, byte[rbp - 64]
ac97snd_LBB12_834:
        sub r10b, 1
        jb ac97snd_LBB12_898
        cmp byte[r9 - 1], 0
        jne ac97snd_LBB12_838
        cmp byte[r9], 0
        je ac97snd_LBB12_837
ac97snd_LBB12_838:
        add r9, 5
        jmp ac97snd_LBB12_834
ac97snd_LBB12_839:
        cmp r10b, r9b
        jae ac97snd_LBB12_898
        cmp r9b, 63
        ja ac97snd_LBB12_898
        imul r10d, esi
        imul r9d, esi
        lea r9, [r9 + 4*r9]
        add r9, rax
        lea r10, [r10 + 4*r10]
        add r10, rax
        xor r11d, r11d
ac97snd_LBB12_842:
        cmp rcx, r11
        je ac97snd_LBB12_848
        cmp byte[r10 + r11 - 1], 0
        jne ac97snd_LBB12_900
        cmp byte[r10 + r11], 0
        jne ac97snd_LBB12_900
        cmp byte[r9 + r11 - 1], 0
        jne ac97snd_LBB12_900
        cmp byte[r9 + r11], 0
        je ac97snd_LBB12_847
ac97snd_LBB12_900:
        add r11, 5
        jmp ac97snd_LBB12_842
ac97snd_LBB12_837:
        mov byte[r9 - 1], 30
        mov byte[r9], dil
ac97snd_LBB12_848:
        inc rdx
        jmp ac97snd_LBB12_830
ac97snd_LBB12_847:
        mov r8b, 38
        mov byte[r11 + r10 - 1], r8b
        mov byte[r11 + r9 - 1], r8b
        mov byte[r11 + r9], dil
        jmp ac97snd_LBB12_848
ac97snd_LBB12_849:
        add r14d, 2
        inc bl
        mov r11, qword[rbp - 48]
        jmp ac97snd_LBB12_624
ac97snd_LBB12_13:
        movzx r10d, byte[rcx + 33]
        shl r10d, 3
        cmp r15d, 35
        jb ac97snd_LBB12_14
        movzx edx, byte[rcx + 34]
        shl edx, 3
        mov dword[rbp - 68], edx
        cmp r15d, 35
        je ac97snd_LBB12_17
        movzx ecx, byte[rcx + 35]
        shl ecx, 3
        mov dword[rbp - 120], ecx
        jmp ac97snd_LBB12_17
ac97snd_LBB12_14:
        mov dword[rbp - 68], 0
ac97snd_LBB12_17:
        shl eax, 3
        mov r8, qword[rbp - 48]
        movzx ecx, byte[r8 + 10]
ac97snd_LBB12_18:
        movzx edx, byte[r8 + 11]
        shl edx, 8
        movzx esi, cx
        or esi, edx
        mov rcx, qword[rbp - 56]
        mov dword[rbp - 136], esi
        mov word[rcx + 64], si
        xor ecx, ecx
        cmp r15d, 13
        jb ac97snd_LBB12_19
        movzx esi, byte[r8 + 12]
        xor ecx, ecx
        cmp r15d, 13
        jne ac97snd_LBB12_28
        mov edx, esi
        jmp ac97snd_LBB12_20
ac97snd_LBB12_19:
        xor edx, edx
ac97snd_LBB12_20:
        xor esi, esi
ac97snd_LBB12_32:
        mov r8, qword[rbp - 56]
ac97snd_LBB12_33:
        movzx ecx, cl
        or ecx, esi
        shl ecx, 16
        or ecx, edx
        mov dword[rbp - 104], ecx
        mov dword[r8 + 60], ecx
        xor edx, edx
        mov ecx, 0
        mov esi, 0
        cmp r15d, 17
        jb ac97snd_LBB12_40
        mov r8, qword[rbp - 48]
        movzx esi, byte[r8 + 16]
        xor edx, edx
        cmp r15d, 17
        jne ac97snd_LBB12_36
        mov ecx, esi
        xor esi, esi
        jmp ac97snd_LBB12_40
ac97snd_LBB12_36:
        movzx ecx, byte[r8 + 17]
        shl ecx, 8
        or ecx, esi
        xor esi, esi
        cmp r15d, 19
        jb ac97snd_LBB12_37
        mov dl, byte[r8 + 18]
        je ac97snd_LBB12_40
        movzx esi, byte[r8 + 19]
        shl esi, 8
        jmp ac97snd_LBB12_40
ac97snd_LBB12_234:
        movzx ebx, byte[rsi + 63]
        shl ebx, 8
        cmp r15d, 65
        jb ac97snd_LBB12_235
        mov dl, byte[rsi + 64]
        je ac97snd_LBB12_237
        movzx esi, byte[rsi + 65]
        shl esi, 8
        jmp ac97snd_LBB12_239
ac97snd_LBB12_37:
        xor edx, edx
ac97snd_LBB12_40:
        movzx edx, dl
        or edx, esi
        shl edx, 16
        or edx, ecx
        mov rcx, qword[rbp - 56]
        mov dword[rbp - 152], edx
        mov dword[rcx + 56], edx
        cmp r15d, 21
        jb ac97snd_LBB12_41
        mov rsi, qword[rbp - 48]
        movzx edx, byte[rsi + 20]
        je ac97snd_LBB12_43
        movzx ecx, byte[rsi + 21]
        shl ecx, 8
        movzx edx, dx
        or edx, ecx
        mov rcx, qword[rbp - 56]
        mov word[rcx + 66], dx
        cmp r15d, 23
        jb ac97snd_LBB12_45
        movzx r8d, byte[rsi + 22]
        jne ac97snd_LBB12_50
        mov ecx, r8d
        jmp ac97snd_LBB12_48
ac97snd_LBB12_41:
        xor edx, edx
ac97snd_LBB12_43:
        mov r11, qword[rbp - 56]
        mov word[r11 + 66], dx
        xor ecx, ecx
ac97snd_LBB12_49:
        mov dword[rbp - 144], ecx
        mov word[r11 + 68], cx
ac97snd_LBB12_51:
        mov byte[r11 + 70], 0
        xor r8d, r8d
ac97snd_LBB12_53:
        mov byte[r11 + 328], 0
ac97snd_LBB12_55:
        mov byte[r11 + 330], 0
ac97snd_LBB12_57:
        mov byte[r11 + 331], 0
ac97snd_LBB12_59:
        mov byte[r11 + 332], 0
ac97snd_LBB12_60:
        mov byte[r11 + 589], 0
        xor ecx, ecx
ac97snd_LBB12_63:
        push 104
        pop rsi
        mov qword[rbp - 64], rsi
        mov byte[r11 + 590], cl
        movzx ecx, r8b
        xor esi, esi
        mov r14, qword[rbp - 56]
ac97snd_LBB12_64:
        cmp rcx, rsi
        je ac97snd_LBB12_65
        lea r11d, [rsi + 64]
        cmp r11d, r15d
        jae ac97snd_LBB12_73
        mov r11, qword[rbp - 48]
        mov r11b, byte[r11 + rsi + 64]
        jmp ac97snd_LBB12_75
ac97snd_LBB12_73:
        xor r11d, r11d
ac97snd_LBB12_75:
        mov byte[r14 + rsi + 333], r11b
        inc rsi
        jmp ac97snd_LBB12_64
ac97snd_LBB12_65:
        mov edi, edi
        mov eax, eax
        mov ecx, r15d
        movzx edx, dx
        add rbx, qword[rbp - 80]
        mov rsi, qword[rbp - 56]
        add rbx, rsi
        add rbx, 618
        mov r11, qword[rbp - 48]
        lea r13, [r11 + 3]
        xor esi, esi
        xor r14d, r14d
ac97snd_LBB12_66:
        cmp rdx, r14
        je ac97snd_LBB12_67
        lea r11, [rdi + rsi]
        cmp r11, rcx
        jae ac97snd_LBB12_77
        movzx r11d, byte[r13 + rdi - 3]
        jmp ac97snd_LBB12_79
ac97snd_LBB12_77:
        xor r11d, r11d
ac97snd_LBB12_79:
        lea r12, [rdi + rsi]
        inc r12
        cmp r12, rcx
        jae ac97snd_LBB12_80
        movzx r12d, byte[r13 + rdi - 2]
        shl r12d, 8
        jmp ac97snd_LBB12_82
ac97snd_LBB12_80:
        xor r12d, r12d
ac97snd_LBB12_82:
        movzx r11d, r11w
        or r11d, r12d
        mov word[rbx + 4*r14 - 2], r11w
        lea r11, [rdi + rsi]
        add r11, 2
        cmp r11, rcx
        jae ac97snd_LBB12_83
        movzx r11d, byte[r13 + rdi - 1]
        jmp ac97snd_LBB12_85
ac97snd_LBB12_83:
        xor r11d, r11d
ac97snd_LBB12_85:
        lea r12, [rdi + rsi]
        add r12, 3
        cmp r12, rcx
        jae ac97snd_LBB12_86
        movzx r12d, byte[r13 + rdi]
        shl r12d, 8
        jmp ac97snd_LBB12_88
ac97snd_LBB12_86:
        xor r12d, r12d
ac97snd_LBB12_88:
        movzx r11d, r11w
        or r11d, r12d
        mov word[rbx + 4*r14], r11w
        inc r14
        add rsi, rax
        add r13, rax
        mov r11, qword[rbp - 48]
        jmp ac97snd_LBB12_66
ac97snd_LBB12_67:
        add edi, esi
        xor eax, eax
        mov r12, qword[rbp - 56]
        mov esi, dword[rbp - 104]
ac97snd_LBB12_68:
        cmp eax, esi
        je ac97snd_LBB12_105
        mov ecx, r8d
ac97snd_LBB12_70:
        sub cl, 1
        jb ac97snd_LBB12_71
        cmp edi, r15d
        jae ac97snd_LBB12_90
        mov edx, edi
        mov dl, byte[r11 + rdx]
        jmp ac97snd_LBB12_92
ac97snd_LBB12_90:
        xor edx, edx
ac97snd_LBB12_92:
        mov byte[r9], dl
        lea edx, [rdi + 1]
        cmp edx, r15d
        jae ac97snd_LBB12_93
        mov edx, edx
        mov dl, byte[r11 + rdx]
        jmp ac97snd_LBB12_95
ac97snd_LBB12_93:
        xor edx, edx
ac97snd_LBB12_95:
        mov byte[r9 + 1], dl
        lea edx, [rdi + 2]
        cmp edx, r15d
        jae ac97snd_LBB12_96
        mov edx, edx
        mov dl, byte[r11 + rdx]
        jmp ac97snd_LBB12_98
ac97snd_LBB12_96:
        xor edx, edx
ac97snd_LBB12_98:
        mov byte[r9 + 2], dl
        lea edx, [rdi + 3]
        cmp edx, r15d
        jae ac97snd_LBB12_99
        mov edx, edx
        mov dl, byte[r11 + rdx]
        jmp ac97snd_LBB12_101
ac97snd_LBB12_99:
        xor edx, edx
ac97snd_LBB12_101:
        mov byte[r9 + 3], dl
        lea edx, [rdi + 4]
        cmp edx, r15d
        jae ac97snd_LBB12_102
        mov edx, edx
        mov dl, byte[r11 + rdx]
        jmp ac97snd_LBB12_104
ac97snd_LBB12_102:
        xor edx, edx
ac97snd_LBB12_104:
        mov byte[r9 + 4], dl
        add r9, 5
        add edi, r10d
        jmp ac97snd_LBB12_70
ac97snd_LBB12_71:
        inc eax
        jmp ac97snd_LBB12_68
ac97snd_LBB12_105:
        xor r9d, r9d
        mov eax, 0
        cmp r15d, 24
        jbe ac97snd_LBB12_107
        mov al, byte[r11 + 24]
ac97snd_LBB12_107:
        mov byte[r12 + 71], al
        movzx eax, al
        mov qword[rbp - 112], rax
        lea eax, [rdi + 112]
        mov dword[rbp - 80], eax
        xor ecx, ecx
        mov ebx, edi
        mov r13, qword[rbp - 48]
ac97snd_LBB12_108:
        cmp rcx, qword[rbp - 112]
        je ac97snd_LBB12_109
        mov r14, qword[r12 + 16]
        mov qword[rbp - 104], rcx
        imul rcx, rcx, 304
        lea rax, [r14 + rcx]
        mov qword[rbp - 2912], rax
        mov qword[rbp - 96], rcx
        lea rax, [r14 + rcx]
        add rax, 52
        mov qword[rbp - 2904], rax
        mov edx, ebx
        xor ecx, ecx
ac97snd_LBB12_118:
        cmp rcx, 2
        je ac97snd_LBB12_119
        mov rax, qword[rbp + 8*rcx - 2912]
        test rax, rax
        je ac97snd_LBB12_147
        imul esi, ecx, 52
        add esi, ebx
        mov r11d, edx
        xor r8d, r8d
ac97snd_LBB12_123:
        cmp r8, 12
        je ac97snd_LBB12_124
        cmp r11d, r15d
        jae ac97snd_LBB12_127
        mov r10d, r11d
        mov r12, qword[rbp - 48]
        movzx r12d, byte[r12 + r10]
        jmp ac97snd_LBB12_129
ac97snd_LBB12_127:
        xor r12d, r12d
ac97snd_LBB12_129:
        lea r10d, [r11 + 1]
        cmp r10d, r15d
        jae ac97snd_LBB12_130
        mov r10d, r10d
        movzx r10d, byte[r13 + r10]
        shl r10d, 8
        jmp ac97snd_LBB12_132
ac97snd_LBB12_130:
        xor r10d, r10d
ac97snd_LBB12_132:
        movzx r12d, r12w
        or r12d, r10d
        mov word[rax + 4*r8], r12w
        lea r10d, [r11 + 2]
        cmp r10d, r15d
        jae ac97snd_LBB12_133
        mov r10d, r10d
        mov r12, qword[rbp - 48]
        mov r10b, byte[r12 + r10]
        jmp ac97snd_LBB12_135
ac97snd_LBB12_133:
        xor r10d, r10d
ac97snd_LBB12_135:
        mov byte[rax + 4*r8 + 2], r10b
        inc r8
        add r11d, 4
        jmp ac97snd_LBB12_123
ac97snd_LBB12_124:
        lea r8d, [rsi + 48]
        cmp r8d, r15d
        jae ac97snd_LBB12_125
        mov r8d, r8d
        mov r11, qword[rbp - 48]
        mov r8b, byte[r11 + r8]
        jmp ac97snd_LBB12_137
ac97snd_LBB12_125:
        xor r8d, r8d
        mov r11, qword[rbp - 48]
ac97snd_LBB12_137:
        mov byte[rax + 48], r8b
        lea r8d, [rsi + 49]
        cmp r8d, r15d
        jae ac97snd_LBB12_138
        mov r8d, r8d
        mov r8b, byte[r11 + r8]
        jmp ac97snd_LBB12_140
ac97snd_LBB12_138:
        xor r8d, r8d
ac97snd_LBB12_140:
        mov byte[rax + 49], r8b
        lea r8d, [rsi + 50]
        cmp r8d, r15d
        jae ac97snd_LBB12_141
        mov r8d, r8d
        mov r8b, byte[r11 + r8]
        jmp ac97snd_LBB12_143
ac97snd_LBB12_141:
        xor r8d, r8d
ac97snd_LBB12_143:
        mov byte[rax + 50], r8b
        add esi, 51
        cmp esi, r15d
        jae ac97snd_LBB12_144
        mov esi, esi
        mov sil, byte[r11 + rsi]
        jmp ac97snd_LBB12_146
ac97snd_LBB12_144:
        xor esi, esi
ac97snd_LBB12_146:
        mov byte[rax + 51], sil
ac97snd_LBB12_147:
        inc rcx
        add edx, 52
        jmp ac97snd_LBB12_118
ac97snd_LBB12_119:
        lea eax, [rbx + 104]
        cmp eax, r15d
        jae ac97snd_LBB12_120
        mov eax, eax
        movzx eax, byte[r11 + rax]
        jmp ac97snd_LBB12_149
ac97snd_LBB12_120:
        xor eax, eax
ac97snd_LBB12_149:
        mov rdx, qword[rbp - 96]
        lea ecx, [rbx + 105]
        cmp ecx, r15d
        jae ac97snd_LBB12_150
        mov ecx, ecx
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
        jmp ac97snd_LBB12_152
ac97snd_LBB12_150:
        xor ecx, ecx
ac97snd_LBB12_152:
        movzx eax, ax
        or eax, ecx
        mov word[r14 + rdx + 296], ax
        lea eax, [rbx + 106]
        cmp eax, r15d
        jae ac97snd_LBB12_153
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_155
ac97snd_LBB12_153:
        xor eax, eax
ac97snd_LBB12_155:
        mov byte[r14 + rdx + 298], al
        lea eax, [rbx + 107]
        cmp eax, r15d
        jae ac97snd_LBB12_156
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_158
ac97snd_LBB12_156:
        xor eax, eax
ac97snd_LBB12_158:
        mov byte[r14 + rdx + 299], al
        lea eax, [rbx + 108]
        cmp eax, r15d
        jae ac97snd_LBB12_159
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_161
ac97snd_LBB12_159:
        xor eax, eax
ac97snd_LBB12_161:
        mov byte[r14 + rdx + 300], al
        lea eax, [rbx + 109]
        cmp eax, r15d
        jae ac97snd_LBB12_162
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ac97snd_LBB12_164
ac97snd_LBB12_162:
        xor eax, eax
ac97snd_LBB12_164:
        mov byte[r14 + rdx + 301], al
        add r14, qword[rbp - 64]
        mov eax, dword[rbp - 80]
        xor ecx, ecx
        mov r12, qword[rbp - 56]
ac97snd_LBB12_165:
        cmp rcx, 96
        je ac97snd_LBB12_166
        cmp eax, r15d
        jae ac97snd_LBB12_168
        mov edx, eax
        movzx edx, byte[r11 + rdx]
        jmp ac97snd_LBB12_170
ac97snd_LBB12_168:
        xor edx, edx
ac97snd_LBB12_170:
        lea esi, [rax + 1]
        cmp esi, r15d
        jae ac97snd_LBB12_171
        mov esi, esi
        movzx esi, byte[r11 + rsi]
        shl esi, 8
        jmp ac97snd_LBB12_173
ac97snd_LBB12_171:
        xor esi, esi
ac97snd_LBB12_173:
        movzx edx, dx
        or edx, esi
        mov word[r14 + 2*rcx], dx
        inc rcx
        add eax, 2
        jmp ac97snd_LBB12_165
ac97snd_LBB12_166:
        mov eax, dword[rbp - 68]
        add ebx, eax
        mov rcx, qword[rbp - 104]
        inc rcx
        add r9d, eax
        add qword[rbp - 64], 304
        add dword[rbp - 80], eax
        jmp ac97snd_LBB12_108
ac97snd_LBB12_109:
        movzx eax, word[rbp - 144]
        shl eax, 4
        xor esi, esi
ac97snd_LBB12_110:
        lea edx, [rdi + r9]
        cmp rax, rsi
        je ac97snd_LBB12_111
        xor ecx, ecx
        mov r8d, 0
        cmp edx, r15d
        jae ac97snd_LBB12_176
        mov edx, edx
        movzx r8d, byte[r11 + rdx]
ac97snd_LBB12_176:
        lea edx, [rdi + r9]
        inc edx
        cmp edx, r15d
        jae ac97snd_LBB12_178
        mov ecx, edx
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
ac97snd_LBB12_178:
        lea r11d, [rdi + r9]
        add r11d, 2
        xor edx, edx
        mov r10d, 0
        cmp r11d, r15d
        jae ac97snd_LBB12_180
        mov r10d, r11d
        mov r11, qword[rbp - 48]
        movzx r10d, byte[r11 + r10]
ac97snd_LBB12_180:
        lea r11d, [rdi + r9]
        add r11d, 3
        cmp r11d, r15d
        jae ac97snd_LBB12_182
        mov edx, r11d
        mov r11, qword[rbp - 48]
        movzx edx, byte[r11 + rdx]
        shl edx, 8
ac97snd_LBB12_182:
        or edx, r10d
        or ecx, r8d
        shl edx, 16
        or edx, ecx
        mov r8, qword[r12 + 24]
        mov dword[r8 + rsi], edx
        lea r10d, [rdi + r9]
        add r10d, 4
        xor ecx, ecx
        mov edx, 0
        cmp r10d, r15d
        mov r11, qword[rbp - 48]
        jae ac97snd_LBB12_184
        mov edx, r10d
        movzx edx, byte[r11 + rdx]
ac97snd_LBB12_184:
        lea r10d, [rdi + r9]
        add r10d, 5
        cmp r10d, r15d
        jae ac97snd_LBB12_186
        mov ecx, r10d
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
ac97snd_LBB12_186:
        lea ebx, [rdi + r9]
        add ebx, 6
        xor r10d, r10d
        mov r11d, 0
        cmp ebx, r15d
        jae ac97snd_LBB12_188
        mov r11d, ebx
        mov rbx, qword[rbp - 48]
        movzx r11d, byte[rbx + r11]
ac97snd_LBB12_188:
        lea ebx, [rdi + r9]
        add ebx, 7
        cmp ebx, r15d
        jae ac97snd_LBB12_190
        mov r10d, ebx
        mov rbx, qword[rbp - 48]
        movzx r10d, byte[rbx + r10]
        shl r10d, 8
ac97snd_LBB12_190:
        or r10d, r11d
        or ecx, edx
        shl r10d, 16
        or r10d, ecx
        mov dword[r8 + rsi + 4], r10d
        lea r10d, [rdi + r9]
        add r10d, 8
        xor ecx, ecx
        mov edx, 0
        cmp r10d, r15d
        mov r11, qword[rbp - 48]
        jae ac97snd_LBB12_192
        mov edx, r10d
        movzx edx, byte[r11 + rdx]
ac97snd_LBB12_192:
        lea r10d, [rdi + r9]
        add r10d, 9
        cmp r10d, r15d
        jae ac97snd_LBB12_194
        mov ecx, r10d
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
ac97snd_LBB12_194:
        lea ebx, [rdi + r9]
        add ebx, 10
        xor r10d, r10d
        mov r11d, 0
        cmp ebx, r15d
        jae ac97snd_LBB12_196
        mov r11d, ebx
        mov rbx, qword[rbp - 48]
        movzx r11d, byte[rbx + r11]
ac97snd_LBB12_196:
        lea ebx, [rdi + r9]
        add ebx, 11
        cmp ebx, r15d
        jae ac97snd_LBB12_198
        mov r10d, ebx
        mov rbx, qword[rbp - 48]
        movzx r10d, byte[rbx + r10]
        shl r10d, 8
ac97snd_LBB12_198:
        or r10d, r11d
        or ecx, edx
        shl r10d, 16
        or r10d, ecx
        mov dword[r8 + rsi + 8], r10d
        lea ecx, [rdi + r9]
        add ecx, 12
        cmp ecx, r15d
        jae ac97snd_LBB12_199
        mov ecx, ecx
        mov r11, qword[rbp - 48]
        mov cl, byte[r11 + rcx]
        and cl, 1
        jmp ac97snd_LBB12_201
ac97snd_LBB12_199:
        xor ecx, ecx
        mov r11, qword[rbp - 48]
ac97snd_LBB12_201:
        lea edx, [rdi + r9]
        add edx, 13
        cmp edx, r15d
        jae ac97snd_LBB12_202
        mov edx, edx
        mov dl, byte[r11 + rdx]
        add dl, dl
        jmp ac97snd_LBB12_204
ac97snd_LBB12_202:
        xor edx, edx
ac97snd_LBB12_204:
        or dl, cl
        mov byte[r8 + rsi + 12], dl
        lea ecx, [rdi + r9]
        add ecx, 14
        cmp ecx, r15d
        jae ac97snd_LBB12_205
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ac97snd_LBB12_207
ac97snd_LBB12_205:
        xor ecx, ecx
ac97snd_LBB12_207:
        mov byte[r8 + rsi + 13], cl
        lea ecx, [rdi + r9]
        add ecx, 15
        cmp ecx, r15d
        jae ac97snd_LBB12_208
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ac97snd_LBB12_210
ac97snd_LBB12_208:
        xor ecx, ecx
ac97snd_LBB12_210:
        mov byte[r8 + rsi + 14], cl
        lea ecx, [rdi + r9]
        add ecx, 16
        cmp ecx, r15d
        jae ac97snd_LBB12_211
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ac97snd_LBB12_213
ac97snd_LBB12_211:
        xor ecx, ecx
ac97snd_LBB12_213:
        mov byte[r8 + rsi + 15], cl
        add r9d, dword[rbp - 120]
        add rsi, 16
        jmp ac97snd_LBB12_110
ac97snd_LBB12_111:
        mov ecx, dword[rbp - 152]
        shl rcx, 2
        mov eax, edi
        mov esi, r9d
        add rsi, rax
        xor eax, eax
        movss xmm0, dword[ac97snd_LCPI12_3]
        xor edi, edi
ac97snd_LBB12_112:
        cmp rcx, rax
        je ac97snd_LBB12_113
        lea r10, [rsi + rax]
        xor r8d, r8d
        mov r9d, 0
        cmp r10d, r15d
        jae ac97snd_LBB12_216
        mov r9d, r10d
        movzx r9d, byte[r11 + r9]
ac97snd_LBB12_216:
        lea r10, [rsi + rax]
        inc r10
        cmp r10d, r15d
        jae ac97snd_LBB12_218
        mov r8d, r10d
        movzx r8d, byte[r11 + r8]
        shl r8d, 8
ac97snd_LBB12_218:
        lea rbx, [rsi + rax]
        add rbx, 2
        xor r10d, r10d
        mov r11d, 0
        cmp ebx, r15d
        jae ac97snd_LBB12_220
        mov r11d, ebx
        mov rbx, qword[rbp - 48]
        movzx r11d, byte[rbx + r11]
ac97snd_LBB12_220:
        lea rbx, [rsi + rax]
        add rbx, 3
        cmp ebx, r15d
        jae ac97snd_LBB12_222
        mov r10d, ebx
        mov rbx, qword[rbp - 48]
        movzx r10d, byte[rbx + r10]
        shl r10d, 8
ac97snd_LBB12_222:
        or r10d, r11d
        or r8d, r9d
        shl r10d, 16
        or r10d, r8d
        movd xmm1, r10d
        mulss xmm1, xmm0
        cvttss2si r8d, xmm1
        mov r9, qword[r12 + 32]
        mov word[r9 + rdi], r8w
        add rdi, 2
        add rax, 4
        mov r11, qword[rbp - 48]
        jmp ac97snd_LBB12_112
ac97snd_LBB12_113:
        mov esi, dword[rbp - 136]
        cmp si, 256
        mov ecx, 256
        cmovb ecx, esi
        movzx ecx, cx
        add edx, eax
        xor eax, eax
ac97snd_LBB12_114:
        cmp rcx, rax
        je ac97snd_LBB12_851
        cmp edx, r15d
        jae ac97snd_LBB12_116
        mov esi, edx
        mov sil, byte[r11 + rsi]
        jmp ac97snd_LBB12_224
ac97snd_LBB12_116:
        xor esi, esi
ac97snd_LBB12_224:
        mov byte[r12 + rax + 72], sil
        add edx, 2
        inc rax
        jmp ac97snd_LBB12_114
ac97snd_LBB12_45:
        xor ecx, ecx
ac97snd_LBB12_48:
        mov r11, qword[rbp - 56]
        jmp ac97snd_LBB12_49
ac97snd_LBB12_28:
        movzx edx, byte[r8 + 13]
        shl edx, 8
        or edx, esi
        xor esi, esi
        cmp r15d, 15
        jb ac97snd_LBB12_29
        mov cl, byte[r8 + 14]
        je ac97snd_LBB12_32
        movzx esi, byte[r8 + 15]
        shl esi, 8
        jmp ac97snd_LBB12_32
ac97snd_LBB12_23:
        mov dword[rbp - 68], 0
        xor r10d, r10d
        mov dword[rbp - 120], 0
        mov r8, qword[rbp - 48]
        jmp ac97snd_LBB12_18
ac97snd_LBB12_235:
        xor edx, edx
        jmp ac97snd_LBB12_237
ac97snd_LBB12_50:
        movzx ecx, byte[rsi + 23]
        shl ecx, 8
        movzx r8d, r8w
        or r8d, ecx
        mov r11, qword[rbp - 56]
        mov dword[rbp - 144], r8d
        mov word[r11 + 68], r8w
        cmp r15d, 25
        jbe ac97snd_LBB12_51
        mov r8b, byte[rsi + 25]
        mov byte[r11 + 70], r8b
        cmp r15d, 26
        je ac97snd_LBB12_53
        mov cl, byte[rsi + 26]
        mov byte[r11 + 328], cl
        cmp r15d, 27
        jbe ac97snd_LBB12_55
        mov cl, byte[rsi + 27]
        mov byte[r11 + 330], cl
        cmp r15d, 28
        je ac97snd_LBB12_57
        mov cl, byte[rsi + 28]
        mov byte[r11 + 331], cl
        cmp r15d, 29
        jbe ac97snd_LBB12_59
        mov cl, byte[rsi + 29]
        mov byte[r11 + 332], cl
        cmp r15d, 30
        je ac97snd_LBB12_60
        mov cl, byte[rsi + 30]
        mov esi, ecx
        and sil, 1
        mov byte[r11 + 589], sil
        shr cl, 1
        and cl, 1
        jmp ac97snd_LBB12_63
ac97snd_LBB12_29:
        xor ecx, ecx
        jmp ac97snd_LBB12_32
ac97snd_LBB12_599:
        xor eax, eax
        mov rsi, qword[rbp - 56]
ac97snd_LBB12_600:
        cmp rax, 32
        je ac97snd_LBB12_601
        movzx ecx, byte[rbp + rax - 320]
        cmp rcx, 8
        mov edx, 204
        cmovb edx, r13d
        movzx ecx, byte[rbp + rcx - 208]
        mov byte[rsi + rcx + 333], dl
        inc rax
        jmp ac97snd_LBB12_600
ac97snd_LBB12_601:
        mov r12, qword[rbp - 56]
        jmp ac97snd_LBB12_591
ac97snd_LBB12_898:
        ud2
ac97snd_LBB12_604:
        push 32
        pop rdx
ac97snd_LBB12_607:
        mov rdi, rbx
        call memcpy
        xor eax, eax
ac97snd_LBB12_608:
        cmp rax, 32
        je ac97snd_LBB12_609
        movzx edx, byte[rbp + rax - 320]
        mov ecx, r13d
        cmp rdx, 8
        jb ac97snd_LBB12_612
        mov ecx, 204
ac97snd_LBB12_612:
        movzx edx, byte[rbp + rdx - 208]
        mov sil, byte[rbx + rdx]
        mov edi, esi
        and dil, 15
        movzx edi, dil
        imul edi, edi, 17
        test sil, 32
        cmove edi, ecx
        mov byte[rbx + rdx], dil
        inc rax
        jmp ac97snd_LBB12_608
ac97snd_LBB12_609:
        mov r12, qword[rbp - 56]
        mov ebx, dword[rbp - 124]
        jmp ac97snd_LBB12_590
xm_size_for_context:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        pop rbp
        ret
xm_load_mod:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r12d, edx
        mov byte[rdi + 589], 1
        mov word[rdi + 330], 32006
        mov byte[rdi + 332], 64
        movzx r9d, byte[rcx + 18]
        mov byte[rdi + 70], r9b
        movzx eax, word[rcx + 12]
        mov qword[rbp - 96], rax
        mov word[rdi + 66], ax
        movzx eax, word[rcx + 5]
        movzx edx, byte[rcx + 7]
        shl edx, 16
        or edx, eax
        mov dword[rdi + 60], edx
        movzx r8d, word[rcx + 14]
        mov word[rdi + 68], r8w
        movzx eax, byte[rcx + 19]
        cmp r8w, ax
        jne ac97snd_LBB14_89
        mov rbx, rdi
        mov byte[rdi + 71], al
        mov eax, r12d
        push 20
        pop r15
        push 104
        pop rcx
        xor edx, edx
        push 64
        pop r13
        xor edi, edi
        mov dword[rbp - 52], r12d
        mov qword[rbp - 48], rsi
        mov qword[rbp - 64], rbx
        mov qword[rbp - 80], r8
        mov qword[rbp - 88], r9
ac97snd_LBB14_2:
        cmp rdi, r8
        je ac97snd_LBB14_3
        mov r8, qword[rbx + 16]
        add r8, rcx
        xor r9d, r9d
ac97snd_LBB14_6:
        cmp r9, 96
        je ac97snd_LBB14_7
        mov word[r8 + 2*r9], di
        inc r9
        jmp ac97snd_LBB14_6
ac97snd_LBB14_7:
        lea r8, [r15 + 24]
        cmp r8, rax
        jae ac97snd_LBB14_8
        mov r8b, byte[rsi + r8]
        mov r9b, -16
        cmp r8b, 15
        ja ac97snd_LBB14_13
        lea r9d, [r8 + r8]
        cmp r8b, 7
        jbe ac97snd_LBB14_13
        or r9b, -32
        jmp ac97snd_LBB14_13
ac97snd_LBB14_8:
        xor r9d, r9d
ac97snd_LBB14_13:
        mov r8, rdi
        shl r8, 4
        add r8, qword[rbx + 24]
        mov byte[r8 + 14], r9b
        lea r9, [r15 + 25]
        xor r11d, r11d
        mov r10d, 0
        cmp r9, rax
        jae ac97snd_LBB14_15
        mov rsi, qword[rbp - 48]
        mov r10b, byte[rsi + r9]
ac97snd_LBB14_15:
        movzx r9d, r10b
        cmp r9b, 64
        cmovae r9d, r13d
        mov r10b, byte[r8 + 12]
        add r9b, r9b
        and r10b, 1
        or r10b, r9b
        mov byte[r8 + 12], r10b
        mov byte[r8 + 13], -128
        lea r9, [r15 + 22]
        cmp r9, rax
        jae ac97snd_LBB14_17
        mov rsi, qword[rbp - 48]
        movzx r11d, byte[rsi + r9]
        shl r11d, 8
ac97snd_LBB14_17:
        lea rbx, [r15 + 23]
        xor r10d, r10d
        mov r9d, 0
        cmp rbx, rax
        jae ac97snd_LBB14_19
        mov rsi, qword[rbp - 48]
        movzx r9d, byte[rsi + rbx]
ac97snd_LBB14_19:
        or r9d, r11d
        add r9d, r9d
        mov dword[r8 + 4], r9d
        mov dword[r8], r9d
        lea r11, [r15 + 26]
        cmp r11, rax
        jae ac97snd_LBB14_21
        mov rsi, qword[rbp - 48]
        movzx r10d, byte[rsi + r11]
        shl r10d, 8
ac97snd_LBB14_21:
        lea r14, [r15 + 27]
        xor ebx, ebx
        mov r11d, 0
        cmp r14, rax
        jae ac97snd_LBB14_23
        mov rsi, qword[rbp - 48]
        movzx r11d, byte[rsi + r14]
ac97snd_LBB14_23:
        lea r14, [r15 + 28]
        cmp r14, rax
        jae ac97snd_LBB14_25
        mov rsi, qword[rbp - 48]
        movzx ebx, byte[rsi + r14]
        shl ebx, 8
ac97snd_LBB14_25:
        lea r12, [r15 + 29]
        xor r14d, r14d
        cmp r12, rax
        jae ac97snd_LBB14_27
        mov rsi, qword[rbp - 48]
        movzx r14d, byte[rsi + r12]
ac97snd_LBB14_27:
        or r14d, ebx
        cmp r14d, 2
        jb ac97snd_LBB14_29
        or r11d, r10d
        add r11d, r11d
        add r14d, r14d
        mov r10d, r9d
        sub r10d, r11d
        cmp r14d, r10d
        mov r10d, r14d
        cmova r10d, edx
        add r10d, r11d
        cmp r9d, r11d
        cmovb r10d, r9d
        mov dword[r8 + 4], r10d
        cmp r14d, r10d
        cmovb r10d, r14d
        mov dword[r8 + 8], r10d
ac97snd_LBB14_29:
        add r15, 30
        inc rdi
        add rcx, 304
        mov r12d, dword[rbp - 52]
        mov rsi, qword[rbp - 48]
        mov rbx, qword[rbp - 64]
        mov r8, qword[rbp - 80]
        jmp ac97snd_LBB14_2
ac97snd_LBB14_3:
        cmp r12d, r15d
        jbe ac97snd_LBB14_4
        mov eax, r15d
        and eax, -2
        mov al, byte[rsi + rax]
        movzx eax, al
        cmp al, -128
        mov ecx, 128
        cmovb ecx, eax
        movzx eax, cl
        jmp ac97snd_LBB14_31
ac97snd_LBB14_4:
        xor eax, eax
ac97snd_LBB14_31:
        mov word[rbx + 64], ax
        mov edx, r15d
        or rdx, 1
        xor ecx, ecx
        mov edi, 0
        cmp edx, r12d
        jae ac97snd_LBB14_33
        mov dil, byte[rsi + rdx]
ac97snd_LBB14_33:
        movzx edx, dil
        cmp ax, dx
        cmova ecx, edx
        mov byte[rbx + 328], cl
        lea rdi, [rbx + 72]
        lea eax, [r15 + 2]
        add rsi, rax
        lea ecx, [r15 + 130]
        mov edx, 128
        cmp ecx, r12d
        jbe ac97snd_LBB14_35
        xor ecx, ecx
        mov edx, r12d
        sub edx, eax
        cmovb edx, ecx
ac97snd_LBB14_35:
        call memcpy
        xor eax, eax
        mov r9, qword[rbp - 88]
ac97snd_LBB14_36:
        cmp r9, rax
        je ac97snd_LBB14_37
        mov ecx, eax
        shr ecx, 1
        xor ecx, eax
        and cl, 1
        neg cl
        or cl, 1
        mov byte[rbx + rax + 333], cl
        inc rax
        jmp ac97snd_LBB14_36
ac97snd_LBB14_37:
        add r15d, 134
        xor r10d, r10d
        lea r14, [xm_load_mod.x]
        mov r11, qword[rbp - 48]
ac97snd_LBB14_38:
        cmp r10, qword[rbp - 96]
        je ac97snd_LBB14_39
        mov r13, qword[rbx]
        mov word[r13 + 4*r10 + 2], 64
        mov eax, r10d
        shl eax, 6
        mov word[r13 + 4*r10], ax
        mov ax, 64
        xor esi, esi
ac97snd_LBB14_43:
        movzx ecx, si
        movzx eax, ax
        imul eax, r9d
        cmp eax, ecx
        jbe ac97snd_LBB14_44
        mov dword[rbp - 68], esi
        xor eax, eax
        mov edx, 0
        cmp r15d, r12d
        jae ac97snd_LBB14_47
        mov edx, r15d
        movzx edx, byte[r11 + rdx]
        shl edx, 8
ac97snd_LBB14_47:
        lea esi, [r15 + 1]
        cmp esi, r12d
        jae ac97snd_LBB14_49
        mov eax, esi
        movzx eax, byte[r11 + rax]
ac97snd_LBB14_49:
        lea r8d, [r15 + 2]
        xor esi, esi
        mov edi, 0
        cmp r8d, r12d
        jae ac97snd_LBB14_51
        mov edi, r8d
        movzx edi, byte[r11 + rdi]
        shl edi, 8
ac97snd_LBB14_51:
        lea r8d, [r15 + 3]
        cmp r8d, r12d
        jae ac97snd_LBB14_53
        mov esi, r8d
        movzx esi, byte[r11 + rsi]
ac97snd_LBB14_53:
        movzx r8d, word[r13 + 4*r10]
        imul r8d, r9d
        lea r8, [r8 + 4*r8]
        mov r9, qword[rbp - 64]
        add r8, qword[r9 + 8]
        lea r12, [rcx + 4*rcx]
        add r12, r8
        or eax, edx
        shl eax, 16
        mov ecx, esi
        or ecx, edi
        or ecx, eax
        shr eax, 24
        and eax, -16
        mov edx, edi
        shr edx, 12
        or edx, eax
        mov byte[r12 + 1], dl
        shr edi, 8
        and dil, 15
        mov byte[r12 + 3], dil
        mov byte[r12 + 4], sil
        test ecx, 268369920
        je ac97snd_LBB14_61
        shr ecx, 16
        and ecx, 4095
        mov al, -76
ac97snd_LBB14_55:
        cmp ecx, 111
        jbe ac97snd_LBB14_56
        inc ecx
        shr ecx, 1
        add al, 12
        jmp ac97snd_LBB14_55
ac97snd_LBB14_56:
        xor edx, edx
ac97snd_LBB14_57:
        cmp rdx, 11
        je ac97snd_LBB14_60
        cmp byte[rdx + r14], cl
        jbe ac97snd_LBB14_60
        inc rdx
        jmp ac97snd_LBB14_57
ac97snd_LBB14_60:
        movzx eax, al
        sub edx, eax
        add dl, -3
        mov byte[r12], dl
ac97snd_LBB14_61:
        mov rbx, r10
        mov rdi, r12
        call xm_load_mod_effect
        mov dl, byte[r12 + 3]
        cmp dl, 9
        jne ac97snd_LBB14_63
        mov byte[r12 + 3], 51
        mov dl, 51
ac97snd_LBB14_63:
        cmp byte[r12 + 1], 0
        mov r9, qword[rbp - 88]
        mov esi, dword[rbp - 68]
        je ac97snd_LBB14_66
        cmp byte[r12], 0
        jne ac97snd_LBB14_66
        mov byte[r12], 98
ac97snd_LBB14_66:
        mov cl, byte[r12 + 4]
        movzx eax, dl
        test cl, cl
        mov r11, qword[rbp - 48]
        mov r10, rbx
        je ac97snd_LBB14_67
        cmp dl, 8
        je ac97snd_LBB14_80
        cmp eax, 37
        jne ac97snd_LBB14_81
ac97snd_LBB14_79:
        xor cl, 8
        mov byte[r12 + 4], cl
        jmp ac97snd_LBB14_81
ac97snd_LBB14_67:
        cmp dl, 43
        ja ac97snd_LBB14_68
        mov rdx, 13219909338112
        bt rdx, rax
        jb ac97snd_LBB14_75
        cmp rax, 8
        je ac97snd_LBB14_80
        cmp rax, 37
        je ac97snd_LBB14_79
ac97snd_LBB14_68:
        lea ecx, [rax - 1]
        cmp ecx, 2
        jb ac97snd_LBB14_75
        cmp eax, 5
        je ac97snd_LBB14_76
        cmp eax, 6
        jne ac97snd_LBB14_81
        mov byte[r12 + 3], 4
        jmp ac97snd_LBB14_81
ac97snd_LBB14_80:
        mov byte[r12 + 3], 40
        jmp ac97snd_LBB14_81
ac97snd_LBB14_75:
        mov byte[r12 + 3], 0
ac97snd_LBB14_81:
        add r15d, 4
        inc esi
        movzx eax, word[r13 + 4*r10 + 2]
        mov r12d, dword[rbp - 52]
        jmp ac97snd_LBB14_43
ac97snd_LBB14_76:
        mov byte[r12 + 3], 3
        jmp ac97snd_LBB14_81
ac97snd_LBB14_44:
        inc r10
        mov rbx, qword[rbp - 64]
        jmp ac97snd_LBB14_38
ac97snd_LBB14_39:
        xor eax, eax
        mov r14, qword[rbp - 80]
ac97snd_LBB14_40:
        cmp rax, r14
        je ac97snd_LBB14_41
        mov ecx, dword[rbx + 56]
        mov rdx, rcx
        add rdx, rcx
        add rdx, qword[rbx + 32]
        mov rsi, qword[rbx + 24]
        mov r8, rax
        shl r8, 4
        lea rdi, [rsi + r8]
        mov esi, dword[rsi + r8 + 4]
        mov r8d, r15d
        xor r9d, r9d
ac97snd_LBB14_83:
        cmp rsi, r9
        je ac97snd_LBB14_84
        lea r10, [r8 + r9]
        cmp r10d, r12d
        jae ac97snd_LBB14_86
        mov r10d, r10d
        movzx r10d, byte[r11 + r10]
        shl r10d, 8
        jmp ac97snd_LBB14_88
ac97snd_LBB14_86:
        xor r10d, r10d
ac97snd_LBB14_88:
        mov word[rdx + 2*r9], r10w
        inc r9
        jmp ac97snd_LBB14_83
ac97snd_LBB14_84:
        add r15d, dword[rdi]
        mov dword[rdi], ecx
        add esi, ecx
        mov dword[rbx + 56], esi
        inc rax
        jmp ac97snd_LBB14_40
ac97snd_LBB14_41:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB14_89:
        ud2
xm_dump_size:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 70]
        movzx ecx, byte[rdi + 71]
        imul ecx, ecx, 304
        movzx edx, word[rdi + 68]
        shl edx, 4
        add edx, ecx
        movzx ecx, word[rdi + 66]
        mov esi, dword[rdi + 56]
        mov r8d, dword[rdi + 60]
        movzx edi, word[rdi + 64]
        shl edi, 8
        lea r8d, [r8 + 4*r8]
        add r8d, 1136
        imul r8d, eax
        lea eax, [rdx + 4*rcx]
        lea eax, [rax + 2*rsi]
        add eax, edi
        add eax, r8d
        add eax, 616
        pop rbp
        ret
xm_reset_context:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov rdi, qword[rdi + 40]
        movzx eax, byte[rbx + 70]
        imul rdx, rax, 1136
        xor r14d, r14d
        xor esi, esi
        call memset
        movzx eax, byte[rbx + 70]
        mov ecx, 1089
ac97snd_LBB16_1:
        cmp r14, rax
        jae ac97snd_LBB16_2
        mov dl, byte[rbx + r14 + 333]
        mov rsi, qword[rbx + 40]
        mov byte[rsi + rcx], dl
        inc r14
        add rcx, 1136
        jmp ac97snd_LBB16_1
ac97snd_LBB16_2:
        mov rdi, qword[rbx + 48]
        movzx edx, word[rbx + 64]
        shl edx, 8
        xor esi, esi
        call memset
        xorps xmm0, xmm0
        movups dqword[rbx + 592], xmm0
        and qword[rbx + 608], 0
        mov al, byte[rbx + 332]
        mov byte[rbx + 602], al
        movzx eax, word[rbx + 330]
        mov word[rbx + 603], ax
        pop rbx
        pop r14
        pop rbp
        ret
xm_dump_context:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        movzx eax, byte[rdi + 70]
        xor ecx, ecx
        xorps xmm0, xmm0
        xor edx, edx
ac97snd_LBB17_1:
        cmp rdx, rax
        jae ac97snd_LBB17_2
        mov rsi, qword[rbx + 40]
        movups dqword[rsi + rcx], xmm0
        mov byte[rsi + rcx + 1092], 0
        and qword[rsi + rcx + 16], 0
        inc rdx
        add rcx, 1136
        jmp ac97snd_LBB17_1
ac97snd_LBB17_2:
        mov byte[rbx + 598], 0
        and dword[rbx + 592], 0
        mov rdi, rbx
        call xm_dump_size
        mov ecx, dword[rbx + 56]
        lea edx, [rcx - 2]
        dec ecx
ac97snd_LBB17_3:
        cmp edx, -1
        je ac97snd_LBB17_5
        mov rsi, qword[rbx + 32]
        mov edi, edx
        movzx edi, word[rsi + 2*rdi]
        sub word[rsi + 2*rcx], di
        dec edx
        dec rcx
        jmp ac97snd_LBB17_3
ac97snd_LBB17_5:
        movq xmm0, rbx
        pshufd xmm0, xmm0, 68
        movdqu xmm1, dqword[rbx]
        movdqu xmm2, dqword[rbx + 16]
        movdqu xmm3, dqword[rbx + 32]
        psubq xmm1, xmm0
        movdqu dqword[rbx], xmm1
        psubq xmm2, xmm0
        movdqu dqword[rbx + 16], xmm2
        psubq xmm3, xmm0
        movdqu dqword[rbx + 32], xmm3
        sub qword[rbx + 48], rbx
        mov edx, eax
        mov rdi, r14
        mov rsi, rbx
        call memcpy
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp xm_restore_context
xm_restore_context:
        test dil, 7
        jne ac97snd_LBB18_4
        push rbp
        mov rbp, rsp
        movq xmm0, rdi
        pshufd xmm0, xmm0, 68
        movdqu xmm1, dqword[rdi]
        movdqu xmm2, dqword[rdi + 16]
        movdqu xmm3, dqword[rdi + 40]
        paddq xmm1, xmm0
        movdqu dqword[rdi], xmm1
        paddq xmm2, xmm0
        movdqu dqword[rdi + 16], xmm2
        mov rax, qword[rdi + 32]
        add rax, rdi
        mov qword[rdi + 32], rax
        paddq xmm3, xmm0
        movdqu dqword[rdi + 40], xmm3
        mov ecx, dword[rdi + 56]
        push 1
        pop rdx
ac97snd_LBB18_2:
        cmp rdx, rcx
        jae ac97snd_LBB18_5
        movzx esi, word[rax + 2*rdx - 2]
        add word[rax + 2*rdx], si
        inc rdx
        jmp ac97snd_LBB18_2
ac97snd_LBB18_5:
        mov rax, rdi
        pop rbp
        ret
ac97snd_LBB18_4:
        ud2
xm_save_size:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 70]
        shl eax, 3
        mul dword[rdi + 60]
        jo ac97snd_LBB19_11
        movzx ecx, word[rdi + 66]
        lea ecx, [8*rcx + 320]
        add ecx, eax
        jb ac97snd_LBB19_11
        movzx eax, byte[rdi + 71]
        imul edx, eax, 304
        mov eax, ecx
        add rdx, rax
        mov rax, rdx
        shl rax, 31
        sar rax, 31
        cmp rax, rdx
        jne ac97snd_LBB19_11
        test rax, rax
        js ac97snd_LBB19_11
        movzx ecx, word[rdi + 68]
        imul ecx, ecx, 24
        add rax, rcx
        mov rcx, rax
        shl rcx, 31
        sar rcx, 31
        cmp rcx, rax
        jne ac97snd_LBB19_11
        test rcx, rcx
        js ac97snd_LBB19_11
        mov ecx, dword[rdi + 56]
        cmp ecx, 1073741824
        jae ac97snd_LBB19_11
        shl ecx, 2
        add ecx, eax
        jb ac97snd_LBB19_11
        movzx eax, word[rdi + 64]
        mov ecx, ecx
        lea rcx, [rcx + 2*rax]
        mov rax, rcx
        shl rax, 31
        sar rax, 31
        cmp rax, rcx
        jne ac97snd_LBB19_11
        test rax, rax
        js ac97snd_LBB19_11
        pop rbp
        ret
ac97snd_LBB19_11:
        ud2
        align 4
ac97snd_LCPI20_0:
        dd 0x38000000
xm_save_context:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rsi
        mov r14, rdi
        call xm_save_size
        mov edx, eax
        xor r15d, r15d
        mov rdi, rbx
        xor esi, esi
        call memset
        mov word[rbx], 40
        mov rax, -52273749126133428
        mov qword[rbx + 2], rax
        movzx eax, word[r14 + 64]
        mov qword[rbp - 88], rax
        mov word[rbx + 10], ax
        mov edi, dword[r14 + 60]
        mov dword[rbx + 12], edi
        mov eax, dword[r14 + 56]
        mov qword[rbp - 80], rax
        mov dword[rbx + 16], eax
        movzx r9d, word[r14 + 66]
        mov word[rbx + 20], r9w
        movzx eax, word[r14 + 68]
        mov qword[rbp - 72], rax
        mov word[rbx + 22], ax
        movzx esi, byte[r14 + 71]
        mov byte[rbx + 24], sil
        mov r8b, byte[r14 + 70]
        mov byte[rbx + 25], r8b
        mov al, byte[r14 + 328]
        mov byte[rbx + 26], al
        mov al, byte[r14 + 330]
        mov byte[rbx + 27], al
        mov al, byte[r14 + 331]
        mov byte[rbx + 28], al
        mov al, byte[r14 + 332]
        mov byte[rbx + 29], al
        mov al, byte[r14 + 590]
        add al, al
        or al, byte[r14 + 589]
        mov byte[rbx + 30], al
        mov dword[rbx + 31], 637600000
        mov byte[rbx + 35], 3
        movzx eax, r8b
ac97snd_LBB20_1:
        cmp rax, r15
        je ac97snd_LBB20_2
        mov cl, byte[r14 + r15 + 333]
        mov byte[rbx + r15 + 64], cl
        inc r15
        jmp ac97snd_LBB20_1
ac97snd_LBB20_2:
        add rbx, 320
        xor eax, eax
ac97snd_LBB20_3:
        cmp r9, rax
        je ac97snd_LBB20_4
        mov rcx, qword[r14]
        mov dl, byte[rcx + 4*rax]
        mov byte[rbx], dl
        mov dl, byte[rcx + 4*rax + 1]
        mov byte[rbx + 1], dl
        mov dl, byte[rcx + 4*rax + 2]
        mov byte[rbx + 2], dl
        mov cl, byte[rcx + 4*rax + 3]
        mov byte[rbx + 3], cl
        add rbx, 8
        inc rax
        jmp ac97snd_LBB20_3
ac97snd_LBB20_4:
        mov rax, qword[r14 + 8]
        xor r9d, r9d
ac97snd_LBB20_5:
        cmp r9d, edi
        je ac97snd_LBB20_10
        mov ecx, r8d
ac97snd_LBB20_7:
        sub cl, 1
        jb ac97snd_LBB20_8
        mov dl, byte[rax]
        mov byte[rbx], dl
        mov dl, byte[rax + 1]
        mov byte[rbx + 1], dl
        mov dl, byte[rax + 2]
        mov byte[rbx + 2], dl
        mov dl, byte[rax + 3]
        mov byte[rbx + 3], dl
        mov dl, byte[rax + 4]
        mov byte[rbx + 4], dl
        add rax, 5
        add rbx, 8
        jmp ac97snd_LBB20_7
ac97snd_LBB20_8:
        inc r9d
        jmp ac97snd_LBB20_5
ac97snd_LBB20_10:
        lea rdi, [rbx + 3]
        xor r8d, r8d
        mov r10d, 304
        xor r11d, r11d
ac97snd_LBB20_11:
        cmp r11, rsi
        je ac97snd_LBB20_12
        mov r15, qword[r14 + 16]
        imul r12, r11, 304
        lea rax, [r15 + r12]
        mov qword[rbp - 64], rax
        lea rax, [r15 + r12]
        add rax, 52
        mov qword[rbp - 56], rax
        mov r13, rdi
        xor eax, eax
ac97snd_LBB20_20:
        cmp rax, 2
        je ac97snd_LBB20_21
        cmp qword[rbp + 8*rax - 64], 0
        je ac97snd_LBB20_28
        imul ecx, eax, 52
        xor edx, edx
ac97snd_LBB20_26:
        mov r9, qword[rbp + 8*rax - 64]
        cmp rdx, 12
        je ac97snd_LBB20_27
        mov r9b, byte[r9 + 4*rdx]
        mov byte[r13 + 4*rdx - 3], r9b
        mov r9, qword[rbp + 8*rax - 64]
        mov r9b, byte[r9 + 4*rdx + 1]
        mov byte[r13 + 4*rdx - 2], r9b
        mov r9, qword[rbp + 8*rax - 64]
        mov r9b, byte[r9 + 4*rdx + 2]
        mov byte[r13 + 4*rdx - 1], r9b
        mov byte[r13 + 4*rdx], 0
        inc rdx
        jmp ac97snd_LBB20_26
ac97snd_LBB20_27:
        mov dl, byte[r9 + 48]
        mov byte[rbx + rcx + 48], dl
        mov rdx, qword[rbp + 8*rax - 64]
        mov dl, byte[rdx + 49]
        mov byte[rbx + rcx + 49], dl
        mov rdx, qword[rbp + 8*rax - 64]
        mov dl, byte[rdx + 50]
        mov byte[rbx + rcx + 50], dl
        mov rdx, qword[rbp + 8*rax - 64]
        mov dl, byte[rdx + 51]
        mov byte[rbx + rcx + 51], dl
ac97snd_LBB20_28:
        inc rax
        add r13, 52
        jmp ac97snd_LBB20_20
ac97snd_LBB20_21:
        mov al, byte[r15 + r12 + 296]
        mov byte[rbx + 104], al
        mov al, byte[r15 + r12 + 297]
        mov byte[rbx + 105], al
        mov al, byte[r15 + r12 + 298]
        mov byte[rbx + 106], al
        mov al, byte[r15 + r12 + 299]
        mov byte[rbx + 107], al
        mov al, byte[r15 + r12 + 300]
        mov byte[rbx + 108], al
        mov al, byte[r15 + r12 + 301]
        mov byte[rbx + 109], al
        add r15, r8
        push 56
        pop rax
ac97snd_LBB20_22:
        cmp rax, 152
        je ac97snd_LBB20_23
        movzx ecx, word[r15 + 2*rax - 8]
        mov word[rbx + 2*rax], cx
        inc rax
        jmp ac97snd_LBB20_22
ac97snd_LBB20_23:
        add rbx, r10
        inc r11
        add rdi, r10
        add r8, r10
        jmp ac97snd_LBB20_11
ac97snd_LBB20_12:
        mov rdx, qword[rbp - 72]
        shl edx, 4
        xor eax, eax
        mov rdi, qword[rbp - 80]
ac97snd_LBB20_13:
        cmp rdx, rax
        je ac97snd_LBB20_14
        mov rsi, qword[r14 + 24]
        mov cl, byte[rsi + rax]
        mov byte[rbx], cl
        mov cl, byte[rsi + rax + 1]
        mov byte[rbx + 1], cl
        mov cl, byte[rsi + rax + 2]
        mov byte[rbx + 2], cl
        mov cl, byte[rsi + rax + 3]
        mov byte[rbx + 3], cl
        mov cl, byte[rsi + rax + 4]
        mov byte[rbx + 4], cl
        mov cl, byte[rsi + rax + 5]
        mov byte[rbx + 5], cl
        mov cl, byte[rsi + rax + 6]
        mov byte[rbx + 6], cl
        mov cl, byte[rsi + rax + 7]
        mov byte[rbx + 7], cl
        mov cl, byte[rsi + rax + 8]
        mov byte[rbx + 8], cl
        mov cl, byte[rsi + rax + 9]
        mov byte[rbx + 9], cl
        mov cl, byte[rsi + rax + 10]
        mov byte[rbx + 10], cl
        mov cl, byte[rsi + rax + 11]
        mov byte[rbx + 11], cl
        mov cl, byte[rsi + rax + 12]
        and cl, 1
        mov byte[rbx + 12], cl
        mov cl, byte[rsi + rax + 12]
        shr cl, 1
        mov byte[rbx + 13], cl
        mov cl, byte[rsi + rax + 13]
        mov byte[rbx + 14], cl
        mov cl, byte[rsi + rax + 14]
        mov byte[rbx + 15], cl
        mov cl, byte[rsi + rax + 15]
        mov byte[rbx + 16], cl
        add rbx, 24
        add rax, 16
        jmp ac97snd_LBB20_13
ac97snd_LBB20_14:
        xor eax, eax
        movss xmm0, dword[ac97snd_LCPI20_0]
        mov rsi, qword[rbp - 88]
ac97snd_LBB20_15:
        cmp rdi, rax
        je ac97snd_LBB20_16
        mov rcx, qword[r14 + 32]
        movsx edx, word[rcx + 2*rax]
        cvtsi2ss xmm1, edx
        mulss xmm1, xmm0
        movd edx, xmm1
        mov byte[rbx], dl
        movsx edx, word[rcx + 2*rax]
        cvtsi2ss xmm1, edx
        mulss xmm1, xmm0
        movd edx, xmm1
        mov byte[rbx + 1], dh
        movsx edx, word[rcx + 2*rax]
        cvtsi2ss xmm1, edx
        mulss xmm1, xmm0
        movd edx, xmm1
        shr edx, 16
        mov byte[rbx + 2], dl
        movsx ecx, word[rcx + 2*rax]
        cvtsi2ss xmm1, ecx
        mulss xmm1, xmm0
        movd ecx, xmm1
        shr ecx, 24
        mov byte[rbx + 3], cl
        add rbx, 4
        inc rax
        jmp ac97snd_LBB20_15
ac97snd_LBB20_16:
        xor eax, eax
ac97snd_LBB20_17:
        cmp rsi, rax
        je ac97snd_LBB20_18
        mov cl, byte[r14 + rax + 72]
        mov byte[rbx + 2*rax], cl
        mov byte[rbx + 2*rax + 1], 0
        inc rax
        jmp ac97snd_LBB20_17
ac97snd_LBB20_18:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ac97snd_LCPI21_0:
        dd 0x45900000
ac97snd_LCPI21_1:
        dd 0x44400000
ac97snd_LCPI21_2:
        dd 0x4602ac00
ac97snd_LCPI21_3:
        dd 0xc1400000
ac97snd_LCPI21_4:
        dd 0x42d60000
ac97snd_LCPI21_5:
        dd 0x4bd87c3a
ac97snd_LCPI21_6:
        dd 0x30000000
ac97snd_LCPI21_7:
        dd 0x3f800000
        align 16
ac97snd_LCPI21_8:
        dd 0x3b800000
        dd 0x3b800000
        db 4 dup 0
        db 4 dup 0
xm_tick:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov al, byte[rdi + 598]
        cmp al, byte[rdi + 603]
        jae ac97snd_LBB21_2
        test al, al
        je ac97snd_LBB21_3
        jmp ac97snd_LBB21_31
ac97snd_LBB21_2:
        mov byte[rbx + 598], 0
        inc byte[rbx + 600]
ac97snd_LBB21_3:
        mov al, byte[rbx + 601]
        test al, al
        je ac97snd_LBB21_5
        cmp byte[rbx + 600], al
        jbe ac97snd_LBB21_31
ac97snd_LBB21_5:
        and word[rbx + 600], 0
        mov ecx, 607
        cmp byte[rbx + 606], 0
        je ac97snd_LBB21_8
ac97snd_LBB21_6:
        movzx eax, byte[rbx + rcx]
        mov word[rbx + 596], ax
ac97snd_LBB21_7:
        and word[rbx + 605], 0
        mov cl, byte[rbx + 608]
        mov byte[rbx + 599], cl
        mov byte[rbx + 608], 0
        jmp ac97snd_LBB21_11
ac97snd_LBB21_8:
        movzx eax, word[rbx + 596]
        cmp byte[rbx + 605], 0
        je ac97snd_LBB21_10
        inc eax
        mov word[rbx + 596], ax
        mov ecx, 328
        cmp ax, word[rbx + 64]
        jae ac97snd_LBB21_6
        jmp ac97snd_LBB21_7
ac97snd_LBB21_10:
        mov cl, byte[rbx + 599]
ac97snd_LBB21_11:
        mov rdx, qword[rbx]
        mov r14, qword[rbx + 40]
        movzx eax, ax
        movzx esi, byte[rbx + rax + 72]
        movzx eax, byte[rbx + 70]
        mov qword[rbp - 56], rdx
        mov qword[rbp - 48], rsi
        movzx edx, word[rdx + 4*rsi]
        movzx ecx, cl
        add rcx, rdx
        imul rcx, rax
        lea r13, [rcx + 4*rcx]
        add r13, qword[rbx + 8]
        xor r12d, r12d
        xor r15d, r15d
ac97snd_LBB21_12:
        cmp r15b, al
        jae ac97snd_LBB21_23
        mov qword[r14 + 16], r13
        cmp byte[r13 + 3], 45
        je ac97snd_LBB21_15
        mov rdi, rbx
        mov rsi, r14
        call xm_handle_pattern_slot
ac97snd_LBB21_15:
        cmp byte[r14 + 1110], 0
        setne al
        cmp byte[r14 + 1122], 1
        jne ac97snd_LBB21_17
        movsx ecx, byte[r14 + 1105]
        xor edx, edx
        mov byte[r14 + 1105], dl
        mov byte[r14 + 1118], dl
        add word[r14 + 1072], cx
        and word[r14 + 1122], 0
ac97snd_LBB21_17:
        cmp byte[r14 + 1119], 1
        jne ac97snd_LBB21_20
        mov rcx, qword[r14 + 16]
        movzx edx, byte[rcx + 3]
        cmp edx, 26
        ja ac97snd_LBB21_21
        mov esi, 71303248
        bt esi, edx
        jae ac97snd_LBB21_21
ac97snd_LBB21_20:
        or r12b, al
        inc r15b
        add r14, 1136
        add r13, 5
        mov al, byte[rbx + 70]
        jmp ac97snd_LBB21_12
ac97snd_LBB21_21:
        mov cl, byte[rcx + 2]
        and cl, -16
        cmp cl, -80
        je ac97snd_LBB21_20
        mov byte[r14 + 1118], 0
        jmp ac97snd_LBB21_20
ac97snd_LBB21_23:
        mov al, byte[rbx + 599]
        test r12b, 1
        jne ac97snd_LBB21_25
        movzx eax, al
        movzx ecx, word[rbx + 596]
        shl ecx, 8
        add rcx, qword[rbx + 48]
        mov dl, byte[rax + rcx]
        lea esi, [rdx + 1]
        mov byte[rax + rcx], sil
        mov byte[rbx + 609], dl
        mov al, byte[rbx + 599]
ac97snd_LBB21_25:
        inc al
        mov byte[rbx + 599], al
        cmp byte[rbx + 606], 0
        jne ac97snd_LBB21_31
        cmp byte[rbx + 605], 0
        jne ac97snd_LBB21_31
        test al, al
        je ac97snd_LBB21_29
        movzx eax, al
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp word[rcx + 4*rdx + 2], ax
        ja ac97snd_LBB21_31
ac97snd_LBB21_29:
        mov al, byte[rbx + 608]
        mov byte[rbx + 599], al
        mov byte[rbx + 608], 0
        mov eax, dword[rbx + 596]
        inc eax
        mov word[rbx + 596], ax
        cmp ax, word[rbx + 64]
        jb ac97snd_LBB21_31
        movzx eax, byte[rbx + 328]
        mov word[rbx + 596], ax
ac97snd_LBB21_31:
        lea rax, [rbx + 602]
        mov qword[rbp - 48], rax
        mov r15d, 1086
        xor r13d, r13d
        xor ecx, ecx
ac97snd_LBB21_32:
        movzx eax, byte[rbx + 70]
        cmp rcx, rax
        jae ac97snd_LBB21_155
        mov qword[rbp - 56], rcx
        mov r14, qword[rbx + 40]
        lea r12, [r14 + r15]
        add r12, -1086
        mov rdi, r12
        call xm_tick_envelopes
        cmp byte[rbx + 598], 0
        jne ac97snd_LBB21_35
        cmp byte[rbx + 600], 0
        je ac97snd_LBB21_142
ac97snd_LBB21_35:
        mov rax, qword[r14 + r15 - 1070]
        movzx eax, byte[rax + 2]
        mov ecx, eax
        shr ecx, 4
        cmp ecx, 15
        je ac97snd_LBB21_49
        cmp ecx, 7
        je ac97snd_LBB21_47
        cmp ecx, 11
        je ac97snd_LBB21_42
        lea rdi, [r14 + r15]
        add rdi, 2
        cmp ecx, 13
        je ac97snd_LBB21_44
        cmp ecx, 14
        je ac97snd_LBB21_43
        cmp ecx, 6
        jne ac97snd_LBB21_50
        lea rdi, [r14 + r15]
        mov byte[r14 + r15 + 1], 0
        and al, 15
        jmp ac97snd_LBB21_48
ac97snd_LBB21_42:
        lea r13, [r14 + r15]
        add r13, 30
        and al, 15
        movzx esi, al
        mov rdi, r13
        call UPDATE_EFFECT_MEMORY_XY
        mov byte[r13 + 3], 0
        xor r13d, r13d
        mov rdi, r12
        call xm_vibrato
        jmp ac97snd_LBB21_50
ac97snd_LBB21_43:
        shl al, 4
        jmp ac97snd_LBB21_45
ac97snd_LBB21_44:
        and al, 15
ac97snd_LBB21_45:
        movzx esi, al
        mov edx, 255
        jmp ac97snd_LBB21_46
ac97snd_LBB21_47:
        lea rdi, [r14 + r15]
        mov byte[r14 + r15 + 1], 0
        shl al, 4
ac97snd_LBB21_48:
        movzx esi, al
        push 64
        pop rdx
ac97snd_LBB21_46:
        call xm_param_slide
ac97snd_LBB21_50:
        mov rax, qword[r14 + r15 - 1070]
        movzx ecx, byte[rax + 3]
        cmp ecx, 49
        je ac97snd_LBB21_114
        cmp ecx, 1
        je ac97snd_LBB21_94
        cmp ecx, 2
        je ac97snd_LBB21_127
        cmp ecx, 3
        je ac97snd_LBB21_89
        cmp ecx, 4
        je ac97snd_LBB21_87
        cmp ecx, 5
        je ac97snd_LBB21_89
        cmp ecx, 6
        je ac97snd_LBB21_88
        cmp ecx, 7
        je ac97snd_LBB21_98
        cmp ecx, 10
        je ac97snd_LBB21_90
        cmp ecx, 17
        je ac97snd_LBB21_117
        cmp ecx, 20
        je ac97snd_LBB21_121
        cmp ecx, 22
        je ac97snd_LBB21_87
        cmp ecx, 23
        je ac97snd_LBB21_123
        cmp ecx, 24
        je ac97snd_LBB21_107
        cmp ecx, 25
        je ac97snd_LBB21_99
        cmp ecx, 26
        je ac97snd_LBB21_79
        cmp ecx, 27
        je ac97snd_LBB21_106
        cmp ecx, 28
        je ac97snd_LBB21_79
        cmp ecx, 29
        je ac97snd_LBB21_119
        cmp ecx, 31
        je ac97snd_LBB21_79
        cmp ecx, 32
        je ac97snd_LBB21_115
        cmp ecx, 41
        je ac97snd_LBB21_109
        cmp ecx, 44
        je ac97snd_LBB21_96
        cmp ecx, 45
        je ac97snd_LBB21_104
        cmp ecx, 47
        je ac97snd_LBB21_101
        cmp ecx, 48
        je ac97snd_LBB21_102
        test ecx, ecx
        jne ac97snd_LBB21_142
        mov al, byte[rax + 4]
        test al, al
        je ac97snd_LBB21_142
        movzx edx, al
        jmp ac97snd_LBB21_103
ac97snd_LBB21_49:
        mov rdi, rbx
        mov rsi, r12
        call xm_tone_portamento
        jmp ac97snd_LBB21_50
ac97snd_LBB21_79:
        movzx eax, byte[r14 + r15 + 41]
        cmp eax, 16
        jb ac97snd_LBB21_82
        mov edx, eax
        and edx, 15
        je ac97snd_LBB21_82
        not eax
        test al, -16
        sete al
        cmp edx, 15
        sete dl
        or dl, al
        jne ac97snd_LBB21_142
ac97snd_LBB21_82:
        cmp cl, 26
        jne ac97snd_LBB21_84
        mov byte[r14 + r15 + 33], 1
        mov rdi, r12
        call xm_vibrato
        mov rax, qword[r14 + r15 - 1070]
        mov cl, byte[rax + 3]
ac97snd_LBB21_84:
        cmp cl, 28
        jne ac97snd_LBB21_86
        mov rdi, rbx
        mov rsi, r12
        call xm_tone_portamento
ac97snd_LBB21_86:
        mov rdi, r12
        call xm_volume_slide_s3m
        jmp ac97snd_LBB21_142
ac97snd_LBB21_87:
        lea rdi, [r14 + r15]
        add rdi, 30
        movzx esi, byte[rax + 4]
        call UPDATE_EFFECT_MEMORY_XY
ac97snd_LBB21_88:
        mov byte[r14 + r15 + 33], 1
        mov rdi, r12
        call xm_vibrato
        mov rax, qword[r14 + r15 - 1070]
        cmp byte[rax + 3], 6
        je ac97snd_LBB21_90
        jmp ac97snd_LBB21_142
ac97snd_LBB21_89:
        mov rdi, rbx
        mov rsi, r12
        call xm_tone_portamento
        mov rax, qword[r14 + r15 - 1070]
        cmp byte[rax + 3], 5
        jne ac97snd_LBB21_142
ac97snd_LBB21_90:
        mov al, byte[rax + 4]
        test al, al
        je ac97snd_LBB21_92
        mov byte[r14 + r15 + 7], al
        jmp ac97snd_LBB21_93
ac97snd_LBB21_92:
        mov al, byte[r14 + r15 + 7]
ac97snd_LBB21_93:
        lea rdi, [r14 + r15]
        mov byte[r14 + r15 + 1], 0
        movzx esi, al
        jmp ac97snd_LBB21_136
ac97snd_LBB21_94:
        mov al, byte[rax + 4]
        test al, al
        je ac97snd_LBB21_129
        mov byte[r14 + r15 + 12], al
        jmp ac97snd_LBB21_130
ac97snd_LBB21_96:
        mov cl, byte[rbx + 598]
        cmp cl, byte[rax + 4]
        jne ac97snd_LBB21_142
        mov byte[r14 + r15], 0
        jmp ac97snd_LBB21_142
ac97snd_LBB21_98:
        lea r13, [r14 + r15]
        add r13, 27
        movzx esi, byte[rax + 4]
        mov rdi, r13
        call UPDATE_EFFECT_MEMORY_XY
        movzx esi, byte[r13]
        xor r13d, r13d
        mov rdi, r12
        call xm_tremolo
        jmp ac97snd_LBB21_142
ac97snd_LBB21_99:
        mov al, byte[rax + 4]
        test al, al
        je ac97snd_LBB21_131
        mov byte[r14 + r15 + 11], al
        jmp ac97snd_LBB21_132
ac97snd_LBB21_101:
        movzx esi, byte[r14 + r15 + 41]
        mov rdi, r12
        call xm_tremolo
        sar byte[r14 + r15 + 1], 1
        jmp ac97snd_LBB21_142
ac97snd_LBB21_102:
        movzx edx, byte[r14 + r15 + 41]
ac97snd_LBB21_103:
        mov rdi, rbx
        mov rsi, r12
        call xm_arpeggio
        jmp ac97snd_LBB21_142
ac97snd_LBB21_104:
        mov cl, byte[rbx + 598]
        cmp cl, byte[rax + 4]
        jne ac97snd_LBB21_142
        mov rdi, rbx
        mov rsi, r12
        call xm_handle_pattern_slot
        mov rdi, r12
        call xm_trigger_instrument
        mov rax, qword[r14 + r15 - 1070]
        cmp byte[rax], 0
        jns ac97snd_LBB21_112
        jmp ac97snd_LBB21_113
ac97snd_LBB21_106:
        movzx edx, byte[r14 + r15 + 21]
        jmp ac97snd_LBB21_116
ac97snd_LBB21_107:
        movzx eax, byte[r14 + r15 + 41]
        cmp ax, 223
        ja ac97snd_LBB21_142
        movzx esi, ax
        shl esi, 2
        jmp ac97snd_LBB21_125
ac97snd_LBB21_109:
        mov cl, byte[rax + 4]
        test cl, cl
        je ac97snd_LBB21_156
        movzx eax, byte[rbx + 598]
        div cl
        movzx eax, ah
        test al, al
        jne ac97snd_LBB21_142
        mov rdi, r12
        call xm_trigger_instrument
ac97snd_LBB21_112:
        mov rdi, rbx
        mov rsi, r12
        call xm_trigger_note
ac97snd_LBB21_113:
        mov rdi, r12
        call xm_tick_envelopes
        jmp ac97snd_LBB21_142
ac97snd_LBB21_114:
        movzx esi, byte[r14 + r15 + 41]
        jmp ac97snd_LBB21_139
ac97snd_LBB21_115:
        movzx edx, byte[r14 + r15 + 41]
ac97snd_LBB21_116:
        mov rdi, rbx
        mov rsi, r12
        call xm_multi_retrig_note
        jmp ac97snd_LBB21_142
ac97snd_LBB21_117:
        mov al, byte[rax + 4]
        test al, al
        je ac97snd_LBB21_134
        mov byte[r14 + r15 + 10], al
        jmp ac97snd_LBB21_135
ac97snd_LBB21_119:
        mov al, byte[rax + 4]
        test al, al
        je ac97snd_LBB21_137
        mov byte[r14 + r15 + 38], al
        jmp ac97snd_LBB21_138
ac97snd_LBB21_121:
        mov cl, byte[rbx + 598]
        cmp cl, byte[rax + 4]
        jne ac97snd_LBB21_142
        mov rdi, r12
        call xm_key_off
        jmp ac97snd_LBB21_142
ac97snd_LBB21_123:
        movzx eax, byte[r14 + r15 + 41]
        cmp ax, 223
        ja ac97snd_LBB21_142
        movzx eax, ax
        shl eax, 2
        neg eax
        movsx esi, ax
ac97snd_LBB21_125:
        mov rdi, r12
        push 2
        jmp ac97snd_LBB21_126
ac97snd_LBB21_127:
        mov al, byte[rax + 4]
        test al, al
        je ac97snd_LBB21_140
        mov byte[r14 + r15 + 13], al
        jmp ac97snd_LBB21_141
ac97snd_LBB21_129:
        mov al, byte[r14 + r15 + 12]
ac97snd_LBB21_130:
        movzx eax, al
        shl eax, 2
        neg eax
        movsx esi, ax
        mov rdi, r12
        push 1
ac97snd_LBB21_126:
        pop rdx
        call xm_pitch_slide
        jmp ac97snd_LBB21_142
ac97snd_LBB21_131:
        mov al, byte[r14 + r15 + 11]
ac97snd_LBB21_132:
        lea rdi, [r14 + r15]
        add rdi, 2
        movzx esi, al
        mov edx, 255
        jmp ac97snd_LBB21_133
ac97snd_LBB21_134:
        mov al, byte[r14 + r15 + 10]
ac97snd_LBB21_135:
        movzx esi, al
        mov rdi, qword[rbp - 48]
ac97snd_LBB21_136:
        push 64
        pop rdx
ac97snd_LBB21_133:
        call xm_param_slide
        jmp ac97snd_LBB21_142
ac97snd_LBB21_137:
        mov al, byte[r14 + r15 + 38]
ac97snd_LBB21_138:
        movzx esi, al
ac97snd_LBB21_139:
        mov rdi, r12
        call xm_tremor
        jmp ac97snd_LBB21_142
ac97snd_LBB21_140:
        mov al, byte[r14 + r15 + 13]
ac97snd_LBB21_141:
        movzx eax, al
        shl eax, 2
        movsx ecx, byte[r14 + r15 + 19]
        mov byte[r14 + r15 + 19], r13b
        mov byte[r14 + r15 + 32], r13b
        add ax, word[r14 + r15 - 14]
        add eax, ecx
        mov word[r14 + r15 - 14], ax
ac97snd_LBB21_142:
        movzx eax, word[r14 + r15 - 14]
        test ax, ax
        je ac97snd_LBB21_154
        movsx ecx, byte[r14 + r15 + 32]
        movsx edx, byte[r14 + r15 + 35]
        add edx, ecx
        sub eax, edx
        movzx edx, byte[r14 + r15 + 37]
        cmp byte[rbx + 589], 1
        movzx ecx, dx
        jne ac97snd_LBB21_147
        movzx eax, ax
        cvtsi2ss xmm1, eax
        test dl, dl
        je ac97snd_LBB21_146
        cvtsi2ss xmm0, ecx
        divss xmm0, dword[ac97snd_LCPI21_3]
        movss dword[rbp - 60], xmm1
        call exp2f
        mulss xmm0, dword[rbp - 60]
        movss xmm1, dword[ac97snd_LCPI21_4]
        maxss xmm1, xmm0
ac97snd_LBB21_146:
        addss xmm1, xmm1
        movss xmm0, dword[ac97snd_LCPI21_5]
        divss xmm0, xmm1
        jmp ac97snd_LBB21_150
ac97snd_LBB21_147:
        test dl, dl
        je ac97snd_LBB21_149
        shl ecx, 6
        sub eax, ecx
        cmp ax, 1541
        mov ecx, 1540
        cmovb eax, ecx
ac97snd_LBB21_149:
        movzx eax, ax
        cvtsi2ss xmm1, eax
        movss xmm0, dword[ac97snd_LCPI21_0]
        subss xmm0, xmm1
        divss xmm0, dword[ac97snd_LCPI21_1]
        call exp2f
        mulss xmm0, dword[ac97snd_LCPI21_2]
ac97snd_LBB21_150:
        cvttss2si rax, xmm0
        mov eax, eax
        shl rax, 12
        add rax, 24000
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov dword[r14 + r15 - 1058], eax
        movzx eax, byte[r14 + r15]
        cmp eax, 65
        jae ac97snd_LBB21_156
        movsx ecx, byte[r14 + r15 + 1]
        lea edx, [rcx + 64]
        cmp dl, -127
        jae ac97snd_LBB21_156
        sub eax, ecx
        test eax, eax
        cmovle eax, r13d
        cmp eax, 64
        push 64
        pop rcx
        cmovge eax, ecx
        movzx ecx, byte[r14 + r15 - 2]
        movzx edx, word[r14 + r15 - 10]
        imul edx, ecx
        imul edx, eax
        shr edx, 2
        mov rax, qword[rbp - 48]
        movzx eax, byte[rax]
        imul eax, edx
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[ac97snd_LCPI21_6]
        movss xmm1, dword[ac97snd_LCPI21_7]
        ucomiss xmm1, xmm0
        jb ac97snd_LBB21_156
        movzx ecx, byte[r14 + r15 + 2]
        mov rax, qword[rbx + 40]
        movzx edx, byte[rax + r15 + 3]
        add edx, 65408
        mov esi, ecx
        add esi, -128
        mov eax, esi
        neg eax
        cmovns eax, esi
        mov edi, 128
        add eax, edi
        imul eax, edx
        cwd
        mov si, 128
        idiv si
        add al, cl
        movzx ecx, byte[r14 + r15 - 1]
        add ecx, 65504
        movzx esi, al
        lea edx, [rsi - 128]
        mov eax, edx
        neg eax
        cmovns eax, edx
        add eax, edi
        imul eax, ecx
        cwd
        mov cx, 32
        idiv cx
        add sil, al
        movzx eax, sil
        mov ecx, 256
        sub ecx, eax
        cvtsi2ss xmm1, ecx
        cvtsi2ss xmm2, eax
        unpcklps xmm1, xmm2
        mulps xmm1, dqword[ac97snd_LCPI21_8]
        sqrtps xmm1, xmm1
        unpcklps xmm0, xmm0
        mulps xmm0, xmm1
        movlps qword[r14 + r15 - 1046], xmm0
ac97snd_LBB21_154:
        mov rcx, qword[rbp - 56]
        inc rcx
        add r15, 1136
        jmp ac97snd_LBB21_32
ac97snd_LBB21_155:
        inc byte[rbx + 598]
        movzx ecx, byte[rbx + 604]
        mov eax, 983040000
        xor edx, edx
        div ecx
        add dword[rbx + 592], eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB21_156:
        ud2
xm_tick_envelopes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, qword[rdi]
        test r14, r14
        je ac97snd_LBB22_12
        mov rbx, rdi
        movzx edi, byte[r14 + 298]
        mov al, byte[r14 + 301]
        mul byte[rbx + 1078]
        movzx esi, al
        call xm_waveform
        movsx ecx, al
        movzx eax, byte[r14 + 300]
        imul eax, ecx
        mov cx, -128
        cwd
        idiv cx
        mov byte[rbx + 1121], al
        movzx ecx, word[rbx + 1078]
        movzx esi, byte[r14 + 299]
        cmp cx, si
        jae ac97snd_LBB22_3
        movsx eax, al
        imul eax, ecx
        cwd
        idiv si
        mov byte[rbx + 1121], al
ac97snd_LBB22_3:
        inc ecx
        mov word[rbx + 1078], cx
        mov ax, 32767
        cmp byte[rbx + 1128], 0
        jne ac97snd_LBB22_5
        movzx eax, word[rbx + 1076]
        xor ecx, ecx
        sub ax, word[r14 + 296]
        cmovb eax, ecx
ac97snd_LBB22_5:
        mov word[rbx + 1076], ax
        cmp byte[r14 + 48], 0
        je ac97snd_LBB22_6
        lea rdx, [rbx + 1080]
        mov rdi, rbx
        mov rsi, r14
        call xm_tick_envelope
        jmp ac97snd_LBB22_8
ac97snd_LBB22_6:
        mov al, 64
ac97snd_LBB22_8:
        mov byte[rbx + 1084], al
        cmp byte[r14 + 100], 0
        je ac97snd_LBB22_9
        add r14, 52
        lea rdx, [rbx + 1082]
        mov rdi, rbx
        mov rsi, r14
        call xm_tick_envelope
        jmp ac97snd_LBB22_11
ac97snd_LBB22_9:
        mov al, 32
ac97snd_LBB22_11:
        mov byte[rbx + 1085], al
ac97snd_LBB22_12:
        pop rbx
        pop r14
        pop rbp
        ret
xm_generate_samples:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov r15d, edx
        xor r12d, r12d
ac97snd_LBB23_1:
        cmp r15w, r12w
        je ac97snd_LBB23_2
        lea rsi, [rbx + 8*r12]
        and qword[rsi], 0
        lea rdx, [rsi + 4]
        mov rdi, r14
        call xm_sample
        inc r12
        jmp ac97snd_LBB23_1
ac97snd_LBB23_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
xm_sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        sub dword[rdi + 592], 8192
        jae ac97snd_LBB24_2
        mov rdi, r15
        call xm_tick
ac97snd_LBB24_2:
        xor r12d, r12d
        xor r13d, r13d
ac97snd_LBB24_3:
        movzx eax, byte[r15 + 70]
        cmp r13, rax
        jae ac97snd_LBB24_4
        mov rsi, qword[r15 + 40]
        add rsi, r12
        mov rdi, r15
        mov rdx, r14
        mov rcx, rbx
        call xm_next_of_channel
        inc r13
        add r12, 1136
        jmp ac97snd_LBB24_3
ac97snd_LBB24_4:
        cvtsi2ss xmm0, eax
        movss xmm2, dword[r14]
        ucomiss xmm0, xmm2
        jb ac97snd_LBB24_10
        neg eax
        cvtsi2ss xmm1, eax
        ucomiss xmm2, xmm1
        jb ac97snd_LBB24_10
        movss xmm2, dword[rbx]
        ucomiss xmm0, xmm2
        jb ac97snd_LBB24_10
        ucomiss xmm2, xmm1
        jb ac97snd_LBB24_10
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB24_10:
        ud2
xm_generate_samples_noninterleaved:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdi
ac97snd_LBB25_1:
        sub bx, 1
        jb ac97snd_LBB25_2
        and dword[rsi], 0
        and dword[rdx], 0
        lea r15, [rsi + 4]
        lea r12, [rdx + 4]
        mov rdi, r14
        call xm_sample
        mov rdx, r12
        mov rsi, r15
        jmp ac97snd_LBB25_1
ac97snd_LBB25_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ac97snd_LCPI26_0:
        dd 0x3f800000
ac97snd_LCPI26_1:
        dd 0xbf800000
xm_generate_samples_unmixed:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 52], edx
        mov qword[rbp - 48], rsi
        mov r15, rdi
        xor edx, edx
ac97snd_LBB26_1:
        cmp dx, word[rbp - 52]
        je ac97snd_LBB26_12
        mov qword[rbp - 64], rdx
        sub dword[r15 + 592], 8192
        jae ac97snd_LBB26_4
        mov rdi, r15
        call xm_tick
ac97snd_LBB26_4:
        xor ebx, ebx
        xor r14d, r14d
ac97snd_LBB26_5:
        movzx eax, byte[r15 + 70]
        cmp r14, rax
        jae ac97snd_LBB26_11
        mov rax, qword[rbp - 48]
        lea r13, [rax + 8*r14]
        and qword[r13], 0
        mov rsi, qword[r15 + 40]
        add rsi, rbx
        lea r12, [r13 + 4]
        mov rdi, r15
        mov rdx, r13
        mov rcx, r12
        call xm_next_of_channel
        movss xmm0, dword[r13]
        movss xmm1, dword[ac97snd_LCPI26_0]
        ucomiss xmm1, xmm0
        jb ac97snd_LBB26_13
        ucomiss xmm0, dword[ac97snd_LCPI26_1]
        jb ac97snd_LBB26_13
        movss xmm0, dword[r12]
        movss xmm1, dword[ac97snd_LCPI26_0]
        ucomiss xmm1, xmm0
        jb ac97snd_LBB26_13
        ucomiss xmm0, dword[ac97snd_LCPI26_1]
        jb ac97snd_LBB26_13
        inc r14
        add rbx, 1136
        jmp ac97snd_LBB26_5
ac97snd_LBB26_11:
        mov rdx, qword[rbp - 64]
        inc edx
        mov rcx, qword[rbp - 48]
        lea rcx, [rcx + 8*rax]
        mov qword[rbp - 48], rcx
        jmp ac97snd_LBB26_1
ac97snd_LBB26_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB26_13:
        ud2
xm_rand16:
        push rbp
        mov rbp, rsp
        imul eax, dword[rdi], 55797
        inc eax
        mov dword[rdi], eax
        pop rbp
        ret
xm_set_max_loop_count:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 329], sil
        pop rbp
        ret
xm_get_loop_count:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 609]
        pop rbp
        ret
xm_seek:
        push rbp
        mov rbp, rsp
        mov word[rdi + 596], si
        mov byte[rdi + 599], dl
        mov byte[rdi + 598], cl
        and dword[rdi + 592], 0
        pop rbp
        ret
xm_mute_channel:
        push rbp
        mov rbp, rsp
        cmp sil, byte[rdi + 70]
        ja ac97snd_LBB31_1
        xor eax, eax
        pop rbp
        ret
ac97snd_LBB31_1:
        ud2
xm_mute_instrument:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ac97snd_LBB32_2
        cmp sil, byte[rdi + 71]
        ja ac97snd_LBB32_2
        xor eax, eax
        pop rbp
        ret
ac97snd_LBB32_2:
        ud2
xm_get_module_name:
        push rbp
        mov rbp, rsp
        lea rax, [ac97snd_L_str_15]
        pop rbp
        ret
xm_get_tracker_name:
        push rbp
        mov rbp, rsp
        lea rax, [ac97snd_L_str_15]
        pop rbp
        ret
xm_get_instrument_name:
        push rbp
        mov rbp, rsp
        lea rax, [ac97snd_L_str_15]
        pop rbp
        ret
xm_get_sample_name:
        push rbp
        mov rbp, rsp
        lea rax, [ac97snd_L_str_15]
        pop rbp
        ret
xm_get_number_of_channels:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 70]
        pop rbp
        ret
xm_get_module_length:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 64]
        pop rbp
        ret
xm_get_number_of_patterns:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 66]
        pop rbp
        ret
xm_get_number_of_rows:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov ecx, esi
        movzx eax, word[rax + 4*rcx + 2]
        pop rbp
        ret
xm_get_number_of_instruments:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 71]
        pop rbp
        ret
xm_get_number_of_samples:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 68]
        pop rbp
        ret
xm_get_sample_waveform:
        push rbp
        mov rbp, rsp
        cmp si, word[rdi + 68]
        ja ac97snd_LBB43_1
        mov rax, qword[rdi + 24]
        movzx ecx, si
        shl ecx, 4
        mov esi, dword[rax + rcx + 4]
        mov dword[rdx], esi
        mov eax, dword[rax + rcx]
        add rax, rax
        add rax, qword[rdi + 32]
        pop rbp
        ret
ac97snd_LBB43_1:
        ud2
xm_get_playing_speed:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je ac97snd_LBB44_2
        mov al, byte[rdi + 604]
        mov byte[rsi], al
ac97snd_LBB44_2:
        test rdx, rdx
        je ac97snd_LBB44_4
        mov al, byte[rdi + 603]
        mov byte[rdx], al
ac97snd_LBB44_4:
        pop rbp
        ret
xm_get_position:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je ac97snd_LBB45_2
        mov al, byte[rdi + 596]
        mov byte[rsi], al
ac97snd_LBB45_2:
        test rdx, rdx
        je ac97snd_LBB45_4
        movzx eax, word[rdi + 596]
        mov al, byte[rdi + rax + 72]
        mov byte[rdx], al
ac97snd_LBB45_4:
        test rcx, rcx
        je ac97snd_LBB45_6
        mov al, byte[rdi + 599]
        dec al
        mov byte[rcx], al
ac97snd_LBB45_6:
        test r8, r8
        je ac97snd_LBB45_8
        and dword[r8], 0
ac97snd_LBB45_8:
        pop rbp
        ret
xm_get_latest_trigger_of_instrument:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ac97snd_LBB46_2
        cmp sil, byte[rdi + 71]
        ja ac97snd_LBB46_2
        xor eax, eax
        pop rbp
        ret
ac97snd_LBB46_2:
        ud2
xm_get_latest_trigger_of_sample:
        push rbp
        mov rbp, rsp
        cmp si, word[rdi + 68]
        ja ac97snd_LBB47_1
        xor eax, eax
        pop rbp
        ret
ac97snd_LBB47_1:
        ud2
xm_get_latest_trigger_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ac97snd_LBB48_2
        cmp sil, byte[rdi + 70]
        ja ac97snd_LBB48_2
        xor eax, eax
        pop rbp
        ret
ac97snd_LBB48_2:
        ud2
        align 4
ac97snd_LCPI49_0:
        dd 0x3a83126f
xm_is_channel_active:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ac97snd_LBB49_6
        cmp sil, byte[rdi + 70]
        ja ac97snd_LBB49_6
        mov ecx, esi
        mov rax, qword[rdi + 40]
        dec ecx
        imul rcx, rcx, 1136
        cmp qword[rax + rcx + 8], 0
        je ac97snd_LBB49_3
        add rax, rcx
        movss xmm0, dword[rax + 32]
        addss xmm0, dword[rax + 36]
        ucomiss xmm0, dword[ac97snd_LCPI49_0]
        seta al
        jmp ac97snd_LBB49_5
ac97snd_LBB49_3:
        xor eax, eax
ac97snd_LBB49_5:
        pop rbp
        ret
ac97snd_LBB49_6:
        ud2
        align 4
ac97snd_LCPI50_0:
        dd 0x473b8000
ac97snd_LCPI50_1:
        dd 0x39800000
xm_get_frequency_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ac97snd_LBB50_2
        cmp sil, byte[rdi + 70]
        ja ac97snd_LBB50_2
        mov rax, qword[rdi + 40]
        movzx ecx, sil
        dec ecx
        imul rcx, rcx, 1136
        mov eax, dword[rax + rcx + 28]
        cvtsi2ss xmm0, rax
        mulss xmm0, dword[ac97snd_LCPI50_0]
        mulss xmm0, dword[ac97snd_LCPI50_1]
        pop rbp
        ret
ac97snd_LBB50_2:
        ud2
xm_get_volume_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ac97snd_LBB51_2
        cmp sil, byte[rdi + 70]
        ja ac97snd_LBB51_2
        mov rax, qword[rdi + 40]
        movzx ecx, sil
        dec ecx
        imul rcx, rcx, 1136
        movsd xmm0, qword[rax + rcx + 32]
        mulps xmm0, xmm0
        movaps xmm1, xmm0
        shufps xmm1, xmm0, 85
        addss xmm1, xmm0
        sqrtss xmm0, xmm1
        pop rbp
        ret
ac97snd_LBB51_2:
        ud2
xm_get_panning_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ac97snd_LBB52_2
        cmp sil, byte[rdi + 70]
        ja ac97snd_LBB52_2
        mov rax, qword[rdi + 40]
        movzx ecx, sil
        dec ecx
        imul rcx, rcx, 1136
        movsd xmm1, qword[rax + rcx + 32]
        mulps xmm1, xmm1
        movaps xmm0, xmm1
        shufps xmm0, xmm1, 85
        addss xmm1, xmm0
        divss xmm0, xmm1
        pop rbp
        ret
ac97snd_LBB52_2:
        ud2
xm_get_instrument_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ac97snd_LBB53_7
        cmp sil, byte[rdi + 70]
        ja ac97snd_LBB53_7
        mov eax, esi
        mov rcx, qword[rdi + 40]
        dec eax
        imul rax, rax, 1136
        mov rax, qword[rcx + rax]
        test rax, rax
        je ac97snd_LBB53_3
        sub rax, qword[rdi + 16]
        cmp rax, 77520
        jge ac97snd_LBB53_7
        mov ecx, 304
        cqo
        idiv rcx
        inc al
        jmp ac97snd_LBB53_6
ac97snd_LBB53_3:
        xor eax, eax
ac97snd_LBB53_6:
        pop rbp
        ret
ac97snd_LBB53_7:
        ud2
xm_set_sample_rate:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
xm_get_sample_rate:
        push rbp
        mov rbp, rsp
        mov ax, -17536
        pop rbp
        ret
xm_print_pattern:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
ac97snd_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4168
        mov r14d, esi
        mov rbx, rdi
        test esi, esi
        setne al
        test rdi, rdi
        sete cl
        or cl, al
        jne ac97snd_LBB57_9
        mov rdi, rbx
        call length
        cmp eax, 11
        jb ac97snd_LBB57_3
        lea rsi, [ac97snd_L_str_16]
        push 11
        pop rdx
        mov rdi, rbx
        call memcmp
        test eax, eax
        je ac97snd_LBB57_174
ac97snd_LBB57_3:
        mov al, byte[rbx]
        cmp al, 45
        jne ac97snd_LBB57_11
        mov al, 45
        cmp byte[rbx + 1], 104
        jne ac97snd_LBB57_11
        movzx ecx, byte[rbx + 2]
        cmp rcx, 32
        ja ac97snd_LBB57_11
        mov rdx, 4294967809
        bt rdx, rcx
        jae ac97snd_LBB57_11
        mov byte[hidden], 1
        push 13
        pop rdi
        push 82
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je ac97snd_LBB57_184
        push 1
        pop r15
        jmp ac97snd_LBB57_173
ac97snd_LBB57_9:
        test rbx, rbx
        je ac97snd_LBB57_16
        mov al, byte[rbx]
ac97snd_LBB57_11:
        cmp al, 34
        jne ac97snd_LBB57_17
        mov rdi, rbx
        call length
        cmp eax, 2
        jb ac97snd_LBB57_17
        lea r15d, [rax - 2]
        cmp r15d, 4095
        ja ac97snd_LBB57_17
        mov eax, eax
        cmp byte[rbx + rax - 1], 34
        jne ac97snd_LBB57_17
        inc rbx
        lea r12, [rbp - 4208]
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r15
        call memcpy
        mov byte[rbp + r15 - 4208], 0
        mov rbx, r12
        jmp ac97snd_LBB57_17
ac97snd_LBB57_16:
        xor ebx, ebx
ac97snd_LBB57_17:
        push 1
        pop r15
        or qword[fd], -1
        test r14d, r14d
        je ac97snd_LBB57_84
        lea rdi, [ac97snd_L_str_20]
        mov esi, 360
        mov edx, 168
        call open_window
        test eax, eax
        je ac97snd_LBB57_173
        mov dword[repeat_playlist], 1
        push 1
        pop r13
        mov rdi, rbx
        mov esi, r13d
        call load_playlist
        mov qword[rbp - 64], 0
        xor r12d, r12d
ac97snd_LBB57_20:
        mov r15d, dword[selected]
        mov r14d, dword[mode]
        mov rbx, qword[message]
        call pump_playback
        mov eax, dword[selected]
        cmp eax, r15d
        cmovne r12d, eax
        test r13d, r13d
        mov qword[rbp - 48], r12
        jne ac97snd_LBB57_24
        cmp eax, r15d
        jne ac97snd_LBB57_24
        cmp dword[mode], r14d
        jne ac97snd_LBB57_24
        cmp qword[message], rbx
        je ac97snd_LBB57_33
ac97snd_LBB57_24:
        mov rax, qword[rbp - 64]
        cmp r12d, eax
        cmovb eax, r12d
        lea ecx, [rax + 17]
        lea ebx, [r12 - 16]
        cmp r12d, ecx
        cmovb ebx, eax
        xor edi, edi
        xor esi, esi
        mov edx, 480
        mov ecx, 360
        mov r8d, 1582386
        call box
        mov r13d, r12d
        mov r12, rbx
        shl r12, 12
        lea rax, [playlist]
        add r12, rax
        mov r15, -306
        mov qword[rbp - 64], rbx
ac97snd_LBB57_25:
        test r15, r15
        je ac97snd_LBB57_28
        mov eax, dword[tracks]
        cmp rbx, rax
        jae ac97snd_LBB57_28
        cmp r13, rbx
        mov r8d, 2505548
        mov eax, 3561074
        cmove r8d, eax
        lea esi, [r15 + 314]
        push 8
        pop rdi
        mov edx, 464
        push 17
        pop rcx
        call box
        mov eax, dword[selected]
        cmp rbx, rax
        mov r14d, 15330802
        mov eax, 10551200
        cmove r14d, eax
        cmp dword[mode], 0
        mov eax, 15330802
        cmove r14d, eax
        mov rdi, r12
        call name
        lea esi, [r15 + 315]
        push 16
        pop rdi
        mov edx, r14d
        mov rcx, rax
        call draw_text
        add r15, 18
        add r12, 4096
        inc rbx
        jmp ac97snd_LBB57_25
ac97snd_LBB57_28:
        mov rcx, qword[message]
        test rcx, rcx
        jne ac97snd_LBB57_32
        mov eax, dword[mode]
        mov edx, eax
        and edx, -3
        lea rcx, [ac97snd_L_str_21]
        cmp edx, 1
        je ac97snd_LBB57_32
        lea rcx, [ac97snd_L_str_22]
        cmp eax, 2
        je ac97snd_LBB57_32
        cmp dword[tracks], 0
        lea rcx, [ac97snd_L_str_23]
        lea rax, [ac97snd_L_str_24]
        cmove rcx, rax
ac97snd_LBB57_32:
        push 8
        pop rbx
        mov edi, ebx
        mov esi, 316
        mov edx, 11320525
        call draw_text
        mov edi, ebx
        mov esi, 337
        push 94
        pop rdx
        push 21
        pop rbx
        mov ecx, ebx
        mov r8d, 2505548
        call box
        push 14
        pop rdi
        mov esi, 339
        mov edx, 15330802
        lea rcx, [ac97snd_L_str_25]
        call draw_text
        push 110
        pop rdi
        mov esi, 337
        push 62
        pop rdx
        mov ecx, ebx
        mov r8d, 2505548
        call box
        push 116
        pop rdi
        mov esi, 339
        mov edx, 15330802
        lea rcx, [ac97snd_L_str_26]
        call draw_text
        mov edi, 180
        mov esi, 337
        push 42
        pop r14
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 2505548
        call box
        mov edi, 192
        mov esi, 339
        mov edx, 15330802
        lea rcx, [ac97snd_L_str_27]
        call draw_text
        mov edi, 230
        mov esi, 337
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 2505548
        call box
        mov edi, 242
        mov esi, 339
        mov edx, 15330802
        lea rcx, [ac97snd_L_str_28]
        call draw_text
        mov edi, 480
        mov esi, 360
        call present
ac97snd_LBB57_33:
        call picker_process
        xor esi, esi
        test rax, rax
        setne sil
        shl esi, 8
        or rsi, 27
        mov ecx, dword[mode]
        and ecx, -3
        xor edx, edx
        cmp ecx, 1
        sete dl
        lea rdx, [2*rdx - 1]
        push 15
        pop rdi
        xor ecx, ecx
        mov r8, rax
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        jne ac97snd_LBB57_171
        xor r13d, r13d
        test r12, r12
        setne bl
        call picked_file
        test rax, rax
        je ac97snd_LBB57_36
        mov rdi, rax
        push 1
        pop r13
        mov esi, r13d
        call load_playlist
        mov qword[rbp - 64], 0
        mov qword[rbp - 48], 0
        jmp ac97snd_LBB57_37
ac97snd_LBB57_36:
        mov r13b, bl
ac97snd_LBB57_37:
        test r12b, 1
        je ac97snd_LBB57_67
        call key_event
        shr eax, 8
        cmp eax, 28
        je ac97snd_LBB57_64
        cmp eax, 47
        je ac97snd_LBB57_50
        cmp eax, 61
        je ac97snd_LBB57_55
        cmp eax, 272
        je ac97snd_LBB57_51
        cmp eax, 281
        je ac97snd_LBB57_51
        cmp eax, 290
        je ac97snd_LBB57_57
        cmp eax, 292
        je ac97snd_LBB57_50
        mov edi, dword[rbp - 48]
        cmp eax, 328
        je ac97snd_LBB57_62
        cmp eax, 329
        je ac97snd_LBB57_56
        cmp eax, 336
        je ac97snd_LBB57_60
        cmp eax, 337
        je ac97snd_LBB57_61
        cmp eax, 1
        je ac97snd_LBB57_171
        jmp ac97snd_LBB57_67
ac97snd_LBB57_50:
        call close_track
        and qword[message], 0
        jmp ac97snd_LBB57_67
ac97snd_LBB57_51:
        mov esi, dword[tracks]
        test esi, esi
        je ac97snd_LBB57_67
        cmp dword[mode], 0
        je ac97snd_LBB57_54
        mov ecx, dword[selected]
        mov qword[rbp - 48], rcx
ac97snd_LBB57_54:
        lea ecx, [rsi - 1]
        cmp eax, 281
        push 1
        pop rax
        cmove ecx, eax
        add ecx, dword[rbp - 48]
        mov eax, ecx
        xor edx, edx
        div esi
        mov edi, edx
        mov qword[rbp - 48], rdi
        jmp ac97snd_LBB57_66
ac97snd_LBB57_55:
        call open_file_dialog
        jmp ac97snd_LBB57_67
ac97snd_LBB57_56:
        add rdi, -17
        jmp ac97snd_LBB57_63
ac97snd_LBB57_57:
        cmp dword[mode], 0
        jne ac97snd_LBB57_59
        cmp dword[tracks], 0
        jne ac97snd_LBB57_65
ac97snd_LBB57_59:
        push 9
        pop rdi
        call command
        jmp ac97snd_LBB57_67
ac97snd_LBB57_60:
        inc rdi
        jmp ac97snd_LBB57_63
ac97snd_LBB57_61:
        add rdi, 17
        jmp ac97snd_LBB57_63
ac97snd_LBB57_62:
        dec rdi
ac97snd_LBB57_63:
        call listplay_cursor
        mov qword[rbp - 48], rax
        jmp ac97snd_LBB57_67
ac97snd_LBB57_64:
        cmp dword[tracks], 0
        je ac97snd_LBB57_67
ac97snd_LBB57_65:
        mov rdi, qword[rbp - 48]
ac97snd_LBB57_66:
        call start_track
ac97snd_LBB57_67:
        test r12b, 2
        je ac97snd_LBB57_77
        call click_event
        movzx ecx, ax
        lea edx, [rcx - 8]
        cmp edx, 464
        setae sil
        lea edi, [rax - 524288]
        cmp edi, 20054016
        setae dil
        or dil, sil
        jne ac97snd_LBB57_72
        shr eax, 16
        add eax, -8
        xor edx, edx
        mov cx, 18
        div cx
        movzx r14d, ax
        add r14d, dword[rbp - 64]
        cmp r14d, dword[tracks]
        jae ac97snd_LBB57_77
        mov edi, r14d
        call start_track
        mov eax, r14d
ac97snd_LBB57_71:
        mov qword[rbp - 48], rax
        jmp ac97snd_LBB57_77
ac97snd_LBB57_72:
        add eax, -22085632
        cmp eax, 1376255
        ja ac97snd_LBB57_77
        cmp edx, 93
        ja ac97snd_LBB57_75
        call open_file_dialog
        jmp ac97snd_LBB57_77
ac97snd_LBB57_75:
        lea eax, [rcx - 110]
        cmp eax, 61
        ja ac97snd_LBB57_79
        call close_track
        and qword[message], 0
ac97snd_LBB57_77:
        test r12b, 8
        mov r12, qword[rbp - 48]
        je ac97snd_LBB57_20
        mov ebx, r12d
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        sub rbx, rax
        mov rdi, rbx
        call listplay_cursor
        mov r12d, eax
        jmp ac97snd_LBB57_20
ac97snd_LBB57_79:
        lea eax, [rcx - 180]
        mov edi, dword[rbp - 48]
        cmp eax, 41
        ja ac97snd_LBB57_81
        dec rdi
        jmp ac97snd_LBB57_83
ac97snd_LBB57_81:
        add ecx, -230
        cmp ecx, 41
        ja ac97snd_LBB57_77
        inc rdi
ac97snd_LBB57_83:
        call listplay_cursor
        jmp ac97snd_LBB57_71
ac97snd_LBB57_84:
        cmp byte[hidden], 0
        jne ac97snd_LBB57_86
        lea rdi, [ac97snd_L_str_17]
        mov esi, 128
        mov edx, 168
        call open_window
        test eax, eax
        je ac97snd_LBB57_173
ac97snd_LBB57_86:
        mov rdi, rbx
        xor esi, esi
        call load_playlist
        cmp byte[hidden], 1
        jne ac97snd_LBB57_92
        mov ecx, dword[mode]
        push 15
        pop rbx
        push 1
        pop r14
ac97snd_LBB57_88:
        test ecx, ecx
        je ac97snd_LBB57_91
        call pump_playback
        xor ecx, ecx
        cmp dword[mode], 0
        je ac97snd_LBB57_88
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[mode]
        test rax, rax
        jns ac97snd_LBB57_88
ac97snd_LBB57_91:
        call close_track
        cmp qword[message], 0
        setne al
        cmp dword[tracks], 0
        sete cl
        or cl, al
        movzx r15d, cl
        jmp ac97snd_LBB57_173
ac97snd_LBB57_92:
        call draw
        push 15
        pop r14
        push 19
        pop r12
ac97snd_LBB57_93:
        call picked_file
        mov rbx, rax
        test rax, rax
        je ac97snd_LBB57_95
        mov rdi, rbx
        xor esi, esi
        call load_playlist
ac97snd_LBB57_95:
        call progress
        mov dword[rbp - 48], eax
        mov eax, dword[mode]
        mov dword[rbp - 64], eax
        mov eax, dword[selected]
        mov dword[rbp - 88], eax
        mov rax, qword[message]
        mov qword[rbp - 104], rax
        mov rsi, qword[playlist_input]
        test rsi, rsi
        mov qword[rbp - 56], rbx
        je ac97snd_LBB57_108
        mov rdi, r12
        lea rdx, [rbp - 80]
        push 12
        pop rcx
        call pipe_io
        cmp rax, -12
        je ac97snd_LBB57_98
        cmp rax, 12
        jne ac97snd_LBB57_112
ac97snd_LBB57_98:
        mov qword[rbp - 96], rax
        cmp rax, 12
        jne ac97snd_LBB57_104
        mov eax, dword[rbp - 80]
        cmp eax, 1
        jne ac97snd_LBB57_102
        mov ecx, dword[rbp - 72]
        push 1
        pop rax
        cmp ecx, dword[playlist_version]
        jne ac97snd_LBB57_102
        mov edi, dword[rbp - 76]
        call start_track
        mov eax, dword[rbp - 80]
ac97snd_LBB57_102:
        cmp eax, 2
        sete al
        mov edi, dword[rbp - 76]
        cmp edi, 10
        setb cl
        and cl, al
        cmp cl, 1
        jne ac97snd_LBB57_104
        call command
ac97snd_LBB57_104:
        cmp byte[playlist_dirty], 1
        jne ac97snd_LBB57_114
        mov eax, dword[tracks]
        mov dword[list_view], eax
        mov ecx, dword[selected]
        mov dword[list_view+4], ecx
        mov ecx, dword[playlist_version]
        mov dword[list_view+8], ecx
        lea r12, [playlist]
        lea rbx, [list_view+12]
        xor r14d, r14d
ac97snd_LBB57_106:
        mov eax, eax
        cmp r14, rax
        jae ac97snd_LBB57_109
        mov rdi, r12
        call name
        mov r13, rax
        mov rdi, rax
        call length
        mov r15d, eax
        cmp eax, 41
        push 41
        pop rax
        cmovae r15d, eax
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        call memcpy
        mov byte[rbx + r15], 0
        inc r14
        mov eax, dword[tracks]
        add rbx, 42
        add r12, 4096
        jmp ac97snd_LBB57_106
ac97snd_LBB57_108:
        xor ebx, ebx
        jmp ac97snd_LBB57_115
ac97snd_LBB57_109:
        mov rsi, qword[playlist_output]
        push 20
        pop rdi
        lea rdx, [list_view]
        mov ecx, 4044
        call pipe_io
        cmp rax, -12
        push 15
        pop r14
        push 19
        pop r12
        je ac97snd_LBB57_114
        cmp rax, 4044
        jne ac97snd_LBB57_113
        mov byte[playlist_dirty], 0
        jmp ac97snd_LBB57_114
ac97snd_LBB57_112:
        call close_playlist_window
        mov bl, 1
        jmp ac97snd_LBB57_115
ac97snd_LBB57_113:
        call close_playlist_window
ac97snd_LBB57_114:
        cmp qword[rbp - 96], 12
        sete al
        cmp qword[playlist_input], 0
        sete bl
        or bl, al
ac97snd_LBB57_115:
        call pump_playback
        call progress
        cmp eax, dword[rbp - 48]
        jne ac97snd_LBB57_119
        mov eax, dword[rbp - 64]
        cmp dword[mode], eax
        jne ac97snd_LBB57_119
        mov eax, dword[rbp - 88]
        cmp dword[selected], eax
        jne ac97snd_LBB57_119
        mov rax, qword[rbp - 104]
        xor rax, qword[message]
        or qword[rbp - 56], rax
        setne al
        or al, bl
        test al, 1
        je ac97snd_LBB57_120
ac97snd_LBB57_119:
        call draw
ac97snd_LBB57_120:
        call picker_process
        mov rcx, qword[playlist_input]
        xor edx, edx
        test rcx, rcx
        setne dl
        mov esi, edx
        shl esi, 7
        xor edi, edi
        test rax, rax
        setne dil
        shl edi, 8
        add esi, edi
        add esi, 19
        mov edi, dword[mode]
        and edi, -3
        cmp edi, 1
        sete dil
        and dl, byte[playlist_dirty]
        or dl, dil
        movzx edx, dl
        dec rdx
        or rdx, 1
        mov rdi, r14
        mov r8, rax
        call native_call
        mov r15, rax
        mov rax, -9223372036854775792
        test r15, rax
        jne ac97snd_LBB57_170
        test r15b, 1
        je ac97snd_LBB57_154
        call key_event
        shr rax, 8
        cmp eax, 19
        je ac97snd_LBB57_165
        cmp eax, 25
        je ac97snd_LBB57_164
        cmp eax, 28
        je ac97snd_LBB57_142
        cmp eax, 44
        je ac97snd_LBB57_143
        cmp eax, 45
        je ac97snd_LBB57_142
        cmp eax, 46
        je ac97snd_LBB57_151
        cmp eax, 47
        je ac97snd_LBB57_144
        cmp eax, 48
        je ac97snd_LBB57_145
        cmp eax, 61
        je ac97snd_LBB57_149
        cmp eax, 81
        je ac97snd_LBB57_140
        cmp eax, 83
        je ac97snd_LBB57_141
        cmp eax, 327
        je ac97snd_LBB57_147
        cmp eax, 329
        je ac97snd_LBB57_150
        cmp eax, 335
        je ac97snd_LBB57_146
        cmp eax, 337
        je ac97snd_LBB57_140
        cmp eax, 339
        je ac97snd_LBB57_141
        cmp eax, 1
        je ac97snd_LBB57_170
        mov edi, eax
        call media_action
        mov edi, eax
        jmp ac97snd_LBB57_153
ac97snd_LBB57_140:
        push 8
        jmp ac97snd_LBB57_152
ac97snd_LBB57_141:
        push 7
        jmp ac97snd_LBB57_152
ac97snd_LBB57_142:
        xor edi, edi
        jmp ac97snd_LBB57_153
ac97snd_LBB57_143:
        push 3
        jmp ac97snd_LBB57_152
ac97snd_LBB57_144:
        push 2
        jmp ac97snd_LBB57_152
ac97snd_LBB57_145:
        push 4
        jmp ac97snd_LBB57_152
ac97snd_LBB57_146:
        mov edi, 1000
        jmp ac97snd_LBB57_148
ac97snd_LBB57_147:
        xor edi, edi
ac97snd_LBB57_148:
        call seek_track
        jmp ac97snd_LBB57_154
ac97snd_LBB57_149:
        call open_file_dialog
        jmp ac97snd_LBB57_154
ac97snd_LBB57_150:
        push 6
        jmp ac97snd_LBB57_152
ac97snd_LBB57_151:
        push 1
ac97snd_LBB57_152:
        pop rdi
ac97snd_LBB57_153:
        call command
ac97snd_LBB57_154:
        test r15b, 2
        je ac97snd_LBB57_168
        call click_event
        movzx edx, ax
        lea ecx, [rax - 524288]
        cmp ecx, 1441792
        setb sil
        lea ecx, [rdx - 8]
        cmp ecx, 462
        setb dil
        and dil, sil
        cmp dil, 1
        jne ac97snd_LBB57_157
        mov eax, ecx
        xor edx, edx
        mov cx, 66
        div cx
        movzx edi, ax
        call command
        jmp ac97snd_LBB57_168
ac97snd_LBB57_157:
        cmp ecx, 462
        setb sil
        lea edi, [rax - 2490368]
        cmp edi, 786432
        setb dil
        and dil, sil
        cmp dil, 1
        jne ac97snd_LBB57_159
        imul eax, edx, 1000
        add eax, -8000
        xor edx, edx
        mov ecx, 462
        div ecx
        mov edi, eax
        call seek_track
        jmp ac97snd_LBB57_168
ac97snd_LBB57_159:
        add eax, -6553600
        cmp eax, 1376255
        ja ac97snd_LBB57_168
        cmp ecx, 107
        ja ac97snd_LBB57_162
        call open_file_dialog
        jmp ac97snd_LBB57_168
ac97snd_LBB57_162:
        lea eax, [rdx - 125]
        cmp eax, 141
        ja ac97snd_LBB57_166
        call toggle_playlist_window
        jmp ac97snd_LBB57_168
ac97snd_LBB57_164:
        call toggle_playlist_window
        jmp ac97snd_LBB57_154
ac97snd_LBB57_165:
        xor eax, eax
        cmp dword[repeat_playlist], 0
        sete al
        mov dword[repeat_playlist], eax
        jmp ac97snd_LBB57_154
ac97snd_LBB57_166:
        add edx, -276
        cmp edx, 131
        ja ac97snd_LBB57_168
        xor eax, eax
        cmp dword[repeat_playlist], 0
        sete al
        mov dword[repeat_playlist], eax
ac97snd_LBB57_168:
        test r15b, 3
        je ac97snd_LBB57_93
        call draw
        jmp ac97snd_LBB57_93
ac97snd_LBB57_170:
        call close_playlist_window
ac97snd_LBB57_171:
        call close_track
ac97snd_LBB57_172:
        xor r15d, r15d
ac97snd_LBB57_173:
        mov eax, r15d
        add rsp, 4168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB57_174:
        add rbx, 11
        mov qword[rbp - 80], rbx
        push 13
        pop rdi
        push 82
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r15
        test rax, rax
        jne ac97snd_LBB57_173
        lea rdi, [rbp - 80]
        call read_handle
        mov qword[rbp - 48], rax
        test rax, rax
        je ac97snd_LBB57_173
        mov rax, qword[rbp - 80]
        lea rcx, [rax + 1]
        mov qword[rbp - 80], rcx
        cmp byte[rax], 32
        jne ac97snd_LBB57_173
        lea rdi, [rbp - 80]
        call read_handle
        test rax, rax
        je ac97snd_LBB57_173
        mov rcx, qword[rbp - 80]
        cmp byte[rcx], 0
        jne ac97snd_LBB57_173
        mov qword[rbp - 64], rax
        push 100
        pop rbx
        push 19
        pop r12
        push 15
        pop r14
        push 1
        pop r13
ac97snd_LBB57_180:
        sub ebx, 1
        jb ac97snd_LBB57_173
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        lea rdx, [list_view]
        mov ecx, 4044
        call pipe_io
        cmp rax, -12
        je ac97snd_LBB57_183
        cmp rax, -3
        jne ac97snd_LBB57_188
ac97snd_LBB57_183:
        mov rdi, r14
        xor esi, esi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp ac97snd_LBB57_180
ac97snd_LBB57_184:
        add rbx, 2
ac97snd_LBB57_185:
        movzx eax, byte[rbx]
        cmp eax, 32
        je ac97snd_LBB57_187
        cmp eax, 9
        jne ac97snd_LBB57_11
ac97snd_LBB57_187:
        inc rbx
        jmp ac97snd_LBB57_185
ac97snd_LBB57_188:
        cmp rax, 4044
        jne ac97snd_LBB57_173
        call valid_snapshot
        test eax, eax
        je ac97snd_LBB57_173
        lea rdi, [ac97snd_L_str_18]
        mov esi, 360
        mov edx, 326
        call open_window
        test eax, eax
        je ac97snd_LBB57_173
        push 13
        pop rdi
        push 82
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne ac97snd_LBB57_173
        mov edi, dword[list_view+4]
        call list_cursor
        lea rcx, [rbp - 4208]
        and dword[rcx + 8], 0
        mov qword[rbp - 56], rax
        and qword[rcx], 0
        mov qword[rbp - 88], 0
ac97snd_LBB57_193:
        mov rax, qword[rbp - 88]
        mov rbx, qword[rbp - 56]
        cmp ebx, eax
        cmovb eax, ebx
        lea ecx, [rax + 19]
        lea r14d, [rbx - 18]
        cmp ebx, ecx
        cmovb r14d, eax
        xor edi, edi
        xor esi, esi
        mov edx, 480
        mov ecx, 360
        mov r8d, 1582386
        call box
        mov eax, ebx
        imul rcx, r14, 42
        lea rdx, [list_view]
        lea r15, [rcx + rdx]
        add r15, 12
        mov qword[rbp - 88], r14
        sub r14, rax
        push 9
        pop rax
        mov r12d, eax
        xor r13d, r13d
ac97snd_LBB57_194:
        cmp r13, 19
        je ac97snd_LBB57_197
        mov rax, qword[rbp - 88]
        lea rbx, [rax + r13]
        mov eax, dword[list_view]
        cmp rbx, rax
        jae ac97snd_LBB57_198
        mov rax, r14
        add rax, r13
        mov r8d, 2505548
        mov eax, 3561074
        cmove r8d, eax
        lea esi, [r12 - 1]
        push 8
        pop rdi
        mov edx, 464
        push 17
        pop rcx
        call box
        mov eax, dword[list_view+4]
        cmp rbx, rax
        mov edx, 15330802
        mov eax, 10551200
        cmove edx, eax
        push 16
        pop rdi
        mov esi, r12d
        mov rcx, r15
        call draw_text
        inc r13
        add r12d, 18
        add r15, 42
        jmp ac97snd_LBB57_194
ac97snd_LBB57_197:
        mov eax, dword[list_view]
ac97snd_LBB57_198:
        lea r14, [rbp - 4208]
        push -1
        pop r13
        test eax, eax
        jne ac97snd_LBB57_200
        push 16
        pop rdi
        push 9
        pop rsi
        mov edx, 11320525
        lea rcx, [ac97snd_L_str_19]
        call draw_text
ac97snd_LBB57_200:
        mov edi, 480
        mov esi, 360
        call present
ac97snd_LBB57_201:
        cmp dword[rbp - 4208], 0
        mov rdx, r13
        je ac97snd_LBB57_206
        push 20
        pop rdi
        mov rsi, qword[rbp - 64]
        mov rdx, r14
        push 12
        pop rcx
        call pipe_io
        cmp rax, 12
        je ac97snd_LBB57_205
        cmp rax, -12
        jne ac97snd_LBB57_172
        xor eax, eax
        cmp dword[rbp - 4208], 1
        setae al
        lea rdx, [rax + 2*rax]
        dec rdx
        jmp ac97snd_LBB57_206
ac97snd_LBB57_205:
        and dword[rbp - 4208], 0
        mov rdx, r13
ac97snd_LBB57_206:
        mov esi, 155
        push 15
        pop rdi
        mov rcx, qword[rbp - 48]
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        jne ac97snd_LBB57_172
        push 19
        pop rdi
        mov rsi, qword[rbp - 48]
        lea rdx, [list_view]
        mov ecx, 4044
        call pipe_io
        cmp rax, 4044
        jne ac97snd_LBB57_210
        mov rbx, rax
        call valid_snapshot
        test eax, eax
        je ac97snd_LBB57_172
        mov edi, dword[list_view+4]
        call list_cursor
        mov qword[rbp - 56], rax
        jmp ac97snd_LBB57_211
ac97snd_LBB57_210:
        mov rbx, rax
        cmp rax, -12
        jne ac97snd_LBB57_172
ac97snd_LBB57_211:
        test r12b, 1
        je ac97snd_LBB57_244
        call key_event
        mov r15, rax
        shr r15d, 8
        mov edi, r15d
        call media_action
        mov edx, eax
        cmp r15d, 28
        je ac97snd_LBB57_236
        cmp r15d, 44
        je ac97snd_LBB57_230
        cmp r15d, 45
        je ac97snd_LBB57_234
        cmp r15d, 46
        je ac97snd_LBB57_235
        cmp r15d, 47
        je ac97snd_LBB57_233
        cmp r15d, 48
        je ac97snd_LBB57_241
        cmp r15d, 81
        je ac97snd_LBB57_228
        cmp r15d, 83
        je ac97snd_LBB57_229
        cmp r15d, 327
        je ac97snd_LBB57_231
        mov edi, dword[rbp - 56]
        cmp r15d, 328
        je ac97snd_LBB57_232
        cmp r15d, 335
        je ac97snd_LBB57_237
        cmp r15d, 336
        je ac97snd_LBB57_238
        cmp r15d, 337
        je ac97snd_LBB57_228
        cmp r15d, 339
        je ac97snd_LBB57_229
        cmp r15d, 1
        je ac97snd_LBB57_172
        cmp r15d, 25
        je ac97snd_LBB57_172
        jmp ac97snd_LBB57_240
ac97snd_LBB57_228:
        push 8
        jmp ac97snd_LBB57_242
ac97snd_LBB57_229:
        push 7
        jmp ac97snd_LBB57_242
ac97snd_LBB57_230:
        push 3
        jmp ac97snd_LBB57_242
ac97snd_LBB57_231:
        push 6
        jmp ac97snd_LBB57_242
ac97snd_LBB57_232:
        dec rdi
        jmp ac97snd_LBB57_239
ac97snd_LBB57_233:
        push 2
        jmp ac97snd_LBB57_242
ac97snd_LBB57_234:
        xor edx, edx
        jmp ac97snd_LBB57_243
ac97snd_LBB57_235:
        push 1
        jmp ac97snd_LBB57_242
ac97snd_LBB57_236:
        mov eax, dword[list_view+8]
        mov dword[rbp - 4208], 1
        mov rcx, qword[rbp - 56]
        mov dword[rbp - 4204], ecx
        mov dword[rbp - 4200], eax
        jmp ac97snd_LBB57_240
ac97snd_LBB57_237:
        push 5
        jmp ac97snd_LBB57_242
ac97snd_LBB57_238:
        inc rdi
ac97snd_LBB57_239:
        mov r15d, edx
        call list_cursor
        mov edx, r15d
        mov qword[rbp - 56], rax
ac97snd_LBB57_240:
        cmp edx, 9
        jbe ac97snd_LBB57_243
        jmp ac97snd_LBB57_244
ac97snd_LBB57_241:
        push 4
ac97snd_LBB57_242:
        pop rdx
ac97snd_LBB57_243:
        mov dword[rbp - 4208], 2
        mov dword[rbp - 4204], edx
        and dword[rbp - 4200], 0
ac97snd_LBB57_244:
        test r12b, 2
        jne ac97snd_LBB57_248
ac97snd_LBB57_245:
        test r12b, 8
        jne ac97snd_LBB57_252
        test r12, r12
        jne ac97snd_LBB57_193
        cmp rbx, 4044
        je ac97snd_LBB57_193
        jmp ac97snd_LBB57_201
ac97snd_LBB57_248:
        call click_event
        lea ecx, [rax - 524288]
        cmp ecx, 22413311
        ja ac97snd_LBB57_245
        mov ecx, eax
        and ecx, 65528
        add ecx, -8
        cmp ecx, 463
        ja ac97snd_LBB57_245
        shr eax, 16
        add eax, -8
        xor edx, edx
        mov cx, 18
        div cx
        movzx eax, ax
        add eax, dword[rbp - 88]
        cmp eax, dword[list_view]
        jae ac97snd_LBB57_245
        mov ecx, dword[list_view+8]
        mov dword[rbp - 4208], 1
        mov dword[rbp - 4204], eax
        mov dword[rbp - 4200], ecx
        mov qword[rbp - 56], rax
        jmp ac97snd_LBB57_245
ac97snd_LBB57_252:
        mov r14d, dword[rbp - 56]
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        sub r14, rax
        mov rdi, r14
        call list_cursor
        mov qword[rbp - 56], rax
        jmp ac97snd_LBB57_193
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
ac97snd_LBB58_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne ac97snd_LBB58_1
        pop rbp
        ret
open_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14d, esi
        mov r12, rdi
        call length
        mov ecx, eax
        xor r15d, r15d
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        jne ac97snd_LBB59_3
        shl r14d, 16
        or r14d, 480
        shl ebx, 16
        or ebx, 184
        xor r15d, r15d
        push 13
        pop rdi
        push 31
        pop rsi
        mov rdx, r14
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne ac97snd_LBB59_3
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor r15d, r15d
        test rax, rax
        sete r15b
ac97snd_LBB59_3:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
load_playlist:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4136
        mov r15d, esi
        mov rbx, rdi
        call close_track
        and dword[selected], 0
        and dword[tracks], 0
        inc dword[playlist_version]
        mov byte[playlist_dirty], 1
        and qword[message], 0
        test rbx, rbx
        je ac97snd_LBB60_36
        cmp byte[rbx], 0
        je ac97snd_LBB60_36
        lea rsi, [ac97snd_L_str_35]
        mov rdi, rbx
        call extension
        test eax, eax
        je ac97snd_LBB60_6
        test r15d, r15d
        setne byte[rbp - 41]
        mov r14b, 1
        jmp ac97snd_LBB60_4
ac97snd_LBB60_6:
        lea rsi, [ac97snd_L_str_36]
        mov rdi, rbx
        call extension
        mov r14d, eax
        test r15d, r15d
        setne al
        mov byte[rbp - 41], al
        or al, r14b
        test al, 1
        je ac97snd_LBB60_7
ac97snd_LBB60_4:
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 64], rax
        test rax, rax
        js ac97snd_LBB60_5
        mov qword[rbp - 56], rbx
        xor r14b, 1
        and r14b, byte[rbp - 41]
        movzx eax, r14b
        mov dword[rbp - 48], eax
        mov r15b, 1
        mov eax, dword[tracks]
        lea r13, [input]
        xor r12d, r12d
        xor r14d, r14d
ac97snd_LBB60_11:
        cmp eax, 95
        ja ac97snd_LBB60_27
        mov ecx, 16384
        push 5
        pop rdi
        mov rsi, qword[rbp - 64]
        mov rdx, r13
        xor r8d, r8d
        call native_call
        mov r14, rax
        test rax, rax
        jle ac97snd_LBB60_27
        cmp r14, 3
        setae al
        and r15b, al
        cmp byte[input], -17
        sete al
        and al, r15b
        cmp byte[input+1], -69
        sete cl
        cmp byte[input+2], -65
        sete dl
        and dl, cl
        and dl, al
        mov eax, dword[rbp - 48]
        mov ecx, 0
        cmovne eax, ecx
        mov dword[rbp - 48], eax
        movzx eax, dl
        lea rbx, [rax + 2*rax]
        mov qword[rbp - 72], r14
        mov r14d, r14d
ac97snd_LBB60_14:
        mov eax, dword[tracks]
        xor r15d, r15d
        cmp eax, 95
        ja ac97snd_LBB60_15
        cmp rbx, r14
        jae ac97snd_LBB60_15
        movzx eax, byte[rbx + r13]
        cmp eax, 13
        je ac97snd_LBB60_19
        cmp eax, 10
        jne ac97snd_LBB60_23
ac97snd_LBB60_19:
        cmp byte[rbp - 41], 0
        je ac97snd_LBB60_21
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 4176]
        mov edx, r12d
        mov ecx, dword[rbp - 48]
        call add_listplay_track
        xor r15d, r15d
        jmp ac97snd_LBB60_26
ac97snd_LBB60_21:
        xor r15d, r15d
        cmp r12d, 4095
        ja ac97snd_LBB60_26
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 4176]
        mov edx, r12d
        call add_track
        jmp ac97snd_LBB60_26
ac97snd_LBB60_23:
        cmp r12d, 4095
        ja ac97snd_LBB60_25
        mov ecx, r12d
        inc r12d
        mov byte[rbp + rcx - 4176], al
ac97snd_LBB60_25:
        mov r15d, r12d
ac97snd_LBB60_26:
        inc rbx
        mov r12d, r15d
        jmp ac97snd_LBB60_14
ac97snd_LBB60_15:
        mov r14, qword[rbp - 72]
        jmp ac97snd_LBB60_11
ac97snd_LBB60_27:
        push 6
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r14, r14
        js ac97snd_LBB60_34
        cmp byte[rbp - 41], 0
        je ac97snd_LBB60_29
        lea rsi, [rbp - 4176]
        mov rdi, qword[rbp - 56]
        mov edx, r12d
        mov ecx, dword[rbp - 48]
        call add_listplay_track
        cmp dword[tracks], 0
        je ac97snd_LBB60_33
        jmp ac97snd_LBB60_36
ac97snd_LBB60_5:
        lea rax, [ac97snd_L_str_37]
        jmp ac97snd_LBB60_35
ac97snd_LBB60_34:
        and dword[tracks], 0
        lea rax, [ac97snd_L_str_38]
        jmp ac97snd_LBB60_35
ac97snd_LBB60_7:
        mov rdi, rbx
        call length
        cmp eax, 4095
        ja ac97snd_LBB60_33
        inc eax
        lea rdi, [playlist]
        mov rsi, rbx
        mov rdx, rax
        call memcpy
        mov dword[tracks], 1
        jmp ac97snd_LBB60_9
ac97snd_LBB60_29:
        cmp r12d, 4095
        ja ac97snd_LBB60_31
        lea rsi, [rbp - 4176]
        mov rdi, qword[rbp - 56]
        mov edx, r12d
        call add_track
ac97snd_LBB60_31:
        cmp dword[tracks], 0
        je ac97snd_LBB60_33
ac97snd_LBB60_9:
        xor edi, edi
        add rsp, 4136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp start_track
ac97snd_LBB60_33:
        lea rax, [ac97snd_L_str_39]
ac97snd_LBB60_35:
        mov qword[message], rax
ac97snd_LBB60_36:
        add rsp, 4136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ac97snd_LCPI61_0:
        dd 0x47000000
ac97snd_LCPI61_1:
        dd 0x46fffe00
ac97snd_LCPI61_2:
        dd 0xc7000000
pump_playback:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov eax, dword[mode]
        and eax, -3
        cmp eax, 1
        jne ac97snd_LBB61_10
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je ac97snd_LBB61_10
        test rax, rax
        js ac97snd_LBB61_7
        cmp dword[mode], 3
        jne ac97snd_LBB61_9
        test rax, rax
        jne ac97snd_LBB61_10
        cmp byte[hidden], 1
        jne ac97snd_LBB61_17
ac97snd_LBB61_6:
        and dword[mode], 0
        jmp ac97snd_LBB61_10
ac97snd_LBB61_7:
        call close_track
        lea rax, [ac97snd_L_str_40]
ac97snd_LBB61_8:
        mov qword[message], rax
        jmp ac97snd_LBB61_10
ac97snd_LBB61_9:
        cmp rax, 1
        jbe ac97snd_LBB61_11
ac97snd_LBB61_10:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB61_11:
        mov rdi, qword[module]
        xor ecx, ecx
        mov esi, dword[output_total]
        test rdi, rdi
        je ac97snd_LBB61_21
        test esi, esi
        jne ac97snd_LBB61_23
        xor esi, esi
        cmp byte[rdi + 609], 0
        jne ac97snd_LBB61_23
        lea rbx, [xm_samples]
        mov rsi, rbx
        mov edx, 1024
        call xm_generate_samples
        xor eax, eax
        movss xmm0, dword[ac97snd_LCPI61_0]
        movss xmm1, dword[ac97snd_LCPI61_1]
        movss xmm2, dword[ac97snd_LCPI61_2]
        lea rcx, [output]
ac97snd_LBB61_15:
        cmp rax, 4096
        je ac97snd_LBB61_22
        movss xmm3, dword[rbx]
        mulss xmm3, xmm0
        movaps xmm4, xmm1
        minss xmm4, xmm3
        movaps xmm3, xmm2
        maxss xmm3, xmm4
        cvttss2si edx, xmm3
        mov word[rax + rcx], dx
        add rax, 2
        add rbx, 4
        jmp ac97snd_LBB61_15
ac97snd_LBB61_17:
        mov edi, dword[selected]
        inc edi
        cmp edi, dword[tracks]
        jb ac97snd_LBB61_20
        cmp dword[repeat_playlist], 0
        je ac97snd_LBB61_6
        xor edi, edi
ac97snd_LBB61_20:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp start_track
ac97snd_LBB61_21:
        mov al, 1
        mov dword[rbp - 48], eax
        xor edi, edi
        jmp ac97snd_LBB61_24
ac97snd_LBB61_22:
        mov dword[output_total], 1024
        mov esi, 1024
        mov rdi, qword[module]
        xor ecx, ecx
ac97snd_LBB61_23:
        cmp byte[rdi + 609], 0
        sete al
        mov dword[rbp - 48], eax
ac97snd_LBB61_24:
        lea r12, [decoded]
ac97snd_LBB61_25:
        test rdi, rdi
        jne ac97snd_LBB61_74
        cmp esi, 1018
        ja ac97snd_LBB61_74
        cmp ecx, 15
        ja ac97snd_LBB61_74
        mov qword[rbp - 104], rcx
        mov ecx, dword[decoded_position]
        mov edx, dword[decoded_total]
        cmp ecx, edx
        jne ac97snd_LBB61_60
        and dword[decoded_total], 0
        and dword[decoded_position], 0
        mov eax, dword[input_end]
        mov esi, dword[input_start]
        mov r13d, eax
        sub r13d, esi
        cmp r13d, 8191
        ja ac97snd_LBB61_36
        mov r15d, r13d
        test esi, esi
        je ac97snd_LBB61_32
        lea rdi, [input]
        add rsi, rdi
        mov rdx, r15
        call memmove
ac97snd_LBB61_32:
        and dword[input_start], 0
        mov rax, qword[data_end]
        mov rdi, qword[stream_pos]
        add rdi, r15
        mov ecx, 16384
        sub ecx, r13d
        mov r12, rax
        sub r12, rdi
        cmp r12, rcx
        cmovae r12, rcx
        xor esi, esi
        cmp rax, rdi
        je ac97snd_LBB61_35
        lea rax, [input]
        add r15, rax
        mov rsi, r15
        mov edx, r12d
        call read_at
        test eax, eax
        je ac97snd_LBB61_79
        mov esi, dword[input_start]
ac97snd_LBB61_35:
        mov eax, r13d
        add eax, r12d
        mov dword[input_end], eax
        mov r13d, eax
        sub r13d, esi
        lea r12, [decoded]
ac97snd_LBB61_36:
        cmp eax, esi
        je ac97snd_LBB61_73
        cmp dword[track_format], 2
        mov ecx, esi
        jne ac97snd_LBB61_45
        mov r8d, dword[wave_channels]
        mov r9d, dword[wave_bits]
        mov r10d, r9d
        shr r10d, 3
        mov edi, r10d
        imul edi, r8d
        mov eax, r13d
        xor edx, edx
        div edi
        mov edx, 1152
        cmp eax, edx
        cmovae eax, edx
        cmp edi, r13d
        ja ac97snd_LBB61_79
        lea rdx, [input]
        add rcx, rdx
        mov edx, eax
        imul edx, r8d
        lea r12, [decoded]
        mov r11, r12
        xor ebx, ebx
ac97snd_LBB61_40:
        cmp rbx, rdx
        jae ac97snd_LBB61_56
        cmp r9d, 16
        jne ac97snd_LBB61_43
        movzx r14d, word[rcx]
        jmp ac97snd_LBB61_44
ac97snd_LBB61_43:
        movzx r14d, byte[rcx]
        shl r14d, 8
        xor r14d, 32768
ac97snd_LBB61_44:
        mov word[r11], r14w
        add rcx, r10
        inc rbx
        add r11, 2
        jmp ac97snd_LBB61_40
ac97snd_LBB61_45:
        xorps xmm0, xmm0
        movaps dqword[rbp - 96], xmm0
        and qword[rbp - 80], 0
        lea rax, [input]
        add rcx, rax
        lea rdi, [decoder]
        mov rsi, rcx
        mov edx, r13d
        mov rcx, r12
        lea r8, [rbp - 96]
        call mp3dec_decode_frame
        movsxd rsi, dword[rbp - 96]
        mov ecx, r13d
        test rsi, rsi
        jle ac97snd_LBB61_57
        cmp esi, r13d
        ja ac97snd_LBB61_57
        mov rdx, qword[stream_pos]
        test eax, eax
        jne ac97snd_LBB61_50
        cmp esi, r13d
        jne ac97snd_LBB61_50
        mov rdi, qword[data_end]
        sub rdi, rdx
        cmp rdi, rcx
        ja ac97snd_LBB61_58
ac97snd_LBB61_50:
        add dword[input_start], esi
        add rdx, rsi
        mov qword[stream_pos], rdx
        test eax, eax
        je ac97snd_LBB61_59
        mov ecx, dword[rbp - 84]
        lea edx, [rcx - 48001]
        cmp edx, -40001
        jb ac97snd_LBB61_79
        mov edx, dword[rbp - 88]
        lea esi, [rdx - 3]
        cmp esi, -2
        jb ac97snd_LBB61_79
        cmp dword[rate], ecx
        je ac97snd_LBB61_55
        mov byte[have_last], 0
        mov dword[rate], ecx
ac97snd_LBB61_55:
        mov dword[decoded_channels], edx
        mov dword[decoded_total], eax
        jmp ac97snd_LBB61_59
ac97snd_LBB61_56:
        mov dword[decoded_channels], r8d
        mov dword[decoded_total], eax
        imul edi, eax
        add esi, edi
        mov dword[input_start], esi
        add qword[stream_pos], rdi
        jmp ac97snd_LBB61_59
ac97snd_LBB61_57:
        mov rdi, qword[data_end]
        mov rdx, qword[stream_pos]
        sub rdi, rdx
ac97snd_LBB61_58:
        lea eax, [r13 - 6916]
        cmp rdi, rcx
        cmove eax, r13d
        add dword[input_start], eax
        add rax, rdx
        mov qword[stream_pos], rax
ac97snd_LBB61_59:
        mov edx, dword[decoded_total]
        mov ecx, dword[decoded_position]
ac97snd_LBB61_60:
        mov al, byte[have_last]
        mov r14d, dword[phase]
        mov ebx, dword[last_left]
        mov r15d, dword[last_right]
        mov r13d, dword[decoded_channels]
        mov esi, dword[rate]
        mov dword[rbp - 56], esi
        mov ecx, ecx
        mov edx, edx
        mov qword[rbp - 112], rdx
        mov dword[rbp - 60], r13d
ac97snd_LBB61_61:
        mov esi, dword[output_total]
        cmp rcx, qword[rbp - 112]
        jae ac97snd_LBB61_72
        cmp esi, 1018
        ja ac97snd_LBB61_72
        lea rdx, [rcx + 1]
        imul ecx, r13d
        mov qword[rbp - 120], rdx
        mov dword[decoded_position], edx
        movsx edx, word[r12 + 2*rcx]
        mov dword[rbp - 52], edx
        mov dword[rbp - 44], edx
        cmp r13d, 2
        jne ac97snd_LBB61_65
        mov ecx, ecx
        movsx ecx, word[r12 + 2*rcx + 2]
        mov dword[rbp - 44], ecx
ac97snd_LBB61_65:
        test al, 1
        je ac97snd_LBB61_69
        mov eax, dword[rbp - 52]
        sub eax, ebx
        movsxd r13, eax
        mov eax, dword[rbp - 44]
        sub eax, r15d
        movsxd r12, eax
ac97snd_LBB61_67:
        cmp r14d, 48000
        ja ac97snd_LBB61_70
        mov ecx, r14d
        mov rax, rcx
        imul rax, r13
        cqo
        mov esi, 48000
        idiv rsi
        lea edi, [rax + rbx]
        imul rcx, r12
        mov rax, rcx
        cqo
        idiv rsi
        lea esi, [rax + r15]
        call emit_sample
        add r14d, dword[rbp - 56]
        mov dword[phase], r14d
        jmp ac97snd_LBB61_67
ac97snd_LBB61_69:
        mov ebx, dword[rbp - 52]
        mov edi, ebx
        mov r15d, dword[rbp - 44]
        mov esi, r15d
        call emit_sample
        mov r14d, dword[rbp - 56]
        mov dword[phase], r14d
        mov byte[have_last], 1
        jmp ac97snd_LBB61_71
ac97snd_LBB61_70:
        add r14d, -48000
        mov dword[phase], r14d
        lea r12, [decoded]
        mov r13d, dword[rbp - 60]
        mov ebx, dword[rbp - 52]
        mov r15d, dword[rbp - 44]
ac97snd_LBB61_71:
        mov dword[last_left], ebx
        mov dword[last_right], r15d
        mov al, 1
        mov rcx, qword[rbp - 120]
        jmp ac97snd_LBB61_61
ac97snd_LBB61_72:
        mov rcx, qword[rbp - 104]
        inc ecx
        mov rdi, qword[module]
        jmp ac97snd_LBB61_25
ac97snd_LBB61_73:
        mov esi, dword[output_total]
        mov dword[rbp - 48], 0
ac97snd_LBB61_74:
        test esi, esi
        je ac97snd_LBB61_84
        lea edi, [4*rsi]
        mov r8d, dword[balance]
        test r8, r8
        je ac97snd_LBB61_80
        shr r8d, 31
        add esi, esi
        mov r9d, dword[balance_gain]
        mov r10d, r8d
        add r10d, r10d
        xor r11d, r11d
        lea rcx, [balanced_output]
        lea rbx, [output]
        mov r14d, 32768
ac97snd_LBB61_77:
        cmp r11, rsi
        jae ac97snd_LBB61_81
        lea r15, [r8 + r11]
        lea r12, [r10 + 2*r11]
        movsx eax, word[rbx + r12]
        imul eax, r9d
        cdq
        idiv r14d
        mov word[rcx + r12], ax
        xor r15, 1
        movzx eax, word[rbx + 2*r15]
        mov word[rcx + 2*r15], ax
        add r11, 2
        jmp ac97snd_LBB61_77
ac97snd_LBB61_79:
        call close_track
        lea rax, [ac97snd_L_str_41]
        jmp ac97snd_LBB61_8
ac97snd_LBB61_80:
        lea rcx, [output]
ac97snd_LBB61_81:
        mov ebx, edi
        push 13
        pop rdi
        push 61
        pop rsi
        push 2
        pop r8
        mov rdx, rcx
        mov rcx, rbx
        call native_call
        cmp rax, -12
        je ac97snd_LBB61_10
        cmp rax, rbx
        jne ac97snd_LBB61_88
        and dword[output_total], 0
ac97snd_LBB61_84:
        cmp byte[rbp - 48], 0
        jne ac97snd_LBB61_10
        cmp dword[track_format], 1
        jne ac97snd_LBB61_89
        cmp dword[rate], 0
        jne ac97snd_LBB61_89
        call close_track
        lea rax, [ac97snd_L_str_43]
        jmp ac97snd_LBB61_8
ac97snd_LBB61_88:
        call close_track
        lea rax, [ac97snd_L_str_42]
        jmp ac97snd_LBB61_8
ac97snd_LBB61_89:
        mov dword[mode], 3
        jmp ac97snd_LBB61_10
close_track:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[fd]
        test rsi, rsi
        js ac97snd_LBB62_2
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ac97snd_LBB62_2:
        or qword[fd], -1
        cmp qword[xm_memory], 0
        je ac97snd_LBB62_4
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
ac97snd_LBB62_4:
        and qword[xm_memory], 0
        and qword[module], 0
        and dword[track_format], 0
        and dword[mode], 0
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 480
        mov ecx, 128
        mov r8d, 1582386
        call box
        mov r14, -462
        lea rbx, [draw.controls]
        push 62
        pop r15
        push 22
        pop r12
        push 11
        pop r13
ac97snd_LBB63_1:
        test r14, r14
        je ac97snd_LBB63_2
        lea edi, [r14 + 470]
        push 8
        pop rsi
        mov edx, r15d
        mov ecx, r12d
        mov r8d, 2505548
        call box
        lea edi, [r14 + 476]
        mov esi, r13d
        mov edx, 10551200
        mov rcx, rbx
        call draw_text
        add r14, 66
        add rbx, 7
        jmp ac97snd_LBB63_1
ac97snd_LBB63_2:
        push 8
        pop rbx
        push 38
        pop r14
        push 12
        pop r15
        mov edi, ebx
        mov esi, r14d
        mov edx, 462
        mov ecx, r15d
        mov r8d, 2505548
        call box
        call progress
        imul eax, eax, 462
        mov ecx, 1000
        xor edx, edx
        div ecx
        mov edi, ebx
        mov esi, r14d
        mov edx, eax
        mov ecx, r15d
        mov r8d, 10551200
        call box
        cmp dword[tracks], 0
        je ac97snd_LBB63_4
        mov eax, dword[selected]
        shl rax, 12
        lea rdi, [playlist]
        add rdi, rax
        call name
        push 8
        pop rdi
        push 58
        pop rsi
        mov edx, 15330802
        mov rcx, rax
        call draw_text
ac97snd_LBB63_4:
        mov rcx, qword[message]
        test rcx, rcx
        jne ac97snd_LBB63_10
        mov eax, dword[mode]
        mov ecx, eax
        and ecx, -3
        cmp ecx, 1
        jne ac97snd_LBB63_7
        lea rcx, [ac97snd_L_str_21]
        jmp ac97snd_LBB63_10
ac97snd_LBB63_7:
        cmp eax, 2
        jne ac97snd_LBB63_9
        lea rcx, [ac97snd_L_str_22]
        jmp ac97snd_LBB63_10
ac97snd_LBB63_9:
        cmp dword[tracks], 0
        lea rax, [ac97snd_L_str_45]
        lea rcx, [ac97snd_L_str_44]
        cmove rcx, rax
ac97snd_LBB63_10:
        push 8
        pop r15
        push 78
        pop rsi
        mov edi, r15d
        mov edx, 11320525
        call draw_text
        push 100
        pop rbx
        push 108
        pop rdx
        push 21
        pop r14
        mov edi, r15d
        mov esi, ebx
        mov ecx, r14d
        mov r8d, 2505548
        call box
        lea rcx, [ac97snd_L_str_25]
        push 14
        pop rdi
        push 103
        pop r15
        mov r13d, 15330802
        mov esi, r15d
        mov edx, 15330802
        call draw_text
        push 125
        pop rdi
        mov esi, ebx
        mov edx, 142
        mov ecx, r14d
        mov r8d, 2505548
        call box
        cmp qword[playlist_input], 0
        mov r12d, 10551200
        mov edx, 10551200
        cmove edx, r13d
        lea rcx, [ac97snd_L_str_46]
        mov edi, 132
        mov esi, r15d
        call draw_text
        mov edi, 276
        mov esi, ebx
        mov edx, 132
        mov ecx, r14d
        mov r8d, 2505548
        call box
        cmp dword[repeat_playlist], 0
        cmove r12d, r13d
        lea rcx, [ac97snd_L_str_47]
        mov edi, 283
        mov esi, r15d
        mov edx, r12d
        call draw_text
        mov eax, dword[balance]
        test eax, eax
        je ac97snd_LBB63_14
        mov esi, eax
        neg esi
        cmovs esi, eax
        mov word[rbp - 44], 48
        mov dword[rbp - 48], 808460364
        test eax, eax
        jle ac97snd_LBB63_13
        mov byte[rbp - 48], 82
ac97snd_LBB63_13:
        mov eax, esi
        xor edx, edx
        div ebx
        add al, 48
        lea rcx, [rbp - 48]
        mov byte[rcx + 2], al
        push 10
        pop rdi
        mov eax, esi
        xor edx, edx
        div edi
        mov esi, edx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rcx + 3], dl
        or sil, 48
        mov byte[rcx + 4], sil
        push 103
        pop rsi
        mov edi, 416
        mov edx, 15330802
        jmp ac97snd_LBB63_15
ac97snd_LBB63_14:
        lea rcx, [ac97snd_L_str_48]
        push 103
        pop rsi
        mov edi, 416
        mov edx, 11320525
ac97snd_LBB63_15:
        call draw_text
        mov edi, 480
        mov esi, 128
        call present
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
progress:
        mov rcx, qword[module]
        test rcx, rcx
        je ac97snd_LBB64_4
        push rbp
        mov rbp, rsp
        mov eax, 1000
        cmp byte[rcx + 609], 0
        jne ac97snd_LBB64_3
        movzx eax, word[rcx + 596]
        movzx edx, byte[rcx + rax + 72]
        mov sil, byte[rcx + 599]
        dec sil
        mov rdi, qword[rcx]
        movzx edx, word[rdi + 4*rdx + 2]
        movzx esi, sil
        movzx eax, al
        imul eax, edx
        xor edi, edi
        cmp dx, si
        cmovbe esi, edi
        add esi, eax
        imul eax, esi, 1000
        movzx ecx, word[rcx + 64]
        imul ecx, edx
        xor edx, edx
        div ecx
ac97snd_LBB64_3:
        pop rbp
ac97snd_LBB64_7:
        ret
ac97snd_LBB64_4:
        xor eax, eax
        cmp dword[track_format], 0
        je ac97snd_LBB64_7
        mov rcx, qword[data_end]
        mov rdx, qword[data_begin]
        sub rcx, rdx
        je ac97snd_LBB64_7
        mov rax, qword[stream_pos]
        sub rax, rdx
        imul rax, rax, 1000
        xor edx, edx
        div rcx
        ret
close_playlist_window:
        push rbp
        mov rbp, rsp
        mov rdi, qword[playlist_input]
        call close_pipe
        mov rdi, qword[playlist_output]
        call close_pipe
        and qword[playlist_output], 0
        and qword[playlist_input], 0
        pop rbp
        ret
hdr_valid:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp byte[rdi], -1
        je ac97snd_LBB66_1
ac97snd_LBB66_5:
        pop rbp
        ret
ac97snd_LBB66_1:
        movzx esi, byte[rdi + 1]
        mov ecx, esi
        not ecx
        test cl, -16
        setne cl
        mov edx, esi
        and edx, -2
        cmp edx, 226
        setne dl
        test sil, 6
        je ac97snd_LBB66_5
        and cl, dl
        jne ac97snd_LBB66_5
        movzx ecx, byte[rdi + 2]
        not ecx
        test cl, -16
        je ac97snd_LBB66_5
        xor eax, eax
        test cl, 12
        setne al
        jmp ac97snd_LBB66_5
L3_midside_stereo:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor ecx, ecx
ac97snd_LBB67_1:
        cmp rax, rcx
        je ac97snd_LBB67_3
        movss xmm0, dword[rdi + 4*rcx]
        movss xmm1, dword[rdi + 4*rcx + 2304]
        movaps xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 4*rcx], xmm2
        subss xmm0, xmm1
        movss dword[rdi + 4*rcx + 2304], xmm0
        inc rcx
        jmp ac97snd_LBB67_1
ac97snd_LBB67_3:
        pop rbp
        ret
L3_ldexp_q2:
        push rbp
        mov rbp, rsp
        push 120
        pop rax
        lea rdx, [L3_ldexp_q2.g_expfrac]
ac97snd_LBB68_1:
        cmp edi, 120
        mov esi, eax
        cmovl esi, edi
        mov r8d, esi
        mov ecx, esi
        shr ecx, 2
        mov r9d, 1073741824
        shr r9d, cl
        and r8d, 3
        cvtsi2ss xmm1, r9d
        mulss xmm1, dword[rdx + 4*r8]
        mulss xmm0, xmm1
        sub edi, esi
        jg ac97snd_LBB68_1
        pop rbp
        ret
        align 16
ac97snd_LCPI69_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
L3_imdct36:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 44], ecx
        mov r14, rdx
        mov r15, rsi
        mov r12, rdi
        xor r13d, r13d
        lea rbx, [L3_imdct36.g_twid9]
ac97snd_LBB69_1:
        movaps xmm4, dqword[ac97snd_LCPI69_0]
        cmp r13d, dword[rbp - 44]
        je ac97snd_LBB69_9
        mov eax, dword[r12]
        mov ecx, -2147483648
        xor eax, ecx
        mov dword[rbp - 128], eax
        movss xmm0, dword[r12 + 68]
        movss dword[rbp - 80], xmm0
        lea rax, [rbp - 52]
        xor ecx, ecx
ac97snd_LBB69_3:
        cmp rcx, 32
        je ac97snd_LBB69_5
        movss xmm0, dword[r12 + 2*rcx + 4]
        movss xmm1, dword[r12 + 2*rcx + 16]
        movsd xmm2, qword[r12 + 2*rcx + 8]
        movaps xmm3, xmm1
        unpcklps xmm3, xmm0
        addss xmm0, xmm2
        movss dword[rbp + rcx - 124], xmm0
        movaps xmm0, xmm2
        shufps xmm0, xmm2, 225
        subps xmm3, xmm0
        movlps qword[rax], xmm3
        shufps xmm2, xmm2, 85
        addss xmm2, xmm1
        xorps xmm2, xmm4
        movss dword[rbp + rcx - 120], xmm2
        add rcx, 8
        add rax, -8
        jmp ac97snd_LBB69_3
ac97snd_LBB69_5:
        lea rdi, [rbp - 128]
        call L3_dct3_9
        lea rdi, [rbp - 80]
        call L3_dct3_9
        xor byte[rbp - 73], -128
        xor byte[rbp - 65], -128
        xor byte[rbp - 57], -128
        xor byte[rbp - 49], -128
        push 68
        pop rax
        xor ecx, ecx
ac97snd_LBB69_6:
        cmp rcx, 36
        je ac97snd_LBB69_8
        movss xmm0, dword[r15 + rcx]
        movss xmm1, dword[rbp + rcx - 128]
        movss xmm2, dword[rcx + rbx]
        movss xmm3, dword[rcx + rbx + 36]
        movaps xmm4, xmm1
        mulss xmm4, xmm3
        movss xmm5, dword[rbp + rcx - 80]
        mulss xmm3, xmm5
        mulss xmm5, xmm2
        addss xmm5, xmm4
        mulss xmm1, xmm2
        subss xmm1, xmm3
        movss dword[r15 + rcx], xmm1
        movss xmm1, dword[r14 + rcx]
        mulss xmm1, xmm0
        movss xmm2, dword[r14 + rcx + 36]
        mulss xmm2, xmm5
        subss xmm1, xmm2
        movss dword[r12 + rcx], xmm1
        mulss xmm0, dword[r14 + rcx + 36]
        mulss xmm5, dword[r14 + rcx]
        addss xmm5, xmm0
        movss dword[r12 + rax], xmm5
        add rcx, 4
        add rax, -4
        jmp ac97snd_LBB69_6
ac97snd_LBB69_8:
        inc r13d
        add r12, 72
        add r15, 36
        jmp ac97snd_LBB69_1
ac97snd_LBB69_9:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ac97snd_LCPI70_0:
        dd 0x3f000000
ac97snd_LCPI70_1:
        dd 0x3f708fb2
ac97snd_LCPI70_2:
        dd 0x3f441b7d
ac97snd_LCPI70_3:
        dd 0x3e31d0d4
ac97snd_LCPI70_4:
        dd 0x3f5db3d7
ac97snd_LCPI70_5:
        dd 0x3f7c1c5c
ac97snd_LCPI70_6:
        dd 0x3eaf1d44
ac97snd_LCPI70_7:
        dd 0x3f248dbb
L3_dct3_9:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[rdi + 8]
        movss xmm8, dword[rdi + 16]
        movss xmm5, dword[rdi + 24]
        movss xmm3, dword[rdi + 32]
        movss xmm7, dword[ac97snd_LCPI70_0]
        movaps xmm4, xmm5
        mulss xmm4, xmm7
        movss xmm2, dword[rdi]
        movss xmm0, dword[rdi + 4]
        addss xmm4, xmm2
        subss xmm2, xmm5
        movaps xmm5, xmm1
        addss xmm5, xmm3
        movaps xmm6, xmm8
        subss xmm6, xmm3
        subss xmm3, xmm1
        addss xmm1, xmm8
        mulss xmm1, dword[ac97snd_LCPI70_1]
        mulss xmm5, dword[ac97snd_LCPI70_2]
        mulss xmm6, dword[ac97snd_LCPI70_3]
        addss xmm3, xmm8
        mulss xmm7, xmm3
        addss xmm3, xmm2
        subss xmm2, xmm7
        movss dword[rdi + 16], xmm3
        movaps xmm3, xmm4
        subss xmm3, xmm1
        addss xmm1, xmm4
        subss xmm4, xmm5
        addss xmm4, xmm6
        addss xmm3, xmm5
        subss xmm1, xmm6
        movss xmm5, dword[rdi + 20]
        movss xmm7, dword[rdi + 28]
        movss xmm8, dword[ac97snd_LCPI70_4]
        movss xmm6, dword[rdi + 12]
        movaps xmm9, xmm0
        addss xmm9, xmm5
        mulss xmm9, dword[ac97snd_LCPI70_5]
        mulss xmm6, xmm8
        movaps xmm10, xmm0
        subss xmm0, xmm5
        subss xmm5, xmm7
        mulss xmm5, dword[ac97snd_LCPI70_6]
        addss xmm10, xmm7
        mulss xmm10, dword[ac97snd_LCPI70_7]
        subss xmm0, xmm7
        mulss xmm0, xmm8
        movaps xmm7, xmm5
        subss xmm7, xmm6
        subss xmm7, xmm9
        subss xmm9, xmm6
        subss xmm9, xmm10
        addss xmm5, xmm6
        subss xmm5, xmm10
        movaps xmm6, xmm1
        subss xmm6, xmm7
        movss dword[rdi], xmm6
        movaps xmm6, xmm2
        addss xmm6, xmm0
        movss dword[rdi + 4], xmm6
        movaps xmm6, xmm3
        subss xmm6, xmm5
        movss dword[rdi + 8], xmm6
        movaps xmm6, xmm4
        addss xmm6, xmm9
        movss dword[rdi + 12], xmm6
        subss xmm4, xmm9
        movss dword[rdi + 20], xmm4
        addss xmm5, xmm3
        movss dword[rdi + 24], xmm5
        subss xmm2, xmm0
        movss dword[rdi + 28], xmm2
        addss xmm7, xmm1
        movss dword[rdi + 32], xmm7
        pop rbp
        ret
        align 16
ac97snd_LCPI71_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
ac97snd_LCPI71_1:
        dd 0x3f5db3d7
ac97snd_LCPI71_2:
        dd 0x3f000000
L3_imdct12:
        push rbp
        mov rbp, rsp
        sub rsp, 24
        movss xmm3, dword[rdi]
        movaps xmm0, dqword[ac97snd_LCPI71_0]
        movaps xmm4, xmm3
        xorps xmm4, xmm0
        movss xmm1, dword[rdi + 24]
        movss xmm5, dword[rdi + 12]
        movaps xmm6, xmm1
        addss xmm6, xmm5
        movss xmm2, dword[rdi + 48]
        movss xmm7, dword[rdi + 36]
        movss xmm8, dword[ac97snd_LCPI71_1]
        mulss xmm6, xmm8
        movaps xmm9, xmm2
        addss xmm9, xmm7
        movss xmm10, dword[ac97snd_LCPI71_2]
        movaps xmm11, xmm9
        mulss xmm11, xmm10
        subss xmm4, xmm11
        unpcklps xmm3, xmm6
        addss xmm6, xmm4
        movss dword[rbp - 24], xmm6
        unpcklps xmm9, xmm4
        subps xmm9, xmm3
        movlps qword[rbp - 20], xmm9
        movss xmm3, dword[rdi + 60]
        subss xmm2, xmm7
        subss xmm1, xmm5
        mulss xmm2, xmm8
        mulss xmm10, xmm1
        addss xmm1, xmm3
        subss xmm3, xmm10
        movaps xmm4, xmm2
        addss xmm4, xmm3
        movss dword[rbp - 12], xmm4
        subss xmm3, xmm2
        movss dword[rbp - 4], xmm3
        xorps xmm1, xmm0
        movss dword[rbp - 8], xmm1
        push 5
        pop rax
        xor ecx, ecx
        lea rdi, [L3_imdct12.g_twid3]
ac97snd_LBB71_1:
        cmp rcx, 12
        je ac97snd_LBB71_3
        movss xmm0, dword[rdx + rcx]
        movss xmm1, dword[rbp + rcx - 24]
        movss xmm2, dword[rcx + rdi]
        movss xmm3, dword[rcx + rdi + 12]
        movaps xmm4, xmm1
        mulss xmm4, xmm3
        movss xmm5, dword[rbp + rcx - 12]
        mulss xmm3, xmm5
        mulss xmm5, xmm2
        addss xmm5, xmm4
        mulss xmm1, xmm2
        subss xmm1, xmm3
        movss dword[rdx + rcx], xmm1
        movss xmm1, dword[rdi + 4*rax - 12]
        movss xmm2, dword[rdi + 4*rax]
        movaps xmm3, xmm0
        mulss xmm3, xmm1
        movaps xmm4, xmm5
        mulss xmm4, xmm2
        subss xmm3, xmm4
        movss dword[rsi + rcx], xmm3
        mulss xmm0, xmm2
        mulss xmm5, xmm1
        addss xmm5, xmm0
        movss dword[rsi + 4*rax], xmm5
        add rcx, 4
        dec rax
        jmp ac97snd_LBB71_1
ac97snd_LBB71_3:
        add rsp, 24
        pop rbp
        ret
        align 4
ac97snd_LCPI72_0:
        dd 0x41e80000
ac97snd_LCPI72_1:
        dd 0x43550000
ac97snd_LCPI72_2:
        dd 0x43e58000
ac97snd_LCPI72_3:
        dd 0x44fea000
ac97snd_LCPI72_4:
        dd 0x45a10800
ac97snd_LCPI72_5:
        dd 0x45cd7000
ac97snd_LCPI72_6:
        dd 0x47127100
ac97snd_LCPI72_7:
        dd 0x47928f00
ac97snd_LCPI72_8:
        dd 0x42d00000
ac97snd_LCPI72_9:
        dd 0x44c3e000
ac97snd_LCPI72_10:
        dd 0x4617fc00
ac97snd_LCPI72_11:
        dd 0x477a1300
ac97snd_LCPI72_12:
        dd 0xc61bdc00
ac97snd_LCPI72_13:
        dd 0xc2340000
ac97snd_LCPI72_14:
        dd 0x43120000
ac97snd_LCPI72_15:
        dd 0xc0a00000
mp3d_synth_pair:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rdx
        mov r14d, esi
        mov rbx, rdi
        movss xmm1, dword[rdx + 3584]
        subss xmm1, dword[rdx]
        mulss xmm1, dword[ac97snd_LCPI72_0]
        movss xmm2, dword[rdx + 256]
        movss xmm0, dword[rdx + 768]
        addss xmm2, dword[rdx + 3328]
        mulss xmm2, dword[ac97snd_LCPI72_1]
        addss xmm2, xmm1
        movss xmm1, dword[rdx + 3072]
        subss xmm1, dword[rdx + 512]
        mulss xmm1, dword[ac97snd_LCPI72_2]
        addss xmm0, dword[rdx + 2816]
        mulss xmm0, dword[ac97snd_LCPI72_3]
        addss xmm1, xmm2
        movss xmm2, dword[rdx + 2560]
        subss xmm2, dword[rdx + 1024]
        addss xmm0, xmm1
        mulss xmm2, dword[ac97snd_LCPI72_4]
        movss xmm1, dword[rdx + 1280]
        addss xmm1, dword[rdx + 2304]
        mulss xmm1, dword[ac97snd_LCPI72_5]
        addss xmm2, xmm0
        movss xmm3, dword[rdx + 2048]
        subss xmm3, dword[rdx + 1536]
        addss xmm1, xmm2
        mulss xmm3, dword[ac97snd_LCPI72_6]
        addss xmm3, xmm1
        movss xmm0, dword[rdx + 1792]
        mulss xmm0, dword[ac97snd_LCPI72_7]
        addss xmm0, xmm3
        call mp3d_scale_pcm
        mov word[rbx], ax
        movss xmm0, dword[r15 + 3592]
        mulss xmm0, dword[ac97snd_LCPI72_8]
        movss xmm1, dword[r15 + 3080]
        mulss xmm1, dword[ac97snd_LCPI72_9]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 2568]
        mulss xmm0, dword[ac97snd_LCPI72_10]
        addss xmm0, xmm1
        movss xmm1, dword[r15 + 2056]
        mulss xmm1, dword[ac97snd_LCPI72_11]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 1544]
        mulss xmm0, dword[ac97snd_LCPI72_12]
        addss xmm0, xmm1
        movss xmm1, dword[r15 + 1032]
        mulss xmm1, dword[ac97snd_LCPI72_13]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 8]
        movss xmm2, dword[r15 + 520]
        mulss xmm2, dword[ac97snd_LCPI72_14]
        addss xmm2, xmm1
        mulss xmm0, dword[ac97snd_LCPI72_15]
        addss xmm0, xmm2
        call mp3d_scale_pcm
        shl r14d, 4
        movsxd rcx, r14d
        mov word[rbx + 2*rcx], ax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ac97snd_LCPI73_0:
        dd 0x46fffd00
ac97snd_LCPI73_1:
        dd 0xc6ffff00
ac97snd_LCPI73_2:
        dd 0x3f000000
mp3d_scale_pcm:
        push rbp
        mov rbp, rsp
        mov ax, 32767
        ucomiss xmm0, dword[ac97snd_LCPI73_0]
        jae ac97snd_LBB73_3
        mov ax, -32768
        movss xmm1, dword[ac97snd_LCPI73_1]
        ucomiss xmm1, xmm0
        jae ac97snd_LBB73_3
        addss xmm0, dword[ac97snd_LCPI73_2]
        cvttss2si ecx, xmm0
        movsx eax, cx
        sar eax, 15
        add eax, ecx
ac97snd_LBB73_3:
        pop rbp
        ret
xm_stripped_pattern_bytes:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 4
        pop rax
        xor r8d, r8d
ac97snd_LBB74_1:
        cmp ecx, edx
        jae ac97snd_LBB74_8
        cmp r8d, esi
        je ac97snd_LBB74_8
        mov r9d, r8d
        mov r10b, byte[rdi + r9]
        mov r9d, eax
        test r10b, r10b
        jns ac97snd_LBB74_5
        and r10b, 31
        movzx r9d, r10b
        imul r9d, r9d, 134480385
        shr r9d, 3
        and r9d, 286331153
        imul r9d, r9d, 286331153
        shr r9d, 28
ac97snd_LBB74_5:
        inc r8d
        mov r10d, esi
        sub r10d, r8d
        cmp r9d, r10d
        ja ac97snd_LBB74_6
        add r8d, r9d
        inc ecx
        jmp ac97snd_LBB74_1
ac97snd_LBB74_8:
        xor eax, eax
        cmp ecx, edx
        cmovae eax, r8d
        jmp ac97snd_LBB74_9
ac97snd_LBB74_6:
        xor eax, eax
ac97snd_LBB74_9:
        pop rbp
        ret
xm_load_mod_effect:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 3]
        test eax, eax
        je ac97snd_LBB75_41
        cmp eax, 1
        je ac97snd_LBB75_47
        cmp eax, 2
        je ac97snd_LBB75_32
        cmp eax, 3
        je ac97snd_LBB75_33
        cmp eax, 4
        je ac97snd_LBB75_46
        cmp eax, 5
        je ac97snd_LBB75_43
        cmp eax, 6
        je ac97snd_LBB75_45
        cmp eax, 7
        je ac97snd_LBB75_38
        cmp eax, 8
        je ac97snd_LBB75_40
        cmp eax, 9
        je ac97snd_LBB75_44
        cmp eax, 10
        je ac97snd_LBB75_42
        cmp eax, 11
        je ac97snd_LBB75_34
        cmp eax, 12
        je ac97snd_LBB75_37
        cmp eax, 13
        je ac97snd_LBB75_39
        cmp eax, 15
        je ac97snd_LBB75_35
        cmp eax, 14
        jne ac97snd_LBB75_67
        movzx eax, byte[rdi + 4]
        mov ecx, eax
        shr ecx, 4
        cmp ecx, 15
        je ac97snd_LBB75_49
        cmp ecx, 1
        je ac97snd_LBB75_50
        cmp ecx, 2
        je ac97snd_LBB75_59
        cmp ecx, 3
        je ac97snd_LBB75_53
        cmp ecx, 4
        je ac97snd_LBB75_51
        cmp ecx, 5
        je ac97snd_LBB75_61
        cmp ecx, 6
        je ac97snd_LBB75_54
        cmp ecx, 7
        je ac97snd_LBB75_65
        cmp ecx, 8
        je ac97snd_LBB75_57
        cmp ecx, 9
        je ac97snd_LBB75_60
        cmp ecx, 10
        je ac97snd_LBB75_58
        cmp ecx, 11
        je ac97snd_LBB75_52
        cmp ecx, 12
        je ac97snd_LBB75_56
        cmp ecx, 13
        je ac97snd_LBB75_55
        cmp ecx, 14
        jne ac97snd_LBB75_49
        mov cl, 46
        jmp ac97snd_LBB75_62
ac97snd_LBB75_32:
        mov byte[rdi + 3], 2
        jmp ac97snd_LBB75_64
ac97snd_LBB75_33:
        mov byte[rdi + 3], 3
        jmp ac97snd_LBB75_64
ac97snd_LBB75_34:
        mov byte[rdi + 3], 11
        jmp ac97snd_LBB75_64
ac97snd_LBB75_35:
        cmp byte[rdi + 4], 31
        ja ac97snd_LBB75_48
        mov byte[rdi + 3], 14
        jmp ac97snd_LBB75_64
ac97snd_LBB75_37:
        mov byte[rdi + 3], 12
        jmp ac97snd_LBB75_64
ac97snd_LBB75_38:
        mov byte[rdi + 3], 7
        jmp ac97snd_LBB75_64
ac97snd_LBB75_39:
        mov byte[rdi + 3], 13
        mov al, byte[rdi + 4]
        mov ecx, eax
        shr cl, 4
        movzx ecx, cl
        imul ecx, ecx, -6
        add cl, al
        mov byte[rdi + 4], cl
        jmp ac97snd_LBB75_64
ac97snd_LBB75_40:
        mov byte[rdi + 3], 8
        jmp ac97snd_LBB75_64
ac97snd_LBB75_41:
        mov byte[rdi + 3], 0
        jmp ac97snd_LBB75_64
ac97snd_LBB75_42:
        mov byte[rdi + 3], 10
        jmp ac97snd_LBB75_64
ac97snd_LBB75_43:
        mov byte[rdi + 3], 5
        jmp ac97snd_LBB75_64
ac97snd_LBB75_44:
        mov byte[rdi + 3], 9
        jmp ac97snd_LBB75_64
ac97snd_LBB75_45:
        mov byte[rdi + 3], 6
        jmp ac97snd_LBB75_64
ac97snd_LBB75_46:
        mov byte[rdi + 3], 4
        jmp ac97snd_LBB75_64
ac97snd_LBB75_47:
        mov byte[rdi + 3], 1
        jmp ac97snd_LBB75_64
ac97snd_LBB75_48:
        mov byte[rdi + 3], 15
        jmp ac97snd_LBB75_64
ac97snd_LBB75_49:
        and word[rdi + 3], 0
        jmp ac97snd_LBB75_64
ac97snd_LBB75_50:
        mov cl, 33
        jmp ac97snd_LBB75_62
ac97snd_LBB75_51:
        mov cl, 36
        jmp ac97snd_LBB75_66
ac97snd_LBB75_52:
        mov cl, 43
        jmp ac97snd_LBB75_62
ac97snd_LBB75_53:
        mov byte[rdi + 3], 35
        test al, al
        setne byte[rdi + 4]
        jmp ac97snd_LBB75_64
ac97snd_LBB75_54:
        mov cl, 38
        jmp ac97snd_LBB75_62
ac97snd_LBB75_55:
        mov cl, 45
        jmp ac97snd_LBB75_62
ac97snd_LBB75_56:
        mov cl, 44
        jmp ac97snd_LBB75_62
ac97snd_LBB75_57:
        mov byte[rdi + 3], 40
        and al, 15
        movzx eax, al
        imul eax, eax, 17
        jmp ac97snd_LBB75_63
ac97snd_LBB75_58:
        mov cl, 42
        jmp ac97snd_LBB75_62
ac97snd_LBB75_59:
        mov cl, 34
        jmp ac97snd_LBB75_62
ac97snd_LBB75_60:
        mov cl, 41
        jmp ac97snd_LBB75_62
ac97snd_LBB75_61:
        mov cl, 37
ac97snd_LBB75_62:
        mov byte[rdi + 3], cl
        and al, 15
ac97snd_LBB75_63:
        mov byte[rdi + 4], al
ac97snd_LBB75_64:
        pop rbp
        ret
ac97snd_LBB75_65:
        mov cl, 39
ac97snd_LBB75_66:
        mov byte[rdi + 3], cl
        mov ecx, eax
        and cl, 3
        shl al, 5
        and al, -128
        or al, cl
        jmp ac97snd_LBB75_63
ac97snd_LBB75_67:
        ud2
xm_load_xm0104_envelope_points:
        push rbp
        mov rbp, rsp
        mov eax, ecx
        xor ecx, ecx
        push 64
        pop r8
ac97snd_LBB76_1:
        cmp rcx, 48
        je ac97snd_LBB76_17
        lea r9, [rax + rcx]
        cmp r9d, edx
        jae ac97snd_LBB76_3
        mov r9d, r9d
        movzx r9d, byte[rsi + r9]
        jmp ac97snd_LBB76_5
ac97snd_LBB76_3:
        xor r9d, r9d
ac97snd_LBB76_5:
        lea r10, [rax + rcx]
        inc r10
        cmp r10d, edx
        jae ac97snd_LBB76_6
        mov r10d, r10d
        movzx r10d, byte[rsi + r10]
        shl r10d, 8
        jmp ac97snd_LBB76_8
ac97snd_LBB76_6:
        xor r10d, r10d
ac97snd_LBB76_8:
        movzx r9d, r9w
        or r9d, r10d
        mov word[rdi + rcx], r9w
        lea r9, [rax + rcx]
        add r9, 2
        cmp r9d, edx
        jae ac97snd_LBB76_9
        mov r9d, r9d
        movzx r9d, byte[rsi + r9]
        jmp ac97snd_LBB76_11
ac97snd_LBB76_9:
        xor r9d, r9d
ac97snd_LBB76_11:
        lea r10, [rax + rcx]
        add r10, 3
        cmp r10d, edx
        jae ac97snd_LBB76_12
        mov r10d, r10d
        movzx r10d, byte[rsi + r10]
        shl r10d, 8
        jmp ac97snd_LBB76_14
ac97snd_LBB76_12:
        xor r10d, r10d
ac97snd_LBB76_14:
        movzx r9d, r9w
        or r9d, r10d
        cmp r9w, 64
        jb ac97snd_LBB76_16
        mov r9d, r8d
ac97snd_LBB76_16:
        mov byte[rdi + rcx + 2], r9b
        add rcx, 4
        jmp ac97snd_LBB76_1
ac97snd_LBB76_17:
        pop rbp
        ret
xm_check_and_fix_envelope:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 48]
        cmp al, 13
        jb ac97snd_LBB77_2
        mov byte[rdi + 48], 12
        mov al, 12
ac97snd_LBB77_2:
        test sil, 1
        sete cl
        cmp al, 2
        setb dl
        or dl, cl
        jne ac97snd_LBB77_6
        movzx ecx, al
        push 1
        pop rdx
ac97snd_LBB77_4:
        cmp rcx, rdx
        je ac97snd_LBB77_7
        movzx r8d, word[rdi + 4*rdx - 4]
        cmp r8w, word[rdi + 4*rdx]
        lea rdx, [rdx + 1]
        jb ac97snd_LBB77_4
ac97snd_LBB77_6:
        xorps xmm0, xmm0
        movups dqword[rdi + 32], xmm0
        movups dqword[rdi + 16], xmm0
        movups dqword[rdi], xmm0
        and dword[rdi + 48], 0
ac97snd_LBB77_17:
        pop rbp
        ret
ac97snd_LBB77_7:
        mov dl, byte[rdi + 50]
        cmp dl, al
        jae ac97snd_LBB77_9
        mov cl, byte[rdi + 51]
        cmp cl, al
        setae r8b
        cmp cl, dl
        setb r9b
        or r9b, r8b
        jne ac97snd_LBB77_10
        jmp ac97snd_LBB77_12
ac97snd_LBB77_9:
        and word[rdi + 50], 0
        test al, al
        jne ac97snd_LBB77_11
ac97snd_LBB77_10:
        and word[rdi + 50], 0
ac97snd_LBB77_11:
        xor ecx, ecx
        xor edx, edx
ac97snd_LBB77_12:
        cmp dl, cl
        setne cl
        mov edx, esi
        shr dl, 2
        test dl, cl
        jne ac97snd_LBB77_14
        and word[rdi + 50], 0
ac97snd_LBB77_14:
        test sil, 2
        je ac97snd_LBB77_16
        cmp byte[rdi + 49], al
        jb ac97snd_LBB77_17
ac97snd_LBB77_16:
        mov byte[rdi + 49], -128
        jmp ac97snd_LBB77_17
xm_handle_pattern_slot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15, qword[rsi + 16]
        mov al, byte[r15 + 1]
        test al, al
        je ac97snd_LBB78_2
        mov byte[rbx + 1092], al
ac97snd_LBB78_2:
        movsx eax, byte[r15]
        test eax, eax
        js ac97snd_LBB78_11
        test al, al
        je ac97snd_LBB78_14
        cmp al, 96
        ja ac97snd_LBB78_13
        movzx ecx, byte[r15 + 3]
        cmp ecx, 28
        ja ac97snd_LBB78_7
        mov edx, 268435496
        bt edx, ecx
        jb ac97snd_LBB78_8
ac97snd_LBB78_7:
        cmp byte[r15 + 2], -16
        jb ac97snd_LBB78_12
ac97snd_LBB78_8:
        mov rcx, qword[rbx + 8]
        test rcx, rcx
        je ac97snd_LBB78_14
        movsx ecx, byte[rcx + 15]
        lea edx, [rcx + rax]
        add edx, -120
        cmp edx, -119
        jb ac97snd_LBB78_14
        add ecx, eax
        shl ecx, 4
        movsx eax, byte[rbx + 1091]
        add eax, ecx
        add eax, 65520
        movsx esi, ax
        mov rdi, r14
        call xm_period
        mov word[rbx + 1074], ax
        jmp ac97snd_LBB78_14
ac97snd_LBB78_11:
        mov rdi, rbx
        call xm_key_off
        jmp ac97snd_LBB78_14
ac97snd_LBB78_12:
        mov byte[rbx + 1090], al
ac97snd_LBB78_13:
        mov rdi, r14
        mov rsi, rbx
        call xm_trigger_note
ac97snd_LBB78_14:
        cmp byte[r15 + 1], 0
        je ac97snd_LBB78_19
        mov rax, qword[rbx + 8]
        test rax, rax
        je ac97snd_LBB78_17
        mov cl, byte[rax + 12]
        shr cl, 1
        mov byte[rbx + 1086], cl
        mov al, byte[rax + 13]
        mov byte[rbx + 1088], al
ac97snd_LBB78_17:
        cmp byte[r15], 0
        js ac97snd_LBB78_19
        mov rdi, rbx
        call xm_trigger_instrument
ac97snd_LBB78_19:
        movzx esi, byte[r15 + 2]
        lea eax, [rsi - 16]
        cmp al, 64
        ja ac97snd_LBB78_21
        mov byte[rbx + 1087], 0
        mov byte[rbx + 1086], al
ac97snd_LBB78_21:
        mov eax, esi
        and al, -16
        cmp al, -64
        jne ac97snd_LBB78_23
        mov eax, esi
        shl al, 4
        mov byte[rbx + 1088], al
ac97snd_LBB78_23:
        mov eax, esi
        not eax
        test al, -16
        jne ac97snd_LBB78_26
        test sil, 15
        je ac97snd_LBB78_29
        mov eax, esi
        shl al, 4
        jmp ac97snd_LBB78_28
ac97snd_LBB78_26:
        cmp byte[r15 + 3], 3
        jne ac97snd_LBB78_29
        mov al, byte[r15 + 4]
        test al, al
        je ac97snd_LBB78_29
ac97snd_LBB78_28:
        mov byte[rbx + 1106], al
ac97snd_LBB78_29:
        mov al, byte[r15 + 4]
        test al, al
        je ac97snd_LBB78_31
        mov byte[rbx + 1127], al
ac97snd_LBB78_31:
        cmp byte[r14 + 598], 0
        jne ac97snd_LBB78_32
        mov eax, esi
        shr eax, 4
        cmp eax, 10
        je ac97snd_LBB78_66
        cmp eax, 9
        je ac97snd_LBB78_65
        cmp eax, 8
        jne ac97snd_LBB78_32
        mov byte[rbx + 1087], 0
        lea rdi, [rbx + 1086]
        and esi, 15
        push 64
        pop rdx
        jmp ac97snd_LBB78_64
ac97snd_LBB78_65:
        mov byte[rbx + 1087], 0
        lea rdi, [rbx + 1086]
        shl sil, 4
        movzx esi, sil
        push 64
        pop rdx
ac97snd_LBB78_64:
        call xm_param_slide
        jmp ac97snd_LBB78_32
ac97snd_LBB78_66:
        lea rdi, [rbx + 1116]
        shl sil, 4
        movzx esi, sil
        call UPDATE_EFFECT_MEMORY_XY
ac97snd_LBB78_32:
        movzx eax, byte[r15 + 3]
        cmp eax, 8
        je ac97snd_LBB78_92
        cmp eax, 11
        je ac97snd_LBB78_71
        cmp eax, 49
        je ac97snd_LBB78_106
        cmp eax, 13
        je ac97snd_LBB78_107
        cmp eax, 14
        je ac97snd_LBB78_76
        cmp eax, 15
        je ac97snd_LBB78_75
        cmp eax, 16
        je ac97snd_LBB78_70
        cmp eax, 18
        je ac97snd_LBB78_73
        cmp eax, 19
        je ac97snd_LBB78_102
        cmp eax, 21
        je ac97snd_LBB78_96
        cmp eax, 23
        je ac97snd_LBB78_98
        cmp eax, 24
        je ac97snd_LBB78_67
        cmp eax, 27
        je ac97snd_LBB78_104
        cmp eax, 30
        je ac97snd_LBB78_90
        cmp eax, 31
        je ac97snd_LBB78_77
        cmp eax, 32
        je ac97snd_LBB78_80
        cmp eax, 33
        je ac97snd_LBB78_88
        cmp eax, 34
        je ac97snd_LBB78_84
        cmp eax, 35
        je ac97snd_LBB78_97
        cmp eax, 36
        je ac97snd_LBB78_101
        cmp eax, 38
        je ac97snd_LBB78_93
        cmp eax, 39
        je ac97snd_LBB78_91
        cmp eax, 40
        je ac97snd_LBB78_72
        cmp eax, 42
        je ac97snd_LBB78_86
        cmp eax, 43
        je ac97snd_LBB78_81
        cmp eax, 46
        je ac97snd_LBB78_83
        cmp eax, 12
        jne ac97snd_LBB78_121
        mov byte[rbx + 1087], 0
        mov al, byte[r15 + 4]
        mov byte[rbx + 1086], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_67:
        movzx eax, byte[rbx + 1127]
        movzx esi, ax
        mov eax, esi
        shr eax, 4
        cmp eax, 15
        je ac97snd_LBB78_122
        cmp eax, 14
        jne ac97snd_LBB78_121
        and esi, 15
        jmp ac97snd_LBB78_125
ac97snd_LBB78_70:
        mov al, byte[r15 + 4]
        mov byte[r14 + 602], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_71:
        mov byte[r14 + 606], 1
        mov al, byte[r15 + 4]
        mov byte[r14 + 607], al
        mov byte[r14 + 608], 0
        jmp ac97snd_LBB78_121
ac97snd_LBB78_72:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1089], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_73:
        mov al, byte[r15 + 4]
        test al, 15
        je ac97snd_LBB78_111
        mov byte[rbx + 1102], al
        jmp ac97snd_LBB78_117
ac97snd_LBB78_75:
        mov al, byte[r15 + 4]
        mov byte[r14 + 604], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_76:
        mov al, byte[r15 + 4]
        mov byte[r14 + 603], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_77:
        movzx eax, byte[rbx + 1127]
        not eax
        test al, -16
        sete cl
        test al, 15
        sete al
        or al, cl
        jne ac97snd_LBB78_79
        cmp byte[r14 + 590], 1
        jne ac97snd_LBB78_121
ac97snd_LBB78_79:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_volume_slide_s3m
ac97snd_LBB78_80:
        movzx edx, byte[rbx + 1127]
        jmp ac97snd_LBB78_105
ac97snd_LBB78_81:
        mov al, byte[r15 + 4]
        test al, al
        je ac97snd_LBB78_112
        mov byte[rbx + 1095], al
        jmp ac97snd_LBB78_115
ac97snd_LBB78_83:
        mov rax, qword[rbx + 16]
        mov al, byte[rax + 4]
        mov byte[r14 + 601], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_84:
        mov al, byte[r15 + 4]
        test al, al
        je ac97snd_LBB78_113
        shl al, 2
        mov byte[rbx + 1101], al
        jmp ac97snd_LBB78_120
ac97snd_LBB78_86:
        mov al, byte[r15 + 4]
        test al, al
        je ac97snd_LBB78_114
        shl al, 4
        mov byte[rbx + 1094], al
        jmp ac97snd_LBB78_115
ac97snd_LBB78_88:
        mov al, byte[r15 + 4]
        test al, al
        je ac97snd_LBB78_116
        shl al, 2
        mov byte[rbx + 1100], al
        jmp ac97snd_LBB78_117
ac97snd_LBB78_90:
        mov al, byte[r14 + 599]
        mov byte[rbx + 1109], al
        mov al, byte[r15 + 4]
        jmp ac97snd_LBB78_94
ac97snd_LBB78_91:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1115], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_92:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1088], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_93:
        mov al, byte[r15 + 4]
        test al, al
        je ac97snd_LBB78_118
ac97snd_LBB78_94:
        mov cl, byte[rbx + 1110]
        cmp al, cl
        jne ac97snd_LBB78_109
        mov byte[rbx + 1110], 0
        jmp ac97snd_LBB78_121
ac97snd_LBB78_96:
        movzx eax, byte[r15 + 4]
        mov word[rbx + 1080], ax
        mov word[rbx + 1082], ax
        jmp ac97snd_LBB78_121
ac97snd_LBB78_97:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1104], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_98:
        movzx eax, byte[rbx + 1127]
        movzx eax, ax
        mov ecx, eax
        shr ecx, 4
        cmp ecx, 15
        je ac97snd_LBB78_123
        cmp ecx, 14
        jne ac97snd_LBB78_121
        and eax, 15
        jmp ac97snd_LBB78_124
ac97snd_LBB78_101:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1120], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_102:
        mov al, byte[r15 + 4]
        test al, al
        je ac97snd_LBB78_119
        mov byte[rbx + 1103], al
        jmp ac97snd_LBB78_120
ac97snd_LBB78_104:
        lea rdi, [rbx + 1107]
        mov rax, qword[rbx + 16]
        movzx esi, byte[rax + 4]
        call UPDATE_EFFECT_MEMORY_XY
        movzx edx, byte[rbx + 1107]
ac97snd_LBB78_105:
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_multi_retrig_note
ac97snd_LBB78_106:
        movzx esi, byte[rbx + 1127]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_tremor
ac97snd_LBB78_107:
        mov byte[r14 + 605], 1
        mov al, byte[r15 + 4]
        jmp ac97snd_LBB78_108
ac97snd_LBB78_109:
        inc cl
        mov byte[rbx + 1110], cl
        mov byte[r14 + 606], 1
        mov al, byte[rbx + 1109]
        mov byte[r14 + 608], al
        movzx eax, word[r14 + 596]
        cmp ax, 256
        jae ac97snd_LBB78_128
        mov byte[r14 + 607], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_111:
        mov al, byte[rbx + 1102]
        jmp ac97snd_LBB78_117
ac97snd_LBB78_112:
        mov al, byte[rbx + 1095]
        jmp ac97snd_LBB78_115
ac97snd_LBB78_113:
        mov al, byte[rbx + 1101]
        jmp ac97snd_LBB78_120
ac97snd_LBB78_114:
        mov al, byte[rbx + 1094]
ac97snd_LBB78_115:
        mov byte[rbx + 1087], 0
        add rbx, 1086
        movzx esi, al
        push 64
        pop rdx
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_param_slide
ac97snd_LBB78_116:
        mov al, byte[rbx + 1100]
ac97snd_LBB78_117:
        movzx esi, al
        neg esi
        push 1
        jmp ac97snd_LBB78_126
ac97snd_LBB78_118:
        mov al, byte[r14 + 599]
        mov byte[rbx + 1109], al
ac97snd_LBB78_108:
        mov byte[r14 + 608], al
        jmp ac97snd_LBB78_121
ac97snd_LBB78_119:
        mov al, byte[rbx + 1103]
ac97snd_LBB78_120:
        movzx eax, al
        movsx ecx, byte[rbx + 1105]
        xor edx, edx
        mov byte[rbx + 1105], dl
        mov byte[rbx + 1118], dl
        add ax, word[rbx + 1072]
        add eax, ecx
        mov word[rbx + 1072], ax
ac97snd_LBB78_121:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB78_122:
        shl esi, 2
        and esi, 60
        jmp ac97snd_LBB78_125
ac97snd_LBB78_123:
        shl eax, 2
        and eax, 60
ac97snd_LBB78_124:
        neg eax
        movsx esi, ax
ac97snd_LBB78_125:
        push 2
ac97snd_LBB78_126:
        pop rdx
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_pitch_slide
ac97snd_LBB78_128:
        ud2
xm_pitch_slide:
        push rbp
        mov rbp, rsp
        movsx eax, byte[rdi + 1105]
        add ax, word[rdi + 1072]
        xor ecx, ecx
        mov byte[rdi + 1105], cl
        mov byte[rdi + 1118], cl
        cmp edx, 1
        je ac97snd_LBB79_3
        cmp edx, 2
        jne ac97snd_LBB79_2
        movzx eax, ax
        movsx ecx, si
        add ecx, eax
        mov eax, ecx
        shl eax, 15
        sar eax, 15
        cmp eax, ecx
        setne dl
        not dl
        test eax, eax
        setns al
        mov word[rdi + 1072], cx
        test dl, al
        jne ac97snd_LBB79_7
        and qword[rdi + 8], 0
        jmp ac97snd_LBB79_7
ac97snd_LBB79_3:
        movzx eax, ax
        movsx ecx, si
        add ecx, eax
        mov eax, ecx
        shl eax, 15
        sar eax, 15
        cmp eax, ecx
        setne dl
        not dl
        test eax, eax
        setns al
        mov word[rdi + 1072], cx
        test dl, al
        jne ac97snd_LBB79_7
        test si, si
        push 1
        pop rax
        mov ecx, 32767
        cmovle ecx, eax
        mov word[rdi + 1072], cx
        jmp ac97snd_LBB79_7
ac97snd_LBB79_2:
        add eax, esi
        mov word[rdi + 1072], ax
ac97snd_LBB79_7:
        pop rbp
        ret
xm_trigger_note:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        cmp qword[rsi + 8], 0
        je ac97snd_LBB80_5
        cmp word[rbx + 1072], 0
        je ac97snd_LBB80_5
        push 13
        pop r15
ac97snd_LBB80_3:
        cmp r15, 268
        je ac97snd_LBB80_6
        mov rdi, r14
        mov rsi, rbx
        call xm_next_of_sample
        movss dword[rbx + 4*r15], xmm0
        inc r15
        jmp ac97snd_LBB80_3
ac97snd_LBB80_5:
        lea rdi, [rbx + 52]
        mov ecx, 1020
        xor eax, eax
        rep stosb
ac97snd_LBB80_6:
        and dword[rbx + 48], 0
        movzx eax, byte[rbx + 1092]
        test rax, rax
        je ac97snd_LBB80_8
        cmp al, byte[r14 + 71]
        ja ac97snd_LBB80_8
        mov rcx, qword[r14 + 16]
        imul rax, rax, 304
        lea rdx, [rcx + rax]
        add rax, rcx
        add rax, -304
        mov qword[rbx], rax
        movzx ecx, byte[rbx + 1090]
        movzx r15d, word[rdx + 2*rcx - 202]
        cmp r15w, word[r14 + 68]
        jae ac97snd_LBB80_8
        shl r15d, 4
        add r15, qword[r14 + 24]
        movsx eax, byte[r15 + 15]
        lea edx, [rax + rcx]
        add edx, -120
        cmp edx, -119
        jb ac97snd_LBB80_25
        mov qword[rbx + 8], r15
        mov r13, qword[rbx + 16]
        cmp byte[r13], 98
        je ac97snd_LBB80_25
        add eax, ecx
        movzx r12d, byte[r13 + 3]
        cmp r12d, 37
        jne ac97snd_LBB80_16
        mov cl, byte[r13 + 4]
        add cl, cl
        add cl, -16
        mov byte[rbx + 1091], cl
        shl eax, 4
        movsx ecx, cl
        add eax, ecx
        add eax, 65520
        movsx esi, ax
        mov rdi, r14
        call xm_period
        mov word[rbx + 1072], ax
        jmp ac97snd_LBB80_14
ac97snd_LBB80_8:
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        mov eax, 1086
ac97snd_LBB80_24:
        mov byte[rbx + rax], 0
ac97snd_LBB80_25:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB80_16:
        movsx ecx, byte[r15 + 14]
        mov byte[rbx + 1091], cl
        shl eax, 4
        add eax, ecx
        add eax, 65520
        movsx esi, ax
        mov rdi, r14
        call xm_period
        mov word[rbx + 1072], ax
        cmp r12d, 51
        je ac97snd_LBB80_18
        cmp r12d, 9
        jne ac97snd_LBB80_14
ac97snd_LBB80_18:
        mov al, byte[r13 + 4]
        test al, al
        je ac97snd_LBB80_19
        mov byte[rbx + 1111], al
        jmp ac97snd_LBB80_21
ac97snd_LBB80_14:
        and dword[rbx + 24], 0
ac97snd_LBB80_15:
        mov byte[rbx + 1112], 0
ac97snd_LBB80_23:
        mov byte[rbx + 1105], 0
        mov eax, 1118
        jmp ac97snd_LBB80_24
ac97snd_LBB80_19:
        mov al, byte[rbx + 1111]
ac97snd_LBB80_21:
        movzx eax, al
        shl eax, 20
        mov dword[rbx + 24], eax
        cmp r12d, 51
        je ac97snd_LBB80_15
        mov ecx, dword[r15 + 4]
        shl ecx, 12
        cmp eax, ecx
        setae byte[rbx + 1112]
        jmp ac97snd_LBB80_23
xm_key_off:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 1128], 0
        mov rax, qword[rdi]
        test rax, rax
        je ac97snd_LBB81_2
        cmp byte[rax + 48], 0
        jne ac97snd_LBB81_3
ac97snd_LBB81_2:
        mov byte[rdi + 1086], 0
ac97snd_LBB81_3:
        pop rbp
        ret
xm_trigger_instrument:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 1128], 1
        and word[rdi + 1082], 0
        xor eax, eax
        mov byte[rdi + 1108], al
        mov byte[rdi + 1125], al
        and dword[rdi + 1078], 0
        mov byte[rdi + 1087], al
        cmp byte[rdi + 1120], al
        js ac97snd_LBB82_2
        mov byte[rdi + 1117], 0
ac97snd_LBB82_2:
        cmp byte[rdi + 1115], 0
        js ac97snd_LBB82_4
        mov byte[rdi + 1114], 0
ac97snd_LBB82_4:
        pop rbp
        ret
xm_param_slide:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi]
        cmp sil, 16
        jae ac97snd_LBB83_1
        xor edx, edx
        sub al, sil
        movzx ecx, al
        cmovb ecx, edx
        jmp ac97snd_LBB83_3
ac97snd_LBB83_1:
        shr sil, 4
        movzx ecx, sil
        add eax, ecx
        movzx edx, dl
        cmp eax, edx
        mov ecx, eax
        cmova ecx, edx
        cmp eax, 256
        cmovae ecx, edx
ac97snd_LBB83_3:
        mov byte[rdi], cl
        pop rbp
        ret
UPDATE_EFFECT_MEMORY_XY:
        push rbp
        mov rbp, rsp
        mov eax, esi
        and eax, 15
        je ac97snd_LBB84_2
        mov cl, byte[rdi]
        and cl, -16
        or al, cl
        mov byte[rdi], al
ac97snd_LBB84_2:
        and esi, 240
        je ac97snd_LBB84_4
        mov al, byte[rdi]
        and al, 15
        or sil, al
        mov byte[rdi], sil
ac97snd_LBB84_4:
        pop rbp
        ret
xm_volume_slide_s3m:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 1127]
        mov ecx, eax
        and cl, 15
        mov edx, eax
        and dl, -16
        cmp cl, 15
        movzx edx, dl
        movzx ecx, cl
        cmovne edx, ecx
        test cl, cl
        cmove edx, eax
        cmp al, 16
        cmovb edx, eax
        mov byte[rdi + 1087], 0
        add rdi, 1086
        movzx esi, dl
        push 64
        pop rdx
        pop rbp
        jmp xm_param_slide
xm_multi_retrig_note:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edx
        mov rbx, rsi
        mov rax, qword[rsi + 16]
        cmp byte[rax + 2], 0
        je ac97snd_LBB86_2
        cmp byte[rdi + 598], 0
        je ac97snd_LBB86_8
ac97snd_LBB86_2:
        mov al, byte[rbx + 1108]
        inc al
        mov byte[rbx + 1108], al
        mov ecx, r14d
        and cl, 15
        cmp cl, al
        ja ac97snd_LBB86_8
        mov byte[rbx + 1108], 0
        mov rsi, rbx
        call xm_trigger_note
        mov rax, qword[rbx + 16]
        mov al, byte[rax + 2]
        add al, -16
        cmp al, 65
        jb ac97snd_LBB86_8
        movzx eax, r14b
        shr eax, 4
        lea rcx, [xm_multi_retrig_note.add]
        mov dl, byte[rbx + 1086]
        add dl, byte[rax + rcx]
        mov rsi, rax
        xor rsi, 8
        sub dl, byte[rsi + rcx]
        lea rcx, [xm_multi_retrig_note.mul]
        mov al, byte[rax + rcx]
        mul dl
        movzx eax, al
        div byte[rsi + rcx]
        mov byte[rbx + 1086], al
        cmp al, -17
        jbe ac97snd_LBB86_6
        xor ecx, ecx
        jmp ac97snd_LBB86_7
ac97snd_LBB86_6:
        mov cl, 64
        cmp al, 65
        jb ac97snd_LBB86_8
ac97snd_LBB86_7:
        mov byte[rbx + 1086], cl
ac97snd_LBB86_8:
        pop rbx
        pop r14
        pop rbp
        ret
xm_tremor:
        push rbp
        mov rbp, rsp
        sub byte[rdi + 1125], 1
        mov al, byte[rdi + 1126]
        jae ac97snd_LBB87_2
        mov ecx, eax
        xor cl, 1
        mov byte[rdi + 1126], cl
        mov edx, esi
        shr dl, 4
        and sil, 15
        movzx esi, sil
        movzx edx, dl
        test al, al
        cmovne edx, esi
        mov byte[rdi + 1125], dl
        mov eax, ecx
ac97snd_LBB87_2:
        shl al, 6
        xor al, 64
        mov byte[rdi + 1087], al
        pop rbp
        ret
        align 4
ac97snd_LCPI88_0:
        dd 0xc3400000
ac97snd_LCPI88_1:
        dd 0x46d60000
xm_period:
        cmp byte[rdi + 589], 1
        jne ac97snd_LBB88_2
        push rbp
        mov rbp, rsp
        movsx eax, si
        cvtsi2ss xmm0, eax
        divss xmm0, dword[ac97snd_LCPI88_0]
        call exp2f
        mulss xmm0, dword[ac97snd_LCPI88_1]
        cvttss2si eax, xmm0
        pop rbp
        ret
ac97snd_LBB88_2:
        cmp si, 1920
        jge ac97snd_LBB88_5
        shl esi, 2
        mov eax, 7680
        sub eax, esi
        ret
ac97snd_LBB88_5:
        ud2
        align 4
ac97snd_LCPI89_0:
        dd 0x39800000
ac97snd_LCPI89_1:
        dd 0x437f0000
xm_next_of_sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, qword[rsi + 8]
        test r14, r14
        je ac97snd_LBB89_5
        mov r15, rdi
        mov esi, dword[r14 + 4]
        mov r8d, dword[r14 + 8]
        mov edi, esi
        sub edi, r8d
        jb ac97snd_LBB89_24
        cmp byte[rbx + 1112], 0
        je ac97snd_LBB89_3
ac97snd_LBB89_5:
        mov eax, dword[rbx + 48]
        xorps xmm0, xmm0
        cmp rax, 254
        ja ac97snd_LBB89_23
        cvtsi2ss xmm1, eax
        movss xmm2, dword[rbx + 4*rax + 52]
        divss xmm1, dword[ac97snd_LCPI89_1]
        jmp ac97snd_LBB89_7
ac97snd_LBB89_3:
        mov eax, esi
        shl eax, 12
        mov r12d, dword[rbx + 24]
        test r8d, r8d
        je ac97snd_LBB89_4
        cmp r12d, eax
        jb ac97snd_LBB89_10
        mov r9d, edi
        shl r9d, 12
        sub r12d, r9d
        mov dword[rbx + 24], r12d
        mov cl, byte[r14 + 12]
        and cl, 1
        or cl, 12
        mov r10d, r8d
        shl r10d, cl
        mov eax, r12d
        xor edx, edx
        div r10d
        mov r12d, edx
        add r12d, r9d
        mov dword[rbx + 24], r12d
        jmp ac97snd_LBB89_10
ac97snd_LBB89_4:
        cmp r12d, eax
        jae ac97snd_LBB89_5
ac97snd_LBB89_10:
        mov edx, r12d
        shr edx, 12
        test r8d, r8d
        je ac97snd_LBB89_11
        test byte[r14 + 12], 1
        je ac97snd_LBB89_13
        cmp edx, esi
        jae ac97snd_LBB89_16
        lea r13d, [rdx + 1]
        cmp r13d, esi
        cmove r13d, edx
        jmp ac97snd_LBB89_18
ac97snd_LBB89_11:
        lea r13d, [rdx + 1]
        cmp r13d, esi
        cmovae r13d, edx
        jmp ac97snd_LBB89_18
ac97snd_LBB89_13:
        lea eax, [rdx + 1]
        cmp eax, esi
        cmovne edi, eax
        mov r13d, edi
        jmp ac97snd_LBB89_18
ac97snd_LBB89_16:
        not edx
        lea edx, [rdx + 2*rsi]
        cmp edx, edi
        jb ac97snd_LBB89_24
        setne al
        movzx eax, al
        mov r13d, edx
        sub r13d, eax
        cmp r13d, edi
        jb ac97snd_LBB89_24
ac97snd_LBB89_18:
        cmp edx, esi
        jae ac97snd_LBB89_24
        cmp r13d, esi
        jae ac97snd_LBB89_24
        mov eax, r12d
        and eax, 4095
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[ac97snd_LCPI89_0]
        movss dword[rbp - 48], xmm0
        mov rdi, r15
        mov rsi, r14
        call xm_sample_at
        movss dword[rbp - 44], xmm0
        mov rdi, r15
        mov rsi, r14
        mov edx, r13d
        call xm_sample_at
        movss xmm1, dword[rbp - 44]
        subss xmm0, xmm1
        mulss xmm0, dword[rbp - 48]
        addss xmm0, xmm1
        mov eax, dword[rbx + 48]
        cmp rax, 254
        ja ac97snd_LBB89_22
        cvtsi2ss xmm1, eax
        divss xmm1, dword[ac97snd_LCPI89_1]
        movss xmm2, dword[rbx + 4*rax + 52]
ac97snd_LBB89_7:
        subss xmm0, xmm2
        mulss xmm0, xmm1
        addss xmm0, xmm2
        jmp ac97snd_LBB89_23
ac97snd_LBB89_22:
        add r12d, dword[rbx + 28]
        mov dword[rbx + 24], r12d
ac97snd_LBB89_23:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB89_24:
        ud2
        align 4
ac97snd_LCPI90_0:
        dd 0x38000000
xm_sample_at:
        push rbp
        mov rbp, rsp
        cmp edx, dword[rsi + 4]
        jae ac97snd_LBB90_3
        add edx, dword[rsi]
        cmp edx, dword[rdi + 56]
        jae ac97snd_LBB90_3
        mov rax, qword[rdi + 32]
        mov ecx, edx
        movsx eax, word[rax + 2*rcx]
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[ac97snd_LCPI90_0]
        pop rbp
        ret
ac97snd_LBB90_3:
        ud2
xm_tick_envelope:
        push rbp
        mov rbp, rsp
        mov al, byte[rsi + 48]
        cmp al, 1
        jbe ac97snd_LBB91_19
        movzx r8d, byte[rsi + 50]
        cmp r8b, al
        jae ac97snd_LBB91_19
        movzx r9d, byte[rsi + 51]
        cmp r9b, al
        jae ac97snd_LBB91_19
        movzx ecx, word[rdx]
        mov dil, byte[rdi + 1128]
        cmp cx, word[rsi + 4*r9]
        jne ac97snd_LBB91_8
        test dil, dil
        jne ac97snd_LBB91_7
        cmp byte[rsi + 49], r9b
        jne ac97snd_LBB91_7
        xor edi, edi
        jmp ac97snd_LBB91_8
ac97snd_LBB91_7:
        movzx ecx, word[rsi + 4*r8]
        mov word[rdx], cx
ac97snd_LBB91_8:
        movsx r8, byte[rsi + 49]
        test r8, r8
        setns r9b
        test dil, r9b
        je ac97snd_LBB91_9
        cmp cx, word[rsi + 4*r8]
        jne ac97snd_LBB91_9
        mov al, byte[rsi + 4*r8 + 2]
        jmp ac97snd_LBB91_18
ac97snd_LBB91_9:
        dec al
        mov r8d, eax
ac97snd_LBB91_10:
        sub r8b, 1
        jb ac97snd_LBB91_19
        movzx edi, al
        lea r9d, [rdi - 1]
        mov eax, r8d
        cmp cx, word[rsi + 4*r9]
        jb ac97snd_LBB91_10
        lea eax, [rcx + 1]
        mov word[rdx], ax
        movzx edx, word[rsi + 4*rdi - 4]
        cmp cx, dx
        jb ac97snd_LBB91_19
        movzx r8d, word[rsi + 4*rdi]
        cmp r8w, dx
        jbe ac97snd_LBB91_19
        mov al, byte[rsi + 4*rdi + 2]
        cmp r8w, cx
        jbe ac97snd_LBB91_18
        movzx eax, al
        mov r9d, ecx
        sub r9d, edx
        mov r10d, 65535
        and r9d, r10d
        imul r9d, eax
        movzx esi, byte[rsi + 4*rdi - 2]
        mov eax, r8d
        sub eax, ecx
        and eax, r10d
        imul eax, esi
        add eax, r9d
        sub r8d, edx
        and r8d, r10d
        xor edx, edx
        div r8d
ac97snd_LBB91_18:
        pop rbp
        ret
ac97snd_LBB91_19:
        ud2
xm_waveform:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov ecx, edi
        and cl, 127
        cmp cl, 1
        je ac97snd_LBB92_6
        and edi, 127
        cmp edi, 2
        je ac97snd_LBB92_5
        cmp edi, 3
        je ac97snd_LBB92_7
        cmp edi, 4
        je ac97snd_LBB92_8
        mov ecx, eax
        shr cl, 2
        and cl, 15
        movzx edx, cl
        xor cl, 15
        test al, 64
        movzx ecx, cl
        cmove ecx, edx
        movzx ecx, cl
        lea rdx, [xm_waveform.sin_lut]
        movzx ecx, byte[rcx + rdx]
        mov edx, ecx
        neg dl
        test al, al
        movzx eax, dl
        cmovs eax, ecx
        jmp ac97snd_LBB92_8
ac97snd_LBB92_5:
        sar al, 7
        add al, -128
        jmp ac97snd_LBB92_8
ac97snd_LBB92_7:
        imul eax, dword[xm_waveform.state], 55797
        inc eax
        mov dword[xm_waveform.state], eax
        jmp ac97snd_LBB92_8
ac97snd_LBB92_6:
        not al
ac97snd_LBB92_8:
        pop rbp
        ret
xm_vibrato:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        movsx eax, byte[rdi + 1105]
        xor ecx, ecx
        mov byte[rdi + 1105], cl
        mov byte[rdi + 1118], cl
        add word[rdi + 1072], ax
        mov rax, qword[rdi + 16]
        mov r14b, byte[rax + 3]
        movzx edi, byte[rdi + 1120]
        movzx esi, byte[rbx + 1117]
        call xm_waveform
        movsx ecx, al
        movzx esi, byte[rbx + 1116]
        mov eax, esi
        and eax, 15
        imul eax, ecx
        cmp r14b, 22
        push 64
        pop rcx
        push 16
        pop rdi
        cmove edi, ecx
        cwd
        idiv di
        mov byte[rbx + 1118], al
        shr sil, 2
        and sil, 60
        add byte[rbx + 1117], sil
        pop rbx
        pop r14
        pop rbp
        ret
xm_tone_portamento:
        push rbp
        mov rbp, rsp
        movzx eax, word[rsi + 1074]
        test eax, eax
        je ac97snd_LBB94_3
        movzx ecx, word[rsi + 1072]
        test ecx, ecx
        je ac97snd_LBB94_3
        movzx edx, byte[rsi + 1106]
        shl edx, 2
        sub eax, ecx
        cmp eax, edx
        cmovge eax, edx
        neg edx
        cmp eax, edx
        cmovg edx, eax
        movsx eax, byte[rsi + 1105]
        add eax, ecx
        add eax, edx
        xor ecx, ecx
        mov byte[rsi + 1105], cl
        mov byte[rsi + 1118], cl
        mov word[rsi + 1072], ax
        cmp byte[rsi + 1104], cl
        je ac97snd_LBB94_3
        pop rbp
        jmp xm_round_period_to_semitone
ac97snd_LBB94_3:
        pop rbp
        ret
xm_arpeggio:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov al, byte[rdi + 598]
        mov r15b, byte[rdi + 603]
        sub r15b, al
        test al, al
        sete al
        cmp r15b, 16
        sete cl
        or cl, al
        jne ac97snd_LBB95_2
        mov r14d, edx
        cmp r15b, 16
        setae cl
        movzx eax, r15b
        mov dl, 3
        div dl
        movzx edx, ah
        test dl, dl
        setne al
        or al, cl
        jne ac97snd_LBB95_3
ac97snd_LBB95_2:
        mov byte[rbx + 1123], 0
        jmp ac97snd_LBB95_7
ac97snd_LBB95_3:
        mov byte[rbx + 1122], 1
        mov rsi, rbx
        mov r12d, edx
        call xm_round_period_to_semitone
        cmp r15b, 17
        setb al
        cmp r12b, 2
        setne cl
        test al, cl
        jne ac97snd_LBB95_5
        and r14b, 15
        jmp ac97snd_LBB95_6
ac97snd_LBB95_5:
        shr r14b, 4
ac97snd_LBB95_6:
        mov byte[rbx + 1123], r14b
ac97snd_LBB95_7:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
xm_tremolo:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov cl, byte[rdi + 1114]
        mov al, byte[rdi + 1115]
        mov edx, eax
        and dl, 127
        cmp dl, 1
        jne ac97snd_LBB96_2
        mov dl, -128
        sub dl, cl
        test cl, cl
        movzx edx, dl
        movzx esi, cl
        cmovs esi, edx
        mov cl, -128
        sub cl, sil
        cmp byte[r14 + 1117], 0
        movzx ecx, cl
        cmovns ecx, esi
ac97snd_LBB96_2:
        movzx edi, al
        movzx esi, cl
        call xm_waveform
        movsx ecx, al
        mov eax, ebx
        and al, 15
        movzx eax, al
        imul eax, ecx
        mov cx, 32
        cwd
        idiv cx
        mov byte[r14 + 1087], al
        shr bl, 2
        and bl, 60
        add byte[r14 + 1114], bl
        pop rbx
        pop r14
        pop rbp
        ret
xm_round_period_to_semitone:
        push rbp
        mov rbp, rsp
        movsx eax, byte[rsi + 1105]
        add ax, word[rsi + 1072]
        xor ecx, ecx
        mov byte[rsi + 1105], cl
        mov byte[rsi + 1118], cl
        mov word[rsi + 1072], ax
        cmp byte[rdi + 589], cl
        jne ac97snd_LBB97_2
        movzx eax, ax
        movsx ecx, byte[rsi + 1091]
        lea edx, [rax + 4*rcx]
        add edx, 32
        shl ecx, 2
        and edx, 65472
        sub edx, ecx
        sub eax, edx
        mov byte[rsi + 1105], al
        mov word[rsi + 1072], dx
ac97snd_LBB97_2:
        pop rbp
        ret
        align 4
ac97snd_LCPI98_0:
        dd 0x3e800000
xm_next_of_channel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rcx
        mov r15, rdx
        mov rbx, rsi
        mov r12, rdi
        call xm_next_of_sample
        mov al, byte[r12 + 329]
        test al, al
        je ac97snd_LBB98_3
        cmp byte[r12 + 609], al
        jae ac97snd_LBB98_2
ac97snd_LBB98_3:
        mulss xmm0, dword[ac97snd_LCPI98_0]
        movss xmm1, dword[rbx + 32]
        mulss xmm1, xmm0
        addss xmm1, dword[r15]
        lea rdi, [rbx + 32]
        movss dword[r15], xmm1
        mulss xmm0, dword[rbx + 36]
        lea r15, [rbx + 36]
        addss xmm0, dword[r14]
        movss dword[r14], xmm0
        inc dword[rbx + 48]
        movss xmm0, dword[rbx + 40]
        call XM_SLIDE_TOWARDS
        movss xmm0, dword[rbx + 44]
        mov rdi, r15
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp XM_SLIDE_TOWARDS
ac97snd_LBB98_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ac97snd_LCPI99_0:
        dd 0x3b800000
ac97snd_LCPI99_1:
        dd 0xbb800000
XM_SLIDE_TOWARDS:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[rdi]
        ucomiss xmm1, xmm0
        jbe ac97snd_LBB99_2
        addss xmm1, dword[ac97snd_LCPI99_1]
        movss dword[rdi], xmm1
        ucomiss xmm0, xmm1
        ja ac97snd_LBB99_3
        jmp ac97snd_LBB99_4
ac97snd_LBB99_2:
        addss xmm1, dword[ac97snd_LCPI99_0]
        movss dword[rdi], xmm1
        ucomiss xmm1, xmm0
        jbe ac97snd_LBB99_4
ac97snd_LBB99_3:
        movss dword[rdi], xmm0
ac97snd_LBB99_4:
        pop rbp
        ret
read_handle:
        push rbp
        mov rbp, rsp
        mov rsi, qword[rdi]
        xor ecx, ecx
        mov r8, 9223372036854775806
        push 10
        pop r9
        xor r10d, r10d
ac97snd_LBB100_1:
        mov al, byte[rsi]
        add al, -48
        cmp al, 9
        ja ac97snd_LBB100_3
        inc rsi
        movzx eax, al
        imul r11, r10, 10
        add r11, rax
        xor rax, r8
        xor edx, edx
        div r9
        cmp r10, rax
        mov r10, r11
        jbe ac97snd_LBB100_1
        jmp ac97snd_LBB100_4
ac97snd_LBB100_3:
        mov qword[rdi], rsi
        mov rcx, r10
ac97snd_LBB100_4:
        mov rax, rcx
        pop rbp
        ret
valid_snapshot:
        push rbp
        mov rbp, rsp
        mov ecx, dword[list_view]
        xor eax, eax
        cmp rcx, 96
        jbe ac97snd_LBB101_1
ac97snd_LBB101_4:
        pop rbp
        ret
ac97snd_LBB101_1:
        imul rcx, rcx, 42
        xor edx, edx
        push 1
        pop rax
        lea rsi, [list_view]
ac97snd_LBB101_2:
        cmp rcx, rdx
        je ac97snd_LBB101_4
        mov byte[rdx + rsi + 53], 0
        add rdx, 42
        jmp ac97snd_LBB101_2
list_cursor:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        setns al
        mov ecx, dword[list_view]
        test ecx, ecx
        setne dl
        and dl, al
        xor eax, eax
        cmp dl, 1
        jne ac97snd_LBB102_4
        mov eax, ecx
        cmp rdi, rax
        jae ac97snd_LBB102_2
        mov eax, edi
        jmp ac97snd_LBB102_4
ac97snd_LBB102_2:
        dec eax
ac97snd_LBB102_4:
        pop rbp
        ret
media_action:
        push rbp
        mov rbp, rsp
        cmp edi, 272
        je ac97snd_LBB103_7
        cmp edi, 292
        je ac97snd_LBB103_5
        cmp edi, 290
        je ac97snd_LBB103_6
        cmp edi, 281
        jne ac97snd_LBB103_8
        push 4
        jmp ac97snd_LBB103_9
ac97snd_LBB103_5:
        push 2
        jmp ac97snd_LBB103_9
ac97snd_LBB103_6:
        push 9
        jmp ac97snd_LBB103_9
ac97snd_LBB103_7:
        push 3
        jmp ac97snd_LBB103_9
ac97snd_LBB103_8:
        push 10
ac97snd_LBB103_9:
        pop rax
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        mov esi, esi
        mov edi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1920
        lea rsi, [rdx + 4*rdi]
        lea rdx, [pixels]
        add rdx, rsi
        xor esi, esi
ac97snd_LBB104_1:
        cmp rsi, rax
        je ac97snd_LBB104_6
        xor edi, edi
ac97snd_LBB104_3:
        cmp rcx, rdi
        je ac97snd_LBB104_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp ac97snd_LBB104_3
ac97snd_LBB104_4:
        inc rsi
        add rdx, 1920
        jmp ac97snd_LBB104_1
ac97snd_LBB104_6:
        pop rbp
        ret
listplay_cursor:
        push rbp
        mov rbp, rsp
        mov eax, dword[tracks]
        mov ecx, eax
        add ecx, -1
        setb dl
        cmp rdi, rax
        mov eax, edi
        cmovae eax, ecx
        xor ecx, ecx
        test dl, 1
        cmove eax, ecx
        test rdi, rdi
        cmovs eax, ecx
        pop rbp
        ret
start_track:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, edi
        call close_track
        cmp ebx, dword[tracks]
        jae ac97snd_LBB106_43
        mov dword[selected], ebx
        mov byte[playlist_dirty], 1
        mov eax, ebx
        shl rax, 12
        lea r14, [playlist]
        add r14, rax
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[fd], rax
        test rax, rax
        js ac97snd_LBB106_23
        xor r15d, r15d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        and qword[data_begin], 0
        test rax, rax
        cmovg r15, rax
        mov qword[data_end], r15
        jle ac97snd_LBB106_39
        mov rbx, rax
        lea rsi, [ac97snd_L_str_30]
        mov rdi, r14
        call extension
        test eax, eax
        je ac97snd_LBB106_24
        cmp rbx, 12
        jb ac97snd_LBB106_39
        lea rsi, [rbp - 64]
        push 12
        pop rdx
        xor edi, edi
        call read_at
        test eax, eax
        je ac97snd_LBB106_39
        cmp dword[rbp - 64], 1179011410
        jne ac97snd_LBB106_39
        cmp dword[rbp - 56], 1163280727
        jne ac97snd_LBB106_39
        mov r14d, dword[rbp - 60]
        lea rax, [r14 + 8]
        cmp rax, rbx
        ja ac97snd_LBB106_39
        xor r15d, r15d
        push 12
        pop rbx
ac97snd_LBB106_10:
        mov r13, r14
        sub r13, rbx
        jb ac97snd_LBB106_39
        mov rdi, rbx
        lea rsi, [rbp - 64]
        push 8
        pop rdx
        call read_at
        test eax, eax
        je ac97snd_LBB106_39
        mov ecx, dword[rbp - 60]
        mov r12d, ecx
        and r12d, 1
        add r12, rcx
        cmp r12, r13
        ja ac97snd_LBB106_39
        add rbx, 8
        mov eax, dword[rbp - 64]
        cmp eax, 544501094
        jne ac97snd_LBB106_21
        cmp ecx, 16
        jb ac97snd_LBB106_39
        mov rdi, rbx
        lea rsi, [rbp - 64]
        push 16
        pop rdx
        call read_at
        test eax, eax
        je ac97snd_LBB106_39
        cmp word[rbp - 64], 1
        jne ac97snd_LBB106_39
        movzx eax, word[rbp - 62]
        mov dword[wave_channels], eax
        mov edx, dword[rbp - 60]
        mov dword[rate], edx
        movzx ecx, word[rbp - 50]
        mov dword[wave_bits], ecx
        lea esi, [rax - 3]
        cmp esi, -2
        jb ac97snd_LBB106_39
        lea esi, [rcx - 8]
        test si, -9
        jne ac97snd_LBB106_39
        add edx, -48001
        cmp edx, -40001
        jb ac97snd_LBB106_39
        movzx edx, word[rbp - 52]
        shr ecx, 3
        imul ecx, eax
        push 1
        pop r15
        cmp ecx, edx
        jne ac97snd_LBB106_39
        jmp ac97snd_LBB106_22
ac97snd_LBB106_21:
        cmp eax, 1635017060
        sete al
        test r15d, r15d
        setne dl
        and dl, al
        cmp dl, 1
        je ac97snd_LBB106_49
ac97snd_LBB106_22:
        add rbx, r12
        jmp ac97snd_LBB106_10
ac97snd_LBB106_23:
        lea rax, [ac97snd_L_str_29]
        jmp ac97snd_LBB106_42
ac97snd_LBB106_24:
        cmp rbx, 67108863
        ja ac97snd_LBB106_31
        lea rsi, [ac97snd_L_str_31]
        mov rdi, r14
        call extension
        test eax, eax
        je ac97snd_LBB106_31
        cmp rbx, 60
        jb ac97snd_LBB106_39
        lea r14d, [rbx + 15]
        and r14d, 134217712
        xor r13d, r13d
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 72], rax
        test rax, rax
        jle ac97snd_LBB106_39
        mov rax, qword[rbp - 72]
        mov qword[xm_memory], rax
        mov r15d, 16384
ac97snd_LBB106_29:
        mov r12d, ebx
        sub r12d, r13d
        jbe ac97snd_LBB106_44
        cmp r12d, r15d
        cmovae r12d, r15d
        mov edi, r13d
        mov rsi, qword[xm_memory]
        add rsi, rdi
        mov edx, r12d
        call read_at
        add r13d, r12d
        test eax, eax
        jne ac97snd_LBB106_29
        jmp ac97snd_LBB106_39
ac97snd_LBB106_31:
        lea rsi, [ac97snd_L_str_32]
        mov rdi, r14
        call extension
        test eax, eax
        jne ac97snd_LBB106_33
        lea rsi, [ac97snd_L_str_33]
        mov rdi, r14
        call extension
        test eax, eax
        je ac97snd_LBB106_39
ac97snd_LBB106_33:
        mov dword[track_format], 1
        and dword[rate], 0
        cmp rbx, 128
        jb ac97snd_LBB106_39
        add rbx, -128
        lea rsi, [rbp - 64]
        push 3
        pop rdx
        mov rdi, rbx
        call read_at
        test eax, eax
        je ac97snd_LBB106_39
        cmp byte[rbp - 64], 84
        jne ac97snd_LBB106_39
        cmp byte[rbp - 63], 65
        jne ac97snd_LBB106_39
        cmp byte[rbp - 62], 71
        jne ac97snd_LBB106_39
        add qword[data_end], -128
ac97snd_LBB106_39:
        cmp dword[track_format], 0
        je ac97snd_LBB106_41
ac97snd_LBB106_40:
        mov rdi, qword[data_begin]
        call reset_decoder
        mov dword[mode], 1
        xor eax, eax
        jmp ac97snd_LBB106_42
ac97snd_LBB106_41:
        call close_track
        lea rax, [ac97snd_L_str_34]
ac97snd_LBB106_42:
        mov qword[message], rax
ac97snd_LBB106_43:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB106_44:
        mov rdi, qword[xm_memory]
        lea rsi, [ac97snd_L_str_1]
        push 17
        pop rdx
        call memcmp
        test eax, eax
        jne ac97snd_LBB106_39
        mov rdi, qword[xm_memory]
        lea rdx, [rbp - 64]
        mov esi, ebx
        call xm_prescan_module
        test al, al
        je ac97snd_LBB106_39
        mov edx, dword[rbp - 64]
        mov eax, 67108864
        sub eax, r14d
        cmp edx, eax
        ja ac97snd_LBB106_39
        add edx, r14d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, qword[rbp - 72]
        jne ac97snd_LBB106_39
        mov r15, qword[xm_memory]
        lea r12, [r15 + r14]
        lea rsi, [rbp - 64]
        mov rdi, r12
        mov rdx, r15
        mov ecx, ebx
        call xm_create_context
        mov qword[module], r12
        mov byte[r15 + r14 + 329], 1
        push 3
        jmp ac97snd_LBB106_52
ac97snd_LBB106_49:
        test rcx, rcx
        je ac97snd_LBB106_39
        mov esi, dword[wave_bits]
        shr esi, 3
        imul esi, dword[wave_channels]
        mov eax, ecx
        xor edx, edx
        div esi
        test edx, edx
        jne ac97snd_LBB106_39
        mov qword[data_begin], rbx
        add rcx, rbx
        mov qword[data_end], rcx
        push 2
ac97snd_LBB106_52:
        pop rax
        mov dword[track_format], eax
        jmp ac97snd_LBB106_40
        align 4
ac97snd_LCPI107_0:
        dd 0xc0c00000
ac97snd_LCPI107_1:
        dd 0x47000000
ac97snd_LCPI107_2:
        dd 0x3f000000
command:
        push rbp
        mov rbp, rsp
        mov eax, dword[mode]
        xor ecx, ecx
        test eax, eax
        setne cl
        cmp edi, 9
        cmovne ecx, edi
        lea edx, [rcx - 7]
        cmp edx, 2
        jb ac97snd_LBB107_12
        cmp ecx, 6
        je ac97snd_LBB107_33
        cmp ecx, 1
        je ac97snd_LBB107_14
        cmp ecx, 2
        je ac97snd_LBB107_17
        cmp ecx, 3
        je ac97snd_LBB107_30
        cmp ecx, 4
        je ac97snd_LBB107_26
        cmp ecx, 5
        je ac97snd_LBB107_16
        test ecx, ecx
        jne ac97snd_LBB107_25
        cmp eax, 2
        je ac97snd_LBB107_15
        test eax, eax
        jne ac97snd_LBB107_25
        cmp dword[tracks], 0
        je ac97snd_LBB107_25
        mov edi, dword[selected]
        jmp ac97snd_LBB107_32
ac97snd_LBB107_12:
        cmp ecx, 7
        sete dl
        mov eax, dword[balance]
        cmp eax, -99
        setge sil
        test dl, sil
        je ac97snd_LBB107_20
        push -1
        jmp ac97snd_LBB107_22
ac97snd_LBB107_14:
        cmp eax, 2
        jne ac97snd_LBB107_36
ac97snd_LBB107_15:
        mov dword[mode], 1
        jmp ac97snd_LBB107_25
ac97snd_LBB107_16:
        push 13
        pop rdi
        push 80
        pop rsi
        push 3
        jmp ac97snd_LBB107_34
ac97snd_LBB107_17:
        cmp dword[track_format], 0
        je ac97snd_LBB107_19
        mov rdi, qword[data_begin]
        call reset_decoder
ac97snd_LBB107_19:
        and dword[mode], 0
        jmp ac97snd_LBB107_25
ac97snd_LBB107_20:
        cmp ecx, 8
        sete cl
        cmp eax, 100
        setl dl
        and dl, cl
        cmp dl, 1
        jne ac97snd_LBB107_24
        push 1
ac97snd_LBB107_22:
        pop rcx
        add eax, ecx
        mov dword[balance], eax
ac97snd_LBB107_24:
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        cvtsi2ss xmm0, ecx
        divss xmm0, dword[ac97snd_LCPI107_0]
        call exp2f
        mulss xmm0, dword[ac97snd_LCPI107_1]
        addss xmm0, dword[ac97snd_LCPI107_2]
        cvttss2si eax, xmm0
        mov dword[balance_gain], eax
ac97snd_LBB107_25:
        pop rbp
        ret
ac97snd_LBB107_26:
        mov edi, dword[selected]
        inc edi
        mov eax, dword[tracks]
        cmp edi, eax
        jb ac97snd_LBB107_32
        test eax, eax
        je ac97snd_LBB107_25
        cmp dword[repeat_playlist], 0
        je ac97snd_LBB107_25
        xor edi, edi
        jmp ac97snd_LBB107_32
ac97snd_LBB107_30:
        mov edi, dword[selected]
        test edi, edi
        je ac97snd_LBB107_25
        dec edi
ac97snd_LBB107_32:
        pop rbp
        jmp start_track
ac97snd_LBB107_33:
        push 13
        pop rdi
        push 80
        pop rsi
        push 2
ac97snd_LBB107_34:
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
ac97snd_LBB107_36:
        and eax, -3
        cmp eax, 1
        jne ac97snd_LBB107_25
        mov dword[mode], 2
        jmp ac97snd_LBB107_25
name:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi + 1]
ac97snd_LBB108_1:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je ac97snd_LBB108_4
        test edx, edx
        je ac97snd_LBB108_3
        jmp ac97snd_LBB108_5
ac97snd_LBB108_4:
        mov rax, rcx
ac97snd_LBB108_5:
        inc rcx
        jmp ac97snd_LBB108_1
ac97snd_LBB108_3:
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        call length
        mov r15d, eax
        mov rdi, rbx
        call length
        sub r15d, eax
        jb ac97snd_LBB109_4
        add r14, r15
        xor ecx, ecx
        push 1
        pop rax
ac97snd_LBB109_2:
        movsx edx, byte[rbx + rcx]
        test edx, edx
        je ac97snd_LBB109_5
        movsx esi, byte[r14 + rcx]
        lea edi, [rsi - 65]
        lea r8d, [rsi + 32]
        cmp edi, 26
        cmovae r8d, esi
        inc rcx
        cmp r8d, edx
        je ac97snd_LBB109_2
ac97snd_LBB109_4:
        xor eax, eax
ac97snd_LBB109_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
read_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, edx
        mov rbx, rsi
        mov r12, rdi
        mov rsi, qword[fd]
        xor r14d, r14d
        push 7
        pop rdi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r12
        jne ac97snd_LBB110_2
        mov rsi, qword[fd]
        mov r15d, r15d
        push 5
        pop rdi
        mov rdx, rbx
        mov rcx, r15
        xor r8d, r8d
        call native_call
        xor r14d, r14d
        cmp rax, r15
        sete r14b
ac97snd_LBB110_2:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
reset_decoder:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor r14d, r14d
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and dword[input_end], 0
        and dword[input_start], 0
        and dword[output_total], 0
        and dword[decoded_position], 0
        and dword[decoded_total], 0
        mov qword[stream_pos], rbx
        and dword[phase], 0
        mov byte[have_last], r14b
        mov byte[decoder+6152], r14b
        mov rdi, qword[module]
        test rdi, rdi
        je ac97snd_LBB111_1
        pop rbx
        pop r14
        pop rbp
        jmp xm_reset_context
ac97snd_LBB111_1:
        pop rbx
        pop r14
        pop rbp
        ret
add_listplay_track:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov rax, rdi
        cmp edx, 4096
        setae dil
        mov ecx, dword[tracks]
        cmp ecx, 96
        sete r8b
        or r8b, dil
        je ac97snd_LBB112_1
ac97snd_LBB112_51:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ac97snd_LBB112_1:
        mov ecx, ecx
        mov edx, edx
        lea r15, [rsi + rdx]
        xor edi, edi
ac97snd_LBB112_2:
        cmp edx, edi
        je ac97snd_LBB112_7
        movzx r8d, byte[rsi + rdi]
        cmp r8d, 32
        je ac97snd_LBB112_5
        cmp r8d, 9
        jne ac97snd_LBB112_6
ac97snd_LBB112_5:
        inc rdi
        jmp ac97snd_LBB112_2
ac97snd_LBB112_6:
        add rsi, rdi
        mov r15, rsi
ac97snd_LBB112_7:
        mov r8, rdi
        not r8
        add r8, r15
        lea rsi, [rdi + 2]
ac97snd_LBB112_8:
        mov r13, rdx
        sub r13, rdi
        je ac97snd_LBB112_51
        movzx r9d, byte[r8 + rdx]
        cmp r9d, 32
        je ac97snd_LBB112_11
        cmp r9d, 9
        jne ac97snd_LBB112_12
ac97snd_LBB112_11:
        inc rdi
        inc rsi
        dec r8
        jmp ac97snd_LBB112_8
ac97snd_LBB112_12:
        mov r8b, byte[r15]
        cmp r8b, 35
        je ac97snd_LBB112_51
        cmp r9b, 34
        jne ac97snd_LBB112_18
        lea r9, [rdx - 1]
        cmp r9, rdi
        je ac97snd_LBB112_18
        cmp r8b, 34
        jne ac97snd_LBB112_18
        cmp edx, esi
        je ac97snd_LBB112_51
        inc r15
        sub rdx, rsi
        mov r13d, edx
ac97snd_LBB112_18:
        test ebx, ebx
        je ac97snd_LBB112_25
        cmp r13d, 3
        jb ac97snd_LBB112_25
        movsx edx, byte[r15]
        lea esi, [rdx - 65]
        lea edi, [rdx + 32]
        cmp esi, 26
        cmovae edi, edx
        add edi, -97
        cmp edi, 25
        ja ac97snd_LBB112_25
        cmp byte[r15 + 1], 58
        jne ac97snd_LBB112_25
        movzx edx, byte[r15 + 2]
        cmp edx, 92
        je ac97snd_LBB112_24
        cmp edx, 47
        jne ac97snd_LBB112_25
ac97snd_LBB112_24:
        add r15, 2
        add r13d, -2
ac97snd_LBB112_25:
        shl rcx, 12
        lea r14, [playlist]
        add r14, rcx
        movzx ecx, byte[r15]
        xor r12d, r12d
        cmp ecx, 47
        je ac97snd_LBB112_34
        cmp ecx, 92
        je ac97snd_LBB112_34
        xor r12d, r12d
ac97snd_LBB112_28:
        mov ecx, r12d
ac97snd_LBB112_29:
        mov edx, ecx
        movzx edx, byte[rax + rdx]
        test edx, edx
        je ac97snd_LBB112_32
        inc ecx
        cmp edx, 47
        jne ac97snd_LBB112_29
        mov r12d, ecx
        jmp ac97snd_LBB112_28
ac97snd_LBB112_32:
        cmp r12d, 4095
        ja ac97snd_LBB112_51
        mov edx, r12d
        mov rdi, r14
        mov rsi, rax
        call memcpy
ac97snd_LBB112_34:
        mov eax, r13d
        xor ecx, ecx
        push 47
        pop rdx
        lea rsi, [cp1251_special]
ac97snd_LBB112_35:
        mov r9d, r12d
        cmp rax, rcx
        je ac97snd_LBB112_50
        mov r8b, byte[r15 + rcx]
        cmp r8b, 32
        jb ac97snd_LBB112_51
        cmp r8b, 58
        je ac97snd_LBB112_51
        lea edi, [r12 + 1]
        cmp edi, 4095
        ja ac97snd_LBB112_51
        cmp r8b, 92
        movzx r8d, r8b
        cmove r8d, edx
        test ebx, ebx
        je ac97snd_LBB112_49
        test r8b, r8b
        jns ac97snd_LBB112_49
        movzx r10d, r8b
        cmp r8b, -64
        jb ac97snd_LBB112_43
        add r10d, 848
        mov r8d, r10d
        jmp ac97snd_LBB112_44
ac97snd_LBB112_43:
        add r10d, -128
        movzx r8d, word[rsi + 2*r10]
ac97snd_LBB112_44:
        cmp r8d, 2048
        mov r10d, r12d
        sbb r10d, -1
        add r10d, 2
        cmp r10d, 4095
        ja ac97snd_LBB112_51
        mov r10d, r8d
        cmp r8d, 2048
        jb ac97snd_LBB112_47
        shr r10d, 12
        or r10b, -32
        mov byte[r14 + r9], r10b
        mov r9d, r8d
        shr r9d, 6
        and r9b, 63
        or r9b, -128
        add r12d, 2
        mov edi, edi
        mov byte[r14 + rdi], r9b
        mov edi, r12d
        jmp ac97snd_LBB112_48
ac97snd_LBB112_47:
        shr r10d, 6
        or r10b, -64
        mov byte[r14 + r9], r10b
ac97snd_LBB112_48:
        mov r12d, edi
        and r8b, 63
        or r8b, -128
        lea edi, [r12 + 1]
ac97snd_LBB112_49:
        mov r9d, r12d
        mov byte[r14 + r9], r8b
        inc rcx
        mov r12d, edi
        jmp ac97snd_LBB112_35
ac97snd_LBB112_50:
        mov byte[r14 + r9], 0
        inc dword[tracks]
        jmp ac97snd_LBB112_51
add_track:
        mov ecx, edx
ac97snd_LBB113_1:
        mov rax, rcx
        sub rcx, 1
        jb ac97snd_LBB113_2
        movzx edx, byte[rsi + rax - 1]
        cmp edx, 32
        je ac97snd_LBB113_1
        cmp edx, 9
        je ac97snd_LBB113_1
        jmp ac97snd_LBB113_5
ac97snd_LBB113_2:
        xor eax, eax
ac97snd_LBB113_5:
        mov eax, eax
        xor ecx, ecx
ac97snd_LBB113_6:
        mov r9, rax
        sub r9, rcx
        je ac97snd_LBB113_29
        movzx edx, byte[rsi + rcx]
        cmp edx, 32
        je ac97snd_LBB113_9
        cmp edx, 9
        jne ac97snd_LBB113_10
ac97snd_LBB113_9:
        inc rcx
        jmp ac97snd_LBB113_6
ac97snd_LBB113_10:
        cmp eax, ecx
        je ac97snd_LBB113_29
        mov r10b, byte[rsi + rcx]
        cmp r10b, 35
        sete dl
        mov r8d, dword[tracks]
        cmp r8d, 96
        sete r11b
        or r11b, dl
        jne ac97snd_LBB113_29
        xor edx, edx
        cmp r10b, 47
        jne ac97snd_LBB113_13
ac97snd_LBB113_21:
        lea r9d, [rax + rdx]
        sub r9d, ecx
        cmp r9d, 4095
        ja ac97snd_LBB113_29
        push rbp
        mov rbp, rsp
        push rbx
        mov r8d, r8d
        mov r10, r8
        shl r10, 12
        lea r9, [playlist]
        add r9, r10
        mov r10d, edx
        xor r11d, r11d
ac97snd_LBB113_23:
        cmp r10, r11
        je ac97snd_LBB113_24
        mov bl, byte[rdi + r11]
        mov byte[r9 + r11], bl
        inc r11
        jmp ac97snd_LBB113_23
ac97snd_LBB113_13:
        cmp r9d, 3
        jb ac97snd_LBB113_16
        lea r9d, [rcx + 1]
        cmp byte[rsi + r9], 58
        jne ac97snd_LBB113_16
        lea r9d, [rcx + 2]
        cmp byte[rsi + r9], 47
        je ac97snd_LBB113_21
ac97snd_LBB113_16:
        xor edx, edx
ac97snd_LBB113_17:
        mov r9d, edx
ac97snd_LBB113_18:
        mov r10d, r9d
        movzx r10d, byte[rdi + r10]
        test r10d, r10d
        je ac97snd_LBB113_21
        inc r9d
        cmp r10d, 47
        jne ac97snd_LBB113_18
        mov edx, r9d
        jmp ac97snd_LBB113_17
ac97snd_LBB113_24:
        push 47
        pop rdi
        pop rbx
        pop rbp
ac97snd_LBB113_25:
        mov r10d, edx
        cmp rcx, rax
        jae ac97snd_LBB113_28
        mov r11b, byte[rsi + rcx]
        cmp r11b, 32
        jb ac97snd_LBB113_29
        inc rcx
        cmp r11b, 92
        movzx r11d, r11b
        cmove r11d, edi
        inc edx
        mov byte[r9 + r10], r11b
        jmp ac97snd_LBB113_25
ac97snd_LBB113_28:
        mov byte[r9 + r10], 0
        inc r8d
        mov dword[tracks], r8d
ac97snd_LBB113_29:
        ret
emit_sample:
        push rbp
        mov rbp, rsp
        mov eax, dword[output_total]
        lea ecx, [rax + rax]
        lea rdx, [output]
        mov word[rdx + 2*rcx], di
        mov word[rdx + 2*rcx + 2], si
        inc eax
        mov dword[output_total], eax
        pop rbp
        ret
seek_track:
        cmp qword[fd], 0
        setns al
        mov esi, dword[track_format]
        test esi, esi
        setne cl
        and cl, al
        cmp cl, 1
        jne ac97snd_LBB115_9
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rax, qword[module]
        test rax, rax
        je ac97snd_LBB115_3
        movzx r14d, word[rax + 64]
        imul edi, r14d
        mov ecx, 1000
        mov eax, edi
        xor edx, edx
        div ecx
        mov ebx, eax
        lea r15d, [r14 - 1]
        xor edi, edi
        call reset_decoder
        cmp ebx, r14d
        mov rax, qword[module]
        cmovb r15d, ebx
        movzx ecx, r15b
        mov word[rax + 596], cx
        and word[rax + 598], 0
        and dword[rax + 592], 0
        jmp ac97snd_LBB115_6
ac97snd_LBB115_3:
        mov rdx, qword[data_end]
        mov rcx, qword[data_begin]
        sub rdx, rcx
        mov eax, edi
        imul rax, rdx
        mov edi, 1000
        xor edx, edx
        div rdi
        mov rdi, rax
        cmp esi, 2
        jne ac97snd_LBB115_5
        mov esi, dword[wave_bits]
        shr esi, 3
        imul esi, dword[wave_channels]
        mov rax, rdi
        xor edx, edx
        div rsi
        sub rdi, rdx
ac97snd_LBB115_5:
        add rdi, rcx
        call reset_decoder
ac97snd_LBB115_6:
        cmp dword[mode], 3
        jne ac97snd_LBB115_8
        mov dword[mode], 1
ac97snd_LBB115_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
ac97snd_LBB115_9:
        ret
toggle_playlist_window:
        cmp qword[playlist_input], 0
        jne close_playlist_window
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 104
        xorps xmm0, xmm0
        lea rdi, [rbp - 48]
        movaps dqword[rdi], xmm0
        movaps dqword[rbp - 32], xmm0
        call create_pipe
        test rax, rax
        jne ac97snd_LBB116_7
        lea rdi, [rbp - 32]
        call create_pipe
        test rax, rax
        je ac97snd_LBB116_3
ac97snd_LBB116_7:
        mov rdi, qword[rbp - 48]
        call close_pipe
        mov rdi, qword[rbp - 40]
        call close_pipe
        mov rdi, qword[rbp - 32]
        call close_pipe
        mov rdi, qword[rbp - 24]
        call close_pipe
        lea rax, [ac97snd_L_str_50]
        mov qword[message], rax
ac97snd_LBB116_8:
        add rsp, 104
        pop rbx
        pop rbp
        ret
ac97snd_LBB116_3:
        movaps xmm0, dqword[ac97snd_L__const_toggle_playlist_window_args+32]
        lea rdi, [rbp - 101]
        movaps dqword[rdi + 21], xmm0
        movaps xmm0, dqword[ac97snd_L__const_toggle_playlist_window_args+16]
        movaps dqword[rdi + 5], xmm0
        movaps xmm0, dqword[ac97snd_L__const_toggle_playlist_window_args]
        movaps dqword[rdi - 11], xmm0
        and qword[rdi + 37], 0
        mov rsi, qword[rbp - 48]
        call write_handle
        mov byte[rax], 32
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 24]
        call write_handle
        mov byte[rax], 0
        lea rdx, [ac97snd_L_str_49]
        push 10
        pop rdi
        lea rcx, [rbp - 112]
        xor esi, esi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle ac97snd_LBB116_7
        mov rbx, rax
        mov rdx, qword[rbp - 48]
        push 10
        pop rdi
        push 22
        pop rsi
        mov rcx, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        jne ac97snd_LBB116_7
        mov rdx, qword[rbp - 24]
        push 10
        pop rdi
        push 22
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne ac97snd_LBB116_7
        mov rax, qword[rbp - 32]
        mov qword[playlist_input], rax
        mov rax, qword[rbp - 40]
        mov qword[playlist_output], rax
        mov byte[playlist_dirty], 1
        jmp ac97snd_LBB116_8
write_handle:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
ac97snd_LBB117_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 32], dl
        cmp rsi, 9
        mov rsi, rax
        ja ac97snd_LBB117_1
        mov ecx, ecx
        mov rax, rcx
ac97snd_LBB117_3:
        sub rax, 1
        jb ac97snd_LBB117_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp ac97snd_LBB117_3
ac97snd_LBB117_5:
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
close_pipe:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je ac97snd_LBB118_1
        mov rdx, rdi
        push 10
        pop rdi
        push 21
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
ac97snd_LBB118_1:
        pop rbp
        ret
XM_PRESCAN_DATA_SIZE:
        db 20
ac97snd_L_str:
        db 76,73,66,88,77,73,70,255,0
ac97snd_L_str_1:
        db 69,120,116,101,110,100,101,100,32,77,111,100,117,108,101,58,32,0
ac97snd_L_str_2:
        db 16,0,0,0
ac97snd_L_str_3:
        db 83,67,82,77,0
ac97snd_L_str_4:
        db 77,46,75,46,0
ac97snd_L_str_5:
        db 77,33,75,33,0
ac97snd_L_str_6:
        db 70,76,84,52,0
ac97snd_L_str_7:
        db 67,68,56,49,0
ac97snd_L_str_8:
        db 79,67,84,65,0
ac97snd_L_str_9:
        db 79,75,84,65,0
ac97snd_L_str_10:
        db 70,76,84,56,0
ac97snd_L_str_11:
        db 67,72,78,0
ac97snd_L_str_12:
        db 67,72,0
ac97snd_L_str_13:
        db 67,78,0
ac97snd_L_str_14:
        db 84,68,90,0
ac97snd_L_str_15:
        db 1 dup 0
ac97snd_L_str_16:
        db 45,45,112,108,97,121,108,105,115,116,32,0
ac97snd_L_str_17:
        db 65,67,57,55,115,110,100,0
        align 4
hdr_sample_rate_hz.g_hz:
        dd 44100
        dd 48000
        dd 32000
        align 16
hdr_bitrate_kbps.halfrate:
        db 0,4,8,12,16,20,24,28,32,40,48,56,64,72,80
        db 0,4,8,12,16,20,24,28,32,40,48,56,64,72,80
        db 0,16,24,28,32,40,48,56,64,72,80,88,96,112,128
        db 0,16,20,24,28,32,40,48,56,64,80,96,112,128,160
        db 0,16,24,28,32,40,48,56,64,80,96,112,128,160,192
        db 0,16,32,48,64,80,96,112,128,144,160,176,192,208,224
        align 16
L3_read_side_info.g_scf_long:
        db 6,6,6,6,6,6,8,10,12,14,16,20,24,28,32,38,46,52,60,68,58,54,0
        db 12,12,12,12,12,12,16,20,24,28,32,40,48,56,64,76,90,2,2,2,2,2,0
        db 6,6,6,6,6,6,8,10,12,14,16,20,24,28,32,38,46,52,60,68,58,54,0
        db 6,6,6,6,6,6,8,10,12,14,16,18,22,26,32,38,46,54,62,70,76,36,0
        db 6,6,6,6,6,6,8,10,12,14,16,20,24,28,32,38,46,52,60,68,58,54,0
        db 4,4,4,4,4,4,6,6,8,8,10,12,16,20,24,28,34,42,50,54,76,158,0
        db 4,4,4,4,4,4,6,6,6,8,10,12,16,18,22,28,34,40,46,54,54,192,0
        db 4,4,4,4,4,4,6,6,8,10,12,16,20,24,30,38,46,56,68,84,102,26,0
        align 16
L3_read_side_info.g_scf_short:
        db 4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,30,30,30,40,40,40,18,18,18,0
        db 8,8,8,8,8,8,8,8,8,12,12,12,16,16,16,20,20,20,24,24,24,28,28,28,36,36,36,2,2,2,2,2,2,2,2,2,26,26,26,0
        db 4,4,4,4,4,4,4,4,4,6,6,6,6,6,6,8,8,8,10,10,10,14,14,14,18,18,18,26,26,26,32,32,32,42,42,42,18,18,18,0
        db 4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,32,32,32,44,44,44,12,12,12,0
        db 4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,30,30,30,40,40,40,18,18,18,0
        db 4,4,4,4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,22,22,22,30,30,30,56,56,56,0
        db 4,4,4,4,4,4,4,4,4,4,4,4,6,6,6,6,6,6,10,10,10,12,12,12,14,14,14,16,16,16,20,20,20,26,26,26,66,66,66,0
        db 4,4,4,4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,12,12,12,16,16,16,20,20,20,26,26,26,34,34,34,42,42,42,12,12,12,0
        align 16
L3_read_side_info.g_scf_mixed:
        db 6,6,6,6,6,6,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,30,30,30,40,40,40,18,18,18,0,0,0,0
        db 12,12,12,4,4,4,8,8,8,12,12,12,16,16,16,20,20,20,24,24,24,28,28,28,36,36,36,2,2,2,2,2,2,2,2,2,26,26,26,0
        db 6,6,6,6,6,6,6,6,6,6,6,6,8,8,8,10,10,10,14,14,14,18,18,18,26,26,26,32,32,32,42,42,42,18,18,18,0,0,0,0
        db 6,6,6,6,6,6,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,32,32,32,44,44,44,12,12,12,0,0,0,0
        db 6,6,6,6,6,6,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,30,30,30,40,40,40,18,18,18,0,0,0,0
        db 4,4,4,4,4,4,6,6,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,22,22,22,30,30,30,56,56,56,0,0
        db 4,4,4,4,4,4,6,6,4,4,4,6,6,6,6,6,6,10,10,10,12,12,12,14,14,14,16,16,16,20,20,20,26,26,26,66,66,66,0,0
        db 4,4,4,4,4,4,6,6,4,4,4,6,6,6,8,8,8,12,12,12,16,16,16,20,20,20,26,26,26,34,34,34,42,42,42,12,12,12,0,0
        align 16
L3_decode_scalefactors.g_scf_partitions:
        db 6,5,5,5,6,5,5,5,6,5,7,3,11,10,0,0,7,7,7,0,6,6,6,3,8,8,5,0
        db 8,9,6,12,6,9,9,9,6,9,12,6,15,18,0,0,6,15,12,0,6,12,9,6,6,18,9,0
        db 9,9,6,12,9,9,9,9,9,9,12,6,18,18,0,0,12,12,12,0,12,9,9,6,15,12,9,0
        align 16
L3_decode_scalefactors.g_scfc_decode:
        db 0,1,2,3,12,5,6,7,9,10,11,13,14,15,18,19
        align 16
L3_decode_scalefactors.g_mod:
        db 5,5,4,4,5,5,4,1,4,3,1,1,5,6,6,1,4,4,4,1,4,3,1,1
L3_decode_scalefactors.g_preamp:
        db 1,1,1,1,2,2,3,3,3,2
        align 16
L3_ldexp_q2.g_expfrac:
        dd 0x30800000
        dd 0x305744fd
        dd 0x303504f3
        dd 0x301837f0
        align 16
L3_huffman.tabs:
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 785
        dw 785
        dw 785
        dw 785
        dw 784
        dw 784
        dw 784
        dw 784
        dw 513
        dw 513
        dw 513
        dw 513
        dw 513
        dw 513
        dw 513
        dw 513
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 65281
        dw 1313
        dw 1298
        dw 1282
        dw 785
        dw 785
        dw 785
        dw 785
        dw 784
        dw 784
        dw 784
        dw 784
        dw 769
        dw 769
        dw 769
        dw 769
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 290
        dw 288
        dw 65281
        dw 1313
        dw 1298
        dw 1282
        dw 769
        dw 769
        dw 769
        dw 769
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 528
        dw 528
        dw 528
        dw 528
        dw 528
        dw 528
        dw 528
        dw 528
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 290
        dw 288
        dw 65283
        dw 65218
        dw 65185
        dw 65169
        dw 785
        dw 785
        dw 785
        dw 785
        dw 784
        dw 784
        dw 784
        dw 784
        dw 769
        dw 769
        dw 769
        dw 769
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 819
        dw 818
        dw 547
        dw 547
        dw 275
        dw 275
        dw 275
        dw 275
        dw 561
        dw 560
        dw 515
        dw 546
        dw 289
        dw 274
        dw 288
        dw 258
        dw 65282
        dw 65249
        dw 1329
        dw 1299
        dw 1314
        dw 1312
        dw 1057
        dw 1057
        dw 1042
        dw 1042
        dw 1026
        dw 1026
        dw 784
        dw 784
        dw 784
        dw 784
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 769
        dw 769
        dw 769
        dw 769
        dw 768
        dw 768
        dw 768
        dw 768
        dw 563
        dw 560
        dw 306
        dw 306
        dw 291
        dw 259
        dw 65284
        dw 65123
        dw 65059
        dw 64994
        dw 1298
        dw 64961
        dw 1041
        dw 1041
        dw 784
        dw 784
        dw 784
        dw 784
        dw 769
        dw 769
        dw 769
        dw 769
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 65153
        dw 65137
        dw 1107
        dw 1092
        dw 1106
        dw 1061
        dw 849
        dw 849
        dw 789
        dw 789
        dw 1104
        dw 1091
        dw 773
        dw 773
        dw 1076
        dw 1075
        dw 341
        dw 340
        dw 325
        dw 309
        dw 834
        dw 804
        dw 577
        dw 577
        dw 532
        dw 532
        dw 516
        dw 516
        dw 832
        dw 818
        dw 803
        dw 816
        dw 561
        dw 561
        dw 531
        dw 531
        dw 515
        dw 546
        dw 289
        dw 289
        dw 288
        dw 258
        dw 65284
        dw 65107
        dw 65043
        dw 64977
        dw 1057
        dw 1057
        dw 1042
        dw 1042
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 529
        dw 784
        dw 784
        dw 784
        dw 784
        dw 769
        dw 769
        dw 769
        dw 769
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 65154
        dw 1077
        dw 65121
        dw 1106
        dw 1061
        dw 1104
        dw 849
        dw 849
        dw 789
        dw 789
        dw 1091
        dw 1076
        dw 1029
        dw 1075
        dw 834
        dw 834
        dw 597
        dw 581
        dw 340
        dw 340
        dw 339
        dw 324
        dw 804
        dw 833
        dw 532
        dw 532
        dw 832
        dw 772
        dw 818
        dw 803
        dw 817
        dw 787
        dw 816
        dw 771
        dw 290
        dw 290
        dw 290
        dw 290
        dw 288
        dw 258
        dw 65283
        dw 65187
        dw 65122
        dw 65089
        dw 65073
        dw 1329
        dw 1299
        dw 65057
        dw 1314
        dw 1312
        dw 1057
        dw 1057
        dw 1042
        dw 1042
        dw 1026
        dw 1026
        dw 785
        dw 785
        dw 785
        dw 785
        dw 784
        dw 784
        dw 784
        dw 784
        dw 769
        dw 769
        dw 769
        dw 769
        dw 768
        dw 768
        dw 768
        dw 768
        dw 65217
        dw 851
        dw 821
        dw 65201
        dw 836
        dw 850
        dw 805
        dw 849
        dw 341
        dw 340
        dw 325
        dw 336
        dw 533
        dw 533
        dw 579
        dw 579
        dw 564
        dw 564
        dw 773
        dw 832
        dw 578
        dw 548
        dw 563
        dw 516
        dw 321
        dw 276
        dw 306
        dw 291
        dw 304
        dw 259
        dw 65285
        dw 64964
        dw 64803
        dw 64706
        dw 64673
        dw 64657
        dw 1041
        dw 1041
        dw 784
        dw 784
        dw 784
        dw 784
        dw 769
        dw 769
        dw 769
        dw 769
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 65025
        dw 65009
        dw 64993
        dw 1396
        dw 1351
        dw 1381
        dw 1366
        dw 1395
        dw 1335
        dw 1380
        dw 64977
        dw 1334
        dw 1138
        dw 1138
        dw 1063
        dw 1063
        dw 1350
        dw 1392
        dw 1031
        dw 1031
        dw 1062
        dw 1062
        dw 1364
        dw 1363
        dw 1120
        dw 1120
        dw 1333
        dw 1348
        dw 881
        dw 881
        dw 881
        dw 881
        dw 375
        dw 374
        dw 359
        dw 373
        dw 343
        dw 358
        dw 341
        dw 325
        dw 791
        dw 791
        dw 1123
        dw 1122
        dw 64833
        dw 1105
        dw 1045
        dw 64817
        dw 865
        dw 865
        dw 790
        dw 790
        dw 774
        dw 774
        dw 1104
        dw 1029
        dw 338
        dw 293
        dw 323
        dw 308
        dw 64737
        dw 64721
        dw 833
        dw 788
        dw 772
        dw 818
        dw 803
        dw 816
        dw 322
        dw 292
        dw 307
        dw 320
        dw 561
        dw 531
        dw 515
        dw 546
        dw 289
        dw 274
        dw 288
        dw 258
        dw 65285
        dw 65011
        dw 64931
        dw 64851
        dw 64771
        dw 64705
        dw 64690
        dw 1298
        dw 1057
        dw 1057
        dw 1312
        dw 1282
        dw 785
        dw 785
        dw 785
        dw 785
        dw 784
        dw 784
        dw 784
        dw 784
        dw 769
        dw 769
        dw 769
        dw 769
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 512
        dw 1399
        dw 1398
        dw 1383
        dw 1367
        dw 1382
        dw 1396
        dw 1351
        dw 65025
        dw 1381
        dw 1366
        dw 1139
        dw 1139
        dw 1079
        dw 1079
        dw 1124
        dw 1124
        dw 1364
        dw 1349
        dw 1363
        dw 1333
        dw 882
        dw 882
        dw 882
        dw 882
        dw 807
        dw 807
        dw 807
        dw 807
        dw 1094
        dw 1094
        dw 1136
        dw 1136
        dw 373
        dw 341
        dw 535
        dw 535
        dw 881
        dw 775
        dw 867
        dw 822
        dw 774
        dw 64945
        dw 324
        dw 338
        dw 64865
        dw 849
        dw 550
        dw 550
        dw 866
        dw 864
        dw 609
        dw 609
        dw 293
        dw 336
        dw 534
        dw 534
        dw 789
        dw 835
        dw 773
        dw 64785
        dw 834
        dw 804
        dw 308
        dw 307
        dw 833
        dw 788
        dw 832
        dw 772
        dw 562
        dw 562
        dw 547
        dw 547
        dw 305
        dw 275
        dw 560
        dw 515
        dw 290
        dw 290
        dw 65284
        dw 65139
        dw 65059
        dw 64979
        dw 64914
        dw 64883
        dw 64817
        dw 64801
        dw 64786
        dw 1329
        dw 1299
        dw 1314
        dw 1057
        dw 1057
        dw 1042
        dw 1042
        dw 1312
        dw 1282
        dw 1024
        dw 1024
        dw 785
        dw 785
        dw 785
        dw 785
        dw 784
        dw 784
        dw 784
        dw 784
        dw 769
        dw 769
        dw 769
        dw 769
        dw 65153
        dw 1127
        dw 1141
        dw 1111
        dw 1126
        dw 1140
        dw 1095
        dw 1110
        dw 869
        dw 869
        dw 883
        dw 883
        dw 1079
        dw 1109
        dw 882
        dw 882
        dw 375
        dw 374
        dw 807
        dw 868
        dw 838
        dw 881
        dw 791
        dw 65073
        dw 867
        dw 822
        dw 368
        dw 263
        dw 852
        dw 837
        dw 836
        dw 64993
        dw 610
        dw 610
        dw 550
        dw 550
        dw 352
        dw 336
        dw 534
        dw 534
        dw 865
        dw 774
        dw 851
        dw 821
        dw 850
        dw 805
        dw 593
        dw 533
        dw 579
        dw 564
        dw 773
        dw 832
        dw 578
        dw 578
        dw 548
        dw 548
        dw 577
        dw 577
        dw 307
        dw 276
        dw 306
        dw 291
        dw 516
        dw 560
        dw 259
        dw 259
        dw 65286
        dw 63429
        dw 63029
        dw 62772
        dw 62627
        dw 62562
        dw 62529
        dw 62513
        dw 1041
        dw 1041
        dw 1040
        dw 1040
        dw 769
        dw 769
        dw 769
        dw 769
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 64769
        dw 64484
        dw 64323
        dw 64259
        dw 64178
        dw 64131
        dw 64067
        dw 64001
        dw 63986
        dw 63954
        dw 63922
        dw 63889
        dw 63874
        dw 63842
        dw 63810
        dw 63777
        dw 63762
        dw 63729
        dw 63714
        dw 63682
        dw 63650
        dw 1565
        dw 63617
        dw 63601
        dw 63585
        dw 63569
        dw 1731
        dw 1730
        dw 1580
        dw 1717
        dw 63553
        dw 1729
        dw 1564
        dw 63537
        dw 1548
        dw 63521
        dw 63505
        dw 1715
        dw 1595
        dw 63489
        dw 1714
        dw 63473
        dw 1610
        dw 63457
        dw 1609
        dw 63441
        dw 1323
        dw 1323
        dw 1457
        dw 1457
        dw 1307
        dw 1307
        dw 1712
        dw 1547
        dw 1641
        dw 1700
        dw 1699
        dw 1594
        dw 1685
        dw 1625
        dw 1442
        dw 1442
        dw 1322
        dw 1322
        dw 64756
        dw 64563
        dw 64626
        dw 1279
        dw 1278
        dw 1277
        dw 1262
        dw 1276
        dw 1261
        dw 1275
        dw 1215
        dw 1260
        dw 1229
        dw 64577
        dw 974
        dw 974
        dw 989
        dw 989
        dw 64593
        dw 735
        dw 478
        dw 478
        dw 495
        dw 463
        dw 506
        dw 414
        dw 64497
        dw 1003
        dw 958
        dw 1017
        dw 927
        dw 942
        dw 987
        dw 957
        dw 431
        dw 476
        dw 1272
        dw 1167
        dw 1228
        dw 64353
        dw 1256
        dw 64337
        dw 895
        dw 895
        dw 941
        dw 941
        dw 1242
        dw 1227
        dw 1212
        dw 1135
        dw 1014
        dw 1014
        dw 490
        dw 489
        dw 503
        dw 487
        dw 910
        dw 1013
        dw 985
        dw 925
        dw 863
        dw 894
        dw 970
        dw 955
        dw 1012
        dw 847
        dw 64193
        dw 831
        dw 755
        dw 755
        dw 984
        dw 909
        dw 428
        dw 366
        dw 754
        dw 559
        dw 64145
        dw 752
        dw 486
        dw 457
        dw 924
        dw 997
        dw 698
        dw 698
        dw 983
        dw 893
        dw 740
        dw 740
        dw 908
        dw 877
        dw 739
        dw 739
        dw 667
        dw 667
        dw 953
        dw 938
        dw 497
        dw 287
        dw 271
        dw 271
        dw 683
        dw 606
        dw 590
        dw 712
        dw 726
        dw 574
        dw 302
        dw 302
        dw 738
        dw 736
        dw 481
        dw 286
        dw 526
        dw 725
        dw 605
        dw 711
        dw 636
        dw 724
        dw 696
        dw 651
        dw 589
        dw 681
        dw 666
        dw 710
        dw 364
        dw 467
        dw 573
        dw 695
        dw 466
        dw 466
        dw 301
        dw 465
        dw 379
        dw 379
        dw 709
        dw 604
        dw 665
        dw 679
        dw 316
        dw 316
        dw 634
        dw 633
        dw 436
        dw 436
        dw 464
        dw 269
        dw 424
        dw 394
        dw 452
        dw 332
        dw 438
        dw 363
        dw 347
        dw 408
        dw 393
        dw 448
        dw 331
        dw 422
        dw 362
        dw 407
        dw 392
        dw 421
        dw 346
        dw 406
        dw 391
        dw 376
        dw 375
        dw 359
        dw 1441
        dw 1306
        dw 63169
        dw 1290
        dw 63153
        dw 1337
        dw 63137
        dw 63121
        dw 1426
        dw 1321
        dw 63105
        dw 1411
        dw 1336
        dw 63089
        dw 63073
        dw 63057
        dw 1169
        dw 1169
        dw 1049
        dw 1049
        dw 1424
        dw 1289
        dw 1412
        dw 1352
        dw 1319
        dw 63041
        dw 1154
        dw 1154
        dw 1064
        dw 1064
        dw 1153
        dw 1153
        dw 416
        dw 390
        dw 360
        dw 404
        dw 403
        dw 389
        dw 344
        dw 374
        dw 373
        dw 343
        dw 358
        dw 372
        dw 327
        dw 357
        dw 342
        dw 311
        dw 356
        dw 326
        dw 1395
        dw 1394
        dw 1137
        dw 1137
        dw 1047
        dw 1047
        dw 1365
        dw 1392
        dw 1287
        dw 1379
        dw 1334
        dw 1364
        dw 1349
        dw 1378
        dw 1318
        dw 1363
        dw 792
        dw 792
        dw 792
        dw 792
        dw 1152
        dw 1152
        dw 1032
        dw 1032
        dw 1121
        dw 1121
        dw 1046
        dw 1046
        dw 1120
        dw 1120
        dw 1030
        dw 1030
        dw 62641
        dw 1106
        dw 1061
        dw 1104
        dw 849
        dw 849
        dw 789
        dw 789
        dw 1091
        dw 1076
        dw 1029
        dw 1090
        dw 1060
        dw 1075
        dw 833
        dw 833
        dw 309
        dw 324
        dw 532
        dw 532
        dw 832
        dw 772
        dw 818
        dw 803
        dw 561
        dw 561
        dw 531
        dw 560
        dw 515
        dw 546
        dw 289
        dw 274
        dw 288
        dw 258
        dw 65286
        dw 64357
        dw 63957
        dw 63700
        dw 63540
        dw 63412
        dw 63283
        dw 63203
        dw 63123
        dw 63059
        dw 62994
        dw 62962
        dw 62929
        dw 62914
        dw 62881
        dw 1314
        dw 1313
        dw 1298
        dw 1312
        dw 1282
        dw 785
        dw 785
        dw 785
        dw 785
        dw 1040
        dw 1040
        dw 1025
        dw 1025
        dw 768
        dw 768
        dw 768
        dw 768
        dw 64770
        dw 64738
        dw 64706
        dw 64674
        dw 64641
        dw 64625
        dw 64609
        dw 64593
        dw 64577
        dw 64561
        dw 64545
        dw 64529
        dw 64513
        dw 64497
        dw 64481
        dw 64466
        dw 1724
        dw 1647
        dw 64433
        dw 64417
        dw 1631
        dw 1767
        dw 1662
        dw 1738
        dw 1708
        dw 1723
        dw 64401
        dw 1780
        dw 1615
        dw 1779
        dw 1599
        dw 1677
        dw 1646
        dw 1778
        dw 1583
        dw 64385
        dw 1777
        dw 1567
        dw 1737
        dw 1692
        dw 1765
        dw 1722
        dw 1707
        dw 1630
        dw 1751
        dw 1661
        dw 1764
        dw 1614
        dw 1736
        dw 1676
        dw 1763
        dw 1750
        dw 1645
        dw 1598
        dw 1721
        dw 1691
        dw 1762
        dw 1706
        dw 1582
        dw 1761
        dw 1566
        dw 64369
        dw 1749
        dw 1629
        dw 767
        dw 766
        dw 751
        dw 765
        dw 494
        dw 494
        dw 735
        dw 764
        dw 719
        dw 749
        dw 734
        dw 763
        dw 447
        dw 447
        dw 748
        dw 718
        dw 477
        dw 506
        dw 431
        dw 491
        dw 446
        dw 476
        dw 461
        dw 505
        dw 415
        dw 430
        dw 475
        dw 445
        dw 504
        dw 399
        dw 460
        dw 489
        dw 414
        dw 503
        dw 383
        dw 474
        dw 429
        dw 459
        dw 502
        dw 502
        dw 746
        dw 752
        dw 488
        dw 398
        dw 501
        dw 473
        dw 413
        dw 472
        dw 486
        dw 271
        dw 480
        dw 270
        dw 64097
        dw 64081
        dw 1357
        dw 64065
        dw 64049
        dw 64033
        dw 1341
        dw 1325
        dw 64017
        dw 1489
        dw 1463
        dw 1403
        dw 1309
        dw 64001
        dw 1372
        dw 1448
        dw 1418
        dw 1476
        dw 1356
        dw 1462
        dw 1387
        dw 63985
        dw 1475
        dw 1340
        dw 1447
        dw 1402
        dw 1386
        dw 63969
        dw 1068
        dw 1068
        dw 1474
        dw 1461
        dw 455
        dw 380
        dw 468
        dw 440
        dw 395
        dw 425
        dw 410
        dw 454
        dw 364
        dw 467
        dw 466
        dw 464
        dw 453
        dw 269
        dw 409
        dw 448
        dw 268
        dw 432
        dw 1371
        dw 1473
        dw 1432
        dw 1417
        dw 1308
        dw 1460
        dw 1355
        dw 1446
        dw 1459
        dw 1431
        dw 1083
        dw 1083
        dw 1401
        dw 1416
        dw 1458
        dw 1445
        dw 1067
        dw 1067
        dw 1370
        dw 1457
        dw 1051
        dw 1051
        dw 1291
        dw 1430
        dw 1385
        dw 1444
        dw 1354
        dw 1415
        dw 1400
        dw 1443
        dw 1082
        dw 1082
        dw 1173
        dw 1113
        dw 1186
        dw 1066
        dw 1185
        dw 1050
        dw 63569
        dw 1158
        dw 1128
        dw 1172
        dw 1097
        dw 1171
        dw 1081
        dw 63553
        dw 1157
        dw 1112
        dw 416
        dw 266
        dw 375
        dw 400
        dw 1170
        dw 1142
        dw 1127
        dw 1065
        dw 793
        dw 793
        dw 1169
        dw 1033
        dw 1156
        dw 1096
        dw 1141
        dw 1111
        dw 1155
        dw 1080
        dw 1126
        dw 1140
        dw 898
        dw 898
        dw 808
        dw 808
        dw 897
        dw 897
        dw 792
        dw 792
        dw 1095
        dw 1152
        dw 1032
        dw 1125
        dw 1110
        dw 1139
        dw 1079
        dw 1124
        dw 882
        dw 807
        dw 838
        dw 881
        dw 853
        dw 791
        dw 63217
        dw 867
        dw 368
        dw 263
        dw 822
        dw 852
        dw 837
        dw 866
        dw 806
        dw 865
        dw 63137
        dw 851
        dw 352
        dw 262
        dw 534
        dw 534
        dw 821
        dw 836
        dw 594
        dw 594
        dw 549
        dw 549
        dw 593
        dw 593
        dw 533
        dw 533
        dw 848
        dw 773
        dw 579
        dw 579
        dw 564
        dw 578
        dw 548
        dw 563
        dw 276
        dw 276
        dw 577
        dw 576
        dw 306
        dw 291
        dw 516
        dw 560
        dw 305
        dw 305
        dw 275
        dw 259
        dw 65285
        dw 64644
        dw 63478
        dw 62916
        dw 62708
        dw 62579
        dw 62513
        dw 62497
        dw 1041
        dw 1041
        dw 1040
        dw 1040
        dw 769
        dw 769
        dw 769
        dw 769
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 256
        dw 65025
        dw 65009
        dw 64993
        dw 64977
        dw 1530
        dw 64961
        dw 64945
        dw 1528
        dw 1527
        dw 1407
        dw 1526
        dw 1391
        dw 1023
        dw 1023
        dw 1023
        dw 1023
        dw 1525
        dw 1375
        dw 1268
        dw 1268
        dw 1103
        dw 1103
        dw 1087
        dw 1087
        dw 1039
        dw 1039
        dw 1523
        dw 64932
        dw 815
        dw 815
        dw 815
        dw 815
        dw 510
        dw 495
        dw 509
        dw 479
        dw 508
        dw 463
        dw 507
        dw 447
        dw 431
        dw 505
        dw 415
        dw 399
        dw 64802
        dw 64754
        dw 1262
        dw 64721
        dw 1259
        dw 1244
        dw 64705
        dw 1258
        dw 1228
        dw 64689
        dw 64673
        dw 1196
        dw 64657
        dw 1253
        dw 987
        dw 987
        dw 748
        dw 64769
        dw 493
        dw 493
        dw 462
        dw 477
        dw 414
        dw 414
        dw 686
        dw 669
        dw 478
        dw 446
        dw 461
        dw 445
        dw 474
        dw 429
        dw 487
        dw 458
        dw 412
        dw 471
        dw 1266
        dw 1264
        dw 1009
        dw 1009
        dw 799
        dw 799
        dw 64517
        dw 64260
        dw 64084
        dw 63955
        dw 63859
        dw 63779
        dw 63715
        dw 63650
        dw 63603
        dw 63539
        dw 1257
        dw 1257
        dw 1483
        dw 1468
        dw 1512
        dw 1422
        dw 1497
        dw 1406
        dw 1467
        dw 1496
        dw 1421
        dw 1510
        dw 1134
        dw 1134
        dw 1225
        dw 1225
        dw 1466
        dw 1451
        dw 1374
        dw 1405
        dw 1252
        dw 1252
        dw 1358
        dw 1480
        dw 1164
        dw 1164
        dw 1251
        dw 1251
        dw 1238
        dw 1238
        dw 1389
        dw 1465
        dw 64129
        dw 1054
        dw 1101
        dw 64113
        dw 1207
        dw 64097
        dw 830
        dw 830
        dw 1248
        dw 1038
        dw 1237
        dw 1117
        dw 1223
        dw 1148
        dw 1236
        dw 1208
        dw 411
        dw 426
        dw 395
        dw 410
        dw 379
        dw 269
        dw 1193
        dw 1222
        dw 1132
        dw 1235
        dw 1221
        dw 1116
        dw 976
        dw 976
        dw 1192
        dw 1162
        dw 1177
        dw 1220
        dw 1131
        dw 1191
        dw 963
        dw 963
        dw 63889
        dw 961
        dw 780
        dw 63873
        dw 558
        dw 558
        dw 994
        dw 993
        dw 437
        dw 408
        dw 393
        dw 407
        dw 829
        dw 978
        dw 813
        dw 797
        dw 947
        dw 63793
        dw 721
        dw 721
        dw 377
        dw 392
        dw 844
        dw 950
        dw 828
        dw 890
        dw 706
        dw 706
        dw 812
        dw 859
        dw 796
        dw 960
        dw 948
        dw 843
        dw 934
        dw 874
        dw 571
        dw 571
        dw 63617
        dw 690
        dw 555
        dw 689
        dw 421
        dw 346
        dw 539
        dw 539
        dw 944
        dw 779
        dw 918
        dw 873
        dw 932
        dw 842
        dw 903
        dw 888
        dw 570
        dw 570
        dw 931
        dw 917
        dw 674
        dw 674
        dw 62961
        dw 1562
        dw 62945
        dw 1609
        dw 62929
        dw 1654
        dw 1322
        dw 1322
        dw 1441
        dw 1441
        dw 1696
        dw 1546
        dw 1683
        dw 1593
        dw 1669
        dw 1624
        dw 1426
        dw 1426
        dw 1321
        dw 1321
        dw 1639
        dw 1680
        dw 1425
        dw 1425
        dw 1305
        dw 1305
        dw 1545
        dw 1668
        dw 1608
        dw 1623
        dw 1667
        dw 1592
        dw 1638
        dw 1666
        dw 1320
        dw 1320
        dw 1652
        dw 1607
        dw 1409
        dw 1409
        dw 1304
        dw 1304
        dw 1288
        dw 1288
        dw 1664
        dw 1637
        dw 1395
        dw 1395
        dw 1335
        dw 1335
        dw 1622
        dw 1636
        dw 1394
        dw 1394
        dw 1319
        dw 1319
        dw 1606
        dw 1621
        dw 1392
        dw 1392
        dw 1137
        dw 1137
        dw 1137
        dw 1137
        dw 345
        dw 390
        dw 360
        dw 375
        dw 404
        dw 373
        dw 1047
        dw 62785
        dw 62769
        dw 62753
        dw 1062
        dw 1121
        dw 1046
        dw 62737
        dw 1077
        dw 62721
        dw 1106
        dw 1061
        dw 789
        dw 789
        dw 1105
        dw 1104
        dw 263
        dw 355
        dw 310
        dw 340
        dw 325
        dw 354
        dw 352
        dw 262
        dw 339
        dw 324
        dw 1091
        dw 1076
        dw 1029
        dw 1090
        dw 1060
        dw 1075
        dw 833
        dw 833
        dw 788
        dw 788
        dw 1088
        dw 1028
        dw 818
        dw 818
        dw 803
        dw 803
        dw 561
        dw 561
        dw 531
        dw 531
        dw 816
        dw 771
        dw 546
        dw 546
        dw 289
        dw 274
        dw 288
        dw 258
        dw 65283
        dw 65219
        dw 65155
        dw 65090
        dw 65058
        dw 65027
        dw 1279
        dw 1279
        dw 64725
        dw 64357
        dw 64085
        dw 63780
        dw 63636
        dw 63508
        dw 63347
        dw 63283
        dw 63203
        dw 63122
        dw 63091
        dw 63025
        dw 63010
        dw 1313
        dw 1298
        dw 62977
        dw 1041
        dw 1041
        dw 1040
        dw 1040
        dw 1025
        dw 1025
        dw 1024
        dw 1024
        dw 1022
        dw 1007
        dw 1021
        dw 991
        dw 1020
        dw 975
        dw 1019
        dw 959
        dw 687
        dw 687
        dw 1018
        dw 1017
        dw 671
        dw 671
        dw 655
        dw 655
        dw 1016
        dw 1015
        dw 639
        dw 639
        dw 758
        dw 758
        dw 623
        dw 623
        dw 757
        dw 607
        dw 756
        dw 591
        dw 755
        dw 575
        dw 754
        dw 559
        dw 543
        dw 543
        dw 1009
        dw 783
        dw 64961
        dw 64915
        dw 64851
        dw 64787
        dw 496
        dw 64946
        dw 750
        dw 749
        dw 734
        dw 748
        dw 974
        dw 989
        dw 1003
        dw 958
        dw 988
        dw 973
        dw 1002
        dw 942
        dw 987
        dw 957
        dw 972
        dw 1001
        dw 926
        dw 986
        dw 941
        dw 971
        dw 956
        dw 1000
        dw 910
        dw 985
        dw 925
        dw 999
        dw 894
        dw 970
        dw 64465
        dw 64449
        dw 64434
        dw 1390
        dw 64401
        dw 1436
        dw 1509
        dw 1451
        dw 1374
        dw 64385
        dw 1405
        dw 1358
        dw 1480
        dw 1420
        dw 64369
        dw 1507
        dw 1494
        dw 1389
        dw 1342
        dw 1465
        dw 1435
        dw 1450
        dw 1326
        dw 1505
        dw 1310
        dw 1493
        dw 1373
        dw 1479
        dw 1404
        dw 1492
        dw 1464
        dw 1419
        dw 428
        dw 443
        dw 472
        dw 397
        dw 736
        dw 526
        dw 464
        dw 464
        dw 486
        dw 457
        dw 442
        dw 471
        dw 484
        dw 482
        dw 1357
        dw 1449
        dw 1434
        dw 1478
        dw 1388
        dw 1491
        dw 1341
        dw 1490
        dw 1325
        dw 1489
        dw 1463
        dw 1403
        dw 1309
        dw 1477
        dw 1372
        dw 1448
        dw 1418
        dw 1433
        dw 1476
        dw 1356
        dw 1462
        dw 1387
        dw 64097
        dw 1475
        dw 1340
        dw 1447
        dw 1402
        dw 1474
        dw 1324
        dw 1461
        dw 1371
        dw 1473
        dw 269
        dw 448
        dw 1432
        dw 1417
        dw 1308
        dw 1460
        dw 63825
        dw 1459
        dw 63809
        dw 1441
        dw 1099
        dw 1099
        dw 1446
        dw 1386
        dw 1431
        dw 1401
        dw 63793
        dw 1289
        dw 1083
        dw 1083
        dw 1160
        dw 1160
        dw 1458
        dw 1445
        dw 1067
        dw 1067
        dw 1370
        dw 1457
        dw 1307
        dw 1430
        dw 1129
        dw 1129
        dw 1098
        dw 1098
        dw 268
        dw 432
        dw 267
        dw 416
        dw 266
        dw 400
        dw 63649
        dw 1144
        dw 1187
        dw 1082
        dw 1173
        dw 1113
        dw 1186
        dw 1066
        dw 1050
        dw 1158
        dw 1128
        dw 1143
        dw 1172
        dw 1097
        dw 1171
        dw 1081
        dw 420
        dw 391
        dw 1157
        dw 1112
        dw 1170
        dw 1142
        dw 1127
        dw 1065
        dw 1169
        dw 1049
        dw 1156
        dw 1096
        dw 1141
        dw 1111
        dw 1155
        dw 1080
        dw 1126
        dw 1154
        dw 1064
        dw 1153
        dw 1140
        dw 1095
        dw 1048
        dw 63377
        dw 1125
        dw 1110
        dw 1137
        dw 63361
        dw 823
        dw 823
        dw 1139
        dw 1138
        dw 807
        dw 807
        dw 384
        dw 264
        dw 368
        dw 263
        dw 868
        dw 838
        dw 853
        dw 791
        dw 867
        dw 822
        dw 852
        dw 837
        dw 866
        dw 806
        dw 865
        dw 790
        dw 63217
        dw 851
        dw 821
        dw 836
        dw 352
        dw 262
        dw 850
        dw 805
        dw 849
        dw 63137
        dw 533
        dw 533
        dw 835
        dw 820
        dw 336
        dw 261
        dw 578
        dw 548
        dw 563
        dw 577
        dw 532
        dw 532
        dw 832
        dw 772
        dw 562
        dw 562
        dw 547
        dw 547
        dw 305
        dw 275
        dw 560
        dw 515
        dw 290
        dw 290
        dw 288
        dw 258
        align 16
L3_huffman.tab32:
        db 130,162,193,209,44,28,76,140,9,9,9,9,9,9,9,9,190,254,222,238,126,94,157,157,109,61,173,205
        align 16
L3_huffman.tab33:
        db 252,236,220,204,188,172,156,140,124,108,92,76,60,44,28,12
        align 16
L3_huffman.tabindex:
        dw 0
        dw 32
        dw 64
        dw 98
        dw 0
        dw 132
        dw 180
        dw 218
        dw 292
        dw 364
        dw 426
        dw 538
        dw 648
        dw 746
        dw 0
        dw 1126
        dw 1460
        dw 1460
        dw 1460
        dw 1460
        dw 1460
        dw 1460
        dw 1460
        dw 1460
        dw 1842
        dw 1842
        dw 1842
        dw 1842
        dw 1842
        dw 1842
        dw 1842
        dw 1842
        align 16
L3_huffman.g_linbits:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,4,6,8,10,13,4,5,6,7,8,9,11,13
        align 16
g_pow43:
        dd 0x00000000
        dd 0xbf800000
        dd 0xc0214517
        dd 0xc08a74ba
        dd 0xc0cb2ff5
        dd 0xc108cc4f
        dd 0xc12e718f
        dd 0xc1563f90
        dd 0xc1800000
        dd 0xc195c41b
        dd 0xc1ac5ad3
        dd 0xc1c3b5d3
        dd 0xc1dbc8ff
        dd 0xc1f489ef
        dd 0xc206f7cd
        dd 0xc213f904
        dd 0x00000000
        dd 0x3f800000
        dd 0x40214517
        dd 0x408a74ba
        dd 0x40cb2ff5
        dd 0x4108cc4f
        dd 0x412e718f
        dd 0x41563f90
        dd 0x41800000
        dd 0x4195c41b
        dd 0x41ac5ad3
        dd 0x41c3b5d3
        dd 0x41dbc8ff
        dd 0x41f489ef
        dd 0x4206f7cd
        dd 0x4213f904
        dd 0x42214518
        dd 0x422ed8df
        dd 0x423cb181
        dd 0x424acc6c
        dd 0x42592746
        dd 0x4267bfe8
        dd 0x42769457
        dd 0x4282d161
        dd 0x428a74ba
        dd 0x4292336d
        dd 0x429a0cbf
        dd 0x42a20000
        dd 0x42aa0c8a
        dd 0x42b231c3
        dd 0x42ba6f17
        dd 0x42c2c3fe
        dd 0x42cb2ff5
        dd 0x42d3b280
        dd 0x42dc4b2a
        dd 0x42e4f982
        dd 0x42edbd20
        dd 0x42f6959c
        dd 0x42ff8298
        dd 0x430441db
        dd 0x4308cc4f
        dd 0x430d607d
        dd 0x4311fe3d
        dd 0x4316a568
        dd 0x431b55d8
        dd 0x43200f69
        dd 0x4324d1f9
        dd 0x43299d65
        dd 0x432e718e
        dd 0x43334e55
        dd 0x4338339a
        dd 0x433d2142
        dd 0x43421730
        dd 0x43471549
        dd 0x434c1b72
        dd 0x43512992
        dd 0x43563f90
        dd 0x435b5d54
        dd 0x436082c7
        dd 0x4365afd1
        dd 0x436ae45e
        dd 0x43702057
        dd 0x437563a8
        dd 0x437aae3c
        dd 0x43800000
        dd 0x4382ac70
        dd 0x43855c65
        dd 0x43880fd6
        dd 0x438ac6ba
        dd 0x438d8108
        dd 0x43903eb7
        dd 0x4392ffc0
        dd 0x4395c41b
        dd 0x43988bbf
        dd 0x439b56a5
        dd 0x439e24c5
        dd 0x43a0f617
        dd 0x43a3ca96
        dd 0x43a6a239
        dd 0x43a97cfa
        dd 0x43ac5ad3
        dd 0x43af3bbb
        dd 0x43b21fad
        dd 0x43b506a4
        dd 0x43b7f097
        dd 0x43badd82
        dd 0x43bdcd5e
        dd 0x43c0c025
        dd 0x43c3b5d3
        dd 0x43c6ae60
        dd 0x43c9a9c8
        dd 0x43cca806
        dd 0x43cfa913
        dd 0x43d2acea
        dd 0x43d5b388
        dd 0x43d8bce5
        dd 0x43dbc8ff
        dd 0x43ded7ce
        dd 0x43e1e950
        dd 0x43e4fd7f
        dd 0x43e81456
        dd 0x43eb2dd2
        dd 0x43ee49ed
        dd 0x43f168a2
        dd 0x43f489ef
        dd 0x43f7adcf
        dd 0x43fad43c
        dd 0x43fdfd34
        dd 0x44009459
        dd 0x44022b59
        dd 0x4403c399
        dd 0x44055d15
        dd 0x4406f7cd
        dd 0x440893be
        dd 0x440a30e6
        dd 0x440bcf45
        dd 0x440d6ed7
        dd 0x440f0f9c
        dd 0x4410b190
        dd 0x441254b4
        dd 0x4413f904
        dd 0x44159e80
        dd 0x44174526
        dd 0x4418ecf3
        dd 0x441a95e7
        dd 0x441c4000
        dd 0x441deb3c
        dd 0x441f979a
        dd 0x44214518
        align 16
L3_stereo_process.g_pan:
        dd 0x00000000
        dd 0x3f800000
        dd 0x3e58658c
        dd 0x3f49e69d
        dd 0x3ebb67ae
        dd 0x3f224c29
        dd 0x3f000000
        dd 0x3f000000
        dd 0x3f224c29
        dd 0x3ebb67ae
        dd 0x3f49e69d
        dd 0x3e58658c
        dd 0x3f800000
        dd 0x00000000
        align 16
L3_antialias.g_aa:
        dd 0x3f5b84a8
        dd 0x3f61b9d8
        dd 0x3f731add
        dd 0x3f7bba81
        dd 0x3f7eda41
        dd 0x3f7fc8fd
        dd 0x3f7ff965
        dd 0x3f7fff8d
        dd 0x3f03b5fe
        dd 0x3ef186da
        dd 0x3ea07302
        dd 0x3e3a4774
        dd 0x3dc1b01d
        dd 0x3d27cb86
        dd 0x3c68a114
        dd 0x3b727b32
        align 16
L3_imdct_gr.g_mdct_window:
        dd 0x3f7fc1a0
        dd 0x3f7dcf55
        dd 0x3f79ee89
        dd 0x3f7426cb
        dd 0x3f6c835e
        dd 0x3f631324
        dd 0x3f57e881
        dd 0x3f4b1934
        dd 0x3f3cbe35
        dd 0x3d32aa3c
        dd 0x3e05a8a8
        dd 0x3e5da258
        dd 0x3e99f61c
        dd 0x3ec3ef15
        dd 0x3eec6a50
        dd 0x3f098c78
        dd 0x3f1bd7ca
        dd 0x3f2cf37b
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f7dcf55
        dd 0x3f6c835e
        dd 0x3f4b1934
        dd 0x00000000
        dd 0x00000000
        dd 0x00000000
        dd 0x00000000
        dd 0x00000000
        dd 0x00000000
        dd 0x3e05a8a8
        dd 0x3ec3ef15
        dd 0x3f1bd7ca
        align 16
L3_imdct36.g_twid9:
        dd 0x3f3cbe35
        dd 0x3f4b1934
        dd 0x3f57e881
        dd 0x3f631324
        dd 0x3f6c835e
        dd 0x3f7426cb
        dd 0x3f79ee89
        dd 0x3f7dcf55
        dd 0x3f7fc1a0
        dd 0x3f2cf37b
        dd 0x3f1bd7ca
        dd 0x3f098c78
        dd 0x3eec6a50
        dd 0x3ec3ef15
        dd 0x3e99f61c
        dd 0x3e5da258
        dd 0x3e05a8a8
        dd 0x3d32aa3c
        align 16
L3_imdct12.g_twid3:
        dd 0x3f4b1934
        dd 0x3f6c835e
        dd 0x3f7dcf55
        dd 0x3f1bd7ca
        dd 0x3ec3ef15
        dd 0x3e05a8a8
        align 16
mp3d_DCT_II.g_sec:
        dd 0x41230a46
        dd 0x3f002785
        dd 0x3f009e8d
        dd 0x405a1642
        dd 0x3f01668b
        dd 0x3f05c278
        dd 0x4003b2af
        dd 0x3f03f45b
        dd 0x3f11233f
        dd 0x3fbdf91b
        dd 0x3f07f268
        dd 0x3f25961d
        dd 0x3f95b035
        dd 0x3f0d9838
        dd 0x3f49c480
        dd 0x3f78fa3b
        dd 0x3f153b3a
        dd 0x3f87c449
        dd 0x3f56df9e
        dd 0x3f1f5c6e
        dd 0x3fdc7926
        dd 0x3f3e99ee
        dd 0x3f2cc03d
        dd 0x40a33c9c
        align 16
mp3d_synth.g_win:
        dd 0xbf800000
        dd 0x41d00000
        dd 0xc1f80000
        dd 0x43500000
        dd 0x435a0000
        dd 0x43c88000
        dd 0xc401c000
        dd 0x4500f000
        dd 0x44fa0000
        dd 0x4595a000
        dd 0xc5ac6800
        dd 0x45def000
        dd 0x45ba3800
        dd 0x470b3800
        dd 0xc719a800
        dd 0x47927800
        dd 0xbf800000
        dd 0x41c00000
        dd 0xc20c0000
        dd 0x434a0000
        dd 0x435e0000
        dd 0x43ad8000
        dd 0xc4114000
        dd 0x45020000
        dd 0x44f40000
        dd 0x458a4800
        dd 0xc5b7b800
        dd 0x45eec000
        dd 0x45a54000
        dd 0x4703ff00
        dd 0xc720d800
        dd 0x47923400
        dd 0xbf800000
        dd 0x41a80000
        dd 0xc2180000
        dd 0x43440000
        dd 0x43610000
        dd 0x43930000
        dd 0xc4214000
        dd 0x45027000
        dd 0x44eca000
        dd 0x457df000
        dd 0xc5c2e800
        dd 0x45fce000
        dd 0x458e8800
        dd 0x46f99600
        dd 0xc727fe00
        dd 0x4791c300
        dd 0xbf800000
        dd 0x41980000
        dd 0xc2240000
        dd 0x433e0000
        dd 0x43630000
        dd 0x43740000
        dd 0xc431c000
        dd 0x45025000
        dd 0x44e3c000
        dd 0x45679000
        dd 0xc5cde800
        dd 0x4604b000
        dd 0x456c0000
        dd 0x46eb4000
        dd 0xc72f1500
        dd 0x47912480
        dd 0xbf800000
        dd 0x41880000
        dd 0xc2340000
        dd 0x43370000
        dd 0x43640000
        dd 0x43450000
        dd 0xc442c000
        dd 0x4501b000
        dd 0x44d96000
        dd 0x45517000
        dd 0xc5d8b800
        dd 0x460a2000
        dd 0x45377000
        dd 0x46dd0200
        dd 0xc7361900
        dd 0x47905a00
        dd 0xbf800000
        dd 0x41800000
        dd 0xc2440000
        dd 0x43300000
        dd 0x43640000
        dd 0x43190000
        dd 0xc4540000
        dd 0x45009000
        dd 0x44cd8000
        dd 0x453bc000
        dd 0xc5e33800
        dd 0x460ecc00
        dd 0x44fea000
        dd 0x46cee400
        dd 0xc73d0600
        dd 0x478f6380
        dd 0xc0000000
        dd 0x41600000
        dd 0xc2540000
        dd 0x43290000
        dd 0x43630000
        dd 0x42de0000
        dd 0xc465c000
        dd 0x44fe0000
        dd 0x44bfe000
        dd 0x45267000
        dd 0xc5ed6800
        dd 0x4612b400
        dd 0x44874000
        dd 0x46c0ec00
        dd 0xc743d900
        dd 0x478e4180
        dd 0xc0000000
        dd 0x41500000
        dd 0xc2680000
        dd 0x43210000
        dd 0x43600000
        dd 0x42900000
        dd 0xc477c000
        dd 0x44fa2000
        dd 0x44b0c000
        dd 0x4511a000
        dd 0xc5f73000
        dd 0x4615e000
        dd 0x428c0000
        dd 0x46b32200
        dd 0xc74a8d00
        dd 0x478cf480
        dd 0xc0000000
        dd 0x41300000
        dd 0xc27c0000
        dd 0x431a0000
        dd 0x435d0000
        dd 0x42100000
        dd 0xc4850000
        dd 0x44f54000
        dd 0x44a00000
        dd 0x44fac000
        dd 0xc6004400
        dd 0x46185800
        dd 0xc4798000
        dd 0x46a58a00
        dd 0xc7511e00
        dd 0x478b7e00
        dd 0xc0000000
        dd 0x41200000
        dd 0xc2880000
        dd 0x43130000
        dd 0x43570000
        dd 0x40000000
        dd 0xc48e2000
        dd 0x44efe000
        dd 0x448d6000
        dd 0x44d38000
        dd 0xc604ac00
        dd 0x461a1c00
        dd 0xc504a000
        dd 0x46982c00
        dd 0xc7578a00
        dd 0x4789df00
        dd 0xc0400000
        dd 0x41100000
        dd 0xc2920000
        dd 0x430b0000
        dd 0x43500000
        dd 0xc1e80000
        dd 0xc4974000
        dd 0x44e9c000
        dd 0x44728000
        dd 0x44ad8000
        dd 0xc608cc00
        dd 0x461b3c00
        dd 0xc54e4000
        dd 0x468b0e00
        dd 0xc75dca00
        dd 0x47881780
        dd 0xc0400000
        dd 0x41000000
        dd 0xc29e0000
        dd 0x43040000
        dd 0x43480000
        dd 0xc2640000
        dd 0xc4a06000
        dd 0x44e32000
        dd 0x44468000
        dd 0x4488e000
        dd 0xc60c9800
        dd 0x461bb800
        dd 0xc58da800
        dd 0x467c6c00
        dd 0xc763dd00
        dd 0x47862a00
        dd 0xc0800000
        dd 0x40e00000
        dd 0xc2aa0000
        dd 0x42fa0000
        dd 0x433d0000
        dd 0xc2a60000
        dd 0xc4a98000
        dd 0x44dbe000
        dd 0x44174000
        dd 0x444b8000
        dd 0xc6100c00
        dd 0x461b9c00
        dd 0xc5b5d000
        dd 0x46635000
        dd 0xc769be00
        dd 0x47841680
        dd 0xc0800000
        dd 0x40e00000
        dd 0xc2b60000
        dd 0x42ea0000
        dd 0x43310000
        dd 0xc2d40000
        dd 0xc4b28000
        dd 0x44d44000
        dd 0x43c90000
        dd 0x44084000
        dd 0xc6132000
        dd 0x461af000
        dd 0xc5df9000
        dd 0x464ad000
        dd 0xc76f6900
        dd 0x4781df00
        dd 0xc0a00000
        dd 0x40c00000
        dd 0xc2c20000
        dd 0x42de0000
        dd 0x43230000
        dd 0xc2fe0000
        dd 0xc4bb4000
        dd 0x44cc4000
        dd 0x43390000
        dd 0x43900000
        dd 0xc615c400
        dd 0x4619b800
        dd 0xc6057000
        dd 0x4632fc00
        dd 0xc774dc00
        dd 0x477f0a00
        align 16
L12_read_scale_info.g_bitalloc_code_tab:
        db 0,17,3,4,5,6,7,8,9,10,11,12,13,14,15,16,0,17,18,3,19,4,5,6,7,8,9,10,11,12,13,16,0,17,18,3,19,4,5,16,0,17,18,16,0,17,18,19,4,5,6,7,8,9,10,11,12,13,14,15,0,17,18,3,19,4,5,6,7,8,9,10,11,12,13,14,0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
L12_subband_alloc_table.g_alloc_L1:
        db 76
        db 4
        db 32
L12_subband_alloc_table.g_alloc_L2M2:
        db 60
        db 4
        db 4
        db 44
        db 3
        db 7
        db 44
        db 2
        db 19
L12_subband_alloc_table.g_alloc_L2M1:
        db 0
        db 4
        db 3
        db 16
        db 4
        db 8
        db 32
        db 3
        db 12
        db 40
        db 2
        db 7
L12_subband_alloc_table.g_alloc_L2M1_lowrate:
        db 44
        db 4
        db 2
        db 44
        db 3
        db 10
        align 16
L12_read_scalefactors.g_deq_L12:
        dd 0x34aaaaab
        dd 0x3487754e
        dd 0x345706cb
        dd 0x34124925
        dd 0x33e836cf
        dd 0x33b84ef7
        dd 0x33888889
        dd 0x3358bbb0
        dd 0x332c056f
        dd 0x33042108
        dd 0x32d1bde4
        dd 0x32a678df
        dd 0x32820821
        dd 0x324e699b
        dd 0x3223d46a
        dd 0x32010204
        dd 0x31ccc988
        dd 0x31a28a2c
        dd 0x31808081
        dd 0x314bfbf1
        dd 0x3121e6ff
        dd 0x31004020
        dd 0x30cb95c0
        dd 0x30a195e3
        dd 0x30802008
        dd 0x304b62ce
        dd 0x30216d73
        dd 0x30001002
        dd 0x2fcb495e
        dd 0x2fa15943
        dd 0x2f800801
        dd 0x2f4b3ca9
        dd 0x2f214f2d
        dd 0x2f000400
        dd 0x2ecb364f
        dd 0x2ea14a22
        dd 0x2e800200
        dd 0x2e4b3322
        dd 0x2e21479d
        dd 0x2e000100
        dd 0x2dcb318b
        dd 0x2da1465b
        dd 0x2d800080
        dd 0x2d4b30c0
        dd 0x2d2145b9
        dd 0x34aaaaab
        dd 0x3487754e
        dd 0x345706cb
        dd 0x344ccccd
        dd 0x34228cc4
        dd 0x34010413
        dd 0x33e38e39
        dd 0x33b49c68
        dd 0x338f59dc
xm_load_mod.x:
        db 106,100,94,89,84,79,75,70,66,63,59
        align 16
xm_multi_retrig_note.add:
        db 0,0,0,0,0,0,0,0,0,1,2,4,8,16,0,0
        align 16
xm_multi_retrig_note.mul:
        db 1,1,1,1,1,1,2,1,1,1,1,1,1,1,3,2
        align 16
xm_waveform.sin_lut:
        db 0,12,24,37,48,60,71,81,90,98,106,112,118,122,125,127
ac97snd_L_str_18:
        db 80,76,65,89,76,73,83,84,0
ac97snd_L_str_19:
        db 78,111,32,116,114,97,99,107,115,46,0
ac97snd_L_str_20:
        db 76,105,115,116,80,108,97,121,0
ac97snd_L_str_21:
        db 80,108,97,121,105,110,103,0
ac97snd_L_str_22:
        db 80,97,117,115,101,100,0
ac97snd_L_str_23:
        db 83,101,108,101,99,116,32,97,32,116,114,97,99,107,32,116,111,32,112,108,97,121,46,0
ac97snd_L_str_24:
        db 79,112,101,110,32,97,32,112,108,97,121,108,105,115,116,46,0
ac97snd_L_str_25:
        db 79,112,101,110,32,70,51,0
ac97snd_L_str_26:
        db 83,116,111,112,0
ac97snd_L_str_27:
        db 94,0
ac97snd_L_str_28:
        db 118,0
ac97snd_L_str_29:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,105,115,32,116,114,97,99,107,46,0
ac97snd_L_str_30:
        db 46,119,97,118,0
ac97snd_L_str_31:
        db 46,120,109,0
ac97snd_L_str_32:
        db 46,109,112,51,0
ac97snd_L_str_33:
        db 46,109,112,50,0
ac97snd_L_str_34:
        db 85,110,115,117,112,112,111,114,116,101,100,32,111,114,32,100,97,109,97,103,101,100,32,97,117,100,105,111,32,102,105,108,101,46,0
ac97snd_L_str_35:
        db 46,109,51,117,0
ac97snd_L_str_36:
        db 46,109,51,117,56,0
ac97snd_L_str_37:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,112,108,97,121,108,105,115,116,46,0
ac97snd_L_str_38:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,116,104,101,32,112,108,97,121,108,105,115,116,46,0
ac97snd_L_str_39:
        db 78,111,32,112,108,97,121,97,98,108,101,32,101,110,116,114,105,101,115,46,0
        align 16
cp1251_special:
        dw 1026
        dw 1027
        dw 8218
        dw 1107
        dw 8222
        dw 8230
        dw 8224
        dw 8225
        dw 8364
        dw 8240
        dw 1033
        dw 8249
        dw 1034
        dw 1036
        dw 1035
        dw 1039
        dw 1106
        dw 8216
        dw 8217
        dw 8220
        dw 8221
        dw 8226
        dw 8211
        dw 8212
        dw 65533
        dw 8482
        dw 1113
        dw 8250
        dw 1114
        dw 1116
        dw 1115
        dw 1119
        dw 160
        dw 1038
        dw 1118
        dw 1032
        dw 164
        dw 1168
        dw 166
        dw 167
        dw 1025
        dw 169
        dw 1028
        dw 171
        dw 172
        dw 173
        dw 174
        dw 1031
        dw 176
        dw 177
        dw 1030
        dw 1110
        dw 1169
        dw 181
        dw 182
        dw 183
        dw 1105
        dw 8470
        dw 1108
        dw 187
        dw 1112
        dw 1029
        dw 1109
        dw 1111
ac97snd_L_str_40:
        db 80,67,77,32,111,117,116,112,117,116,32,105,115,32,117,110,97,118,97,105,108,97,98,108,101,46,0
ac97snd_L_str_41:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,116,104,105,115,32,97,117,100,105,111,32,116,114,97,99,107,46,0
ac97snd_L_str_42:
        db 67,111,117,108,100,32,110,111,116,32,115,101,110,100,32,115,97,109,112,108,101,115,32,116,111,32,116,104,101,32,97,117,100,105,111,32,100,101,118,105,99,101,46,0
ac97snd_L_str_43:
        db 78,111,32,100,101,99,111,100,97,98,108,101,32,77,80,69,71,32,97,117,100,105,111,32,102,114,97,109,101,115,46,0
        align 16
draw.controls:
        db 80,108,97,121,0,0,0
        db 80,97,117,115,101,0,0
        db 83,116,111,112,0,0,0
        db 60,60,0,0,0,0,0
        db 62,62,0,0,0,0,0
        db 86,111,108,45,0,0,0
        db 86,111,108,43,0,0,0
ac97snd_L_str_44:
        db 83,116,111,112,112,101,100,0
ac97snd_L_str_45:
        db 79,112,101,110,32,97,110,32,97,117,100,105,111,32,102,105,108,101,32,111,114,32,112,108,97,121,108,105,115,116,46,0
ac97snd_L_str_46:
        db 80,108,97,121,108,105,115,116,32,80,0
ac97snd_L_str_47:
        db 82,101,112,101,97,116,32,82,0
ac97snd_L__const_draw_label:
        db 76,32,48,48,48,0
ac97snd_L_str_48:
        db 67,101,110,116,101,114,0
        align 16
ac97snd_L__const_toggle_playlist_window_args:
        db 45,45,112,108,97,121,108,105,115,116,32,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
ac97snd_L_str_49:
        db 47,80,82,79,71,82,65,77,83,47,65,67,57,55,83,78,68,46,66,73,78,0
ac97snd_L_str_50:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,112,108,97,121,108,105,115,116,32,119,105,110,100,111,119,46,0
virtual at ac97snd_bss
        align 8
mp3dec_decode_frame.scratch:
        rb 16256
        align 4
hidden:
        rb 1
        align 8
fd:
        rb 8
        align 4
mode:
        rb 4
        align 8
message:
        rb 8
        align 4
tracks:
        rb 4
        align 4
selected:
        rb 4
        align 8
playlist_input:
        rb 8
        align 4
playlist_dirty:
        rb 1
        align 4
xm_waveform.state:
        rb 4
        align 4
list_view:
        rb 4044
        align 4
repeat_playlist:
        rb 4
        align 16
playlist:
        rb 393216
        align 8
data_begin:
        rb 8
        align 8
data_end:
        rb 8
        align 4
track_format:
        rb 4
        align 4
rate:
        rb 4
        align 4
wave_channels:
        rb 4
        align 4
wave_bits:
        rb 4
        align 8
xm_memory:
        rb 8
        align 8
module:
        rb 8
        align 8
stream_pos:
        rb 8
        align 4
input_end:
        rb 4
        align 4
input_start:
        rb 4
        align 4
output_total:
        rb 4
        align 4
decoded_position:
        rb 4
        align 4
decoded_total:
        rb 4
        align 4
have_last:
        rb 1
        align 4
phase:
        rb 4
        align 4
decoder:
        rb 6668
        align 4
balance:
        rb 4
        align 4
balance_gain:
        rb 4
        align 4
playlist_version:
        rb 4
        align 16
input:
        rb 16384
        align 16
xm_samples:
        rb 8192
        align 16
output:
        rb 4096
        align 16
decoded:
        rb 4608
        align 4
decoded_channels:
        rb 4
        align 4
last_left:
        rb 4
        align 4
last_right:
        rb 4
        align 16
balanced_output:
        rb 4096
        align 8
playlist_output:
        rb 8
end virtual
