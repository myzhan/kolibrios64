; Generated native x86-64 assembly.
flac_open:
        push rbp
        mov rbp, rsp
        mov r9, rcx
        mov rcx, rdx
        push 2
        pop rdx
        mov r8, rcx
        pop rbp
        jmp drflac_open_with_metadata_private
flac_open_relaxed:
        push rbp
        mov rbp, rsp
        mov r9, r8
        mov r8, rcx
        pop rbp
        jmp drflac_open_with_metadata_private
flac_close:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je flac_library_LBB2_2
        mov rax, qword[rdi + 40]
        test rax, rax
        je flac_library_LBB2_2
        mov rsi, qword[rdi + 16]
        pop rbp
        jmp rax
flac_library_LBB2_2:
        pop rbp
        ret
        align 16
flac_library_LCPI3_0:
        dd 1
        dd 1
        dd 1
        dd 1
flac_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        je flac_library_LBB3_3
        xor r12d, r12d
flac_library_LBB3_2:
        mov rax, r12
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB3_3:
        mov r14, rdx
        mov rbx, rsi
        mov r15, rdi
        test rdx, rdx
        je flac_library_LBB3_47
        movzx ecx, byte[r15 + 53]
        push 32
        pop r13
        sub r13d, ecx
        push 31
        pop rax
        mov dword[rbp - 68], ecx
        sub eax, ecx
        movd xmm0, eax
        xor r12d, r12d
        xorps xmm1, xmm1
        movss xmm1, xmm0
        movaps dqword[rbp - 160], xmm1
flac_library_LBB3_5:
        test rbx, rbx
        je flac_library_LBB3_2
        mov esi, dword[r15 + 96]
        test rsi, rsi
        jne flac_library_LBB3_8
        mov rdi, r15
        call drflac__read_and_decode_next_flac_frame
        test eax, eax
        je flac_library_LBB3_2
        jmp flac_library_LBB3_5
flac_library_LBB3_8:
        mov qword[rbp - 104], r12
        movsx rax, byte[r15 + 90]
        lea rcx, [flac_library_L__const_drflac__get_channel_count_from_channel_assignment_lookup]
        movzx edi, byte[rax + rcx]
        movzx r12d, word[r15 + 88]
        sub r12d, esi
        cmp rbx, rsi
        mov r11, rsi
        cmovb r11, rbx
        mov ecx, 1794
        bt rcx, rax
        mov qword[rbp - 96], rdi
        jae flac_library_LBB3_9
        movzx edx, al
        mov rax, qword[r15 + 112]
        mov rcx, qword[r15 + 128]
        lea r8, [rax + 4*r12]
        mov qword[rbp - 56], r8
        lea r8, [rcx + 4*r12]
        mov qword[rbp - 48], r8
        mov r8, r11
        shr r8, 2
        cmp edx, 10
        je flac_library_LBB3_29
        cmp edx, 9
        je flac_library_LBB3_23
        cmp edx, 8
        jne flac_library_LBB3_39
        movzx eax, byte[r15 + 105]
        add eax, r13d
        movzx edx, byte[r15 + 121]
        add edx, r13d
        movd xmm1, eax
        movd xmm2, edx
        shl r8, 4
        xorps xmm0, xmm0
        movss xmm0, xmm1
        xorps xmm1, xmm1
        movss xmm1, xmm2
        xor ecx, ecx
        mov r10, qword[rbp - 56]
        mov r12, qword[rbp - 48]
flac_library_LBB3_18:
        cmp r8, rcx
        je flac_library_LBB3_20
        movdqu xmm2, dqword[r10 + rcx]
        pslld xmm2, xmm0
        movdqu xmm3, dqword[r12 + rcx]
        pslld xmm3, xmm1
        movdqa xmm4, xmm2
        psubd xmm4, xmm3
        psrad xmm4, 16
        psrad xmm2, 16
        packssdw xmm2, xmm4
        pshufd xmm2, xmm2, 216
        pshuflw xmm2, xmm2, 216
        pshufhw xmm2, xmm2, 216
        movdqu dqword[r14 + rcx], xmm2
        add rcx, 16
        jmp flac_library_LBB3_18
flac_library_LBB3_9:
        lea eax, [rdi + rdi]
        mov rdx, r14
        xor edi, edi
flac_library_LBB3_10:
        cmp rdi, r11
        je flac_library_LBB3_46
        lea r8, [4*rdi]
        xor r9d, r9d
flac_library_LBB3_12:
        cmp rax, r9
        je flac_library_LBB3_45
        mov rcx, qword[r15 + 8*r9 + 112]
        add rcx, r8
        mov r10d, dword[rcx + 4*r12]
        movzx ecx, byte[r15 + 8*r9 + 105]
        add ecx, r13d
        shl r10d, cl
        shr r10d, 16
        mov word[rdx + r9], r10w
        add r9, 2
        jmp flac_library_LBB3_12
flac_library_LBB3_45:
        inc rdi
        add rdx, rax
        jmp flac_library_LBB3_10
flac_library_LBB3_23:
        movzx eax, byte[r15 + 105]
        add eax, r13d
        movzx edx, byte[r15 + 121]
        add edx, r13d
        movd xmm2, edx
        movd xmm1, eax
        shl r8, 4
        xorps xmm0, xmm0
        movss xmm0, xmm1
        xorps xmm1, xmm1
        movss xmm1, xmm2
        xor ecx, ecx
        mov r10, qword[rbp - 56]
        mov r12, qword[rbp - 48]
flac_library_LBB3_24:
        cmp r8, rcx
        je flac_library_LBB3_26
        movdqu xmm2, dqword[r10 + rcx]
        pslld xmm2, xmm0
        movdqu xmm3, dqword[r12 + rcx]
        pslld xmm3, xmm1
        paddd xmm2, xmm3
        psrad xmm2, 16
        psrad xmm3, 16
        packssdw xmm2, xmm3
        pshufd xmm2, xmm2, 216
        pshuflw xmm2, xmm2, 216
        pshufhw xmm2, xmm2, 216
        movdqu dqword[r14 + rcx], xmm2
        add rcx, 16
        jmp flac_library_LBB3_24
flac_library_LBB3_26:
        mov edi, r11d
        and edi, -4
flac_library_LBB3_27:
        cmp rdi, r11
        jae flac_library_LBB3_46
        mov r8d, dword[r10 + 4*rdi]
        mov ecx, eax
        shl r8d, cl
        mov r9d, dword[r12 + 4*rdi]
        mov ecx, edx
        shl r9d, cl
        add r8d, r9d
        shr r8d, 16
        shr r9d, 16
        mov word[r14 + 4*rdi], r8w
        mov word[r14 + 4*rdi + 2], r9w
        inc rdi
        jmp flac_library_LBB3_27
flac_library_LBB3_29:
        cmp byte[rbp - 68], 32
        jne flac_library_LBB3_30
        shl r8, 4
        xor eax, eax
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 48]
flac_library_LBB3_34:
        cmp r8, rax
        je flac_library_LBB3_36
        movzx ecx, byte[r15 + 105]
        movzx edx, byte[r15 + 121]
        movdqu xmm0, dqword[r9 + rax]
        movd xmm1, ecx
        pslld xmm0, xmm1
        movdqu xmm1, dqword[r10 + rax]
        movd xmm2, edx
        pslld xmm1, xmm2
        paddd xmm0, xmm0
        movdqa xmm2, xmm1
        pand xmm2, dqword[flac_library_LCPI3_0]
        por xmm2, xmm0
        movdqa xmm0, xmm2
        paddd xmm0, xmm1
        psubd xmm2, xmm1
        psrad xmm2, 17
        psrad xmm0, 17
        packssdw xmm0, xmm2
        pshufd xmm0, xmm0, 216
        pshuflw xmm0, xmm0, 216
        pshufhw xmm0, xmm0, 216
        movdqu dqword[r14 + rax], xmm0
        add rax, 16
        jmp flac_library_LBB3_34
flac_library_LBB3_39:
        mov qword[rbp - 80], r14
        mov qword[rbp - 88], rbx
        movzx edx, byte[r15 + 105]
        add edx, r13d
        mov dword[rbp - 64], edx
        movzx edx, byte[r15 + 121]
        add edx, r13d
        mov dword[rbp - 60], edx
        lea rcx, [rcx + 4*r12]
        add rcx, 12
        mov qword[rbp - 120], rcx
        lea rax, [rax + 4*r12]
        add rax, 12
        mov qword[rbp - 112], rax
        shl r8, 4
        xor ebx, ebx
        mov qword[rbp - 136], r11
        mov qword[rbp - 128], r8
flac_library_LBB3_40:
        cmp r8, rbx
        je flac_library_LBB3_42
        mov rax, qword[rbp - 112]
        mov r8d, dword[rax + rbx - 12]
        mov r11d, dword[rax + rbx - 8]
        mov ecx, dword[rbp - 64]
        shl r8d, cl
        shl r11d, cl
        mov r10d, dword[rax + rbx - 4]
        shl r10d, cl
        mov r9d, dword[rax + rbx]
        shl r9d, cl
        mov r14, qword[rbp - 120]
        mov edi, dword[r14 + rbx - 12]
        mov ecx, dword[rbp - 60]
        shl edi, cl
        mov edx, dword[r14 + rbx - 8]
        mov eax, dword[r14 + rbx - 4]
        mov r14d, dword[r14 + rbx]
        shr r8d, 16
        mov r12, qword[rbp - 80]
        mov word[r12 + rbx], r8w
        mov r8, qword[rbp - 128]
        shr edi, 16
        mov word[r12 + rbx + 2], di
        shl edx, cl
        shr r11d, 16
        mov word[r12 + rbx + 4], r11w
        mov r11, qword[rbp - 136]
        shr edx, 16
        mov word[r12 + rbx + 6], dx
        shl eax, cl
        shr r10d, 16
        mov word[r12 + rbx + 8], r10w
        shr eax, 16
        mov word[r12 + rbx + 10], ax
        shl r14d, cl
        shr r9d, 16
        mov word[r12 + rbx + 12], r9w
        shr r14d, 16
        mov word[r12 + rbx + 14], r14w
        add rbx, 16
        jmp flac_library_LBB3_40
flac_library_LBB3_20:
        mov edi, r11d
        and edi, -4
flac_library_LBB3_21:
        cmp rdi, r11
        jae flac_library_LBB3_46
        mov r8d, dword[r10 + 4*rdi]
        mov ecx, eax
        shl r8d, cl
        mov r9d, dword[r12 + 4*rdi]
        mov ecx, edx
        shl r9d, cl
        mov ecx, r8d
        sub ecx, r9d
        shr r8d, 16
        shr ecx, 16
        mov word[r14 + 4*rdi], r8w
        mov word[r14 + 4*rdi + 2], cx
        inc rdi
        jmp flac_library_LBB3_21
flac_library_LBB3_42:
        mov eax, r11d
        and eax, -4
        mov rbx, qword[rbp - 88]
        mov r14, qword[rbp - 80]
        mov rdi, qword[rbp - 56]
        mov r8, qword[rbp - 48]
flac_library_LBB3_43:
        cmp rax, r11
        jae flac_library_LBB3_46
        mov edx, dword[rdi + 4*rax]
        mov ecx, dword[rbp - 64]
        shl edx, cl
        shr edx, 16
        mov word[r14 + 4*rax], dx
        mov edx, dword[r8 + 4*rax]
        mov ecx, dword[rbp - 60]
        shl edx, cl
        shr edx, 16
        mov word[r14 + 4*rax + 2], dx
        inc rax
        jmp flac_library_LBB3_43
flac_library_LBB3_30:
        shl r8, 4
        xor eax, eax
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 48]
flac_library_LBB3_31:
        cmp r8, rax
        je flac_library_LBB3_36
        movzx ecx, byte[r15 + 105]
        movzx edx, byte[r15 + 121]
        movdqu xmm0, dqword[r9 + rax]
        movd xmm1, ecx
        pslld xmm0, xmm1
        movdqu xmm1, dqword[r10 + rax]
        movd xmm2, edx
        pslld xmm1, xmm2
        paddd xmm0, xmm0
        movdqa xmm2, xmm1
        pand xmm2, dqword[flac_library_LCPI3_0]
        por xmm2, xmm0
        movdqa xmm0, xmm2
        paddd xmm0, xmm1
        psubd xmm2, xmm1
        movdqa xmm1, dqword[rbp - 160]
        pslld xmm0, xmm1
        pslld xmm2, xmm1
        psrad xmm2, 16
        psrad xmm0, 16
        packssdw xmm0, xmm2
        pshufd xmm0, xmm0, 216
        pshuflw xmm0, xmm0, 216
        pshufhw xmm0, xmm0, 216
        movdqu dqword[r14 + rax], xmm0
        add rax, 16
        jmp flac_library_LBB3_31
flac_library_LBB3_36:
        mov eax, r11d
        and eax, -4
flac_library_LBB3_37:
        cmp rax, r11
        jae flac_library_LBB3_46
        mov edx, dword[r9 + 4*rax]
        mov cl, byte[r15 + 105]
        shl edx, cl
        mov cl, byte[r15 + 121]
        mov edi, dword[r10 + 4*rax]
        shl edi, cl
        mov ecx, edi
        and ecx, 1
        lea edx, [rcx + 2*rdx]
        lea r8d, [rdx + rdi]
        sar r8d, 1
        mov ecx, r13d
        shl r8d, cl
        shr r8d, 16
        sub edx, edi
        sar edx, 1
        shl edx, cl
        mov word[r14 + 4*rax], r8w
        shr edx, 16
        mov word[r14 + 4*rax + 2], dx
        inc rax
        jmp flac_library_LBB3_37
flac_library_LBB3_46:
        mov r12, qword[rbp - 104]
        add r12, r11
        mov rax, qword[rbp - 96]
        imul rax, r11
        add qword[r15 + 232], r11
        lea r14, [r14 + 2*rax]
        sub rbx, r11
        sub esi, r11d
        mov dword[r15 + 96], esi
        jmp flac_library_LBB3_5
flac_library_LBB3_47:
        mov rdi, r15
        mov rsi, rbx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp drflac__seek_forward_by_pcm_frames
        align 4
flac_library_LCPI4_0:
        dd 0x3e000000
flac_library_LCPI4_1:
        dd 0x5f000000
flac_seek:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor eax, eax
        test rdi, rdi
        je flac_library_LBB4_79
        mov r14, rsi
        mov rbx, rdi
        mov rdx, qword[rdi + 232]
        push 1
        pop rcx
        cmp rdx, rsi
        jne flac_library_LBB4_3
flac_library_LBB4_2:
        mov eax, ecx
        jmp flac_library_LBB4_79
flac_library_LBB4_3:
        mov rsi, qword[rbx + 240]
        test rsi, rsi
        je flac_library_LBB4_79
        test r14, r14
        je flac_library_LBB4_123
        mov rax, qword[rbx + 56]
        cmp r14, rax
        cmovae r14, rax
        cmp r14, rdx
        jbe flac_library_LBB4_9
        mov edi, r14d
        sub edi, edx
        mov edx, dword[rbx + 96]
        sub edx, edi
        jbe flac_library_LBB4_11
        mov dword[rbx + 96], edx
        jmp flac_library_LBB4_8
flac_library_LBB4_123:
        and qword[rbx + 232], 0
        mov rdi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp drflac__seek_to_first_frame
flac_library_LBB4_9:
        sub edx, r14d
        movzx r8d, word[rbx + 88]
        mov edi, dword[rbx + 96]
        sub r8d, edi
        cmp r8d, edx
        jbe flac_library_LBB4_11
        add edi, edx
        mov dword[rbx + 96], edi
flac_library_LBB4_8:
        mov qword[rbx + 232], r14
        jmp flac_library_LBB4_2
flac_library_LBB4_11:
        cmp dword[rbx + 64], 1
        jne flac_library_LBB4_40
        mov r12, qword[rbx + 288]
        mov r13, qword[r12 + 24]
        lea r15, [rbx + 304]
        mov rdi, r15
        call drflac__seek_to_byte
        test eax, eax
        je flac_library_LBB4_13
        and dword[r12 + 624], 0
        mov qword[rbp - 56], 0
flac_library_LBB4_15:
        mov rdi, r12
        xor esi, esi
        call drflac_oggbs__goto_next_page
        test eax, eax
        je flac_library_LBB4_16
        mov rax, qword[r12 + 344]
        cmp rax, r14
        jae flac_library_LBB4_22
        test byte[r12 + 341], 1
        jne flac_library_LBB4_15
        cmp byte[r12 + 365], 2
        jb flac_library_LBB4_15
        cmp byte[r12 + 632], -1
        jne flac_library_LBB4_15
        mov cl, byte[r12 + 633]
        and cl, -4
        cmp cl, -8
        mov rcx, qword[rbp - 56]
        cmove rcx, rax
        mov qword[rbp - 56], rcx
        jmp flac_library_LBB4_15
flac_library_LBB4_40:
        test byte[rbx + 296], 1
        jne flac_library_LBB4_83
        mov rcx, qword[rbx + 280]
        test rcx, rcx
        je flac_library_LBB4_83
        mov edx, dword[rbx + 68]
        test rdx, rdx
        je flac_library_LBB4_83
        xor r8d, r8d
        mov r9, rcx
        xor r10d, r10d
flac_library_LBB4_44:
        mov edi, r10d
        cmp rdx, r8
        je flac_library_LBB4_46
        mov r10d, r8d
        inc r8
        cmp qword[r9], r14
        lea r9, [r9 + 18]
        jb flac_library_LBB4_44
flac_library_LBB4_46:
        mov r8d, edi
        imul r12, r8, 18
        movzx r8d, word[rcx + r12 + 16]
        test r8w, r8w
        je flac_library_LBB4_83
        cmp r8w, word[rbx + 54]
        ja flac_library_LBB4_83
        test rax, rax
        je flac_library_LBB4_50
        lea r8, [rcx + r12]
        cmp qword[r8], rax
        jbe flac_library_LBB4_50
flac_library_LBB4_83:
        test byte[rbx + 296], 2
        jne flac_library_LBB4_95
        cmp qword[rbx + 56], 0
        je flac_library_LBB4_95
        movzx r15d, word[rbx + 54]
        mov rdi, rbx
        call drflac__seek_to_first_frame
        test eax, eax
        je flac_library_LBB4_95
        lea eax, [r15 + r15]
        test r15, r15
        mov ecx, 4096
        cmovne rcx, rax
        cmp r14, rcx
        jae flac_library_LBB4_94
        mov rdi, rbx
        mov rsi, r14
        call drflac__seek_forward_by_pcm_frames
        mov r13b, 1
        cmp rax, r14
        jne flac_library_LBB4_95
        jmp flac_library_LBB4_78
flac_library_LBB4_16:
        mov rdi, r12
        mov rsi, r13
        xor edx, edx
        call drflac_oggbs__seek_physical
        jmp flac_library_LBB4_13
flac_library_LBB4_22:
        movzx eax, byte[r12 + 364]
        mov rcx, qword[r12 + 24]
        mov edx, dword[r12 + 628]
        add rdx, rax
        neg rdx
        lea rsi, [rcx + rdx]
        add rsi, -27
        mov rdi, r12
        xor edx, edx
        call drflac_oggbs__seek_physical
        test eax, eax
        je flac_library_LBB4_13
        mov rdi, r12
        xor esi, esi
        call drflac_oggbs__goto_next_page
        test eax, eax
        je flac_library_LBB4_13
        lea r12, [rbx + 72]
        mov r13, qword[rbp - 56]
flac_library_LBB4_25:
        mov qword[rbp - 56], r13
        lea rax, [r13 + 1]
        mov qword[rbp - 48], rax
flac_library_LBB4_26:
        movzx esi, byte[rbx + 53]
        mov rdi, r15
        mov rdx, r12
        call drflac__read_next_flac_frame_header
        test eax, eax
        je flac_library_LBB4_13
        mov rax, qword[r12]
        test rax, rax
        jne flac_library_LBB4_29
        mov ecx, dword[rbx + 80]
        movzx eax, word[rbx + 54]
        imul rax, rcx
flac_library_LBB4_29:
        movzx edx, word[rbx + 88]
        add rdx, rax
        sub rdx, 1
        mov ecx, 0
        cmovb rdx, rcx
        mov rcx, qword[rbx + 56]
        mov r13, qword[rbp - 48]
        sub r13, rax
        add r13, rdx
        cmp r14, rcx
        jne flac_library_LBB4_33
        cmp r13, rcx
        je flac_library_LBB4_31
flac_library_LBB4_33:
        mov rdi, rbx
        cmp r14, r13
        jae flac_library_LBB4_38
        call drflac__decode_flac_frame
        cmp eax, -128
        je flac_library_LBB4_26
        jmp flac_library_LBB4_35
flac_library_LBB4_38:
        call drflac__seek_flac_frame
        cmp eax, -128
        je flac_library_LBB4_26
        test eax, eax
        jne flac_library_LBB4_13
        jmp flac_library_LBB4_25
flac_library_LBB4_94:
        movzx eax, byte[rbx + 52]
        imul rax, qword[rbx + 56]
        movzx ecx, byte[rbx + 53]
        imul rcx, rax
        cvtsi2ss xmm0, rcx
        mulss xmm0, dword[flac_library_LCPI4_0]
        mov rdx, qword[rbx + 240]
        cvttss2si rax, xmm0
        mov rsi, rax
        subss xmm0, dword[flac_library_LCPI4_1]
        cvttss2si rcx, xmm0
        sar rsi, 63
        and rcx, rsi
        or rcx, rax
        add rcx, rdx
        mov rdi, rbx
        mov rsi, r14
        call drflac__seek_to_pcm_frame__binary_search_internal
        mov r13b, 1
        test eax, eax
        jne flac_library_LBB4_78
flac_library_LBB4_95:
        test byte[rbx + 296], 4
        jne flac_library_LBB4_13
        mov r13, qword[rbx + 232]
        cmp r14, r13
        jae flac_library_LBB4_97
        mov rdi, rbx
        call drflac__seek_to_first_frame
        test eax, eax
        je flac_library_LBB4_13
        lea rdi, [rbx + 304]
        movzx esi, byte[rbx + 53]
        lea rdx, [rbx + 72]
flac_library_LBB4_111:
        call drflac__read_next_flac_frame_header
        xor r13d, r13d
        test eax, eax
        je flac_library_LBB4_78
        mov cl, 1
        jmp flac_library_LBB4_99
flac_library_LBB4_97:
        test r13, r13
        jne flac_library_LBB4_98
        cmp dword[rbx + 96], 0
        je flac_library_LBB4_110
        xor r13d, r13d
flac_library_LBB4_98:
        xor ecx, ecx
flac_library_LBB4_99:
        lea r15, [rbx + 72]
        lea rax, [rbx + 304]
        mov qword[rbp - 48], rax
flac_library_LBB4_100:
        mov rax, qword[r15]
        test rax, rax
        jne flac_library_LBB4_102
        mov edx, dword[rbx + 80]
        movzx eax, word[rbx + 54]
        imul rax, rdx
flac_library_LBB4_102:
        movzx edx, word[rbx + 88]
        add rdx, rax
        sub rdx, 1
        mov esi, 0
        cmovb rdx, rsi
        mov rsi, r13
        sub rsi, rax
        lea r12, [rsi + rdx]
        inc r12
        cmp r14, r12
        jae flac_library_LBB4_115
        test cl, 1
        je flac_library_LBB4_106
        mov rdi, rbx
        call drflac__decode_flac_frame
        cmp eax, -128
        jne flac_library_LBB4_105
        jmp flac_library_LBB4_122
flac_library_LBB4_115:
        test cl, 1
        je flac_library_LBB4_118
        mov rdi, rbx
        call drflac__seek_flac_frame
        cmp eax, -128
        je flac_library_LBB4_122
        test eax, eax
        jne flac_library_LBB4_13
        jmp flac_library_LBB4_119
flac_library_LBB4_118:
        mov eax, dword[rbx + 96]
        add r13, rax
        and dword[rbx + 96], 0
        mov r12, r13
flac_library_LBB4_119:
        mov rax, qword[rbx + 56]
        cmp r14, rax
        jne flac_library_LBB4_120
        mov r13, r12
        cmp r12, rax
        je flac_library_LBB4_93
        jmp flac_library_LBB4_122
flac_library_LBB4_120:
        mov r13, r12
flac_library_LBB4_122:
        movzx esi, byte[rbx + 53]
        mov rdi, qword[rbp - 48]
        mov rdx, r15
        call drflac__read_next_flac_frame_header
        mov cl, 1
        test eax, eax
        je flac_library_LBB4_13
        jmp flac_library_LBB4_100
flac_library_LBB4_105:
        test eax, eax
        jne flac_library_LBB4_13
flac_library_LBB4_106:
        mov r15, r14
        sub r15, r13
flac_library_LBB4_107:
        mov rdi, rbx
        mov rsi, r15
        call drflac__seek_forward_by_pcm_frames
        cmp rax, r15
        sete r13b
        jmp flac_library_LBB4_78
flac_library_LBB4_31:
        mov rdi, rbx
        call drflac__decode_flac_frame
        test eax, eax
        jne flac_library_LBB4_13
        and dword[rbx + 96], 0
flac_library_LBB4_93:
        mov r13b, 1
        jmp flac_library_LBB4_78
flac_library_LBB4_35:
        test eax, eax
        jne flac_library_LBB4_13
        mov r13b, 1
        mov r15, r14
        mov rax, qword[rbp - 56]
        sub r15, rax
        je flac_library_LBB4_78
        mov qword[rbx + 232], rax
        jmp flac_library_LBB4_107
flac_library_LBB4_13:
        xor r13d, r13d
flac_library_LBB4_78:
        movzx eax, r13b
        mov qword[rbx + 232], r14
flac_library_LBB4_79:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB4_110:
        lea rdx, [rbx + 72]
        lea rdi, [rbx + 304]
        movzx esi, byte[rbx + 53]
        jmp flac_library_LBB4_111
flac_library_LBB4_50:
        test rax, rax
        je flac_library_LBB4_60
        movzx r8d, byte[rbx + 52]
        imul rax, r8
        movzx r8d, byte[rbx + 53]
        imul r8, rax
        cvtsi2ss xmm0, r8
        mulss xmm0, dword[flac_library_LCPI4_0]
        cvttss2si rax, xmm0
        mov r8, rax
        sar r8, 63
        subss xmm0, dword[flac_library_LCPI4_1]
        cvttss2si r15, xmm0
        and r15, r8
        or r15, rax
        add r15, rsi
        mov r8, qword[rcx + r12 + 8]
        dec edx
        cmp edi, edx
        jae flac_library_LBB4_55
        inc edi
        imul rdx, rdi, 18
        mov rax, qword[rcx + rdx + 8]
        cmp r8, rax
        jae flac_library_LBB4_83
        add rcx, rdx
        cmp word[rcx + 16], 0
        je flac_library_LBB4_83
        cmp qword[rcx], -1
        lea rax, [rsi + rax - 1]
        cmovne r15, rax
flac_library_LBB4_55:
        add r8, rsi
        lea r13, [rbx + 304]
        mov rdi, r13
        mov qword[rbp - 48], r8
        mov rsi, r8
        call drflac__seek_to_byte
        test eax, eax
        je flac_library_LBB4_60
        movzx esi, byte[rbx + 53]
        lea rax, [rbx + 72]
        mov rdi, r13
        mov r13, rax
        mov rdx, rax
        call drflac__read_next_flac_frame_header
        test eax, eax
        je flac_library_LBB4_60
        mov rax, qword[r13]
        test rax, rax
        jne flac_library_LBB4_59
        mov ecx, dword[rbx + 80]
        movzx eax, word[rbx + 54]
        imul rax, rcx
flac_library_LBB4_59:
        mov qword[rbx + 232], rax
        mov rdi, rbx
        mov rsi, r14
        mov rdx, qword[rbp - 48]
        mov rcx, r15
        call drflac__seek_to_pcm_frame__binary_search_internal
        mov r13b, 1
        test eax, eax
        jne flac_library_LBB4_78
flac_library_LBB4_60:
        mov rax, qword[rbx + 232]
        mov rcx, qword[rbx + 280]
        mov r15, qword[rcx + r12]
        cmp r14, rax
        jb flac_library_LBB4_68
        cmp r15, rax
        ja flac_library_LBB4_68
        test rax, rax
        je flac_library_LBB4_64
        xor ecx, ecx
        mov r15, rax
        jmp flac_library_LBB4_70
flac_library_LBB4_68:
        lea r13, [rbx + 304]
        mov rsi, qword[rcx + r12 + 8]
        add rsi, qword[rbx + 240]
        mov rdi, r13
        call drflac__seek_to_byte
        test eax, eax
        je flac_library_LBB4_83
        movzx esi, byte[rbx + 53]
        lea rdx, [rbx + 72]
        mov rdi, r13
        call drflac__read_next_flac_frame_header
        mov cl, 1
        test eax, eax
        je flac_library_LBB4_83
        jmp flac_library_LBB4_70
flac_library_LBB4_64:
        cmp dword[rbx + 96], 0
        je flac_library_LBB4_66
        xor r15d, r15d
        xor ecx, ecx
        jmp flac_library_LBB4_70
flac_library_LBB4_66:
        lea rdx, [rbx + 72]
        lea rdi, [rbx + 304]
        movzx esi, byte[rbx + 53]
        call drflac__read_next_flac_frame_header
        test eax, eax
        je flac_library_LBB4_83
        mov cl, 1
        xor r15d, r15d
flac_library_LBB4_70:
        lea r12, [rbx + 72]
        lea rax, [rbx + 304]
        mov qword[rbp - 48], rax
flac_library_LBB4_71:
        mov rax, qword[r12]
        test rax, rax
        jne flac_library_LBB4_73
        mov edx, dword[rbx + 80]
        movzx eax, word[rbx + 54]
        imul rax, rdx
flac_library_LBB4_73:
        movzx edx, word[rbx + 88]
        add rdx, rax
        sub rdx, 1
        mov esi, 0
        cmovb rdx, rsi
        mov rsi, r15
        sub rsi, rax
        lea r13, [rsi + rdx]
        inc r13
        cmp r14, r13
        jae flac_library_LBB4_80
        test cl, 1
        je flac_library_LBB4_77
        mov rdi, rbx
        call drflac__decode_flac_frame
        cmp eax, -128
        jne flac_library_LBB4_76
        jmp flac_library_LBB4_91
flac_library_LBB4_80:
        test cl, 1
        je flac_library_LBB4_88
        mov rdi, rbx
        call drflac__seek_flac_frame
        cmp eax, -128
        je flac_library_LBB4_91
        test eax, eax
        jne flac_library_LBB4_83
        jmp flac_library_LBB4_89
flac_library_LBB4_88:
        mov eax, dword[rbx + 96]
        add r15, rax
        and dword[rbx + 96], 0
        mov r13, r15
flac_library_LBB4_89:
        mov rax, qword[rbx + 56]
        cmp r14, rax
        jne flac_library_LBB4_90
        mov r15, r13
        cmp r13, rax
        je flac_library_LBB4_93
        jmp flac_library_LBB4_91
flac_library_LBB4_90:
        mov r15, r13
flac_library_LBB4_91:
        movzx esi, byte[rbx + 53]
        mov rdi, qword[rbp - 48]
        mov rdx, r12
        call drflac__read_next_flac_frame_header
        mov cl, 1
        test eax, eax
        jne flac_library_LBB4_71
        jmp flac_library_LBB4_83
flac_library_LBB4_76:
        test eax, eax
        jne flac_library_LBB4_83
flac_library_LBB4_77:
        mov r12, r14
        sub r12, r15
        mov rdi, rbx
        mov rsi, r12
        call drflac__seek_forward_by_pcm_frames
        mov r13b, 1
        cmp rax, r12
        jne flac_library_LBB4_83
        jmp flac_library_LBB4_78
drflac_open_with_metadata_private:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 70632
        mov qword[rbp - 88], r9
        mov r14, rcx
        mov dword[rbp - 56], edx
        test rdi, rdi
        sete al
        mov qword[rbp - 72], rsi
        test rsi, rsi
        sete cl
        or cl, al
        je flac_library_LBB5_1
flac_library_LBB5_19:
        xor r15d, r15d
flac_library_LBB5_20:
        mov rax, r15
        add rsp, 70632
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB5_1:
        mov rbx, r8
        mov r13, rdi
        lea r15, [rbp - 4720]
        mov edx, 4592
        mov rdi, r15
        xor esi, esi
        call memset
        mov qword[r15], r13
        mov rax, qword[rbp - 72]
        mov qword[r15 + 8], rax
        and qword[r15 + 16], 0
        mov edx, dword[rbp - 56]
        mov dword[r15 + 24], edx
        mov qword[r15 + 32], r14
        mov qword[r15 + 40], rbx
        lea rcx, [rbp - 4632]
        mov qword[rcx], r13
        mov qword[rcx + 8], rax
        mov qword[rcx + 16], r14
        mov rax, 274877907456
        mov qword[rcx + 40], rax
        and qword[rcx + 4144], 0
        xorps xmm0, xmm0
        movups dqword[rcx + 24], xmm0
        and qword[rcx + 4160], 0
        and dword[rcx + 4168], 0
        xor eax, eax
        cmp edx, 2
        setne al
        mov dword[rbp - 64], eax
        lea r15, [rbp - 44]
        push 4
        pop r12
flac_library_LBB5_2:
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        call r13
        cmp rax, 4
        jne flac_library_LBB5_19
        add qword[rbp - 4648], 4
        mov dl, byte[rbp - 44]
        mov cl, byte[rbp - 43]
        mov al, byte[rbp - 42]
        cmp dl, 73
        jne flac_library_LBB5_9
        cmp cl, 68
        jne flac_library_LBB5_9
        cmp al, 51
        jne flac_library_LBB5_9
        mov rdi, r14
        lea rsi, [rbp - 70664]
        push 6
        pop rdx
        call r13
        cmp rax, 6
        jne flac_library_LBB5_19
        add qword[rbp - 4648], 6
        mov bl, byte[rbp - 70663]
        lea rdi, [rbp - 76]
        lea rsi, [rbp - 70662]
        mov rdx, r12
        call memcpy
        mov eax, dword[rbp - 76]
        bswap eax
        mov ecx, eax
        shr ecx, 3
        and ecx, 266338304
        mov edx, eax
        shr edx, 2
        and edx, 2080768
        mov esi, eax
        shr esi, 1
        and esi, 16256
        and eax, 127
        or eax, edx
        or eax, ecx
        lea ecx, [rax + rsi]
        test bl, 16
        lea esi, [rsi + rax + 10]
        cmove esi, ecx
        mov dword[rbp - 76], esi
        mov rdi, r14
        push 1
        pop rdx
        call qword[rbp - 72]
        test eax, eax
        je flac_library_LBB5_19
        mov eax, dword[rbp - 76]
        add qword[rbp - 4648], rax
        jmp flac_library_LBB5_2
flac_library_LBB5_9:
        mov esi, edx
        xor sil, 102
        mov edi, ecx
        xor dil, 76
        or dil, sil
        mov r8d, eax
        xor r8b, 97
        or r8b, dil
        mov sil, byte[rbp - 41]
        mov edi, esi
        xor dil, 67
        or dil, r8b
        jne flac_library_LBB5_11
flac_library_LBB5_10:
        lea rdi, [rbp - 4720]
        mov rsi, r13
        mov rdx, r14
        mov ecx, dword[rbp - 64]
        call drflac__init_private__native
        jmp flac_library_LBB5_13
flac_library_LBB5_11:
        xor dl, 79
        xor cl, 103
        or cl, dl
        xor al, 103
        or al, cl
        xor sil, 83
        or sil, al
        jne flac_library_LBB5_16
flac_library_LBB5_12:
        lea rdi, [rbp - 4720]
        mov rsi, r13
        mov rdx, qword[rbp - 72]
        mov rcx, r14
        call drflac__init_private__ogg
flac_library_LBB5_13:
        test eax, eax
        je flac_library_LBB5_19
        mov rax, qword[rbp - 88]
        test rax, rax
        je flac_library_LBB5_15
        mov rcx, qword[rax + 24]
        test rcx, rcx
        je flac_library_LBB5_19
        mov rdx, qword[rax + 16]
        mov r15, qword[rax + 8]
        mov rsi, rax
        mov rax, r15
        or rax, rdx
        je flac_library_LBB5_19
        mov qword[rbp - 120], rdx
        mov qword[rbp - 96], rcx
        mov rax, qword[rsi]
        mov qword[rbp - 64], rax
        jmp flac_library_LBB5_24
flac_library_LBB5_16:
        cmp dword[rbp - 56], 2
        je flac_library_LBB5_19
        mov eax, dword[rbp - 56]
        cmp eax, 1
        je flac_library_LBB5_12
        test eax, eax
        jne flac_library_LBB5_19
        jmp flac_library_LBB5_10
flac_library_LBB5_15:
        lea r15, [drflac__malloc_default]
        lea rax, [drflac__realloc_default]
        mov qword[rbp - 120], rax
        lea rax, [drflac__free_default]
        mov qword[rbp - 96], rax
        mov qword[rbp - 64], 0
flac_library_LBB5_24:
        movzx eax, word[rbp - 4656]
        mov ecx, eax
        and ecx, 15
        shr eax, 4
        cmp ecx, 1
        sbb eax, -1
        movzx ecx, byte[rbp - 4668]
        imul ecx, eax
        shl ecx, 6
        lea eax, [rcx + 4552]
        mov qword[rbp - 112], rcx
        add ecx, 70496
        cmp dword[rbp - 4696], 1
        cmovne ecx, eax
        mov dword[rbp - 100], ecx
        lea rbx, [rbp - 70664]
        mov edx, 65944
        mov rdi, rbx
        xor esi, esi
        call memset
        mov edx, dword[rbp - 4696]
        cmp edx, 1
        jne flac_library_LBB5_26
        lea rax, [rbp - 70616]
        mov qword[rax - 48], r13
        mov rcx, qword[rbp - 72]
        mov qword[rax - 40], rcx
        mov qword[rax - 32], r14
        lea rsi, [rbp - 416]
        mov rcx, qword[rsi - 8]
        mov qword[rax - 24], rcx
        mov qword[rax - 16], rcx
        mov ecx, dword[rsi - 16]
        mov dword[rax - 8], ecx
        mov ecx, 288
        mov rdi, rax
        rep movsb
        and dword[rax + 576], 0
flac_library_LBB5_26:
        cmp dword[rbp - 4636], 0
        je flac_library_LBB5_27
        mov qword[rbp - 128], r15
        cmp edx, 1
        lea rax, [drflac__on_read_ogg]
        cmove r13, rax
        lea rax, [drflac__on_seek_ogg]
        mov rcx, qword[rbp - 72]
        cmove rcx, rax
        mov qword[rbp - 72], rcx
        cmove r14, rbx
        push 42
        pop r12
        mov qword[rbp - 56], 0
        mov qword[rbp - 88], 0
flac_library_LBB5_29:
        mov rdi, r14
        lea rsi, [rbp - 44]
        push 4
        pop rdx
        call r13
        cmp rax, 4
        jne flac_library_LBB5_19
        mov ebx, dword[rbp - 44]
        bswap ebx
        mov eax, ebx
        shr eax, 24
        mov ecx, eax
        and cl, 127
        mov esi, ebx
        and esi, 16777215
        add r12, 4
        mov r15d, esi
        cmp cl, 6
        je flac_library_LBB5_41
        and eax, 127
        mov ecx, esi
        mov rdx, r12
        cmp eax, 3
        je flac_library_LBB5_36
        cmp eax, 4
        je flac_library_LBB5_39
        cmp eax, 5
        je flac_library_LBB5_40
        cmp eax, 2
        jne flac_library_LBB5_35
        cmp esi, 4
        jb flac_library_LBB5_19
        jmp flac_library_LBB5_42
flac_library_LBB5_40:
        cmp esi, 396
        jb flac_library_LBB5_19
        jmp flac_library_LBB5_42
flac_library_LBB5_39:
        cmp esi, 8
        jb flac_library_LBB5_19
        jmp flac_library_LBB5_42
flac_library_LBB5_35:
        mov rax, qword[rbp - 56]
        mov ecx, eax
        mov rdx, qword[rbp - 88]
flac_library_LBB5_36:
        mov qword[rbp - 88], rdx
        mov eax, ecx
        mov qword[rbp - 56], rax
        test esi, esi
        jne flac_library_LBB5_42
        jmp flac_library_LBB5_37
flac_library_LBB5_41:
        cmp esi, 32
        jb flac_library_LBB5_19
flac_library_LBB5_42:
        mov rdi, r14
        push 1
        pop rdx
        call qword[rbp - 72]
        test eax, eax
        je flac_library_LBB5_43
flac_library_LBB5_37:
        add r12, r15
        test ebx, ebx
        jns flac_library_LBB5_29
        jmp flac_library_LBB5_44
flac_library_LBB5_27:
        mov qword[rbp - 56], 0
        push 42
        pop r12
        mov qword[rbp - 88], 0
        mov eax, dword[rbp - 100]
        jmp flac_library_LBB5_45
flac_library_LBB5_43:
        add r12, r15
flac_library_LBB5_44:
        mov eax, dword[rbp - 100]
        add eax, dword[rbp - 56]
        mov r15, qword[rbp - 128]
flac_library_LBB5_45:
        mov esi, eax
        test r15, r15
        mov r14, qword[rbp - 64]
        mov rbx, qword[rbp - 120]
        je flac_library_LBB5_47
        mov rdi, rsi
        mov rsi, r14
        mov r13, r15
        call r15
        jmp flac_library_LBB5_49
flac_library_LBB5_47:
        test rbx, rbx
        je flac_library_LBB5_19
        mov r13, r15
        xor edi, edi
        mov rdx, r14
        call rbx
flac_library_LBB5_49:
        mov r15, rax
        test rax, rax
        je flac_library_LBB5_19
        mov edx, 4488
        mov rdi, r15
        xor esi, esi
        call memset
        mov rdx, r14
        lea r14, [r15 + 304]
        mov ecx, 4176
        mov rdi, r14
        lea rsi, [rbp - 4632]
        rep movsb
        mov rax, qword[rbp - 4704]
        mov qword[r15], rax
        mov rax, qword[rbp - 4680]
        mov qword[r15 + 8], rax
        movzx eax, word[rbp - 4656]
        mov word[r15 + 54], ax
        mov eax, dword[rbp - 4672]
        mov dword[r15 + 48], eax
        mov al, byte[rbp - 4668]
        mov byte[r15 + 52], al
        mov al, byte[rbp - 4667]
        mov byte[r15 + 53], al
        mov rax, qword[rbp - 4664]
        mov qword[r15 + 56], rax
        mov eax, dword[rbp - 4696]
        mov dword[r15 + 64], eax
        mov qword[rbp - 64], rdx
        mov qword[r15 + 16], rdx
        mov qword[r15 + 24], r13
        mov qword[r15 + 32], rbx
        mov rcx, qword[rbp - 96]
        mov qword[r15 + 40], rcx
        lea r8, [r15 + 4543]
        and r8, -64
        mov qword[r15 + 272], r8
        cmp eax, 1
        jne flac_library_LBB5_57
        mov eax, dword[rbp - 112]
        mov ecx, dword[rbp - 56]
        add rcx, rax
        add r8, rcx
        lea rsi, [rbp - 70664]
        mov ecx, 65944
        mov rdi, r8
        rep movsb
        lea rax, [drflac__on_read_ogg]
        mov qword[r15 + 304], rax
        lea rax, [drflac__on_seek_ogg]
        mov qword[r15 + 312], rax
        mov qword[r15 + 320], r8
        mov qword[r15 + 288], r8
        mov qword[r15 + 240], r12
flac_library_LBB5_52:
        and qword[r15 + 280], 0
        and dword[r15 + 68], 0
        jmp flac_library_LBB5_53
flac_library_LBB5_57:
        mov qword[r15 + 240], r12
        mov rsi, qword[rbp - 88]
        test rsi, rsi
        je flac_library_LBB5_53
        push 18
        pop rcx
        mov rbx, qword[rbp - 56]
        mov eax, ebx
        xor edx, edx
        div ecx
        mov dword[r15 + 68], eax
        mov eax, dword[rbp - 112]
        add r8, rax
        mov qword[r15 + 280], r8
        mov rdi, qword[r15 + 320]
        xor edx, edx
        call qword[r15 + 312]
        test eax, eax
        je flac_library_LBB5_52
        mov rsi, qword[r15 + 280]
        mov rdi, qword[r15 + 320]
        mov ebx, ebx
        mov rdx, rbx
        call qword[r15 + 304]
        cmp rax, rbx
        jne flac_library_LBB5_63
        mov eax, dword[r15 + 68]
        imul rax, rax, 18
        xor ecx, ecx
flac_library_LBB5_61:
        cmp rax, rcx
        je flac_library_LBB5_64
        mov rdx, qword[r15 + 280]
        mov rsi, qword[rdx + rcx]
        mov rdi, qword[rdx + rcx + 8]
        bswap rsi
        mov qword[rdx + rcx], rsi
        bswap rdi
        mov qword[rdx + rcx + 8], rdi
        rol word[rdx + rcx + 16], 8
        add rcx, 18
        jmp flac_library_LBB5_61
flac_library_LBB5_63:
        and qword[r15 + 280], 0
        and dword[r15 + 68], 0
flac_library_LBB5_64:
        mov rdi, qword[r15 + 320]
        mov esi, dword[r15 + 240]
        xor edx, edx
        call qword[r15 + 312]
        test eax, eax
        mov rax, qword[rbp - 96]
        je flac_library_LBB5_65
flac_library_LBB5_53:
        cmp dword[rbp - 4640], 0
        jne flac_library_LBB5_20
        lea rbx, [r15 + 72]
        mov rax, qword[rbp - 440]
        mov qword[r15 + 88], rax
        movups xmm0, dqword[rbp - 456]
        movups dqword[r15 + 72], xmm0
flac_library_LBB5_55:
        mov rdi, r15
        call drflac__decode_flac_frame
        cmp eax, -128
        jne flac_library_LBB5_56
        movzx esi, byte[r15 + 53]
        mov rdi, r14
        mov rdx, rbx
        call drflac__read_next_flac_frame_header
        test eax, eax
        jne flac_library_LBB5_55
        jmp flac_library_LBB5_67
flac_library_LBB5_56:
        test eax, eax
        je flac_library_LBB5_20
flac_library_LBB5_67:
        mov rdi, r15
        mov rsi, qword[rbp - 64]
        call qword[rbp - 96]
        jmp flac_library_LBB5_19
flac_library_LBB5_65:
        mov rdi, r15
        mov rsi, qword[rbp - 64]
        call rax
        jmp flac_library_LBB5_19
drflac__malloc_default:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        xor edi, edi
        pop rbp
        jmp resize
drflac__realloc_default:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp resize
drflac__free_default:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp resize
drflac__on_read_ogg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12, rdx
        mov r15, rsi
        mov r14, rdi
        lea rax, [rdi + 632]
        mov qword[rbp - 48], rax
        xor r13d, r13d
flac_library_LBB9_1:
        mov rbx, r12
        sub rbx, r13
        jbe flac_library_LBB9_7
        mov edx, dword[r14 + 624]
        cmp rbx, rdx
        jbe flac_library_LBB9_3
        test rdx, rdx
        je flac_library_LBB9_6
        mov esi, dword[r14 + 628]
        sub esi, edx
        add rsi, qword[rbp - 48]
        mov rdi, r15
        call memcpy
        mov eax, dword[r14 + 624]
        add r13, rax
        add r15, rax
        and dword[r14 + 624], 0
flac_library_LBB9_6:
        mov rdi, r14
        xor esi, esi
        call drflac_oggbs__goto_next_page
        test eax, eax
        jne flac_library_LBB9_1
        jmp flac_library_LBB9_7
flac_library_LBB9_3:
        mov eax, dword[r14 + 628]
        sub eax, edx
        mov rsi, qword[rbp - 48]
        add rsi, rax
        mov rdi, r15
        mov rdx, rbx
        call memcpy
        sub dword[r14 + 624], ebx
        mov r13, r12
flac_library_LBB9_7:
        mov rax, r13
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__on_seek_ogg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, esi
        mov r14, rdi
        test edx, edx
        je flac_library_LBB10_5
flac_library_LBB10_1:
        xor r12d, r12d
        push 1
        pop rbx
flac_library_LBB10_2:
        mov ecx, r15d
        sub ecx, r12d
        jle flac_library_LBB10_11
        mov eax, dword[r14 + 624]
        mov edx, eax
        sub edx, ecx
        jae flac_library_LBB10_4
        test eax, eax
        je flac_library_LBB10_9
        add r12d, eax
        and dword[r14 + 624], 0
flac_library_LBB10_9:
        mov rdi, r14
        mov esi, ebx
        call drflac_oggbs__goto_next_page
        test eax, eax
        jne flac_library_LBB10_2
        xor ebx, ebx
        jmp flac_library_LBB10_11
flac_library_LBB10_5:
        movsxd rsi, dword[r14 + 32]
        xor ebx, ebx
        mov rdi, r14
        xor edx, edx
        call drflac_oggbs__seek_physical
        test eax, eax
        je flac_library_LBB10_11
        push 1
        pop rsi
        mov rdi, r14
        call drflac_oggbs__goto_next_page
        test eax, eax
        jne flac_library_LBB10_1
        jmp flac_library_LBB10_11
flac_library_LBB10_4:
        mov dword[r14 + 624], edx
flac_library_LBB10_11:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
drflac__decode_flac_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov rbx, rdi
        add rdi, 104
        mov edx, 128
        mov qword[rbp - 112], rdi
        xor esi, esi
        call memset
        movzx eax, word[rbx + 88]
        push -1
        pop r14
        cmp ax, word[rbx + 54]
        ja flac_library_LBB11_43
        movsx rax, byte[rbx + 90]
        lea rcx, [flac_library_L__const_drflac__get_channel_count_from_channel_assignment_lookup]
        movzx eax, byte[rax + rcx]
        mov qword[rbp - 104], rax
        cmp al, byte[rbx + 52]
        jne flac_library_LBB11_43
        lea rax, [rbx + 304]
        mov qword[rbp - 56], rax
        mov qword[rbp - 72], 0
        xor r14d, r14d
        mov qword[rbp - 80], rbx
flac_library_LBB11_3:
        cmp r14, qword[rbp - 104]
        je flac_library_LBB11_44
        mov r15, qword[rbx + 272]
        movzx r13d, word[rbx + 88]
        mov r12, r14
        shl r12, 4
        add r12, qword[rbp - 112]
        mov rdi, qword[rbp - 56]
        mov rsi, r12
        call drflac__read_subframe_header
        test eax, eax
        je flac_library_LBB11_41
        mov rax, rbx
        movzx ebx, byte[rbx + 91]
        mov al, byte[rax + 90]
        cmp al, 8
        jne flac_library_LBB11_8
        cmp r14, 1
        je flac_library_LBB11_9
flac_library_LBB11_7:
        cmp al, 9
        sete al
        test r14, r14
        sete cl
        and cl, al
        movzx eax, cl
        add ebx, eax
        jmp flac_library_LBB11_10
flac_library_LBB11_8:
        cmp al, 10
        sete cl
        cmp r14, 1
        sete dl
        test dl, cl
        je flac_library_LBB11_7
flac_library_LBB11_9:
        inc ebx
flac_library_LBB11_10:
        movzx eax, byte[r12 + 1]
        sub ebx, eax
        jbe flac_library_LBB11_41
        mov rax, r14
        imul rax, r13
        lea rcx, [r15 + 4*rax]
        mov qword[r12 + 8], rcx
        movzx eax, byte[r12]
        cmp eax, 32
        je flac_library_LBB11_23
        cmp eax, 1
        je flac_library_LBB11_19
        cmp eax, 8
        je flac_library_LBB11_27
        test eax, eax
        jne flac_library_LBB11_41
        mov rax, qword[rbp - 80]
        movzx r12d, word[rax + 88]
        mov rdi, qword[rbp - 56]
        mov esi, ebx
        lea rdx, [rbp - 240]
        call drflac__read_int32
        test eax, eax
        je flac_library_LBB11_39
        mov eax, dword[rbp - 240]
        imul r13, qword[rbp - 72]
        add r15, r13
        xor ecx, ecx
flac_library_LBB11_17:
        cmp r12, rcx
        je flac_library_LBB11_39
        mov dword[r15 + 4*rcx], eax
        inc rcx
        jmp flac_library_LBB11_17
flac_library_LBB11_19:
        mov rax, qword[rbp - 80]
        movzx r12d, word[rax + 88]
        imul r13, qword[rbp - 72]
        add r15, r13
        xor r13d, r13d
flac_library_LBB11_20:
        cmp r12, r13
        je flac_library_LBB11_39
        mov rdi, qword[rbp - 56]
        mov esi, ebx
        lea rdx, [rbp - 240]
        call drflac__read_int32
        test eax, eax
        je flac_library_LBB11_39
        mov eax, dword[rbp - 240]
        mov dword[r15 + 4*r13], eax
        inc r13
        jmp flac_library_LBB11_20
flac_library_LBB11_23:
        mov qword[rbp - 88], rcx
        mov rax, qword[rbp - 80]
        movzx eax, word[rax + 88]
        mov dword[rbp - 96], eax
        movzx r12d, byte[r12 + 2]
        imul r13, qword[rbp - 72]
        add r15, r13
        xor r13d, r13d
flac_library_LBB11_24:
        cmp r12, r13
        je flac_library_LBB11_31
        mov rdi, qword[rbp - 56]
        mov esi, ebx
        lea rdx, [rbp - 240]
        call drflac__read_int32
        test eax, eax
        je flac_library_LBB11_39
        mov eax, dword[rbp - 240]
        mov dword[r15 + 4*r13], eax
        inc r13
        jmp flac_library_LBB11_24
flac_library_LBB11_27:
        mov qword[rbp - 88], rcx
        mov rax, qword[rbp - 80]
        movzx eax, word[rax + 88]
        mov dword[rbp - 60], eax
        movzx r12d, byte[r12 + 2]
        imul r13, qword[rbp - 72]
        add r15, r13
        xor r13d, r13d
flac_library_LBB11_28:
        cmp r12, r13
        je flac_library_LBB11_37
        mov rdi, qword[rbp - 56]
        mov esi, ebx
        lea rdx, [rbp - 240]
        call drflac__read_int32
        test eax, eax
        je flac_library_LBB11_39
        mov eax, dword[rbp - 240]
        mov dword[r15 + 4*r13], eax
        inc r13
        jmp flac_library_LBB11_28
flac_library_LBB11_31:
        mov rdi, qword[rbp - 56]
        push 4
        pop rsi
        lea rdx, [rbp - 41]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB11_39
        mov r13b, byte[rbp - 41]
        cmp r13b, 15
        je flac_library_LBB11_39
        mov rdi, qword[rbp - 56]
        push 5
        pop rsi
        lea r15, [rbp - 240]
        mov rdx, r15
        call drflac__read_int32
        test eax, eax
        je flac_library_LBB11_39
        inc r13b
        mov eax, dword[rbp - 240]
        mov dword[rbp - 92], eax
        mov edx, 128
        mov rdi, r15
        xor esi, esi
        call memset
        movzx eax, r13b
        mov dword[rbp - 60], eax
        lea r13, [4*r12 + 4]
        xor ecx, ecx
flac_library_LBB11_35:
        lea r15, [rcx + 4]
        cmp r13, r15
        je flac_library_LBB11_40
        lea rdx, [rcx + rbp]
        add rdx, -240
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 60]
        call drflac__read_int32
        mov rcx, r15
        test eax, eax
        jne flac_library_LBB11_35
        jmp flac_library_LBB11_39
flac_library_LBB11_37:
        mov r9d, r12d
        shl r9d, 4
        lea rax, [drflac__decode_samples__fixed.lpcCoefficientsTable]
        add r9, rax
        mov rax, qword[rbp - 88]
        mov qword[rsp], rax
        mov rdi, qword[rbp - 56]
        mov esi, ebx
        mov edx, dword[rbp - 60]
        mov ecx, r12d
        xor r8d, r8d
flac_library_LBB11_38:
        call drflac__decode_samples_with_residual
flac_library_LBB11_39:
        inc r14
        add qword[rbp - 72], 4
        mov rbx, qword[rbp - 80]
        jmp flac_library_LBB11_3
flac_library_LBB11_40:
        movsx r8d, byte[rbp - 92]
        mov rax, qword[rbp - 88]
        mov qword[rsp], rax
        mov rdi, qword[rbp - 56]
        mov esi, ebx
        mov edx, dword[rbp - 96]
        mov ecx, r12d
        lea r9, [rbp - 240]
        jmp flac_library_LBB11_38
flac_library_LBB11_41:
        push -1
flac_library_LBB11_42:
        pop r14
flac_library_LBB11_43:
        mov eax, r14d
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB11_44:
        mov edx, dword[rbx + 348]
        mov esi, edx
        neg esi
        push -53
        pop r14
        and esi, 7
        je flac_library_LBB11_47
        lea rdx, [rbp - 240]
        mov rdi, qword[rbp - 56]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB11_43
        mov edx, dword[rbx + 348]
flac_library_LBB11_47:
        mov rsi, rbx
        movzx ebx, word[rbx + 4456]
        mov rax, qword[rsi + 4464]
        cmp edx, 64
        jne flac_library_LBB11_57
        mov r15, rsi
        mov ecx, dword[rsi + 4472]
        cmp ecx, 7
        je flac_library_LBB11_71
        cmp ecx, 1
        je flac_library_LBB11_65
        cmp ecx, 2
        je flac_library_LBB11_66
        cmp ecx, 3
        je flac_library_LBB11_67
        cmp ecx, 4
        je flac_library_LBB11_68
        cmp ecx, 5
        je flac_library_LBB11_69
        cmp ecx, 6
        je flac_library_LBB11_70
        test ecx, ecx
        jne flac_library_LBB11_72
        mov rcx, rax
        shr rcx, 56
        movzx esi, bx
        mov edx, ebx
        shl edx, 8
        shr esi, 8
        xor esi, ecx
        lea rcx, [drflac__crc16_table]
        movzx ebx, word[rcx + 2*rsi]
        xor edx, ebx
        mov rdi, rax
        shr rdi, 48
        shl ebx, 8
        movzx edx, dh
        xor edi, edx
        mov esi, 255
        and edi, esi
        movzx edx, word[rcx + 2*rdi]
        xor ebx, edx
        mov rdi, rax
        shr rdi, 40
        shl edx, 8
        movzx ebx, bh
        xor edi, ebx
        and edi, esi
        movzx ebx, word[rcx + 2*rdi]
        xor edx, ebx
        mov rdi, rax
        shr rdi, 32
        shl ebx, 8
        movzx edx, dh
        xor edi, edx
        and edi, esi
        movzx edx, word[rcx + 2*rdi]
        xor ebx, edx
        mov edi, eax
        shr edi, 24
        shl edx, 8
        movzx ebx, bh
        xor ebx, edi
        movzx edi, word[rcx + 2*rbx]
        xor edx, edi
        mov r8d, eax
        shr r8d, 16
        shl edi, 8
        movzx edx, dh
        xor edx, r8d
        and edx, esi
        movzx edx, word[rcx + 2*rdx]
        xor edi, eax
        xor edi, edx
        shl edx, 8
        shr edi, 8
        and edi, esi
        movzx ebx, word[rcx + 2*rdi]
        xor edx, ebx
        shl ebx, 8
        movzx edx, dh
        xor edx, eax
        and edx, esi
        xor bx, word[rcx + 2*rdx]
        mov word[r15 + 4456], bx
        jmp flac_library_LBB11_82
flac_library_LBB11_57:
        mov ecx, edx
        neg cl
        shr rax, cl
        shr edx, 3
        mov ecx, edx
        mov r15, rsi
        sub ecx, dword[rsi + 4472]
        cmp ecx, 8
        je flac_library_LBB11_73
        cmp ecx, 2
        je flac_library_LBB11_79
        cmp ecx, 3
        je flac_library_LBB11_78
        cmp ecx, 4
        je flac_library_LBB11_77
        cmp ecx, 5
        je flac_library_LBB11_76
        cmp ecx, 6
        je flac_library_LBB11_75
        cmp ecx, 7
        je flac_library_LBB11_74
        cmp ecx, 1
        je flac_library_LBB11_80
        jmp flac_library_LBB11_81
flac_library_LBB11_65:
        mov rcx, rax
        shr rcx, 48
        movzx edx, bx
        shl ebx, 8
        shr edx, 8
        xor ecx, edx
        movzx ecx, cl
        lea rdx, [drflac__crc16_table]
        xor bx, word[rdx + 2*rcx]
flac_library_LBB11_66:
        mov rcx, rax
        shr rcx, 40
        movzx edx, bx
        shl ebx, 8
        shr edx, 8
        xor ecx, edx
        movzx ecx, cl
        lea rdx, [drflac__crc16_table]
        xor bx, word[rdx + 2*rcx]
flac_library_LBB11_67:
        mov rcx, rax
        shr rcx, 32
        movzx edx, bx
        shl ebx, 8
        shr edx, 8
        xor ecx, edx
        movzx ecx, cl
        lea rdx, [drflac__crc16_table]
        xor bx, word[rdx + 2*rcx]
flac_library_LBB11_68:
        mov ecx, eax
        shr ecx, 24
        movzx edx, bx
        shl ebx, 8
        shr edx, 8
        xor edx, ecx
        lea rcx, [drflac__crc16_table]
        xor bx, word[rcx + 2*rdx]
flac_library_LBB11_69:
        mov ecx, eax
        shr ecx, 16
        movzx edx, bx
        shl ebx, 8
        shr edx, 8
        xor edx, ecx
        movzx ecx, dl
        lea rdx, [drflac__crc16_table]
        xor bx, word[rdx + 2*rcx]
flac_library_LBB11_70:
        mov ecx, eax
        xor ecx, ebx
        shl ebx, 8
        movzx ecx, ch
        lea rdx, [drflac__crc16_table]
        xor bx, word[rdx + 2*rcx]
flac_library_LBB11_71:
        movzx ecx, bx
        shl ebx, 8
        shr ecx, 8
        xor eax, ecx
        movzx eax, al
        lea rcx, [drflac__crc16_table]
        xor bx, word[rcx + 2*rax]
flac_library_LBB11_72:
        mov word[r15 + 4456], bx
        and dword[r15 + 4472], 0
        jmp flac_library_LBB11_82
flac_library_LBB11_73:
        mov rcx, rax
        shr rcx, 56
        movzx esi, bx
        shl ebx, 8
        shr esi, 8
        xor esi, ecx
        lea rcx, [drflac__crc16_table]
        xor bx, word[rcx + 2*rsi]
flac_library_LBB11_74:
        mov rcx, rax
        shr rcx, 48
        movzx esi, bx
        shl ebx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        lea rsi, [drflac__crc16_table]
        xor bx, word[rsi + 2*rcx]
flac_library_LBB11_75:
        mov rcx, rax
        shr rcx, 40
        movzx esi, bx
        shl ebx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        lea rsi, [drflac__crc16_table]
        xor bx, word[rsi + 2*rcx]
flac_library_LBB11_76:
        mov rcx, rax
        shr rcx, 32
        movzx esi, bx
        shl ebx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        lea rsi, [drflac__crc16_table]
        xor bx, word[rsi + 2*rcx]
flac_library_LBB11_77:
        mov ecx, eax
        shr ecx, 24
        movzx esi, bx
        shl ebx, 8
        shr esi, 8
        xor esi, ecx
        lea rcx, [drflac__crc16_table]
        xor bx, word[rcx + 2*rsi]
flac_library_LBB11_78:
        mov ecx, eax
        shr ecx, 16
        movzx esi, bx
        shl ebx, 8
        shr esi, 8
        xor esi, ecx
        movzx ecx, sil
        lea rsi, [drflac__crc16_table]
        xor bx, word[rsi + 2*rcx]
flac_library_LBB11_79:
        mov ecx, eax
        xor ecx, ebx
        shl ebx, 8
        movzx ecx, ch
        lea rsi, [drflac__crc16_table]
        xor bx, word[rsi + 2*rcx]
flac_library_LBB11_80:
        movzx ecx, bx
        shl ebx, 8
        shr ecx, 8
        xor eax, ecx
        movzx eax, al
        lea rcx, [drflac__crc16_table]
        xor bx, word[rcx + 2*rax]
flac_library_LBB11_81:
        mov word[r15 + 4456], bx
        mov dword[r15 + 4472], edx
flac_library_LBB11_82:
        push 16
        pop rsi
        lea rdx, [rbp - 240]
        mov rdi, qword[rbp - 56]
        call drflac__read_uint16
        test eax, eax
        je flac_library_LBB11_43
        cmp bx, word[rbp - 240]
        jne flac_library_LBB11_85
        movzx eax, word[r15 + 88]
        mov dword[r15 + 96], eax
        xor r14d, r14d
        jmp flac_library_LBB11_43
flac_library_LBB11_85:
        push -128
        jmp flac_library_LBB11_42
drflac__read_next_flac_frame_header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14, rdx
        mov dword[rbp - 116], esi
        mov r12, rdi
        lea rax, [rdx + 16]
        mov qword[rbp - 104], rax
        lea rax, [rdx + 20]
        mov qword[rbp - 128], rax
        push 8
        pop r13
        lea r15, [rbp - 112]
        xor ebx, ebx
flac_library_LBB12_1:
        mov byte[rbp - 42], bl
        mov byte[rbp - 48], bl
        mov byte[rbp - 47], bl
        mov byte[rbp - 46], bl
        mov byte[rbp - 45], bl
        mov byte[rbp - 44], bl
flac_library_LBB12_2:
        xor esi, esi
        sub esi, dword[r12 + 44]
        and esi, 7
        mov rdi, r12
        call drflac__seek_bits
        test eax, eax
        je flac_library_LBB12_72
flac_library_LBB12_3:
        and word[r12 + 4152], 0
        mov eax, dword[r12 + 44]
        shr eax, 3
        mov dword[r12 + 4168], eax
        mov rdi, r12
        mov esi, r13d
        mov rdx, r15
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_72
        cmp byte[rbp - 112], -1
        jne flac_library_LBB12_3
        mov rdi, r12
        push 6
        pop rsi
        lea rdx, [rbp - 49]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_72
        cmp byte[rbp - 49], 62
        jne flac_library_LBB12_2
        mov rdi, r12
        push 1
        pop rsi
        lea rdx, [rbp - 42]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_72
        mov qword[rbp - 96], r14
        movzx eax, byte[rbp - 42]
        cmp rax, 1
        je flac_library_LBB12_29
        not eax
        and eax, 1
        lea r14, [drflac__crc8_table]
        mov bl, byte[rax + r14]
        mov rdi, r12
        push 1
        pop rsi
        lea rdx, [rbp - 48]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_10
        xor bl, -100
        mov al, byte[rbp - 48]
        mov rcx, r14
        lea r14d, [rbx + rbx]
        shr bl, 7
        mov byte[rbp - 88], al
        and al, 1
        xor al, bl
        movzx eax, al
        xor r14b, byte[rax + rcx]
        mov rdi, r12
        push 4
        pop rsi
        lea rdx, [rbp - 47]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_10
        movzx ecx, byte[rbp - 47]
        test ecx, ecx
        mov ebx, 0
        je flac_library_LBB12_29
        mov eax, r14d
        shr al, 4
        mov dword[rbp - 80], ecx
        and cl, 15
        xor cl, al
        movzx eax, cl
        lea rcx, [drflac__crc8_table]
        mov al, byte[rax + rcx]
        mov byte[rbp - 64], al
        mov rdi, r12
        push 4
        pop rsi
        lea rdx, [rbp - 46]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_72
        shl r14b, 4
        xor r14b, byte[rbp - 64]
        movzx eax, byte[rbp - 46]
        shr r14b, 4
        mov qword[rbp - 72], rax
        and al, 15
        xor al, r14b
        movzx eax, al
        lea rcx, [drflac__crc8_table]
        mov r14b, byte[rax + rcx]
        mov rdi, r12
        push 4
        pop rsi
        lea rdx, [rbp - 45]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_72
        mov al, byte[rbp - 45]
        mov byte[rbp - 43], al
        cmp al, 10
        ja flac_library_LBB12_29
        mov al, byte[rbp - 64]
        shl al, 4
        xor al, r14b
        shl r14b, 4
        shr al, 4
        xor al, byte[rbp - 43]
        movzx eax, al
        lea rcx, [drflac__crc8_table]
        xor r14b, byte[rax + rcx]
        mov rdi, r12
        push 3
        pop rsi
        lea rdx, [rbp - 44]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_72
        movzx ecx, byte[rbp - 44]
        mov eax, ecx
        and al, -5
        cmp al, 3
        je flac_library_LBB12_29
        lea edx, [8*r14]
        shr r14b, 5
        mov qword[rbp - 64], rcx
        mov eax, ecx
        and al, 7
        xor al, r14b
        mov r14, rdx
        movzx eax, al
        lea rcx, [drflac__crc8_table]
        xor r14b, byte[rax + rcx]
        mov rdi, r12
        push 1
        pop rsi
        lea rdx, [rbp - 42]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_72
        mov al, byte[rbp - 42]
        cmp al, 1
        je flac_library_LBB12_29
        lea ecx, [r14 + r14]
        shr r14b, 7
        and al, 1
        xor al, r14b
        movzx eax, al
        lea rdx, [drflac__crc8_table]
        xor cl, byte[rax + rdx]
        mov byte[rbp - 41], cl
        cmp byte[rbp - 88], 1
        jne flac_library_LBB12_23
        mov rdi, r12
        mov rsi, r15
        lea rdx, [rbp - 41]
        call drflac__read_utf8_coded_number
        test eax, eax
        jne flac_library_LBB12_28
        mov r14, qword[rbp - 96]
        and dword[r14 + 8], 0
        mov rax, qword[rbp - 112]
        mov qword[r14], rax
        jmp flac_library_LBB12_25
flac_library_LBB12_23:
        and qword[rbp - 112], 0
        mov rdi, r12
        mov rsi, r15
        lea rdx, [rbp - 41]
        call drflac__read_utf8_coded_number
        test eax, eax
        je flac_library_LBB12_24
flac_library_LBB12_28:
        cmp eax, -53
        je flac_library_LBB12_72
        jmp flac_library_LBB12_29
flac_library_LBB12_24:
        mov eax, dword[rbp - 112]
        mov r14, qword[rbp - 96]
        mov dword[r14 + 8], eax
        and qword[r14], 0
flac_library_LBB12_25:
        mov rdx, qword[rbp - 104]
        mov ax, 192
        mov ecx, dword[rbp - 80]
        cmp ecx, 1
        mov rsi, qword[rbp - 64]
        je flac_library_LBB12_39
        cmp cl, 5
        ja flac_library_LBB12_30
        mov eax, 144
        jmp flac_library_LBB12_38
flac_library_LBB12_30:
        cmp ecx, 7
        je flac_library_LBB12_35
        cmp ecx, 6
        jne flac_library_LBB12_37
        mov rdi, r12
        mov esi, r13d
        call drflac__read_uint16
        test eax, eax
        je flac_library_LBB12_72
        mov rsi, qword[rbp - 104]
        mov eax, dword[rsi]
        mov cl, byte[rbp - 41]
        xor cl, al
        movzx ecx, cl
        lea rdx, [drflac__crc8_table]
        jmp flac_library_LBB12_34
flac_library_LBB12_35:
        mov rdi, r12
        push 16
        pop rsi
        call drflac__read_uint16
        test eax, eax
        je flac_library_LBB12_72
        mov rsi, qword[rbp - 104]
        movzx eax, word[rsi]
        mov ecx, eax
        shr ecx, 8
        xor cl, byte[rbp - 41]
        movzx ecx, cl
        lea rdx, [drflac__crc8_table]
        mov cl, byte[rcx + rdx]
        xor cl, al
        movzx ecx, cl
flac_library_LBB12_34:
        mov cl, byte[rcx + rdx]
        mov byte[rbp - 41], cl
        inc eax
        mov rdx, rsi
        mov rsi, qword[rbp - 64]
        jmp flac_library_LBB12_39
flac_library_LBB12_37:
        add cl, -8
        mov eax, 256
flac_library_LBB12_38:
        shl eax, cl
flac_library_LBB12_39:
        mov word[rdx], ax
        mov rcx, qword[rbp - 72]
        cmp cl, 11
        ja flac_library_LBB12_41
        lea rax, [flac_library_L__const_drflac__read_next_flac_frame_header_sampleRateTable]
        mov eax, dword[rax + 4*rcx]
flac_library_LBB12_68:
        mov dword[r14 + 12], eax
flac_library_LBB12_69:
        mov al, byte[rbp - 43]
        mov byte[r14 + 18], al
        test rsi, rsi
        lea rax, [flac_library_L__const_drflac__read_next_flac_frame_header_bitsPerSampleTable]
        movzx eax, byte[rsi + rax]
        movzx ecx, byte[rbp - 116]
        cmovne ecx, eax
        mov byte[r14 + 19], cl
        mov rdi, r12
        mov esi, r13d
        mov r14, qword[rbp - 128]
        mov rdx, r14
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB12_72
        mov al, byte[r14]
        cmp al, byte[rbp - 41]
        je flac_library_LBB12_71
flac_library_LBB12_29:
        mov r14, qword[rbp - 96]
        jmp flac_library_LBB12_1
flac_library_LBB12_41:
        cmp rcx, 14
        je flac_library_LBB12_60
        cmp ecx, 13
        je flac_library_LBB12_52
        cmp ecx, 12
        jne flac_library_LBB12_29
        mov eax, dword[r12 + 44]
        cmp eax, 64
        mov r14, qword[rbp - 96]
        jne flac_library_LBB12_47
        mov rdi, r12
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB12_72
        mov eax, dword[r12 + 44]
        mov rsi, qword[rbp - 64]
flac_library_LBB12_47:
        mov edx, eax
        push 64
        pop rcx
        sub rcx, rdx
        mov rax, qword[r12 + 4144]
        cmp rcx, 8
        jae flac_library_LBB12_48
        mov qword[rbp - 72], rdx
        mov qword[rbp - 80], rcx
        mov qword[rbp - 88], rax
        mov rdi, r12
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB12_72
        push -1
        pop rdx
        mov rax, rdx
        mov rsi, qword[rbp - 80]
        mov ecx, esi
        shr rax, cl
        not rax
        mov rdi, qword[rbp - 88]
        and rdi, rax
        mov rcx, qword[rbp - 72]
        shr rdi, cl
        mov eax, r13d
        sub eax, esi
        mov ecx, eax
        shl edi, cl
        mov rsi, qword[r12 + 4144]
        shr rdx, cl
        not rdx
        and rdx, rsi
        neg cl
        shr rdx, cl
        or edx, edi
        mov dword[r14 + 12], edx
        add dword[r12 + 44], eax
        mov ecx, eax
        shl rsi, cl
        mov rax, rsi
        mov rsi, qword[rbp - 64]
        jmp flac_library_LBB12_51
flac_library_LBB12_52:
        mov eax, dword[r12 + 44]
        cmp eax, 64
        jne flac_library_LBB12_55
        mov rdi, r12
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB12_72
        mov eax, dword[r12 + 44]
        mov rsi, qword[rbp - 64]
flac_library_LBB12_55:
        mov edx, eax
        push 64
        pop rcx
        sub rcx, rdx
        mov rax, qword[r12 + 4144]
        cmp rcx, 16
        jae flac_library_LBB12_56
        mov qword[rbp - 72], rdx
        mov qword[rbp - 80], rcx
        mov qword[rbp - 88], rax
        mov rdi, r12
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB12_72
        push -1
        pop rdx
        mov rax, rdx
        mov rsi, qword[rbp - 80]
        mov ecx, esi
        shr rax, cl
        not rax
        mov rdi, qword[rbp - 88]
        and rdi, rax
        mov rcx, qword[rbp - 72]
        shr rdi, cl
        push 16
        pop rax
        sub eax, esi
        mov ecx, eax
        shl edi, cl
        mov rsi, qword[r12 + 4144]
        shr rdx, cl
        not rdx
        and rdx, rsi
        neg cl
        shr rdx, cl
        or edx, edi
        mov dword[r14 + 12], edx
        add dword[r12 + 44], eax
        mov ecx, eax
        shl rsi, cl
        mov rax, rsi
        mov rsi, qword[rbp - 64]
        jmp flac_library_LBB12_59
flac_library_LBB12_60:
        mov eax, dword[r12 + 44]
        cmp eax, 64
        jne flac_library_LBB12_63
        mov rdi, r12
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB12_72
        mov eax, dword[r12 + 44]
        mov rsi, qword[rbp - 64]
flac_library_LBB12_63:
        mov edx, eax
        push 64
        pop rcx
        sub rcx, rdx
        mov rax, qword[r12 + 4144]
        cmp rcx, 16
        jae flac_library_LBB12_64
        mov qword[rbp - 72], rdx
        mov qword[rbp - 80], rcx
        mov qword[rbp - 88], rax
        mov rdi, r12
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB12_72
        push -1
        pop rdx
        mov rax, rdx
        mov rsi, qword[rbp - 80]
        mov ecx, esi
        shr rax, cl
        not rax
        mov rdi, qword[rbp - 88]
        and rdi, rax
        mov rcx, qword[rbp - 72]
        shr rdi, cl
        push 16
        pop rax
        sub eax, esi
        mov ecx, eax
        shl edi, cl
        mov rsi, qword[r12 + 4144]
        shr rdx, cl
        not rdx
        and rdx, rsi
        neg cl
        shr rdx, cl
        or edx, edi
        mov dword[r14 + 12], edx
        add dword[r12 + 44], eax
        mov ecx, eax
        shl rsi, cl
        mov rax, rsi
        mov rsi, qword[rbp - 64]
        jmp flac_library_LBB12_67
flac_library_LBB12_56:
        mov rdx, rax
        shr rdx, 48
        mov dword[r14 + 12], edx
        add dword[r12 + 44], 16
        shl rax, 16
flac_library_LBB12_59:
        mov qword[r12 + 4144], rax
        mov eax, edx
        shr eax, 8
        xor al, byte[rbp - 41]
        movzx eax, al
        lea rcx, [drflac__crc8_table]
        xor dl, byte[rax + rcx]
        movzx eax, dl
        mov al, byte[rax + rcx]
        mov byte[rbp - 41], al
        jmp flac_library_LBB12_69
flac_library_LBB12_64:
        mov rdx, rax
        shr rdx, 48
        mov dword[r14 + 12], edx
        add dword[r12 + 44], 16
        shl rax, 16
flac_library_LBB12_67:
        mov qword[r12 + 4144], rax
        mov eax, edx
        shr eax, 8
        xor al, byte[rbp - 41]
        movzx eax, al
        lea rcx, [drflac__crc8_table]
        mov al, byte[rax + rcx]
        xor al, dl
        movzx eax, al
        mov al, byte[rax + rcx]
        mov byte[rbp - 41], al
        imul eax, edx, 10
        jmp flac_library_LBB12_68
flac_library_LBB12_48:
        mov rdx, rax
        shr rdx, 56
        mov dword[r14 + 12], edx
        add dword[r12 + 44], 8
        shl rax, 8
flac_library_LBB12_51:
        mov qword[r12 + 4144], rax
        mov al, byte[rbp - 41]
        xor al, dl
        movzx eax, al
        lea rcx, [drflac__crc8_table]
        mov al, byte[rax + rcx]
        mov byte[rbp - 41], al
        imul eax, edx, 1000
        jmp flac_library_LBB12_68
flac_library_LBB12_10:
        xor ebx, ebx
flac_library_LBB12_72:
        mov eax, ebx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB12_71:
        push 1
        pop rbx
        jmp flac_library_LBB12_72
drflac__init_private__native:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r12d, ecx
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        and dword[rdi + 24], 0
        lea rsi, [rbp - 88]
        push 4
        pop rdx
        mov rdi, r14
        call r15
        cmp rax, 4
        jne flac_library_LBB13_1
        mov r13d, dword[rbp - 88]
        bswap r13d
        mov eax, r13d
        and eax, 2147483647
        cmp eax, 34
        jne flac_library_LBB13_3
        lea rdx, [rbp - 88]
        mov rdi, r15
        mov rsi, r14
        call drflac__read_streaminfo
        test eax, eax
        je flac_library_LBB13_1
        mov dword[rbx + 80], 1
        mov eax, dword[rbp - 76]
        mov dword[rbx + 48], eax
        mov al, byte[rbp - 72]
        mov byte[rbx + 52], al
        mov al, byte[rbp - 71]
        mov byte[rbx + 53], al
        mov rax, qword[rbp - 64]
        mov qword[rbx + 56], rax
        movzx eax, word[rbp - 86]
        mov word[rbx + 64], ax
        not r13d
        shr r13d, 31
        mov dword[rbx + 84], r13d
        jmp flac_library_LBB13_9
flac_library_LBB13_3:
        test r12d, r12d
        je flac_library_LBB13_1
        and qword[rbx + 80], 0
        lea rdi, [rbx + 88]
        lea rdx, [rbx + 4264]
        xor r14d, r14d
        xor esi, esi
        call drflac__read_next_flac_frame_header
        test eax, eax
        je flac_library_LBB13_10
        mov al, byte[rbx + 4283]
        test al, al
        je flac_library_LBB13_10
        mov ecx, dword[rbx + 4276]
        mov dword[rbx + 48], ecx
        movsx rcx, byte[rbx + 4282]
        lea rdx, [flac_library_L__const_drflac__get_channel_count_from_channel_assignment_lookup]
        mov cl, byte[rcx + rdx]
        mov byte[rbx + 52], cl
        mov byte[rbx + 53], al
        or word[rbx + 64], -1
flac_library_LBB13_9:
        push 1
        pop r14
        jmp flac_library_LBB13_10
flac_library_LBB13_1:
        xor r14d, r14d
flac_library_LBB13_10:
        mov eax, r14d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__init_private__ogg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 376
        mov r14, rcx
        mov r15, rdx
        mov r13, rsi
        mov rbx, rdi
        lea r8, [rbp - 60]
        mov dword[r8], 1605413199
        lea rcx, [rbp - 52]
        and dword[rcx], 0
        mov dword[rdi + 24], 1
        and qword[rdi + 4296], 0
        lea rdx, [rbp - 408]
        mov rdi, rsi
        mov rsi, r14
        call drflac_ogg__read_page_header_after_capture_pattern
        xor ecx, ecx
        test eax, eax
        jne flac_library_LBB14_32
        lea rax, [rbp - 52]
        mov eax, dword[rax]
        add qword[rbx + 72], rax
        lea rax, [rbx + 4304]
        mov qword[rbp - 72], rax
        push 1
        pop rdx
flac_library_LBB14_2:
        test byte[rbp - 403], 2
        je flac_library_LBB14_31
        movzx eax, byte[rbp - 380]
        xor ecx, ecx
        xor r12d, r12d
flac_library_LBB14_4:
        cmp rax, rcx
        je flac_library_LBB14_6
        movzx esi, byte[rbp + rcx - 379]
        add r12d, esi
        inc rcx
        jmp flac_library_LBB14_4
flac_library_LBB14_6:
        mov rdi, r14
        cmp r12d, 51
        jne flac_library_LBB14_20
        lea rsi, [rbp - 41]
        push 1
        pop rdx
        call r13
        push 1
        pop rdx
        mov ecx, edx
        cmp rax, 1
        jne flac_library_LBB14_23
        cmp byte[rbp - 41], 127
        jne flac_library_LBB14_24
        mov rdi, r14
        lea rsi, [rbp - 48]
        push 4
        pop rdx
        call r13
        push 1
        pop rdx
        mov ecx, edx
        cmp rax, 4
        jne flac_library_LBB14_23
        cmp dword[rbp - 48], 1128352838
        jne flac_library_LBB14_27
        mov rdi, r14
        lea rsi, [rbp - 54]
        push 2
        pop rdx
        call r13
        push 1
        pop rdx
        mov ecx, edx
        cmp rax, 2
        jne flac_library_LBB14_23
        cmp byte[rbp - 54], 1
        mov ecx, edx
        jne flac_library_LBB14_23
        mov rdi, r14
        push 2
        pop rsi
        call r15
        push 1
        pop rdx
        mov ecx, edx
        test eax, eax
        je flac_library_LBB14_23
        mov rdi, r14
        lea rsi, [rbp - 48]
        push 4
        pop rdx
        call r13
        push 1
        pop rdx
        mov ecx, edx
        cmp rax, 4
        jne flac_library_LBB14_23
        cmp dword[rbp - 48], 1130450022
        mov ecx, edx
        jne flac_library_LBB14_23
        mov rdi, r14
        lea rsi, [rbp - 120]
        push 4
        pop rdx
        call r13
        cmp rax, 4
        jne flac_library_LBB14_28
        mov r12d, dword[rbp - 120]
        bswap r12d
        mov eax, r12d
        and eax, 2147483647
        push 1
        pop rdx
        mov ecx, edx
        cmp eax, 34
        jne flac_library_LBB14_23
        mov rdi, r13
        mov rsi, r14
        lea rdx, [rbp - 120]
        call drflac__read_streaminfo
        push 1
        pop rdx
        mov ecx, edx
        test eax, eax
        je flac_library_LBB14_23
        mov dword[rbx + 80], 1
        mov eax, dword[rbp - 108]
        mov dword[rbx + 48], eax
        mov al, byte[rbp - 104]
        mov byte[rbx + 52], al
        mov al, byte[rbp - 103]
        mov byte[rbx + 53], al
        mov rax, qword[rbp - 96]
        mov qword[rbx + 56], rax
        movzx eax, word[rbp - 118]
        mov word[rbx + 64], ax
        not r12d
        shr r12d, 31
        mov dword[rbx + 84], r12d
        mov rax, qword[rbx + 72]
        lea rcx, [rax + 51]
        mov qword[rbx + 72], rcx
        add rax, -28
        mov qword[rbx + 4296], rax
        mov eax, dword[rbp - 392]
        mov dword[rbx + 4288], eax
        mov ecx, 288
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 408]
        rep movsb
        push 2
        pop rcx
        jmp flac_library_LBB14_23
flac_library_LBB14_20:
        mov esi, r12d
        call r15
        test eax, eax
        je flac_library_LBB14_31
flac_library_LBB14_21:
        movsxd rax, r12d
        add qword[rbx + 72], rax
        mov rdi, r13
        mov rsi, r14
        lea rdx, [rbp - 408]
        lea rcx, [rbp - 52]
        lea r8, [rbp - 60]
        call drflac_ogg__read_page_header
        test eax, eax
        jne flac_library_LBB14_31
        mov eax, dword[rbp - 52]
        add qword[rbx + 72], rax
        xor ecx, ecx
        push 1
        pop rdx
flac_library_LBB14_23:
        test ecx, ecx
        je flac_library_LBB14_2
        jmp flac_library_LBB14_29
flac_library_LBB14_24:
        mov rdi, r14
        push 50
flac_library_LBB14_25:
        pop rsi
        call r15
        push 1
        pop rdx
        mov ecx, edx
        test eax, eax
        jne flac_library_LBB14_21
        jmp flac_library_LBB14_23
flac_library_LBB14_27:
        mov rdi, r14
        push 46
        jmp flac_library_LBB14_25
flac_library_LBB14_28:
        push 1
        pop rdx
        mov ecx, edx
        jmp flac_library_LBB14_23
flac_library_LBB14_29:
        cmp ecx, 2
        jne flac_library_LBB14_31
        mov dword[rbx + 84], 1
        push 1
        pop rcx
        jmp flac_library_LBB14_32
flac_library_LBB14_31:
        xor ecx, ecx
flac_library_LBB14_32:
        mov eax, ecx
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__read_streaminfo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        mov rbx, rdx
        mov r12, rsi
        mov r15, rdi
        and qword[rbp - 48], 0
        lea rsi, [rbp - 36]
        push 4
        pop rdx
        mov rdi, r12
        call r15
        xor r14d, r14d
        cmp rax, 4
        jne flac_library_LBB15_5
        lea rsi, [rbp - 48]
        push 6
        pop rdx
        mov rdi, r12
        call r15
        cmp rax, 6
        jne flac_library_LBB15_5
        lea rsi, [rbp - 56]
        push 8
        pop rdx
        mov rdi, r12
        call r15
        cmp rax, 8
        jne flac_library_LBB15_5
        lea rsi, [rbp - 80]
        push 16
        pop rdx
        mov rdi, r12
        call r15
        cmp rax, 16
        jne flac_library_LBB15_5
        mov ecx, dword[rbp - 36]
        bswap ecx
        mov dword[rbp - 36], ecx
        mov rdx, qword[rbp - 48]
        bswap rdx
        mov qword[rbp - 48], rdx
        mov rax, qword[rbp - 56]
        bswap rax
        mov qword[rbp - 56], rax
        mov esi, ecx
        shr esi, 16
        mov word[rbx], si
        mov word[rbx + 2], cx
        mov rcx, rdx
        shr rcx, 40
        mov dword[rbx + 4], ecx
        shr rdx, 16
        and edx, 16777215
        mov dword[rbx + 8], edx
        mov rcx, rax
        mov rdx, rax
        mov rsi, 68719476735
        and rsi, rax
        shr rax, 44
        mov dword[rbx + 12], eax
        shr rcx, 41
        and cl, 7
        inc cl
        mov byte[rbx + 16], cl
        shr rdx, 36
        and dl, 31
        inc dl
        mov byte[rbx + 17], dl
        mov qword[rbx + 24], rsi
        add rbx, 32
        lea rsi, [rbp - 80]
        push 16
        pop rdx
        mov rdi, rbx
        call memcpy
        push 1
        pop r14
flac_library_LBB15_5:
        mov eax, r14d
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
drflac_ogg__read_page_header_after_capture_pattern:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, r8
        mov r14, rcx
        mov r12, rdx
        mov r15, rsi
        mov r13, rdi
        lea rsi, [rbp - 64]
        push 23
        pop rdx
        mov rdi, r15
        call r13
        push -53
        pop r8
        cmp rax, 23
        jne flac_library_LBB16_8
        mov qword[rbp - 80], r13
        mov qword[rbp - 72], r14
        add dword[r14], 23
        mov dword[r12], 1399285583
        lea rsi, [rbp - 62]
        mov al, byte[rsi - 2]
        mov byte[r12 + 4], al
        mov al, byte[rsi - 1]
        mov byte[r12 + 5], al
        lea rdi, [r12 + 8]
        push 8
        pop rdx
        call memcpy
        lea rdi, [r12 + 16]
        lea rsi, [rbp - 54]
        push 4
        pop r14
        mov rdx, r14
        call memcpy
        lea rdi, [r12 + 20]
        lea rsi, [rbp - 50]
        mov rdx, r14
        call memcpy
        lea rdi, [r12 + 24]
        lea r13, [rbp - 46]
        mov rsi, r13
        mov rdx, r14
        call memcpy
        movzx edx, byte[r13 + 4]
        mov byte[r12 + 28], dl
        and dword[r13], 0
        mov ecx, dword[rbx]
        xor eax, eax
        lea r13, [drflac__crc32_table]
flac_library_LBB16_2:
        cmp rax, 23
        je flac_library_LBB16_4
        movzx esi, byte[rbp + rax - 64]
        mov edi, ecx
        shl edi, 8
        shr ecx, 24
        xor ecx, esi
        xor edi, dword[r13 + 4*rcx]
        inc rax
        mov ecx, edi
        jmp flac_library_LBB16_2
flac_library_LBB16_4:
        mov dword[rbx], ecx
        lea r14, [r12 + 29]
        mov rdi, r15
        mov rsi, r14
        call qword[rbp - 80]
        movzx ecx, byte[r12 + 28]
        cmp rax, rcx
        push -53
        pop r8
        jne flac_library_LBB16_8
        mov rax, qword[rbp - 72]
        add dword[rax], ecx
        xor r8d, r8d
        xor eax, eax
flac_library_LBB16_6:
        cmp rcx, rax
        je flac_library_LBB16_8
        mov edx, dword[rbx]
        movzx esi, byte[r14 + rax]
        mov edi, edx
        shl edi, 8
        shr edx, 24
        xor edx, esi
        xor edi, dword[r13 + 4*rdx]
        mov dword[rbx], edi
        inc rax
        jmp flac_library_LBB16_6
flac_library_LBB16_8:
        mov eax, r8d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac_ogg__read_page_header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, r8
        mov r14, rcx
        mov r15, rdx
        mov r12, rsi
        mov r13, rdi
        and dword[rcx], 0
        lea rsi, [rbp - 44]
        push 4
        pop rdx
        mov rdi, r12
        call r13
        cmp rax, 4
        jne flac_library_LBB17_1
        mov qword[rbp - 56], r15
        mov qword[rbp - 64], rbx
        mov eax, dword[r14]
        add eax, 4
        lea rbx, [rbp - 41]
        push 1
        pop r15
flac_library_LBB17_3:
        mov dword[r14], eax
        movd xmm0, dword[rbp - 44]
        movd eax, xmm0
        cmp eax, 1399285583
        je flac_library_LBB17_4
        mov cl, byte[rbp - 43]
        mov byte[rbp - 44], cl
        mov ecx, eax
        shr ecx, 16
        mov byte[rbp - 43], cl
        shr eax, 24
        mov byte[rbp - 42], al
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r15
        call r13
        cmp rax, 1
        jne flac_library_LBB17_1
        mov eax, dword[r14]
        inc eax
        jmp flac_library_LBB17_3
flac_library_LBB17_1:
        push -53
        pop rax
        jmp flac_library_LBB17_5
flac_library_LBB17_4:
        mov r8, qword[rbp - 64]
        mov dword[r8], 1605413199
        mov rdi, r13
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        mov rcx, r14
        call drflac_ogg__read_page_header_after_capture_pattern
flac_library_LBB17_5:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
resize:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rcx, rsi
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 50
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
drflac_oggbs__goto_next_page:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        mov dword[rbp - 48], esi
        mov r14, rdi
        lea rax, [rdi + 632]
        mov qword[rbp - 64], rax
        lea r15, [rbp - 44]
        lea r13, [drflac__crc32_table]
flac_library_LBB19_1:
        and dword[rbp - 44], 0
        mov rdi, qword[r14]
        mov rsi, qword[r14 + 16]
        lea rdx, [rbp - 352]
        lea rcx, [rbp - 52]
        mov r8, r15
        call drflac_ogg__read_page_header
        test eax, eax
        jne flac_library_LBB19_9
        mov eax, dword[rbp - 52]
        add qword[r14 + 24], rax
        movzx eax, byte[rbp - 324]
        xor ecx, ecx
        xor ebx, ebx
flac_library_LBB19_3:
        cmp rax, rcx
        je flac_library_LBB19_5
        movzx edx, byte[rbp + rcx - 323]
        add ebx, edx
        inc rcx
        jmp flac_library_LBB19_3
flac_library_LBB19_5:
        cmp ebx, 65307
        ja flac_library_LBB19_1
        mov eax, dword[rbp - 336]
        mov r12d, ebx
        cmp eax, dword[r14 + 40]
        jne flac_library_LBB19_7
        mov rdi, qword[r14 + 16]
        mov rsi, qword[rbp - 64]
        mov rdx, r12
        call qword[r14]
        add qword[r14 + 24], rax
        cmp rax, r12
        jne flac_library_LBB19_9
        mov dword[r14 + 628], ebx
        mov ecx, dword[rbp - 44]
        xor eax, eax
flac_library_LBB19_12:
        cmp r12, rax
        je flac_library_LBB19_14
        movzx edx, byte[r14 + rax + 632]
        mov esi, ecx
        shl esi, 8
        shr ecx, 24
        xor ecx, edx
        xor esi, dword[r13 + 4*rcx]
        inc rax
        mov ecx, esi
        jmp flac_library_LBB19_12
flac_library_LBB19_7:
        test ebx, ebx
        je flac_library_LBB19_1
        mov rdi, r14
        mov rsi, r12
        push 1
        pop rdx
        call drflac_oggbs__seek_physical
        test eax, eax
        jne flac_library_LBB19_1
        jmp flac_library_LBB19_9
flac_library_LBB19_14:
        cmp ecx, dword[rbp - 328]
        je flac_library_LBB19_17
        cmp dword[rbp - 48], 0
        je flac_library_LBB19_1
        xor ebx, ebx
        mov rdi, r14
        xor esi, esi
        call drflac_oggbs__goto_next_page
        jmp flac_library_LBB19_18
flac_library_LBB19_9:
        xor ebx, ebx
flac_library_LBB19_18:
        mov eax, ebx
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB19_17:
        lea rdi, [r14 + 336]
        lea rsi, [rbp - 352]
        mov ecx, 288
        rep movsb
        mov dword[r14 + 624], ebx
        push 1
        pop rbx
        jmp flac_library_LBB19_18
drflac_oggbs__seek_physical:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        test edx, edx
        sete al
flac_library_LBB20_1:
        test al, 1
        je flac_library_LBB20_2
        mov rax, qword[r14 + 8]
        mov rdi, qword[r14 + 16]
        xor r15d, r15d
        cmp rbx, 2147483647
        jbe flac_library_LBB20_7
        mov esi, 2147483647
        xor edx, edx
        call rax
        test eax, eax
        je flac_library_LBB20_14
        mov qword[r14 + 24], rbx
        add rbx, -2147483647
        xor eax, eax
        jmp flac_library_LBB20_1
flac_library_LBB20_2:
        push 1
        pop r15
flac_library_LBB20_3:
        mov rax, rbx
        shr rax, 31
        mov rax, qword[r14 + 8]
        mov rdi, qword[r14 + 16]
        je flac_library_LBB20_11
        mov esi, 2147483647
        mov edx, r15d
        call rax
        test eax, eax
        je flac_library_LBB20_5
        add qword[r14 + 24], 2147483647
        add rbx, -2147483647
        jmp flac_library_LBB20_3
flac_library_LBB20_7:
        mov esi, ebx
        xor edx, edx
        call rax
        test eax, eax
        jne flac_library_LBB20_13
        jmp flac_library_LBB20_14
flac_library_LBB20_11:
        push 1
        pop rdx
        mov esi, ebx
        call rax
        test eax, eax
        je flac_library_LBB20_5
        add rbx, qword[r14 + 24]
flac_library_LBB20_13:
        mov qword[r14 + 24], rbx
        push 1
        pop r15
        jmp flac_library_LBB20_14
flac_library_LBB20_5:
        xor r15d, r15d
flac_library_LBB20_14:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
drflac__read_uint8:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, esi
        mov r14, rdi
        mov ecx, dword[rdi + 44]
        cmp ecx, 64
        jne flac_library_LBB21_4
        mov rbx, rdx
        mov rdi, r14
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB21_2
        mov ecx, dword[r14 + 44]
        mov rdx, rbx
flac_library_LBB21_4:
        mov eax, r15d
        mov r12d, ecx
        push 64
        pop r13
        sub r13, r12
        mov rbx, qword[r14 + 4144]
        cmp r13, rax
        jae flac_library_LBB21_5
        mov qword[rbp - 48], rdx
        mov rdi, r14
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB21_2
        push -1
        pop rsi
        mov rax, rsi
        mov ecx, r13d
        shr rax, cl
        not rax
        and rbx, rax
        mov ecx, r12d
        shr rbx, cl
        sub r15d, r13d
        mov ecx, r15d
        shl ebx, cl
        mov rax, qword[r14 + 4144]
        shr rsi, cl
        not rsi
        and rsi, rax
        neg cl
        shr rsi, cl
        or esi, ebx
        add dword[r14 + 44], r15d
        mov ecx, r15d
        shl rax, cl
        mov rbx, rax
        mov rdx, qword[rbp - 48]
        jmp flac_library_LBB21_8
flac_library_LBB21_5:
        push -1
        pop rsi
        mov ecx, eax
        shr rsi, cl
        not rsi
        and rsi, rbx
        neg cl
        shr rsi, cl
        add r12d, r15d
        mov dword[r14 + 44], r12d
        mov ecx, eax
        shl rbx, cl
flac_library_LBB21_8:
        mov qword[r14 + 4144], rbx
        mov byte[rdx], sil
        push 1
        pop rax
        jmp flac_library_LBB21_9
flac_library_LBB21_2:
        xor eax, eax
flac_library_LBB21_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__read_uint16:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, esi
        mov r14, rdi
        mov ecx, dword[rdi + 44]
        cmp ecx, 64
        jne flac_library_LBB22_4
        mov rbx, rdx
        mov rdi, r14
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB22_2
        mov ecx, dword[r14 + 44]
        mov rdx, rbx
flac_library_LBB22_4:
        mov eax, r15d
        mov r12d, ecx
        push 64
        pop r13
        sub r13, r12
        mov rbx, qword[r14 + 4144]
        cmp r13, rax
        jae flac_library_LBB22_5
        mov qword[rbp - 48], rdx
        mov rdi, r14
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB22_2
        push -1
        pop rsi
        mov rax, rsi
        mov ecx, r13d
        shr rax, cl
        not rax
        and rbx, rax
        mov ecx, r12d
        shr rbx, cl
        sub r15d, r13d
        mov ecx, r15d
        shl ebx, cl
        mov rax, qword[r14 + 4144]
        shr rsi, cl
        not rsi
        and rsi, rax
        neg cl
        shr rsi, cl
        or esi, ebx
        add dword[r14 + 44], r15d
        mov ecx, r15d
        shl rax, cl
        mov rbx, rax
        mov rdx, qword[rbp - 48]
        jmp flac_library_LBB22_8
flac_library_LBB22_5:
        push -1
        pop rsi
        mov ecx, eax
        shr rsi, cl
        not rsi
        and rsi, rbx
        neg cl
        shr rsi, cl
        add r12d, r15d
        mov dword[r14 + 44], r12d
        mov ecx, eax
        shl rbx, cl
flac_library_LBB22_8:
        mov qword[r14 + 4144], rbx
        mov word[rdx], si
        push 1
        pop rax
        jmp flac_library_LBB22_9
flac_library_LBB22_2:
        xor eax, eax
flac_library_LBB22_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__read_subframe_header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rsi
        mov r15, rdi
        push 8
        pop rsi
        lea rdx, [rbp - 33]
        call drflac__read_uint8
        xor r14d, r14d
        test eax, eax
        je flac_library_LBB23_21
        mov al, byte[rbp - 33]
        test al, al
        js flac_library_LBB23_21
        cmp al, 1
        ja flac_library_LBB23_4
        mov byte[rbx], 0
        jmp flac_library_LBB23_8
flac_library_LBB23_4:
        mov ecx, eax
        shr cl, 1
        cmp cl, 1
        jne flac_library_LBB23_6
        mov byte[rbx], 1
        jmp flac_library_LBB23_8
flac_library_LBB23_6:
        cmp al, 64
        jae flac_library_LBB23_7
        test al, 16
        jne flac_library_LBB23_14
        mov byte[rbx], -1
        jmp flac_library_LBB23_21
flac_library_LBB23_7:
        mov byte[rbx], 32
        and cl, 31
        inc cl
        mov byte[rbx + 2], cl
flac_library_LBB23_8:
        mov byte[rbx + 1], 0
        push 1
        pop r14
        test al, 1
        je flac_library_LBB23_21
        xor r12d, r12d
flac_library_LBB23_10:
        mov rax, qword[r15 + 4144]
        test rax, rax
        jne flac_library_LBB23_17
        sub r12d, dword[r15 + 44]
        add r12d, 64
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        jne flac_library_LBB23_10
        xor r14d, r14d
        jmp flac_library_LBB23_21
flac_library_LBB23_17:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        jne flac_library_LBB23_18
        mov rsi, 1152921504606846976
        mov rcx, rax
        shr rcx, 32
        mov rdi, rax
        shl rdi, 32
        xor r8d, r8d
        test rcx, rcx
        sete r8b
        cmovne rdi, rax
        shl r8d, 5
        mov rcx, rdi
        shr rcx, 48
        lea r9d, [r8 + 16]
        mov r10, rdi
        shl r10, 16
        test rcx, rcx
        cmovne r10, rdi
        cmovne r9d, r8d
        mov rcx, r10
        shr rcx, 56
        lea edi, [r9 + 8]
        mov r8, r10
        shl r8, 8
        test rcx, rcx
        cmovne r8, r10
        cmovne edi, r9d
        lea ecx, [rdi + 4]
        mov r9, r8
        shl r9, 4
        cmp r8, rsi
        cmovae r9, r8
        cmovae ecx, edi
        shr r9, 60
        add ecx, dword[rdx + 4*r9]
        jmp flac_library_LBB23_20
flac_library_LBB23_18:
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB23_20:
        add dword[r15 + 44], ecx
        shl rax, cl
        mov qword[r15 + 4144], rax
        add r12d, ecx
        mov byte[rbx + 1], r12b
flac_library_LBB23_21:
        mov eax, r14d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB23_14:
        mov byte[rbx], 8
        and cl, 7
        mov byte[rbx + 2], cl
        cmp cl, 5
        jb flac_library_LBB23_8
        mov byte[rbx], -1
        mov byte[rbx + 2], 0
        jmp flac_library_LBB23_21
drflac__reload_cache:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov edx, dword[rdi + 4168]
        movzx ecx, word[rdi + 4152]
        mov rax, qword[rdi + 4160]
        cmp edx, 7
        je flac_library_LBB24_15
        cmp edx, 1
        je flac_library_LBB24_9
        cmp edx, 2
        je flac_library_LBB24_10
        cmp edx, 3
        je flac_library_LBB24_11
        cmp edx, 4
        je flac_library_LBB24_12
        cmp edx, 5
        je flac_library_LBB24_13
        cmp edx, 6
        je flac_library_LBB24_14
        test edx, edx
        jne flac_library_LBB24_16
        mov rsi, rax
        shr rsi, 56
        mov edx, ecx
        shl edx, 8
        movzx ecx, cx
        shr ecx, 8
        xor ecx, esi
        lea rdi, [drflac__crc16_table]
        movzx esi, word[rdi + 2*rcx]
        xor edx, esi
        mov rcx, rax
        shr rcx, 48
        shl esi, 8
        movzx edx, dh
        xor ecx, edx
        mov r8d, 255
        and ecx, r8d
        movzx ecx, word[rdi + 2*rcx]
        xor esi, ecx
        mov rdx, rax
        shr rdx, 40
        shl ecx, 8
        mov r9d, ecx
        mov ecx, esi
        movzx esi, ch
        xor edx, esi
        and edx, r8d
        movzx edx, word[rdi + 2*rdx]
        mov ecx, r9d
        xor ecx, edx
        mov rsi, rax
        shr rsi, 32
        shl edx, 8
        movzx ecx, ch
        xor esi, ecx
        and esi, r8d
        movzx ecx, word[rdi + 2*rsi]
        xor edx, ecx
        mov esi, eax
        shr esi, 24
        shl ecx, 8
        movzx edx, dh
        xor edx, esi
        movzx edx, word[rdi + 2*rdx]
        xor ecx, edx
        mov esi, eax
        shr esi, 16
        shl edx, 8
        movzx ecx, ch
        xor ecx, esi
        and ecx, r8d
        movzx ecx, word[rdi + 2*rcx]
        xor edx, eax
        xor edx, ecx
        shl ecx, 8
        shr edx, 8
        and edx, r8d
        movzx edx, word[rdi + 2*rdx]
        xor ecx, edx
        shl edx, 8
        movzx ecx, ch
        xor ecx, eax
        and ecx, r8d
        xor dx, word[rdi + 2*rcx]
        mov word[rbx + 4152], dx
        jmp flac_library_LBB24_17
flac_library_LBB24_9:
        mov rdx, rax
        shr rdx, 48
        movzx esi, cx
        shl ecx, 8
        shr esi, 8
        xor edx, esi
        movzx edx, dl
        lea rsi, [drflac__crc16_table]
        xor cx, word[rsi + 2*rdx]
flac_library_LBB24_10:
        mov rdx, rax
        shr rdx, 40
        movzx esi, cx
        shl ecx, 8
        shr esi, 8
        xor edx, esi
        movzx edx, dl
        lea rsi, [drflac__crc16_table]
        xor cx, word[rsi + 2*rdx]
flac_library_LBB24_11:
        mov rdx, rax
        shr rdx, 32
        movzx esi, cx
        shl ecx, 8
        shr esi, 8
        xor edx, esi
        movzx edx, dl
        lea rsi, [drflac__crc16_table]
        xor cx, word[rsi + 2*rdx]
flac_library_LBB24_12:
        mov edx, eax
        shr edx, 24
        movzx esi, cx
        shl ecx, 8
        shr esi, 8
        xor esi, edx
        lea rdx, [drflac__crc16_table]
        xor cx, word[rdx + 2*rsi]
flac_library_LBB24_13:
        mov edx, eax
        shr edx, 16
        movzx esi, cx
        shl ecx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, sil
        lea rsi, [drflac__crc16_table]
        xor cx, word[rsi + 2*rdx]
flac_library_LBB24_14:
        mov edx, eax
        xor edx, ecx
        shl ecx, 8
        movzx edx, dh
        lea rsi, [drflac__crc16_table]
        xor cx, word[rsi + 2*rdx]
flac_library_LBB24_15:
        movzx edx, cx
        shl ecx, 8
        shr edx, 8
        xor eax, edx
        movzx eax, al
        lea rdx, [drflac__crc16_table]
        xor cx, word[rdx + 2*rax]
flac_library_LBB24_16:
        mov word[rbx + 4152], cx
        and dword[rbx + 4168], 0
flac_library_LBB24_17:
        mov eax, dword[rbx + 40]
        cmp rax, 511
        ja flac_library_LBB24_19
        lea ecx, [rax + 1]
        mov dword[rbx + 40], ecx
        lea r14, [rbx + 8*rax]
        add r14, 48
flac_library_LBB24_32:
        mov rax, qword[r14]
        bswap rax
        mov qword[rbx + 4144], rax
        and dword[rbx + 44], 0
        mov qword[rbx + 4160], rax
        jmp flac_library_LBB24_26
flac_library_LBB24_19:
        mov rcx, qword[rbx + 24]
        test rcx, rcx
        je flac_library_LBB24_20
flac_library_LBB24_25:
        shl ecx, 3
        push 64
        pop rax
        sub eax, ecx
        mov dword[rbx + 44], eax
        mov rdx, qword[rbx + 32]
        bswap rdx
        push -1
        pop rsi
        shr rsi, cl
        not rsi
        and rsi, rdx
        mov qword[rbx + 4144], rsi
        and qword[rbx + 24], 0
        neg ecx
        shr rsi, cl
        mov qword[rbx + 4160], rsi
        shr eax, 3
        mov dword[rbx + 4168], eax
flac_library_LBB24_26:
        push 1
        pop rax
flac_library_LBB24_34:
        pop rbx
        pop r14
        pop rbp
        ret
flac_library_LBB24_20:
        mov rdi, qword[rbx + 16]
        lea r14, [rbx + 48]
        mov edx, 4096
        mov rsi, r14
        call qword[rbx]
        cmp rax, 4096
        jne flac_library_LBB24_22
        mov dword[rbx + 40], 1
        jmp flac_library_LBB24_32
flac_library_LBB24_22:
        mov rdx, rax
        shr rdx, 3
        mov rcx, rax
        and rcx, 7
        mov qword[rbx + 24], rcx
        je flac_library_LBB24_27
        mov rsi, qword[rbx + 8*rdx + 48]
        mov qword[rbx + 32], rsi
        cmp rax, 8
        jae flac_library_LBB24_28
        mov dword[rbx + 40], 512
        jmp flac_library_LBB24_25
flac_library_LBB24_27:
        cmp rax, 8
        jae flac_library_LBB24_28
        mov rax, 274877907456
        mov qword[rbx + 40], rax
        xor eax, eax
        jmp flac_library_LBB24_34
flac_library_LBB24_28:
        mov eax, 512
        sub rax, rdx
        lea rcx, [rbx + 8*rdx]
        add rcx, 40
        neg rdx
        xor esi, esi
flac_library_LBB24_29:
        cmp rdx, rsi
        je flac_library_LBB24_31
        mov rdi, qword[rcx + 8*rsi]
        mov qword[rbx + 8*rsi + 4136], rdi
        dec rsi
        jmp flac_library_LBB24_29
flac_library_LBB24_31:
        lea ecx, [rax + 1]
        mov dword[rbx + 40], ecx
        mov eax, eax
        lea r14, [r14 + 8*rax]
        jmp flac_library_LBB24_32
drflac__read_int32:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, esi
        mov r14, rdi
        mov ecx, dword[rdi + 44]
        cmp ecx, 64
        jne flac_library_LBB25_4
        mov rbx, rdx
        mov rdi, r14
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB25_2
        mov ecx, dword[r14 + 44]
        mov rdx, rbx
flac_library_LBB25_4:
        mov eax, r15d
        mov r12d, ecx
        push 64
        pop r13
        sub r13, r12
        mov rbx, qword[r14 + 4144]
        cmp r13, rax
        jae flac_library_LBB25_5
        mov qword[rbp - 48], rdx
        mov rdi, r14
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB25_2
        push -1
        pop rdi
        mov rax, rdi
        mov ecx, r13d
        shr rax, cl
        not rax
        and rbx, rax
        mov ecx, r12d
        shr rbx, cl
        mov eax, r15d
        sub eax, r13d
        mov ecx, eax
        shl ebx, cl
        mov rsi, qword[r14 + 4144]
        shr rdi, cl
        not rdi
        and rdi, rsi
        neg cl
        shr rdi, cl
        or edi, ebx
        add dword[r14 + 44], eax
        mov ecx, eax
        shl rsi, cl
        mov rbx, rsi
        mov rdx, qword[rbp - 48]
        jmp flac_library_LBB25_8
flac_library_LBB25_5:
        push -1
        pop rdi
        mov ecx, eax
        shr rdi, cl
        not rdi
        and rdi, rbx
        neg cl
        shr rdi, cl
        add r12d, r15d
        mov dword[r14 + 44], r12d
        mov ecx, eax
        shl rbx, cl
flac_library_LBB25_8:
        lea eax, [r15 - 1]
        xor esi, esi
        bt edi, eax
        sbb esi, esi
        mov ecx, r15d
        shl esi, cl
        mov qword[r14 + 4144], rbx
        or esi, edi
        mov dword[rdx], esi
        push 1
        pop rax
        jmp flac_library_LBB25_9
flac_library_LBB25_2:
        xor eax, eax
flac_library_LBB25_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__decode_samples_with_residual:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, r9
        mov dword[rbp - 56], r8d
        mov dword[rbp - 48], ecx
        mov r12d, edx
        mov dword[rbp - 80], esi
        push 2
        pop rsi
        lea r14, [rbp - 57]
        mov qword[rbp - 72], rdi
        mov rdx, r14
        call drflac__read_uint8
        test eax, eax
        sete al
        mov r14b, byte[r14]
        cmp r14b, 2
        setae cl
        or cl, al
        jne flac_library_LBB26_21
        push 4
        pop rsi
        lea rdx, [rbp - 44]
        mov rdi, qword[rbp - 72]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB26_21
        movzx r13d, byte[rbp - 44]
        cmp r13d, 8
        ja flac_library_LBB26_21
        mov ecx, r13d
        shr r12d, cl
        mov eax, r12d
        sub eax, dword[rbp - 48]
        jbe flac_library_LBB26_21
        mov esi, eax
        mov rax, qword[rbp + 16]
        push 1
        pop rdx
        mov ecx, r13d
        shl edx, cl
        mov dword[rbp - 52], edx
        mov edx, dword[rbp - 48]
        mov ecx, edx
        lea rax, [rax + 4*rcx]
        mov qword[rbp - 88], rax
        mov eax, esi
        mov ecx, dword[rbp - 56]
        mov qword[rbp - 112], rcx
        movzx r15d, dl
        mov dword[rbp - 96], r12d
        mov byte[rbp - 43], r14b
        mov dword[rbp - 92], r13d
flac_library_LBB26_5:
        mov byte[rbp - 41], 0
        mov dword[rbp - 76], eax
        mov eax, eax
        mov qword[rbp - 104], rax
        test r14b, 1
        je flac_library_LBB26_6
        mov rdi, qword[rbp - 72]
        push 5
        pop rsi
        lea rdx, [rbp - 41]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB26_21
        mov al, byte[rbp - 41]
        cmp al, 31
        je flac_library_LBB26_8
flac_library_LBB26_15:
        cmp al, -1
        je flac_library_LBB26_9
        movzx ecx, al
        mov rdi, qword[rbp - 72]
        mov esi, dword[rbp - 80]
        mov edx, dword[rbp - 76]
        mov r8d, dword[rbp - 48]
        mov r9d, dword[rbp - 56]
        push qword[rbp - 88]
        push rbx
        call drflac__decode_samples_with_residual__rice__scalar
        pop rcx
        pop rdx
        test eax, eax
        je flac_library_LBB26_21
        cmp dword[rbp - 52], 1
        je flac_library_LBB26_21
        jmp flac_library_LBB26_18
flac_library_LBB26_6:
        mov rdi, qword[rbp - 72]
        push 4
        pop rsi
        lea rdx, [rbp - 41]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB26_21
        mov al, byte[rbp - 41]
        cmp al, 15
        jne flac_library_LBB26_15
flac_library_LBB26_8:
        mov byte[rbp - 41], -1
flac_library_LBB26_9:
        mov byte[rbp - 42], 0
        mov rdi, qword[rbp - 72]
        push 5
        pop rsi
        lea rdx, [rbp - 42]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB26_21
        movzx r14d, byte[rbp - 42]
        mov r12, qword[rbp - 104]
        mov r13, qword[rbp - 88]
flac_library_LBB26_11:
        sub r12, 1
        jb flac_library_LBB26_12
        test r14d, r14d
        je flac_library_LBB26_22
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        mov rdx, r13
        call drflac__read_int32
        test eax, eax
        je flac_library_LBB26_21
        jmp flac_library_LBB26_23
flac_library_LBB26_22:
        and dword[r13], 0
flac_library_LBB26_23:
        cmp dword[rbp - 80], 24
        jb flac_library_LBB26_120
        cmp byte[rbp - 48], 1
        je flac_library_LBB26_25
        cmp r15d, 2
        je flac_library_LBB26_27
        cmp r15d, 3
        je flac_library_LBB26_29
        cmp r15d, 4
        je flac_library_LBB26_31
        cmp r15d, 5
        je flac_library_LBB26_33
        cmp r15d, 6
        je flac_library_LBB26_35
        cmp r15d, 7
        je flac_library_LBB26_37
        cmp r15d, 8
        je flac_library_LBB26_39
        cmp r15d, 9
        je flac_library_LBB26_41
        cmp r15d, 10
        je flac_library_LBB26_43
        cmp r15d, 11
        je flac_library_LBB26_45
        cmp r15d, 12
        je flac_library_LBB26_47
        cmp r15d, 13
        je flac_library_LBB26_49
        cmp r15d, 14
        je flac_library_LBB26_51
        cmp r15d, 15
        je flac_library_LBB26_53
        cmp r15d, 16
        je flac_library_LBB26_55
        cmp r15d, 17
        je flac_library_LBB26_57
        cmp r15d, 18
        je flac_library_LBB26_59
        cmp r15d, 19
        je flac_library_LBB26_61
        cmp r15d, 20
        je flac_library_LBB26_63
        cmp r15d, 21
        je flac_library_LBB26_65
        cmp r15d, 22
        je flac_library_LBB26_67
        cmp r15d, 23
        je flac_library_LBB26_69
        cmp r15d, 24
        je flac_library_LBB26_71
        cmp r15d, 25
        je flac_library_LBB26_73
        cmp r15d, 26
        je flac_library_LBB26_75
        cmp r15d, 27
        je flac_library_LBB26_77
        cmp r15d, 28
        je flac_library_LBB26_79
        cmp r15d, 29
        je flac_library_LBB26_81
        cmp r15d, 30
        je flac_library_LBB26_83
        cmp r15d, 31
        je flac_library_LBB26_85
        mov eax, 0
        cmp r15d, 32
        jne flac_library_LBB26_119
        movsxd rax, dword[rbx + 124]
        movsxd rcx, dword[r13 - 128]
        imul rcx, rax
        jmp flac_library_LBB26_88
flac_library_LBB26_120:
        xor eax, eax
        cmp byte[rbp - 48], 1
        je flac_library_LBB26_183
        cmp r15d, 2
        je flac_library_LBB26_182
        cmp r15d, 3
        je flac_library_LBB26_181
        cmp r15d, 4
        je flac_library_LBB26_180
        cmp r15d, 5
        je flac_library_LBB26_179
        cmp r15d, 6
        je flac_library_LBB26_178
        cmp r15d, 7
        je flac_library_LBB26_177
        cmp r15d, 8
        je flac_library_LBB26_176
        cmp r15d, 9
        je flac_library_LBB26_175
        cmp r15d, 10
        je flac_library_LBB26_174
        cmp r15d, 11
        je flac_library_LBB26_173
        cmp r15d, 12
        je flac_library_LBB26_172
        cmp r15d, 13
        je flac_library_LBB26_171
        cmp r15d, 14
        je flac_library_LBB26_170
        cmp r15d, 15
        je flac_library_LBB26_169
        cmp r15d, 16
        je flac_library_LBB26_168
        cmp r15d, 17
        je flac_library_LBB26_167
        cmp r15d, 18
        je flac_library_LBB26_166
        cmp r15d, 19
        je flac_library_LBB26_165
        cmp r15d, 20
        je flac_library_LBB26_164
        cmp r15d, 21
        je flac_library_LBB26_163
        cmp r15d, 22
        je flac_library_LBB26_162
        cmp r15d, 23
        je flac_library_LBB26_161
        cmp r15d, 24
        je flac_library_LBB26_160
        cmp r15d, 25
        je flac_library_LBB26_159
        cmp r15d, 26
        je flac_library_LBB26_158
        cmp r15d, 27
        je flac_library_LBB26_157
        cmp r15d, 28
        je flac_library_LBB26_156
        cmp r15d, 29
        je flac_library_LBB26_155
        cmp r15d, 30
        je flac_library_LBB26_154
        cmp r15d, 31
        je flac_library_LBB26_153
        cmp r15d, 32
        jne flac_library_LBB26_184
        mov eax, dword[r13 - 128]
        imul eax, dword[rbx + 124]
flac_library_LBB26_153:
        mov ecx, dword[r13 - 124]
        imul ecx, dword[rbx + 120]
        add eax, ecx
flac_library_LBB26_154:
        mov ecx, dword[r13 - 120]
        imul ecx, dword[rbx + 116]
        add eax, ecx
flac_library_LBB26_155:
        mov ecx, dword[r13 - 116]
        imul ecx, dword[rbx + 112]
        add eax, ecx
flac_library_LBB26_156:
        mov ecx, dword[r13 - 112]
        imul ecx, dword[rbx + 108]
        add eax, ecx
flac_library_LBB26_157:
        mov ecx, dword[r13 - 108]
        imul ecx, dword[rbx + 104]
        add eax, ecx
flac_library_LBB26_158:
        mov ecx, dword[r13 - 104]
        imul ecx, dword[rbx + 100]
        add eax, ecx
flac_library_LBB26_159:
        mov ecx, dword[r13 - 100]
        imul ecx, dword[rbx + 96]
        add eax, ecx
flac_library_LBB26_160:
        mov ecx, dword[r13 - 96]
        imul ecx, dword[rbx + 92]
        add eax, ecx
flac_library_LBB26_161:
        mov ecx, dword[r13 - 92]
        imul ecx, dword[rbx + 88]
        add eax, ecx
flac_library_LBB26_162:
        mov ecx, dword[r13 - 88]
        imul ecx, dword[rbx + 84]
        add eax, ecx
flac_library_LBB26_163:
        mov ecx, dword[r13 - 84]
        imul ecx, dword[rbx + 80]
        add eax, ecx
flac_library_LBB26_164:
        mov ecx, dword[r13 - 80]
        imul ecx, dword[rbx + 76]
        add eax, ecx
flac_library_LBB26_165:
        mov ecx, dword[r13 - 76]
        imul ecx, dword[rbx + 72]
        add eax, ecx
flac_library_LBB26_166:
        mov ecx, dword[r13 - 72]
        imul ecx, dword[rbx + 68]
        add eax, ecx
flac_library_LBB26_167:
        mov ecx, dword[r13 - 68]
        imul ecx, dword[rbx + 64]
        add eax, ecx
flac_library_LBB26_168:
        mov ecx, dword[r13 - 64]
        imul ecx, dword[rbx + 60]
        add eax, ecx
flac_library_LBB26_169:
        mov ecx, dword[r13 - 60]
        imul ecx, dword[rbx + 56]
        add eax, ecx
flac_library_LBB26_170:
        mov ecx, dword[r13 - 56]
        imul ecx, dword[rbx + 52]
        add eax, ecx
flac_library_LBB26_171:
        mov ecx, dword[r13 - 52]
        imul ecx, dword[rbx + 48]
        add eax, ecx
flac_library_LBB26_172:
        mov ecx, dword[r13 - 48]
        imul ecx, dword[rbx + 44]
        add eax, ecx
flac_library_LBB26_173:
        mov ecx, dword[r13 - 44]
        imul ecx, dword[rbx + 40]
        add eax, ecx
flac_library_LBB26_174:
        mov ecx, dword[r13 - 40]
        imul ecx, dword[rbx + 36]
        add eax, ecx
flac_library_LBB26_175:
        mov ecx, dword[r13 - 36]
        imul ecx, dword[rbx + 32]
        add eax, ecx
flac_library_LBB26_176:
        mov ecx, dword[r13 - 32]
        imul ecx, dword[rbx + 28]
        add eax, ecx
flac_library_LBB26_177:
        mov ecx, dword[r13 - 28]
        imul ecx, dword[rbx + 24]
        add eax, ecx
flac_library_LBB26_178:
        mov ecx, dword[r13 - 24]
        imul ecx, dword[rbx + 20]
        add eax, ecx
flac_library_LBB26_179:
        mov ecx, dword[r13 - 20]
        imul ecx, dword[rbx + 16]
        add eax, ecx
flac_library_LBB26_180:
        mov ecx, dword[r13 - 16]
        imul ecx, dword[rbx + 12]
        add eax, ecx
flac_library_LBB26_181:
        mov ecx, dword[r13 - 12]
        imul ecx, dword[rbx + 8]
        add eax, ecx
flac_library_LBB26_182:
        mov ecx, dword[r13 - 8]
        imul ecx, dword[rbx + 4]
        add eax, ecx
flac_library_LBB26_183:
        mov ecx, dword[r13 - 4]
        imul ecx, dword[rbx]
        add eax, ecx
flac_library_LBB26_184:
        mov ecx, dword[rbp - 56]
        sar eax, cl
        jmp flac_library_LBB26_185
flac_library_LBB26_35:
        xor eax, eax
        jmp flac_library_LBB26_113
flac_library_LBB26_57:
        xor ecx, ecx
        jmp flac_library_LBB26_102
flac_library_LBB26_61:
        xor ecx, ecx
        jmp flac_library_LBB26_100
flac_library_LBB26_67:
        xor eax, eax
        jmp flac_library_LBB26_97
flac_library_LBB26_81:
        xor ecx, ecx
        jmp flac_library_LBB26_90
flac_library_LBB26_65:
        xor ecx, ecx
        jmp flac_library_LBB26_98
flac_library_LBB26_71:
        xor eax, eax
        jmp flac_library_LBB26_95
flac_library_LBB26_39:
        xor eax, eax
        jmp flac_library_LBB26_111
flac_library_LBB26_41:
        xor ecx, ecx
        jmp flac_library_LBB26_110
flac_library_LBB26_85:
        xor ecx, ecx
flac_library_LBB26_88:
        movsxd rdx, dword[rbx + 120]
        movsxd rax, dword[r13 - 124]
        imul rax, rdx
        add rax, rcx
        jmp flac_library_LBB26_89
flac_library_LBB26_59:
        xor eax, eax
        jmp flac_library_LBB26_101
flac_library_LBB26_83:
        xor eax, eax
flac_library_LBB26_89:
        movsxd rdx, dword[rbx + 116]
        movsxd rcx, dword[r13 - 120]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_90:
        movsxd rdx, dword[rbx + 112]
        movsxd rax, dword[r13 - 116]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_91:
        movsxd rdx, dword[rbx + 108]
        movsxd rcx, dword[r13 - 112]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_92:
        movsxd rdx, dword[rbx + 104]
        movsxd rax, dword[r13 - 108]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_93:
        movsxd rdx, dword[rbx + 100]
        movsxd rcx, dword[r13 - 104]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_94:
        movsxd rdx, dword[rbx + 96]
        movsxd rax, dword[r13 - 100]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_95:
        movsxd rdx, dword[rbx + 92]
        movsxd rcx, dword[r13 - 96]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_96:
        movsxd rdx, dword[rbx + 88]
        movsxd rax, dword[r13 - 92]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_97:
        movsxd rdx, dword[rbx + 84]
        movsxd rcx, dword[r13 - 88]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_98:
        movsxd rdx, dword[rbx + 80]
        movsxd rax, dword[r13 - 84]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_99:
        movsxd rdx, dword[rbx + 76]
        movsxd rcx, dword[r13 - 80]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_100:
        movsxd rdx, dword[rbx + 72]
        movsxd rax, dword[r13 - 76]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_101:
        movsxd rdx, dword[rbx + 68]
        movsxd rcx, dword[r13 - 72]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_102:
        movsxd rdx, dword[rbx + 64]
        movsxd rax, dword[r13 - 68]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_103:
        movsxd rdx, dword[rbx + 60]
        movsxd rcx, dword[r13 - 64]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_104:
        movsxd rdx, dword[rbx + 56]
        movsxd rax, dword[r13 - 60]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_105:
        movsxd rdx, dword[rbx + 52]
        movsxd rcx, dword[r13 - 56]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_106:
        movsxd rdx, dword[rbx + 48]
        movsxd rax, dword[r13 - 52]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_107:
        movsxd rdx, dword[rbx + 44]
        movsxd rcx, dword[r13 - 48]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_108:
        movsxd rdx, dword[rbx + 40]
        movsxd rax, dword[r13 - 44]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_109:
        movsxd rdx, dword[rbx + 36]
        movsxd rcx, dword[r13 - 40]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_110:
        movsxd rdx, dword[rbx + 32]
        movsxd rax, dword[r13 - 36]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_111:
        movsxd rdx, dword[rbx + 28]
        movsxd rcx, dword[r13 - 32]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_112:
        movsxd rdx, dword[rbx + 24]
        movsxd rax, dword[r13 - 28]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_113:
        movsxd rdx, dword[rbx + 20]
        movsxd rcx, dword[r13 - 24]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_114:
        movsxd rdx, dword[rbx + 16]
        movsxd rax, dword[r13 - 20]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_115:
        movsxd rdx, dword[rbx + 12]
        movsxd rcx, dword[r13 - 16]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_116:
        movsxd rdx, dword[rbx + 8]
        movsxd rax, dword[r13 - 12]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_117:
        movsxd rdx, dword[rbx + 4]
        movsxd rcx, dword[r13 - 8]
        imul rcx, rdx
        add rcx, rax
flac_library_LBB26_118:
        movsxd rdx, dword[rbx]
        movsxd rax, dword[r13 - 4]
        imul rax, rdx
        add rax, rcx
flac_library_LBB26_119:
        mov rcx, qword[rbp - 112]
        sar rax, cl
flac_library_LBB26_185:
        add dword[r13], eax
        add r13, 4
        jmp flac_library_LBB26_11
flac_library_LBB26_75:
        xor eax, eax
        jmp flac_library_LBB26_93
flac_library_LBB26_27:
        xor eax, eax
        jmp flac_library_LBB26_117
flac_library_LBB26_55:
        xor eax, eax
        jmp flac_library_LBB26_103
flac_library_LBB26_49:
        xor ecx, ecx
        jmp flac_library_LBB26_106
flac_library_LBB26_79:
        xor eax, eax
        jmp flac_library_LBB26_91
flac_library_LBB26_47:
        xor eax, eax
        jmp flac_library_LBB26_107
flac_library_LBB26_63:
        xor eax, eax
        jmp flac_library_LBB26_99
flac_library_LBB26_77:
        xor ecx, ecx
        jmp flac_library_LBB26_92
flac_library_LBB26_53:
        xor ecx, ecx
        jmp flac_library_LBB26_104
flac_library_LBB26_69:
        xor ecx, ecx
        jmp flac_library_LBB26_96
flac_library_LBB26_73:
        xor ecx, ecx
        jmp flac_library_LBB26_94
flac_library_LBB26_29:
        xor ecx, ecx
        jmp flac_library_LBB26_116
flac_library_LBB26_25:
        xor ecx, ecx
        jmp flac_library_LBB26_118
flac_library_LBB26_45:
        xor ecx, ecx
        jmp flac_library_LBB26_108
flac_library_LBB26_51:
        xor eax, eax
        jmp flac_library_LBB26_105
flac_library_LBB26_43:
        xor eax, eax
        jmp flac_library_LBB26_109
flac_library_LBB26_33:
        xor ecx, ecx
        jmp flac_library_LBB26_114
flac_library_LBB26_31:
        xor eax, eax
        jmp flac_library_LBB26_115
flac_library_LBB26_37:
        xor ecx, ecx
        jmp flac_library_LBB26_112
flac_library_LBB26_12:
        cmp dword[rbp - 52], 1
        mov r12d, dword[rbp - 96]
        mov r14b, byte[rbp - 43]
        mov r13d, dword[rbp - 92]
        je flac_library_LBB26_21
flac_library_LBB26_18:
        dec dword[rbp - 52]
        test r13b, r13b
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 104]
        lea rax, [rax + 4*rcx]
        mov qword[rbp - 88], rax
        mov eax, dword[rbp - 76]
        cmovne eax, r12d
        jmp flac_library_LBB26_5
flac_library_LBB26_21:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__decode_samples_with_residual__rice__scalar:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r12d, ecx
        mov r15, rdi
        push -1
        pop rax
        shl rax, cl
        mov r14, qword[rbp + 24]
        not eax
        mov qword[rbp - 160], rax
        push 63
        pop r13
        test r8d, r8d
        je flac_library_LBB27_1
        mov eax, edx
        and eax, -4
        mov qword[rbp - 152], rax
        lea rcx, [r14 + 4*rax]
        add esi, r9d
        sub r13d, r12d
        mov eax, r12d
        inc eax
        mov qword[rbp - 72], rax
        mov dword[rbp - 44], r8d
        movzx eax, r8b
        mov dword[rbp - 56], eax
        mov dword[rbp - 108], r9d
        mov eax, r9d
        mov qword[rbp - 136], rax
        mov dword[rbp - 172], esi
        cmp esi, 32
        mov qword[rbp - 64], r13
        mov dword[rbp - 112], edx
        mov qword[rbp - 184], rcx
        jbe flac_library_LBB27_65
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
flac_library_LBB27_71:
        cmp r14, rcx
        jae flac_library_LBB27_1174
        mov rax, qword[r15 + 4144]
        mov ebx, dword[r15 + 44]
        test rax, rax
        je flac_library_LBB27_105
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_74
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea edi, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov r8, 1152921504606846976
        cmp rsi, r8
        cmovae rcx, rsi
        cmovae edi, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add edi, dword[rdx + 4*rcx]
        mov rcx, rdi
        jmp flac_library_LBB27_76
flac_library_LBB27_74:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_76:
        dec ecx
        cmp ecx, 63
        ja flac_library_LBB27_105
        mov qword[rbp - 88], rcx
        jmp flac_library_LBB27_78
flac_library_LBB27_105:
        mov eax, r11d
        sub eax, ebx
        mov qword[rbp - 88], rax
flac_library_LBB27_106:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_125
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_122
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_116
        cmp edi, 2
        je flac_library_LBB27_117
        cmp edi, 3
        je flac_library_LBB27_118
        cmp edi, 4
        je flac_library_LBB27_119
        cmp edi, 5
        je flac_library_LBB27_120
        cmp edi, 6
        je flac_library_LBB27_121
        test edi, edi
        jne flac_library_LBB27_123
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_124
flac_library_LBB27_125:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov ebx, dword[r15 + 44]
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_127
flac_library_LBB27_116:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_117:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_118:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_119:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_120:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_121:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_122:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_123:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_124:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor ebx, ebx
flac_library_LBB27_127:
        mov ecx, r11d
        test rax, rax
        je flac_library_LBB27_132
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_129
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        mov r8, 1152921504606846976
        cmp rsi, r8
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_131
flac_library_LBB27_129:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_131:
        dec ecx
flac_library_LBB27_132:
        mov rdx, qword[rbp - 88]
        add edx, ecx
        mov qword[rbp - 88], rdx
        cmp ecx, 64
        jae flac_library_LBB27_106
flac_library_LBB27_78:
        shl rax, cl
        add ebx, ecx
        mov rdx, rax
        mov ecx, r13d
        shr rdx, cl
        mov qword[rbp - 128], rdx
        cmp ebx, r13d
        mov qword[rbp - 96], r14
        jbe flac_library_LBB27_79
        sub ebx, r13d
        mov r8d, dword[r15 + 40]
        cmp r8, 511
        ja flac_library_LBB27_102
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov r13, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_99
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_93
        cmp edi, 2
        je flac_library_LBB27_94
        cmp edi, 3
        je flac_library_LBB27_95
        cmp edi, 4
        je flac_library_LBB27_96
        cmp edi, 5
        je flac_library_LBB27_97
        cmp edi, 6
        je flac_library_LBB27_98
        test edi, edi
        jne flac_library_LBB27_100
        mov rdi, r13
        shr rdi, 56
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor esi, edi
        movzx eax, word[r9 + 2*rsi]
        xor edx, eax
        mov rsi, r13
        shr rsi, 48
        shl eax, 8
        movzx edx, dh
        xor esi, edx
        mov r10d, 255
        and esi, r10d
        movzx ecx, word[r9 + 2*rsi]
        xor eax, ecx
        mov rdx, r13
        shr rdx, 40
        shl ecx, 8
        movzx esi, ah
        xor edx, esi
        and edx, r10d
        movzx eax, word[r9 + 2*rdx]
        xor ecx, eax
        mov rdx, r13
        shr rdx, 32
        shl eax, 8
        movzx esi, ch
        xor edx, esi
        and edx, r10d
        movzx edx, word[r9 + 2*rdx]
        xor eax, edx
        mov esi, r13d
        shr esi, 24
        shl edx, 8
        movzx edi, ah
        xor edi, esi
        movzx esi, word[r9 + 2*rdi]
        xor edx, esi
        mov edi, r13d
        shr edi, 16
        shl esi, 8
        movzx edx, dh
        xor edx, edi
        and edx, r10d
        movzx edx, word[r9 + 2*rdx]
        xor esi, r13d
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r10d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, r13d
        and edx, r10d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_101
flac_library_LBB27_79:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add ebx, ecx
        mov r13d, ebx
        jmp flac_library_LBB27_80
flac_library_LBB27_102:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r13d, dword[r15 + 44]
        add r13d, ebx
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_104
flac_library_LBB27_93:
        mov rdi, r13
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_94:
        mov rsi, r13
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_95:
        mov rsi, r13
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_96:
        mov esi, r13d
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_97:
        mov esi, r13d
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_98:
        mov eax, r13d
        xor eax, edx
        shl edx, 8
        movzx eax, ah
        xor dx, word[r9 + 2*rax]
flac_library_LBB27_99:
        movzx eax, dx
        shl edx, 8
        shr eax, 8
        xor r13d, eax
        movzx eax, r13b
        xor dx, word[r9 + 2*rax]
flac_library_LBB27_100:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_101:
        lea eax, [r8 + 1]
        mov dword[r15 + 40], eax
        mov rax, qword[r15 + 8*r8 + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov r13d, ebx
flac_library_LBB27_104:
        mov ecx, ebx
        neg cl
        mov rdx, rax
        shr rdx, cl
        or qword[rbp - 128], rdx
        mov ecx, ebx
        shl rax, cl
flac_library_LBB27_80:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], r13d
        test rax, rax
        je flac_library_LBB27_163
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_82
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea r14d, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rcx, rsi
        cmovae r14d, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add r14d, dword[rdx + 4*rcx]
        jmp flac_library_LBB27_134
flac_library_LBB27_82:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov r14d, dword[rdx + 4*rcx]
flac_library_LBB27_134:
        dec r14d
        cmp r14d, 63
        ja flac_library_LBB27_163
        mov ecx, r14d
        jmp flac_library_LBB27_136
flac_library_LBB27_163:
        mov r14d, r11d
        sub r14d, r13d
flac_library_LBB27_164:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_183
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_180
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_174
        cmp edi, 2
        je flac_library_LBB27_175
        cmp edi, 3
        je flac_library_LBB27_176
        cmp edi, 4
        je flac_library_LBB27_177
        cmp edi, 5
        je flac_library_LBB27_178
        cmp edi, 6
        je flac_library_LBB27_179
        test edi, edi
        jne flac_library_LBB27_181
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_182
flac_library_LBB27_183:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r13d, dword[r15 + 44]
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_185
flac_library_LBB27_174:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_175:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_176:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_177:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_178:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_179:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_180:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_181:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_182:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor r13d, r13d
flac_library_LBB27_185:
        mov ecx, r11d
        test rax, rax
        je flac_library_LBB27_190
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_187
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        mov r8, 1152921504606846976
        cmp rsi, r8
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_189
flac_library_LBB27_187:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_189:
        dec ecx
flac_library_LBB27_190:
        add r14d, ecx
        cmp ecx, 64
        jae flac_library_LBB27_164
flac_library_LBB27_136:
        shl rax, cl
        add r13d, ecx
        mov rbx, rax
        mov rcx, qword[rbp - 64]
        shr rbx, cl
        cmp r13d, ecx
        mov qword[rbp - 144], rbx
        jbe flac_library_LBB27_137
        sub r13d, ecx
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_160
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_157
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_151
        cmp edi, 2
        je flac_library_LBB27_152
        cmp edi, 3
        je flac_library_LBB27_153
        cmp edi, 4
        je flac_library_LBB27_154
        cmp edi, 5
        je flac_library_LBB27_155
        cmp edi, 6
        je flac_library_LBB27_156
        test edi, edi
        jne flac_library_LBB27_158
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_159
flac_library_LBB27_137:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add r13d, ecx
        mov ebx, r13d
        jmp flac_library_LBB27_138
flac_library_LBB27_160:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov ebx, dword[r15 + 44]
        add ebx, r13d
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_162
flac_library_LBB27_151:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_152:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_153:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_154:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_155:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_156:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_157:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_158:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_159:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov ebx, r13d
flac_library_LBB27_162:
        mov ecx, r13d
        neg cl
        mov rdx, rax
        shr rdx, cl
        or qword[rbp - 144], rdx
        mov ecx, r13d
        shl rax, cl
flac_library_LBB27_138:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], ebx
        test rax, rax
        je flac_library_LBB27_221
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_140
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea r13d, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rcx, rsi
        cmovae r13d, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add r13d, dword[rdx + 4*rcx]
        jmp flac_library_LBB27_192
flac_library_LBB27_140:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov r13d, dword[rdx + 4*rcx]
flac_library_LBB27_192:
        dec r13d
        cmp r13d, 63
        ja flac_library_LBB27_221
        mov ecx, r13d
        jmp flac_library_LBB27_194
flac_library_LBB27_221:
        mov r13d, r11d
        sub r13d, ebx
flac_library_LBB27_222:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_241
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_238
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_232
        cmp edi, 2
        je flac_library_LBB27_233
        cmp edi, 3
        je flac_library_LBB27_234
        cmp edi, 4
        je flac_library_LBB27_235
        cmp edi, 5
        je flac_library_LBB27_236
        cmp edi, 6
        je flac_library_LBB27_237
        test edi, edi
        jne flac_library_LBB27_239
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_240
flac_library_LBB27_241:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov ebx, dword[r15 + 44]
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_243
flac_library_LBB27_232:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_233:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_234:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_235:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_236:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_237:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_238:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_239:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_240:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor ebx, ebx
flac_library_LBB27_243:
        mov ecx, r11d
        test rax, rax
        je flac_library_LBB27_248
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_245
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        mov r8, 1152921504606846976
        cmp rsi, r8
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_247
flac_library_LBB27_245:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_247:
        dec ecx
flac_library_LBB27_248:
        add r13d, ecx
        cmp ecx, 64
        jae flac_library_LBB27_222
flac_library_LBB27_194:
        shl rax, cl
        add ebx, ecx
        mov rdx, rax
        mov rcx, qword[rbp - 64]
        shr rdx, cl
        mov qword[rbp - 120], rdx
        cmp ebx, ecx
        mov qword[rbp - 104], r12
        jbe flac_library_LBB27_195
        sub ebx, ecx
        mov r8d, dword[r15 + 40]
        cmp r8, 511
        ja flac_library_LBB27_218
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov r10, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_215
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_209
        cmp edi, 2
        je flac_library_LBB27_210
        cmp edi, 3
        je flac_library_LBB27_211
        cmp edi, 4
        je flac_library_LBB27_212
        cmp edi, 5
        je flac_library_LBB27_213
        cmp edi, 6
        je flac_library_LBB27_214
        test edi, edi
        jne flac_library_LBB27_216
        mov rdi, r10
        shr rdi, 56
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor esi, edi
        movzx eax, word[r9 + 2*rsi]
        xor edx, eax
        mov rsi, r10
        shr rsi, 48
        shl eax, 8
        movzx edx, dh
        xor esi, edx
        mov ecx, 255
        and esi, ecx
        movzx edi, word[r9 + 2*rsi]
        xor eax, edi
        mov rdx, r10
        shr rdx, 40
        shl edi, 8
        movzx esi, ah
        xor edx, esi
        and edx, ecx
        movzx eax, word[r9 + 2*rdx]
        xor edi, eax
        mov rdx, r10
        shr rdx, 32
        shl eax, 8
        mov ecx, edi
        movzx esi, ch
        xor edx, esi
        mov ecx, 255
        and edx, ecx
        movzx edx, word[r9 + 2*rdx]
        xor eax, edx
        mov esi, r10d
        shr esi, 24
        shl edx, 8
        movzx edi, ah
        xor edi, esi
        movzx esi, word[r9 + 2*rdi]
        xor edx, esi
        mov edi, r10d
        shr edi, 16
        shl esi, 8
        movzx edx, dh
        xor edx, edi
        mov eax, 255
        and edx, eax
        movzx edx, word[r9 + 2*rdx]
        xor esi, r10d
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, eax
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, r10d
        and edx, eax
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_217
flac_library_LBB27_195:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add ebx, ecx
        mov r8d, ebx
        jmp flac_library_LBB27_196
flac_library_LBB27_218:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r8d, dword[r15 + 44]
        add r8d, ebx
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_220
flac_library_LBB27_209:
        mov rdi, r10
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_210:
        mov rsi, r10
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_211:
        mov rsi, r10
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_212:
        mov esi, r10d
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_213:
        mov esi, r10d
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_214:
        mov eax, r10d
        xor eax, edx
        shl edx, 8
        movzx eax, ah
        xor dx, word[r9 + 2*rax]
flac_library_LBB27_215:
        movzx eax, dx
        shl edx, 8
        shr eax, 8
        xor r10d, eax
        movzx eax, r10b
        xor dx, word[r9 + 2*rax]
flac_library_LBB27_216:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_217:
        lea eax, [r8 + 1]
        mov dword[r15 + 40], eax
        mov rax, qword[r15 + 8*r8 + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov r8d, ebx
flac_library_LBB27_220:
        mov ecx, ebx
        neg cl
        mov rdx, rax
        shr rdx, cl
        or qword[rbp - 120], rdx
        mov ecx, ebx
        shl rax, cl
flac_library_LBB27_196:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], r8d
        test rax, rax
        mov rbx, qword[rbp + 16]
        je flac_library_LBB27_278
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_198
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r12d, r8d
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        mov r8d, r12d
        cmovae rsi, rdi
        cmovae edx, ecx
        lea r12d, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rcx, rsi
        cmovae r12d, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add r12d, dword[rdx + 4*rcx]
        jmp flac_library_LBB27_250
flac_library_LBB27_198:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov r12d, dword[rdx + 4*rcx]
flac_library_LBB27_250:
        dec r12d
        cmp r12d, 63
        ja flac_library_LBB27_278
        mov ecx, r12d
        jmp flac_library_LBB27_252
flac_library_LBB27_278:
        mov r12d, r11d
        sub r12d, r8d
        mov qword[rbp - 192], r15
flac_library_LBB27_279:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_298
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_295
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_289
        cmp edi, 2
        je flac_library_LBB27_290
        cmp edi, 3
        je flac_library_LBB27_291
        cmp edi, 4
        je flac_library_LBB27_292
        cmp edi, 5
        je flac_library_LBB27_293
        cmp edi, 6
        je flac_library_LBB27_294
        test edi, edi
        jne flac_library_LBB27_296
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, qword[rbp + 16]
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_297
flac_library_LBB27_298:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r8d, dword[r15 + 44]
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_300
flac_library_LBB27_289:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_290:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_291:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_292:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_293:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_294:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
        mov rbx, qword[rbp + 16]
flac_library_LBB27_295:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_296:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_297:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor r8d, r8d
flac_library_LBB27_300:
        mov ecx, r11d
        test rax, rax
        je flac_library_LBB27_305
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_302
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r15, r12
        mov r12, r13
        mov r10d, r11d
        mov r11, rbx
        mov ebx, r8d
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        mov r8d, ebx
        mov rbx, r11
        mov r11d, r10d
        mov r10, 1152921504606846976
        mov r13, r12
        mov r12, r15
        mov r15, qword[rbp - 192]
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        cmp rsi, r10
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_304
flac_library_LBB27_302:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_304:
        dec ecx
flac_library_LBB27_305:
        add r12d, ecx
        cmp ecx, 64
        jae flac_library_LBB27_279
flac_library_LBB27_252:
        shl rax, cl
        add r8d, ecx
        mov r10, rax
        mov rcx, qword[rbp - 64]
        shr r10, cl
        cmp r8d, ecx
        jbe flac_library_LBB27_253
        sub r8d, ecx
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_275
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_272
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_266
        cmp edi, 2
        je flac_library_LBB27_267
        cmp edi, 3
        je flac_library_LBB27_268
        cmp edi, 4
        je flac_library_LBB27_269
        cmp edi, 5
        je flac_library_LBB27_270
        cmp edi, 6
        je flac_library_LBB27_271
        test edi, edi
        jne flac_library_LBB27_273
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov dword[rbp - 76], r8d
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, qword[rbp + 16]
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        mov r8d, dword[rbp - 76]
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_274
flac_library_LBB27_253:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add r8d, ecx
        mov edx, r8d
        jmp flac_library_LBB27_254
flac_library_LBB27_275:
        mov qword[rbp - 168], r10
        mov dword[rbp - 76], r8d
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov edx, dword[r15 + 44]
        mov r8d, dword[rbp - 76]
        add edx, r8d
        push 64
        pop r11
        lea r9, [drflac__crc16_table]
        mov r10, qword[rbp - 168]
        jmp flac_library_LBB27_277
flac_library_LBB27_266:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_267:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_268:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_269:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_270:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_271:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
        mov rbx, qword[rbp + 16]
flac_library_LBB27_272:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_273:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_274:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov edx, r8d
flac_library_LBB27_277:
        mov ecx, r8d
        neg cl
        mov rsi, rax
        shr rsi, cl
        or r10, rsi
        mov ecx, r8d
        shl rax, cl
flac_library_LBB27_254:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], edx
        mov rax, qword[rbp - 160]
        mov rdx, qword[rbp - 128]
        and edx, eax
        mov rcx, qword[rbp - 104]
        mov rdi, qword[rbp - 88]
        shl edi, cl
        shl r14d, cl
        or edi, edx
        mov rdx, qword[rbp - 144]
        and edx, eax
        or r14d, edx
        mov rdx, qword[rbp - 120]
        and edx, eax
        shl r13d, cl
        or r13d, edx
        mov esi, edi
        shr esi, 1
        and edi, 1
        lea rdx, [flac_library_L__const_drflac__decode_samples_with_residual__rice__scalar_zeroorder_t]
        xor esi, dword[rdx + 4*rdi]
        mov edi, r14d
        shr edi, 1
        and r14d, 1
        xor edi, dword[rdx + 4*r14]
        and r10d, eax
        mov r8, rcx
        shl r12d, cl
        or r12d, r10d
        mov eax, r13d
        shr eax, 1
        and r13d, 1
        xor eax, dword[rdx + 4*r13]
        mov ecx, r12d
        shr ecx, 1
        and r12d, 1
        xor ecx, dword[rdx + 4*r12]
        mov edx, ecx
        cmp byte[rbp - 44], 1
        je flac_library_LBB27_255
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        mov r14, qword[rbp - 96]
        mov r13, qword[rbp - 64]
        je flac_library_LBB27_307
        cmp ecx, 3
        mov r12, r8
        je flac_library_LBB27_309
        cmp ecx, 4
        je flac_library_LBB27_311
        cmp ecx, 5
        je flac_library_LBB27_313
        cmp ecx, 6
        je flac_library_LBB27_315
        cmp ecx, 7
        je flac_library_LBB27_317
        cmp ecx, 8
        je flac_library_LBB27_319
        cmp ecx, 9
        je flac_library_LBB27_321
        cmp ecx, 10
        je flac_library_LBB27_323
        cmp ecx, 11
        je flac_library_LBB27_325
        cmp ecx, 12
        je flac_library_LBB27_327
        cmp ecx, 13
        je flac_library_LBB27_329
        cmp ecx, 14
        je flac_library_LBB27_331
        cmp ecx, 15
        je flac_library_LBB27_333
        cmp ecx, 16
        je flac_library_LBB27_335
        cmp ecx, 17
        je flac_library_LBB27_337
        cmp ecx, 18
        je flac_library_LBB27_339
        cmp ecx, 19
        je flac_library_LBB27_341
        cmp ecx, 20
        je flac_library_LBB27_343
        cmp ecx, 21
        je flac_library_LBB27_345
        cmp ecx, 22
        je flac_library_LBB27_347
        cmp ecx, 23
        je flac_library_LBB27_349
        cmp ecx, 24
        je flac_library_LBB27_351
        cmp ecx, 25
        je flac_library_LBB27_353
        cmp ecx, 26
        je flac_library_LBB27_355
        cmp ecx, 27
        je flac_library_LBB27_357
        cmp ecx, 28
        je flac_library_LBB27_359
        cmp ecx, 29
        je flac_library_LBB27_361
        cmp ecx, 30
        je flac_library_LBB27_363
        cmp ecx, 31
        je flac_library_LBB27_365
        mov r8d, 0
        cmp ecx, 32
        jne flac_library_LBB27_399
        movsxd rcx, dword[rbx + 124]
        movsxd r8, dword[r14 - 128]
        imul r8, rcx
        jmp flac_library_LBB27_368
flac_library_LBB27_315:
        xor ecx, ecx
        jmp flac_library_LBB27_393
flac_library_LBB27_337:
        xor r8d, r8d
        jmp flac_library_LBB27_382
flac_library_LBB27_341:
        xor r8d, r8d
        jmp flac_library_LBB27_380
flac_library_LBB27_347:
        xor ecx, ecx
        jmp flac_library_LBB27_377
flac_library_LBB27_361:
        xor r8d, r8d
        jmp flac_library_LBB27_370
flac_library_LBB27_345:
        xor r8d, r8d
        jmp flac_library_LBB27_378
flac_library_LBB27_351:
        xor ecx, ecx
        jmp flac_library_LBB27_375
flac_library_LBB27_319:
        xor ecx, ecx
        jmp flac_library_LBB27_391
flac_library_LBB27_321:
        xor r8d, r8d
        jmp flac_library_LBB27_390
flac_library_LBB27_365:
        xor r8d, r8d
flac_library_LBB27_368:
        movsxd r9, dword[rbx + 120]
        movsxd rcx, dword[r14 - 124]
        imul rcx, r9
        add rcx, r8
        jmp flac_library_LBB27_369
flac_library_LBB27_339:
        xor ecx, ecx
        jmp flac_library_LBB27_381
flac_library_LBB27_363:
        xor ecx, ecx
flac_library_LBB27_369:
        movsxd r9, dword[rbx + 116]
        movsxd r8, dword[r14 - 120]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_370:
        movsxd r9, dword[rbx + 112]
        movsxd rcx, dword[r14 - 116]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_371:
        movsxd r9, dword[rbx + 108]
        movsxd r8, dword[r14 - 112]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_372:
        movsxd r9, dword[rbx + 104]
        movsxd rcx, dword[r14 - 108]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_373:
        movsxd r9, dword[rbx + 100]
        movsxd r8, dword[r14 - 104]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_374:
        movsxd r9, dword[rbx + 96]
        movsxd rcx, dword[r14 - 100]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_375:
        movsxd r9, dword[rbx + 92]
        movsxd r8, dword[r14 - 96]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_376:
        movsxd r9, dword[rbx + 88]
        movsxd rcx, dword[r14 - 92]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_377:
        movsxd r9, dword[rbx + 84]
        movsxd r8, dword[r14 - 88]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_378:
        movsxd r9, dword[rbx + 80]
        movsxd rcx, dword[r14 - 84]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_379:
        movsxd r9, dword[rbx + 76]
        movsxd r8, dword[r14 - 80]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_380:
        movsxd r9, dword[rbx + 72]
        movsxd rcx, dword[r14 - 76]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_381:
        movsxd r9, dword[rbx + 68]
        movsxd r8, dword[r14 - 72]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_382:
        movsxd r9, dword[rbx + 64]
        movsxd rcx, dword[r14 - 68]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_383:
        movsxd r9, dword[rbx + 60]
        movsxd r8, dword[r14 - 64]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_384:
        movsxd r9, dword[rbx + 56]
        movsxd rcx, dword[r14 - 60]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_385:
        movsxd r9, dword[rbx + 52]
        movsxd r8, dword[r14 - 56]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_386:
        movsxd r9, dword[rbx + 48]
        movsxd rcx, dword[r14 - 52]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_387:
        movsxd r9, dword[rbx + 44]
        movsxd r8, dword[r14 - 48]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_388:
        movsxd r9, dword[rbx + 40]
        movsxd rcx, dword[r14 - 44]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_389:
        movsxd r9, dword[rbx + 36]
        movsxd r8, dword[r14 - 40]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_390:
        movsxd r9, dword[rbx + 32]
        movsxd rcx, dword[r14 - 36]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_391:
        movsxd r9, dword[rbx + 28]
        movsxd r8, dword[r14 - 32]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_392:
        movsxd r9, dword[rbx + 24]
        movsxd rcx, dword[r14 - 28]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_393:
        movsxd r9, dword[rbx + 20]
        movsxd r8, dword[r14 - 24]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_394:
        movsxd r9, dword[rbx + 16]
        movsxd rcx, dword[r14 - 20]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_395:
        movsxd r9, dword[rbx + 12]
        movsxd r8, dword[r14 - 16]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_396:
        movsxd r9, dword[rbx + 8]
        movsxd rcx, dword[r14 - 12]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_397:
        movsxd r8, dword[rbx + 4]
        movsxd r9, dword[r14 - 8]
        imul r9, r8
        add r9, rcx
flac_library_LBB27_398:
        movsxd rcx, dword[rbx]
        movsxd r8, dword[r14 - 4]
        imul r8, rcx
        add r8, r9
        lea r9, [drflac__crc16_table]
flac_library_LBB27_399:
        mov rcx, qword[rbp - 136]
        sar r8, cl
        add esi, r8d
        mov dword[r14], esi
        movsxd rsi, esi
        cmp byte[rbp - 44], 1
        je flac_library_LBB27_400
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        je flac_library_LBB27_402
        cmp ecx, 3
        je flac_library_LBB27_404
        cmp ecx, 4
        je flac_library_LBB27_406
        cmp ecx, 5
        je flac_library_LBB27_408
        cmp ecx, 6
        je flac_library_LBB27_410
        cmp ecx, 7
        je flac_library_LBB27_412
        cmp ecx, 8
        je flac_library_LBB27_414
        cmp ecx, 9
        je flac_library_LBB27_416
        cmp ecx, 10
        je flac_library_LBB27_418
        cmp ecx, 11
        je flac_library_LBB27_420
        cmp ecx, 12
        je flac_library_LBB27_422
        cmp ecx, 13
        je flac_library_LBB27_424
        cmp ecx, 14
        je flac_library_LBB27_426
        cmp ecx, 15
        je flac_library_LBB27_428
        cmp ecx, 16
        je flac_library_LBB27_430
        cmp ecx, 17
        je flac_library_LBB27_432
        cmp ecx, 18
        je flac_library_LBB27_434
        cmp ecx, 19
        je flac_library_LBB27_436
        cmp ecx, 20
        je flac_library_LBB27_438
        cmp ecx, 21
        je flac_library_LBB27_440
        cmp ecx, 22
        je flac_library_LBB27_442
        cmp ecx, 23
        je flac_library_LBB27_444
        cmp ecx, 24
        je flac_library_LBB27_446
        cmp ecx, 25
        je flac_library_LBB27_448
        cmp ecx, 26
        je flac_library_LBB27_450
        cmp ecx, 27
        je flac_library_LBB27_452
        cmp ecx, 28
        je flac_library_LBB27_454
        cmp ecx, 29
        je flac_library_LBB27_456
        cmp ecx, 30
        je flac_library_LBB27_458
        cmp ecx, 31
        je flac_library_LBB27_460
        mov r8d, 0
        cmp ecx, 32
        jne flac_library_LBB27_494
        movsxd rcx, dword[rbx + 124]
        movsxd r8, dword[r14 - 124]
        imul r8, rcx
        jmp flac_library_LBB27_463
flac_library_LBB27_410:
        xor ecx, ecx
        jmp flac_library_LBB27_488
flac_library_LBB27_432:
        xor r8d, r8d
        jmp flac_library_LBB27_477
flac_library_LBB27_436:
        xor r8d, r8d
        jmp flac_library_LBB27_475
flac_library_LBB27_442:
        xor ecx, ecx
        jmp flac_library_LBB27_472
flac_library_LBB27_456:
        xor r8d, r8d
        jmp flac_library_LBB27_465
flac_library_LBB27_440:
        xor r8d, r8d
        jmp flac_library_LBB27_473
flac_library_LBB27_446:
        xor ecx, ecx
        jmp flac_library_LBB27_470
flac_library_LBB27_414:
        xor ecx, ecx
        jmp flac_library_LBB27_486
flac_library_LBB27_416:
        xor r8d, r8d
        jmp flac_library_LBB27_485
flac_library_LBB27_460:
        xor r8d, r8d
flac_library_LBB27_463:
        movsxd r9, dword[rbx + 120]
        movsxd rcx, dword[r14 - 120]
        imul rcx, r9
        add rcx, r8
        jmp flac_library_LBB27_464
flac_library_LBB27_434:
        xor ecx, ecx
        jmp flac_library_LBB27_476
flac_library_LBB27_458:
        xor ecx, ecx
flac_library_LBB27_464:
        movsxd r9, dword[rbx + 116]
        movsxd r8, dword[r14 - 116]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_465:
        movsxd r9, dword[rbx + 112]
        movsxd rcx, dword[r14 - 112]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_466:
        movsxd r9, dword[rbx + 108]
        movsxd r8, dword[r14 - 108]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_467:
        movsxd r9, dword[rbx + 104]
        movsxd rcx, dword[r14 - 104]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_468:
        movsxd r9, dword[rbx + 100]
        movsxd r8, dword[r14 - 100]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_469:
        movsxd r9, dword[rbx + 96]
        movsxd rcx, dword[r14 - 96]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_470:
        movsxd r9, dword[rbx + 92]
        movsxd r8, dword[r14 - 92]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_471:
        movsxd r9, dword[rbx + 88]
        movsxd rcx, dword[r14 - 88]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_472:
        movsxd r9, dword[rbx + 84]
        movsxd r8, dword[r14 - 84]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_473:
        movsxd r9, dword[rbx + 80]
        movsxd rcx, dword[r14 - 80]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_474:
        movsxd r9, dword[rbx + 76]
        movsxd r8, dword[r14 - 76]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_475:
        movsxd r9, dword[rbx + 72]
        movsxd rcx, dword[r14 - 72]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_476:
        movsxd r9, dword[rbx + 68]
        movsxd r8, dword[r14 - 68]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_477:
        movsxd r9, dword[rbx + 64]
        movsxd rcx, dword[r14 - 64]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_478:
        movsxd r9, dword[rbx + 60]
        movsxd r8, dword[r14 - 60]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_479:
        movsxd r9, dword[rbx + 56]
        movsxd rcx, dword[r14 - 56]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_480:
        movsxd r9, dword[rbx + 52]
        movsxd r8, dword[r14 - 52]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_481:
        movsxd r9, dword[rbx + 48]
        movsxd rcx, dword[r14 - 48]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_482:
        movsxd r9, dword[rbx + 44]
        movsxd r8, dword[r14 - 44]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_483:
        movsxd r9, dword[rbx + 40]
        movsxd rcx, dword[r14 - 40]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_484:
        movsxd r9, dword[rbx + 36]
        movsxd r8, dword[r14 - 36]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_485:
        movsxd r9, dword[rbx + 32]
        movsxd rcx, dword[r14 - 32]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_486:
        movsxd r9, dword[rbx + 28]
        movsxd r8, dword[r14 - 28]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_487:
        movsxd r9, dword[rbx + 24]
        movsxd rcx, dword[r14 - 24]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_488:
        movsxd r9, dword[rbx + 20]
        movsxd r8, dword[r14 - 20]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_489:
        movsxd r9, dword[rbx + 16]
        movsxd rcx, dword[r14 - 16]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_490:
        movsxd r9, dword[rbx + 12]
        movsxd r8, dword[r14 - 12]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_491:
        movsxd r9, dword[rbx + 8]
        movsxd rcx, dword[r14 - 8]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_492:
        movsxd r8, dword[rbx + 4]
        movsxd r9, dword[r14 - 4]
        imul r9, r8
        add r9, rcx
flac_library_LBB27_493:
        movsxd r8, dword[rbx]
        imul r8, rsi
        add r8, r9
        lea r9, [drflac__crc16_table]
flac_library_LBB27_494:
        mov rcx, qword[rbp - 136]
        sar r8, cl
        add edi, r8d
        mov dword[r14 + 4], edi
        movsxd rdi, edi
        cmp byte[rbp - 44], 1
        je flac_library_LBB27_495
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        je flac_library_LBB27_497
        cmp ecx, 3
        je flac_library_LBB27_499
        cmp ecx, 4
        je flac_library_LBB27_501
        cmp ecx, 5
        je flac_library_LBB27_503
        cmp ecx, 6
        je flac_library_LBB27_505
        cmp ecx, 7
        je flac_library_LBB27_507
        cmp ecx, 8
        je flac_library_LBB27_509
        cmp ecx, 9
        je flac_library_LBB27_511
        cmp ecx, 10
        je flac_library_LBB27_513
        cmp ecx, 11
        je flac_library_LBB27_515
        cmp ecx, 12
        je flac_library_LBB27_517
        cmp ecx, 13
        je flac_library_LBB27_519
        cmp ecx, 14
        je flac_library_LBB27_521
        cmp ecx, 15
        je flac_library_LBB27_523
        cmp ecx, 16
        je flac_library_LBB27_525
        cmp ecx, 17
        je flac_library_LBB27_527
        cmp ecx, 18
        je flac_library_LBB27_529
        cmp ecx, 19
        je flac_library_LBB27_531
        cmp ecx, 20
        je flac_library_LBB27_533
        cmp ecx, 21
        je flac_library_LBB27_535
        cmp ecx, 22
        je flac_library_LBB27_537
        cmp ecx, 23
        je flac_library_LBB27_539
        cmp ecx, 24
        je flac_library_LBB27_541
        cmp ecx, 25
        je flac_library_LBB27_543
        cmp ecx, 26
        je flac_library_LBB27_545
        cmp ecx, 27
        je flac_library_LBB27_547
        cmp ecx, 28
        je flac_library_LBB27_549
        cmp ecx, 29
        je flac_library_LBB27_551
        cmp ecx, 30
        je flac_library_LBB27_553
        cmp ecx, 31
        je flac_library_LBB27_555
        mov r8d, 0
        cmp ecx, 32
        jne flac_library_LBB27_589
        movsxd rcx, dword[rbx + 124]
        movsxd r8, dword[r14 - 120]
        imul r8, rcx
        jmp flac_library_LBB27_558
flac_library_LBB27_505:
        xor ecx, ecx
        jmp flac_library_LBB27_583
flac_library_LBB27_527:
        xor r8d, r8d
        jmp flac_library_LBB27_572
flac_library_LBB27_531:
        xor r8d, r8d
        jmp flac_library_LBB27_570
flac_library_LBB27_537:
        xor ecx, ecx
        jmp flac_library_LBB27_567
flac_library_LBB27_551:
        xor r8d, r8d
        jmp flac_library_LBB27_560
flac_library_LBB27_535:
        xor r8d, r8d
        jmp flac_library_LBB27_568
flac_library_LBB27_541:
        xor ecx, ecx
        jmp flac_library_LBB27_565
flac_library_LBB27_509:
        xor ecx, ecx
        jmp flac_library_LBB27_581
flac_library_LBB27_511:
        xor r8d, r8d
        jmp flac_library_LBB27_580
flac_library_LBB27_555:
        xor r8d, r8d
flac_library_LBB27_558:
        movsxd r9, dword[rbx + 120]
        movsxd rcx, dword[r14 - 116]
        imul rcx, r9
        add rcx, r8
        jmp flac_library_LBB27_559
flac_library_LBB27_529:
        xor ecx, ecx
        jmp flac_library_LBB27_571
flac_library_LBB27_553:
        xor ecx, ecx
flac_library_LBB27_559:
        movsxd r9, dword[rbx + 116]
        movsxd r8, dword[r14 - 112]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_560:
        movsxd r9, dword[rbx + 112]
        movsxd rcx, dword[r14 - 108]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_561:
        movsxd r9, dword[rbx + 108]
        movsxd r8, dword[r14 - 104]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_562:
        movsxd r9, dword[rbx + 104]
        movsxd rcx, dword[r14 - 100]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_563:
        movsxd r9, dword[rbx + 100]
        movsxd r8, dword[r14 - 96]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_564:
        movsxd r9, dword[rbx + 96]
        movsxd rcx, dword[r14 - 92]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_565:
        movsxd r9, dword[rbx + 92]
        movsxd r8, dword[r14 - 88]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_566:
        movsxd r9, dword[rbx + 88]
        movsxd rcx, dword[r14 - 84]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_567:
        movsxd r9, dword[rbx + 84]
        movsxd r8, dword[r14 - 80]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_568:
        movsxd r9, dword[rbx + 80]
        movsxd rcx, dword[r14 - 76]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_569:
        movsxd r9, dword[rbx + 76]
        movsxd r8, dword[r14 - 72]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_570:
        movsxd r9, dword[rbx + 72]
        movsxd rcx, dword[r14 - 68]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_571:
        movsxd r9, dword[rbx + 68]
        movsxd r8, dword[r14 - 64]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_572:
        movsxd r9, dword[rbx + 64]
        movsxd rcx, dword[r14 - 60]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_573:
        movsxd r9, dword[rbx + 60]
        movsxd r8, dword[r14 - 56]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_574:
        movsxd r9, dword[rbx + 56]
        movsxd rcx, dword[r14 - 52]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_575:
        movsxd r9, dword[rbx + 52]
        movsxd r8, dword[r14 - 48]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_576:
        movsxd r9, dword[rbx + 48]
        movsxd rcx, dword[r14 - 44]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_577:
        movsxd r9, dword[rbx + 44]
        movsxd r8, dword[r14 - 40]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_578:
        movsxd r9, dword[rbx + 40]
        movsxd rcx, dword[r14 - 36]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_579:
        movsxd r9, dword[rbx + 36]
        movsxd r8, dword[r14 - 32]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_580:
        movsxd r9, dword[rbx + 32]
        movsxd rcx, dword[r14 - 28]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_581:
        movsxd r9, dword[rbx + 28]
        movsxd r8, dword[r14 - 24]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_582:
        movsxd r9, dword[rbx + 24]
        movsxd rcx, dword[r14 - 20]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_583:
        movsxd r9, dword[rbx + 20]
        movsxd r8, dword[r14 - 16]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_584:
        movsxd r9, dword[rbx + 16]
        movsxd rcx, dword[r14 - 12]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_585:
        movsxd r9, dword[rbx + 12]
        movsxd r8, dword[r14 - 8]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_586:
        movsxd r9, dword[rbx + 8]
        movsxd rcx, dword[r14 - 4]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_587:
        movsxd r9, dword[rbx + 4]
        imul r9, rsi
        add r9, rcx
flac_library_LBB27_588:
        movsxd r8, dword[rbx]
        imul r8, rdi
        add r8, r9
        lea r9, [drflac__crc16_table]
flac_library_LBB27_589:
        mov rcx, qword[rbp - 136]
        sar r8, cl
        add eax, r8d
        mov dword[r14 + 8], eax
        cmp byte[rbp - 44], 1
        je flac_library_LBB27_590
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        je flac_library_LBB27_592
        cmp ecx, 3
        je flac_library_LBB27_594
        cmp ecx, 4
        je flac_library_LBB27_596
        cmp ecx, 5
        je flac_library_LBB27_598
        cmp ecx, 6
        je flac_library_LBB27_600
        cmp ecx, 7
        je flac_library_LBB27_602
        cmp ecx, 8
        je flac_library_LBB27_604
        cmp ecx, 9
        je flac_library_LBB27_606
        cmp ecx, 10
        je flac_library_LBB27_608
        cmp ecx, 11
        je flac_library_LBB27_610
        cmp ecx, 12
        je flac_library_LBB27_612
        cmp ecx, 13
        je flac_library_LBB27_614
        cmp ecx, 14
        je flac_library_LBB27_616
        cmp ecx, 15
        je flac_library_LBB27_618
        cmp ecx, 16
        je flac_library_LBB27_620
        cmp ecx, 17
        je flac_library_LBB27_622
        cmp ecx, 18
        je flac_library_LBB27_624
        cmp ecx, 19
        je flac_library_LBB27_626
        cmp ecx, 20
        je flac_library_LBB27_628
        cmp ecx, 21
        je flac_library_LBB27_630
        cmp ecx, 22
        je flac_library_LBB27_632
        cmp ecx, 23
        je flac_library_LBB27_634
        cmp ecx, 24
        je flac_library_LBB27_636
        cmp ecx, 25
        je flac_library_LBB27_638
        cmp ecx, 26
        je flac_library_LBB27_640
        cmp ecx, 27
        je flac_library_LBB27_642
        cmp ecx, 28
        je flac_library_LBB27_644
        cmp ecx, 29
        je flac_library_LBB27_646
        cmp ecx, 30
        je flac_library_LBB27_648
        cmp ecx, 31
        je flac_library_LBB27_650
        mov r8d, 0
        cmp ecx, 32
        jne flac_library_LBB27_684
        movsxd rcx, dword[rbx + 124]
        movsxd r8, dword[r14 - 116]
        imul r8, rcx
        jmp flac_library_LBB27_653
flac_library_LBB27_600:
        xor ecx, ecx
        jmp flac_library_LBB27_678
flac_library_LBB27_622:
        xor r8d, r8d
        jmp flac_library_LBB27_667
flac_library_LBB27_626:
        xor r8d, r8d
        jmp flac_library_LBB27_665
flac_library_LBB27_632:
        xor ecx, ecx
        jmp flac_library_LBB27_662
flac_library_LBB27_646:
        xor r8d, r8d
        jmp flac_library_LBB27_655
flac_library_LBB27_630:
        xor r8d, r8d
        jmp flac_library_LBB27_663
flac_library_LBB27_636:
        xor ecx, ecx
        jmp flac_library_LBB27_660
flac_library_LBB27_604:
        xor ecx, ecx
        jmp flac_library_LBB27_676
flac_library_LBB27_606:
        xor r8d, r8d
        jmp flac_library_LBB27_675
flac_library_LBB27_650:
        xor r8d, r8d
flac_library_LBB27_653:
        movsxd r9, dword[rbx + 120]
        movsxd rcx, dword[r14 - 112]
        imul rcx, r9
        add rcx, r8
        jmp flac_library_LBB27_654
flac_library_LBB27_624:
        xor ecx, ecx
        jmp flac_library_LBB27_666
flac_library_LBB27_648:
        xor ecx, ecx
flac_library_LBB27_654:
        movsxd r9, dword[rbx + 116]
        movsxd r8, dword[r14 - 108]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_655:
        movsxd r9, dword[rbx + 112]
        movsxd rcx, dword[r14 - 104]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_656:
        movsxd r9, dword[rbx + 108]
        movsxd r8, dword[r14 - 100]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_657:
        movsxd r9, dword[rbx + 104]
        movsxd rcx, dword[r14 - 96]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_658:
        movsxd r9, dword[rbx + 100]
        movsxd r8, dword[r14 - 92]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_659:
        movsxd r9, dword[rbx + 96]
        movsxd rcx, dword[r14 - 88]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_660:
        movsxd r9, dword[rbx + 92]
        movsxd r8, dword[r14 - 84]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_661:
        movsxd r9, dword[rbx + 88]
        movsxd rcx, dword[r14 - 80]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_662:
        movsxd r9, dword[rbx + 84]
        movsxd r8, dword[r14 - 76]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_663:
        movsxd r9, dword[rbx + 80]
        movsxd rcx, dword[r14 - 72]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_664:
        movsxd r9, dword[rbx + 76]
        movsxd r8, dword[r14 - 68]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_665:
        movsxd r9, dword[rbx + 72]
        movsxd rcx, dword[r14 - 64]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_666:
        movsxd r9, dword[rbx + 68]
        movsxd r8, dword[r14 - 60]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_667:
        movsxd r9, dword[rbx + 64]
        movsxd rcx, dword[r14 - 56]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_668:
        movsxd r9, dword[rbx + 60]
        movsxd r8, dword[r14 - 52]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_669:
        movsxd r9, dword[rbx + 56]
        movsxd rcx, dword[r14 - 48]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_670:
        movsxd r9, dword[rbx + 52]
        movsxd r8, dword[r14 - 44]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_671:
        movsxd r9, dword[rbx + 48]
        movsxd rcx, dword[r14 - 40]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_672:
        movsxd r9, dword[rbx + 44]
        movsxd r8, dword[r14 - 36]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_673:
        movsxd r9, dword[rbx + 40]
        movsxd rcx, dword[r14 - 32]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_674:
        movsxd r9, dword[rbx + 36]
        movsxd r8, dword[r14 - 28]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_675:
        movsxd r9, dword[rbx + 32]
        movsxd rcx, dword[r14 - 24]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_676:
        movsxd r9, dword[rbx + 28]
        movsxd r8, dword[r14 - 20]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_677:
        movsxd r9, dword[rbx + 24]
        movsxd rcx, dword[r14 - 16]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_678:
        movsxd r9, dword[rbx + 20]
        movsxd r8, dword[r14 - 12]
        imul r8, r9
        add r8, rcx
flac_library_LBB27_679:
        movsxd r9, dword[rbx + 16]
        movsxd rcx, dword[r14 - 8]
        imul rcx, r9
        add rcx, r8
flac_library_LBB27_680:
        movsxd r9, dword[rbx + 12]
        movsxd r8, dword[r14 - 4]
        imul r8, r9
        add r8, rcx
        lea r9, [drflac__crc16_table]
flac_library_LBB27_681:
        movsxd rcx, dword[rbx + 8]
        imul rsi, rcx
        add rsi, r8
flac_library_LBB27_682:
        movsxd rcx, dword[rbx + 4]
        imul rdi, rcx
        add rdi, rsi
flac_library_LBB27_683:
        movsxd rcx, dword[rbx]
        movsxd r8, eax
        imul r8, rcx
        add r8, rdi
flac_library_LBB27_684:
        mov rcx, qword[rbp - 136]
        sar r8, cl
        add edx, r8d
        mov dword[r14 + 12], edx
        add r14, 16
        mov edx, dword[rbp - 112]
        mov rcx, qword[rbp - 184]
        jmp flac_library_LBB27_71
flac_library_LBB27_355:
        xor ecx, ecx
        jmp flac_library_LBB27_373
flac_library_LBB27_450:
        xor ecx, ecx
        jmp flac_library_LBB27_468
flac_library_LBB27_545:
        xor ecx, ecx
        jmp flac_library_LBB27_563
flac_library_LBB27_640:
        xor ecx, ecx
        jmp flac_library_LBB27_658
flac_library_LBB27_307:
        xor ecx, ecx
        mov r12, r8
        jmp flac_library_LBB27_397
flac_library_LBB27_402:
        xor ecx, ecx
        jmp flac_library_LBB27_492
flac_library_LBB27_497:
        xor ecx, ecx
        jmp flac_library_LBB27_587
flac_library_LBB27_592:
        xor esi, esi
        jmp flac_library_LBB27_682
flac_library_LBB27_335:
        xor ecx, ecx
        jmp flac_library_LBB27_383
flac_library_LBB27_430:
        xor ecx, ecx
        jmp flac_library_LBB27_478
flac_library_LBB27_525:
        xor ecx, ecx
        jmp flac_library_LBB27_573
flac_library_LBB27_620:
        xor ecx, ecx
        jmp flac_library_LBB27_668
flac_library_LBB27_329:
        xor r8d, r8d
        jmp flac_library_LBB27_386
flac_library_LBB27_424:
        xor r8d, r8d
        jmp flac_library_LBB27_481
flac_library_LBB27_519:
        xor r8d, r8d
        jmp flac_library_LBB27_576
flac_library_LBB27_614:
        xor r8d, r8d
        jmp flac_library_LBB27_671
flac_library_LBB27_359:
        xor ecx, ecx
        jmp flac_library_LBB27_371
flac_library_LBB27_454:
        xor ecx, ecx
        jmp flac_library_LBB27_466
flac_library_LBB27_549:
        xor ecx, ecx
        jmp flac_library_LBB27_561
flac_library_LBB27_644:
        xor ecx, ecx
        jmp flac_library_LBB27_656
flac_library_LBB27_327:
        xor ecx, ecx
        jmp flac_library_LBB27_387
flac_library_LBB27_422:
        xor ecx, ecx
        jmp flac_library_LBB27_482
flac_library_LBB27_517:
        xor ecx, ecx
        jmp flac_library_LBB27_577
flac_library_LBB27_612:
        xor ecx, ecx
        jmp flac_library_LBB27_672
flac_library_LBB27_343:
        xor ecx, ecx
        jmp flac_library_LBB27_379
flac_library_LBB27_438:
        xor ecx, ecx
        jmp flac_library_LBB27_474
flac_library_LBB27_533:
        xor ecx, ecx
        jmp flac_library_LBB27_569
flac_library_LBB27_628:
        xor ecx, ecx
        jmp flac_library_LBB27_664
flac_library_LBB27_357:
        xor r8d, r8d
        jmp flac_library_LBB27_372
flac_library_LBB27_452:
        xor r8d, r8d
        jmp flac_library_LBB27_467
flac_library_LBB27_547:
        xor r8d, r8d
        jmp flac_library_LBB27_562
flac_library_LBB27_642:
        xor r8d, r8d
        jmp flac_library_LBB27_657
flac_library_LBB27_333:
        xor r8d, r8d
        jmp flac_library_LBB27_384
flac_library_LBB27_428:
        xor r8d, r8d
        jmp flac_library_LBB27_479
flac_library_LBB27_523:
        xor r8d, r8d
        jmp flac_library_LBB27_574
flac_library_LBB27_618:
        xor r8d, r8d
        jmp flac_library_LBB27_669
flac_library_LBB27_349:
        xor r8d, r8d
        jmp flac_library_LBB27_376
flac_library_LBB27_444:
        xor r8d, r8d
        jmp flac_library_LBB27_471
flac_library_LBB27_539:
        xor r8d, r8d
        jmp flac_library_LBB27_566
flac_library_LBB27_634:
        xor r8d, r8d
        jmp flac_library_LBB27_661
flac_library_LBB27_353:
        xor r8d, r8d
        jmp flac_library_LBB27_374
flac_library_LBB27_448:
        xor r8d, r8d
        jmp flac_library_LBB27_469
flac_library_LBB27_543:
        xor r8d, r8d
        jmp flac_library_LBB27_564
flac_library_LBB27_638:
        xor r8d, r8d
        jmp flac_library_LBB27_659
flac_library_LBB27_309:
        xor r8d, r8d
        jmp flac_library_LBB27_396
flac_library_LBB27_404:
        xor r8d, r8d
        jmp flac_library_LBB27_491
flac_library_LBB27_499:
        xor r8d, r8d
        jmp flac_library_LBB27_586
flac_library_LBB27_594:
        xor r8d, r8d
        jmp flac_library_LBB27_681
flac_library_LBB27_255:
        xor r9d, r9d
        mov r12, r8
        mov r14, qword[rbp - 96]
        mov r13, qword[rbp - 64]
        jmp flac_library_LBB27_398
flac_library_LBB27_400:
        xor r9d, r9d
        jmp flac_library_LBB27_493
flac_library_LBB27_495:
        xor r9d, r9d
        jmp flac_library_LBB27_588
flac_library_LBB27_590:
        xor edi, edi
        jmp flac_library_LBB27_683
flac_library_LBB27_325:
        xor r8d, r8d
        jmp flac_library_LBB27_388
flac_library_LBB27_420:
        xor r8d, r8d
        jmp flac_library_LBB27_483
flac_library_LBB27_515:
        xor r8d, r8d
        jmp flac_library_LBB27_578
flac_library_LBB27_610:
        xor r8d, r8d
        jmp flac_library_LBB27_673
flac_library_LBB27_331:
        xor ecx, ecx
        jmp flac_library_LBB27_385
flac_library_LBB27_426:
        xor ecx, ecx
        jmp flac_library_LBB27_480
flac_library_LBB27_521:
        xor ecx, ecx
        jmp flac_library_LBB27_575
flac_library_LBB27_616:
        xor ecx, ecx
        jmp flac_library_LBB27_670
flac_library_LBB27_323:
        xor ecx, ecx
        jmp flac_library_LBB27_389
flac_library_LBB27_418:
        xor ecx, ecx
        jmp flac_library_LBB27_484
flac_library_LBB27_513:
        xor ecx, ecx
        jmp flac_library_LBB27_579
flac_library_LBB27_608:
        xor ecx, ecx
        jmp flac_library_LBB27_674
flac_library_LBB27_313:
        xor r8d, r8d
        jmp flac_library_LBB27_394
flac_library_LBB27_408:
        xor r8d, r8d
        jmp flac_library_LBB27_489
flac_library_LBB27_503:
        xor r8d, r8d
        jmp flac_library_LBB27_584
flac_library_LBB27_598:
        xor r8d, r8d
        jmp flac_library_LBB27_679
flac_library_LBB27_311:
        xor ecx, ecx
        jmp flac_library_LBB27_395
flac_library_LBB27_406:
        xor ecx, ecx
        jmp flac_library_LBB27_490
flac_library_LBB27_501:
        xor ecx, ecx
        jmp flac_library_LBB27_585
flac_library_LBB27_596:
        xor ecx, ecx
        jmp flac_library_LBB27_680
flac_library_LBB27_317:
        xor r8d, r8d
        jmp flac_library_LBB27_392
flac_library_LBB27_412:
        xor r8d, r8d
        jmp flac_library_LBB27_487
flac_library_LBB27_507:
        xor r8d, r8d
        jmp flac_library_LBB27_582
flac_library_LBB27_602:
        xor r8d, r8d
        jmp flac_library_LBB27_677
flac_library_LBB27_1:
        lea eax, [r12 + 1]
        mov qword[rbp - 72], rax
        mov qword[rbp - 104], r12
        sub r13d, r12d
        mov eax, edx
        mov qword[rbp - 56], rax
        xor eax, eax
        push 64
        pop rbx
        lea r14, [drflac__crc16_table]
        mov qword[rbp - 64], r13
flac_library_LBB27_2:
        cmp rax, qword[rbp - 56]
        je flac_library_LBB27_1176
        mov qword[rbp - 88], rax
        mov rax, qword[r15 + 4144]
        mov r13d, dword[r15 + 44]
        test rax, rax
        je flac_library_LBB27_36
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_5
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea r12d, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rcx, rsi
        cmovae r12d, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add r12d, dword[rdx + 4*rcx]
        jmp flac_library_LBB27_7
flac_library_LBB27_5:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov r12d, dword[rdx + 4*rcx]
flac_library_LBB27_7:
        dec r12d
        cmp r12d, 63
        ja flac_library_LBB27_36
        mov ecx, r12d
        jmp flac_library_LBB27_9
flac_library_LBB27_36:
        mov r12d, ebx
        sub r12d, r13d
flac_library_LBB27_37:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_56
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_53
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_47
        cmp edi, 2
        je flac_library_LBB27_48
        cmp edi, 3
        je flac_library_LBB27_49
        cmp edi, 4
        je flac_library_LBB27_50
        cmp edi, 5
        je flac_library_LBB27_51
        cmp edi, 6
        je flac_library_LBB27_52
        test edi, edi
        jne flac_library_LBB27_54
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r14 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r14 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r14 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r14 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r14 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        push 64
        pop rbx
        xor edi, edx
        and edi, r8d
        movzx edx, word[r14 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r14 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r14 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_55
flac_library_LBB27_56:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r13d, dword[r15 + 44]
        jmp flac_library_LBB27_58
flac_library_LBB27_47:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB27_48:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB27_49:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB27_50:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r14 + 2*rdi]
flac_library_LBB27_51:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB27_52:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r14 + 2*rsi]
        push 64
        pop rbx
flac_library_LBB27_53:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r14 + 2*rcx]
flac_library_LBB27_54:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_55:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor r13d, r13d
flac_library_LBB27_58:
        mov ecx, ebx
        test rax, rax
        je flac_library_LBB27_63
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_60
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        mov r8, 1152921504606846976
        cmp rsi, r8
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_62
flac_library_LBB27_60:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_62:
        dec ecx
flac_library_LBB27_63:
        add r12d, ecx
        cmp ecx, 64
        jae flac_library_LBB27_37
flac_library_LBB27_9:
        shl rax, cl
        add r13d, ecx
        mov rbx, rax
        mov rcx, qword[rbp - 64]
        shr rbx, cl
        cmp r13d, ecx
        jbe flac_library_LBB27_10
        sub r13d, ecx
        mov r8d, dword[r15 + 40]
        cmp r8, 511
        ja flac_library_LBB27_31
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov r10, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_28
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_22
        cmp edi, 2
        je flac_library_LBB27_23
        cmp edi, 3
        je flac_library_LBB27_24
        cmp edi, 4
        je flac_library_LBB27_25
        cmp edi, 5
        je flac_library_LBB27_26
        cmp edi, 6
        je flac_library_LBB27_27
        test edi, edi
        jne flac_library_LBB27_29
        mov rdi, r10
        shr rdi, 56
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor esi, edi
        movzx eax, word[r14 + 2*rsi]
        xor edx, eax
        mov rsi, r10
        shr rsi, 48
        shl eax, 8
        movzx edx, dh
        xor esi, edx
        mov r9d, 255
        and esi, r9d
        movzx ecx, word[r14 + 2*rsi]
        xor eax, ecx
        mov rdx, r10
        shr rdx, 40
        shl ecx, 8
        movzx esi, ah
        xor edx, esi
        and edx, r9d
        movzx eax, word[r14 + 2*rdx]
        xor ecx, eax
        mov rdx, r10
        shr rdx, 32
        shl eax, 8
        movzx esi, ch
        xor edx, esi
        and edx, r9d
        movzx edx, word[r14 + 2*rdx]
        xor eax, edx
        mov esi, r10d
        shr esi, 24
        shl edx, 8
        movzx edi, ah
        xor edi, esi
        movzx esi, word[r14 + 2*rdi]
        xor edx, esi
        mov edi, r10d
        shr edi, 16
        shl esi, 8
        movzx edx, dh
        xor edx, edi
        and edx, r9d
        movzx edx, word[r14 + 2*rdx]
        xor esi, r10d
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r9d
        movzx esi, word[r14 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, r10d
        and edx, r9d
        xor si, word[r14 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_30
flac_library_LBB27_10:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add r13d, ecx
        mov edx, r13d
        jmp flac_library_LBB27_11
flac_library_LBB27_31:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov edx, dword[r15 + 44]
        add edx, r13d
        jmp flac_library_LBB27_35
flac_library_LBB27_22:
        mov rdi, r10
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB27_23:
        mov rsi, r10
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB27_24:
        mov rsi, r10
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB27_25:
        mov esi, r10d
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r14 + 2*rdi]
flac_library_LBB27_26:
        mov esi, r10d
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB27_27:
        mov eax, r10d
        xor eax, edx
        shl edx, 8
        movzx eax, ah
        xor dx, word[r14 + 2*rax]
flac_library_LBB27_28:
        movzx eax, dx
        shl edx, 8
        shr eax, 8
        xor r10d, eax
        movzx eax, r10b
        xor dx, word[r14 + 2*rax]
flac_library_LBB27_29:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_30:
        lea eax, [r8 + 1]
        mov dword[r15 + 40], eax
        mov rax, qword[r15 + 8*r8 + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov edx, r13d
flac_library_LBB27_35:
        mov ecx, r13d
        neg cl
        mov rsi, rax
        shr rsi, cl
        or rbx, rsi
        mov ecx, r13d
        shl rax, cl
flac_library_LBB27_11:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], edx
        and ebx, dword[rbp - 160]
        mov rcx, qword[rbp - 104]
        shl r12d, cl
        or r12d, ebx
        mov eax, r12d
        shr eax, 1
        and r12d, 1
        lea rcx, [flac_library_L__const_drflac__decode_samples_with_residual__rice__scalar_zeroorder_t]
        xor eax, dword[rcx + 4*r12]
        mov rcx, qword[rbp + 24]
        mov rdx, qword[rbp - 88]
        mov dword[rcx + 4*rdx], eax
        mov rax, rdx
        inc rax
        push 64
        pop rbx
        jmp flac_library_LBB27_2
flac_library_LBB27_65:
        push 64
        pop r10
flac_library_LBB27_66:
        lea r9, [drflac__crc16_table]
        cmp r14, rcx
        jae flac_library_LBB27_1174
        mov rax, qword[r15 + 4144]
        mov r13d, dword[r15 + 44]
        test rax, rax
        je flac_library_LBB27_715
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_69
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ebx, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rcx, rsi
        cmovae ebx, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ebx, dword[rdx + 4*rcx]
        jmp flac_library_LBB27_686
flac_library_LBB27_69:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ebx, dword[rdx + 4*rcx]
flac_library_LBB27_686:
        dec ebx
        cmp ebx, 63
        ja flac_library_LBB27_715
        mov ecx, ebx
        jmp flac_library_LBB27_688
flac_library_LBB27_715:
        mov ebx, r10d
        sub ebx, r13d
flac_library_LBB27_716:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_736
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_733
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_727
        cmp edi, 2
        je flac_library_LBB27_728
        cmp edi, 3
        je flac_library_LBB27_729
        cmp edi, 4
        je flac_library_LBB27_730
        cmp edi, 5
        je flac_library_LBB27_731
        cmp edi, 6
        je flac_library_LBB27_724
        test edi, edi
        jne flac_library_LBB27_734
        mov rdx, rcx
        shr rdx, 56
        mov r13, rbx
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, r13
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_735
flac_library_LBB27_736:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r13d, dword[r15 + 44]
        push 64
        pop r10
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_738
flac_library_LBB27_724:
        mov r8, rbx
        jmp flac_library_LBB27_732
flac_library_LBB27_727:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_728:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_729:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_730:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_731:
        mov r8, rbx
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_732:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
        mov rbx, r8
flac_library_LBB27_733:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_734:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_735:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor r13d, r13d
flac_library_LBB27_738:
        mov ecx, r10d
        test rax, rax
        je flac_library_LBB27_743
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_740
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        mov r8, 1152921504606846976
        cmp rsi, r8
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_742
flac_library_LBB27_740:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_742:
        dec ecx
flac_library_LBB27_743:
        add ebx, ecx
        cmp ecx, 64
        jae flac_library_LBB27_716
flac_library_LBB27_688:
        shl rax, cl
        add r13d, ecx
        mov rdx, rax
        mov rcx, qword[rbp - 64]
        shr rdx, cl
        mov qword[rbp - 88], rdx
        cmp r13d, ecx
        mov qword[rbp - 96], r14
        mov qword[rbp - 144], rbx
        jbe flac_library_LBB27_689
        sub r13d, ecx
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_712
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_709
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_703
        cmp edi, 2
        je flac_library_LBB27_704
        cmp edi, 3
        je flac_library_LBB27_705
        cmp edi, 4
        je flac_library_LBB27_706
        cmp edi, 5
        je flac_library_LBB27_707
        cmp edi, 6
        je flac_library_LBB27_708
        test edi, edi
        jne flac_library_LBB27_710
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_711
flac_library_LBB27_689:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add r13d, ecx
        mov ebx, r13d
        jmp flac_library_LBB27_690
flac_library_LBB27_712:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov ebx, dword[r15 + 44]
        add ebx, r13d
        push 64
        pop r10
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_714
flac_library_LBB27_703:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_704:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_705:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_706:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_707:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_708:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_709:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_710:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_711:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov ebx, r13d
flac_library_LBB27_714:
        mov ecx, r13d
        neg cl
        mov rdx, rax
        shr rdx, cl
        or qword[rbp - 88], rdx
        mov ecx, r13d
        shl rax, cl
flac_library_LBB27_690:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], ebx
        test rax, rax
        mov r13, qword[rbp - 64]
        je flac_library_LBB27_774
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_692
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea r14d, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rcx, rsi
        cmovae r14d, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add r14d, dword[rdx + 4*rcx]
        jmp flac_library_LBB27_745
flac_library_LBB27_692:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov r14d, dword[rdx + 4*rcx]
flac_library_LBB27_745:
        dec r14d
        cmp r14d, 63
        ja flac_library_LBB27_774
        mov ecx, r14d
        jmp flac_library_LBB27_747
flac_library_LBB27_774:
        mov r14d, r10d
        sub r14d, ebx
flac_library_LBB27_775:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_794
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_791
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_785
        cmp edi, 2
        je flac_library_LBB27_786
        cmp edi, 3
        je flac_library_LBB27_787
        cmp edi, 4
        je flac_library_LBB27_788
        cmp edi, 5
        je flac_library_LBB27_789
        cmp edi, 6
        je flac_library_LBB27_790
        test edi, edi
        jne flac_library_LBB27_792
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_793
flac_library_LBB27_794:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov ebx, dword[r15 + 44]
        push 64
        pop r10
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_796
flac_library_LBB27_785:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_786:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_787:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_788:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_789:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_790:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_791:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_792:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_793:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor ebx, ebx
flac_library_LBB27_796:
        mov ecx, r10d
        test rax, rax
        je flac_library_LBB27_801
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_798
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        mov r8, 1152921504606846976
        cmp rsi, r8
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_800
flac_library_LBB27_798:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_800:
        dec ecx
flac_library_LBB27_801:
        add r14d, ecx
        cmp ecx, 64
        jae flac_library_LBB27_775
flac_library_LBB27_747:
        shl rax, cl
        add ebx, ecx
        mov rdx, rax
        mov ecx, r13d
        shr rdx, cl
        mov qword[rbp - 128], rdx
        cmp ebx, r13d
        mov qword[rbp - 104], r12
        jbe flac_library_LBB27_748
        sub ebx, r13d
        mov r8d, dword[r15 + 40]
        cmp r8, 511
        ja flac_library_LBB27_771
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov r13, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_768
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_762
        cmp edi, 2
        je flac_library_LBB27_763
        cmp edi, 3
        je flac_library_LBB27_764
        cmp edi, 4
        je flac_library_LBB27_765
        cmp edi, 5
        je flac_library_LBB27_766
        cmp edi, 6
        je flac_library_LBB27_767
        test edi, edi
        jne flac_library_LBB27_769
        mov rdi, r13
        shr rdi, 56
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor esi, edi
        movzx eax, word[r9 + 2*rsi]
        xor edx, eax
        mov rsi, r13
        shr rsi, 48
        shl eax, 8
        movzx edx, dh
        xor esi, edx
        mov r11d, 255
        and esi, r11d
        movzx ecx, word[r9 + 2*rsi]
        xor eax, ecx
        mov rdx, r13
        shr rdx, 40
        shl ecx, 8
        movzx esi, ah
        xor edx, esi
        and edx, r11d
        movzx eax, word[r9 + 2*rdx]
        xor ecx, eax
        mov rdx, r13
        shr rdx, 32
        shl eax, 8
        movzx esi, ch
        xor edx, esi
        and edx, r11d
        movzx edx, word[r9 + 2*rdx]
        xor eax, edx
        mov esi, r13d
        shr esi, 24
        shl edx, 8
        movzx edi, ah
        xor edi, esi
        movzx esi, word[r9 + 2*rdi]
        xor edx, esi
        mov edi, r13d
        shr edi, 16
        shl esi, 8
        movzx edx, dh
        xor edx, edi
        and edx, r11d
        movzx edx, word[r9 + 2*rdx]
        xor esi, r13d
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r11d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, r13d
        and edx, r11d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_770
flac_library_LBB27_748:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add ebx, ecx
        mov r13d, ebx
        jmp flac_library_LBB27_749
flac_library_LBB27_771:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r13d, dword[r15 + 44]
        add r13d, ebx
        push 64
        pop r10
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_773
flac_library_LBB27_762:
        mov rdi, r13
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_763:
        mov rsi, r13
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_764:
        mov rsi, r13
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_765:
        mov esi, r13d
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_766:
        mov esi, r13d
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_767:
        mov eax, r13d
        xor eax, edx
        shl edx, 8
        movzx eax, ah
        xor dx, word[r9 + 2*rax]
flac_library_LBB27_768:
        movzx eax, dx
        shl edx, 8
        shr eax, 8
        xor r13d, eax
        movzx eax, r13b
        xor dx, word[r9 + 2*rax]
flac_library_LBB27_769:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_770:
        lea eax, [r8 + 1]
        mov dword[r15 + 40], eax
        mov rax, qword[r15 + 8*r8 + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov r13d, ebx
flac_library_LBB27_773:
        mov ecx, ebx
        neg cl
        mov rdx, rax
        shr rdx, cl
        or qword[rbp - 128], rdx
        mov ecx, ebx
        shl rax, cl
flac_library_LBB27_749:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], r13d
        test rax, rax
        mov rbx, qword[rbp + 16]
        je flac_library_LBB27_832
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_751
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea r12d, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rcx, rsi
        cmovae r12d, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add r12d, dword[rdx + 4*rcx]
        jmp flac_library_LBB27_803
flac_library_LBB27_751:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov r12d, dword[rdx + 4*rcx]
flac_library_LBB27_803:
        dec r12d
        cmp r12d, 63
        ja flac_library_LBB27_832
        mov ecx, r12d
        jmp flac_library_LBB27_805
flac_library_LBB27_832:
        mov r12d, r10d
        sub r12d, r13d
flac_library_LBB27_833:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_852
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_849
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_843
        cmp edi, 2
        je flac_library_LBB27_844
        cmp edi, 3
        je flac_library_LBB27_845
        cmp edi, 4
        je flac_library_LBB27_846
        cmp edi, 5
        je flac_library_LBB27_847
        cmp edi, 6
        je flac_library_LBB27_848
        test edi, edi
        jne flac_library_LBB27_850
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, qword[rbp + 16]
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_851
flac_library_LBB27_852:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r13d, dword[r15 + 44]
        push 64
        pop r10
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_854
flac_library_LBB27_843:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_844:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_845:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_846:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_847:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_848:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
        mov rbx, qword[rbp + 16]
flac_library_LBB27_849:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_850:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_851:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor r13d, r13d
flac_library_LBB27_854:
        mov ecx, r10d
        test rax, rax
        je flac_library_LBB27_859
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_856
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        mov r8, 1152921504606846976
        cmp rsi, r8
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_858
flac_library_LBB27_856:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_858:
        dec ecx
flac_library_LBB27_859:
        add r12d, ecx
        cmp ecx, 64
        jae flac_library_LBB27_833
flac_library_LBB27_805:
        shl rax, cl
        add r13d, ecx
        mov rdx, rax
        mov rcx, qword[rbp - 64]
        shr rdx, cl
        mov qword[rbp - 120], rdx
        cmp r13d, ecx
        jbe flac_library_LBB27_806
        sub r13d, ecx
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_829
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_826
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_820
        cmp edi, 2
        je flac_library_LBB27_821
        cmp edi, 3
        je flac_library_LBB27_822
        cmp edi, 4
        je flac_library_LBB27_823
        cmp edi, 5
        je flac_library_LBB27_824
        cmp edi, 6
        je flac_library_LBB27_825
        test edi, edi
        jne flac_library_LBB27_827
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, qword[rbp + 16]
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_828
flac_library_LBB27_806:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add r13d, ecx
        mov r8d, r13d
        jmp flac_library_LBB27_807
flac_library_LBB27_829:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r8d, dword[r15 + 44]
        add r8d, r13d
        push 64
        pop r10
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_831
flac_library_LBB27_820:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_821:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_822:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_823:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_824:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_825:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
        mov rbx, qword[rbp + 16]
flac_library_LBB27_826:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_827:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_828:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov r8d, r13d
flac_library_LBB27_831:
        mov ecx, r13d
        neg cl
        mov rdx, rax
        shr rdx, cl
        or qword[rbp - 120], rdx
        mov ecx, r13d
        shl rax, cl
flac_library_LBB27_807:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], r8d
        test rax, rax
        je flac_library_LBB27_889
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_809
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r13d, r8d
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        mov r8d, r13d
        cmovae rsi, rdi
        cmovae edx, ecx
        lea r13d, [rdx + 4]
        mov rcx, rsi
        shl rcx, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rcx, rsi
        cmovae r13d, edx
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add r13d, dword[rdx + 4*rcx]
        jmp flac_library_LBB27_861
flac_library_LBB27_809:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov r13d, dword[rdx + 4*rcx]
flac_library_LBB27_861:
        dec r13d
        cmp r13d, 63
        ja flac_library_LBB27_889
        mov ecx, r13d
        jmp flac_library_LBB27_863
flac_library_LBB27_889:
        mov r13d, r10d
        sub r13d, r8d
flac_library_LBB27_890:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_909
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_906
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_900
        cmp edi, 2
        je flac_library_LBB27_901
        cmp edi, 3
        je flac_library_LBB27_902
        cmp edi, 4
        je flac_library_LBB27_903
        cmp edi, 5
        je flac_library_LBB27_904
        cmp edi, 6
        je flac_library_LBB27_905
        test edi, edi
        jne flac_library_LBB27_907
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, qword[rbp + 16]
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_908
flac_library_LBB27_909:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov r8d, dword[r15 + 44]
        push 64
        pop r10
        lea r9, [drflac__crc16_table]
        jmp flac_library_LBB27_911
flac_library_LBB27_900:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_901:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_902:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_903:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_904:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_905:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
        mov rbx, qword[rbp + 16]
flac_library_LBB27_906:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_907:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_908:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor r8d, r8d
flac_library_LBB27_911:
        mov ecx, r10d
        test rax, rax
        je flac_library_LBB27_916
        mov rcx, 1152921504606846976
        cmp rax, rcx
        jae flac_library_LBB27_913
        mov rcx, rax
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r11, rbx
        mov ebx, r8d
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        mov r8d, ebx
        mov rbx, r11
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        mov r11, 1152921504606846976
        cmp rsi, r11
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB27_915
flac_library_LBB27_913:
        mov rcx, rax
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB27_915:
        dec ecx
flac_library_LBB27_916:
        add r13d, ecx
        cmp ecx, 64
        jae flac_library_LBB27_890
flac_library_LBB27_863:
        shl rax, cl
        add r8d, ecx
        mov r10, rax
        mov rcx, qword[rbp - 64]
        shr r10, cl
        cmp r8d, ecx
        jbe flac_library_LBB27_864
        sub r8d, ecx
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_886
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_883
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_877
        cmp edi, 2
        je flac_library_LBB27_878
        cmp edi, 3
        je flac_library_LBB27_879
        cmp edi, 4
        je flac_library_LBB27_880
        cmp edi, 5
        je flac_library_LBB27_881
        cmp edi, 6
        je flac_library_LBB27_882
        test edi, edi
        jne flac_library_LBB27_884
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r11d, r8d
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r9 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r9 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r9 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, qword[rbp + 16]
        xor edi, edx
        and edi, r8d
        movzx edx, word[r9 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r9 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        mov r8d, r11d
        xor si, word[r9 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_885
flac_library_LBB27_864:
        mov rcx, qword[rbp - 72]
        shl rax, cl
        add r8d, ecx
        mov edx, r8d
        jmp flac_library_LBB27_865
flac_library_LBB27_886:
        mov qword[rbp - 168], r10
        mov dword[rbp - 76], r8d
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rax, qword[r15 + 4144]
        mov edx, dword[r15 + 44]
        mov r8d, dword[rbp - 76]
        add edx, r8d
        mov r10, qword[rbp - 168]
        jmp flac_library_LBB27_888
flac_library_LBB27_877:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_878:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_879:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_880:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r9 + 2*rdi]
flac_library_LBB27_881:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r9 + 2*rsi]
flac_library_LBB27_882:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r9 + 2*rsi]
        mov rbx, qword[rbp + 16]
flac_library_LBB27_883:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r9 + 2*rcx]
flac_library_LBB27_884:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_885:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov edx, r8d
flac_library_LBB27_888:
        mov ecx, r8d
        neg cl
        mov rsi, rax
        shr rsi, cl
        or r10, rsi
        mov ecx, r8d
        shl rax, cl
flac_library_LBB27_865:
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], edx
        mov rax, qword[rbp - 160]
        mov rdx, qword[rbp - 88]
        and edx, eax
        mov rcx, qword[rbp - 104]
        mov rsi, qword[rbp - 144]
        shl esi, cl
        or esi, edx
        shl r14d, cl
        mov rdx, qword[rbp - 128]
        and edx, eax
        or r14d, edx
        mov edi, esi
        shr edi, 1
        and esi, 1
        lea rdx, [flac_library_L__const_drflac__decode_samples_with_residual__rice__scalar_zeroorder_t]
        xor edi, dword[rdx + 4*rsi]
        mov rsi, qword[rbp - 120]
        and esi, eax
        shl r12d, cl
        or r12d, esi
        mov r8d, r14d
        shr r8d, 1
        and r14d, 1
        xor r8d, dword[rdx + 4*r14]
        mov esi, r12d
        shr esi, 1
        and r12d, 1
        xor esi, dword[rdx + 4*r12]
        mov r12, rcx
        and r10d, eax
        shl r13d, cl
        or r13d, r10d
        mov eax, r13d
        shr eax, 1
        and r13d, 1
        xor eax, dword[rdx + 4*r13]
        xor edx, edx
        mov r11d, dword[rbp - 44]
        cmp r11b, 1
        je flac_library_LBB27_866
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        mov r14, qword[rbp - 96]
        mov r9d, dword[rbp - 108]
        je flac_library_LBB27_978
        cmp ecx, 3
        je flac_library_LBB27_977
        cmp ecx, 4
        je flac_library_LBB27_976
        cmp ecx, 5
        je flac_library_LBB27_975
        cmp ecx, 6
        je flac_library_LBB27_974
        cmp ecx, 7
        je flac_library_LBB27_973
        cmp ecx, 8
        je flac_library_LBB27_972
        cmp ecx, 9
        je flac_library_LBB27_971
        cmp ecx, 10
        je flac_library_LBB27_970
        cmp ecx, 11
        je flac_library_LBB27_969
        cmp ecx, 12
        je flac_library_LBB27_968
        cmp ecx, 13
        je flac_library_LBB27_967
        cmp ecx, 14
        je flac_library_LBB27_966
        cmp ecx, 15
        je flac_library_LBB27_965
        cmp ecx, 16
        je flac_library_LBB27_964
        cmp ecx, 17
        je flac_library_LBB27_963
        cmp ecx, 18
        je flac_library_LBB27_962
        cmp ecx, 19
        je flac_library_LBB27_961
        cmp ecx, 20
        je flac_library_LBB27_960
        cmp ecx, 21
        je flac_library_LBB27_959
        cmp ecx, 22
        je flac_library_LBB27_958
        cmp ecx, 23
        je flac_library_LBB27_957
        cmp ecx, 24
        je flac_library_LBB27_956
        cmp ecx, 25
        je flac_library_LBB27_955
        cmp ecx, 26
        je flac_library_LBB27_954
        cmp ecx, 27
        je flac_library_LBB27_953
        cmp ecx, 28
        je flac_library_LBB27_952
        cmp ecx, 29
        je flac_library_LBB27_951
        cmp ecx, 30
        je flac_library_LBB27_950
        cmp ecx, 31
        je flac_library_LBB27_949
        cmp ecx, 32
        jne flac_library_LBB27_980
        mov edx, dword[r14 - 128]
        imul edx, dword[rbx + 124]
flac_library_LBB27_949:
        mov ecx, dword[r14 - 124]
        imul ecx, dword[rbx + 120]
        add edx, ecx
flac_library_LBB27_950:
        mov ecx, dword[r14 - 120]
        imul ecx, dword[rbx + 116]
        add edx, ecx
flac_library_LBB27_951:
        mov ecx, dword[r14 - 116]
        imul ecx, dword[rbx + 112]
        add edx, ecx
flac_library_LBB27_952:
        mov ecx, dword[r14 - 112]
        imul ecx, dword[rbx + 108]
        add edx, ecx
flac_library_LBB27_953:
        mov ecx, dword[r14 - 108]
        imul ecx, dword[rbx + 104]
        add edx, ecx
flac_library_LBB27_954:
        mov ecx, dword[r14 - 104]
        imul ecx, dword[rbx + 100]
        add edx, ecx
flac_library_LBB27_955:
        mov ecx, dword[r14 - 100]
        imul ecx, dword[rbx + 96]
        add edx, ecx
flac_library_LBB27_956:
        mov ecx, dword[r14 - 96]
        imul ecx, dword[rbx + 92]
        add edx, ecx
flac_library_LBB27_957:
        mov ecx, dword[r14 - 92]
        imul ecx, dword[rbx + 88]
        add edx, ecx
flac_library_LBB27_958:
        mov ecx, dword[r14 - 88]
        imul ecx, dword[rbx + 84]
        add edx, ecx
flac_library_LBB27_959:
        mov ecx, dword[r14 - 84]
        imul ecx, dword[rbx + 80]
        add edx, ecx
flac_library_LBB27_960:
        mov ecx, dword[r14 - 80]
        imul ecx, dword[rbx + 76]
        add edx, ecx
flac_library_LBB27_961:
        mov ecx, dword[r14 - 76]
        imul ecx, dword[rbx + 72]
        add edx, ecx
flac_library_LBB27_962:
        mov ecx, dword[r14 - 72]
        imul ecx, dword[rbx + 68]
        add edx, ecx
flac_library_LBB27_963:
        mov ecx, dword[r14 - 68]
        imul ecx, dword[rbx + 64]
        add edx, ecx
flac_library_LBB27_964:
        mov ecx, dword[r14 - 64]
        imul ecx, dword[rbx + 60]
        add edx, ecx
flac_library_LBB27_965:
        mov ecx, dword[r14 - 60]
        imul ecx, dword[rbx + 56]
        add edx, ecx
flac_library_LBB27_966:
        mov ecx, dword[r14 - 56]
        imul ecx, dword[rbx + 52]
        add edx, ecx
flac_library_LBB27_967:
        mov ecx, dword[r14 - 52]
        imul ecx, dword[rbx + 48]
        add edx, ecx
flac_library_LBB27_968:
        mov ecx, dword[r14 - 48]
        imul ecx, dword[rbx + 44]
        add edx, ecx
flac_library_LBB27_969:
        mov ecx, dword[r14 - 44]
        imul ecx, dword[rbx + 40]
        add edx, ecx
flac_library_LBB27_970:
        mov ecx, dword[r14 - 40]
        imul ecx, dword[rbx + 36]
        add edx, ecx
flac_library_LBB27_971:
        mov ecx, dword[r14 - 36]
        imul ecx, dword[rbx + 32]
        add edx, ecx
flac_library_LBB27_972:
        mov ecx, dword[r14 - 32]
        imul ecx, dword[rbx + 28]
        add edx, ecx
flac_library_LBB27_973:
        mov ecx, dword[r14 - 28]
        imul ecx, dword[rbx + 24]
        add edx, ecx
flac_library_LBB27_974:
        mov ecx, dword[r14 - 24]
        imul ecx, dword[rbx + 20]
        add edx, ecx
flac_library_LBB27_975:
        mov ecx, dword[r14 - 20]
        imul ecx, dword[rbx + 16]
        add edx, ecx
flac_library_LBB27_976:
        mov ecx, dword[r14 - 16]
        imul ecx, dword[rbx + 12]
        add edx, ecx
flac_library_LBB27_977:
        mov ecx, dword[r14 - 12]
        imul ecx, dword[rbx + 8]
        add edx, ecx
flac_library_LBB27_978:
        mov ecx, dword[r14 - 8]
        imul ecx, dword[rbx + 4]
        add edx, ecx
flac_library_LBB27_979:
        mov ecx, dword[r14 - 4]
        imul ecx, dword[rbx]
        add edx, ecx
flac_library_LBB27_980:
        mov ecx, r9d
        sar edx, cl
        add edx, edi
        mov dword[r14], edx
        xor edi, edi
        cmp r11b, 1
        je flac_library_LBB27_1043
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        je flac_library_LBB27_1042
        cmp ecx, 3
        je flac_library_LBB27_1041
        cmp ecx, 4
        je flac_library_LBB27_1040
        cmp ecx, 5
        je flac_library_LBB27_1039
        cmp ecx, 6
        je flac_library_LBB27_1038
        cmp ecx, 7
        je flac_library_LBB27_1037
        cmp ecx, 8
        je flac_library_LBB27_1036
        cmp ecx, 9
        je flac_library_LBB27_1035
        cmp ecx, 10
        je flac_library_LBB27_1034
        cmp ecx, 11
        je flac_library_LBB27_1033
        cmp ecx, 12
        je flac_library_LBB27_1032
        cmp ecx, 13
        je flac_library_LBB27_1031
        cmp ecx, 14
        je flac_library_LBB27_1030
        cmp ecx, 15
        je flac_library_LBB27_1029
        cmp ecx, 16
        je flac_library_LBB27_1028
        cmp ecx, 17
        je flac_library_LBB27_1027
        cmp ecx, 18
        je flac_library_LBB27_1026
        cmp ecx, 19
        je flac_library_LBB27_1025
        cmp ecx, 20
        je flac_library_LBB27_1024
        cmp ecx, 21
        je flac_library_LBB27_1023
        cmp ecx, 22
        je flac_library_LBB27_1022
        cmp ecx, 23
        je flac_library_LBB27_1021
        cmp ecx, 24
        je flac_library_LBB27_1020
        cmp ecx, 25
        je flac_library_LBB27_1019
        cmp ecx, 26
        je flac_library_LBB27_1018
        cmp ecx, 27
        je flac_library_LBB27_1017
        cmp ecx, 28
        je flac_library_LBB27_1016
        cmp ecx, 29
        je flac_library_LBB27_1015
        cmp ecx, 30
        je flac_library_LBB27_1014
        cmp ecx, 31
        je flac_library_LBB27_1013
        cmp ecx, 32
        jne flac_library_LBB27_1044
        mov edi, dword[r14 - 124]
        imul edi, dword[rbx + 124]
flac_library_LBB27_1013:
        mov ecx, dword[r14 - 120]
        imul ecx, dword[rbx + 120]
        add edi, ecx
flac_library_LBB27_1014:
        mov ecx, dword[r14 - 116]
        imul ecx, dword[rbx + 116]
        add edi, ecx
flac_library_LBB27_1015:
        mov ecx, dword[r14 - 112]
        imul ecx, dword[rbx + 112]
        add edi, ecx
flac_library_LBB27_1016:
        mov ecx, dword[r14 - 108]
        imul ecx, dword[rbx + 108]
        add edi, ecx
flac_library_LBB27_1017:
        mov ecx, dword[r14 - 104]
        imul ecx, dword[rbx + 104]
        add edi, ecx
flac_library_LBB27_1018:
        mov ecx, dword[r14 - 100]
        imul ecx, dword[rbx + 100]
        add edi, ecx
flac_library_LBB27_1019:
        mov ecx, dword[r14 - 96]
        imul ecx, dword[rbx + 96]
        add edi, ecx
flac_library_LBB27_1020:
        mov ecx, dword[r14 - 92]
        imul ecx, dword[rbx + 92]
        add edi, ecx
flac_library_LBB27_1021:
        mov ecx, dword[r14 - 88]
        imul ecx, dword[rbx + 88]
        add edi, ecx
flac_library_LBB27_1022:
        mov ecx, dword[r14 - 84]
        imul ecx, dword[rbx + 84]
        add edi, ecx
flac_library_LBB27_1023:
        mov ecx, dword[r14 - 80]
        imul ecx, dword[rbx + 80]
        add edi, ecx
flac_library_LBB27_1024:
        mov ecx, dword[r14 - 76]
        imul ecx, dword[rbx + 76]
        add edi, ecx
flac_library_LBB27_1025:
        mov ecx, dword[r14 - 72]
        imul ecx, dword[rbx + 72]
        add edi, ecx
flac_library_LBB27_1026:
        mov ecx, dword[r14 - 68]
        imul ecx, dword[rbx + 68]
        add edi, ecx
flac_library_LBB27_1027:
        mov ecx, dword[r14 - 64]
        imul ecx, dword[rbx + 64]
        add edi, ecx
flac_library_LBB27_1028:
        mov ecx, dword[r14 - 60]
        imul ecx, dword[rbx + 60]
        add edi, ecx
flac_library_LBB27_1029:
        mov ecx, dword[r14 - 56]
        imul ecx, dword[rbx + 56]
        add edi, ecx
flac_library_LBB27_1030:
        mov ecx, dword[r14 - 52]
        imul ecx, dword[rbx + 52]
        add edi, ecx
flac_library_LBB27_1031:
        mov ecx, dword[r14 - 48]
        imul ecx, dword[rbx + 48]
        add edi, ecx
flac_library_LBB27_1032:
        mov ecx, dword[r14 - 44]
        imul ecx, dword[rbx + 44]
        add edi, ecx
flac_library_LBB27_1033:
        mov ecx, dword[r14 - 40]
        imul ecx, dword[rbx + 40]
        add edi, ecx
flac_library_LBB27_1034:
        mov ecx, dword[r14 - 36]
        imul ecx, dword[rbx + 36]
        add edi, ecx
flac_library_LBB27_1035:
        mov ecx, dword[r14 - 32]
        imul ecx, dword[rbx + 32]
        add edi, ecx
flac_library_LBB27_1036:
        mov ecx, dword[r14 - 28]
        imul ecx, dword[rbx + 28]
        add edi, ecx
flac_library_LBB27_1037:
        mov ecx, dword[r14 - 24]
        imul ecx, dword[rbx + 24]
        add edi, ecx
flac_library_LBB27_1038:
        mov ecx, dword[r14 - 20]
        imul ecx, dword[rbx + 20]
        add edi, ecx
flac_library_LBB27_1039:
        mov ecx, dword[r14 - 16]
        imul ecx, dword[rbx + 16]
        add edi, ecx
flac_library_LBB27_1040:
        mov ecx, dword[r14 - 12]
        imul ecx, dword[rbx + 12]
        add edi, ecx
flac_library_LBB27_1041:
        mov ecx, dword[r14 - 8]
        imul ecx, dword[rbx + 8]
        add edi, ecx
flac_library_LBB27_1042:
        mov ecx, dword[r14 - 4]
        imul ecx, dword[rbx + 4]
        add edi, ecx
flac_library_LBB27_1043:
        mov ecx, dword[rbx]
        imul ecx, edx
        add edi, ecx
flac_library_LBB27_1044:
        mov ecx, r9d
        sar edi, cl
        add edi, r8d
        mov dword[r14 + 4], edi
        xor r8d, r8d
        cmp r11b, 1
        je flac_library_LBB27_1107
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        je flac_library_LBB27_1106
        cmp ecx, 3
        je flac_library_LBB27_1105
        cmp ecx, 4
        je flac_library_LBB27_1104
        cmp ecx, 5
        je flac_library_LBB27_1103
        cmp ecx, 6
        je flac_library_LBB27_1102
        cmp ecx, 7
        je flac_library_LBB27_1101
        cmp ecx, 8
        je flac_library_LBB27_1100
        cmp ecx, 9
        je flac_library_LBB27_1099
        cmp ecx, 10
        je flac_library_LBB27_1098
        cmp ecx, 11
        je flac_library_LBB27_1097
        cmp ecx, 12
        je flac_library_LBB27_1096
        cmp ecx, 13
        je flac_library_LBB27_1095
        cmp ecx, 14
        je flac_library_LBB27_1094
        cmp ecx, 15
        je flac_library_LBB27_1093
        cmp ecx, 16
        je flac_library_LBB27_1092
        cmp ecx, 17
        je flac_library_LBB27_1091
        cmp ecx, 18
        je flac_library_LBB27_1090
        cmp ecx, 19
        je flac_library_LBB27_1089
        cmp ecx, 20
        je flac_library_LBB27_1088
        cmp ecx, 21
        je flac_library_LBB27_1087
        cmp ecx, 22
        je flac_library_LBB27_1086
        cmp ecx, 23
        je flac_library_LBB27_1085
        cmp ecx, 24
        je flac_library_LBB27_1084
        cmp ecx, 25
        je flac_library_LBB27_1083
        cmp ecx, 26
        je flac_library_LBB27_1082
        cmp ecx, 27
        je flac_library_LBB27_1081
        cmp ecx, 28
        je flac_library_LBB27_1080
        cmp ecx, 29
        je flac_library_LBB27_1079
        cmp ecx, 30
        je flac_library_LBB27_1078
        cmp ecx, 31
        je flac_library_LBB27_1077
        cmp ecx, 32
        jne flac_library_LBB27_1108
        mov r8d, dword[r14 - 120]
        imul r8d, dword[rbx + 124]
flac_library_LBB27_1077:
        mov ecx, dword[r14 - 116]
        imul ecx, dword[rbx + 120]
        add r8d, ecx
flac_library_LBB27_1078:
        mov ecx, dword[r14 - 112]
        imul ecx, dword[rbx + 116]
        add r8d, ecx
flac_library_LBB27_1079:
        mov ecx, dword[r14 - 108]
        imul ecx, dword[rbx + 112]
        add r8d, ecx
flac_library_LBB27_1080:
        mov ecx, dword[r14 - 104]
        imul ecx, dword[rbx + 108]
        add r8d, ecx
flac_library_LBB27_1081:
        mov ecx, dword[r14 - 100]
        imul ecx, dword[rbx + 104]
        add r8d, ecx
flac_library_LBB27_1082:
        mov ecx, dword[r14 - 96]
        imul ecx, dword[rbx + 100]
        add r8d, ecx
flac_library_LBB27_1083:
        mov ecx, dword[r14 - 92]
        imul ecx, dword[rbx + 96]
        add r8d, ecx
flac_library_LBB27_1084:
        mov ecx, dword[r14 - 88]
        imul ecx, dword[rbx + 92]
        add r8d, ecx
flac_library_LBB27_1085:
        mov ecx, dword[r14 - 84]
        imul ecx, dword[rbx + 88]
        add r8d, ecx
flac_library_LBB27_1086:
        mov ecx, dword[r14 - 80]
        imul ecx, dword[rbx + 84]
        add r8d, ecx
flac_library_LBB27_1087:
        mov ecx, dword[r14 - 76]
        imul ecx, dword[rbx + 80]
        add r8d, ecx
flac_library_LBB27_1088:
        mov ecx, dword[r14 - 72]
        imul ecx, dword[rbx + 76]
        add r8d, ecx
flac_library_LBB27_1089:
        mov ecx, dword[r14 - 68]
        imul ecx, dword[rbx + 72]
        add r8d, ecx
flac_library_LBB27_1090:
        mov ecx, dword[r14 - 64]
        imul ecx, dword[rbx + 68]
        add r8d, ecx
flac_library_LBB27_1091:
        mov ecx, dword[r14 - 60]
        imul ecx, dword[rbx + 64]
        add r8d, ecx
flac_library_LBB27_1092:
        mov ecx, dword[r14 - 56]
        imul ecx, dword[rbx + 60]
        add r8d, ecx
flac_library_LBB27_1093:
        mov ecx, dword[r14 - 52]
        imul ecx, dword[rbx + 56]
        add r8d, ecx
flac_library_LBB27_1094:
        mov ecx, dword[r14 - 48]
        imul ecx, dword[rbx + 52]
        add r8d, ecx
flac_library_LBB27_1095:
        mov ecx, dword[r14 - 44]
        imul ecx, dword[rbx + 48]
        add r8d, ecx
flac_library_LBB27_1096:
        mov ecx, dword[r14 - 40]
        imul ecx, dword[rbx + 44]
        add r8d, ecx
flac_library_LBB27_1097:
        mov ecx, dword[r14 - 36]
        imul ecx, dword[rbx + 40]
        add r8d, ecx
flac_library_LBB27_1098:
        mov ecx, dword[r14 - 32]
        imul ecx, dword[rbx + 36]
        add r8d, ecx
flac_library_LBB27_1099:
        mov ecx, dword[r14 - 28]
        imul ecx, dword[rbx + 32]
        add r8d, ecx
flac_library_LBB27_1100:
        mov ecx, dword[r14 - 24]
        imul ecx, dword[rbx + 28]
        add r8d, ecx
flac_library_LBB27_1101:
        mov ecx, dword[r14 - 20]
        imul ecx, dword[rbx + 24]
        add r8d, ecx
flac_library_LBB27_1102:
        mov ecx, dword[r14 - 16]
        imul ecx, dword[rbx + 20]
        add r8d, ecx
flac_library_LBB27_1103:
        mov ecx, dword[r14 - 12]
        imul ecx, dword[rbx + 16]
        add r8d, ecx
flac_library_LBB27_1104:
        mov ecx, dword[r14 - 8]
        imul ecx, dword[rbx + 12]
        add r8d, ecx
flac_library_LBB27_1105:
        mov ecx, dword[r14 - 4]
        imul ecx, dword[rbx + 8]
        add r8d, ecx
flac_library_LBB27_1106:
        mov ecx, dword[rbx + 4]
        imul ecx, edx
        add r8d, ecx
flac_library_LBB27_1107:
        mov ecx, dword[rbx]
        imul ecx, edi
        add r8d, ecx
flac_library_LBB27_1108:
        mov ecx, r9d
        sar r8d, cl
        add r8d, esi
        mov dword[r14 + 8], r8d
        xor esi, esi
        cmp r11b, 1
        je flac_library_LBB27_1109
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        push 64
        pop r10
        je flac_library_LBB27_1171
        cmp ecx, 3
        je flac_library_LBB27_1170
        cmp ecx, 4
        je flac_library_LBB27_1169
        cmp ecx, 5
        je flac_library_LBB27_1168
        cmp ecx, 6
        je flac_library_LBB27_1167
        cmp ecx, 7
        je flac_library_LBB27_1166
        cmp ecx, 8
        je flac_library_LBB27_1165
        cmp ecx, 9
        je flac_library_LBB27_1164
        cmp ecx, 10
        je flac_library_LBB27_1163
        cmp ecx, 11
        je flac_library_LBB27_1162
        cmp ecx, 12
        je flac_library_LBB27_1161
        cmp ecx, 13
        je flac_library_LBB27_1160
        cmp ecx, 14
        je flac_library_LBB27_1159
        cmp ecx, 15
        je flac_library_LBB27_1158
        cmp ecx, 16
        je flac_library_LBB27_1157
        cmp ecx, 17
        je flac_library_LBB27_1156
        cmp ecx, 18
        je flac_library_LBB27_1155
        cmp ecx, 19
        je flac_library_LBB27_1154
        cmp ecx, 20
        je flac_library_LBB27_1153
        cmp ecx, 21
        je flac_library_LBB27_1152
        cmp ecx, 22
        je flac_library_LBB27_1151
        cmp ecx, 23
        je flac_library_LBB27_1150
        cmp ecx, 24
        je flac_library_LBB27_1149
        cmp ecx, 25
        je flac_library_LBB27_1148
        cmp ecx, 26
        je flac_library_LBB27_1147
        cmp ecx, 27
        je flac_library_LBB27_1146
        cmp ecx, 28
        je flac_library_LBB27_1145
        cmp ecx, 29
        je flac_library_LBB27_1144
        cmp ecx, 30
        je flac_library_LBB27_1143
        cmp ecx, 31
        je flac_library_LBB27_1142
        cmp ecx, 32
        jne flac_library_LBB27_1173
        mov esi, dword[r14 - 116]
        imul esi, dword[rbx + 124]
flac_library_LBB27_1142:
        mov ecx, dword[r14 - 112]
        imul ecx, dword[rbx + 120]
        add esi, ecx
flac_library_LBB27_1143:
        mov ecx, dword[r14 - 108]
        imul ecx, dword[rbx + 116]
        add esi, ecx
flac_library_LBB27_1144:
        mov ecx, dword[r14 - 104]
        imul ecx, dword[rbx + 112]
        add esi, ecx
flac_library_LBB27_1145:
        mov ecx, dword[r14 - 100]
        imul ecx, dword[rbx + 108]
        add esi, ecx
flac_library_LBB27_1146:
        mov ecx, dword[r14 - 96]
        imul ecx, dword[rbx + 104]
        add esi, ecx
flac_library_LBB27_1147:
        mov ecx, dword[r14 - 92]
        imul ecx, dword[rbx + 100]
        add esi, ecx
flac_library_LBB27_1148:
        mov ecx, dword[r14 - 88]
        imul ecx, dword[rbx + 96]
        add esi, ecx
flac_library_LBB27_1149:
        mov ecx, dword[r14 - 84]
        imul ecx, dword[rbx + 92]
        add esi, ecx
flac_library_LBB27_1150:
        mov ecx, dword[r14 - 80]
        imul ecx, dword[rbx + 88]
        add esi, ecx
flac_library_LBB27_1151:
        mov ecx, dword[r14 - 76]
        imul ecx, dword[rbx + 84]
        add esi, ecx
flac_library_LBB27_1152:
        mov ecx, dword[r14 - 72]
        imul ecx, dword[rbx + 80]
        add esi, ecx
flac_library_LBB27_1153:
        mov ecx, dword[r14 - 68]
        imul ecx, dword[rbx + 76]
        add esi, ecx
flac_library_LBB27_1154:
        mov ecx, dword[r14 - 64]
        imul ecx, dword[rbx + 72]
        add esi, ecx
flac_library_LBB27_1155:
        mov ecx, dword[r14 - 60]
        imul ecx, dword[rbx + 68]
        add esi, ecx
flac_library_LBB27_1156:
        mov ecx, dword[r14 - 56]
        imul ecx, dword[rbx + 64]
        add esi, ecx
flac_library_LBB27_1157:
        mov ecx, dword[r14 - 52]
        imul ecx, dword[rbx + 60]
        add esi, ecx
flac_library_LBB27_1158:
        mov ecx, dword[r14 - 48]
        imul ecx, dword[rbx + 56]
        add esi, ecx
flac_library_LBB27_1159:
        mov ecx, dword[r14 - 44]
        imul ecx, dword[rbx + 52]
        add esi, ecx
flac_library_LBB27_1160:
        mov ecx, dword[r14 - 40]
        imul ecx, dword[rbx + 48]
        add esi, ecx
flac_library_LBB27_1161:
        mov ecx, dword[r14 - 36]
        imul ecx, dword[rbx + 44]
        add esi, ecx
flac_library_LBB27_1162:
        mov ecx, dword[r14 - 32]
        imul ecx, dword[rbx + 40]
        add esi, ecx
flac_library_LBB27_1163:
        mov ecx, dword[r14 - 28]
        imul ecx, dword[rbx + 36]
        add esi, ecx
flac_library_LBB27_1164:
        mov ecx, dword[r14 - 24]
        imul ecx, dword[rbx + 32]
        add esi, ecx
flac_library_LBB27_1165:
        mov ecx, dword[r14 - 20]
        imul ecx, dword[rbx + 28]
        add esi, ecx
flac_library_LBB27_1166:
        mov ecx, dword[r14 - 16]
        imul ecx, dword[rbx + 24]
        add esi, ecx
flac_library_LBB27_1167:
        mov ecx, dword[r14 - 12]
        imul ecx, dword[rbx + 20]
        add esi, ecx
flac_library_LBB27_1168:
        mov ecx, dword[r14 - 8]
        imul ecx, dword[rbx + 16]
        add esi, ecx
flac_library_LBB27_1169:
        mov ecx, dword[r14 - 4]
        imul ecx, dword[rbx + 12]
        add esi, ecx
flac_library_LBB27_1170:
        imul edx, dword[rbx + 8]
        add esi, edx
flac_library_LBB27_1171:
        imul edi, dword[rbx + 4]
        add esi, edi
flac_library_LBB27_1172:
        imul r8d, dword[rbx]
        add esi, r8d
flac_library_LBB27_1173:
        mov ecx, r9d
        sar esi, cl
        add esi, eax
        mov dword[r14 + 12], esi
        add r14, 16
        mov edx, dword[rbp - 112]
        mov rcx, qword[rbp - 184]
        jmp flac_library_LBB27_66
flac_library_LBB27_866:
        mov r14, qword[rbp - 96]
        mov r9d, dword[rbp - 108]
        jmp flac_library_LBB27_979
flac_library_LBB27_1109:
        push 64
        pop r10
        jmp flac_library_LBB27_1172
flac_library_LBB27_1174:
        mov qword[rbp - 104], r12
        push 64
        pop r9
        lea r11, [drflac__crc16_table]
        mov r8, qword[rbp - 152]
flac_library_LBB27_1175:
        cmp r8d, edx
        jae flac_library_LBB27_1176
        mov qword[rbp - 152], r8
        mov rdx, qword[r15 + 4144]
        mov ebx, dword[r15 + 44]
        test rdx, rdx
        je flac_library_LBB27_1210
        mov rax, 1152921504606846976
        cmp rdx, rax
        jae flac_library_LBB27_1179
        mov rax, rdx
        shr rax, 32
        mov rcx, rdx
        shl rcx, 32
        xor esi, esi
        test rax, rax
        sete sil
        cmovne rcx, rdx
        shl esi, 5
        lea eax, [rsi + 16]
        mov rdi, rcx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rcx, r8
        cmovae rdi, rcx
        cmovae eax, esi
        lea ecx, [rax + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae ecx, eax
        lea r13d, [rcx + 4]
        mov rax, rsi
        shl rax, 4
        mov rdi, 1152921504606846976
        cmp rsi, rdi
        cmovae rax, rsi
        cmovae r13d, ecx
        shr rax, 60
        lea rcx, [drflac__clz_software.clz_table_4]
        add r13d, dword[rcx + 4*rax]
        jmp flac_library_LBB27_1181
flac_library_LBB27_1179:
        mov rax, rdx
        shr rax, 60
        lea rcx, [drflac__clz_software.clz_table_4]
        mov r13d, dword[rcx + 4*rax]
flac_library_LBB27_1181:
        dec r13d
        cmp r13d, 63
        ja flac_library_LBB27_1210
        mov ecx, r13d
        jmp flac_library_LBB27_1183
flac_library_LBB27_1210:
        mov r13d, r9d
        sub r13d, ebx
flac_library_LBB27_1211:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB27_1230
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_1227
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_1221
        cmp edi, 2
        je flac_library_LBB27_1222
        cmp edi, 3
        je flac_library_LBB27_1223
        cmp edi, 4
        je flac_library_LBB27_1224
        cmp edi, 5
        je flac_library_LBB27_1225
        cmp edi, 6
        je flac_library_LBB27_1226
        test edi, edi
        jne flac_library_LBB27_1228
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r11 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r11 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r11 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r11 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r11 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        xor edi, edx
        and edi, r8d
        movzx edx, word[r11 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r11 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r11 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_1229
flac_library_LBB27_1230:
        mov r12d, r9d
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rdx, qword[r15 + 4144]
        mov ebx, dword[r15 + 44]
        mov r9d, r12d
        lea r11, [drflac__crc16_table]
        jmp flac_library_LBB27_1232
flac_library_LBB27_1221:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1222:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1223:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1224:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r11 + 2*rdi]
flac_library_LBB27_1225:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1226:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1227:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r11 + 2*rcx]
flac_library_LBB27_1228:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_1229:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rdx, qword[r15 + 8*rax + 48]
        bswap rdx
        mov qword[r15 + 4160], rdx
        xor ebx, ebx
flac_library_LBB27_1232:
        mov ecx, r9d
        test rdx, rdx
        je flac_library_LBB27_1237
        mov rax, 1152921504606846976
        cmp rdx, rax
        jae flac_library_LBB27_1234
        mov rax, rdx
        shr rax, 32
        mov rcx, rdx
        shl rcx, 32
        xor esi, esi
        test rax, rax
        sete sil
        cmovne rcx, rdx
        shl esi, 5
        lea eax, [rsi + 16]
        mov rdi, rcx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rcx, r8
        cmovae rdi, rcx
        cmovae eax, esi
        lea esi, [rax + 8]
        mov r8, rdi
        shl r8, 8
        mov rcx, 72057594037927936
        cmp rdi, rcx
        cmovae r8, rdi
        cmovae esi, eax
        lea ecx, [rsi + 4]
        mov rax, r8
        shl rax, 4
        mov rdi, 1152921504606846976
        cmp r8, rdi
        cmovae rax, r8
        cmovae ecx, esi
        shr rax, 60
        lea rsi, [drflac__clz_software.clz_table_4]
        add ecx, dword[rsi + 4*rax]
        jmp flac_library_LBB27_1236
flac_library_LBB27_1234:
        mov rax, rdx
        shr rax, 60
        lea rcx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rcx + 4*rax]
flac_library_LBB27_1236:
        dec ecx
flac_library_LBB27_1237:
        add r13d, ecx
        cmp ecx, 64
        jae flac_library_LBB27_1211
flac_library_LBB27_1183:
        mov qword[rbp - 96], r14
        shl rdx, cl
        add ebx, ecx
        mov r14, rdx
        mov rcx, qword[rbp - 64]
        shr r14, cl
        cmp ebx, ecx
        jbe flac_library_LBB27_1184
        sub ebx, ecx
        mov r8d, dword[r15 + 40]
        cmp r8, 511
        ja flac_library_LBB27_1207
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov r12, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB27_1204
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB27_1198
        cmp edi, 2
        je flac_library_LBB27_1199
        cmp edi, 3
        je flac_library_LBB27_1200
        cmp edi, 4
        je flac_library_LBB27_1201
        cmp edi, 5
        je flac_library_LBB27_1202
        cmp edi, 6
        je flac_library_LBB27_1203
        test edi, edi
        jne flac_library_LBB27_1205
        mov rdi, r12
        shr rdi, 56
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor esi, edi
        movzx eax, word[r11 + 2*rsi]
        xor edx, eax
        mov rsi, r12
        shr rsi, 48
        shl eax, 8
        movzx edx, dh
        xor esi, edx
        mov r10d, 255
        and esi, r10d
        movzx ecx, word[r11 + 2*rsi]
        xor eax, ecx
        mov rdx, r12
        shr rdx, 40
        shl ecx, 8
        movzx esi, ah
        xor edx, esi
        and edx, r10d
        movzx eax, word[r11 + 2*rdx]
        xor ecx, eax
        mov rdx, r12
        shr rdx, 32
        shl eax, 8
        movzx esi, ch
        xor edx, esi
        and edx, r10d
        movzx edx, word[r11 + 2*rdx]
        xor eax, edx
        mov esi, r12d
        shr esi, 24
        shl edx, 8
        movzx edi, ah
        xor edi, esi
        movzx esi, word[r11 + 2*rdi]
        xor edx, esi
        mov edi, r12d
        shr edi, 16
        shl esi, 8
        movzx edx, dh
        xor edx, edi
        and edx, r10d
        movzx edx, word[r11 + 2*rdx]
        xor esi, r12d
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r10d
        movzx esi, word[r11 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, r12d
        and edx, r10d
        xor si, word[r11 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB27_1206
flac_library_LBB27_1184:
        mov rcx, qword[rbp - 72]
        shl rdx, cl
        add ebx, ecx
        mov esi, ebx
        jmp flac_library_LBB27_1185
flac_library_LBB27_1207:
        mov r12d, r9d
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB27_32
        mov rdx, qword[r15 + 4144]
        mov esi, dword[r15 + 44]
        add esi, ebx
        mov r9d, r12d
        lea r11, [drflac__crc16_table]
        jmp flac_library_LBB27_1209
flac_library_LBB27_1198:
        mov rdi, r12
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1199:
        mov rsi, r12
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1200:
        mov rsi, r12
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1201:
        mov esi, r12d
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r11 + 2*rdi]
flac_library_LBB27_1202:
        mov esi, r12d
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r11 + 2*rsi]
flac_library_LBB27_1203:
        mov eax, r12d
        xor eax, edx
        shl edx, 8
        movzx eax, ah
        xor dx, word[r11 + 2*rax]
flac_library_LBB27_1204:
        movzx eax, dx
        shl edx, 8
        shr eax, 8
        xor r12d, eax
        movzx eax, r12b
        xor dx, word[r11 + 2*rax]
flac_library_LBB27_1205:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB27_1206:
        lea eax, [r8 + 1]
        mov dword[r15 + 40], eax
        mov rdx, qword[r15 + 8*r8 + 48]
        bswap rdx
        mov qword[r15 + 4160], rdx
        mov esi, ebx
flac_library_LBB27_1209:
        mov ecx, ebx
        neg cl
        mov rax, rdx
        shr rax, cl
        or r14, rax
        mov ecx, ebx
        shl rdx, cl
flac_library_LBB27_1185:
        mov rcx, qword[rbp - 104]
        shl r13d, cl
        and r14d, dword[rbp - 160]
        or r13d, r14d
        mov eax, r13d
        shr eax, 1
        and r13d, 1
        lea rcx, [flac_library_L__const_drflac__decode_samples_with_residual__rice__scalar_zeroorder_t]
        xor eax, dword[rcx + 4*r13]
        mov qword[r15 + 4144], rdx
        mov dword[r15 + 44], esi
        cmp dword[rbp - 172], 33
        mov rdi, qword[rbp + 16]
        jb flac_library_LBB27_1332
        cmp byte[rbp - 44], 1
        mov r14, qword[rbp - 96]
        mov r8, qword[rbp - 152]
        mov ecx, dword[rbp - 56]
        je flac_library_LBB27_1187
        cmp ecx, 2
        je flac_library_LBB27_1239
        cmp ecx, 3
        je flac_library_LBB27_1241
        cmp ecx, 4
        je flac_library_LBB27_1243
        cmp ecx, 5
        je flac_library_LBB27_1245
        cmp ecx, 6
        je flac_library_LBB27_1247
        cmp ecx, 7
        je flac_library_LBB27_1249
        cmp ecx, 8
        je flac_library_LBB27_1251
        cmp ecx, 9
        je flac_library_LBB27_1253
        cmp ecx, 10
        je flac_library_LBB27_1255
        cmp ecx, 11
        je flac_library_LBB27_1257
        cmp ecx, 12
        je flac_library_LBB27_1259
        cmp ecx, 13
        je flac_library_LBB27_1261
        cmp ecx, 14
        je flac_library_LBB27_1263
        cmp ecx, 15
        je flac_library_LBB27_1265
        cmp ecx, 16
        je flac_library_LBB27_1267
        cmp ecx, 17
        je flac_library_LBB27_1269
        cmp ecx, 18
        je flac_library_LBB27_1271
        cmp ecx, 19
        je flac_library_LBB27_1273
        cmp ecx, 20
        je flac_library_LBB27_1275
        cmp ecx, 21
        je flac_library_LBB27_1277
        cmp ecx, 22
        je flac_library_LBB27_1279
        cmp ecx, 23
        je flac_library_LBB27_1281
        cmp ecx, 24
        je flac_library_LBB27_1283
        cmp ecx, 25
        je flac_library_LBB27_1285
        cmp ecx, 26
        je flac_library_LBB27_1287
        cmp ecx, 27
        je flac_library_LBB27_1289
        cmp ecx, 28
        je flac_library_LBB27_1291
        cmp ecx, 29
        je flac_library_LBB27_1293
        cmp ecx, 30
        je flac_library_LBB27_1295
        cmp ecx, 31
        je flac_library_LBB27_1297
        mov edx, 0
        cmp ecx, 32
        jne flac_library_LBB27_1331
        movsxd rcx, dword[rdi + 124]
        movsxd rdx, dword[r14 - 128]
        imul rdx, rcx
        jmp flac_library_LBB27_1300
flac_library_LBB27_1332:
        xor edx, edx
        cmp byte[rbp - 44], 1
        mov r14, qword[rbp - 96]
        mov esi, dword[rbp - 108]
        mov r8, qword[rbp - 152]
        mov ecx, dword[rbp - 56]
        je flac_library_LBB27_1395
        cmp ecx, 2
        je flac_library_LBB27_1394
        cmp ecx, 3
        je flac_library_LBB27_1393
        cmp ecx, 4
        je flac_library_LBB27_1392
        cmp ecx, 5
        je flac_library_LBB27_1391
        cmp ecx, 6
        je flac_library_LBB27_1390
        cmp ecx, 7
        je flac_library_LBB27_1389
        cmp ecx, 8
        je flac_library_LBB27_1388
        cmp ecx, 9
        je flac_library_LBB27_1387
        cmp ecx, 10
        je flac_library_LBB27_1386
        cmp ecx, 11
        je flac_library_LBB27_1385
        cmp ecx, 12
        je flac_library_LBB27_1384
        cmp ecx, 13
        je flac_library_LBB27_1383
        cmp ecx, 14
        je flac_library_LBB27_1382
        cmp ecx, 15
        je flac_library_LBB27_1381
        cmp ecx, 16
        je flac_library_LBB27_1380
        cmp ecx, 17
        je flac_library_LBB27_1379
        cmp ecx, 18
        je flac_library_LBB27_1378
        cmp ecx, 19
        je flac_library_LBB27_1377
        cmp ecx, 20
        je flac_library_LBB27_1376
        cmp ecx, 21
        je flac_library_LBB27_1375
        cmp ecx, 22
        je flac_library_LBB27_1374
        cmp ecx, 23
        je flac_library_LBB27_1373
        cmp ecx, 24
        je flac_library_LBB27_1372
        cmp ecx, 25
        je flac_library_LBB27_1371
        cmp ecx, 26
        je flac_library_LBB27_1370
        cmp ecx, 27
        je flac_library_LBB27_1369
        cmp ecx, 28
        je flac_library_LBB27_1368
        cmp ecx, 29
        je flac_library_LBB27_1367
        cmp ecx, 30
        je flac_library_LBB27_1366
        cmp ecx, 31
        je flac_library_LBB27_1365
        cmp ecx, 32
        jne flac_library_LBB27_1396
        mov edx, dword[r14 - 128]
        imul edx, dword[rdi + 124]
flac_library_LBB27_1365:
        mov ecx, dword[r14 - 124]
        imul ecx, dword[rdi + 120]
        add edx, ecx
flac_library_LBB27_1366:
        mov ecx, dword[r14 - 120]
        imul ecx, dword[rdi + 116]
        add edx, ecx
flac_library_LBB27_1367:
        mov ecx, dword[r14 - 116]
        imul ecx, dword[rdi + 112]
        add edx, ecx
flac_library_LBB27_1368:
        mov ecx, dword[r14 - 112]
        imul ecx, dword[rdi + 108]
        add edx, ecx
flac_library_LBB27_1369:
        mov ecx, dword[r14 - 108]
        imul ecx, dword[rdi + 104]
        add edx, ecx
flac_library_LBB27_1370:
        mov ecx, dword[r14 - 104]
        imul ecx, dword[rdi + 100]
        add edx, ecx
flac_library_LBB27_1371:
        mov ecx, dword[r14 - 100]
        imul ecx, dword[rdi + 96]
        add edx, ecx
flac_library_LBB27_1372:
        mov ecx, dword[r14 - 96]
        imul ecx, dword[rdi + 92]
        add edx, ecx
flac_library_LBB27_1373:
        mov ecx, dword[r14 - 92]
        imul ecx, dword[rdi + 88]
        add edx, ecx
flac_library_LBB27_1374:
        mov ecx, dword[r14 - 88]
        imul ecx, dword[rdi + 84]
        add edx, ecx
flac_library_LBB27_1375:
        mov ecx, dword[r14 - 84]
        imul ecx, dword[rdi + 80]
        add edx, ecx
flac_library_LBB27_1376:
        mov ecx, dword[r14 - 80]
        imul ecx, dword[rdi + 76]
        add edx, ecx
flac_library_LBB27_1377:
        mov ecx, dword[r14 - 76]
        imul ecx, dword[rdi + 72]
        add edx, ecx
flac_library_LBB27_1378:
        mov ecx, dword[r14 - 72]
        imul ecx, dword[rdi + 68]
        add edx, ecx
flac_library_LBB27_1379:
        mov ecx, dword[r14 - 68]
        imul ecx, dword[rdi + 64]
        add edx, ecx
flac_library_LBB27_1380:
        mov ecx, dword[r14 - 64]
        imul ecx, dword[rdi + 60]
        add edx, ecx
flac_library_LBB27_1381:
        mov ecx, dword[r14 - 60]
        imul ecx, dword[rdi + 56]
        add edx, ecx
flac_library_LBB27_1382:
        mov ecx, dword[r14 - 56]
        imul ecx, dword[rdi + 52]
        add edx, ecx
flac_library_LBB27_1383:
        mov ecx, dword[r14 - 52]
        imul ecx, dword[rdi + 48]
        add edx, ecx
flac_library_LBB27_1384:
        mov ecx, dword[r14 - 48]
        imul ecx, dword[rdi + 44]
        add edx, ecx
flac_library_LBB27_1385:
        mov ecx, dword[r14 - 44]
        imul ecx, dword[rdi + 40]
        add edx, ecx
flac_library_LBB27_1386:
        mov ecx, dword[r14 - 40]
        imul ecx, dword[rdi + 36]
        add edx, ecx
flac_library_LBB27_1387:
        mov ecx, dword[r14 - 36]
        imul ecx, dword[rdi + 32]
        add edx, ecx
flac_library_LBB27_1388:
        mov ecx, dword[r14 - 32]
        imul ecx, dword[rdi + 28]
        add edx, ecx
flac_library_LBB27_1389:
        mov ecx, dword[r14 - 28]
        imul ecx, dword[rdi + 24]
        add edx, ecx
flac_library_LBB27_1390:
        mov ecx, dword[r14 - 24]
        imul ecx, dword[rdi + 20]
        add edx, ecx
flac_library_LBB27_1391:
        mov ecx, dword[r14 - 20]
        imul ecx, dword[rdi + 16]
        add edx, ecx
flac_library_LBB27_1392:
        mov ecx, dword[r14 - 16]
        imul ecx, dword[rdi + 12]
        add edx, ecx
flac_library_LBB27_1393:
        mov ecx, dword[r14 - 12]
        imul ecx, dword[rdi + 8]
        add edx, ecx
flac_library_LBB27_1394:
        mov ecx, dword[r14 - 8]
        imul ecx, dword[rdi + 4]
        add edx, ecx
flac_library_LBB27_1395:
        mov ecx, dword[r14 - 4]
        imul ecx, dword[rdi]
        add edx, ecx
flac_library_LBB27_1396:
        mov ecx, esi
        sar edx, cl
        jmp flac_library_LBB27_1397
flac_library_LBB27_1247:
        xor ecx, ecx
        jmp flac_library_LBB27_1325
flac_library_LBB27_1269:
        xor edx, edx
        jmp flac_library_LBB27_1314
flac_library_LBB27_1273:
        xor edx, edx
        jmp flac_library_LBB27_1312
flac_library_LBB27_1279:
        xor ecx, ecx
        jmp flac_library_LBB27_1309
flac_library_LBB27_1293:
        xor edx, edx
        jmp flac_library_LBB27_1302
flac_library_LBB27_1277:
        xor edx, edx
        jmp flac_library_LBB27_1310
flac_library_LBB27_1283:
        xor ecx, ecx
        jmp flac_library_LBB27_1307
flac_library_LBB27_1251:
        xor ecx, ecx
        jmp flac_library_LBB27_1323
flac_library_LBB27_1253:
        xor edx, edx
        jmp flac_library_LBB27_1322
flac_library_LBB27_1297:
        xor edx, edx
flac_library_LBB27_1300:
        movsxd rsi, dword[rdi + 120]
        movsxd rcx, dword[r14 - 124]
        imul rcx, rsi
        add rcx, rdx
        jmp flac_library_LBB27_1301
flac_library_LBB27_1271:
        xor ecx, ecx
        jmp flac_library_LBB27_1313
flac_library_LBB27_1295:
        xor ecx, ecx
flac_library_LBB27_1301:
        movsxd rsi, dword[rdi + 116]
        movsxd rdx, dword[r14 - 120]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1302:
        movsxd rsi, dword[rdi + 112]
        movsxd rcx, dword[r14 - 116]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1303:
        movsxd rsi, dword[rdi + 108]
        movsxd rdx, dword[r14 - 112]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1304:
        movsxd rsi, dword[rdi + 104]
        movsxd rcx, dword[r14 - 108]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1305:
        movsxd rsi, dword[rdi + 100]
        movsxd rdx, dword[r14 - 104]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1306:
        movsxd rsi, dword[rdi + 96]
        movsxd rcx, dword[r14 - 100]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1307:
        movsxd rsi, dword[rdi + 92]
        movsxd rdx, dword[r14 - 96]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1308:
        movsxd rsi, dword[rdi + 88]
        movsxd rcx, dword[r14 - 92]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1309:
        movsxd rsi, dword[rdi + 84]
        movsxd rdx, dword[r14 - 88]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1310:
        movsxd rsi, dword[rdi + 80]
        movsxd rcx, dword[r14 - 84]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1311:
        movsxd rsi, dword[rdi + 76]
        movsxd rdx, dword[r14 - 80]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1312:
        movsxd rsi, dword[rdi + 72]
        movsxd rcx, dword[r14 - 76]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1313:
        movsxd rsi, dword[rdi + 68]
        movsxd rdx, dword[r14 - 72]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1314:
        movsxd rsi, dword[rdi + 64]
        movsxd rcx, dword[r14 - 68]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1315:
        movsxd rsi, dword[rdi + 60]
        movsxd rdx, dword[r14 - 64]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1316:
        movsxd rsi, dword[rdi + 56]
        movsxd rcx, dword[r14 - 60]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1317:
        movsxd rsi, dword[rdi + 52]
        movsxd rdx, dword[r14 - 56]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1318:
        movsxd rsi, dword[rdi + 48]
        movsxd rcx, dword[r14 - 52]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1319:
        movsxd rsi, dword[rdi + 44]
        movsxd rdx, dword[r14 - 48]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1320:
        movsxd rsi, dword[rdi + 40]
        movsxd rcx, dword[r14 - 44]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1321:
        movsxd rsi, dword[rdi + 36]
        movsxd rdx, dword[r14 - 40]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1322:
        movsxd rsi, dword[rdi + 32]
        movsxd rcx, dword[r14 - 36]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1323:
        movsxd rsi, dword[rdi + 28]
        movsxd rdx, dword[r14 - 32]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1324:
        movsxd rsi, dword[rdi + 24]
        movsxd rcx, dword[r14 - 28]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1325:
        movsxd rsi, dword[rdi + 20]
        movsxd rdx, dword[r14 - 24]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1326:
        movsxd rsi, dword[rdi + 16]
        movsxd rcx, dword[r14 - 20]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1327:
        movsxd rsi, dword[rdi + 12]
        movsxd rdx, dword[r14 - 16]
        imul rdx, rsi
        add rdx, rcx
flac_library_LBB27_1328:
        movsxd rsi, dword[rdi + 8]
        movsxd rcx, dword[r14 - 12]
        imul rcx, rsi
        add rcx, rdx
flac_library_LBB27_1329:
        movsxd rdx, dword[rdi + 4]
        movsxd rsi, dword[r14 - 8]
        imul rsi, rdx
        add rsi, rcx
flac_library_LBB27_1330:
        movsxd rcx, dword[rdi]
        movsxd rdx, dword[r14 - 4]
        imul rdx, rcx
        add rdx, rsi
flac_library_LBB27_1331:
        mov rcx, qword[rbp - 136]
        sar rdx, cl
flac_library_LBB27_1397:
        add edx, eax
        mov dword[r14], edx
        inc r8d
        add r14, 4
        mov edx, dword[rbp - 112]
        jmp flac_library_LBB27_1175
flac_library_LBB27_1287:
        xor ecx, ecx
        jmp flac_library_LBB27_1305
flac_library_LBB27_1239:
        xor ecx, ecx
        jmp flac_library_LBB27_1329
flac_library_LBB27_1267:
        xor ecx, ecx
        jmp flac_library_LBB27_1315
flac_library_LBB27_1261:
        xor edx, edx
        jmp flac_library_LBB27_1318
flac_library_LBB27_1291:
        xor ecx, ecx
        jmp flac_library_LBB27_1303
flac_library_LBB27_1259:
        xor ecx, ecx
        jmp flac_library_LBB27_1319
flac_library_LBB27_1275:
        xor ecx, ecx
        jmp flac_library_LBB27_1311
flac_library_LBB27_1289:
        xor edx, edx
        jmp flac_library_LBB27_1304
flac_library_LBB27_1265:
        xor edx, edx
        jmp flac_library_LBB27_1316
flac_library_LBB27_1281:
        xor edx, edx
        jmp flac_library_LBB27_1308
flac_library_LBB27_1285:
        xor edx, edx
        jmp flac_library_LBB27_1306
flac_library_LBB27_1241:
        xor edx, edx
        jmp flac_library_LBB27_1328
flac_library_LBB27_1187:
        xor esi, esi
        jmp flac_library_LBB27_1330
flac_library_LBB27_1257:
        xor edx, edx
        jmp flac_library_LBB27_1320
flac_library_LBB27_1263:
        xor ecx, ecx
        jmp flac_library_LBB27_1317
flac_library_LBB27_1255:
        xor ecx, ecx
        jmp flac_library_LBB27_1321
flac_library_LBB27_1245:
        xor edx, edx
        jmp flac_library_LBB27_1326
flac_library_LBB27_1243:
        xor ecx, ecx
        jmp flac_library_LBB27_1327
flac_library_LBB27_1249:
        xor edx, edx
        jmp flac_library_LBB27_1324
flac_library_LBB27_32:
        xor eax, eax
flac_library_LBB27_33:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB27_1176:
        push 1
        pop rax
        jmp flac_library_LBB27_33
drflac__read_utf8_coded_number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12, rdx
        mov r14, rsi
        lea rdx, [rbp - 48]
        and dword[rdx + 3], 0
        and dword[rdx], 0
        mov bl, byte[r12]
        push 8
        pop rsi
        mov qword[rbp - 72], rdi
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB28_3
        movzx eax, byte[rbp - 48]
        xor bl, al
        movzx ecx, bl
        lea r15, [drflac__crc8_table]
        mov bl, byte[rcx + r15]
        test al, al
        js flac_library_LBB28_6
        mov eax, eax
        mov qword[r14], rax
        mov byte[r12], bl
        jmp flac_library_LBB28_24
flac_library_LBB28_3:
        and qword[r14], 0
        jmp flac_library_LBB28_4
flac_library_LBB28_6:
        mov ecx, eax
        and ecx, -32
        cmp ecx, 192
        mov qword[rbp - 56], r14
        mov qword[rbp - 64], r12
        jne flac_library_LBB28_8
        push 2
        jmp flac_library_LBB28_18
flac_library_LBB28_8:
        mov ecx, eax
        and ecx, -16
        cmp ecx, 224
        jne flac_library_LBB28_10
        push 3
        jmp flac_library_LBB28_18
flac_library_LBB28_10:
        mov ecx, eax
        and ecx, -8
        cmp ecx, 240
        jne flac_library_LBB28_12
        push 4
        jmp flac_library_LBB28_18
flac_library_LBB28_12:
        mov ecx, eax
        and ecx, -4
        cmp ecx, 248
        jne flac_library_LBB28_14
        push 5
        jmp flac_library_LBB28_18
flac_library_LBB28_14:
        mov ecx, eax
        and ecx, -2
        cmp ecx, 252
        jne flac_library_LBB28_16
        push 6
        jmp flac_library_LBB28_18
flac_library_LBB28_16:
        cmp eax, 254
        jne flac_library_LBB28_27
        push 7
flac_library_LBB28_18:
        pop rcx
        push 127
        pop r14
        shr r14d, cl
        and r14d, eax
        mov r13d, ecx
        dec r13
        lea r12, [rbp - 47]
flac_library_LBB28_20:
        sub r13, 1
        jb flac_library_LBB28_23
        mov rdi, qword[rbp - 72]
        push 8
        pop rsi
        mov rdx, r12
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB28_26
        movzx eax, byte[r12]
        xor bl, al
        movzx ecx, bl
        mov bl, byte[rcx + r15]
        shl r14, 6
        and eax, 63
        or r14, rax
        inc r12
        jmp flac_library_LBB28_20
flac_library_LBB28_23:
        mov rax, qword[rbp - 56]
        mov qword[rax], r14
        mov rax, qword[rbp - 64]
        mov byte[rax], bl
flac_library_LBB28_24:
        xor eax, eax
        jmp flac_library_LBB28_25
flac_library_LBB28_26:
        mov rax, qword[rbp - 56]
        and qword[rax], 0
flac_library_LBB28_4:
        push -53
flac_library_LBB28_5:
        pop rax
flac_library_LBB28_25:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB28_27:
        and qword[r14], 0
        push -128
        jmp flac_library_LBB28_5
drflac__seek_bits:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 44]
        push 64
        pop r15
        mov rcx, r15
        sub rcx, rax
        mov r14, rsi
        sub r14, rcx
        jbe flac_library_LBB29_1
        mov dword[rbx + 44], 64
        and qword[rbx + 4144], 0
        push 32
        pop r12
flac_library_LBB29_3:
        cmp r14, 63
        jbe flac_library_LBB29_4
        mov eax, dword[rbx + 44]
        cmp eax, 64
        jne flac_library_LBB29_11
        mov rdi, rbx
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB29_9
        mov eax, dword[rbx + 44]
flac_library_LBB29_11:
        mov ecx, eax
        mov r13, r15
        sub r13, rcx
        cmp r13, 32
        jae flac_library_LBB29_12
        mov rdi, rbx
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB29_9
        mov ecx, r12d
        sub ecx, r13d
        mov rdx, qword[rbx + 4144]
        mov eax, dword[rbx + 44]
        add eax, ecx
        mov dword[rbx + 44], eax
        shl rdx, cl
        jmp flac_library_LBB29_15
flac_library_LBB29_12:
        mov rdx, qword[rbx + 4144]
        add eax, 32
        mov dword[rbx + 44], eax
        shl rdx, 32
flac_library_LBB29_15:
        mov qword[rbx + 4144], rdx
        cmp eax, 64
        jne flac_library_LBB29_18
        mov rdi, rbx
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB29_9
        mov eax, dword[rbx + 44]
flac_library_LBB29_18:
        mov ecx, eax
        mov r13, r15
        sub r13, rcx
        cmp r13, 32
        jae flac_library_LBB29_19
        mov rdi, rbx
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB29_9
        mov ecx, r12d
        sub ecx, r13d
        mov rdx, qword[rbx + 4144]
        add dword[rbx + 44], ecx
        shl rdx, cl
        jmp flac_library_LBB29_22
flac_library_LBB29_19:
        mov rdx, qword[rbx + 4144]
        add eax, 32
        mov dword[rbx + 44], eax
        shl rdx, 32
flac_library_LBB29_22:
        mov qword[rbx + 4144], rdx
        add r14, -64
        jmp flac_library_LBB29_3
flac_library_LBB29_1:
        add eax, esi
        mov dword[rbx + 44], eax
        mov ecx, esi
        shl qword[rbx + 4144], cl
flac_library_LBB29_25:
        push 1
        pop rax
        jmp flac_library_LBB29_26
flac_library_LBB29_4:
        push 8
        pop r15
        lea r12, [rbp - 42]
flac_library_LBB29_5:
        cmp r14, 8
        jb flac_library_LBB29_23
        mov rdi, rbx
        mov esi, r15d
        mov rdx, r12
        call drflac__read_uint8
        add r14, -8
        test eax, eax
        jne flac_library_LBB29_5
flac_library_LBB29_9:
        xor eax, eax
flac_library_LBB29_26:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB29_23:
        test r14, r14
        je flac_library_LBB29_25
        lea rdx, [rbp - 41]
        mov rdi, rbx
        mov esi, r14d
        call drflac__read_uint8
        test eax, eax
        jne flac_library_LBB29_25
        jmp flac_library_LBB29_9
drflac__seek_forward_by_pcm_frames:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, rsi
        mov rbx, rdi
        xor r12d, r12d
        xor r14d, r14d
flac_library_LBB30_1:
        test r15, r15
        je flac_library_LBB30_4
        mov eax, dword[rbx + 96]
        test rax, rax
        jne flac_library_LBB30_5
        mov rdi, rbx
        call drflac__read_and_decode_next_flac_frame
        test eax, eax
        jne flac_library_LBB30_1
        jmp flac_library_LBB30_4
flac_library_LBB30_5:
        mov ecx, eax
        sub ecx, r15d
        mov rdx, r15
        sub rdx, rax
        cmovae ecx, r12d
        cmovb rax, r15
        mov r15d, 0
        cmovae r15, rdx
        add r14, rax
        mov dword[rbx + 96], ecx
        jmp flac_library_LBB30_1
flac_library_LBB30_4:
        add qword[rbx + 232], r14
        mov rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
drflac__read_and_decode_next_flac_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        lea r15, [rdi + 304]
        lea r12, [rdi + 72]
flac_library_LBB31_1:
        movzx esi, byte[rbx + 53]
        mov rdi, r15
        mov rdx, r12
        call drflac__read_next_flac_frame_header
        xor r14d, r14d
        test eax, eax
        je flac_library_LBB31_5
        mov rdi, rbx
        call drflac__decode_flac_frame
        cmp eax, -128
        je flac_library_LBB31_1
        test eax, eax
        jne flac_library_LBB31_5
        push 1
        pop r14
flac_library_LBB31_5:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
drflac__seek_to_first_frame:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        add rdi, 304
        mov rsi, qword[rbx + 240]
        call drflac__seek_to_byte
        mov r14d, eax
        lea rdi, [rbx + 72]
        mov edx, 160
        xor esi, esi
        call memset
        and qword[rbx + 232], 0
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
drflac__seek_to_byte:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, rsi
        mov rbx, rdi
        mov rax, rsi
        shr rax, 31
        mov rax, qword[rdi + 8]
        mov rdi, qword[rdi + 16]
        je flac_library_LBB33_6
        xor r14d, r14d
        mov esi, 2147483647
        xor edx, edx
        call rax
        test eax, eax
        je flac_library_LBB33_9
        add r15, -2147483647
        push 1
        pop r12
flac_library_LBB33_3:
        mov rax, qword[rbx + 8]
        mov rdi, qword[rbx + 16]
        test r15, -2147483648
        je flac_library_LBB33_5
        mov esi, 2147483647
        mov edx, r12d
        call rax
        add r15, -2147483647
        test eax, eax
        jne flac_library_LBB33_3
        jmp flac_library_LBB33_9
flac_library_LBB33_6:
        xor r14d, r14d
        mov esi, r15d
        xor edx, edx
        jmp flac_library_LBB33_7
flac_library_LBB33_5:
        push 1
        pop rdx
        mov esi, r15d
flac_library_LBB33_7:
        call rax
        test eax, eax
        je flac_library_LBB33_9
        mov rax, 274877907456
        mov qword[rbx + 40], rax
        and qword[rbx + 4144], 0
        xorps xmm0, xmm0
        movups dqword[rbx + 24], xmm0
        and qword[rbx + 4160], 0
        and dword[rbx + 4168], 0
        push 1
        pop r14
flac_library_LBB33_9:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
drflac__seek_flac_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
        movsx rax, byte[rdi + 90]
        lea rcx, [flac_library_L__const_drflac__get_channel_count_from_channel_assignment_lookup]
        movzx r12d, byte[rax + rcx]
        lea rbx, [rdi + 304]
        lea r13, [rdi + 104]
        shl r12d, 4
        xor r15d, r15d
flac_library_LBB34_1:
        cmp r12, r15
        je flac_library_LBB34_28
        lea rsi, [r15 + r13]
        mov rdi, rbx
        call drflac__read_subframe_header
        test eax, eax
        je flac_library_LBB34_25
        movzx esi, byte[r14 + 91]
        mov al, byte[r14 + 90]
        cmp al, 8
        jne flac_library_LBB34_6
        cmp r15, 16
        je flac_library_LBB34_7
flac_library_LBB34_5:
        cmp al, 9
        sete al
        test r15, r15
        sete cl
        and cl, al
        movzx eax, cl
        add esi, eax
        jmp flac_library_LBB34_8
flac_library_LBB34_6:
        cmp al, 10
        sete cl
        cmp r15, 16
        sete dl
        test dl, cl
        je flac_library_LBB34_5
flac_library_LBB34_7:
        inc esi
flac_library_LBB34_8:
        movzx eax, byte[r13 + r15 + 1]
        sub esi, eax
        jbe flac_library_LBB34_25
        and qword[r13 + r15 + 8], 0
        movzx eax, byte[r13 + r15]
        cmp eax, 32
        je flac_library_LBB34_16
        cmp eax, 1
        je flac_library_LBB34_14
        cmp eax, 8
        je flac_library_LBB34_20
        test eax, eax
        jne flac_library_LBB34_25
        mov esi, esi
        jmp flac_library_LBB34_15
flac_library_LBB34_14:
        movzx eax, word[r14 + 88]
        imul esi, eax
flac_library_LBB34_15:
        mov rdi, rbx
        call drflac__seek_bits
        jmp flac_library_LBB34_23
flac_library_LBB34_16:
        movzx eax, byte[r13 + r15 + 2]
        imul esi, eax
        mov rdi, rbx
        call drflac__seek_bits
        test eax, eax
        je flac_library_LBB34_25
        mov rdi, rbx
        push 4
        pop rsi
        lea rdx, [rbp - 41]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB34_25
        mov al, byte[rbp - 41]
        cmp al, 15
        je flac_library_LBB34_25
        inc al
        movzx ecx, byte[r13 + r15 + 2]
        movzx esi, al
        imul rsi, rcx
        add rsi, 5
        jmp flac_library_LBB34_21
flac_library_LBB34_20:
        movzx eax, byte[r13 + r15 + 2]
        imul esi, eax
flac_library_LBB34_21:
        mov rdi, rbx
        call drflac__seek_bits
        test eax, eax
        je flac_library_LBB34_25
        movzx esi, word[r14 + 88]
        movzx edx, byte[r14 + r15 + 106]
        mov rdi, rbx
        call drflac__read_and_seek_residual
flac_library_LBB34_23:
        test eax, eax
        je flac_library_LBB34_25
        add r15, 16
        jmp flac_library_LBB34_1
flac_library_LBB34_25:
        push -1
flac_library_LBB34_26:
        pop rax
flac_library_LBB34_27:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB34_28:
        xor esi, esi
        sub esi, dword[r14 + 348]
        and esi, 7
        mov rdi, rbx
        call drflac__seek_bits
        test eax, eax
        push -1
        pop rax
        je flac_library_LBB34_27
        mov edx, dword[r14 + 348]
        movzx r12d, word[r14 + 4456]
        mov rax, qword[r14 + 4464]
        cmp rdx, 64
        jne flac_library_LBB34_39
        mov ecx, dword[r14 + 4472]
        cmp ecx, 7
        je flac_library_LBB34_53
        cmp ecx, 1
        je flac_library_LBB34_47
        cmp ecx, 2
        je flac_library_LBB34_48
        cmp ecx, 3
        je flac_library_LBB34_49
        cmp ecx, 4
        je flac_library_LBB34_50
        cmp ecx, 5
        je flac_library_LBB34_51
        cmp ecx, 6
        je flac_library_LBB34_52
        test ecx, ecx
        jne flac_library_LBB34_54
        mov rdx, rax
        shr rdx, 56
        movzx esi, r12w
        mov ecx, r12d
        shl ecx, 8
        shr esi, 8
        xor esi, edx
        lea rdi, [drflac__crc16_table]
        movzx edx, word[rdi + 2*rsi]
        xor ecx, edx
        mov r8, rax
        shr r8, 48
        shl edx, 8
        movzx ecx, ch
        xor r8d, ecx
        mov esi, 255
        and r8d, esi
        movzx ecx, word[rdi + 2*r8]
        xor edx, ecx
        mov r8, rax
        shr r8, 40
        shl ecx, 8
        movzx edx, dh
        xor r8d, edx
        and r8d, esi
        movzx edx, word[rdi + 2*r8]
        xor ecx, edx
        mov r8, rax
        shr r8, 32
        shl edx, 8
        movzx ecx, ch
        xor r8d, ecx
        and r8d, esi
        movzx ecx, word[rdi + 2*r8]
        xor edx, ecx
        mov r8d, eax
        shr r8d, 24
        shl ecx, 8
        movzx edx, dh
        xor edx, r8d
        movzx edx, word[rdi + 2*rdx]
        xor ecx, edx
        mov r8d, eax
        shr r8d, 16
        shl edx, 8
        movzx ecx, ch
        xor ecx, r8d
        and ecx, esi
        movzx ecx, word[rdi + 2*rcx]
        xor edx, eax
        xor edx, ecx
        shl ecx, 8
        shr edx, 8
        and edx, esi
        movzx r12d, word[rdi + 2*rdx]
        xor ecx, r12d
        shl r12d, 8
        movzx ecx, ch
        xor ecx, eax
        and ecx, esi
        xor r12w, word[rdi + 2*rcx]
        mov word[r14 + 4456], r12w
        jmp flac_library_LBB34_64
flac_library_LBB34_39:
        mov ecx, edx
        neg cl
        shr rax, cl
        shr edx, 3
        mov ecx, edx
        sub ecx, dword[r14 + 4472]
        cmp ecx, 8
        je flac_library_LBB34_55
        cmp ecx, 2
        je flac_library_LBB34_61
        cmp ecx, 3
        je flac_library_LBB34_60
        cmp ecx, 4
        je flac_library_LBB34_59
        cmp ecx, 5
        je flac_library_LBB34_58
        cmp ecx, 6
        je flac_library_LBB34_57
        cmp ecx, 7
        je flac_library_LBB34_56
        cmp ecx, 1
        je flac_library_LBB34_62
        jmp flac_library_LBB34_63
flac_library_LBB34_47:
        mov rcx, rax
        shr rcx, 48
        movzx edx, r12w
        shl r12d, 8
        shr edx, 8
        xor ecx, edx
        movzx ecx, cl
        lea rdx, [drflac__crc16_table]
        xor r12w, word[rdx + 2*rcx]
flac_library_LBB34_48:
        mov rcx, rax
        shr rcx, 40
        movzx edx, r12w
        shl r12d, 8
        shr edx, 8
        xor ecx, edx
        movzx ecx, cl
        lea rdx, [drflac__crc16_table]
        xor r12w, word[rdx + 2*rcx]
flac_library_LBB34_49:
        mov rcx, rax
        shr rcx, 32
        movzx edx, r12w
        shl r12d, 8
        shr edx, 8
        xor ecx, edx
        movzx ecx, cl
        lea rdx, [drflac__crc16_table]
        xor r12w, word[rdx + 2*rcx]
flac_library_LBB34_50:
        mov ecx, eax
        shr ecx, 24
        movzx edx, r12w
        shl r12d, 8
        shr edx, 8
        xor edx, ecx
        lea rcx, [drflac__crc16_table]
        xor r12w, word[rcx + 2*rdx]
flac_library_LBB34_51:
        mov ecx, eax
        shr ecx, 16
        movzx edx, r12w
        shl r12d, 8
        shr edx, 8
        xor edx, ecx
        movzx ecx, dl
        lea rdx, [drflac__crc16_table]
        xor r12w, word[rdx + 2*rcx]
flac_library_LBB34_52:
        mov ecx, eax
        xor ecx, r12d
        shl r12d, 8
        movzx ecx, ch
        lea rdx, [drflac__crc16_table]
        xor r12w, word[rdx + 2*rcx]
flac_library_LBB34_53:
        movzx ecx, r12w
        shl r12d, 8
        shr ecx, 8
        xor eax, ecx
        movzx eax, al
        lea rcx, [drflac__crc16_table]
        xor r12w, word[rcx + 2*rax]
flac_library_LBB34_54:
        mov word[r14 + 4456], r12w
        and dword[r14 + 4472], 0
        jmp flac_library_LBB34_64
flac_library_LBB34_55:
        mov rcx, rax
        shr rcx, 56
        movzx esi, r12w
        shl r12d, 8
        shr esi, 8
        xor esi, ecx
        lea rcx, [drflac__crc16_table]
        xor r12w, word[rcx + 2*rsi]
flac_library_LBB34_56:
        mov rcx, rax
        shr rcx, 48
        movzx esi, r12w
        shl r12d, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        lea rsi, [drflac__crc16_table]
        xor r12w, word[rsi + 2*rcx]
flac_library_LBB34_57:
        mov rcx, rax
        shr rcx, 40
        movzx esi, r12w
        shl r12d, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        lea rsi, [drflac__crc16_table]
        xor r12w, word[rsi + 2*rcx]
flac_library_LBB34_58:
        mov rcx, rax
        shr rcx, 32
        movzx esi, r12w
        shl r12d, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        lea rsi, [drflac__crc16_table]
        xor r12w, word[rsi + 2*rcx]
flac_library_LBB34_59:
        mov ecx, eax
        shr ecx, 24
        movzx esi, r12w
        shl r12d, 8
        shr esi, 8
        xor esi, ecx
        lea rcx, [drflac__crc16_table]
        xor r12w, word[rcx + 2*rsi]
flac_library_LBB34_60:
        mov ecx, eax
        shr ecx, 16
        movzx esi, r12w
        shl r12d, 8
        shr esi, 8
        xor esi, ecx
        movzx ecx, sil
        lea rsi, [drflac__crc16_table]
        xor r12w, word[rsi + 2*rcx]
flac_library_LBB34_61:
        mov ecx, eax
        xor ecx, r12d
        shl r12d, 8
        movzx ecx, ch
        lea rsi, [drflac__crc16_table]
        xor r12w, word[rsi + 2*rcx]
flac_library_LBB34_62:
        movzx ecx, r12w
        shl r12d, 8
        shr ecx, 8
        xor eax, ecx
        movzx eax, al
        lea rcx, [drflac__crc16_table]
        xor r12w, word[rcx + 2*rax]
flac_library_LBB34_63:
        mov word[r14 + 4456], r12w
        mov dword[r14 + 4472], edx
flac_library_LBB34_64:
        push 16
        pop rsi
        lea rdx, [rbp - 44]
        mov rdi, rbx
        call drflac__read_uint16
        test eax, eax
        je flac_library_LBB34_66
        xor eax, eax
        cmp r12w, word[rbp - 44]
        sete al
        shl eax, 7
        add eax, -128
        jmp flac_library_LBB34_27
flac_library_LBB34_66:
        push -53
        jmp flac_library_LBB34_26
drflac__read_and_seek_residual:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, edx
        mov r14d, esi
        mov r15, rdi
        push 2
        pop rsi
        lea rbx, [rbp - 44]
        mov rdx, rbx
        call drflac__read_uint8
        test eax, eax
        sete al
        mov r13b, byte[rbx]
        cmp r13b, 2
        setae cl
        xor ebx, ebx
        or cl, al
        jne flac_library_LBB35_76
        push 4
        pop rsi
        lea rdx, [rbp - 43]
        mov rdi, r15
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB35_76
        movzx ecx, byte[rbp - 43]
        cmp ecx, 8
        ja flac_library_LBB35_76
        shr r14d, cl
        mov eax, r14d
        sub eax, r12d
        jbe flac_library_LBB35_76
        mov r12, rax
        mov dword[rbp - 52], r14d
        push 1
        pop rax
        shl eax, cl
        mov dword[rbp - 48], eax
        mov rbx, 1152921504606846976
        lea r14, [drflac__crc16_table]
flac_library_LBB35_5:
        mov byte[rbp - 41], 0
        mov rdi, r15
        test r13b, 1
        je flac_library_LBB35_6
        push 5
        pop rsi
        lea rdx, [rbp - 41]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB35_7
        mov al, byte[rbp - 41]
        cmp al, 31
        jne flac_library_LBB35_10
        jmp flac_library_LBB35_72
flac_library_LBB35_6:
        push 4
        pop rsi
        lea rdx, [rbp - 41]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB35_7
        mov al, byte[rbp - 41]
        cmp al, 15
        je flac_library_LBB35_72
flac_library_LBB35_10:
        cmp al, -1
        je flac_library_LBB35_72
        movzx eax, al
        lea ecx, [rax + 1]
        mov qword[rbp - 80], rcx
        push 63
        pop rcx
        sub ecx, eax
        mov dword[rbp - 56], ecx
        xor eax, eax
        mov qword[rbp - 72], r12
flac_library_LBB35_12:
        cmp eax, r12d
        je flac_library_LBB35_74
        mov dword[rbp - 60], eax
        mov rax, qword[r15 + 4144]
        test rax, rax
        je flac_library_LBB35_44
        mov rcx, rax
        cmp rax, rbx
        jae flac_library_LBB35_15
        shr rcx, 32
        mov rdx, rax
        shl rdx, 32
        xor esi, esi
        test rcx, rcx
        sete sil
        cmovne rdx, rax
        shl esi, 5
        lea ecx, [rsi + 16]
        mov rdi, rdx
        shl rdi, 16
        mov r8, 281474976710656
        cmp rdx, r8
        cmovae rdi, rdx
        cmovae ecx, esi
        lea edx, [rcx + 8]
        mov rsi, rdi
        shl rsi, 8
        mov r8, 72057594037927936
        cmp rdi, r8
        cmovae rsi, rdi
        cmovae edx, ecx
        lea ecx, [rdx + 4]
        mov rdi, rsi
        shl rdi, 4
        cmp rsi, rbx
        cmovae rdi, rsi
        cmovae ecx, edx
        shr rdi, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        add ecx, dword[rdx + 4*rdi]
        jmp flac_library_LBB35_17
flac_library_LBB35_15:
        shr rcx, 60
        lea rdx, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rdx + 4*rcx]
flac_library_LBB35_17:
        dec ecx
        cmp ecx, 63
        ja flac_library_LBB35_44
        mov edx, dword[r15 + 44]
        jmp flac_library_LBB35_19
flac_library_LBB35_44:
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB35_63
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB35_60
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB35_54
        cmp edi, 2
        je flac_library_LBB35_55
        cmp edi, 3
        je flac_library_LBB35_56
        cmp edi, 4
        je flac_library_LBB35_57
        cmp edi, 5
        je flac_library_LBB35_58
        cmp edi, 6
        je flac_library_LBB35_59
        test edi, edi
        jne flac_library_LBB35_61
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r14 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r14 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r14 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r14 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r14 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, 1152921504606846976
        xor edi, edx
        and edi, r8d
        movzx edx, word[r14 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r14 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r14 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB35_62
flac_library_LBB35_63:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB35_7
        mov rax, qword[r15 + 4144]
        mov edx, dword[r15 + 44]
        jmp flac_library_LBB35_65
flac_library_LBB35_54:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB35_55:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB35_56:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB35_57:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r14 + 2*rdi]
flac_library_LBB35_58:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB35_59:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r14 + 2*rsi]
        mov rbx, 1152921504606846976
flac_library_LBB35_60:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r14 + 2*rcx]
flac_library_LBB35_61:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB35_62:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        xor edx, edx
flac_library_LBB35_65:
        push 64
        pop rcx
        test rax, rax
        je flac_library_LBB35_70
        mov rcx, rax
        cmp rax, rbx
        jae flac_library_LBB35_67
        shr rcx, 32
        mov rsi, rax
        shl rsi, 32
        xor edi, edi
        test rcx, rcx
        sete dil
        cmovne rsi, rax
        shl edi, 5
        lea ecx, [rdi + 16]
        mov r8, rsi
        shl r8, 16
        mov r9, 281474976710656
        cmp rsi, r9
        cmovae r8, rsi
        cmovae ecx, edi
        lea esi, [rcx + 8]
        mov rdi, r8
        shl rdi, 8
        mov r9, 72057594037927936
        cmp r8, r9
        cmovae rdi, r8
        cmovae esi, ecx
        lea ecx, [rsi + 4]
        mov r8, rdi
        shl r8, 4
        cmp rdi, rbx
        cmovae r8, rdi
        cmovae ecx, esi
        shr r8, 60
        lea rsi, [drflac__clz_software.clz_table_4]
        add ecx, dword[rsi + 4*r8]
        jmp flac_library_LBB35_69
flac_library_LBB35_67:
        shr rcx, 60
        lea rsi, [drflac__clz_software.clz_table_4]
        mov ecx, dword[rsi + 4*rcx]
flac_library_LBB35_69:
        dec ecx
flac_library_LBB35_70:
        cmp ecx, 64
        jae flac_library_LBB35_44
flac_library_LBB35_19:
        add edx, ecx
        mov r12d, edx
        sub r12d, dword[rbp - 56]
        jbe flac_library_LBB35_20
        mov eax, dword[r15 + 40]
        cmp rax, 511
        ja flac_library_LBB35_41
        mov edi, dword[r15 + 4168]
        movzx edx, word[r15 + 4152]
        mov rcx, qword[r15 + 4160]
        cmp edi, 7
        je flac_library_LBB35_38
        movzx esi, dx
        cmp edi, 1
        je flac_library_LBB35_32
        cmp edi, 2
        je flac_library_LBB35_33
        cmp edi, 3
        je flac_library_LBB35_34
        cmp edi, 4
        je flac_library_LBB35_35
        cmp edi, 5
        je flac_library_LBB35_36
        cmp edi, 6
        je flac_library_LBB35_37
        test edi, edi
        jne flac_library_LBB35_39
        mov rdx, rcx
        shr rdx, 56
        mov ebx, esi
        shl ebx, 8
        shr esi, 8
        xor esi, edx
        movzx edx, word[r14 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 48
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        mov r8d, 255
        and esi, r8d
        movzx ebx, word[r14 + 2*rsi]
        xor edx, ebx
        mov rsi, rcx
        shr rsi, 40
        shl ebx, 8
        movzx edx, dh
        xor esi, edx
        and esi, r8d
        movzx edx, word[r14 + 2*rsi]
        xor ebx, edx
        mov rsi, rcx
        shr rsi, 32
        shl edx, 8
        movzx edi, bh
        xor esi, edi
        and esi, r8d
        movzx ebx, word[r14 + 2*rsi]
        xor edx, ebx
        mov esi, ecx
        shr esi, 24
        shl ebx, 8
        movzx edx, dh
        xor edx, esi
        movzx esi, word[r14 + 2*rdx]
        xor ebx, esi
        mov edx, ecx
        shr edx, 16
        shl esi, 8
        movzx edi, bh
        mov rbx, 1152921504606846976
        xor edi, edx
        and edi, r8d
        movzx edx, word[r14 + 2*rdi]
        xor esi, ecx
        xor esi, edx
        shl edx, 8
        shr esi, 8
        and esi, r8d
        movzx esi, word[r14 + 2*rsi]
        xor edx, esi
        shl esi, 8
        movzx edx, dh
        xor edx, ecx
        and edx, r8d
        xor si, word[r14 + 2*rdx]
        mov word[r15 + 4152], si
        jmp flac_library_LBB35_40
flac_library_LBB35_20:
        shl rax, cl
        mov rcx, qword[rbp - 80]
        shl rax, cl
        add edx, ecx
        jmp flac_library_LBB35_21
flac_library_LBB35_41:
        mov rdi, r15
        call drflac__reload_cache
        test eax, eax
        je flac_library_LBB35_7
        mov rax, qword[r15 + 4144]
        mov edx, dword[r15 + 44]
        add edx, r12d
        jmp flac_library_LBB35_43
flac_library_LBB35_32:
        mov rdi, rcx
        shr rdi, 48
        mov edx, esi
        shl edx, 8
        shr esi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB35_33:
        mov rsi, rcx
        shr rsi, 40
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB35_34:
        mov rsi, rcx
        shr rsi, 32
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor esi, edi
        movzx esi, sil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB35_35:
        mov esi, ecx
        shr esi, 24
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        xor dx, word[r14 + 2*rdi]
flac_library_LBB35_36:
        mov esi, ecx
        shr esi, 16
        movzx edi, dx
        shl edx, 8
        shr edi, 8
        xor edi, esi
        movzx esi, dil
        xor dx, word[r14 + 2*rsi]
flac_library_LBB35_37:
        mov ebx, ecx
        xor ebx, edx
        shl edx, 8
        movzx esi, bh
        xor dx, word[r14 + 2*rsi]
        mov rbx, 1152921504606846976
flac_library_LBB35_38:
        movzx esi, dx
        shl edx, 8
        shr esi, 8
        xor ecx, esi
        movzx ecx, cl
        xor dx, word[r14 + 2*rcx]
flac_library_LBB35_39:
        mov word[r15 + 4152], dx
        and dword[r15 + 4168], 0
flac_library_LBB35_40:
        lea ecx, [rax + 1]
        mov dword[r15 + 40], ecx
        mov rax, qword[r15 + 8*rax + 48]
        bswap rax
        mov qword[r15 + 4160], rax
        mov edx, r12d
flac_library_LBB35_43:
        mov ecx, r12d
        shl rax, cl
flac_library_LBB35_21:
        mov r12, qword[rbp - 72]
        mov qword[r15 + 4144], rax
        mov dword[r15 + 44], edx
        mov eax, dword[rbp - 60]
        inc eax
        jmp flac_library_LBB35_12
flac_library_LBB35_72:
        mov byte[rbp - 42], 0
        mov rdi, r15
        push 5
        pop rsi
        lea rdx, [rbp - 42]
        call drflac__read_uint8
        test eax, eax
        je flac_library_LBB35_7
        movzx eax, byte[rbp - 42]
        imul r12d, eax
        mov rdi, r15
        mov rsi, r12
        call drflac__seek_bits
        test eax, eax
        je flac_library_LBB35_7
flac_library_LBB35_74:
        mov eax, dword[rbp - 48]
        cmp eax, 1
        je flac_library_LBB35_75
        dec eax
        mov dword[rbp - 48], eax
        mov eax, dword[rbp - 52]
        mov r12d, eax
        jmp flac_library_LBB35_5
flac_library_LBB35_7:
        xor ebx, ebx
flac_library_LBB35_76:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
flac_library_LBB35_75:
        push 1
        pop rbx
        jmp flac_library_LBB35_76
        align 4
flac_library_LCPI36_0:
        dd 0x3e000000
flac_library_LCPI36_1:
        dd 0x3f19999a
flac_library_LCPI36_2:
        dd 0x5f000000
drflac__seek_to_pcm_frame__binary_search_internal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, rcx
        mov rbx, rdi
        movzx eax, word[rdi + 54]
        lea ecx, [rax + rax]
        test eax, eax
        mov eax, 4096
        cmovne rax, rcx
        mov qword[rbp - 64], rax
        mov r14, rsi
        mov rax, rsi
        sub rax, qword[rdi + 232]
        movzx ecx, byte[rdi + 52]
        movzx esi, byte[rdi + 53]
        imul rsi, rcx
        imul rsi, rax
        cvtsi2ss xmm0, rsi
        mulss xmm0, dword[flac_library_LCPI36_0]
        mulss xmm0, dword[flac_library_LCPI36_1]
        mov rax, qword[rdi + 56]
        cvttss2si rcx, xmm0
        mov rdi, rcx
        subss xmm0, dword[flac_library_LCPI36_2]
        cvttss2si rsi, xmm0
        sar rdi, 63
        and rsi, rdi
        or rsi, rcx
        add rsi, rdx
        cmp rsi, r15
        cmovae rsi, r15
        mov qword[rbp - 48], rdx
        mov rcx, rdx
flac_library_LBB36_1:
        mov r13, rax
        mov r12, rcx
flac_library_LBB36_2:
        mov rdi, rbx
        mov rdx, r12
        mov rcx, r15
        lea r8, [rbp - 56]
        call drflac__seek_to_approximate_flac_frame_to_byte
        test eax, eax
        je flac_library_LBB36_15
        mov rax, qword[rbx + 72]
        test rax, rax
        jne flac_library_LBB36_5
        mov ecx, dword[rbx + 80]
        movzx eax, word[rbx + 54]
        imul rax, rcx
flac_library_LBB36_5:
        cmp r13, rax
        movss xmm2, dword[flac_library_LCPI36_0]
        je flac_library_LBB36_6
        movzx ecx, word[rbx + 88]
        add rcx, rax
        sub rcx, 1
        mov edx, 0
        cmovb rcx, rdx
        cmp r14, rax
        jb flac_library_LBB36_11
        cmp rcx, r14
        jae flac_library_LBB36_7
flac_library_LBB36_11:
        mov rdx, r14
        mov rcx, qword[rbp - 56]
        sub rdx, rax
        jae flac_library_LBB36_13
        cmp r12, rcx
        cmovae r12, rcx
        mov rsi, rcx
        sub rsi, r12
        shr rsi, 1
        add rsi, r12
        cmp rsi, r12
        cmovbe rsi, r12
        mov r15, rcx
        mov r13, rax
        jmp flac_library_LBB36_2
flac_library_LBB36_13:
        movzx edi, byte[rbx + 52]
        movzx esi, byte[rbx + 53]
        imul rsi, rdi
        mov rdi, rsi
        imul rdi, rax
        cvtsi2ss xmm0, rdi
        mulss xmm0, xmm2
        cmp rdx, qword[rbp - 64]
        jb flac_library_LBB36_7
        mov rdi, rcx
        sub rdi, qword[rbx + 240]
        cvtsi2ss xmm1, rdi
        divss xmm1, xmm0
        cmp r15, rcx
        cmovbe r15, rcx
        imul rsi, rdx
        cvtsi2ss xmm0, rsi
        mulss xmm0, xmm2
        mulss xmm0, xmm1
        cvttss2si rdx, xmm0
        mov rdi, rdx
        sar rdi, 63
        subss xmm0, dword[flac_library_LCPI36_2]
        cvttss2si rsi, xmm0
        and rsi, rdi
        or rsi, rdx
        add rsi, rcx
        cmp rsi, r15
        cmovae rsi, r15
        mov rdx, qword[rbp - 48]
        cmp rdx, rcx
        cmovbe rdx, rcx
        mov qword[rbp - 48], rdx
        jmp flac_library_LBB36_1
flac_library_LBB36_6:
        lea r8, [rbp - 56]
        mov rdi, rbx
        mov rdx, qword[rbp - 48]
        mov rsi, rdx
        mov rcx, r15
        call drflac__seek_to_approximate_flac_frame_to_byte
        test eax, eax
        je flac_library_LBB36_15
flac_library_LBB36_7:
        sub r14, qword[rbx + 232]
        mov rdi, rbx
        mov rsi, r14
        call drflac__decode_flac_frame_and_seek_forward_by_pcm_frames
        test eax, eax
        je flac_library_LBB36_15
        push 1
        pop rax
        jmp flac_library_LBB36_16
flac_library_LBB36_15:
        mov rdi, rbx
        call drflac__seek_to_first_frame
        xor eax, eax
flac_library_LBB36_16:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__seek_to_approximate_flac_frame_to_byte:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12, rcx
        mov r13, rdx
        mov r15, rsi
        mov rax, qword[rdi + 240]
        mov qword[rbp - 48], r8
        mov qword[r8], rax
        lea rbx, [rdi + 304]
        mov r14, rdi
        lea rax, [rdi + 72]
        mov qword[rbp - 56], rax
flac_library_LBB37_1:
        mov rdi, rbx
        mov rsi, r15
        call drflac__seek_to_byte
        test eax, eax
        je flac_library_LBB37_2
        mov edx, 160
        mov rdi, qword[rbp - 56]
        xor esi, esi
        call memset
        mov rdi, r14
        call drflac__read_and_decode_next_flac_frame
        test eax, eax
        jne flac_library_LBB37_6
        jmp flac_library_LBB37_5
flac_library_LBB37_2:
        test r15, r15
        je flac_library_LBB37_3
flac_library_LBB37_5:
        sub r12, r13
        shr r12, 1
        add r12, r13
        mov r15, r12
        jmp flac_library_LBB37_1
flac_library_LBB37_6:
        mov rax, qword[r14 + 72]
        test rax, rax
        jne flac_library_LBB37_8
        mov ecx, dword[r14 + 80]
        movzx eax, word[r14 + 54]
        imul rax, rcx
flac_library_LBB37_8:
        mov qword[r14 + 232], rax
        mov rax, qword[rbp - 48]
        mov qword[rax], r15
        push 1
        pop rax
        jmp flac_library_LBB37_9
flac_library_LBB37_3:
        mov rdi, r14
        call drflac__seek_to_first_frame
        xor eax, eax
flac_library_LBB37_9:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drflac__decode_flac_frame_and_seek_forward_by_pcm_frames:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        call drflac__seek_forward_by_pcm_frames
        xor ecx, ecx
        cmp rax, rbx
        sete cl
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
flac_library_L__const_drflac__get_channel_count_from_channel_assignment_lookup:
        db 1,2,3,4,5,6,7,8,2,2,2
        align 16
drflac__crc32_table:
        dd 0
        dd 79764919
        dd 159529838
        dd 222504665
        dd 319059676
        dd 398814059
        dd 445009330
        dd 507990021
        dd 638119352
        dd 583659535
        dd 797628118
        dd 726387553
        dd 890018660
        dd 835552979
        dd 1015980042
        dd 944750013
        dd 1276238704
        dd 1221641927
        dd 1167319070
        dd 1095957929
        dd 1595256236
        dd 1540665371
        dd 1452775106
        dd 1381403509
        dd 1780037320
        dd 1859660671
        dd 1671105958
        dd 1733955601
        dd 2031960084
        dd 2111593891
        dd 1889500026
        dd 1952343757
        dd 2552477408
        dd 2632100695
        dd 2443283854
        dd 2506133561
        dd 2334638140
        dd 2414271883
        dd 2191915858
        dd 2254759653
        dd 3190512472
        dd 3135915759
        dd 3081330742
        dd 3009969537
        dd 2905550212
        dd 2850959411
        dd 2762807018
        dd 2691435357
        dd 3560074640
        dd 3505614887
        dd 3719321342
        dd 3648080713
        dd 3342211916
        dd 3287746299
        dd 3467911202
        dd 3396681109
        dd 4063920168
        dd 4143685023
        dd 4223187782
        dd 4286162673
        dd 3779000052
        dd 3858754371
        dd 3904687514
        dd 3967668269
        dd 881225847
        dd 809987520
        dd 1023691545
        dd 969234094
        dd 662832811
        dd 591600412
        dd 771767749
        dd 717299826
        dd 311336399
        dd 374308984
        dd 453813921
        dd 533576470
        dd 25881363
        dd 88864420
        dd 134795389
        dd 214552010
        dd 2023205639
        dd 2086057648
        dd 1897238633
        dd 1976864222
        dd 1804852699
        dd 1867694188
        dd 1645340341
        dd 1724971778
        dd 1587496639
        dd 1516133128
        dd 1461550545
        dd 1406951526
        dd 1302016099
        dd 1230646740
        dd 1142491917
        dd 1087903418
        dd 2896545431
        dd 2825181984
        dd 2770861561
        dd 2716262478
        dd 3215044683
        dd 3143675388
        dd 3055782693
        dd 3001194130
        dd 2326604591
        dd 2389456536
        dd 2200899649
        dd 2280525302
        dd 2578013683
        dd 2640855108
        dd 2418763421
        dd 2498394922
        dd 3769900519
        dd 3832873040
        dd 3912640137
        dd 3992402750
        dd 4088425275
        dd 4151408268
        dd 4197601365
        dd 4277358050
        dd 3334271071
        dd 3263032808
        dd 3476998961
        dd 3422541446
        dd 3585640067
        dd 3514407732
        dd 3694837229
        dd 3640369242
        dd 1762451694
        dd 1842216281
        dd 1619975040
        dd 1682949687
        dd 2047383090
        dd 2127137669
        dd 1938468188
        dd 2001449195
        dd 1325665622
        dd 1271206113
        dd 1183200824
        dd 1111960463
        dd 1543535498
        dd 1489069629
        dd 1434599652
        dd 1363369299
        dd 622672798
        dd 568075817
        dd 748617968
        dd 677256519
        dd 907627842
        dd 853037301
        dd 1067152940
        dd 995781531
        dd 51762726
        dd 131386257
        dd 177728840
        dd 240578815
        dd 269590778
        dd 349224269
        dd 429104020
        dd 491947555
        dd 4046411278
        dd 4126034873
        dd 4172115296
        dd 4234965207
        dd 3794477266
        dd 3874110821
        dd 3953728444
        dd 4016571915
        dd 3609705398
        dd 3555108353
        dd 3735388376
        dd 3664026991
        dd 3290680682
        dd 3236090077
        dd 3449943556
        dd 3378572211
        dd 3174993278
        dd 3120533705
        dd 3032266256
        dd 2961025959
        dd 2923101090
        dd 2868635157
        dd 2813903052
        dd 2742672763
        dd 2604032198
        dd 2683796849
        dd 2461293480
        dd 2524268063
        dd 2284983834
        dd 2364738477
        dd 2175806836
        dd 2238787779
        dd 1569362073
        dd 1498123566
        dd 1409854455
        dd 1355396672
        dd 1317987909
        dd 1246755826
        dd 1192025387
        dd 1137557660
        dd 2072149281
        dd 2135122070
        dd 1912620623
        dd 1992383480
        dd 1753615357
        dd 1816598090
        dd 1627664531
        dd 1707420964
        dd 295390185
        dd 358241886
        dd 404320391
        dd 483945776
        dd 43990325
        dd 106832002
        dd 186451547
        dd 266083308
        dd 932423249
        dd 861060070
        dd 1041341759
        dd 986742920
        dd 613929101
        dd 542559546
        dd 756411363
        dd 701822548
        dd 3316196985
        dd 3244833742
        dd 3425377559
        dd 3370778784
        dd 3601682597
        dd 3530312978
        dd 3744426955
        dd 3689838204
        dd 3819031489
        dd 3881883254
        dd 3928223919
        dd 4007849240
        dd 4037393693
        dd 4100235434
        dd 4180117107
        dd 4259748804
        dd 2310601993
        dd 2373574846
        dd 2151335527
        dd 2231098320
        dd 2596047829
        dd 2659030626
        dd 2470359227
        dd 2550115596
        dd 2947551409
        dd 2876312838
        dd 2788305887
        dd 2733848168
        dd 3165939309
        dd 3094707162
        dd 3040238851
        dd 2985771188
        align 16
drflac__crc16_table:
        dw 0
        dw 32773
        dw 32783
        dw 10
        dw 32795
        dw 30
        dw 20
        dw 32785
        dw 32819
        dw 54
        dw 60
        dw 32825
        dw 40
        dw 32813
        dw 32807
        dw 34
        dw 32867
        dw 102
        dw 108
        dw 32873
        dw 120
        dw 32893
        dw 32887
        dw 114
        dw 80
        dw 32853
        dw 32863
        dw 90
        dw 32843
        dw 78
        dw 68
        dw 32833
        dw 32963
        dw 198
        dw 204
        dw 32969
        dw 216
        dw 32989
        dw 32983
        dw 210
        dw 240
        dw 33013
        dw 33023
        dw 250
        dw 33003
        dw 238
        dw 228
        dw 32993
        dw 160
        dw 32933
        dw 32943
        dw 170
        dw 32955
        dw 190
        dw 180
        dw 32945
        dw 32915
        dw 150
        dw 156
        dw 32921
        dw 136
        dw 32909
        dw 32903
        dw 130
        dw 33155
        dw 390
        dw 396
        dw 33161
        dw 408
        dw 33181
        dw 33175
        dw 402
        dw 432
        dw 33205
        dw 33215
        dw 442
        dw 33195
        dw 430
        dw 420
        dw 33185
        dw 480
        dw 33253
        dw 33263
        dw 490
        dw 33275
        dw 510
        dw 500
        dw 33265
        dw 33235
        dw 470
        dw 476
        dw 33241
        dw 456
        dw 33229
        dw 33223
        dw 450
        dw 320
        dw 33093
        dw 33103
        dw 330
        dw 33115
        dw 350
        dw 340
        dw 33105
        dw 33139
        dw 374
        dw 380
        dw 33145
        dw 360
        dw 33133
        dw 33127
        dw 354
        dw 33059
        dw 294
        dw 300
        dw 33065
        dw 312
        dw 33085
        dw 33079
        dw 306
        dw 272
        dw 33045
        dw 33055
        dw 282
        dw 33035
        dw 270
        dw 260
        dw 33025
        dw 33539
        dw 774
        dw 780
        dw 33545
        dw 792
        dw 33565
        dw 33559
        dw 786
        dw 816
        dw 33589
        dw 33599
        dw 826
        dw 33579
        dw 814
        dw 804
        dw 33569
        dw 864
        dw 33637
        dw 33647
        dw 874
        dw 33659
        dw 894
        dw 884
        dw 33649
        dw 33619
        dw 854
        dw 860
        dw 33625
        dw 840
        dw 33613
        dw 33607
        dw 834
        dw 960
        dw 33733
        dw 33743
        dw 970
        dw 33755
        dw 990
        dw 980
        dw 33745
        dw 33779
        dw 1014
        dw 1020
        dw 33785
        dw 1000
        dw 33773
        dw 33767
        dw 994
        dw 33699
        dw 934
        dw 940
        dw 33705
        dw 952
        dw 33725
        dw 33719
        dw 946
        dw 912
        dw 33685
        dw 33695
        dw 922
        dw 33675
        dw 910
        dw 900
        dw 33665
        dw 640
        dw 33413
        dw 33423
        dw 650
        dw 33435
        dw 670
        dw 660
        dw 33425
        dw 33459
        dw 694
        dw 700
        dw 33465
        dw 680
        dw 33453
        dw 33447
        dw 674
        dw 33507
        dw 742
        dw 748
        dw 33513
        dw 760
        dw 33533
        dw 33527
        dw 754
        dw 720
        dw 33493
        dw 33503
        dw 730
        dw 33483
        dw 718
        dw 708
        dw 33473
        dw 33347
        dw 582
        dw 588
        dw 33353
        dw 600
        dw 33373
        dw 33367
        dw 594
        dw 624
        dw 33397
        dw 33407
        dw 634
        dw 33387
        dw 622
        dw 612
        dw 33377
        dw 544
        dw 33317
        dw 33327
        dw 554
        dw 33339
        dw 574
        dw 564
        dw 33329
        dw 33299
        dw 534
        dw 540
        dw 33305
        dw 520
        dw 33293
        dw 33287
        dw 514
        align 16
drflac__clz_software.clz_table_4:
        dd 0
        dd 4
        dd 3
        dd 3
        dd 2
        dd 2
        dd 2
        dd 2
        dd 1
        dd 1
        dd 1
        dd 1
        dd 1
        dd 1
        dd 1
        dd 1
        align 16
drflac__decode_samples__fixed.lpcCoefficientsTable:
        db 16 dup 0
        dd 1
        dd 0
        dd 0
        dd 0
        dd 2
        dd 4294967295
        dd 0
        dd 0
        dd 3
        dd 4294967293
        dd 1
        dd 0
        dd 4
        dd 4294967290
        dd 4
        dd 4294967295
        align 4
flac_library_L__const_drflac__decode_samples_with_residual__rice__scalar_zeroorder_t:
        dd 0
        dd 4294967295
        align 16
flac_library_L__const_drflac__read_next_flac_frame_header_sampleRateTable:
        dd 0
        dd 88200
        dd 176400
        dd 192000
        dd 8000
        dd 16000
        dd 22050
        dd 24000
        dd 32000
        dd 44100
        dd 48000
        dd 96000
flac_library_L__const_drflac__read_next_flac_frame_header_bitsPerSampleTable:
        db 0,8,12,255,16,20,24,255
        align 16
drflac__crc8_table:
        db 0,7,14,9,28,27,18,21,56,63,54,49,36,35,42,45,112,119,126,121,108,107,98,101,72,79,70,65,84,83,90,93,224,231,238,233,252,251,242,245,216,223,214,209,196,195,202,205,144,151,158,153,140,139,130,133,168,175,166,161,180,179,186,189,199,192,201,206,219,220,213,210,255,248,241,246,227,228,237,234,183,176,185,190,171,172,165,162,143,136,129,134,147,148,157,154,39,32,41,46,59,60,53,50,31,24,17,22,3,4,13,10,87,80,89,94,75,76,69,66,111,104,97,102,115,116,125,122,137,142,135,128,149,146,155,156,177,182,191,184,173,170,163,164,249,254,247,240,229,226,235,236,193,198,207,200,221,218,211,212,105,110,103,96,117,114,123,124,81,86,95,88,77,74,67,68,25,30,23,16,5,2,11,12,33,38,47,40,61,58,51,52,78,73,64,71,82,85,92,91,118,113,120,127,106,109,100,99,62,57,48,55,34,37,44,43,6,1,8,15,26,29,20,19,174,169,160,167,178,181,188,187,150,145,152,159,138,141,132,131,222,217,208,215,194,197,204,203,230,225,232,239,250,253,244,243
virtual at image_end

assert $ - image_end <= 4096
end virtual
