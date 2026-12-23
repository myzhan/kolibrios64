; Generated native x86-64 assembly.
mp3dec_init:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 6152], 0
        pop rbp
        ret
        align 4
minimp3_library_LCPI1_0:
        dd 0x45000000
minimp3_library_LCPI1_2:
        dd 0x3e638e39
minimp3_library_LCPI1_3:
        dd 0x3faaaaab
minimp3_library_LCPI1_4:
        dd 0x3f800000
minimp3_library_LCPI1_7:
        dd 0x3f3504f3
minimp3_library_LCPI1_8:
        dd 0x3e4bafaf
minimp3_library_LCPI1_9:
        dd 0x3ec3ef15
minimp3_library_LCPI1_10:
        dd 0x3f0281f7
minimp3_library_LCPI1_11:
        dd 0x3f0a8bd4
minimp3_library_LCPI1_12:
        dd 0x3f19f1bd
minimp3_library_LCPI1_13:
        dd 0x3f6664d7
minimp3_library_LCPI1_14:
        dd 0x3fa73d75
minimp3_library_LCPI1_15:
        dd 0x402406cf
        align 16
minimp3_library_LCPI1_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
minimp3_library_LCPI1_5:
        dd 0x43800000
        dd 0x41800000
minimp3_library_LCPI1_6:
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
        jl minimp3_library_LBB1_2
        cmp byte[rdi + 6152], -1
        je minimp3_library_LBB1_29
minimp3_library_LBB1_2:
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
minimp3_library_LBB1_3:
        cmp rbx, qword[rbp - 144]
        je minimp3_library_LBB1_28
        mov rdi, r12
        call hdr_valid
        test eax, eax
        je minimp3_library_LBB1_26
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
minimp3_library_LBB1_6:
        test esi, esi
        jne minimp3_library_LBB1_15
        cmp r13, 2303
        ja minimp3_library_LBB1_15
        cmp dword[rbp - 56], r14d
        jle minimp3_library_LBB1_23
        lea r15, [r12 + r13]
        mov rdi, r12
        mov rsi, r15
        call hdr_compare
        xor esi, esi
        test eax, eax
        je minimp3_library_LBB1_14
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
        jle minimp3_library_LBB1_12
        xor esi, esi
        jmp minimp3_library_LBB1_14
minimp3_library_LBB1_12:
        add eax, r13d
        sub eax, ebx
        add r15, rax
        mov rdi, r12
        mov rsi, r15
        call hdr_compare
        test eax, eax
        mov esi, 0
        je minimp3_library_LBB1_14
        neg ebx
        add rbx, r13
        mov rax, qword[rbp - 64]
        mov dword[rax + 6148], ebx
        mov esi, ebx
        mov eax, r13d
        mov qword[rbp - 80], rax
minimp3_library_LBB1_14:
        inc r13
        add r14d, 2
        jmp minimp3_library_LBB1_6
minimp3_library_LBB1_15:
        test esi, esi
        je minimp3_library_LBB1_23
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 80]
        add eax, ecx
        mov dword[rbp - 120], eax
        cmp eax, dword[rbp - 48]
        jg minimp3_library_LBB1_23
        mov rax, qword[rbp - 168]
        sub rax, qword[rbp - 88]
        mov qword[rbp - 128], rax
        xor r15d, r15d
        xor r13d, r13d
minimp3_library_LBB1_18:
        cmp r15d, -10
        je minimp3_library_LBB1_27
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
        jl minimp3_library_LBB1_22
        add r13d, eax
        movsxd rsi, r13d
        add rsi, r12
        mov rdi, r12
        call hdr_compare
        test eax, eax
        je minimp3_library_LBB1_23
        mov esi, r14d
        dec r15d
        jmp minimp3_library_LBB1_18
minimp3_library_LBB1_22:
        test r15d, r15d
        jne minimp3_library_LBB1_300
minimp3_library_LBB1_23:
        mov rbx, qword[rbp - 88]
        test rbx, rbx
        jne minimp3_library_LBB1_25
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 48]
        je minimp3_library_LBB1_32
minimp3_library_LBB1_25:
        mov rax, qword[rbp - 64]
        and dword[rax + 6148], 0
        mov r13d, dword[rbp - 152]
minimp3_library_LBB1_26:
        inc rbx
        inc r12
        inc r13d
        jmp minimp3_library_LBB1_3
minimp3_library_LBB1_27:
        mov rdi, qword[rbp - 64]
        mov r14, qword[rbp - 160]
        mov rax, qword[rbp - 48]
        mov rbx, qword[rbp - 88]
        mov r12, qword[rbp - 80]
        mov ecx, dword[rbp - 120]
        jmp minimp3_library_LBB1_34
minimp3_library_LBB1_28:
        mov rax, qword[rbp - 48]
        mov ebx, eax
        mov rdi, qword[rbp - 64]
        xor r12d, r12d
        jmp minimp3_library_LBB1_33
minimp3_library_LBB1_29:
        add rdi, 6152
        mov rsi, r14
        call hdr_compare
        mov rdi, qword[rbp - 64]
        test eax, eax
        je minimp3_library_LBB1_2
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
        jne minimp3_library_LBB1_65
        mov r12d, r15d
        mov rdi, qword[rbp - 64]
        jmp minimp3_library_LBB1_36
minimp3_library_LBB1_32:
        xor ebx, ebx
        mov rax, qword[rbp - 48]
        mov r12d, eax
        mov rdi, qword[rbp - 64]
minimp3_library_LBB1_33:
        lea ecx, [rbx + r12]
        mov r14, qword[rbp - 160]
minimp3_library_LBB1_34:
        test r12d, r12d
        je minimp3_library_LBB1_42
        cmp ecx, eax
        jg minimp3_library_LBB1_42
minimp3_library_LBB1_36:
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
        je minimp3_library_LBB1_43
        lea rax, [r12 + 4]
        mov qword[rbp - 192], rax
        and dword[rbp - 184], 0
        lea eax, [8*r15 - 32]
        mov dword[rbp - 180], eax
        movzx r14d, byte[r12 + 1]
        test r14b, 1
        mov qword[rbp - 136], r12
        jne minimp3_library_LBB1_39
        lea rdi, [rbp - 192]
        push 16
        pop rsi
        call get_bits
        mov r12, qword[rbp - 136]
minimp3_library_LBB1_39:
        xor eax, eax
        cmp bl, 1
        jne minimp3_library_LBB1_64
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
        jne minimp3_library_LBB1_44
        mov esi, r13d
        or esi, 8
        lea rdi, [rbp - 192]
        call get_bits
        xor esi, esi
        mov ecx, r13d
        shr eax, cl
        mov qword[rbp - 200], rax
        mov qword[rbp - 48], r13
        jmp minimp3_library_LBB1_45
minimp3_library_LBB1_42:
        mov rax, qword[rbp - 208]
        mov dword[rax], ebx
        jmp minimp3_library_LBB1_63
minimp3_library_LBB1_43:
        mov rdi, r12
        add rsp, 456
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp hdr_frame_samples
minimp3_library_LBB1_44:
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
minimp3_library_LBB1_45:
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
minimp3_library_LBB1_46:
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
        ja minimp3_library_LBB1_62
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
        je minimp3_library_LBB1_52
        mov rdi, r14
        push 2
        pop rsi
        call get_bits
        mov byte[rbx - 16], al
        test al, al
        je minimp3_library_LBB1_62
        mov rdi, r14
        mov esi, r15d
        call get_bits
        mov byte[rbx - 15], al
        mov word[rbx - 9], -249
        cmp byte[rbx - 16], 2
        jne minimp3_library_LBB1_53
        test al, al
        je minimp3_library_LBB1_54
        mov rax, qword[rbp - 128]
        mov qword[rbx - 31], rax
        mov rax, qword[rbp - 136]
        mov al, byte[rax + 1]
        and al, 8
        shr al, 2
        add al, 6
        mov cl, 30
        jmp minimp3_library_LBB1_55
minimp3_library_LBB1_52:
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
        jmp minimp3_library_LBB1_57
minimp3_library_LBB1_53:
        lea r15, [rbp - 192]
        jmp minimp3_library_LBB1_56
minimp3_library_LBB1_54:
        mov byte[rbx - 9], 8
        mov rax, qword[rbp - 88]
        mov qword[rbx - 31], rax
        mov cl, 39
        xor eax, eax
minimp3_library_LBB1_55:
        lea r15, [rbp - 192]
        and r13d, 3855
        mov byte[rbx - 14], al
        mov byte[rbx - 13], cl
minimp3_library_LBB1_56:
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
minimp3_library_LBB1_57:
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
        jne minimp3_library_LBB1_59
        xor eax, eax
        cmp word[rbx - 19], 500
        setae al
        push 1
        pop r12
        mov ecx, dword[rbp - 56]
        lea r14, [rbp - 192]
        jmp minimp3_library_LBB1_60
minimp3_library_LBB1_59:
        lea r14, [rbp - 192]
        mov rdi, r14
        push 1
        pop r12
        mov esi, r12d
        call get_bits
        mov ecx, dword[rbp - 56]
minimp3_library_LBB1_60:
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
        jne minimp3_library_LBB1_46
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
        je minimp3_library_LBB1_68
minimp3_library_LBB1_62:
        mov rax, qword[rbp - 392]
        mov byte[rax], 0
minimp3_library_LBB1_63:
        xor eax, eax
minimp3_library_LBB1_64:
        add rsp, 456
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
minimp3_library_LBB1_65:
        lea eax, [r12 + 4]
        cmp eax, r15d
        mov rdi, qword[rbp - 64]
        jg minimp3_library_LBB1_2
        movsxd rsi, r12d
        add rsi, r14
        mov rdi, r14
        call hdr_compare
        mov rdi, qword[rbp - 64]
        test r12d, r12d
        je minimp3_library_LBB1_2
        test eax, eax
        je minimp3_library_LBB1_2
        jmp minimp3_library_LBB1_36
minimp3_library_LBB1_68:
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
        jl minimp3_library_LBB1_297
        lea rax, [r12 + 2304]
        mov qword[rbp - 360], rax
        lea r14, [L3_decode_scalefactors.g_mod]
        xor esi, esi
        mov rdx, qword[rbp - 136]
        push 1
        pop rbx
        push 3
        pop r15
minimp3_library_LBB1_70:
        mov al, byte[rdx + 1]
        and al, 8
        cmp al, 1
        push 2
        pop rax
        sbb eax, 0
        cmp esi, eax
        jae minimp3_library_LBB1_296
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
minimp3_library_LBB1_72:
        cmp r11, qword[rbp - 216]
        je minimp3_library_LBB1_179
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
        jne minimp3_library_LBB1_80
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
minimp3_library_LBB1_75:
        test esi, esi
        js minimp3_library_LBB1_81
        mov r8d, ebx
        mov r9d, r15d
minimp3_library_LBB1_77:
        test r9d, r9d
        js minimp3_library_LBB1_79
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
        jmp minimp3_library_LBB1_77
minimp3_library_LBB1_79:
        sub esi, r8d
        add ecx, 4
        jmp minimp3_library_LBB1_75
minimp3_library_LBB1_80:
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
        jmp minimp3_library_LBB1_82
minimp3_library_LBB1_81:
        mov eax, ecx
        mov r8, r13
        add r8, rax
        push -16
        pop r14
minimp3_library_LBB1_82:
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
minimp3_library_LBB1_83:
        cmp rcx, 4
        je minimp3_library_LBB1_95
        movzx edx, byte[r8 + rcx]
        test rdx, rdx
        je minimp3_library_LBB1_95
        test r14b, 8
        mov qword[rbp - 56], rdx
        mov qword[rbp - 72], rcx
        jne minimp3_library_LBB1_90
        mov qword[rbp - 48], r13
        movzx r13d, byte[rbp + rcx - 112]
        test r13d, r13d
        je minimp3_library_LBB1_92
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
minimp3_library_LBB1_88:
        cmp rdx, r14
        je minimp3_library_LBB1_91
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
        jmp minimp3_library_LBB1_88
minimp3_library_LBB1_90:
        mov rdi, rbx
        mov rsi, r13
        mov r12, r8
        call memcpy
        jmp minimp3_library_LBB1_93
minimp3_library_LBB1_91:
        mov r8, qword[rbp - 128]
        mov r14d, dword[rbp - 80]
        mov r13, qword[rbp - 48]
        mov rbx, r12
        jmp minimp3_library_LBB1_94
minimp3_library_LBB1_92:
        mov rdi, rbx
        xor esi, esi
        mov r12, r8
        call memset
        mov r13, qword[rbp - 48]
        mov rdi, r13
        xor esi, esi
        mov rdx, qword[rbp - 56]
        call memset
minimp3_library_LBB1_93:
        mov rdx, qword[rbp - 56]
        mov r8, r12
minimp3_library_LBB1_94:
        add r13, rdx
        add rbx, rdx
        mov rcx, qword[rbp - 72]
        inc rcx
        add r14d, r14d
        jmp minimp3_library_LBB1_83
minimp3_library_LBB1_95:
        mov byte[rbx + 2], 0
        and word[rbx], 0
        mov r8, qword[rbp - 144]
        movzx ebx, byte[r8 + 18]
        test rbx, rbx
        je minimp3_library_LBB1_99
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
minimp3_library_LBB1_97:
        cmp rcx, rbx
        jae minimp3_library_LBB1_103
        add byte[rsi + rcx - 2], al
        add byte[rsi + rcx - 1], dl
        add byte[rsi + rcx], dil
        add rcx, 3
        jmp minimp3_library_LBB1_97
minimp3_library_LBB1_99:
        cmp byte[r8 + 28], 0
        mov r12, qword[rbp - 168]
        mov r13d, dword[rbp - 88]
        je minimp3_library_LBB1_103
        xor eax, eax
minimp3_library_LBB1_101:
        cmp rax, 10
        je minimp3_library_LBB1_103
        lea rcx, [L3_decode_scalefactors.g_preamp]
        mov cl, byte[rax + rcx]
        add byte[rbp + rax - 341], cl
        inc rax
        jmp minimp3_library_LBB1_101
minimp3_library_LBB1_103:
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
        movss xmm0, dword[minimp3_library_LCPI1_0]
        call L3_ldexp_q2
        movss dword[rbp - 56], xmm0
        movzx r14d, byte[r14 + 17]
        add r14, rbx
        xor ebx, ebx
minimp3_library_LBB1_104:
        cmp r14, rbx
        je minimp3_library_LBB1_106
        movzx edi, byte[rbp + rbx - 352]
        mov ecx, r13d
        shl edi, cl
        movss xmm0, dword[rbp - 56]
        call L3_ldexp_q2
        lea rax, [mp3dec_decode_frame.scratch]
        movss dword[rax + 4*rbx + 7568], xmm0
        inc rbx
        jmp minimp3_library_LBB1_104
minimp3_library_LBB1_106:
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
        movss xmm3, dword[minimp3_library_LCPI1_4]
        movss xmm4, dword[minimp3_library_LCPI1_2]
        movss xmm5, dword[minimp3_library_LCPI1_3]
minimp3_library_LBB1_107:
        test edi, edi
        jle minimp3_library_LBB1_148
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
        ja minimp3_library_LBB1_124
        mov qword[rbp - 56], r8
minimp3_library_LBB1_110:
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
minimp3_library_LBB1_111:
        mov rdx, r13
        mov r11d, r12d
        shr r11d, 27
        push 5
        pop rax
minimp3_library_LBB1_112:
        mov ecx, r11d
        movsx r9d, word[r14 + 2*rcx]
        test r9d, r9d
        jns minimp3_library_LBB1_114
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
        jmp minimp3_library_LBB1_112
minimp3_library_LBB1_114:
        mov ecx, r9d
        shr ecx, 8
        shl r12d, cl
        add esi, ecx
        xor eax, eax
minimp3_library_LBB1_115:
        cmp eax, 8
        je minimp3_library_LBB1_117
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
        jmp minimp3_library_LBB1_115
minimp3_library_LBB1_117:
        lea r13, [rdx + rax]
minimp3_library_LBB1_118:
        test esi, esi
        js minimp3_library_LBB1_120
        movzx r9d, byte[r10]
        mov ecx, esi
        shl r9d, cl
        inc r10
        or r12d, r9d
        add esi, -8
        jmp minimp3_library_LBB1_118
minimp3_library_LBB1_120:
        dec r8d
        jne minimp3_library_LBB1_111
        inc qword[rbp - 72]
        add qword[rbp - 80], 4
        sub ebx, edi
        mov edi, ebx
        jle minimp3_library_LBB1_123
        lea r13, [rdx + rax]
        mov rcx, qword[rbp - 56]
        test ecx, ecx
        lea ecx, [rcx - 1]
        mov qword[rbp - 56], rcx
        jg minimp3_library_LBB1_110
minimp3_library_LBB1_123:
        add rdx, rax
        mov rax, qword[rbp - 152]
        mov r13, rdx
        jmp minimp3_library_LBB1_107
minimp3_library_LBB1_124:
        lea rax, [L3_huffman.g_linbits]
        movzx eax, byte[rcx + rax]
        push 32
        pop rdx
        sub edx, eax
minimp3_library_LBB1_125:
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
minimp3_library_LBB1_126:
        mov r9d, r12d
        shr r9d, 27
        push 5
        pop rdi
minimp3_library_LBB1_127:
        mov ecx, r9d
        movsx r8d, word[r14 + 2*rcx]
        test r8d, r8d
        jns minimp3_library_LBB1_129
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
        jmp minimp3_library_LBB1_127
minimp3_library_LBB1_129:
        mov ecx, r8d
        shr ecx, 8
        shl r12d, cl
        add esi, ecx
        xor edi, edi
minimp3_library_LBB1_130:
        cmp edi, 2
        je minimp3_library_LBB1_141
        mov ebx, r8d
        and ebx, 15
        cmp ebx, 15
        jne minimp3_library_LBB1_137
        mov r9d, r12d
        mov ecx, eax
        shl r9d, cl
        add esi, eax
minimp3_library_LBB1_133:
        test esi, esi
        js minimp3_library_LBB1_135
        movzx ebx, byte[r10]
        mov ecx, esi
        shl ebx, cl
        inc r10
        or r9d, ebx
        add esi, -8
        jmp minimp3_library_LBB1_133
minimp3_library_LBB1_135:
        mov ecx, edx
        shr r12d, cl
        lea ebx, [r12 + 15]
        cmp ebx, 128
        jg minimp3_library_LBB1_138
        add r12d, 31
        movsxd rcx, r12d
        movss xmm1, dword[r15 + 4*rcx]
        jmp minimp3_library_LBB1_139
minimp3_library_LBB1_137:
        mov ecx, r12d
        shr ecx, 27
        and ecx, -16
        or ecx, ebx
        xor ecx, 16
        movss xmm2, dword[r15 + 4*rcx]
        mulss xmm2, xmm0
        mov r9d, r12d
        jmp minimp3_library_LBB1_140
minimp3_library_LBB1_138:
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
        lea r11, [minimp3_library_LCPI1_5]
        mulss xmm1, dword[r11 + 4*rcx]
minimp3_library_LBB1_139:
        mulss xmm1, xmm0
        mov ecx, r9d
        sar ecx, 31
        or ecx, 1
        cvtsi2ss xmm2, ecx
        mulss xmm2, xmm1
minimp3_library_LBB1_140:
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
        jmp minimp3_library_LBB1_130
minimp3_library_LBB1_141:
        mov r8, qword[rbp - 56]
minimp3_library_LBB1_142:
        test esi, esi
        js minimp3_library_LBB1_144
        movzx edi, byte[r10]
        mov ecx, esi
        shl edi, cl
        inc r10
        or r12d, edi
        add esi, -8
        jmp minimp3_library_LBB1_142
minimp3_library_LBB1_144:
        dec dword[rbp - 48]
        jne minimp3_library_LBB1_126
        inc qword[rbp - 72]
        add qword[rbp - 80], 4
        lea ecx, [r8 - 1]
        mov edi, dword[rbp - 128]
        sub edi, dword[rbp - 88]
        jle minimp3_library_LBB1_147
        test r8d, r8d
        mov r8d, ecx
        jg minimp3_library_LBB1_125
minimp3_library_LBB1_147:
        mov rax, qword[rbp - 152]
        jmp minimp3_library_LBB1_107
minimp3_library_LBB1_148:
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
minimp3_library_LBB1_149:
        mov eax, r12d
        shr eax, 28
        movzx eax, byte[rdi + rax]
        test al, 8
        jne minimp3_library_LBB1_151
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
minimp3_library_LBB1_151:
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
        jg minimp3_library_LBB1_178
        dec edx
        jne minimp3_library_LBB1_155
        mov rdx, qword[rbp - 72]
        movzx edx, byte[rdx]
        cmp edx, 2
        jb minimp3_library_LBB1_178
        inc qword[rbp - 72]
        shr edx, 1
        mov rsi, qword[rbp - 80]
        movss xmm0, dword[rsi]
        add rsi, 4
        mov qword[rbp - 80], rsi
minimp3_library_LBB1_155:
        cmp eax, 128
        jb minimp3_library_LBB1_159
        movaps xmm1, xmm0
        test r12d, r12d
        jns minimp3_library_LBB1_158
        xorps xmm1, dqword[minimp3_library_LCPI1_1]
minimp3_library_LBB1_158:
        movss dword[r13], xmm1
        add r12d, r12d
        inc ecx
minimp3_library_LBB1_159:
        test al, 64
        je minimp3_library_LBB1_163
        movaps xmm1, xmm0
        test r12d, r12d
        jns minimp3_library_LBB1_162
        xorps xmm1, dqword[minimp3_library_LCPI1_1]
minimp3_library_LBB1_162:
        movss dword[r13 + 4], xmm1
        add r12d, r12d
        inc ecx
minimp3_library_LBB1_163:
        dec edx
        jne minimp3_library_LBB1_166
        mov rdx, qword[rbp - 72]
        movzx edx, byte[rdx]
        cmp edx, 2
        jb minimp3_library_LBB1_178
        inc qword[rbp - 72]
        shr edx, 1
        mov rsi, qword[rbp - 80]
        movss xmm0, dword[rsi]
        add rsi, 4
        mov qword[rbp - 80], rsi
minimp3_library_LBB1_166:
        test al, 32
        je minimp3_library_LBB1_170
        movaps xmm1, xmm0
        test r12d, r12d
        jns minimp3_library_LBB1_169
        xorps xmm1, dqword[minimp3_library_LCPI1_1]
minimp3_library_LBB1_169:
        movss dword[r13 + 8], xmm1
        add r12d, r12d
        inc ecx
minimp3_library_LBB1_170:
        test al, 16
        je minimp3_library_LBB1_174
        movaps xmm1, xmm0
        test r12d, r12d
        jns minimp3_library_LBB1_173
        xorps xmm1, dqword[minimp3_library_LCPI1_1]
minimp3_library_LBB1_173:
        movss dword[r13 + 12], xmm1
        add r12d, r12d
        inc ecx
minimp3_library_LBB1_174:
        mov esi, ecx
minimp3_library_LBB1_175:
        test esi, esi
        js minimp3_library_LBB1_177
        movzx eax, byte[r10]
        mov ecx, esi
        shl eax, cl
        inc r10
        or r12d, eax
        add esi, -8
        jmp minimp3_library_LBB1_175
minimp3_library_LBB1_177:
        add r13, 16
        jmp minimp3_library_LBB1_149
minimp3_library_LBB1_178:
        mov dword[mp3dec_decode_frame.scratch+8], r11d
        mov r11, qword[rbp - 168]
        inc r11
        push 1
        pop rbx
        push 3
        pop r15
        jmp minimp3_library_LBB1_72
minimp3_library_LBB1_179:
        mov rcx, qword[rbp - 64]
        movzx eax, byte[rcx + 6155]
        test al, 16
        movss xmm9, dword[minimp3_library_LCPI1_7]
        movss xmm10, dword[minimp3_library_LCPI1_8]
        movss xmm11, dword[minimp3_library_LCPI1_9]
        movss xmm12, dword[minimp3_library_LCPI1_10]
        movss xmm13, dword[minimp3_library_LCPI1_11]
        movss xmm14, dword[minimp3_library_LCPI1_12]
        movss xmm15, dword[minimp3_library_LCPI1_13]
        jne minimp3_library_LBB1_182
        and eax, -32
        cmp eax, 96
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        jne minimp3_library_LBB1_215
        lea rdi, [mp3dec_decode_frame.scratch+2960]
        mov esi, 576
        call L3_midside_stereo
        lea r8, [L3_antialias.g_aa]
        push -8
        pop rdi
        movss xmm15, dword[minimp3_library_LCPI1_13]
        movss xmm14, dword[minimp3_library_LCPI1_12]
        movss xmm13, dword[minimp3_library_LCPI1_11]
        movss xmm12, dword[minimp3_library_LCPI1_10]
        movss xmm11, dword[minimp3_library_LCPI1_9]
        movss xmm10, dword[minimp3_library_LCPI1_8]
        movss xmm9, dword[minimp3_library_LCPI1_7]
        mov rcx, qword[rbp - 64]
        jmp minimp3_library_LBB1_215
minimp3_library_LBB1_182:
        mov rax, qword[rbp - 120]
        movzx edi, byte[rax + 17]
        or dword[rbp - 344], -1
        movzx r8d, byte[rax + 18]
        or qword[rbp - 352], -1
        lea esi, [r8 + rdi]
        mov r9, qword[rax]
        xor ecx, ecx
        lea r10, [mp3dec_decode_frame.scratch+5264]
minimp3_library_LBB1_183:
        cmp rcx, rsi
        je minimp3_library_LBB1_190
        movzx r11d, byte[r9 + rcx]
        xor eax, eax
minimp3_library_LBB1_185:
        cmp rax, r11
        jae minimp3_library_LBB1_189
        movss xmm0, dword[r10 + 4*rax]
        xorps xmm1, xmm1
        ucomiss xmm0, xmm1
        jne minimp3_library_LBB1_188
        jp minimp3_library_LBB1_188
        movss xmm0, dword[r10 + 4*rax + 4]
        add rax, 2
        ucomiss xmm0, xmm1
        jne minimp3_library_LBB1_188
        jnp minimp3_library_LBB1_185
minimp3_library_LBB1_188:
        mov eax, ecx
        xor edx, edx
        div r15d
        mov dword[rbp + 4*rdx - 352], ecx
minimp3_library_LBB1_189:
        lea r10, [r10 + 4*r11]
        inc rcx
        jmp minimp3_library_LBB1_183
minimp3_library_LBB1_190:
        xor eax, eax
        test r8d, r8d
        setne cl
        test edi, edi
        je minimp3_library_LBB1_192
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
minimp3_library_LBB1_192:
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
minimp3_library_LBB1_193:
        mov r8, rax
        add r8, rdi
        je minimp3_library_LBB1_198
        lea r8d, [rsi + rdi]
        cmp dword[rbp + 4*rdi - 352], r8d
        jge minimp3_library_LBB1_196
        mov r8b, byte[rdx + rdi]
        jmp minimp3_library_LBB1_197
minimp3_library_LBB1_196:
        mov r8, qword[rbp - 64]
        mov r8b, byte[r8 + 6153]
        shl r8b, 4
        sar r8b, 7
        and r8b, 3
minimp3_library_LBB1_197:
        mov byte[rcx + rdi], r8b
        inc rdi
        jmp minimp3_library_LBB1_193
minimp3_library_LBB1_198:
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
minimp3_library_LBB1_199:
        mov r15d, eax
        movzx r13d, byte[r9 + r15]
        test r13, r13
        je minimp3_library_LBB1_214
        mov eax, r15d
        xor edx, edx
        push 3
        pop rsi
        div esi
        mov al, byte[rcx + 6155]
        cmp r15d, dword[rbp + 4*rdx - 352]
        jle minimp3_library_LBB1_205
        lea rdx, [mp3dec_decode_frame.scratch]
        movzx r14d, byte[r15 + rdx + 16215]
        cmp dword[rbp - 56], r14d
        jbe minimp3_library_LBB1_205
        xor ebx, ebx
        test al, 32
        sete dl
        test byte[rcx + 6153], 8
        jne minimp3_library_LBB1_208
        mov byte[rbp - 72], dl
        lea edi, [r14 + 1]
        shr edi, 1
        mov ecx, dword[rbp - 80]
        shl edi, cl
        movss xmm0, dword[minimp3_library_LCPI1_4]
        call L3_ldexp_q2
        test r14b, 1
        jne minimp3_library_LBB1_209
        movss xmm1, dword[minimp3_library_LCPI1_4]
        jmp minimp3_library_LBB1_210
minimp3_library_LBB1_205:
        test al, 32
        je minimp3_library_LBB1_207
        mov rdi, r12
        mov esi, r13d
        call L3_midside_stereo
        mov r9, qword[rbp - 48]
        lea r8, [L3_antialias.g_aa]
        push -8
        pop rdi
        movss xmm15, dword[minimp3_library_LCPI1_13]
        movss xmm14, dword[minimp3_library_LCPI1_12]
        movss xmm13, dword[minimp3_library_LCPI1_11]
        movss xmm12, dword[minimp3_library_LCPI1_10]
        movss xmm11, dword[minimp3_library_LCPI1_9]
        movss xmm10, dword[minimp3_library_LCPI1_8]
        movss xmm9, dword[minimp3_library_LCPI1_7]
        mov rcx, qword[rbp - 64]
minimp3_library_LBB1_207:
        movzx eax, byte[r9 + r15]
        lea r12, [r12 + 4*rax]
        lea eax, [r15 + 1]
        jmp minimp3_library_LBB1_199
minimp3_library_LBB1_208:
        lea rax, [L3_stereo_process.g_pan]
        movss xmm1, dword[rax + 8*r14]
        movss xmm0, dword[rax + 8*r14 + 4]
        jmp minimp3_library_LBB1_211
minimp3_library_LBB1_209:
        movaps xmm1, xmm0
        movss xmm0, dword[minimp3_library_LCPI1_4]
minimp3_library_LBB1_210:
        mov rcx, qword[rbp - 64]
        movss xmm9, dword[minimp3_library_LCPI1_7]
        movss xmm10, dword[minimp3_library_LCPI1_8]
        movss xmm11, dword[minimp3_library_LCPI1_9]
        movss xmm12, dword[minimp3_library_LCPI1_10]
        movss xmm13, dword[minimp3_library_LCPI1_11]
        movss xmm14, dword[minimp3_library_LCPI1_12]
        movss xmm15, dword[minimp3_library_LCPI1_13]
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        mov r9, qword[rbp - 48]
        mov dl, byte[rbp - 72]
minimp3_library_LBB1_211:
        mov bl, dl
        lea rax, [minimp3_library_LCPI1_6]
        movss xmm2, dword[rax + 4*rbx]
        mulss xmm1, xmm2
        mulss xmm0, xmm2
        xor eax, eax
minimp3_library_LBB1_212:
        cmp r13, rax
        je minimp3_library_LBB1_207
        movss xmm2, dword[r12 + 4*rax]
        movaps xmm3, xmm0
        mulss xmm3, xmm2
        movss dword[r12 + 4*rax + 2304], xmm3
        mulss xmm2, xmm1
        movss dword[r12 + 4*rax], xmm2
        inc rax
        jmp minimp3_library_LBB1_212
minimp3_library_LBB1_214:
        push 3
        pop r15
minimp3_library_LBB1_215:
        lea r14, [mp3dec_decode_frame.scratch]
        lea r13, [mp3dec_decode_frame.scratch+3028]
        xor r9d, r9d
minimp3_library_LBB1_216:
        cmp r9, qword[rbp - 216]
        je minimp3_library_LBB1_245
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
        je minimp3_library_LBB1_225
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
minimp3_library_LBB1_219:
        movzx esi, byte[rax]
        test rsi, rsi
        je minimp3_library_LBB1_224
        lea r8d, [4*rsi]
        lea rsi, [rcx + 8*rsi]
        lea r10, [rcx + r8]
        xor r9d, r9d
minimp3_library_LBB1_221:
        cmp r8d, r9d
        je minimp3_library_LBB1_223
        movss xmm0, dword[rcx + r9]
        movss dword[rdx], xmm0
        movss xmm0, dword[r10 + r9]
        movss dword[rdx + 4], xmm0
        movss xmm0, dword[rsi + r9]
        movss dword[rdx + 8], xmm0
        add rdx, 12
        add r9, 4
        jmp minimp3_library_LBB1_221
minimp3_library_LBB1_223:
        add rax, 3
        add rsi, r9
        mov rcx, rsi
        jmp minimp3_library_LBB1_219
minimp3_library_LBB1_224:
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
minimp3_library_LBB1_225:
        imul rax, r9, 2304
        lea rcx, [mp3dec_decode_frame.scratch]
        lea r15, [rax + rcx]
        add r15, 2960
        mov rax, r14
        mov rcx, r13
minimp3_library_LBB1_226:
        test ebx, ebx
        jle minimp3_library_LBB1_231
        mov rdx, rcx
        mov rsi, rdi
minimp3_library_LBB1_228:
        test rsi, rsi
        je minimp3_library_LBB1_230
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
        jmp minimp3_library_LBB1_228
minimp3_library_LBB1_230:
        dec ebx
        add rcx, 72
        add rax, 72
        jmp minimp3_library_LBB1_226
minimp3_library_LBB1_231:
        mov qword[rbp - 72], r13
        mov qword[rbp - 48], r14
        imul r13, r9, 1152
        add r13, qword[rbp - 64]
        mov rax, qword[rbp - 120]
        mov bl, byte[rax + 15]
        test r10b, r10b
        je minimp3_library_LBB1_233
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
minimp3_library_LBB1_233:
        cmp bl, 2
        jne minimp3_library_LBB1_237
        push 32
        pop rbx
        sub ebx, r11d
minimp3_library_LBB1_235:
        test ebx, ebx
        jle minimp3_library_LBB1_238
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
        jmp minimp3_library_LBB1_235
minimp3_library_LBB1_237:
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
minimp3_library_LBB1_238:
        xor eax, eax
        mov r14, qword[rbp - 48]
        mov rcx, r14
        push 3
        pop r15
        movss xmm9, dword[minimp3_library_LCPI1_7]
        movss xmm10, dword[minimp3_library_LCPI1_8]
        movss xmm11, dword[minimp3_library_LCPI1_9]
        movss xmm12, dword[minimp3_library_LCPI1_10]
        movss xmm13, dword[minimp3_library_LCPI1_11]
        movss xmm14, dword[minimp3_library_LCPI1_12]
        movss xmm15, dword[minimp3_library_LCPI1_13]
        push -8
        pop rdi
        lea r8, [L3_antialias.g_aa]
        mov r13, qword[rbp - 72]
        mov r9, qword[rbp - 56]
minimp3_library_LBB1_239:
        cmp eax, 31
        ja minimp3_library_LBB1_244
        mov edx, 759
minimp3_library_LBB1_241:
        lea rsi, [rdx - 758]
        cmp rsi, 17
        ja minimp3_library_LBB1_243
        xor byte[rcx + 4*rdx + 3], -128
        add rdx, 2
        jmp minimp3_library_LBB1_241
minimp3_library_LBB1_243:
        add eax, 2
        add rcx, 144
        jmp minimp3_library_LBB1_239
minimp3_library_LBB1_244:
        inc r9
        add qword[rbp - 120], 32
        mov eax, 2304
        add r13, rax
        add r14, rax
        mov rcx, qword[rbp - 64]
        jmp minimp3_library_LBB1_216
minimp3_library_LBB1_245:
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
minimp3_library_LBB1_246:
        cmp rsi, qword[rbp - 56]
        je minimp3_library_LBB1_260
        imul rdi, rsi, 2304
        lea r8, [mp3dec_decode_frame.scratch]
        add rdi, r8
        add rdi, 2960
        mov r8, rcx
        mov r9, rdx
        xor r10d, r10d
        push 25
        pop r15
minimp3_library_LBB1_248:
        cmp r10, 18
        je minimp3_library_LBB1_259
        lea r11, [rdi + 4*r10]
        xor ebx, ebx
        mov r14, r8
        mov r12, r9
        xor r13d, r13d
minimp3_library_LBB1_250:
        cmp r13, 96
        je minimp3_library_LBB1_252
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
        jmp minimp3_library_LBB1_250
minimp3_library_LBB1_252:
        xor r14d, r14d
minimp3_library_LBB1_253:
        cmp r14d, 128
        je minimp3_library_LBB1_255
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
        mulss xmm1, dword[minimp3_library_LCPI1_14]
        movss dword[rbp + r14 - 328], xmm1
        mulss xmm0, dword[minimp3_library_LCPI1_15]
        movss dword[rbp + r14 - 324], xmm0
        add r14, 32
        jmp minimp3_library_LBB1_253
minimp3_library_LBB1_255:
        mov rbx, r15
minimp3_library_LBB1_256:
        cmp rbx, 32
        je minimp3_library_LBB1_258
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
        jmp minimp3_library_LBB1_256
minimp3_library_LBB1_258:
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
        jmp minimp3_library_LBB1_248
minimp3_library_LBB1_259:
        inc rsi
        mov edi, 2304
        add rdx, rdi
        add rcx, rdi
        push 3
        pop r15
        jmp minimp3_library_LBB1_246
minimp3_library_LBB1_260:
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
minimp3_library_LBB1_261:
        cmp rbx, 17
        ja minimp3_library_LBB1_290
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
minimp3_library_LBB1_263:
        test r15, r15
        js minimp3_library_LBB1_289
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
minimp3_library_LBB1_265:
        cmp rax, 4
        je minimp3_library_LBB1_267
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
        jmp minimp3_library_LBB1_265
minimp3_library_LBB1_267:
        movss xmm0, dword[rcx + 8]
        movss xmm1, dword[rcx + 12]
        xor eax, eax
minimp3_library_LBB1_268:
        cmp rax, 4
        je minimp3_library_LBB1_270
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
        jmp minimp3_library_LBB1_268
minimp3_library_LBB1_270:
        movss xmm0, dword[rcx + 16]
        movss xmm1, dword[rcx + 20]
        xor eax, eax
minimp3_library_LBB1_271:
        cmp rax, 4
        je minimp3_library_LBB1_273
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
        jmp minimp3_library_LBB1_271
minimp3_library_LBB1_273:
        movss xmm0, dword[rcx + 24]
        movss xmm1, dword[rcx + 28]
        xor eax, eax
minimp3_library_LBB1_274:
        cmp rax, 4
        je minimp3_library_LBB1_276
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
        jmp minimp3_library_LBB1_274
minimp3_library_LBB1_276:
        movss xmm0, dword[rcx + 32]
        movss xmm1, dword[rcx + 36]
        xor eax, eax
minimp3_library_LBB1_277:
        cmp rax, 4
        je minimp3_library_LBB1_279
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
        jmp minimp3_library_LBB1_277
minimp3_library_LBB1_279:
        movss xmm0, dword[rcx + 40]
        movss xmm1, dword[rcx + 44]
        xor eax, eax
minimp3_library_LBB1_280:
        cmp rax, 4
        je minimp3_library_LBB1_282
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
        jmp minimp3_library_LBB1_280
minimp3_library_LBB1_282:
        movss xmm0, dword[rcx + 48]
        movss xmm1, dword[rcx + 52]
        xor eax, eax
minimp3_library_LBB1_283:
        cmp rax, 4
        je minimp3_library_LBB1_285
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
        jmp minimp3_library_LBB1_283
minimp3_library_LBB1_285:
        movss xmm0, dword[rcx + 56]
        movss xmm1, dword[rcx + 60]
        xor eax, eax
minimp3_library_LBB1_286:
        cmp rax, 4
        je minimp3_library_LBB1_288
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
        jmp minimp3_library_LBB1_286
minimp3_library_LBB1_288:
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
        jmp minimp3_library_LBB1_263
minimp3_library_LBB1_289:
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
        jmp minimp3_library_LBB1_261
minimp3_library_LBB1_290:
        cmp dword[rbp - 48], 1
        jne minimp3_library_LBB1_294
        xor eax, eax
        mov r12, qword[rbp - 64]
        mov rdx, qword[rbp - 136]
        push 1
        pop rbx
        lea r14, [L3_decode_scalefactors.g_mod]
minimp3_library_LBB1_292:
        cmp rax, 959
        ja minimp3_library_LBB1_295
        lea rsi, [mp3dec_decode_frame.scratch]
        movss xmm0, dword[rsi + 4*rax + 12336]
        mov rsi, qword[rbp - 360]
        movss dword[rsi + 4*rax], xmm0
        add rax, 2
        jmp minimp3_library_LBB1_292
minimp3_library_LBB1_294:
        mov edx, 3840
        mov rdi, qword[rbp - 360]
        lea rsi, [mp3dec_decode_frame.scratch+12336]
        call memcpy
        mov r12, qword[rbp - 64]
        mov rdx, qword[rbp - 136]
        push 1
        pop rbx
        lea r14, [L3_decode_scalefactors.g_mod]
minimp3_library_LBB1_295:
        mov esi, dword[rbp - 384]
        inc esi
        mov rax, qword[rbp - 208]
        movsxd rax, dword[rax + 8]
        imul rax, rax, 1152
        add qword[rbp - 368], rax
        jmp minimp3_library_LBB1_70
minimp3_library_LBB1_296:
        mov r15d, dword[mp3dec_decode_frame.scratch+8]
        mov ebx, dword[mp3dec_decode_frame.scratch+12]
        add r15d, 7
        shr r15d, 3
minimp3_library_LBB1_297:
        shr ebx, 3
        mov eax, ebx
        sub eax, r15d
        mov r14d, 511
        cmp eax, r14d
        cmovl r14d, eax
        test eax, eax
        jle minimp3_library_LBB1_299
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
minimp3_library_LBB1_299:
        mov dword[r12 + 6144], r14d
        mov rdi, qword[rbp - 392]
        call hdr_frame_samples
        mov ecx, eax
        xor eax, eax
        mov edx, dword[rbp - 380]
        cmp edx, dword[rbp - 200]
        cmovge eax, ecx
        jmp minimp3_library_LBB1_64
minimp3_library_LBB1_300:
        mov rax, qword[rbp - 80]
        mov r12d, eax
        mov rdi, qword[rbp - 64]
        mov rax, qword[rbp - 48]
        mov rbx, qword[rbp - 88]
        jmp minimp3_library_LBB1_33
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
        je minimp3_library_LBB2_4
        mov cl, byte[rbx + 1]
        xor cl, byte[r14 + 1]
        cmp cl, 1
        ja minimp3_library_LBB2_4
        mov dl, byte[r14 + 2]
        mov cl, byte[rbx + 2]
        mov esi, ecx
        xor sil, dl
        test sil, 12
        jne minimp3_library_LBB2_4
        cmp dl, 16
        setb al
        cmp cl, 16
        setae cl
        xor cl, al
        movzx eax, cl
minimp3_library_LBB2_4:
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
        je minimp3_library_LBB4_2
        mov al, byte[rdi + 1]
        not al
        xor ecx, ecx
        test al, 6
        sete cl
        lea eax, [rcx + 2*rcx]
        inc eax
minimp3_library_LBB4_2:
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
        jg minimp3_library_LBB8_5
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
minimp3_library_LBB8_2:
        lea edi, [rcx + 8]
        cmp edi, 9
        jb minimp3_library_LBB8_4
        shl eax, cl
        or esi, eax
        movzx eax, byte[rdx]
        add ecx, -8
        inc rdx
        jmp minimp3_library_LBB8_2
minimp3_library_LBB8_4:
        neg cl
        shr eax, cl
        or eax, esi
        pop rbp
minimp3_library_LBB8_5:
        ret
hdr_valid:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp byte[rdi], -1
        je minimp3_library_LBB9_1
minimp3_library_LBB9_5:
        pop rbp
        ret
minimp3_library_LBB9_1:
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
        je minimp3_library_LBB9_5
        and cl, dl
        jne minimp3_library_LBB9_5
        movzx ecx, byte[rdi + 2]
        not ecx
        test cl, -16
        je minimp3_library_LBB9_5
        xor eax, eax
        test cl, 12
        setne al
        jmp minimp3_library_LBB9_5
L3_midside_stereo:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor ecx, ecx
minimp3_library_LBB10_1:
        cmp rax, rcx
        je minimp3_library_LBB10_3
        movss xmm0, dword[rdi + 4*rcx]
        movss xmm1, dword[rdi + 4*rcx + 2304]
        movaps xmm2, xmm0
        addss xmm2, xmm1
        movss dword[rdi + 4*rcx], xmm2
        subss xmm0, xmm1
        movss dword[rdi + 4*rcx + 2304], xmm0
        inc rcx
        jmp minimp3_library_LBB10_1
minimp3_library_LBB10_3:
        pop rbp
        ret
L3_ldexp_q2:
        push rbp
        mov rbp, rsp
        push 120
        pop rax
        lea rdx, [L3_ldexp_q2.g_expfrac]
minimp3_library_LBB11_1:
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
        jg minimp3_library_LBB11_1
        pop rbp
        ret
        align 16
minimp3_library_LCPI12_0:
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
minimp3_library_LBB12_1:
        movaps xmm4, dqword[minimp3_library_LCPI12_0]
        cmp r13d, dword[rbp - 44]
        je minimp3_library_LBB12_9
        mov eax, dword[r12]
        mov ecx, -2147483648
        xor eax, ecx
        mov dword[rbp - 128], eax
        movss xmm0, dword[r12 + 68]
        movss dword[rbp - 80], xmm0
        lea rax, [rbp - 52]
        xor ecx, ecx
minimp3_library_LBB12_3:
        cmp rcx, 32
        je minimp3_library_LBB12_5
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
        jmp minimp3_library_LBB12_3
minimp3_library_LBB12_5:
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
minimp3_library_LBB12_6:
        cmp rcx, 36
        je minimp3_library_LBB12_8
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
        jmp minimp3_library_LBB12_6
minimp3_library_LBB12_8:
        inc r13d
        add r12, 72
        add r15, 36
        jmp minimp3_library_LBB12_1
minimp3_library_LBB12_9:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
minimp3_library_LCPI13_0:
        dd 0x3f000000
minimp3_library_LCPI13_1:
        dd 0x3f708fb2
minimp3_library_LCPI13_2:
        dd 0x3f441b7d
minimp3_library_LCPI13_3:
        dd 0x3e31d0d4
minimp3_library_LCPI13_4:
        dd 0x3f5db3d7
minimp3_library_LCPI13_5:
        dd 0x3f7c1c5c
minimp3_library_LCPI13_6:
        dd 0x3eaf1d44
minimp3_library_LCPI13_7:
        dd 0x3f248dbb
L3_dct3_9:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[rdi + 8]
        movss xmm8, dword[rdi + 16]
        movss xmm5, dword[rdi + 24]
        movss xmm3, dword[rdi + 32]
        movss xmm7, dword[minimp3_library_LCPI13_0]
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
        mulss xmm1, dword[minimp3_library_LCPI13_1]
        mulss xmm5, dword[minimp3_library_LCPI13_2]
        mulss xmm6, dword[minimp3_library_LCPI13_3]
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
        movss xmm8, dword[minimp3_library_LCPI13_4]
        movss xmm6, dword[rdi + 12]
        movaps xmm9, xmm0
        addss xmm9, xmm5
        mulss xmm9, dword[minimp3_library_LCPI13_5]
        mulss xmm6, xmm8
        movaps xmm10, xmm0
        subss xmm0, xmm5
        subss xmm5, xmm7
        mulss xmm5, dword[minimp3_library_LCPI13_6]
        addss xmm10, xmm7
        mulss xmm10, dword[minimp3_library_LCPI13_7]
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
minimp3_library_LCPI14_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
minimp3_library_LCPI14_1:
        dd 0x3f5db3d7
minimp3_library_LCPI14_2:
        dd 0x3f000000
L3_imdct12:
        push rbp
        mov rbp, rsp
        sub rsp, 24
        movss xmm3, dword[rdi]
        movaps xmm0, dqword[minimp3_library_LCPI14_0]
        movaps xmm4, xmm3
        xorps xmm4, xmm0
        movss xmm1, dword[rdi + 24]
        movss xmm5, dword[rdi + 12]
        movaps xmm6, xmm1
        addss xmm6, xmm5
        movss xmm2, dword[rdi + 48]
        movss xmm7, dword[rdi + 36]
        movss xmm8, dword[minimp3_library_LCPI14_1]
        mulss xmm6, xmm8
        movaps xmm9, xmm2
        addss xmm9, xmm7
        movss xmm10, dword[minimp3_library_LCPI14_2]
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
minimp3_library_LBB14_1:
        cmp rcx, 12
        je minimp3_library_LBB14_3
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
        jmp minimp3_library_LBB14_1
minimp3_library_LBB14_3:
        add rsp, 24
        pop rbp
        ret
        align 4
minimp3_library_LCPI15_0:
        dd 0x41e80000
minimp3_library_LCPI15_1:
        dd 0x43550000
minimp3_library_LCPI15_2:
        dd 0x43e58000
minimp3_library_LCPI15_3:
        dd 0x44fea000
minimp3_library_LCPI15_4:
        dd 0x45a10800
minimp3_library_LCPI15_5:
        dd 0x45cd7000
minimp3_library_LCPI15_6:
        dd 0x47127100
minimp3_library_LCPI15_7:
        dd 0x47928f00
minimp3_library_LCPI15_8:
        dd 0x42d00000
minimp3_library_LCPI15_9:
        dd 0x44c3e000
minimp3_library_LCPI15_10:
        dd 0x4617fc00
minimp3_library_LCPI15_11:
        dd 0x477a1300
minimp3_library_LCPI15_12:
        dd 0xc61bdc00
minimp3_library_LCPI15_13:
        dd 0xc2340000
minimp3_library_LCPI15_14:
        dd 0x43120000
minimp3_library_LCPI15_15:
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
        mulss xmm1, dword[minimp3_library_LCPI15_0]
        movss xmm2, dword[rdx + 256]
        movss xmm0, dword[rdx + 768]
        addss xmm2, dword[rdx + 3328]
        mulss xmm2, dword[minimp3_library_LCPI15_1]
        addss xmm2, xmm1
        movss xmm1, dword[rdx + 3072]
        subss xmm1, dword[rdx + 512]
        mulss xmm1, dword[minimp3_library_LCPI15_2]
        addss xmm0, dword[rdx + 2816]
        mulss xmm0, dword[minimp3_library_LCPI15_3]
        addss xmm1, xmm2
        movss xmm2, dword[rdx + 2560]
        subss xmm2, dword[rdx + 1024]
        addss xmm0, xmm1
        mulss xmm2, dword[minimp3_library_LCPI15_4]
        movss xmm1, dword[rdx + 1280]
        addss xmm1, dword[rdx + 2304]
        mulss xmm1, dword[minimp3_library_LCPI15_5]
        addss xmm2, xmm0
        movss xmm3, dword[rdx + 2048]
        subss xmm3, dword[rdx + 1536]
        addss xmm1, xmm2
        mulss xmm3, dword[minimp3_library_LCPI15_6]
        addss xmm3, xmm1
        movss xmm0, dword[rdx + 1792]
        mulss xmm0, dword[minimp3_library_LCPI15_7]
        addss xmm0, xmm3
        call mp3d_scale_pcm
        mov word[rbx], ax
        movss xmm0, dword[r15 + 3592]
        mulss xmm0, dword[minimp3_library_LCPI15_8]
        movss xmm1, dword[r15 + 3080]
        mulss xmm1, dword[minimp3_library_LCPI15_9]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 2568]
        mulss xmm0, dword[minimp3_library_LCPI15_10]
        addss xmm0, xmm1
        movss xmm1, dword[r15 + 2056]
        mulss xmm1, dword[minimp3_library_LCPI15_11]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 1544]
        mulss xmm0, dword[minimp3_library_LCPI15_12]
        addss xmm0, xmm1
        movss xmm1, dword[r15 + 1032]
        mulss xmm1, dword[minimp3_library_LCPI15_13]
        addss xmm1, xmm0
        movss xmm0, dword[r15 + 8]
        movss xmm2, dword[r15 + 520]
        mulss xmm2, dword[minimp3_library_LCPI15_14]
        addss xmm2, xmm1
        mulss xmm0, dword[minimp3_library_LCPI15_15]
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
minimp3_library_LCPI16_0:
        dd 0x46fffd00
minimp3_library_LCPI16_1:
        dd 0xc6ffff00
minimp3_library_LCPI16_2:
        dd 0x3f000000
mp3d_scale_pcm:
        push rbp
        mov rbp, rsp
        mov ax, 32767
        ucomiss xmm0, dword[minimp3_library_LCPI16_0]
        jae minimp3_library_LBB16_3
        mov ax, -32768
        movss xmm1, dword[minimp3_library_LCPI16_1]
        ucomiss xmm1, xmm0
        jae minimp3_library_LBB16_3
        addss xmm0, dword[minimp3_library_LCPI16_2]
        cvttss2si ecx, xmm0
        movsx eax, cx
        sar eax, 15
        add eax, ecx
minimp3_library_LBB16_3:
        pop rbp
        ret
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
virtual at image_end
        align 8
mp3dec_decode_frame.scratch:
        rb 16256
assert $ - image_end <= 16380
end virtual
