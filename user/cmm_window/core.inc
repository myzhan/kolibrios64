; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        lea rdi, [_ZL2io]
        push 2
        pop rdx
        xor esi, esi
        call _ZN6CmmDir4loadEPKci
        mov dword[win1+28], 16777215
        lea rdi, [win1]
        mov dword[win1], 200
        lea rax, [_Z11draw_windowv]
        mov qword[win1+48], rax
        pop rbp
        jmp _ZN6window6createEv
        align 2, 0x90
_ZN6CmmDir4loadEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4168
        mov dword[rbp - 44], edx
        mov r14, rdi
        lea rdx, [rbp - 4208]
        call _ZN6CmmDir7resolveEPKcPc
        or dword[r14 + 8], -1
        test rax, rax
        je cmm_LBB1_1
        mov r12, rax
        xor r15d, r15d
        push 11
        pop rdi
        push 41
        pop rsi
        lea rcx, [rbp - 112]
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB1_18
        mov r13d, dword[rbp - 104]
        xor ebx, ebx
        cmp r13, 110376
        ja cmm_LBB1_1
        imul rdx, r13, 304
        add rdx, 32
        push 16
        pop rax
        lea rcx, [_ZL8cmm_bins]
cmm_LBB1_5:
        cmp rax, rdx
        jae cmm_LBB1_8
        cmp ebx, 22
        je cmm_LBB1_25
        inc ebx
        add rax, rax
        add rcx, 8
        jmp cmm_LBB1_5
cmm_LBB1_8:
        mov r15, qword[rcx]
        test r15, r15
        je cmm_LBB1_19
        mov rax, qword[r15]
        mov qword[rcx], rax
        jmp cmm_LBB1_10
cmm_LBB1_19:
        mov qword[rbp - 56], r14
        mov rcx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rax + rcx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB1_20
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
        js cmm_LBB1_24
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rcx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB1_23
cmm_LBB1_20:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB1_23:
        lea r15, [rax + rcx]
        add r15, 16
        mov dword[r15 - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
        mov r14, qword[rbp - 56]
cmm_LBB1_10:
        push 11
        pop rdi
        push 41
        pop rsi
        mov rdx, r12
        mov rcx, r15
        mov r8, r13
        call cmm_call
        test rax, rax
        js cmm_LBB1_26
        mov ecx, dword[r15 + 4]
        cmp ecx, r13d
        ja cmm_LBB1_26
        cmp ecx, dword[r15 + 8]
        jne cmm_LBB1_26
        mov qword[rbp - 56], r14
        lea rax, [r15 + 32]
        mov qword[rbp - 72], rax
        xor r9d, r9d
        xor ebx, ebx
        xor r8d, r8d
cmm_LBB1_14:
        mov eax, ecx
        cmp rbx, rax
        jae cmm_LBB1_15
        cmp dword[rbp - 44], 0
        je cmm_LBB1_32
        mov qword[rbp - 64], r9
        mov r14d, r8d
        mov r12d, ecx
        imul eax, ebx, 304
        mov rcx, qword[rbp - 72]
        lea r13, [rcx + rax]
        add r13, 40
        mov rdi, r13
        lea rsi, [cmm_L_str_3]
        call _ZL9cmm_equalPKcS0_
        test al, al
        je cmm_LBB1_30
        mov ecx, r12d
        mov r8d, r14d
        mov r9, qword[rbp - 64]
        jmp cmm_LBB1_38
cmm_LBB1_30:
        cmp dword[rbp - 44], 2
        mov ecx, r12d
        mov r8d, r14d
        mov r9, qword[rbp - 64]
        jne cmm_LBB1_32
        mov rdi, r13
        lea rsi, [cmm_L_str_4]
        call _ZL9cmm_equalPKcS0_
        mov r9, qword[rbp - 64]
        mov r8d, r14d
        mov ecx, r12d
        test al, al
        jne cmm_LBB1_38
cmm_LBB1_32:
        mov eax, r8d
        cmp rbx, rax
        je cmm_LBB1_37
        mov eax, r9d
        shl eax, 4
        add rax, r15
        imul ecx, r8d, 304
        push 32
        pop rdx
cmm_LBB1_34:
        cmp rdx, 336
        je cmm_LBB1_36
        mov sil, byte[rax + rdx]
        lea edi, [rcx + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp cmm_LBB1_34
cmm_LBB1_36:
        mov ecx, dword[r15 + 4]
cmm_LBB1_37:
        inc r8d
cmm_LBB1_38:
        inc rbx
        add r9d, 19
        jmp cmm_LBB1_14
cmm_LBB1_26:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
cmm_LBB1_1:
        xor r15d, r15d
cmm_LBB1_18:
        mov rax, r15
        add rsp, 4168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB1_15:
        mov dword[r15 + 8], r8d
        mov dword[r15 + 4], r8d
        mov rdi, qword[rbp - 56]
        mov rax, qword[rdi]
        test rax, rax
        je cmm_LBB1_17
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB1_17:
        mov qword[rdi], r15
        mov dword[rdi + 8], r8d
        jmp cmm_LBB1_18
cmm_LBB1_24:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB1_25:
        call _ZL11ExitProcessv
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor ebx, ebx
        push 3
        pop r14
        lea r15, [_ZL2io]
        push 5
        pop r12
cmm_LBB2_1:
        cmp ebx, dword[_ZL2io+8]
        jge cmm_LBB2_3
        mov rdi, r15
        mov esi, ebx
        call _ZNK6CmmDir8positionEj
        mov edi, r12d
        mov esi, r14d
        mov edx, 128
        mov ecx, 16711935
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        inc ebx
        add r14d, 8
        jmp cmm_LBB2_1
cmm_LBB2_3:
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB2_4:
        cmp rax, rcx
        je cmm_LBB2_7
        cmp dword[rdx], 22
        je cmm_LBB2_8
        inc rcx
        add rdx, 20
        jmp cmm_LBB2_4
cmm_LBB2_7:
        mov ecx, eax
cmm_LBB2_8:
        cmp ecx, 512
        je cmm_LBB2_12
        cmp ecx, eax
        jne cmm_LBB2_11
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB2_11:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov rdx, 42949673060
        mov qword[rax + rcx], rdx
        mov rdx, 94489280612
        mov qword[rax + rcx + 8], rdx
        mov dword[rax + rcx + 16], 22
        push 10
        pop r15
        push 100
        pop rbx
        push 22
        pop rcx
        mov edi, ebx
        mov esi, r15d
        mov edx, ebx
        mov r8d, 13421772
        call _ZL7DrawBariiiij
        push 1
        pop r14
        mov edi, ebx
        mov esi, r15d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        push 11
        pop r15
        push 20
        pop rcx
        mov edi, ebx
        mov esi, r15d
        mov edx, r14d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        push 21
        pop rcx
        mov edi, 199
        mov esi, r15d
        mov edx, r14d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        push 31
        pop rsi
        push 99
        pop rdx
        mov edi, ebx
        mov ecx, r14d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
cmm_LBB2_12:
        lea rbx, [cmm_L_str]
        push 16
        pop rsi
        mov edi, 128
        mov edx, 144
        mov ecx, 12105912
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        push 127
        pop rdi
        push 15
        pop rsi
        mov edx, 144
        xor ecx, ecx
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_1]
        push 100
        pop rbx
        push 50
        pop rsi
        mov edi, ebx
        mov edx, 128
        xor ecx, ecx
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_2]
        push 70
        pop rsi
        mov edi, ebx
        mov edx, 144
        xor ecx, ecx
        call _ZL9WriteTextiiijPKc
        push 110
        pop rsi
        mov edi, ebx
        mov edx, ebx
        mov ecx, ebx
        mov r8d, 6729606
        call _ZL7DrawBariiiij
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _Z10draw_asciiv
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
        mov r13, rdi
        cmp qword[rdi + 16], 0
        jne cmm_LBB3_2
        lea rax, [cmm_L_str_5]
        mov qword[r13 + 16], rax
cmm_LBB3_2:
        cmp dword[r13 + 8], 0
        jne cmm_LBB3_4
        mov dword[r13 + 8], 350
cmm_LBB3_4:
        cmp dword[r13 + 12], 0
        jne cmm_LBB3_6
        mov dword[r13 + 12], 300
cmm_LBB3_6:
        cmp dword[r13 + 24], 0
        jne cmm_LBB3_8
        mov dword[r13 + 24], 52
cmm_LBB3_8:
        cmp dword[r13 + 28], 0
        jne cmm_LBB3_10
        mov dword[r13 + 28], 14604238
cmm_LBB3_10:
        mov eax, dword[cmm_frame_pixels]
        mov ecx, 480000
        cmp eax, ecx
        cmovb ecx, eax
        mov qword[rbp - 64], rcx
        mov r12d, -65536
        mov qword[rbp - 56], r13
cmm_LBB3_11:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB3_12
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB3_28
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB3_28:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [2*rax + 2065]
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB3_42
        mov r14, rax
        mov bx, 1
        test r14b, 16
        jne cmm_LBB3_39
        bt r14d, 11
        jb cmm_LBB3_13
        test r14b, 2
        je cmm_LBB3_43
        push 3
        pop rdi
        call cmm_read_input
        lea rdi, [_ZL11cmm_buttons]
        bt rax, 40
        jb cmm_LBB3_33
cmm_LBB3_43:
        test r14b, 1
        je cmm_LBB3_11
        call cmm_box_event
        mov rcx, qword[r13 + 40]
        test rcx, rcx
        je cmm_LBB3_11
        shr rax, 32
        movzx edi, al
        call rcx
        jmp cmm_LBB3_11
cmm_LBB3_12:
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
cmm_LBB3_13:
        mov r14d, dword[r13 + 8]
        lea eax, [r14 + r12]
        cmp eax, -65535
        jb cmm_LBB3_42
        mov r15d, dword[r13 + 12]
        lea eax, [r15 + r12]
        cmp eax, -65535
        jb cmm_LBB3_42
        mov rax, r15
        imul rax, r14
        cmp rax, qword[rbp - 64]
        ja cmm_LBB3_42
        mov r12d, dword[r13]
        mov ebx, dword[r13 + 4]
        mov eax, dword[r13 + 28]
        mov dword[rbp - 44], eax
        mov r13, qword[r13 + 16]
        cmp dword[frame_w], r14d
        jne cmm_LBB3_20
        cmp dword[frame_h], r15d
        jne cmm_LBB3_20
        cmp dword[_ZL8cmm_left], r12d
        jne cmm_LBB3_20
        cmp dword[_ZL7cmm_top], ebx
        je cmm_LBB3_22
cmm_LBB3_20:
        mov rdx, r15
        shl rdx, 16
        or rdx, r14
        movzx eax, r12w
        mov ecx, ebx
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB3_42
        mov dword[_ZL8cmm_left], r12d
        mov dword[_ZL7cmm_top], ebx
        mov dword[frame_w], r14d
        mov dword[frame_h], r15d
cmm_LBB3_22:
        push -1
        pop rcx
cmm_LBB3_23:
        cmp byte[r13 + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB3_23
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r13
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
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
        mov r13, qword[rbp - 56]
        mov dword[r13 + 56], eax
        mov eax, dword[_ZL8cmm_left]
        mov dword[r13 + 60], eax
        mov eax, dword[_ZL7cmm_top]
        mov dword[r13 + 64], eax
        mov eax, dword[frame_w]
        mov dword[r13 + 68], eax
        mov eax, dword[frame_h]
        mov dword[r13 + 72], eax
        mov rax, qword[r13 + 48]
        test rax, rax
        mov r12d, -65536
        je cmm_LBB3_11
        call rax
        jmp cmm_LBB3_11
cmm_LBB3_33:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB3_34:
        test rdx, rdx
        je cmm_LBB3_43
        mov esi, ecx
        sub esi, dword[rdx + rdi - 20]
        cmp esi, dword[rdx + rdi - 12]
        jae cmm_LBB3_37
        mov esi, eax
        sub esi, dword[rdx + rdi - 16]
        cmp esi, dword[rdx + rdi - 8]
        jb cmm_LBB3_38
cmm_LBB3_37:
        add rdx, -20
        jmp cmm_LBB3_34
cmm_LBB3_38:
        movzx ebx, word[rdx + rdi - 4]
cmm_LBB3_39:
        mov rax, qword[r13 + 32]
        test rax, rax
        je cmm_LBB3_41
        movzx edi, bx
        call rax
cmm_LBB3_41:
        cmp bx, 1
        jne cmm_LBB3_11
cmm_LBB3_42:
        call _ZL11ExitProcessv
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 56], ecx
        test r8, r8
        setne cl
        mov dword[rbp - 52], esi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB4_12
        mov r13d, edx
        and r13d, 15
        inc r13d
        and edx, 16
        mov esi, edx
        shr esi, 3
        add esi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        mov qword[rbp - 72], rdx
        lea rcx, [cmm_font6]
        lea rdx, [cmm_font8]
        cmove rdx, rcx
        mov qword[rbp - 80], rdx
        mov dword[rbp - 60], esi
        imul esi, r13d
        mov dword[rbp - 48], esi
cmm_LBB4_2:
        movzx edx, byte[r8]
        test rdx, rdx
        je cmm_LBB4_12
        cmp dword[rbp - 44], eax
        jge cmm_LBB4_12
        mov rcx, rdx
        imul rcx, qword[rbp - 72]
        add rcx, qword[rbp - 80]
        mov qword[rbp - 88], rcx
        xor ecx, ecx
        mov qword[rbp - 96], r8
cmm_LBB4_5:
        cmp rcx, qword[rbp - 72]
        je cmm_LBB4_13
        mov rax, qword[rbp - 88]
        movzx r14d, byte[rax + rcx]
        mov ebx, r13d
        mov qword[rbp - 104], rcx
        imul ebx, ecx
        add ebx, dword[rbp - 52]
        xor r15d, r15d
        mov r12d, dword[rbp - 44]
cmm_LBB4_7:
        cmp dword[rbp - 60], r15d
        je cmm_LBB4_8
        bt r14d, r15d
        jae cmm_LBB4_11
        mov edi, r12d
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 56]
        call _ZL7DrawBariiiij
cmm_LBB4_11:
        inc r15d
        add r12d, r13d
        jmp cmm_LBB4_7
cmm_LBB4_8:
        mov rcx, qword[rbp - 104]
        inc rcx
        mov r8, qword[rbp - 96]
        jmp cmm_LBB4_5
cmm_LBB4_13:
        inc r8
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB4_2
cmm_LBB4_12:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNK6CmmDir8positionEj:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        test rax, rax
        je cmm_LBB5_1
        mov ecx, dword[rdi + 8]
        test ecx, ecx
        sets dl
        cmp esi, ecx
        setae cl
        or cl, dl
        jne cmm_LBB5_1
        imul ecx, esi, 304
        add rax, rcx
        add rax, 72
        jmp cmm_LBB5_4
cmm_LBB5_1:
        xor eax, eax
cmm_LBB5_4:
        pop rbp
        ret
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
cmm_LBB6_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB6_5
        jmp cmm_LBB6_2
cmm_LBB6_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB6_2:
        cmp r11, rdx
        jl cmm_LBB6_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB6_1
cmm_LBB6_5:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
        ret
_Z10draw_asciiv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea rbx, [rbp - 26]
        mov byte[rbx + 1], 0
        xor r14d, r14d
        mov r15b, 20
cmm_LBB7_1:
        movzx eax, r14b
        div r15b
        cmp r14d, 256
        je cmm_LBB7_3
        movzx eax, al
        imul eax, eax, -20
        movzx edx, al
        movzx ecx, r14b
        mov eax, ecx
        div r15b
        movzx eax, al
        add edx, r14d
        movzx edx, dl
        mov byte[rbp - 26], cl
        imul edi, edx, 33
        imul esi, eax, 33
        mov edx, 145
        xor ecx, ecx
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        inc r14d
        jmp cmm_LBB7_1
cmm_LBB7_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN6CmmDir7resolveEPKcPc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        test rsi, rsi
        je cmm_LBB8_5
        movzx eax, byte[r14]
        cmp eax, 47
        je cmm_LBB8_2
        cmp eax, 46
        jne cmm_LBB8_5
        cmp byte[r14 + 1], 47
        jne cmm_LBB8_5
cmm_LBB8_2:
        mov r15, r14
        jmp cmm_LBB8_18
cmm_LBB8_5:
        xor r15d, r15d
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4096
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        cmp rax, 4095
        ja cmm_LBB8_18
        xor r15d, r15d
cmm_LBB8_7:
        mov rcx, rax
        sub rax, 1
        jb cmm_LBB8_18
        cmp byte[rbx + rcx - 1], 47
        jne cmm_LBB8_7
        test r14, r14
        je cmm_LBB8_16
        mov al, byte[r14]
        test al, al
        je cmm_LBB8_16
cmm_LBB8_11:
        inc r14
        test al, al
        je cmm_LBB8_14
        cmp rcx, 4094
        jg cmm_LBB8_14
        mov byte[rbx + rcx], al
        inc rcx
        mov al, byte[r14]
        jmp cmm_LBB8_11
cmm_LBB8_16:
        xor eax, eax
        cmp rcx, 2
        setge al
        sub rcx, rax
cmm_LBB8_17:
        mov byte[rbx + rcx], 0
        mov r15, rbx
        jmp cmm_LBB8_18
cmm_LBB8_14:
        test al, al
        je cmm_LBB8_17
        xor r15d, r15d
cmm_LBB8_18:
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL9cmm_equalPKcS0_:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je cmm_LBB9_1
        xor ecx, ecx
cmm_LBB9_4:
        mov dl, byte[rdi + rcx]
        mov r8b, byte[rsi + rcx]
        cmp dl, r8b
        sete al
        test dl, dl
        je cmm_LBB9_2
        cmp dl, r8b
        jne cmm_LBB9_2
        inc rcx
        jmp cmm_LBB9_4
cmm_LBB9_1:
        xor eax, eax
cmm_LBB9_2:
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
cmm_L_str:
        db 66,117,116,116,111,110,0
cmm_L_str_1:
        db 84,101,120,116,108,105,110,101,32,115,109,97,108,108,0
cmm_L_str_2:
        db 84,101,120,116,108,105,110,101,32,98,105,103,0
cmm_L_str_3:
        db 46,0
cmm_L_str_4:
        db 46,46,0
cmm_L_str_5:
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
_ZL2io:
        rb 16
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
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
