; Generated native x86-64 assembly.
_Z13reset_programv:
        push rbp
        mov rbp, rsp
        and dword[items_used], 0
        and dword[chars_used], 0
        mov dword[value_count], 1
        and qword[py_error], 0
        pop rbp
        ret
_Z12fail_programPKc:
        push rbp
        mov rbp, rsp
        cmp qword[py_error], 0
        jne cmm_LBB1_2
        mov qword[py_error], rdi
cmm_LBB1_2:
        xor eax, eax
        pop rbp
        ret
_Z10load_constjhj:
        push rbp
        mov rbp, rsp
        mov eax, dword[value_count]
        cmp rax, 128
        jb cmm_LBB2_3
        xor eax, eax
        cmp qword[py_error], 0
        jne cmm_LBB2_4
        lea rcx, [cmm_L_str]
        mov qword[py_error], rcx
        jmp cmm_LBB2_4
cmm_LBB2_3:
        imul rcx, rax, 12
        lea r8, [values]
        mov dword[rcx + r8], edi
        mov byte[rcx + r8 + 4], sil
        mov dword[rcx + r8 + 8], edx
        lea ecx, [rax + 1]
        mov dword[value_count], ecx
cmm_LBB2_4:
        pop rbp
        ret
_Z11string_pairPKcjS0_j:
        mov rax, rdi
        mov edi, dword[chars_used]
        mov r8d, 512
        sub r8d, edi
        sub r8d, esi
        seta r9b
        cmp ecx, r8d
        setb r8b
        and r8b, r9b
        cmp r8b, 1
        jne cmm_LBB3_6
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r10d, esi
        neg r10
        push 1
        pop r11
        lea r8, [characters]
        mov r9d, edi
cmm_LBB3_2:
        lea rbx, [r10 + r11]
        cmp rbx, 1
        je cmm_LBB3_3
        mov bl, byte[rax + r11 - 1]
        mov r14d, r9d
        inc r9d
        mov dword[chars_used], r9d
        mov byte[r14 + r8], bl
        inc r11
        jmp cmm_LBB3_2
cmm_LBB3_6:
        cmp qword[py_error], 0
        jne cmm_LBB3_8
        lea rax, [cmm_L_str_1]
        mov qword[py_error], rax
cmm_LBB3_8:
        xor eax, eax
        ret
cmm_LBB3_3:
        mov eax, ecx
cmm_LBB3_4:
        mov r10d, r9d
        sub rax, 1
        jb cmm_LBB3_5
        mov r11b, byte[rdx]
        inc r9d
        mov dword[chars_used], r9d
        mov byte[r10 + r8], r11b
        inc rdx
        jmp cmm_LBB3_4
cmm_LBB3_5:
        inc r9d
        mov dword[chars_used], r9d
        mov byte[r10 + r8], 0
        add ecx, esi
        push 4
        pop rsi
        mov edx, ecx
        pop rbx
        pop r14
        pop rbp
        jmp _Z10load_constjhj
_Z9py_stringPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_lengthPKc
        lea rdx, [cmm_L_str_2]
        mov rdi, rbx
        mov esi, eax
        xor ecx, ecx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z11string_pairPKcjS0_j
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
_Z10build_listPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_lengthPKc
        mov edx, dword[items_used]
        push 64
        pop rcx
        sub ecx, edx
        cmp eax, ecx
        jbe cmm_LBB6_1
        cmp qword[py_error], 0
        jne cmm_LBB6_6
        lea rax, [cmm_L_str_3]
        mov qword[py_error], rax
cmm_LBB6_6:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB6_1:
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], eax
        mov r15d, eax
        lea r12, [cmm_L_str_2]
        push 1
        pop r13
        lea r14, [items]
cmm_LBB6_2:
        sub r15, 1
        jb cmm_LBB6_3
        mov rdi, rbx
        mov esi, r13d
        mov rdx, r12
        xor ecx, ecx
        call _Z11string_pairPKcjS0_j
        mov ecx, dword[items_used]
        lea edx, [rcx + 1]
        mov dword[items_used], edx
        mov dword[r14 + 4*rcx], eax
        inc rbx
        jmp cmm_LBB6_2
cmm_LBB6_3:
        push 8
        pop rsi
        mov edi, dword[rbp - 44]
        mov edx, dword[rbp - 48]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10load_constjhj
_Z13binary_subscrjj:
        push rbp
        mov rbp, rsp
        mov eax, esi
        imul rax, rax, 12
        lea rdx, [values]
        cmp byte[rax + rdx + 4], 2
        jne cmm_LBB7_1
        add rax, rdx
        mov ecx, edi
        imul rcx, rcx, 12
        add rcx, rdx
        mov eax, dword[rax]
        cmp eax, dword[rcx + 8]
        jae cmm_LBB7_4
        movzx edx, byte[rcx + 4]
        cmp edx, 4
        je cmm_LBB7_9
        cmp edx, 8
        jne cmm_LBB7_10
        add eax, dword[rcx]
        lea rcx, [items]
        mov eax, dword[rcx + 4*rax]
        jmp cmm_LBB7_13
cmm_LBB7_1:
        xor eax, eax
        cmp qword[py_error], 0
        jne cmm_LBB7_13
        lea rcx, [cmm_L_str_4]
        jmp cmm_LBB7_12
cmm_LBB7_4:
        xor eax, eax
        cmp qword[py_error], 0
        jne cmm_LBB7_13
        lea rcx, [cmm_L_str_5]
        jmp cmm_LBB7_12
cmm_LBB7_9:
        mov ecx, dword[rcx]
        lea rdi, [characters]
        add rdi, rcx
        add rdi, rax
        lea rdx, [cmm_L_str_2]
        push 1
        pop rsi
        xor ecx, ecx
        pop rbp
        jmp _Z11string_pairPKcjS0_j
cmm_LBB7_10:
        xor eax, eax
        cmp qword[py_error], 0
        jne cmm_LBB7_13
        lea rcx, [cmm_L_str_6]
cmm_LBB7_12:
        mov qword[py_error], rcx
cmm_LBB7_13:
        pop rbp
        ret
_Z6binaryhjj:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov ecx, esi
        imul rdi, rcx, 12
        lea r8, [values]
        lea rsi, [r8 + rdi]
        mov ecx, edx
        imul rcx, rcx, 12
        add rcx, r8
        movzx edx, byte[rdi + r8 + 4]
        cmp edx, 2
        je cmm_LBB8_5
        cmp edx, 4
        jne cmm_LBB8_6
        test al, al
        jne cmm_LBB8_6
        cmp byte[rcx + 4], 4
        jne cmm_LBB8_6
        mov edi, dword[rsi]
        mov esi, dword[rsi + 8]
        lea rax, [characters]
        add rdi, rax
        mov edx, dword[rcx]
        mov ecx, dword[rcx + 8]
        add rdx, rax
        pop rbp
        jmp _Z11string_pairPKcjS0_j
cmm_LBB8_5:
        cmp byte[rcx + 4], 2
        jne cmm_LBB8_6
        mov edx, dword[rsi]
        mov edi, dword[rcx]
        cmp al, 10
        je cmm_LBB8_14
        movzx eax, al
        cmp eax, 3
        je cmm_LBB8_19
        cmp eax, 7
        je cmm_LBB8_13
        test eax, eax
        jne cmm_LBB8_15
        add edi, edx
        jmp cmm_LBB8_20
cmm_LBB8_6:
        cmp qword[py_error], 0
        jne cmm_LBB8_18
        lea rax, [cmm_L_str_7]
cmm_LBB8_17:
        mov qword[py_error], rax
cmm_LBB8_18:
        xor eax, eax
        pop rbp
        ret
cmm_LBB8_19:
        sub edx, edi
        mov edi, edx
        jmp cmm_LBB8_20
cmm_LBB8_13:
        and edi, edx
        jmp cmm_LBB8_20
cmm_LBB8_14:
        mov ecx, edi
        shr edx, cl
        xor eax, eax
        cmp edi, 32
        cmovb eax, edx
        mov edi, eax
cmm_LBB8_20:
        push 2
        pop rsi
        xor edx, edx
        pop rbp
        jmp _Z10load_constjhj
cmm_LBB8_15:
        cmp qword[py_error], 0
        jne cmm_LBB8_18
        lea rax, [cmm_L_str_8]
        jmp cmm_LBB8_17
_Z11pop_jump_ifj:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp qword[py_error], 0
        jne cmm_LBB9_2
        mov eax, edi
        imul rax, rax, 12
        lea rcx, [values]
        lea rdx, [rcx + rax]
        xor esi, esi
        cmp byte[rax + rcx + 4], 2
        setne sil
        xor eax, eax
        cmp dword[rdx + 8*rsi], 0
        setne al
cmm_LBB9_2:
        pop rbp
        ret
_Z11output_textj:
        push rbp
        mov rbp, rsp
        mov rax, qword[py_error]
        test rax, rax
        jne cmm_LBB10_4
        mov eax, edi
        imul rcx, rax, 12
        lea rax, [values]
        cmp byte[rcx + rax + 4], 4
        jne cmm_LBB10_2
        add rax, rcx
        mov ecx, dword[rax]
        lea rax, [characters]
        add rax, rcx
        jmp cmm_LBB10_4
cmm_LBB10_2:
        lea rax, [cmm_L_str_9]
cmm_LBB10_4:
        pop rbp
        ret
_Z11run_examplev:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rdi, [cmm_L_str_10]
        call _Z9py_stringPKc
        mov ebx, eax
        lea rdi, [cmm_L_str_11]
        call _Z9py_stringPKc
        mov r14d, eax
        lea rdi, [cmm_L_str_12]
        call _Z9py_stringPKc
        xor edi, edi
        mov esi, ebx
        mov edx, eax
        call _Z6binaryhjj
        xor edi, edi
        mov esi, eax
        mov edx, r14d
        pop rbx
        pop r14
        pop rbp
        jmp _Z6binaryhjj
_Z12run_dectohexj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 2
        pop rbx
        mov esi, ebx
        xor edx, edx
        call _Z10load_constjhj
        mov r14d, eax
        lea rdi, [cmm_L_str_13]
        call _Z10build_listPKc
        mov r15d, eax
        lea rdi, [cmm_L_str_2]
        call _Z9py_stringPKc
        mov r12d, eax
        push 10
        pop r13
cmm_LBB12_1:
        mov edi, r14d
        call _Z11pop_jump_ifj
        test eax, eax
        je cmm_LBB12_3
        push 15
        pop rdi
        mov esi, ebx
        xor edx, edx
        call _Z10load_constjhj
        push 7
        pop rdi
        mov esi, r14d
        mov edx, eax
        call _Z6binaryhjj
        mov edi, r15d
        mov esi, eax
        call _Z13binary_subscrjj
        xor edi, edi
        mov esi, eax
        mov edx, r12d
        call _Z6binaryhjj
        mov r12d, eax
        push 4
        pop rdi
        mov esi, ebx
        xor edx, edx
        call _Z10load_constjhj
        mov edi, r13d
        mov esi, r14d
        mov edx, eax
        call _Z6binaryhjj
        mov r14d, eax
        jmp cmm_LBB12_1
cmm_LBB12_3:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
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
        je cmm_LBB13_2
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB13_2:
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
        je cmm_LBB13_32
        mov rax, 107374182480
        mov qword[_ZL9con_state+16], rax
        mov rax, 1288490188880
        mov qword[_ZL9con_state+8], rax
        mov rax, qword[_ZL8cmm_bins+96]
        test rax, rax
        je cmm_LBB13_5
        mov rcx, qword[rax]
        mov qword[_ZL8cmm_bins+96], rcx
        mov r14d, 640
        mov r15d, 400
        jmp cmm_LBB13_10
cmm_LBB13_5:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rdx + 65552]
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB13_6
        add rdx, 131087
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
        js cmm_LBB13_41
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB13_9
cmm_LBB13_6:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB13_9:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], 12
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
        mov r14d, dword[_ZL9con_state+16]
        mov r15d, dword[_ZL9con_state+20]
        shl r14d, 3
        shl r15d, 4
cmm_LBB13_10:
        mov qword[_ZL9con_state], rax
        mov eax, -65536
        lea ecx, [r15 + rax]
        cmp ecx, -65535
        jb cmm_LBB13_42
        add eax, r14d
        cmp eax, -65535
        jb cmm_LBB13_42
        mov eax, r14d
        mov edx, r15d
        mov rcx, rax
        imul rcx, rdx
        cmp rcx, 480000
        ja cmm_LBB13_42
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB13_42
        cmp dword[frame_w], r14d
        jne cmm_LBB13_18
        cmp dword[frame_h], r15d
        jne cmm_LBB13_18
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB13_18
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB13_20
cmm_LBB13_18:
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
        js cmm_LBB13_42
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], r14d
        mov dword[frame_h], r15d
cmm_LBB13_20:
        lea rdx, [cmm_L_str_14]
        xor r12d, r12d
        push 13
        pop rdi
        push 35
        pop rsi
        push 22
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov eax, dword[frame_h]
        cmp r15d, eax
        cmovl eax, r15d
        mov ecx, dword[frame_w]
        cmp r14d, ecx
        cmovge r14d, ecx
        test r14d, r14d
        cmovle r14d, r12d
        test eax, eax
        cmovle eax, r12d
        lea rdx, [frame]
        xor esi, esi
cmm_LBB13_21:
        cmp esi, eax
        je cmm_LBB13_26
        mov rdi, r14
        mov r8d, r12d
cmm_LBB13_23:
        sub rdi, 1
        jb cmm_LBB13_24
        mov r9d, r8d
        and dword[rdx + 4*r9], 0
        inc r8d
        jmp cmm_LBB13_23
cmm_LBB13_24:
        inc esi
        add r12d, ecx
        jmp cmm_LBB13_21
cmm_LBB13_26:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB13_28
        lea rdi, [cmm_L_str_18]
        push 1
        pop rsi
        call _ZL8con_sendPKhj
        jmp cmm_LBB13_32
cmm_LBB13_28:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB13_32
        mov r15d, dword[_ZL9con_state+12]
        xor r14d, r14d
        test r15d, r15d
        cmovle r15d, r14d
cmm_LBB13_30:
        cmp r15d, r14d
        je cmm_LBB13_31
        mov edi, r14d
        call _ZL13con_clear_rowi
        inc r14d
        jmp cmm_LBB13_30
cmm_LBB13_31:
        mov byte[_ZL9con_state+73], 1
cmm_LBB13_32:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB13_33
        inc rbx
        xor r14d, r14d
        lea r15, [cmm_L_str_15]
        push 10
        pop rcx
cmm_LBB13_37:
        test al, al
        je cmm_LBB13_34
        lea edx, [rax - 58]
        cmp dl, -10
        jb cmm_LBB13_35
        add al, -48
        movzx esi, al
        mov eax, esi
        not eax
        xor edx, edx
        div ecx
        cmp r14d, eax
        ja cmm_LBB13_35
        imul r14d, r14d, 10
        add r14d, esi
        mov al, byte[rbx]
        inc rbx
        jmp cmm_LBB13_37
cmm_LBB13_33:
        mov r14d, 1193044
cmm_LBB13_34:
        and dword[items_used], 0
        push 1
        pop rbx
        and dword[chars_used], 0
        mov dword[value_count], ebx
        and qword[py_error], 0
        call _Z11run_examplev
        mov edi, eax
        call _Z11output_textj
        mov rdi, rax
        call _ZL16con_write_asciizPKc
        lea r15, [cmm_L_str_16]
        mov rdi, r15
        call _ZL16con_write_asciizPKc
        and dword[items_used], 0
        and dword[chars_used], 0
        mov dword[value_count], ebx
        and qword[py_error], 0
        mov edi, r14d
        call _Z12run_dectohexj
        mov edi, eax
        call _Z11output_textj
        mov rdi, rax
        call _ZL16con_write_asciizPKc
cmm_LBB13_35:
        mov rdi, r15
        call _ZL16con_write_asciizPKc
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZL8con_exiti
cmm_LBB13_41:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB13_42:
        call _ZL11ExitProcessv
_ZL16con_write_asciizPKc:
        test rdi, rdi
        je cmm_LBB14_1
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
cmm_LBB14_1:
        ret
_ZL8con_exiti:
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB15_1
        lea rdi, [cmm_L_str_19]
        push 4
        pop rsi
        jmp _ZL8con_sendPKhj
cmm_LBB15_1:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB15_56
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        and dword[_ZL9con_state+48], 0
        mov byte[_ZL9con_state+73], 1
        lea r13, [cmm_font8]
        push 15
        pop r14
        push -1
        pop r15
cmm_LBB15_3:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB15_53
        mov ecx, dword[_ZL9con_state+52]
        test ecx, ecx
        jns cmm_LBB15_51
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB15_24
        push 63
        pop rbx
cmm_LBB15_7:
        push 14
        pop rdi
        xor esi, esi
        lea rdx, [rbp - 41]
        push 1
        pop rcx
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        jne cmm_LBB15_8
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB15_20
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB15_20
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB15_7
        jmp cmm_LBB15_13
cmm_LBB15_20:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB15_21
        lea ecx, [rax + 11]
        cmp cl, -51
        jb cmm_LBB15_17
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
        mov edx, ebx
        shr edx, cl
        mov dword[_ZL9con_state+64], ecx
        and edx, eax
        mov dword[_ZL9con_state+60], edx
        jmp cmm_LBB15_7
cmm_LBB15_24:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB15_29
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB15_29
        mov ecx, dword[_ZL9con_state+20]
        mov eax, dword[_ZL9con_state+36]
        mov qword[rbp - 80], rax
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
        mov qword[rbp - 112], rdx
        test ecx, ecx
        cmovle ecx, eax
        mov qword[rbp - 88], rcx
        xor ebx, ebx
cmm_LBB15_27:
        cmp rbx, qword[rbp - 88]
        je cmm_LBB15_28
        mov rax, qword[rbp - 80]
        lea r14d, [rax + rbx]
        mov edi, r14d
        call _ZL8con_linei
        mov rcx, qword[rbp - 72]
        lea rax, [rax + 2*rcx]
        mov qword[rbp - 104], rax
        mov qword[rbp - 96], rbx
        mov rcx, rbx
        shl rcx, 4
        xor r14d, dword[rbp - 48]
        mov dword[rbp - 56], r14d
        lea rdx, [frame]
        xor r10d, r10d
cmm_LBB15_33:
        cmp r10, qword[rbp - 112]
        je cmm_LBB15_34
        mov rax, qword[rbp - 104]
        movzx eax, word[rax + 2*r10]
        movzx edi, al
        shl edi, 4
        mov esi, eax
        shr esi, 6
        and esi, 60
        lea r8, [_ZL11con_palette]
        mov r12d, dword[rsi + r8]
        shr eax, 12
        mov r9d, dword[r8 + 4*rax]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 120], r10
        add eax, r10d
        xor eax, dword[rbp - 52]
        or eax, dword[rbp - 56]
        sete r10b
        xor r11d, r11d
cmm_LBB15_36:
        cmp r11, 16
        je cmm_LBB15_37
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, r15
        setge r14b
        and r14b, r10b
        lea rax, [rdx + 4*rax]
        lea rbx, [rdi + r11]
        xor esi, esi
cmm_LBB15_39:
        cmp rsi, 8
        je cmm_LBB15_40
        mov r8d, r12d
        test r14b, r14b
        jne cmm_LBB15_43
        movzx r8d, byte[r13 + rbx]
        bt r8d, esi
        mov r8d, r12d
        cmovae r8d, r9d
cmm_LBB15_43:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB15_39
cmm_LBB15_40:
        inc r11
        jmp cmm_LBB15_36
cmm_LBB15_37:
        mov r10, qword[rbp - 120]
        inc r10
        add rdx, 32
        jmp cmm_LBB15_33
cmm_LBB15_34:
        mov rbx, qword[rbp - 96]
        inc rbx
        jmp cmm_LBB15_27
cmm_LBB15_28:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        push 15
        pop r14
        push -1
        pop r15
cmm_LBB15_29:
        mov esi, 2073
        mov rdi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        jne cmm_LBB15_9
        test rbx, rbx
        je cmm_LBB15_31
        bt ebx, 11
        jae cmm_LBB15_46
        mov byte[_ZL9con_state+73], 1
cmm_LBB15_46:
        test bl, 8
        je cmm_LBB15_48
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
cmm_LBB15_48:
        test bl, 1
        je cmm_LBB15_24
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx ecx, cl
        lea edx, [rcx - 128]
        cmp edx, -127
        jb cmm_LBB15_24
        movzx eax, al
        cmp ecx, 1
        push 27
        pop rdx
        cmove eax, edx
        cmp ecx, 28
        push 13
        pop rdx
        cmove eax, edx
        cmp ecx, 14
        push 8
        pop rdx
        cmove eax, edx
        shl ecx, 8
        or ecx, eax
        jmp cmm_LBB15_51
cmm_LBB15_8:
        push -1
        pop rcx
        cmp rax, -12
        je cmm_LBB15_51
cmm_LBB15_9:
        or byte[_ZL9con_state+57], 2
cmm_LBB15_31:
        push -1
        pop rax
        mov ecx, eax
cmm_LBB15_51:
        or dword[_ZL9con_state+52], -1
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        cmp cl, 27
        je cmm_LBB15_53
        movzx eax, cl
        cmp eax, 13
        jne cmm_LBB15_3
        jmp cmm_LBB15_53
cmm_LBB15_21:
        cmp eax, 10
        push 13
        pop rcx
        cmove eax, ecx
        mov ecx, eax
        jmp cmm_LBB15_51
cmm_LBB15_13:
        mov edi, dword[_ZL9con_state+68]
        cmp edi, 3
        sete sil
        cmp edx, 2048
        setb dl
        mov ecx, ebx
        cmp edi, 4
        je cmm_LBB15_51
        mov ecx, ebx
        and sil, dl
        jne cmm_LBB15_51
        mov ecx, 128
        xor edx, edx
cmm_LBB15_16:
        cmp rdx, 256
        je cmm_LBB15_17
        lea rsi, [_ZL11con_unicode]
        movzx esi, word[rdx + rsi]
        cmp eax, esi
        je cmm_LBB15_51
        inc ecx
        add rdx, 2
        jmp cmm_LBB15_16
cmm_LBB15_17:
        mov ecx, ebx
        jmp cmm_LBB15_51
cmm_LBB15_53:
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB15_55
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB15_55:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB15_56:
        and qword[_ZL9con_state], 0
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
cmm_LBB17_1:
        test ebx, ebx
        je cmm_LBB17_4
        mov ecx, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB17_3
        sub ebx, eax
        add r14, rax
        jmp cmm_LBB17_1
cmm_LBB17_3:
        or byte[_ZL9con_state+57], 2
cmm_LBB17_4:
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
cmm_LBB18_1:
        cmp rcx, rsi
        je cmm_LBB18_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB18_1
cmm_LBB18_2:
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
        je cmm_LBB20_6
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
        jne cmm_LBB20_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB20_3:
        cmp r15, r12
        je cmm_LBB20_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB20_9
        lea eax, [rsi + 1]
        jmp cmm_LBB20_12
cmm_LBB20_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB20_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB20_11:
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
cmm_LBB20_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB20_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB20_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB20_3
cmm_LBB20_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB20_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_12]
        push 1
        pop r15
cmm_LBB20_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB20_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB20_34
        cmp eax, 8
        je cmm_LBB20_25
        cmp eax, 9
        je cmm_LBB20_31
        cmp eax, 10
        je cmm_LBB20_24
        cmp eax, 13
        jne cmm_LBB20_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB20_36
cmm_LBB20_34:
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
        jne cmm_LBB20_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB20_36
cmm_LBB20_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB20_32:
        test r14d, r14d
        je cmm_LBB20_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB20_32
cmm_LBB20_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB20_36
cmm_LBB20_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB20_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB20_30
cmm_LBB20_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB20_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB20_30
cmm_LBB20_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB20_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB20_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_12]
cmm_LBB20_37:
        inc r13
        jmp cmm_LBB20_17
cmm_LBB20_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB20_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB20_6:
        ret
_ZL10con_followv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[_ZL9con_state+28]
        mov ebx, dword[_ZL9con_state+12]
        cmp eax, ebx
        jl cmm_LBB21_2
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
cmm_LBB21_2:
        cmp eax, dword[_ZL9con_state+40]
        jle cmm_LBB21_4
        mov dword[_ZL9con_state+40], eax
cmm_LBB21_4:
        mov ecx, dword[_ZL9con_state+36]
        cmp eax, ecx
        jge cmm_LBB21_6
        mov dword[_ZL9con_state+36], eax
        mov ecx, eax
cmm_LBB21_6:
        mov edx, dword[_ZL9con_state+20]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB21_8
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+36], eax
cmm_LBB21_8:
        mov eax, dword[_ZL9con_state+24]
        mov ecx, dword[_ZL9con_state+32]
        cmp eax, ecx
        jge cmm_LBB21_10
        mov dword[_ZL9con_state+32], eax
        mov ecx, eax
cmm_LBB21_10:
        mov edx, dword[_ZL9con_state+16]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB21_12
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+32], eax
cmm_LBB21_12:
        mov byte[_ZL9con_state+73], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 84,111,111,32,109,97,110,121,32,118,97,108,117,101,115,0
cmm_L_str_1:
        db 83,116,114,105,110,103,32,115,116,111,114,97,103,101,32,102,117,108,108,0
cmm_L_str_2:
        db 1 dup 0
cmm_L_str_3:
        db 76,105,115,116,32,115,116,111,114,97,103,101,32,102,117,108,108,0
cmm_L_str_4:
        db 69,120,112,101,99,116,101,100,32,105,110,116,101,103,101,114,32,105,110,100,101,120,0
cmm_L_str_5:
        db 73,110,100,101,120,32,111,117,116,32,111,102,32,114,97,110,103,101,0
cmm_L_str_6:
        db 69,120,112,101,99,116,101,100,32,108,105,115,116,32,111,114,32,115,116,114,105,110,103,0
cmm_L_str_7:
        db 69,120,112,101,99,116,101,100,32,105,110,116,101,103,101,114,115,0
cmm_L_str_8:
        db 85,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,116,105,111,110,0
cmm_L_str_9:
        db 69,120,112,101,99,116,101,100,32,116,101,120,116,0
cmm_L_str_10:
        db 72,101,108,108,111,0
cmm_L_str_11:
        db 87,111,114,108,100,33,0
cmm_L_str_12:
        db 32,0
cmm_L_str_13:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
cmm_L_str_14:
        db 80,121,116,104,111,110,32,115,116,97,116,105,99,32,101,120,97,109,112,108,101,115,0
cmm_L_str_15:
        db 69,120,112,101,99,116,101,100,32,97,32,100,101,99,105,109,97,108,32,105,110,116,101,103,101,114,32,105,110,32,48,46,46,52,50,57,52,57,54,55,50,57,53,13,10,0
cmm_L_str_16:
        db 13,10,0
cmm_L_str_18:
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
cmm_L_str_19:
        db 27,91,48,109,0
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
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
values:
        rb 1536
        align 16
characters:
        rb 512
        align 16
items:
        rb 256
        align 4
value_count:
        dd 0
        align 4
chars_used:
        dd 0
        align 4
items_used:
        dd 0
        align 8
py_error:
        dq 0
        align 8
_ZL9con_state:
        rb 80
        align 16
_ZL8cmm_bins:
        rb 184
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
