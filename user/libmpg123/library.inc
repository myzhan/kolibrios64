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
        xchg dword[pool+27724], ecx
        test ecx, ecx
        je mpg_LBB2_9
        xchg dword[pool+55452], eax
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
        lea rax, [pool+27728]
mpg_LBB2_11:
        and qword[rax + 27716], 0
        xor ecx, ecx
        test rsi, rsi
        je mpg_LBB2_13
mpg_LBB2_12:
        mov dword[rsi], ecx
mpg_LBB2_13:
        pop rbp
        ret
mpg123_delete:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je mpg_LBB3_2
        mov dword[rdi + 27724], 0
mpg_LBB3_2:
        pop rbp
        ret
mpg123_close:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je mpg_LBB4_1
        and dword[rdi + 27720], 0
        xor eax, eax
        jmp mpg_LBB4_3
mpg_LBB4_1:
        push -1
        pop rax
mpg_LBB4_3:
        pop rbp
        ret
mpg123_open_feed:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je mpg_LBB5_1
        mov r14, rdi
        xor ebx, ebx
        mov edx, 27724
        xor esi, esi
        call memset
        mov rdi, r14
        call mp3dec_init
        mov dword[r14 + 27720], 1
        jmp mpg_LBB5_3
mpg_LBB5_1:
        push -1
        pop rbx
mpg_LBB5_3:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
mpg123_feed:
        push -1
        pop rax
        test rdi, rdi
        je mpg_LBB6_13
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp dword[rdi + 27720], 0
        je mpg_LBB6_2
        mov r14, rdx
        mov rdx, qword[rbx + 27672]
        mov rcx, rdx
        sub rcx, qword[rbx + 27664]
        test rsi, rsi
        sete dil
        test r14, r14
        setne r8b
        and r8b, dil
        mov edi, 16384
        mov r9d, 16384
        sub r9, rcx
        cmp r14, r9
        seta r9b
        or r9b, r8b
        cmp r9b, 1
        jne mpg_LBB6_5
        mov dword[rbx + 27716], 6
        jmp mpg_LBB6_12
mpg_LBB6_2:
        mov dword[rbx + 27716], 10
        jmp mpg_LBB6_12
mpg_LBB6_5:
        sub rdi, rdx
        cmp r14, rdi
        jbe mpg_LBB6_9
        lea rax, [rbx + 6668]
        mov rdx, rcx
mpg_LBB6_7:
        sub rdx, 1
        jb mpg_LBB6_8
        mov rdi, qword[rbx + 27664]
        mov dil, byte[rax + rdi]
        mov byte[rax], dil
        inc rax
        jmp mpg_LBB6_7
mpg_LBB6_8:
        and qword[rbx + 27664], 0
        mov qword[rbx + 27672], rcx
        mov rdx, rcx
mpg_LBB6_9:
        test r14, r14
        je mpg_LBB6_11
        lea rdi, [rbx + rdx]
        add rdi, 6668
        mov rdx, r14
        call memcpy
        mov rdx, qword[rbx + 27672]
mpg_LBB6_11:
        add rdx, r14
        mov qword[rbx + 27672], rdx
        xor eax, eax
mpg_LBB6_12:
        pop rbx
        pop r14
        pop rbp
mpg_LBB6_13:
        ret
mpg123_getformat:
        push -1
        pop rax
        test rdi, rdi
        je mpg_LBB7_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, rdi
        cmp dword[rdi + 27720], 0
        je mpg_LBB7_2
        mov rbx, rcx
        mov r14, rdx
        mov r12, rsi
        cmp qword[r15 + 27704], 0
        jne mpg_LBB7_5
        mov rdi, r15
        call next_frame
        cmp eax, -11
        jne mpg_LBB7_11
mpg_LBB7_5:
        test r12, r12
        je mpg_LBB7_7
        mov rax, qword[r15 + 27704]
        mov qword[r12], rax
mpg_LBB7_7:
        test r14, r14
        je mpg_LBB7_9
        mov eax, dword[r15 + 27712]
        mov dword[r14], eax
mpg_LBB7_9:
        xor eax, eax
        test rbx, rbx
        je mpg_LBB7_11
        mov dword[rbx], 208
        jmp mpg_LBB7_11
mpg_LBB7_2:
        mov dword[r15 + 27716], 10
mpg_LBB7_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
mpg_LBB7_12:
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
        je mpg_LBB8_18
        mov rbx, rdi
        cmp dword[rdi + 27720], 0
        je mpg_LBB8_2
        mov rax, qword[rbx + 27680]
        xor r14d, r14d
        cmp rax, qword[rbx + 27688]
        jb mpg_LBB8_18
        lea r12, [rbx + 6668]
        lea r15, [rbx + 23052]
        mov rsi, qword[rbx + 27664]
        push -10
        pop r14
mpg_LBB8_5:
        mov rdi, qword[rbx + 27672]
        sub rdi, rsi
        cmp rdi, 4
        jb mpg_LBB8_18
        cmp byte[r12 + rsi], -1
        je mpg_LBB8_7
mpg_LBB8_12:
        inc rsi
        mov qword[rbx + 27664], rsi
        jmp mpg_LBB8_5
mpg_LBB8_7:
        movzx eax, byte[r12 + rsi + 1]
        mov ecx, eax
        and ecx, -26
        cmp ecx, 226
        jne mpg_LBB8_12
        shr eax, 3
        and eax, 3
        cmp eax, 1
        je mpg_LBB8_12
        movzx r8d, byte[r12 + rsi + 2]
        cmp r8b, 16
        jb mpg_LBB8_12
        mov edx, r8d
        shr edx, 4
        cmp edx, 15
        je mpg_LBB8_12
        mov ecx, r8d
        shr ecx, 2
        and ecx, 3
        cmp ecx, 3
        je mpg_LBB8_12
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
        jb mpg_LBB8_18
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
        jg mpg_LBB8_15
        mov rsi, r13
        jmp mpg_LBB8_5
mpg_LBB8_2:
        mov dword[rbx + 27716], 10
mpg_LBB8_18:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mpg_LBB8_15:
        inc qword[rbx + 27696]
        mov ecx, dword[rbp - 56]
        imul eax, ecx
        cdqe
        add rax, rax
        mov qword[rbx + 27688], rax
        and qword[rbx + 27680], 0
        movsxd rax, dword[rbp - 52]
        cmp qword[rbx + 27704], rax
        jne mpg_LBB8_17
        xor r14d, r14d
        cmp ecx, dword[rbx + 27712]
        je mpg_LBB8_18
mpg_LBB8_17:
        mov qword[rbx + 27704], rax
        mov dword[rbx + 27712], ecx
        push -11
        pop r14
        jmp mpg_LBB8_18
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
        je mpg_LBB9_2
        and qword[r14], 0
mpg_LBB9_2:
        test r15, r15
        je mpg_LBB9_4
        and qword[r15], 0
mpg_LBB9_4:
        mov rdi, rbx
        call next_frame
        test eax, eax
        jne mpg_LBB9_12
        test r12, r12
        je mpg_LBB9_7
        mov rcx, qword[rbx + 27696]
        dec rcx
        mov qword[r12], rcx
mpg_LBB9_7:
        test r15, r15
        je mpg_LBB9_9
        mov rcx, qword[rbx + 27680]
        add rcx, rbx
        add rcx, 23052
        mov qword[r15], rcx
mpg_LBB9_9:
        test r14, r14
        je mpg_LBB9_11
        mov rcx, qword[rbx + 27688]
        sub rcx, qword[rbx + 27680]
        mov qword[r14], rcx
mpg_LBB9_11:
        mov rcx, qword[rbx + 27688]
        mov qword[rbx + 27680], rcx
mpg_LBB9_12:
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
        je mpg_LBB10_2
        and qword[r15], 0
mpg_LBB10_2:
        cmp qword[rbp - 48], 0
        setne al
        test rbx, rbx
        sete cl
        or cl, al
        jne mpg_LBB10_5
        push -1
        pop r13
        test r14, r14
        je mpg_LBB10_13
        mov dword[r14 + 27716], 6
        jmp mpg_LBB10_13
mpg_LBB10_5:
        mov rdi, r14
        call mpg123_feed
        test eax, eax
        je mpg_LBB10_7
        push -1
        pop r13
        jmp mpg_LBB10_13
mpg_LBB10_7:
        mov qword[rbp - 56], r15
        lea rax, [r14 + 23052]
        mov qword[rbp - 64], rax
        xor r12d, r12d
mpg_LBB10_8:
        mov rdi, r14
        call next_frame
        mov r13d, eax
        test rbx, rbx
        je mpg_LBB10_11
        test r13d, r13d
        jne mpg_LBB10_11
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
        jb mpg_LBB10_8
mpg_LBB10_11:
        mov rax, qword[rbp - 56]
        test rax, rax
        je mpg_LBB10_13
        mov qword[rax], r12
mpg_LBB10_13:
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
        je mpg_LBB14_1
        mov eax, dword[rdi + 27716]
        jmp mpg_LBB14_3
mpg_LBB14_1:
        push 10
        pop rax
mpg_LBB14_3:
        pop rbp
        ret
mpg123_plain_strerror:
        push rbp
        mov rbp, rsp
        cmp edi, -11
        je mpg_LBB15_9
        cmp edi, 10
        je mpg_LBB15_10
        test edi, edi
        je mpg_LBB15_3
        cmp edi, 6
        je mpg_LBB15_12
        cmp edi, 7
        je mpg_LBB15_13
        cmp edi, 9
        je mpg_LBB15_11
        cmp edi, -10
        jne mpg_LBB15_14
        lea rax, [mpg_L_str_1]
        jmp mpg_LBB15_15
mpg_LBB15_12:
        lea rax, [mpg_L_str_5]
        jmp mpg_LBB15_15
mpg_LBB15_11:
        lea rax, [mpg_L_str_4]
        jmp mpg_LBB15_15
mpg_LBB15_13:
        lea rax, [mpg_L_str_6]
        jmp mpg_LBB15_15
mpg_LBB15_9:
        lea rax, [mpg_L_str_2]
        jmp mpg_LBB15_15
mpg_LBB15_14:
        lea rax, [mpg_L_str_7]
        jmp mpg_LBB15_15
mpg_LBB15_3:
        lea rax, [mpg_L_str]
        jmp mpg_LBB15_15
mpg_LBB15_10:
        lea rax, [mpg_L_str_3]
mpg_LBB15_15:
        pop rbp
        ret
mpg123_strerror:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je mpg_LBB16_1
        mov edi, dword[rdi + 27716]
        jmp mpg_LBB16_3
mpg_LBB16_1:
        push 10
        pop rdi
mpg_LBB16_3:
        pop rbp
        jmp mpg123_plain_strerror
mpg_L_str:
        db 79,75,0
mpg_L_str_1:
        db 77,111,114,101,32,105,110,112,117,116,32,114,101,113,117,105,114,101,100,0
mpg_L_str_2:
        db 78,101,119,32,111,117,116,112,117,116,32,102,111,114,109,97,116,0
mpg_L_str_3:
        db 73,110,118,97,108,105,100,32,111,114,32,99,108,111,115,101,100,32,104,97,110,100,108,101,0
mpg_L_str_4:
        db 85,115,101,32,116,104,101,32,100,101,102,97,117,108,116,32,100,101,99,111,100,101,114,0
mpg_L_str_5:
        db 73,110,118,97,108,105,100,32,98,117,102,102,101,114,32,111,114,32,105,110,112,117,116,32,113,117,101,117,101,32,102,117,108,108,0
mpg_L_str_6:
        db 68,101,99,111,100,101,114,32,112,111,111,108,32,101,120,104,97,117,115,116,101,100,0
mpg_L_str_7:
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
        rb 55456
memory_end:
end virtual
