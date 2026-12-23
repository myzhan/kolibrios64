; Generated native x86-64 assembly.
        align 16, 0x90
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov eax, edi
        mov edi, esi
        sar edi, 16
        cmp eax, 12
        jle bomber_LBB0_1
        cmp eax, 47
        je bomber_LBB0_33
        mov r9d, edx
        sar r9d, 16
        cmp eax, 38
        je bomber_LBB0_23
        cmp eax, 13
        jne bomber_LBB0_37
        movzx edx, dx
        xor eax, eax
        test r9d, r9d
        mov r8d, 0
        cmovg r8d, r9d
        cmovns r9d, eax
        add r9d, edx
        lea edx, [r9 + r8]
        mov r10d, 600
        sub r10d, r8d
        cmp edx, 601
        cmovl r10d, r9d
        test r10d, r10d
        jle bomber_LBB0_37
        movzx edx, si
        mov esi, edi
        sar esi, 31
        and esi, edi
        add esi, edx
        test edi, edi
        cmovle edi, eax
        lea r9d, [rsi + rdi]
        mov edx, 800
        sub edx, edi
        cmp r9d, 801
        cmovl edx, esi
        mov ebx, r8d
        mov esi, r10d
        mov r8d, edx
        and r8d, 3
        mov r9d, edx
        and r9d, 2147483644
        imul r10, rbx, 3200
        lea r11, [r10 + 4*rdi]
        lea r10, [frame]
        add r11, r10
        add r11, 12
        imul rbx, rbx, 800
        add rbx, rdi
        jmp bomber_LBB0_16
        align 16, 0x90
bomber_LBB0_21:
        inc rax
        add r11, 3200
        add rbx, 800
        cmp rax, rsi
        je bomber_LBB0_37
bomber_LBB0_16:
        test edx, edx
        jle bomber_LBB0_21
        xor edi, edi
        cmp edx, 4
        jb bomber_LBB0_18
        align 16, 0x90
bomber_LBB0_22:
        mov dword[r11 + 4*rdi - 12], ecx
        mov dword[r11 + 4*rdi - 8], ecx
        mov dword[r11 + 4*rdi - 4], ecx
        mov dword[r11 + 4*rdi], ecx
        add rdi, 4
        cmp r9, rdi
        jne bomber_LBB0_22
bomber_LBB0_18:
        test dl, 3
        je bomber_LBB0_21
        add rdi, rbx
        shl rdi, 2
        xor r14d, r14d
        align 16, 0x90
bomber_LBB0_20:
        lea r15, [rdi + 4*r14]
        mov dword[r10 + r15], ecx
        inc r14
        cmp r8, r14
        jne bomber_LBB0_20
        jmp bomber_LBB0_21
bomber_LBB0_1:
        cmp eax, 4
        je bomber_LBB0_32
        cmp eax, 7
        jne bomber_LBB0_37
        mov edi, edx
        and edi, 65535
        je bomber_LBB0_37
        mov r9d, edx
        shr r9d, 16
        mov eax, ecx
        sar eax, 16
        mov esi, esi
        add r8, rsi
        movsxd r10, eax
        movsx rcx, cx
        mov esi, edi
        mov edi, r9d
        imul r9, rcx, 3200
        lea r10, [r9 + 4*r10]
        lea r9, [frame]
        add r9, r10
        xor r10d, r10d
        mov r11d, 10210810
        jmp bomber_LBB0_5
        align 16, 0x90
bomber_LBB0_10:
        inc r10
        add r9, 3200
        cmp r10, rsi
        je bomber_LBB0_37
bomber_LBB0_5:
        cmp edx, 65536
        jb bomber_LBB0_10
        lea rbx, [r10 + rcx]
        xor r14d, r14d
        jmp bomber_LBB0_7
        align 16, 0x90
bomber_LBB0_9:
        inc r14
        add r8, 3
        cmp rdi, r14
        je bomber_LBB0_10
bomber_LBB0_7:
        cmp rbx, 600
        setae r15b
        lea r12d, [rax + r14]
        cmp r12d, 800
        setae r12b
        or r12b, r15b
        jne bomber_LBB0_9
        movzx r15d, byte[r8 + 2]
        shl r15d, 16
        movzx r12d, word[r8]
        or r12d, r15d
        cmp r12d, 16777215
        cmove r12d, r11d
        mov dword[r9 + 4*r14], r12d
        jmp bomber_LBB0_9
bomber_LBB0_33:
        mov word[rbp - 34], 0
        cmp edx, 10
        jb bomber_LBB0_35
        mov eax, edx
        mov esi, 3435973837
        imul rsi, rax
        shr rsi, 35
        lea eax, [rsi + 48]
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub edx, esi
        or dl, 48
        mov byte[rbp - 34], dl
        jmp bomber_LBB0_36
bomber_LBB0_23:
        movsx edx, dx
        xor eax, eax
        test r9d, r9d
        mov r8d, 0
        cmovg r8d, r9d
        mov r10d, 0
        cmovs r10d, r9d
        sub edx, r9d
        lea r9d, [rdx + r10]
        add edx, r10d
        inc edx
        lea r10d, [r8 + r9]
        inc r10d
        mov r9d, 600
        sub r9d, r8d
        cmp r10d, 601
        cmovl r9d, edx
        test r9d, r9d
        jle bomber_LBB0_37
        movsx edx, si
        mov esi, edi
        sar esi, 31
        and esi, edi
        sub edx, edi
        lea r10d, [rdx + rsi]
        test edi, edi
        lea esi, [rdx + rsi + 1]
        cmovle edi, eax
        add r10d, edi
        inc r10d
        mov edx, 800
        sub edx, edi
        cmp r10d, 801
        cmovl edx, esi
        mov ebx, r8d
        mov esi, r9d
        mov r8d, edx
        and r8d, 3
        mov r9d, edx
        and r9d, 2147483644
        imul r10, rbx, 3200
        lea r11, [r10 + 4*rdi]
        lea r10, [frame]
        add r11, r10
        add r11, 12
        imul rbx, rbx, 800
        add rbx, rdi
        jmp bomber_LBB0_25
        align 16, 0x90
bomber_LBB0_30:
        inc rax
        add r11, 3200
        add rbx, 800
        cmp rax, rsi
        je bomber_LBB0_37
bomber_LBB0_25:
        test edx, edx
        jle bomber_LBB0_30
        xor edi, edi
        cmp edx, 4
        jb bomber_LBB0_27
        align 16, 0x90
bomber_LBB0_31:
        mov dword[r11 + 4*rdi - 12], ecx
        mov dword[r11 + 4*rdi - 8], ecx
        mov dword[r11 + 4*rdi - 4], ecx
        mov dword[r11 + 4*rdi], ecx
        add rdi, 4
        cmp r9, rdi
        jne bomber_LBB0_31
bomber_LBB0_27:
        test dl, 3
        je bomber_LBB0_30
        add rdi, rbx
        shl rdi, 2
        xor r14d, r14d
        align 16, 0x90
bomber_LBB0_29:
        lea r15, [rdi + 4*r14]
        mov dword[r10 + r15], ecx
        inc r14
        cmp r8, r14
        jne bomber_LBB0_29
        jmp bomber_LBB0_30
bomber_LBB0_32:
        movsx esi, si
        mov eax, ecx
        add r8, rax
        mov ecx, edx
        mov rdx, r8
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp text
bomber_LBB0_35:
        or dl, 48
        mov eax, edx
bomber_LBB0_36:
        mov byte[rbp - 35], al
        mov edi, ecx
        shr edi, 16
        movsx esi, cx
        lea rdx, [rbp - 35]
        xor ecx, ecx
        call text
bomber_LBB0_37:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, ecx
        mov r14, rdx
        mov r12d, esi
        mov r15d, edi
        call glyphs
        mov qword[rbp - 56], rax
        movzx esi, byte[r14]
        test sil, sil
        je bomber_LBB1_17
        and ebx, 16777215
        movsxd rax, r12d
        movsxd rdx, r15d
        mov qword[rbp - 80], rax
        imul rax, rax, 3200
        lea rax, [rax + 4*rdx]
        lea rdi, [frame]
        lea r12, [rax + rdi]
        add r12, 20
        jmp bomber_LBB1_2
        align 16, 0x90
bomber_LBB1_16:
        add rdx, 6
        mov r14, qword[rbp - 72]
        movzx esi, byte[r14 + 1]
        inc r14
        mov r12, qword[rbp - 64]
        add r12, 24
        test sil, sil
        je bomber_LBB1_17
bomber_LBB1_2:
        mov qword[rbp - 72], r14
        movzx esi, sil
        lea rdi, [rsi + 8*rsi]
        add rdi, qword[rbp - 56]
        lea eax, [rdx - 799]
        mov dword[rbp - 44], eax
        lea r9d, [rdx - 798]
        lea r10d, [rdx - 797]
        lea r11d, [rdx - 796]
        lea r15d, [rdx - 795]
        mov qword[rbp - 64], r12
        xor r13d, r13d
        jmp bomber_LBB1_3
        align 16, 0x90
bomber_LBB1_15:
        inc r13
        add r12, 3200
        cmp r13, 9
        je bomber_LBB1_16
bomber_LBB1_3:
        cmp rdx, 800
        setae al
        mov rcx, qword[rbp - 80]
        lea r14, [rcx + r13]
        cmp r14, 600
        setae cl
        movzx esi, byte[rdi + r13]
        test sil, 1
        sete r8b
        or cl, al
        or cl, r8b
        jne bomber_LBB1_5
        mov dword[r12 - 20], ebx
        movzx esi, byte[rdi + r13]
bomber_LBB1_5:
        cmp r14, 600
        setae al
        cmp dword[rbp - 44], -800
        setb cl
        test sil, 2
        sete r8b
        or cl, al
        or cl, r8b
        jne bomber_LBB1_7
        mov dword[r12 - 16], ebx
        movzx esi, byte[rdi + r13]
bomber_LBB1_7:
        cmp r14, 600
        setae al
        cmp r9d, -800
        setb cl
        test sil, 4
        sete r8b
        or cl, al
        or cl, r8b
        jne bomber_LBB1_9
        mov dword[r12 - 12], ebx
        movzx esi, byte[rdi + r13]
bomber_LBB1_9:
        cmp r14, 600
        setae al
        cmp r10d, -800
        setb cl
        test sil, 8
        sete r8b
        or cl, al
        or cl, r8b
        jne bomber_LBB1_11
        mov dword[r12 - 8], ebx
        movzx esi, byte[rdi + r13]
bomber_LBB1_11:
        cmp r14, 600
        setae al
        cmp r11d, -800
        setb cl
        test sil, 16
        sete r8b
        or cl, al
        or cl, r8b
        jne bomber_LBB1_13
        mov dword[r12 - 4], ebx
        movzx esi, byte[rdi + r13]
bomber_LBB1_13:
        cmp r14, 600
        setae al
        cmp r15d, -800
        setb cl
        test sil, 32
        sete sil
        or cl, al
        or cl, sil
        jne bomber_LBB1_15
        mov dword[r12], ebx
        jmp bomber_LBB1_15
bomber_LBB1_17:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
play_sound:
        cmp edi, 2
        jl bomber_LBB2_1
        mov r8d, edi
        dec r8
        mov eax, r8d
        and eax, 3
        lea ecx, [rdi - 2]
        cmp ecx, 3
        jae bomber_LBB2_10
        lea rcx, [samples]
        mov r9d, 1
        jmp bomber_LBB2_4
bomber_LBB2_1:
        lea rcx, [samples]
        jmp bomber_LBB2_7
bomber_LBB2_10:
        and r8, -4
        neg r8
        lea rcx, [samples]
        mov r9d, 1
        lea r10, [lengths]
        align 16, 0x90
bomber_LBB2_11:
        movsxd r11, dword[r10 + 4*r9 - 4]
        lea rcx, [rcx + 4*r11]
        movsxd r11, dword[r10 + 4*r9]
        lea rcx, [rcx + 4*r11]
        movsxd r11, dword[r10 + 4*r9 + 4]
        lea rcx, [rcx + 4*r11]
        movsxd r11, dword[r10 + 4*r9 + 8]
        lea rcx, [rcx + 4*r11]
        lea r11, [r8 + r9]
        add r11, 4
        add r9, 4
        cmp r11, 1
        jne bomber_LBB2_11
bomber_LBB2_4:
        test rax, rax
        je bomber_LBB2_7
        lea r8, [lengths]
        lea r8, [r8 + 4*r9]
        add r8, -4
        xor r9d, r9d
        align 16, 0x90
bomber_LBB2_6:
        movsxd r10, dword[r8 + 4*r9]
        lea rcx, [rcx + 4*r10]
        inc r9
        cmp rax, r9
        jne bomber_LBB2_6
bomber_LBB2_7:
        xor r8d, r8d
        lea r10, [voices]
        xor eax, eax
        align 16, 0x90
bomber_LBB2_8:
        cmp dword[r8 + r10 + 24], 0
        je bomber_LBB2_9
        cmp dword[r8 + r10 + 56], 0
        je bomber_LBB2_14
        cmp dword[r8 + r10 + 88], 0
        je bomber_LBB2_13
        cmp dword[r8 + r10 + 120], 0
        je bomber_LBB2_12
        add rax, 4
        sub r8, -128
        cmp r8, 1024
        jne bomber_LBB2_8
        mov eax, -1
        ret
bomber_LBB2_9:
        lea r9, [r10 + r8]
        add r8, r10
        add r8, 24
        jmp bomber_LBB2_15
bomber_LBB2_14:
        inc rax
        lea r9, [r8 + r10]
        add r9, 32
        add r8, r10
        add r8, 56
        jmp bomber_LBB2_15
bomber_LBB2_13:
        add rax, 2
        lea r9, [r8 + r10]
        add r9, 64
        add r8, r10
        add r8, 88
        jmp bomber_LBB2_15
bomber_LBB2_12:
        add rax, 3
        lea r9, [r8 + r10]
        add r9, 96
        add r8, r10
        add r8, 120
bomber_LBB2_15:
        push rbp
        mov rbp, rsp
        movsxd r10, edi
        lea r11, [lengths]
        imul edx, esi
        lea esi, [rdx + 7]
        test edx, edx
        cmovns esi, edx
        mov edx, dword[r11 + 4*r10 - 4]
        sar esi, 3
        mov qword[r9], rcx
        mov dword[r9 + 8], edx
        mov qword[r9 + 12], 0
        mov dword[r9 + 20], esi
        mov dword[r8], edi
        mov dword[r9 + 28], 0
        pop rbp
        ret
        align 16, 0x90
stop_sound:
        push rbp
        mov rbp, rsp
        cmp edi, 31
        ja bomber_LBB3_2
        mov eax, edi
        shl rax, 5
        lea rcx, [voices]
        mov dword[rax + rcx + 24], 0
bomber_LBB3_2:
        pop rbp
        ret
        align 16, 0x90
stop_all:
        push rbp
        mov rbp, rsp
        mov dword[voices+24], 0
        mov dword[voices+56], 0
        mov dword[voices+88], 0
        mov dword[voices+120], 0
        mov dword[voices+152], 0
        mov dword[voices+184], 0
        mov dword[voices+216], 0
        mov dword[voices+248], 0
        mov dword[voices+280], 0
        mov dword[voices+312], 0
        mov dword[voices+344], 0
        mov dword[voices+376], 0
        mov dword[voices+408], 0
        mov dword[voices+440], 0
        mov dword[voices+472], 0
        mov dword[voices+504], 0
        mov dword[voices+536], 0
        mov dword[voices+568], 0
        mov dword[voices+600], 0
        mov dword[voices+632], 0
        mov dword[voices+664], 0
        mov dword[voices+696], 0
        mov dword[voices+728], 0
        mov dword[voices+760], 0
        mov dword[voices+792], 0
        mov dword[voices+824], 0
        mov dword[voices+856], 0
        mov dword[voices+888], 0
        mov dword[voices+920], 0
        mov dword[voices+952], 0
        mov dword[voices+984], 0
        mov dword[voices+1016], 0
        mov edi, 13
        mov esi, 81
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
        align 16, 0x90
mix:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 11528
        mov edi, 13
        mov esi, 62
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 2
        jg bomber_LBB5_13
        xor ecx, ecx
        test rax, rax
        cmovle rax, rcx
        lea r12, [voices]
        mov r13d, -32768
        mov r14d, 32767
        align 16, 0x90
bomber_LBB5_2:
        mov qword[rbp - 48], rax
        mov edx, 7680
        lea rdi, [rbp - 11568]
        xor esi, esi
        call memset
        xor eax, eax
        xor edi, edi
        jmp bomber_LBB5_3
        align 16, 0x90
bomber_LBB5_18:
        mov dword[rcx + 16], edi
        mov edi, 1
bomber_LBB5_21:
        inc rax
        cmp rax, 32
        je bomber_LBB5_8
bomber_LBB5_3:
        mov rcx, rax
        shl rcx, 5
        mov edx, dword[rcx + r12 + 24]
        test edx, edx
        je bomber_LBB5_21
        add rcx, r12
        mov esi, dword[rcx + 8]
        mov r9d, dword[rcx + 12]
        cmp r9d, esi
        jge bomber_LBB5_21
        mov r8d, dword[rcx + 20]
        mov r10, qword[rcx]
        mov edi, dword[rcx + 16]
        mov r11, -2
        jmp bomber_LBB5_6
        align 16, 0x90
bomber_LBB5_7:
        add edi, 147
bomber_LBB5_17:
        add r11, 2
        cmp r11, 1918
        jae bomber_LBB5_18
bomber_LBB5_6:
        lea r15d, [r9 + r9]
        movsxd r15, r15d
        movsx ebx, word[r10 + 2*r15]
        imul ebx, r8d
        add dword[rbp + 4*r11 - 11560], ebx
        movsx ebx, word[r10 + 2*r15 + 2]
        imul ebx, r8d
        add dword[rbp + 4*r11 - 11556], ebx
        cmp edi, 493
        jl bomber_LBB5_7
        add edi, -493
        inc r9d
        mov dword[rcx + 12], r9d
        cmp r9d, esi
        jne bomber_LBB5_17
        cmp edx, 4
        jl bomber_LBB5_19
        mov dword[rcx + 12], 0
        xor r9d, r9d
        jmp bomber_LBB5_17
bomber_LBB5_19:
        mov dword[rcx + 16], edi
        mov edi, 1
        cmp edx, 1
        je bomber_LBB5_21
        mov dword[rcx + 24], 0
        jmp bomber_LBB5_21
        align 16, 0x90
bomber_LBB5_8:
        test edi, edi
        je bomber_LBB5_13
        mov eax, 1
        align 16, 0x90
bomber_LBB5_10:
        mov ecx, dword[rbp + 4*rax - 11572]
        sar ecx, 7
        cmp ecx, -32767
        cmovl ecx, r13d
        mov edx, dword[rbp + 4*rax - 11568]
        cmp ecx, 32767
        cmovge ecx, r14d
        sar edx, 7
        cmp edx, -32767
        cmovl edx, r13d
        cmp edx, 32767
        cmovge edx, r14d
        mov word[rbp + 2*rax - 3890], cx
        mov word[rbp + 2*rax - 3888], dx
        add rax, 2
        cmp rax, 1921
        jne bomber_LBB5_10
        mov edi, 13
        mov esi, 61
        mov ecx, 3840
        mov r8d, 2
        lea rdx, [rbp - 3888]
        call native_call
        test rax, rax
        js bomber_LBB5_13
        mov rax, qword[rbp - 48]
        inc rax
        cmp rax, 3
        jne bomber_LBB5_2
bomber_LBB5_13:
        add rsp, 11528
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
lengths:
        dd 29259
        dd 20609
        dd 22188
        dd 19126
        dd 69871
virtual at 0x100600000
        align 16
frame:
        rb 1920000
        align 16
voices:
        rb 1024
end virtual
