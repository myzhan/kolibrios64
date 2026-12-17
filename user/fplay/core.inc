; Generated native x86-64 assembly.
mp3dec_init:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 6152], 0
        pop rbp
        ret
        align 4
fplay_LCPI1_0:
        dd 0x45000000
fplay_LCPI1_2:
        dd 0x3e638e39
fplay_LCPI1_3:
        dd 0x3faaaaab
fplay_LCPI1_4:
        dd 0x3f800000
fplay_LCPI1_7:
        dd 0x3f3504f3
fplay_LCPI1_8:
        dd 0x3e4bafaf
fplay_LCPI1_9:
        dd 0x3ec3ef15
fplay_LCPI1_10:
        dd 0x3f0281f7
fplay_LCPI1_11:
        dd 0x3f0a8bd4
fplay_LCPI1_12:
        dd 0x3f19f1bd
fplay_LCPI1_13:
        dd 0x3f6664d7
fplay_LCPI1_14:
        dd 0x3fa73d75
fplay_LCPI1_15:
        dd 0x402406cf
        align 16
fplay_LCPI1_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
fplay_LCPI1_5:
        dd 0x43800000
        dd 0x41800000
fplay_LCPI1_6:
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
        sub rsp, 456
        mov qword[rbp - 208], r8
        mov qword[rbp - 368], rcx
        mov r15d, edx
        mov r14, rsi
        cmp edx, 5
        mov qword[rbp - 64], rdi
        jl fplay_LBB1_2
        cmp byte[rdi + 6152], -1
        je fplay_LBB1_29
fplay_LBB1_2:
        push 8
        pop r13
        mov edx, 6668
        xor esi, esi
        call memset
        lea eax, [r15 - 4]
        mov qword[rbp - 48], r15
        movsxd rcx, r15d
        mov qword[rbp - 168], rcx
        test eax, eax
        mov ecx, 0
        mov dword[rbp - 56], eax
        cmovg ecx, eax
        mov qword[rbp - 144], rcx
        xor ebx, ebx
        mov qword[rbp - 160], r14
        mov r12, r14
fplay_LBB1_3:
        cmp rbx, qword[rbp - 144]
        je fplay_LBB1_28
        mov rdi, r12
        call hdr_valid
        test eax, eax
        je fplay_LBB1_26
        mov qword[rbp - 88], rbx
        mov rax, qword[rbp - 64]
        mov esi, dword[rax + 6148]
        mov rdi, r12
        call hdr_frame_bytes
        mov ebx, eax
        mov rdi, r12
        call hdr_padding
        mov esi, ebx
        add eax, ebx
        mov qword[rbp - 80], rax
        mov dword[rbp - 152], r13d
        mov r14d, r13d
        push 4
        pop r13
fplay_LBB1_6:
        test esi, esi
        jne fplay_LBB1_15
        cmp r13, 2303
        ja fplay_LBB1_15
        cmp dword[rbp - 56], r14d
        jle fplay_LBB1_23
        lea r15, [r12 + r13]
        mov rdi, r12
        mov rsi, r15
        call hdr_compare
        xor esi, esi
        test eax, eax
        je fplay_LBB1_14
        mov rdi, r12
        call hdr_padding
        mov ebx, eax
        mov rdi, r15
        call hdr_padding
        mov ecx, eax
        sub ecx, ebx
        add ecx, r14d
        add ecx, 4
        cmp ecx, dword[rbp - 48]
        jle fplay_LBB1_12
        xor esi, esi
        jmp fplay_LBB1_14
fplay_LBB1_12:
        add eax, r13d
        sub eax, ebx
        add r15, rax
        mov rdi, r12
        mov rsi, r15
        call hdr_compare
        test eax, eax
        mov esi, 0
        je fplay_LBB1_14
        neg ebx
        add rbx, r13
        mov rax, qword[rbp - 64]
        mov dword[rax + 6148], ebx
        mov esi, ebx
        mov eax, r13d
        mov qword[rbp - 80], rax
fplay_LBB1_14:
        inc r13
        add r14d, 2
        jmp fplay_LBB1_6
fplay_LBB1_15:
        test esi, esi
        je fplay_LBB1_23
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 80]
        add eax, ecx
        mov dword[rbp - 120], eax
        cmp eax, dword[rbp - 48]
        jg fplay_LBB1_23
        mov rax, qword[rbp - 168]
        sub rax, qword[rbp - 88]
        mov qword[rbp - 128], rax
        xor r15d, r15d
        xor r13d, r13d
fplay_LBB1_18:
        cmp r15d, -10
        je fplay_LBB1_27
        movsxd r13, r13d
        lea rbx, [r12 + r13]
        mov rdi, rbx
        mov r14d, esi
        call hdr_frame_bytes
        mov dword[rbp - 72], eax
        mov rdi, rbx
        call hdr_padding
        add r13d, dword[rbp - 72]
        lea ecx, [rax + r13]
        add ecx, 4
        movsxd rcx, ecx
        cmp qword[rbp - 128], rcx
        jl fplay_LBB1_22
        add r13d, eax
        movsxd rsi, r13d
        add rsi, r12
        mov rdi, r12
        call hdr_compare
        test eax, eax
        je fplay_LBB1_23
        mov esi, r14d
        dec r15d
        jmp fplay_LBB1_18
fplay_LBB1_22:
        test r15d, r15d
        jne fplay_LBB1_300
fplay_LBB1_23:
        mov rbx, qword[rbp - 88]
        test rbx, rbx
        jne fplay_LBB1_25
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 48]
        je fplay_LBB1_32
fplay_LBB1_25:
        mov rax, qword[rbp - 64]
        and dword[rax + 6148], 0
        mov r13d, dword[rbp - 152]
fplay_LBB1_26:
        inc rbx
        inc r12
        inc r13d
        jmp fplay_LBB1_3
fplay_LBB1_27:
        mov rdi, qword[rbp - 64]
        mov r14, qword[rbp - 160]
        mov rax, qword[rbp - 48]
        mov rbx, qword[rbp - 88]
        mov r12, qword[rbp - 80]
        mov ecx, dword[rbp - 120]
        jmp fplay_LBB1_34
fplay_LBB1_28:
        mov rax, qword[rbp - 48]
        mov ebx, eax
        mov rdi, qword[rbp - 64]
        xor r12d, r12d
        jmp fplay_LBB1_33
fplay_LBB1_29:
        add rdi, 6152
        mov rsi, r14
        call hdr_compare
        mov rdi, qword[rbp - 64]
        test eax, eax
        je fplay_LBB1_2
        mov esi, dword[rdi + 6148]
        mov rdi, r14
        call hdr_frame_bytes
        mov ebx, eax
        mov rdi, r14
        call hdr_padding
        mov r12d, eax
        add r12d, ebx
        xor ebx, ebx
        cmp r12d, r15d
        jne fplay_LBB1_65
        mov r12d, r15d
        mov rdi, qword[rbp - 64]
        jmp fplay_LBB1_36
fplay_LBB1_32:
        xor ebx, ebx
        mov rax, qword[rbp - 48]
        mov r12d, eax
        mov rdi, qword[rbp - 64]
fplay_LBB1_33:
        lea ecx, [rbx + r12]
        mov r14, qword[rbp - 160]
fplay_LBB1_34:
        test r12d, r12d
        je fplay_LBB1_42
        cmp ecx, eax
        jg fplay_LBB1_42
fplay_LBB1_36:
        movsxd rbx, ebx
        mov r15, r12
        mov r13, r14
        lea r12, [r14 + rbx]
        add rdi, 6152
        push 4
        pop rdx
        mov qword[rbp - 392], rdi
        mov rsi, r12
        call memcpy
        lea eax, [rbx + r15]
        mov r14, qword[rbp - 208]
        mov dword[r14], eax
        mov dword[r14 + 4], ebx
        xor eax, eax
        cmp byte[r13 + rbx + 3], -64
        adc eax, 1
        mov dword[r14 + 8], eax
        mov rdi, r12
        call hdr_sample_rate_hz
        mov dword[r14 + 12], eax
        movzx ebx, byte[r13 + rbx + 1]
        shr ebx, 1
        and ebx, 3
        push 4
        pop rax
        sub eax, ebx
        mov dword[r14 + 16], eax
        mov rdi, r12
        call hdr_bitrate_kbps
        mov dword[r14 + 20], eax
        cmp qword[rbp - 368], 0
        je fplay_LBB1_43
        lea rax, [r12 + 4]
        mov qword[rbp - 192], rax
        and dword[rbp - 184], 0
        lea eax, [8*r15 - 32]
        mov dword[rbp - 180], eax
        movzx r14d, byte[r12 + 1]
        test r14b, 1
        mov qword[rbp - 136], r12
        jne fplay_LBB1_39
        lea rdi, [rbp - 192]
        push 16
        pop rsi
        call get_bits
        mov r12, qword[rbp - 136]
fplay_LBB1_39:
        xor eax, eax
        cmp bl, 1
        jne fplay_LBB1_64
        movzx eax, byte[r12 + 2]
        shr eax, 2
        and eax, 3
        mov ecx, r14d
        shr ecx, 3
        and ecx, 1
        bt r14d, 4
        adc ecx, 0
        lea ebx, [rcx + 2*rcx]
        add ebx, eax
        cmp ebx, 1
        adc ebx, -1
        cmp byte[r12 + 3], -64
        mov r13d, 0
        adc r13d, 1
        test r14b, 8
        jne fplay_LBB1_44
        mov esi, r13d
        or esi, 8
        lea rdi, [rbp - 192]
        call get_bits
        xor esi, esi
        mov ecx, r13d
        shr eax, cl
        mov qword[rbp - 200], rax
        mov qword[rbp - 48], r13
        jmp fplay_LBB1_45
fplay_LBB1_42:
        mov rax, qword[rbp - 208]
        mov dword[rax], ebx
        jmp fplay_LBB1_63
fplay_LBB1_43:
        mov rdi, r12
        add rsp, 456
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp hdr_frame_samples
fplay_LBB1_44:
        lea r12d, [2*r13]
        lea r14, [rbp - 192]
        push 9
        pop rsi
        mov rdi, r14
        call get_bits
        mov qword[rbp - 200], rax
        lea esi, [2*r13 + 7]
        mov rdi, r14
        call get_bits
        mov esi, eax
        mov eax, r12d
        mov qword[rbp - 48], rax
fplay_LBB1_45:
        movsxd rax, ebx
        imul rcx, rax, 23
        lea rdx, [L3_read_side_info.g_scf_long]
        add rdx, rcx
        mov qword[rbp - 80], rdx
        imul rax, rax, 40
        lea rcx, [L3_read_side_info.g_scf_mixed]
        add rcx, rax
        mov qword[rbp - 128], rcx
        lea rcx, [L3_read_side_info.g_scf_short]
        add rcx, rax
        mov qword[rbp - 88], rcx
        mov dword[rbp - 56], 0
        lea rbx, [mp3dec_decode_frame.scratch+2863]
        lea r14, [rbp - 192]
        mov r12d, 65535
        push 1
        pop r15
        mov r13d, esi
        mov rax, qword[rbp - 136]
fplay_LBB1_46:
        shl r13d, 4
        cmp byte[rax + 3], -64
        cmovb r13d, esi
        mov rdi, r14
        push 12
        pop rsi
        call get_bits
        mov dword[rbp - 72], eax
        mov word[rbx - 23], ax
        mov rdi, r14
        push 9
        pop rsi
        call get_bits
        mov word[rbx - 21], ax
        and eax, r12d
        cmp eax, 288
        ja fplay_LBB1_62
        mov rdi, r14
        push 8
        pop rsi
        call get_bits
        mov byte[rbx - 17], al
        xor eax, eax
        mov rcx, qword[rbp - 136]
        test byte[rcx + 1], 8
        sete al
        lea esi, [rax + 4*rax]
        add esi, 4
        mov rdi, r14
        call get_bits
        mov word[rbx - 19], ax
        mov rax, qword[rbp - 80]
        mov qword[rbx - 31], rax
        mov word[rbx - 14], 22
        mov rdi, r14
        mov esi, r15d
        call get_bits
        test eax, eax
        je fplay_LBB1_52
        mov rdi, r14
        push 2
        pop rsi
        call get_bits
        mov byte[rbx - 16], al
        test al, al
        je fplay_LBB1_62
        mov rdi, r14
        mov esi, r15d
        call get_bits
        mov byte[rbx - 15], al
        mov word[rbx - 9], -249
        cmp byte[rbx - 16], 2
        jne fplay_LBB1_53
        test al, al
        je fplay_LBB1_54
        mov rax, qword[rbp - 128]
        mov qword[rbx - 31], rax
        mov rax, qword[rbp - 136]
        mov al, byte[rax + 1]
        and al, 8
        shr al, 2
        add al, 6
        mov cl, 30
        jmp fplay_LBB1_55
fplay_LBB1_52:
        and word[rbx - 16], 0
        mov rdi, r14
        push 15
        pop rsi
        call get_bits
        mov r12d, eax
        mov rdi, r14
        push 4
        pop rsi
        call get_bits
        mov byte[rbx - 9], al
        mov rdi, r14
        push 3
        pop rsi
        call get_bits
        mov byte[rbx - 8], al
        mov byte[rbx - 7], -1
        jmp fplay_LBB1_57
fplay_LBB1_53:
        lea r15, [rbp - 192]
        jmp fplay_LBB1_56
fplay_LBB1_54:
        mov byte[rbx - 9], 8
        mov rax, qword[rbp - 88]
        mov qword[rbx - 31], rax
        mov cl, 39
        xor eax, eax
fplay_LBB1_55:
        lea r15, [rbp - 192]
        and r13d, 3855
        mov byte[rbx - 14], al
        mov byte[rbx - 13], cl
fplay_LBB1_56:
        mov rdi, r15
        push 10
        pop rsi
        call get_bits
        mov r12d, eax
        shl r12d, 5
        mov rdi, r15
        push 3
        pop r14
        mov esi, r14d
        call get_bits
        mov byte[rbx - 6], al
        mov rdi, r15
        mov esi, r14d
        call get_bits
        mov byte[rbx - 5], al
        mov rdi, r15
        mov esi, r14d
        call get_bits
        mov byte[rbx - 4], al
fplay_LBB1_57:
        mov r15d, 65535
        mov eax, r12d
        shr eax, 10
        mov byte[rbx - 12], al
        mov eax, r12d
        shr eax, 5
        and al, 31
        mov byte[rbx - 11], al
        and r12b, 31
        mov byte[rbx - 10], r12b
        mov rax, qword[rbp - 136]
        test byte[rax + 1], 8
        jne fplay_LBB1_59
        xor eax, eax
        cmp word[rbx - 19], 500
        setae al
        push 1
        pop r12
        mov ecx, dword[rbp - 56]
        lea r14, [rbp - 192]
        jmp fplay_LBB1_60
fplay_LBB1_59:
        lea r14, [rbp - 192]
        mov rdi, r14
        push 1
        pop r12
        mov esi, r12d
        call get_bits
        mov ecx, dword[rbp - 56]
fplay_LBB1_60:
        mov edx, dword[rbp - 72]
        and edx, r15d
        add ecx, edx
        mov dword[rbp - 56], ecx
        mov byte[rbx - 3], al
        mov rdi, r14
        mov esi, r12d
        call get_bits
        mov byte[rbx - 2], al
        mov rdi, r14
        mov r15d, r12d
        mov esi, r12d
        call get_bits
        mov byte[rbx - 1], al
        mov eax, r13d
        shr eax, 12
        and al, 15
        mov byte[rbx], al
        shl r13d, 4
        add rbx, 32
        mov r12d, 65535
        mov esi, r13d
        mov rax, qword[rbp - 48]
        dec eax
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 136]
        jne fplay_LBB1_46
        mov r13d, dword[rbp - 184]
        mov r14d, dword[rbp - 180]
        mov edx, dword[rbp - 56]
        add edx, r13d
        mov rcx, qword[rbp - 200]
        lea eax, [r14 + 8*rcx]
        cmp edx, eax
        setg al
        test ecx, ecx
        sets cl
        sub r14d, r13d
        setl dl
        or dl, cl
        or dl, al
        je fplay_LBB1_68
fplay_LBB1_62:
        mov rax, qword[rbp - 392]
        mov byte[rax], 0
fplay_LBB1_63:
        xor eax, eax
fplay_LBB1_64:
        add rsp, 456
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fplay_LBB1_65:
        lea eax, [r12 + 4]
        cmp eax, r15d
        mov rdi, qword[rbp - 64]
        jg fplay_LBB1_2
        movsxd rsi, r12d
        add rsi, r14
        mov rdi, r14
        call hdr_compare
        mov rdi, qword[rbp - 64]
        test r12d, r12d
        je fplay_LBB1_2
        test eax, eax
        je fplay_LBB1_2
        jmp fplay_LBB1_36
fplay_LBB1_68:
        mov r12, qword[rbp - 64]
        mov eax, dword[r12 + 6144]
        mov ecx, eax
        mov rdx, qword[rbp - 200]
        sub ecx, edx
        cmovge eax, edx
        xor r15d, r15d
        test ecx, ecx
        cmovle ecx, r15d
        lea rsi, [r12 + rcx]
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
        add rsi, qword[rbp - 192]
        mov rdx, r14
        call memcpy
        add ebx, r14d
        lea rax, [mp3dec_decode_frame.scratch+16]
        mov qword[mp3dec_decode_frame.scratch], rax
        and dword[mp3dec_decode_frame.scratch+8], 0
        shl ebx, 3
        mov dword[mp3dec_decode_frame.scratch+12], ebx
        mov eax, dword[r12 + 6144]
        mov dword[rbp - 380], eax
        cmp eax, dword[rbp - 200]
        jl fplay_LBB1_297
        lea rax, [r12 + 2304]
        mov qword[rbp - 360], rax
        lea r14, [L3_decode_scalefactors.g_mod]
        xor esi, esi
        mov rdx, qword[rbp - 136]
        push 1
        pop rbx
        push 3
        pop r15
fplay_LBB1_70:
        mov al, byte[rdx + 1]
        and al, 8
        cmp al, 1
        push 2
        pop rax
        sbb eax, 0
        cmp esi, eax
        jae fplay_LBB1_296
        mov eax, esi
        mov edx, 4608
        lea rdi, [mp3dec_decode_frame.scratch+2960]
        xor esi, esi
        mov r12d, eax
        call memset
        mov rax, qword[rbp - 208]
        mov edx, dword[rax + 8]
        mov eax, edx
        mov dword[rbp - 384], r12d
        imul eax, r12d
        cdqe
        shl rax, 5
        lea rcx, [mp3dec_decode_frame.scratch]
        add rax, rcx
        add rax, 2832
        mov qword[rbp - 120], rax
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        mov qword[rbp - 216], rdx
        xor r11d, r11d
fplay_LBB1_72:
        cmp r11, qword[rbp - 216]
        je fplay_LBB1_179
        movsxd rax, dword[mp3dec_decode_frame.scratch+8]
        mov qword[rbp - 160], rax
        mov rax, r11
        shl rax, 5
        xor ecx, ecx
        mov rdx, qword[rbp - 120]
        cmp byte[rdx + rax + 17], 0
        lea rsi, [rdx + rax]
        sete cl
        cmp byte[rdx + rax + 18], 1
        movzx edi, word[rdx + rax + 8]
        sbb rcx, -1
        imul r13, rcx, 28
        lea rcx, [L3_decode_scalefactors.g_scf_partitions]
        add r13, rcx
        movzx r12d, byte[rdx + rax + 29]
        mov rax, qword[rbp - 64]
        test byte[rax + 6153], 8
        mov qword[rbp - 144], rsi
        jne fplay_LBB1_80
        mov al, byte[rax + 6155]
        and al, 16
        shr al, 4
        test r11, r11
        setne cl
        and cl, al
        movzx esi, word[rsi + 12]
        shr esi, cl
        test cl, cl
        mov ecx, 0
        push 12
        pop rax
        cmovne ecx, eax
fplay_LBB1_75:
        test esi, esi
        js fplay_LBB1_81
        mov r8d, ebx
        mov r9d, r15d
fplay_LBB1_77:
        test r9d, r9d
        js fplay_LBB1_79
        mov eax, esi
        xor edx, edx
        div r8d
        lea edx, [rcx + r9]
        movzx r10d, byte[rdx + r14]
        xor edx, edx
        div r10d
        mov eax, r9d
        mov byte[rbp + rax - 112], dl
        imul r8d, r10d
        dec r9d
        jmp fplay_LBB1_77
fplay_LBB1_79:
        sub esi, r8d
        add ecx, 4
        jmp fplay_LBB1_75
fplay_LBB1_80:
        movzx r14d, byte[rsi + 31]
        movzx eax, word[rsi + 12]
        lea rcx, [L3_decode_scalefactors.g_scfc_decode]
        mov al, byte[rax + rcx]
        mov ecx, eax
        shr cl, 2
        mov byte[rbp - 112], cl
        mov byte[rbp - 111], cl
        and al, 3
        mov byte[rbp - 110], al
        mov byte[rbp - 109], al
        mov r8, r13
        jmp fplay_LBB1_82
fplay_LBB1_81:
        mov eax, ecx
        mov r8, r13
        add r8, rax
        push -16
        pop r14
fplay_LBB1_82:
        add qword[rbp - 160], rdi
        mov qword[rbp - 168], r11
        imul rax, r11, 39
        lea rcx, [mp3dec_decode_frame.scratch]
        lea r13, [rax + rcx]
        add r13, 16176
        mov qword[rbp - 152], r12
        lea eax, [r12 + 1]
        mov dword[rbp - 88], eax
        xor ecx, ecx
        lea rbx, [rbp - 352]
        lea r15, [g_pow43]
        mov qword[rbp - 128], r8
fplay_LBB1_83:
        cmp rcx, 4
        je fplay_LBB1_95
        movzx edx, byte[r8 + rcx]
        test rdx, rdx
        je fplay_LBB1_95
        test r14b, 8
        mov qword[rbp - 56], rdx
        mov qword[rbp - 72], rcx
        jne fplay_LBB1_90
        mov qword[rbp - 48], r13
        movzx r13d, byte[rbp + rcx - 112]
        test r13d, r13d
        je fplay_LBB1_92
        mov r12, rbx
        push -1
        pop rax
        mov ebx, eax
        mov ecx, r13d
        shl ebx, cl
        not ebx
        mov dword[rbp - 80], r14d
        test r14d, r14d
        cmovns ebx, eax
        xor r14d, r14d
fplay_LBB1_88:
        cmp rdx, r14
        je fplay_LBB1_91
        lea rdi, [mp3dec_decode_frame.scratch]
        mov esi, r13d
        call get_bits
        mov rdx, qword[rbp - 56]
        cmp eax, ebx
        mov byte[r12 + r14], al
        mov ecx, 255
        cmove eax, ecx
        mov rcx, qword[rbp - 48]
        mov byte[rcx + r14], al
        inc r14
        jmp fplay_LBB1_88
fplay_LBB1_90:
        mov rdi, rbx
        mov rsi, r13
        mov r12, r8
        call memcpy
        jmp fplay_LBB1_93
fplay_LBB1_91:
        mov r8, qword[rbp - 128]
        mov r14d, dword[rbp - 80]
        mov r13, qword[rbp - 48]
        mov rbx, r12
        jmp fplay_LBB1_94
fplay_LBB1_92:
        mov rdi, rbx
        xor esi, esi
        mov r12, r8
        call memset
        mov r13, qword[rbp - 48]
        mov rdi, r13
        xor esi, esi
        mov rdx, qword[rbp - 56]
        call memset
fplay_LBB1_93:
        mov rdx, qword[rbp - 56]
        mov r8, r12
fplay_LBB1_94:
        add r13, rdx
        add rbx, rdx
        mov rcx, qword[rbp - 72]
        inc rcx
        add r14d, r14d
        jmp fplay_LBB1_83
fplay_LBB1_95:
        mov byte[rbx + 2], 0
        and word[rbx], 0
        mov r8, qword[rbp - 144]
        movzx ebx, byte[r8 + 18]
        test rbx, rbx
        je fplay_LBB1_99
        movzx eax, byte[r8 + 25]
        mov cl, 2
        sub cl, byte[rbp - 152]
        shl eax, cl
        movzx edx, byte[r8 + 26]
        shl edx, cl
        movzx esi, byte[r8 + 17]
        lea rdi, [rbp - 350]
        add rsi, rdi
        movzx edi, byte[r8 + 27]
        shl edi, cl
        xor ecx, ecx
        mov r12, qword[rbp - 168]
        mov r13d, dword[rbp - 88]
fplay_LBB1_97:
        cmp rcx, rbx
        jae fplay_LBB1_103
        add byte[rsi + rcx - 2], al
        add byte[rsi + rcx - 1], dl
        add byte[rsi + rcx], dil
        add rcx, 3
        jmp fplay_LBB1_97
fplay_LBB1_99:
        cmp byte[r8 + 28], 0
        mov r12, qword[rbp - 168]
        mov r13d, dword[rbp - 88]
        je fplay_LBB1_103
        xor eax, eax
fplay_LBB1_101:
        cmp rax, 10
        je fplay_LBB1_103
        lea rcx, [L3_decode_scalefactors.g_preamp]
        mov cl, byte[rax + rcx]
        add byte[rbp + rax - 341], cl
        inc rax
        jmp fplay_LBB1_101
fplay_LBB1_103:
        mov r14, qword[rbp - 144]
        movzx eax, byte[r14 + 14]
        mov rcx, qword[rbp - 64]
        mov cl, byte[rcx + 6155]
        and cl, -32
        xor edi, edi
        cmp cl, 96
        sete dil
        add edi, edi
        sub edi, eax
        add edi, 258
        movss xmm0, dword[fplay_LCPI1_0]
        call L3_ldexp_q2
        movss dword[rbp - 56], xmm0
        movzx r14d, byte[r14 + 17]
        add r14, rbx
        xor ebx, ebx
fplay_LBB1_104:
        cmp r14, rbx
        je fplay_LBB1_106
        movzx edi, byte[rbp + rbx - 352]
        mov ecx, r13d
        shl edi, cl
        movss xmm0, dword[rbp - 56]
        call L3_ldexp_q2
        lea rax, [mp3dec_decode_frame.scratch]
        movss dword[rax + 4*rbx + 7568], xmm0
        inc rbx
        jmp fplay_LBB1_104
fplay_LBB1_106:
        imul rax, r12, 2304
        lea rcx, [mp3dec_decode_frame.scratch]
        lea r13, [rax + rcx]
        add r13, 2960
        mov rax, qword[rbp - 144]
        movzx r8d, word[rax + 10]
        mov rax, qword[rax]
        mov qword[rbp - 72], rax
        mov rdi, qword[mp3dec_decode_frame.scratch]
        mov esi, dword[mp3dec_decode_frame.scratch+8]
        mov eax, esi
        cdq
        push 8
        pop rcx
        idiv ecx
        cdqe
        mov qword[rbp - 376], rdi
        lea r10, [rdi + rax]
        add r10, 4
        mov edi, r8d
        mov r12d, dword[r10 - 4]
        bswap r12d
        mov ecx, esi
        and cl, 7
        shl r12d, cl
        or esi, -8
        xorps xmm0, xmm0
        xor eax, eax
        lea rcx, [mp3dec_decode_frame.scratch+7568]
        mov qword[rbp - 80], rcx
        movss xmm3, dword[fplay_LCPI1_4]
        movss xmm4, dword[fplay_LCPI1_2]
        movss xmm5, dword[fplay_LCPI1_3]
fplay_LBB1_107:
        test edi, edi
        jle fplay_LBB1_148
        mov rdx, qword[rbp - 144]
        movzx ecx, byte[rdx + rax + 19]
        lea r8, [rax + 1]
        mov qword[rbp - 152], r8
        movzx r8d, byte[rdx + rax + 22]
        lea rax, [L3_huffman.tabindex]
        movsx rax, word[rax + 2*rcx]
        lea rdx, [L3_huffman.tabs]
        lea r14, [rdx + 2*rax]
        cmp ecx, 15
        ja fplay_LBB1_124
        mov qword[rbp - 56], r8
fplay_LBB1_110:
        mov rax, qword[rbp - 72]
        mov ecx, edi
        movzx edi, byte[rax]
        shr edi, 1
        cmp ecx, edi
        mov r8d, edi
        mov ebx, ecx
        cmovb r8d, ecx
        mov rax, qword[rbp - 80]
        movss xmm0, dword[rax]
fplay_LBB1_111:
        mov rdx, r13
        mov r11d, r12d
        shr r11d, 27
        push 5
        pop rax
fplay_LBB1_112:
        mov ecx, r11d
        movsx r9d, word[r14 + 2*rcx]
        test r9d, r9d
        jns fplay_LBB1_114
        mov ecx, eax
        shl r12d, cl
        add esi, eax
        mov eax, r9d
        and eax, 7
        mov ecx, eax
        neg cl
        mov r11d, r12d
        shr r11d, cl
        sar r9d, 3
        sub r11d, r9d
        jmp fplay_LBB1_112
fplay_LBB1_114:
        mov ecx, r9d
        shr ecx, 8
        shl r12d, cl
        add esi, ecx
        xor eax, eax
fplay_LBB1_115:
        cmp eax, 8
        je fplay_LBB1_117
        mov r11d, r9d
        and r11d, 15
        mov ecx, r12d
        shr ecx, 27
        and ecx, -16
        or ecx, r11d
        xor ecx, 16
        movss xmm1, dword[r15 + 4*rcx]
        mulss xmm1, xmm0
        xor ecx, ecx
        test r11d, r11d
        setne cl
        shl r12d, cl
        movss dword[rdx + rax], xmm1
        add esi, ecx
        shr r9d, 4
        add rax, 4
        jmp fplay_LBB1_115
fplay_LBB1_117:
        lea r13, [rdx + rax]
fplay_LBB1_118:
        test esi, esi
        js fplay_LBB1_120
        movzx r9d, byte[r10]
        mov ecx, esi
        shl r9d, cl
        inc r10
        or r12d, r9d
        add esi, -8
        jmp fplay_LBB1_118
fplay_LBB1_120:
        dec r8d
        jne fplay_LBB1_111
        inc qword[rbp - 72]
        add qword[rbp - 80], 4
        sub ebx, edi
        mov edi, ebx
        jle fplay_LBB1_123
        lea r13, [rdx + rax]
        mov rcx, qword[rbp - 56]
        test ecx, ecx
        lea ecx, [rcx - 1]
        mov qword[rbp - 56], rcx
        jg fplay_LBB1_110
fplay_LBB1_123:
        add rdx, rax
        mov rax, qword[rbp - 152]
        mov r13, rdx
        jmp fplay_LBB1_107
fplay_LBB1_124:
        lea rax, [L3_huffman.g_linbits]
        movzx eax, byte[rcx + rax]
        push 32
        pop rdx
        sub edx, eax
fplay_LBB1_125:
        mov rcx, qword[rbp - 72]
        movzx ecx, byte[rcx]
        shr ecx, 1
        cmp edi, ecx
        mov dword[rbp - 88], ecx
        mov dword[rbp - 128], edi
        cmovb ecx, edi
        mov dword[rbp - 48], ecx
        mov rcx, qword[rbp - 80]
        movss xmm0, dword[rcx]
        mov qword[rbp - 56], r8
fplay_LBB1_126:
        mov r9d, r12d
        shr r9d, 27
        push 5
        pop rdi
fplay_LBB1_127:
        mov ecx, r9d
        movsx r8d, word[r14 + 2*rcx]
        test r8d, r8d
        jns fplay_LBB1_129
        mov ecx, edi
        shl r12d, cl
        add esi, edi
        mov edi, r8d
        and edi, 7
        mov ecx, edi
        neg cl
        mov r9d, r12d
        shr r9d, cl
        sar r8d, 3
        sub r9d, r8d
        jmp fplay_LBB1_127
fplay_LBB1_129:
        mov ecx, r8d
        shr ecx, 8
        shl r12d, cl
        add esi, ecx
        xor edi, edi
fplay_LBB1_130:
        cmp edi, 2
        je fplay_LBB1_141
        mov ebx, r8d
        and ebx, 15
        cmp ebx, 15
        jne fplay_LBB1_137
        mov r9d, r12d
        mov ecx, eax
        shl r9d, cl
        add esi, eax
fplay_LBB1_133:
        test esi, esi
        js fplay_LBB1_135
        movzx ebx, byte[r10]
        mov ecx, esi
        shl ebx, cl
        inc r10
        or r9d, ebx
        add esi, -8
        jmp fplay_LBB1_133
fplay_LBB1_135:
        mov ecx, edx
        shr r12d, cl
        lea ebx, [r12 + 15]
        cmp ebx, 128
        jg fplay_LBB1_138
        add r12d, 31
        movsxd rcx, r12d
        movss xmm1, dword[r15 + 4*rcx]
        jmp fplay_LBB1_139
fplay_LBB1_137:
        mov ecx, r12d
        shr ecx, 27
        and ecx, -16
        or ecx, ebx
        xor ecx, 16
        movss xmm2, dword[r15 + 4*rcx]
        mulss xmm2, xmm0
        mov r9d, r12d
        jmp fplay_LBB1_140
fplay_LBB1_138:
        lea r15d, [8*rbx]
        xor ecx, ecx
        cmp ebx, 1024
        setb cl
        cmovae r15d, ebx
        lea r12d, [r15 + r15]
        and r12d, 64
        mov r11d, r15d
        and r11d, 63
        sub r11d, r12d
        cvtsi2ss xmm2, r11d
        mov r11d, r15d
        and r11d, 2147483584
        add r11d, r12d
        cvtsi2ss xmm1, r11d
        divss xmm2, xmm1
        add r12d, r15d
        lea r15, [g_pow43]
        shr r12d, 6
        movaps xmm1, xmm2
        mulss xmm1, xmm4
        addss xmm1, xmm5
        mulss xmm1, xmm2
        addss xmm1, xmm3
        mulss xmm1, dword[r15 + 4*r12 + 64]
        lea r11, [fplay_LCPI1_5]
        mulss xmm1, dword[r11 + 4*rcx]
fplay_LBB1_139:
        mulss xmm1, xmm0
        mov ecx, r9d
        sar ecx, 31
        or ecx, 1
        cvtsi2ss xmm2, ecx
        mulss xmm2, xmm1
fplay_LBB1_140:
        movss dword[r13], xmm2
        xor ecx, ecx
        test ebx, ebx
        setne cl
        shl r9d, cl
        add esi, ecx
        inc edi
        add r13, 4
        shr r8d, 4
        mov r12d, r9d
        jmp fplay_LBB1_130
fplay_LBB1_141:
        mov r8, qword[rbp - 56]
fplay_LBB1_142:
        test esi, esi
        js fplay_LBB1_144
        movzx edi, byte[r10]
        mov ecx, esi
        shl edi, cl
        inc r10
        or r12d, edi
        add esi, -8
        jmp fplay_LBB1_142
fplay_LBB1_144:
        dec dword[rbp - 48]
        jne fplay_LBB1_126
        inc qword[rbp - 72]
        add qword[rbp - 80], 4
        lea ecx, [r8 - 1]
        mov edi, dword[rbp - 128]
        sub edi, dword[rbp - 88]
        jle fplay_LBB1_147
        test r8d, r8d
        mov r8d, ecx
        jg fplay_LBB1_125
fplay_LBB1_147:
        mov rax, qword[rbp - 152]
        jmp fplay_LBB1_107
fplay_LBB1_148:
        push 1
        pop rdx
        sub edx, edi
        mov rax, qword[rbp - 144]
        cmp byte[rax + 30], 0
        lea rdi, [L3_huffman.tab33]
        lea rax, [L3_huffman.tab32]
        cmove rdi, rax
        lea r14, [L3_decode_scalefactors.g_mod]
        mov r11, qword[rbp - 160]
        mov rbx, qword[rbp - 376]
fplay_LBB1_149:
        mov eax, r12d
        shr eax, 28
        movzx eax, byte[rdi + rax]
        test al, 8
        jne fplay_LBB1_151
        mov r8d, eax
        mov r9d, r12d
        shl r9d, 4
        and al, 3
        neg al
        mov ecx, eax
        shr r9d, cl
        shr r8d, 3
        add r9, r8
        movzx eax, byte[rdi + r9]
fplay_LBB1_151:
        mov ecx, eax
        and ecx, 7
        shl r12d, cl
        add ecx, esi
        mov rsi, r10
        sub rsi, rbx
        movsxd r8, ecx
        lea rsi, [r8 + 8*rsi]
        add rsi, -24
        cmp rsi, r11
        jg fplay_LBB1_178
        dec edx
        jne fplay_LBB1_155
        mov rdx, qword[rbp - 72]
        movzx edx, byte[rdx]
        cmp edx, 2
        jb fplay_LBB1_178
        inc qword[rbp - 72]
        shr edx, 1
        mov rsi, qword[rbp - 80]
        movss xmm0, dword[rsi]
        add rsi, 4
        mov qword[rbp - 80], rsi
fplay_LBB1_155:
        cmp eax, 128
        jb fplay_LBB1_159
        movaps xmm1, xmm0
        test r12d, r12d
        jns fplay_LBB1_158
        xorps xmm1, dqword[fplay_LCPI1_1]
fplay_LBB1_158:
        movss dword[r13], xmm1
        add r12d, r12d
        inc ecx
fplay_LBB1_159:
        test al, 64
        je fplay_LBB1_163
        movaps xmm1, xmm0
        test r12d, r12d
        jns fplay_LBB1_162
        xorps xmm1, dqword[fplay_LCPI1_1]
fplay_LBB1_162:
        movss dword[r13 + 4], xmm1
        add r12d, r12d
        inc ecx
fplay_LBB1_163:
        dec edx
        jne fplay_LBB1_166
        mov rdx, qword[rbp - 72]
        movzx edx, byte[rdx]
        cmp edx, 2
        jb fplay_LBB1_178
        inc qword[rbp - 72]
        shr edx, 1
        mov rsi, qword[rbp - 80]
        movss xmm0, dword[rsi]
        add rsi, 4
        mov qword[rbp - 80], rsi
fplay_LBB1_166:
        test al, 32
        je fplay_LBB1_170
        movaps xmm1, xmm0
        test r12d, r12d
        jns fplay_LBB1_169
        xorps xmm1, dqword[fplay_LCPI1_1]
fplay_LBB1_169:
        movss dword[r13 + 8], xmm1
        add r12d, r12d
        inc ecx
fplay_LBB1_170:
        test al, 16
        je fplay_LBB1_174
        movaps xmm1, xmm0
        test r12d, r12d
        jns fplay_LBB1_173
        xorps xmm1, dqword[fplay_LCPI1_1]
fplay_LBB1_173:
        movss dword[r13 + 12], xmm1
        add r12d, r12d
        inc ecx
fplay_LBB1_174:
        mov esi, ecx
fplay_LBB1_175:
        test esi, esi
        js fplay_LBB1_177
        movzx eax, byte[r10]
        mov ecx, esi
        shl eax, cl
        inc r10
        or r12d, eax
        add esi, -8
        jmp fplay_LBB1_175
fplay_LBB1_177:
        add r13, 16
        jmp fplay_LBB1_149
fplay_LBB1_178:
        mov dword[mp3dec_decode_frame.scratch+8], r11d
        mov r11, qword[rbp - 168]
        inc r11
        push 1
        pop rbx
        push 3
        pop r15
        jmp fplay_LBB1_72
fplay_LBB1_179:
        mov rcx, qword[rbp - 64]
        movzx eax, byte[rcx + 6155]
        test al, 16
        movss xmm9, dword[fplay_LCPI1_7]
        movss xmm10, dword[fplay_LCPI1_8]
        movss xmm11, dword[fplay_LCPI1_9]
        movss xmm12, dword[fplay_LCPI1_10]
        movss xmm13, dword[fplay_LCPI1_11]
        movss xmm14, dword[fplay_LCPI1_12]
        movss xmm15, dword[fplay_LCPI1_13]
        jne fplay_LBB1_182
        and eax, -32
        cmp eax, 96
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        jne fplay_LBB1_215
        lea rdi, [mp3dec_decode_frame.scratch+2960]
        mov esi, 576
        call L3_midside_stereo
        lea r8, [L3_antialias.g_aa]
        push -8
        pop rdi
        movss xmm15, dword[fplay_LCPI1_13]
        movss xmm14, dword[fplay_LCPI1_12]
        movss xmm13, dword[fplay_LCPI1_11]
        movss xmm12, dword[fplay_LCPI1_10]
        movss xmm11, dword[fplay_LCPI1_9]
        movss xmm10, dword[fplay_LCPI1_8]
        movss xmm9, dword[fplay_LCPI1_7]
        mov rcx, qword[rbp - 64]
        jmp fplay_LBB1_215
fplay_LBB1_182:
        mov rax, qword[rbp - 120]
        movzx edi, byte[rax + 17]
        or dword[rbp - 344], -1
        movzx r8d, byte[rax + 18]
        or qword[rbp - 352], -1
        lea esi, [r8 + rdi]
        mov r9, qword[rax]
        xor ecx, ecx
        lea r10, [mp3dec_decode_frame.scratch+5264]
fplay_LBB1_183:
        cmp rcx, rsi
        je fplay_LBB1_190
        movzx r11d, byte[r9 + rcx]
        xor eax, eax
fplay_LBB1_185:
        cmp rax, r11
        jae fplay_LBB1_189
        movss xmm0, dword[r10 + 4*rax]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne fplay_LBB1_188
        jp fplay_LBB1_188
        movss xmm0, dword[r10 + 4*rax + 4]
        add rax, 2
        ucomiss xmm0, xmm1
        jne fplay_LBB1_188
        jnp fplay_LBB1_185
fplay_LBB1_188:
        mov eax, ecx
        xor edx, edx
        div r15d
        mov dword[rbp + 4*rdx - 352], ecx
fplay_LBB1_189:
        lea r10, [r10 + 4*r11]
        inc rcx
        jmp fplay_LBB1_183
fplay_LBB1_190:
        xor eax, eax
        test r8d, r8d
        setne cl
        test edi, edi
        je fplay_LBB1_192
        mov edx, dword[rbp - 352]
        mov edi, dword[rbp - 348]
        cmp edx, edi
        cmovg edi, edx
        mov edx, dword[rbp - 344]
        cmp edi, edx
        cmovle edi, edx
        mov dword[rbp - 344], edi
        mov dword[rbp - 348], edi
        mov dword[rbp - 352], edi
fplay_LBB1_192:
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
fplay_LBB1_193:
        mov r8, rax
        add r8, rdi
        je fplay_LBB1_198
        lea r8d, [rsi + rdi]
        cmp dword[rbp + 4*rdi - 352], r8d
        jge fplay_LBB1_196
        mov r8b, byte[rdx + rdi]
        jmp fplay_LBB1_197
fplay_LBB1_196:
        mov r8, qword[rbp - 64]
        mov r8b, byte[r8 + 6153]
        shl r8b, 4
        sar r8b, 7
        and r8b, 3
fplay_LBB1_197:
        mov byte[rcx + rdi], r8b
        inc rdi
        jmp fplay_LBB1_193
fplay_LBB1_198:
        mov rax, qword[rbp - 120]
        mov r9, qword[rax]
        movzx eax, word[rax + 44]
        and eax, 1
        mov dword[rbp - 80], eax
        mov rcx, qword[rbp - 64]
        test byte[rcx + 6153], 8
        push 7
        pop rdx
        push 64
        pop rax
        cmove edx, eax
        mov dword[rbp - 56], edx
        xor eax, eax
        lea r12, [mp3dec_decode_frame.scratch+2960]
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        mov qword[rbp - 48], r9
fplay_LBB1_199:
        mov r15d, eax
        movzx r13d, byte[r9 + r15]
        test r13, r13
        je fplay_LBB1_214
        mov eax, r15d
        xor edx, edx
        push 3
        pop rsi
        div esi
        mov al, byte[rcx + 6155]
        cmp r15d, dword[rbp + 4*rdx - 352]
        jle fplay_LBB1_205
        lea rdx, [mp3dec_decode_frame.scratch]
        movzx r14d, byte[r15 + rdx + 16215]
        cmp dword[rbp - 56], r14d
        jbe fplay_LBB1_205
        xor ebx, ebx
        test al, 32
        sete dl
        test byte[rcx + 6153], 8
        jne fplay_LBB1_208
        mov byte[rbp - 72], dl
        lea edi, [r14 + 1]
        shr edi, 1
        mov ecx, dword[rbp - 80]
        shl edi, cl
        movss xmm0, dword[fplay_LCPI1_4]
        call L3_ldexp_q2
        test r14b, 1
        jne fplay_LBB1_209
        movss xmm1, dword[fplay_LCPI1_4]
        jmp fplay_LBB1_210
fplay_LBB1_205:
        test al, 32
        je fplay_LBB1_207
        mov rdi, r12
        mov esi, r13d
        call L3_midside_stereo
        mov r9, qword[rbp - 48]
        lea r8, [L3_antialias.g_aa]
        push -8
        pop rdi
        movss xmm15, dword[fplay_LCPI1_13]
        movss xmm14, dword[fplay_LCPI1_12]
        movss xmm13, dword[fplay_LCPI1_11]
        movss xmm12, dword[fplay_LCPI1_10]
        movss xmm11, dword[fplay_LCPI1_9]
        movss xmm10, dword[fplay_LCPI1_8]
        movss xmm9, dword[fplay_LCPI1_7]
        mov rcx, qword[rbp - 64]
fplay_LBB1_207:
        movzx eax, byte[r9 + r15]
        lea r12, [r12 + 4*rax]
        lea eax, [r15 + 1]
        jmp fplay_LBB1_199
fplay_LBB1_208:
        lea rax, [L3_stereo_process.g_pan]
        movss xmm1, dword[rax + 8*r14]
        movss xmm0, dword[rax + 8*r14 + 4]
        jmp fplay_LBB1_211
fplay_LBB1_209:
        movaps xmm1, xmm0
        movss xmm0, dword[fplay_LCPI1_4]
fplay_LBB1_210:
        mov rcx, qword[rbp - 64]
        movss xmm9, dword[fplay_LCPI1_7]
        movss xmm10, dword[fplay_LCPI1_8]
        movss xmm11, dword[fplay_LCPI1_9]
        movss xmm12, dword[fplay_LCPI1_10]
        movss xmm13, dword[fplay_LCPI1_11]
        movss xmm14, dword[fplay_LCPI1_12]
        movss xmm15, dword[fplay_LCPI1_13]
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        mov r9, qword[rbp - 48]
        mov dl, byte[rbp - 72]
fplay_LBB1_211:
        mov bl, dl
        lea rax, [fplay_LCPI1_6]
        movss xmm2, dword[rax + 4*rbx]
        mulss xmm1, xmm2
        mulss xmm0, xmm2
        xor eax, eax
fplay_LBB1_212:
        cmp r13, rax
        je fplay_LBB1_207
        movss xmm2, dword[r12 + 4*rax]
        movaps xmm3, xmm0
        mulss xmm3, xmm2
        movss dword[r12 + 4*rax + 2304], xmm3
        mulss xmm2, xmm1
        movss dword[r12 + 4*rax], xmm2
        inc rax
        jmp fplay_LBB1_212
fplay_LBB1_214:
        push 3
        pop r15
fplay_LBB1_215:
        lea r14, [mp3dec_decode_frame.scratch]
        lea r13, [mp3dec_decode_frame.scratch+3028]
        xor r9d, r9d
fplay_LBB1_216:
        cmp r9, qword[rbp - 216]
        je fplay_LBB1_245
        mov rsi, qword[rbp - 120]
        mov r10b, byte[rsi + 16]
        xor r11d, r11d
        test r10b, r10b
        setne r11b
        add r11d, r11d
        movzx eax, byte[rcx + 6154]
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
        shl r11d, cl
        cmp byte[rsi + 18], 0
        push 31
        pop rbx
        mov qword[rbp - 56], r9
        je fplay_LBB1_225
        mov byte[rbp - 48], r10b
        imul rax, r9, 2304
        lea rcx, [mp3dec_decode_frame.scratch]
        add rax, rcx
        imul ecx, r11d, 72
        lea rdi, [rcx + rax]
        add rdi, 2960
        mov rcx, qword[rbp - 120]
        movzx eax, byte[rcx + 17]
        add rax, qword[rcx]
        mov rcx, rdi
        lea rdx, [mp3dec_decode_frame.scratch+7728]
fplay_LBB1_219:
        movzx esi, byte[rax]
        test rsi, rsi
        je fplay_LBB1_224
        lea r8d, [4*rsi]
        lea rsi, [rcx + 8*rsi]
        lea r10, [rcx + r8]
        xor r9d, r9d
fplay_LBB1_221:
        cmp r8d, r9d
        je fplay_LBB1_223
        movss xmm0, dword[rcx + r9]
        movss dword[rdx], xmm0
        movss xmm0, dword[r10 + r9]
        movss dword[rdx + 4], xmm0
        movss xmm0, dword[rsi + r9]
        movss dword[rdx + 8], xmm0
        add rdx, 12
        add r9, 4
        jmp fplay_LBB1_221
fplay_LBB1_223:
        add rax, 3
        add rsi, r9
        mov rcx, rsi
        jmp fplay_LBB1_219
fplay_LBB1_224:
        lea ebx, [r11 - 1]
        lea rsi, [mp3dec_decode_frame.scratch+7728]
        sub rdx, rsi
        mov r12, r11
        call memcpy
        mov r11, r12
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        mov r9, qword[rbp - 56]
        mov r10b, byte[rbp - 48]
fplay_LBB1_225:
        imul rax, r9, 2304
        lea rcx, [mp3dec_decode_frame.scratch]
        lea r15, [rax + rcx]
        add r15, 2960
        mov rax, r14
        mov rcx, r13
fplay_LBB1_226:
        test ebx, ebx
        jle fplay_LBB1_231
        mov rdx, rcx
        mov rsi, rdi
fplay_LBB1_228:
        test rsi, rsi
        je fplay_LBB1_230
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
        jmp fplay_LBB1_228
fplay_LBB1_230:
        dec ebx
        add rcx, 72
        add rax, 72
        jmp fplay_LBB1_226
fplay_LBB1_231:
        mov qword[rbp - 72], r13
        mov qword[rbp - 48], r14
        imul r13, r9, 1152
        add r13, qword[rbp - 64]
        mov rax, qword[rbp - 120]
        mov bl, byte[rax + 15]
        test r10b, r10b
        je fplay_LBB1_233
        mov rdi, r15
        mov rsi, r13
        lea rdx, [L3_imdct_gr.g_mdct_window]
        mov ecx, r11d
        mov r14, r11
        call L3_imdct36
        mov r11, r14
        imul eax, r11d, 72
        add r15, rax
        imul eax, r11d, 36
        add r13, rax
fplay_LBB1_233:
        cmp bl, 2
        jne fplay_LBB1_237
        push 32
        pop rbx
        sub ebx, r11d
fplay_LBB1_235:
        test ebx, ebx
        jle fplay_LBB1_238
        lea r14, [rbp - 352]
        mov rdi, r14
        mov rsi, r15
        push 72
        pop rdx
        call memcpy
        mov rdi, r15
        mov rsi, r13
        push 24
        pop rdx
        call memcpy
        lea rsi, [r15 + 24]
        lea r12, [r13 + 24]
        mov rdi, r14
        mov rdx, r12
        call L3_imdct12
        lea rsi, [r15 + 48]
        lea rdi, [rbp - 348]
        mov rdx, r12
        call L3_imdct12
        lea rdi, [rbp - 344]
        mov rsi, r13
        mov rdx, r12
        call L3_imdct12
        dec ebx
        add r15, 72
        add r13, 36
        jmp fplay_LBB1_235
fplay_LBB1_237:
        xor eax, eax
        cmp bl, 3
        sete al
        imul rdx, rax, 72
        lea rax, [L3_imdct_gr.g_mdct_window]
        add rdx, rax
        push 32
        pop rcx
        sub ecx, r11d
        mov rdi, r15
        mov rsi, r13
        call L3_imdct36
fplay_LBB1_238:
        xor eax, eax
        mov r14, qword[rbp - 48]
        mov rcx, r14
        push 3
        pop r15
        movss xmm9, dword[fplay_LCPI1_7]
        movss xmm10, dword[fplay_LCPI1_8]
        movss xmm11, dword[fplay_LCPI1_9]
        movss xmm12, dword[fplay_LCPI1_10]
        movss xmm13, dword[fplay_LCPI1_11]
        movss xmm14, dword[fplay_LCPI1_12]
        movss xmm15, dword[fplay_LCPI1_13]
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        mov r13, qword[rbp - 72]
        mov r9, qword[rbp - 56]
fplay_LBB1_239:
        cmp eax, 31
        ja fplay_LBB1_244
        mov edx, 759
fplay_LBB1_241:
        lea rsi, [rdx - 758]
        cmp rsi, 17
        ja fplay_LBB1_243
        xor byte[rcx + 4*rdx + 3], -128
        add rdx, 2
        jmp fplay_LBB1_241
fplay_LBB1_243:
        add eax, 2
        add rcx, 144
        jmp fplay_LBB1_239
fplay_LBB1_244:
        inc r9
        add qword[rbp - 120], 32
        mov eax, 2304
        add r13, rax
        add r14, rax
        mov rcx, qword[rbp - 64]
        jmp fplay_LBB1_216
fplay_LBB1_245:
        mov rax, qword[rbp - 208]
        movsxd rax, dword[rax + 8]
        test eax, eax
        mov ecx, 0
        mov qword[rbp - 48], rax
        cmovg ecx, eax
        mov qword[rbp - 56], rcx
        lea rcx, [mp3dec_decode_frame.scratch+2960]
        lea rdx, [mp3dec_decode_frame.scratch+4040]
        xor esi, esi
fplay_LBB1_246:
        cmp rsi, qword[rbp - 56]
        je fplay_LBB1_260
        imul rdi, rsi, 2304
        lea r8, [mp3dec_decode_frame.scratch]
        add rdi, r8
        add rdi, 2960
        mov r8, rcx
        mov r9, rdx
        xor r10d, r10d
        push 25
        pop r15
fplay_LBB1_248:
        cmp r10, 18
        je fplay_LBB1_259
        lea r11, [rdi + 4*r10]
        xor ebx, ebx
        mov r14, r8
        mov r12, r9
        xor r13d, r13d
fplay_LBB1_250:
        cmp r13, 96
        je fplay_LBB1_252
        movss xmm0, dword[r14]
        movss xmm1, dword[r12]
        movss xmm2, dword[r14 + 1152]
        movss xmm3, dword[r12 + 1152]
        movaps xmm4, xmm0
        addss xmm4, xmm3
        movaps xmm5, xmm1
        addss xmm5, xmm2
        subss xmm1, xmm2
        lea rax, [mp3d_DCT_II.g_sec]
        mulss xmm1, dword[r13 + rax]
        subss xmm0, xmm3
        mulss xmm0, dword[r13 + rax + 4]
        movaps xmm2, xmm5
        addss xmm2, xmm4
        movss dword[rbp + rbx - 352], xmm2
        subss xmm4, xmm5
        movss xmm2, dword[r13 + rax + 8]
        mulss xmm4, xmm2
        movss dword[rbp + rbx - 320], xmm4
        movaps xmm3, xmm1
        addss xmm3, xmm0
        movss dword[rbp + rbx - 288], xmm3
        subss xmm0, xmm1
        mulss xmm0, xmm2
        movss dword[rbp + rbx - 256], xmm0
        add r13, 12
        add r12, -72
        add r14, 72
        add rbx, 4
        jmp fplay_LBB1_250
fplay_LBB1_252:
        xor r14d, r14d
fplay_LBB1_253:
        cmp r14d, 128
        je fplay_LBB1_255
        movss xmm3, dword[rbp + r14 - 352]
        movss xmm8, dword[rbp + r14 - 348]
        movss xmm7, dword[rbp + r14 - 344]
        movss xmm6, dword[rbp + r14 - 340]
        movss xmm1, dword[rbp + r14 - 336]
        movss xmm2, dword[rbp + r14 - 332]
        movss xmm0, dword[rbp + r14 - 328]
        movss xmm5, dword[rbp + r14 - 324]
        movaps xmm4, xmm3
        subss xmm4, xmm5
        addss xmm3, xmm5
        movaps xmm5, xmm8
        subss xmm5, xmm0
        addss xmm8, xmm0
        movaps xmm0, xmm7
        subss xmm0, xmm2
        addss xmm7, xmm2
        movaps xmm2, xmm6
        subss xmm2, xmm1
        addss xmm6, xmm1
        movaps xmm1, xmm3
        subss xmm1, xmm6
        addss xmm6, xmm3
        movaps xmm3, xmm8
        subss xmm3, xmm7
        addss xmm7, xmm8
        movaps xmm8, xmm7
        addss xmm8, xmm6
        movss dword[rbp + r14 - 352], xmm8
        subss xmm6, xmm7
        mulss xmm6, xmm9
        movss dword[rbp + r14 - 336], xmm6
        addss xmm2, xmm0
        addss xmm0, xmm5
        mulss xmm0, xmm9
        addss xmm5, xmm4
        movaps xmm6, xmm5
        mulss xmm6, xmm10
        subss xmm2, xmm6
        movaps xmm6, xmm2
        mulss xmm6, xmm11
        addss xmm6, xmm5
        movaps xmm5, xmm4
        subss xmm5, xmm0
        addss xmm0, xmm4
        movaps xmm4, xmm0
        addss xmm4, xmm6
        subss xmm0, xmm6
        mulss xmm6, xmm10
        subss xmm2, xmm6
        addss xmm3, xmm1
        mulss xmm3, xmm9
        mulss xmm4, xmm12
        movss dword[rbp + r14 - 348], xmm4
        movaps xmm4, xmm1
        addss xmm4, xmm3
        mulss xmm4, xmm13
        movss dword[rbp + r14 - 344], xmm4
        movaps xmm4, xmm5
        subss xmm4, xmm2
        mulss xmm4, xmm14
        movss dword[rbp + r14 - 340], xmm4
        addss xmm5, xmm2
        mulss xmm5, xmm15
        movss dword[rbp + r14 - 332], xmm5
        subss xmm1, xmm3
        mulss xmm1, dword[fplay_LCPI1_14]
        movss dword[rbp + r14 - 328], xmm1
        mulss xmm0, dword[fplay_LCPI1_15]
        movss dword[rbp + r14 - 324], xmm0
        add r14, 32
        jmp fplay_LBB1_253
fplay_LBB1_255:
        mov rbx, r15
fplay_LBB1_256:
        cmp rbx, 32
        je fplay_LBB1_258
        movss xmm0, dword[rbp + 4*rbx - 452]
        movss dword[r11], xmm0
        movss xmm0, dword[rbp + 4*rbx - 356]
        movss xmm1, dword[rbp + 4*rbx - 352]
        movss xmm2, dword[rbp + 4*rbx - 388]
        addss xmm2, xmm0
        addss xmm2, xmm1
        movss xmm3, dword[rbp + 4*rbx - 420]
        addss xmm3, dword[rbp + 4*rbx - 416]
        movss dword[r11 + 72], xmm2
        movss dword[r11 + 144], xmm3
        addss xmm0, dword[rbp + 4*rbx - 384]
        addss xmm0, xmm1
        movss dword[r11 + 216], xmm0
        add r11, 288
        inc rbx
        jmp fplay_LBB1_256
fplay_LBB1_258:
        movss xmm0, dword[rbp - 324]
        movss dword[r11], xmm0
        movss xmm0, dword[rbp - 228]
        movss xmm1, dword[rbp - 260]
        addss xmm1, xmm0
        movss dword[r11 + 72], xmm1
        movss xmm1, dword[rbp - 292]
        movss dword[r11 + 144], xmm1
        movss dword[r11 + 216], xmm0
        inc r10
        add r9, 4
        add r8, 4
        jmp fplay_LBB1_248
fplay_LBB1_259:
        inc rsi
        mov edi, 2304
        add rdx, rdi
        add rcx, rdi
        push 3
        pop r15
        jmp fplay_LBB1_246
fplay_LBB1_260:
        mov edx, 3840
        lea rdi, [mp3dec_decode_frame.scratch+7728]
        mov rsi, qword[rbp - 360]
        call memcpy
        mov rax, qword[rbp - 48]
        mov rcx, rax
        shl rcx, 5
        mov qword[rbp - 456], rcx
        dec rax
        imul rcx, rax, 576
        mov qword[rbp - 480], rcx
        cdqe
        mov qword[rbp - 472], rax
        lea rcx, [mp3dec_decode_frame.scratch+10000]
        lea rax, [mp3dec_decode_frame.scratch+10256]
        mov qword[rbp - 448], rax
        lea rax, [mp3dec_decode_frame.scratch+10512]
        mov qword[rbp - 440], rax
        lea rax, [mp3dec_decode_frame.scratch+10768]
        mov qword[rbp - 432], rax
        lea rax, [mp3dec_decode_frame.scratch+11024]
        mov qword[rbp - 424], rax
        lea rax, [mp3dec_decode_frame.scratch+11280]
        mov qword[rbp - 416], rax
        lea rax, [mp3dec_decode_frame.scratch+11536]
        mov qword[rbp - 408], rax
        lea rax, [mp3dec_decode_frame.scratch+11792]
        mov qword[rbp - 400], rax
        xor ebx, ebx
fplay_LBB1_261:
        cmp rbx, 17
        ja fplay_LBB1_290
        lea r14, [mp3dec_decode_frame.scratch]
        lea rdx, [r14 + 4*rbx]
        add rdx, 2960
        mov rax, rbx
        imul rax, qword[rbp - 456]
        mov qword[rbp - 464], rcx
        mov rcx, qword[rbp - 368]
        lea r13, [rcx + 2*rax]
        mov qword[rbp - 488], rbx
        shl rbx, 8
        lea rsi, [rbx + r14]
        add rsi, 7728
        mov rax, qword[rbp - 480]
        lea rcx, [rdx + 4*rax]
        mov qword[rbp - 376], rcx
        mov rcx, qword[rbp - 472]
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
        mov qword[rbp - 160], rdx
        movss xmm0, dword[rdx + 4*rax + 4]
        mov qword[rbp - 216], rsi
        movss dword[rsi + 4348], xmm0
        lea rax, [rbx + r14 + 7968]
        mov qword[rbp - 56], rax
        lea rdx, [rbx + r14 + 7972]
        mov rdi, r12
        mov r15, qword[rbp - 48]
        mov esi, r15d
        call mp3d_synth_pair
        mov qword[rbp - 72], r12
        mov r14, qword[rbp - 456]
        lea rdi, [r12 + 2*r14]
        lea rax, [mp3dec_decode_frame.scratch]
        lea r12, [rbx + rax]
        add r12, 8224
        lea rdx, [rbx + rax]
        add rdx, 8228
        mov esi, r15d
        call mp3d_synth_pair
        mov rdi, r13
        mov esi, r15d
        mov rdx, qword[rbp - 56]
        call mp3d_synth_pair
        mov qword[rbp - 80], r13
        lea rdi, [2*r14]
        add rdi, r13
        mov esi, r15d
        mov rdx, r12
        call mp3d_synth_pair
        mov r8, qword[rbp - 464]
        mov r9, qword[rbp - 448]
        mov r10, qword[rbp - 440]
        mov r11, qword[rbp - 432]
        mov rbx, qword[rbp - 424]
        mov r12, qword[rbp - 416]
        mov r13, qword[rbp - 408]
        mov r14, qword[rbp - 400]
        push 14
        pop r15
        lea rax, [mp3d_synth.g_win]
        mov qword[rbp - 128], rax
fplay_LBB1_263:
        test r15, r15
        js fplay_LBB1_289
        push 31
        pop rax
        sub rax, r15
        imul rax, rax, 72
        mov rdx, qword[rbp - 160]
        movss xmm0, dword[rdx + rax]
        mov rcx, r15
        shl rcx, 4
        mov rsi, qword[rbp - 216]
        movss dword[rsi + rcx + 3840], xmm0
        mov rdi, qword[rbp - 376]
        movss xmm0, dword[rdi + rax]
        movss dword[rsi + rcx + 3844], xmm0
        movss xmm0, dword[rdx + rax + 4]
        movss dword[rsi + rcx + 3848], xmm0
        movss xmm0, dword[rdi + rax + 4]
        movss dword[rsi + rcx + 3852], xmm0
        imul rax, r15, 72
        movss xmm0, dword[rdx + rax + 76]
        movss dword[rsi + rcx + 4096], xmm0
        movss xmm0, dword[rdi + rax + 76]
        movss dword[rsi + rcx + 4100], xmm0
        movss xmm0, dword[rdx + rax + 72]
        movss dword[rsi + rcx + 3592], xmm0
        movss xmm0, dword[rdi + rax + 72]
        movss dword[rsi + rcx + 3596], xmm0
        mov rcx, qword[rbp - 128]
        movss xmm0, dword[rcx]
        movss xmm1, dword[rcx + 4]
        xor eax, eax
fplay_LBB1_265:
        cmp rax, 4
        je fplay_LBB1_267
        movss xmm2, dword[r14 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r14 + 4*rax - 3840]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        movss dword[rbp + 4*rax - 112], xmm5
        mulss xmm2, xmm0
        mulss xmm4, xmm1
        subss xmm2, xmm4
        movss dword[rbp + 4*rax - 352], xmm2
        inc rax
        jmp fplay_LBB1_265
fplay_LBB1_267:
        movss xmm0, dword[rcx + 8]
        movss xmm1, dword[rcx + 12]
        xor eax, eax
fplay_LBB1_268:
        cmp rax, 4
        je fplay_LBB1_270
        movss xmm2, dword[r13 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r13 + 4*rax - 3328]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 112]
        movss dword[rbp + 4*rax - 112], xmm5
        mulss xmm4, xmm1
        mulss xmm2, xmm0
        subss xmm4, xmm2
        addss xmm4, dword[rbp + 4*rax - 352]
        movss dword[rbp + 4*rax - 352], xmm4
        inc rax
        jmp fplay_LBB1_268
fplay_LBB1_270:
        movss xmm0, dword[rcx + 16]
        movss xmm1, dword[rcx + 20]
        xor eax, eax
fplay_LBB1_271:
        cmp rax, 4
        je fplay_LBB1_273
        movss xmm2, dword[r12 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r12 + 4*rax - 2816]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 112]
        movss dword[rbp + 4*rax - 112], xmm5
        mulss xmm2, xmm0
        mulss xmm4, xmm1
        subss xmm2, xmm4
        addss xmm2, dword[rbp + 4*rax - 352]
        movss dword[rbp + 4*rax - 352], xmm2
        inc rax
        jmp fplay_LBB1_271
fplay_LBB1_273:
        movss xmm0, dword[rcx + 24]
        movss xmm1, dword[rcx + 28]
        xor eax, eax
fplay_LBB1_274:
        cmp rax, 4
        je fplay_LBB1_276
        movss xmm2, dword[rbx + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[rbx + 4*rax - 2304]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 112]
        movss dword[rbp + 4*rax - 112], xmm5
        mulss xmm4, xmm1
        mulss xmm2, xmm0
        subss xmm4, xmm2
        addss xmm4, dword[rbp + 4*rax - 352]
        movss dword[rbp + 4*rax - 352], xmm4
        inc rax
        jmp fplay_LBB1_274
fplay_LBB1_276:
        movss xmm0, dword[rcx + 32]
        movss xmm1, dword[rcx + 36]
        xor eax, eax
fplay_LBB1_277:
        cmp rax, 4
        je fplay_LBB1_279
        movss xmm2, dword[r11 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r11 + 4*rax - 1792]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 112]
        movss dword[rbp + 4*rax - 112], xmm5
        mulss xmm2, xmm0
        mulss xmm4, xmm1
        subss xmm2, xmm4
        addss xmm2, dword[rbp + 4*rax - 352]
        movss dword[rbp + 4*rax - 352], xmm2
        inc rax
        jmp fplay_LBB1_277
fplay_LBB1_279:
        movss xmm0, dword[rcx + 40]
        movss xmm1, dword[rcx + 44]
        xor eax, eax
fplay_LBB1_280:
        cmp rax, 4
        je fplay_LBB1_282
        movss xmm2, dword[r10 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r10 + 4*rax - 1280]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 112]
        movss dword[rbp + 4*rax - 112], xmm5
        mulss xmm4, xmm1
        mulss xmm2, xmm0
        subss xmm4, xmm2
        addss xmm4, dword[rbp + 4*rax - 352]
        movss dword[rbp + 4*rax - 352], xmm4
        inc rax
        jmp fplay_LBB1_280
fplay_LBB1_282:
        movss xmm0, dword[rcx + 48]
        movss xmm1, dword[rcx + 52]
        xor eax, eax
fplay_LBB1_283:
        cmp rax, 4
        je fplay_LBB1_285
        movss xmm2, dword[r9 + 4*rax]
        movaps xmm3, xmm1
        mulss xmm3, xmm2
        movss xmm4, dword[r9 + 4*rax - 768]
        movaps xmm5, xmm0
        mulss xmm5, xmm4
        addss xmm5, xmm3
        addss xmm5, dword[rbp + 4*rax - 112]
        movss dword[rbp + 4*rax - 112], xmm5
        mulss xmm2, xmm0
        mulss xmm4, xmm1
        subss xmm2, xmm4
        addss xmm2, dword[rbp + 4*rax - 352]
        movss dword[rbp + 4*rax - 352], xmm2
        inc rax
        jmp fplay_LBB1_283
fplay_LBB1_285:
        movss xmm0, dword[rcx + 56]
        movss xmm1, dword[rcx + 60]
        xor eax, eax
fplay_LBB1_286:
        cmp rax, 4
        je fplay_LBB1_288
        movss xmm2, dword[r8 + 4*rax - 256]
        movss xmm3, dword[r8 + 4*rax]
        movaps xmm4, xmm1
        mulss xmm4, xmm3
        movaps xmm5, xmm0
        mulss xmm5, xmm2
        addss xmm5, xmm4
        addss xmm5, dword[rbp + 4*rax - 112]
        movss dword[rbp + 4*rax - 112], xmm5
        mulss xmm2, xmm1
        mulss xmm3, xmm0
        subss xmm2, xmm3
        addss xmm2, dword[rbp + 4*rax - 352]
        movss dword[rbp + 4*rax - 352], xmm2
        inc rax
        jmp fplay_LBB1_286
fplay_LBB1_288:
        add rcx, 64
        mov qword[rbp - 128], rcx
        movss xmm0, dword[rbp - 348]
        mov qword[rbp - 88], r8
        mov qword[rbp - 152], r9
        mov qword[rbp - 144], r10
        mov qword[rbp - 120], r11
        call mp3d_scale_pcm
        mov qword[rbp - 168], rbx
        push 15
        pop rbx
        sub rbx, r15
        mov rcx, qword[rbp - 48]
        imul rbx, rcx
        mov rcx, qword[rbp - 72]
        mov word[rcx + 2*rbx], ax
        movss xmm0, dword[rbp - 108]
        call mp3d_scale_pcm
        mov qword[rbp - 56], r15
        mov rcx, qword[rbp - 56]
        lea r15, [rcx + 17]
        imul r15, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov word[rcx + 2*r15], ax
        movss xmm0, dword[rbp - 352]
        call mp3d_scale_pcm
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*rbx], ax
        mov rbx, rcx
        movss xmm0, dword[rbp - 112]
        call mp3d_scale_pcm
        mov word[rbx + 2*r15], ax
        movss xmm0, dword[rbp - 340]
        call mp3d_scale_pcm
        push 47
        pop rbx
        sub rbx, qword[rbp - 56]
        imul rbx, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov word[rcx + 2*rbx], ax
        movss xmm0, dword[rbp - 100]
        call mp3d_scale_pcm
        mov rcx, qword[rbp - 56]
        lea r15, [rcx + 49]
        imul r15, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov word[rcx + 2*r15], ax
        movss xmm0, dword[rbp - 344]
        call mp3d_scale_pcm
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*rbx], ax
        mov rbx, qword[rbp - 168]
        movss xmm0, dword[rbp - 104]
        call mp3d_scale_pcm
        mov r11, qword[rbp - 120]
        mov r10, qword[rbp - 144]
        mov r9, qword[rbp - 152]
        mov r8, qword[rbp - 88]
        mov rcx, qword[rbp - 80]
        mov word[rcx + 2*r15], ax
        mov r15, qword[rbp - 56]
        dec r15
        add r14, -16
        add r13, -16
        add r12, -16
        add rbx, -16
        add r11, -16
        add r10, -16
        add r9, -16
        add r8, -16
        jmp fplay_LBB1_263
fplay_LBB1_289:
        mov rbx, qword[rbp - 488]
        add rbx, 2
        mov eax, 512
        add qword[rbp - 400], rax
        add qword[rbp - 408], rax
        add qword[rbp - 416], rax
        add qword[rbp - 424], rax
        add qword[rbp - 432], rax
        add qword[rbp - 440], rax
        add qword[rbp - 448], rax
        mov rcx, qword[rbp - 464]
        add rcx, rax
        push 3
        pop r15
        jmp fplay_LBB1_261
fplay_LBB1_290:
        cmp dword[rbp - 48], 1
        jne fplay_LBB1_294
        xor eax, eax
        mov r12, qword[rbp - 64]
        mov rdx, qword[rbp - 136]
        push 1
        pop rbx
        lea r14, [L3_decode_scalefactors.g_mod]
fplay_LBB1_292:
        cmp rax, 959
        ja fplay_LBB1_295
        lea rsi, [mp3dec_decode_frame.scratch]
        movss xmm0, dword[rsi + 4*rax + 12336]
        mov rsi, qword[rbp - 360]
        movss dword[rsi + 4*rax], xmm0
        add rax, 2
        jmp fplay_LBB1_292
fplay_LBB1_294:
        mov edx, 3840
        mov rdi, qword[rbp - 360]
        lea rsi, [mp3dec_decode_frame.scratch+12336]
        call memcpy
        mov r12, qword[rbp - 64]
        mov rdx, qword[rbp - 136]
        push 1
        pop rbx
        lea r14, [L3_decode_scalefactors.g_mod]
fplay_LBB1_295:
        mov esi, dword[rbp - 384]
        inc esi
        mov rax, qword[rbp - 208]
        movsxd rax, dword[rax + 8]
        imul rax, rax, 1152
        add qword[rbp - 368], rax
        jmp fplay_LBB1_70
fplay_LBB1_296:
        mov r15d, dword[mp3dec_decode_frame.scratch+8]
        mov ebx, dword[mp3dec_decode_frame.scratch+12]
        add r15d, 7
        shr r15d, 3
fplay_LBB1_297:
        shr ebx, 3
        mov eax, ebx
        sub eax, r15d
        mov r14d, 511
        cmp eax, r14d
        cmovl r14d, eax
        test eax, eax
        jle fplay_LBB1_299
        add ebx, -511
        cmp eax, 512
        cmovae r15d, ebx
        lea rdi, [r12 + 6156]
        lea rax, [mp3dec_decode_frame.scratch]
        lea rsi, [r15 + rax]
        add rsi, 16
        mov edx, r14d
        call memmove
        mov r12, qword[rbp - 64]
fplay_LBB1_299:
        mov dword[r12 + 6144], r14d
        mov rdi, qword[rbp - 392]
        call hdr_frame_samples
        mov ecx, eax
        xor eax, eax
        mov edx, dword[rbp - 380]
        cmp edx, dword[rbp - 200]
        cmovge eax, ecx
        jmp fplay_LBB1_64
fplay_LBB1_300:
        mov rax, qword[rbp - 80]
        mov r12d, eax
        mov rdi, qword[rbp - 64]
        mov rax, qword[rbp - 48]
        mov rbx, qword[rbp - 88]
        jmp fplay_LBB1_33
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
        je fplay_LBB2_4
        mov cl, byte[rbx + 1]
        xor cl, byte[r14 + 1]
        cmp cl, 1
        ja fplay_LBB2_4
        mov dl, byte[r14 + 2]
        mov cl, byte[rbx + 2]
        mov esi, ecx
        xor sil, dl
        test sil, 12
        jne fplay_LBB2_4
        cmp dl, 16
        setb al
        cmp cl, 16
        setae cl
        xor cl, al
        movzx eax, cl
fplay_LBB2_4:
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
        je fplay_LBB4_2
        mov al, byte[rdi + 1]
        not al
        xor ecx, ecx
        test al, 6
        sete cl
        lea eax, [rcx + 2*rcx]
        inc eax
fplay_LBB4_2:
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
        jg fplay_LBB8_5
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
fplay_LBB8_2:
        lea edi, [rcx + 8]
        cmp edi, 9
        jb fplay_LBB8_4
        shl eax, cl
        or esi, eax
        movzx eax, byte[rdx]
        add ecx, -8
        inc rdx
        jmp fplay_LBB8_2
fplay_LBB8_4:
        neg cl
        shr eax, cl
        or eax, esi
        pop rbp
fplay_LBB8_5:
        ret
fplay_aac_alloc:
        cmp rdi, 2097136
        jbe fplay_LBB9_3
        xor eax, eax
        ret
fplay_LBB9_3:
        push rbp
        mov rbp, rsp
        add edi, 15
        and edi, 4194288
        push 16
        pop rcx
        cmovne rcx, rdi
        mov rdx, qword[aac_heap]
        lea rsi, [rdx + 2097152]
fplay_LBB9_4:
        cmp rdx, rsi
        jae fplay_LBB9_5
        cmp dword[rdx + 8], 0
        mov rdi, qword[rdx]
        jne fplay_LBB9_16
        lea rax, [rdx + 16]
fplay_LBB9_8:
        lea r8, [rax + rdi]
        cmp r8, rsi
        jae fplay_LBB9_11
        cmp dword[r8 + 8], 0
        jne fplay_LBB9_11
        mov r8, qword[rdx + rdi + 16]
        add rdi, r8
        add rdi, 16
        mov qword[rdx], rdi
        jmp fplay_LBB9_8
fplay_LBB9_11:
        mov r8, rdi
        sub r8, rcx
        jae fplay_LBB9_12
fplay_LBB9_16:
        add rdx, rdi
        add rdx, 16
        jmp fplay_LBB9_4
fplay_LBB9_5:
        xor eax, eax
        jmp fplay_LBB9_15
fplay_LBB9_12:
        lea rsi, [rcx + 32]
        cmp rdi, rsi
        jb fplay_LBB9_14
        add r8, -16
        mov qword[rdx + rcx + 16], r8
        and qword[rdx + rcx + 24], 0
        mov qword[rdx], rcx
fplay_LBB9_14:
        mov dword[rdx + 8], 1
fplay_LBB9_15:
        pop rbp
        ret
fplay_aac_free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je fplay_LBB10_2
        and dword[rdi - 8], 0
fplay_LBB10_2:
        pop rbp
        ret
abs:
        push rbp
        mov rbp, rsp
        mov eax, edi
        neg eax
        cmovs eax, edi
        pop rbp
        ret
qsort:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 88], rcx
        mov qword[rbp - 64], rsi
        mov r12, rdi
        mov r14, rdx
        neg r14
        push 1
        pop rbx
        mov qword[rbp - 48], rdi
        mov qword[rbp - 56], rdx
fplay_LBB12_1:
        cmp rbx, qword[rbp - 64]
        jae fplay_LBB12_9
        mov r13, rbx
        imul r13, rdx
        add r13, qword[rbp - 48]
        mov qword[rbp - 72], r12
        mov qword[rbp - 80], rbx
fplay_LBB12_3:
        sub rbx, 1
        jb fplay_LBB12_10
        lea r15, [r14 + r13]
        mov rdi, r15
        mov rsi, r13
        call qword[rbp - 88]
        test eax, eax
        jle fplay_LBB12_10
        xor eax, eax
fplay_LBB12_6:
        mov rcx, r14
        add rcx, rax
        je fplay_LBB12_7
        mov cl, byte[r13 + rax]
        mov dl, byte[r12 + rax]
        mov byte[r13 + rax], dl
        mov byte[r12 + rax], cl
        inc rax
        jmp fplay_LBB12_6
fplay_LBB12_7:
        add r12, r14
        mov r13, r15
        jmp fplay_LBB12_3
fplay_LBB12_10:
        mov rbx, qword[rbp - 80]
        inc rbx
        mov rdx, qword[rbp - 56]
        mov r12, qword[rbp - 72]
        add r12, rdx
        jmp fplay_LBB12_1
fplay_LBB12_9:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fplay_avc_alloc:
        cmp rdi, 67108864
        jbe fplay_LBB13_3
        xor eax, eax
        ret
fplay_LBB13_3:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        add edi, 15
        and edi, 268435440
        push 16
        pop r14
        cmovne r14, rdi
        lea rax, [avc+4648]
fplay_LBB13_4:
        mov rcx, rax
        mov rax, qword[rax]
        test rax, rax
        je fplay_LBB13_7
        cmp qword[rax + 8], r14
        jb fplay_LBB13_4
        mov rdx, qword[rax]
        mov qword[rcx], rdx
        add rax, 16
        jmp fplay_LBB13_13
fplay_LBB13_7:
        mov rax, qword[avc+4688]
        lea r15, [r14 + rax]
        add r15, 16
        cmp r15, 67108864
        jbe fplay_LBB13_9
fplay_LBB13_8:
        xor eax, eax
        jmp fplay_LBB13_13
fplay_LBB13_9:
        cmp r15, qword[avc+4696]
        jbe fplay_LBB13_12
        lea ebx, [r15 + 65535]
        and ebx, 268369920
        mov rdi, rbx
        call k64_image_resize
        test rax, rax
        js fplay_LBB13_8
        mov qword[avc+4696], rbx
        mov rax, qword[avc+4688]
fplay_LBB13_12:
        mov rcx, qword[avc+4656]
        mov qword[avc+4688], r15
        add rax, rcx
        add rax, 16
        mov qword[rax - 8], r14
fplay_LBB13_13:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
fplay_avc_free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je fplay_LBB14_2
        mov rax, qword[avc+4648]
        mov qword[rdi - 16], rax
        add rdi, -16
        mov qword[avc+4648], rdi
fplay_LBB14_2:
        pop rbp
        ret
fplay_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        or dword[fd], -1
        mov dword[volume], 10
        lea rax, [fplay_L_str]
        mov qword[notice], rax
        test rdi, rdi
        je fplay_LBB15_3
        cmp byte[rdi], 0
        je fplay_LBB15_3
        call open_movie
        jmp fplay_LBB15_4
fplay_LBB15_3:
        call show_notice
fplay_LBB15_4:
        push 1
        pop r12
        push 15
        pop r13
fplay_LBB15_5:
        cmp dword[playing], 0
        mov rdx, r12
        jne fplay_LBB15_9
        test byte[dragging], 1
        mov rdx, r12
        jne fplay_LBB15_9
        cmp dword[full_width], 0
        mov rdx, r12
        jne fplay_LBB15_9
        call fplay_picker_pending
        cmp eax, 1
        mov edx, 0
        sbb rdx, rdx
        or rdx, 5
fplay_LBB15_9:
        mov rdi, r13
        push 31
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        jne fplay_LBB15_191
        test bl, 1
        je fplay_LBB15_18
        call key_event
        mov r14d, eax
        shr r14d, 8
        cmp r14d, 1
        jne fplay_LBB15_14
        cmp dword[full_width], 0
        je fplay_LBB15_191
fplay_LBB15_13:
        call toggle_fullscreen
        jmp fplay_LBB15_18
fplay_LBB15_14:
        cmp r14d, 57
        jne fplay_LBB15_134
        test byte[space_held], 1
        jne fplay_LBB15_134
        mov byte[space_held], 1
fplay_LBB15_17:
        call toggle
fplay_LBB15_18:
        cmp dword[full_width], 0
        je fplay_LBB15_120
        xor edi, edi
        call fplay_pointer
        mov r14, rax
        shr r14, 34
        and r14d, 1
        je fplay_LBB15_22
        cmp dword[middle_held], 0
        jne fplay_LBB15_22
        call toggle_fullscreen
fplay_LBB15_22:
        mov dword[middle_held], r14d
fplay_LBB15_23:
        test bl, 8
        je fplay_LBB15_26
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je fplay_LBB15_26
        mov edi, dword[volume]
        sub edi, eax
        call set_volume
fplay_LBB15_26:
        call fplay_picker
        test rax, rax
        lea r15, [audio_input]
        je fplay_LBB15_28
        mov rdi, rax
        call open_movie
fplay_LBB15_28:
        cmp dword[playing], 0
        je fplay_LBB15_5
        call clock_ticks
        mov r14, rax
        sub r14, qword[anchor_time]
        cmp dword[movie+84], 0
        je fplay_LBB15_146
        test byte[audio_failed], 1
        jne fplay_LBB15_146
        mov rax, qword[audio_next]
        cmp rax, qword[audio_limit]
        jae fplay_LBB15_146
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js fplay_LBB15_146
        imul rsi, r14, 480
        add rsi, qword[audio_base]
        test rax, rax
        jne fplay_LBB15_36
        mov rdx, qword[audio_next]
        mov ecx, 1920
        add rdx, rcx
        cmp rdx, rsi
        jae fplay_LBB15_36
        mov qword[audio_next], rsi
fplay_LBB15_36:
        add rsi, 1920
        mov qword[rbp - 96], r14
        mov qword[rbp - 104], rsi
fplay_LBB15_37:
        cmp rax, 1
        jg fplay_LBB15_146
        mov rbx, qword[audio_next]
        mov rcx, qword[audio_limit]
        sub rcx, rbx
        jbe fplay_LBB15_146
        cmp rbx, rsi
        jae fplay_LBB15_146
        mov qword[rbp - 112], rax
        mov eax, 960
        mov r12, rcx
        cmp rcx, rax
        cmovae r12, rax
        mov rdi, rbx
        call source_samples
        mov qword[rbp - 64], rax
        mov qword[rbp - 88], r12
        lea rdi, [rbx + r12]
        dec rdi
        call source_samples
        mov r8, rax
        mov eax, dword[movie+88]
        cmp eax, 256
        je fplay_LBB15_58
        cmp eax, 85
        jne fplay_LBB15_98
        mov eax, dword[mp3_samples]
        test rax, rax
        lea r11, [audio_output]
        je fplay_LBB15_145
        mov rdx, qword[rbp - 64]
        sub r8d, edx
        inc r8d
        mov ecx, r8d
        add rcx, rdx
        mov edx, dword[mp3_count]
        imul rdx, rax
        cmp rcx, rdx
        ja fplay_LBB15_145
        mov eax, dword[movie+72]
        add eax, eax
        mov dword[rbp - 48], eax
        lea r14, [audio_input]
        mov rcx, qword[rbp - 64]
fplay_LBB15_45:
        test r8d, r8d
        je fplay_LBB15_99
        mov r15d, dword[mp3_samples]
        mov rax, rcx
        xor edx, edx
        div r15
        mov r13, rax
        cmp dword[mp3_count], r13d
        jbe fplay_LBB15_145
        mov rbx, rdx
        mov qword[rbp - 72], rcx
        mov eax, dword[mp3_next]
        lea ecx, [r13 + 1]
        cmp eax, ecx
        je fplay_LBB15_57
        mov ecx, r13d
        sub ecx, eax
        setb dl
        cmp ecx, 13
        setae cl
        or cl, dl
        cmp cl, 1
        jne fplay_LBB15_50
        mov byte[mp3_decoder+6152], 0
        mov eax, r13d
        sub eax, 12
        mov ecx, 0
        cmovb eax, ecx
        mov dword[mp3_next], eax
fplay_LBB15_50:
        mov qword[rbp - 56], r8
fplay_LBB15_51:
        cmp eax, r13d
        ja fplay_LBB15_56
        mov r15, qword[mp3_index]
        lea ecx, [rax + 1]
        mov dword[mp3_next], ecx
        mov r12d, eax
        shl r12, 4
        mov rdi, qword[r15 + r12]
        mov esi, dword[r15 + r12 + 8]
        call mp3_view
        test rax, rax
        je fplay_LBB15_144
        add r15, r12
        mov edx, dword[r15 + 8]
        lea rdi, [mp3_decoder]
        mov rsi, rax
        lea rcx, [mp3_decoded]
        lea r8, [rbp - 240]
        call mp3dec_decode_frame
        mov edx, dword[mp3_samples]
        cmp eax, edx
        je fplay_LBB15_55
        imul edx, dword[movie+72]
        add rdx, rdx
        lea rdi, [mp3_decoded]
        xor esi, esi
        call memset
fplay_LBB15_55:
        mov eax, dword[mp3_next]
        jmp fplay_LBB15_51
fplay_LBB15_56:
        mov r15d, dword[mp3_samples]
        mov r8, qword[rbp - 56]
fplay_LBB15_57:
        sub r15d, ebx
        cmp r8d, r15d
        cmovb r15d, r8d
        imul ebx, dword[movie+72]
        lea rax, [mp3_decoded]
        lea rsi, [rax + 2*rbx]
        mov eax, dword[rbp - 48]
        mov ebx, eax
        imul ebx, r15d
        mov rdi, r14
        mov rdx, rbx
        mov r12, r8
        call memcpy
        mov r8, r12
        lea r11, [audio_output]
        add r14, rbx
        mov rcx, qword[rbp - 72]
        add rcx, r15
        sub r8d, r15d
        jmp fplay_LBB15_45
fplay_LBB15_58:
        mov rax, qword[movie+104]
        sub rax, qword[rbp - 64]
        lea r12, [aac_mix]
        lea r11, [audio_output]
        jb fplay_LBB15_145
        sub r8d, dword[rbp - 64]
        inc r8d
        cmp rax, r8
        jb fplay_LBB15_145
        lea rbx, [audio_input]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 72], rax
fplay_LBB15_61:
        test r8d, r8d
        je fplay_LBB15_99
        mov ecx, dword[movie+96]
        mov rax, qword[rbp - 72]
        xor edx, edx
        mov qword[rbp - 48], rcx
        div rcx
        mov qword[rbp - 80], rdx
        cmp dword[movie+84], eax
        jbe fplay_LBB15_145
        mov r13, rax
        mov rax, qword[aac_pcm]
        mov ecx, dword[aac_next]
        test rax, rax
        mov qword[rbp - 56], r8
        je fplay_LBB15_67
        lea edx, [r13 + 1]
        cmp ecx, edx
        jne fplay_LBB15_67
fplay_LBB15_65:
        mov rcx, qword[rbp - 80]
        mov r13, qword[rbp - 48]
        sub r13d, ecx
        cmp r8d, r13d
        cmovb r13d, r8d
        mov r14d, dword[movie+72]
        mov edi, dword[aac_decoded_channels]
        imul ecx, edi
        lea rsi, [rax + 2*rcx]
        mov r15d, r13d
        cmp edi, r14d
        jne fplay_LBB15_85
        mov edx, r13d
        imul edx, r14d
        add rdx, rdx
        mov rdi, rbx
        call memcpy
        mov r8, qword[rbp - 56]
        lea r11, [audio_output]
        jmp fplay_LBB15_96
fplay_LBB15_67:
        cmp dword[rbp - 48], 1025
        push 2
        pop rax
        push 24
        pop rdx
        cmovae eax, edx
        mov edx, r13d
        sub edx, ecx
        setb cl
        cmp edx, eax
        seta dl
        or dl, cl
        cmp dl, 1
        jne fplay_LBB15_69
        mov edi, r13d
        sub edi, eax
        mov eax, 0
        cmovb edi, eax
        call aac_restart
        mov r8, qword[rbp - 56]
        lea r11, [audio_output]
        test eax, eax
        je fplay_LBB15_145
fplay_LBB15_69:
        mov eax, dword[aac_next]
        cmp eax, r13d
        ja fplay_LBB15_97
        mov r14, qword[movie+128]
        lea ecx, [rax + 1]
        mov dword[aac_next], ecx
        imul r15, rax, 24
        mov edi, dword[fd]
        mov rsi, qword[r14 + r15]
        mov ecx, dword[r14 + r15 + 16]
        lea rdx, [aac_packet]
        call read_at
        test eax, eax
        je fplay_LBB15_145
        add r14, r15
        mov rdi, qword[aac_handle]
        mov ecx, dword[r14 + 16]
        lea rsi, [rbp - 240]
        lea rdx, [aac_packet]
        call fplay_aac_decode
        mov qword[aac_pcm], rax
        test rax, rax
        lea r9, [aac_set_mix.weights]
        je fplay_LBB15_145
        cmp byte[rbp - 223], 0
        jne fplay_LBB15_145
        mov eax, dword[r14 + 16]
        cmp qword[rbp - 240], rax
        jne fplay_LBB15_145
        movzx eax, byte[rbp - 224]
        cmp dword[movie+72], eax
        je fplay_LBB15_76
        cmp dword[movie+100], eax
        jne fplay_LBB15_145
fplay_LBB15_76:
        mov ecx, dword[movie+68]
        cmp qword[rbp - 216], rcx
        jne fplay_LBB15_145
        mov ecx, dword[movie+96]
        imul ecx, eax
        cmp qword[rbp - 232], rcx
        jne fplay_LBB15_145
        mov dword[aac_decoded_channels], eax
        cmp al, 3
        jb fplay_LBB15_84
        mov edx, eax
        xor esi, esi
        xor eax, eax
        xor ecx, ecx
fplay_LBB15_80:
        cmp rdx, rsi
        je fplay_LBB15_83
        movzx edi, byte[rbp + rsi - 201]
        lea r8d, [rdi - 1]
        cmp r8b, 8
        ja fplay_LBB15_145
        mov r8d, dword[r9 + 8*rdi]
        mov edi, dword[r9 + 8*rdi + 4]
        mov dword[r12 + 8*rsi], r8d
        add eax, r8d
        mov dword[r12 + 8*rsi + 4], edi
        add ecx, edi
        inc rsi
        jmp fplay_LBB15_80
fplay_LBB15_83:
        cmp eax, ecx
        mov edx, ecx
        cmova edx, eax
        cmp edx, 1025
        mov esi, 1024
        cmovb edx, esi
        mov dword[aac_mix_scale], edx
        or eax, ecx
        je fplay_LBB15_145
fplay_LBB15_84:
        lea r11, [audio_output]
        mov r8, qword[rbp - 56]
        jmp fplay_LBB15_69
fplay_LBB15_85:
        cmp edi, 2
        jbe fplay_LBB15_92
        mov r8d, dword[aac_mix_scale]
        xor r9d, r9d
fplay_LBB15_87:
        cmp r9, r15
        jae fplay_LBB15_95
        xor edx, edx
        xor eax, eax
        xor ecx, ecx
fplay_LBB15_89:
        cmp rdi, rdx
        je fplay_LBB15_91
        movsx r10d, word[rsi + 2*rdx]
        mov r11d, dword[r12 + 8*rdx]
        imul r11d, r10d
        add eax, r11d
        imul r10d, dword[r12 + 8*rdx + 4]
        add ecx, r10d
        inc rdx
        jmp fplay_LBB15_89
fplay_LBB15_91:
        cdq
        idiv r8d
        lea r10d, [r9 + r9]
        mov word[rbx + 2*r10], ax
        mov eax, ecx
        cdq
        idiv r8d
        mov word[rbx + 2*r10 + 2], ax
        lea rsi, [rsi + 2*rdi]
        inc r9
        lea r11, [audio_output]
        jmp fplay_LBB15_87
fplay_LBB15_92:
        xor eax, eax
        xor ecx, ecx
fplay_LBB15_93:
        cmp rcx, r15
        jae fplay_LBB15_96
        movzx edx, word[rsi + 2*rcx]
        lea edi, [rax + 1]
        mov word[rbx + 2*rdi], dx
        mov edi, eax
        mov word[rbx + 2*rdi], dx
        inc rcx
        add eax, 2
        jmp fplay_LBB15_93
fplay_LBB15_95:
        mov r8, qword[rbp - 56]
fplay_LBB15_96:
        imul r14d, r13d
        lea rbx, [rbx + 2*r14]
        add qword[rbp - 72], r15
        sub r8d, r13d
        jmp fplay_LBB15_61
fplay_LBB15_97:
        mov rax, qword[aac_pcm]
        jmp fplay_LBB15_65
fplay_LBB15_98:
        mov edi, dword[fd]
        mov rsi, qword[rbp - 64]
        sub r8d, esi
        inc r8d
        mov edx, r8d
        mov rcx, r15
        call read_audio_units
        test eax, eax
        lea r11, [audio_output]
        je fplay_LBB15_145
fplay_LBB15_99:
        mov r13d, dword[movie+76]
        shr r13d, 3
        mov eax, dword[movie+72]
        mov rcx, qword[audio_next]
        mov qword[rbp - 128], rcx
        mov qword[rbp - 80], rax
        imul rax, r13
        mov qword[rbp - 120], rax
        mov r14d, dword[movie+88]
        mov eax, dword[movie+92]
        mov dword[rbp - 72], eax
        mov ebx, dword[mute]
        mov qword[rbp - 48], 0
        mov eax, dword[volume]
        mov dword[rbp - 56], eax
        xor ecx, ecx
        lea r15, [audio_input]
fplay_LBB15_100:
        cmp rcx, qword[rbp - 88]
        je fplay_LBB15_118
        mov rax, qword[rbp - 128]
        mov qword[rbp - 136], rcx
        lea rdi, [rcx + rax]
        call source_samples
        lea r11, [audio_output]
        mov rsi, rax
        sub rsi, qword[rbp - 64]
        imul rsi, qword[rbp - 120]
        lea rdi, [r15 + rsi]
        xor r8d, r8d
        mov r9, qword[rbp - 80]
        mov rax, qword[rbp - 48]
        mov r10d, eax
fplay_LBB15_102:
        sub r9, 1
        jb fplay_LBB15_117
        mov eax, r8d
        cmp r14d, 7
        je fplay_LBB15_106
        cmp r14d, 6
        jne fplay_LBB15_107
        add rax, rsi
        movzx edx, byte[r15 + rax]
        mov eax, edx
        xor eax, 85
        mov r11d, eax
        shr r11d, 4
        and r11d, 7
        shl eax, 4
        movzx r15d, al
        lea eax, [r15 + 8]
        lea ecx, [r11 - 1]
        or r15d, 264
        shl r15d, cl
        cmp r11d, 1
        lea r11, [audio_output]
        cmovb r15d, eax
        mov eax, r15d
        neg eax
        test dl, dl
        cmovs eax, r15d
        lea r15, [audio_input]
        jmp fplay_LBB15_113
fplay_LBB15_106:
        add rax, rsi
        mov dl, byte[r15 + rax]
        mov eax, edx
        not al
        movzx ecx, al
        lea eax, [8*rcx]
        mov r12d, 132
        or eax, r12d
        movzx eax, al
        shr cl, 4
        and cl, 7
        shl eax, cl
        mov ecx, 132
        sub ecx, eax
        add eax, -132
        test dl, dl
        cmovns eax, ecx
        jmp fplay_LBB15_113
fplay_LBB15_107:
        cmp r13d, 2
        jne fplay_LBB15_110
        cmp dword[rbp - 72], 0
        je fplay_LBB15_111
        lea rcx, [rsi + rax]
        movzx ecx, byte[r15 + rcx]
        shl ecx, 8
        movzx eax, byte[rdi + rax + 1]
        or eax, ecx
        jmp fplay_LBB15_112
fplay_LBB15_110:
        movzx eax, byte[rdi + rax]
        shl eax, 8
        add eax, -32768
        jmp fplay_LBB15_113
fplay_LBB15_111:
        movzx eax, word[rdi + rax]
fplay_LBB15_112:
        cwde
fplay_LBB15_113:
        test ebx, ebx
        je fplay_LBB15_115
        xor eax, eax
        jmp fplay_LBB15_116
fplay_LBB15_115:
        imul eax, dword[rbp - 56]
        cdq
        push 10
        pop rcx
        idiv ecx
fplay_LBB15_116:
        mov ecx, r10d
        mov word[r11 + 2*rcx], ax
        inc r10d
        add r8d, r13d
        jmp fplay_LBB15_102
fplay_LBB15_117:
        mov rcx, qword[rbp - 136]
        inc rcx
        mov rax, qword[rbp - 48]
        add eax, dword[rbp - 80]
        mov qword[rbp - 48], rax
        jmp fplay_LBB15_100
fplay_LBB15_118:
        mov rcx, qword[rbp - 88]
        mov r8, qword[rbp - 80]
        imul ecx, r8d
        add ecx, ecx
        push 13
        pop rdi
        push 61
        pop rsi
        mov rdx, r11
        call native_call
        test rax, rax
        push 1
        pop r12
        push 15
        pop r13
        mov r14, qword[rbp - 96]
        mov rax, qword[rbp - 112]
        mov rsi, qword[rbp - 104]
        js fplay_LBB15_146
        mov rcx, qword[rbp - 88]
        add qword[audio_next], rcx
        inc rax
        jmp fplay_LBB15_37
fplay_LBB15_120:
        cmp byte[dragging], 1
        jne fplay_LBB15_128
        xor edi, edi
        call fplay_pointer
        mov r14, rax
        call fplay_geometry
        mov r15, rax
        shr r15, 32
        test r14d, r14d
        setns cl
        and r15d, 65535
        setne dl
        and dl, cl
        cmp dl, 1
        jne fplay_LBB15_124
        mov ecx, r14d
        mov edx, 65535
        and ecx, edx
        and eax, edx
        sub ecx, eax
        imul eax, ecx, 640
        cdq
        idiv r15d
        mov edi, eax
        call position_on_track
        cmp eax, dword[current]
        je fplay_LBB15_124
        mov dword[current], eax
        call draw_current
fplay_LBB15_124:
        cmp byte[dragging], 1
        jne fplay_LBB15_23
        test r15d, r15d
        setne al
        shr r14, 32
        test r14b, al
        jne fplay_LBB15_23
        mov byte[dragging], 0
        mov eax, dword[drag_resume]
        mov dword[playing], eax
        mov eax, dword[current]
        mov dword[anchor], eax
        call clock_ticks
        mov qword[anchor_time], rax
        mov edi, dword[current]
        call audio_seek
fplay_LBB15_127:
        call show_controls
        jmp fplay_LBB15_23
fplay_LBB15_128:
        test bl, 6
        je fplay_LBB15_23
        push 1
        pop rdi
        call fplay_pointer
        test eax, eax
        js fplay_LBB15_23
        mov rcx, rax
        shr rcx, 32
        bt ecx, 10
        jb fplay_LBB15_142
        bt ecx, 8
        jae fplay_LBB15_23
        cmp eax, 20971519
        ja fplay_LBB15_165
fplay_LBB15_133:
        call toggle
        jmp fplay_LBB15_23
fplay_LBB15_134:
        cmp r14d, 336
        je fplay_LBB15_160
        cmp r14d, 290
        je fplay_LBB15_17
        cmp r14d, 292
        je fplay_LBB15_164
        cmp r14d, 328
        je fplay_LBB15_158
        cmp r14d, 331
        je fplay_LBB15_155
        cmp r14d, 333
        je fplay_LBB15_155
        cmp r14d, 185
        jne fplay_LBB15_161
        mov byte[space_held], 0
        jmp fplay_LBB15_18
fplay_LBB15_142:
        mov dword[middle_held], 1
fplay_LBB15_143:
        call toggle_fullscreen
        jmp fplay_LBB15_23
fplay_LBB15_144:
        and dword[mp3_next], 0
        mov byte[mp3_decoder+6152], 0
fplay_LBB15_145:
        mov byte[audio_failed], 1
        push 1
        pop r12
        push 15
        pop r13
        mov r14, qword[rbp - 96]
fplay_LBB15_146:
        mov eax, dword[anchor]
        mov ecx, dword[movie+8]
        test rcx, rcx
        je fplay_LBB15_148
        imul rcx, rax
        jmp fplay_LBB15_149
fplay_LBB15_148:
        mov rcx, qword[movie+56]
        shl rax, 4
        mov ecx, dword[rcx + rax + 12]
fplay_LBB15_149:
        mov eax, dword[movie+4]
        imul r14, rax
        mov rax, r14
        xor edx, edx
        push 100
        pop rsi
        div rsi
        add rax, rcx
        cmp rax, qword[movie+48]
        jae fplay_LBB15_152
        mov rdi, rax
        call time_frame
        cmp eax, dword[current]
        je fplay_LBB15_5
        mov dword[current], eax
        call draw_current
        jmp fplay_LBB15_5
fplay_LBB15_152:
        mov eax, dword[current]
        inc eax
        mov edi, dword[movie+44]
        cmp eax, edi
        je fplay_LBB15_154
        dec edi
        xor esi, esi
        call start_at
fplay_LBB15_154:
        and dword[playing], 0
        call show_controls
        jmp fplay_LBB15_5
fplay_LBB15_155:
        cmp dword[movie+44], 0
        je fplay_LBB15_175
        mov eax, dword[current]
        mov edi, dword[movie+8]
        test rdi, rdi
        je fplay_LBB15_170
        imul rdi, rax
        jmp fplay_LBB15_171
fplay_LBB15_158:
        mov edi, dword[volume]
        inc edi
        jmp fplay_LBB15_159
fplay_LBB15_160:
        mov edi, dword[volume]
        dec edi
fplay_LBB15_159:
        call set_volume
        jmp fplay_LBB15_18
fplay_LBB15_161:
        cmp r14d, 50
        jne fplay_LBB15_168
        test byte[mute_held], 1
        jne fplay_LBB15_168
        mov byte[mute_held], 1
        xor byte[mute], 1
        call show_controls
        jmp fplay_LBB15_18
fplay_LBB15_164:
        xor edi, edi
        xor esi, esi
        call start_at
        jmp fplay_LBB15_18
fplay_LBB15_165:
        movzx r14d, ax
        cmp dword[movie+44], 0
        setne dl
        lea ecx, [rax - 21430272]
        cmp ecx, 655360
        setb sil
        lea ecx, [r14 - 8]
        cmp ecx, 624
        setb dil
        and dil, sil
        and dil, dl
        cmp dil, 1
        jne fplay_LBB15_180
        mov eax, dword[playing]
        mov dword[drag_resume], eax
        mov byte[dragging], 1
        and dword[playing], 0
        call audio_stop
        mov r15d, dword[current]
        mov edi, r14d
        call position_on_track
        mov dword[current], eax
        cmp r15d, eax
        je fplay_LBB15_127
        call draw_current
        jmp fplay_LBB15_23
fplay_LBB15_168:
        cmp r14d, 178
        jne fplay_LBB15_183
        mov byte[mute_held], 0
        jmp fplay_LBB15_18
fplay_LBB15_170:
        mov rcx, qword[movie+56]
        shl rax, 4
        mov edi, dword[rcx + rax + 12]
fplay_LBB15_171:
        mov eax, dword[movie+4]
        lea rax, [rax + 4*rax]
        cmp r14d, 333
        jne fplay_LBB15_173
        add rdi, rax
        jmp fplay_LBB15_174
fplay_LBB15_173:
        sub rdi, rax
        mov eax, 0
        cmovb rdi, rax
fplay_LBB15_174:
        call time_frame
        mov esi, dword[playing]
        mov edi, eax
        call start_at
fplay_LBB15_175:
        cmp r14d, 24
        je fplay_LBB15_179
        cmp r14d, 60
        je fplay_LBB15_179
        cmp r14d, 156
        jne fplay_LBB15_18
        mov byte[enter_held], 0
        jmp fplay_LBB15_18
fplay_LBB15_179:
        call choose_file
        jmp fplay_LBB15_18
fplay_LBB15_180:
        lea edx, [r14 - 304]
        cmp edx, 32
        setae dl
        lea esi, [rax - 22216704]
        cmp esi, 2097152
        setae sil
        or sil, dl
        je fplay_LBB15_133
        lea edx, [r14 - 276]
        cmp edx, 24
        setae dl
        lea esi, [rax - 22478848]
        cmp esi, 1572864
        setae sil
        or sil, dl
        jne fplay_LBB15_186
        xor edi, edi
        xor esi, esi
        call start_at
        jmp fplay_LBB15_23
fplay_LBB15_183:
        cmp r14d, 28
        jne fplay_LBB15_175
        test byte[enter_held], 1
        jne fplay_LBB15_175
        mov byte[enter_held], 1
        jmp fplay_LBB15_13
fplay_LBB15_186:
        cmp ecx, 108
        setae cl
        lea edx, [rax - 22806528]
        cmp edx, 720896
        setae dl
        or dl, cl
        jne fplay_LBB15_188
        imul eax, eax, 10
        add eax, -140
        cwd
        mov cx, 96
        idiv cx
        movsx edi, ax
        call set_volume
        jmp fplay_LBB15_23
fplay_LBB15_188:
        lea ecx, [r14 - 608]
        cmp ecx, 18
        setae cl
        lea edx, [rax - 22544384]
        cmp edx, 1179648
        setae dl
        or dl, cl
        je fplay_LBB15_143
        add r14d, -540
        cmp r14d, 32
        setae cl
        add eax, -22609920
        cmp eax, 1048576
        setae al
        or al, cl
        jne fplay_LBB15_23
        call choose_file
        jmp fplay_LBB15_23
fplay_LBB15_191:
        call close_movie
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
open_movie:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1944
        mov r13, rdi
        call close_movie
        push 4
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[fd], eax
        test eax, eax
        js fplay_LBB16_319
        and eax, 2147483647
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 96], rax
        mov edi, 5242880
        call k64_image_resize
        test rax, rax
        js fplay_LBB16_2
        mov qword[movie+56], rax
        mov rcx, rax
        add rcx, 2097152
        mov qword[movie+128], rcx
        jmp fplay_LBB16_4
fplay_LBB16_319:
        lea rax, [fplay_L_str_1]
        mov qword[notice], rax
        add rsp, 1944
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp show_notice
fplay_LBB16_2:
        mov rax, qword[movie+56]
fplay_LBB16_4:
        xor r14d, r14d
        mov rdx, qword[rbp - 96]
        cmp rdx, 4
        jl fplay_LBB16_9
        test rax, rax
        je fplay_LBB16_9
        mov edi, dword[fd]
        xor r14d, r14d
        lea rdx, [rbp - 312]
        push 4
        pop rcx
        xor esi, esi
        call read_at
        test eax, eax
        je fplay_LBB16_8
        cmp dword[rbp - 312], 1179011410
        sete r14b
fplay_LBB16_8:
        mov rdx, qword[rbp - 96]
fplay_LBB16_9:
        cmp rdx, 8
        jl fplay_LBB16_93
        cmp qword[movie+56], 0
        je fplay_LBB16_93
        mov r12d, dword[fd]
        test r14b, r14b
        mov qword[rbp - 248], r13
        mov qword[rbp - 216], r14
        mov dword[rbp - 44], r12d
        je fplay_LBB16_94
        xor esi, esi
        lea rbx, [rbp - 288]
        lea r15, [rbp - 400]
fplay_LBB16_13:
        cmp rsi, rdx
        jae fplay_LBB16_91
        mov edi, r12d
        mov qword[rbp - 88], rsi
        lea rcx, [rbp - 368]
        call next_chunk
        test eax, eax
        je fplay_LBB16_90
        cmp dword[rbp - 344], 1179011410
        jne fplay_LBB16_90
        mov edi, r12d
        lea rsi, [rbp - 368]
        call list_type
        cmp qword[rbp - 88], 0
        mov ecx, 1481201217
        mov edx, 541677121
        cmove ecx, edx
        cmp eax, ecx
        jne fplay_LBB16_90
        mov rsi, qword[rbp - 368]
        mov rdx, qword[rbp - 360]
        add rsi, 4
        mov qword[rbp - 80], rdx
fplay_LBB16_18:
        cmp rsi, rdx
        jae fplay_LBB16_320
        mov edi, r12d
        mov rcx, rbx
        call next_chunk
        test eax, eax
        je fplay_LBB16_90
        cmp dword[rbp - 264], 1414744396
        jne fplay_LBB16_88
        mov edi, r12d
        mov rsi, rbx
        call list_type
        mov edx, dword[movie+4]
        mov ecx, eax
        xor ecx, 1819436136
        or ecx, edx
        jne fplay_LBB16_85
        mov dword[rbp - 172], eax
        mov rsi, qword[rbp - 288]
        mov rdx, qword[rbp - 280]
        add rsi, 4
        mov qword[rbp - 104], 0
        lea r13, [rbp - 160]
        mov qword[rbp - 256], rdx
fplay_LBB16_23:
        cmp rsi, rdx
        jae fplay_LBB16_84
        mov edi, r12d
        mov rcx, r15
        call next_chunk
        test eax, eax
        je fplay_LBB16_89
        cmp dword[rbp - 376], 1414744396
        jne fplay_LBB16_26
        mov edi, r12d
        mov rsi, r15
        call list_type
        cmp eax, 1819440243
        jne fplay_LBB16_26
        cmp dword[rbp - 104], 99
        ja fplay_LBB16_89
        mov rax, qword[rbp - 104]
        inc eax
        mov rsi, qword[rbp - 400]
        mov rbx, qword[rbp - 392]
        add rsi, 4
        xor r15d, r15d
        xor r14d, r14d
        mov dword[rbp - 56], eax
fplay_LBB16_30:
        cmp rsi, rbx
        jae fplay_LBB16_38
        mov edi, r12d
        mov rdx, rbx
        mov rcx, r13
        call next_chunk
        test eax, eax
        je fplay_LBB16_82
        mov eax, dword[rbp - 136]
        mov r12d, dword[rbp - 132]
        cmp eax, 1752331379
        sete cl
        cmp r12d, 48
        setae dl
        and dl, cl
        cmp dl, 1
        jne fplay_LBB16_34
        mov rsi, qword[rbp - 160]
        mov r12d, dword[rbp - 44]
        mov edi, r12d
        lea rdx, [rbp - 1984]
        push 48
        pop rcx
        call read_at
        mov r14d, eax
        jmp fplay_LBB16_37
fplay_LBB16_34:
        cmp eax, 1718776947
        sete al
        cmp r12d, 16
        setae cl
        and cl, al
        cmp cl, 1
        jne fplay_LBB16_35
        cmp r12d, 40
        push 40
        pop rax
        cmovae r12d, eax
        mov rsi, qword[rbp - 160]
        mov r13d, dword[rbp - 44]
        mov edi, r13d
        lea rdx, [rbp - 1168]
        mov ecx, r12d
        call read_at
        test eax, eax
        cmove r12d, eax
        mov r15d, r12d
        mov r12d, r13d
        lea r13, [rbp - 160]
        jmp fplay_LBB16_37
fplay_LBB16_35:
        mov r12d, dword[rbp - 44]
fplay_LBB16_37:
        mov rsi, qword[rbp - 144]
        jmp fplay_LBB16_30
fplay_LBB16_26:
        mov rax, qword[rbp - 104]
        jmp fplay_LBB16_83
fplay_LBB16_38:
        test r14d, r14d
        je fplay_LBB16_82
        test r15d, r15d
        je fplay_LBB16_82
        cmp dword[movie+68], 0
        mov eax, dword[rbp - 1984]
        jne fplay_LBB16_52
        cmp eax, 1935963489
        jne fplay_LBB16_52
        cmp dword[rbp - 1956], 0
        jne fplay_LBB16_52
        movzx ecx, word[rbp - 1168]
        movzx esi, word[rbp - 1166]
        movzx edx, word[rbp - 1156]
        movzx eax, word[rbp - 1154]
        cmp ecx, 1
        jne fplay_LBB16_44
        cmp eax, 16
        je fplay_LBB16_47
        cmp eax, 8
        jne fplay_LBB16_44
fplay_LBB16_47:
        mov edi, eax
        shr edi, 3
        imul edi, esi
        cmp edi, edx
        sete dil
        jmp fplay_LBB16_48
fplay_LBB16_52:
        cmp dword[movie+4], 0
        jne fplay_LBB16_82
        cmp r15d, 40
        jl fplay_LBB16_82
        cmp eax, 1935960438
        jne fplay_LBB16_82
        cmp dword[rbp - 1168], 40
        jb fplay_LBB16_82
        cmp word[rbp - 1156], 1
        jne fplay_LBB16_82
        mov eax, dword[rbp - 1164]
        mov ecx, -2049
        add ecx, eax
        cmp ecx, -2048
        jb fplay_LBB16_82
        mov ecx, dword[rbp - 1160]
        test ecx, ecx
        je fplay_LBB16_82
        mov edx, -2049
        add edx, ecx
        cmp edx, -4097
        jb fplay_LBB16_82
        mov edx, ecx
        neg edx
        cmovs edx, ecx
        xor esi, esi
        mov edi, dword[rbp - 1152]
        cmp edi, 1735420525
        je fplay_LBB16_61
        cmp edi, 808596553
        je fplay_LBB16_78
        cmp edi, 842094158
        je fplay_LBB16_78
        cmp edi, 842094169
        je fplay_LBB16_78
        cmp edi, 844715353
        je fplay_LBB16_76
        cmp edi, 1195724874
        je fplay_LBB16_61
        cmp edi, 1196444237
        je fplay_LBB16_61
        cmp edi, 1448433993
        je fplay_LBB16_78
        cmp edi, 1498831189
        je fplay_LBB16_76
        test edi, edi
        jne fplay_LBB16_82
        movzx r10d, word[rbp - 1154]
        cmp r10d, 32
        je fplay_LBB16_73
        xor esi, esi
        mov edi, 0
        mov r8d, 0
        cmp r10d, 24
        jne fplay_LBB16_74
fplay_LBB16_73:
        mov esi, r10d
        shr esi, 3
        mov edi, eax
        imul edi, esi
        add edi, 3
        and edi, 65532
        mov r8d, edi
        imul r8d, edx
fplay_LBB16_74:
        push 1
        pop r9
        cmp r10d, 24
        je fplay_LBB16_80
        cmp r10d, 32
        je fplay_LBB16_80
        jmp fplay_LBB16_82
fplay_LBB16_44:
        xor edi, edi
fplay_LBB16_48:
        mov r8d, dword[rbp - 1164]
        lea r9d, [rsi - 1]
        cmp r9w, 2
        setb r9b
        lea r10d, [r8 - 8000]
        cmp r10d, 88001
        setb r10b
        and r10b, r9b
        cmp r10b, 1
        jne fplay_LBB16_82
        mov r9d, ecx
        and r9d, 65534
        cmp r9d, 6
        sete r9b
        cmp ax, 8
        sete r10b
        cmp dx, si
        sete r11b
        cmp cx, 85
        je fplay_LBB16_51
        and r10b, r11b
        and r9b, r10b
        or dil, r9b
        je fplay_LBB16_82
fplay_LBB16_51:
        cmp cx, 85
        mov rdi, qword[rbp - 104]
        mov dword[movie+64], edi
        mov dword[movie+72], esi
        mov dword[movie+68], r8d
        mov dword[movie+88], ecx
        push 1
        pop rcx
        cmove edx, ecx
        mov dword[movie+80], edx
        mov dword[movie+76], eax
        jmp fplay_LBB16_82
fplay_LBB16_78:
        mov r8d, edx
        or r8d, eax
        test r8b, 1
        jne fplay_LBB16_82
        xor r9d, r9d
        cmp edi, 842094169
        sete r9b
        or r9d, 4
        cmp edi, 842094158
        push 6
        pop rdi
        cmove r9d, edi
        mov edi, edx
        imul edi, eax
        mov r8d, edi
        shr r8d, 1
        add r8d, edi
        mov edi, eax
        jmp fplay_LBB16_80
fplay_LBB16_61:
        xor edi, edi
        xor r8d, r8d
        xor r9d, r9d
        jmp fplay_LBB16_80
fplay_LBB16_76:
        test al, 1
        jne fplay_LBB16_82
        xor r9d, r9d
        cmp edi, 844715353
        sete r9b
        xor r9d, 3
        lea edi, [rax + rax]
        mov r8d, edx
        imul r8d, edi
fplay_LBB16_80:
        mov r11d, dword[rbp - 1964]
        mov r10d, dword[rbp - 1960]
        mov r14d, -1000000001
        lea ebx, [r10 + r14]
        mov r15d, -1000000000
        cmp ebx, r15d
        setb bl
        add r14d, r11d
        cmp r14d, r15d
        setb r14b
        or r14b, bl
        jne fplay_LBB16_82
        test ecx, ecx
        sets cl
        mov rbx, qword[rbp - 104]
        mov dword[movie], ebx
        mov dword[movie+8], r11d
        mov dword[movie+4], r10d
        mov dword[movie+12], eax
        mov dword[movie+16], edx
        cmp r9d, 1
        setne al
        or al, cl
        movzx eax, al
        mov dword[movie+36], eax
        mov dword[movie+24], esi
        mov dword[movie+28], r9d
        mov dword[movie+20], edi
        mov dword[movie+32], r8d
fplay_LBB16_82:
        mov r14, qword[rbp - 216]
        lea rbx, [rbp - 288]
        lea r15, [rbp - 400]
        mov eax, dword[rbp - 56]
fplay_LBB16_83:
        mov rsi, qword[rbp - 384]
        mov qword[rbp - 104], rax
        mov rdx, qword[rbp - 256]
        jmp fplay_LBB16_23
fplay_LBB16_84:
        mov edx, dword[movie+4]
        test edx, edx
        mov r13, qword[rbp - 248]
        mov eax, dword[rbp - 172]
        je fplay_LBB16_90
fplay_LBB16_85:
        cmp eax, 1769369453
        jne fplay_LBB16_88
        test edx, edx
        je fplay_LBB16_90
        mov edi, r12d
        mov rsi, rbx
        xor edx, edx
        call avi_index
        test eax, eax
        je fplay_LBB16_90
fplay_LBB16_88:
        mov rsi, qword[rbp - 272]
        mov rdx, qword[rbp - 80]
        jmp fplay_LBB16_18
fplay_LBB16_320:
        mov rsi, qword[rbp - 352]
        mov rdx, qword[rbp - 96]
        jmp fplay_LBB16_13
fplay_LBB16_94:
        push 1
        pop r15
        xor r13d, r13d
        lea r12, [rbp - 1984]
        mov ecx, 808
        xor eax, eax
        mov rdi, r12
        rep stosb
        lea rbx, [rbp - 1168]
        xor r14d, r14d
fplay_LBB16_95:
        cmp r14, rdx
        jae fplay_LBB16_110
        mov edi, dword[rbp - 44]
        mov rsi, r14
        mov rcx, rbx
        call mov_box_at
        test eax, eax
        je fplay_LBB16_130
        mov eax, dword[rbp - 1152]
        cmp eax, 1987014509
        jne fplay_LBB16_100
        cmp qword[rbp - 1976], 0
        jne fplay_LBB16_130
        mov rax, qword[rbp - 1152]
        mov qword[rbp - 1968], rax
        movdqu xmm0, dqword[rbp - 1168]
        movdqa dqword[rbp - 1984], xmm0
        jmp fplay_LBB16_101
fplay_LBB16_100:
        cmp qword[rbp - 1192], 0
        je fplay_LBB16_103
fplay_LBB16_101:
        mov eax, r13d
        mov rdx, qword[rbp - 96]
fplay_LBB16_102:
        mov r14, qword[rbp - 1160]
        mov r13d, eax
        jmp fplay_LBB16_95
fplay_LBB16_103:
        cmp eax, 1952539757
        mov rdx, qword[rbp - 96]
        je fplay_LBB16_108
        cmp eax, 1718579053
        jne fplay_LBB16_105
        cmp qword[rbp - 1976], 0
        je fplay_LBB16_130
        mov qword[rbp - 1192], r14
        jmp fplay_LBB16_101
fplay_LBB16_108:
        mov ecx, dword[rbp - 1184]
        mov eax, r15d
        cmp rcx, 32
        je fplay_LBB16_102
        lea eax, [rcx + 1]
        mov dword[rbp - 1184], eax
        imul rax, rcx, 24
        mov rcx, qword[rbp - 1152]
        mov qword[r12 + rax + 40], rcx
        movdqu xmm0, dqword[rbp - 1168]
        movdqu dqword[r12 + rax + 24], xmm0
fplay_LBB16_105:
        mov eax, r13d
        jmp fplay_LBB16_102
fplay_LBB16_89:
        mov r13, qword[rbp - 248]
fplay_LBB16_90:
        mov rdx, qword[rbp - 96]
        mov rsi, qword[rbp - 88]
fplay_LBB16_91:
        cmp rsi, rdx
        jb fplay_LBB16_93
        cmp dword[movie+44], 0
        je fplay_LBB16_93
fplay_LBB16_270:
        test r14b, r14b
        je fplay_LBB16_272
        mov eax, dword[movie+44]
        mov ecx, dword[movie+8]
        imul rcx, rax
        mov qword[movie+48], rcx
fplay_LBB16_272:
        mov eax, dword[movie+84]
        test eax, eax
        je fplay_LBB16_303
        cmp dword[movie+88], 85
        jne fplay_LBB16_303
        and dword[mp3_cached_bytes], 0
        and dword[mp3_samples], 0
        and dword[mp3_count], 0
        mov edi, 9437184
        call k64_image_resize
        test rax, rax
        js fplay_LBB16_302
        add rax, 5242880
        mov qword[mp3_index], rax
        xor ebx, ebx
        push 10
        pop rsi
        xor edi, edi
        call mp3_view
        test rax, rax
        je fplay_LBB16_283
        cmp byte[rax], 73
        jne fplay_LBB16_277
        cmp byte[rax + 1], 68
        jne fplay_LBB16_277
        cmp byte[rax + 2], 51
        jne fplay_LBB16_277
        movzx edi, byte[rax + 6]
        movzx ecx, byte[rax + 7]
        mov r8d, ecx
        or r8d, edi
        movzx edx, byte[rax + 8]
        movzx esi, byte[rax + 9]
        mov r9d, edx
        or r9d, esi
        or r9d, r8d
        cmp r9d, 127
        ja fplay_LBB16_302
        shl edi, 21
        shl ecx, 14
        or ecx, edi
        shl edx, 7
        or edx, ecx
        lea ebx, [rdx + rsi]
        add ebx, 10
        cmp byte[rax + 3], 4
        jne fplay_LBB16_283
        lea rcx, [rbx + 10]
        test byte[rax + 5], 16
        cmovne rbx, rcx
        jmp fplay_LBB16_283
fplay_LBB16_110:
        pxor xmm0, xmm0
        movdqa dqword[rbp - 384], xmm0
        movdqa dqword[rbp - 400], xmm0
        movdqa dqword[rbp - 352], xmm0
        movdqa dqword[rbp - 368], xmm0
        test r13d, r13d
        mov r14, qword[rbp - 216]
        jne fplay_LBB16_93
        cmp dword[rbp - 1184], 0
        setne al
        mov r13, qword[rbp - 1192]
        test r13, r13
        setne cl
        or cl, al
        cmp cl, 1
        jne fplay_LBB16_93
        cmp qword[rbp - 1976], 0
        je fplay_LBB16_93
        lea rsi, [rbp - 1984]
        lea rcx, [rbp - 520]
        mov edi, dword[rbp - 44]
        mov edx, 1684567661
        call mov_child
        test eax, eax
        je fplay_LBB16_93
        lea rsi, [rbp - 520]
        mov edi, dword[rbp - 44]
        call mov_timescale
        mov dword[rbp - 1180], eax
        test eax, eax
        je fplay_LBB16_93
        lea rsi, [rbp - 1984]
        lea rdx, [rbp - 400]
        push 1
        pop rcx
        mov edi, dword[rbp - 44]
        call mov_find_track
        test eax, eax
        je fplay_LBB16_93
        lea rsi, [rbp - 1984]
        lea rdx, [rbp - 368]
        mov ebx, dword[rbp - 44]
        mov edi, ebx
        xor ecx, ecx
        call mov_find_track
        test r13, r13
        je fplay_LBB16_267
        lea rsi, [rbp - 1984]
        lea rcx, [rbp - 160]
        mov edi, ebx
        mov edx, 2019915373
        call mov_child
        test eax, eax
        je fplay_LBB16_130
        mov rsi, qword[rbp - 160]
        mov rbx, qword[rbp - 152]
        xor r14d, r14d
fplay_LBB16_119:
        mov r15d, r14d
        cmp rsi, rbx
        jae fplay_LBB16_133
        mov edi, dword[rbp - 44]
        mov rdx, rbx
        lea rcx, [rbp - 288]
        call mov_box_at
        test eax, eax
        je fplay_LBB16_130
        cmp dword[rbp - 272], 2019914356
        jne fplay_LBB16_132
        cmp r14d, 32
        je fplay_LBB16_130
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 288]
        xor edx, edx
        lea rcx, [rbp - 336]
        push 24
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB16_130
        movdqa xmm0, dqword[rbp - 336]
        movdqa xmm1, xmm0
        psrld xmm1, 16
        por xmm1, xmm0
        movdqa xmm0, xmm1
        psrlw xmm0, 8
        por xmm0, xmm1
        movd eax, xmm0
        test al, al
        jne fplay_LBB16_130
        mov eax, dword[rbp - 332]
        bswap eax
        test eax, eax
        je fplay_LBB16_130
        mov ecx, dword[rbp - 328]
        bswap ecx
        test ecx, ecx
        je fplay_LBB16_130
        imul rdx, r15, 20
        lea rsi, [rdx + 20]
        xor edi, edi
fplay_LBB16_128:
        lea r8, [rdi + 20]
        cmp rsi, r8
        je fplay_LBB16_131
        cmp dword[rbp + rdi - 1168], eax
        mov rdi, r8
        jne fplay_LBB16_128
        jmp fplay_LBB16_130
fplay_LBB16_131:
        inc r14d
        mov esi, dword[rbp - 324]
        mov edi, dword[rbp - 320]
        bswap esi
        bswap edi
        mov r8d, dword[rbp - 316]
        bswap r8d
        mov dword[rbp + rdx - 1168], eax
        mov dword[rbp + rdx - 1164], ecx
        mov dword[rbp + rdx - 1160], esi
        mov dword[rbp + rdx - 1156], edi
        mov dword[rbp + rdx - 1152], r8d
fplay_LBB16_132:
        mov rsi, qword[rbp - 280]
        jmp fplay_LBB16_119
fplay_LBB16_277:
        xor ebx, ebx
fplay_LBB16_283:
        cmp rbx, qword[movie+104]
        jae fplay_LBB16_300
        mov rdi, rbx
        push 4
        pop rsi
        call mp3_view
        test rax, rax
        je fplay_LBB16_302
        mov r15, rax
        mov r14, qword[movie+104]
        sub r14, rbx
        cmp r14, 128
        jne fplay_LBB16_289
        cmp byte[r15], 84
        jne fplay_LBB16_289
        cmp byte[r15 + 1], 65
        jne fplay_LBB16_289
        cmp byte[r15 + 2], 71
        je fplay_LBB16_300
fplay_LBB16_289:
        mov rdi, r15
        call hdr_valid
        test eax, eax
        je fplay_LBB16_302
        mov al, byte[r15 + 1]
        and al, 6
        cmp al, 2
        jne fplay_LBB16_302
        cmp byte[r15 + 2], 16
        jb fplay_LBB16_302
        mov rdi, r15
        call hdr_sample_rate_hz
        cmp eax, dword[movie+68]
        jne fplay_LBB16_302
        cmp byte[r15 + 3], -64
        mov eax, 0
        adc eax, 1
        cmp eax, dword[movie+72]
        jne fplay_LBB16_302
        mov rdi, r15
        call hdr_frame_samples
        mov r12d, eax
        mov rdi, r15
        xor esi, esi
        call hdr_frame_bytes
        mov r13d, eax
        mov rdi, r15
        call hdr_padding
        add eax, r13d
        mov r13, qword[rbp - 248]
        cmp eax, 5
        jb fplay_LBB16_302
        mov ecx, eax
        cmp r14, rcx
        jb fplay_LBB16_302
        mov edx, dword[mp3_count]
        cmp edx, 262144
        je fplay_LBB16_302
        mov esi, dword[mp3_samples]
        test esi, esi
        je fplay_LBB16_299
        cmp r12d, esi
        jne fplay_LBB16_302
fplay_LBB16_299:
        mov dword[mp3_samples], r12d
        mov rsi, qword[mp3_index]
        lea edi, [rdx + 1]
        mov dword[mp3_count], edi
        shl rdx, 4
        mov qword[rsi + rdx], rbx
        mov dword[rsi + rdx + 8], eax
        and dword[rsi + rdx + 12], 0
        add rbx, rcx
        jmp fplay_LBB16_283
fplay_LBB16_300:
        cmp dword[mp3_count], 0
        je fplay_LBB16_302
        mov dword[movie+76], 16
        mov qword[media_bytes], 9437184
        mov eax, dword[movie+84]
        jmp fplay_LBB16_303
fplay_LBB16_302:
        and dword[movie+84], 0
        xor eax, eax
fplay_LBB16_303:
        test eax, eax
        je fplay_LBB16_308
        cmp dword[movie+88], 256
        jne fplay_LBB16_308
        mov edi, 7340032
        call k64_image_resize
        test rax, rax
        js fplay_LBB16_307
        add rax, 5242880
        mov qword[aac_heap], rax
        mov qword[media_bytes], 7340032
        xor edi, edi
        call aac_restart
        test eax, eax
        jne fplay_LBB16_308
fplay_LBB16_307:
        and dword[movie+84], 0
fplay_LBB16_308:
        lea rax, [r13 + 1]
fplay_LBB16_309:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je fplay_LBB16_315
        test ecx, ecx
        je fplay_LBB16_311
        jmp fplay_LBB16_316
fplay_LBB16_315:
        mov r13, rax
fplay_LBB16_316:
        inc rax
        jmp fplay_LBB16_309
fplay_LBB16_311:
        xor eax, eax
        lea rdx, [filename]
fplay_LBB16_312:
        mov cl, byte[r13 + rax]
        test cl, cl
        je fplay_LBB16_317
        cmp eax, 75
        ja fplay_LBB16_317
        mov byte[rax + rdx], cl
        inc rax
        jmp fplay_LBB16_312
fplay_LBB16_317:
        mov byte[rax + rdx], 0
        cmp eax, 63
        push 63
        pop rcx
        cmovb ecx, eax
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        call native_call
        push 1
        pop rsi
        xor edi, edi
        call start_at
        jmp fplay_LBB16_318
fplay_LBB16_267:
        cmp dword[movie+44], 0
        je fplay_LBB16_93
fplay_LBB16_269:
        lea rbx, [rbp - 1984]
        lea rsi, [rbp - 400]
        push 1
        pop rdx
        mov rdi, rbx
        call mov_apply_edit
        lea rsi, [rbp - 368]
        mov rdi, rbx
        xor edx, edx
        call mov_apply_edit
        mov r13, qword[rbp - 248]
        jmp fplay_LBB16_270
fplay_LBB16_133:
        test r14d, r14d
        je fplay_LBB16_130
        mov ecx, dword[rbp - 344]
        test ecx, ecx
        setne al
        mov edx, dword[rbp - 376]
        mov dword[rbp - 308], ecx
        mov dword[rbp - 172], edx
        cmp ecx, edx
        sete cl
        test al, cl
        je fplay_LBB16_135
fplay_LBB16_130:
        mov r14, qword[rbp - 216]
fplay_LBB16_93:
        call close_movie
        lea rax, [fplay_L_str_2]
        lea rcx, [fplay_L_str_3]
        test r14b, r14b
        cmovne rcx, rax
        mov qword[notice], rcx
        call show_notice
fplay_LBB16_318:
        add rsp, 1944
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fplay_LBB16_135:
        imul rax, r15, 20
        mov qword[rbp - 448], rax
fplay_LBB16_136:
        cmp r13, qword[rbp - 96]
        jae fplay_LBB16_268
        mov edi, dword[rbp - 44]
        mov rsi, r13
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 472]
        call mov_box_at
        test eax, eax
        je fplay_LBB16_130
        cmp dword[rbp - 456], 1718579053
        jne fplay_LBB16_130
        and dword[rbp - 1184], 0
        mov r14, qword[rbp - 464]
        mov qword[rbp - 256], r14
        mov rdx, qword[rbp - 96]
        lea rbx, [rbp - 160]
fplay_LBB16_140:
        cmp r14, rdx
        jae fplay_LBB16_144
        mov edi, dword[rbp - 44]
        mov rsi, r14
        mov rcx, rbx
        call mov_box_at
        test eax, eax
        je fplay_LBB16_130
        mov eax, dword[rbp - 144]
        cmp eax, 1952539757
        je fplay_LBB16_157
        cmp eax, 1718579053
        je fplay_LBB16_144
        jmp fplay_LBB16_159
fplay_LBB16_157:
        mov eax, dword[rbp - 1184]
        cmp rax, 32
        je fplay_LBB16_130
        lea ecx, [rax + 1]
        mov dword[rbp - 1184], ecx
        imul rax, rax, 24
        mov rcx, qword[rbp - 144]
        mov qword[r12 + rax + 40], rcx
        movdqu xmm0, dqword[rbp - 160]
        movdqu dqword[r12 + rax + 24], xmm0
fplay_LBB16_159:
        mov r14, qword[rbp - 152]
        mov rdx, qword[rbp - 96]
        jmp fplay_LBB16_140
fplay_LBB16_144:
        mov qword[rbp - 432], r14
        mov rax, qword[rbp - 472]
        mov qword[rbp - 104], rax
        mov qword[rbp - 80], r13
fplay_LBB16_145:
        mov rax, qword[rbp - 104]
        cmp rax, qword[rbp - 256]
        jae fplay_LBB16_266
        mov edi, dword[rbp - 44]
        mov rsi, qword[rbp - 104]
        mov rdx, qword[rbp - 256]
        lea rcx, [rbp - 288]
        call mov_box_at
        test eax, eax
        je fplay_LBB16_130
        mov rax, qword[rbp - 280]
        mov qword[rbp - 104], rax
        cmp dword[rbp - 272], 1717662324
        jne fplay_LBB16_145
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 288]
        mov edx, 1684563572
        lea rcx, [rbp - 336]
        call mov_child
        test eax, eax
        je fplay_LBB16_130
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 336]
        xor edx, edx
        lea rcx, [rbp - 160]
        push 8
        pop r8
        call mov_read
        test eax, eax
        mov rdx, qword[rbp - 448]
        je fplay_LBB16_130
        movzx r14d, byte[rbp - 159]
        mov eax, dword[rbp - 160]
        shl eax, 24
        mov dword[rbp - 292], r14d
        shl r14d, 16
        or r14d, eax
        movzx eax, byte[rbp - 158]
        shl eax, 8
        movzx r15d, byte[rbp - 157]
        or eax, r14d
        or eax, r15d
        test eax, -196668
        jne fplay_LBB16_130
        mov ecx, dword[rbp - 156]
        mov eax, r15d
        and eax, 1
        mov qword[rbp - 56], rax
        cmp r14d, 131072
        jb fplay_LBB16_153
        cmp dword[rbp - 56], 0
        jne fplay_LBB16_130
fplay_LBB16_153:
        bswap ecx
        xor eax, eax
fplay_LBB16_154:
        cmp rdx, rax
        je fplay_LBB16_130
        cmp dword[rbp + rax - 1168], ecx
        je fplay_LBB16_160
        add rax, 20
        jmp fplay_LBB16_154
fplay_LBB16_160:
        mov ecx, dword[rbp + rax - 1168]
        mov dword[rbp - 188], ecx
        mov ecx, dword[rbp + rax - 1164]
        mov dword[rbp - 88], ecx
        mov ebx, r15d
        and ebx, 2
        mov ecx, ebx
        shr ecx, 1
        mov edx, r15d
        and edx, 8
        mov dword[rbp - 168], edx
        shr edx, 3
        add edx, ecx
        mov ecx, r15d
        and ecx, 16
        mov dword[rbp - 112], ecx
        shr ecx, 4
        and r15d, 32
        mov esi, r15d
        shr esi, 5
        add esi, ecx
        mov ecx, dword[rbp + rax - 1160]
        mov dword[rbp - 224], ecx
        add esi, edx
        mov rcx, qword[rbp - 56]
        lea ecx, [8*rcx]
        lea r8d, [rcx + 4*rsi]
        mov ecx, dword[rbp + rax - 1156]
        mov dword[rbp - 220], ecx
        mov eax, dword[rbp + rax - 1152]
        mov dword[rbp - 192], eax
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 336]
        push 8
        pop rdx
        lea rcx, [rbp - 160]
        call mov_read
        test eax, eax
        je fplay_LBB16_130
        cmp r14d, 131072
        mov rax, qword[rbp - 80]
        cmovae rax, r13
        mov qword[rbp - 200], rax
        lea r14, [rbp - 160]
        cmp dword[rbp - 56], 0
        je fplay_LBB16_163
        lea rdi, [rbp - 160]
        call be64
        mov qword[rbp - 200], rax
        lea r14, [rbp - 152]
fplay_LBB16_163:
        test ebx, ebx
        je fplay_LBB16_165
        mov rdi, r14
        call be32
        mov dword[rbp - 88], eax
        add r14, 4
fplay_LBB16_165:
        cmp dword[rbp - 168], 0
        je fplay_LBB16_167
        mov rdi, r14
        call be32
        mov dword[rbp - 224], eax
        add r14, 4
fplay_LBB16_167:
        cmp dword[rbp - 112], 0
        je fplay_LBB16_169
        mov rdi, r14
        call be32
        mov dword[rbp - 220], eax
        add r14, 4
fplay_LBB16_169:
        test r15d, r15d
        je fplay_LBB16_171
        mov rdi, r14
        call be32
        mov dword[rbp - 192], eax
fplay_LBB16_171:
        cmp dword[rbp - 88], 0
        je fplay_LBB16_130
        lea rax, [rbp - 400]
        mov qword[rbp - 184], rax
        mov eax, dword[rbp - 188]
        cmp eax, dword[rbp - 172]
        je fplay_LBB16_175
        lea rax, [rbp - 368]
        mov qword[rbp - 184], rax
        mov eax, dword[rbp - 188]
        cmp eax, dword[rbp - 308]
        jne fplay_LBB16_174
fplay_LBB16_175:
        cmp dword[rbp - 88], 1
        jne fplay_LBB16_130
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 288]
        mov edx, 1668179315
        lea rcx, [rbp - 496]
        call mov_child
        test eax, eax
        jne fplay_LBB16_130
        mov rax, qword[rbp - 184]
        mov rax, qword[rax + 16]
        mov qword[rbp - 112], rax
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 288]
        mov edx, 1952736884
        lea rcx, [rbp - 496]
        call mov_child
        test eax, eax
        je fplay_LBB16_188
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 496]
        xor edx, edx
        lea rcx, [rbp - 160]
        push 8
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB16_130
        movzx eax, byte[rbp - 160]
        movzx edx, byte[rbp - 159]
        mov ecx, eax
        shl ecx, 24
        shl edx, 16
        or edx, ecx
        movzx esi, byte[rbp - 158]
        shl esi, 8
        movzx ecx, byte[rbp - 157]
        or ecx, edx
        or ecx, esi
        cmp ecx, 16777216
        ja fplay_LBB16_130
        and ecx, 16777215
        jne fplay_LBB16_130
        cmp al, 1
        jne fplay_LBB16_184
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 496]
        push 8
        pop rdx
        lea rcx, [rbp - 152]
        push 4
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB16_130
        mov al, byte[rbp - 160]
fplay_LBB16_184:
        test al, al
        je fplay_LBB16_186
        lea rdi, [rbp - 156]
        call be64
        jmp fplay_LBB16_187
fplay_LBB16_174:
        mov al, 1
        mov dword[rbp - 116], eax
        mov qword[rbp - 184], 0
        mov qword[rbp - 112], 0
        jmp fplay_LBB16_189
fplay_LBB16_186:
        mov eax, dword[rbp - 156]
        bswap eax
fplay_LBB16_187:
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 184]
        mov rcx, qword[rbp - 112]
        cmp rcx, qword[rax + 16]
        jne fplay_LBB16_130
fplay_LBB16_188:
        mov dword[rbp - 116], 0
fplay_LBB16_189:
        mov rax, qword[rbp - 288]
        mov qword[rbp - 240], rax
        mov rax, qword[rbp - 200]
        mov qword[rbp - 80], rax
fplay_LBB16_190:
        mov rax, qword[rbp - 240]
        cmp rax, qword[rbp - 104]
        jae fplay_LBB16_264
        mov edi, dword[rbp - 44]
        mov rsi, qword[rbp - 240]
        mov rdx, qword[rbp - 104]
        lea rcx, [rbp - 424]
        call mov_box_at
        test eax, eax
        je fplay_LBB16_130
        cmp dword[rbp - 408], 1853190772
        jne fplay_LBB16_193
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 424]
        xor edx, edx
        lea rcx, [rbp - 64]
        push 8
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB16_130
        cmp byte[rbp - 64], 1
        ja fplay_LBB16_130
        movzx ecx, byte[rbp - 63]
        shl ecx, 16
        movzx eax, byte[rbp - 62]
        mov r14d, eax
        shl r14d, 8
        movzx ebx, byte[rbp - 61]
        or ecx, r14d
        or ecx, ebx
        test ecx, 16773370
        jne fplay_LBB16_130
        movzx ecx, byte[rbp - 60]
        movzx edx, byte[rbp - 59]
        shl ecx, 24
        shl edx, 16
        or edx, ecx
        movzx ecx, byte[rbp - 58]
        shl ecx, 8
        movzx esi, byte[rbp - 57]
        mov qword[rbp - 208], rdx
        mov qword[rbp - 168], rsi
        lea r15d, [rdx + rsi]
        mov dword[rbp - 88], ecx
        or r15d, ecx
        test bl, 4
        je fplay_LBB16_199
        test al, 4
        jne fplay_LBB16_130
fplay_LBB16_199:
        cmp r15d, 131072
        ja fplay_LBB16_130
        test byte[rbp - 292], 1
        je fplay_LBB16_202
        test r15d, r15d
        jne fplay_LBB16_130
fplay_LBB16_202:
        push 8
        pop rax
        mov dword[rbp - 56], eax
        test bl, 1
        je fplay_LBB16_208
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 424]
        push 8
        pop rdx
        lea rcx, [rbp - 64]
        push 4
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB16_130
        movzx eax, byte[rbp - 64]
        movzx ecx, byte[rbp - 63]
        shl eax, 24
        shl ecx, 16
        movzx edx, byte[rbp - 62]
        shl edx, 8
        movzx esi, byte[rbp - 61]
        or esi, ecx
        or esi, edx
        or esi, eax
        movsxd rcx, esi
        mov qword[rbp - 80], rcx
        test eax, eax
        js fplay_LBB16_205
        mov rax, qword[rbp - 80]
        add rax, qword[rbp - 200]
        jb fplay_LBB16_130
        jmp fplay_LBB16_207
fplay_LBB16_193:
        mov rax, qword[rbp - 416]
        mov qword[rbp - 240], rax
        jmp fplay_LBB16_190
fplay_LBB16_205:
        mov rax, qword[rbp - 80]
        neg rax
        cmp qword[rbp - 200], rax
        jb fplay_LBB16_130
fplay_LBB16_207:
        mov rax, qword[rbp - 80]
        add rax, qword[rbp - 200]
        mov qword[rbp - 80], rax
        push 12
        pop rax
        mov dword[rbp - 56], eax
fplay_LBB16_208:
        test bl, 4
        jne fplay_LBB16_210
        mov eax, dword[rbp - 192]
        mov dword[rbp - 228], eax
        jmp fplay_LBB16_212
fplay_LBB16_210:
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 424]
        mov edx, dword[rbp - 56]
        lea rcx, [rbp - 64]
        push 4
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB16_130
        movzx eax, byte[rbp - 64]
        movzx ecx, byte[rbp - 63]
        shl eax, 24
        shl ecx, 16
        or ecx, eax
        mov dword[rbp - 228], ecx
        add dword[rbp - 56], 4
fplay_LBB16_212:
        mov rax, qword[rbp - 424]
        mov rdx, qword[rbp - 416]
        mov qword[rbp - 240], rdx
        sub rdx, rax
        mov ecx, dword[rbp - 56]
        sub rdx, rcx
        jb fplay_LBB16_130
        mov esi, r14d
        and esi, 256
        mov dword[rbp - 304], esi
        shr esi, 8
        mov edi, r14d
        and edi, 512
        mov dword[rbp - 300], edi
        shr edi, 9
        add edi, esi
        mov esi, r14d
        and esi, 1024
        mov dword[rbp - 296], esi
        shr esi, 10
        and r14d, 2048
        mov r8d, r14d
        shr r8d, 11
        add r8d, esi
        add r8d, edi
        mov qword[rbp - 440], r8
        lea esi, [4*r8]
        mov edi, r15d
        mov r8d, esi
        imul r8, rdi
        cmp r8, rdx
        ja fplay_LBB16_130
        test r14d, r14d
        sete dl
        add rax, rcx
        mov qword[rbp - 160], rax
        mov dword[rbp - 152], r15d
        mov dword[rbp - 148], esi
        and qword[rbp - 144], 0
        lea rax, [mov_caches]
        mov qword[rbp - 136], rax
        or dl, byte[rbp - 116]
        mov byte[rbp - 65], dl
        mov r15, qword[rbp - 208]
        or r15d, dword[rbp - 88]
        or r15d, dword[rbp - 168]
        mov dword[rbp - 88], 0
fplay_LBB16_215:
        mov rax, qword[rbp - 112]
        mov qword[rbp - 168], rax
        cmp r15d, dword[rbp - 88]
        je fplay_LBB16_263
        cmp dword[rbp - 440], 0
        je fplay_LBB16_217
        mov edi, dword[rbp - 44]
        lea rsi, [rbp - 160]
        mov edx, dword[rbp - 88]
        call mov_table_at
        mov rbx, rax
        test rax, rax
        je fplay_LBB16_130
        jmp fplay_LBB16_219
fplay_LBB16_217:
        xor ebx, ebx
fplay_LBB16_219:
        cmp dword[rbp - 88], 0
        mov r14d, dword[rbp - 192]
        cmove r14d, dword[rbp - 228]
        cmp dword[rbp - 304], 0
        jne fplay_LBB16_221
        mov eax, dword[rbp - 224]
        mov dword[rbp - 208], eax
        jmp fplay_LBB16_222
fplay_LBB16_221:
        mov rdi, rbx
        call be32
        mov dword[rbp - 208], eax
        add rbx, 4
fplay_LBB16_222:
        cmp dword[rbp - 300], 0
        jne fplay_LBB16_224
        mov eax, dword[rbp - 220]
        mov dword[rbp - 56], eax
        jmp fplay_LBB16_225
fplay_LBB16_224:
        mov rdi, rbx
        call be32
        mov dword[rbp - 56], eax
        add rbx, 4
fplay_LBB16_225:
        cmp dword[rbp - 296], 0
        je fplay_LBB16_227
        mov rdi, rbx
        call be32
        mov r14d, eax
        add rbx, 4
fplay_LBB16_227:
        cmp byte[rbp - 65], 0
        jne fplay_LBB16_229
        mov rdi, rbx
        call be32
        test eax, eax
        jne fplay_LBB16_130
fplay_LBB16_229:
        cmp dword[rbp - 56], 0
        je fplay_LBB16_130
        mov ebx, dword[rbp - 56]
        lea rdi, [rbp - 1984]
        mov rsi, qword[rbp - 80]
        mov rdx, rbx
        call mov_contains
        test eax, eax
        je fplay_LBB16_130
        mov esi, dword[rbp - 208]
        mov rax, rsi
        add rax, qword[rbp - 168]
        mov qword[rbp - 112], rax
        jb fplay_LBB16_130
        cmp byte[rbp - 116], 0
        jne fplay_LBB16_262
        cmp dword[rbp - 208], 0
        je fplay_LBB16_130
        mov eax, dword[rbp - 188]
        cmp eax, dword[rbp - 172]
        jne fplay_LBB16_243
        mov eax, dword[movie+44]
        cmp rax, 131072
        je fplay_LBB16_130
        mov rcx, qword[rbp - 168]
        shr rcx, 32
        jne fplay_LBB16_130
        cmp dword[rbp - 56], 8388608
        ja fplay_LBB16_130
        mov ecx, dword[rbp - 56]
        cmp ecx, dword[movie+32]
        jb fplay_LBB16_130
        lea ecx, [rax + 1]
        mov dword[movie+44], ecx
        cmp dword[movie+28], 7
        jne fplay_LBB16_242
        bt r14d, 16
        setae cl
        and r14d, 50331648
        cmp r14d, 16777216
        setne dl
        and dl, cl
        mov ecx, edx
        not cl
        test rax, rax
        sete sil
        test cl, sil
        jne fplay_LBB16_130
        mov ecx, eax
        and cl, 7
        push 1
        pop rsi
        shl esi, cl
        mov edi, eax
        shr edi, 3
        lea r9, [avc_sync]
        movzx r8d, byte[rdi + r9]
        btr r8d, ecx
        test dl, dl
        mov ecx, 0
        cmove esi, ecx
        or esi, r8d
        mov byte[rdi + r9], sil
fplay_LBB16_242:
        mov rcx, qword[movie+56]
        shl rax, 4
        mov rdx, qword[rbp - 80]
        mov qword[rcx + rax], rdx
        mov edx, dword[rbp - 56]
        mov dword[rcx + rax + 8], edx
        mov rdx, qword[rbp - 168]
        mov dword[rcx + rax + 12], edx
        mov rax, qword[rbp - 112]
        mov qword[movie+48], rax
        jmp fplay_LBB16_262
fplay_LBB16_243:
        mov edi, dword[movie+88]
        cmp edi, 256
        jne fplay_LBB16_251
        mov eax, dword[movie+96]
        mov rcx, qword[rbp - 184]
        mov r8d, dword[rcx + 28]
        imul rax, r8
        mov ecx, dword[movie+68]
        xor edx, edx
        div rcx
        cmp dword[rbp - 56], 8192
        ja fplay_LBB16_130
        test rdx, rdx
        jne fplay_LBB16_130
        cmp rax, rsi
        jb fplay_LBB16_130
        mov edi, dword[movie+84]
        imul rax, rdi
        cmp qword[rbp - 168], rax
        jne fplay_LBB16_130
        imul rcx, rsi
        mov rax, rcx
        xor edx, edx
        div r8
fplay_LBB16_249:
        cmp edi, 131072
        je fplay_LBB16_130
        test rax, rax
        je fplay_LBB16_130
        jmp fplay_LBB16_260
fplay_LBB16_251:
        mov ecx, dword[movie+80]
        mov eax, dword[rbp - 56]
        xor edx, edx
        div ecx
        test edx, edx
        jne fplay_LBB16_130
        cmp edi, 7
        ja fplay_LBB16_255
        mov edx, 194
        bt edx, edi
        jae fplay_LBB16_255
        mov rdx, qword[rbp - 184]
        mov edx, dword[rdx + 28]
        imul rdx, rax
        mov edi, dword[movie+68]
        imul rdi, rsi
        cmp rdx, rdi
        jne fplay_LBB16_130
fplay_LBB16_255:
        mov edi, dword[movie+84]
        test edi, edi
        je fplay_LBB16_259
        mov rcx, qword[movie+128]
        lea edx, [rdi - 1]
        imul rdx, rdx, 24
        mov r8d, dword[rcx + rdx + 16]
        mov esi, r8d
        add esi, dword[rbp - 56]
        jb fplay_LBB16_249
        add r8, qword[rcx + rdx]
        cmp qword[rbp - 80], r8
        jne fplay_LBB16_249
        add rcx, rdx
        mov dword[rcx + 16], esi
        jmp fplay_LBB16_261
fplay_LBB16_259:
        xor edi, edi
        cmp ecx, dword[rbp - 56]
        ja fplay_LBB16_130
fplay_LBB16_260:
        mov rcx, qword[movie+128]
        lea edx, [rdi + 1]
        mov dword[movie+84], edx
        mov edx, edi
        imul rdx, rdx, 24
        mov rsi, qword[movie+104]
        mov rdi, qword[rbp - 80]
        mov qword[rcx + rdx], rdi
        mov qword[rcx + rdx + 8], rsi
        mov esi, dword[rbp - 56]
        mov dword[rcx + rdx + 16], esi
        and dword[rcx + rdx + 20], 0
fplay_LBB16_261:
        add qword[movie+104], rax
fplay_LBB16_262:
        add qword[rbp - 80], rbx
        inc dword[rbp - 88]
        jmp fplay_LBB16_215
fplay_LBB16_263:
        mov rax, qword[rbp - 168]
        mov qword[rbp - 112], rax
        jmp fplay_LBB16_190
fplay_LBB16_264:
        cmp byte[rbp - 116], 0
        jne fplay_LBB16_145
        mov rax, qword[rbp - 184]
        mov rcx, qword[rbp - 112]
        mov qword[rax + 16], rcx
        jmp fplay_LBB16_145
fplay_LBB16_266:
        mov r13, qword[rbp - 432]
        jmp fplay_LBB16_136
fplay_LBB16_268:
        cmp dword[movie+44], 0
        mov r14, qword[rbp - 216]
        jne fplay_LBB16_269
        jmp fplay_LBB16_93
show_notice:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 640
        mov ecx, 320
        mov r8d, 1054495
        call rect
        lea rcx, [fplay_L_str_4]
        push 18
        pop rbx
        mov edi, ebx
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        mov rcx, qword[notice]
        push 43
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call draw_text
        lea rcx, [fplay_L_str_5]
        push 66
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call draw_text
        lea rcx, [fplay_L_str_6]
        push 89
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call draw_text
        add rsp, 8
        pop rbx
        pop rbp
        jmp show_controls
toggle_fullscreen:
        push rbp
        mov rbp, rsp
        cmp dword[movie+44], 0
        je fplay_LBB18_9
        test byte[dragging], 1
        jne fplay_LBB18_9
        cmp dword[full_width], 0
        je fplay_LBB18_4
        call release_fullscreen
        jmp fplay_LBB18_8
fplay_LBB18_4:
        call fplay_acquire_native
        test eax, eax
        je fplay_LBB18_5
fplay_LBB18_7:
        movzx ecx, ax
        mov dword[full_width], ecx
        shr eax, 16
        mov dword[full_height], eax
fplay_LBB18_8:
        pop rbp
        jmp draw_current
fplay_LBB18_5:
        push 13
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je fplay_LBB18_6
fplay_LBB18_9:
        pop rbp
        ret
fplay_LBB18_6:
        mov eax, 50332672
        jmp fplay_LBB18_7
toggle:
        mov edx, dword[movie+44]
        test edx, edx
        je fplay_LBB19_3
        mov eax, dword[playing]
        mov ecx, dword[current]
        lea esi, [rcx + 1]
        xor esi, edx
        or esi, eax
        jne fplay_LBB19_2
        push 1
        pop rsi
        xor edi, edi
        jmp start_at
fplay_LBB19_3:
        ret
fplay_LBB19_2:
        push rbp
        mov rbp, rsp
        xor eax, 1
        mov dword[playing], eax
        mov dword[anchor], ecx
        call clock_ticks
        mov qword[anchor_time], rax
        mov edi, dword[current]
        call audio_seek
        pop rbp
        jmp show_controls
start_at:
        cmp dword[movie+44], 0
        je fplay_LBB20_1
        push rbp
        mov rbp, rsp
        mov dword[anchor], edi
        mov dword[current], edi
        mov dword[playing], esi
        call audio_seek
        call clock_ticks
        mov qword[anchor_time], rax
        pop rbp
        jmp draw_current
fplay_LBB20_1:
        ret
set_volume:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        cmp eax, 10
        push 10
        pop rcx
        cmovl ecx, eax
        mov dword[volume], ecx
        and dword[mute], 0
        pop rbp
        jmp show_controls
show_controls:
        cmp dword[full_width], 0
        je fplay_LBB22_1
        ret
fplay_LBB22_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r15, [skin_panel]
        xor r12d, r12d
        push 8
        pop rbx
        push 1
        pop r14
fplay_LBB22_2:
        cmp r12, 55
        je fplay_LBB22_3
        mov r8d, dword[r15]
        mov esi, r12d
        or esi, 320
        mov edi, ebx
        mov edx, 624
        mov ecx, r14d
        call rect
        inc r12
        add r15, 4
        jmp fplay_LBB22_2
fplay_LBB22_3:
        lea rdi, [skin_left]
        xor r14d, r14d
        push 8
        pop rbx
        push 55
        pop r15
        xor esi, esi
        mov edx, 320
        mov ecx, ebx
        mov r8d, r15d
        call blit_art
        lea rdi, [skin_right]
        mov esi, 632
        mov edx, 320
        mov ecx, ebx
        mov r8d, r15d
        call blit_art
        mov ecx, dword[movie+44]
        cmp ecx, 1
        jbe fplay_LBB22_8
        mov eax, dword[current]
        mov edx, dword[movie+8]
        test rdx, rdx
        je fplay_LBB22_6
        imul rax, rdx
        dec ecx
        imul rcx, rdx
        jmp fplay_LBB22_7
fplay_LBB22_6:
        mov rdx, qword[movie+56]
        shl rax, 4
        mov eax, dword[rdx + rax + 12]
        dec ecx
        shl rcx, 4
        mov ecx, dword[rdx + rcx + 12]
fplay_LBB22_7:
        imul rax, rax, 624
        xor edx, edx
        div rcx
        mov r14, rax
fplay_LBB22_8:
        mov r15d, 327
        xor r13d, r13d
        push 1
        pop r12
fplay_LBB22_9:
        cmp r13, 40
        je fplay_LBB22_10
        lea rax, [skin_progress]
        mov r8d, dword[r13 + rax]
        mov edi, ebx
        mov esi, r15d
        mov edx, 624
        mov ecx, r12d
        call rect
        lea rax, [skin_level]
        mov r8d, dword[r13 + rax]
        mov edi, ebx
        mov esi, r15d
        mov edx, r14d
        mov ecx, r12d
        call rect
        inc r15d
        add r13, 4
        jmp fplay_LBB22_9
fplay_LBB22_10:
        cmp dword[playing], 0
        lea rax, [skin_play]
        lea rdi, [skin_pause]
        cmove rdi, rax
        push 32
        pop rcx
        mov esi, 304
        mov edx, 339
        mov r8d, ecx
        call blit_art
        lea rdi, [skin_stop]
        push 24
        pop rcx
        mov esi, 276
        mov edx, 343
        mov r8d, ecx
        call blit_art
        push 108
        pop rdx
        push 11
        pop rcx
        mov edi, ebx
        mov esi, 348
        mov r8d, 1842204
        call rect
        lea rdi, [skin_volume]
        push 14
        pop rsi
        push 96
        pop rcx
        push 4
        pop r8
        mov edx, 352
        call blit_art
        cmp dword[mute], 0
        jne fplay_LBB22_12
        imul eax, dword[volume], 96
        push 10
        pop rcx
        xor edx, edx
        div ecx
        mov ebx, eax
        add ebx, 8
fplay_LBB22_12:
        lea rdi, [skin_slider]
        push 12
        pop rcx
        push 11
        pop r8
        mov esi, ebx
        mov edx, 348
        call blit_art
        lea rcx, [fplay_L_str_7]
        mov edi, 540
        mov esi, 345
        mov edx, 15330802
        call draw_text
        lea rdi, [skin_full]
        push 18
        pop rcx
        mov esi, 608
        mov edx, 344
        mov r8d, ecx
        call blit_art
        mov edi, 640
        mov esi, 375
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
choose_file:
        cmp dword[full_width], 0
        je open_file_dialog
        push rbp
        mov rbp, rsp
        call toggle_fullscreen
        pop rbp
        jmp open_file_dialog
time_frame:
        mov ecx, dword[movie+8]
        test rcx, rcx
        je fplay_LBB24_3
        cmp rdi, qword[movie+48]
        jae fplay_LBB24_10
        mov rax, rdi
        xor edx, edx
        div rcx
        ret
fplay_LBB24_3:
        push rbp
        mov rbp, rsp
        mov edx, dword[movie+44]
        xor eax, eax
        mov rcx, qword[movie+56]
fplay_LBB24_4:
        lea esi, [rax + 1]
        cmp esi, edx
        jae fplay_LBB24_8
        lea esi, [rdx + rax]
        shr esi, 1
        mov r8, rsi
        shl r8, 4
        mov r8d, dword[rcx + r8 + 12]
        cmp rdi, r8
        jb fplay_LBB24_7
        mov eax, esi
        jmp fplay_LBB24_4
fplay_LBB24_7:
        mov edx, esi
        jmp fplay_LBB24_4
fplay_LBB24_8:
        pop rbp
        ret
fplay_LBB24_10:
        mov eax, dword[movie+44]
        dec eax
        ret
draw_current:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        xorps xmm0, xmm0
        movups dqword[rbp - 88], xmm0
        mov rax, qword[movie+12]
        mov qword[rbp - 72], rax
        cmp dword[movie+28], 7
        jne fplay_LBB25_43
        mov r12d, dword[current]
        cmp qword[avc+4656], 0
        jne fplay_LBB25_6
        mov eax, dword[avc_config_size]
        mov ecx, dword[movie+44]
        mov rdx, qword[movie+56]
        shl rcx, 4
        xor esi, esi
fplay_LBB25_3:
        cmp rcx, rsi
        je fplay_LBB25_4
        mov edi, dword[rdx + rsi + 8]
        cmp edi, eax
        cmova eax, edi
        add rsi, 16
        jmp fplay_LBB25_3
fplay_LBB25_43:
        mov r15, qword[movie+56]
        mov r12d, dword[current]
        shl r12, 4
        mov ebx, dword[r15 + r12 + 8]
        add rbx, qword[media_bytes]
        mov rdi, rbx
        call k64_image_resize
        test rax, rax
        js fplay_LBB25_40
        mov r14, rax
        add r14, qword[media_bytes]
        add r15, r12
        mov edi, dword[fd]
        mov rsi, qword[r15]
        mov ecx, dword[r15 + 8]
        mov rdx, r14
        call read_at
        test eax, eax
        je fplay_LBB25_40
        mov qword[rbp - 88], r14
        cmp dword[movie+28], 0
        jne fplay_LBB25_50
        mov edi, dword[fd]
        mov esi, dword[r15 + 8]
        lea rcx, [rbp - 128]
        mov rdx, r14
        mov r8, rbx
        mov r9d, 786432
        call k64_jpeg_preview
        test eax, eax
        jne fplay_LBB25_40
        mov eax, dword[rbp - 96]
        cmp eax, dword[movie+12]
        jne fplay_LBB25_40
        mov eax, dword[rbp - 92]
        cmp eax, dword[movie+16]
        jne fplay_LBB25_40
        movups xmm0, dqword[rbp - 120]
        movups dqword[rbp - 80], xmm0
        jmp fplay_LBB25_50
fplay_LBB25_4:
        mov rcx, qword[media_bytes]
        mov eax, eax
        lea rdi, [rax + rcx]
        add rdi, 15
        and rdi, -16
        mov qword[avc+4680], rdi
        call k64_image_resize
        test rax, rax
        js fplay_LBB25_40
        mov qword[avc+4656], rax
        add rax, qword[media_bytes]
        mov qword[avc+4664], rax
        mov rax, qword[avc+4680]
        mov qword[avc+4696], rax
fplay_LBB25_6:
        mov rcx, qword[avc+4672]
        test rcx, rcx
        sete dl
        mov eax, dword[avc+4720]
        lea esi, [r12 + 1]
        cmp eax, esi
        setne sil
        or sil, dl
        cmp sil, 1
        jne fplay_LBB25_50
        xor esi, esi
        cmp eax, r12d
        mov edx, eax
        cmova edx, esi
        test rcx, rcx
        cmove edx, esi
        cmp edx, r12d
        mov ebx, r12d
        cmovb ebx, edx
        lea rdi, [avc_sync]
        mov esi, r12d
fplay_LBB25_8:
        cmp esi, edx
        jbe fplay_LBB25_11
        mov r8d, esi
        shr r8d, 3
        movzx r8d, byte[r8 + rdi]
        mov r9d, esi
        and r9d, 7
        bt r8d, r9d
        jb fplay_LBB25_10
        dec esi
        jmp fplay_LBB25_8
fplay_LBB25_10:
        mov ebx, esi
fplay_LBB25_11:
        test rcx, rcx
        je fplay_LBB25_14
        cmp eax, r12d
        ja fplay_LBB25_14
        cmp ebx, eax
        ja fplay_LBB25_14
fplay_LBB25_30:
        mov eax, dword[avc+4720]
fplay_LBB25_31:
        cmp eax, r12d
        ja fplay_LBB25_50
        mov r14, qword[movie+56]
        mov ebx, eax
        shl rbx, 4
        mov edi, dword[fd]
        mov rsi, qword[r14 + rbx]
        mov rdx, qword[avc+4664]
        mov ecx, dword[r14 + rbx + 8]
        call read_at
        test eax, eax
        je fplay_LBB25_40
        add r14, rbx
        and qword[avc+4672], 0
        xor ecx, ecx
fplay_LBB25_34:
        mov eax, dword[r14 + 8]
        mov edx, eax
        sub edx, ecx
        jbe fplay_LBB25_41
        mov r15d, dword[avc_nal_bytes]
        cmp edx, r15d
        jb fplay_LBB25_40
        xor ebx, ebx
        mov rdi, qword[avc+4664]
        mov edx, r15d
        mov esi, ecx
fplay_LBB25_37:
        sub edx, 1
        jb fplay_LBB25_38
        shl ebx, 8
        mov r8d, esi
        inc esi
        movzx r8d, byte[rdi + r8]
        or ebx, r8d
        jmp fplay_LBB25_37
fplay_LBB25_38:
        add r15d, ecx
        sub eax, r15d
        cmp ebx, eax
        ja fplay_LBB25_40
        mov eax, r15d
        add rdi, rax
        mov edx, dword[avc+4720]
        mov esi, ebx
        call avc_decode_nal
        test eax, eax
        cmove ebx, eax
        add ebx, r15d
        mov ecx, ebx
        test eax, eax
        jne fplay_LBB25_34
        jmp fplay_LBB25_40
fplay_LBB25_41:
        cmp qword[avc+4672], 0
        je fplay_LBB25_40
        mov eax, dword[avc+4720]
        inc eax
        mov dword[avc+4720], eax
        jmp fplay_LBB25_31
fplay_LBB25_50:
        mov ecx, dword[full_width]
        test ecx, ecx
        je fplay_LBB25_56
        xor ebx, ebx
        mov eax, 32768
        xor edx, edx
        div ecx
        mov r14d, eax
        lea r15, [stripe]
        lea r12, [rbp - 88]
fplay_LBB25_52:
        mov ecx, dword[full_height]
        mov r13d, ecx
        sub r13d, ebx
        jbe fplay_LBB25_54
        cmp r13d, r14d
        cmovae r13d, r14d
        mov edx, dword[full_width]
        mov rdi, r12
        mov rsi, r15
        mov r8d, ebx
        mov r9d, r13d
        call render_rows
        mov rdi, r15
        mov esi, ebx
        mov edx, r13d
        call fplay_upload
        add ebx, r14d
        test rax, rax
        je fplay_LBB25_52
        jmp fplay_LBB25_55
fplay_LBB25_54:
        push 13
        pop rdi
        push 28
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je fplay_LBB25_57
fplay_LBB25_55:
        call release_fullscreen
fplay_LBB25_56:
        lea rsi, [frame]
        lea rdi, [rbp - 88]
        mov edx, 640
        mov ecx, 320
        xor r8d, r8d
        mov r9d, 320
        call render_rows
        call show_controls
        jmp fplay_LBB25_57
fplay_LBB25_14:
        and qword[avc+4648], 0
        lea rdi, [avc]
        mov rax, qword[avc+4680]
        mov qword[avc+4688], rax
        mov dword[avc+4720], ebx
        and qword[avc+4672], 0
        push 1
        pop rsi
        call h264bsdInit
        test eax, eax
        jne fplay_LBB25_40
        mov r14, qword[avc+4664]
        mov edx, dword[avc_config_size]
        lea rsi, [avc_config]
        mov rdi, r14
        call memcpy
        movzx esi, byte[r14 + 5]
        and esi, 31
        push 7
        pop rdx
        push 6
        pop r13
        mov qword[rbp - 56], r12
        mov dword[rbp - 44], ebx
        mov qword[rbp - 64], r14
fplay_LBB25_16:
        cmp edx, 8
        je fplay_LBB25_18
        cmp edx, 9
        je fplay_LBB25_30
        jmp fplay_LBB25_20
fplay_LBB25_18:
        cmp r13d, dword[avc_config_size]
        jae fplay_LBB25_40
        mov eax, r13d
        inc r13d
        movzx esi, byte[r14 + rax]
fplay_LBB25_20:
        test esi, esi
        je fplay_LBB25_29
        mov r12d, esi
fplay_LBB25_22:
        sub r12d, 1
        jb fplay_LBB25_28
        mov eax, dword[avc_config_size]
        mov ecx, eax
        sub ecx, r13d
        cmp ecx, 2
        jb fplay_LBB25_29
        mov ecx, r13d
        movzx ecx, word[r14 + rcx]
        rol cx, 8
        movzx r15d, cx
        add r13d, 2
        sub eax, r13d
        lea ecx, [r15 - 1]
        cmp ecx, eax
        jae fplay_LBB25_29
        mov edi, r13d
        movzx eax, byte[r14 + rdi]
        and eax, 31
        cmp edx, eax
        jne fplay_LBB25_29
        add rdi, r14
        mov r14d, esi
        mov esi, r15d
        mov ebx, edx
        mov edx, dword[rbp - 44]
        call avc_decode_nal
        mov esi, r14d
        mov r14, qword[rbp - 64]
        mov edx, ebx
        test eax, eax
        je fplay_LBB25_29
        add r15d, r13d
        mov r13d, r15d
        jmp fplay_LBB25_22
fplay_LBB25_28:
        inc edx
        mov r12, qword[rbp - 56]
        jmp fplay_LBB25_16
fplay_LBB25_29:
        cmp edx, 9
        mov r12, qword[rbp - 56]
        jae fplay_LBB25_30
fplay_LBB25_40:
        call close_movie
        lea rax, [fplay_L_str_8]
        mov qword[notice], rax
        call show_notice
fplay_LBB25_57:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
close_movie:
        push rbp
        mov rbp, rsp
        call release_fullscreen
        call audio_stop
        movsxd rsi, dword[fd]
        test rsi, rsi
        js fplay_LBB26_2
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
fplay_LBB26_2:
        or dword[fd], -1
        mov byte[dragging], 0
        and dword[current], 0
        and dword[playing], 0
        mov qword[media_bytes], 5242880
        lea rdi, [movie]
        mov edx, 136
        xor esi, esi
        call memset
        lea rdi, [avc]
        mov edx, 4728
        xor esi, esi
        call memset
        and qword[aac_heap], 0
        and qword[aac_handle], 0
        and qword[aac_pcm], 0
        or dword[aac_next], -1
        xor edi, edi
        pop rbp
        jmp k64_image_resize
hdr_valid:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp byte[rdi], -1
        je fplay_LBB27_1
fplay_LBB27_5:
        pop rbp
        ret
fplay_LBB27_1:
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
        je fplay_LBB27_5
        and cl, dl
        jne fplay_LBB27_5
        movzx ecx, byte[rdi + 2]
        not ecx
        test cl, -16
        je fplay_LBB27_5
        xor eax, eax
        test cl, 12
        setne al
        jmp fplay_LBB27_5
L3_midside_stereo:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor ecx, ecx
fplay_LBB28_1:
        cmp rax, rcx
        je fplay_LBB28_3
        movss xmm0, dword[rdi + 4*rcx]
        movss xmm1, dword[rdi + 4*rcx + 2304]
        movaps xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 4*rcx], xmm2
        subss xmm0, xmm1
        movss dword[rdi + 4*rcx + 2304], xmm0
        inc rcx
        jmp fplay_LBB28_1
fplay_LBB28_3:
        pop rbp
        ret
L3_ldexp_q2:
        push rbp
        mov rbp, rsp
        push 120
        pop rax
        lea rdx, [L3_ldexp_q2.g_expfrac]
fplay_LBB29_1:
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
        jg fplay_LBB29_1
        pop rbp
        ret
        align 16
fplay_LCPI30_0:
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
fplay_LBB30_1:
        movaps xmm4, dqword[fplay_LCPI30_0]
        cmp r13d, dword[rbp - 44]
        je fplay_LBB30_9
        mov eax, dword[r12]
        mov ecx, -2147483648
        xor eax, ecx
        mov dword[rbp - 128], eax
        movss xmm0, dword[r12 + 68]
        movss dword[rbp - 80], xmm0
        lea rax, [rbp - 52]
        xor ecx, ecx
fplay_LBB30_3:
        cmp rcx, 32
        je fplay_LBB30_5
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
        jmp fplay_LBB30_3
fplay_LBB30_5:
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
fplay_LBB30_6:
        cmp rcx, 36
        je fplay_LBB30_8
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
        jmp fplay_LBB30_6
fplay_LBB30_8:
        inc r13d
        add r12, 72
        add r15, 36
        jmp fplay_LBB30_1
fplay_LBB30_9:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
fplay_LCPI31_0:
        dd 0x3f000000
fplay_LCPI31_1:
        dd 0x3f708fb2
fplay_LCPI31_2:
        dd 0x3f441b7d
fplay_LCPI31_3:
        dd 0x3e31d0d4
fplay_LCPI31_4:
        dd 0x3f5db3d7
fplay_LCPI31_5:
        dd 0x3f7c1c5c
fplay_LCPI31_6:
        dd 0x3eaf1d44
fplay_LCPI31_7:
        dd 0x3f248dbb
L3_dct3_9:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[rdi + 8]
        movss xmm8, dword[rdi + 16]
        movss xmm5, dword[rdi + 24]
        movss xmm3, dword[rdi + 32]
        movss xmm7, dword[fplay_LCPI31_0]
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
        mulss xmm1, dword[fplay_LCPI31_1]
        mulss xmm5, dword[fplay_LCPI31_2]
        mulss xmm6, dword[fplay_LCPI31_3]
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
        movss xmm8, dword[fplay_LCPI31_4]
        movss xmm6, dword[rdi + 12]
        movaps xmm9, xmm0
        addss xmm9, xmm5
        mulss xmm9, dword[fplay_LCPI31_5]
        mulss xmm6, xmm8
        movaps xmm10, xmm0
        subss xmm0, xmm5
        subss xmm5, xmm7
        mulss xmm5, dword[fplay_LCPI31_6]
        addss xmm10, xmm7
        mulss xmm10, dword[fplay_LCPI31_7]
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
fplay_LCPI32_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
fplay_LCPI32_1:
        dd 0x3f5db3d7
fplay_LCPI32_2:
        dd 0x3f000000
L3_imdct12:
        push rbp
        mov rbp, rsp
        sub rsp, 24
        movss xmm3, dword[rdi]
        movaps xmm0, dqword[fplay_LCPI32_0]
        movaps xmm4, xmm3
        xorps xmm4, xmm0
        movss xmm1, dword[rdi + 24]
        movss xmm5, dword[rdi + 12]
        movaps xmm6, xmm1
        addss xmm6, xmm5
        movss xmm2, dword[rdi + 48]
        movss xmm7, dword[rdi + 36]
        movss xmm8, dword[fplay_LCPI32_1]
        mulss xmm6, xmm8
        movaps xmm9, xmm2
        addss xmm9, xmm7
        movss xmm10, dword[fplay_LCPI32_2]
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
fplay_LBB32_1:
        cmp rcx, 12
        je fplay_LBB32_3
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
        jmp fplay_LBB32_1
fplay_LBB32_3:
        add rsp, 24
        pop rbp
        ret
        align 4
fplay_LCPI33_0:
        dd 0x41e80000
fplay_LCPI33_1:
        dd 0x43550000
fplay_LCPI33_2:
        dd 0x43e58000
fplay_LCPI33_3:
        dd 0x44fea000
fplay_LCPI33_4:
        dd 0x45a10800
fplay_LCPI33_5:
        dd 0x45cd7000
fplay_LCPI33_6:
        dd 0x47127100
fplay_LCPI33_7:
        dd 0x47928f00
fplay_LCPI33_8:
        dd 0x42d00000
fplay_LCPI33_9:
        dd 0x44c3e000
fplay_LCPI33_10:
        dd 0x4617fc00
fplay_LCPI33_11:
        dd 0x477a1300
fplay_LCPI33_12:
        dd 0xc61bdc00
fplay_LCPI33_13:
        dd 0xc2340000
fplay_LCPI33_14:
        dd 0x43120000
fplay_LCPI33_15:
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
        mulss xmm1, dword[fplay_LCPI33_0]
        movss xmm2, dword[rdx + 256]
        movss xmm0, dword[rdx + 768]
        addss xmm2, dword[rdx + 3328]
        mulss xmm2, dword[fplay_LCPI33_1]
        addss xmm2, xmm1
        movss xmm1, dword[rdx + 3072]
        subss xmm1, dword[rdx + 512]
        mulss xmm1, dword[fplay_LCPI33_2]
        addss xmm0, dword[rdx + 2816]
        mulss xmm0, dword[fplay_LCPI33_3]
        addss xmm1, xmm2
        movss xmm2, dword[rdx + 2560]
        subss xmm2, dword[rdx + 1024]
        addss xmm0, xmm1
        mulss xmm2, dword[fplay_LCPI33_4]
        movss xmm1, dword[rdx + 1280]
        addss xmm1, dword[rdx + 2304]
        mulss xmm1, dword[fplay_LCPI33_5]
        addss xmm2, xmm0
        movss xmm3, dword[rdx + 2048]
        subss xmm3, dword[rdx + 1536]
        addss xmm1, xmm2
        mulss xmm3, dword[fplay_LCPI33_6]
        addss xmm3, xmm1
        movss xmm0, dword[rdx + 1792]
        mulss xmm0, dword[fplay_LCPI33_7]
        addss xmm0, xmm3
        call mp3d_scale_pcm
        mov word[rbx], ax
        movss xmm0, dword[r15 + 3592]
        mulss xmm0, dword[fplay_LCPI33_8]
        movss xmm1, dword[r15 + 3080]
        mulss xmm1, dword[fplay_LCPI33_9]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 2568]
        mulss xmm0, dword[fplay_LCPI33_10]
        addss xmm0, xmm1
        movss xmm1, dword[r15 + 2056]
        mulss xmm1, dword[fplay_LCPI33_11]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 1544]
        mulss xmm0, dword[fplay_LCPI33_12]
        addss xmm0, xmm1
        movss xmm1, dword[r15 + 1032]
        mulss xmm1, dword[fplay_LCPI33_13]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 8]
        movss xmm2, dword[r15 + 520]
        mulss xmm2, dword[fplay_LCPI33_14]
        addss xmm2, xmm1
        mulss xmm0, dword[fplay_LCPI33_15]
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
fplay_LCPI34_0:
        dd 0x46fffd00
fplay_LCPI34_1:
        dd 0xc6ffff00
fplay_LCPI34_2:
        dd 0x3f000000
mp3d_scale_pcm:
        push rbp
        mov rbp, rsp
        mov ax, 32767
        ucomiss xmm0, dword[fplay_LCPI34_0]
        jae fplay_LBB34_3
        mov ax, -32768
        movss xmm1, dword[fplay_LCPI34_1]
        ucomiss xmm1, xmm0
        jae fplay_LBB34_3
        addss xmm0, dword[fplay_LCPI34_2]
        cvttss2si ecx, xmm0
        movsx eax, cx
        sar eax, 15
        add eax, ecx
fplay_LBB34_3:
        pop rbp
        ret
read_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r14, rdx
        mov r13, rsi
        movsxd r15, edi
        xor r12d, r12d
        push 7
        pop rdi
        mov rsi, r15
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r13
        jne fplay_LBB35_5
        push 5
        pop r13
fplay_LBB35_2:
        test ebx, ebx
        je fplay_LBB35_3
        mov eax, 65536
        cmp ebx, eax
        mov ecx, 65536
        cmovb ecx, ebx
        xor r12d, r12d
        mov rdi, r13
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg fplay_LBB35_2
        jmp fplay_LBB35_5
fplay_LBB35_3:
        push 1
        pop rax
        mov r12d, eax
fplay_LBB35_5:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
next_chunk:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r14, rcx
        mov rax, rdx
        sub rax, rsi
        setb cl
        cmp rax, 8
        setb al
        xor r12d, r12d
        or al, cl
        jne fplay_LBB36_3
        mov rbx, rdx
        mov r15, rsi
        lea rdx, [rbp - 40]
        push 8
        pop rcx
        call read_at
        test eax, eax
        je fplay_LBB36_3
        mov eax, dword[rbp - 36]
        mov rcx, qword[rbp - 40]
        mov qword[r14 + 24], rcx
        lea rcx, [r15 + 8]
        mov qword[r14], rcx
        lea rcx, [r15 + rax]
        add rcx, 8
        mov qword[r14 + 8], rcx
        and eax, 1
        add rax, rcx
        mov qword[r14 + 16], rax
        xor r12d, r12d
        cmp rax, rbx
        setbe r12b
fplay_LBB36_3:
        mov eax, r12d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
list_type:
        xor eax, eax
        cmp dword[rsi + 28], 4
        jb fplay_LBB37_4
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov rsi, qword[rsi]
        lea rdx, [rbp - 4]
        push 4
        pop rcx
        call read_at
        test eax, eax
        je fplay_LBB37_3
        mov eax, dword[rbp - 4]
fplay_LBB37_3:
        add rsp, 16
        pop rbp
fplay_LBB37_4:
        ret
avi_index:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r8d, edx
        mov r14, rsi
        mov r15d, edi
        mov eax, dword[movie]
        push 10
        pop rsi
        xor edx, edx
        div esi
        mov ecx, eax
        mov edi, edx
        mov eax, dword[movie+64]
        xor edx, edx
        div esi
        xor esi, esi
        cmp r8d, 4
        ja fplay_LBB38_8
        add ecx, 48
        shl edi, 8
        or edi, ecx
        mov ecx, edi
        or ecx, 1650733056
        mov dword[rbp - 56], ecx
        or edi, 1667510272
        mov dword[rbp - 52], edi
        add eax, 48
        shl edx, 8
        or edx, eax
        or edx, 1651978240
        mov dword[rbp - 44], edx
        mov r13, qword[r14]
        add r13, 4
        inc r8d
        mov dword[rbp - 48], r8d
fplay_LBB38_2:
        mov rbx, qword[r14 + 8]
        cmp r13, rbx
        jae fplay_LBB38_7
        mov edi, r15d
        mov rsi, r13
        mov rdx, rbx
        lea rcx, [rbp - 88]
        call next_chunk
        test eax, eax
        je fplay_LBB38_7
        mov r12d, dword[rbp - 64]
        cmp r12d, 1414744396
        jne fplay_LBB38_9
        mov edi, r15d
        lea rsi, [rbp - 88]
        call list_type
        cmp eax, 543384946
        jne fplay_LBB38_9
        mov edi, r15d
        lea rsi, [rbp - 88]
        mov edx, dword[rbp - 48]
        call avi_index
        test eax, eax
        je fplay_LBB38_7
        jmp fplay_LBB38_22
fplay_LBB38_9:
        cmp r12d, dword[rbp - 56]
        jne fplay_LBB38_10
        mov ecx, dword[rbp - 60]
        test ecx, ecx
        jne fplay_LBB38_11
        xor ecx, ecx
        jmp fplay_LBB38_17
fplay_LBB38_10:
        cmp r12d, dword[rbp - 52]
        sete al
        mov ecx, dword[rbp - 60]
        test ecx, ecx
        setne dl
        test al, dl
        je fplay_LBB38_17
fplay_LBB38_11:
        mov eax, dword[movie+44]
        cmp rax, 131072
        je fplay_LBB38_7
        cmp ecx, 8388608
        ja fplay_LBB38_7
        cmp ecx, dword[movie+32]
        jb fplay_LBB38_7
        mov rdx, qword[movie+56]
        lea esi, [rax + 1]
        mov dword[movie+44], esi
        shl rax, 4
        mov rsi, qword[rbp - 88]
        mov qword[rdx + rax], rsi
        mov dword[rdx + rax + 8], ecx
        and dword[rdx + rax + 12], 0
        jmp fplay_LBB38_22
fplay_LBB38_17:
        cmp dword[movie+68], 0
        je fplay_LBB38_22
        cmp r12d, dword[rbp - 44]
        sete al
        test ecx, ecx
        setne dl
        and dl, al
        cmp dl, 1
        jne fplay_LBB38_22
        mov esi, dword[movie+84]
        cmp rsi, 131072
        je fplay_LBB38_7
        mov eax, ecx
        xor edx, edx
        div dword[movie+80]
        test edx, edx
        jne fplay_LBB38_7
        mov rax, qword[movie+128]
        lea edx, [rsi + 1]
        mov dword[movie+84], edx
        imul rdx, rsi, 24
        mov rsi, qword[rbp - 88]
        mov rdi, qword[movie+104]
        mov qword[rax + rdx], rsi
        mov qword[rax + rdx + 8], rdi
        mov dword[rax + rdx + 16], ecx
        and dword[rax + rdx + 20], 0
        mov eax, ecx
        xor edx, edx
        div dword[movie+80]
        add qword[movie+104], rax
fplay_LBB38_22:
        mov r13, qword[rbp - 72]
        jmp fplay_LBB38_2
fplay_LBB38_7:
        xor esi, esi
        cmp r13, rbx
        setae sil
fplay_LBB38_8:
        mov eax, esi
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mov_box_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12, rdx
        xor ebx, ebx
        sub r12, rsi
        jb fplay_LBB39_11
        cmp r12, 8
        jb fplay_LBB39_11
        mov r14, rcx
        mov r15, rsi
        mov r13d, edi
        lea rdx, [rbp - 64]
        push 8
        pop rcx
        call read_at
        test eax, eax
        je fplay_LBB39_11
        mov ecx, dword[rbp - 64]
        bswap ecx
        cmp ecx, 1
        jne fplay_LBB39_7
        cmp r12, 16
        jb fplay_LBB39_11
        lea rsi, [r15 + 8]
        lea rax, [rbp - 56]
        push 8
        pop rcx
        mov edi, r13d
        mov r13, rax
        mov rdx, rax
        call read_at
        test eax, eax
        je fplay_LBB39_11
        mov rdi, r13
        call be64
        push 16
        jmp fplay_LBB39_8
fplay_LBB39_7:
        mov eax, ecx
        test ecx, ecx
        cmove rax, r12
        push 8
fplay_LBB39_8:
        pop rcx
        cmp rax, rcx
        setb dl
        cmp rax, r12
        seta sil
        or sil, dl
        jne fplay_LBB39_11
        add rcx, r15
        add rax, r15
        mov edx, dword[rbp - 60]
        mov qword[r14], rcx
        mov qword[r14 + 8], rax
        mov dword[r14 + 16], edx
        and dword[r14 + 20], 0
        push 1
        pop rbx
fplay_LBB39_11:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mov_child:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov dword[rbp - 44], edx
        mov r15, rsi
        mov r12d, edi
        lea r14, [rcx + 8]
        mov rax, rsi
        xor r13d, r13d
fplay_LBB40_1:
        mov rsi, qword[rax]
        mov rdx, qword[r15 + 8]
        cmp rsi, rdx
        jae fplay_LBB40_5
        mov edi, r12d
        mov rcx, rbx
        call mov_box_at
        test eax, eax
        je fplay_LBB40_5
        mov rax, r14
        mov ecx, dword[rbp - 44]
        cmp dword[rbx + 16], ecx
        jne fplay_LBB40_1
        push 1
        pop r13
fplay_LBB40_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mov_timescale:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov r14, rsi
        mov r15d, edi
        xor ebx, ebx
        lea r12, [rbp - 64]
        push 16
        pop r8
        xor edx, edx
        mov rcx, r12
        call mov_read
        test eax, eax
        sete cl
        mov al, byte[r12]
        cmp al, 2
        setae dl
        or dl, cl
        jne fplay_LBB41_6
        cmp al, 1
        jne fplay_LBB41_2
        lea rcx, [rbp - 48]
        push 16
        pop rdx
        push 8
        pop r8
        mov edi, r15d
        mov rsi, r14
        call mov_read
        test eax, eax
        je fplay_LBB41_6
        xor eax, eax
        cmp byte[rbp - 64], 0
        setne al
        lea rax, [8*rax + 12]
        jmp fplay_LBB41_5
fplay_LBB41_2:
        push 12
        pop rax
fplay_LBB41_5:
        lea rdi, [rax + rbp]
        add rdi, -64
        call be32
        xor ebx, ebx
        cmp eax, 1000000001
        cmovb ebx, eax
fplay_LBB41_6:
        mov eax, ebx
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
mov_find_track:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1848
        mov r13, rdx
        mov r15, rsi
        mov r12d, edi
        mov rsi, qword[rsi]
        mov dword[rbp - 60], ecx
        test ecx, ecx
        mov eax, 1853190003
        mov ecx, 1701079414
        cmove ecx, eax
        mov dword[rbp - 460], ecx
        push 28
        pop rax
        push 78
        pop rcx
        cmove ecx, eax
        mov dword[rbp - 456], ecx
        lea r14, [rbp - 280]
        lea rbx, [rbp - 1888]
fplay_LBB42_1:
        mov rdx, qword[r15 + 8]
        cmp rsi, rdx
        jae fplay_LBB42_265
        mov edi, r12d
        mov rcx, r14
        call mov_box_at
        test eax, eax
        je fplay_LBB42_265
        cmp dword[rbp - 264], 1801548404
        jne fplay_LBB42_209
        mov eax, dword[movie]
        mov dword[rbp - 472], eax
        mov eax, dword[movie+4]
        mov dword[rbp - 176], eax
        mov eax, dword[movie+8]
        mov dword[rbp - 468], eax
        mov eax, dword[movie+12]
        mov qword[rbp - 352], rax
        mov eax, dword[movie+16]
        mov qword[rbp - 448], rax
        mov eax, dword[movie+20]
        mov dword[rbp - 180], eax
        mov eax, dword[movie+24]
        mov dword[rbp - 324], eax
        mov eax, dword[movie+28]
        mov dword[rbp - 52], eax
        mov eax, dword[movie+32]
        mov dword[rbp - 216], eax
        mov eax, dword[movie+36]
        mov dword[rbp - 152], eax
        mov eax, dword[movie+40]
        mov dword[rbp - 212], eax
        mov eax, dword[movie+44]
        mov dword[rbp - 204], eax
        mov rax, qword[movie+48]
        mov qword[rbp - 432], rax
        movdqu xmm0, dqword[movie+112]
        movdqa dqword[rbp - 784], xmm0
        mov rax, qword[movie+56]
        mov qword[rbp - 544], rax
        mov eax, dword[movie+64]
        mov dword[rbp - 464], eax
        mov eax, dword[movie+68]
        mov dword[rbp - 148], eax
        mov eax, dword[movie+72]
        mov qword[rbp - 256], rax
        mov eax, dword[movie+76]
        mov dword[rbp - 68], eax
        mov eax, dword[movie+80]
        mov dword[rbp - 124], eax
        mov eax, dword[movie+84]
        mov dword[rbp - 136], eax
        mov eax, dword[movie+88]
        mov dword[rbp - 96], eax
        mov eax, dword[movie+92]
        mov dword[rbp - 320], eax
        mov eax, dword[movie+96]
        mov dword[rbp - 208], eax
        mov eax, dword[movie+100]
        mov dword[rbp - 316], eax
        mov rax, qword[movie+104]
        mov qword[rbp - 248], rax
        mov rax, qword[movie+128]
        mov qword[rbp - 440], rax
        mov edi, r12d
        mov rsi, r14
        mov edx, 1634296941
        lea rcx, [rbp - 760]
        call mov_child
        test eax, eax
        je fplay_LBB42_209
        mov edi, r12d
        lea rsi, [rbp - 760]
        mov edx, 1919706216
        lea rcx, [rbp - 856]
        call mov_child
        test eax, eax
        je fplay_LBB42_209
        mov edi, r12d
        lea rsi, [rbp - 856]
        push 8
        pop rdx
        lea rcx, [rbp - 476]
        push 4
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB42_209
        mov eax, dword[rbp - 460]
        cmp dword[rbp - 476], eax
        jne fplay_LBB42_209
        mov edi, r12d
        lea rsi, [rbp - 760]
        mov edx, 1684563053
        lea rcx, [rbp - 832]
        call mov_child
        test eax, eax
        je fplay_LBB42_209
        mov edi, r12d
        lea rsi, [rbp - 760]
        mov edx, 1718511981
        lea rcx, [rbp - 808]
        call mov_child
        test eax, eax
        je fplay_LBB42_209
        mov edi, r12d
        lea rsi, [rbp - 808]
        mov edx, 1718511972
        mov r14, rbx
        mov rcx, rbx
        call mov_child
        test eax, eax
        je fplay_LBB42_20
        mov edi, r12d
        mov rsi, r14
        mov edx, 1717924452
        lea r14, [rbp - 640]
        mov rcx, r14
        call mov_child
        test eax, eax
        je fplay_LBB42_208
        mov edi, r12d
        mov rsi, r14
        xor edx, edx
        lea rcx, [rbp - 376]
        push 8
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB42_208
        movd xmm0, dword[rbp - 376]
        movdqa xmm1, xmm0
        psrld xmm1, 16
        por xmm1, xmm0
        movdqa xmm0, xmm1
        psrlw xmm0, 8
        por xmm0, xmm1
        movd eax, xmm0
        test al, al
        jne fplay_LBB42_208
        movd xmm0, dword[rbp - 372]
        movdqa xmm1, xmm0
        psrld xmm1, 16
        por xmm1, xmm0
        movdqa xmm0, xmm1
        psrlw xmm0, 8
        por xmm0, xmm1
        movd eax, xmm0
        test al, al
        je fplay_LBB42_208
        mov rsi, qword[rbp - 640]
        mov rdx, qword[rbp - 632]
        add rsi, 8
        mov edi, r12d
        lea rcx, [rbp - 416]
        call mov_box_at
        test eax, eax
        je fplay_LBB42_208
        mov edi, r12d
        lea rsi, [rbp - 416]
        xor edx, edx
        lea rcx, [rbp - 376]
        push 4
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB42_208
        mov eax, dword[rbp - 400]
        cmp eax, 543978101
        je fplay_LBB42_19
        cmp eax, 1936288865
        jne fplay_LBB42_208
fplay_LBB42_19:
        mov eax, dword[rbp - 376]
        bswap eax
        cmp eax, 1
        lea r14, [rbp - 280]
        je fplay_LBB42_21
        jmp fplay_LBB42_209
fplay_LBB42_20:
        lea r14, [rbp - 280]
fplay_LBB42_21:
        mov edi, r12d
        lea rsi, [rbp - 808]
        mov edx, 1818391667
        lea rcx, [rbp - 536]
        call mov_child
        test eax, eax
        je fplay_LBB42_209
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 1685288051
        lea rcx, [rbp - 736]
        call mov_child
        test eax, eax
        je fplay_LBB42_209
        mov qword[rbp - 88], r13
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 2054386803
        mov rcx, rbx
        call mov_child
        mov r13d, eax
        test eax, eax
        jne fplay_LBB42_25
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 846886003
        mov rcx, rbx
        call mov_child
        test eax, eax
        je fplay_LBB42_141
fplay_LBB42_25:
        mov edi, r12d
        mov rsi, rbx
        xor edx, edx
        lea rcx, [rbp - 640]
        push 12
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB42_141
        movd xmm0, dword[rbp - 640]
        movdqa xmm1, xmm0
        psrld xmm1, 16
        por xmm1, xmm0
        movdqa xmm0, xmm1
        psrlw xmm0, 8
        por xmm0, xmm1
        movd eax, xmm0
        test al, al
        jne fplay_LBB42_141
        mov eax, dword[rbp - 632]
        test r13d, r13d
        mov ecx, dword[rbp - 636]
        bswap ecx
        push 32
        pop rdx
        cmove edx, ecx
        jne fplay_LBB42_30
        cmp ecx, 16
        ja fplay_LBB42_141
        mov esi, 65808
        bt esi, ecx
        mov ecx, 0
        jae fplay_LBB42_141
fplay_LBB42_30:
        bswap eax
        mov edi, eax
        mov esi, edx
        imul rsi, rdi
        add rsi, 7
        shr rsi, 3
        mov rdi, qword[rbp - 1888]
        test ecx, ecx
        jne fplay_LBB42_32
        mov r8, qword[rbp - 1880]
        sub r8, rdi
        add r8, -12
        cmp rsi, r8
        ja fplay_LBB42_141
fplay_LBB42_32:
        add rdi, 12
        mov r8d, edx
        shr r8d, 3
        cmp edx, 4
        cmovne esi, eax
        push 1
        pop r9
        cmove r8d, r9d
        mov qword[rbp - 712], rdi
        mov dword[rbp - 704], esi
        mov dword[rbp - 700], r8d
        and qword[rbp - 696], 0
        lea rsi, [mov_caches+4096]
        mov qword[rbp - 688], rsi
        mov dword[rbp - 680], eax
        mov dword[rbp - 676], ecx
        mov dword[rbp - 672], edx
        and dword[rbp - 668], 0
        mov edi, r12d
        lea rsi, [rbp - 832]
        call mov_timescale
        test eax, eax
        mov r13, qword[rbp - 88]
        je fplay_LBB42_209
        mov dword[rbp - 172], eax
        mov edi, r12d
        mov rsi, r14
        mov edx, 1937007717
        lea rcx, [rbp - 640]
        call mov_child
        test eax, eax
        je fplay_LBB42_40
        mov edi, r12d
        lea rsi, [rbp - 640]
        mov edx, 1953721445
        lea rcx, [rbp - 416]
        call mov_child
        test eax, eax
        je fplay_LBB42_141
        mov edi, r12d
        lea rsi, [rbp - 416]
        xor edx, edx
        mov rcx, rbx
        push 8
        pop r8
        call mov_read
        test eax, eax
        sete al
        mov r13b, byte[rbp - 1888]
        cmp r13b, 2
        setae cl
        or cl, al
        jne fplay_LBB42_141
        mov eax, dword[rbp - 1884]
        bswap eax
        cmp eax, 1
        jne fplay_LBB42_141
        xor eax, eax
        test r13b, r13b
        setne al
        lea r8d, [8*rax + 12]
        mov edi, r12d
        lea rsi, [rbp - 416]
        push 8
        pop rdx
        lea rcx, [rbp - 1880]
        call mov_read
        test eax, eax
        je fplay_LBB42_141
        test r13b, r13b
        je fplay_LBB42_58
        lea rdi, [rbp - 1880]
        call be64
        mov qword[rbp - 344], rax
        lea rdi, [rbp - 1872]
        call be64
        mov rcx, qword[rbp - 344]
        jmp fplay_LBB42_59
fplay_LBB42_40:
        mov qword[rbp - 336], 0
        mov qword[rbp - 344], 0
fplay_LBB42_41:
        mov edi, r12d
        lea rsi, [rbp - 736]
        xor edx, edx
        lea rcx, [rbp - 552]
        push 8
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB42_209
        movd xmm0, dword[rbp - 552]
        movdqa xmm1, xmm0
        psrld xmm1, 16
        por xmm1, xmm0
        movdqa xmm0, xmm1
        psrlw xmm0, 8
        por xmm0, xmm1
        movd eax, xmm0
        test al, al
        jne fplay_LBB42_209
        mov eax, dword[rbp - 548]
        bswap eax
        cmp eax, 1
        jne fplay_LBB42_209
        mov rsi, qword[rbp - 736]
        mov rdx, qword[rbp - 728]
        add rsi, 8
        mov edi, r12d
        lea rcx, [rbp - 664]
        call mov_box_at
        test eax, eax
        je fplay_LBB42_209
        mov edi, r12d
        lea rsi, [rbp - 664]
        xor edx, edx
        lea rcx, [rbp - 640]
        mov r8d, dword[rbp - 456]
        call mov_read
        test eax, eax
        je fplay_LBB42_209
        movzx eax, word[rbp - 634]
        rol ax, 8
        cmp ax, 1
        jne fplay_LBB42_209
        cmp dword[rbp - 60], 0
        je fplay_LBB42_65
        movzx edx, byte[rbp - 616]
        shl edx, 8
        movzx eax, byte[rbp - 615]
        or edx, eax
        mov qword[rbp - 352], rdx
        mov ecx, -2049
        add ecx, edx
        cmp ecx, -2048
        jb fplay_LBB42_209
        movzx ecx, word[rbp - 614]
        rol cx, 8
        movzx ecx, cx
        mov qword[rbp - 448], rcx
        mov edx, -2049
        add ecx, edx
        cmp ecx, -2048
        jb fplay_LBB42_209
        mov ecx, dword[rbp - 648]
        cmp ecx, 544694642
        je fplay_LBB42_115
        cmp ecx, 2037741106
        je fplay_LBB42_113
        cmp ecx, 1196444237
        je fplay_LBB42_107
        cmp ecx, 1734701162
        je fplay_LBB42_107
        cmp ecx, 828601953
        mov r13, qword[rbp - 88]
        jne fplay_LBB42_209
        add qword[rbp - 664], 78
        mov edi, r12d
        lea rsi, [rbp - 664]
        mov edx, 1130591841
        mov rcx, rbx
        call mov_child
        mov dword[rbp - 48], 0
        test eax, eax
        je fplay_LBB42_57
        mov r13, qword[rbp - 1880]
        sub r13, qword[rbp - 1888]
        lea rax, [r13 - 32769]
        cmp rax, -32762
        jae fplay_LBB42_122
fplay_LBB42_57:
        push 1
        pop rax
        mov dword[rbp - 152], eax
        jmp fplay_LBB42_121
fplay_LBB42_58:
        mov ecx, dword[rbp - 1880]
        mov eax, dword[rbp - 1876]
        bswap ecx
        bswap eax
fplay_LBB42_59:
        mov rdx, rcx
        shr rdx, 32
        jne fplay_LBB42_141
        mov rdx, rax
        shr rdx, 31
        jne fplay_LBB42_141
        mov qword[rbp - 336], rax
        mov qword[rbp - 344], rcx
        test r13b, r13b
        lea rdi, [rbp - 1864]
        lea rax, [rbp - 1872]
        cmove rdi, rax
        call be32
        cmp eax, 65536
        mov r13, qword[rbp - 88]
        jne fplay_LBB42_209
        cmp dword[rbp - 60], 0
        je fplay_LBB42_41
        cmp qword[rbp - 336], 0
        jne fplay_LBB42_209
        mov qword[rbp - 336], 0
        jmp fplay_LBB42_41
fplay_LBB42_65:
        movzx ecx, word[rbp - 632]
        rol cx, 8
        cmp cx, 1
        ja fplay_LBB42_209
        mov eax, dword[rbp - 648]
        cmp eax, 1630826605
        jne fplay_LBB42_108
        movzx ecx, cx
        mov rax, qword[rbp - 648]
        mov qword[rbp - 496], rax
        movdqu xmm0, dqword[rbp - 664]
        movdqa dqword[rbp - 512], xmm0
        xor eax, eax
        test ecx, ecx
        setne al
        shl eax, 4
        add rax, 28
        mov rcx, qword[rbp - 512]
        mov rdx, qword[rbp - 504]
        sub rdx, rcx
        mov dword[rbp - 48], 0
        cmp rdx, rax
        jb fplay_LBB42_121
        add rcx, rax
        mov qword[rbp - 512], rcx
        mov edi, r12d
        lea rsi, [rbp - 512]
        mov edx, 1935962981
        lea rcx, [rbp - 416]
        call mov_child
        test eax, eax
        je fplay_LBB42_119
fplay_LBB42_69:
        mov r13, qword[rbp - 408]
        sub r13, qword[rbp - 416]
        lea rax, [r13 - 1025]
        mov dword[rbp - 48], 0
        cmp rax, -1021
        jb fplay_LBB42_121
        mov dword[rbp - 48], 0
        mov edi, r12d
        lea rsi, [rbp - 416]
        xor edx, edx
        mov rcx, rbx
        mov r8d, r13d
        call mov_read
        test eax, eax
        je fplay_LBB42_121
        movdqa xmm0, dqword[rbp - 1888]
        movdqa xmm1, xmm0
        psrld xmm1, 16
        por xmm1, xmm0
        movdqa xmm0, xmm1
        psrlw xmm0, 8
        por xmm0, xmm1
        movd eax, xmm0
        test al, al
        jne fplay_LBB42_121
        lea rax, [1*r13 - 1888]
        add rax, rbp
        mov qword[rbp - 288], rax
        lea rdi, [rbp - 1884]
        lea rsi, [rbp - 288]
        push 3
        pop rdx
        call mov_descriptor
        mov dword[rbp - 48], 0
        test rax, rax
        je fplay_LBB42_121
        mov rcx, qword[rbp - 288]
        mov rdx, rcx
        sub rdx, rax
        cmp rdx, 3
        jl fplay_LBB42_121
        movzx edx, byte[rax + 2]
        lea rdi, [rax + 3]
        test dl, dl
        jns fplay_LBB42_77
        mov rsi, rcx
        sub rsi, rdi
        cmp rsi, 2
        jl fplay_LBB42_121
        add rax, 5
        mov rdi, rax
fplay_LBB42_77:
        test dl, 64
        je fplay_LBB42_81
        cmp rdi, rcx
        je fplay_LBB42_121
        mov rsi, rdi
        not rsi
        add rsi, rcx
        movzx eax, byte[rdi]
        cmp rsi, rax
        jl fplay_LBB42_121
        add rdi, rax
        inc rdi
fplay_LBB42_81:
        test dl, 32
        je fplay_LBB42_84
        sub rcx, rdi
        cmp rcx, 2
        jl fplay_LBB42_121
        add rdi, 2
fplay_LBB42_84:
        lea rsi, [rbp - 288]
        push 4
        pop rdx
        call mov_descriptor
        test rax, rax
        je fplay_LBB42_121
        mov rcx, qword[rbp - 288]
        sub rcx, rax
        cmp rcx, 13
        jl fplay_LBB42_121
        cmp byte[rax], 64
        jne fplay_LBB42_121
        mov cl, byte[rax + 1]
        and cl, -4
        cmp cl, 20
        jne fplay_LBB42_121
        add rax, 13
        mov rdi, rax
        lea rsi, [rbp - 288]
        push 5
        pop rdx
        call mov_descriptor
        mov qword[rbp - 312], rax
        test rax, rax
        je fplay_LBB42_121
        mov rcx, qword[rbp - 288]
        sub rcx, qword[rbp - 312]
        mov qword[rbp - 80], rcx
        lea rax, [rcx - 65]
        cmp rax, -63
        jb fplay_LBB42_121
        mov rax, qword[rbp - 312]
        mov qword[rbp - 112], rax
        and dword[rbp - 104], 0
        mov rax, qword[rbp - 80]
        lea eax, [8*rax]
        mov dword[rbp - 100], eax
        lea r14, [rbp - 112]
        mov rdi, r14
        push 5
        pop rsi
        call aac_bits_read
        mov dword[rbp - 92], eax
        mov rdi, r14
        call aac_frequency
        mov r13d, eax
        mov rdi, r14
        push 4
        pop rsi
        call aac_bits_read
        mov dword[rbp - 44], r13d
        test r13d, r13d
        sete dl
        mov dword[rbp - 240], eax
        cmp eax, 8
        setae cl
        mov dword[rbp - 48], 0
        or cl, dl
        jne fplay_LBB42_121
        cmp dword[rbp - 92], 29
        sete byte[rbp - 56]
        je fplay_LBB42_93
        mov eax, dword[rbp - 44]
        mov dword[rbp - 144], eax
        mov ecx, dword[rbp - 92]
        mov eax, ecx
        cmp ecx, 5
        jne fplay_LBB42_94
fplay_LBB42_93:
        mov rdi, r14
        call aac_frequency
        mov dword[rbp - 144], eax
        mov rdi, r14
        push 5
        pop rsi
        call aac_bits_read
fplay_LBB42_94:
        cmp eax, 2
        jne fplay_LBB42_121
        lea rdi, [rbp - 112]
        push 3
        pop rsi
        call aac_bits_read
        test al, 3
        jne fplay_LBB42_121
        test al, 4
        sete byte[rbp - 304]
        mov ecx, dword[rbp - 240]
        mov eax, ecx
        mov qword[rbp - 192], rax
        test ecx, ecx
        jne fplay_LBB42_250
        mov eax, dword[rbp - 104]
        mov ecx, dword[rbp - 100]
        sub ecx, eax
        mov qword[rbp - 192], 0
        cmp ecx, 4
        jb fplay_LBB42_250
        add eax, 4
        mov dword[rbp - 104], eax
        lea rdi, [rbp - 112]
        push 2
        pop rsi
        call aac_bits_read
        cmp eax, 1
        jne fplay_LBB42_250
        lea rdi, [rbp - 112]
        call aac_frequency
        cmp eax, dword[rbp - 44]
        jne fplay_LBB42_250
        mov rdi, r14
        push 4
        pop r13
        mov esi, r13d
        call aac_bits_read
        mov dword[rbp - 296], eax
        mov rdi, r14
        mov esi, r13d
        call aac_bits_read
        mov dword[rbp - 424], eax
        mov rdi, r14
        mov esi, r13d
        call aac_bits_read
        mov dword[rbp - 232], eax
        mov rdi, r14
        push 2
        pop rsi
        call aac_bits_read
        mov dword[rbp - 120], eax
        mov rdi, r14
        push 3
        pop rsi
        call aac_bits_read
        mov qword[rbp - 160], rax
        mov rdi, r14
        mov esi, r13d
        call aac_bits_read
        mov qword[rbp - 224], rax
        cmp eax, -1
        je fplay_LBB42_250
        push 3
        pop r13
fplay_LBB42_102:
        mov r14d, r13d
        sub r13d, 1
        jb fplay_LBB42_240
        lea rdi, [rbp - 112]
        push 1
        pop rsi
        call aac_bits_read
        cmp eax, 1
        ja fplay_LBB42_250
        test eax, eax
        je fplay_LBB42_102
        xor eax, eax
        cmp r14d, 1
        setne al
        add eax, 3
        mov ecx, dword[rbp - 104]
        mov edx, dword[rbp - 100]
        sub edx, ecx
        cmp eax, edx
        ja fplay_LBB42_250
        add ecx, eax
        mov dword[rbp - 104], ecx
        jmp fplay_LBB42_102
fplay_LBB42_107:
        push 1
        pop rax
        mov dword[rbp - 152], eax
        mov dword[rbp - 52], 0
        jmp fplay_LBB42_135
fplay_LBB42_108:
        movzx ecx, word[rbp - 624]
        rol cx, 8
        movzx edx, cx
        mov qword[rbp - 256], rdx
        lea ecx, [rdx - 3]
        cmp ecx, -2
        mov r13, qword[rbp - 88]
        jb fplay_LBB42_209
        mov ecx, dword[rbp - 616]
        movzx edx, byte[rbp - 615]
        shl ecx, 24
        shl edx, 16
        or edx, ecx
        mov dword[rbp - 148], edx
        cmp edx, 524288000
        jb fplay_LBB42_209
        shr dword[rbp - 148], 16
        movzx ecx, word[rbp - 622]
        rol cx, 8
        movzx ecx, cx
        mov dword[rbp - 68], ecx
        cmp eax, 540242029
        je fplay_LBB42_112
        cmp eax, 863005998
        jne fplay_LBB42_127
fplay_LBB42_112:
        push 85
        pop rax
        mov dword[rbp - 96], eax
        push 1
        pop rax
        mov dword[rbp - 124], eax
        jmp fplay_LBB42_135
fplay_LBB42_113:
        test al, 1
        mov r13, qword[rbp - 88]
        jne fplay_LBB42_209
        mov rax, qword[rbp - 352]
        add eax, eax
        mov dword[rbp - 180], eax
        push 3
        pop rax
        jmp fplay_LBB42_133
fplay_LBB42_115:
        movzx eax, word[rbp - 566]
        rol ax, 8
        movzx eax, ax
        cmp ax, 32
        je fplay_LBB42_117
        cmp eax, 24
        jne fplay_LBB42_209
fplay_LBB42_117:
        mov ecx, eax
        shr ecx, 3
        mov dword[rbp - 324], ecx
        imul ecx, dword[rbp - 352]
        mov dword[rbp - 180], ecx
        cmp ax, 24
        je fplay_LBB42_132
        push 1
        pop rcx
        mov dword[rbp - 212], ecx
        mov dword[rbp - 52], ecx
        cmp eax, 32
        mov r13, qword[rbp - 88]
        je fplay_LBB42_134
        jmp fplay_LBB42_209
fplay_LBB42_119:
        mov edi, r12d
        lea rsi, [rbp - 512]
        mov edx, 1702257015
        lea rcx, [rbp - 376]
        call mov_child
        test eax, eax
        je fplay_LBB42_121
        mov edi, r12d
        lea rsi, [rbp - 376]
        mov edx, 1935962981
        lea rcx, [rbp - 416]
        call mov_child
        test eax, eax
        jne fplay_LBB42_69
fplay_LBB42_121:
        cmp dword[rbp - 48], 0
        mov r13, qword[rbp - 88]
        lea r14, [rbp - 280]
        jne fplay_LBB42_135
        jmp fplay_LBB42_209
fplay_LBB42_122:
        mov dword[rbp - 48], 0
        mov edi, r12d
        mov rsi, rbx
        xor edx, edx
        lea rcx, [avc_config]
        mov r8d, r13d
        call mov_read
        test eax, eax
        je fplay_LBB42_57
        cmp byte[avc_config], 1
        jne fplay_LBB42_57
        cmp byte[avc_config+1], 66
        jne fplay_LBB42_57
        movzx eax, byte[avc_config+4]
        and eax, 3
        cmp eax, 2
        je fplay_LBB42_57
        mov dword[avc_config_size], r13d
        inc eax
        mov dword[avc_nal_bytes], eax
        push 7
        pop rax
        mov dword[rbp - 52], eax
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jmp fplay_LBB42_57
fplay_LBB42_127:
        cmp eax, 2002873461
        je fplay_LBB42_129
        cmp eax, 2002873441
        jne fplay_LBB42_210
fplay_LBB42_129:
        cmp dword[rbp - 68], 16
        mov r13, qword[rbp - 88]
        je fplay_LBB42_131
        cmp dword[rbp - 68], 8
        jne fplay_LBB42_209
fplay_LBB42_131:
        xor ecx, ecx
        cmp eax, 2002873441
        sete cl
        xor ecx, 7
        mov dword[rbp - 96], ecx
        jmp fplay_LBB42_213
fplay_LBB42_132:
        push 1
        pop rax
        mov dword[rbp - 212], eax
fplay_LBB42_133:
        mov dword[rbp - 52], eax
fplay_LBB42_134:
        mov eax, dword[rbp - 180]
        imul eax, dword[rbp - 448]
        mov dword[rbp - 216], eax
        push 1
        pop rax
        mov dword[rbp - 152], eax
fplay_LBB42_135:
        cmp qword[r15 + 792], 0
        je fplay_LBB42_142
        mov edi, r12d
        mov rsi, r14
        mov edx, 1684564852
        mov rcx, rbx
        call mov_child
        test eax, eax
        je fplay_LBB42_141
        mov edi, r12d
        mov rsi, rbx
        xor edx, edx
        lea rcx, [rbp - 640]
        push 4
        pop r8
        call mov_read
        test eax, eax
        sete cl
        mov al, byte[rbp - 640]
        cmp al, 2
        setae dl
        or dl, cl
        jne fplay_LBB42_141
        xor ecx, ecx
        test al, al
        setne cl
        lea edx, [8*rcx + 12]
        mov edi, r12d
        mov rsi, rbx
        lea rcx, [rbp - 416]
        push 4
        pop r8
        call mov_read
        test eax, eax
        je fplay_LBB42_141
        mov eax, dword[rbp - 416]
        bswap eax
        mov dword[rbp - 48], eax
        test eax, eax
        mov r13, qword[rbp - 88]
        je fplay_LBB42_209
        cmp dword[rbp - 680], 0
        je fplay_LBB42_271
        jmp fplay_LBB42_143
fplay_LBB42_141:
        mov r13, qword[rbp - 88]
        jmp fplay_LBB42_209
fplay_LBB42_142:
        mov dword[rbp - 48], 0
fplay_LBB42_143:
        pxor xmm0, xmm0
        movdqa dqword[rbp - 400], xmm0
        movdqa dqword[rbp - 416], xmm0
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 875982691
        lea rcx, [rbp - 376]
        call mov_child
        push 8
        pop rcx
        mov dword[rbp - 312], eax
        test eax, eax
        jne fplay_LBB42_145
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 1868788851
        lea rcx, [rbp - 376]
        call mov_child
        push 4
        pop rcx
        test eax, eax
        je fplay_LBB42_207
fplay_LBB42_145:
        mov edi, r12d
        lea rsi, [rbp - 376]
        mov rdx, rbx
        xor r8d, r8d
        call mov_table_init
        test eax, eax
        je fplay_LBB42_207
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 1668510835
        lea rcx, [rbp - 376]
        call mov_child
        test eax, eax
        je fplay_LBB42_207
        mov edi, r12d
        lea rsi, [rbp - 376]
        lea rdx, [rbp - 640]
        push 12
        pop rcx
        push 1
        pop r8
        call mov_table_init
        test eax, eax
        je fplay_LBB42_207
        mov eax, dword[rbp - 680]
        mov qword[rbp - 80], rax
        mov eax, dword[rbp - 676]
        mov qword[rbp - 424], rax
        mov eax, dword[rbp - 96]
        xor eax, 256
        or eax, dword[rbp - 60]
        setne byte[rbp - 92]
        mov eax, dword[rbp - 208]
        mov qword[rbp - 240], rax
        mov eax, dword[rbp - 148]
        mov qword[rbp - 304], rax
        mov eax, dword[rbp - 172]
        mov qword[rbp - 192], rax
        je fplay_LBB42_205
        mov qword[rbp - 296], 0
fplay_LBB42_150:
        cmp dword[rbp - 60], 0
        setne al
        mov rdx, qword[rbp - 80]
        cmp edx, 131073
        setae cl
        test edx, edx
        je fplay_LBB42_207
        and al, cl
        jne fplay_LBB42_207
        cmp dword[rbp - 60], 0
        sete al
        mov ecx, dword[rbp - 1880]
        mov dword[rbp - 132], ecx
        cmp ecx, 131073
        setae cl
        test al, cl
        jne fplay_LBB42_207
        mov al, byte[rbp - 92]
        xor al, 1
        cmp dword[rbp - 60], 0
        setne cl
        or cl, al
        mov byte[rbp - 61], cl
        cmp cl, 1
        jne fplay_LBB42_158
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 1937011827
        lea rcx, [rbp - 376]
        call mov_child
        test eax, eax
        je fplay_LBB42_207
        mov edi, r12d
        lea rsi, [rbp - 376]
        lea rdx, [rbp - 416]
        push 8
        pop rcx
        push 3
        pop r8
        call mov_table_init
        test eax, eax
        je fplay_LBB42_207
        cmp dword[rbp - 60], 0
        je fplay_LBB42_158
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 1937011811
        lea rcx, [rbp - 376]
        call mov_child
        test eax, eax
        jne fplay_LBB42_207
fplay_LBB42_158:
        cmp byte[rbp - 92], 0
        mov ecx, 8192
        mov eax, 8388608
        cmovne ecx, eax
        mov dword[rbp - 452], ecx
        mov qword[rbp - 120], 0
        push 1
        pop rax
        mov ecx, eax
        mov qword[rbp - 160], rcx
        mov dword[rbp - 56], 0
        mov dword[rbp - 224], 0
        mov dword[rbp - 196], 0
        mov dword[rbp - 128], 0
        mov dword[rbp - 168], eax
        mov dword[rbp - 164], 0
        mov dword[rbp - 44], 0
fplay_LBB42_159:
        mov eax, dword[rbp - 132]
        cmp dword[rbp - 160], eax
        ja fplay_LBB42_218
        mov eax, dword[rbp - 168]
        cmp dword[rbp - 160], eax
        jne fplay_LBB42_169
        mov edi, r12d
        lea rsi, [rbp - 640]
        mov edx, dword[rbp - 164]
        call mov_table_at
        test rax, rax
        je fplay_LBB42_207
        mov r13, rax
        mov rdi, rax
        call be32
        cmp eax, dword[rbp - 160]
        jne fplay_LBB42_207
        lea rdi, [r13 + 8]
        call be32
        cmp eax, 1
        jne fplay_LBB42_207
        add r13, 4
        mov rdi, r13
        call be32
        mov dword[rbp - 128], eax
        test eax, eax
        je fplay_LBB42_207
        mov eax, dword[rbp - 164]
        inc eax
        mov dword[rbp - 168], 0
        mov dword[rbp - 164], eax
        cmp eax, dword[rbp - 632]
        jae fplay_LBB42_169
        mov edi, r12d
        lea rsi, [rbp - 640]
        mov edx, dword[rbp - 164]
        call mov_table_at
        test rax, rax
        je fplay_LBB42_207
        mov rdi, rax
        call be32
        mov dword[rbp - 168], eax
        cmp eax, dword[rbp - 160]
        jbe fplay_LBB42_207
        mov eax, dword[rbp - 132]
        cmp dword[rbp - 168], eax
        ja fplay_LBB42_207
fplay_LBB42_169:
        mov rax, qword[rbp - 80]
        sub eax, dword[rbp - 44]
        mov dword[rbp - 200], eax
        cmp dword[rbp - 128], eax
        ja fplay_LBB42_207
        mov rax, qword[rbp - 160]
        lea edx, [rax - 1]
        mov edi, r12d
        mov rsi, rbx
        call mov_table_at
        test rax, rax
        je fplay_LBB42_207
        cmp dword[rbp - 312], 0
        je fplay_LBB42_173
        mov rdi, rax
        call be64
        jmp fplay_LBB42_174
fplay_LBB42_173:
        mov rdi, rax
        call be32
        mov eax, eax
fplay_LBB42_174:
        mov qword[rbp - 144], rax
        cmp byte[rbp - 61], 0
        je fplay_LBB42_195
        mov eax, dword[rbp - 128]
        mov dword[rbp - 132], eax
fplay_LBB42_176:
        sub dword[rbp - 132], 1
        jb fplay_LBB42_200
        mov edi, r12d
        lea rsi, [rbp - 712]
        mov edx, dword[rbp - 44]
        lea rcx, [rbp - 512]
        call mov_sample_size
        test eax, eax
        je fplay_LBB42_207
        cmp dword[rbp - 60], 0
        setne al
        mov ecx, dword[rbp - 512]
        lea edx, [rcx - 1]
        mov r14, rcx
        cmp ecx, dword[rbp - 216]
        setb cl
        cmp edx, dword[rbp - 452]
        jae fplay_LBB42_207
        and al, cl
        jne fplay_LBB42_207
        mov edx, r14d
        cmp dword[rbp - 60], 0
        setne r13b
        mov rdi, r15
        mov rsi, qword[rbp - 144]
        mov qword[rbp - 232], rdx
        call mov_contains
        mov rcx, qword[rbp - 120]
        shr rcx, 32
        setne cl
        test eax, eax
        je fplay_LBB42_207
        and r13b, cl
        jne fplay_LBB42_207
        cmp dword[rbp - 56], 0
        jne fplay_LBB42_188
        mov edi, r12d
        lea rsi, [rbp - 416]
        mov edx, dword[rbp - 196]
        call mov_table_at
        test rax, rax
        je fplay_LBB42_207
        mov r13, rax
        mov rdi, rax
        call be32
        mov dword[rbp - 56], eax
        add r13, 4
        mov rdi, r13
        call be32
        mov dword[rbp - 224], eax
        cmp dword[rbp - 56], 0
        je fplay_LBB42_207
        cmp dword[rbp - 224], 0
        je fplay_LBB42_207
        mov eax, dword[rbp - 200]
        cmp dword[rbp - 56], eax
        ja fplay_LBB42_207
        inc dword[rbp - 196]
fplay_LBB42_188:
        mov ecx, dword[rbp - 44]
        mov eax, dword[rbp - 224]
        cmp byte[rbp - 92], 0
        je fplay_LBB42_190
        shl rcx, 4
        mov rdx, qword[rbp - 544]
        mov rsi, qword[rbp - 144]
        mov qword[rdx + rcx], rsi
        mov dword[rdx + rcx + 8], r14d
        mov rsi, qword[rbp - 120]
        mov dword[rdx + rcx + 12], esi
        jmp fplay_LBB42_194
fplay_LBB42_190:
        cmp qword[rbp - 296], rax
        je fplay_LBB42_193
        cmp dword[rbp - 200], 1
        jne fplay_LBB42_207
        cmp qword[rbp - 296], rax
        jb fplay_LBB42_207
fplay_LBB42_193:
        imul rdx, rcx, 24
        imul rcx, qword[rbp - 240]
        mov rsi, qword[rbp - 440]
        mov rdi, qword[rbp - 144]
        mov qword[rsi + rdx], rdi
        mov qword[rsi + rdx + 8], rcx
        mov dword[rsi + rdx + 16], r14d
        and dword[rsi + rdx + 20], 0
fplay_LBB42_194:
        inc dword[rbp - 44]
        mov rcx, qword[rbp - 232]
        add qword[rbp - 144], rcx
        add qword[rbp - 120], rax
        dec dword[rbp - 56]
        dec dword[rbp - 200]
        jmp fplay_LBB42_176
fplay_LBB42_195:
        mov r14d, dword[rbp - 128]
        mov rax, qword[rbp - 424]
        imul r14, rax
        test eax, eax
        je fplay_LBB42_201
fplay_LBB42_196:
        mov rcx, -4294967296
        lea rax, [r14 + rcx]
        inc rcx
        cmp rax, rcx
        jb fplay_LBB42_218
        mov eax, r14d
        xor edx, edx
        div dword[rbp - 124]
        test edx, edx
        jne fplay_LBB42_218
        mov r13d, eax
        mov rdi, r15
        mov rsi, qword[rbp - 144]
        mov rdx, r14
        call mov_contains
        test eax, eax
        je fplay_LBB42_218
        mov esi, dword[rbp - 136]
        mov eax, esi
        imul rax, rax, 24
        mov rcx, qword[rbp - 440]
        mov rdx, qword[rbp - 144]
        mov qword[rcx + rax], rdx
        mov rdx, qword[rbp - 248]
        mov qword[rcx + rax + 8], rdx
        mov dword[rcx + rax + 16], r14d
        and dword[rcx + rax + 20], 0
        inc esi
        mov dword[rbp - 136], esi
        mov eax, r13d
        add rdx, rax
        mov qword[rbp - 248], rdx
        mov eax, dword[rbp - 128]
        add dword[rbp - 44], eax
fplay_LBB42_200:
        mov rax, qword[rbp - 160]
        inc eax
        mov qword[rbp - 160], rax
        mov eax, dword[rbp - 1880]
        mov dword[rbp - 132], eax
        jmp fplay_LBB42_159
fplay_LBB42_201:
        mov r13d, dword[rbp - 128]
        mov eax, dword[rbp - 44]
        mov dword[rbp - 232], eax
fplay_LBB42_202:
        sub r13d, 1
        jb fplay_LBB42_196
        mov edi, r12d
        lea rsi, [rbp - 712]
        mov edx, dword[rbp - 232]
        lea rcx, [rbp - 512]
        call mov_sample_size
        test eax, eax
        je fplay_LBB42_207
        mov eax, dword[rbp - 512]
        add r14, rax
        inc dword[rbp - 232]
        jmp fplay_LBB42_202
fplay_LBB42_205:
        cmp dword[rbp - 80], 131072
        ja fplay_LBB42_207
        mov rax, qword[rbp - 192]
        imul rax, qword[rbp - 240]
        xor edx, edx
        div qword[rbp - 304]
        mov qword[rbp - 296], rax
        test rdx, rdx
        je fplay_LBB42_150
fplay_LBB42_207:
        mov r13, qword[rbp - 88]
fplay_LBB42_208:
        lea r14, [rbp - 280]
fplay_LBB42_209:
        mov rsi, qword[rbp - 272]
        jmp fplay_LBB42_1
fplay_LBB42_210:
        cmp eax, 544694642
        jne fplay_LBB42_215
        cmp dword[rbp - 68], 8
        jne fplay_LBB42_215
        push 1
        pop rax
        mov dword[rbp - 96], eax
fplay_LBB42_213:
        mov rax, qword[rbp - 256]
        mov dword[rbp - 124], eax
        push 8
fplay_LBB42_214:
        pop rax
        mov dword[rbp - 68], eax
        jmp fplay_LBB42_135
fplay_LBB42_215:
        cmp eax, 1953984371
        setne cl
        cmp eax, 1936684916
        setne dl
        test cl, dl
        mov r13, qword[rbp - 88]
        jne fplay_LBB42_209
        cmp dword[rbp - 68], 16
        jne fplay_LBB42_209
        xor ecx, ecx
        cmp eax, 1936684916
        sete cl
        mov dword[rbp - 320], ecx
        mov rax, qword[rbp - 256]
        add eax, eax
        mov dword[rbp - 124], eax
        push 1
        pop rax
        mov dword[rbp - 96], eax
        push 16
        jmp fplay_LBB42_214
fplay_LBB42_218:
        mov eax, dword[rbp - 132]
        cmp dword[rbp - 160], eax
        jbe fplay_LBB42_207
        mov eax, dword[rbp - 44]
        cmp dword[rbp - 80], eax
        jne fplay_LBB42_207
        cmp byte[rbp - 61], 0
        je fplay_LBB42_223
        cmp dword[rbp - 56], 0
        jne fplay_LBB42_207
        mov eax, dword[rbp - 196]
        cmp eax, dword[rbp - 408]
        jne fplay_LBB42_207
fplay_LBB42_223:
        cmp byte[rbp - 92], 0
        je fplay_LBB42_236
        cmp dword[rbp - 60], 0
        je fplay_LBB42_238
        cmp dword[rbp - 52], 7
        jne fplay_LBB42_267
        mov edi, r12d
        lea rsi, [rbp - 536]
        mov edx, 1936946291
        lea rcx, [rbp - 640]
        call mov_child
        test eax, eax
        je fplay_LBB42_268
        mov edi, r12d
        lea rsi, [rbp - 640]
        mov rdx, rbx
        push 4
        pop rcx
        xor r8d, r8d
        call mov_table_init
        test eax, eax
        je fplay_LBB42_207
        mov r13d, dword[rbp - 1880]
        cmp r13d, dword[rbp - 80]
        ja fplay_LBB42_207
        mov rax, qword[rbp - 80]
        lea edx, [rax + 7]
        shr edx, 3
        mov dword[rbp - 52], 0
        lea rdi, [avc_sync]
        xor esi, esi
        call memset
        xor r14d, r14d
fplay_LBB42_230:
        cmp r14d, r13d
        jae fplay_LBB42_269
        mov edi, r12d
        mov rsi, rbx
        mov edx, r14d
        call mov_table_at
        test rax, rax
        je fplay_LBB42_207
        mov rdi, rax
        call be32
        cmp eax, dword[rbp - 52]
        jbe fplay_LBB42_207
        cmp eax, dword[rbp - 80]
        ja fplay_LBB42_207
        test r14d, r14d
        sete cl
        cmp eax, 1
        setne dl
        test cl, dl
        jne fplay_LBB42_207
        mov edx, eax
        dec edx
        mov ecx, edx
        and cl, 7
        push 1
        pop rsi
        shl esi, cl
        shr edx, 3
        lea rcx, [avc_sync]
        or byte[rdx + rcx], sil
        inc r14d
        mov r13d, dword[rbp - 1880]
        mov dword[rbp - 52], eax
        jmp fplay_LBB42_230
fplay_LBB42_236:
        mov rax, qword[rbp - 80]
        lea ecx, [rax - 1]
        imul rcx, qword[rbp - 240]
        mov edx, dword[rbp - 224]
        mov rax, qword[rbp - 304]
        imul rax, rdx
        xor edx, edx
        div qword[rbp - 192]
        add rax, rcx
        mov qword[rbp - 248], rax
        cmp qword[r15 + 792], 0
        mov r13, qword[rbp - 88]
        lea r14, [rbp - 280]
        je fplay_LBB42_270
fplay_LBB42_237:
        mov rax, qword[rbp - 192]
        mul qword[rbp - 248]
        jo fplay_LBB42_209
        jmp fplay_LBB42_275
fplay_LBB42_238:
        cmp qword[r15 + 792], 0
        je fplay_LBB42_271
        mov eax, dword[rbp - 136]
        mov qword[rbp - 80], rax
        cmp dword[rbp - 96], 85
        mov r13, qword[rbp - 88]
        lea r14, [rbp - 280]
        je fplay_LBB42_209
        jmp fplay_LBB42_237
fplay_LBB42_240:
        mov r14d, dword[rbp - 424]
        add r14d, dword[rbp - 296]
        add r14d, dword[rbp - 232]
        mov eax, dword[rbp - 120]
        mov r13d, eax
fplay_LBB42_241:
        sub r14d, 1
        jb fplay_LBB42_245
        lea rdi, [rbp - 112]
        push 1
        pop rsi
        call aac_bits_read
        cmp eax, 1
        ja fplay_LBB42_250
        mov ecx, dword[rbp - 104]
        mov edx, dword[rbp - 100]
        sub edx, ecx
        cmp edx, 4
        jb fplay_LBB42_250
        add ecx, 4
        mov dword[rbp - 104], ecx
        add r13d, eax
        inc r13d
        jmp fplay_LBB42_241
fplay_LBB42_245:
        mov rcx, qword[rbp - 160]
        add ecx, dword[rbp - 120]
        mov rax, qword[rbp - 224]
        lea eax, [rax + 4*rax]
        lea edx, [rax + 4*rcx]
        mov eax, dword[rbp - 104]
        mov ecx, dword[rbp - 100]
        mov esi, ecx
        sub esi, eax
        cmp edx, esi
        ja fplay_LBB42_250
        add eax, edx
        mov dword[rbp - 104], eax
        mov edx, eax
        neg edx
        and edx, 7
        sub ecx, eax
        cmp edx, ecx
        ja fplay_LBB42_250
        add edx, eax
        mov dword[rbp - 104], edx
        lea rdi, [rbp - 112]
        push 8
        pop rsi
        call aac_bits_read
        cmp eax, 255
        ja fplay_LBB42_250
        shl eax, 3
        mov ecx, dword[rbp - 104]
        mov edx, dword[rbp - 100]
        sub edx, ecx
        cmp eax, edx
        ja fplay_LBB42_250
        add ecx, eax
        mov dword[rbp - 104], ecx
        mov eax, r13d
        mov qword[rbp - 192], rax
fplay_LBB42_250:
        cmp dword[rbp - 240], 7
        push 8
        pop rax
        mov rcx, qword[rbp - 192]
        cmove ecx, eax
        lea eax, [rcx - 9]
        cmp eax, -8
        jb fplay_LBB42_121
        mov r14, rcx
        cmp dword[rbp - 92], 5
        je fplay_LBB42_262
        cmp dword[rbp - 92], 29
        je fplay_LBB42_262
        mov eax, dword[rbp - 100]
        sub eax, dword[rbp - 104]
        cmp eax, 11
        jb fplay_LBB42_262
        lea rdi, [rbp - 112]
        push 11
        pop rsi
        call aac_bits_read
        cmp eax, 695
        jne fplay_LBB42_262
        lea rdi, [rbp - 112]
        push 5
        pop rsi
        call aac_bits_read
        mov r13d, eax
        cmp eax, 29
        je fplay_LBB42_257
        cmp r13d, 5
        jne fplay_LBB42_121
fplay_LBB42_257:
        lea rdi, [rbp - 112]
        push 1
        pop rsi
        call aac_bits_read
        test eax, eax
        je fplay_LBB42_262
        cmp eax, 1
        jne fplay_LBB42_121
        lea rdi, [rbp - 112]
        call aac_frequency
        mov dword[rbp - 144], eax
        cmp r13d, 29
        sete byte[rbp - 56]
        mov eax, dword[rbp - 100]
        sub eax, dword[rbp - 104]
        cmp eax, 12
        jb fplay_LBB42_262
        lea rdi, [rbp - 112]
        push 11
        pop rsi
        call aac_bits_read
        cmp eax, 1352
        jne fplay_LBB42_262
        lea rdi, [rbp - 112]
        push 1
        pop rsi
        call aac_bits_read
        test eax, eax
        setne byte[rbp - 56]
fplay_LBB42_262:
        mov eax, dword[rbp - 44]
        mov edx, dword[rbp - 144]
        cmp edx, eax
        setne cl
        add eax, eax
        cmp edx, eax
        setne dl
        cmp r14d, 1
        setne al
        test cl, dl
        jne fplay_LBB42_121
        and al, byte[rbp - 56]
        jne fplay_LBB42_121
        xor ecx, ecx
        mov al, byte[rbp - 304]
        mov cl, al
        shl ecx, 6
        add ecx, 960
        mov r13, r14
        cmp r13d, 2
        setae al
        or al, byte[rbp - 56]
        movzx eax, al
        inc eax
        mov qword[rbp - 256], rax
        mov r14d, dword[rbp - 144]
        mov eax, r14d
        xor edx, edx
        div dword[rbp - 44]
        imul eax, ecx
        mov dword[rbp - 208], eax
        mov rdx, qword[rbp - 80]
        mov dword[aac_config_size], edx
        lea rdi, [aac_config]
        mov rsi, qword[rbp - 312]
        call memcpy
        mov dword[rbp - 96], 256
        push 16
        pop rax
        mov dword[rbp - 68], eax
        mov dword[rbp - 148], r14d
        mov dword[rbp - 316], r13d
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jmp fplay_LBB42_121
fplay_LBB42_265:
        xor eax, eax
fplay_LBB42_266:
        add rsp, 1848
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fplay_LBB42_267:
        mov rax, qword[rbp - 120]
        mov qword[rbp - 432], rax
        mov rax, qword[rbp - 80]
        mov dword[rbp - 204], eax
        jmp fplay_LBB42_272
fplay_LBB42_268:
        mov rax, qword[rbp - 80]
        lea edx, [rax + 7]
        shr edx, 3
        lea rdi, [avc_sync]
        mov esi, 255
        call memset
fplay_LBB42_269:
        push 7
        pop rax
        mov dword[rbp - 52], eax
        mov eax, dword[rbp - 172]
        mov dword[rbp - 176], eax
        mov rax, qword[rbp - 120]
        jmp fplay_LBB42_274
fplay_LBB42_270:
        mov rax, qword[rbp - 80]
        mov dword[rbp - 136], eax
fplay_LBB42_271:
        mov qword[rbp - 120], 0
fplay_LBB42_272:
        mov rax, qword[rbp - 120]
        cmp dword[rbp - 60], 0
        mov ecx, dword[rbp - 176]
        cmovne ecx, dword[rbp - 172]
        mov dword[rbp - 176], ecx
fplay_LBB42_273:
        mov rcx, qword[rbp - 432]
        mov qword[rbp - 120], rcx
        mov ecx, dword[rbp - 204]
        mov qword[rbp - 80], rcx
fplay_LBB42_274:
        mov ecx, dword[rbp - 472]
        mov dword[movie], ecx
        mov ecx, dword[rbp - 176]
        mov dword[movie+4], ecx
        mov ecx, dword[rbp - 468]
        mov dword[movie+8], ecx
        mov rcx, qword[rbp - 352]
        mov dword[movie+12], ecx
        mov rcx, qword[rbp - 448]
        mov dword[movie+16], ecx
        mov ecx, dword[rbp - 180]
        mov dword[movie+20], ecx
        mov ecx, dword[rbp - 324]
        mov dword[movie+24], ecx
        mov ecx, dword[rbp - 52]
        mov dword[movie+28], ecx
        mov ecx, dword[rbp - 216]
        mov dword[movie+32], ecx
        mov ecx, dword[rbp - 152]
        mov dword[movie+36], ecx
        mov ecx, dword[rbp - 212]
        mov dword[movie+40], ecx
        mov rcx, qword[rbp - 80]
        mov dword[movie+44], ecx
        mov rcx, qword[rbp - 120]
        mov qword[movie+48], rcx
        mov rcx, qword[rbp - 544]
        mov qword[movie+56], rcx
        mov ecx, dword[rbp - 464]
        mov dword[movie+64], ecx
        mov ecx, dword[rbp - 148]
        mov dword[movie+68], ecx
        mov rcx, qword[rbp - 256]
        mov dword[movie+72], ecx
        mov ecx, dword[rbp - 68]
        mov dword[movie+76], ecx
        mov ecx, dword[rbp - 124]
        mov dword[movie+80], ecx
        mov ecx, dword[rbp - 136]
        mov dword[movie+84], ecx
        mov ecx, dword[rbp - 96]
        mov dword[movie+88], ecx
        mov ecx, dword[rbp - 320]
        mov dword[movie+92], ecx
        mov ecx, dword[rbp - 208]
        mov dword[movie+96], ecx
        mov ecx, dword[rbp - 316]
        mov dword[movie+100], ecx
        mov rcx, qword[rbp - 248]
        mov qword[movie+104], rcx
        movaps xmm0, dqword[rbp - 784]
        movups dqword[movie+112], xmm0
        mov rcx, qword[rbp - 440]
        mov qword[movie+128], rcx
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 344]
        mov qword[rcx], rdx
        mov rdx, qword[rbp - 336]
        mov qword[rcx + 8], rdx
        mov qword[rcx + 16], rax
        mov eax, dword[rbp - 48]
        mov dword[rcx + 24], eax
        mov eax, dword[rbp - 172]
        mov dword[rcx + 28], eax
        push 1
        pop rax
        jmp fplay_LBB42_266
fplay_LBB42_275:
        mov rax, qword[rbp - 192]
        imul rax, qword[rbp - 248]
        xor edx, edx
        div qword[rbp - 304]
        mov rcx, qword[rbp - 80]
        mov dword[rbp - 136], ecx
        jmp fplay_LBB42_273
mov_apply_edit:
        test edx, edx
        je fplay_LBB43_8
        mov rcx, qword[rsi]
        test rcx, rcx
        je fplay_LBB43_10
        mov eax, dword[rsi + 28]
        imul rcx, rax
        mov esi, dword[rdi + 804]
        mov rax, rcx
        xor edx, edx
        div rsi
        cmp rcx, rsi
        setae dl
        mov rcx, qword[movie+48]
        cmp rax, rcx
        setb sil
        and sil, dl
        cmp sil, 1
        jne fplay_LBB43_4
        mov qword[movie+48], rax
        mov rcx, rax
fplay_LBB43_4:
        push rbp
        mov rbp, rsp
        mov eax, dword[movie+44]
        mov rdx, qword[movie+56]
fplay_LBB43_5:
        cmp rax, 2
        jb fplay_LBB43_11
        lea esi, [rax - 1]
        shl rsi, 4
        mov esi, dword[rdx + rsi + 12]
        cmp rcx, rsi
        ja fplay_LBB43_11
        dec rax
        mov dword[movie+44], eax
        jmp fplay_LBB43_5
fplay_LBB43_11:
        pop rbp
        ret
fplay_LBB43_8:
        mov r8d, dword[rsi + 28]
        test r8, r8
        je fplay_LBB43_10
        mov ecx, dword[movie+68]
        mov rax, qword[rsi + 8]
        imul rax, rcx
        xor edx, edx
        div r8
        mov qword[movie+112], rax
        imul rcx, qword[rsi]
        mov esi, dword[rdi + 804]
        mov rax, rcx
        xor edx, edx
        div rsi
        mov qword[movie+120], rax
fplay_LBB43_10:
        ret
be32:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
be64:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call be32
        mov r14d, eax
        shl r14, 32
        add rbx, 4
        mov rdi, rbx
        call be32
        mov eax, eax
        or rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
mov_read:
        push rbp
        mov rbp, rsp
        mov rax, rsi
        lea r9d, [r8 + rdx]
        mov rsi, qword[rsi]
        mov rax, qword[rax + 8]
        sub rax, rsi
        cmp rax, r9
        jae fplay_LBB46_2
        xor eax, eax
        pop rbp
        ret
fplay_LBB46_2:
        mov eax, edx
        add rsi, rax
        mov rdx, rcx
        mov ecx, r8d
        pop rbp
        jmp read_at
mov_descriptor:
        mov rcx, qword[rsi]
        cmp rdi, rcx
        je fplay_LBB47_1
        movzx r8d, byte[rdi]
        xor eax, eax
        cmp edx, r8d
        jne fplay_LBB47_2
        push rbp
        mov rbp, rsp
        lea rdx, [rdi + 1]
        xor r8d, r8d
        xor r9d, r9d
fplay_LBB47_5:
        cmp r8d, 4
        je fplay_LBB47_11
        cmp rdx, rcx
        jae fplay_LBB47_11
        movzx r10d, byte[rdx]
        inc rdx
        mov r11d, r9d
        shl r11d, 7
        mov r9d, r10d
        and r9d, 127
        or r9d, r11d
        inc r8
        test r10b, r10b
        js fplay_LBB47_5
        mov eax, r9d
        not rdi
        add rdi, rcx
        sub rdi, r8
        cmp rdi, rax
        jae fplay_LBB47_10
        xor eax, eax
        jmp fplay_LBB47_11
fplay_LBB47_1:
        xor eax, eax
fplay_LBB47_2:
        ret
fplay_LBB47_10:
        add rax, rdx
        mov qword[rsi], rax
        mov rax, rdx
fplay_LBB47_11:
        pop rbp
        ret
aac_bits_read:
        mov edx, dword[rdi + 8]
        mov eax, dword[rdi + 12]
        sub eax, edx
        cmp esi, eax
        jbe fplay_LBB48_2
        push -1
        pop rax
        ret
fplay_LBB48_2:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        xor eax, eax
fplay_LBB48_3:
        sub esi, 1
        jb fplay_LBB48_5
        lea r8d, [rdx + 1]
        mov dword[rdi + 8], r8d
        mov r9d, edx
        shr r9d, 3
        movzx r9d, byte[rcx + r9]
        not dl
        movzx edx, dl
        and edx, 7
        xor r10d, r10d
        bt r9d, edx
        setb r10b
        lea eax, [r10 + 2*rax]
        mov edx, r8d
        jmp fplay_LBB48_3
fplay_LBB48_5:
        pop rbp
        ret
aac_frequency:
        push rbp
        mov rbp, rsp
        push 4
        pop rsi
        call aac_bits_read
        mov ecx, eax
        xor eax, eax
        cmp ecx, 12
        ja fplay_LBB49_2
        mov eax, ecx
        lea rcx, [aac_frequency.rates]
        mov eax, dword[rcx + 4*rax]
fplay_LBB49_2:
        pop rbp
        ret
mov_table_init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, r8d
        mov r14d, ecx
        mov rbx, rdx
        mov r13, rsi
        xor r12d, r12d
        lea rcx, [rbp - 48]
        push 8
        pop r8
        xor edx, edx
        call mov_read
        test eax, eax
        je fplay_LBB50_5
        movd xmm0, dword[rbp - 48]
        movdqa xmm1, xmm0
        psrld xmm1, 16
        por xmm1, xmm0
        movdqa xmm0, xmm1
        psrlw xmm0, 8
        por xmm0, xmm1
        movd eax, xmm0
        test al, al
        jne fplay_LBB50_5
        mov rcx, qword[r13]
        mov rax, qword[r13 + 8]
        sub rax, rcx
        cmp rax, 8
        jb fplay_LBB50_5
        mov esi, dword[rbp - 44]
        bswap esi
        mov edi, esi
        add rax, -8
        mov r8d, r14d
        xor r12d, r12d
        xor edx, edx
        div r8
        cmp rax, rdi
        jb fplay_LBB50_5
        add rcx, 8
        mov eax, r15d
        shl rax, 11
        lea rdx, [mov_caches]
        add rdx, rax
        mov qword[rbx], rcx
        mov dword[rbx + 8], esi
        mov dword[rbx + 12], r14d
        and qword[rbx + 16], 0
        mov qword[rbx + 24], rdx
        xor r12d, r12d
        test esi, esi
        setne r12b
fplay_LBB50_5:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mov_table_at:
        mov ecx, dword[rsi + 8]
        sub ecx, edx
        jbe fplay_LBB51_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edx
        mov rbx, rsi
        mov eax, edx
        sub eax, dword[rsi + 16]
        jb fplay_LBB51_5
        cmp eax, dword[rbx + 20]
        jb fplay_LBB51_7
fplay_LBB51_5:
        mov r8d, dword[rbx + 12]
        mov eax, 2048
        xor edx, edx
        div r8d
        cmp ecx, eax
        cmovae ecx, eax
        mov dword[rbx + 16], r14d
        mov dword[rbx + 20], ecx
        mov esi, r14d
        imul rsi, r8
        add rsi, qword[rbx]
        mov rdx, qword[rbx + 24]
        imul ecx, r8d
        call read_at
        test eax, eax
        je fplay_LBB51_8
        sub r14d, dword[rbx + 16]
        mov eax, r14d
fplay_LBB51_7:
        imul eax, dword[rbx + 12]
        add rax, qword[rbx + 24]
        jmp fplay_LBB51_9
fplay_LBB51_1:
        xor eax, eax
        ret
fplay_LBB51_8:
        and dword[rbx + 20], 0
        xor eax, eax
fplay_LBB51_9:
        pop rbx
        pop r14
        pop rbp
        ret
mov_sample_size:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rcx
        mov eax, dword[rsi + 36]
        test eax, eax
        je fplay_LBB52_1
fplay_LBB52_10:
        mov dword[rbx], eax
        push 1
        pop rax
fplay_LBB52_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
fplay_LBB52_1:
        mov r14d, edx
        mov r15d, dword[rsi + 40]
        cmp r15d, 4
        sete cl
        shr edx, cl
        call mov_table_at
        test rax, rax
        je fplay_LBB52_2
        cmp r15d, 16
        je fplay_LBB52_8
        cmp r15d, 8
        je fplay_LBB52_7
        cmp r15d, 4
        jne fplay_LBB52_9
        mov al, byte[rax]
        mov ecx, eax
        and cl, 15
        shr al, 4
        test r14b, 1
        movzx eax, al
        movzx ecx, cl
        cmove ecx, eax
        movzx eax, cl
        jmp fplay_LBB52_10
fplay_LBB52_2:
        xor eax, eax
        jmp fplay_LBB52_11
fplay_LBB52_7:
        movzx eax, byte[rax]
        jmp fplay_LBB52_10
fplay_LBB52_8:
        movzx eax, word[rax]
        rol ax, 8
        movzx eax, ax
        jmp fplay_LBB52_10
fplay_LBB52_9:
        mov rdi, rax
        call be32
        jmp fplay_LBB52_10
mov_contains:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 800]
        add rdi, 32
        xor r8d, r8d
fplay_LBB53_1:
        cmp rcx, r8
        je fplay_LBB53_5
        cmp rsi, qword[rdi - 8]
        jb fplay_LBB53_4
        mov rax, qword[rdi]
        sub rax, rsi
        setb r9b
        cmp rdx, rax
        seta al
        or al, r9b
        cmp al, 1
        jne fplay_LBB53_5
fplay_LBB53_4:
        inc r8
        add rdi, 24
        jmp fplay_LBB53_1
fplay_LBB53_5:
        xor eax, eax
        cmp r8, rcx
        setb al
        pop rbp
        ret
mp3_view:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rcx, qword[movie+104]
        sub rcx, rdi
        jb fplay_LBB54_7
        mov esi, esi
        cmp rcx, rsi
        jb fplay_LBB54_7
        mov rax, rdi
        mov rdx, rdi
        sub rdx, qword[mp3_cached_at]
        jb fplay_LBB54_5
        add rsi, rdx
        mov edi, dword[mp3_cached_bytes]
        cmp rsi, rdi
        jbe fplay_LBB54_4
fplay_LBB54_5:
        mov edx, 16384
        cmp rcx, rdx
        cmovb rdx, rcx
        mov dword[mp3_cached_bytes], edx
        mov qword[mp3_cached_at], rax
        mov edi, dword[fd]
        lea rbx, [mp3_cache]
        mov rsi, rax
        mov rcx, rbx
        call read_audio_units
        test eax, eax
        jne fplay_LBB54_8
        and dword[mp3_cached_bytes], 0
fplay_LBB54_7:
        xor ebx, ebx
fplay_LBB54_8:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
fplay_LBB54_4:
        lea rbx, [mp3_cache]
        add rbx, rdx
        jmp fplay_LBB54_8
read_audio_units:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rcx
        mov r15d, edx
        mov dword[rbp - 48], edi
        mov rax, qword[movie+104]
        sub rax, rsi
        setb cl
        mov edx, edx
        cmp rax, rdx
        setb al
        or al, cl
        je fplay_LBB55_2
fplay_LBB55_1:
        mov dword[rbp - 44], 0
        jmp fplay_LBB55_13
fplay_LBB55_2:
        mov r10, rsi
        mov eax, dword[movie+84]
        xor edx, edx
        mov rcx, qword[movie+128]
fplay_LBB55_3:
        lea esi, [rdx + 1]
        cmp esi, eax
        jae fplay_LBB55_4
        lea esi, [rdx + rax]
        shr esi, 1
        imul rdi, rsi, 24
        cmp qword[rcx + rdi + 8], r10
        jbe fplay_LBB55_11
        mov eax, esi
        mov esi, edx
fplay_LBB55_11:
        mov edx, esi
        jmp fplay_LBB55_3
fplay_LBB55_4:
        mov edx, edx
        imul rbx, rdx, 24
        add rbx, 16
fplay_LBB55_5:
        test r15d, r15d
        je fplay_LBB55_12
        mov eax, dword[movie+84]
        cmp rdx, rax
        jae fplay_LBB55_12
        mov rcx, qword[movie+128]
        mov rsi, r10
        sub rsi, qword[rcx + rbx - 8]
        mov r12d, dword[movie+80]
        imul rsi, r12
        mov eax, dword[rcx + rbx]
        cmp rsi, rax
        jae fplay_LBB55_1
        inc rdx
        mov qword[rbp - 56], rdx
        sub eax, esi
        mov dword[rbp - 44], 0
        xor edx, edx
        div r12d
        mov r13d, eax
        cmp r15d, eax
        cmovb r13d, r15d
        imul r12d, r13d
        add rsi, qword[rcx + rbx - 16]
        mov edi, dword[rbp - 48]
        mov rdx, r14
        mov ecx, r12d
        mov qword[rbp - 64], r10
        call read_at
        mov rdx, qword[rbp - 56]
        mov r10, qword[rbp - 64]
        sub r15d, r13d
        add r10, r13
        add r14, r12
        add rbx, 24
        test eax, eax
        jne fplay_LBB55_5
        jmp fplay_LBB55_13
fplay_LBB55_12:
        xor eax, eax
        test r15d, r15d
        sete al
        mov dword[rbp - 44], eax
fplay_LBB55_13:
        mov eax, dword[rbp - 44]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
aac_restart:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov ebx, edi
        mov rax, qword[aac_heap]
        mov qword[rax], 2097136
        and qword[rax + 8], 0
        call NeAACDecOpen
        and qword[aac_pcm], 0
        mov qword[aac_handle], rax
        mov dword[aac_next], ebx
        xor ebx, ebx
        test rax, rax
        je fplay_LBB56_5
        mov rdi, rax
        call NeAACDecGetCurrentConfiguration
        mov byte[rax + 19], 1
        mov rdi, qword[aac_handle]
        mov edx, dword[aac_config_size]
        lea rsi, [aac_config]
        lea rcx, [rbp - 24]
        lea r8, [rbp - 9]
        call NeAACDecInit2
        test al, al
        jne fplay_LBB56_5
        mov eax, dword[movie+68]
        cmp qword[rbp - 24], rax
        jne fplay_LBB56_5
        movzx eax, byte[rbp - 9]
        cmp dword[movie+100], eax
        jne fplay_LBB56_5
        mov rdi, qword[aac_handle]
        push 1
        pop rsi
        call NeAACDecPostSeekReset
        push 1
        pop rbx
fplay_LBB56_5:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        mov edi, esi
        imul rdi, rdi, 640
        lea r9, [frame]
fplay_LBB57_1:
        mov r10, rax
        cmp esi, ecx
        jae fplay_LBB57_5
        jmp fplay_LBB57_2
fplay_LBB57_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
fplay_LBB57_2:
        cmp r10, rdx
        jb fplay_LBB57_4
        inc esi
        add rdi, 640
        jmp fplay_LBB57_1
fplay_LBB57_5:
        pop rbp
        ret
release_fullscreen:
        cmp dword[full_width], 0
        je fplay_LBB58_2
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        pop rbp
fplay_LBB58_2:
        and dword[full_height], 0
        and dword[full_width], 0
        ret
audio_seek:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call audio_stop
        cmp dword[movie+84], 0
        je fplay_LBB59_9
        mov eax, dword[movie+8]
        test rax, rax
        je fplay_LBB59_3
        mov ecx, ebx
        imul rax, rcx
        jmp fplay_LBB59_4
fplay_LBB59_3:
        mov rax, qword[movie+56]
        mov ecx, ebx
        shl rcx, 4
        mov eax, dword[rax + rcx + 12]
fplay_LBB59_4:
        imul rax, rax, 48000
        mov esi, dword[movie+4]
        xor edx, edx
        div rsi
        mov qword[audio_next], rax
        mov qword[audio_base], rax
        mov rcx, qword[movie+104]
        mov eax, dword[movie+88]
        cmp eax, 256
        je fplay_LBB59_7
        cmp eax, 85
        jne fplay_LBB59_8
        mov eax, dword[mp3_count]
        mov ecx, dword[mp3_samples]
        imul rcx, rax
        and dword[mp3_next], 0
        mov byte[mp3_decoder+6152], 0
        jmp fplay_LBB59_8
fplay_LBB59_7:
        and qword[aac_pcm], 0
        or dword[aac_next], -1
fplay_LBB59_8:
        xor eax, eax
        sub rcx, qword[movie+112]
        cmovb rcx, rax
        mov rdx, qword[movie+120]
        cmp rcx, rdx
        mov rax, rdx
        cmovb rax, rcx
        test rdx, rdx
        cmove rax, rcx
        mov ecx, dword[movie+68]
        xor edx, edx
        div rcx
        imul rdi, rax, 48000
        imul rax, rdx, 48000
        xor edx, edx
        div rcx
        mov rcx, rax
        add rcx, rdi
        imul rax, qword[movie+48], 48000
        xor edx, edx
        div rsi
        cmp rcx, rax
        cmovae rcx, rax
        mov qword[audio_limit], rcx
        mov byte[audio_failed], 0
fplay_LBB59_9:
        add rsp, 8
        pop rbx
        pop rbp
        ret
audio_stop:
        push rbp
        mov rbp, rsp
        cmp dword[movie+84], 0
        je fplay_LBB60_1
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
fplay_LBB60_1:
        pop rbp
        ret
blit_art:
        push rbp
        mov rbp, rsp
        mov r9d, edx
        mov esi, esi
        mov eax, ecx
        mov ecx, r8d
        lea rdx, [4*rax]
        imul r8, r9, 2560
        lea r8, [r8 + 4*rsi]
        lea rsi, [frame]
        add rsi, r8
        xor r8d, r8d
fplay_LBB61_1:
        cmp r8, rcx
        je fplay_LBB61_6
        xor r9d, r9d
fplay_LBB61_3:
        cmp rax, r9
        je fplay_LBB61_4
        mov r10d, dword[rdi + 4*r9]
        mov dword[rsi + 4*r9], r10d
        inc r9
        jmp fplay_LBB61_3
fplay_LBB61_4:
        inc r8
        add rdi, rdx
        add rsi, 2560
        jmp fplay_LBB61_1
fplay_LBB61_6:
        pop rbp
        ret
position_on_track:
        push rbp
        mov rbp, rsp
        cmp edi, 8
        jge fplay_LBB62_1
        xor eax, eax
        pop rbp
        ret
fplay_LBB62_1:
        add edi, -8
        mov eax, 623
        cmp edi, eax
        cmovae edi, eax
        mov ecx, dword[movie+44]
        dec ecx
        mov eax, dword[movie+8]
        test rax, rax
        je fplay_LBB62_3
        mov ecx, ecx
        imul rax, rcx
        jmp fplay_LBB62_4
fplay_LBB62_3:
        mov rax, qword[movie+56]
        mov ecx, ecx
        shl rcx, 4
        mov eax, dword[rax + rcx + 12]
fplay_LBB62_4:
        imul rax, rdi
        mov ecx, 623
        xor edx, edx
        div rcx
        mov rdi, rax
        pop rbp
        jmp time_frame
source_samples:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, dword[movie+68]
        mov edi, 48000
        xor edx, edx
        div rdi
        mov rsi, rax
        imul rsi, rcx
        add rsi, qword[movie+112]
        imul rcx, rdx
        mov rax, rcx
        xor edx, edx
        div rdi
        add rax, rsi
        pop rbp
        ret
render_rows:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14d, r9d
        mov qword[rbp - 64], r8
        mov r12d, ecx
        mov ecx, edx
        mov r15, rsi
        mov r8d, dword[movie+16]
        mov eax, r8d
        imul eax, edx
        mov esi, dword[movie+12]
        xor edx, edx
        div esi
        mov dword[rbp - 52], ecx
        mov r11d, eax
        cmp eax, r12d
        jbe fplay_LBB64_2
        imul esi, r12d
        mov eax, esi
        xor edx, edx
        div r8d
        mov ecx, eax
        mov r11d, r12d
fplay_LBB64_2:
        cmp ecx, 1
        adc ecx, 0
        cmp dword[movie+28], 1
        jne fplay_LBB64_3
        mov r10d, dword[movie+24]
        jmp fplay_LBB64_5
fplay_LBB64_3:
        push 1
        pop r10
fplay_LBB64_5:
        mov r8d, dword[rdi + 16]
        lea r13, [4*rcx]
        xor esi, esi
        xor r9d, r9d
fplay_LBB64_6:
        cmp r13, r9
        je fplay_LBB64_7
        mov eax, esi
        xor edx, edx
        div ecx
        imul eax, r10d
        lea rdx, [source_columns]
        mov dword[r9 + rdx], eax
        add r9, 4
        add esi, r8d
        jmp fplay_LBB64_6
fplay_LBB64_7:
        mov qword[rbp - 96], rdi
        cmp r11d, 1
        adc r11d, 0
        mov eax, dword[rbp - 52]
        mov ebx, eax
        sub ebx, ecx
        shr ebx, 1
        mov dword[rbp - 56], r11d
        sub r12d, r11d
        shr r12d, 1
        mov edx, r14d
        imul edx, eax
        shl rdx, 2
        mov qword[rbp - 72], 0
        mov rdi, r15
        xor esi, esi
        call memset
        mov rax, qword[rbp - 64]
        sub eax, r12d
        mov qword[rbp - 64], rax
        mov rax, qword[avc+4672]
        mov qword[rbp - 80], rax
        mov eax, r14d
        mov qword[rbp - 112], rax
        lea rax, [r15 + 4*rbx]
        mov qword[rbp - 88], rax
        xor ecx, ecx
        lea r8, [source_columns]
fplay_LBB64_8:
        cmp rcx, qword[rbp - 112]
        je fplay_LBB64_38
        mov rax, qword[rbp - 64]
        mov qword[rbp - 120], rcx
        add eax, ecx
        cmp eax, dword[rbp - 56]
        jae fplay_LBB64_36
        mov ecx, dword[rbp - 72]
        mov rdx, qword[rbp - 88]
        lea r12, [rdx + 4*rcx]
        mov rsi, qword[rbp - 96]
        mov ecx, dword[rsi + 20]
        imul eax, ecx
        xor edx, edx
        div dword[rbp - 56]
        mov rdx, qword[rsi + 8]
        test rdx, rdx
        je fplay_LBB64_14
        mov ecx, dword[rsi + 16]
        imul ecx, eax
        lea rax, [rdx + 4*rcx]
        xor ecx, ecx
fplay_LBB64_12:
        cmp r13, rcx
        je fplay_LBB64_36
        mov edx, dword[rcx + r8]
        mov edx, dword[rax + 4*rdx]
        mov dword[r12 + rcx], edx
        add rcx, 4
        jmp fplay_LBB64_12
fplay_LBB64_14:
        mov edx, dword[movie+28]
        cmp edx, 7
        je fplay_LBB64_22
        cmp edx, 1
        jne fplay_LBB64_25
        mov edx, eax
        not edx
        add ecx, edx
        cmp dword[movie+36], 0
        cmovne ecx, eax
        imul ecx, dword[movie+20]
        add rcx, qword[rsi]
        xor eax, eax
fplay_LBB64_17:
        cmp r13, rax
        je fplay_LBB64_36
        mov edx, dword[rax + r8]
        add rdx, rcx
        cmp dword[movie+40], 0
        je fplay_LBB64_20
        xor esi, esi
        cmp dword[movie+24], 4
        sete sil
        movzx edi, word[rdx + rsi + 1]
        rol di, 8
        movzx edi, di
        movzx edx, byte[rdx + rsi]
        shl edx, 16
        or edx, edi
        jmp fplay_LBB64_21
fplay_LBB64_20:
        movzx esi, word[rdx]
        movzx edx, byte[rdx + 2]
        shl edx, 16
        or edx, esi
fplay_LBB64_21:
        mov dword[r12 + rax], edx
        add rax, 4
        jmp fplay_LBB64_17
fplay_LBB64_22:
        mov ecx, dword[avc+4716]
        add ecx, eax
        mov eax, dword[avc+4704]
        mov ebx, dword[avc+4708]
        imul ebx, eax
        mov edx, ecx
        imul edx, eax
        mov r15d, dword[avc+4712]
        mov r9, r15
        mov rsi, qword[rbp - 80]
        add r9, rsi
        add r9, rdx
        mov qword[rbp - 48], r9
        shr ecx, 1
        shr eax, 1
        imul eax, ecx
        shr r15d, 1
        add r15, rbx
        add r15, rsi
        add r15, rax
        shr ebx, 2
        add rbx, r15
        xor r14d, r14d
fplay_LBB64_23:
        cmp r13, r14
        je fplay_LBB64_36
        mov eax, dword[r14 + r8]
        mov rcx, qword[rbp - 48]
        movzx edi, byte[rcx + rax]
        shr eax, 1
        movzx esi, byte[r15 + rax]
        movzx edx, byte[rbx + rax]
        call yuv_rgb
        lea r8, [source_columns]
        mov dword[r12 + r14], eax
        add r14, 4
        jmp fplay_LBB64_23
fplay_LBB64_25:
        mov r15, qword[rsi]
        mov ecx, dword[movie+20]
        mov esi, ecx
        imul esi, eax
        add rsi, r15
        mov qword[rbp - 48], rsi
        mov esi, edx
        and esi, -2
        cmp esi, 2
        jne fplay_LBB64_29
        xor eax, eax
        xor r14d, r14d
        cmp edx, 3
        setne al
        mov qword[rbp - 104], rax
        sete r14b
        mov r15, r14
        xor r15, 3
        xor ebx, ebx
fplay_LBB64_27:
        cmp r13, rbx
        je fplay_LBB64_36
        mov eax, dword[rbx + r8]
        add eax, eax
        mov ecx, eax
        and ecx, -4
        add rcx, qword[rbp - 48]
        and eax, 2
        or eax, r14d
        movzx edi, byte[rax + rcx]
        mov rax, qword[rbp - 104]
        movzx esi, byte[rax + rcx]
        movzx edx, byte[r15 + rcx]
        call yuv_rgb
        lea r8, [source_columns]
        mov dword[r12 + rbx], eax
        add rbx, 4
        jmp fplay_LBB64_27
fplay_LBB64_29:
        mov esi, dword[movie+16]
        imul esi, ecx
        add r15, rsi
        shr eax, 1
        cmp edx, 6
        jne fplay_LBB64_33
        imul ecx, eax
        add r15, rcx
        xor ebx, ebx
fplay_LBB64_31:
        cmp r13, rbx
        je fplay_LBB64_36
        mov eax, dword[rbx + r8]
        mov ecx, eax
        and ecx, -2
        mov rdx, qword[rbp - 48]
        movzx edi, byte[rdx + rax]
        movzx esi, byte[r15 + rcx]
        or rax, 1
        movzx edx, byte[r15 + rax]
        call yuv_rgb
        lea r8, [source_columns]
        mov dword[r12 + rbx], eax
        add rbx, 4
        jmp fplay_LBB64_31
fplay_LBB64_33:
        shr ecx, 1
        imul ecx, eax
        add r15, rcx
        shr esi, 2
        add rsi, r15
        cmp edx, 5
        mov rbx, r15
        cmove rbx, rsi
        cmove rsi, r15
        xor r14d, r14d
        mov r15, rsi
fplay_LBB64_34:
        cmp r13, r14
        je fplay_LBB64_36
        mov eax, dword[r14 + r8]
        mov rcx, qword[rbp - 48]
        movzx edi, byte[rcx + rax]
        shr eax, 1
        movzx esi, byte[rbx + rax]
        movzx edx, byte[r15 + rax]
        call yuv_rgb
        lea r8, [source_columns]
        mov dword[r12 + r14], eax
        add r14, 4
        jmp fplay_LBB64_34
fplay_LBB64_36:
        mov rcx, qword[rbp - 120]
        inc rcx
        mov rax, qword[rbp - 72]
        add eax, dword[rbp - 52]
        mov qword[rbp - 72], rax
        jmp fplay_LBB64_8
fplay_LBB64_38:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avc_decode_nal:
        xor eax, eax
        test esi, esi
        je fplay_LBB65_21
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12, rdi
        test byte[rdi], 31
        je fplay_LBB65_20
        mov r15d, edx
        mov r14d, esi
        push 4
        pop rbx
        lea r13, [avc]
fplay_LBB65_3:
        dec ebx
        je fplay_LBB65_13
        mov rdi, r13
        mov rsi, r12
        mov edx, r14d
        mov ecx, r15d
        lea r8, [rbp - 56]
        call h264bsdDecode
        test eax, eax
        je fplay_LBB65_18
        cmp eax, 1
        je fplay_LBB65_15
        cmp eax, 2
        jne fplay_LBB65_13
        mov rdi, r13
        call h264bsdPicWidth
        shl eax, 4
        mov dword[avc+4704], eax
        mov rdi, r13
        call h264bsdPicHeight
        shl eax, 4
        mov dword[avc+4708], eax
        mov rdi, r13
        lea rsi, [rbp - 52]
        lea rdx, [avc+4712]
        lea rcx, [rbp - 48]
        lea r8, [avc+4716]
        lea r9, [rbp - 44]
        call h264bsdCroppingParams
        cmp dword[rbp - 52], 0
        je fplay_LBB65_9
        mov eax, dword[rbp - 48]
        jmp fplay_LBB65_10
fplay_LBB65_15:
        mov rdi, r13
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 52]
        lea rcx, [rbp - 44]
        call h264bsdNextOutputPicture
        test rax, rax
        je fplay_LBB65_13
        cmp dword[rbp - 48], r15d
        jne fplay_LBB65_13
        mov qword[avc+4672], rax
        jmp fplay_LBB65_18
fplay_LBB65_9:
        mov eax, dword[avc+4704]
        mov ecx, dword[avc+4708]
        mov dword[rbp - 44], ecx
fplay_LBB65_10:
        cmp eax, dword[movie+12]
        jne fplay_LBB65_13
        mov ecx, dword[rbp - 44]
        cmp ecx, dword[movie+16]
        jne fplay_LBB65_13
        add eax, dword[avc+4712]
        cmp eax, dword[avc+4704]
        ja fplay_LBB65_13
        add ecx, dword[avc+4716]
        cmp ecx, dword[avc+4708]
        ja fplay_LBB65_13
fplay_LBB65_18:
        mov ecx, dword[rbp - 56]
        test ecx, ecx
        je fplay_LBB65_3
        xor eax, eax
        cmp ecx, r14d
        sete al
        jmp fplay_LBB65_20
fplay_LBB65_13:
        xor eax, eax
fplay_LBB65_20:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
fplay_LBB65_21:
        ret
yuv_rgb:
        push rbp
        mov rbp, rsp
        imul edi, edi, 298
        add esi, -128
        add edx, -128
        imul eax, edx, 409
        lea ecx, [rdi + rax]
        add ecx, -4640
        sar ecx, 8
        xor r8d, r8d
        test ecx, ecx
        cmovle ecx, r8d
        mov r9d, 255
        cmp ecx, r9d
        cmovge ecx, r9d
        imul eax, esi, -100
        imul edx, edx, -208
        add eax, edi
        add eax, -4640
        add eax, edx
        sar eax, 8
        test eax, eax
        cmovle eax, r8d
        cmp eax, r9d
        cmovge eax, r9d
        imul edx, esi, 516
        add edx, edi
        add edx, -4640
        sar edx, 8
        test edx, edx
        cmovle edx, r8d
        cmp edx, r9d
        cmovge edx, r9d
        shl ecx, 16
        or ecx, edx
        shl eax, 8
        or eax, ecx
        pop rbp
        ret
fplay_L_str:
        db 79,112,101,110,32,97,110,32,65,86,73,32,111,114,32,77,79,86,32,102,105,108,101,32,32,124,32,32,79,32,111,114,32,70,50,0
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
fplay_L_str_1:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,105,115,32,102,105,108,101,46,0
fplay_L_str_2:
        db 85,110,115,117,112,112,111,114,116,101,100,32,111,114,32,100,97,109,97,103,101,100,32,65,86,73,46,32,85,115,101,32,77,74,80,69,71,44,32,82,71,66,32,111,114,32,89,85,86,32,118,105,100,101,111,46,0
fplay_L_str_3:
        db 85,110,115,117,112,112,111,114,116,101,100,32,111,114,32,100,97,109,97,103,101,100,32,77,79,86,47,77,80,52,46,32,85,115,101,32,72,46,50,54,52,32,66,97,115,101,108,105,110,101,44,32,74,80,69,71,44,32,82,71,66,32,111,114,32,50,118,117,121,46,0
        align 16
aac_frequency.rates:
        dd 96000
        dd 88200
        dd 64000
        dd 48000
        dd 44100
        dd 32000
        dd 24000
        dd 22050
        dd 16000
        dd 12000
        dd 11025
        dd 8000
        dd 7350
fplay_L_str_4:
        db 70,112,108,97,121,32,86,105,100,101,111,0
fplay_L_str_5:
        db 83,112,97,99,101,32,112,97,117,115,101,115,32,32,124,32,32,76,101,102,116,32,47,32,82,105,103,104,116,32,115,101,101,107,32,32,124,32,32,69,110,116,101,114,32,102,117,108,108,115,99,114,101,101,110,0
fplay_L_str_6:
        db 67,111,100,101,32,102,114,111,109,32,70,65,65,68,50,32,105,115,32,99,111,112,121,114,105,103,104,116,32,40,99,41,32,78,101,114,111,32,65,71,44,32,119,119,119,46,110,101,114,111,46,99,111,109,0
fplay_L_str_7:
        db 79,112,101,110,0
        align 16
aac_set_mix.weights:
        db 8 dup 0
        dd 724
        dd 724
        dd 1024
        dd 0
        dd 0
        dd 1024
        dd 724
        dd 0
        dd 0
        dd 724
        dd 724
        dd 0
        dd 0
        dd 724
        dd 512
        dd 512
        db 8 dup 0
fplay_L_str_8:
        db 67,111,117,108,100,32,110,111,116,32,100,101,99,111,100,101,32,116,104,105,115,32,118,105,100,101,111,32,102,114,97,109,101,46,0
virtual at fplay_bss
        align 8
mp3dec_decode_frame.scratch:
        rb 16256
        align 8
aac_heap:
        rb 8
        align 8
avc:
        rb 4728
        align 4
fd:
        rb 4
        align 4
volume:
        rb 4
        align 8
notice:
        rb 8
        align 4
playing:
        rb 4
        align 4
dragging:
        rb 1
        align 4
full_width:
        rb 4
        align 4
space_held:
        rb 1
        align 4
mute_held:
        rb 1
        align 4
mute:
        rb 4
        align 4
enter_held:
        rb 1
        align 4
middle_held:
        rb 4
        align 8
anchor_time:
        rb 8
        align 4
anchor:
        rb 4
        align 8
movie:
        rb 136
        align 4
current:
        rb 4
        align 16
filename:
        rb 77
        align 16
mov_caches:
        rb 8192
        align 16
avc_config:
        rb 32768
        align 4
avc_config_size:
        rb 4
        align 4
avc_nal_bytes:
        rb 4
        align 4
aac_config_size:
        rb 4
        align 16
aac_config:
        rb 64
        align 16
avc_sync:
        rb 16384
        align 4
mp3_cached_bytes:
        rb 4
        align 4
mp3_samples:
        rb 4
        align 4
mp3_count:
        rb 4
        align 8
mp3_index:
        rb 8
        align 8
media_bytes:
        rb 8
        align 8
mp3_cached_at:
        rb 8
        align 16
mp3_cache:
        rb 16384
        align 8
aac_handle:
        rb 8
        align 4
aac_next:
        rb 4
        align 8
aac_pcm:
        rb 8
        align 4
full_height:
        rb 4
        align 8
audio_next:
        rb 8
        align 8
audio_base:
        rb 8
        align 8
audio_limit:
        rb 8
        align 4
audio_failed:
        rb 1
        align 4
mp3_next:
        rb 4
        align 4
mp3_decoder:
        rb 6668
        align 4
drag_resume:
        rb 4
        align 16
audio_input:
        rb 8192
        align 16
audio_output:
        rb 3840
        align 16
mp3_decoded:
        rb 4608
        align 4
aac_decoded_channels:
        rb 4
        align 16
aac_mix:
        rb 64
        align 4
aac_mix_scale:
        rb 4
        align 16
aac_packet:
        rb 8192
        align 16
stripe:
        rb 131072
        align 16
source_columns:
        rb 16384
        align 4
sample:
        dd 0
        align 4
hashA:
        dd 0
        align 4
hashB:
        dd 0
        align 4
hashC:
        dd 0
        align 4
hashD:
        dd 0
end virtual
