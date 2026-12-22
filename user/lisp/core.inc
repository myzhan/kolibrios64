; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 48], rdi
        lea rbx, [_ZZL16initFunctionLispvE5names.rel]
        xor r12d, r12d
        push 1
        pop r14
        lea r13, [_ZZL16initFunctionLispvE3ids]
        mov r15, rbx
cmm_LBB0_1:
        cmp r12, 9
        je cmm_LBB0_4
        movsxd rdi, dword[r15]
        add rdi, rbx
        mov esi, r14d
        call _ZL6lookupPKcb
        test rax, rax
        je cmm_LBB0_4
        movzx ecx, byte[r12 + r13]
        mov dword[rax + 8], 5
        mov qword[rax + 16], rcx
        inc r12
        add r15, 4
        jmp cmm_LBB0_1
cmm_LBB0_4:
        cmp qword[_ZL7problem], 0
        mov rbx, qword[rbp - 48]
        jne cmm_LBB0_11
        cmp byte[rbx], 0
        je cmm_LBB0_30
        push 34
        pop rdi
        lea rdx, [rbp - 88]
        push 40
        pop rcx
        mov rsi, rbx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB0_8
        test byte[rbp - 88], 24
        je cmm_LBB0_39
cmm_LBB0_8:
        lea rax, [cmm_L_str_14]
cmm_LBB0_9:
        mov qword[_ZL7problem], rax
cmm_LBB0_10:
        cmp qword[_ZL7problem], 0
        je cmm_LBB0_13
cmm_LBB0_11:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB0_13
        call _ZL11reportErrorv
cmm_LBB0_13:
        mov eax, dword[_ZL10blockCount]
        lea rcx, [_ZL6blocks]
        lea r14, [_ZL8cmm_bins]
cmm_LBB0_14:
        test rax, rax
        je cmm_LBB0_17
        dec rax
        mov dword[_ZL10blockCount], eax
        mov edx, eax
        mov rdx, qword[rcx + 8*rdx]
        test rdx, rdx
        je cmm_LBB0_14
        mov esi, dword[rdx - 16]
        mov rdi, qword[r14 + 8*rsi]
        mov qword[rdx], rdi
        mov qword[r14 + 8*rsi], rdx
        jmp cmm_LBB0_14
cmm_LBB0_17:
        cmp byte[_ZL12consoleReady], 1
        jne cmm_LBB0_29
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB0_20
        lea rdi, [cmm_L_str_42]
        push 4
        pop rsi
        call _ZL8con_sendPKhj
        jmp cmm_LBB0_29
cmm_LBB0_20:
        cmp byte[rbx], 0
        setne cl
        mov rax, qword[_ZL9con_state]
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB0_26
        and dword[_ZL9con_state+48], 0
        mov byte[_ZL9con_state+73], 1
cmm_LBB0_22:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB0_25
        call _ZL10con_getch2v
        cmp al, 27
        je cmm_LBB0_25
        movzx eax, al
        cmp eax, 13
        jne cmm_LBB0_22
cmm_LBB0_25:
        mov rax, qword[_ZL9con_state]
cmm_LBB0_26:
        test rax, rax
        je cmm_LBB0_28
        mov ecx, dword[rax - 16]
        mov rdx, qword[r14 + 8*rcx]
        mov qword[rax], rdx
        mov qword[r14 + 8*rcx], rax
cmm_LBB0_28:
        and qword[_ZL9con_state], 0
cmm_LBB0_29:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_30:
        call _ZL11consoleInitv
        lea rdi, [cmm_L_str]
        call _ZL16con_write_asciizPKc
        push 100
        pop r13
        lea r14, [cmm_L_str_1]
        lea r15, [_ZL4line]
        push 1
        pop r12
cmm_LBB0_31:
        sub r13d, 1
        jb cmm_LBB0_10
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB0_10
        mov rdi, r14
        call _ZL16con_write_asciizPKc
        mov rdi, r15
        mov esi, 1002
        call _ZL8readLinePcj
        test al, al
        je cmm_LBB0_36
        cmp byte[_ZL4line], 10
        je cmm_LBB0_10
        mov rdi, r15
        call _ZL10cmm_lengthPKc
        mov rdi, r15
        mov esi, eax
        mov edx, r12d
        call _ZL9interpretPKcjb
cmm_LBB0_36:
        cmp qword[_ZL7problem], 0
        je cmm_LBB0_31
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB0_10
        call _ZL11reportErrorv
        and qword[_ZL7problem], 0
        jmp cmm_LBB0_31
cmm_LBB0_39:
        mov r15, qword[rbp - 56]
        cmp r15, 32769
        jb cmm_LBB0_41
        lea rax, [cmm_L_str_15]
        jmp cmm_LBB0_9
cmm_LBB0_41:
        lea rdi, [r15 + 1]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB0_47
        mov r14, rax
        mov byte[rax + r15], 0
        test r15, r15
        je cmm_LBB0_45
        push 31
        pop rdi
        mov rsi, rbx
        mov rdx, r14
        mov ecx, r15d
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB0_45
        lea rax, [cmm_L_str_16]
        jmp cmm_LBB0_49
cmm_LBB0_45:
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        cmp eax, r15d
        jne cmm_LBB0_48
        mov rdi, r14
        mov esi, r15d
        xor edx, edx
        call _ZL9interpretPKcjb
        jmp cmm_LBB0_50
cmm_LBB0_47:
        lea rax, [cmm_L_str_13]
        jmp cmm_LBB0_9
cmm_LBB0_48:
        lea rax, [cmm_L_str_17]
cmm_LBB0_49:
        mov qword[_ZL7problem], rax
cmm_LBB0_50:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        jmp cmm_LBB0_10
_ZL11consoleInitv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp byte[_ZL12consoleReady], 0
        jne cmm_LBB1_28
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB1_3
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB1_3:
        lea rdi, [_ZL9con_state]
        push 80
        pop rcx
        xor eax, eax
        rep stosb
        mov dword[_ZL9con_state+56], 7
        mov rax, -4294967294
        mov qword[_ZL9con_state+48], rax
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        sete byte[_ZL9con_state+72]
        je cmm_LBB1_27
        mov rax, 107374182480
        mov qword[_ZL9con_state+16], rax
        mov rax, 1288490188880
        mov qword[_ZL9con_state+8], rax
        mov edi, 48000
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB1_29
        mov qword[_ZL9con_state], rax
        mov ebx, dword[_ZL9con_state+16]
        shl ebx, 3
        mov eax, -65536
        lea ecx, [rbx + rax]
        cmp ecx, -65535
        jb cmm_LBB1_29
        mov r14d, dword[_ZL9con_state+20]
        shl r14d, 4
        add eax, r14d
        cmp eax, -65535
        jb cmm_LBB1_29
        mov eax, ebx
        mov edx, r14d
        mov rcx, rdx
        imul rcx, rax
        cmp rcx, 480000
        ja cmm_LBB1_29
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB1_29
        cmp dword[frame_w], ebx
        jne cmm_LBB1_13
        cmp dword[frame_h], r14d
        jne cmm_LBB1_13
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB1_13
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB1_15
cmm_LBB1_13:
        shl rdx, 16
        or rdx, rax
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 3277000
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB1_29
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], ebx
        mov dword[frame_h], r14d
cmm_LBB1_15:
        lea rdx, [cmm_L_str_18]
        xor r15d, r15d
        push 13
        pop rdi
        push 35
        pop rsi
        push 16
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov eax, dword[frame_h]
        cmp r14d, eax
        cmovl eax, r14d
        mov ecx, dword[frame_w]
        cmp ebx, ecx
        cmovge ebx, ecx
        test ebx, ebx
        cmovle ebx, r15d
        test eax, eax
        cmovle eax, r15d
        lea rdx, [frame]
        xor esi, esi
cmm_LBB1_16:
        cmp esi, eax
        je cmm_LBB1_21
        mov rdi, rbx
        mov r8d, r15d
cmm_LBB1_18:
        sub rdi, 1
        jb cmm_LBB1_19
        mov r9d, r8d
        and dword[rdx + 4*r9], 0
        inc r8d
        jmp cmm_LBB1_18
cmm_LBB1_19:
        inc esi
        add r15d, ecx
        jmp cmm_LBB1_16
cmm_LBB1_21:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB1_23
        lea rdi, [cmm_L_str_20]
        push 1
        pop rsi
        call _ZL8con_sendPKhj
        jmp cmm_LBB1_27
cmm_LBB1_23:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB1_27
        mov r14d, dword[_ZL9con_state+12]
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB1_25:
        cmp r14d, ebx
        je cmm_LBB1_26
        mov edi, ebx
        call _ZL13con_clear_rowi
        inc ebx
        jmp cmm_LBB1_25
cmm_LBB1_26:
        mov byte[_ZL9con_state+73], 1
cmm_LBB1_27:
        mov byte[_ZL12consoleReady], 1
cmm_LBB1_28:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB1_29:
        call _ZL11ExitProcessv
_ZL16con_write_asciizPKc:
        test rdi, rdi
        je cmm_LBB2_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_lengthPKc
        mov rdi, rbx
        mov esi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL16con_write_stringPKcj
cmm_LBB2_1:
        ret
_ZL8readLinePcj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], esi
        lea rdx, [cmm_L_str_22]
        test rdi, rdi
        je cmm_LBB3_11
        mov rbx, rdi
        mov byte[rdi], 0
        xor r13d, r13d
        lea r15, [cmm_L_str_25]
cmm_LBB3_2:
        call _ZL10con_getch2v
        test eax, eax
        je cmm_LBB3_3
        mov r12d, eax
        mov byte[rbp - 41], r12b
        shl eax, 24
        mov r14d, r13d
        cmp eax, 134217728
        je cmm_LBB3_13
        cmp eax, 452984832
        je cmm_LBB3_13
        cmp eax, 218103808
        je cmm_LBB3_7
        test r12b, -32
        sete cl
        cmp eax, 150994944
        setne al
        test cl, al
        jne cmm_LBB3_2
        lea eax, [r13 + 1]
        cmp eax, dword[rbp - 48]
        jae cmm_LBB3_2
        mov byte[rbx + r14], r12b
        mov r14d, eax
        mov eax, eax
        mov byte[rbx + rax], 0
        lea rdi, [rbp - 41]
        push 1
        pop rsi
        call _ZL16con_write_stringPKcj
        mov r13d, r14d
        jmp cmm_LBB3_2
cmm_LBB3_13:
        test r13d, r13d
        je cmm_LBB3_14
        dec r14
cmm_LBB3_16:
        mov byte[rbx + r14], 0
        mov rdi, r15
        call _ZL16con_write_asciizPKc
        add r14, -1
        setb al
        dec r13d
        cmp r12b, 8
        je cmm_LBB3_2
        test al, al
        je cmm_LBB3_2
        jmp cmm_LBB3_16
cmm_LBB3_14:
        xor r13d, r13d
        jmp cmm_LBB3_2
cmm_LBB3_3:
        lea rdx, [cmm_L_str_22]
cmm_LBB3_11:
        mov qword[_ZL7problem], rdx
        xor eax, eax
cmm_LBB3_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB3_7:
        lea eax, [r13 + 1]
        cmp eax, dword[rbp - 48]
        jae cmm_LBB3_9
        mov byte[rbx + r14], 10
        mov r13d, eax
cmm_LBB3_9:
        mov eax, r13d
        mov byte[rbx + rax], 0
        lea rdi, [cmm_L_str_24]
        call _ZL16con_write_asciizPKc
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        lea rdx, [cmm_L_str_23]
        test eax, eax
        je cmm_LBB3_11
        mov ecx, eax
        dec ecx
        mov al, 1
        cmp byte[rbx + rcx], 10
        jne cmm_LBB3_11
        jmp cmm_LBB3_12
_ZL9interpretPKcjb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov qword[_ZL6cursor], rdi
        call _ZL9peekTokenv
        test al, al
        je cmm_LBB4_18
        add r14d, r14d
        mov edi, r14d
        call _ZL12reserveBytesj
        mov qword[_ZL5token], rax
        test rax, rax
        je cmm_LBB4_18
        mov rax, qword[_ZL6cursor]
        mov cl, byte[rax]
        cmp cl, 41
        jne cmm_LBB4_4
        lea rax, [cmm_L_str_26]
cmm_LBB4_17:
        mov qword[_ZL7problem], rax
        jmp cmm_LBB4_18
cmm_LBB4_4:
        test bl, bl
        je cmm_LBB4_9
        xor edi, edi
        call _ZL4treej
        mov r14d, eax
        test rdx, rdx
        je cmm_LBB4_13
        mov r15, rdx
        cmp qword[rdx + 16], 0
        jne cmm_LBB4_14
        cmp dword[r15], 4
        jne cmm_LBB4_14
        mov r15, qword[r15 + 8]
        push 4
        pop r14
        jmp cmm_LBB4_14
cmm_LBB4_9:
        cmp cl, 40
        jne cmm_LBB4_11
        inc rax
        mov qword[_ZL6cursor], rax
        push 1
        pop rdi
        call _ZL4treej
        jmp cmm_LBB4_12
cmm_LBB4_11:
        call _ZL4atomv
cmm_LBB4_12:
        mov r14d, eax
        mov r15, rdx
        jmp cmm_LBB4_14
cmm_LBB4_13:
        xor r15d, r15d
cmm_LBB4_14:
        cmp qword[_ZL7problem], 0
        je cmm_LBB4_15
cmm_LBB4_18:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB4_15:
        call _ZL9peekTokenv
        test al, al
        je cmm_LBB4_19
        lea rax, [cmm_L_str_27]
        jmp cmm_LBB4_17
cmm_LBB4_19:
        mov edi, r14d
        mov rsi, r15
        call _ZL4lisp5Value
        test bl, bl
        je cmm_LBB4_18
        cmp qword[_ZL7problem], 0
        jne cmm_LBB4_18
        mov edi, eax
        mov rsi, rdx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL7display5Value
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB5_1
        push -1
        pop rax
cmm_LBB5_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB5_3
        jmp cmm_LBB5_4
cmm_LBB5_1:
        xor eax, eax
cmm_LBB5_4:
        pop rbp
        ret
_ZL11reportErrorv:
        push rbp
        mov rbp, rsp
        call _ZL11consoleInitv
        mov rdi, qword[_ZL7problem]
        call _ZL16con_write_asciizPKc
        lea rdi, [cmm_L_str_24]
        pop rbp
        jmp _ZL16con_write_asciizPKc
_ZL6lookupPKcb:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor edx, edx
        mov rax, rdi
cmm_LBB7_1:
        mov cl, byte[rax]
        movzx edx, dl
        test cl, cl
        je cmm_LBB7_2
        imul edx, edx, 33
        add cl, dl
        inc rax
        mov edx, ecx
        jmp cmm_LBB7_1
cmm_LBB7_2:
        lea rax, [_ZL7symbols]
        lea r14, [rax + 8*rdx]
        xor ecx, ecx
        test rbx, rbx
        setne cl
        mov rax, r14
cmm_LBB7_3:
        mov rax, qword[rax]
        test rax, rax
        je cmm_LBB7_13
        mov rdx, qword[rax]
        test rbx, rbx
        je cmm_LBB7_19
        test rdx, rdx
        je cmm_LBB7_19
        xor r8d, r8d
cmm_LBB7_7:
        movzx edi, byte[rbx + r8]
        mov r9b, byte[rdx + r8]
        test edi, edi
        je cmm_LBB7_10
        cmp dil, r9b
        jne cmm_LBB7_10
        inc r8
        jmp cmm_LBB7_7
cmm_LBB7_19:
        cmp rdx, 1
        mov edi, ecx
        adc edi, -1
        jmp cmm_LBB7_11
cmm_LBB7_10:
        movzx edx, r9b
        sub edi, edx
cmm_LBB7_11:
        test edi, edi
        je cmm_LBB7_17
        add rax, 24
        jmp cmm_LBB7_3
cmm_LBB7_13:
        test sil, sil
        je cmm_LBB7_14
        push 32
        pop rdi
        call _ZL12reserveBytesj
        test rax, rax
        je cmm_LBB7_14
        mov qword[rax], rbx
        mov rcx, qword[r14]
        mov qword[rax + 24], rcx
        mov qword[r14], rax
        jmp cmm_LBB7_17
cmm_LBB7_14:
        xor eax, eax
cmm_LBB7_17:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL12reserveBytesj:
        cmp edi, 65537
        jb cmm_LBB8_3
        lea rax, [cmm_L_str_11]
        mov qword[_ZL7problem], rax
        xor eax, eax
        ret
cmm_LBB8_3:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        add ebx, 7
        and ebx, 262136
        mov ecx, dword[_ZL9available]
        mov edx, dword[_ZL10blockCount]
        cmp ebx, ecx
        jbe cmm_LBB8_4
        cmp edx, 64
        jne cmm_LBB8_8
        lea rax, [cmm_L_str_12]
        jmp cmm_LBB8_7
cmm_LBB8_4:
        dec edx
        jmp cmm_LBB8_10
cmm_LBB8_8:
        mov edi, 65536
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB8_12
        mov edx, dword[_ZL10blockCount]
        lea ecx, [rdx + 1]
        mov dword[_ZL10blockCount], ecx
        lea rcx, [_ZL6blocks]
        mov qword[rcx + 8*rdx], rax
        mov ecx, 65536
cmm_LBB8_10:
        mov eax, edx
        lea rdx, [_ZL6blocks]
        mov rax, qword[rdx + 8*rax]
        mov edx, ecx
        sub rax, rdx
        add rax, 65536
        sub ecx, ebx
        mov dword[_ZL9available], ecx
        jmp cmm_LBB8_11
cmm_LBB8_12:
        lea rax, [cmm_L_str_13]
cmm_LBB8_7:
        mov qword[_ZL7problem], rax
        xor eax, eax
cmm_LBB8_11:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL16cmm_try_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
        xor ebx, ebx
cmm_LBB9_1:
        cmp rcx, rdi
        jae cmm_LBB9_4
        cmp ebx, 22
        je cmm_LBB9_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB9_1
cmm_LBB9_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB9_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB9_11
cmm_LBB9_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB9_7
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
        js cmm_LBB9_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB9_10
cmm_LBB9_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB9_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB9_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB9_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB9_11
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL8con_sendPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        push 14
        pop r15
        push 1
        pop r12
cmm_LBB12_1:
        test ebx, ebx
        je cmm_LBB12_4
        mov ecx, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB12_3
        sub ebx, eax
        add r14, rax
        jmp cmm_LBB12_1
cmm_LBB12_3:
        or byte[_ZL9con_state+57], 2
cmm_LBB12_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL13con_clear_rowi:
        push rbp
        mov rbp, rsp
        call _ZL8con_linei
        mov ecx, dword[_ZL9con_state+8]
        mov edx, dword[_ZL9con_state+56]
        shl edx, 8
        or edx, 32
        xor esi, esi
        test ecx, ecx
        cmovle ecx, esi
cmm_LBB13_1:
        cmp rcx, rsi
        je cmm_LBB13_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB13_1
cmm_LBB13_2:
        pop rbp
        ret
_ZL8con_linei:
        push rbp
        mov rbp, rsp
        mov eax, edi
        add eax, dword[_ZL9con_state+44]
        cdq
        idiv dword[_ZL9con_state+12]
        movsxd rcx, dword[_ZL9con_state+8]
        movsxd rax, edx
        imul rax, rcx
        add rax, rax
        add rax, qword[_ZL9con_state]
        pop rbp
        ret
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB15_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov rbx, rdi
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB15_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB15_3:
        cmp r15, r12
        je cmm_LBB15_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB15_9
        lea eax, [rsi + 1]
        jmp cmm_LBB15_12
cmm_LBB15_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB15_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB15_11:
        mov edx, ecx
        shr edx, 6
        and edx, 63
        movzx edi, ax
        or edi, edx
        mov edx, esi
        mov eax, esi
        inc esi
        mov byte[rbp + rdx - 304], dil
        and cl, 63
        or cl, -128
        add eax, 2
cmm_LBB15_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB15_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB15_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB15_3
cmm_LBB15_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB15_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_21]
        push 1
        pop r15
cmm_LBB15_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB15_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB15_34
        cmp eax, 8
        je cmm_LBB15_25
        cmp eax, 9
        je cmm_LBB15_31
        cmp eax, 10
        je cmm_LBB15_24
        cmp eax, 13
        jne cmm_LBB15_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB15_36
cmm_LBB15_34:
        shl r14d, 8
        or r14d, eax
        mov r12d, dword[_ZL9con_state+28]
        mov edi, r12d
        call _ZL8con_linei
        movsxd rcx, dword[_ZL9con_state+24]
        mov word[rax + 2*rcx], r14w
        lea eax, [rcx + 1]
        mov dword[_ZL9con_state+24], eax
        cmp eax, dword[_ZL9con_state+8]
        jne cmm_LBB15_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB15_36
cmm_LBB15_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB15_32:
        test r14d, r14d
        je cmm_LBB15_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB15_32
cmm_LBB15_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB15_36
cmm_LBB15_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB15_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB15_30
cmm_LBB15_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB15_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB15_30
cmm_LBB15_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB15_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB15_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_21]
cmm_LBB15_37:
        inc r13
        jmp cmm_LBB15_17
cmm_LBB15_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB15_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB15_6:
        ret
_ZL10con_followv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[_ZL9con_state+28]
        mov ebx, dword[_ZL9con_state+12]
        cmp eax, ebx
        jl cmm_LBB16_2
        mov eax, dword[_ZL9con_state+44]
        inc eax
        cdq
        idiv ebx
        mov dword[_ZL9con_state+44], edx
        dec ebx
        mov dword[_ZL9con_state+28], ebx
        mov edi, ebx
        call _ZL13con_clear_rowi
        mov eax, ebx
cmm_LBB16_2:
        cmp eax, dword[_ZL9con_state+40]
        jle cmm_LBB16_4
        mov dword[_ZL9con_state+40], eax
cmm_LBB16_4:
        mov ecx, dword[_ZL9con_state+36]
        cmp eax, ecx
        jge cmm_LBB16_6
        mov dword[_ZL9con_state+36], eax
        mov ecx, eax
cmm_LBB16_6:
        mov edx, dword[_ZL9con_state+20]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB16_8
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+36], eax
cmm_LBB16_8:
        mov eax, dword[_ZL9con_state+24]
        mov ecx, dword[_ZL9con_state+32]
        cmp eax, ecx
        jge cmm_LBB16_10
        mov dword[_ZL9con_state+32], eax
        mov ecx, eax
cmm_LBB16_10:
        mov edx, dword[_ZL9con_state+16]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB16_12
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+32], eax
cmm_LBB16_12:
        mov byte[_ZL9con_state+73], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10con_getch2v:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call _ZL8con_readb
        or dword[_ZL9con_state+52], -1
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        pop rbp
        ret
_ZL8con_readb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r13d, dword[_ZL9con_state+52]
        test r13d, r13d
        jns cmm_LBB18_35
        push -1
        pop rax
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB18_2
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB18_4
        xor dil, 1
        movzx ebx, dil
        push 14
        pop r14
        lea r15, [rbp - 41]
        push 1
        pop r12
        push 63
        pop r13
cmm_LBB18_21:
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        mov rcx, r12
        mov r8, rbx
        call cmm_call
        cmp rax, 1
        jne cmm_LBB18_22
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB18_36
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB18_36
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB18_21
        jmp cmm_LBB18_28
cmm_LBB18_36:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB18_37
        lea ecx, [rax + 11]
        cmp cl, -52
        jbe cmm_LBB18_39
        cmp al, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp al, -32
        push 2
        pop rdx
        cmovb ecx, edx
        mov dword[_ZL9con_state+68], ecx
        dec ecx
        mov edx, r13d
        shr edx, cl
        mov dword[_ZL9con_state+64], ecx
        and edx, eax
        mov dword[_ZL9con_state+60], edx
        jmp cmm_LBB18_21
cmm_LBB18_4:
        movzx ebx, dil
        neg rbx
        lea r12, [cmm_font8]
        push 15
        pop r14
        mov r15, -9223372036854775792
        mov qword[rbp - 80], rbx
cmm_LBB18_5:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB18_10
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB18_10
        mov ecx, dword[_ZL9con_state+20]
        mov eax, dword[_ZL9con_state+36]
        mov qword[rbp - 88], rax
        movsxd rax, dword[_ZL9con_state+32]
        mov qword[rbp - 72], rax
        mov edx, dword[_ZL9con_state+16]
        mov eax, dword[frame_w]
        mov dword[rbp - 60], eax
        mov eax, dword[_ZL9con_state+24]
        mov dword[rbp - 52], eax
        mov eax, dword[_ZL9con_state+28]
        mov dword[rbp - 48], eax
        movsxd rax, dword[_ZL9con_state+48]
        push 16
        pop r15
        sub r15, rax
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        mov qword[rbp - 120], rdx
        test ecx, ecx
        cmovle ecx, eax
        mov qword[rbp - 96], rcx
        xor ebx, ebx
cmm_LBB18_8:
        cmp rbx, qword[rbp - 96]
        je cmm_LBB18_9
        mov rax, qword[rbp - 88]
        lea r14d, [rax + rbx]
        mov edi, r14d
        call _ZL8con_linei
        mov rcx, qword[rbp - 72]
        lea rax, [rax + 2*rcx]
        mov qword[rbp - 112], rax
        mov qword[rbp - 104], rbx
        mov rcx, rbx
        shl rcx, 4
        xor r14d, dword[rbp - 48]
        mov dword[rbp - 56], r14d
        lea rdx, [frame]
        xor r10d, r10d
cmm_LBB18_42:
        cmp r10, qword[rbp - 120]
        je cmm_LBB18_43
        mov rax, qword[rbp - 112]
        movzx eax, word[rax + 2*r10]
        movzx edi, al
        shl edi, 4
        mov esi, eax
        shr esi, 6
        and esi, 60
        lea r8, [_ZL11con_palette]
        mov r14d, dword[rsi + r8]
        shr eax, 12
        mov r9d, dword[r8 + 4*rax]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 128], r10
        add eax, r10d
        xor eax, dword[rbp - 52]
        or eax, dword[rbp - 56]
        sete r10b
        xor r11d, r11d
cmm_LBB18_45:
        cmp r11, 16
        je cmm_LBB18_46
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, r15
        setge bl
        and bl, r10b
        lea rax, [rdx + 4*rax]
        lea r13, [rdi + r11]
        xor esi, esi
cmm_LBB18_48:
        cmp rsi, 8
        je cmm_LBB18_49
        mov r8d, r14d
        test bl, bl
        jne cmm_LBB18_52
        movzx r8d, byte[r12 + r13]
        bt r8d, esi
        mov r8d, r14d
        cmovae r8d, r9d
cmm_LBB18_52:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB18_48
cmm_LBB18_49:
        inc r11
        jmp cmm_LBB18_45
cmm_LBB18_46:
        mov r10, qword[rbp - 128]
        inc r10
        add rdx, 32
        jmp cmm_LBB18_42
cmm_LBB18_43:
        mov rbx, qword[rbp - 104]
        inc rbx
        jmp cmm_LBB18_8
cmm_LBB18_9:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        mov rbx, qword[rbp - 80]
        push 15
        pop r14
        mov r15, -9223372036854775792
cmm_LBB18_10:
        mov esi, 2073
        mov rdi, r14
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, r15
        jne cmm_LBB18_23
        mov r13, rax
        test rax, rax
        je cmm_LBB18_24
        bt r13d, 11
        jae cmm_LBB18_14
        mov byte[_ZL9con_state+73], 1
cmm_LBB18_14:
        test r13b, 8
        je cmm_LBB18_16
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea eax, [rax + 2*rax]
        add eax, dword[_ZL9con_state+36]
        mov ecx, dword[_ZL9con_state+40]
        sub ecx, dword[_ZL9con_state+20]
        inc ecx
        cmp eax, ecx
        cmovl ecx, eax
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov dword[_ZL9con_state+36], ecx
        mov byte[_ZL9con_state+73], 1
cmm_LBB18_16:
        test r13b, 1
        je cmm_LBB18_5
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx r13d, cl
        lea ecx, [r13 - 128]
        cmp ecx, -127
        jb cmm_LBB18_5
        movzx eax, al
        cmp r13d, 1
        push 27
        pop rcx
        cmovne ecx, eax
        cmp r13d, 28
        push 13
        pop rax
        cmovne eax, ecx
        cmp r13d, 14
        push 8
        pop rcx
        cmovne ecx, eax
        shl r13d, 8
        or r13d, ecx
        jmp cmm_LBB18_19
cmm_LBB18_22:
        cmp rax, -12
        je cmm_LBB18_24
cmm_LBB18_23:
        or byte[_ZL9con_state+57], 2
cmm_LBB18_24:
        push -1
        pop rax
cmm_LBB18_2:
        mov r13d, eax
cmm_LBB18_35:
        mov eax, r13d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB18_37:
        cmp eax, 10
        push 13
        pop r13
        cmovne r13d, eax
cmm_LBB18_19:
        mov dword[_ZL9con_state+52], r13d
        jmp cmm_LBB18_35
cmm_LBB18_28:
        mov esi, dword[_ZL9con_state+68]
        cmp esi, 3
        sete cl
        cmp edx, 2048
        setb dl
        cmp esi, 4
        je cmm_LBB18_39
        and cl, dl
        jne cmm_LBB18_39
        mov ecx, 128
        xor edx, edx
        lea rsi, [_ZL11con_unicode]
cmm_LBB18_31:
        cmp rdx, 256
        je cmm_LBB18_39
        movzx edi, word[rdx + rsi]
        cmp eax, edi
        je cmm_LBB18_34
        inc ecx
        add rdx, 2
        jmp cmm_LBB18_31
cmm_LBB18_39:
        mov dword[_ZL9con_state+52], 63
        jmp cmm_LBB18_35
cmm_LBB18_34:
        mov dword[_ZL9con_state+52], ecx
        mov r13d, ecx
        jmp cmm_LBB18_35
_ZL9peekTokenv:
        push rbp
        mov rbp, rsp
        mov rcx, qword[_ZL6cursor]
        inc rcx
        mov rdx, 4294977024
cmm_LBB19_1:
        movzx eax, byte[rcx - 1]
        cmp rax, 32
        ja cmm_LBB19_4
        bt rdx, rax
        jae cmm_LBB19_4
        mov qword[_ZL6cursor], rcx
        inc rcx
        jmp cmm_LBB19_1
cmm_LBB19_4:
        pop rbp
        ret
_ZL4treej:
        cmp edi, 65
        jb cmm_LBB20_3
        lea rax, [cmm_L_str_28]
        mov qword[_ZL7problem], rax
        lea rdx, [cmm_L_str_30]
        push 2
        pop rax
        ret
cmm_LBB20_3:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        lea r12, [rbp - 48]
        and qword[r12], 0
        lea r14d, [rbx + 1]
cmm_LBB20_4:
        call _ZL9peekTokenv
        cmp al, 41
        je cmm_LBB20_8
        mov r13d, eax
        movzx eax, al
        test eax, eax
        je cmm_LBB20_6
        push 24
        pop rdi
        call _ZL12reserveBytesj
        test rax, rax
        je cmm_LBB20_16
        mov r15, rax
        and qword[rax + 16], 0
        mov qword[r12], rax
        cmp r13b, 40
        jne cmm_LBB20_14
        inc qword[_ZL6cursor]
        mov edi, r14d
        call _ZL4treej
        jmp cmm_LBB20_15
cmm_LBB20_14:
        call _ZL4atomv
cmm_LBB20_15:
        mov r12, r15
        add r12, 16
        mov dword[r15], eax
        mov qword[r15 + 8], rdx
        cmp qword[_ZL7problem], 0
        je cmm_LBB20_4
        jmp cmm_LBB20_16
cmm_LBB20_6:
        test ebx, ebx
        je cmm_LBB20_16
        lea rax, [cmm_L_str_29]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB20_16
cmm_LBB20_8:
        test ebx, ebx
        jne cmm_LBB20_10
        lea rax, [cmm_L_str_26]
        mov qword[_ZL7problem], rax
cmm_LBB20_10:
        inc qword[_ZL6cursor]
cmm_LBB20_16:
        mov rdx, qword[rbp - 48]
        push 4
        pop rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4atomv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, qword[_ZL6cursor]
        mov cl, byte[r15]
        mov rbx, qword[_ZL5token]
        cmp cl, 34
        jne cmm_LBB21_17
        inc r15
        mov qword[_ZL6cursor], r15
        lea r12, [rbx + 1]
cmm_LBB21_2:
        movzx eax, byte[r15]
        test eax, eax
        je cmm_LBB21_26
        cmp eax, 34
        je cmm_LBB21_30
        lea rcx, [r15 + 1]
        mov qword[_ZL6cursor], rcx
        cmp al, 92
        jne cmm_LBB21_16
        movsx eax, byte[rcx]
        test eax, eax
        je cmm_LBB21_26
        lea rcx, [r15 + 2]
        mov qword[_ZL6cursor], rcx
        lea edx, [rax - 110]
        ror edx, 1
        cmp edx, 5
        je cmm_LBB21_13
        cmp edx, 2
        je cmm_LBB21_11
        cmp edx, 3
        je cmm_LBB21_12
        test edx, edx
        jne cmm_LBB21_16
        mov al, 13
        jmp cmm_LBB21_16
cmm_LBB21_11:
        mov al, 10
        jmp cmm_LBB21_16
cmm_LBB21_12:
        mov al, 9
        jmp cmm_LBB21_16
cmm_LBB21_13:
        movsx edi, byte[rcx]
        call _ZL8hexDigitc
        test eax, eax
        js cmm_LBB21_33
        mov r14d, eax
        movsx edi, byte[r15 + 3]
        call _ZL8hexDigitc
        test eax, eax
        js cmm_LBB21_33
        shl eax, 4
        add eax, r14d
        add r15, 4
        mov qword[_ZL6cursor], r15
        mov rcx, r15
cmm_LBB21_16:
        mov qword[_ZL5token], r12
        mov byte[r12 - 1], al
        inc r12
        mov r15, rcx
        jmp cmm_LBB21_2
cmm_LBB21_17:
        lea rax, [rbx + 1]
        inc r15
        mov rdx, 4294977025
cmm_LBB21_18:
        movzx esi, cl
        cmp sil, 32
        ja cmm_LBB21_20
        bt rdx, rsi
        jb cmm_LBB21_22
cmm_LBB21_20:
        mov edi, ecx
        and dil, -2
        cmp dil, 40
        je cmm_LBB21_22
        mov qword[_ZL6cursor], r15
        lea edi, [rcx - 97]
        add cl, -32
        cmp dil, 26
        movzx ecx, cl
        cmovb esi, ecx
        mov qword[_ZL5token], rax
        mov byte[rax - 1], sil
        mov cl, byte[r15]
        inc rax
        inc r15
        jmp cmm_LBB21_18
cmm_LBB21_22:
        mov qword[_ZL5token], rax
        mov byte[rax - 1], 0
        mov al, byte[rbx]
        xor edx, edx
        cmp al, 45
        sete dl
        mov cl, byte[rbx + rdx]
        lea esi, [rcx - 58]
        cmp sil, -10
        jb cmm_LBB21_28
        lea rsi, [rdx + rbx]
        inc rsi
        xor edx, edx
cmm_LBB21_24:
        add cl, -48
        cmp cl, 9
        ja cmm_LBB21_29
        imul edi, edx, 10
        movzx edx, cl
        add edx, edi
        mov cl, byte[rsi]
        inc rsi
        jmp cmm_LBB21_24
cmm_LBB21_26:
        lea rax, [cmm_L_str_32]
cmm_LBB21_27:
        mov qword[_ZL7problem], rax
        lea rbx, [cmm_L_str_30]
cmm_LBB21_28:
        push 2
        jmp cmm_LBB21_31
cmm_LBB21_29:
        mov ebx, edx
        neg ebx
        cmp al, 45
        cmovne ebx, edx
        push 3
        jmp cmm_LBB21_31
cmm_LBB21_30:
        inc r15
        mov qword[_ZL6cursor], r15
        mov qword[_ZL5token], r12
        mov byte[r12 - 1], 0
        push 1
cmm_LBB21_31:
        pop rax
        mov rdx, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB21_33:
        lea rax, [cmm_L_str_31]
        jmp cmm_LBB21_27
_ZL4lisp5Value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rsi
        push 2
        pop rbx
        cmp edi, 4
        je cmm_LBB22_4
        cmp edi, 2
        jne cmm_LBB22_8
        mov rdi, r15
        xor esi, esi
        call _ZL6lookupPKcb
        mov r12, r15
        test rax, rax
        je cmm_LBB22_10
        mov ebx, dword[rax + 8]
        mov r12, qword[rax + 16]
        jmp cmm_LBB22_10
cmm_LBB22_4:
        lea r12, [cmm_L_str_30]
        test r15, r15
        je cmm_LBB22_10
        mov edi, dword[r15]
        cmp edi, 2
        je cmm_LBB22_11
        cmp edi, 4
        jne cmm_LBB22_10
        mov rsi, qword[r15 + 8]
        jmp cmm_LBB22_13
cmm_LBB22_8:
        mov ebx, edi
cmm_LBB22_9:
        mov r12, r15
cmm_LBB22_10:
        mov eax, ebx
        mov rdx, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB22_11:
        mov rsi, qword[r15 + 8]
        cmp byte[rsi], 39
        jne cmm_LBB22_13
        push 4
        pop rbx
        jmp cmm_LBB22_9
cmm_LBB22_13:
        call _ZL4lisp5Value
        mov r14, rdx
        mov dword[rbp - 44], eax
        cmp eax, 5
        sete al
        cmp rdx, 5
        sete r13b
        and r13b, al
        add r15, 16
        mov rax, qword[_ZL7problem]
        mov r12, r15
        mov ebx, r13d
cmm_LBB22_14:
        mov r12, qword[r12]
        test r12, r12
        je cmm_LBB22_20
        test rax, rax
        jne cmm_LBB22_20
        mov edi, dword[r12]
        cmp edi, 2
        sete al
        test bl, al
        je cmm_LBB22_18
        xor eax, eax
        jmp cmm_LBB22_19
cmm_LBB22_18:
        mov rsi, qword[r12 + 8]
        call _ZL4lisp5Value
        mov dword[r12], eax
        mov qword[r12 + 8], rdx
        mov rax, qword[_ZL7problem]
cmm_LBB22_19:
        xor bl, r13b
        add r12, 16
        jmp cmm_LBB22_14
cmm_LBB22_20:
        lea r12, [cmm_L_str_30]
        push 2
        pop rbx
        test rax, rax
        jne cmm_LBB22_10
        cmp dword[rbp - 44], 5
        jne cmm_LBB22_10
        mov r15, qword[r15]
        lea rax, [r14 - 6]
        cmp rax, 2
        jb cmm_LBB22_35
        push 1
        pop r13
        cmp r14, 1
        je cmm_LBB22_61
        cmp r14, 2
        je cmm_LBB22_53
        cmp r14, 3
        je cmm_LBB22_41
        cmp r14, 4
        je cmm_LBB22_51
        cmp r14, 8
        je cmm_LBB22_45
        cmp r14, 5
        jne cmm_LBB22_66
        push 1
        pop r14
cmm_LBB22_30:
        test r15, r15
        je cmm_LBB22_66
        cmp qword[r15 + 16], 0
        je cmm_LBB22_63
        mov eax, dword[r15]
        dec eax
        cmp eax, 2
        jae cmm_LBB22_63
        mov rdi, qword[r15 + 8]
        mov esi, r14d
        call _ZL6lookupPKcb
        test rax, rax
        je cmm_LBB22_66
        mov rcx, qword[r15 + 16]
        mov rdx, qword[rcx]
        mov rcx, qword[rcx + 8]
        mov qword[rax + 16], rcx
        mov qword[rax + 8], rdx
        mov rax, qword[r15 + 16]
        mov r15, qword[rax + 16]
        jmp cmm_LBB22_30
cmm_LBB22_35:
        xor eax, eax
cmm_LBB22_36:
        test r15, r15
        je cmm_LBB22_40
        xor ecx, ecx
        cmp dword[r15], 3
        jne cmm_LBB22_39
        mov ecx, dword[r15 + 8]
cmm_LBB22_39:
        mov edx, ecx
        neg edx
        cmp r14, 6
        cmove edx, ecx
        add eax, edx
        mov r15, qword[r15 + 16]
        jmp cmm_LBB22_36
cmm_LBB22_40:
        mov r12d, eax
        push 3
        pop r13
        jmp cmm_LBB22_68
cmm_LBB22_41:
        call _ZL11consoleInitv
cmm_LBB22_42:
        test r15, r15
        je cmm_LBB22_44
        mov edi, dword[r15]
        mov rsi, qword[r15 + 8]
        call _ZL7display5Value
        mov r15, qword[r15 + 16]
        jmp cmm_LBB22_42
cmm_LBB22_44:
        lea rdi, [cmm_L_str_24]
        call _ZL16con_write_asciizPKc
        jmp cmm_LBB22_66
cmm_LBB22_45:
        test r15, r15
        je cmm_LBB22_64
        lea r12, [cmm_L_str_37]
        lea rax, [cmm_L_str_30]
        mov rcx, r15
cmm_LBB22_47:
        mov rcx, qword[rcx + 16]
        test rcx, rcx
        je cmm_LBB22_67
        mov edx, dword[rcx]
        cmp edx, dword[r15]
        jne cmm_LBB22_50
        mov rdx, qword[rcx + 8]
        cmp rdx, qword[r15 + 8]
        je cmm_LBB22_47
cmm_LBB22_50:
        mov r13d, ebx
        mov r12, rax
        jmp cmm_LBB22_68
cmm_LBB22_51:
        call _ZL11consoleInitv
        push 102
        pop rdi
        call _ZL12reserveBytesj
        test rax, rax
        je cmm_LBB22_66
        mov r12, rax
        push 102
        pop rsi
        mov rdi, rax
        call _ZL8readLinePcj
        test al, al
        je cmm_LBB22_66
        jmp cmm_LBB22_68
cmm_LBB22_53:
        test r15, r15
        je cmm_LBB22_62
        cmp dword[r15], 3
        jne cmm_LBB22_62
        mov r15d, dword[r15 + 8]
        test r15d, r15d
        js cmm_LBB22_62
        push 25
        pop r12
        push 15
        pop r14
cmm_LBB22_57:
        test r15d, r15d
        je cmm_LBB22_66
        cmp r15d, 25
        mov r13d, r12d
        cmovb r13d, r15d
        cmp byte[_ZL12consoleReady], 1
        jne cmm_LBB22_60
        xor edi, edi
        call _ZL8con_readb
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB22_66
cmm_LBB22_60:
        mov edx, r13d
        mov rdi, r14
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        sub r15d, r13d
        jmp cmm_LBB22_57
cmm_LBB22_61:
        lea r12, [cmm_L_str_33]
        jmp cmm_LBB22_68
cmm_LBB22_62:
        lea rax, [cmm_L_str_34]
        jmp cmm_LBB22_65
cmm_LBB22_63:
        lea rax, [cmm_L_str_35]
        jmp cmm_LBB22_65
cmm_LBB22_64:
        lea rax, [cmm_L_str_36]
cmm_LBB22_65:
        mov qword[_ZL7problem], rax
cmm_LBB22_66:
        lea r12, [cmm_L_str_30]
cmm_LBB22_67:
        mov r13d, ebx
cmm_LBB22_68:
        mov ebx, r13d
        jmp cmm_LBB22_10
_ZL7display5Value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        lea eax, [rdi - 1]
        cmp eax, 2
        jb cmm_LBB23_4
        cmp edi, 3
        je cmm_LBB23_6
        cmp edi, 5
        jne cmm_LBB23_20
        lea rdi, [cmm_L_str_39]
        jmp cmm_LBB23_5
cmm_LBB23_4:
        mov rdi, rsi
cmm_LBB23_5:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL16con_write_asciizPKc
cmm_LBB23_6:
        movsxd rax, esi
        mov qword[rbp - 128], rax
        xor ebx, ebx
        mov byte[rbp - 120], bl
        and qword[rbp - 112], 0
        mov byte[rbp - 104], bl
        lea r14, [cmm_L_str_38]
cmm_LBB23_7:
        lea r15, [cmm_L_str_40]
        mov r12, r14
cmm_LBB23_8:
        mov al, byte[r12]
        test al, al
        je cmm_LBB23_20
        lea r14, [r12 + 2]
        xor r13d, r13d
cmm_LBB23_10:
        test al, al
        je cmm_LBB23_13
        movzx ecx, al
        cmp ecx, 37
        je cmm_LBB23_13
        mov al, byte[r12 + r13 + 1]
        inc r13
        inc r14
        jmp cmm_LBB23_10
cmm_LBB23_13:
        test r13, r13
        je cmm_LBB23_15
        mov rdi, r12
        mov esi, r13d
        call _ZL16con_write_stringPKcj
        mov al, byte[r12 + r13]
cmm_LBB23_15:
        test al, al
        je cmm_LBB23_20
        mov sil, byte[r12 + r13 + 1]
        cmp sil, 37
        jne cmm_LBB23_18
        mov rdi, r15
        call _ZL16con_write_asciizPKc
        add r12, r13
        add r12, 2
        jmp cmm_LBB23_8
cmm_LBB23_18:
        cmp rbx, 1
        je cmm_LBB23_19
        mov rax, rbx
        shl rax, 4
        mov rcx, qword[rbp + rax - 128]
        mov dl, byte[rbp + rax - 120]
        cmp sil, 48
        sete r9b
        shl r9b, 4
        or r9b, 32
        mov byte[rbp - 42], r9b
        xor r15d, r15d
        mov eax, esi
cmm_LBB23_22:
        lea edi, [rax - 48]
        cmp dil, 9
        ja cmm_LBB23_24
        imul eax, r15d, 10
        movzx edi, dil
        add edi, eax
        cmp r15d, 256
        cmovb r15d, edi
        mov al, byte[r14]
        inc r14
        jmp cmm_LBB23_22
cmm_LBB23_24:
        mov edi, 256
        cmp r15d, edi
        cmovae r15d, edi
        test al, al
        je cmm_LBB23_20
        cmp al, 99
        je cmm_LBB23_28
        movzx r8d, al
        cmp r8d, 115
        jne cmm_LBB23_29
        test dl, 1
        lea rax, [cmm_L_str_41]
        mov r13, rax
        cmovne r13, rcx
        test rcx, rcx
        cmove r13, rax
        mov rdi, r13
        call _ZL10cmm_lengthPKc
        mov r12d, eax
        mov byte[rbp - 42], 32
        mov byte[rbp - 41], 32
        jmp cmm_LBB23_41
cmm_LBB23_28:
        mov byte[rbp - 41], r9b
        mov byte[rbp - 63], cl
        lea r13, [rbp - 63]
cmm_LBB23_40:
        lea rax, [rbp - 62]
        mov r12d, eax
        sub r12d, r13d
cmm_LBB23_41:
        xor r11d, r11d
cmm_LBB23_42:
        inc rbx
        mov qword[rbp - 56], rbx
        mov dword[rbp - 48], r11d
        movzx ebx, r11b
        add ebx, r12d
cmm_LBB23_43:
        cmp r15d, ebx
        jbe cmm_LBB23_45
        lea rdi, [rbp - 42]
        push 1
        pop rsi
        call _ZL16con_write_stringPKcj
        dec r15d
        jmp cmm_LBB23_43
cmm_LBB23_45:
        cmp byte[rbp - 41], 48
        sete al
        mov ecx, dword[rbp - 48]
        xor cl, 1
        or cl, al
        jne cmm_LBB23_47
        lea rdi, [cmm_L_str_9]
        call _ZL16con_write_asciizPKc
cmm_LBB23_47:
        mov rdi, r13
        mov esi, r12d
        call _ZL16con_write_stringPKcj
        mov rbx, qword[rbp - 56]
        jmp cmm_LBB23_7
cmm_LBB23_29:
        lea edx, [r8 - 88]
        cmp edx, 32
        mov byte[rbp - 41], r9b
        ja cmm_LBB23_39
        mov rdi, 4831973377
        bt rdi, rdx
        jae cmm_LBB23_39
        lea edx, [rax - 88]
        test dl, -33
        push 10
        pop rdi
        push 16
        pop rdx
        cmove edi, edx
        cmp al, 105
        je cmm_LBB23_34
        cmp r8d, 100
        jne cmm_LBB23_33
cmm_LBB23_34:
        mov r11d, ecx
        shr r11d, 31
        mov edx, ecx
        neg edx
        cmovs edx, ecx
        mov ecx, edx
        jmp cmm_LBB23_35
cmm_LBB23_33:
        xor r11d, r11d
cmm_LBB23_35:
        xor r8d, r8d
        cmp al, 88
        setne r8b
        shl r8d, 5
        add r8d, 55
        xor r12d, r12d
        lea r13, [rbp - 62]
cmm_LBB23_36:
        mov eax, ecx
        xor edx, edx
        div edi
        lea r9d, [rdx + r8]
        mov r10d, edx
        or r10b, 48
        cmp edx, 10
        movzx edx, r10b
        cmovae edx, r9d
        mov byte[r13 - 1], dl
        dec r13
        inc r12d
        cmp edi, ecx
        mov ecx, eax
        jbe cmm_LBB23_36
        cmp sil, 48
        setne al
        mov ecx, r11d
        xor cl, 1
        or cl, al
        jne cmm_LBB23_42
        lea rdi, [cmm_L_str_9]
        call _ZL16con_write_asciizPKc
        mov byte[rbp - 41], 48
        mov r11b, 1
        jmp cmm_LBB23_42
cmm_LBB23_39:
        mov byte[rbp - 63], al
        mov byte[rbp - 64], 37
        lea r13, [rbp - 64]
        jmp cmm_LBB23_40
cmm_LBB23_19:
        add r12, r13
        mov rdi, r12
        call _ZL16con_write_asciizPKc
cmm_LBB23_20:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL8hexDigitc:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp al, 9
        ja cmm_LBB24_2
        push 57
        pop rax
        sub eax, edi
        jmp cmm_LBB24_5
cmm_LBB24_2:
        lea eax, [rdi - 65]
        cmp al, 5
        ja cmm_LBB24_4
        add edi, -55
        mov eax, edi
        jmp cmm_LBB24_5
cmm_LBB24_4:
        lea eax, [rdi - 97]
        add edi, -87
        cmp al, 6
        push -1
        pop rax
        cmovb eax, edi
cmm_LBB24_5:
        pop rbp
        ret
cmm_L_str:
        db 76,105,115,112,32,118,50,46,48,13,10,0
cmm_L_str_1:
        db 13,10,36,32,0
        align 4
_ZZL16initFunctionLispvE5names.rel:
        dd cmm_L_str_2-_ZZL16initFunctionLispvE5names.rel
        dd cmm_L_str_3-_ZZL16initFunctionLispvE5names.rel
        dd cmm_L_str_4-_ZZL16initFunctionLispvE5names.rel
        dd cmm_L_str_5-_ZZL16initFunctionLispvE5names.rel
        dd cmm_L_str_6-_ZZL16initFunctionLispvE5names.rel
        dd cmm_L_str_7-_ZZL16initFunctionLispvE5names.rel
        dd cmm_L_str_8-_ZZL16initFunctionLispvE5names.rel
        dd cmm_L_str_9-_ZZL16initFunctionLispvE5names.rel
        dd cmm_L_str_10-_ZZL16initFunctionLispvE5names.rel
cmm_L_str_2:
        db 84,69,83,84,0
cmm_L_str_3:
        db 83,76,69,69,80,0
cmm_L_str_4:
        db 80,82,73,78,84,0
cmm_L_str_5:
        db 73,78,80,85,84,0
cmm_L_str_6:
        db 83,69,84,81,0
cmm_L_str_7:
        db 68,69,70,86,65,82,0
cmm_L_str_8:
        db 43,0
cmm_L_str_9:
        db 45,0
cmm_L_str_10:
        db 61,0
_ZZL16initFunctionLispvE3ids:
        db 1,2,3,4,5,5,6,7,8
cmm_L_str_11:
        db 79,98,106,101,99,116,32,116,111,111,32,108,97,114,103,101,0
cmm_L_str_12:
        db 83,101,115,115,105,111,110,32,109,101,109,111,114,121,32,108,105,109,105,116,0
cmm_L_str_13:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
cmm_L_str_14:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,110,112,117,116,32,102,105,108,101,0
cmm_L_str_15:
        db 73,110,112,117,116,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
cmm_L_str_16:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,102,105,108,101,0
cmm_L_str_17:
        db 69,109,98,101,100,100,101,100,32,78,85,76,32,105,110,32,115,111,117,114,99,101,0
cmm_L_str_18:
        db 76,105,115,112,32,105,110,116,101,114,112,114,101,116,101,114,0
cmm_L_str_20:
        db 12,0
        align 16
_ZL11con_unicode:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
cmm_L_str_21:
        db 32,0
cmm_L_str_22:
        db 73,110,112,117,116,32,99,108,111,115,101,100,0
cmm_L_str_23:
        db 73,110,112,117,116,32,116,111,111,32,108,111,110,103,0
cmm_L_str_24:
        db 13,10,0
cmm_L_str_25:
        db 8,0
        align 16
_ZL11con_palette:
        dd 0
        dd 128
        dd 32768
        dd 32896
        dd 8388608
        dd 8388736
        dd 8421376
        dd 12632256
        dd 8421504
        dd 255
        dd 65280
        dd 65535
        dd 16711680
        dd 16711935
        dd 16776960
        dd 16777215
cmm_L_str_26:
        db 85,110,101,120,112,101,99,116,101,100,32,41,0
cmm_L_str_27:
        db 85,110,101,120,112,101,99,116,101,100,32,116,114,97,105,108,105,110,103,32,105,110,112,117,116,0
cmm_L_str_28:
        db 78,101,115,116,105,110,103,32,116,111,111,32,100,101,101,112,0
cmm_L_str_29:
        db 77,105,115,115,105,110,103,32,41,0
cmm_L_str_30:
        db 78,73,76,0
cmm_L_str_31:
        db 73,110,118,97,108,105,100,32,104,101,120,32,101,115,99,97,112,101,0
cmm_L_str_32:
        db 85,110,116,101,114,109,105,110,97,116,101,100,32,115,116,114,105,110,103,0
cmm_L_str_33:
        db 90,90,90,0
cmm_L_str_34:
        db 83,76,69,69,80,32,114,101,113,117,105,114,101,115,32,97,32,110,111,110,110,101,103,97,116,105,118,101,32,110,117,109,98,101,114,0
cmm_L_str_35:
        db 69,120,112,101,99,116,101,100,32,110,97,109,101,32,97,110,100,32,118,97,108,117,101,32,112,97,105,114,115,0
cmm_L_str_36:
        db 42,42,42,32,45,32,69,86,65,76,58,32,116,111,111,32,102,101,119,32,97,114,103,117,109,101,110,116,115,32,103,105,118,101,110,32,116,111,32,61,58,32,40,61,41,0
cmm_L_str_37:
        db 84,0
cmm_L_str_38:
        db 37,100,0
cmm_L_str_39:
        db 91,80,82,79,67,93,0
cmm_L_str_40:
        db 37,0
cmm_L_str_41:
        db 40,110,117,108,108,41,0
cmm_L_str_42:
        db 27,91,48,109,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
_ZL7problem:
        rb 8
        align 16
_ZL4line:
        rb 1002
        align 4
_ZL10blockCount:
        rb 4
        align 16
_ZL6blocks:
        rb 512
        align 1
_ZL12consoleReady:
        rb 1
        align 16
_ZL7symbols:
        rb 2048
        align 4
_ZL9available:
        rb 4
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
        align 8
_ZL9con_state:
        rb 80
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 8
_ZL6cursor:
        rb 8
        align 8
_ZL5token:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
