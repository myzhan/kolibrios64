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
        mov r14, rdi
        cmp qword[rdi + 16], 0
        jne cmm_LBB2_2
        lea rax, [cmm_L_str_3]
        mov qword[r14 + 16], rax
cmm_LBB2_2:
        cmp dword[r14 + 8], 0
        jne cmm_LBB2_4
        mov dword[r14 + 8], 350
cmm_LBB2_4:
        cmp dword[r14 + 12], 0
        jne cmm_LBB2_6
        mov dword[r14 + 12], 300
cmm_LBB2_6:
        cmp dword[r14 + 24], 0
        jne cmm_LBB2_8
        mov dword[r14 + 24], 52
cmm_LBB2_8:
        cmp dword[r14 + 28], 0
        jne cmm_LBB2_10
        mov dword[r14 + 28], 14604238
cmm_LBB2_10:
        mov ebx, -65536
        lea r12, [frame]
        mov qword[rbp - 56], r14
cmm_LBB2_11:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB2_12
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB2_31
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB2_31:
        mov esi, 2065
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB2_39
        test al, 16
        jne cmm_LBB2_37
        bt eax, 11
        jb cmm_LBB2_13
        and eax, 3
        cmp eax, 1
        jne cmm_LBB2_11
        push 2
        pop rdi
        call cmm_read_input
        mov rcx, qword[r14 + 40]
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
        mov r15d, dword[r14 + 8]
        lea eax, [r15 + rbx]
        cmp eax, -65535
        jb cmm_LBB2_39
        mov ecx, dword[r14 + 12]
        lea eax, [rcx + rbx]
        cmp eax, -65535
        jb cmm_LBB2_39
        mov rax, rcx
        imul rax, r15
        cmp rax, 480001
        jae cmm_LBB2_39
        mov eax, dword[r14]
        mov esi, dword[r14 + 4]
        mov r13d, dword[r14 + 28]
        mov r14, qword[r14 + 16]
        cmp dword[frame_w], r15d
        jne cmm_LBB2_20
        cmp dword[frame_h], ecx
        jne cmm_LBB2_20
        cmp dword[_ZL8cmm_left], eax
        jne cmm_LBB2_20
        cmp dword[_ZL7cmm_top], esi
        je cmm_LBB2_22
cmm_LBB2_20:
        mov rbx, rcx
        mov rdx, rcx
        shl rdx, 16
        or rdx, r15
        mov dword[rbp - 48], eax
        movzx eax, ax
        mov ecx, esi
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        mov dword[rbp - 44], esi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB2_39
        mov eax, dword[rbp - 48]
        mov dword[_ZL8cmm_left], eax
        mov eax, dword[rbp - 44]
        mov dword[_ZL7cmm_top], eax
        mov dword[frame_w], r15d
        mov dword[frame_h], ebx
        mov rcx, rbx
cmm_LBB2_22:
        mov qword[rbp - 64], rcx
        push -1
        pop rcx
cmm_LBB2_23:
        cmp byte[r14 + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB2_23
        xor ebx, ebx
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        mov eax, dword[frame_h]
        mov rcx, qword[rbp - 64]
        cmp ecx, eax
        cmovl eax, ecx
        mov ecx, dword[frame_w]
        cmp r15d, ecx
        cmovge r15d, ecx
        test r15d, r15d
        cmovle r15d, ebx
        test eax, eax
        cmovle eax, ebx
        xor edx, edx
        mov r14, qword[rbp - 56]
cmm_LBB2_25:
        cmp edx, eax
        je cmm_LBB2_41
        mov rsi, r15
        mov edi, ebx
cmm_LBB2_27:
        sub rsi, 1
        jb cmm_LBB2_28
        mov r8d, edi
        mov dword[r12 + 4*r8], r13d
        inc edi
        jmp cmm_LBB2_27
cmm_LBB2_28:
        inc edx
        add ebx, ecx
        jmp cmm_LBB2_25
cmm_LBB2_41:
        mov byte[_ZL9cmm_dirty], 1
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[r14 + 56], eax
        mov eax, dword[_ZL8cmm_left]
        mov dword[r14 + 60], eax
        mov eax, dword[_ZL7cmm_top]
        mov dword[r14 + 64], eax
        mov eax, dword[frame_w]
        mov dword[r14 + 68], eax
        mov eax, dword[frame_h]
        mov dword[r14 + 72], eax
        mov rax, qword[r14 + 48]
        test rax, rax
        mov ebx, -65536
        je cmm_LBB2_11
        call rax
        jmp cmm_LBB2_11
cmm_LBB2_37:
        mov rax, qword[r14 + 32]
        test rax, rax
        je cmm_LBB2_39
        push 1
        pop rdi
        call rax
cmm_LBB2_39:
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
        test esi, esi
        js cmm_LBB6_4
        cmp edi, dword[frame_w]
        jge cmm_LBB6_4
        mov eax, dword[frame_h]
        add eax, -16
        cmp esi, eax
        jg cmm_LBB6_4
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        mov edx, 16711680
        call cmm_text
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB6_4:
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
cmm_LBB12_1:
        cmp rcx, rdx
        je cmm_LBB12_2
        mov byte[rax + rdx + 16], 0
        add rdx, 24
        jmp cmm_LBB12_1
cmm_LBB12_2:
        imul r15, r15, 24
        xor r12d, r12d
cmm_LBB12_3:
        cmp r15, r12
        je cmm_LBB12_4
        cmp byte[r14 + r12 + 16], 1
        jne cmm_LBB12_9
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
cmm_LBB12_9:
        add r12, 24
        jmp cmm_LBB12_3
cmm_LBB12_4:
        test r14, r14
        je cmm_LBB12_6
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB12_6:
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
cmm_LBB13_1:
        movzx edx, byte[rax]
        test edx, edx
        je cmm_LBB13_3
        inc rax
        xor ecx, edx
        imul ecx, ecx, 16777619
        jmp cmm_LBB13_1
cmm_LBB13_3:
        mov edx, dword[rdi + 12]
        dec edx
        mov rdi, qword[rdi]
        xor r8d, r8d
        mov rax, rsi
        neg rax
        sbb r8d, r8d
cmm_LBB13_4:
        and ecx, edx
        imul r9, rcx, 24
        lea rax, [rdi + r9]
        cmp byte[rdi + r9 + 16], 1
        jne cmm_LBB13_13
        mov r9, qword[rax]
        test rsi, rsi
        je cmm_LBB13_14
        test r9, r9
        je cmm_LBB13_14
        xor r11d, r11d
cmm_LBB13_8:
        movzx r10d, byte[r9 + r11]
        mov bl, byte[rsi + r11]
        test r10d, r10d
        je cmm_LBB13_11
        cmp r10b, bl
        jne cmm_LBB13_11
        inc r11
        jmp cmm_LBB13_8
cmm_LBB13_14:
        cmp r9, 1
        mov r10d, r8d
        sbb r10d, -1
        jmp cmm_LBB13_12
cmm_LBB13_11:
        movzx r9d, bl
        sub r10d, r9d
cmm_LBB13_12:
        inc ecx
        test r10d, r10d
        jne cmm_LBB13_4
cmm_LBB13_13:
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
cmm_LBB14_1:
        cmp rcx, rdi
        jae cmm_LBB14_4
        cmp ebx, 22
        je cmm_LBB14_12
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB14_1
cmm_LBB14_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB14_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB14_11
cmm_LBB14_6:
        mov rdx, qword[_ZZL12cmm_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL12cmm_allocatemE6mapped]
        jbe cmm_LBB14_7
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL12cmm_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB14_12
        mov qword[_ZZL12cmm_allocatemE4base], rax
        mov rdx, qword[_ZZL12cmm_allocatemE4used]
        jmp cmm_LBB14_10
cmm_LBB14_7:
        mov rax, qword[_ZZL12cmm_allocatemE4base]
cmm_LBB14_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL12cmm_allocatemE4used], r14
cmm_LBB14_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB14_12:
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
cmm_LBB15_1:
        cmp rcx, rdx
        je cmm_LBB15_2
        mov byte[rax + rdx + 8], 0
        add rdx, 12
        jmp cmm_LBB15_1
cmm_LBB15_2:
        imul r15, r15, 12
        xor r12d, r12d
cmm_LBB15_3:
        cmp r15, r12
        je cmm_LBB15_4
        cmp byte[r14 + r12 + 8], 1
        jne cmm_LBB15_9
        lea r13, [r14 + r12]
        mov esi, dword[r13]
        mov rdi, rbx
        call _ZNK6CmmMapIjjE4findEj
        mov rcx, qword[r13]
        mov qword[rax], rcx
        mov ecx, dword[r13 + 8]
        mov dword[rax + 8], ecx
cmm_LBB15_9:
        add r12, 12
        jmp cmm_LBB15_3
cmm_LBB15_4:
        test r14, r14
        je cmm_LBB15_6
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB15_6:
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
cmm_LBB16_1:
        and ecx, edx
        imul r8, rcx, 12
        lea rax, [rdi + r8]
        cmp byte[rdi + r8 + 8], 1
        jne cmm_LBB16_3
        inc ecx
        cmp dword[rax], esi
        jne cmm_LBB16_1
cmm_LBB16_3:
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
_ZZL12cmm_allocatemE4used:
        rb 8
        align 8
_ZZL12cmm_allocatemE6mapped:
        rb 8
        align 8
_ZZL12cmm_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
