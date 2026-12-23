; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        mov dword[win1+28], 16777215
        lea rdi, [win1]
        mov rax, 858993459400
        mov qword[win1], rax
        lea rax, [cmm_L_str]
        mov qword[win1+16], rax
        lea rax, [_Z11draw_windowv]
        mov qword[win1+48], rax
        pop rbp
        jmp _ZN6window6createEv
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rbx, [a]
        mov rdi, rbx
        xor esi, esi
        call _ZN6CmmMapIjjE4initEj
        mov edx, 10000
        mov r14d, 10000
cmm_LBB1_1:
        sub r14d, 1
        jb cmm_LBB1_3
        mov rdi, rbx
        mov esi, edx
        call _ZN6CmmMapIjjE3setEjj
        mov edx, r14d
        jmp cmm_LBB1_1
cmm_LBB1_3:
        lea r14, [a]
        push 120
        pop rsi
        mov rdi, r14
        mov edx, 222
        call _ZN6CmmMapIjjE3setEjj
        mov rdi, r14
        mov esi, 9990
        mov edx, 345
        call _ZN6CmmMapIjjE3setEjj
        push 10
        pop rbx
        mov r15d, 10000
        push 95
        pop r12
        mov r13d, 10000
cmm_LBB1_4:
        sub r13d, 1
        jb cmm_LBB1_8
        mov rdi, r14
        mov esi, r15d
        call _ZNK6CmmMapIjjE3getEj
        cmp r15d, eax
        je cmm_LBB1_7
        mov edi, r15d
        call _ZL4itoai
        push 15
        pop rdi
        mov esi, ebx
        mov rdx, rax
        call _ZL9WriteTextiiijPKc
        mov rdi, r14
        mov esi, r15d
        call _ZNK6CmmMapIjjE3getEj
        mov edi, eax
        call _ZL4itoai
        mov edi, r12d
        mov esi, ebx
        mov rdx, rax
        call _ZL9WriteTextiiijPKc
        add ebx, 25
cmm_LBB1_7:
        mov r15d, r13d
        jmp cmm_LBB1_4
cmm_LBB1_8:
        lea r14, [b]
        mov rdi, r14
        xor esi, esi
        call _ZN6CmmMapIPKcmE4initEj
        mov r15d, 10000
        mov r12d, 10000
cmm_LBB1_9:
        sub r12, 1
        jb cmm_LBB1_11
        mov edi, r15d
        call _ZL4itoai
        mov rdi, r14
        mov rsi, rax
        mov rdx, r15
        call _ZN6CmmMapIPKcmE3setES1_m
        mov r15, r12
        jmp cmm_LBB1_9
cmm_LBB1_11:
        lea r14, [b]
        lea rsi, [cmm_L_str_1]
        lea rdx, [cmm_L_str_2]
        mov rdi, r14
        call _ZN6CmmMapIPKcmE3setES1_m
        mov r12d, 10000
        push 15
        pop r15
        mov r13d, 10000
cmm_LBB1_12:
        sub r13, 1
        jb cmm_LBB1_18
        mov edi, r12d
        call _ZL4itoai
        mov rdi, r14
        mov rsi, rax
        call _ZNK6CmmMapIPKcmE3getES1_
        cmp r12, rax
        je cmm_LBB1_17
        mov edi, r12d
        call _ZL4itoai
        mov edi, r15d
        mov esi, ebx
        mov rdx, rax
        call _ZL9WriteTextiiijPKc
        mov edi, r12d
        call _ZL4itoai
        mov rdi, r14
        mov rsi, rax
        call _ZNK6CmmMapIPKcmE3getES1_
        test rax, rax
        je cmm_LBB1_16
        push 95
        pop rdi
        mov esi, ebx
        mov rdx, rax
        call _ZL9WriteTextiiijPKc
cmm_LBB1_16:
        add ebx, 25
cmm_LBB1_17:
        mov r12, r13
        jmp cmm_LBB1_12
cmm_LBB1_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN6window6createEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        cmp qword[rdi + 16], 0
        jne cmm_LBB2_2
        lea rax, [cmm_L_str_3]
        mov qword[rbx + 16], rax
cmm_LBB2_2:
        cmp dword[rbx + 8], 0
        jne cmm_LBB2_4
        mov dword[rbx + 8], 350
cmm_LBB2_4:
        cmp dword[rbx + 12], 0
        jne cmm_LBB2_6
        mov dword[rbx + 12], 300
cmm_LBB2_6:
        cmp dword[rbx + 24], 0
        jne cmm_LBB2_8
        mov dword[rbx + 24], 52
cmm_LBB2_8:
        cmp dword[rbx + 28], 0
        jne cmm_LBB2_10
        mov dword[rbx + 28], 14604238
cmm_LBB2_10:
        mov eax, dword[cmm_frame_pixels]
        mov ecx, 480000
        cmp eax, ecx
        cmovb ecx, eax
        mov qword[rbp - 64], rcx
        mov r12d, -65536
        mov qword[rbp - 56], rbx
cmm_LBB2_11:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB2_12
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB2_28
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB2_28:
        mov esi, 2065
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB2_32
        mov r14, rax
        test r14b, 16
        jne cmm_LBB2_30
        bt r14d, 11
        jb cmm_LBB2_13
        test r14b, 2
        je cmm_LBB2_36
        push 3
        pop rdi
        call cmm_read_input
cmm_LBB2_36:
        test r14b, 1
        je cmm_LBB2_11
        call cmm_box_event
        mov rcx, qword[rbx + 40]
        test rcx, rcx
        je cmm_LBB2_11
        shr rax, 32
        movzx edi, al
        call rcx
        jmp cmm_LBB2_11
cmm_LBB2_12:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB2_13:
        mov r14d, dword[rbx + 8]
        lea eax, [r14 + r12]
        cmp eax, -65535
        jb cmm_LBB2_32
        mov r15d, dword[rbx + 12]
        lea eax, [r15 + r12]
        cmp eax, -65535
        jb cmm_LBB2_32
        mov rax, r15
        imul rax, r14
        cmp rax, qword[rbp - 64]
        ja cmm_LBB2_32
        mov esi, dword[rbx]
        mov r12d, dword[rbx + 4]
        mov eax, dword[rbx + 28]
        mov dword[rbp - 44], eax
        mov r13, qword[rbx + 16]
        cmp dword[frame_w], r14d
        jne cmm_LBB2_20
        cmp dword[frame_h], r15d
        jne cmm_LBB2_20
        cmp dword[_ZL8cmm_left], esi
        jne cmm_LBB2_20
        cmp dword[_ZL7cmm_top], r12d
        je cmm_LBB2_22
cmm_LBB2_20:
        mov rdx, r15
        shl rdx, 16
        or rdx, r14
        movzx eax, si
        mov ecx, r12d
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        mov ebx, esi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB2_32
        mov dword[_ZL8cmm_left], ebx
        mov dword[_ZL7cmm_top], r12d
        mov dword[frame_w], r14d
        mov dword[frame_h], r15d
        mov rbx, qword[rbp - 56]
cmm_LBB2_22:
        push -1
        pop rcx
cmm_LBB2_23:
        cmp byte[r13 + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB2_23
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r13
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, r15d
        mov r8d, dword[rbp - 44]
        call _ZL7DrawBariiiij
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[rbx + 56], eax
        mov eax, dword[_ZL8cmm_left]
        mov dword[rbx + 60], eax
        mov eax, dword[_ZL7cmm_top]
        mov dword[rbx + 64], eax
        mov eax, dword[frame_w]
        mov dword[rbx + 68], eax
        mov eax, dword[frame_h]
        mov dword[rbx + 72], eax
        mov rax, qword[rbx + 48]
        test rax, rax
        mov r12d, -65536
        je cmm_LBB2_11
        call rax
        jmp cmm_LBB2_11
cmm_LBB2_30:
        mov rax, qword[rbx + 32]
        test rax, rax
        je cmm_LBB2_32
        push 1
        pop rdi
        call rax
cmm_LBB2_32:
        call _ZL11ExitProcessv
        align 2, 0x90
_ZN6CmmMapIjjE4initEj:
        mov eax, dword[rdi + 12]
        test eax, eax
        setne cl
        cmp esi, eax
        setbe al
        test cl, al
        jne cmm_LBB3_4
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
cmm_LBB3_2:
        mov rdi, r14
        call _ZN6CmmMapIjjE4growEv
        cmp dword[r14 + 12], ebx
        jb cmm_LBB3_2
        mov al, -1
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB3_4:
        xor eax, eax
        ret
        align 2, 0x90
_ZN6CmmMapIjjE3setEjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r15d, esi
        mov r14, rdi
        mov eax, dword[rdi + 8]
        add eax, eax
        cmp eax, dword[rdi + 12]
        jb cmm_LBB4_2
        mov rdi, r14
        call _ZN6CmmMapIjjE4growEv
cmm_LBB4_2:
        mov rdi, r14
        mov esi, r15d
        call _ZNK6CmmMapIjjE4findEj
        cmp byte[rax + 8], 0
        jne cmm_LBB4_4
        mov dword[rax], r15d
        mov byte[rax + 8], 1
        inc dword[r14 + 8]
cmm_LBB4_4:
        mov dword[rax + 4], ebx
        mov al, -1
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK6CmmMapIjjE3getEj:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
        cmp dword[rdi + 12], 0
        je cmm_LBB5_3
        call _ZNK6CmmMapIjjE4findEj
        cmp byte[rax + 8], 1
        jne cmm_LBB5_3
        mov ebx, dword[rax + 4]
cmm_LBB5_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        test rdx, rdx
        setne cl
        mov qword[rbp - 128], rsi
        cmp esi, dword[frame_h]
        setl r8b
        mov eax, dword[frame_w]
        mov qword[rbp - 72], rdi
        cmp edi, eax
        setl sil
        and sil, r8b
        and sil, cl
        cmp sil, 1
        jne cmm_LBB6_38
        push 1
        pop rbx
cmm_LBB6_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB6_38
        cmp dword[rbp - 72], eax
        jge cmm_LBB6_38
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 80], rax
        xor r14d, r14d
        mov qword[rbp - 136], rdx
cmm_LBB6_5:
        cmp r14, 9
        je cmm_LBB6_39
        mov rax, qword[rbp - 80]
        add rax, r14
        lea rcx, [cmm_font6]
        movzx eax, byte[rcx + rax]
        mov dword[rbp - 52], eax
        lea r13d, [r14 + r14]
        mov rax, qword[rbp - 128]
        lea eax, [rax + 2*r14]
        mov dword[rbp - 64], eax
        xor r15d, r15d
        mov qword[rbp - 88], r14
cmm_LBB6_7:
        cmp r15d, 6
        je cmm_LBB6_8
        mov eax, ebx
        mov ecx, r15d
        shl eax, cl
        mov ecx, eax
        mov eax, dword[rbp - 52]
        bt eax, r15d
        mov rax, qword[rbp - 72]
        lea edi, [rax + 2*r15]
        jae cmm_LBB6_10
        mov esi, dword[rbp - 64]
        push 2
        pop rcx
        mov edx, ecx
        mov r8d, 16711680
        call _ZL7DrawBariiiij
cmm_LBB6_37:
        inc r15d
        jmp cmm_LBB6_7
cmm_LBB6_10:
        mov dword[rbp - 92], edi
        push -1
        pop rax
        mov qword[rbp - 112], r15
        mov dword[rbp - 60], ecx
cmm_LBB6_11:
        cmp eax, 1
        jg cmm_LBB6_37
        mov qword[rbp - 120], rax
        add eax, r15d
        mov dword[rbp - 56], eax
        cmp eax, 7
        ja cmm_LBB6_35
        mov eax, ebx
        mov ecx, dword[rbp - 56]
        shl eax, cl
        mov dword[rbp - 44], eax
        mov eax, dword[rbp - 52]
        bt eax, ecx
        jae cmm_LBB6_35
        mov rax, qword[rbp - 112]
        mov ecx, eax
        mov rax, qword[rbp - 120]
        sub ecx, eax
        mov edx, ebx
        mov dword[rbp - 48], ecx
        shl edx, cl
        mov dword[rbp - 96], edx
        not eax
        shr eax, 31
        add eax, dword[rbp - 92]
        mov dword[rbp - 100], eax
        push -1
        pop rax
        mov r15d, eax
cmm_LBB6_15:
        cmp r15d, 1
        jg cmm_LBB6_35
        lea eax, [r15 + r14]
        cmp eax, 8
        ja cmm_LBB6_23
        mov eax, eax
        add rax, qword[rbp - 80]
        lea rcx, [cmm_font6]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 60], eax
        je cmm_LBB6_23
        mov rcx, qword[rbp - 88]
        mov esi, ecx
        sub esi, r15d
        mov edx, eax
        mov ecx, dword[rbp - 56]
        shr edx, cl
        cmp esi, 8
        ja cmm_LBB6_40
        mov ecx, esi
        add rcx, qword[rbp - 80]
        lea rsi, [cmm_font6]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB6_20
        mov r12d, ebx
        test dword[rbp - 44], ecx
        je cmm_LBB6_30
        mov r12d, ebx
        and ecx, dword[rbp - 60]
        jne cmm_LBB6_30
        mov rax, qword[rbp - 88]
        sub eax, r15d
        sub eax, r15d
        push 2
        pop r12
        cmp eax, 8
        ja cmm_LBB6_30
        mov esi, dword[rbp - 48]
        cmp esi, 8
        setb dl
        mov eax, eax
        add rax, qword[rbp - 80]
        lea rcx, [cmm_font6]
        movzx eax, byte[rcx + rax]
        xor r12d, r12d
        test dword[rbp - 44], eax
        sete cl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB6_28
        bt eax, esi
        push 2
        pop r12
        sbb r12d, 0
        jmp cmm_LBB6_30
cmm_LBB6_40:
        cmp dword[rbp - 48], 8
        setb cl
        mov r12d, ebx
        test dl, cl
        je cmm_LBB6_30
cmm_LBB6_22:
        mov r12d, ebx
        test dword[rbp - 96], eax
        jne cmm_LBB6_23
        jmp cmm_LBB6_30
cmm_LBB6_20:
        test dword[rbp - 44], ecx
        je cmm_LBB6_21
cmm_LBB6_23:
        add r15d, 2
        mov r14, qword[rbp - 88]
        jmp cmm_LBB6_15
cmm_LBB6_21:
        mov r12d, ebx
        cmp dword[rbp - 48], 7
        jbe cmm_LBB6_22
        jmp cmm_LBB6_30
cmm_LBB6_28:
        mov r12b, cl
        inc r12d
cmm_LBB6_30:
        xor r14d, r14d
cmm_LBB6_31:
        cmp r14d, r12d
        je cmm_LBB6_23
        mov esi, ebx
        sub esi, r14d
        test r15d, r15d
        cmovs esi, r14d
        lea eax, [rsi + r13]
        cmp eax, 17
        ja cmm_LBB6_34
        add esi, dword[rbp - 64]
        mov edi, dword[rbp - 100]
        mov edx, ebx
        mov ecx, ebx
        mov r8d, 16711680
        call _ZL7DrawBariiiij
cmm_LBB6_34:
        inc r14d
        jmp cmm_LBB6_31
cmm_LBB6_35:
        mov rax, qword[rbp - 120]
        add eax, 2
        mov r15, qword[rbp - 112]
        jmp cmm_LBB6_11
cmm_LBB6_8:
        inc r14
        mov rdx, qword[rbp - 136]
        jmp cmm_LBB6_5
cmm_LBB6_39:
        inc rdx
        mov rax, qword[rbp - 72]
        add eax, 12
        mov qword[rbp - 72], rax
        mov eax, dword[frame_w]
        jmp cmm_LBB6_2
cmm_LBB6_38:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB7_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB7_1
        test edi, edi
        js cmm_LBB7_4
        inc rcx
        jmp cmm_LBB7_5
cmm_LBB7_4:
        mov byte[rcx], 45
cmm_LBB7_5:
        mov rax, rcx
        pop rbp
        ret
        align 2, 0x90
_ZN6CmmMapIPKcmE4initEj:
        mov eax, dword[rdi + 12]
        test eax, eax
        setne cl
        cmp esi, eax
        setbe al
        test cl, al
        jne cmm_LBB8_4
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
cmm_LBB8_2:
        mov rdi, r14
        call _ZN6CmmMapIPKcmE4growEv
        cmp dword[r14 + 12], ebx
        jb cmm_LBB8_2
        mov al, -1
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB8_4:
        xor eax, eax
        ret
        align 2, 0x90
_ZN6CmmMapIPKcmE3setES1_m:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r15, rsi
        mov r14, rdi
        mov eax, dword[rdi + 8]
        add eax, eax
        cmp eax, dword[rdi + 12]
        jb cmm_LBB9_2
        mov rdi, r14
        call _ZN6CmmMapIPKcmE4growEv
cmm_LBB9_2:
        mov rdi, r14
        mov rsi, r15
        call _ZNK6CmmMapIPKcmE4findES1_
        mov r12, rax
        cmp byte[rax + 16], 0
        jne cmm_LBB9_9
        xor r13d, r13d
cmm_LBB9_4:
        cmp byte[r15 + r13], 0
        lea r13, [r13 + 1]
        jne cmm_LBB9_4
        mov rdi, r13
        call _ZL12cmm_allocatem
        xor ecx, ecx
cmm_LBB9_6:
        cmp r13, rcx
        je cmm_LBB9_8
        mov dl, byte[r15 + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB9_6
cmm_LBB9_8:
        mov qword[r12], rax
        mov byte[r12 + 16], 1
        inc dword[r14 + 8]
cmm_LBB9_9:
        mov qword[r12 + 8], rbx
        mov al, -1
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK6CmmMapIPKcmE3getES1_:
        cmp dword[rdi + 12], 0
        je cmm_LBB10_1
        push rbp
        mov rbp, rsp
        call _ZNK6CmmMapIPKcmE4findES1_
        cmp byte[rax + 16], 1
        jne cmm_LBB10_4
        mov rax, qword[rax + 8]
        jmp cmm_LBB10_6
cmm_LBB10_1:
        xor eax, eax
        ret
cmm_LBB10_4:
        xor eax, eax
cmm_LBB10_6:
        pop rbp
        ret
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL7DrawBariiiij:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB12_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB12_5
        jmp cmm_LBB12_2
cmm_LBB12_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB12_2:
        cmp r11, rdx
        jl cmm_LBB12_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB12_1
cmm_LBB12_5:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN6CmmMapIPKcmE4growEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov r14, qword[rdi]
        mov r15d, dword[rdi + 12]
        lea eax, [r15 + r15]
        test r15, r15
        mov ecx, 256
        cmovne ecx, eax
        mov dword[rdi + 12], ecx
        imul rdi, rcx, 24
        call _ZL12cmm_allocatem
        mov qword[rbx], rax
        mov ecx, dword[rbx + 12]
        imul rcx, rcx, 24
        xor edx, edx
cmm_LBB13_1:
        cmp rcx, rdx
        je cmm_LBB13_2
        mov byte[rax + rdx + 16], 0
        add rdx, 24
        jmp cmm_LBB13_1
cmm_LBB13_2:
        imul r15, r15, 24
        xor r12d, r12d
cmm_LBB13_3:
        cmp r15, r12
        je cmm_LBB13_4
        cmp byte[r14 + r12 + 16], 1
        jne cmm_LBB13_9
        lea r13, [r14 + r12]
        mov rsi, qword[r13]
        mov rdi, rbx
        call _ZNK6CmmMapIPKcmE4findES1_
        mov rcx, qword[r13]
        mov rdx, qword[r13 + 8]
        mov qword[rax], rcx
        mov qword[rax + 8], rdx
        mov rcx, qword[r13 + 16]
        mov qword[rax + 16], rcx
cmm_LBB13_9:
        add r12, 24
        jmp cmm_LBB13_3
cmm_LBB13_4:
        test r14, r14
        je cmm_LBB13_6
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB13_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK6CmmMapIPKcmE4findES1_:
        push rbp
        mov rbp, rsp
        push rbx
        mov ecx, -2128831035
        mov rax, rsi
cmm_LBB14_1:
        movzx edx, byte[rax]
        test edx, edx
        je cmm_LBB14_3
        inc rax
        xor ecx, edx
        imul ecx, ecx, 16777619
        jmp cmm_LBB14_1
cmm_LBB14_3:
        mov edx, dword[rdi + 12]
        dec edx
        mov rdi, qword[rdi]
        xor r8d, r8d
        mov rax, rsi
        neg rax
        sbb r8d, r8d
cmm_LBB14_4:
        and ecx, edx
        imul r9, rcx, 24
        lea rax, [rdi + r9]
        cmp byte[rdi + r9 + 16], 1
        jne cmm_LBB14_13
        mov r9, qword[rax]
        test rsi, rsi
        je cmm_LBB14_14
        test r9, r9
        je cmm_LBB14_14
        xor r11d, r11d
cmm_LBB14_8:
        movzx r10d, byte[r9 + r11]
        mov bl, byte[rsi + r11]
        test r10d, r10d
        je cmm_LBB14_11
        cmp r10b, bl
        jne cmm_LBB14_11
        inc r11
        jmp cmm_LBB14_8
cmm_LBB14_14:
        cmp r9, 1
        mov r10d, r8d
        sbb r10d, -1
        jmp cmm_LBB14_12
cmm_LBB14_11:
        movzx r9d, bl
        sub r10d, r9d
cmm_LBB14_12:
        inc ecx
        test r10d, r10d
        jne cmm_LBB14_4
cmm_LBB14_13:
        pop rbx
        pop rbp
        ret
_ZL12cmm_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
cmm_LBB15_1:
        cmp rcx, rdi
        jae cmm_LBB15_4
        cmp ebx, 22
        je cmm_LBB15_13
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB15_1
cmm_LBB15_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB15_7
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB15_6
cmm_LBB15_7:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB15_8
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB15_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB15_11
cmm_LBB15_8:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB15_11:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB15_6:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB15_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB15_13:
        call _ZL11ExitProcessv
        align 2, 0x90
_ZN6CmmMapIjjE4growEv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov r14, qword[rdi]
        mov r15d, dword[rdi + 12]
        lea eax, [r15 + r15]
        test r15, r15
        mov ecx, 256
        cmovne ecx, eax
        mov dword[rdi + 12], ecx
        imul rdi, rcx, 12
        call _ZL12cmm_allocatem
        mov qword[rbx], rax
        mov ecx, dword[rbx + 12]
        imul rcx, rcx, 12
        xor edx, edx
cmm_LBB16_1:
        cmp rcx, rdx
        je cmm_LBB16_2
        mov byte[rax + rdx + 8], 0
        add rdx, 12
        jmp cmm_LBB16_1
cmm_LBB16_2:
        imul r15, r15, 12
        xor r12d, r12d
cmm_LBB16_3:
        cmp r15, r12
        je cmm_LBB16_4
        cmp byte[r14 + r12 + 8], 1
        jne cmm_LBB16_9
        lea r13, [r14 + r12]
        mov esi, dword[r13]
        mov rdi, rbx
        call _ZNK6CmmMapIjjE4findEj
        mov rcx, qword[r13]
        mov qword[rax], rcx
        mov ecx, dword[r13 + 8]
        mov dword[rax + 8], ecx
cmm_LBB16_9:
        add r12, 12
        jmp cmm_LBB16_3
cmm_LBB16_4:
        test r14, r14
        je cmm_LBB16_6
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB16_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK6CmmMapIjjE4findEj:
        push rbp
        mov rbp, rsp
        imul ecx, esi, -1640531535
        mov edx, dword[rdi + 12]
        dec edx
        mov rdi, qword[rdi]
cmm_LBB17_1:
        and ecx, edx
        imul r8, rcx, 12
        lea rax, [rdi + r8]
        cmp byte[rdi + r8 + 8], 1
        jne cmm_LBB17_3
        inc ecx
        cmp dword[rax], esi
        jne cmm_LBB17_1
cmm_LBB17_3:
        pop rbp
        ret
cmm_L_str:
        db 83,116,114,101,115,115,32,116,101,115,116,0
cmm_L_str_1:
        db 49,50,51,0
cmm_L_str_2:
        db 79,107,101,121,0
cmm_L_str_3:
        db 87,105,110,100,111,119,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
win1:
        rb 80
        align 8
a:
        rb 16
        align 8
b:
        rb 16
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
