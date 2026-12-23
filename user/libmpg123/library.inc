; Generated native x86-64 assembly.
mpg123_init:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
mpg123_exit:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
mpg123_new:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je mpg_LBB2_5
        cmp byte[rdi], 0
        je mpg_LBB2_5
        xor eax, eax
        test rsi, rsi
        je mpg_LBB2_13
        push 9
        jmp mpg_LBB2_4
mpg_LBB2_5:
        push 1
        pop rax
        mov ecx, eax
        xchg dword[pool+27748], ecx
        test ecx, ecx
        je mpg_LBB2_9
        xchg dword[pool+55500], eax
        test eax, eax
        je mpg_LBB2_10
        xor eax, eax
        test rsi, rsi
        je mpg_LBB2_13
        push 7
mpg_LBB2_4:
        pop rcx
        jmp mpg_LBB2_12
mpg_LBB2_9:
        lea rax, [pool]
        jmp mpg_LBB2_11
mpg_LBB2_10:
        lea rax, [pool+27752]
mpg_LBB2_11:
        and qword[rax + 27740], 0
        or qword[rax + 27712], -1
        xor ecx, ecx
        test rsi, rsi
        je mpg_LBB2_13
mpg_LBB2_12:
        mov dword[rsi], ecx
mpg_LBB2_13:
        pop rbp
        ret
mpg123_delete:
        test rdi, rdi
        je mpg_LBB3_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call mpg123_close
        mov dword[rbx + 27748], 0
        add rsp, 8
        pop rbx
        pop rbp
mpg_LBB3_2:
        ret
mpg123_close:
        test rdi, rdi
        je mpg_LBB4_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rsi, qword[rdi + 27712]
        test rsi, rsi
        js mpg_LBB4_4
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
mpg_LBB4_4:
        or qword[rbx + 27712], -1
        and dword[rbx + 27744], 0
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
mpg_LBB4_1:
        push -1
        pop rax
        ret
mpg123_open_feed:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je mpg_LBB5_1
        mov rbx, rdi
        call mpg123_close
        xor r14d, r14d
        mov edx, 27748
        mov rdi, rbx
        xor esi, esi
        call memset
        or qword[rbx + 27728], -1
        or qword[rbx + 27712], -1
        mov rdi, rbx
        call mp3dec_init
        mov dword[rbx + 27744], 1
        jmp mpg_LBB5_3
mpg_LBB5_1:
        push -1
        pop r14
mpg_LBB5_3:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
mpg123_open:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        test rdi, rdi
        setne al
        test rsi, rsi
        setne cl
        push -1
        pop r12
        test al, cl
        je mpg_LBB6_1
        mov r14, rsi
        mov rdi, rbx
        call mpg123_open_feed
        xor r15d, r15d
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbx + 27712], rax
        test rax, rax
        jns mpg_LBB6_6
        and dword[rbx + 27744], 0
        jmp mpg_LBB6_4
mpg_LBB6_1:
        test rbx, rbx
        je mpg_LBB6_5
mpg_LBB6_4:
        mov dword[rbx + 27740], 22
mpg_LBB6_5:
        mov r15d, r12d
mpg_LBB6_6:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
mpg123_feed:
        push -1
        pop rax
        test rdi, rdi
        je mpg_LBB7_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[rdi + 27744], 0
        je mpg_LBB7_2
        mov r14, rdx
        mov r15, rsi
        cmp qword[rbx + 27712], 0
        setns cl
        test rdx, rdx
        setne dl
        test rsi, rsi
        sete sil
        or sil, cl
        test dl, sil
        jne mpg_LBB7_5
        mov rdx, qword[rbx + 27664]
        mov rcx, qword[rbx + 27672]
        sub rdx, rcx
        add rdx, 16384
        cmp r14, rdx
        ja mpg_LBB7_5
        mov eax, 16384
        sub rax, rcx
        cmp r14, rax
        jbe mpg_LBB7_8
        mov rdi, rbx
        call compact
        mov rcx, qword[rbx + 27672]
        jmp mpg_LBB7_9
mpg_LBB7_2:
        mov dword[rbx + 27740], 10
        jmp mpg_LBB7_11
mpg_LBB7_5:
        mov dword[rbx + 27740], 6
        jmp mpg_LBB7_11
mpg_LBB7_8:
        test r14, r14
        je mpg_LBB7_10
mpg_LBB7_9:
        lea rdi, [rbx + rcx]
        add rdi, 6668
        mov rsi, r15
        mov rdx, r14
        call memcpy
        mov rcx, qword[rbx + 27672]
mpg_LBB7_10:
        add rcx, r14
        mov qword[rbx + 27672], rcx
        xor eax, eax
mpg_LBB7_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
mpg_LBB7_12:
        ret
compact:
        mov rcx, qword[rdi + 27664]
        mov rax, qword[rdi + 27672]
        sub rax, rcx
        test rcx, rcx
        je mpg_LBB8_5
        push rbp
        mov rbp, rsp
        lea rcx, [rdi + 6668]
        mov rdx, rax
mpg_LBB8_2:
        sub rdx, 1
        jb mpg_LBB8_4
        mov rsi, qword[rdi + 27664]
        mov sil, byte[rcx + rsi]
        mov byte[rcx], sil
        inc rcx
        jmp mpg_LBB8_2
mpg_LBB8_4:
        pop rbp
mpg_LBB8_5:
        and qword[rdi + 27664], 0
        mov qword[rdi + 27672], rax
        ret
mpg123_getformat:
        push -1
        pop rax
        test rdi, rdi
        je mpg_LBB9_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, rdi
        cmp dword[rdi + 27744], 0
        je mpg_LBB9_2
        mov rbx, rcx
        mov r14, rdx
        mov r12, rsi
        cmp qword[r15 + 27704], 0
        jne mpg_LBB9_5
        mov rdi, r15
        call next_frame
        cmp eax, -11
        jne mpg_LBB9_11
mpg_LBB9_5:
        test r12, r12
        je mpg_LBB9_7
        mov rax, qword[r15 + 27704]
        mov qword[r12], rax
mpg_LBB9_7:
        test r14, r14
        je mpg_LBB9_9
        mov eax, dword[r15 + 27736]
        mov dword[r14], eax
mpg_LBB9_9:
        xor eax, eax
        test rbx, rbx
        je mpg_LBB9_11
        mov dword[rbx], 208
        jmp mpg_LBB9_11
mpg_LBB9_2:
        mov dword[r15 + 27740], 10
mpg_LBB9_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
mpg_LBB9_12:
        ret
next_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        push -1
        pop r14
        test rdi, rdi
        je mpg_LBB10_27
        mov rbx, rdi
        cmp dword[rdi + 27744], 0
        je mpg_LBB10_20
        mov rax, qword[rbx + 27680]
        xor r14d, r14d
        cmp rax, qword[rbx + 27688]
        jb mpg_LBB10_27
        lea r12, [rbx + 6668]
        lea r15, [rbx + 23052]
        push -10
        pop r14
mpg_LBB10_4:
        mov rsi, qword[rbx + 27664]
mpg_LBB10_5:
        mov rdi, qword[rbx + 27672]
        sub rdi, rsi
        cmp rdi, 4
        jb mpg_LBB10_16
        cmp byte[r12 + rsi], -1
        je mpg_LBB10_8
mpg_LBB10_7:
        inc rsi
        mov qword[rbx + 27664], rsi
        jmp mpg_LBB10_5
mpg_LBB10_8:
        movzx eax, byte[r12 + rsi + 1]
        mov ecx, eax
        and ecx, -26
        cmp ecx, 226
        jne mpg_LBB10_7
        shr eax, 3
        and eax, 3
        cmp eax, 1
        je mpg_LBB10_7
        movzx r8d, byte[r12 + rsi + 2]
        cmp r8b, 16
        jb mpg_LBB10_7
        mov edx, r8d
        shr edx, 4
        cmp edx, 15
        je mpg_LBB10_7
        mov ecx, r8d
        shr ecx, 2
        and ecx, 3
        cmp ecx, 3
        je mpg_LBB10_7
        lea r9, [next_frame.rates]
        mov r9d, dword[r9 + 4*rcx]
        cmp eax, 2
        sete cl
        mov r10b, 2
        sub r10b, cl
        xor r11d, r11d
        cmp eax, 3
        sete r11b
        mov r13d, 72000
        mov eax, 144000
        cmove r13d, eax
        movzx ecx, r10b
        mov eax, 0
        cmove ecx, eax
        sar r9d, cl
        imul rax, r11, 30
        lea rcx, [next_frame.kbps]
        add rax, rcx
        movzx eax, word[rax + 2*rdx]
        imul eax, r13d
        cdq
        idiv r9d
        bt r8d, 1
        adc eax, 0
        movsxd r13, eax
        cmp rdi, r13
        jb mpg_LBB10_16
        add rsi, r12
        xorps xmm0, xmm0
        movaps dqword[rbp - 64], xmm0
        and qword[rbp - 48], 0
        mov rdi, rbx
        mov edx, r13d
        mov rcx, r15
        lea r8, [rbp - 64]
        call mp3dec_decode_frame
        add r13, qword[rbx + 27664]
        mov qword[rbx + 27664], r13
        test eax, eax
        jg mpg_LBB10_21
        mov rsi, r13
        jmp mpg_LBB10_5
mpg_LBB10_16:
        cmp qword[rbx + 27712], 0
        js mpg_LBB10_27
        mov rdi, rbx
        call compact
        mov rax, qword[rbx + 27672]
        mov rsi, qword[rbx + 27712]
        lea rdx, [r12 + rax]
        mov ecx, 16384
        sub rcx, rax
        push 5
        pop rdi
        xor r8d, r8d
        call native_call
        test rax, rax
        js mpg_LBB10_24
        je mpg_LBB10_25
        add qword[rbx + 27672], rax
        jmp mpg_LBB10_4
mpg_LBB10_20:
        mov dword[rbx + 27740], 10
        jmp mpg_LBB10_27
mpg_LBB10_21:
        inc qword[rbx + 27696]
        mov ecx, eax
        add qword[rbx + 27720], rcx
        mov ecx, dword[rbp - 56]
        imul eax, ecx
        cdqe
        add rax, rax
        mov qword[rbx + 27688], rax
        and qword[rbx + 27680], 0
        movsxd rax, dword[rbp - 52]
        cmp qword[rbx + 27704], rax
        jne mpg_LBB10_23
        xor r14d, r14d
        cmp ecx, dword[rbx + 27736]
        je mpg_LBB10_27
mpg_LBB10_23:
        mov qword[rbx + 27704], rax
        mov dword[rbx + 27736], ecx
        push -11
        jmp mpg_LBB10_26
mpg_LBB10_24:
        mov dword[rbx + 27740], 18
        push -1
        jmp mpg_LBB10_26
mpg_LBB10_25:
        mov rax, qword[rbx + 27720]
        mov qword[rbx + 27728], rax
        push -12
mpg_LBB10_26:
        pop r14
mpg_LBB10_27:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mpg123_decode_frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rcx
        mov r15, rdx
        mov r12, rsi
        mov rbx, rdi
        test rcx, rcx
        je mpg_LBB11_2
        and qword[r14], 0
mpg_LBB11_2:
        test r15, r15
        je mpg_LBB11_4
        and qword[r15], 0
mpg_LBB11_4:
        mov rdi, rbx
        call next_frame
        test eax, eax
        jne mpg_LBB11_12
        test r12, r12
        je mpg_LBB11_7
        mov rcx, qword[rbx + 27696]
        dec rcx
        mov qword[r12], rcx
mpg_LBB11_7:
        test r15, r15
        je mpg_LBB11_9
        mov rcx, qword[rbx + 27680]
        add rcx, rbx
        add rcx, 23052
        mov qword[r15], rcx
mpg_LBB11_9:
        test r14, r14
        je mpg_LBB11_11
        mov rcx, qword[rbx + 27688]
        sub rcx, qword[rbx + 27680]
        mov qword[r14], rcx
mpg_LBB11_11:
        mov rcx, qword[rbx + 27688]
        mov qword[rbx + 27680], rcx
mpg_LBB11_12:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
mpg123_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, r9
        mov rbx, r8
        mov qword[rbp - 48], rcx
        mov r14, rdi
        test r9, r9
        je mpg_LBB12_2
        and qword[r15], 0
mpg_LBB12_2:
        cmp qword[rbp - 48], 0
        setne al
        test rbx, rbx
        sete cl
        or cl, al
        jne mpg_LBB12_5
        push -1
        pop r13
        test r14, r14
        je mpg_LBB12_13
        mov dword[r14 + 27740], 6
        jmp mpg_LBB12_13
mpg_LBB12_5:
        mov rdi, r14
        call mpg123_feed
        test eax, eax
        je mpg_LBB12_7
        push -1
        pop r13
        jmp mpg_LBB12_13
mpg_LBB12_7:
        mov qword[rbp - 56], r15
        lea rax, [r14 + 23052]
        mov qword[rbp - 64], rax
        xor r12d, r12d
mpg_LBB12_8:
        mov rdi, r14
        call next_frame
        mov r13d, eax
        test rbx, rbx
        je mpg_LBB12_11
        test r13d, r13d
        jne mpg_LBB12_11
        mov rsi, qword[r14 + 27680]
        mov rax, qword[r14 + 27688]
        sub rax, rsi
        mov r15, rbx
        sub r15, r12
        cmp rax, r15
        cmovb r15, rax
        mov rax, qword[rbp - 48]
        lea rdi, [rax + r12]
        add rsi, qword[rbp - 64]
        mov rdx, r15
        call memcpy
        add qword[r14 + 27680], r15
        add r12, r15
        cmp r12, rbx
        jb mpg_LBB12_8
mpg_LBB12_11:
        mov rax, qword[rbp - 56]
        test rax, rax
        je mpg_LBB12_13
        mov qword[rax], r12
mpg_LBB12_13:
        mov eax, r13d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mpg123_read:
        push rbp
        mov rbp, rsp
        mov r9, rcx
        mov r8, rdx
        mov rcx, rsi
        xor esi, esi
        xor edx, edx
        pop rbp
        jmp mpg123_decode
mpg123_safe_buffer:
        push rbp
        mov rbp, rsp
        mov eax, 4608
        pop rbp
        ret
mpg123_outblock:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        mov eax, 4608
        cmove rax, rdi
        pop rbp
        ret
mpg123_errcode:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je mpg_LBB16_1
        mov eax, dword[rdi + 27740]
        jmp mpg_LBB16_3
mpg_LBB16_1:
        push 10
        pop rax
mpg_LBB16_3:
        pop rbp
        ret
mpg123_plain_strerror:
        push rbp
        mov rbp, rsp
        cmp edi, 23
        je mpg_LBB17_16
        cmp edi, -11
        je mpg_LBB17_19
        cmp edi, -10
        je mpg_LBB17_18
        test edi, edi
        je mpg_LBB17_4
        cmp edi, 6
        je mpg_LBB17_22
        cmp edi, 7
        je mpg_LBB17_23
        cmp edi, 9
        je mpg_LBB17_21
        cmp edi, 10
        je mpg_LBB17_20
        cmp edi, 18
        je mpg_LBB17_17
        cmp edi, 20
        je mpg_LBB17_15
        cmp edi, 22
        je mpg_LBB17_14
        cmp edi, -12
        jne mpg_LBB17_24
        lea rax, [mpg_L_str_1]
        jmp mpg_LBB17_25
mpg_LBB17_22:
        lea rax, [mpg_L_str_10]
        jmp mpg_LBB17_25
mpg_LBB17_17:
        lea rax, [mpg_L_str_5]
        jmp mpg_LBB17_25
mpg_LBB17_19:
        lea rax, [mpg_L_str_7]
        jmp mpg_LBB17_25
mpg_LBB17_21:
        lea rax, [mpg_L_str_9]
        jmp mpg_LBB17_25
mpg_LBB17_15:
        lea rax, [mpg_L_str_3]
        jmp mpg_LBB17_25
mpg_LBB17_14:
        lea rax, [mpg_L_str_2]
        jmp mpg_LBB17_25
mpg_LBB17_16:
        lea rax, [mpg_L_str_4]
        jmp mpg_LBB17_25
mpg_LBB17_20:
        lea rax, [mpg_L_str_8]
        jmp mpg_LBB17_25
mpg_LBB17_4:
        lea rax, [mpg_L_str]
        jmp mpg_LBB17_25
mpg_LBB17_23:
        lea rax, [mpg_L_str_11]
        jmp mpg_LBB17_25
mpg_LBB17_18:
        lea rax, [mpg_L_str_6]
        jmp mpg_LBB17_25
mpg_LBB17_24:
        lea rax, [mpg_L_str_12]
mpg_LBB17_25:
        pop rbp
        ret
mpg123_strerror:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je mpg_LBB18_1
        mov edi, dword[rdi + 27740]
        jmp mpg_LBB18_3
mpg_LBB18_1:
        push 10
        pop rdi
mpg_LBB18_3:
        pop rbp
        jmp mpg123_plain_strerror
mpg123_tell:
        push rbp
        mov rbp, rsp
        push -1
        pop rcx
        test rdi, rdi
        je mpg_LBB19_5
        cmp dword[rdi + 27744], 0
        je mpg_LBB19_5
        movsxd rsi, dword[rdi + 27736]
        test rsi, rsi
        je mpg_LBB19_3
        add rsi, rsi
        mov rax, qword[rdi + 27680]
        mov rcx, qword[rdi + 27720]
        mov rdx, qword[rdi + 27688]
        add rdx, rsi
        not rax
        add rax, rdx
        xor edx, edx
        div rsi
        sub rcx, rax
        jmp mpg_LBB19_5
mpg_LBB19_3:
        xor ecx, ecx
mpg_LBB19_5:
        mov rax, rcx
        pop rbp
        ret
mpg123_seek:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push -1
        pop rbx
        test rdi, rdi
        je mpg_LBB20_25
        mov r14, rdi
        cmp dword[rdi + 27744], 0
        je mpg_LBB20_3
        cmp qword[r14 + 27712], 0
        js mpg_LBB20_3
        mov r12, rsi
        test edx, edx
        je mpg_LBB20_5
        cmp edx, 2
        je mpg_LBB20_9
        cmp edx, 1
        jne mpg_LBB20_26
        mov rdi, r14
        call mpg123_tell
        mov r15, rax
        jmp mpg_LBB20_10
mpg_LBB20_9:
        mov rdi, r14
        call mpg123_length
        mov r15, rax
        test rax, rax
        jns mpg_LBB20_10
        jmp mpg_LBB20_25
mpg_LBB20_5:
        mov r15d, edx
mpg_LBB20_10:
        add r15, r12
        seto al
        not al
        setns cl
        test al, cl
        jne mpg_LBB20_11
mpg_LBB20_3:
        mov dword[r14 + 27740], 23
mpg_LBB20_25:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
mpg_LBB20_11:
        mov r12, qword[r14 + 27720]
        movsxd rcx, dword[r14 + 27736]
        test rcx, rcx
        je mpg_LBB20_12
        mov rax, qword[r14 + 27688]
        add rcx, rcx
        xor edx, edx
        div rcx
        jmp mpg_LBB20_14
mpg_LBB20_26:
        mov dword[r14 + 27740], 20
        jmp mpg_LBB20_25
mpg_LBB20_12:
        xor eax, eax
mpg_LBB20_14:
        mov rcx, r12
        sub rcx, rax
        cmp r15, rcx
        jge mpg_LBB20_18
        mov rsi, qword[r14 + 27712]
        push 7
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je mpg_LBB20_17
        mov dword[r14 + 27740], 18
        jmp mpg_LBB20_25
mpg_LBB20_17:
        xor r12d, r12d
        mov edx, 6668
        mov rdi, r14
        xor esi, esi
        call memset
        mov rdi, r14
        call mp3dec_init
        xorps xmm0, xmm0
        movups dqword[r14 + 27688], xmm0
        movups dqword[r14 + 27664], xmm0
        and dword[r14 + 27736], 0
        and qword[r14 + 27704], 0
        and qword[r14 + 27720], 0
mpg_LBB20_18:
        mov rax, r15
        mov rcx, qword[r14 + 27688]
        sub rax, r12
        jle mpg_LBB20_24
        mov qword[r14 + 27680], rcx
        mov rdi, r14
        call next_frame
        cmp eax, -11
        je mpg_LBB20_23
        test eax, eax
        jne mpg_LBB20_21
mpg_LBB20_23:
        mov r12, qword[r14 + 27720]
        jmp mpg_LBB20_18
mpg_LBB20_24:
        movsxd rdx, dword[r14 + 27736]
        imul rax, rdx
        lea rax, [rcx + 2*rax]
        mov qword[r14 + 27680], rax
        mov rbx, r15
        jmp mpg_LBB20_25
mpg_LBB20_21:
        cmp eax, -12
        jne mpg_LBB20_25
        mov rbx, qword[r14 + 27720]
        jmp mpg_LBB20_25
mpg123_length:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push -1
        pop r12
        test rdi, rdi
        je mpg_LBB21_4
        mov rbx, rdi
        cmp dword[rdi + 27744], 0
        je mpg_LBB21_3
        cmp qword[rbx + 27712], 0
        js mpg_LBB21_3
        mov rax, qword[rbx + 27728]
        test rax, rax
        jns mpg_LBB21_22
        mov rdi, rbx
        call mpg123_tell
        mov r15, rax
        movsxd rcx, dword[rbx + 27736]
        test rcx, rcx
        je mpg_LBB21_7
        mov rax, qword[rbx + 27680]
        add rcx, rcx
        xor edx, edx
        div rcx
        mov r14, rdx
        jmp mpg_LBB21_9
mpg_LBB21_3:
        mov dword[rbx + 27740], 23
mpg_LBB21_4:
        mov rax, r12
mpg_LBB21_22:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mpg_LBB21_7:
        xor r14d, r14d
mpg_LBB21_9:
        mov r13, qword[rbx + 27704]
mpg_LBB21_10:
        mov rax, qword[rbx + 27688]
        mov qword[rbx + 27680], rax
        mov rdi, rbx
        call next_frame
        cmp eax, -11
        je mpg_LBB21_10
        test eax, eax
        je mpg_LBB21_10
        cmp eax, -12
        jne mpg_LBB21_4
        mov rdi, rbx
        mov rsi, r15
        xor edx, edx
        call mpg123_seek
        test rax, rax
        js mpg_LBB21_4
        test r14, r14
        je mpg_LBB21_18
        mov rax, qword[rbx + 27680]
        cmp rax, qword[rbx + 27688]
        jne mpg_LBB21_18
        mov rdi, rbx
        call next_frame
        test eax, eax
        je mpg_LBB21_18
        cmp eax, -11
        jne mpg_LBB21_4
mpg_LBB21_18:
        add qword[rbx + 27680], r14
        test r13, r13
        je mpg_LBB21_21
        cmp qword[rbx + 27704], 0
        jne mpg_LBB21_21
        mov rdi, rbx
        call next_frame
        mov ecx, eax
        add ecx, 10
        mov rax, r12
        cmp ecx, -2
        jb mpg_LBB21_22
mpg_LBB21_21:
        mov rax, qword[rbx + 27728]
        jmp mpg_LBB21_22
mpg_L_str:
        db 79,75,0
mpg_L_str_1:
        db 69,110,100,32,111,102,32,102,105,108,101,0
mpg_L_str_2:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,0
mpg_L_str_3:
        db 73,110,118,97,108,105,100,32,115,101,101,107,32,111,114,105,103,105,110,0
mpg_L_str_4:
        db 67,97,110,110,111,116,32,115,101,101,107,32,116,111,32,114,101,113,117,101,115,116,101,100,32,115,97,109,112,108,101,0
mpg_L_str_5:
        db 70,105,108,101,32,114,101,97,100,32,102,97,105,108,101,100,0
mpg_L_str_6:
        db 77,111,114,101,32,105,110,112,117,116,32,114,101,113,117,105,114,101,100,0
mpg_L_str_7:
        db 78,101,119,32,111,117,116,112,117,116,32,102,111,114,109,97,116,0
mpg_L_str_8:
        db 73,110,118,97,108,105,100,32,111,114,32,99,108,111,115,101,100,32,104,97,110,100,108,101,0
mpg_L_str_9:
        db 85,115,101,32,116,104,101,32,100,101,102,97,117,108,116,32,100,101,99,111,100,101,114,0
mpg_L_str_10:
        db 73,110,118,97,108,105,100,32,98,117,102,102,101,114,32,111,114,32,105,110,112,117,116,32,113,117,101,117,101,32,102,117,108,108,0
mpg_L_str_11:
        db 68,101,99,111,100,101,114,32,112,111,111,108,32,101,120,104,97,117,115,116,101,100,0
mpg_L_str_12:
        db 68,101,99,111,100,101,114,32,101,114,114,111,114,0
        align 16
next_frame.kbps:
        dw 0
        dw 8
        dw 16
        dw 24
        dw 32
        dw 40
        dw 48
        dw 56
        dw 64
        dw 80
        dw 96
        dw 112
        dw 128
        dw 144
        dw 160
        dw 0
        dw 32
        dw 40
        dw 48
        dw 56
        dw 64
        dw 80
        dw 96
        dw 112
        dw 128
        dw 160
        dw 192
        dw 224
        dw 256
        dw 320
        align 4
next_frame.rates:
        dd 44100
        dd 48000
        dd 32000
virtual at image_end
        align 16
pool:
        rb 55504
memory_end:
end virtual
