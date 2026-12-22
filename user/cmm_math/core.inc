; Generated native x86-64 assembly.
_Z10getIntegerv:
        push rbp
        mov rbp, rsp
        mov rax, qword[code]
cmm_LBB0_1:
        mov cl, byte[rax]
        cmp cl, 32
        jne cmm_LBB0_3
        inc rax
        mov qword[code], rax
        jmp cmm_LBB0_1
cmm_LBB0_3:
        cmp cl, 45
        jne cmm_LBB0_4
        lea rsi, [rax + 1]
        mov qword[code], rsi
        mov dl, byte[rax + 1]
        mov rax, rsi
        jmp cmm_LBB0_6
cmm_LBB0_4:
        mov edx, ecx
cmm_LBB0_6:
        lea esi, [rdx - 48]
        cmp sil, 9
        ja cmm_LBB0_11
        inc rax
        xor esi, esi
cmm_LBB0_8:
        lea edi, [rdx - 48]
        cmp dil, 9
        ja cmm_LBB0_10
        movzx edx, dl
        imul esi, esi, 10
        add esi, edx
        add esi, -48
        mov qword[code], rax
        mov dl, byte[rax]
        inc rax
        jmp cmm_LBB0_8
cmm_LBB0_11:
        xor eax, eax
        cmp dl, 40
        je cmm_LBB0_13
        mov byte[invalid], 1
        jmp cmm_LBB0_13
cmm_LBB0_10:
        mov eax, esi
        neg eax
        cmp cl, 45
        cmovne eax, esi
cmm_LBB0_13:
        pop rbp
        ret
_Z8mathEvalj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        mov al, byte[invalid]
        mov r14, 2199023264769
cmm_LBB1_1:
        test al, 1
        jne cmm_LBB1_20
        mov eax, dword[depth]
        lea ecx, [rax + 1]
        mov dword[depth], ecx
        cmp eax, 127
        jg cmm_LBB1_20
        mov rax, qword[code]
cmm_LBB1_4:
        movzx r15d, byte[rax]
        cmp r15, 41
        ja cmm_LBB1_7
        cmp r15, 32
        jne cmm_LBB1_6
        inc rax
        mov qword[code], rax
        jmp cmm_LBB1_4
cmm_LBB1_6:
        bt r14, r15
        jb cmm_LBB1_21
cmm_LBB1_7:
        inc rax
        mov qword[code], rax
        call _Z10getIntegerv
        mov edi, eax
        call _Z8mathEvalj
        mov ecx, eax
        cmp r15d, 40
        jne cmm_LBB1_8
        cmp byte[invalid], 0
        jne cmm_LBB1_20
        mov rax, qword[code]
        cmp byte[rax], 41
        jne cmm_LBB1_20
        inc rax
        mov qword[code], rax
        xor eax, eax
        mov ebx, ecx
        jmp cmm_LBB1_1
cmm_LBB1_8:
        cmp r15d, 42
        je cmm_LBB1_19
        cmp r15d, 43
        je cmm_LBB1_17
        cmp r15d, 45
        je cmm_LBB1_18
        cmp r15d, 47
        jne cmm_LBB1_20
        test ecx, ecx
        je cmm_LBB1_20
        mov eax, ebx
        xor edx, edx
        div ecx
        mov ebx, eax
        jmp cmm_LBB1_21
cmm_LBB1_20:
        mov byte[invalid], 1
        xor ebx, ebx
cmm_LBB1_21:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB1_17:
        add ebx, ecx
        jmp cmm_LBB1_21
cmm_LBB1_18:
        sub ebx, ecx
        jmp cmm_LBB1_21
cmm_LBB1_19:
        imul ebx, ecx
        jmp cmm_LBB1_21
_Z8evaluatem:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[code], rdi
        mov byte[invalid], 0
        and dword[depth], 0
        call _Z10getIntegerv
        mov edi, eax
        call _Z8mathEvalj
        cmp byte[invalid], 0
        jne cmm_LBB2_44
        mov rcx, qword[code]
        cmp byte[rcx], 41
        jne cmm_LBB2_2
cmm_LBB2_44:
        lea rdi, [cmm_L_str]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL10con_printfIJEEvPKcDpT_
cmm_LBB2_2:
        mov eax, eax
        mov qword[rbp - 128], rax
        xor ebx, ebx
        mov byte[rbp - 120], bl
        and qword[rbp - 112], 0
        mov byte[rbp - 104], bl
        lea r14, [cmm_L_str_1]
cmm_LBB2_3:
        lea r15, [cmm_L_str_12]
        mov r12, r14
cmm_LBB2_4:
        mov al, byte[r12]
        test al, al
        je cmm_LBB2_16
        lea r14, [r12 + 2]
        xor r13d, r13d
cmm_LBB2_6:
        test al, al
        je cmm_LBB2_9
        movzx ecx, al
        cmp ecx, 37
        je cmm_LBB2_9
        mov al, byte[r12 + r13 + 1]
        inc r13
        inc r14
        jmp cmm_LBB2_6
cmm_LBB2_9:
        test r13, r13
        je cmm_LBB2_11
        mov rdi, r12
        mov esi, r13d
        call _ZL16con_write_stringPKcj
        mov al, byte[r12 + r13]
cmm_LBB2_11:
        test al, al
        je cmm_LBB2_16
        mov sil, byte[r12 + r13 + 1]
        cmp sil, 37
        jne cmm_LBB2_14
        mov rdi, r15
        call _ZL16con_write_asciizPKc
        add r12, r13
        add r12, 2
        jmp cmm_LBB2_4
cmm_LBB2_14:
        cmp rbx, 1
        je cmm_LBB2_15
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
cmm_LBB2_18:
        lea edi, [rax - 48]
        cmp dil, 9
        ja cmm_LBB2_20
        imul eax, r15d, 10
        movzx edi, dil
        add edi, eax
        cmp r15d, 256
        cmovb r15d, edi
        mov al, byte[r14]
        inc r14
        jmp cmm_LBB2_18
cmm_LBB2_20:
        mov edi, 256
        cmp r15d, edi
        cmovae r15d, edi
        test al, al
        je cmm_LBB2_16
        cmp al, 99
        je cmm_LBB2_24
        movzx r8d, al
        cmp r8d, 115
        jne cmm_LBB2_25
        test dl, 1
        lea rax, [cmm_L_str_13]
        mov r13, rax
        cmovne r13, rcx
        test rcx, rcx
        cmove r13, rax
        mov rdi, r13
        call _ZL10cmm_lengthPKc
        mov r12d, eax
        mov byte[rbp - 42], 32
        mov byte[rbp - 41], 32
        jmp cmm_LBB2_37
cmm_LBB2_24:
        mov byte[rbp - 41], r9b
        mov byte[rbp - 63], cl
        lea r13, [rbp - 63]
cmm_LBB2_36:
        lea rax, [rbp - 62]
        mov r12d, eax
        sub r12d, r13d
cmm_LBB2_37:
        xor r11d, r11d
cmm_LBB2_38:
        inc rbx
        mov qword[rbp - 56], rbx
        mov dword[rbp - 48], r11d
        movzx ebx, r11b
        add ebx, r12d
cmm_LBB2_39:
        cmp r15d, ebx
        jbe cmm_LBB2_41
        lea rdi, [rbp - 42]
        push 1
        pop rsi
        call _ZL16con_write_stringPKcj
        dec r15d
        jmp cmm_LBB2_39
cmm_LBB2_41:
        cmp byte[rbp - 41], 48
        sete al
        mov ecx, dword[rbp - 48]
        xor cl, 1
        or cl, al
        jne cmm_LBB2_43
        lea rdi, [cmm_L_str_14]
        call _ZL16con_write_asciizPKc
cmm_LBB2_43:
        mov rdi, r13
        mov esi, r12d
        call _ZL16con_write_stringPKcj
        mov rbx, qword[rbp - 56]
        jmp cmm_LBB2_3
cmm_LBB2_25:
        lea edx, [r8 - 88]
        cmp edx, 32
        mov byte[rbp - 41], r9b
        ja cmm_LBB2_35
        mov rdi, 4831973377
        bt rdi, rdx
        jae cmm_LBB2_35
        lea edx, [rax - 88]
        test dl, -33
        push 10
        pop rdi
        push 16
        pop rdx
        cmove edi, edx
        cmp al, 105
        je cmm_LBB2_30
        cmp r8d, 100
        jne cmm_LBB2_29
cmm_LBB2_30:
        mov r11d, ecx
        shr r11d, 31
        mov edx, ecx
        neg edx
        cmovs edx, ecx
        mov ecx, edx
        jmp cmm_LBB2_31
cmm_LBB2_29:
        xor r11d, r11d
cmm_LBB2_31:
        xor r8d, r8d
        cmp al, 88
        setne r8b
        shl r8d, 5
        add r8d, 55
        xor r12d, r12d
        lea r13, [rbp - 62]
cmm_LBB2_32:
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
        jbe cmm_LBB2_32
        cmp sil, 48
        setne al
        mov ecx, r11d
        xor cl, 1
        or cl, al
        jne cmm_LBB2_38
        lea rdi, [cmm_L_str_14]
        call _ZL16con_write_asciizPKc
        mov byte[rbp - 41], 48
        mov r11b, 1
        jmp cmm_LBB2_38
cmm_LBB2_35:
        mov byte[rbp - 63], al
        mov byte[rbp - 64], 37
        lea r13, [rbp - 64]
        jmp cmm_LBB2_36
cmm_LBB2_15:
        add r12, r13
        mov rdi, r12
        call _ZL16con_write_asciizPKc
cmm_LBB2_16:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL10con_printfIJEEvPKcDpT_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je cmm_LBB3_12
        lea rbx, [cmm_L_str_12]
cmm_LBB3_2:
        mov al, byte[rdi]
        test al, al
        je cmm_LBB3_12
        xor esi, esi
        mov r14, rdi
cmm_LBB3_4:
        test al, al
        je cmm_LBB3_7
        movzx ecx, al
        cmp ecx, 37
        je cmm_LBB3_7
        mov al, byte[r14 + 1]
        inc r14
        inc rsi
        jmp cmm_LBB3_4
cmm_LBB3_7:
        test rsi, rsi
        je cmm_LBB3_9
        call _ZL16con_write_stringPKcj
        mov al, byte[r14]
cmm_LBB3_9:
        test al, al
        je cmm_LBB3_12
        cmp byte[r14 + 1], 37
        jne cmm_LBB3_13
        mov rdi, rbx
        call _ZL16con_write_asciizPKc
        add r14, 2
        mov rdi, r14
        jmp cmm_LBB3_2
cmm_LBB3_12:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB3_13:
        mov rdi, r14
        pop rbx
        pop r14
        pop rbp
        jmp _ZL16con_write_asciizPKc
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je cmm_LBB4_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB4_2:
        cmp eax, 4095
        je cmm_LBB4_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB4_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB4_2
cmm_LBB4_3:
        mov eax, 4095
cmm_LBB4_4:
        mov byte[rax + rcx], 0
cmm_LBB4_5:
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
        je cmm_LBB4_7
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB4_7:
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
        jne cmm_LBB4_8
cmm_LBB4_33:
        lea rdi, [cmm_L_str_3]
        call _ZL10con_printfIJEEvPKcDpT_
        cmp byte[_ZL5param], 0
        jne cmm_LBB4_45
        lea r14, [buffer]
        lea r15, [cmm_L_str_10]
cmm_LBB4_35:
        lea rdi, [cmm_L_str_6]
        call _ZL10con_printfIJEEvPKcDpT_
        mov byte[buffer], 0
cmm_LBB4_36:
        xor r13d, r13d
cmm_LBB4_37:
        call _ZL10con_getch2v
        test eax, eax
        je cmm_LBB4_56
        mov r12d, eax
        mov byte[rbp - 41], r12b
        shl eax, 24
        mov ebx, r13d
        cmp eax, 134217728
        je cmm_LBB4_49
        cmp eax, 452984832
        je cmm_LBB4_49
        cmp eax, 218103808
        je cmm_LBB4_41
        test r12b, -32
        sete cl
        cmp eax, 150994944
        setne al
        test cl, al
        jne cmm_LBB4_37
        lea eax, [r13 + 1]
        cmp eax, 9999
        ja cmm_LBB4_37
        mov byte[rbx + r14], r12b
        mov ebx, eax
        mov eax, eax
        mov byte[rax + r14], 0
        lea rdi, [rbp - 41]
        push 1
        pop rsi
        call _ZL16con_write_stringPKcj
        mov r13d, ebx
        jmp cmm_LBB4_37
cmm_LBB4_49:
        test r13d, r13d
        je cmm_LBB4_36
        dec rbx
cmm_LBB4_51:
        mov byte[rbx + r14], 0
        mov rdi, r15
        call _ZL16con_write_asciizPKc
        add rbx, -1
        setb al
        dec r13d
        cmp r12b, 8
        je cmm_LBB4_37
        test al, al
        je cmm_LBB4_37
        jmp cmm_LBB4_51
cmm_LBB4_41:
        lea eax, [r13 + 1]
        cmp eax, 9999
        ja cmm_LBB4_43
        mov byte[rbx + r14], 10
        mov r13d, eax
cmm_LBB4_43:
        mov eax, r13d
        mov byte[rax + r14], 0
        lea rdi, [cmm_L_str_4]
        call _ZL16con_write_asciizPKc
        cmp byte[buffer], 10
        je cmm_LBB4_56
        mov rdi, r14
        call _Z8evaluatem
        jmp cmm_LBB4_35
cmm_LBB4_8:
        mov rax, 107374182480
        mov qword[_ZL9con_state+16], rax
        mov rax, 1288490188880
        mov qword[_ZL9con_state+8], rax
        mov edi, 48000
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB4_9
        mov qword[_ZL9con_state], rax
        mov ebx, dword[_ZL9con_state+16]
        shl ebx, 3
        mov r14d, dword[_ZL9con_state+20]
        shl r14d, 4
        mov eax, -65536
        lea ecx, [rbx + rax]
        mov edx, -65535
        cmp ecx, edx
        setb cl
        add eax, r14d
        cmp eax, edx
        setb al
        or al, cl
        jne cmm_LBB4_9
        mov eax, ebx
        mov edx, r14d
        mov rcx, rdx
        imul rcx, rax
        cmp rcx, 480000
        ja cmm_LBB4_9
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB4_9
        cmp dword[frame_w], ebx
        jne cmm_LBB4_19
        cmp dword[frame_h], r14d
        jne cmm_LBB4_19
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB4_19
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB4_21
cmm_LBB4_19:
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
        jns cmm_LBB4_20
cmm_LBB4_9:
        call _ZL11ExitProcessv
cmm_LBB4_45:
        lea rdi, [_ZL2io]
        lea rsi, [_ZL5param]
        push -1
        pop rdx
        call _ZN5CmmIO9read_pathEPKcj
        mov rbx, rax
        lea rdi, [cmm_L_str_4]
        call _ZL10con_printfIJEEvPKcDpT_
        test rbx, rbx
        jne cmm_LBB4_46
        lea rdi, [cmm_L_str_5]
        call _ZL10con_printfIJEEvPKcDpT_
        jmp cmm_LBB4_48
cmm_LBB4_56:
        push 1
        pop rdi
        jmp cmm_LBB4_57
cmm_LBB4_46:
        mov rdi, rbx
        call _Z8evaluatem
        mov eax, dword[rbx - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx], rdx
        mov qword[rcx + 8*rax], rbx
cmm_LBB4_48:
        xor edi, edi
cmm_LBB4_57:
        call _ZL8con_exiti
        call _ZL11ExitProcessv
cmm_LBB4_20:
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], ebx
        mov dword[frame_h], r14d
cmm_LBB4_21:
        lea rdx, [cmm_L_str_2]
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
cmm_LBB4_22:
        cmp esi, eax
        je cmm_LBB4_27
        mov rdi, rbx
        mov r8d, r15d
cmm_LBB4_24:
        sub rdi, 1
        jb cmm_LBB4_25
        mov r9d, r8d
        and dword[rdx + 4*r9], 0
        inc r8d
        jmp cmm_LBB4_24
cmm_LBB4_25:
        inc esi
        add r15d, ecx
        jmp cmm_LBB4_22
cmm_LBB4_27:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB4_29
        lea rdi, [cmm_L_str_8]
        push 1
        pop rsi
        call _ZL8con_sendPKhj
        jmp cmm_LBB4_33
cmm_LBB4_29:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB4_33
        mov r14d, dword[_ZL9con_state+12]
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB4_31:
        cmp r14d, ebx
        je cmm_LBB4_32
        mov edi, ebx
        call _ZL13con_clear_rowi
        inc ebx
        jmp cmm_LBB4_31
cmm_LBB4_32:
        mov byte[_ZL9con_state+73], 1
        jmp cmm_LBB4_33
        align 2, 0x90
_ZN5CmmIO9read_pathEPKcj:
        and qword[rdi + 24], 0
        and qword[rdi + 32], 0
        test rsi, rsi
        je cmm_LBB5_1
        cmp byte[rsi], 0
        je cmm_LBB5_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, edx
        mov rbx, rdi
        mov rdi, rsi
        call cmm_load_file
        test rax, rax
        js cmm_LBB5_5
        mov r14, rax
        mov r15, rdx
        mov eax, r12d
        cmp rdx, rax
        ja cmm_LBB5_11
        lea rdi, [r15 + 1]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB5_11
        xor ecx, ecx
cmm_LBB5_9:
        cmp r15, rcx
        je cmm_LBB5_10
        mov dl, byte[r14 + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB5_9
cmm_LBB5_1:
        xor eax, eax
        ret
cmm_LBB5_5:
        xor eax, eax
        jmp cmm_LBB5_12
cmm_LBB5_10:
        mov byte[rax + r15], 0
        mov ecx, r15d
        mov qword[rbx + 32], rcx
        mov qword[rbx + 24], rax
cmm_LBB5_11:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[rbx + 24]
cmm_LBB5_12:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL8con_exiti:
        push rbp
        mov rbp, rsp
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB6_1
        lea rdi, [cmm_L_str_9]
        push 4
        pop rsi
        pop rbp
        jmp _ZL8con_sendPKhj
cmm_LBB6_1:
        test edi, edi
        sete cl
        mov rax, qword[_ZL9con_state]
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB6_7
        and dword[_ZL9con_state+48], 0
        mov byte[_ZL9con_state+73], 1
cmm_LBB6_3:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB6_6
        call _ZL10con_getch2v
        cmp al, 27
        je cmm_LBB6_6
        movzx eax, al
        cmp eax, 13
        jne cmm_LBB6_3
cmm_LBB6_6:
        mov rax, qword[_ZL9con_state]
cmm_LBB6_7:
        test rax, rax
        je cmm_LBB6_9
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB6_9:
        and qword[_ZL9con_state], 0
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
cmm_LBB8_1:
        cmp rcx, rdi
        jae cmm_LBB8_4
        cmp ebx, 22
        je cmm_LBB8_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB8_1
cmm_LBB8_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB8_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB8_11
cmm_LBB8_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB8_7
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
        js cmm_LBB8_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB8_10
cmm_LBB8_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB8_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB8_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB8_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB8_11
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
cmm_LBB9_1:
        test ebx, ebx
        je cmm_LBB9_4
        mov ecx, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB9_3
        sub ebx, eax
        add r14, rax
        jmp cmm_LBB9_1
cmm_LBB9_3:
        or byte[_ZL9con_state+57], 2
cmm_LBB9_4:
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
cmm_LBB10_1:
        cmp rcx, rsi
        je cmm_LBB10_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB10_1
cmm_LBB10_2:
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
_ZL10con_getch2v:
        mov edi, dword[_ZL9con_state+52]
        test edi, edi
        jns cmm_LBB12_43
        push -1
        pop rdi
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB12_43
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB12_11
        push 14
        pop rbx
        lea r14, [rbp - 41]
        push 1
        pop r15
        push 4
        pop r13
        push 2
        pop r12
cmm_LBB12_4:
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        mov rcx, r15
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        jne cmm_LBB12_38
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB12_8
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB12_8
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB12_4
        jmp cmm_LBB12_45
cmm_LBB12_8:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB12_44
        lea ecx, [rax + 11]
        cmp cl, -51
        jb cmm_LBB12_51
        cmp al, -16
        mov ecx, r13d
        sbb ecx, 0
        cmp al, -32
        cmovb ecx, r12d
        mov dword[_ZL9con_state+68], ecx
        dec ecx
        push 63
        pop rdx
        shr edx, cl
        mov dword[_ZL9con_state+64], ecx
        and edx, eax
        mov dword[_ZL9con_state+60], edx
        jmp cmm_LBB12_4
cmm_LBB12_11:
        lea r15, [cmm_font8]
        push 15
        pop rbx
cmm_LBB12_12:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB12_29
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB12_29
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
        pop rbx
        sub rbx, rax
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        mov qword[rbp - 112], rdx
        test ecx, ecx
        cmovle ecx, eax
        mov qword[rbp - 88], rcx
        xor r14d, r14d
cmm_LBB12_15:
        cmp r14, qword[rbp - 88]
        je cmm_LBB12_28
        mov rax, qword[rbp - 80]
        lea r12d, [rax + r14]
        mov edi, r12d
        call _ZL8con_linei
        mov rcx, qword[rbp - 72]
        lea rax, [rax + 2*rcx]
        mov qword[rbp - 104], rax
        mov qword[rbp - 96], r14
        mov rcx, r14
        shl rcx, 4
        xor r12d, dword[rbp - 48]
        mov dword[rbp - 56], r12d
        lea rdx, [frame]
        xor r10d, r10d
cmm_LBB12_17:
        cmp r10, qword[rbp - 112]
        je cmm_LBB12_27
        mov rax, qword[rbp - 104]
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
        mov qword[rbp - 120], r10
        add eax, r10d
        xor eax, dword[rbp - 52]
        or eax, dword[rbp - 56]
        sete r10b
        xor r11d, r11d
cmm_LBB12_19:
        cmp r11, 16
        je cmm_LBB12_26
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, rbx
        setge r12b
        and r12b, r10b
        lea rax, [rdx + 4*rax]
        lea r13, [rdi + r11]
        xor esi, esi
cmm_LBB12_21:
        cmp rsi, 8
        je cmm_LBB12_25
        mov r8d, r14d
        test r12b, r12b
        jne cmm_LBB12_24
        movzx r8d, byte[r15 + r13]
        bt r8d, esi
        mov r8d, r14d
        cmovae r8d, r9d
cmm_LBB12_24:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB12_21
cmm_LBB12_25:
        inc r11
        jmp cmm_LBB12_19
cmm_LBB12_26:
        mov r10, qword[rbp - 120]
        inc r10
        add rdx, 32
        jmp cmm_LBB12_17
cmm_LBB12_27:
        mov r14, qword[rbp - 96]
        inc r14
        jmp cmm_LBB12_15
cmm_LBB12_28:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        push 15
        pop rbx
cmm_LBB12_29:
        mov esi, 2073
        mov rdi, rbx
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r13, rax
        mov rax, -9223372036854775792
        test r13, rax
        jne cmm_LBB12_39
        test r13, r13
        je cmm_LBB12_40
        bt r13d, 11
        jae cmm_LBB12_33
        mov byte[_ZL9con_state+73], 1
cmm_LBB12_33:
        test r13b, 8
        je cmm_LBB12_35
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
cmm_LBB12_35:
        test r13b, 1
        je cmm_LBB12_12
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx ecx, cl
        lea edx, [rcx - 128]
        cmp edx, -127
        jb cmm_LBB12_12
        movzx eax, al
        cmp ecx, 1
        push 27
        pop rdx
        cmovne edx, eax
        cmp ecx, 28
        push 13
        pop rax
        cmovne eax, edx
        cmp ecx, 14
        push 8
        pop rdx
        cmovne edx, eax
        shl ecx, 8
        or ecx, edx
        mov edi, ecx
        jmp cmm_LBB12_42
cmm_LBB12_38:
        cmp rax, -12
        je cmm_LBB12_40
cmm_LBB12_39:
        or byte[_ZL9con_state+57], 2
cmm_LBB12_40:
        push -1
cmm_LBB12_41:
        pop rdi
cmm_LBB12_42:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB12_43:
        or dword[_ZL9con_state+52], -1
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        ret
cmm_LBB12_44:
        cmp eax, 10
        push 13
        pop rdi
        cmovne edi, eax
        jmp cmm_LBB12_42
cmm_LBB12_45:
        mov esi, dword[_ZL9con_state+68]
        cmp esi, 3
        sete cl
        cmp edx, 2048
        setb dl
        cmp esi, 4
        je cmm_LBB12_51
        and cl, dl
        jne cmm_LBB12_51
        mov edi, 128
        xor ecx, ecx
        lea rdx, [_ZL11con_unicode]
cmm_LBB12_48:
        cmp rcx, 256
        je cmm_LBB12_51
        movzx esi, word[rcx + rdx]
        cmp eax, esi
        je cmm_LBB12_42
        inc edi
        add rcx, 2
        jmp cmm_LBB12_48
cmm_LBB12_51:
        push 63
        jmp cmm_LBB12_41
_ZL16con_write_asciizPKc:
        test rdi, rdi
        je cmm_LBB13_1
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
cmm_LBB13_1:
        ret
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB14_6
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
        jne cmm_LBB14_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB14_3:
        cmp r15, r12
        je cmm_LBB14_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB14_9
        lea eax, [rsi + 1]
        jmp cmm_LBB14_12
cmm_LBB14_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB14_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB14_11:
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
cmm_LBB14_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB14_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB14_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB14_3
cmm_LBB14_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB14_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_11]
        push 1
        pop r15
cmm_LBB14_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB14_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB14_34
        cmp eax, 8
        je cmm_LBB14_25
        cmp eax, 9
        je cmm_LBB14_31
        cmp eax, 10
        je cmm_LBB14_24
        cmp eax, 13
        jne cmm_LBB14_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB14_36
cmm_LBB14_34:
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
        jne cmm_LBB14_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB14_36
cmm_LBB14_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB14_32:
        test r14d, r14d
        je cmm_LBB14_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB14_32
cmm_LBB14_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB14_36
cmm_LBB14_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB14_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB14_30
cmm_LBB14_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB14_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB14_30
cmm_LBB14_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB14_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB14_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_11]
cmm_LBB14_37:
        inc r13
        jmp cmm_LBB14_17
cmm_LBB14_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB14_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB14_6:
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB15_1
        push -1
        pop rax
cmm_LBB15_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB15_3
        jmp cmm_LBB15_4
cmm_LBB15_1:
        xor eax, eax
cmm_LBB15_4:
        pop rbp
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
cmm_L_str:
        db 73,110,118,97,108,105,100,32,101,120,112,114,101,115,115,105,111,110,0
cmm_L_str_1:
        db 82,101,115,117,108,116,58,32,37,100,0
cmm_L_str_2:
        db 77,97,116,104,32,105,110,116,101,114,112,114,101,116,101,114,0
cmm_L_str_3:
        db 77,97,116,104,32,105,110,116,101,114,112,114,101,116,101,114,32,118,49,46,48,0
cmm_L_str_4:
        db 13,10,0
cmm_L_str_5:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,102,105,108,101,0
cmm_L_str_6:
        db 13,10,13,10,58,32,0
cmm_L_str_8:
        db 12,0
cmm_L_str_9:
        db 27,91,48,109,0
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
cmm_L_str_10:
        db 8,0
cmm_L_str_11:
        db 32,0
cmm_L_str_12:
        db 37,0
cmm_L_str_13:
        db 40,110,117,108,108,41,0
cmm_L_str_14:
        db 45,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
buffer:
        rb 10000
        align 8
code:
        dq 0
invalid:
        db 0
        align 4
depth:
        dd 0
        align 16
_ZL5param:
        rb 4096
        align 8
_ZL2io:
        rb 56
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
